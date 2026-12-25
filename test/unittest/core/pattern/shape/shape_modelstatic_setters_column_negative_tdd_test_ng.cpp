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
#include <utility>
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
#include "core/components_ng/pattern/shape/line_model_ng.h"
#include "core/components_ng/pattern/shape/line_paint_property.h"
#include "core/components_ng/pattern/shape/shape_abstract_model_static.h"
#include "core/components_ng/pattern/shape/shape_container_paint_property.h"
#include "core/components_ng/pattern/shape/shape_model_static.h"
#include "core/components_ng/pattern/shape/shape_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t ID_LAMBDA_START_X = 2131;
constexpr int32_t ID_LAMBDA_START_Y = 2132;
constexpr int32_t ID_LAMBDA_END_X = 2133;
constexpr int32_t ID_LAMBDA_END_Y = 2134;
constexpr double STROKE_DASH_OFFSET_VALUE = 7.5;
constexpr double STROKE_WIDTH_VALUE = 3.5;
constexpr double STROKE_MITER_LIMIT_VALUE = 5.5;
constexpr double FILL_OPACITY_VALUE = 0.7;
constexpr double STROKE_OPACITY_VALUE = 0.6;
constexpr double VIEWPORT_LEFT_VALUE = 1.0;
constexpr double VIEWPORT_TOP_VALUE = 2.0;
constexpr double VIEWPORT_WIDTH_VALUE = 30.0;
constexpr double VIEWPORT_HEIGHT_VALUE = 40.0;
constexpr double ABSTRACT_DASH_OFFSET_VALUE = 6.5;
constexpr double ABSTRACT_MITER_LIMIT_VALUE = 7.25;
constexpr double ABSTRACT_STROKE_OPACITY_VALUE = 0.55;
constexpr double ABSTRACT_FILL_OPACITY_VALUE = 0.65;
constexpr double LINE_START_X_VALUE = 1.5;
constexpr double LINE_START_Y_VALUE = 2.5;
constexpr double LINE_END_X_VALUE = 3.5;
constexpr double LINE_END_Y_VALUE = 4.5;
constexpr double FN_LINE_START_X_VALUE = 21.5;
constexpr double FN_LINE_START_Y_VALUE = 22.5;
constexpr double FN_LINE_END_X_VALUE = 23.5;
constexpr double FN_LINE_END_Y_VALUE = 24.5;
constexpr double LAMBDA_IN_START_X = 1.0;
constexpr double LAMBDA_IN_START_Y = 2.0;
constexpr double LAMBDA_IN_END_X = 3.0;
constexpr double LAMBDA_IN_END_Y = 4.0;
constexpr double MOCK_LAMBDA_START_X = 101.0;
constexpr double MOCK_LAMBDA_START_Y = 102.0;
constexpr double MOCK_LAMBDA_END_X = 103.0;
constexpr double MOCK_LAMBDA_END_Y = 104.0;
constexpr int32_t STROKE_LINE_CAP_VALUE = 1;
constexpr int32_t STROKE_LINE_JOIN_VALUE = 2;
constexpr int32_t ABSTRACT_LINE_CAP_VALUE = 1;
constexpr int32_t ABSTRACT_LINE_JOIN_VALUE = 2;
constexpr int32_t LINE_CAP_DEFAULT = 0;
constexpr int32_t LINE_JOIN_DEFAULT = 0;
constexpr double MITER_LIMIT_DEFAULT = 4.0;
constexpr double OPACITY_DEFAULT = 1.0;
const Color STROKE_TEST_COLOR = Color(0xFF123456);
const Color FILL_TEST_COLOR = Color(0xFF00FF00);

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

