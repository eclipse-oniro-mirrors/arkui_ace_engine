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

#include "gtest/gtest.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/dimension.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/shape/shape_container_paint_property.h"
#include "core/components_ng/pattern/shape/shape_container_pattern.h"
#include "core/components_ng/pattern/shape/shape_model_static.h"
#include "core/components_ng/render/render_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t STROKE_LINE_CAP_VALUE = 1;
constexpr int32_t STROKE_LINE_CAP_TRIGGER = 1;
constexpr int32_t STROKE_LINE_JOIN_VALUE = 2;
constexpr int32_t STROKE_LINE_JOIN_TRIGGER = 0;
constexpr int32_t LINE_CAP_DEFAULT = 0;
constexpr int32_t LINE_JOIN_DEFAULT = 0;
constexpr double STROKE_DASH_OFFSET_VALUE = 7.5;
constexpr double STROKE_WIDTH_VALUE = 6.5;
constexpr double STROKE_MITER_LIMIT_VALUE = 5.0;
constexpr double FILL_OPACITY_VALUE = 0.6;
constexpr double STROKE_OPACITY_VALUE = 0.4;
constexpr double MITER_LIMIT_DEFAULT = 4.0;
constexpr double OPACITY_DEFAULT = 1.0;
const Color STROKE_TEST_COLOR = Color(0xFF123456);
const Color FILL_TEST_COLOR = Color(0xFF654321);

// ShapeModelStatic::CreateFrameNode leaves the FrameNode off the ViewStack and the pattern
// and paint property chains stay available for assertions.
RefPtr<FrameNode> CreateShapeContainerFrameNode()
{
    auto nodeId = ViewStackProcessor::GetInstance()->ClaimNodeId();
    auto frameNode = ShapeModelStatic::CreateFrameNode(nodeId);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}
} // namespace

class ShapeModelStaticNullRobustTddTestNg : public testing::Test {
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
 * @tc.name: ShapeModelStaticNullFrameNodeSettersBattery001
 * @tc.desc: Test the functions 'SetStroke/SetFill' of the class 'ShapeModelStatic' with a null
 *           frameNode, with a value and with nullopt.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticNullRobustTddTestNg, ShapeModelStaticNullFrameNodeSettersBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto shapeFrameNode = CreateShapeContainerFrameNode();
    ASSERT_NE(shapeFrameNode, nullptr);
    auto pattern = shapeFrameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = shapeFrameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    /**
     * @tc.steps2: Call the function SetStroke with a null frameNode, with a color value and
     *             with nullopt.
     * @tc.expected: The null call returns safely, the color is written and the nullopt reset
     *               clears the property.
     */
    ShapeModelStatic::SetStroke(nullptr, STROKE_TEST_COLOR);
    EXPECT_FALSE(paintProperty->HasStroke());
    ShapeModelStatic::SetStroke(AceType::RawPtr(shapeFrameNode), STROKE_TEST_COLOR);
    ASSERT_TRUE(paintProperty->HasStroke());
    EXPECT_EQ(paintProperty->GetStrokeValue(Color::TRANSPARENT), STROKE_TEST_COLOR);
    ShapeModelStatic::SetStroke(nullptr, std::nullopt);
    EXPECT_TRUE(paintProperty->HasStroke());
    ShapeModelStatic::SetStroke(AceType::RawPtr(shapeFrameNode), std::nullopt);
    EXPECT_FALSE(paintProperty->HasStroke());

