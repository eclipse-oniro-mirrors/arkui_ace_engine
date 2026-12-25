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

#include "gtest/gtest.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_resource_adapter_v2.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/dimension.h"
#include "base/geometry/ng/rect_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/common/container.h"
#include "core/common/resource/resource_object.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/shape/circle_model_ng.h"
#include "core/components_ng/pattern/shape/circle_paint_method.h"
#include "core/components_ng/pattern/shape/circle_pattern.h"
#include "core/components_ng/pattern/shape/path_layout_algorithm.h"
#include "core/components_ng/pattern/shape/path_model_ng.h"
#include "core/components_ng/pattern/shape/path_paint_property.h"
#include "core/components_ng/pattern/shape/path_pattern.h"
#include "core/components_ng/pattern/shape/shape_container_paint_property.h"
#include "core/components_ng/pattern/shape/shape_container_pattern.h"
#include "core/components_ng/pattern/shape/shape_model_ng.h"
#include "core/components_ng/pattern/shape/shape_model_static.h"
#include "core/components_ng/pattern/shape/shape_overlay_modifier.h"
#include "core/components_ng/pattern/shape/shape_paint_property.h"
#include "core/components_ng/pattern/shape/shape_pattern.h"
#include "core/components_ng/property/layout_constraint.h"
#include "core/components_ng/render/paint_wrapper.h"
#include "core/components_v2/inspector/inspector_constants.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t ID_VIEWPORT_LEFT = 2201;
constexpr int32_t ID_VIEWPORT_TOP = 2202;
constexpr int32_t ID_VIEWPORT_WIDTH = 2203;
constexpr int32_t ID_VIEWPORT_HEIGHT = 2204;
constexpr int32_t ID_DASH_ARRAY = 2205;
constexpr int32_t MESH_COLUMN_TEST = 3;
constexpr int32_t MESH_ROW_TEST = 2;
constexpr int32_t LINE_CAP_TEST_VALUE = 2;
constexpr int32_t LINE_JOIN_TEST_VALUE = 1;
constexpr int32_t LINE_CAP_DEFAULT = 0;
constexpr int32_t LINE_JOIN_DEFAULT = 0;
constexpr double STROKE_DASH_OFFSET_TEST = 4.25;
constexpr double STROKE_WIDTH_TEST = 3.75;
constexpr double STROKE_MITER_LIMIT_TEST = 5.25;
constexpr double FILL_OPACITY_TEST = 0.42;
constexpr double STROKE_OPACITY_TEST = 0.57;
constexpr double MITER_LIMIT_DEFAULT = 4.0;
constexpr double OPACITY_DEFAULT = 1.0;
constexpr double PRESET_VIEWBOX_LEFT = 11.0;
constexpr double PRESET_VIEWBOX_TOP = 12.0;
constexpr double PRESET_VIEWBOX_WIDTH = 13.0;
constexpr double PRESET_VIEWBOX_HEIGHT = 14.0;
constexpr double MOCK_VIEWPORT_LEFT = 31.0;
constexpr double MOCK_VIEWPORT_TOP = 32.0;
constexpr double MOCK_VIEWPORT_WIDTH = 33.0;
constexpr double MOCK_VIEWPORT_HEIGHT = 34.0;
constexpr double PRESET_DASH_FIRST = 5.25;
constexpr double PRESET_DASH_SECOND = 6.75;
constexpr double MOCK_DASH_VALUE = 8.5;
constexpr double ANCESTOR_STROKE_WIDTH_PX = 10.0;
constexpr double OVERLAY_STROKE_WIDTH_PX = 4.0;
constexpr float OVERLAY_CONTENT_WIDTH = 100.0f;
constexpr float OVERLAY_CONTENT_HEIGHT = 50.0f;
constexpr float OVERLAY_CONTENT_OFFSET_X = 1.0f;
constexpr float OVERLAY_CONTENT_OFFSET_Y = 2.0f;
const Color STROKE_TEST_COLOR = Color(0xFF44AA66);
const std::vector<float> BITMAP_MESH_TEST = { 1.5f, 2.5f, 3.5f, 4.5f, 5.5f, 6.5f };

