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
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/common/container.h"
#include "core/common/resource/resource_object.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/state_attributes.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/pattern/shape/circle_model_ng.h"
#include "core/components_ng/pattern/shape/shape_abstract_model_ng.h"
#include "core/components_ng/pattern/shape/shape_paint_property.h"
#include "core/components_ng/pattern/shape/shape_pattern.h"
#include "core/components_ng/property/measure_property.h"
#include "core/components_v2/inspector/inspector_constants.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t ID_STROKE_WIDTH_LPX = 2141;
constexpr int32_t ID_STROKE_WIDTH_VP = 2142;
constexpr int32_t ID_NEGATIVE_WIDTH = 2143;
constexpr int32_t ID_NEGATIVE_HEIGHT = 2144;
constexpr int32_t ID_POSITIVE_WIDTH = 2145;
constexpr int32_t ID_POSITIVE_HEIGHT = 2146;
constexpr int32_t ID_PRESET_WIDTH = 2147;
constexpr int32_t ID_PRESET_HEIGHT = 2148;
constexpr double STROKE_WIDTH_LPX_RESOURCE = 2.0;
constexpr double STROKE_WIDTH_VP_RESOURCE = 6.0;
constexpr double NEGATIVE_WIDTH_RESOURCE = -6.0;
constexpr double NEGATIVE_HEIGHT_RESOURCE = -7.0;
constexpr double POSITIVE_WIDTH_RESOURCE = 12.0;
constexpr double POSITIVE_HEIGHT_RESOURCE = 13.0;
constexpr double PRESET_WIDTH_RESOURCE = 15.0;
constexpr double PRESET_HEIGHT_RESOURCE = 16.0;
constexpr double PRESET_HEIGHT_SEED = 21.0;
constexpr double PRESET_WIDTH_SEED = 31.0;
constexpr double STROKE_DASH_OFFSET_VALUE = 8.5;
constexpr double STROKE_WIDTH_VALUE = 4.5;
constexpr double STROKE_MITER_LIMIT_VALUE = 9.75;
constexpr double STROKE_OPACITY_VALUE = 0.35;
constexpr double FILL_OPACITY_VALUE = 0.45;
constexpr double STROKE_DASH_ARRAY_FIRST = 2.0;
constexpr double STROKE_DASH_ARRAY_SECOND = 3.0;
constexpr int32_t STROKE_LINE_CAP_VALUE = 2;
constexpr int32_t STROKE_LINE_JOIN_VALUE = 1;
constexpr int32_t LINE_CAP_DEFAULT = 0;
constexpr int32_t LINE_JOIN_DEFAULT = 0;
constexpr double MITER_LIMIT_DEFAULT = 4.0;
constexpr double OPACITY_DEFAULT = 1.0;
const Color STROKE_TEST_COLOR = Color(0xFF345678);
const Color FILL_TEST_COLOR = Color(0xFF654321);
const Color GATE_TEST_COLOR = Color(0xFF112233);

// Restores g_isConfigChangePerform even when an ASSERT aborts the case body.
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

// RAII: clears the visual state on scope exit so the pressed gate cannot leak into later
// scenarios.
class VisualStateGuard {
public:
    explicit VisualStateGuard(VisualState state)
    {
        ViewStackProcessor::GetInstance()->SetVisualState(state);
    }
    ~VisualStateGuard()
    {
        ViewStackProcessor::GetInstance()->ClearVisualState();
    }
    VisualStateGuard(const VisualStateGuard&) = delete;
    VisualStateGuard& operator=(const VisualStateGuard&) = delete;
};

// GetPaintPropertyPtr goes through the CastComponentPtr static_cast fast path which does not
// runtime-check the type, so the generic paint property of a bare Column node would be
// mis-cast to a non-null pointer; nulling it keeps the setters a safe no-op on the Column node.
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

