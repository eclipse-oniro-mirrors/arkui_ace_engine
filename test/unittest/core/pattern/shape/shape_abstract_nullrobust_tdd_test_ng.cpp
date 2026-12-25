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
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/dimension.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/common/resource/resource_object.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/shape/circle_model_ng.h"
#include "core/components_ng/pattern/shape/shape_abstract_model_ng.h"
#include "core/components_ng/pattern/shape/shape_paint_property.h"
#include "core/components_ng/pattern/shape/shape_pattern.h"
#include "core/components_ng/render/render_context.h"
#include "core/components_v2/inspector/inspector_constants.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr double STROKE_DASH_OFFSET_VALUE = 5.0;
constexpr int32_t STROKE_LINE_CAP_VALUE = 2;
constexpr int32_t STROKE_LINE_JOIN_VALUE = 1;
constexpr double STROKE_MITER_LIMIT_VALUE = 7.5;
constexpr double STROKE_OPACITY_VALUE = 0.7;
constexpr double FILL_OPACITY_VALUE = 0.3;
constexpr double STROKE_WIDTH_VALUE = 9.0;
constexpr double STROKE_WIDTH_FN_NULL_VALUE = 11.0;
constexpr double STROKE_DASH_ARRAY_FIRST = 2.0;
constexpr double STROKE_DASH_ARRAY_SECOND = 3.0;
const Color STROKE_TEST_COLOR = Color(0xFF111111);
const Color FILL_TEST_COLOR = Color(0xFF222222);
const Color FOREGROUND_TEST_COLOR = Color(0xFF333333);
const Color FILL_FN_TEST_COLOR = Color(0xFF444444);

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

// Finish inside the helper pops the node, so the caller receives it off the ViewStack.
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

// Column node mounts the base Pattern, so GetPattern<ShapePattern>() resolves to null.
RefPtr<FrameNode> CreateColumnFrameNode()
{
    auto nodeId = ViewStackProcessor::GetInstance()->ClaimNodeId();
    auto frameNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, nodeId, AceType::MakeRefPtr<NG::Pattern>());
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}
} // namespace

class ShapeAbstractNullRobustTddTestNg : public testing::Test {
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
 * @tc.name: ShapeAbstractNullRobustBattery001
 * @tc.desc: Test the setter functions of the class 'ShapeAbstractModelNG' when the ViewStack
 *           is empty.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractNullRobustTddTestNg, ShapeAbstractNullRobustBattery001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters and clear the visual state so that
     *             SetForegroundColor passes the visual-state gate.
     * @tc.expected: All pointer is non-null.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);
    ASSERT_NE(bundle.paintProperty, nullptr);
    const auto& renderContext = bundle.frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    ViewStackProcessor::GetInstance()->ClearVisualState();
    ShapeAbstractModelNG model;

    /**
     * @tc.steps2: When the ViewStack is empty, call the property setters such as SetStroke,
     *             SetFill, SetForegroundColor, SetStrokeWidth and SetAntiAlias on the model.
     * @tc.expected: All setters early-return and no property is written.
     */
    ViewStackProcessor::GetInstance()->ClearStack();

    model.SetStroke(STROKE_TEST_COLOR);
    EXPECT_FALSE(bundle.paintProperty->HasStroke());

    model.SetFill(FILL_TEST_COLOR);
    EXPECT_FALSE(bundle.paintProperty->HasFill());
    EXPECT_FALSE(renderContext->HasForegroundColor());

    model.SetForegroundColor(FOREGROUND_TEST_COLOR);
    EXPECT_FALSE(bundle.paintProperty->HasFill());
    EXPECT_FALSE(renderContext->HasForegroundColor());

    model.SetStrokeDashOffset(Dimension(STROKE_DASH_OFFSET_VALUE));
    EXPECT_FALSE(bundle.paintProperty->HasStrokeDashOffset());

    model.SetStrokeLineCap(STROKE_LINE_CAP_VALUE);
    EXPECT_FALSE(bundle.paintProperty->HasStrokeLineCap());

    model.SetStrokeLineJoin(STROKE_LINE_JOIN_VALUE);
    EXPECT_FALSE(bundle.paintProperty->HasStrokeLineJoin());

    model.SetStrokeMiterLimit(STROKE_MITER_LIMIT_VALUE);
    EXPECT_FALSE(bundle.paintProperty->HasStrokeMiterLimit());

    model.SetStrokeOpacity(STROKE_OPACITY_VALUE);
    EXPECT_FALSE(bundle.paintProperty->HasStrokeOpacity());

    model.SetFillOpacity(FILL_OPACITY_VALUE);
    EXPECT_FALSE(bundle.paintProperty->HasFillOpacity());

    model.SetStrokeWidth(Dimension(STROKE_WIDTH_VALUE));
    EXPECT_FALSE(bundle.paintProperty->HasStrokeWidth());

    model.SetStrokeDashArray({ Dimension(STROKE_DASH_ARRAY_FIRST), Dimension(STROKE_DASH_ARRAY_SECOND) });
    EXPECT_FALSE(bundle.paintProperty->HasStrokeDashArray());

    model.SetAntiAlias(false);
    EXPECT_TRUE(bundle.paintProperty->GetAntiAliasValue(true));

    ViewStackProcessor::GetInstance()->ClearStack();
}

