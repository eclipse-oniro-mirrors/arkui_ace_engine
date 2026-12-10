/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef ACE_HOST_PRODUCT
// Keep the private/protected access hack for device builds; host builds use -fno-access-control instead.
#define private public
#define protected public
#endif
#include <memory>
#include <optional>
#include <vector>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_brush.h"
#include "test/mock/frameworks/core/rosen/testing_color_space.h"
#include "test/mock/frameworks/core/rosen/testing_round_rect.h"

#include "base/geometry/dimension.h"
#include "base/geometry/ng/radius.h"
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_algorithm.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/shape/circle_model_ng.h"
#include "core/components_ng/pattern/shape/circle_paint_method.h"
#include "core/components_ng/pattern/shape/circle_pattern.h"
#include "core/components_ng/pattern/shape/rect_model_ng.h"
#include "core/components_ng/pattern/shape/rect_paint_method.h"
#include "core/components_ng/pattern/shape/rect_paint_property.h"
#include "core/components_ng/pattern/shape/rect_pattern.h"
#include "core/components_ng/pattern/shape/shape_container_layout_algorithm.h"
#include "core/components_ng/pattern/shape/shape_container_modifier.h"
#include "core/components_ng/pattern/shape/shape_container_paint_method.h"
#include "core/components_ng/pattern/shape/shape_container_paint_property.h"
#include "core/components_ng/pattern/shape/shape_container_pattern.h"
#include "core/components_ng/pattern/shape/shape_model_ng.h"
#include "core/components_ng/pattern/shape/shape_model_static.h"
#include "core/components_ng/pattern/shape/shape_paint_property.h"
#include "core/components_ng/render/paint_property.h"
#include "core/components_ng/render/paint_wrapper.h"
#include "core/components_ng/render/render_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t MESH_COLUMN = 2;
constexpr int32_t MESH_ROW = 3;
constexpr double MITER_LIMIT_BETWEEN = 0.5;
constexpr double MITER_LIMIT_HIGH = 4.0;
constexpr double MITER_LIMIT_NEGATIVE = -0.1;
constexpr double VIEW_PORT_LEFT = 1.0;
constexpr double VIEW_PORT_TOP = 2.0;
constexpr double VIEW_PORT_WIDTH = 5.0;
constexpr double VIEW_PORT_HEIGHT = 6.0;
constexpr double SCALE_VIEW_WIDTH = 100.0;
constexpr double SCALE_VIEW_HEIGHT = 50.0;
constexpr double CHILD_OFFSET_X = 3.0;
constexpr double CHILD_OFFSET_Y = 4.0;
constexpr double EXPECTED_SCALE = 2.0;
constexpr float CONTENT_WIDTH = 200.0f;
constexpr float CONTENT_HEIGHT = 100.0f;
constexpr float MEASURE_CONTENT_W = 240.0f;
constexpr float MEASURE_CONTENT_H = 180.0f;
constexpr float MEASURE_CONTENT_W2 = 100.0f;
constexpr float MEASURE_CONTENT_H2 = 90.0f;
constexpr float NO_MATCH_IDEAL_W = 300.0f;
constexpr float NO_MATCH_IDEAL_H = 150.0f;
constexpr float ADAPTIVE_PARENT_W = 320.0f;
constexpr float ADAPTIVE_PARENT_H = 160.0f;
constexpr float IDEAL_WIDTH_ONLY = 137.0f;
constexpr float IDEAL_HEIGHT_ONLY = 251.0f;
constexpr float MAX_SIZE = 1000.0f;
constexpr float PERCENT_REFERENCE_W = 400.0f;
constexpr float PERCENT_REFERENCE_H = 800.0f;
constexpr float CHILD_FRAME_W = 30.0f;
constexpr float CHILD_FRAME_H = 40.0f;
constexpr double CHILD_OFFSET_PERCENT = 0.5;
constexpr double CHILD_OFFSET_PERCENT_Y = 0.2;
constexpr float ROOT_WIDTH = 720.0f;
constexpr float ROOT_HEIGHT = 1280.0f;
constexpr float HDR_HEADROOM_A = 2.0f;
constexpr float HDR_HEADROOM_B = 3.0f;
constexpr float SDR_HEADROOM = 1.0f;
constexpr float HDR_STROKE_HEADROOM_A = 3.0f;
constexpr float HDR_STROKE_HEADROOM_B = 4.0f;
constexpr float RADIUS_WIDTH_LARGER = 300.0f;
constexpr float RADIUS_HEIGHT_SMALLER = 260.0f;
constexpr float RADIUS_EXPECTED = 130.0f;
constexpr double RECT_WIDTH = 100.0;
constexpr double RECT_HEIGHT = 50.0;
constexpr double NEG_RADIUS_X = -5.0;
constexpr double POS_RADIUS_Y = 3.0;
constexpr double POS_RADIUS_X = 3.0;
constexpr double NEG_RADIUS_Y = -7.0;
const std::vector<float> MESH = { 1, 2, 4, 6, 4, 2, 1, 3, 5, 1, 3, 5, 6, 3, 2, 2, 4, 5, 5, 3, 2, 2, 2, 4 };

// Counts SetHDRColorHeadRoom calls so the UpdateFillHDRColorHeadRoom sequences are observable
// in tests.
class HdrCountRenderContext final : public RenderContext {
    DECLARE_ACE_TYPE(HdrCountRenderContext, RenderContext);
public:
    HdrCountRenderContext() = default;
    ~HdrCountRenderContext() override = default;
    void SetHDRColorHeadRoom(float headRoom) override
    {
        ++hdrHeadRoomCallCount_;
        lastHdrHeadRoom_ = headRoom;
    }
    int32_t hdrHeadRoomCallCount_ = 0;
    float lastHdrHeadRoom_ = 0.0f;
};

RefPtr<FrameNode> CreateShapeContainerNode()
{
    ShapeModelNG shapeModel;
    shapeModel.Create();
    shapeModel.SetBitmapMesh(MESH, MESH_COLUMN, MESH_ROW);
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

RefPtr<FrameNode> CreateCircleNode()
{
    CircleModelNG().Create();
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

RefPtr<FrameNode> CreateRectNode()
{
    RectModelNG().Create();
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

std::pair<RefPtr<HdrCountRenderContext>, RefPtr<PaintWrapper>> BuildCirclePaintWrapper(
    const RefPtr<FrameNode>& frameNode, const SizeF& contentSize)
{
    auto renderContext = AceType::MakeRefPtr<HdrCountRenderContext>();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetContentSize(contentSize);
    auto paintWrapper = AceType::MakeRefPtr<PaintWrapper>(
        renderContext, geometryNode, frameNode->GetPaintProperty<ShapePaintProperty>());
    return { renderContext, paintWrapper };
}

// Shared builders for the MeasureContent cases: apply the max-size layout constraint to the
// node and wrap it with a fresh geometry node.
RefPtr<LayoutWrapperNode> BuildWrapper(const RefPtr<FrameNode>& frameNode)
{
    auto layoutProperty = frameNode->GetLayoutProperty();
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(MAX_SIZE, MAX_SIZE);
    layoutProperty->UpdateLayoutConstraint(constraint);
    layoutProperty->UpdateContentConstraint();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    return AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode, layoutProperty);
}

LayoutConstraintF BuildConstraint()
{
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(MAX_SIZE, MAX_SIZE);
    constraint.minSize = SizeF(0.0f, 0.0f);
    return constraint;
}
} // namespace

class ShapeContainerRuntimeFamilyTddTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
    }

    static void TearDownTestSuite()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: ShapeContainerPatternDirtySwapInit001
 * @tc.desc: Test the function 'OnDirtyLayoutWrapperSwap' of the class 'ShapeContainerPattern'
 *           before and after ViewPortTransform sets the init flag.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerPatternDirtySwapInit001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the layout wrapper and set the layout algorithm so that
     *             SkipMeasureContent can dereference it.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateShapeContainerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode, frameNode->GetLayoutProperty());
    layoutWrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(pattern->CreateLayoutAlgorithm()));

    /**
     * @tc.steps2: Call the function OnDirtyLayoutWrapperSwap for the first time.
     * @tc.expected: return value is true because the shape container is not initialized yet.
     */
    EXPECT_TRUE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, false, false));
    /**
     * @tc.steps3: Call the function OnDirtyLayoutWrapperSwap for the second time.
     * @tc.expected: return value is false because ViewPortTransform has set the init flag.
     */
    EXPECT_FALSE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, false, false));
}