// Node stays on the ViewStack so the model setters resolve it as the main frame;
// Finish inside the caller scope pops it back.
RefPtr<FrameNode> CreateCircleOnStack()
{
    CircleModelNG().Create();
    auto element = ViewStackProcessor::GetInstance()->GetMainElementNode();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

struct ShapeNodeBundle {
    RefPtr<FrameNode> frameNode;
    RefPtr<ShapePattern> pattern;
    RefPtr<ShapePaintProperty> paintProperty;
};

ShapeNodeBundle CreateShapeNodeBundle()
{
    ShapeNodeBundle bundle;
    CircleModelNG().Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    bundle.frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(bundle.frameNode, nullptr);
    if (bundle.frameNode) {
        bundle.paintProperty = bundle.frameNode->GetPaintProperty<ShapePaintProperty>();
        bundle.pattern = bundle.frameNode->GetPattern<ShapePattern>();
    }
    EXPECT_NE(bundle.paintProperty, nullptr);
    EXPECT_NE(bundle.pattern, nullptr);
    return bundle;
}

RefPtr<ResourceObject> CreateFloatResObj(int32_t resId)
{
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::FLOAT), params, "", "", Container::CurrentIdSafely());
}

// MarkDirtyNode(PROPERTY_UPDATE_RENDER) sets the RENDER bit on the layout property flag;
// a fresh node carries only PROPERTY_UPDATE_MEASURE, so the RENDER bit isolates the update
// on the reload path.
bool LayoutFlagHasRenderBit(const RefPtr<FrameNode>& frameNode)
{
    return (frameNode->GetLayoutProperty()->GetPropertyChangeFlag() & PROPERTY_UPDATE_RENDER) != 0;
}
} // namespace