    /**
     * @tc.steps3: Call the function SetFill with a null frameNode, with a color value and
     *             with nullopt.
     * @tc.expected: The null call returns safely, the fill and the foreground color are
     *               written and the nullopt reset clears them.
     */
    const auto& renderContext = shapeFrameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_FALSE(renderContext->HasForegroundColor());
    ShapeModelStatic::SetFill(nullptr, FILL_TEST_COLOR);
    EXPECT_FALSE(paintProperty->HasFill());
    EXPECT_FALSE(renderContext->HasForegroundColor());
    ShapeModelStatic::SetFill(AceType::RawPtr(shapeFrameNode), FILL_TEST_COLOR);
    ASSERT_TRUE(paintProperty->HasFill());
    EXPECT_EQ(paintProperty->GetFillValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    EXPECT_TRUE(renderContext->HasForegroundColor());
    ShapeModelStatic::SetFill(nullptr, std::nullopt);
    EXPECT_TRUE(paintProperty->HasFill());
    EXPECT_EQ(paintProperty->GetFillValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    ShapeModelStatic::SetFill(AceType::RawPtr(shapeFrameNode), std::nullopt);
    ASSERT_TRUE(paintProperty->HasFill());
    EXPECT_EQ(paintProperty->GetFillValue(Color::TRANSPARENT), Color::BLACK);
    EXPECT_FALSE(renderContext->HasForegroundColor());
}

/**
 * @tc.name: ShapeModelStaticNullFrameNodeSettersBattery002
 * @tc.desc: Test the functions 'SetStrokeDashOffset/SetStrokeLineCap/SetStrokeLineJoin/
 *           SetStrokeMiterLimit' of the class 'ShapeModelStatic' with a null frameNode, with
 *           a value and with nullopt.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticNullRobustTddTestNg, ShapeModelStaticNullFrameNodeSettersBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto shapeFrameNode = CreateShapeContainerFrameNode();
    ASSERT_NE(shapeFrameNode, nullptr);
    auto pattern = shapeFrameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = shapeFrameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    /**
     * @tc.steps2: Set the stroke dash offset with the function SetStrokeDashOffset, call the
     *             reset with a null frameNode and reset it on the shape node.
     * @tc.expected: The value is written, the null reset returns safely and the nullopt reset
     *               keeps the property set with the default 0.0 vp value.
     */
    ShapeModelStatic::SetStrokeDashOffset(AceType::RawPtr(shapeFrameNode), Dimension(STROKE_DASH_OFFSET_VALUE));
    ASSERT_TRUE(paintProperty->HasStrokeDashOffset());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeDashOffsetValue().Value(), STROKE_DASH_OFFSET_VALUE);
    ShapeModelStatic::SetStrokeDashOffset(nullptr, std::nullopt);
    EXPECT_TRUE(paintProperty->HasStrokeDashOffset());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeDashOffsetValue().Value(), STROKE_DASH_OFFSET_VALUE);
    ShapeModelStatic::SetStrokeDashOffset(AceType::RawPtr(shapeFrameNode), std::nullopt);
    EXPECT_FALSE(paintProperty->HasStrokeDashOffset());

    /**
     * @tc.steps3: Call the function SetStrokeLineCap with a null frameNode, with a value and
     *             with nullopt.
     * @tc.expected: The null call returns safely, the value is written and the nullopt reset
     *               clears the property.
     */
    ShapeModelStatic::SetStrokeLineCap(nullptr, STROKE_LINE_CAP_TRIGGER);
    EXPECT_FALSE(paintProperty->HasStrokeLineCap());
    ShapeModelStatic::SetStrokeLineCap(AceType::RawPtr(shapeFrameNode), STROKE_LINE_CAP_VALUE);
    ASSERT_TRUE(paintProperty->HasStrokeLineCap());
    EXPECT_EQ(paintProperty->GetStrokeLineCapValue(LINE_CAP_DEFAULT), STROKE_LINE_CAP_VALUE);
    ShapeModelStatic::SetStrokeLineCap(nullptr, std::nullopt);
    EXPECT_TRUE(paintProperty->HasStrokeLineCap());
    ShapeModelStatic::SetStrokeLineCap(AceType::RawPtr(shapeFrameNode), std::nullopt);
    EXPECT_FALSE(paintProperty->HasStrokeLineCap());

    /**
     * @tc.steps4: Call the function SetStrokeLineJoin with a null frameNode, with a value
     *             and with nullopt.
     * @tc.expected: The null call returns safely, the value is written and the nullopt reset
     *               clears the property.
     */
    ShapeModelStatic::SetStrokeLineJoin(nullptr, STROKE_LINE_JOIN_TRIGGER);
    EXPECT_FALSE(paintProperty->HasStrokeLineJoin());
    ShapeModelStatic::SetStrokeLineJoin(AceType::RawPtr(shapeFrameNode), STROKE_LINE_JOIN_VALUE);
    ASSERT_TRUE(paintProperty->HasStrokeLineJoin());
    EXPECT_EQ(paintProperty->GetStrokeLineJoinValue(LINE_JOIN_DEFAULT), STROKE_LINE_JOIN_VALUE);
    ShapeModelStatic::SetStrokeLineJoin(nullptr, std::nullopt);
    EXPECT_TRUE(paintProperty->HasStrokeLineJoin());
    ShapeModelStatic::SetStrokeLineJoin(AceType::RawPtr(shapeFrameNode), std::nullopt);
    EXPECT_FALSE(paintProperty->HasStrokeLineJoin());

    /**
     * @tc.steps5: Call the function SetStrokeMiterLimit with a null frameNode, with a value
     *             and with nullopt.
     * @tc.expected: The null call returns safely, the value is written and the nullopt reset
     *               clears the property.
     */
    ShapeModelStatic::SetStrokeMiterLimit(nullptr, STROKE_MITER_LIMIT_VALUE);
    EXPECT_FALSE(paintProperty->HasStrokeMiterLimit());
    ShapeModelStatic::SetStrokeMiterLimit(AceType::RawPtr(shapeFrameNode), STROKE_MITER_LIMIT_VALUE);
    ASSERT_TRUE(paintProperty->HasStrokeMiterLimit());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeMiterLimitValue(MITER_LIMIT_DEFAULT), STROKE_MITER_LIMIT_VALUE);
    ShapeModelStatic::SetStrokeMiterLimit(nullptr, std::nullopt);
    EXPECT_TRUE(paintProperty->HasStrokeMiterLimit());
    ShapeModelStatic::SetStrokeMiterLimit(AceType::RawPtr(shapeFrameNode), std::nullopt);
    EXPECT_FALSE(paintProperty->HasStrokeMiterLimit());
}

