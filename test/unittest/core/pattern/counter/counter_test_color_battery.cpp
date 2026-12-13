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
#include "core/components_ng/pattern/counter/counter_model_ng.h"
#include "core/components_ng/pattern/counter/counter_pattern.h"
#include "core/components_ng/pattern/counter/counter_theme_wrapper.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Color FIRST_COLOR = Color::BLUE;
const Color SECOND_COLOR = Color::RED;

class CounterTestNgColorBattery : public TestNG {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    void GetInstance();
    void Create(const std::function<void(CounterModelNG)>& callback = nullptr);

    RefPtr<CounterNode> frameNode_;
};

void CounterTestNgColorBattery::SetUpTestSuite()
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

void CounterTestNgColorBattery::TearDownTestSuite()
{
    TestNG::TearDownTestSuite();
}

void CounterTestNgColorBattery::SetUp() {}

void CounterTestNgColorBattery::TearDown()
{
    frameNode_ = nullptr;
}

void CounterTestNgColorBattery::GetInstance()
{
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    frameNode_ = AceType::DynamicCast<CounterNode>(element);
}

void CounterTestNgColorBattery::Create(const std::function<void(CounterModelNG)>& callback)
{
    CounterModelNG model;
    model.Create();
    if (callback) {
        callback(model);
    }
    GetInstance();
    FlushUITasks(frameNode_);
}
} // namespace

/**
 * @tc.name: CounterModelNgColorFamilyBattery001
 * @tc.desc: Background color property family round-trip: instance setter first-set/equal-set/changed-set,
 *           static node setter with value and nullopt reset, and direct ResetBackgroundColor.
 * @tc.type: FUNC
 */
HWTEST_F(CounterTestNgColorBattery, CounterModelNgColorFamilyBattery001, TestSize.Level1)
{
    Create([](CounterModelNG model) {
        model.SetBackgroundColor(FIRST_COLOR);
        model.SetBackgroundColor(FIRST_COLOR);
        model.SetBackgroundColor(SECOND_COLOR);
    });
    ASSERT_NE(frameNode_, nullptr);
    auto renderContext = frameNode_->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_EQ(renderContext->GetBackgroundColor(), SECOND_COLOR);

    CounterModelNG::SetBackgroundColor(AceType::RawPtr(frameNode_), FIRST_COLOR);
    EXPECT_EQ(renderContext->GetBackgroundColor(), FIRST_COLOR);
    CounterModelNG::SetBackgroundColor(AceType::RawPtr(frameNode_), FIRST_COLOR);
    EXPECT_EQ(renderContext->GetBackgroundColor(), FIRST_COLOR);
    CounterModelNG::SetBackgroundColor(AceType::RawPtr(frameNode_), SECOND_COLOR);
    EXPECT_EQ(renderContext->GetBackgroundColor(), SECOND_COLOR);
    FlushUITasks(frameNode_);

    CounterModelNG::SetBackgroundColor(AceType::RawPtr(frameNode_), std::nullopt);
    EXPECT_EQ(renderContext->GetBackgroundColor().has_value(), false);
    FlushUITasks(frameNode_);

    CounterModelNG::SetBackgroundColor(AceType::RawPtr(frameNode_), FIRST_COLOR);
    EXPECT_EQ(renderContext->GetBackgroundColor(), FIRST_COLOR);
    CounterModelNG::ResetBackgroundColor(AceType::RawPtr(frameNode_));
    EXPECT_EQ(renderContext->GetBackgroundColor().has_value(), false);
    FlushUITasks(frameNode_);
}

/**
 * @tc.name: CounterModelNgCreateWithoutProperties
 * @tc.desc: Create counter without any property setters exercises property lambda skip paths.
 * @tc.type: FUNC
 */
HWTEST_F(CounterTestNgColorBattery, CounterModelNgCreateWithoutProperties, TestSize.Level1)
{
    Create([](CounterModelNG model) {});
    ASSERT_NE(frameNode_, nullptr);
    EXPECT_NE(frameNode_->GetPattern<CounterPattern>(), nullptr);
    auto renderContext = frameNode_->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_EQ(renderContext->GetBackgroundColor().has_value(), false);
    const auto& calcConstraint = frameNode_->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(calcConstraint, nullptr);
    // Create() always applies the counter theme default size via UpdateUserDefinedIdealSize
    EXPECT_TRUE(calcConstraint->selfIdealSize.has_value());
    FlushUITasks(frameNode_);
}
} // namespace OHOS::Ace::NG
