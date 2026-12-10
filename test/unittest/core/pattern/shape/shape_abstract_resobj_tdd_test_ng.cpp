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
#include <functional>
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
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/shape/circle_model_ng.h"
#include "core/components_ng/pattern/shape/shape_abstract_model_ng.h"
#include "core/components_ng/pattern/shape/shape_paint_property.h"
#include "core/components_ng/pattern/shape/shape_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t ID_COLOR_STROKE = 2101;
constexpr int32_t ID_COLOR_FILL = 2102;
constexpr int32_t ID_COLOR_FOREGROUND = 2103;
constexpr int32_t ID_DOUBLE_STROKE_OPACITY = 2104;
constexpr int32_t ID_DOUBLE_FILL_OPACITY = 2105;
constexpr int32_t ID_DIM_DASH_ARRAY = 2106;
constexpr int32_t ID_DIM_DASH_ARRAY_SECOND = 2107;
constexpr int32_t ID_DIM_NEGATIVE_STROKE_WIDTH = 2108;
constexpr int32_t ID_DIM_STROKE_WIDTH = 2111;
constexpr int32_t ID_DIM_WIDTH = 2109;
constexpr int32_t ID_DIM_HEIGHT = 2110;
constexpr double STROKE_WIDTH_LPX_VALUE = 6.0;
constexpr double STROKE_WIDTH_VP_VALUE = 5.0;
constexpr double NEGATIVE_WIDTH_VALUE = -5.0;
constexpr double NEGATIVE_HEIGHT_VALUE = -6.0;
constexpr double PRESET_DASH_FIRST = 1.0;
constexpr double PRESET_DASH_SECOND = 2.0;
constexpr double DASH_SEGMENT_VALUE = 5.0;
constexpr double DASH_MOCK_VALUE = 9.0;
constexpr double DASH_SEGMENT_SECOND_VALUE = 8.0;
constexpr double DASH_MOCK_SECOND_VALUE = 11.0;
constexpr double NEGATIVE_STROKE_WIDTH_RESOURCE = -2.0;
constexpr double STROKE_WIDTH_RESOURCE = 6.0;
constexpr double WIDTH_RESOURCE = 7.0;
constexpr double HEIGHT_RESOURCE = 8.0;
constexpr double STROKE_OPACITY_RESOURCE = 0.75;
constexpr double FILL_OPACITY_RESOURCE = 0.25;
constexpr double NEGATIVE_OPACITY_RESOURCE = 0.5;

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

RefPtr<FrameNode> CreateColumnFrameNode()
{
    auto nodeId = ViewStackProcessor::GetInstance()->ClaimNodeId();
    auto frameNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, nodeId, AceType::MakeRefPtr<NG::Pattern>());
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

RefPtr<ResourceObject> CreateInvalidResObj()
{
    return AceType::MakeRefPtr<ResourceObject>("", "", 0);
}

RefPtr<ResourceObject> CreateColorResObj(int32_t resId)
{
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::COLOR), params, "", "", Container::CurrentIdSafely());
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

class ShapeAbstractResobjTddTestNg : public testing::Test {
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
 * @tc.name: ShapeAbstractStrokeFillFrameNodeBattery001
 * @tc.desc: Test the functions 'SetStroke/SetFill' of the class 'ShapeAbstractModelNG' on a
 *           shape node and a Column node with a nulled paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractStrokeFillFrameNodeBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);
    ASSERT_NE(bundle.paintProperty, nullptr);
    /**
     * @tc.steps2: When the frameNode is a shape node, call the function SetStroke.
     * @tc.expected: The stroke color is written.
     */
    ShapeAbstractModelNG::SetStroke(AceType::RawPtr(bundle.frameNode), Color::RED);
    EXPECT_EQ(bundle.paintProperty->GetStrokeValue(Color::TRANSPARENT), Color::RED);

    /**
     * @tc.steps3: When the frameNode is a shape node, call the function SetFill.
     * @tc.expected: The fill and the foreground color are written.
     */
    ShapeAbstractModelNG::SetFill(AceType::RawPtr(bundle.frameNode), Color::GREEN);
    EXPECT_EQ(bundle.paintProperty->GetFillValue(Color::TRANSPARENT), Color::GREEN);
    const auto& renderContext = bundle.frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->HasForegroundColor());
    EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), Color::GREEN);
    EXPECT_TRUE(renderContext->HasForegroundColorFlag());
    EXPECT_TRUE(renderContext->GetForegroundColorFlagValue());

    /**
     * @tc.steps4: When the frameNode is a Column node with a nulled paint property, call the
     *             function SetStroke.
     * @tc.expected: The paint property pointer stays null.
     */
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);
    columnFrameNode->paintProperty_ = nullptr;
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
    ShapeAbstractModelNG::SetStroke(AceType::RawPtr(columnFrameNode), Color::RED);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
}