// Static frontend entry: ShapeModelStatic::CreateFrameNode leaves the FrameNode off the
// ViewStack, so the frame-node-flavoured static setters take it directly.
RefPtr<FrameNode> CreateShapeContainerFrameNode()
{
    auto nodeId = ViewStackProcessor::GetInstance()->ClaimNodeId();
    auto frameNode = ShapeModelStatic::CreateFrameNode(nodeId);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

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

RefPtr<FrameNode> CreateCircleNodeOffStack()
{
    CircleModelNG().Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

RefPtr<FrameNode> CreateLineNodeOffStack()
{
    LineModelNG().Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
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

class ShapeModelstaticSettersColumnNegativeTddTestNg : public testing::Test {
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
 * @tc.name: ShapeModelStaticSettersColumnCastFalseBattery001
 * @tc.desc: Test the functions 'SetStroke/SetFill/SetStrokeDashOffset/SetStrokeLineCap/
 *           SetStrokeLineJoin/SetStrokeMiterLimit' of the class 'ShapeModelStatic' on a shape
 *           container node and a Column node with a nulled paint property, including the
 *           nullopt reset of SetFill.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeModelstaticSettersColumnNegativeTddTestNg, ShapeModelStaticSettersColumnCastFalseBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a shape container frame node and a Column node with a nulled
     *             paint property.
     * @tc.expected: All pointer is non-null.
     */
    auto shapeFrameNode = CreateShapeContainerFrameNode();
    ASSERT_NE(shapeFrameNode, nullptr);
    auto paintProperty = shapeFrameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);

    /**
     * @tc.steps2: Call the function SetStroke on the shape node and on the Column node.
     * @tc.expected: The stroke color is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelStatic::SetStroke(AceType::RawPtr(shapeFrameNode), STROKE_TEST_COLOR);
    EXPECT_EQ(paintProperty->GetStrokeValue(Color::TRANSPARENT), STROKE_TEST_COLOR);
    ShapeModelStatic::SetStroke(AceType::RawPtr(columnFrameNode), STROKE_TEST_COLOR);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps3: Call the function SetFill on the shape node and on the Column node.
     * @tc.expected: The fill and the foreground color are written on the shape node and the
     *               Column node paint property pointer stays null.
     */
    ShapeModelStatic::SetFill(AceType::RawPtr(shapeFrameNode), FILL_TEST_COLOR);
    EXPECT_EQ(paintProperty->GetFillValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    const auto& renderContext = shapeFrameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->HasForegroundColor());
    EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    ShapeModelStatic::SetFill(AceType::RawPtr(columnFrameNode), FILL_TEST_COLOR);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps4: Call the function SetFill with nullopt on the shape node and on the
     *             Column node.
     * @tc.expected: The fill is reset to the default and the foreground color is cleared and
     *               the Column node paint property pointer stays null.
     */
    ShapeModelStatic::SetFill(AceType::RawPtr(shapeFrameNode), std::nullopt);
    EXPECT_EQ(paintProperty->GetFillValue(Color::TRANSPARENT), Color::BLACK);
    EXPECT_FALSE(renderContext->HasForegroundColor());
    ShapeModelStatic::SetFill(AceType::RawPtr(columnFrameNode), std::nullopt);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps5: Call the function SetStrokeDashOffset on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelStatic::SetStrokeDashOffset(AceType::RawPtr(shapeFrameNode), Dimension(STROKE_DASH_OFFSET_VALUE));
    EXPECT_TRUE(paintProperty->HasStrokeDashOffset());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeDashOffsetValue().Value(), STROKE_DASH_OFFSET_VALUE);
    ShapeModelStatic::SetStrokeDashOffset(AceType::RawPtr(columnFrameNode), Dimension(STROKE_DASH_OFFSET_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps6: Call the function SetStrokeLineCap on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelStatic::SetStrokeLineCap(AceType::RawPtr(shapeFrameNode), STROKE_LINE_CAP_VALUE);
    EXPECT_EQ(paintProperty->GetStrokeLineCapValue(LINE_CAP_DEFAULT), STROKE_LINE_CAP_VALUE);
    ShapeModelStatic::SetStrokeLineCap(AceType::RawPtr(columnFrameNode), STROKE_LINE_CAP_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps7: Call the function SetStrokeLineJoin on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelStatic::SetStrokeLineJoin(AceType::RawPtr(shapeFrameNode), STROKE_LINE_JOIN_VALUE);
    EXPECT_EQ(paintProperty->GetStrokeLineJoinValue(LINE_JOIN_DEFAULT), STROKE_LINE_JOIN_VALUE);
    ShapeModelStatic::SetStrokeLineJoin(AceType::RawPtr(columnFrameNode), STROKE_LINE_JOIN_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps8: Call the function SetStrokeMiterLimit on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelStatic::SetStrokeMiterLimit(AceType::RawPtr(shapeFrameNode), STROKE_MITER_LIMIT_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeMiterLimitValue(MITER_LIMIT_DEFAULT), STROKE_MITER_LIMIT_VALUE);
    ShapeModelStatic::SetStrokeMiterLimit(AceType::RawPtr(columnFrameNode), STROKE_MITER_LIMIT_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
}

/**
 * @tc.name: ShapeModelStaticSettersColumnCastFalseBattery002
 * @tc.desc: Test the functions 'SetFillOpacity/SetStrokeOpacity/SetStrokeWidth/SetViewPort'
 *           of the class 'ShapeModelStatic' on a shape container node and a Column node with
 *           a nulled paint property.
 * @tc.type: FUNC
 */
HWTEST_F(
    ShapeModelstaticSettersColumnNegativeTddTestNg, ShapeModelStaticSettersColumnCastFalseBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a shape container frame node and a Column node with a nulled
     *             paint property.
     * @tc.expected: All pointer is non-null.
     */
    auto shapeFrameNode = CreateShapeContainerFrameNode();
    ASSERT_NE(shapeFrameNode, nullptr);
    auto paintProperty = shapeFrameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);

    /**
     * @tc.steps2: Call the function SetFillOpacity on the shape node and on the Column node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelStatic::SetFillOpacity(AceType::RawPtr(shapeFrameNode), FILL_OPACITY_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetFillOpacityValue(OPACITY_DEFAULT), FILL_OPACITY_VALUE);
    ShapeModelStatic::SetFillOpacity(AceType::RawPtr(columnFrameNode), FILL_OPACITY_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps3: Call the function SetStrokeOpacity on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelStatic::SetStrokeOpacity(AceType::RawPtr(shapeFrameNode), STROKE_OPACITY_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeOpacityValue(OPACITY_DEFAULT), STROKE_OPACITY_VALUE);
    ShapeModelStatic::SetStrokeOpacity(AceType::RawPtr(columnFrameNode), STROKE_OPACITY_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps4: Call the function SetStrokeWidth on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelStatic::SetStrokeWidth(AceType::RawPtr(shapeFrameNode), Dimension(STROKE_WIDTH_VALUE));
    EXPECT_TRUE(paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_VALUE);
    ShapeModelStatic::SetStrokeWidth(AceType::RawPtr(columnFrameNode), Dimension(STROKE_WIDTH_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps5: Call the function SetViewPort on the shape node and on the Column node.
     * @tc.expected: The viewBox is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeModelStatic::SetViewPort(AceType::RawPtr(shapeFrameNode), Dimension(VIEWPORT_LEFT_VALUE),
        Dimension(VIEWPORT_TOP_VALUE), Dimension(VIEWPORT_WIDTH_VALUE), Dimension(VIEWPORT_HEIGHT_VALUE));
    EXPECT_TRUE(paintProperty->HasShapeViewBox());
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Left().Value(), VIEWPORT_LEFT_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Top().Value(), VIEWPORT_TOP_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Width().Value(), VIEWPORT_WIDTH_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetShapeViewBoxValue().Height().Value(), VIEWPORT_HEIGHT_VALUE);
    ShapeModelStatic::SetViewPort(AceType::RawPtr(columnFrameNode), Dimension(VIEWPORT_LEFT_VALUE),
        Dimension(VIEWPORT_TOP_VALUE), Dimension(VIEWPORT_WIDTH_VALUE), Dimension(VIEWPORT_HEIGHT_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapeContainerPaintProperty>(), nullptr);
}

/**
 * @tc.name: ShapeAbstractModelStaticSettersColumnCastFalseBattery001
 * @tc.desc: Test the setter functions of the class 'ShapeAbstractModelStatic' on a shape node
 *           and a Column node with a nulled paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelstaticSettersColumnNegativeTddTestNg, ShapeAbstractModelStaticSettersColumnCastFalseBattery001,
    TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a shape container frame node and a Column node with a nulled
     *             paint property.
     * @tc.expected: All pointer is non-null.
     */
    auto shapeFrameNode = CreateShapeContainerFrameNode();
    ASSERT_NE(shapeFrameNode, nullptr);
    auto paintProperty = shapeFrameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);

    /**
     * @tc.steps2: Call the function SetStrokeDashOffset on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeAbstractModelStatic::SetStrokeDashOffset(
        AceType::RawPtr(shapeFrameNode), Dimension(ABSTRACT_DASH_OFFSET_VALUE));
    EXPECT_TRUE(paintProperty->HasStrokeDashOffset());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeDashOffsetValue().Value(), ABSTRACT_DASH_OFFSET_VALUE);
    ShapeAbstractModelStatic::SetStrokeDashOffset(
        AceType::RawPtr(columnFrameNode), Dimension(ABSTRACT_DASH_OFFSET_VALUE));
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps3: Call the function SetStrokeLineCap on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeAbstractModelStatic::SetStrokeLineCap(AceType::RawPtr(shapeFrameNode), ABSTRACT_LINE_CAP_VALUE);
    EXPECT_EQ(paintProperty->GetStrokeLineCapValue(LINE_CAP_DEFAULT), ABSTRACT_LINE_CAP_VALUE);
    ShapeAbstractModelStatic::SetStrokeLineCap(AceType::RawPtr(columnFrameNode), ABSTRACT_LINE_CAP_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps4: Call the function SetStrokeLineJoin on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeAbstractModelStatic::SetStrokeLineJoin(AceType::RawPtr(shapeFrameNode), ABSTRACT_LINE_JOIN_VALUE);
    EXPECT_EQ(paintProperty->GetStrokeLineJoinValue(LINE_JOIN_DEFAULT), ABSTRACT_LINE_JOIN_VALUE);
    ShapeAbstractModelStatic::SetStrokeLineJoin(AceType::RawPtr(columnFrameNode), ABSTRACT_LINE_JOIN_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps5: Call the function SetStrokeMiterLimit on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeAbstractModelStatic::SetStrokeMiterLimit(AceType::RawPtr(shapeFrameNode), ABSTRACT_MITER_LIMIT_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeMiterLimitValue(MITER_LIMIT_DEFAULT), ABSTRACT_MITER_LIMIT_VALUE);
    ShapeAbstractModelStatic::SetStrokeMiterLimit(AceType::RawPtr(columnFrameNode), ABSTRACT_MITER_LIMIT_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps6: Call the function SetStrokeOpacity on the shape node and on the Column
     *             node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeAbstractModelStatic::SetStrokeOpacity(AceType::RawPtr(shapeFrameNode), ABSTRACT_STROKE_OPACITY_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeOpacityValue(OPACITY_DEFAULT), ABSTRACT_STROKE_OPACITY_VALUE);
    ShapeAbstractModelStatic::SetStrokeOpacity(AceType::RawPtr(columnFrameNode), ABSTRACT_STROKE_OPACITY_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps7: Call the function SetFillOpacity on the shape node and on the Column node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeAbstractModelStatic::SetFillOpacity(AceType::RawPtr(shapeFrameNode), ABSTRACT_FILL_OPACITY_VALUE);
    EXPECT_DOUBLE_EQ(paintProperty->GetFillOpacityValue(OPACITY_DEFAULT), ABSTRACT_FILL_OPACITY_VALUE);
    ShapeAbstractModelStatic::SetFillOpacity(AceType::RawPtr(columnFrameNode), ABSTRACT_FILL_OPACITY_VALUE);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);

    /**
     * @tc.steps8: Call the function SetAntiAlias on the shape node and on the Column node.
     * @tc.expected: The property is written on the shape node and the Column node paint
     *               property pointer stays null.
     */
    ShapeAbstractModelStatic::SetAntiAlias(AceType::RawPtr(shapeFrameNode), false);
    EXPECT_FALSE(paintProperty->GetAntiAliasValue(true));
    ShapeAbstractModelStatic::SetAntiAlias(AceType::RawPtr(columnFrameNode), false);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<ShapePaintProperty>(), nullptr);
}

/**
 * @tc.name: LineModelNgStartEndPointCastFalseBattery001
 * @tc.desc: Test the functions 'StartPoint/EndPoint' of the class 'LineModelNG' on the
 *           ViewStack when the main frame node is a Column node with a nulled paint
 *           property and when it is a Line node.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelstaticSettersColumnNegativeTddTestNg, LineModelNgStartEndPointCastFalseBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the line model and the start and end points.
     * @tc.expected: The parameters are prepared.
     */
    LineModelNG lineModel;
    ShapePoint lineStartPoint { Dimension(LINE_START_X_VALUE), Dimension(LINE_START_Y_VALUE) };
    ShapePoint lineEndPoint { Dimension(LINE_END_X_VALUE), Dimension(LINE_END_Y_VALUE) };

    /**
     * @tc.steps2: When the main frame node is a Column node with a nulled paint property,
     *             call the functions StartPoint and EndPoint.
     * @tc.expected: The paint property pointer stays null.
     */
    {
        auto columnFrameNode = CreateColumnFrameNode();
        ASSERT_NE(columnFrameNode, nullptr);
        ViewStackProcessor::GetInstance()->Push(columnFrameNode);
        lineModel.StartPoint(lineStartPoint);
        lineModel.EndPoint(lineEndPoint);
        EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<LinePaintProperty>(), nullptr);
        ViewStackProcessor::GetInstance()->Finish();
    }

    /**
     * @tc.steps3: When the main frame node is a Line node, call the functions StartPoint and
     *             EndPoint.
     * @tc.expected: The start point and the end point are written.
     */
    {
        LineModelNG().Create();
        lineModel.StartPoint(lineStartPoint);
        lineModel.EndPoint(lineEndPoint);
        auto* lineNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
        EXPECT_NE(lineNode, nullptr);
        if (lineNode) {
            auto paintProperty = lineNode->GetPaintProperty<LinePaintProperty>();
            EXPECT_NE(paintProperty, nullptr);
            if (paintProperty) {
                EXPECT_TRUE(paintProperty->HasStartPoint());
                EXPECT_DOUBLE_EQ(paintProperty->GetStartPointValue().first.Value(), LINE_START_X_VALUE);
                EXPECT_DOUBLE_EQ(paintProperty->GetStartPointValue().second.Value(), LINE_START_Y_VALUE);
                EXPECT_TRUE(paintProperty->HasEndPoint());
                EXPECT_DOUBLE_EQ(paintProperty->GetEndPointValue().first.Value(), LINE_END_X_VALUE);
                EXPECT_DOUBLE_EQ(paintProperty->GetEndPointValue().second.Value(), LINE_END_Y_VALUE);
            }
        }
        ViewStackProcessor::GetInstance()->Finish();
    }
}

/**
 * @tc.name: LineModelNgStartEndPointCastFalseBattery002
 * @tc.desc: Test the functions 'StartPoint/EndPoint' of the class 'LineModelNG' with the
 *           frameNode parameter when the frame node is a Column node with a nulled paint
 *           property and when it is a Line node.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelstaticSettersColumnNegativeTddTestNg, LineModelNgStartEndPointCastFalseBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the start and end points.
     * @tc.expected: The parameters are prepared.
     */
    ShapePoint lineStartPoint { Dimension(LINE_START_X_VALUE), Dimension(LINE_START_Y_VALUE) };
    ShapePoint lineEndPoint { Dimension(LINE_END_X_VALUE), Dimension(LINE_END_Y_VALUE) };

    /**
     * @tc.steps2: When the frameNode is a Column node with a nulled paint property, call the
     *             functions StartPoint and EndPoint.
     * @tc.expected: The paint property pointer stays null.
     */
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);
    LineModelNG::StartPoint(AceType::RawPtr(columnFrameNode), lineStartPoint);
    LineModelNG::EndPoint(AceType::RawPtr(columnFrameNode), lineEndPoint);
    EXPECT_EQ(columnFrameNode->GetPaintPropertyPtr<LinePaintProperty>(), nullptr);

    /**
     * @tc.steps3: When the frameNode is a Line node, call the functions StartPoint and
     *             EndPoint with distinguishable values.
     * @tc.expected: The start point and the end point are written with the new values.
     */
    {
        LineModelNG().Create();
        auto lineNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
        EXPECT_NE(lineNode, nullptr);
        ViewStackProcessor::GetInstance()->Finish();
        if (lineNode) {
            LineModelNG::StartPoint(AceType::RawPtr(lineNode),
                ShapePoint(Dimension(FN_LINE_START_X_VALUE), Dimension(FN_LINE_START_Y_VALUE)));
            LineModelNG::EndPoint(
                AceType::RawPtr(lineNode), ShapePoint(Dimension(FN_LINE_END_X_VALUE), Dimension(FN_LINE_END_Y_VALUE)));
            auto paintProperty = lineNode->GetPaintProperty<LinePaintProperty>();
            EXPECT_NE(paintProperty, nullptr);
            if (paintProperty) {
                EXPECT_TRUE(paintProperty->HasStartPoint());
                EXPECT_DOUBLE_EQ(paintProperty->GetStartPointValue().first.Value(), FN_LINE_START_X_VALUE);
                EXPECT_DOUBLE_EQ(paintProperty->GetStartPointValue().second.Value(), FN_LINE_START_Y_VALUE);
                EXPECT_TRUE(paintProperty->HasEndPoint());
                EXPECT_DOUBLE_EQ(paintProperty->GetEndPointValue().first.Value(), FN_LINE_END_X_VALUE);
                EXPECT_DOUBLE_EQ(paintProperty->GetEndPointValue().second.Value(), FN_LINE_END_Y_VALUE);
            }
        }
    }
}

