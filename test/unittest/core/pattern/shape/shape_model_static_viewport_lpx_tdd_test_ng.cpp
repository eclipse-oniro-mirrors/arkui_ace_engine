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
#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_brush.h"
#include "test/mock/frameworks/core/rosen/testing_color_space.h"
#include "test/mock/frameworks/core/rosen/testing_pen.h"

#include "base/geometry/dimension.h"
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/shape/circle_model_ng.h"
#include "core/components_ng/pattern/shape/circle_pattern.h"
#include "core/components_ng/pattern/shape/shape_container_paint_property.h"
#include "core/components_ng/pattern/shape/shape_container_pattern.h"
#include "core/components_ng/pattern/shape/shape_model_static.h"
#include "core/components_ng/pattern/shape/shape_paint_property.h"
#include "core/components_ng/render/paint_wrapper.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr double VIEWPORT_LEFT_VP = 1.0;
constexpr double VIEWPORT_TOP_VP = 2.0;
constexpr double VIEWPORT_WIDTH_VP = 3.0;
constexpr double VIEWPORT_HEIGHT_VP = 4.0;
constexpr double VIEWPORT_PARTIAL_TOP_VP = 2.5;
constexpr double VIEWPORT_LEFT_LPX = 1.0;
constexpr double VIEWPORT_TOP_LPX = 2.0;
constexpr double VIEWPORT_WIDTH_LPX = 3.0;
constexpr double VIEWPORT_HEIGHT_LPX = 4.0;
constexpr double VIEWPORT_UNREGISTER_LEFT_VP = 5.0;
constexpr double VIEWPORT_UNREGISTER_TOP_VP = 6.0;
constexpr double VIEWPORT_UNREGISTER_WIDTH_VP = 7.0;
constexpr double VIEWPORT_UNREGISTER_HEIGHT_VP = 8.0;
constexpr double STROKE_DASH_OFFSET_LPX_VALUE = 5.0;
constexpr double STROKE_WIDTH_LPX_VALUE = 6.0;
constexpr float CIRCLE_WIDTH = 200.0f;
constexpr float CIRCLE_HEIGHT = 300.0f;
constexpr float STROKE_HEADROOM = 3.0f;
constexpr float FILL_HEADROOM = 2.0f;
constexpr double STROKE_OPACITY_VALUE = 0.5;
constexpr double FILL_OPACITY_VALUE = 0.5;

// Restores the MockContainer api target version even when an ASSERT aborts the case body,
// so no version value leaks into later suites.
class ApiVersionGuard {
public:
    explicit ApiVersionGuard(int32_t targetVersion) : backup_(MockContainer::Current()->GetApiTargetVersion())
    {
        MockContainer::Current()->SetApiTargetVersion(targetVersion);
    }
    ~ApiVersionGuard()
    {
        MockContainer::Current()->SetApiTargetVersion(backup_);
    }
    ApiVersionGuard(const ApiVersionGuard&) = delete;
    ApiVersionGuard& operator=(const ApiVersionGuard&) = delete;

private:
    int32_t backup_ = 0;
};