/**
 * @tc.name: ShapeContainerPatternViewPortPercentArm001
 * @tc.desc: Test the function 'ViewPortTransform' of the class 'ShapeContainerPattern' when the
 *           viewBox width uses the PERCENT unit.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerPatternViewPortPercentArm001, TestSize.Level1)
{
    /**
     * @tc.steps1: When the viewBox width uses the PERCENT unit, mount an offset child and call
     *             the function ViewPortTransform.
     * @tc.expected: The child offset keeps the original value without scaling.
     */
    ShapeModelNG shapeModel;
    shapeModel.Create();
    shapeModel.SetViewPort(Dimension(VIEW_PORT_LEFT), Dimension(VIEW_PORT_TOP),
        Dimension(VIEW_PORT_WIDTH, DimensionUnit::PERCENT), Dimension(VIEW_PORT_HEIGHT));
    shapeModel.SetBitmapMesh(MESH, MESH_COLUMN, MESH_ROW);
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
    auto childNode = CreateCircleNode();
    ASSERT_NE(childNode, nullptr);
    childNode->MountToParent(frameNode);
    childNode->GetRenderContext()->UpdateOffset(
        OffsetT<Dimension>(Dimension(CHILD_OFFSET_X), Dimension(CHILD_OFFSET_Y)));
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ViewPortTransform();
    auto childOffset = childNode->GetRenderContext()->GetOffset();
    ASSERT_TRUE(childOffset.has_value());
    EXPECT_DOUBLE_EQ(childOffset->GetX().Value(), CHILD_OFFSET_X);
    EXPECT_DOUBLE_EQ(childOffset->GetY().Value(), CHILD_OFFSET_Y);
}

/**
 * @tc.name: ShapeContainerPatternViewPortPercentArm002
 * @tc.desc: Test the function 'ViewPortTransform' of the class 'ShapeContainerPattern' when the
 *           viewBox height uses the PERCENT unit.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerPatternViewPortPercentArm002, TestSize.Level1)
{
    /**
     * @tc.steps1: When the viewBox height uses the PERCENT unit, mount an offset child and
     *             call the function ViewPortTransform.
     * @tc.expected: The child offset keeps the original value without scaling.
     */
    ShapeModelNG shapeModel;
    shapeModel.Create();
    shapeModel.SetViewPort(Dimension(VIEW_PORT_LEFT), Dimension(VIEW_PORT_TOP), Dimension(VIEW_PORT_WIDTH),
        Dimension(VIEW_PORT_HEIGHT, DimensionUnit::PERCENT));
    shapeModel.SetBitmapMesh(MESH, MESH_COLUMN, MESH_ROW);
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
    auto childNode = CreateCircleNode();
    ASSERT_NE(childNode, nullptr);
    childNode->MountToParent(frameNode);
    childNode->GetRenderContext()->UpdateOffset(
        OffsetT<Dimension>(Dimension(CHILD_OFFSET_X), Dimension(CHILD_OFFSET_Y)));
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ViewPortTransform();
    auto childOffset = childNode->GetRenderContext()->GetOffset();
    ASSERT_TRUE(childOffset.has_value());
    EXPECT_DOUBLE_EQ(childOffset->GetX().Value(), CHILD_OFFSET_X);
    EXPECT_DOUBLE_EQ(childOffset->GetY().Value(), CHILD_OFFSET_Y);
}

/**
 * @tc.name: ShapeContainerPatternViewPortScaleArm001
 * @tc.desc: Test the function 'ViewPortTransform' of the class 'ShapeContainerPattern' when the
 *           viewBox uses px units.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerPatternViewPortScaleArm001, TestSize.Level1)
{
    /**
     * @tc.steps1: When the viewBox uses px units, mount an offset child and call the function
     *             ViewPortTransform.
     * @tc.expected: The child offset is scaled by the min width-height ratio of the viewBox.
     */
    ShapeModelNG shapeModel;
    shapeModel.Create();
    shapeModel.SetViewPort(
        Dimension(VIEW_PORT_LEFT), Dimension(VIEW_PORT_TOP), Dimension(SCALE_VIEW_WIDTH), Dimension(SCALE_VIEW_HEIGHT));
    shapeModel.SetBitmapMesh(MESH, MESH_COLUMN, MESH_ROW);
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
    auto childNode = CreateCircleNode();
    ASSERT_NE(childNode, nullptr);
    childNode->MountToParent(frameNode);
    childNode->GetRenderContext()->UpdateOffset(
        OffsetT<Dimension>(Dimension(CHILD_OFFSET_X), Dimension(CHILD_OFFSET_Y)));
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->ViewPortTransform();
    auto childOffset = childNode->GetRenderContext()->GetOffset();
    ASSERT_TRUE(childOffset.has_value());
    EXPECT_DOUBLE_EQ(childOffset->GetX().Value(), CHILD_OFFSET_X * EXPECTED_SCALE);
    EXPECT_DOUBLE_EQ(childOffset->GetY().Value(), CHILD_OFFSET_Y * EXPECTED_SCALE);
}

/**
 * @tc.name: ShapeContainerPatternViewPortOffsetScale001
 * @tc.desc: Test the function 'ViewPortTransform' of the class 'ShapeContainerPattern' with a
 *           valid px viewBox and an offset child.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerPatternViewPortOffsetScale001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a shape container with a px viewBox and mount an offset child.
     * @tc.expected: All pointer is non-null.
     */
    ShapeModelNG shapeModel;
    shapeModel.Create();
    shapeModel.SetViewPort(
        Dimension(VIEW_PORT_LEFT), Dimension(VIEW_PORT_TOP), Dimension(SCALE_VIEW_WIDTH), Dimension(SCALE_VIEW_HEIGHT));
    shapeModel.SetBitmapMesh(MESH, MESH_COLUMN, MESH_ROW);
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
    auto childNode = CreateCircleNode();
    ASSERT_NE(childNode, nullptr);
    childNode->MountToParent(frameNode);
    auto childContext = childNode->GetRenderContext();
    childContext->UpdateOffset(OffsetT<Dimension>(Dimension(CHILD_OFFSET_X), Dimension(CHILD_OFFSET_Y)));
    ASSERT_TRUE(childContext->HasOffset());
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps2: When the viewBox uses px units, call the function ViewPortTransform.
     * @tc.expected: The child offset is scaled by the min width-height ratio of the viewBox.
     */
    pattern->ViewPortTransform();
    auto childOffset = childContext->GetOffset();
    ASSERT_TRUE(childOffset.has_value());
    EXPECT_DOUBLE_EQ(childOffset->GetX().Value(), CHILD_OFFSET_X * EXPECTED_SCALE);
    EXPECT_DOUBLE_EQ(childOffset->GetY().Value(), CHILD_OFFSET_Y * EXPECTED_SCALE);
}

/**
 * @tc.name: ShapeContainerPatternMiterLimitClamp001
 * @tc.desc: Test the function 'OnModifyDone' of the class 'ShapeContainerPattern' when the
 *           stroke miter limit is out of the valid range.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerPatternMiterLimitClamp001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateShapeContainerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    /**
     * @tc.steps2: When the miter limit is between zero and the minimum, call the function
     *             OnModifyDone.
     * @tc.expected: The miter limit is clamped to STROKE_MITERLIMIT_MIN.
     */
    paintProperty->UpdateStrokeMiterLimit(MITER_LIMIT_BETWEEN);
    pattern->OnModifyDone();
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeMiterLimitValue(), ShapePaintProperty::STROKE_MITERLIMIT_MIN);

    /**
     * @tc.steps3: When the miter limit is large, call the function OnModifyDone.
     * @tc.expected: The miter limit keeps the value.
     */
    paintProperty->UpdateStrokeMiterLimit(MITER_LIMIT_HIGH);
    pattern->OnModifyDone();
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeMiterLimitValue(), MITER_LIMIT_HIGH);

    /**
     * @tc.steps4: When the miter limit is negative, call the function OnModifyDone.
     * @tc.expected: The miter limit is clamped to STROKE_MITERLIMIT_DEFAULT.
     */
    paintProperty->UpdateStrokeMiterLimit(MITER_LIMIT_NEGATIVE);
    pattern->OnModifyDone();
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeMiterLimitValue(), ShapePaintProperty::STROKE_MITERLIMIT_DEFAULT);
}

