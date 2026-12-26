/*
 * Copyright (c) 2026-2026 Huawei Device Co., Ltd.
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
#include <utility>

#include "gtest/gtest-message.h"
#include "gtest/gtest.h"

#define private public
#define protected public
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/common/mock_theme_default.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/theme/icon_theme.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/button/button_layout_property.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/time_picker/timepicker_dialog_view.h"
#include "core/components_ng/pattern/time_picker/timepicker_model_ng.h"
#include "core/components_ng/pattern/time_picker/timepicker_row_pattern.h"
#include "core/components_ng/pattern/time_picker/timepicker_column_pattern.h"
#include "core/components/button/button_theme.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr uint32_t AM_PM_HOUR_12 = 12;
constexpr uint32_t AM_PM_HOUR_11 = 11;
constexpr uint32_t INDEX_AM_0 = 0;
constexpr uint32_t INDEX_PM_1 = 1;
constexpr uint32_t HOUR_STR_12_VALUE = 12;
constexpr uint32_t HOUR_STR_11_VALUE = 11;
const std::string HOUR_STR_12 = "12";
const std::string HOUR_STR_11 = "11";

RefPtr<Theme> GetTheme(ThemeType type)
{
    if (type == IconTheme::TypeId()) {
        return AceType::MakeRefPtr<IconTheme>();
    } else if (type == DialogTheme::TypeId()) {
        return AceType::MakeRefPtr<DialogTheme>();
    } else if (type == PickerTheme::TypeId()) {
        return MockThemeDefault::GetPickerTheme();
    } else if (type == ButtonTheme::TypeId()) {
        return AceType::MakeRefPtr<ButtonTheme>();
    } else {
        return nullptr;
    }
}
} // namespace

class TimePickerAnimationSupplementTestNG : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
    RefPtr<FrameNode> CreateTimePickerNode(bool hasSecond = false);
    RefPtr<FrameNode> CreateTimePickerNodeWithHour24(bool hour24, bool hasSecond = false);
};

void TimePickerAnimationSupplementTestNG::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
}

void TimePickerAnimationSupplementTestNG::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void TimePickerAnimationSupplementTestNG::SetUp()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
        return GetTheme(type);
    });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> { return GetTheme(type); });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void TimePickerAnimationSupplementTestNG::TearDown()
{
    MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
    ViewStackProcessor::GetInstance()->ClearStack();
}

RefPtr<FrameNode> TimePickerAnimationSupplementTestNG::CreateTimePickerNode(bool hasSecond)
{
    auto theme = MockPipelineContext::GetCurrent()->GetTheme<PickerTheme>();
    TimePickerModelNG::GetInstance()->CreateTimePicker(theme, hasSecond);
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    EXPECT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    return frameNode;
}

RefPtr<FrameNode> TimePickerAnimationSupplementTestNG::CreateTimePickerNodeWithHour24(bool hour24, bool hasSecond)
{
    auto theme = MockPipelineContext::GetCurrent()->GetTheme<PickerTheme>();
    TimePickerModelNG::GetInstance()->CreateTimePicker(theme, hasSecond);
    TimePickerModelNG::GetInstance()->SetHour24(hour24);
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    EXPECT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    return frameNode;
}

/**
 * @tc.name: GetHourFromAmPmAmTest001
 * @tc.desc: Test GetHourFromAmPm converts AM hours correctly.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, GetHourFromAmPmAmTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNodeWithHour24(false);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    // AM 12 means 00:00 (midnight)
    EXPECT_EQ(pattern->GetHourFromAmPm(true, AM_PM_HOUR_12), 0);
    // AM 5 stays 5
    EXPECT_EQ(pattern->GetHourFromAmPm(true, 5), 5);
    EXPECT_EQ(pattern->GetHourFromAmPm(true, 1), 1);
    EXPECT_EQ(pattern->GetHourFromAmPm(true, AM_PM_HOUR_11), AM_PM_HOUR_11);
}

/**
 * @tc.name: GetHourFromAmPmPmTest001
 * @tc.desc: Test GetHourFromAmPm converts PM hours correctly.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, GetHourFromAmPmPmTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNodeWithHour24(false);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    // PM 12 stays 12 (noon)
    EXPECT_EQ(pattern->GetHourFromAmPm(false, AM_PM_HOUR_12), AM_PM_HOUR_12);
    // PM 5 -> 17
    EXPECT_EQ(pattern->GetHourFromAmPm(false, 5), 17);
    EXPECT_EQ(pattern->GetHourFromAmPm(false, 1), 13);
    EXPECT_EQ(pattern->GetHourFromAmPm(false, AM_PM_HOUR_11), 23);
}

/**
 * @tc.name: GetAmPmHourTest001
 * @tc.desc: Test GetAmPmHour converts 24-hour to 12-hour format.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, GetAmPmHourTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    // 0 hour -> 12 AM
    EXPECT_EQ(pattern->GetAmPmHour(0), AM_PM_HOUR_12);
    // 1-11 stays the same
    EXPECT_EQ(pattern->GetAmPmHour(1), 1);
    EXPECT_EQ(pattern->GetAmPmHour(AM_PM_HOUR_11), AM_PM_HOUR_11);
    // 12 -> 12 PM
    EXPECT_EQ(pattern->GetAmPmHour(AM_PM_HOUR_12), AM_PM_HOUR_12);
    // 13 -> 1
    EXPECT_EQ(pattern->GetAmPmHour(13), 1);
    // 23 -> 11
    EXPECT_EQ(pattern->GetAmPmHour(23), AM_PM_HOUR_11);
}

/**
 * @tc.name: IsAmHourTest001
 * @tc.desc: Test IsAmHour correctly identifies AM hours.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, IsAmHourTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_TRUE(pattern->IsAmHour(0));
    EXPECT_TRUE(pattern->IsAmHour(5));
    EXPECT_TRUE(pattern->IsAmHour(AM_PM_HOUR_11));
    EXPECT_FALSE(pattern->IsAmHour(AM_PM_HOUR_12));
    EXPECT_FALSE(pattern->IsAmHour(15));
    EXPECT_FALSE(pattern->IsAmHour(23));
}

/**
 * @tc.name: ParseHourOf24Test001
 * @tc.desc: Test ParseHourOf24 correctly parses hour.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, ParseHourOf24Test001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->ParseHourOf24(0), 0);
    EXPECT_EQ(pattern->ParseHourOf24(5), 5);
    EXPECT_EQ(pattern->ParseHourOf24(AM_PM_HOUR_11), AM_PM_HOUR_11);
    EXPECT_EQ(pattern->ParseHourOf24(AM_PM_HOUR_12), 0);
    EXPECT_EQ(pattern->ParseHourOf24(13), 1);
    EXPECT_EQ(pattern->ParseHourOf24(23), AM_PM_HOUR_11);
}

/**
 * @tc.name: AdjustTimeTest001
 * @tc.desc: Test AdjustTime clamps time below start time.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, AdjustTimeTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetStartTime(PickerTime(8, 30, 0));
    pattern->SetEndTime(PickerTime(18, 30, 0));
    // 6:00 below start -> clamp to 8:30
    auto adjusted = pattern->AdjustTime(PickerTime(6, 0, 0));
    EXPECT_EQ(adjusted.GetHour(), 8);
    EXPECT_EQ(adjusted.GetMinute(), 30);
}

/**
 * @tc.name: AdjustTimeAboveEndTest001
 * @tc.desc: Test AdjustTime clamps time above end time.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, AdjustTimeAboveEndTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetStartTime(PickerTime(8, 30, 0));
    pattern->SetEndTime(PickerTime(18, 30, 0));
    // 20:00 above end -> clamp to 18:30
    auto adjusted = pattern->AdjustTime(PickerTime(20, 0, 0));
    EXPECT_EQ(adjusted.GetHour(), 18);
    EXPECT_EQ(adjusted.GetMinute(), 30);
}

/**
 * @tc.name: AdjustTimeInRangeTest001
 * @tc.desc: Test AdjustTime returns input when within range.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, AdjustTimeInRangeTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetStartTime(PickerTime(8, 30, 0));
    pattern->SetEndTime(PickerTime(18, 30, 0));
    // 12:00 within range
    auto adjusted = pattern->AdjustTime(PickerTime(12, 0, 0));
    EXPECT_EQ(adjusted.GetHour(), 12);
    EXPECT_EQ(adjusted.GetMinute(), 0);
}

/**
 * @tc.name: IsStartEndTimeDefinedDefaultTest001
 * @tc.desc: Test IsStartEndTimeDefined returns false with default start/end.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, IsStartEndTimeDefinedDefaultTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    // Reset to default 0:0:0 - 23:59:59 means undefined
    pattern->SetStartTime(PickerTime(0, 0, 0));
    pattern->SetEndTime(PickerTime(23, 59, 59));
    EXPECT_FALSE(pattern->IsStartEndTimeDefined());
}

/**
 * @tc.name: IsStartEndTimeDefinedCustomTest001
 * @tc.desc: Test IsStartEndTimeDefined returns true with custom range.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, IsStartEndTimeDefinedCustomTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetStartTime(PickerTime(8, 0, 0));
    pattern->SetEndTime(PickerTime(20, 0, 0));
    EXPECT_TRUE(pattern->IsStartEndTimeDefined());
}

/**
 * @tc.name: AddZeroPrefixTest001
 * @tc.desc: Test AddZeroPrefix for single digit adds 0.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, AddZeroPrefixTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->AddZeroPrefix("5"), "05");
    EXPECT_EQ(pattern->AddZeroPrefix("0"), "00");
    EXPECT_EQ(pattern->AddZeroPrefix("9"), "09");
    // Multi-digit unchanged
    EXPECT_EQ(pattern->AddZeroPrefix("12"), "12");
    EXPECT_EQ(pattern->AddZeroPrefix("59"), "59");
    // Non-digit unchanged
    EXPECT_EQ(pattern->AddZeroPrefix("AM"), "AM");
}

/**
 * @tc.name: GetAmFormatStringEmptyTest001
 * @tc.desc: Test GetAmFormatString returns default when vector empty.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, GetAmFormatStringEmptyTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->vecAmPm_.clear();
    EXPECT_EQ(pattern->GetAmFormatString(), "AM");
}

/**
 * @tc.name: GetAmFormatStringValidTest001
 * @tc.desc: Test GetAmFormatString returns vector value when set.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, GetAmFormatStringValidTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->vecAmPm_.clear();
    pattern->vecAmPm_.emplace_back("AM_Custom");
    pattern->vecAmPm_.emplace_back("PM_Custom");
    EXPECT_EQ(pattern->GetAmFormatString(), "AM_Custom");
}

/**
 * @tc.name: GetPmFormatStringSmallVectorTest001
 * @tc.desc: Test GetPmFormatString returns default when vector size < 2.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, GetPmFormatStringSmallVectorTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->vecAmPm_.clear();
    pattern->vecAmPm_.emplace_back("AM");
    EXPECT_EQ(pattern->GetPmFormatString(), "PM");
}

/**
 * @tc.name: GetPmFormatStringValidTest001
 * @tc.desc: Test GetPmFormatString returns vector value when set.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, GetPmFormatStringValidTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->vecAmPm_.clear();
    pattern->vecAmPm_.emplace_back("AM_Custom");
    pattern->vecAmPm_.emplace_back("PM_Custom");
    EXPECT_EQ(pattern->GetPmFormatString(), "PM_Custom");
}

/**
 * @tc.name: HandleHour12ChangeAmToPmTest001
 * @tc.desc: Test HandleHour12Change from 11 AM to 12 PM.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, HandleHour12ChangeAmToPmTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNodeWithHour24(false);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateAllChildNode();
    auto amPm = pattern->GetAllChildNode().at("amPm").Upgrade();
    ASSERT_NE(amPm, nullptr);
    auto hourColumn = pattern->GetAllChildNode().at("hour").Upgrade();
    ASSERT_NE(hourColumn, nullptr);
    auto amPmPickerColumnPattern = amPm->GetPattern<TimePickerColumnPattern>();
    ASSERT_NE(amPmPickerColumnPattern, nullptr);
    amPmPickerColumnPattern->SetCurrentIndex(INDEX_AM_0);
    // Set up hour options: index 11 -> "12"
    pattern->options_[hourColumn][HOUR_STR_12_VALUE - 1] = HOUR_STR_12;
    std::vector<RefPtr<FrameNode>> tags;
    // hour == "12" means moving from 11 to 12 - switches AM to PM
    pattern->HandleHour12Change(true, HOUR_STR_12_VALUE - 1, tags);
    EXPECT_EQ(amPmPickerColumnPattern->GetCurrentIndex(), INDEX_PM_1);
    EXPECT_EQ(tags.size(), 1);
}

/**
 * @tc.name: HandleHour12ChangePmToAmTest001
 * @tc.desc: Test HandleHour12Change from 12 PM back to 11 AM.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, HandleHour12ChangePmToAmTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNodeWithHour24(false);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateAllChildNode();
    auto amPm = pattern->GetAllChildNode().at("amPm").Upgrade();
    ASSERT_NE(amPm, nullptr);
    auto hourColumn = pattern->GetAllChildNode().at("hour").Upgrade();
    ASSERT_NE(hourColumn, nullptr);
    auto amPmPickerColumnPattern = amPm->GetPattern<TimePickerColumnPattern>();
    ASSERT_NE(amPmPickerColumnPattern, nullptr);
    amPmPickerColumnPattern->SetCurrentIndex(INDEX_PM_1);
    // Set up hour options: index 10 -> "11"
    pattern->options_[hourColumn][HOUR_STR_11_VALUE - 1] = HOUR_STR_11;
    std::vector<RefPtr<FrameNode>> tags;
    // hour == "11" (index 10), going down means moving from 12 to 11 - switches PM to AM
    pattern->HandleHour12Change(false, HOUR_STR_11_VALUE - 1, tags);
    EXPECT_EQ(amPmPickerColumnPattern->GetCurrentIndex(), INDEX_AM_0);
    EXPECT_EQ(tags.size(), 1);
}

/**
 * @tc.name: HandleHour12ChangePmToAmMidnightTest001
 * @tc.desc: Test HandleHour12Change from 11 PM to 12 AM.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, HandleHour12ChangePmToAmMidnightTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNodeWithHour24(false);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateAllChildNode();
    auto amPm = pattern->GetAllChildNode().at("amPm").Upgrade();
    ASSERT_NE(amPm, nullptr);
    auto hourColumn = pattern->GetAllChildNode().at("hour").Upgrade();
    ASSERT_NE(hourColumn, nullptr);
    auto amPmPickerColumnPattern = amPm->GetPattern<TimePickerColumnPattern>();
    ASSERT_NE(amPmPickerColumnPattern, nullptr);
    amPmPickerColumnPattern->SetCurrentIndex(INDEX_PM_1);
    // Set up hour options: index 11 -> "12"
    pattern->options_[hourColumn][HOUR_STR_12_VALUE - 1] = HOUR_STR_12;
    std::vector<RefPtr<FrameNode>> tags;
    // hour == "12" (index 11), going up means moving from 11 to 12 - switches PM to AM (midnight)
    pattern->HandleHour12Change(true, HOUR_STR_12_VALUE - 1, tags);
    EXPECT_EQ(amPmPickerColumnPattern->GetCurrentIndex(), INDEX_AM_0);
    EXPECT_EQ(tags.size(), 1);
}

/**
 * @tc.name: HandleHour12ChangeAmToPmNoonTest001
 * @tc.desc: Test HandleHour12Change from 12 AM back to 11 PM.
 * @tc.type: FUNC
 */
