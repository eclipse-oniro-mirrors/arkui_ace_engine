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

#include <cstdint>
#include <functional>
#include <optional>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_default.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/time_picker/timepicker_event_hub.h"
#include "core/components_ng/pattern/time_picker/timepicker_layout_property.h"
#include "core/components_ng/pattern/time_picker/timepicker_model_ng.h"
#include "core/components_ng/pattern/time_picker/timepicker_model_static.h"
#include "core/components_ng/pattern/time_picker/timepicker_row_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const int64_t TEST_TIMESTAMP_MS = 0;
}

class TimePickerModelStaticTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
    RefPtr<FrameNode> CreateTimePickerNode();

    RefPtr<PickerTheme> pickerTheme_;
};

void TimePickerModelStaticTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
}

void TimePickerModelStaticTest::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void TimePickerModelStaticTest::SetUp()
{
    pickerTheme_ = MockThemeDefault::GetPickerTheme();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly(Return(pickerTheme_));
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly(Return(pickerTheme_));
}

void TimePickerModelStaticTest::TearDown()
{
    MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
    ViewStackProcessor::GetInstance()->ClearStack();
}

RefPtr<FrameNode> TimePickerModelStaticTest::CreateTimePickerNode()
{
    auto theme = MockPipelineContext::GetCurrent()->GetTheme<PickerTheme>();
    TimePickerModelNG::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    CHECK_NULL_RETURN(frameNode, nullptr);
    frameNode->MarkModifyDone();
    return AceType::Claim(frameNode);
}