/**
 * @tc.name: ShapeAbstractStrokeWidthFrameNodeLpxBattery001
 * @tc.desc: Test the function 'SetStrokeWidth' of the class 'ShapeAbstractModelNG' with LPX and
 *           VP unit dimensions.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractStrokeWidthFrameNodeLpxBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null and the stroke width is not set.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);
    ASSERT_NE(bundle.paintProperty, nullptr);
    EXPECT_FALSE(bundle.paintProperty->HasStrokeWidth());

    /**
     * @tc.steps2: When the dimension uses the LPX unit, call the function SetStrokeWidth.
     * @tc.expected: The stroke width uses the LPX value and unit and the LPX attribute is
     *               registered.
     */
    ShapeAbstractModelNG::SetStrokeWidth(
        AceType::RawPtr(bundle.frameNode), Dimension(STROKE_WIDTH_LPX_VALUE, DimensionUnit::LPX));
    EXPECT_TRUE(bundle.paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_LPX_VALUE);
    EXPECT_EQ(bundle.paintProperty->GetStrokeWidthValue().Unit(), DimensionUnit::LPX);
    EXPECT_TRUE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_STROKE_WIDTH) > 0);

    /**
     * @tc.steps3: When the dimension uses the VP unit, call the function SetStrokeWidth.
     * @tc.expected: The stroke width uses the VP value and unit and the LPX attribute is
     *               unregistered.
     */
    ShapeAbstractModelNG::SetStrokeWidth(
        AceType::RawPtr(bundle.frameNode), Dimension(STROKE_WIDTH_VP_VALUE, DimensionUnit::VP));
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_VP_VALUE);
    EXPECT_EQ(bundle.paintProperty->GetStrokeWidthValue().Unit(), DimensionUnit::VP);
    EXPECT_FALSE(bundle.frameNode->lpxAttributes_.count(LpxAttribute::LPX_SHAPE_STROKE_WIDTH) > 0);
}

/**
 * @tc.name: ShapeAbstractNegativeClampViewStack001
 * @tc.desc: Test the functions 'SetWidth/SetHeight' of the class 'ShapeAbstractModelNG' with
 *           negative dimensions on the ViewStack.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractNegativeClampViewStack001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a circle node on the ViewStack and negative dimensions.
     * @tc.expected: All pointer is non-null.
     */
    CircleModelNG().Create();
    ShapeAbstractModelNG model;
    Dimension negativeWidth(NEGATIVE_WIDTH_VALUE);
    Dimension negativeHeight(NEGATIVE_HEIGHT_VALUE);
    /**
     * @tc.steps2: When the dimensions are negative, call the functions SetWidth and SetHeight.
     * @tc.expected: The input dimensions are clamped to zero.
     */
    model.SetWidth(negativeWidth);
    model.SetHeight(negativeHeight);
    EXPECT_DOUBLE_EQ(negativeWidth.Value(), 0.0);
    /**
     * @tc.steps3: Check the clamped dimensions, finish the node and check the calc layout
     *             constraint.
     * @tc.expected: The input dimensions, the ideal width and the ideal height are all zero.
     */
    EXPECT_DOUBLE_EQ(negativeHeight.Value(), 0.0);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    const auto& layoutConstraint = frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Width().has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Height().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Width().value().GetDimension().Value(), 0.0);
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Height().value().GetDimension().Value(), 0.0);
}