/**
 * @tc.name: ShapeAbstractNullRobustBattery002
 * @tc.desc: Test the setter functions of the class 'ShapeAbstractModelNG' when the shape
 *           frame node is pushed onto the ViewStack.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractNullRobustTddTestNg, ShapeAbstractNullRobustBattery002, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters and clear the visual state so that
     *             SetForegroundColor passes the visual-state gate.
     * @tc.expected: All pointer is non-null.
     */
    auto bundle = CreateShapeNodeBundle();
    ASSERT_NE(bundle.frameNode, nullptr);
    ASSERT_NE(bundle.paintProperty, nullptr);
    const auto& renderContext = bundle.frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    ViewStackProcessor::GetInstance()->ClearVisualState();
    ShapeAbstractModelNG model;

    /**
     * @tc.steps2: When the shape frame node is pushed onto the ViewStack, call the same setters.
     * @tc.expected: All properties are written and round-trip the given values.
     */
    ViewStackProcessor::GetInstance()->Push(bundle.frameNode);
    model.SetStroke(STROKE_TEST_COLOR);
    EXPECT_EQ(bundle.paintProperty->GetStrokeValue(Color::TRANSPARENT), STROKE_TEST_COLOR);
    model.SetFill(FILL_TEST_COLOR);
    EXPECT_EQ(bundle.paintProperty->GetFillValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    EXPECT_TRUE(renderContext->HasForegroundColor());
    EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), FILL_TEST_COLOR);
    model.SetForegroundColor(FOREGROUND_TEST_COLOR);
    EXPECT_EQ(bundle.paintProperty->GetFillValue(Color::TRANSPARENT), FOREGROUND_TEST_COLOR);
    EXPECT_EQ(renderContext->GetForegroundColorValue(Color::TRANSPARENT), FOREGROUND_TEST_COLOR);
    EXPECT_TRUE(renderContext->HasForegroundColorFlag());
    EXPECT_TRUE(renderContext->GetForegroundColorFlagValue());
    model.SetStrokeDashOffset(Dimension(STROKE_DASH_OFFSET_VALUE));
    EXPECT_TRUE(bundle.paintProperty->HasStrokeDashOffset());
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashOffsetValue().Value(), STROKE_DASH_OFFSET_VALUE);
    model.SetStrokeLineCap(STROKE_LINE_CAP_VALUE);
    EXPECT_EQ(bundle.paintProperty->GetStrokeLineCapValue(0), STROKE_LINE_CAP_VALUE);
    model.SetStrokeLineJoin(STROKE_LINE_JOIN_VALUE);
    EXPECT_EQ(bundle.paintProperty->GetStrokeLineJoinValue(0), STROKE_LINE_JOIN_VALUE);
    model.SetStrokeMiterLimit(STROKE_MITER_LIMIT_VALUE);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeMiterLimitValue(4.0), STROKE_MITER_LIMIT_VALUE);
    model.SetStrokeOpacity(STROKE_OPACITY_VALUE);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeOpacityValue(1.0), STROKE_OPACITY_VALUE);
    model.SetFillOpacity(FILL_OPACITY_VALUE);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetFillOpacityValue(1.0), FILL_OPACITY_VALUE);
    model.SetStrokeWidth(Dimension(STROKE_WIDTH_VALUE));
    EXPECT_TRUE(bundle.paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_VALUE);
    model.SetStrokeDashArray({ Dimension(STROKE_DASH_ARRAY_FIRST), Dimension(STROKE_DASH_ARRAY_SECOND) });
    EXPECT_TRUE(bundle.paintProperty->HasStrokeDashArray());
    EXPECT_EQ(bundle.paintProperty->GetStrokeDashArrayValue().size(), 2u);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[0].Value(), STROKE_DASH_ARRAY_FIRST);
    EXPECT_DOUBLE_EQ(bundle.paintProperty->GetStrokeDashArrayValue()[1].Value(), STROKE_DASH_ARRAY_SECOND);
    model.SetAntiAlias(false);
    EXPECT_FALSE(bundle.paintProperty->GetAntiAliasValue(true));
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ShapeAbstractNullRobustBattery003
 * @tc.desc: Test the functions 'SetFill/SetStrokeWidth' of the class 'ShapeAbstractModelNG'
 *           when the frameNode is null and on a shape frame node.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractNullRobustTddTestNg, ShapeAbstractNullRobustBattery003, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a shape node bundle for the frameNode-parameter setters.
     * @tc.expected: All pointer is non-null.
     */
    auto fnBundle = CreateShapeNodeBundle();
    ASSERT_NE(fnBundle.frameNode, nullptr);
    ASSERT_NE(fnBundle.paintProperty, nullptr);
    const auto& fnRenderContext = fnBundle.frameNode->GetRenderContext();
    ASSERT_NE(fnRenderContext, nullptr);

    /**
     * @tc.steps2: When the frameNode is null, call the functions SetFill and SetStrokeWidth.
     * @tc.expected: The setters early-return without crash and no property is written.
     */
    ShapeAbstractModelNG::SetFill(nullptr, FILL_FN_TEST_COLOR);
    EXPECT_FALSE(fnBundle.paintProperty->HasFill());
    EXPECT_FALSE(fnRenderContext->HasForegroundColor());
    /**
     * @tc.steps3: When the frameNode is non-null, call the functions SetFill and SetStrokeWidth.
     * @tc.expected: The properties are written as expected.
     */
    ShapeAbstractModelNG::SetFill(AceType::RawPtr(fnBundle.frameNode), FILL_FN_TEST_COLOR);
    EXPECT_EQ(fnBundle.paintProperty->GetFillValue(Color::TRANSPARENT), FILL_FN_TEST_COLOR);
    EXPECT_TRUE(fnRenderContext->HasForegroundColor());
    EXPECT_EQ(fnRenderContext->GetForegroundColorValue(Color::TRANSPARENT), FILL_FN_TEST_COLOR);

    ShapeAbstractModelNG::SetStrokeWidth(nullptr, Dimension(STROKE_WIDTH_FN_NULL_VALUE));
    EXPECT_FALSE(fnBundle.paintProperty->HasStrokeWidth());
    ShapeAbstractModelNG::SetStrokeWidth(AceType::RawPtr(fnBundle.frameNode), Dimension(STROKE_WIDTH_FN_NULL_VALUE));
    EXPECT_TRUE(fnBundle.paintProperty->HasStrokeWidth());
    EXPECT_DOUBLE_EQ(fnBundle.paintProperty->GetStrokeWidthValue().Value(), STROKE_WIDTH_FN_NULL_VALUE);
}