/**
 * @tc.name: ShapeContainerPatternPaintMethodModifier001
 * @tc.desc: Test the function 'CreateNodePaintMethod' of the class 'ShapeContainerPattern'
 *           when it is called twice.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerPatternPaintMethodModifier001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateShapeContainerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps2: Call the function CreateNodePaintMethod for the first time and get the
     *             content modifier.
     * @tc.expected: The paint method and the content modifier are non-null.
     */
    auto paintMethodFirst = AceType::DynamicCast<ShapeContainerPaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(paintMethodFirst, nullptr);
    auto modifierFirst = paintMethodFirst->GetContentModifier(nullptr);
    ASSERT_NE(modifierFirst, nullptr);

    /**
     * @tc.steps3: Call the function CreateNodePaintMethod for the second time and get the
     *             content modifier.
     * @tc.expected: The content modifier is reused and both raw pointers are the same.
     */
    auto paintMethodSecond = AceType::DynamicCast<ShapeContainerPaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(paintMethodSecond, nullptr);
    auto modifierSecond = paintMethodSecond->GetContentModifier(nullptr);
    ASSERT_NE(modifierSecond, nullptr);
    EXPECT_EQ(modifierFirst.GetRawPtr(), modifierSecond.GetRawPtr());
}

/**
 * @tc.name: ShapeContainerPatternUpdatePropertyChildren001
 * @tc.desc: Test the function 'UpdateProperty' of the class 'ShapeContainerPattern' when the
 *           node is not rerenderable and when a child weak node expires.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerPatternUpdatePropertyChildren001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a shape container pattern with a child shape node.
     * @tc.expected: All pointer is non-null.
     */
    {
        auto frameNode = CreateShapeContainerNode();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
        ASSERT_NE(pattern, nullptr);
        auto childNode = CreateCircleNode();
        ASSERT_NE(childNode, nullptr);
        auto childPaintProperty = childNode->GetPaintProperty<PaintProperty>();
        ASSERT_NE(childPaintProperty, nullptr);
        pattern->AddChildShapeNode(WeakPtr<FrameNode>(childNode));

        /**
         * @tc.steps2: When the node is not rerenderable, call the function UpdateProperty.
         * @tc.expected: The child property change flag is unchanged.
         */
        frameNode->SetRerenderable(false);
        uint32_t flagBefore = childPaintProperty->GetPropertyChangeFlag();
        pattern->UpdateProperty();
        EXPECT_EQ(childPaintProperty->GetPropertyChangeFlag(), flagBefore);

        /**
         * @tc.steps3: When the node is rerenderable, call the function UpdateProperty.
         * @tc.expected: The child property change flag has the RENDER bit.
         */
        frameNode->SetRerenderable(true);
        pattern->UpdateProperty();
        EXPECT_NE(childPaintProperty->GetPropertyChangeFlag() & PROPERTY_UPDATE_RENDER, 0);
    }
    /**
     * @tc.steps4: When a child weak node expires, call the function UpdateProperty with the
     *             expired node and a live child node.
     * @tc.expected: The expired node is skipped without breaking the loop and the live child
     *               is marked with the RENDER bit.
     */
    {
        auto frameNode = CreateShapeContainerNode();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
        ASSERT_NE(pattern, nullptr);
        WeakPtr<FrameNode> deadWeak;
        {
            RefPtr<FrameNode> deadNode = CreateCircleNode();
            EXPECT_NE(deadNode, nullptr);
            deadWeak = deadNode;
        }
        pattern->AddChildShapeNode(deadWeak);
        auto liveNode = CreateCircleNode();
        ASSERT_NE(liveNode, nullptr);
        auto livePaintProperty = liveNode->GetPaintProperty<PaintProperty>();
        ASSERT_NE(livePaintProperty, nullptr);
        pattern->AddChildShapeNode(WeakPtr<FrameNode>(liveNode));
        frameNode->SetRerenderable(true);

        pattern->UpdateProperty();
        EXPECT_NE(livePaintProperty->GetPropertyChangeFlag() & PROPERTY_UPDATE_RENDER, 0);
    }
}

/**
 * @tc.name: ShapeContainerLayoutMeasureFixIdeal001
 * @tc.desc: Test the function 'Measure' of the class 'ShapeContainerLayoutAlgorithm' under the
 *           FIX_AT_IDEAL_SIZE layout policy.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutMeasureFixIdeal001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters and set the layout policy to FIX_AT_IDEAL_SIZE.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateShapeContainerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(MAX_SIZE, MAX_SIZE);
    layoutProperty->UpdateLayoutConstraint(constraint);
    layoutProperty->UpdateContentConstraint();
    layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
    layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, false);

    auto layoutAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);

    /**
     * @tc.steps2: When the layout policy is FIX_AT_IDEAL_SIZE, call the function Measure.
     * @tc.expected: The frame size equals the content size.
     */
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetContentSize(SizeF(MEASURE_CONTENT_W, MEASURE_CONTENT_H));
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode, layoutProperty);
    layoutAlgorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_FLOAT_EQ(geometryNode->GetFrameSize().Width(), MEASURE_CONTENT_W);
    EXPECT_FLOAT_EQ(geometryNode->GetFrameSize().Height(), MEASURE_CONTENT_H);

    /**
     * @tc.steps3: When the content size differs, call the function Measure.
     * @tc.expected: The frame size equals the new content size.
     */
    auto geometryNode2 = AceType::MakeRefPtr<GeometryNode>();
    geometryNode2->SetContentSize(SizeF(MEASURE_CONTENT_W2, MEASURE_CONTENT_H2));
    RefPtr<LayoutWrapperNode> layoutWrapper2 =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode2, layoutProperty);
    layoutAlgorithm->Measure(AceType::RawPtr(layoutWrapper2));
    EXPECT_FLOAT_EQ(geometryNode2->GetFrameSize().Width(), MEASURE_CONTENT_W2);
    EXPECT_FLOAT_EQ(geometryNode2->GetFrameSize().Height(), MEASURE_CONTENT_H2);
}

/**
 * @tc.name: ShapeContainerLayoutMeasureFixIdeal002
 * @tc.desc: Test the function 'Measure' of the class 'ShapeContainerLayoutAlgorithm' under the
 *           NO_MATCH layout policy and after toggling back to FIX_AT_IDEAL_SIZE.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutMeasureFixIdeal002, TestSize.Level1)
{
    /**
     * @tc.steps1: When the layout policy is NO_MATCH, initialize the node with an ideal size
     *             from the constraint and call the function Measure.
     * @tc.expected: The frame size keeps the ideal size from the constraint.
     */
    auto noMatchNode = CreateShapeContainerNode();
    ASSERT_NE(noMatchNode, nullptr);
    auto noMatchPattern = noMatchNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(noMatchPattern, nullptr);
    auto noMatchProperty = noMatchNode->GetLayoutProperty();
    ASSERT_NE(noMatchProperty, nullptr);
    LayoutConstraintF noMatchConstraint;
    noMatchConstraint.maxSize = SizeF(MAX_SIZE, MAX_SIZE);
    noMatchConstraint.selfIdealSize.SetSize(SizeF(NO_MATCH_IDEAL_W, NO_MATCH_IDEAL_H));
    noMatchProperty->UpdateLayoutConstraint(noMatchConstraint);
    noMatchProperty->UpdateContentConstraint();
    noMatchProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::NO_MATCH, true);
    noMatchProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::NO_MATCH, false);
    auto noMatchAlgorithm =
        AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(noMatchPattern->CreateLayoutAlgorithm());
    ASSERT_NE(noMatchAlgorithm, nullptr);
    auto noMatchGeometry = AceType::MakeRefPtr<GeometryNode>();
    noMatchGeometry->SetContentSize(SizeF(MEASURE_CONTENT_W, MEASURE_CONTENT_H));
    RefPtr<LayoutWrapperNode> noMatchWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(noMatchNode, noMatchGeometry, noMatchProperty);
    noMatchAlgorithm->Measure(AceType::RawPtr(noMatchWrapper));
    EXPECT_FLOAT_EQ(noMatchGeometry->GetFrameSize().Width(), NO_MATCH_IDEAL_W);
    EXPECT_FLOAT_EQ(noMatchGeometry->GetFrameSize().Height(), NO_MATCH_IDEAL_H);

    /**
     * @tc.steps2: When the same node is toggled to FIX_AT_IDEAL_SIZE, call the function
     *             Measure again.
     * @tc.expected: The frame size becomes the content size.
     */
    noMatchProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
    noMatchProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, false);
    noMatchAlgorithm->Measure(AceType::RawPtr(noMatchWrapper));
    EXPECT_FLOAT_EQ(noMatchGeometry->GetFrameSize().Width(), MEASURE_CONTENT_W);
    EXPECT_FLOAT_EQ(noMatchGeometry->GetFrameSize().Height(), MEASURE_CONTENT_H);
}