/**
 * @tc.name: ShapeModelStaticNullFrameNodeSettersBattery003
 * @tc.desc: Test the functions 'SetFillOpacity/SetStrokeOpacity/SetStrokeWidth' of the class
 *           'ShapeModelStatic' with a null frameNode, with a value and with nullopt.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeModelStaticNullRobustTddTestNg, ShapeModelStaticNullFrameNodeSettersBattery003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto shapeFrameNode = CreateShapeContainerFrameNode();
    ASSERT_NE(shapeFrameNode, nullptr);
    auto pattern = shapeFrameNode->GetPattern<ShapeContainerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = shapeFrameNode->GetPaintProperty<ShapeContainerPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    /**
     * @tc.steps2: Call the function SetFillOpacity with a null frameNode, with a value and
     *             with nullopt.
     * @tc.expected: The null call returns safely, the value is written and the nullopt reset
     *               clears the property.
     */
    ShapeModelStatic::SetFillOpacity(nullptr, FILL_OPACITY_VALUE);
    EXPECT_FALSE(paintProperty->HasFillOpacity());
    ShapeModelStatic::SetFillOpacity(AceType::RawPtr(shapeFrameNode), FILL_OPACITY_VALUE);
    ASSERT_TRUE(paintProperty->HasFillOpacity());
    EXPECT_DOUBLE_EQ(paintProperty->GetFillOpacityValue(OPACITY_DEFAULT), FILL_OPACITY_VALUE);
    ShapeModelStatic::SetFillOpacity(nullptr, std::nullopt);
    EXPECT_TRUE(paintProperty->HasFillOpacity());
    ShapeModelStatic::SetFillOpacity(AceType::RawPtr(shapeFrameNode), std::nullopt);
    EXPECT_FALSE(paintProperty->HasFillOpacity());

    /**
     * @tc.steps3: Call the function SetStrokeOpacity with a null frameNode, with a value and
     *             with nullopt.
     * @tc.expected: The null call returns safely, the value is written and the nullopt reset
     *               clears the property.
     */
    ShapeModelStatic::SetStrokeOpacity(nullptr, STROKE_OPACITY_VALUE);
    EXPECT_FALSE(paintProperty->HasStrokeOpacity());
    ShapeModelStatic::SetStrokeOpacity(AceType::RawPtr(shapeFrameNode), STROKE_OPACITY_VALUE);
    ASSERT_TRUE(paintProperty->HasStrokeOpacity());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeOpacityValue(OPACITY_DEFAULT), STROKE_OPACITY_VALUE);
    ShapeModelStatic::SetStrokeOpacity(nullptr, std::nullopt);
    EXPECT_TRUE(paintProperty->HasStrokeOpacity());
    ShapeModelStatic::SetStrokeOpacity(AceType::RawPtr(shapeFrameNode), std::nullopt);
    EXPECT_FALSE(paintProperty->HasStrokeOpacity());

    /**
     * @tc.steps4: Set the stroke width with the function SetStrokeWidth, call the reset
     *             with a null frameNode and reset it on the shape node.
     * @tc.expected: The value is written, the null reset returns safely and the reset clears
     *               the property.
     */
    ShapeModelStatic::SetStrokeWidth(AceType::RawPtr(shapeFrameNode), Dimension(STROKE_WIDTH_VALUE));
    ASSERT_TRUE(paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_VALUE);
    ShapeModelStatic::SetStrokeWidth(nullptr, std::nullopt);
    EXPECT_TRUE(paintProperty->HasStrokeWidth());
    ShapeModelStatic::SetStrokeWidth(AceType::RawPtr(shapeFrameNode), std::nullopt);
    EXPECT_FALSE(paintProperty->HasStrokeWidth());
}
} // namespace OHOS::Ace::NG