/**
 * @tc.name: ShapeAbstractNullRobustBattery004
 * @tc.desc: Test the resource-object setters of the class 'ShapeAbstractModelNG' when
 *           GetPattern<ShapePattern>() of the Column node is null.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractNullRobustTddTestNg, ShapeAbstractNullRobustBattery004, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a Column node mounting the base Pattern and a resource object for
     *             the resource-object setters.
     * @tc.expected: The base pattern pointer is non-null and resourceMgr_ is null.
     */
    ConfigChangePerformGuard performGuard(true);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    auto columnFrameNode = CreateColumnFrameNode();
    ASSERT_NE(columnFrameNode, nullptr);
    auto columnBasePattern = columnFrameNode->GetPattern<Pattern>();
    ASSERT_NE(columnBasePattern, nullptr);
    ASSERT_EQ(columnFrameNode->GetPattern<ShapePattern>(), nullptr);
    ASSERT_EQ(columnBasePattern->resourceMgr_, nullptr);

    /**
     * @tc.steps2: When GetPattern<ShapePattern>() of the Column node is null, call the
     *             resource-object setters with the resource object.
     * @tc.expected: All setters early-return and resourceMgr_ stays null.
     */
    std::vector<Dimension> dashSegments = { Dimension(STROKE_DASH_ARRAY_FIRST), Dimension(STROKE_DASH_ARRAY_SECOND) };
    std::vector<RefPtr<ResourceObject>> dashResObjArray = { resObj, resObj };
    ShapeAbstractModelNG::SetStrokeDashArray(AceType::RawPtr(columnFrameNode), dashSegments, dashResObjArray);
    EXPECT_EQ(columnBasePattern->resourceMgr_, nullptr);

    ShapeAbstractModelNG::SetStroke(AceType::RawPtr(columnFrameNode), resObj);
    EXPECT_EQ(columnBasePattern->resourceMgr_, nullptr);

    ShapeAbstractModelNG::SetFill(AceType::RawPtr(columnFrameNode), resObj);
    EXPECT_EQ(columnBasePattern->resourceMgr_, nullptr);

    ShapeAbstractModelNG::SetForegroundColor(AceType::RawPtr(columnFrameNode), resObj);
    EXPECT_EQ(columnBasePattern->resourceMgr_, nullptr);

    ShapeAbstractModelNG::SetStrokeOpacity(AceType::RawPtr(columnFrameNode), resObj);
    EXPECT_EQ(columnBasePattern->resourceMgr_, nullptr);

    ShapeAbstractModelNG::SetFillOpacity(AceType::RawPtr(columnFrameNode), resObj);
    EXPECT_EQ(columnBasePattern->resourceMgr_, nullptr);

    ShapeAbstractModelNG::SetStrokeWidth(AceType::RawPtr(columnFrameNode), resObj);
    EXPECT_EQ(columnBasePattern->resourceMgr_, nullptr);

    ShapeAbstractModelNG::SetWidth(AceType::RawPtr(columnFrameNode), resObj);
    EXPECT_EQ(columnBasePattern->resourceMgr_, nullptr);

    ShapeAbstractModelNG::SetHeight(AceType::RawPtr(columnFrameNode), resObj);
    EXPECT_EQ(columnBasePattern->resourceMgr_, nullptr);
}