// Restores g_isConfigChangePerform on scope exit; the contrast sub-blocks below need it true
// while the early-exit targets need the default false.
class ConfigChangePerformGuard {
public:
    explicit ConfigChangePerformGuard(bool enabled) : backup_(g_isConfigChangePerform)
    {
        g_isConfigChangePerform = enabled;
    }
    ~ConfigChangePerformGuard()
    {
        g_isConfigChangePerform = backup_;
    }
    ConfigChangePerformGuard(const ConfigChangePerformGuard&) = delete;
    ConfigChangePerformGuard& operator=(const ConfigChangePerformGuard&) = delete;

private:
    bool backup_ = false;
};

// GetPaintPropertyPtr goes through the CastComponentPtr static_cast fast path without a
// runtime type check, so the generic paint property of a bare Column node would be
// mis-cast non-null; nulling it keeps the setters a safe no-op on the Column node.
RefPtr<FrameNode> CreateColumnFrameNode()
{
    auto nodeId = ViewStackProcessor::GetInstance()->ClaimNodeId();
    auto frameNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, nodeId, AceType::MakeRefPtr<NG::Pattern>());
    EXPECT_NE(frameNode, nullptr);
    if (frameNode) {
        frameNode->paintProperty_ = nullptr;
    }
    return frameNode;
}

// Circle node carries the plain ShapePaintProperty.
struct CircleNodeBundle {
    RefPtr<FrameNode> frameNode;
    RefPtr<ShapePaintProperty> paintProperty;
};

CircleNodeBundle CreateCircleNodeBundle()
{
    CircleNodeBundle bundle;
    CircleModelNG().Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    bundle.frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(bundle.frameNode, nullptr);
    if (bundle.frameNode) {
        bundle.paintProperty = bundle.frameNode->GetPaintProperty<ShapePaintProperty>();
    }
    EXPECT_NE(bundle.paintProperty, nullptr);
    return bundle;
}

// Shape container node carries ShapeContainerPaintProperty, a ShapePaintProperty subclass,
// and hosts the SetViewPort and SetStrokeDashArray resource object registration.
struct ShapeContainerNodeBundle {
    RefPtr<FrameNode> frameNode;
    RefPtr<ShapeContainerPattern> pattern;
    RefPtr<ShapeContainerPaintProperty> paintProperty;
};

ShapeContainerNodeBundle CreateShapeContainerNodeBundle()
{
    ShapeContainerNodeBundle bundle;
    ShapeModelNG().Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    bundle.frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(bundle.frameNode, nullptr);
    if (bundle.frameNode) {
        bundle.pattern = bundle.frameNode->GetPattern<ShapeContainerPattern>();
        bundle.paintProperty = bundle.frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    }
    EXPECT_NE(bundle.pattern, nullptr);
    EXPECT_NE(bundle.paintProperty, nullptr);
    return bundle;
}

RefPtr<ResourceObject> CreateFloatResObj(int32_t resId)
{
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::FLOAT), params, "", "", Container::CurrentIdSafely());
}

ShapeViewBox MakePresetViewBox()
{
    ShapeViewBox viewBox;
    viewBox.SetLeft(Dimension(PRESET_VIEWBOX_LEFT));
    viewBox.SetTop(Dimension(PRESET_VIEWBOX_TOP));
    viewBox.SetWidth(Dimension(PRESET_VIEWBOX_WIDTH));
    viewBox.SetHeight(Dimension(PRESET_VIEWBOX_HEIGHT));
    return viewBox;
}
} // namespace

class ShapeModelColumnAncestorFamilyTddTestNg : public testing::Test {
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
 * @tc.name: ShapeModelNgViewStackBitmapMeshColumnCastNull001
 * @tc.desc: Test the function 'SetBitmapMesh' of the class 'ShapeModelNG' on a shape container
 *           node and a Column node with a nulled paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelColumnAncestorFamilyTddTestNg, ShapeModelNgViewStackBitmapMeshColumnCastNull001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a shape container on the ViewStack and call the function
     *             SetBitmapMesh.
     * @tc.expected: All pointer is non-null and the ImageMesh is written.
     */
    ShapeModelNG shapeModel;
    shapeModel.Create();
    shapeModel.SetBitmapMesh(BITMAP_MESH_TEST, MESH_COLUMN_TEST, MESH_ROW_TEST);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    EXPECT_TRUE(paintProperty->HasImageMesh());
    EXPECT_EQ(paintProperty->GetImageMeshValue().GetColumn(), MESH_COLUMN_TEST);
    EXPECT_EQ(paintProperty->GetImageMeshValue().GetRow(), MESH_ROW_TEST);
    EXPECT_EQ(paintProperty->GetImageMeshValue().GetMesh(), BITMAP_MESH_TEST);