/**
 * @tc.name: LineModelNgResobjLambdaCastFalseBattery001
 * @tc.desc: Test the functions 'StartPoint/EndPoint' of the class 'LineModelNG' with resource
 *           objects on reload.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelstaticSettersColumnNegativeTddTestNg, LineModelNgResobjLambdaCastFalseBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize the mock resource data, the resource object arrays and the
     *             start and end points.
     * @tc.expected: The mock resources are prepared.
     */
    ResetMockResourceData();
    AddMockResourceData(ID_LAMBDA_START_X, Dimension(MOCK_LAMBDA_START_X));
    AddMockResourceData(ID_LAMBDA_START_Y, Dimension(MOCK_LAMBDA_START_Y));
    AddMockResourceData(ID_LAMBDA_END_X, Dimension(MOCK_LAMBDA_END_X));
    AddMockResourceData(ID_LAMBDA_END_Y, Dimension(MOCK_LAMBDA_END_Y));
    ConfigChangePerformGuard performGuard(true);

    std::vector<RefPtr<ResourceObject>> startResObjs = { CreateFloatResObj(ID_LAMBDA_START_X),
        CreateFloatResObj(ID_LAMBDA_START_Y) };
    std::vector<RefPtr<ResourceObject>> endResObjs = { CreateFloatResObj(ID_LAMBDA_END_X),
        CreateFloatResObj(ID_LAMBDA_END_Y) };
    ShapePoint lambdaStart { Dimension(LAMBDA_IN_START_X), Dimension(LAMBDA_IN_START_Y) };
    ShapePoint lambdaEnd { Dimension(LAMBDA_IN_END_X), Dimension(LAMBDA_IN_END_Y) };

    /**
     * @tc.steps2: When the registered node is a Circle node with a nulled paint property,
     *             call the functions StartPoint and EndPoint with the resource objects and
     *             reload the resources.
     * @tc.expected: The paint property update is skipped and the render flag is not set.
     */
    auto circleNode = CreateCircleNodeOffStack();
    ASSERT_NE(circleNode, nullptr);
    circleNode->paintProperty_ = nullptr;
    circleNode->SetRerenderable(false);
    LineModelNG::StartPoint(AceType::RawPtr(circleNode), lambdaStart, startResObjs);
    LineModelNG::EndPoint(AceType::RawPtr(circleNode), lambdaEnd, endResObjs);
    auto circlePattern = circleNode->GetPattern<ShapePattern>();
    ASSERT_NE(circlePattern, nullptr);
    ASSERT_NE(circlePattern->resourceMgr_, nullptr);
    circlePattern->resourceMgr_->ReloadResources();
    EXPECT_EQ(circleNode->GetPaintPropertyPtr<LinePaintProperty>(), nullptr);
    EXPECT_FALSE(LayoutFlagHasRenderBit(circleNode));

    /**
     * @tc.steps3: When the registered node is a Line node, call the functions StartPoint and
     *             EndPoint with the resource objects and reload the resources.
     * @tc.expected: The start point and the end point are updated from the mock resources
     *               and the render flag is set.
     */
    auto lineNode = CreateLineNodeOffStack();
    ASSERT_NE(lineNode, nullptr);
    auto linePaintProperty = lineNode->GetPaintProperty<LinePaintProperty>();
    ASSERT_NE(linePaintProperty, nullptr);
    lineNode->SetRerenderable(true);
    LineModelNG::StartPoint(AceType::RawPtr(lineNode), lambdaStart, startResObjs);
    LineModelNG::EndPoint(AceType::RawPtr(lineNode), lambdaEnd, endResObjs);
    auto linePattern = lineNode->GetPattern<ShapePattern>();
    ASSERT_NE(linePattern, nullptr);
    ASSERT_NE(linePattern->resourceMgr_, nullptr);
    linePattern->resourceMgr_->ReloadResources();
    EXPECT_TRUE(linePaintProperty->HasStartPoint());
    EXPECT_DOUBLE_EQ(linePaintProperty->GetStartPointValue().first.Value(), MOCK_LAMBDA_START_X);
    EXPECT_DOUBLE_EQ(linePaintProperty->GetStartPointValue().second.Value(), MOCK_LAMBDA_START_Y);
    EXPECT_TRUE(linePaintProperty->HasEndPoint());
    EXPECT_DOUBLE_EQ(linePaintProperty->GetEndPointValue().first.Value(), MOCK_LAMBDA_END_X);
    EXPECT_DOUBLE_EQ(linePaintProperty->GetEndPointValue().second.Value(), MOCK_LAMBDA_END_Y);
    EXPECT_TRUE(LayoutFlagHasRenderBit(lineNode));
}
} // namespace OHOS::Ace::NG