/**
 * @tc.name: ShapeContainerLayoutMeasureContentViewPort001
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when the viewBox height uses the PERCENT unit.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutMeasureContentViewPort001, TestSize.Level1)
{
    /**
     * @tc.steps1: When the viewBox height uses the PERCENT unit, call the function
     *             MeasureContent.
     * @tc.expected: The measured size falls back to the children size and is (0, 0) with no
     *               children.
     */
    ShapeModelNG shapeModel;
    shapeModel.Create();
    shapeModel.SetViewPort(Dimension(VIEW_PORT_LEFT), Dimension(VIEW_PORT_TOP), Dimension(VIEW_PORT_WIDTH),
        Dimension(VIEW_PORT_HEIGHT, DimensionUnit::PERCENT));
    shapeModel.SetBitmapMesh(MESH, MESH_COLUMN, MESH_ROW);
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper = BuildWrapper(frameNode);
    auto size = layoutAlgorithm->MeasureContent(BuildConstraint(), AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(size.has_value());
    EXPECT_FLOAT_EQ(size->Width(), 0.0f);
    EXPECT_FLOAT_EQ(size->Height(), 0.0f);
}

/**
 * @tc.name: ShapeContainerLayoutMeasureContentViewPort002
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when the viewBox uses full px units.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutMeasureContentViewPort002, TestSize.Level1)
{
    /**
     * @tc.steps1: When the viewBox uses full px units, call the function MeasureContent.
     * @tc.expected: The measured size equals the viewport size.
     */
    ShapeModelNG shapeModel;
    shapeModel.Create();
    shapeModel.SetViewPort(
        Dimension(VIEW_PORT_LEFT), Dimension(VIEW_PORT_TOP), Dimension(VIEW_PORT_WIDTH), Dimension(VIEW_PORT_HEIGHT));
    shapeModel.SetBitmapMesh(MESH, MESH_COLUMN, MESH_ROW);
    RefPtr<UINode> uiNode = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(uiNode);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper = BuildWrapper(frameNode);
    auto size = layoutAlgorithm->MeasureContent(BuildConstraint(), AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(size.has_value());
    EXPECT_FLOAT_EQ(size->Width(), VIEW_PORT_WIDTH);
    EXPECT_FLOAT_EQ(size->Height(), VIEW_PORT_HEIGHT);
}

/**
 * @tc.name: ShapeContainerLayoutMeasureContentViewPort003
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when the viewBox uses px units and only the ideal width is set.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutMeasureContentViewPort003, TestSize.Level1)
{
    /**
     * @tc.steps1: When the viewBox uses px units and only the ideal width is set, call the
     *             function MeasureContent.
     * @tc.expected: The measured size keeps the aspect ratio of the viewBox.
     */
    auto frameNode = CreateShapeContainerNode();
    ASSERT_NE(frameNode, nullptr);
    ShapeModelStatic::SetViewPort(AceType::RawPtr(frameNode), Dimension(VIEW_PORT_LEFT), Dimension(VIEW_PORT_TOP),
        Dimension(SCALE_VIEW_WIDTH), Dimension(SCALE_VIEW_HEIGHT));
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper = BuildWrapper(frameNode);
    auto constraint = BuildConstraint();
    constraint.selfIdealSize.SetWidth(IDEAL_WIDTH_ONLY);
    auto size = layoutAlgorithm->MeasureContent(constraint, AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(size.has_value());
    EXPECT_FLOAT_EQ(size->Width(), IDEAL_WIDTH_ONLY);
    EXPECT_FLOAT_EQ(size->Height(), IDEAL_WIDTH_ONLY / SCALE_VIEW_WIDTH * SCALE_VIEW_HEIGHT);
}

/**
 * @tc.name: ShapeContainerLayoutMeasureContentViewPort004
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when no viewBox is set and only the ideal width is set.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutMeasureContentViewPort004, TestSize.Level1)
{
    /**
     * @tc.steps1: When no viewBox is set and only the ideal width is set, call the function
     *             MeasureContent.
     * @tc.expected: The measured size is (0, 0).
     */
    auto frameNode = CreateShapeContainerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper = BuildWrapper(frameNode);
    auto constraint = BuildConstraint();
    constraint.selfIdealSize.SetWidth(IDEAL_WIDTH_ONLY);
    auto size = layoutAlgorithm->MeasureContent(constraint, AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(size.has_value());
    EXPECT_FLOAT_EQ(size->Width(), 0.0f);
    EXPECT_FLOAT_EQ(size->Height(), 0.0f);
}

/**
 * @tc.name: ShapeContainerLayoutMeasureContentViewPort005
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when the viewBox uses px units and only the ideal height is set.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutMeasureContentViewPort005, TestSize.Level1)
{
    /**
     * @tc.steps1: When the viewBox uses px units and only the ideal height is set, call the
     *             function MeasureContent.
     * @tc.expected: The measured size keeps the aspect ratio of the viewBox.
     */
    auto frameNode = CreateShapeContainerNode();
    ASSERT_NE(frameNode, nullptr);
    ShapeModelStatic::SetViewPort(AceType::RawPtr(frameNode), Dimension(VIEW_PORT_LEFT), Dimension(VIEW_PORT_TOP),
        Dimension(SCALE_VIEW_WIDTH), Dimension(SCALE_VIEW_HEIGHT));
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper = BuildWrapper(frameNode);
    auto constraint = BuildConstraint();
    constraint.selfIdealSize.SetHeight(IDEAL_HEIGHT_ONLY);
    auto size = layoutAlgorithm->MeasureContent(constraint, AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(size.has_value());
    EXPECT_FLOAT_EQ(size->Width(), IDEAL_HEIGHT_ONLY / SCALE_VIEW_HEIGHT * SCALE_VIEW_WIDTH);
    EXPECT_FLOAT_EQ(size->Height(), IDEAL_HEIGHT_ONLY);
}

/**
 * @tc.name: ShapeContainerLayoutMeasureContentViewPort006
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when no viewBox is set and only the ideal height is set.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutMeasureContentViewPort006, TestSize.Level1)
{
    /**
     * @tc.steps1: When no viewBox is set and only the ideal height is set, call the function
     *             MeasureContent.
     * @tc.expected: The measured size is (0, 0).
     */
    auto frameNode = CreateShapeContainerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper = BuildWrapper(frameNode);
    auto constraint = BuildConstraint();
    constraint.selfIdealSize.SetHeight(IDEAL_HEIGHT_ONLY);
    auto size = layoutAlgorithm->MeasureContent(constraint, AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(size.has_value());
    EXPECT_FLOAT_EQ(size->Width(), 0.0f);
    EXPECT_FLOAT_EQ(size->Height(), 0.0f);
}