    /**
     * @tc.steps2: When the main frame node is a Column node with a nulled paint property,
     *             call the function SetBitmapMesh.
     * @tc.expected: The paint property pointer stays null without crash.
     */
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);
    ViewStackProcessor::GetInstance()->Push(columnFrameNode);
    ShapeModelNG().SetBitmapMesh(BITMAP_MESH_TEST, MESH_COLUMN_TEST, MESH_ROW_TEST);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapeContainerPaintProperty>(), nullptr);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ShapeModelNgResobjGuardEarlyExit001
 * @tc.desc: Test the function 'SetViewPort' of the class 'ShapeModelNG' with resource objects
 *           when ConfigChangePerform is false or true.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelColumnAncestorFamilyTddTestNg, ShapeModelNgResobjGuardEarlyExit001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data, the preset viewBox dimensions and the
     *             viewport resource objects.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_VIEWPORT_LEFT, Dimension(MOCK_VIEWPORT_LEFT));
    AddMockResourceData(ID_VIEWPORT_TOP, Dimension(MOCK_VIEWPORT_TOP));
    AddMockResourceData(ID_VIEWPORT_WIDTH, Dimension(MOCK_VIEWPORT_WIDTH));
    AddMockResourceData(ID_VIEWPORT_HEIGHT, Dimension(MOCK_VIEWPORT_HEIGHT));

    std::vector<Dimension> fourDims = { Dimension(PRESET_VIEWBOX_LEFT), Dimension(PRESET_VIEWBOX_TOP),
        Dimension(PRESET_VIEWBOX_WIDTH), Dimension(PRESET_VIEWBOX_HEIGHT) };
    std::vector<RefPtr<ResourceObject>> fourResObjs = { CreateFloatResObj(ID_VIEWPORT_LEFT),
        CreateFloatResObj(ID_VIEWPORT_TOP), CreateFloatResObj(ID_VIEWPORT_WIDTH),
        CreateFloatResObj(ID_VIEWPORT_HEIGHT) };

    /**
     * @tc.steps2: When ConfigChangePerform is false, call the function SetViewPort with the
     *             preset viewBox.
     * @tc.expected: No resource object is registered and the preset viewBox is kept.
     */
    ASSERT_FALSE(g_isConfigChangePerform);
    {
        auto bundle = CreateShapeContainerNodeBundle();
        ASSERT_NE(bundle.paintProperty, nullptr);
        bundle.paintProperty->UpdateShapeViewBox(MakePresetViewBox());
        ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), fourDims, fourResObjs);
        EXPECT_EQ(bundle.pattern->resourceMgr_, nullptr);
        EXPECT_TRUE(bundle.paintProperty->HasShapeViewBox());
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Left().Value(), PRESET_VIEWBOX_LEFT);
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Height().Value(), PRESET_VIEWBOX_HEIGHT);
    }
    /**
     * @tc.steps3: When ConfigChangePerform is true, call the function SetViewPort and reload
     *             the resources.
     * @tc.expected: The viewBox is updated from the mock resources.
     */
    {
        ConfigChangePerformGuard performGuard(true);
        auto bundle = CreateShapeContainerNodeBundle();
        ASSERT_NE(bundle.paintProperty, nullptr);
        ShapeModelNG::SetViewPort(AceType::RawPtr(bundle.frameNode), fourDims, fourResObjs);
        ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
        bundle.pattern->resourceMgr_->ReloadResources();
        EXPECT_TRUE(bundle.paintProperty->HasShapeViewBox());
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Left().Value(), MOCK_VIEWPORT_LEFT);
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Top().Value(), MOCK_VIEWPORT_TOP);
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Width().Value(), MOCK_VIEWPORT_WIDTH);
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetShapeViewBoxValue().Height().Value(), MOCK_VIEWPORT_HEIGHT);
    }
}