class ShapeAbstractModelngSettersResobjTddTestNg : public testing::Test {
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
 * @tc.name: ShapeAbstractModelngViewStackColumnCastFalseBattery001
 * @tc.desc: Test the property setter functions of the class 'ShapeAbstractModelNG' when the
 *           main frame node is a Column node with a nulled paint property.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngViewStackColumnCastFalseBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the model and push a Column node with a nulled paint property
     *             onto the ViewStack.
     * @tc.expected: All pointer is non-null.
     */
    ShapeAbstractModelNG model;
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);
    ViewStackProcessor::GetInstance()->Push(columnFrameNode);
    /**
     * @tc.steps2: When the Column node is the main frame node, call the property setters
     *             such as SetStroke, SetFill, SetStrokeWidth and SetAntiAlias.
     * @tc.expected: The paint property pointer of the Column node stays null.
     */
    model.SetStroke(STROKE_TEST_COLOR);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetFill(FILL_TEST_COLOR);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetStrokeDashOffset(Dimension(STROKE_DASH_OFFSET_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetStrokeLineCap(STROKE_LINE_CAP_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetStrokeLineJoin(STROKE_LINE_JOIN_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetStrokeMiterLimit(STROKE_MITER_LIMIT_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetStrokeOpacity(STROKE_OPACITY_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetFillOpacity(FILL_OPACITY_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetStrokeWidth(Dimension(STROKE_WIDTH_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetStrokeDashArray({ Dimension(STROKE_DASH_ARRAY_FIRST), Dimension(STROKE_DASH_ARRAY_SECOND) });
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    model.SetAntiAlias(false);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ShapeAbstractModelngViewStackColumnCastFalseBattery002
 * @tc.desc: Test the property setter functions of the class 'ShapeAbstractModelNG' when the
 *           main frame node is a circle node.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngViewStackColumnCastFalseBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the model and create a circle node on the ViewStack as the main
     *             frame node.
     * @tc.expected: All pointer is non-null.
     */
    ShapeAbstractModelNG model;
    auto circleFrameNode = CreateCircleOnStack();
    EXPECT_NE(circleFrameNode, nullptr);
    /**
     * @tc.steps2: Call the property setters such as SetStroke, SetFill, SetStrokeWidth and
     *             SetAntiAlias on the circle node.
     * @tc.expected: All properties round-trip the given values and the foreground color is set.
     */
    model.SetStroke(STROKE_TEST_COLOR);
    model.SetFill(FILL_TEST_COLOR);
    model.SetStrokeDashOffset(Dimension(STROKE_DASH_OFFSET_VALUE));
    model.SetStrokeLineCap(STROKE_LINE_CAP_VALUE);
    model.SetStrokeLineJoin(STROKE_LINE_JOIN_VALUE);
    model.SetStrokeMiterLimit(STROKE_MITER_LIMIT_VALUE);
    model.SetStrokeOpacity(STROKE_OPACITY_VALUE);
    model.SetFillOpacity(FILL_OPACITY_VALUE);
    model.SetStrokeWidth(Dimension(STROKE_WIDTH_VALUE));
    model.SetStrokeDashArray({ Dimension(STROKE_DASH_ARRAY_FIRST), Dimension(STROKE_DASH_ARRAY_SECOND) });
    model.SetAntiAlias(false);
    if (circleFrameNode) {
        auto paintProperty = circleFrameNode->GetPaintProperty<ShapePaintProperty>();
        EXPECT_NE(paintProperty, nullptr);
        if (paintProperty) {
            EXPECT_EQ(paintProperty->GetStrokeValue(Color::TRANSPARENT), STROKE_TEST_COLOR);
            EXPECT_EQ(paintProperty->GetFillValue(Color::TRANSPARENT), FILL_TEST_COLOR);
            EXPECT_TRUE(paintProperty->HasStrokeDashOffset());
            EXPECT_DOUBLE_EQ(paintProperty->GetStrokeDashOffsetValue().Value(), STROKE_DASH_OFFSET_VALUE);
            EXPECT_EQ(paintProperty->GetStrokeLineCapValue(LINE_CAP_DEFAULT), STROKE_LINE_CAP_VALUE);
            EXPECT_EQ(paintProperty->GetStrokeLineJoinValue(LINE_JOIN_DEFAULT), STROKE_LINE_JOIN_VALUE);
            EXPECT_DOUBLE_EQ(paintProperty->GetStrokeMiterLimitValue(MITER_LIMIT_DEFAULT), STROKE_MITER_LIMIT_VALUE);
            EXPECT_DOUBLE_EQ(paintProperty->GetStrokeOpacityValue(OPACITY_DEFAULT), STROKE_OPACITY_VALUE);
            EXPECT_DOUBLE_EQ(paintProperty->GetFillOpacityValue(OPACITY_DEFAULT), FILL_OPACITY_VALUE);
            EXPECT_TRUE(paintProperty->HasStrokeWidth());
            EXPECT_DOUBLE_EQ(paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_VALUE);
            EXPECT_TRUE(paintProperty->HasStrokeDashArray());
            EXPECT_EQ(paintProperty->GetStrokeDashArrayValue().size(), 2u);
            EXPECT_DOUBLE_EQ(paintProperty->GetStrokeDashArrayValue()[0].Value(), STROKE_DASH_ARRAY_FIRST);
            EXPECT_DOUBLE_EQ(paintProperty->GetStrokeDashArrayValue()[1].Value(), STROKE_DASH_ARRAY_SECOND);
            EXPECT_FALSE(paintProperty->GetAntiAliasValue(true));
        }
        const auto& renderContext = circleFrameNode->GetRenderContext();
        EXPECT_NE(renderContext, nullptr);
        if (renderContext) {
            EXPECT_TRUE(renderContext->HasForegroundColor());
            EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), FILL_TEST_COLOR);
        }
    }
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ShapeAbstractModelngForegroundColorVisualStateGate001
 * @tc.desc: Test the function 'SetForegroundColor' of the class 'ShapeAbstractModelNG' when a
 *           pressed visual state is set.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngForegroundColorVisualStateGate001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the model and set the pressed visual state on the ViewStack.
     * @tc.expected: All pointer is non-null.
     */
    ShapeAbstractModelNG model;

    /**
     * @tc.steps2: When the pressed visual state is set, call the function SetForegroundColor
     *             on a circle node on the ViewStack.
     * @tc.expected: No fill and no foreground color is written.
     */
    VisualStateGuard visualGuard(VisualState::PRESSED);
    auto circleFrameNode = CreateCircleOnStack();
    EXPECT_NE(circleFrameNode, nullptr);
    model.SetForegroundColor(GATE_TEST_COLOR);
    if (circleFrameNode) {
        auto paintProperty = circleFrameNode->GetPaintProperty<ShapePaintProperty>();
        EXPECT_NE(paintProperty, nullptr);
        if (paintProperty) {
            EXPECT_FALSE(paintProperty->HasFill());
        }
        const auto& renderContext = circleFrameNode->GetRenderContext();
        EXPECT_NE(renderContext, nullptr);
        if (renderContext) {
            EXPECT_FALSE(renderContext->HasForegroundColor());
            EXPECT_FALSE(renderContext->HasForegroundColorFlag());
        }
    }
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ShapeAbstractModelngForegroundColorVisualStateGate002
 * @tc.desc: Test the function 'SetForegroundColor' of the class 'ShapeAbstractModelNG' when no
 *           visual state is set.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngForegroundColorVisualStateGate002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the model.
     * @tc.expected: All pointer is non-null.
     */
    ShapeAbstractModelNG model;

    /**
     * @tc.steps2: When no visual state is set, call the function SetForegroundColor on a
     *             circle node on the ViewStack.
     * @tc.expected: The fill and the foreground color are updated.
     */
    auto circleFrameNode = CreateCircleOnStack();
    EXPECT_NE(circleFrameNode, nullptr);
    model.SetForegroundColor(GATE_TEST_COLOR);
    if (circleFrameNode) {
        auto paintProperty = circleFrameNode->GetPaintProperty<ShapePaintProperty>();
        EXPECT_NE(paintProperty, nullptr);
        if (paintProperty) {
            EXPECT_TRUE(paintProperty->HasFill());
            EXPECT_EQ(paintProperty->GetFillValue(Color::TRANSPARENT), GATE_TEST_COLOR);
        }
        const auto& renderContext = circleFrameNode->GetRenderContext();
        EXPECT_NE(renderContext, nullptr);
        if (renderContext) {
            EXPECT_TRUE(renderContext->HasForegroundColor());
            EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), GATE_TEST_COLOR);
            EXPECT_TRUE(renderContext->HasForegroundColorFlag());
            EXPECT_TRUE(renderContext->GetForegroundColorFlagValue());
        }
    }
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ShapeAbstractModelngForegroundColorVisualStateGate003
 * @tc.desc: Test the function 'SetForegroundColor' of the class 'ShapeAbstractModelNG' when the
 *           main frame node is a Column node with a nulled paint property.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngForegroundColorVisualStateGate003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the model.
     * @tc.expected: All pointer is non-null.
     */
    ShapeAbstractModelNG model;

    /**
     * @tc.steps2: When the main frame node is a Column node with a nulled paint property,
     *             call the function SetForegroundColor.
     * @tc.expected: The paint property pointer stays null and the foreground color is updated.
     */
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);
    ViewStackProcessor::GetInstance()->Push(columnFrameNode);
    model.SetForegroundColor(GATE_TEST_COLOR);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    const auto& renderContext = columnFrameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (renderContext) {
        EXPECT_TRUE(renderContext->HasForegroundColor());
        EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), GATE_TEST_COLOR);
    }
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ShapeAbstractModelngFrameNodeCastFalseBattery001
 * @tc.desc: Test the functions 'SetFill/SetStrokeWidth' of the class 'ShapeAbstractModelNG' on
 *           a shape node and a Column node with a nulled paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngFrameNodeCastFalseBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);
    ASSERT_NE(bundle.paintProperty, nullptr);
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);

    /**
     * @tc.steps2: When the frameNode is a shape node, call the function SetFill.
     * @tc.expected: The fill and the foreground color are written.
     */
    ShapeAbstractModelNG::SetFill(AceType::RawPtr(bundle.frameNode), FILL_TEST_COLOR);
    EXPECT_EQ(bundle.paintProperty->GetFillValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    const auto& renderContext = bundle.frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->HasForegroundColor());
    EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    /**
     * @tc.steps3: When the frameNode is a Column node with a nulled paint property, call the
     *             function SetFill.
     * @tc.expected: The paint property pointer stays null.
     */
    ShapeAbstractModelNG::SetFill(AceType::RawPtr(columnFrameNode), FILL_TEST_COLOR);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps4: When the frameNode is a shape node, call the function SetStrokeWidth.
     * @tc.expected: The stroke width is written and the LPX attribute is not registered.
     */
    ShapeAbstractModelNG::SetStrokeWidth(AceType::RawPtr(bundle.frameNode), Dimension(STROKE_WIDTH_VALUE));
    EXPECT_TRUE(bundle.paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_VALUE);
    EXPECT_FALSE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_STROKE_WIDTH) > 0);
    /**
     * @tc.steps5: When the frameNode is a Column node with a nulled paint property, call the
     *             function SetStrokeWidth.
     * @tc.expected: The paint property pointer stays null.
     */
    ShapeAbstractModelNG::SetStrokeWidth(AceType::RawPtr(columnFrameNode), Dimension(STROKE_WIDTH_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
}

/**
 * @tc.name: ShapeAbstractModelngStrokeWidthResobjLpx001
 * @tc.desc: Test the function 'SetStrokeWidth' of the class 'ShapeAbstractModelNG' with an LPX
 *           unit resource and a VP unit resource.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngStrokeWidthResobjLpx001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data with LPX and VP unit values and enable
     *             config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_STROKE_WIDTH_LPX, Dimension(STROKE_WIDTH_LPX_RESOURCE, DimensionUnit::LPX));
    AddMockResourceData(ID_STROKE_WIDTH_VP, Dimension(STROKE_WIDTH_VP_RESOURCE, DimensionUnit::VP));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the resource object uses the LPX unit, call the function SetStrokeWidth
     *             and reload the resources.
     * @tc.expected: The stroke width uses the LPX value and unit, the LPX attribute is
     *               registered and the render flag is set.
     */
    {
        auto bundle = CreateShapeNodeBundle();
        ASSERT_NE(bundle.pattern, nullptr);
        ShapeAbstractModelNG::SetStrokeWidth(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_STROKE_WIDTH_LPX));
        bundle.frameNode->SetRerenderable(true);
        ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
        bundle.pattern->resourceMgr_->ReloadResources();
        EXPECT_TRUE(bundle.paintProperty->HasStrokeWidth());
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_LPX_RESOURCE);
        EXPECT_EQ(bundle.paintProperty->GetStrokeWidthValue().Unit(), DimensionUnit::LPX);
        EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_STROKE_WIDTH) > 0);
        EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
    }

    /**
     * @tc.steps3: When the resource object uses the VP unit, call the function SetStrokeWidth
     *             and reload the resources.
     * @tc.expected: The stroke width uses the VP value and unit and the LPX attribute is not
     *               registered.
     */
    {
        auto bundle = CreateShapeNodeBundle();
        ASSERT_NE(bundle.pattern, nullptr);
        ShapeAbstractModelNG::SetStrokeWidth(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_STROKE_WIDTH_VP));
        bundle.frameNode->SetRerenderable(true);
        ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
        bundle.pattern->resourceMgr_->ReloadResources();
        EXPECT_TRUE(bundle.paintProperty->HasStrokeWidth());
        EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_VP_RESOURCE);
        EXPECT_EQ(bundle.paintProperty->GetStrokeWidthValue().Unit(), DimensionUnit::VP);
        EXPECT_FALSE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_STROKE_WIDTH) > 0);
    }
}