// Static frontend entry: ShapeModelStatic::CreateFrameNode then FrameNode->GetPattern.
RefPtr<FrameNode> CreateShapeFrameNode()
{
    auto nodeId = ViewStackProcessor::GetInstance()->ClaimNodeId();
    auto frameNode = ShapeModelStatic::CreateFrameNode(nodeId);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

RefPtr<FrameNode> CreateCircleNode()
{
    CircleModelNG().Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

void BuildCircleContentDraw(const RefPtr<FrameNode>& frameNode, Testing::MockCanvas& rsCanvas, bool expectAttachPen,
    Testing::TestingPen* capturedPen = nullptr, Testing::TestingBrush* capturedBrush = nullptr)
{
    auto pattern = frameNode->GetPattern<CirclePattern>();
    ASSERT_NE(pattern, nullptr);
    frameNode->GetGeometryNode()->SetContentSize(SizeF(CIRCLE_WIDTH, CIRCLE_HEIGHT));
    auto paintMethod = pattern->CreateNodePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    auto paintWrapper = AceType::MakeRefPtr<PaintWrapper>(frameNode->GetRenderContext(),
        frameNode->GetGeometryNode()->Clone(), frameNode->GetPaintProperty<ShapePaintProperty>());
    auto contentDraw = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(contentDraw, nullptr);
    if (expectAttachPen) {
        if (capturedPen != nullptr) {
            EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(DoAll(SaveArg<0>(capturedPen), ReturnRef(rsCanvas)));
        } else {
            EXPECT_CALL(rsCanvas, AttachPen(_)).WillOnce(ReturnRef(rsCanvas));
        }
    } else {
        EXPECT_CALL(rsCanvas, AttachPen(_)).Times(0);
    }
    if (capturedBrush != nullptr) {
        EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(DoAll(SaveArg<0>(capturedBrush), ReturnRef(rsCanvas)));
    } else {
        EXPECT_CALL(rsCanvas, AttachBrush(_)).WillOnce(ReturnRef(rsCanvas));
    }
    EXPECT_CALL(rsCanvas, DrawCircle(_, _)).WillOnce(Return());
    EXPECT_CALL(rsCanvas, DetachPen()).WillOnce(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillOnce(ReturnRef(rsCanvas));
    contentDraw(rsCanvas);
}
} // namespace

class ShapeModelStaticViewportLpxTddTestNg : public testing::Test {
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
 * @tc.name: ShapeModelStaticInitBoxApiFourteen001
 * @tc.desc: Test the function 'InitBox' of the class 'ShapeModelStatic' when the api target
 *           version is fourteen.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, ShapeModelStaticInitBoxApiFourteen001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the container with api version fourteen and a shape frame node.
     * @tc.expected: All pointer is non-null and the PixelMapInfo is not set.
     */
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    ApiVersionGuard apiGuard(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));

    auto frameNode = CreateShapeFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    ASSERT_FALSE(paintProperty->HasPixelMapInfo());

    /**
     * @tc.steps2: Call the function InitBox with a mock pixel map.
     * @tc.expected: The PixelMapInfo is updated with the pixel map.
     */
    auto mockPixelMap = AceType::MakeRefPtr<NiceMock<MockPixelMap>>();
    ShapeModelStatic::InitBox(AceType::RawPtr(frameNode), mockPixelMap);

    EXPECT_TRUE(paintProperty->HasPixelMapInfo());
    EXPECT_EQ(AceType::RawPtr(paintProperty->GetPixelMapInfoValue().GetPixmap()), AceType::RawPtr(mockPixelMap));
}

/**
 * @tc.name: ShapeModelStaticSetViewPortBattery001
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelStatic' with full VP
 *           values, nullopt and partial input.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, ShapeModelStaticSetViewPortBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null and no viewBox is set.
     */
    auto frameNode = CreateShapeFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    EXPECT_FALSE(paintProperty->HasShapeViewBox());
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 0u);

    /**
     * @tc.steps2: When all dimensions use the VP unit, call the function SetViewPort.
     * @tc.expected: The viewBox round-trips the values and no LPX attribute is registered.
     */
    ShapeModelStatic::SetViewPort(AceType::RawPtr(frameNode), Dimension(VIEWPORT_LEFT_VP, DimensionUnit::VP),
        Dimension(VIEWPORT_TOP_VP, DimensionUnit::VP), Dimension(VIEWPORT_WIDTH_VP, DimensionUnit::VP),
        Dimension(VIEWPORT_HEIGHT_VP, DimensionUnit::VP));
    ASSERT_TRUE(paintProperty->HasShapeViewBox());
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Left().Value(), VIEWPORT_LEFT_VP);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Top().Value(), VIEWPORT_TOP_VP);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Width().Value(), VIEWPORT_WIDTH_VP);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Height().Value(), VIEWPORT_HEIGHT_VP);
    EXPECT_FALSE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_LEFT) > 0);
    EXPECT_FALSE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP) > 0);
    EXPECT_FALSE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH) > 0);
    EXPECT_FALSE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_HEIGHT) > 0);

    /**
     * @tc.steps3: When all arguments are nullopt, call the function SetViewPort.
     * @tc.expected: The viewBox is reset.
     */
    ShapeModelStatic::SetViewPort(AceType::RawPtr(frameNode), std::nullopt, std::nullopt, std::nullopt, std::nullopt);
    EXPECT_FALSE(paintProperty->HasShapeViewBox());

    /**
     * @tc.steps4: When only the top dimension is set, call the function SetViewPort.
     * @tc.expected: The viewBox uses the given top and zero defaults for the others.
     */
    ShapeModelStatic::SetViewPort(AceType::RawPtr(frameNode), std::nullopt,
        Dimension(VIEWPORT_PARTIAL_TOP_VP, DimensionUnit::VP), std::nullopt, std::nullopt);
    ASSERT_TRUE(paintProperty->HasShapeViewBox());
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Left().Value(), 0.0);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Top().Value(), VIEWPORT_PARTIAL_TOP_VP);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Width().Value(), 0.0);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Height().Value(), 0.0);
}