/**
 * @tc.name: ShapeModelNgResobjGuardEarlyExit002
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeModelNG' with resource
 *           objects when ConfigChangePerform is false or true.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelColumnAncestorFamilyTddTestNg, ShapeModelNgResobjGuardEarlyExit002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data, the preset dash segments and the dash
     *             resource objects.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DASH_ARRAY, Dimension(MOCK_DASH_VALUE));
    std::vector<Ace::Dimension> dashSegments = { Dimension(PRESET_DASH_FIRST), Dimension(PRESET_DASH_SECOND) };
    std::vector<RefPtr<ResourceObject>> dashResObjs = { CreateFloatResObj(ID_DASH_ARRAY),
        CreateFloatResObj(ID_DASH_ARRAY) };

    /**
     * @tc.steps2: When ConfigChangePerform is false, call the function SetStrokeDashArray
     *             with the preset dash segments.
     * @tc.expected: No resource object is registered and the preset dash array is kept.
     */
    {
        ASSERT_FALSE(g_isConfigChangePerform);
        auto bundle = CreateShapeContainerNodeBundle();
        ASSERT_NE(bundle.paintProperty, nullptr);
        bundle.paintProperty->UpdateStrokeDashArray(dashSegments);
        ShapeModelNG::SetStrokeDashArray(AceType::RawPtr(bundle.frameNode), dashSegments, dashResObjs);
        EXPECT_EQ(bundle.pattern->resourceMgr_, nullptr);
        EXPECT_EQ(bundle.paintProperty->GetStrokeDashArrayValue().size(), 2u);
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), PRESET_DASH_FIRST);
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[1].Value(), PRESET_DASH_SECOND);
    }
    /**
     * @tc.steps3: When ConfigChangePerform is true, call the function SetStrokeDashArray and
     *             reload the resources.
     * @tc.expected: The preset dash segments are overwritten with the mock values.
     */
    {
        ConfigChangePerformGuard performGuard(true);
        auto bundle = CreateShapeContainerNodeBundle();
        ASSERT_NE(bundle.paintProperty, nullptr);
        bundle.paintProperty->UpdateStrokeDashArray(dashSegments);
        ShapeModelNG::SetStrokeDashArray(AceType::RawPtr(bundle.frameNode), dashSegments, dashResObjs);
        ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
        bundle.pattern->resourceMgr_->ReloadResources();
        EXPECT_EQ(bundle.paintProperty->GetStrokeDashArrayValue().size(), 2u);
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), MOCK_DASH_VALUE);
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[1].Value(), MOCK_DASH_VALUE);
    }
}

/**
 * @tc.name: ShapeModelStaticResetColumnCastNullBattery001
 * @tc.desc: Test the functions 'SetStroke/SetStrokeDashOffset/SetStrokeLineCap/SetStrokeLineJoin'
 *           of the class 'ShapeModelStatic' with value and nullopt arguments.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelColumnAncestorFamilyTddTestNg, ShapeModelStaticResetColumnCastNullBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle shape node bundle and a Column node with a nulled paint
     *             property.
     * @tc.expected: All pointer is non-null.
     */
    auto shapeBundle = CreateCircleNodeBundle();
    ASSERT_NE(shapeBundle.frameNode, nullptr);
    ASSERT_NE(shapeBundle.paintProperty, nullptr);
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);

    /**
     * @tc.steps2: Set the stroke color with the function SetStroke, reset it with nullopt
     *             and call the reset on the Column node.
     * @tc.expected: The stroke is written and then cleared on the shape node and the Column
     *               node paint property pointer stays null.
     */
    ShapeModelStatic::SetStroke(AceType::RawPtr(shapeBundle.frameNode), STROKE_TEST_COLOR);
    EXPECT_EQ(shapeBundle.paintProperty->GetStrokeValue(Color::TRANSPARENT), STROKE_TEST_COLOR);
    ShapeModelStatic::SetStroke(AceType::RawPtr(shapeBundle.frameNode), std::nullopt);
    EXPECT_FALSE(shapeBundle.paintProperty->HasStroke());
    ShapeModelStatic::SetStroke(AceType::RawPtr(columnFrameNode), std::nullopt);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps3: Set the stroke dash offset with the function SetStrokeDashOffset, reset it
     *             with nullopt and call the reset on the Column node.
     * @tc.expected: The property is written, the nullopt reset keeps it set with the default
     *               0.0 vp value and the Column node paint property pointer stays null.
     */
    ShapeModelStatic::SetStrokeDashOffset(AceType::RawPtr(shapeBundle.frameNode), Dimension(STROKE_DASH_OFFSET_TEST));
    EXPECT_TRUE(shapeBundle.paintProperty->HasStrokeDashOffset());
    EXPECT_DOUBLE_EQ(shapeBundle.paintProperty->GetStrokeDashOffsetValue().Value(), STROKE_DASH_OFFSET_TEST);
    ShapeModelStatic::SetStrokeDashOffset(AceType::RawPtr(shapeBundle.frameNode), std::nullopt);
    EXPECT_FALSE(shapeBundle.paintProperty->HasStrokeDashOffset());
    ShapeModelStatic::SetStrokeDashOffset(AceType::RawPtr(columnFrameNode), std::nullopt);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps4: Set the stroke line cap with the function SetStrokeLineCap, reset it with
     *             nullopt and call the reset on the Column node.
     * @tc.expected: The property is written and then cleared on the shape node and the Column
     *               node paint property pointer stays null.
     */
    ShapeModelStatic::SetStrokeLineCap(AceType::RawPtr(shapeBundle.frameNode), LINE_CAP_TEST_VALUE);
    EXPECT_EQ(shapeBundle.paintProperty->GetStrokeLineCapValue(LINE_CAP_DEFAULT), LINE_CAP_TEST_VALUE);
    ShapeModelStatic::SetStrokeLineCap(AceType::RawPtr(shapeBundle.frameNode), std::nullopt);
    EXPECT_FALSE(shapeBundle.paintProperty->HasStrokeLineCap());
    ShapeModelStatic::SetStrokeLineCap(AceType::RawPtr(columnFrameNode), std::nullopt);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps5: Set the stroke line join with the function SetStrokeLineJoin, reset it with
     *             nullopt and call the reset on the Column node.
     * @tc.expected: The property is written and then cleared on the shape node and the Column
     *               node paint property pointer stays null.
     */
    ShapeModelStatic::SetStrokeLineJoin(AceType::RawPtr(shapeBundle.frameNode), LINE_JOIN_TEST_VALUE);
    EXPECT_EQ(shapeBundle.paintProperty->GetStrokeLineJoinValue(LINE_JOIN_DEFAULT), LINE_JOIN_TEST_VALUE);
    ShapeModelStatic::SetStrokeLineJoin(AceType::RawPtr(shapeBundle.frameNode), std::nullopt);
    EXPECT_FALSE(shapeBundle.paintProperty->HasStrokeLineJoin());
    ShapeModelStatic::SetStrokeLineJoin(AceType::RawPtr(columnFrameNode), std::nullopt);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
}

