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

#include <functional>
#include <optional>

#include "gtest/gtest.h"

#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/unittest/core/pattern/test_ng.h"

#include "base/geometry/dimension.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/counter/counter_model_static.h"
#include "core/components_ng/pattern/counter/counter_pattern.h"
#include "core/components_ng/pattern/counter/counter_theme_wrapper.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/gestures/gesture_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Color FIRST_COLOR = Color::BLUE;
const Color SECOND_COLOR = Color::RED;
constexpr int32_t NODE_ID = 201;

class CounterTestStaticBattery : public TestNG {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    RefPtr<FrameNode> frameNode_;
};

void CounterTestStaticBattery::SetUpTestSuite()
{
    TestNG::SetUpTestSuite();
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto themeConstants = CreateThemeConstants(THEME_PATTERN_COUNTER);
    auto counterTheme = CounterTheme::Builder().Build(themeConstants);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(counterTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly(Return(CounterThemeWrapper::WrapperBuilder().BuildWrapper(themeConstants)));
}

void CounterTestStaticBattery::TearDownTestSuite()
{
    TestNG::TearDownTestSuite();
}

void CounterTestStaticBattery::SetUp() {}

void CounterTestStaticBattery::TearDown()
{
    frameNode_ = nullptr;
}
} // namespace

/**
 * @tc.name: CounterModelStaticColorWidthFamilyBattery002
 * @tc.desc: Static model background color and width property round-trips on a CreateFrameNode-built counter.
 * @tc.type: FUNC
 */
HWTEST_F(CounterTestStaticBattery, CounterModelStaticColorWidthFamilyBattery002, TestSize.Level1)
{
    frameNode_ = CounterModelStatic::CreateFrameNode(NODE_ID);
    ASSERT_NE(frameNode_, nullptr);
    auto renderContext = frameNode_->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    const auto& constraintBefore = layoutProperty->GetCalcLayoutConstraint();
    ASSERT_NE(constraintBefore, nullptr);
    auto widthBefore = constraintBefore->selfIdealSize.value_or(CalcSize()).Width();

    CounterModelStatic::SetBackgroundColor(AceType::RawPtr(frameNode_), FIRST_COLOR);
    EXPECT_EQ(renderContext->GetBackgroundColor(), FIRST_COLOR);
    CounterModelStatic::SetBackgroundColor(AceType::RawPtr(frameNode_), FIRST_COLOR);
    EXPECT_EQ(renderContext->GetBackgroundColor(), FIRST_COLOR);
    CounterModelStatic::SetBackgroundColor(AceType::RawPtr(frameNode_), SECOND_COLOR);
    EXPECT_EQ(renderContext->GetBackgroundColor(), SECOND_COLOR);
    CounterModelStatic::SetBackgroundColor(AceType::RawPtr(frameNode_), std::nullopt);
    EXPECT_EQ(renderContext->GetBackgroundColor().has_value(), false);

    CalcLength width(Dimension(20.0, DimensionUnit::VP));
    CounterModelStatic::SetWidth(AceType::RawPtr(frameNode_), width);
    const auto& constraintAfter = layoutProperty->GetCalcLayoutConstraint();
    ASSERT_NE(constraintAfter, nullptr);
    EXPECT_TRUE(constraintAfter->selfIdealSize.has_value());
    EXPECT_NE(constraintAfter->selfIdealSize.value().Width(), widthBefore);
    EXPECT_EQ(constraintAfter->selfIdealSize.value().Width().value_or(CalcLength()), width);
}

/**
 * @tc.name: CounterModelStaticOnIncOnDecLambdaInvoke
 * @tc.desc: Invoke SetOnInc and SetOnDec wired callbacks including null callback paths.
 * @tc.type: FUNC
 */
HWTEST_F(CounterTestStaticBattery, CounterModelStaticOnIncOnDecLambdaInvoke, TestSize.Level1)
{
    frameNode_ = CounterModelStatic::CreateFrameNode(NODE_ID);
    ASSERT_NE(frameNode_, nullptr);
    auto counterPattern = frameNode_->GetPattern<CounterPattern>();
    ASSERT_NE(counterPattern, nullptr);
    auto addId = counterPattern->GetAddId();
    auto addNode =
        AceType::DynamicCast<FrameNode>(frameNode_->GetChildAtIndex(frameNode_->GetChildIndexById(addId)));
    ASSERT_NE(addNode, nullptr);
    auto subId = counterPattern->GetSubId();
    auto subNode =
        AceType::DynamicCast<FrameNode>(frameNode_->GetChildAtIndex(frameNode_->GetChildIndexById(subId)));
    ASSERT_NE(subNode, nullptr);

    bool incCalled = false;
    bool decCalled = false;
    CounterModelStatic::SetOnInc(AceType::RawPtr(frameNode_), [&incCalled]() { incCalled = true; });
    CounterModelStatic::SetOnDec(AceType::RawPtr(frameNode_), [&decCalled]() { decCalled = true; });

    GestureEvent event;
    auto addClick = addNode->GetOrCreateGestureEventHub()->GetClickEvent();
    ASSERT_TRUE(addClick);
    addClick(event);
    EXPECT_TRUE(incCalled);

    auto subClick = subNode->GetOrCreateGestureEventHub()->GetClickEvent();
    ASSERT_TRUE(subClick);
    subClick(event);
    EXPECT_TRUE(decCalled);

    // null callback arms
    CounterModelStatic::SetOnInc(AceType::RawPtr(frameNode_), nullptr);
    CounterModelStatic::SetOnDec(AceType::RawPtr(frameNode_), nullptr);
    incCalled = false;
    decCalled = false;
    auto addNullCb = addNode->GetOrCreateGestureEventHub()->GetClickEvent();
    if (addNullCb) {
        addNullCb(event);
    }
    auto subNullCb = subNode->GetOrCreateGestureEventHub()->GetClickEvent();
    if (subNullCb) {
        subNullCb(event);
    }
    EXPECT_FALSE(incCalled);
    EXPECT_FALSE(decCalled);
}

/**
 * @tc.name: CounterModelStaticSetBackgroundColorNullVariants
 * @tc.desc: Static SetBackgroundColor with null frame node and nullopt color paths.
 * @tc.type: FUNC
 */
HWTEST_F(CounterTestStaticBattery, CounterModelStaticSetBackgroundColorNullVariants, TestSize.Level1)
{
    frameNode_ = CounterModelStatic::CreateFrameNode(NODE_ID);
    ASSERT_NE(frameNode_, nullptr);
    CounterModelStatic::SetBackgroundColor(nullptr, FIRST_COLOR);
    CounterModelStatic::SetBackgroundColor(nullptr, std::nullopt);
    CounterModelStatic::SetBackgroundColor(AceType::RawPtr(frameNode_), std::nullopt);
    auto renderContext = frameNode_->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_EQ(renderContext->GetBackgroundColor().has_value(), false);
}
} // namespace OHOS::Ace::NG