/**
 * @tc.name: ShapeContainerLayoutChildrenSizeAdaptive001
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when the WRAP_CONTENT policy has an empty parent ideal size.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutChildrenSizeAdaptive001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateShapeContainerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF parentConstraint;
    parentConstraint.maxSize = SizeF(MAX_SIZE, MAX_SIZE);
    parentConstraint.minSize = SizeF(0.0f, 0.0f);
    parentConstraint.percentReference = SizeF(PERCENT_REFERENCE_W, PERCENT_REFERENCE_H);
    layoutProperty->UpdateLayoutConstraint(parentConstraint);
    layoutProperty->UpdateContentConstraint();
    auto layoutAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(layoutAlgorithm, nullptr);

    /**
     * @tc.steps2: When the WRAP_CONTENT policy has an empty parent ideal size, call the
     *             function MeasureContent with an offset percent child.
     * @tc.expected: The child constraint parent ideal sizes are zeroed and the percent offset
     *               resolves against the constraint percent reference.
     */
    layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, true);
    layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, false);
    auto childNode = CreateCircleNode();
    ASSERT_NE(childNode, nullptr);
    childNode->GetGeometryNode()->SetFrameSize(SizeF(CHILD_FRAME_W, CHILD_FRAME_H));
    childNode->GetRenderContext()->UpdateOffset(
        OffsetT<Dimension>(Dimension(CHILD_OFFSET_PERCENT, DimensionUnit::PERCENT),
            Dimension(CHILD_OFFSET_PERCENT_Y, DimensionUnit::PERCENT)));
    auto childWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(childNode, childNode->GetGeometryNode(), childNode->GetLayoutProperty());
    childWrapper->SetLayoutAlgorithm(
        AceType::MakeRefPtr<LayoutAlgorithmWrapper>(AceType::MakeRefPtr<LayoutAlgorithm>()));
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, AceType::MakeRefPtr<GeometryNode>(), layoutProperty);
    layoutWrapper->AppendChild(childWrapper);

    auto constraint = parentConstraint;
    auto size = layoutAlgorithm->MeasureContent(constraint, AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(size.has_value());
    EXPECT_FLOAT_EQ(size->Width(), CHILD_FRAME_W + CHILD_OFFSET_PERCENT * PERCENT_REFERENCE_W);
    EXPECT_FLOAT_EQ(size->Height(), CHILD_FRAME_H + CHILD_OFFSET_PERCENT_Y * PERCENT_REFERENCE_H);
    auto childLayoutConstraint = childNode->GetGeometryNode()->GetParentLayoutConstraint();
    ASSERT_TRUE(childLayoutConstraint.has_value());
    ASSERT_TRUE(childLayoutConstraint->parentIdealSize.Width().has_value());
    EXPECT_FLOAT_EQ(childLayoutConstraint->parentIdealSize.Width().value(), 0.0f);
    ASSERT_TRUE(childLayoutConstraint->parentIdealSize.Height().has_value());
    EXPECT_FLOAT_EQ(childLayoutConstraint->parentIdealSize.Height().value(), 0.0f);
}

/**
 * @tc.name: ShapeContainerLayoutChildrenSizeAdaptive002
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when the WRAP_CONTENT policy has a defined self ideal size.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutChildrenSizeAdaptive002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the parent constraint with the percent reference.
     * @tc.expected: The constraint is prepared.
     */
    LayoutConstraintF parentConstraint;
    parentConstraint.maxSize = SizeF(MAX_SIZE, MAX_SIZE);
    parentConstraint.minSize = SizeF(0.0f, 0.0f);
    parentConstraint.percentReference = SizeF(PERCENT_REFERENCE_W, PERCENT_REFERENCE_H);

    /**
     * @tc.steps2: When the WRAP_CONTENT policy has a defined self ideal size, call the
     *             function MeasureContent with an offset percent child.
     * @tc.expected: The child constraint parent ideal sizes are kept and the percent offset
     *               resolves against the defined ideal size.
     */
    auto adaptiveNode = CreateShapeContainerNode();
    ASSERT_NE(adaptiveNode, nullptr);
    auto adaptivePattern = adaptiveNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(adaptivePattern, nullptr);
    auto adaptiveProperty = adaptiveNode->GetLayoutProperty();
    ASSERT_NE(adaptiveProperty, nullptr);
    LayoutConstraintF adaptivePropertyConstraint = parentConstraint;
    adaptivePropertyConstraint.selfIdealSize.SetSize(SizeF(ADAPTIVE_PARENT_W, ADAPTIVE_PARENT_H));
    adaptiveProperty->UpdateLayoutConstraint(adaptivePropertyConstraint);
    adaptiveProperty->UpdateContentConstraint();
    adaptiveProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, true);
    adaptiveProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, false);
    auto adaptiveChild = CreateCircleNode();
    ASSERT_NE(adaptiveChild, nullptr);
    adaptiveChild->GetGeometryNode()->SetFrameSize(SizeF(CHILD_FRAME_W, CHILD_FRAME_H));
    adaptiveChild->GetRenderContext()->UpdateOffset(
        OffsetT<Dimension>(Dimension(CHILD_OFFSET_PERCENT, DimensionUnit::PERCENT),
            Dimension(CHILD_OFFSET_PERCENT_Y, DimensionUnit::PERCENT)));
    auto adaptiveChildWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        adaptiveChild, adaptiveChild->GetGeometryNode(), adaptiveChild->GetLayoutProperty());
    adaptiveChildWrapper->SetLayoutAlgorithm(
        AceType::MakeRefPtr<LayoutAlgorithmWrapper>(AceType::MakeRefPtr<LayoutAlgorithm>()));
    RefPtr<LayoutWrapperNode> adaptiveWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(adaptiveNode, AceType::MakeRefPtr<GeometryNode>(), adaptiveProperty);
    adaptiveWrapper->AppendChild(adaptiveChildWrapper);
    auto adaptiveAlgorithm =
        AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(adaptivePattern->CreateLayoutAlgorithm());
    ASSERT_NE(adaptiveAlgorithm, nullptr);
    auto passedConstraint = parentConstraint;
    auto adaptiveSize = adaptiveAlgorithm->MeasureContent(passedConstraint, AceType::RawPtr(adaptiveWrapper));
    ASSERT_TRUE(adaptiveSize.has_value());
    EXPECT_FLOAT_EQ(adaptiveSize->Width(), CHILD_FRAME_W + CHILD_OFFSET_PERCENT * ADAPTIVE_PARENT_W);
    EXPECT_FLOAT_EQ(adaptiveSize->Height(), CHILD_FRAME_H + CHILD_OFFSET_PERCENT_Y * ADAPTIVE_PARENT_H);
    auto adaptiveChildConstraint = adaptiveChild->GetGeometryNode()->GetParentLayoutConstraint();
    ASSERT_TRUE(adaptiveChildConstraint.has_value());
    ASSERT_TRUE(adaptiveChildConstraint->parentIdealSize.Width().has_value());
    EXPECT_FLOAT_EQ(adaptiveChildConstraint->parentIdealSize.Width().value(), ADAPTIVE_PARENT_W);
    ASSERT_TRUE(adaptiveChildConstraint->parentIdealSize.Height().has_value());
    EXPECT_FLOAT_EQ(adaptiveChildConstraint->parentIdealSize.Height().value(), ADAPTIVE_PARENT_H);
}

/**
 * @tc.name: ShapeContainerLayoutChildrenSizeAdaptive003
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when the layout policy is NO_MATCH.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutChildrenSizeAdaptive003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the parent constraint with the percent reference.
     * @tc.expected: The constraint is prepared.
     */
    LayoutConstraintF parentConstraint;
    parentConstraint.maxSize = SizeF(MAX_SIZE, MAX_SIZE);
    parentConstraint.minSize = SizeF(0.0f, 0.0f);
    parentConstraint.percentReference = SizeF(PERCENT_REFERENCE_W, PERCENT_REFERENCE_H);

    /**
     * @tc.steps2: When the layout policy is NO_MATCH, call the function MeasureContent with
     *             an offset percent child.
     * @tc.expected: The parent ideal size zeroing is skipped and the child constraint keeps
     *               an empty parent ideal size.
     */
    auto secondNode = CreateShapeContainerNode();
    ASSERT_NE(secondNode, nullptr);
    auto secondPattern = secondNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(secondPattern, nullptr);
    auto secondProperty = secondNode->GetLayoutProperty();
    LayoutConstraintF secondParentConstraint = parentConstraint;
    secondProperty->UpdateLayoutConstraint(secondParentConstraint);
    secondProperty->UpdateContentConstraint();
    secondProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::NO_MATCH, true);
    secondProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::NO_MATCH, false);
    auto secondChild = CreateCircleNode();
    ASSERT_NE(secondChild, nullptr);
    secondChild->GetGeometryNode()->SetFrameSize(SizeF(CHILD_FRAME_W, CHILD_FRAME_H));
    secondChild->GetRenderContext()->UpdateOffset(
        OffsetT<Dimension>(Dimension(CHILD_OFFSET_PERCENT, DimensionUnit::PERCENT),
            Dimension(CHILD_OFFSET_PERCENT_Y, DimensionUnit::PERCENT)));
    auto secondChildWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        secondChild, secondChild->GetGeometryNode(), secondChild->GetLayoutProperty());
    secondChildWrapper->SetLayoutAlgorithm(
        AceType::MakeRefPtr<LayoutAlgorithmWrapper>(AceType::MakeRefPtr<LayoutAlgorithm>()));
    RefPtr<LayoutWrapperNode> secondWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(secondNode, AceType::MakeRefPtr<GeometryNode>(), secondProperty);
    secondWrapper->AppendChild(secondChildWrapper);
    auto secondAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(secondPattern->CreateLayoutAlgorithm());
    ASSERT_NE(secondAlgorithm, nullptr);
    auto secondSize = secondAlgorithm->MeasureContent(secondParentConstraint, AceType::RawPtr(secondWrapper));
    ASSERT_TRUE(secondSize.has_value());
    EXPECT_FLOAT_EQ(secondSize->Width(), CHILD_FRAME_W + CHILD_OFFSET_PERCENT * PERCENT_REFERENCE_W);
    auto secondChildConstraint = secondChild->GetGeometryNode()->GetParentLayoutConstraint();
    ASSERT_TRUE(secondChildConstraint.has_value());
    EXPECT_FALSE(secondChildConstraint->parentIdealSize.Width().has_value());
    EXPECT_FALSE(secondChildConstraint->parentIdealSize.Height().has_value());
}