/**
 * @tc.name: ShapeModelStaticResetColumnCastNullBattery002
 * @tc.desc: Test the functions 'SetStrokeMiterLimit/SetFillOpacity/SetStrokeOpacity/
 *           SetStrokeWidth' of the class 'ShapeModelStatic' with value and nullopt arguments.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelColumnAncestorFamilyTddTestNg, ShapeModelStaticResetColumnCastNullBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle shape node bundle and a Column node with a nulled paint
     *             property.
     * @tc.expected: All pointer is non-null.
     */
    auto shapeBundle = CreateCircleNodeBundle();
    ASSERT_NE(shapeBundle.frameNode, nullptr);
    ASSERT_NE(shapeBundle.paintProperty, nullptr);
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);

    /**
     * @tc.steps2: Set the stroke miter limit with the function SetStrokeMiterLimit, reset it
     *             with nullopt and call the reset on the Column node.
     * @tc.expected: The property is written and then cleared on the shape node and the Column
     *               node paint property pointer stays null.
     */
    ShapeModelStatic::SetStrokeMiterLimit(AceType::RawPtr(shapeBundle.frameNode), STROKE_MITER_LIMIT_TEST);
    EXPECT_DOUBLE_EQ(shapeBundle.paintProperty->GetStrokeMiterLimitValue(MITER_LIMIT_DEFAULT), STROKE_MITER_LIMIT_TEST);
    ShapeModelStatic::SetStrokeMiterLimit(AceType::RawPtr(shapeBundle.frameNode), std::nullopt);
    EXPECT_FALSE(shapeBundle.paintProperty->HasStrokeMiterLimit());
    ShapeModelStatic::SetStrokeMiterLimit(AceType::RawPtr(columnFrameNode), std::nullopt);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps3: Set the fill opacity with the function SetFillOpacity, reset it with
     *             nullopt and call the reset on the Column node.
     * @tc.expected: The property is written and then cleared on the shape node and the Column
     *               node paint property pointer stays null.
     */
    ShapeModelStatic::SetFillOpacity(AceType::RawPtr(shapeBundle.frameNode), FILL_OPACITY_TEST);
    EXPECT_DOUBLE_EQ(shapeBundle.paintProperty->GetFillOpacityValue(OPACITY_DEFAULT), FILL_OPACITY_TEST);
    ShapeModelStatic::SetFillOpacity(AceType::RawPtr(shapeBundle.frameNode), std::nullopt);
    EXPECT_FALSE(shapeBundle.paintProperty->HasFillOpacity());
    ShapeModelStatic::SetFillOpacity(AceType::RawPtr(columnFrameNode), std::nullopt);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps4: Set the stroke opacity with the function SetStrokeOpacity, reset it with
     *             nullopt and call the reset on the Column node.
     * @tc.expected: The property is written and then cleared on the shape node and the Column
     *               node paint property pointer stays null.
     */
    ShapeModelStatic::SetStrokeOpacity(AceType::RawPtr(shapeBundle.frameNode), STROKE_OPACITY_TEST);
    EXPECT_DOUBLE_EQ(shapeBundle.paintProperty->GetStrokeOpacityValue(OPACITY_DEFAULT), STROKE_OPACITY_TEST);
    ShapeModelStatic::SetStrokeOpacity(AceType::RawPtr(shapeBundle.frameNode), std::nullopt);
    EXPECT_FALSE(shapeBundle.paintProperty->HasStrokeOpacity());
    ShapeModelStatic::SetStrokeOpacity(AceType::RawPtr(columnFrameNode), std::nullopt);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps5: Set the stroke width with the function SetStrokeWidth, reset it with
     *             nullopt and call the reset on the Column node.
     * @tc.expected: The property is written and then cleared on the shape node and the Column
     *               node paint property pointer stays null.
     */
    ShapeModelStatic::SetStrokeWidth(AceType::RawPtr(shapeBundle.frameNode), Dimension(STROKE_WIDTH_TEST));
    EXPECT_TRUE(shapeBundle.paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(shapeBundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_TEST);
    ShapeModelStatic::SetStrokeWidth(AceType::RawPtr(shapeBundle.frameNode), std::nullopt);
    EXPECT_FALSE(shapeBundle.paintProperty->HasStrokeWidth());
    ShapeModelStatic::SetStrokeWidth(AceType::RawPtr(columnFrameNode), std::nullopt);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
}