/**
 * @tc.name: SetHasSecondStaticTest001
 * @tc.desc: Test SetHasSecond with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetHasSecondStaticTest001, TestSize.Level1)
{
    TimePickerModelStatic::SetHasSecond(nullptr, true);
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);

    TimePickerModelStatic::SetHasSecond(AceType::RawPtr(frameNode), true);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_TRUE(pattern->GetHasSecond());

    TimePickerModelStatic::SetHasSecond(AceType::RawPtr(frameNode), false);
    EXPECT_FALSE(pattern->GetHasSecond());
}

/**
 * @tc.name: SetDigitalCrownSensitivityStaticTest001
 * @tc.desc: Test SetDigitalCrownSensitivity with nullopt (reset path)
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetDigitalCrownSensitivityStaticTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);

    TimePickerModelStatic::SetDigitalCrownSensitivity(AceType::RawPtr(frameNode), 1);
    auto layoutProperty = frameNode->GetLayoutProperty<TimePickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasDigitalCrownSensitivity());

    TimePickerModelStatic::SetDigitalCrownSensitivity(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(layoutProperty->HasDigitalCrownSensitivity());
}

/**
 * @tc.name: SetDigitalCrownSensitivityStaticTest002
 * @tc.desc: Test SetDigitalCrownSensitivity with invalid values
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetDigitalCrownSensitivityStaticTest002, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);

    TimePickerModelStatic::SetDigitalCrownSensitivity(AceType::RawPtr(frameNode), -1);
    TimePickerModelStatic::SetDigitalCrownSensitivity(AceType::RawPtr(frameNode), 3);

    auto layoutProperty = frameNode->GetLayoutProperty<TimePickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_FALSE(layoutProperty->HasDigitalCrownSensitivity());
}

/**
 * @tc.name: SetDigitalCrownSensitivityStaticTest003
 * @tc.desc: Test SetDigitalCrownSensitivity with valid values
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetDigitalCrownSensitivityStaticTest003, TestSize.Level1)
{
    TimePickerModelStatic::SetDigitalCrownSensitivity(nullptr, 1);
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);

    TimePickerModelStatic::SetDigitalCrownSensitivity(AceType::RawPtr(frameNode), 0);
    auto layoutProperty = frameNode->GetLayoutProperty<TimePickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasDigitalCrownSensitivity());
    EXPECT_EQ(layoutProperty->GetDigitalCrownSensitivityValue(), 0);

    TimePickerModelStatic::SetDigitalCrownSensitivity(AceType::RawPtr(frameNode), 2);
    EXPECT_EQ(layoutProperty->GetDigitalCrownSensitivityValue(), 2);
}

/**
 * @tc.name: SetChangeEventStaticTest001
 * @tc.desc: Test SetChangeEvent with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetChangeEventStaticTest001, TestSize.Level1)
{
    TimeChangeEvent callback = [](const BaseEventInfo*) {};
    TimePickerModelStatic::SetChangeEvent(nullptr, std::move(callback));
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto eventHub = frameNode->GetEventHub<TimePickerEventHub>();
    ASSERT_NE(eventHub, nullptr);

    bool triggered = false;
    TimePickerModelStatic::SetChangeEvent(
        AceType::RawPtr(frameNode), [&triggered](const BaseEventInfo*) { triggered = true; });
    eventHub->FireChangeEvent(nullptr);
    EXPECT_TRUE(triggered);
}

/**
 * @tc.name: SetSelectedTimeStaticTest001
 * @tc.desc: Test SetSelectedTime with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetSelectedTimeStaticTest001, TestSize.Level1)
{
    TimePickerModelStatic::SetSelectedTime(nullptr, TEST_TIMESTAMP_MS);
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);

    TimePickerModelStatic::SetSelectedTime(AceType::RawPtr(frameNode), TEST_TIMESTAMP_MS);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto selectedTime = pattern->GetSelectedTime();
    EXPECT_LE(selectedTime.GetHour(), 23);
}

/**
 * @tc.name: SetOnChangeStaticTest001
 * @tc.desc: Test SetOnChange with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetOnChangeStaticTest001, TestSize.Level1)
{
    TimeChangeEvent callback = [](const BaseEventInfo*) {};
    TimePickerModelStatic::SetOnChange(nullptr, std::move(callback));
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto eventHub = frameNode->GetEventHub<TimePickerEventHub>();
    ASSERT_NE(eventHub, nullptr);

    bool triggered = false;
    TimePickerModelStatic::SetOnChange(
        AceType::RawPtr(frameNode), [&triggered](const BaseEventInfo*) { triggered = true; });
    eventHub->FireChangeEvent(nullptr);
    EXPECT_TRUE(triggered);
}

/**
 * @tc.name: SetOnEnterSelectedAreaStaticTest001
 * @tc.desc: Test SetOnEnterSelectedArea with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetOnEnterSelectedAreaStaticTest001, TestSize.Level1)
{
    TimeChangeEvent callback = [](const BaseEventInfo*) {};
    TimePickerModelStatic::SetOnEnterSelectedArea(nullptr, std::move(callback));
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto eventHub = frameNode->GetEventHub<TimePickerEventHub>();
    ASSERT_NE(eventHub, nullptr);

    bool triggered = false;
    TimePickerModelStatic::SetOnEnterSelectedArea(
        AceType::RawPtr(frameNode), [&triggered](const BaseEventInfo*) { triggered = true; });
    eventHub->FireEnterSelectedAreaEvent(nullptr);
    EXPECT_TRUE(triggered);
}

/**
 * @tc.name: SetEnableCascadeStaticTest001
 * @tc.desc: Test SetEnableCascade with null and has_value true/false
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetEnableCascadeStaticTest001, TestSize.Level1)
{
    TimePickerModelStatic::SetEnableCascade(nullptr, true);
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TimePickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    TimePickerModelStatic::SetEnableCascade(AceType::RawPtr(frameNode), true);
    EXPECT_TRUE(layoutProperty->HasIsEnableCascade());
    EXPECT_TRUE(layoutProperty->GetIsEnableCascadeValue());

    TimePickerModelStatic::SetEnableCascade(AceType::RawPtr(frameNode), false);
    EXPECT_TRUE(layoutProperty->GetIsEnableCascadeValue() == false);

    TimePickerModelStatic::SetEnableCascade(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(layoutProperty->HasIsEnableCascade());
}

/**
 * @tc.name: SetLoopStaticTest001
 * @tc.desc: Test SetLoop with null and has_value true/false
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetLoopStaticTest001, TestSize.Level1)
{
    TimePickerModelStatic::SetLoop(nullptr, true);
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TimePickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    TimePickerModelStatic::SetLoop(AceType::RawPtr(frameNode), true);
    EXPECT_TRUE(layoutProperty->HasLoop());
    EXPECT_TRUE(layoutProperty->GetLoopValue());

    TimePickerModelStatic::SetLoop(AceType::RawPtr(frameNode), false);
    EXPECT_FALSE(layoutProperty->GetLoopValue());

    TimePickerModelStatic::SetLoop(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(layoutProperty->HasLoop());
}

/**
 * @tc.name: SetUseMilitaryTimeStaticTest001
 * @tc.desc: Test SetUseMilitaryTime with null and has_value true/false
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, SetUseMilitaryTimeStaticTest001, TestSize.Level1)
{
    TimePickerModelStatic::SetUseMilitaryTime(nullptr, true);
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TimePickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    TimePickerModelStatic::SetUseMilitaryTime(AceType::RawPtr(frameNode), true);
    EXPECT_TRUE(layoutProperty->HasIsUseMilitaryTime());
    EXPECT_TRUE(layoutProperty->GetIsUseMilitaryTimeValue());

    TimePickerModelStatic::SetUseMilitaryTime(AceType::RawPtr(frameNode), false);
    EXPECT_FALSE(layoutProperty->GetIsUseMilitaryTimeValue());

    TimePickerModelStatic::SetUseMilitaryTime(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(layoutProperty->HasIsUseMilitaryTime());
}

/**
 * @tc.name: ResetDateTimeOptionsStaticTest001
 * @tc.desc: Test ResetDateTimeOptions with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, ResetDateTimeOptionsStaticTest001, TestSize.Level1)
{
    TimePickerModelStatic::ResetDateTimeOptions(nullptr);
    EXPECT_TRUE(true);

    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TimePickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    TimePickerModelStatic::ResetDateTimeOptions(AceType::RawPtr(frameNode));
    EXPECT_FALSE(layoutProperty->HasPrefixHour());
    EXPECT_FALSE(layoutProperty->HasPrefixMinute());
    EXPECT_FALSE(layoutProperty->HasPrefixSecond());
}

/**
 * @tc.name: NullPatternStaticTest001
 * @tc.desc: Test static methods with non-TimePicker FrameNode (null pattern/eventHub)
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerModelStaticTest, NullPatternStaticTest001, TestSize.Level1)
{
    auto textNode = FrameNode::CreateFrameNode(
        "Text", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);

    TimePickerModelStatic::SetHasSecond(AceType::RawPtr(textNode), true);
    TimePickerModelStatic::SetSelectedTime(AceType::RawPtr(textNode), TEST_TIMESTAMP_MS);
    TimePickerModelStatic::SetEnableCascade(AceType::RawPtr(textNode), true);
    TimePickerModelStatic::SetUseMilitaryTime(AceType::RawPtr(textNode), true);
    TimePickerModelStatic::ResetDateTimeOptions(AceType::RawPtr(textNode));

    TimePickerModelStatic::SetDigitalCrownSensitivity(AceType::RawPtr(textNode), 1);

    TimeChangeEvent callback1 = [](const BaseEventInfo*) {};
    TimePickerModelStatic::SetChangeEvent(AceType::RawPtr(textNode), std::move(callback1));

    TimeChangeEvent callback2 = [](const BaseEventInfo*) {};
    TimePickerModelStatic::SetOnChange(AceType::RawPtr(textNode), std::move(callback2));

    TimeChangeEvent callback3 = [](const BaseEventInfo*) {};
    TimePickerModelStatic::SetOnEnterSelectedArea(AceType::RawPtr(textNode), std::move(callback3));

    EXPECT_TRUE(true);
}
} // namespace OHOS::Ace::NG