/**
 * @tc.name: ShapeModelStaticSetViewPortBattery002
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelStatic' with LPX units
 *           and VP units on unregistration.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, ShapeModelStaticSetViewPortBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null and no viewBox is set.
     */
    auto frameNode = CreateShapeFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    EXPECT_FALSE(paintProperty->HasShapeViewBox());
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 0u);

    /**
     * @tc.steps2: When all dimensions use the LPX unit, call the function SetViewPort.
     * @tc.expected: The viewBox round-trips the LPX values and all LPX attributes are
     *               registered.
     */
    ShapeModelStatic::SetViewPort(AceType::RawPtr(frameNode), Dimension(VIEWPORT_LEFT_LPX, DimensionUnit::LPX),
        Dimension(VIEWPORT_TOP_LPX, DimensionUnit::LPX), Dimension(VIEWPORT_WIDTH_LPX, DimensionUnit::LPX),
        Dimension(VIEWPORT_HEIGHT_LPX, DimensionUnit::LPX));
    ASSERT_TRUE(paintProperty->HasShapeViewBox());
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Left().Value(), VIEWPORT_LEFT_LPX);
    EXPECT_EQ(paintProperty->GetShapeViewBoxValue().Left().Unit(), DimensionUnit::LPX);
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_LEFT) > 0);
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP) > 0);
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH) > 0);
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_HEIGHT) > 0);

    /**
     * @tc.steps3: When all dimensions use the VP unit again, call the function SetViewPort.
     * @tc.expected: The viewBox uses the VP values and the LPX attributes are unregistered.
     */
    ShapeModelStatic::SetViewPort(AceType::RawPtr(frameNode), Dimension(VIEWPORT_UNREGISTER_LEFT_VP, DimensionUnit::VP),
        Dimension(VIEWPORT_UNREGISTER_TOP_VP, DimensionUnit::VP),
        Dimension(VIEWPORT_UNREGISTER_WIDTH_VP, DimensionUnit::VP),
        Dimension(VIEWPORT_UNREGISTER_HEIGHT_VP, DimensionUnit::VP));
    ASSERT_TRUE(paintProperty->HasShapeViewBox());
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Left().Value(), VIEWPORT_UNREGISTER_LEFT_VP);
    EXPECT_EQ(paintProperty->GetShapeViewBoxValue().Left().Unit(), DimensionUnit::VP);
    EXPECT_FALSE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_LEFT) > 0);
    EXPECT_FALSE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_TOP) > 0);
    EXPECT_FALSE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_WIDTH) > 0);
    EXPECT_FALSE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_HEIGHT) > 0);
}

/**
 * @tc.name: ShapeModelStaticSetStrokeDashOffsetLpx001
 * @tc.desc: Test the function 'SetStrokeDashOffset' of the class 'ShapeModelStatic' with an
 *           LPX unit dimension.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, ShapeModelStaticSetStrokeDashOffsetLpx001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null and the property is not set.
     */
    auto frameNode = CreateShapeFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    ASSERT_FALSE(paintProperty->HasStrokeDashOffset());

    /**
     * @tc.steps2: When the dimension uses the LPX unit, call the function
     *             SetStrokeDashOffset.
     * @tc.expected: The value and unit are stored and the LPX attribute is registered.
     */
    ShapeModelStatic::SetStrokeDashOffset(
        AceType::RawPtr(frameNode), Dimension(STROKE_DASH_OFFSET_LPX_VALUE, DimensionUnit::LPX));

    EXPECT_TRUE(paintProperty->HasStrokeDashOffset());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeDashOffsetValue().Value(), STROKE_DASH_OFFSET_LPX_VALUE);
    EXPECT_EQ(paintProperty->GetStrokeDashOffsetValue().Unit(), DimensionUnit::LPX);
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_STROKE_DASH_OFFSET) > 0);
}