/**
 * @tc.name: PathLayoutAlgorithmAncestorNullArm001
 * @tc.desc: Test the function 'MeasureContent' of the class 'PathLayoutAlgorithm' with a null
 *           and a non-null ancestor ShapePaintProperty.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelColumnAncestorFamilyTddTestNg, PathLayoutAlgorithmAncestorNullArm001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a path node, the layout wrapper and an empty content constraint.
     * @tc.expected: All pointer is non-null and the stroke width is not set.
     */
    PathModelNG().Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<PathPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<PathPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_FALSE(paintProperty->HasStrokeWidth());

    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    LayoutConstraintF contentConstraint;
    auto layoutWrapper = LayoutWrapperNode(frameNode, geometryNode, layoutProperty);
    contentConstraint.selfIdealSize.Reset();

    /**
     * @tc.steps2: When the algorithm is created by the pattern with a non-null ancestor
     *             property, call the function MeasureContent.
     * @tc.expected: The measured size is (0, 0).
     */
    auto patternAlgorithm = AceType::DynamicCast<PathLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(patternAlgorithm, nullptr);
    auto sizePattern = patternAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    ASSERT_TRUE(sizePattern.has_value());
    EXPECT_EQ(sizePattern.value(), SizeF(0, 0));

    /**
     * @tc.steps3: When the algorithm is built with a null ancestor property, call the
     *             function MeasureContent.
     * @tc.expected: The ancestor property update is skipped and the paint property stays
     *               unset without crash.
     */
    auto nullAncestorAlgorithm = AceType::MakeRefPtr<PathLayoutAlgorithm>(nullptr);
    auto sizeNull = nullAncestorAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    ASSERT_TRUE(sizeNull.has_value());
    EXPECT_EQ(sizeNull.value(), SizeF(0, 0));
    EXPECT_FALSE(paintProperty->HasStrokeWidth());

    /**
     * @tc.steps4: When the algorithm is built with a non-null ancestor property, call the
     *             function MeasureContent.
     * @tc.expected: The ancestor stroke width is applied to the path paint property.
     */
    auto ancestorPaintProperty = AceType::MakeRefPtr<ShapePaintProperty>();
    ancestorPaintProperty->UpdateStrokeWidth(Dimension(ANCESTOR_STROKE_WIDTH_PX, DimensionUnit::PX));
    auto ancestorAlgorithm = AceType::MakeRefPtr<PathLayoutAlgorithm>(ancestorPaintProperty);
    auto sizeAncestor = ancestorAlgorithm->MeasureContent(contentConstraint, &layoutWrapper);
    ASSERT_TRUE(sizeAncestor.has_value());
    EXPECT_TRUE(paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeWidthValue().Value(), ANCESTOR_STROKE_WIDTH_PX);
    EXPECT_EQ(paintProperty->GetStrokeWidthValue().Unit(), DimensionUnit::PX);
}