/**
 * @tc.name: ShapeAbstractNullRobustBattery005
 * @tc.desc: Test the resource-object setters of the class 'ShapeAbstractModelNG' with
 *           SetStrokeDashArray/SetStroke/SetFill/SetForegroundColor/SetStrokeOpacity on
 *           shape frame nodes.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractNullRobustTddTestNg, ShapeAbstractNullRobustBattery005, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a resource object, the dash segments and the dash resource
     *             object array, and enable config change perform.
     * @tc.expected: The arrays are prepared.
     */
    ConfigChangePerformGuard performGuard(true);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    std::vector<Dimension> dashSegments = { Dimension(STROKE_DASH_ARRAY_FIRST), Dimension(STROKE_DASH_ARRAY_SECOND) };
    std::vector<RefPtr<ResourceObject>> dashResObjArray = { resObj, resObj };

    /**
     * @tc.steps2: When the same resource-object setters are called on shape frame nodes,
     *             AddResObj registers on each pattern.
     * @tc.expected: resourceMgr_ of every pattern becomes non-null.
     */
    {
        auto positiveBundle = CreateShapeNodeBundle();
        ASSERT_NE(positiveBundle.pattern, nullptr);
        ASSERT_EQ(positiveBundle.pattern->resourceMgr_, nullptr);
        ShapeAbstractModelNG::SetStrokeDashArray(
            AceType::RawPtr(positiveBundle.frameNode), dashSegments, dashResObjArray);
        EXPECT_NE(positiveBundle.pattern->resourceMgr_, nullptr);
    }
    {
        auto positiveBundle = CreateShapeNodeBundle();
        ASSERT_NE(positiveBundle.pattern, nullptr);
        ShapeAbstractModelNG::SetStroke(AceType::RawPtr(positiveBundle.frameNode), resObj);
        EXPECT_NE(positiveBundle.pattern->resourceMgr_, nullptr);
    }
    {
        auto positiveBundle = CreateShapeNodeBundle();
        ASSERT_NE(positiveBundle.pattern, nullptr);
        ShapeAbstractModelNG::SetFill(AceType::RawPtr(positiveBundle.frameNode), resObj);
        EXPECT_NE(positiveBundle.pattern->resourceMgr_, nullptr);
    }
    {
        auto positiveBundle = CreateShapeNodeBundle();
        ASSERT_NE(positiveBundle.pattern, nullptr);
        ShapeAbstractModelNG::SetForegroundColor(AceType::RawPtr(positiveBundle.frameNode), resObj);
        EXPECT_NE(positiveBundle.pattern->resourceMgr_, nullptr);
    }
    {
        auto positiveBundle = CreateShapeNodeBundle();
        ASSERT_NE(positiveBundle.pattern, nullptr);
        ShapeAbstractModelNG::SetStrokeOpacity(AceType::RawPtr(positiveBundle.frameNode), resObj);
        EXPECT_NE(positiveBundle.pattern->resourceMgr_, nullptr);
    }
}