/**
 * @tc.name: ShapeAbstractNegativeClampFrameNode001
 * @tc.desc: Test the functions 'SetWidth/SetHeight' of the class 'ShapeAbstractModelNG' with
 *           negative dimensions on a frame node.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractNegativeClampFrameNode001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);

    /**
     * @tc.steps2: When the width dimension is negative, call the function SetWidth.
     * @tc.expected: The dimension is clamped to zero and the ideal width is zero.
     */
    Dimension negativeWidth(NEGATIVE_WIDTH_VALUE);
    ShapeAbstractModelNG::SetWidth(AceType::RawPtr(bundle.frameNode), negativeWidth);
    EXPECT_DOUBLE_EQ(negativeWidth.Value(), 0.0);
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Width().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Width().value().GetDimension().Value(), 0.0);

    /**
     * @tc.steps3: When the height dimension is negative, call the function SetHeight.
     * @tc.expected: The dimension is clamped to zero and the ideal height is zero.
     */
    Dimension negativeHeight(NEGATIVE_HEIGHT_VALUE);
    ShapeAbstractModelNG::SetHeight(AceType::RawPtr(bundle.frameNode), negativeHeight);
    EXPECT_DOUBLE_EQ(negativeHeight.Value(), 0.0);
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Height().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Height().value().GetDimension().Value(), 0.0);
}

/**
 * @tc.name: ShapeAbstractStrokeDashArrayResobjBattery001
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeAbstractModelNG' with a
 *           resource object array shorter than the dash array.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractStrokeDashArrayResobjBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(DASH_MOCK_VALUE));
    AddMockResourceData(ID_DIM_DASH_ARRAY_SECOND, Dimension(DASH_MOCK_SECOND_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the resource object array is shorter than the dash array, call the
     *             function SetStrokeDashArray and reload the resources.
     * @tc.expected: The preset dash array is kept unchanged.
     */
    auto mismatchBundle = CreateShapeNodeBundle();
    ASSERT_NE(mismatchBundle.pattern, nullptr);
    mismatchBundle.paintProperty->UpdateStrokeDashArray(
        { Dimension(PRESET_DASH_FIRST), Dimension(PRESET_DASH_SECOND) });
    std::vector<Dimension> mismatchSegments = { Dimension(1.0), Dimension(2.0), Dimension(3.0) };
    std::vector<RefPtr<ResourceObject>> mismatchResObjs = { CreateFloatResObj(ID_DIM_DASH_ARRAY) };
    ShapeAbstractModelNG::SetStrokeDashArray(
        AceType::RawPtr(mismatchBundle.frameNode), mismatchSegments, mismatchResObjs);
    ASSERT_NE(mismatchBundle.pattern->resourceMgr_, nullptr);
    mismatchBundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(mismatchBundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(mismatchBundle.paintProperty->GetStrokeDashArrayValue().size(), 2u);
    EXPECT_DOUBLE_EQ(mismatchBundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), PRESET_DASH_FIRST);
    EXPECT_DOUBLE_EQ(mismatchBundle.paintProperty->GetStrokeDashArrayValue()[1].Value(), PRESET_DASH_SECOND);
}