/**
 * @tc.name: ShapeContainerLayoutChildrenSizeAdaptive004
 * @tc.desc: Test the function 'MeasureContent' of the class 'ShapeContainerLayoutAlgorithm'
 *           when the child wrapper has no layout algorithm.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, ShapeContainerLayoutChildrenSizeAdaptive004, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the parent constraint with the percent reference.
     * @tc.expected: The constraint is prepared.
     */
    LayoutConstraintF parentConstraint;
    parentConstraint.maxSize = SizeF(MAX_SIZE, MAX_SIZE);
    parentConstraint.minSize = SizeF(0.0f, 0.0f);
    parentConstraint.percentReference = SizeF(PERCENT_REFERENCE_W, PERCENT_REFERENCE_H);

    /**
     * @tc.steps2: When the child wrapper has no layout algorithm, call the function
     *             MeasureContent with an offset percent child.
     * @tc.expected: The percent offset resolves against the pipeline root size.
     */
    auto thirdNode = CreateShapeContainerNode();
    ASSERT_NE(thirdNode, nullptr);
    auto thirdPattern = thirdNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(thirdPattern, nullptr);
    auto thirdProperty = thirdNode->GetLayoutProperty();
    LayoutConstraintF thirdParentConstraint = parentConstraint;
    thirdProperty->UpdateLayoutConstraint(thirdParentConstraint);
    thirdProperty->UpdateContentConstraint();
    auto thirdChild = CreateCircleNode();
    ASSERT_NE(thirdChild, nullptr);
    thirdChild->GetGeometryNode()->SetFrameSize(SizeF(CHILD_FRAME_W, CHILD_FRAME_H));
    thirdChild->GetRenderContext()->UpdateOffset(
        OffsetT<Dimension>(Dimension(CHILD_OFFSET_PERCENT, DimensionUnit::PERCENT),
            Dimension(CHILD_OFFSET_PERCENT_Y, DimensionUnit::PERCENT)));
    auto thirdChildWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        thirdChild, thirdChild->GetGeometryNode(), thirdChild->GetLayoutProperty());
    RefPtr<LayoutWrapperNode> thirdWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(thirdNode, AceType::MakeRefPtr<GeometryNode>(), thirdProperty);
    thirdWrapper->AppendChild(thirdChildWrapper);
    auto thirdAlgorithm = AceType::DynamicCast<ShapeContainerLayoutAlgorithm>(thirdPattern->CreateLayoutAlgorithm());
    ASSERT_NE(thirdAlgorithm, nullptr);
    auto thirdSize = thirdAlgorithm->MeasureContent(thirdParentConstraint, AceType::RawPtr(thirdWrapper));
    ASSERT_TRUE(thirdSize.has_value());
    EXPECT_FLOAT_EQ(thirdSize->Width(), CHILD_FRAME_W + CHILD_OFFSET_PERCENT * ROOT_WIDTH);
    EXPECT_FLOAT_EQ(thirdSize->Height(), CHILD_FRAME_H + CHILD_OFFSET_PERCENT_Y * ROOT_HEIGHT);
}