/**
 * @tc.name: ShapeAbstractModelngSizeResobjNegativeClampBattery001
 * @tc.desc: Test the function 'SetWidth' of the class 'ShapeAbstractModelNG' with a negative
 *           resource value.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngSizeResobjNegativeClampBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data with negative and positive values and
     *             enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_NEGATIVE_WIDTH, Dimension(NEGATIVE_WIDTH_RESOURCE));
    AddMockResourceData(ID_NEGATIVE_HEIGHT, Dimension(NEGATIVE_HEIGHT_RESOURCE));
    AddMockResourceData(ID_POSITIVE_WIDTH, Dimension(POSITIVE_WIDTH_RESOURCE));
    AddMockResourceData(ID_POSITIVE_HEIGHT, Dimension(POSITIVE_HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the parsed resource value is negative, call the function SetWidth and
     *             reload the resources.
     * @tc.expected: The ideal width is clamped to zero and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    ShapeAbstractModelNG::SetWidth(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_NEGATIVE_WIDTH));
    bundle.frameNode->SetRerenderable(true);
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Width().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Width().value().GetDimension().Value(), 0.0);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractModelngSizeResobjNegativeClampBattery002
 * @tc.desc: Test the function 'SetWidth' of the class 'ShapeAbstractModelNG' with a positive
 *           resource value.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngSizeResobjNegativeClampBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data with negative and positive values and
     *             enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_NEGATIVE_WIDTH, Dimension(NEGATIVE_WIDTH_RESOURCE));
    AddMockResourceData(ID_NEGATIVE_HEIGHT, Dimension(NEGATIVE_HEIGHT_RESOURCE));
    AddMockResourceData(ID_POSITIVE_WIDTH, Dimension(POSITIVE_WIDTH_RESOURCE));
    AddMockResourceData(ID_POSITIVE_HEIGHT, Dimension(POSITIVE_HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the parsed resource value is positive, call the function SetWidth and
     *             reload the resources.
     * @tc.expected: The ideal width equals the parsed value.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    ShapeAbstractModelNG::SetWidth(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_POSITIVE_WIDTH));
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Width().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Width().value().GetDimension().Value(), POSITIVE_WIDTH_RESOURCE);
}

/**
 * @tc.name: ShapeAbstractModelngSizeResobjNegativeClampBattery003
 * @tc.desc: Test the function 'SetHeight' of the class 'ShapeAbstractModelNG' with a negative
 *           resource value.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngSizeResobjNegativeClampBattery003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data with negative and positive values and
     *             enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_NEGATIVE_WIDTH, Dimension(NEGATIVE_WIDTH_RESOURCE));
    AddMockResourceData(ID_NEGATIVE_HEIGHT, Dimension(NEGATIVE_HEIGHT_RESOURCE));
    AddMockResourceData(ID_POSITIVE_WIDTH, Dimension(POSITIVE_WIDTH_RESOURCE));
    AddMockResourceData(ID_POSITIVE_HEIGHT, Dimension(POSITIVE_HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the parsed resource value is negative, call the function SetHeight and
     *             reload the resources.
     * @tc.expected: The ideal height is clamped to zero and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    ShapeAbstractModelNG::SetHeight(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_NEGATIVE_HEIGHT));
    bundle.frameNode->SetRerenderable(true);
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Height().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Height().value().GetDimension().Value(), 0.0);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractModelngSizeResobjNegativeClampBattery004
 * @tc.desc: Test the function 'SetHeight' of the class 'ShapeAbstractModelNG' with a positive
 *           resource value.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngSizeResobjNegativeClampBattery004, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data with negative and positive values and
     *             enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_NEGATIVE_WIDTH, Dimension(NEGATIVE_WIDTH_RESOURCE));
    AddMockResourceData(ID_NEGATIVE_HEIGHT, Dimension(NEGATIVE_HEIGHT_RESOURCE));
    AddMockResourceData(ID_POSITIVE_WIDTH, Dimension(POSITIVE_WIDTH_RESOURCE));
    AddMockResourceData(ID_POSITIVE_HEIGHT, Dimension(POSITIVE_HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the parsed resource value is positive, call the function SetHeight and
     *             reload the resources.
     * @tc.expected: The ideal height equals the parsed value.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    ShapeAbstractModelNG::SetHeight(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_POSITIVE_HEIGHT));
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Height().has_value());
    EXPECT_DOUBLE_EQ(
        layoutConstraint->selfIdealSize->Height().value().GetDimension().Value(), POSITIVE_HEIGHT_RESOURCE);
}

/**
 * @tc.name: ShapeAbstractModelngSizeResobjPresetConstraintBattery001
 * @tc.desc: Test the function 'SetWidth' of the class 'ShapeAbstractModelNG' when the calc
 *           layout constraint is preset with an empty selfIdealSize.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngSizeResobjPresetConstraintBattery001,
    TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_PRESET_WIDTH, Dimension(PRESET_WIDTH_RESOURCE));
    AddMockResourceData(ID_PRESET_HEIGHT, Dimension(PRESET_HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the preset calc layout constraint exists with an empty selfIdealSize,
     *             call the function SetWidth and reload the resources.
     * @tc.expected: The ideal width equals the resource value, the ideal height stays nullopt
     *               and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    ASSERT_EQ(bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint(), nullptr);
    bundle.frameNode->GetLayoutProperty()->calcLayoutConstraint_ = std::make_unique<MeasureProperty>();
    EXPECT_NE(bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint(), nullptr);
    ShapeAbstractModelNG::SetWidth(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_PRESET_WIDTH));
    bundle.frameNode->SetRerenderable(true);
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Width().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Width().value().GetDimension().Value(), PRESET_WIDTH_RESOURCE);
    EXPECT_FALSE(layoutConstraint->selfIdealSize->Height().has_value());
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractModelngSizeResobjPresetConstraintBattery002
 * @tc.desc: Test the function 'SetWidth' of the class 'ShapeAbstractModelNG' when the
 *           selfIdealSize height is user defined.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngSizeResobjPresetConstraintBattery002,
    TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_PRESET_WIDTH, Dimension(PRESET_WIDTH_RESOURCE));
    AddMockResourceData(ID_PRESET_HEIGHT, Dimension(PRESET_HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the selfIdealSize height is user defined, call the function SetWidth
     *             and reload the resources.
     * @tc.expected: The ideal width equals the resource value and the height keeps the user
     *               defined value.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    bundle.frameNode->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(std::nullopt, CalcLength(Dimension(PRESET_HEIGHT_SEED))));
    ShapeAbstractModelNG::SetWidth(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_PRESET_WIDTH));
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Width().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Width().value().GetDimension().Value(), PRESET_WIDTH_RESOURCE);
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Height().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Height().value().GetDimension().Value(), PRESET_HEIGHT_SEED);
}

/**
 * @tc.name: ShapeAbstractModelngSizeResobjPresetConstraintBattery003
 * @tc.desc: Test the function 'SetHeight' of the class 'ShapeAbstractModelNG' when the calc
 *           layout constraint is preset with an empty selfIdealSize.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngSizeResobjPresetConstraintBattery003,
    TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_PRESET_WIDTH, Dimension(PRESET_WIDTH_RESOURCE));
    AddMockResourceData(ID_PRESET_HEIGHT, Dimension(PRESET_HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the preset calc layout constraint exists with an empty selfIdealSize,
     *             call the function SetHeight and reload the resources.
     * @tc.expected: The ideal height equals the resource value, the ideal width stays nullopt
     *               and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    ASSERT_EQ(bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint(), nullptr);
    bundle.frameNode->GetLayoutProperty()->calcLayoutConstraint_ = std::make_unique<MeasureProperty>();
    EXPECT_NE(bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint(), nullptr);
    ShapeAbstractModelNG::SetHeight(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_PRESET_HEIGHT));
    bundle.frameNode->SetRerenderable(true);
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Height().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Height().value().GetDimension().Value(), PRESET_HEIGHT_RESOURCE);
    EXPECT_FALSE(layoutConstraint->selfIdealSize->Width().has_value());
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractModelngSizeResobjPresetConstraintBattery004
 * @tc.desc: Test the function 'SetHeight' of the class 'ShapeAbstractModelNG' when the
 *           selfIdealSize width is user defined.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractModelngSettersResobjTddTestNg, ShapeAbstractModelngSizeResobjPresetConstraintBattery004,
    TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_PRESET_WIDTH, Dimension(PRESET_WIDTH_RESOURCE));
    AddMockResourceData(ID_PRESET_HEIGHT, Dimension(PRESET_HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the selfIdealSize width is user defined, call the function SetHeight
     *             and reload the resources.
     * @tc.expected: The ideal height equals the resource value and the width keeps the user
     *               defined value.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.pattern, nullptr);
    bundle.frameNode->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(Dimension(PRESET_WIDTH_SEED)), std::nullopt));
    ShapeAbstractModelNG::SetHeight(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_PRESET_HEIGHT));
    ASSERT_NE(bundle.pattern->resourceMgr_, nullptr);
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Height().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Height().value().GetDimension().Value(), PRESET_HEIGHT_RESOURCE);
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Width().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Width().value().GetDimension().Value(), PRESET_WIDTH_SEED);
}
} // namespace OHOS::Ace::NG