/**
 * @tc.name: ShapeModelStaticSetStrokeWidthLpx001
 * @tc.desc: Test the function 'SetStrokeWidth' of the class 'ShapeModelStatic' with an LPX
 *           unit dimension.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, ShapeModelStaticSetStrokeWidthLpx001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null and the property is not set.
     */
    auto frameNode = CreateShapeFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    ASSERT_FALSE(paintProperty->HasStrokeWidth());

    /**
     * @tc.steps2: When the dimension uses the LPX unit, call the function SetStrokeWidth.
     * @tc.expected: The value and unit are stored and the LPX attribute is registered.
     */
    ShapeModelStatic::SetStrokeWidth(AceType::RawPtr(frameNode), Dimension(STROKE_WIDTH_LPX_VALUE, DimensionUnit::LPX));

    EXPECT_TRUE(paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_LPX_VALUE);
    EXPECT_EQ(paintProperty->GetStrokeWidthValue().Unit(), DimensionUnit::LPX);
    EXPECT_TRUE(frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_STROKE_WIDTH) > 0);
}

/**
 * @tc.name: CirclePainterDrawStrokeDisplayP3Guard001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a DISPLAY_P3
 *           stroke color without headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, CirclePainterDrawStrokeDisplayP3Guard001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the stroke color with the DISPLAY_P3
     *             color space.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Color strokeColor(0xFF112233);
    strokeColor.SetColorSpace(ColorSpace::DISPLAY_P3);
    paintProperty->UpdateStroke(strokeColor);

    Testing::TestingPen capturedPen;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, &capturedPen);
    /**
     * @tc.steps2: When the stroke color uses the DISPLAY_P3 color space, call the content
     *             draw function.
     * @tc.expected: The pen color uses the SetColor path with the DCIP3 matrix and the
     *               normalized color components.
     */
    EXPECT_EQ(capturedPen.GetUIColorSetCount(), 0);
    ASSERT_EQ(capturedPen.GetColor4fSetCount(), 1);
    ASSERT_NE(capturedPen.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::DCIP3);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().redF_, strokeColor.GetRed() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().greenF_, strokeColor.GetGreen() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().blueF_, strokeColor.GetBlue() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().alphaF_, strokeColor.GetAlpha() / 255.0f);
}

/**
 * @tc.name: CirclePainterDrawStrokeHeadroomGuard001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a stroke color
 *           with headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, CirclePainterDrawStrokeHeadroomGuard001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the stroke color with headroom and the
     *             stroke opacity.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateStroke(Color::FromFloat(1.0, 0.0, 0.0, 1.0, STROKE_HEADROOM));
    paintProperty->UpdateStrokeOpacity(STROKE_OPACITY_VALUE);

    Testing::TestingPen capturedPen;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, &capturedPen);
    /**
     * @tc.steps2: When the stroke color has headroom, call the content draw function.
     * @tc.expected: The pen color uses the SetUIColor path with the SRGB matrix, the stroke
     *               opacity and the headroom.
     */
    EXPECT_EQ(capturedPen.GetColor4fSetCount(), 0);
    ASSERT_EQ(capturedPen.GetUIColorSetCount(), 1);
    ASSERT_NE(capturedPen.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::SRGB);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetRed(), 1.0 * STROKE_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetGreen(), 0.0);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetBlue(), 0.0);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetAlpha(), 1.0 * STROKE_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedPen.GetLastUIColor().GetHeadRoom(), STROKE_HEADROOM);
}