/**
 * @tc.name: CirclePaintMethodHdrFillResetSequence001
 * @tc.desc: Test the function 'UpdateFillHDRColorHeadRoom' of the class 'CirclePaintMethod'
 *           when the fill changes from HDR to plain.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, CirclePaintMethodHdrFillResetSequence001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node with an HDR fill color and get the content draw
     *             function.
     * @tc.expected: All pointer is non-null and the headroom is set to the HDR headroom.
     */
    {
        auto frameNode = CreateCircleNode();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<CirclePattern>();
        ASSERT_NE(pattern, nullptr);
        auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
        ASSERT_NE(paintProperty, nullptr);
        paintProperty->UpdateFill(Color::FromFloat(1.0f, 0.0f, 0.0f, 1.0f, HDR_HEADROOM_A));
        auto paintMethod = AceType::DynamicCast<CirclePaintMethod>(pattern->CreateNodePaintMethod());
        ASSERT_NE(paintMethod, nullptr);

        auto [firstContext, firstWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        auto drawFirst = paintMethod->GetContentDrawFunction(AceType::RawPtr(firstWrapper));
        EXPECT_NE(drawFirst, nullptr);
        EXPECT_EQ(firstContext->hdrHeadRoomCallCount_, 1);
        EXPECT_FLOAT_EQ(firstContext->lastHdrHeadRoom_, HDR_HEADROOM_A);

        /**
         * @tc.steps2: When the fill changes to a plain color, get the content draw function
         *             again.
         * @tc.expected: The headroom is reset to the SDR headroom.
         */
        paintProperty->UpdateFill(Color::BLACK);
        auto [secondContext, secondWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        auto drawSecond = paintMethod->GetContentDrawFunction(AceType::RawPtr(secondWrapper));
        EXPECT_NE(drawSecond, nullptr);
        EXPECT_EQ(secondContext->hdrHeadRoomCallCount_, 1);
        EXPECT_FLOAT_EQ(secondContext->lastHdrHeadRoom_, SDR_HEADROOM);
    }
    /**
     * @tc.steps3: initialize a circle node with an SDR fill color and get the content draw
     *             function.
     * @tc.expected: All pointer is non-null and the headroom is set to the SDR headroom.
     */
    {
        auto frameNode = CreateCircleNode();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<CirclePattern>();
        ASSERT_NE(pattern, nullptr);
        auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
        ASSERT_NE(paintProperty, nullptr);
        paintProperty->UpdateFill(Color::FromFloat(0.9f, 0.6f, 0.3f, 1.0f, SDR_HEADROOM));
        auto paintMethod = AceType::DynamicCast<CirclePaintMethod>(pattern->CreateNodePaintMethod());
        ASSERT_NE(paintMethod, nullptr);

        auto [firstContext, firstWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        auto drawFirst = paintMethod->GetContentDrawFunction(AceType::RawPtr(firstWrapper));
        EXPECT_NE(drawFirst, nullptr);
        EXPECT_EQ(firstContext->hdrHeadRoomCallCount_, 1);
        EXPECT_FLOAT_EQ(firstContext->lastHdrHeadRoom_, SDR_HEADROOM);

        /**
         * @tc.steps4: When the fill changes to a plain color after an SDR fill, get the
         *             content draw function again.
         * @tc.expected: The headroom call count stays zero.
         */
        paintProperty->UpdateFill(Color::BLACK);
        auto [secondContext, secondWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        auto drawSecond = paintMethod->GetContentDrawFunction(AceType::RawPtr(secondWrapper));
        EXPECT_NE(drawSecond, nullptr);
        EXPECT_EQ(secondContext->hdrHeadRoomCallCount_, 0);
    }
}

/**
 * @tc.name: CirclePaintMethodHdrFillDedupSequence001
 * @tc.desc: Test the function 'UpdateFillHDRColorHeadRoom' of the class 'CirclePaintMethod'
 *           when the fill headroom stays equal or changes.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, CirclePaintMethodHdrFillDedupSequence001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node with an HDR fill color and get the content draw
     *             function twice with the same fill.
     * @tc.expected: The headroom is set only once for the equal fills.
     */
    {
        auto frameNode = CreateCircleNode();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<CirclePattern>();
        ASSERT_NE(pattern, nullptr);
        auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
        ASSERT_NE(paintProperty, nullptr);
        paintProperty->UpdateFill(Color::FromFloat(1.0f, 0.0f, 0.0f, 1.0f, HDR_HEADROOM_A));
        auto paintMethod = AceType::DynamicCast<CirclePaintMethod>(pattern->CreateNodePaintMethod());
        ASSERT_NE(paintMethod, nullptr);

        auto [firstContext, firstWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        EXPECT_NE(paintMethod->GetContentDrawFunction(AceType::RawPtr(firstWrapper)), nullptr);
        EXPECT_EQ(firstContext->hdrHeadRoomCallCount_, 1);
        EXPECT_FLOAT_EQ(firstContext->lastHdrHeadRoom_, HDR_HEADROOM_A);

        auto [secondContext, secondWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        EXPECT_NE(paintMethod->GetContentDrawFunction(AceType::RawPtr(secondWrapper)), nullptr);
        EXPECT_EQ(secondContext->hdrHeadRoomCallCount_, 0);
    }
    /**
     * @tc.steps2: When the fill headroom changes, get the content draw function again.
     * @tc.expected: The headroom is re-set to the new headroom.
     */
    {
        auto frameNode = CreateCircleNode();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<CirclePattern>();
        ASSERT_NE(pattern, nullptr);
        auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
        ASSERT_NE(paintProperty, nullptr);
        paintProperty->UpdateFill(Color::FromFloat(1.0f, 0.0f, 0.0f, 1.0f, HDR_HEADROOM_A));
        auto paintMethod = AceType::DynamicCast<CirclePaintMethod>(pattern->CreateNodePaintMethod());
        ASSERT_NE(paintMethod, nullptr);

        auto [firstContext, firstWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        EXPECT_NE(paintMethod->GetContentDrawFunction(AceType::RawPtr(firstWrapper)), nullptr);
        EXPECT_EQ(firstContext->hdrHeadRoomCallCount_, 1);

        paintProperty->UpdateFill(Color::FromFloat(1.0f, 0.2f, 0.4f, 1.0f, HDR_HEADROOM_B));
        auto [secondContext, secondWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        EXPECT_NE(paintMethod->GetContentDrawFunction(AceType::RawPtr(secondWrapper)), nullptr);
        EXPECT_EQ(secondContext->hdrHeadRoomCallCount_, 1);
        EXPECT_FLOAT_EQ(secondContext->lastHdrHeadRoom_, HDR_HEADROOM_B);
    }
}

/**
 * @tc.name: CirclePaintMethodHdrStrokeSequence001
 * @tc.desc: Test the function 'UpdateStrokeHDRColorHeadRoom' of the class 'CirclePaintMethod'
 *           when the stroke headroom stays equal or changes.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, CirclePaintMethodHdrStrokeSequence001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node with an HDR stroke color and get the content draw
     *             function twice with the same stroke.
     * @tc.expected: The headroom is set only once for the equal strokes.
     */
    {
        auto frameNode = CreateCircleNode();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<CirclePattern>();
        ASSERT_NE(pattern, nullptr);
        auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
        ASSERT_NE(paintProperty, nullptr);
        paintProperty->UpdateStroke(Color::FromFloat(1.0f, 0.0f, 0.0f, 1.0f, HDR_STROKE_HEADROOM_A));
        auto paintMethod = AceType::DynamicCast<CirclePaintMethod>(pattern->CreateNodePaintMethod());
        ASSERT_NE(paintMethod, nullptr);

        auto [firstContext, firstWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        EXPECT_NE(paintMethod->GetContentDrawFunction(AceType::RawPtr(firstWrapper)), nullptr);
        EXPECT_EQ(firstContext->hdrHeadRoomCallCount_, 1);
        EXPECT_FLOAT_EQ(firstContext->lastHdrHeadRoom_, HDR_STROKE_HEADROOM_A);

        auto [secondContext, secondWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        EXPECT_NE(paintMethod->GetContentDrawFunction(AceType::RawPtr(secondWrapper)), nullptr);
        EXPECT_EQ(secondContext->hdrHeadRoomCallCount_, 0);
    }
    /**
     * @tc.steps2: When the stroke headroom changes, get the content draw function again.
     * @tc.expected: The headroom is re-set to the new headroom.
     */
    {
        auto frameNode = CreateCircleNode();
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<CirclePattern>();
        ASSERT_NE(pattern, nullptr);
        auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
        ASSERT_NE(paintProperty, nullptr);
        paintProperty->UpdateStroke(Color::FromFloat(1.0f, 0.0f, 0.0f, 1.0f, HDR_STROKE_HEADROOM_A));
        auto paintMethod = AceType::DynamicCast<CirclePaintMethod>(pattern->CreateNodePaintMethod());
        ASSERT_NE(paintMethod, nullptr);

        auto [firstContext, firstWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        EXPECT_NE(paintMethod->GetContentDrawFunction(AceType::RawPtr(firstWrapper)), nullptr);
        EXPECT_EQ(firstContext->hdrHeadRoomCallCount_, 1);

        paintProperty->UpdateStroke(Color::FromFloat(0.2f, 0.4f, 0.8f, 1.0f, HDR_STROKE_HEADROOM_B));
        auto [secondContext, secondWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
        EXPECT_NE(paintMethod->GetContentDrawFunction(AceType::RawPtr(secondWrapper)), nullptr);
        EXPECT_EQ(secondContext->hdrHeadRoomCallCount_, 1);
        EXPECT_FLOAT_EQ(secondContext->lastHdrHeadRoom_, HDR_STROKE_HEADROOM_B);
    }
}

/**
 * @tc.name: CirclePaintMethodForegroundStrategy001
 * @tc.desc: Test the function 'GetContentDrawFunction' of the class 'CirclePaintMethod' when
 *           the INVERT foreground color strategy is set on a BT2020 fill color.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, CirclePaintMethodForegroundStrategy001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node with a BT2020 fill color, set the INVERT
     *             foreground color strategy and call the content draw function.
     * @tc.expected: The pen is attached once with the default stroke attributes and the
     *               brush skips the color4f path because the fill is overridden with
     *               Color::FOREGROUND.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CirclePattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Color fillColor(0xFF445566);
    fillColor.SetColorSpace(ColorSpace::BT2020);
    paintProperty->UpdateFill(fillColor);
    auto paintMethod = AceType::DynamicCast<CirclePaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(paintMethod, nullptr);
    auto [renderContext, paintWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
    renderContext->UpdateForegroundColorStrategy(ForegroundColorStrategy::INVERT);
    ASSERT_TRUE(renderContext->HasForegroundColorStrategy());
    auto contentDraw = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(contentDraw, nullptr);

    Testing::TestingBrush capturedBrush;
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(DoAll(SaveArg<0>(&capturedBrush), ReturnRef(rsCanvas)));
    EXPECT_CALL(rsCanvas, DrawCircle(_, _)).WillOnce(Return());
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillOnce(ReturnRef(rsCanvas));
    contentDraw(rsCanvas);
    EXPECT_EQ(capturedBrush.GetColor4fSetCount(), 0);
}

/**
 * @tc.name: CirclePaintMethodForegroundStrategy002
 * @tc.desc: Test the function 'GetContentDrawFunction' of the class 'CirclePaintMethod' when
 *           no foreground color strategy is set on a BT2020 fill color.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, CirclePaintMethodForegroundStrategy002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node with a BT2020 fill color and no foreground color
     *             strategy and call the content draw function.
     * @tc.expected: The brush uses the color4f path with the REC2020 matrix.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CirclePattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Color fillColor(0xFF445566);
    fillColor.SetColorSpace(ColorSpace::BT2020);
    paintProperty->UpdateFill(fillColor);
    auto paintMethod = AceType::DynamicCast<CirclePaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(paintMethod, nullptr);
    auto [renderContext, paintWrapper] = BuildCirclePaintWrapper(frameNode, SizeF(CONTENT_WIDTH, CONTENT_HEIGHT));
    EXPECT_FALSE(renderContext->HasForegroundColor());
    EXPECT_FALSE(renderContext->HasForegroundColorStrategy());
    auto contentDraw = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(contentDraw, nullptr);

    Testing::TestingBrush capturedBrush;
    Testing::MockCanvas rsCanvas;
    // Default stroke attributes keep SetPen true, so the pen is attached once.
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(DoAll(SaveArg<0>(&capturedBrush), ReturnRef(rsCanvas)));
    EXPECT_CALL(rsCanvas, DrawCircle(_, _)).WillOnce(Return());
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillOnce(ReturnRef(rsCanvas));
    contentDraw(rsCanvas);
    EXPECT_EQ(capturedBrush.GetColor4fSetCount(), 1);
    ASSERT_NE(capturedBrush.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedBrush.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::REC2020);
}

/**
 * @tc.name: CirclePaintMethodRadiusTernary001
 * @tc.desc: Test the function 'GetContentDrawFunction' of the class 'CirclePaintMethod' when
 *           the content size is not square.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, CirclePaintMethodRadiusTernary001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle paint method with a non-square content size.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CirclePattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintMethod = AceType::DynamicCast<CirclePaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(paintMethod, nullptr);
    auto [renderContext, paintWrapper] =
        BuildCirclePaintWrapper(frameNode, SizeF(RADIUS_WIDTH_LARGER, RADIUS_HEIGHT_SMALLER));
    auto contentDraw = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(contentDraw, nullptr);

    /**
     * @tc.steps2: Call the content draw function and capture the circle center and radius.
     * @tc.expected: The radius and the center coordinates are half of the smaller dimension.
     */
    float capturedRadius = 0.0f;
    Testing::TestingPoint capturedCenter;
    Testing::MockCanvas rsCanvas;
    // Default stroke attributes keep SetPen true (shape_painter.cpp L29), pen attached once.
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawCircle(_, _))
        .WillOnce(DoAll(SaveArg<0>(&capturedCenter), SaveArg<1>(&capturedRadius), Return()));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillOnce(ReturnRef(rsCanvas));
    contentDraw(rsCanvas);
    EXPECT_FLOAT_EQ(capturedRadius, RADIUS_EXPECTED);
    EXPECT_FLOAT_EQ(capturedCenter.GetX(), RADIUS_EXPECTED);
    EXPECT_FLOAT_EQ(capturedCenter.GetY(), RADIUS_EXPECTED);
}

/**
 * @tc.name: RectPainterNoStrokeSetPen001
 * @tc.desc: Test the function 'DrawRect' of the class 'RectPainter' when the stroke width is
 *           zero.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, RectPainterNoStrokeSetPen001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a rect node with a fill color and a zero stroke width, then call
     *             the content draw function.
     * @tc.expected: No pen is attached to the canvas.
     */
    auto frameNode = CreateRectNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<RectPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->SetContentSize(SizeF(RECT_WIDTH, RECT_HEIGHT));
    paintProperty->UpdateFill(Color::RED);
    paintProperty->UpdateStrokeWidth(Dimension(0));
    auto paintMethod = AceType::DynamicCast<RectPaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(paintMethod, nullptr);
    auto paintWrapper = AceType::MakeRefPtr<PaintWrapper>(
        frameNode->GetRenderContext(), frameNode->GetGeometryNode()->Clone(), paintProperty);
    auto contentDraw = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(contentDraw, nullptr);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachPen(_)).Times(0);
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).WillOnce(Return());
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillOnce(ReturnRef(rsCanvas));
    contentDraw(rsCanvas);
}

/**
 * @tc.name: RectPainterNoStrokeSetPen002
 * @tc.desc: Test the function 'DrawRect' of the class 'RectPainter' when the stroke width is
 *           positive.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, RectPainterNoStrokeSetPen002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a rect node with a fill color and a positive stroke width, then
     *             call the content draw function.
     * @tc.expected: The pen is attached once.
     */
    auto frameNode = CreateRectNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<RectPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->SetContentSize(SizeF(RECT_WIDTH, RECT_HEIGHT));
    paintProperty->UpdateFill(Color::RED);
    paintProperty->UpdateStroke(Color::BLUE);
    paintProperty->UpdateStrokeWidth(Dimension(2));
    auto paintMethod = AceType::DynamicCast<RectPaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(paintMethod, nullptr);
    auto paintWrapper = AceType::MakeRefPtr<PaintWrapper>(
        frameNode->GetRenderContext(), frameNode->GetGeometryNode()->Clone(), paintProperty);
    auto contentDraw = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(contentDraw, nullptr);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).WillOnce(Return());
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillOnce(ReturnRef(rsCanvas));
    contentDraw(rsCanvas);
}

/**
 * @tc.name: RectPainterRadiusClamp001
 * @tc.desc: Test the function 'DrawRect' of the class 'RectPainter' when the top-left radius
 *           X value is negative.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, RectPainterRadiusClamp001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a rect node with a negative top-left radius X, then call the
     *             content draw function.
     * @tc.expected: The top-left radius X is clamped to the radius Y and the other corners
     *               are zero.
     */
    auto frameNode = CreateRectNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<RectPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->SetContentSize(SizeF(RECT_WIDTH, RECT_HEIGHT));
    paintProperty->UpdateFill(Color::RED);
    paintProperty->UpdateTopLeftRadius(Radius(Dimension(NEG_RADIUS_X), Dimension(POS_RADIUS_Y)));
    auto paintMethod = AceType::DynamicCast<RectPaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(paintMethod, nullptr);
    auto paintWrapper = AceType::MakeRefPtr<PaintWrapper>(
        frameNode->GetRenderContext(), frameNode->GetGeometryNode()->Clone(), paintProperty);
    auto contentDraw = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(contentDraw, nullptr);

    Testing::TestingRoundRect capturedRoundRect;
    Testing::MockCanvas rsCanvas;
    // Default stroke attributes keep SetPen true, so the pen is attached once.
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).WillOnce(DoAll(SaveArg<0>(&capturedRoundRect), Return()));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillOnce(ReturnRef(rsCanvas));
    contentDraw(rsCanvas);
    auto topLeft = capturedRoundRect.GetCornerRadius(Testing::TestingRoundRect::TOP_LEFT_POS);
    EXPECT_FLOAT_EQ(topLeft.GetX(), POS_RADIUS_Y);
    EXPECT_FLOAT_EQ(topLeft.GetY(), POS_RADIUS_Y);
    auto topRight = capturedRoundRect.GetCornerRadius(Testing::TestingRoundRect::TOP_RIGHT_POS);
    EXPECT_FLOAT_EQ(topRight.GetX(), 0.0f);
    EXPECT_FLOAT_EQ(topRight.GetY(), 0.0f);
}