HWTEST_F(TimePickerAnimationSupplementTestNG, HandleHour12ChangeAmToPmNoonTest001, TestSize.Level1)
{
    auto frameNode = CreateTimePickerNodeWithHour24(false);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateAllChildNode();
    auto amPm = pattern->GetAllChildNode().at("amPm").Upgrade();
    ASSERT_NE(amPm, nullptr);
    auto hourColumn = pattern->GetAllChildNode().at("hour").Upgrade();
    ASSERT_NE(hourColumn, nullptr);
    auto amPmPickerColumnPattern = amPm->GetPattern<TimePickerColumnPattern>();
    ASSERT_NE(amPmPickerColumnPattern, nullptr);
    amPmPickerColumnPattern->SetCurrentIndex(INDEX_AM_0);
    // Set up hour options: index 10 -> "11"
    pattern->options_[hourColumn][HOUR_STR_11_VALUE - 1] = HOUR_STR_11;
    std::vector<RefPtr<FrameNode>> tags;
    // hour == "11" (index 10), going down means moving from 12 to 11 - switches AM to PM
    pattern->HandleHour12Change(false, HOUR_STR_11_VALUE - 1, tags);
    EXPECT_EQ(amPmPickerColumnPattern->GetCurrentIndex(), INDEX_PM_1);
    EXPECT_EQ(tags.size(), 1);
}

} // namespace OHOS::Ace::NG