/**
 * @tc.name: CirclePaintMethodOverlayNullAncestor001
 * @tc.desc: Test the function 'GetOverlayModifier' of the class 'CirclePaintMethod' with a
 *           null ancestor property.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelColumnAncestorFamilyTddTestNg, CirclePaintMethodOverlayNullAncestor001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node with a stroke width, a content size and a content
     *             offset, and build the paint wrapper.
     * @tc.expected: All pointer is non-null.
     */
    auto bundle = CreateCircleNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);
    ASSERT_NE(bundle.paintProperty, nullptr);
    bundle.paintProperty->UpdateStrokeWidth(Dimension(OVERLAY_STROKE_WIDTH_PX, DimensionUnit::PX));
    bundle.frameNode->GetGeometryNode()->SetContentSize(SizeF(OVERLAY_CONTENT_WIDTH, OVERLAY_CONTENT_HEIGHT));
    bundle.frameNode->GetGeometryNode()->SetContentOffset(OffsetF(OVERLAY_CONTENT_OFFSET_X, OVERLAY_CONTENT_OFFSET_Y));
    auto paintWrapper = AceType::MakeRefPtr<PaintWrapper>(
        bundle.frameNode->GetRenderContext(), bundle.frameNode->GetGeometryNode()->Clone(), bundle.paintProperty);
    ASSERT_NE(paintWrapper, nullptr);

    /**
     * @tc.steps2: When the paint method is built with a null ancestor property and a bound
     *             overlay modifier, call the function GetOverlayModifier.
     * @tc.expected: The bound modifier is returned and the bounds rect is derived from the
     *               content size, the content offset and the stroke width.
     */
    auto overlayModifier = AceType::MakeRefPtr<ShapeOverlayModifier>();
    auto nullAncestorPaintMethod = AceType::MakeRefPtr<CirclePaintMethod>(nullptr, overlayModifier);
    auto modifier = nullAncestorPaintMethod->GetOverlayModifier(AceType::RawPtr(paintWrapper));
    ASSERT_NE(modifier, nullptr);
    EXPECT_EQ(AceType::RawPtr(modifier), AceType::RawPtr(overlayModifier));
    auto shapeOverlay = AceType::DynamicCast<ShapeOverlayModifier>(modifier);
    ASSERT_NE(shapeOverlay, nullptr);
    const RectF& nullAncestorBounds = shapeOverlay->GetBoundsRect();
    EXPECT_FLOAT_EQ(nullAncestorBounds.Left(), OVERLAY_CONTENT_OFFSET_X - OVERLAY_STROKE_WIDTH_PX);
    EXPECT_FLOAT_EQ(nullAncestorBounds.Top(), OVERLAY_CONTENT_OFFSET_Y - OVERLAY_STROKE_WIDTH_PX);
    EXPECT_FLOAT_EQ(nullAncestorBounds.Width(), OVERLAY_CONTENT_WIDTH + 2 * OVERLAY_STROKE_WIDTH_PX);
    EXPECT_FLOAT_EQ(nullAncestorBounds.Height(), OVERLAY_CONTENT_HEIGHT + 2 * OVERLAY_STROKE_WIDTH_PX);

    /**
     * @tc.steps3: When the paint method is created by the pattern, call the function
     *             GetOverlayModifier.
     * @tc.expected: The overlay modifier is non-null.
     */
    auto pattern = bundle.frameNode->GetPattern<CirclePattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintMethod = pattern->CreateNodePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    auto contrastModifier = paintMethod->GetOverlayModifier(AceType::RawPtr(paintWrapper));
    EXPECT_NE(contrastModifier, nullptr);
}
} // namespace OHOS::Ace::NG