/**
 * @tc.name: RectPainterRadiusClamp002
 * @tc.desc: Test the function 'DrawRect' of the class 'RectPainter' when the top-left radius
 *           Y value is negative.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeContainerRuntimeFamilyTddTestNg, RectPainterRadiusClamp002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a rect node with a negative top-left radius Y, then call the
     *             content draw function.
     * @tc.expected: The top-left radius Y is clamped to the radius X.
     */
    auto frameNode = CreateRectNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<RectPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->SetContentSize(SizeF(RECT_WIDTH, RECT_HEIGHT));
    paintProperty->UpdateFill(Color::RED);
    paintProperty->UpdateTopLeftRadius(Radius(Dimension(POS_RADIUS_X), Dimension(NEG_RADIUS_Y)));
    auto paintMethod = AceType::DynamicCast<RectPaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(paintMethod, nullptr);
    auto paintWrapper = AceType::MakeRefPtr<PaintWrapper>(
        frameNode->GetRenderContext(), frameNode->GetGeometryNode()->Clone(), paintProperty);
    auto contentDraw = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(contentDraw, nullptr);

    Testing::TestingRoundRect capturedRoundRect;
    Testing::MockCanvas rsCanvas;
    // Default stroke attributes keep SetPen true, so the pen is attached once.
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).WillOnce(DoAll(SaveArg<0>(&capturedRoundRect), Return()));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillOnce(ReturnRef(rsCanvas));
    contentDraw(rsCanvas);
    auto topLeft = capturedRoundRect.GetCornerRadius(Testing::TestingRoundRect::TOP_LEFT_POS);
    EXPECT_FLOAT_EQ(topLeft.GetX(), POS_RADIUS_X);
    EXPECT_FLOAT_EQ(topLeft.GetY(), POS_RADIUS_X);
}
} // namespace OHOS::Ace::NG