/**
 * @tc.name: ShapeAbstractNullRobustBattery006
 * @tc.desc: Test the resource-object setters of the class 'ShapeAbstractModelNG' with
 *           SetFillOpacity/SetStrokeWidth/SetWidth/SetHeight on shape frame nodes.
 * @tc.type: FUNC
 */
HWTEST_F(ShapeAbstractNullRobustTddTestNg, ShapeAbstractNullRobustBattery006, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize a resource object and enable config change perform.
     * @tc.expected: The resource object is prepared.
     */
    ConfigChangePerformGuard performGuard(true);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();

    /**
     * @tc.steps2: When the same resource-object setters are called on shape frame nodes,
     *             AddResObj registers on each pattern.
     * @tc.expected: resourceMgr_ of every pattern becomes non-null.
     */
    {
        auto positiveBundle = CreateShapeNodeBundle();
        ASSERT_NE(positiveBundle.pattern, nullptr);
        ShapeAbstractModelNG::SetFillOpacity(AceType::RawPtr(positiveBundle.frameNode), resObj);
        EXPECT_NE(positiveBundle.pattern->resourceMgr_, nullptr);
    }
    {
        auto positiveBundle = CreateShapeNodeBundle();
        ASSERT_NE(positiveBundle.pattern, nullptr);
        ShapeAbstractModelNG::SetStrokeWidth(AceType::RawPtr(positiveBundle.frameNode), resObj);
        EXPECT_NE(positiveBundle.pattern->resourceMgr_, nullptr);
    }
    {
        auto positiveBundle = CreateShapeNodeBundle();
        ASSERT_NE(positiveBundle.pattern, nullptr);
        ShapeAbstractModelNG::SetWidth(AceType::RawPtr(positiveBundle.frameNode), resObj);
        EXPECT_NE(positiveBundle.pattern->resourceMgr_, nullptr);
    }
    {
        auto positiveBundle = CreateShapeNodeBundle();
        ASSERT_NE(positiveBundle.pattern, nullptr);
        ShapeAbstractModelNG::SetHeight(AceType::RawPtr(positiveBundle.frameNode), resObj);
        EXPECT_NE(positiveBundle.pattern->resourceMgr_, nullptr);
    }
}
} // namespace OHOS::Ace::NG