/**
 * @tc.name: CirclePainterDrawStrokeBt2020Guard001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a BT2020 stroke
 *           color without headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, CirclePainterDrawStrokeBt2020Guard001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the stroke color with the BT2020 color
     *             space.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Color strokeColor(0xFF112233);
    strokeColor.SetColorSpace(ColorSpace::BT2020);
    paintProperty->UpdateStroke(strokeColor);

    Testing::TestingPen capturedPen;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, &capturedPen);
    /**
     * @tc.steps2: When the stroke color uses the BT2020 color space without headroom, call
     *             the content draw function.
     * @tc.expected: The pen color uses the SetColor path with the REC2020 matrix and the
     *               normalized color components.
     */
    EXPECT_EQ(capturedPen.GetUIColorSetCount(), 0);
    ASSERT_EQ(capturedPen.GetColor4fSetCount(), 1);
    ASSERT_NE(capturedPen.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedPen.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::REC2020);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().redF_, strokeColor.GetRed() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().greenF_, strokeColor.GetGreen() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().blueF_, strokeColor.GetBlue() / 255.0f);
    EXPECT_FLOAT_EQ(capturedPen.GetLastColor4f().alphaF_, strokeColor.GetAlpha() / 255.0f);
}

/**
 * @tc.name: CirclePainterDrawFillBt2020Guard001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a BT2020 fill
 *           color without headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, CirclePainterDrawFillBt2020Guard001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the fill color with the BT2020 color
     *             space and the fill opacity.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Color fillColor(0xFF445566);
    fillColor.SetColorSpace(ColorSpace::BT2020);
    paintProperty->UpdateFill(fillColor);
    paintProperty->UpdateFillOpacity(FILL_OPACITY_VALUE);

    Testing::TestingBrush capturedBrush;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, nullptr, &capturedBrush);
    /**
     * @tc.steps2: When the fill color uses the BT2020 color space without headroom, call the
     *             content draw function.
     * @tc.expected: The brush color uses the SetColor path with the REC2020 matrix and the
     *               fill opacity.
     */
    EXPECT_EQ(capturedBrush.GetUIColorSetCount(), 0);
    ASSERT_EQ(capturedBrush.GetColor4fSetCount(), 1);
    ASSERT_NE(capturedBrush.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedBrush.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedBrush.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::REC2020);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastColor4f().redF_, fillColor.GetRed() / 255.0 * FILL_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastColor4f().greenF_, fillColor.GetGreen() / 255.0 * FILL_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastColor4f().blueF_, fillColor.GetBlue() / 255.0 * FILL_OPACITY_VALUE);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastColor4f().alphaF_, fillColor.GetAlpha() / 255.0 * FILL_OPACITY_VALUE);
}

/**
 * @tc.name: CirclePainterDrawFillHeadroomGuard001
 * @tc.desc: Test the function 'DrawCircle' of the class 'CirclePainter' with a fill color
 *           with headroom.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticViewportLpxTddTestNg, CirclePainterDrawFillHeadroomGuard001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node and update the fill color with headroom.
     * @tc.expected: All pointer is non-null.
     */
    auto frameNode = CreateCircleNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapePaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateFill(Color::FromFloat(0.8, 0.6, 0.4, 1.0, FILL_HEADROOM));

    Testing::TestingBrush capturedBrush;
    Testing::MockCanvas rsCanvas;
    BuildCircleContentDraw(frameNode, rsCanvas, true, nullptr, &capturedBrush);
    /**
     * @tc.steps2: When the fill color has headroom, call the content draw function.
     * @tc.expected: The brush color uses the SetUIColor path with the SRGB matrix and the
     *               headroom.
     */
    EXPECT_EQ(capturedBrush.GetColor4fSetCount(), 0);
    ASSERT_EQ(capturedBrush.GetUIColorSetCount(), 1);
    ASSERT_NE(capturedBrush.GetLastColorSpace(), nullptr);
    EXPECT_EQ(capturedBrush.GetLastColorSpace()->GetTransferFuncType(), Testing::TestingCMSTransferFuncType::SRGB);
    EXPECT_EQ(capturedBrush.GetLastColorSpace()->GetMatrixType(), Testing::TestingCMSMatrixType::SRGB);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetRed(), 0.8);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetGreen(), 0.6);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetBlue(), 0.4);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetAlpha(), 1.0);
    EXPECT_FLOAT_EQ(capturedBrush.GetLastUIColor().GetHeadRoom(), FILL_HEADROOM);
}
} // namespace OHOS::Ace::NG