/**
 * @tc.name: ShapeAbstractStrokeDashArrayResobjBattery002
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeAbstractModelNG' with a
 *           resource object array matching the dash array on a rerenderable node.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractStrokeDashArrayResobjBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(DASH_MOCK_VALUE));
    AddMockResourceData(ID_DIM_DASH_ARRAY_SECOND, Dimension(DASH_MOCK_SECOND_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the resource object array matches the dash array, call the function
     *             SetStrokeDashArray and reload the resources.
     * @tc.expected: The dash array is updated from the resources and the render flag is set.
     */
    auto successBundle = CreateShapeNodeBundle();
    std::vector<Dimension> successSegments = { Dimension(DASH_SEGMENT_VALUE) };
    std::vector<RefPtr<ResourceObject>> successResObjs = { CreateFloatResObj(ID_DIM_DASH_ARRAY) };
    ShapeAbstractModelNG::SetStrokeDashArray(AceType::RawPtr(successBundle.frameNode), successSegments, successResObjs);
    successBundle.frameNode->SetRerenderable(true);
    successBundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(successBundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(successBundle.paintProperty->GetStrokeDashArrayValue().size(), 1u);
    EXPECT_DOUBLE_EQ(successBundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), DASH_MOCK_VALUE);
    EXPECT_TRUE(LayoutFlagHasRenderBit(successBundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractStrokeDashArrayResobjBattery003
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeAbstractModelNG' with a
 *           resource object array containing a null item.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractStrokeDashArrayResobjBattery003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(DASH_MOCK_VALUE));
    AddMockResourceData(ID_DIM_DASH_ARRAY_SECOND, Dimension(DASH_MOCK_SECOND_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the resource object array contains a null item, call the function
     *             SetStrokeDashArray and reload the resources.
     * @tc.expected: The dash value of the null item keeps the input value and the other one
     *               is updated from the resource.
     */
    auto nullItemBundle = CreateShapeNodeBundle();
    std::vector<Dimension> nullItemSegments = { Dimension(DASH_SEGMENT_VALUE), Dimension(DASH_SEGMENT_SECOND_VALUE) };
    std::vector<RefPtr<ResourceObject>> nullItemResObjs = { nullptr, CreateFloatResObj(ID_DIM_DASH_ARRAY_SECOND) };
    ShapeAbstractModelNG::SetStrokeDashArray(
        AceType::RawPtr(nullItemBundle.frameNode), nullItemSegments, nullItemResObjs);
    nullItemBundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(nullItemBundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(nullItemBundle.paintProperty->GetStrokeDashArrayValue().size(), 2u);
    EXPECT_DOUBLE_EQ(nullItemBundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), DASH_SEGMENT_VALUE);
    EXPECT_DOUBLE_EQ(nullItemBundle.paintProperty->GetStrokeDashArrayValue()[1].Value(), DASH_MOCK_SECOND_VALUE);
}

/**
 * @tc.name: ShapeAbstractStrokeDashArrayResobjBattery004
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeAbstractModelNG' with a
 *           resource object that fails to parse.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractStrokeDashArrayResobjBattery004, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(DASH_MOCK_VALUE));
    AddMockResourceData(ID_DIM_DASH_ARRAY_SECOND, Dimension(DASH_MOCK_SECOND_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the resource object fails to parse, call the function SetStrokeDashArray
     *             and reload the resources.
     * @tc.expected: The dash array is cleared to empty.
     */
    auto parseFailBundle = CreateShapeNodeBundle();
    parseFailBundle.paintProperty->UpdateStrokeDashArray({ Dimension(PRESET_DASH_FIRST) });
    std::vector<Dimension> parseFailSegments = { Dimension(DASH_SEGMENT_VALUE) };
    std::vector<RefPtr<ResourceObject>> parseFailResObjs = { CreateInvalidResObj() };
    ShapeAbstractModelNG::SetStrokeDashArray(
        AceType::RawPtr(parseFailBundle.frameNode), parseFailSegments, parseFailResObjs);
    parseFailBundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(parseFailBundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(parseFailBundle.paintProperty->GetStrokeDashArrayValue().size(), 0u);
}

/**
 * @tc.name: ShapeAbstractStrokeDashArrayResobjBattery005
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeAbstractModelNG' with
 *           both the dash array and the resource object array empty.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractStrokeDashArrayResobjBattery005, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(DASH_MOCK_VALUE));
    AddMockResourceData(ID_DIM_DASH_ARRAY_SECOND, Dimension(DASH_MOCK_SECOND_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When both arrays are empty, call the function SetStrokeDashArray and reload
     *             the resources.
     * @tc.expected: The dash array is cleared to empty.
     */
    auto emptyBundle = CreateShapeNodeBundle();
    emptyBundle.paintProperty->UpdateStrokeDashArray({ Dimension(PRESET_DASH_FIRST) });
    std::vector<Dimension> emptySegments;
    std::vector<RefPtr<ResourceObject>> emptyResObjs;
    ShapeAbstractModelNG::SetStrokeDashArray(AceType::RawPtr(emptyBundle.frameNode), emptySegments, emptyResObjs);
    emptyBundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(emptyBundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(emptyBundle.paintProperty->GetStrokeDashArrayValue().size(), 0u);
}

/**
 * @tc.name: ShapeAbstractStrokeDashArrayResobjBattery006
 * @tc.desc: Test the function 'SetStrokeDashArray' of the class 'ShapeAbstractModelNG' on a
 *           node that is not rerenderable.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractStrokeDashArrayResobjBattery006, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_DASH_ARRAY, Dimension(DASH_MOCK_VALUE));
    AddMockResourceData(ID_DIM_DASH_ARRAY_SECOND, Dimension(DASH_MOCK_SECOND_VALUE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the node is not rerenderable, call the function SetStrokeDashArray and
     *             reload the resources.
     * @tc.expected: The dash array is updated from the resources and the render flag is not set.
     */
    std::vector<Dimension> successSegments = { Dimension(DASH_SEGMENT_VALUE) };
    std::vector<RefPtr<ResourceObject>> successResObjs = { CreateFloatResObj(ID_DIM_DASH_ARRAY) };
    auto noDirtyBundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetStrokeDashArray(AceType::RawPtr(noDirtyBundle.frameNode), successSegments, successResObjs);
    noDirtyBundle.frameNode->SetRerenderable(false);
    noDirtyBundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(noDirtyBundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(noDirtyBundle.paintProperty->GetStrokeDashArrayValue().size(), 1u);
    EXPECT_DOUBLE_EQ(noDirtyBundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), DASH_MOCK_VALUE);
    EXPECT_FALSE(LayoutFlagHasRenderBit(noDirtyBundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractResobjRerenderableBattery001
 * @tc.desc: Test the function 'SetStroke' of the class 'ShapeAbstractModelNG' with a valid
 *           resource on reload when the node is rerenderable.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractResobjRerenderableBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_COLOR_STROKE, Color::RED);
    AddMockResourceData(ID_COLOR_FILL, Color::GREEN);
    AddMockResourceData(ID_COLOR_FOREGROUND, Color::GRAY);
    AddMockResourceData(ID_DOUBLE_STROKE_OPACITY, STROKE_OPACITY_RESOURCE);
    AddMockResourceData(ID_DOUBLE_FILL_OPACITY, FILL_OPACITY_RESOURCE);
    AddMockResourceData(ID_DIM_STROKE_WIDTH, Dimension(STROKE_WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_WIDTH, Dimension(WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_HEIGHT, Dimension(HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the node is rerenderable, call the function SetStroke with a color
     *             resource and reload the resources.
     * @tc.expected: The stroke color is updated and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetStroke(AceType::RawPtr(bundle.frameNode), CreateColorResObj(ID_COLOR_STROKE));
    bundle.frameNode->SetRerenderable(true);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_EQ(bundle.paintProperty->GetStrokeValue(Color::TRANSPARENT), Color::RED);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractResobjRerenderableBattery002
 * @tc.desc: Test the function 'SetFill' of the class 'ShapeAbstractModelNG' with a valid
 *           resource on reload when the node is rerenderable.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractResobjRerenderableBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_COLOR_STROKE, Color::RED);
    AddMockResourceData(ID_COLOR_FILL, Color::GREEN);
    AddMockResourceData(ID_COLOR_FOREGROUND, Color::GRAY);
    AddMockResourceData(ID_DOUBLE_STROKE_OPACITY, STROKE_OPACITY_RESOURCE);
    AddMockResourceData(ID_DOUBLE_FILL_OPACITY, FILL_OPACITY_RESOURCE);
    AddMockResourceData(ID_DIM_STROKE_WIDTH, Dimension(STROKE_WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_WIDTH, Dimension(WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_HEIGHT, Dimension(HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the node is rerenderable, call the function SetFill with a color
     *             resource and reload the resources.
     * @tc.expected: The fill and the foreground color are updated and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetFill(AceType::RawPtr(bundle.frameNode), CreateColorResObj(ID_COLOR_FILL));
    bundle.frameNode->SetRerenderable(true);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_EQ(bundle.paintProperty->GetFillValue(Color::TRANSPARENT), Color::GREEN);
    const auto& renderContext = bundle.frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->HasForegroundColor());
    EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), Color::GREEN);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractResobjRerenderableBattery003
 * @tc.desc: Test the function 'SetForegroundColor' of the class 'ShapeAbstractModelNG' with a
 *           valid resource on reload when the node is rerenderable.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractResobjRerenderableBattery003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_COLOR_STROKE, Color::RED);
    AddMockResourceData(ID_COLOR_FILL, Color::GREEN);
    AddMockResourceData(ID_COLOR_FOREGROUND, Color::GRAY);
    AddMockResourceData(ID_DOUBLE_STROKE_OPACITY, STROKE_OPACITY_RESOURCE);
    AddMockResourceData(ID_DOUBLE_FILL_OPACITY, FILL_OPACITY_RESOURCE);
    AddMockResourceData(ID_DIM_STROKE_WIDTH, Dimension(STROKE_WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_WIDTH, Dimension(WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_HEIGHT, Dimension(HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the node is rerenderable, call the function SetForegroundColor with a
     *             color resource and reload the resources.
     * @tc.expected: The fill and the foreground color are updated and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetForegroundColor(AceType::RawPtr(bundle.frameNode), CreateColorResObj(ID_COLOR_FOREGROUND));
    bundle.frameNode->SetRerenderable(true);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_EQ(bundle.paintProperty->GetFillValue(Color::TRANSPARENT), Color::GRAY);
    const auto& renderContext = bundle.frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->HasForegroundColor());
    EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), Color::GRAY);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractResobjRerenderableBattery004
 * @tc.desc: Test the function 'SetStrokeOpacity' of the class 'ShapeAbstractModelNG' with a
 *           valid resource on reload when the node is rerenderable.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractResobjRerenderableBattery004, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_COLOR_STROKE, Color::RED);
    AddMockResourceData(ID_COLOR_FILL, Color::GREEN);
    AddMockResourceData(ID_COLOR_FOREGROUND, Color::GRAY);
    AddMockResourceData(ID_DOUBLE_STROKE_OPACITY, STROKE_OPACITY_RESOURCE);
    AddMockResourceData(ID_DOUBLE_FILL_OPACITY, FILL_OPACITY_RESOURCE);
    AddMockResourceData(ID_DIM_STROKE_WIDTH, Dimension(STROKE_WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_WIDTH, Dimension(WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_HEIGHT, Dimension(HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the node is rerenderable, call the function SetStrokeOpacity with a
     *             float resource and reload the resources.
     * @tc.expected: The stroke opacity is updated and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetStrokeOpacity(
        AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_DOUBLE_STROKE_OPACITY));
    bundle.frameNode->SetRerenderable(true);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeOpacityValue(NEGATIVE_OPACITY_RESOURCE), STROKE_OPACITY_RESOURCE);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractResobjRerenderableBattery005
 * @tc.desc: Test the function 'SetFillOpacity' of the class 'ShapeAbstractModelNG' with a
 *           valid resource on reload when the node is rerenderable.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractResobjRerenderableBattery005, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_COLOR_STROKE, Color::RED);
    AddMockResourceData(ID_COLOR_FILL, Color::GREEN);
    AddMockResourceData(ID_COLOR_FOREGROUND, Color::GRAY);
    AddMockResourceData(ID_DOUBLE_STROKE_OPACITY, STROKE_OPACITY_RESOURCE);
    AddMockResourceData(ID_DOUBLE_FILL_OPACITY, FILL_OPACITY_RESOURCE);
    AddMockResourceData(ID_DIM_STROKE_WIDTH, Dimension(STROKE_WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_WIDTH, Dimension(WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_HEIGHT, Dimension(HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the node is rerenderable, call the function SetFillOpacity with a
     *             float resource and reload the resources.
     * @tc.expected: The fill opacity is updated and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetFillOpacity(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_DOUBLE_FILL_OPACITY));
    bundle.frameNode->SetRerenderable(true);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetFillOpacityValue(NEGATIVE_OPACITY_RESOURCE), FILL_OPACITY_RESOURCE);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractResobjRerenderableBattery006
 * @tc.desc: Test the function 'SetStrokeWidth' of the class 'ShapeAbstractModelNG' with a
 *           valid resource on reload when the node is rerenderable.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractResobjRerenderableBattery006, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_COLOR_STROKE, Color::RED);
    AddMockResourceData(ID_COLOR_FILL, Color::GREEN);
    AddMockResourceData(ID_COLOR_FOREGROUND, Color::GRAY);
    AddMockResourceData(ID_DOUBLE_STROKE_OPACITY, STROKE_OPACITY_RESOURCE);
    AddMockResourceData(ID_DOUBLE_FILL_OPACITY, FILL_OPACITY_RESOURCE);
    AddMockResourceData(ID_DIM_STROKE_WIDTH, Dimension(STROKE_WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_WIDTH, Dimension(WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_HEIGHT, Dimension(HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the node is rerenderable, call the function SetStrokeWidth with a
     *             dimension resource and reload the resources.
     * @tc.expected: The stroke width is updated and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetStrokeWidth(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_DIM_STROKE_WIDTH));
    bundle.frameNode->SetRerenderable(true);
    bundle.pattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(bundle.paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_RESOURCE);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractResobjRerenderableBattery007
 * @tc.desc: Test the function 'SetWidth' of the class 'ShapeAbstractModelNG' with a valid
 *           resource on reload when the node is rerenderable.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractResobjRerenderableBattery007, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_COLOR_STROKE, Color::RED);
    AddMockResourceData(ID_COLOR_FILL, Color::GREEN);
    AddMockResourceData(ID_COLOR_FOREGROUND, Color::GRAY);
    AddMockResourceData(ID_DOUBLE_STROKE_OPACITY, STROKE_OPACITY_RESOURCE);
    AddMockResourceData(ID_DOUBLE_FILL_OPACITY, FILL_OPACITY_RESOURCE);
    AddMockResourceData(ID_DIM_STROKE_WIDTH, Dimension(STROKE_WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_WIDTH, Dimension(WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_HEIGHT, Dimension(HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the node is rerenderable, call the function SetWidth with a dimension
     *             resource and reload the resources.
     * @tc.expected: The ideal width is updated and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetWidth(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_DIM_WIDTH));
    bundle.frameNode->SetRerenderable(true);
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Width().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Width().value().GetDimension().Value(), WIDTH_RESOURCE);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractResobjRerenderableBattery008
 * @tc.desc: Test the function 'SetHeight' of the class 'ShapeAbstractModelNG' with a valid
 *           resource on reload when the node is rerenderable.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractResobjRerenderableBattery008, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data and enable config change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_COLOR_STROKE, Color::RED);
    AddMockResourceData(ID_COLOR_FILL, Color::GREEN);
    AddMockResourceData(ID_COLOR_FOREGROUND, Color::GRAY);
    AddMockResourceData(ID_DOUBLE_STROKE_OPACITY, STROKE_OPACITY_RESOURCE);
    AddMockResourceData(ID_DOUBLE_FILL_OPACITY, FILL_OPACITY_RESOURCE);
    AddMockResourceData(ID_DIM_STROKE_WIDTH, Dimension(STROKE_WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_WIDTH, Dimension(WIDTH_RESOURCE));
    AddMockResourceData(ID_DIM_HEIGHT, Dimension(HEIGHT_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the node is rerenderable, call the function SetHeight with a dimension
     *             resource and reload the resources.
     * @tc.expected: The ideal height is updated and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetHeight(AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_DIM_HEIGHT));
    bundle.frameNode->SetRerenderable(true);
    bundle.pattern->resourceMgr_->ReloadResources();
    const auto& layoutConstraint = bundle.frameNode->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(layoutConstraint->selfIdealSize->Height().has_value());
    EXPECT_DOUBLE_EQ(layoutConstraint->selfIdealSize->Height().value().GetDimension().Value(), HEIGHT_RESOURCE);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}

/**
 * @tc.name: ShapeAbstractStrokeWidthResobjNegativeClamp001
 * @tc.desc: Test the function 'SetStrokeWidth' of the class 'ShapeAbstractModelNG' with a
 *           negative resource value on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractResobjTddTestNg, ShapeAbstractStrokeWidthResobjNegativeClamp001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data with a negative value and enable config
     *             change perform.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_DIM_NEGATIVE_STROKE_WIDTH, Dimension(NEGATIVE_STROKE_WIDTH_RESOURCE));
    ConfigChangePerformGuard performGuard(true);

    /**
     * @tc.steps2: When the parsed resource value is negative, call the function SetStrokeWidth
     *             and reload the resources.
     * @tc.expected: The stroke width is clamped to 1.0 vp and the render flag is set.
     */
    auto bundle = CreateShapeNodeBundle();
    ShapeAbstractModelNG::SetStrokeWidth(
        AceType::RawPtr(bundle.frameNode), CreateFloatResObj(ID_DIM_NEGATIVE_STROKE_WIDTH));
    bundle.frameNode->SetRerenderable(true);
    bundle.pattern->resourceMgr_->ReloadResources();

    EXPECT_TRUE(bundle.paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), 1.0);
    EXPECT_EQ(bundle.paintProperty->GetStrokeWidthValue().Unit(), DimensionUnit::VP);
    EXPECT_TRUE(LayoutFlagHasRenderBit(bundle.frameNode));
}
} // namespace OHOS::Ace::NG
