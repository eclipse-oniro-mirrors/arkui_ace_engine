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

#include <cstddef>
#include <optional>
#include <string>
#include <utility>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"

#include "base/geometry/dimension.h"
#include "base/geometry/offset.h"
#include "base/json/json_util.h"
#include "base/memory/ace_type.h"
#include "base/utils/utils.h"
#include "core/components/calendar/calendar_theme.h"
#include "core/components/dialog/dialog_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/pattern/date_picker/picker_theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_event_hub.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_layout_property.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_model_ng.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_pattern.h"
#include "core/components_ng/pattern/flex/flex_layout_pattern.h"
#include "core/components_ng/pattern/flex/flex_layout_property.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/common/resource/resource_object.h"
#include "core/pipeline/base/element_register.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
constexpr Dimension TEST_HINT_RADIUS = Dimension(16.0, DimensionUnit::VP);
constexpr Dimension TEST_FONT_SIZE = Dimension(20.0, DimensionUnit::FP);
} // namespace

class CalendarPickerModelNgSupplementTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        auto getThemeByType = [](ThemeType type) -> RefPtr<Theme> {
            if (type == CalendarTheme::TypeId()) {
                return AceType::MakeRefPtr<CalendarTheme>();
            } else if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            } else if (type == DialogTheme::TypeId()) {
                return AceType::MakeRefPtr<DialogTheme>();
            } else {
                return AceType::MakeRefPtr<PickerTheme>();
            }
        };
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Invoke(getThemeByType));
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([getThemeByType](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                (void)themeScopeId;
                return getThemeByType(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }

    static void TearDownTestCase()
    {
        MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }

    void TearDown() override
    {
        ViewStackProcessor::GetInstance()->ClearStack();
    }

    static RefPtr<FrameNode> CreatePickerNode()
    {
        CalendarSettingData settingData;
        CalendarPickerModelNG calendarPickerModel;
        calendarPickerModel.Create(settingData);
        auto element = ViewStackProcessor::GetInstance()->Finish();
        return AceType::DynamicCast<FrameNode>(element);
    }
};

/**
 * @tc.name: SetStartDateWithNode001
 * @tc.desc: Test SetStartDateWithNode with a valid date.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetStartDateWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetStartDateWithNode(rawPtr, 2020, 6, 15);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.startDate.GetYear(), 2020);
    EXPECT_EQ(data.startDate.GetMonth(), 6);
    EXPECT_EQ(data.startDate.GetDay(), 15);
}

/**
 * @tc.name: SetStartDateWithNode002
 * @tc.desc: Test SetStartDateWithNode with year=0 (invalid), should reset to default.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetStartDateWithNode002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetStartDateWithNode(rawPtr, 0, 6, 15);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.startDate.GetYear(), 0);
}

/**
 * @tc.name: SetStartDateWithNode003
 * @tc.desc: Test SetStartDateWithNode with month > MAX_MONTH (invalid).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetStartDateWithNode003, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetStartDateWithNode(rawPtr, 2020, 13, 15);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.startDate.GetYear(), 0);
}

/**
 * @tc.name: SetStartDateWithNode004
 * @tc.desc: Test SetStartDateWithNode with day exceeding the max day of the month.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetStartDateWithNode004, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetStartDateWithNode(rawPtr, 2020, 2, 31);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.startDate.GetYear(), 0);
}

/**
 * @tc.name: SetStartDateWithNode005
 * @tc.desc: Test SetStartDateWithNode where startDate is set after endDate, causing both to reset.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetStartDateWithNode005, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    // Set endDate first
    CalendarPickerModelNG::SetEndDateWithNode(rawPtr, 2020, 1, 1);
    // Now set startDate after endDate
    CalendarPickerModelNG::SetStartDateWithNode(rawPtr, 2021, 1, 1);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.startDate.GetYear(), 0);
    EXPECT_EQ(data.endDate.GetYear(), 0);
}

/**
 * @tc.name: SetEndDateWithNode001
 * @tc.desc: Test SetEndDateWithNode with a valid date.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetEndDateWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetEndDateWithNode(rawPtr, 2030, 12, 31);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.endDate.GetYear(), 2030);
    EXPECT_EQ(data.endDate.GetMonth(), 12);
    EXPECT_EQ(data.endDate.GetDay(), 31);
}

/**
 * @tc.name: SetEndDateWithNode002
 * @tc.desc: Test SetEndDateWithNode with invalid month=0.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetEndDateWithNode002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetEndDateWithNode(rawPtr, 2030, 0, 15);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.endDate.GetYear(), 0);
}

/**
 * @tc.name: SetEndDateWithNode003
 * @tc.desc: Test SetEndDateWithNode with invalid day=0.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetEndDateWithNode003, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetEndDateWithNode(rawPtr, 2030, 5, 0);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.endDate.GetYear(), 0);
}

/**
 * @tc.name: SetEndDateWithNode004
 * @tc.desc: Test SetEndDateWithNode where startDate already > endDate, causing reset.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetEndDateWithNode004, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    // Set startDate
    CalendarPickerModelNG::SetStartDateWithNode(rawPtr, 2025, 6, 15);
    // Set endDate before startDate
    CalendarPickerModelNG::SetEndDateWithNode(rawPtr, 2020, 1, 1);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.startDate.GetYear(), 0);
    EXPECT_EQ(data.endDate.GetYear(), 0);
}

/**
 * @tc.name: SetSelectDateWithNode001
 * @tc.desc: Test SetSelectDateWithNode with a valid date.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetSelectDateWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetSelectDateWithNode(rawPtr, 2024, 7, 8);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.selectedDate.GetYear(), 2024);
    EXPECT_EQ(data.selectedDate.GetMonth(), 7);
    EXPECT_EQ(data.selectedDate.GetDay(), 8);
}

/**
 * @tc.name: SetSelectDateWithNode002
 * @tc.desc: Test SetSelectDateWithNode with invalid date (month > 12), selectedDate should not change.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetSelectDateWithNode002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto originalDate = pickerPattern->GetCalendarData().selectedDate;
    CalendarPickerModelNG::SetSelectDateWithNode(rawPtr, 2024, 15, 8);
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.selectedDate.GetYear(), originalDate.GetYear());
}

/**
 * @tc.name: SetSelectDateWithNode003
 * @tc.desc: Test SetSelectDateWithNode adjusts selectedDate to be within start/end range.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetSelectDateWithNode003, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetStartDateWithNode(rawPtr, 2020, 1, 1);
    CalendarPickerModelNG::SetEndDateWithNode(rawPtr, 2020, 12, 31);
    // Set a date outside range
    CalendarPickerModelNG::SetSelectDateWithNode(rawPtr, 2025, 6, 15);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto data = pickerPattern->GetCalendarData();
    // Should be adjusted to end date
    EXPECT_EQ(data.selectedDate.GetYear(), 2020);
    EXPECT_EQ(data.selectedDate.GetMonth(), 12);
    EXPECT_EQ(data.selectedDate.GetDay(), 31);
}

/**
 * @tc.name: GetStartDateAndEndDateWithNode001
 * @tc.desc: Test GetStartDateWithNode and GetEndDateWithNode.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, GetStartDateAndEndDateWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetStartDateWithNode(rawPtr, 2019, 3, 10);
    CalendarPickerModelNG::SetEndDateWithNode(rawPtr, 2029, 11, 20);
    auto startDate = CalendarPickerModelNG::GetStartDateWithNode(rawPtr);
    EXPECT_EQ(startDate.GetYear(), 2019);
    EXPECT_EQ(startDate.GetMonth(), 3);
    auto endDate = CalendarPickerModelNG::GetEndDateWithNode(rawPtr);
    EXPECT_EQ(endDate.GetYear(), 2029);
    EXPECT_EQ(endDate.GetMonth(), 11);
}

/**
 * @tc.name: GetSelectDateWithNode001
 * @tc.desc: Test GetSelectDateWithNode returns the current selected date.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, GetSelectDateWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetSelectDateWithNode(rawPtr, 2023, 4, 5);
    auto selectedDate = CalendarPickerModelNG::GetSelectDateWithNode(rawPtr);
    EXPECT_EQ(selectedDate.GetYear(), 2023);
    EXPECT_EQ(selectedDate.GetMonth(), 4);
    EXPECT_EQ(selectedDate.GetDay(), 5);
}

/**
 * @tc.name: SetHintRadiusWithNode001
 * @tc.desc: Test SetHintRadiusWithNode sets dayRadius in calendar data.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetHintRadiusWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    Dimension radius = TEST_HINT_RADIUS;
    CalendarPickerModelNG::SetHintRadiusWithNode(rawPtr, radius);
    auto resultRadius = CalendarPickerModelNG::GetHintRadius(rawPtr);
    EXPECT_EQ(resultRadius, TEST_HINT_RADIUS);
}

/**
 * @tc.name: GetHintRadius001
 * @tc.desc: Test GetHintRadius returns default when dayRadius is not set.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, GetHintRadius001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto resultRadius = CalendarPickerModelNG::GetHintRadius(rawPtr);
    // Default is 16.0f
    EXPECT_FLOAT_EQ(resultRadius.Value(), 16.0f);
}

/**
 * @tc.name: SetMarkTodayWithNode001
 * @tc.desc: Test SetMarkToday and GetMarkToday with FrameNode.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetMarkTodayWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetMarkToday(rawPtr, true);
    EXPECT_TRUE(CalendarPickerModelNG::GetMarkToday(rawPtr));
    CalendarPickerModelNG::SetMarkToday(rawPtr, false);
    EXPECT_FALSE(CalendarPickerModelNG::GetMarkToday(rawPtr));
}

/**
 * @tc.name: SetFirstDayOfWeekWithNode001
 * @tc.desc: Test SetFirstDayOfWeek and GetFirstDayOfWeek with FrameNode.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetFirstDayOfWeekWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetFirstDayOfWeek(rawPtr, 3);
    EXPECT_EQ(CalendarPickerModelNG::GetFirstDayOfWeek(rawPtr), 3);
    CalendarPickerModelNG::SetFirstDayOfWeek(rawPtr, 7);
    EXPECT_EQ(CalendarPickerModelNG::GetFirstDayOfWeek(rawPtr), 7);
}

/**
 * @tc.name: SetDisabledDateRangeWithNode001
 * @tc.desc: Test SetDisabledDateRange and GetDisabledDateRange with FrameNode.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetDisabledDateRangeWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    std::vector<std::pair<PickerDate, PickerDate>> ranges;
    ranges.emplace_back(PickerDate(2024, 1, 1), PickerDate(2024, 1, 7));
    ranges.emplace_back(PickerDate(2024, 2, 1), PickerDate(2024, 2, 5));
    CalendarPickerModelNG::SetDisabledDateRange(rawPtr, ranges);
    auto result = CalendarPickerModelNG::GetDisabledDateRange(rawPtr);
    EXPECT_FALSE(result.empty());
    EXPECT_NE(result.find("2024-1-1"), std::string::npos);
    EXPECT_NE(result.find("2024-2-5"), std::string::npos);
}

/**
 * @tc.name: SetOnChangeWithNode001
 * @tc.desc: Test SetOnChangeWithNode registers the onChange callback.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetOnChangeWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    bool called = false;
    auto callback = [&called](const std::string& /* info */) { called = true; };
    CalendarPickerModelNG::SetOnChangeWithNode(rawPtr, std::move(callback));
    auto eventHub = frameNode->GetEventHub<CalendarPickerEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->UpdateOnChangeEvent("test");
    EXPECT_TRUE(called);
}

/**
 * @tc.name: AddLeadingZeroToYear001
 * @tc.desc: Test AddLeadingZeroToYear with various year values.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, AddLeadingZeroToYear001, TestSize.Level1)
{
    EXPECT_EQ(CalendarPickerModelNG::AddLeadingZeroToYear(0), "0000");
    EXPECT_EQ(CalendarPickerModelNG::AddLeadingZeroToYear(5), "0005");
    EXPECT_EQ(CalendarPickerModelNG::AddLeadingZeroToYear(50), "0050");
    EXPECT_EQ(CalendarPickerModelNG::AddLeadingZeroToYear(500), "0500");
    EXPECT_EQ(CalendarPickerModelNG::AddLeadingZeroToYear(2024), "2024");
}

/**
 * @tc.name: GetDateNodeOrder001
 * @tc.desc: Test GetDateNodeOrder returns a map with 3 entries.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, GetDateNodeOrder001, TestSize.Level1)
{
    CalendarSettingData settingData;
    settingData.selectedDate = PickerDate(2024, 6, 15);
    auto order = CalendarPickerModelNG::GetDateNodeOrder(settingData);
    EXPECT_EQ(order.size(), 3);
}

/**
 * @tc.name: GetTextStyleWithNode001
 * @tc.desc: Test GetTextStyle returns values from layout property when set.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, GetTextStyleWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    PickerTextStyle textStyle;
    textStyle.textColor = Color::RED;
    textStyle.fontSize = TEST_FONT_SIZE;
    textStyle.fontWeight = FontWeight::BOLD;
    CalendarPickerModelNG::SetTextStyle(rawPtr, textStyle);
    auto result = CalendarPickerModelNG::GetTextStyle(rawPtr);
    EXPECT_EQ(result.textColor.value(), Color::RED);
    EXPECT_EQ(result.fontSize.value(), TEST_FONT_SIZE);
    EXPECT_EQ(result.fontWeight.value(), FontWeight::BOLD);
}

/**
 * @tc.name: GetEdgeAlignTypeAndOffset001
 * @tc.desc: Test GetEdgeAlignType and GetEdgeOffset with FrameNode.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, GetEdgeAlignTypeAndOffset001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarEdgeAlign align = CalendarEdgeAlign::EDGE_ALIGN_START;
    DimensionOffset offset(10.0_vp, 20.0_vp);
    CalendarPickerModelNG::SetEdgeAlign(rawPtr, align, offset);
    EXPECT_EQ(CalendarPickerModelNG::GetEdgeAlignType(rawPtr), CalendarEdgeAlign::EDGE_ALIGN_START);
    auto resultOffset = CalendarPickerModelNG::GetEdgeOffset(rawPtr);
    EXPECT_EQ(resultOffset.GetX().Value(), (10.0_vp).Value());
}

/**
 * @tc.name: SetTextStyleNodeWithValidFontSize001
 * @tc.desc: Test SetTextStyle(FrameNode*) with valid fontSize.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetTextStyleNodeWithValidFontSize001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    PickerTextStyle textStyle;
    textStyle.fontSize = Dimension(30.0, DimensionUnit::FP);
    textStyle.textColor = Color::BLUE;
    CalendarPickerModelNG::SetTextStyle(rawPtr, textStyle);
    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFontSize().value(), Dimension(30.0, DimensionUnit::FP));
    EXPECT_EQ(layoutProperty->GetColor().value(), Color::BLUE);
}

/**
 * @tc.name: SetTextStyleNodeWithInvalidFontSize001
 * @tc.desc: Test SetTextStyle(FrameNode*) with invalid fontSize falls back to theme.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetTextStyleNodeWithInvalidFontSize001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    PickerTextStyle textStyle;
    // Invalid fontSize (not valid)
    textStyle.fontSize = Dimension(-1.0, DimensionUnit::FP);
    CalendarPickerModelNG::SetTextStyle(rawPtr, textStyle);
    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto theme = frameNode->GetTheme<CalendarTheme>(true);
    ASSERT_NE(theme, nullptr);
    EXPECT_EQ(layoutProperty->GetFontSize().value(), theme->GetEntryFontSize());
}

/**
 * @tc.name: SetPaddingWithNode001
 * @tc.desc: Test SetPadding(FrameNode*) with all padding fields populated.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetPaddingWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    PaddingProperty padding;
    padding.left = CalcLength(5.0_vp);
    padding.right = CalcLength(10.0_vp);
    padding.top = CalcLength(15.0_vp);
    padding.bottom = CalcLength(20.0_vp);
    padding.start = CalcLength(2.0_vp);
    padding.end = CalcLength(3.0_vp);
    CalendarPickerModelNG::SetPadding(rawPtr, padding);
    auto contentNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(contentNode, nullptr);
    auto layoutProperty = contentNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->GetPaddingProperty() != nullptr);
}

/**
 * @tc.name: ClearPaddingWithNode001
 * @tc.desc: Test ClearPadding(FrameNode*) resets padding to theme defaults.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ClearPaddingWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    PaddingProperty padding;
    padding.left = CalcLength(50.0_vp);
    CalendarPickerModelNG::SetPadding(rawPtr, padding);
    CalendarPickerModelNG::ClearPadding(rawPtr);
    auto contentNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(contentNode, nullptr);
    auto layoutProperty = contentNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    auto& padProp = layoutProperty->GetPaddingProperty();
    ASSERT_TRUE(padProp != nullptr);
}

/**
 * @tc.name: ClearHeightWithNode001
 * @tc.desc: Test ClearHeight(FrameNode*) resets height to theme default.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ClearHeightWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::ClearHeight(rawPtr);
    auto layoutProperty = frameNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    const auto& calcConstraint = layoutProperty->GetCalcLayoutConstraint();
    ASSERT_NE(calcConstraint, nullptr);
    ASSERT_TRUE(calcConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(calcConstraint->selfIdealSize->Height().has_value());
}

/**
 * @tc.name: ClearJSHeightWithNode001
 * @tc.desc: Test ClearJSHeight(FrameNode*) resets height to theme default.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ClearJSHeightWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::ClearJSHeight(rawPtr);
    auto layoutProperty = frameNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    const auto& calcConstraint = layoutProperty->GetCalcLayoutConstraint();
    ASSERT_NE(calcConstraint, nullptr);
    ASSERT_TRUE(calcConstraint->selfIdealSize.has_value());
    ASSERT_TRUE(calcConstraint->selfIdealSize->Height().has_value());
}

/**
 * @tc.name: ClearBorderColorWithNode001
 * @tc.desc: Test ClearBorderColor(FrameNode*) resets border color to theme.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ClearBorderColorWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::ClearBorderColor(rawPtr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto borderColor = renderContext->GetBorderColor();
    ASSERT_TRUE(borderColor.has_value());
}

/**
 * @tc.name: ClearBorderRadiusWithNode001
 * @tc.desc: Test ClearBorderRadius(FrameNode*) resets border radius to theme.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ClearBorderRadiusWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::ClearBorderRadius(rawPtr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto borderRadius = renderContext->GetBorderRadius();
    ASSERT_TRUE(borderRadius.has_value());
}

/**
 * @tc.name: ClearBorderWidthWithNode001
 * @tc.desc: Test ClearBorderWidth(FrameNode*) resets border width to theme.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ClearBorderWidthWithNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::ClearBorderWidth(rawPtr);
    auto layoutProperty = frameNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    const auto& borderWidthProp = layoutProperty->GetBorderWidthProperty();
    EXPECT_NE(borderWidthProp, nullptr);
}

/**
 * @tc.name: GetYearMonthDayNode001
 * @tc.desc: Test GetYearNode, GetMonthNode, GetDayNode with a valid picker node.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, GetYearMonthDayNode001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto yearNode = CalendarPickerModelNG::GetYearNode(rawPtr);
    ASSERT_NE(yearNode, nullptr);
    auto monthNode = CalendarPickerModelNG::GetMonthNode(rawPtr);
    ASSERT_NE(monthNode, nullptr);
    auto dayNode = CalendarPickerModelNG::GetDayNode(rawPtr);
    ASSERT_NE(dayNode, nullptr);
}

/**
 * @tc.name: UpdateSelectedDateContent001
 * @tc.desc: Test UpdateSelectedDateContent via SetSelectDateWithNode updates text nodes.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, UpdateSelectedDateContent001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    // Set a date with single-digit month and day to test leading zero logic
    CalendarPickerModelNG::SetSelectDateWithNode(rawPtr, 2024, 3, 7);
    auto yearNode = CalendarPickerModelNG::GetYearNode(rawPtr);
    ASSERT_NE(yearNode, nullptr);
    auto yearProp = yearNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(yearProp, nullptr);
    EXPECT_EQ(yearProp->GetContentValue(), u"2024");
    auto monthNode = CalendarPickerModelNG::GetMonthNode(rawPtr);
    ASSERT_NE(monthNode, nullptr);
    auto monthProp = monthNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(monthProp, nullptr);
    EXPECT_EQ(monthProp->GetContentValue(), u"03");
    auto dayNode = CalendarPickerModelNG::GetDayNode(rawPtr);
    ASSERT_NE(dayNode, nullptr);
    auto dayProp = dayNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(dayProp, nullptr);
    EXPECT_EQ(dayProp->GetContentValue(), u"07");
}

/**
 * @tc.name: UpdateSelectedDateContent002
 * @tc.desc: Test UpdateSelectedDateContent with double-digit month and day (no leading zero).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, UpdateSelectedDateContent002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    CalendarPickerModelNG::SetSelectDateWithNode(rawPtr, 2024, 11, 25);
    auto monthNode = CalendarPickerModelNG::GetMonthNode(rawPtr);
    ASSERT_NE(monthNode, nullptr);
    auto monthProp = monthNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(monthProp, nullptr);
    EXPECT_EQ(monthProp->GetContentValue(), u"11");
    auto dayNode = CalendarPickerModelNG::GetDayNode(rawPtr);
    ASSERT_NE(dayNode, nullptr);
    auto dayProp = dayNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(dayProp, nullptr);
    EXPECT_EQ(dayProp->GetContentValue(), u"25");
}

/**
 * @tc.name: SetEdgeAlignViaViewStack001
 * @tc.desc: Test SetEdgeAlign via ViewStackProcessor (instance method).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetEdgeAlignViaViewStack001, TestSize.Level1)
{
    CalendarSettingData settingData;
    CalendarPickerModelNG calendarPickerModel;
    calendarPickerModel.Create(settingData);
    DimensionOffset offset(5.0_vp, 5.0_vp);
    calendarPickerModel.SetEdgeAlign(CalendarEdgeAlign::EDGE_ALIGN_CENTER, offset);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetDialogAlignType().value_or(CalendarEdgeAlign::EDGE_ALIGN_END),
              CalendarEdgeAlign::EDGE_ALIGN_CENTER);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: SetTextStyleViaViewStack001
 * @tc.desc: Test SetTextStyle via ViewStackProcessor with valid and invalid fontSize.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetTextStyleViaViewStack001, TestSize.Level1)
{
    CalendarSettingData settingData;
    CalendarPickerModelNG calendarPickerModel;
    calendarPickerModel.Create(settingData);
    PickerTextStyle textStyle;
    textStyle.fontSize = Dimension(25.0, DimensionUnit::FP);
    textStyle.textColor = Color::GREEN;
    textStyle.fontWeight = FontWeight::W500;
    calendarPickerModel.SetTextStyle(textStyle);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFontSize().value(), Dimension(25.0, DimensionUnit::FP));
    EXPECT_EQ(layoutProperty->GetColor().value(), Color::GREEN);
    EXPECT_EQ(layoutProperty->GetWeight().value(), FontWeight::W500);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: SetPaddingViaViewStack001
 * @tc.desc: Test SetPadding via ViewStackProcessor with padding fields.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetPaddingViaViewStack001, TestSize.Level1)
{
    CalendarSettingData settingData;
    CalendarPickerModelNG calendarPickerModel;
    calendarPickerModel.Create(settingData);
    PaddingProperty padding;
    padding.top = CalcLength(8.0_vp);
    padding.bottom = CalcLength(8.0_vp);
    calendarPickerModel.SetPadding(padding);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto contentNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(contentNode, nullptr);
    auto layoutProperty = contentNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->GetPaddingProperty() != nullptr);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ClearBorderViaViewStack001
 * @tc.desc: Test ClearBorder, ClearBorderColor, ClearBorderRadius, ClearBorderWidth, ClearHeight, ClearPadding
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ClearBorderViaViewStack001, TestSize.Level1)
{
    CalendarSettingData settingData;
    CalendarPickerModelNG calendarPickerModel;
    calendarPickerModel.Create(settingData);
    calendarPickerModel.ClearBorderColor();
    calendarPickerModel.ClearBorderRadius();
    calendarPickerModel.ClearBorderWidth();
    calendarPickerModel.ClearHeight();
    calendarPickerModel.ClearPadding();
    calendarPickerModel.ClearBorder();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->GetBorderColor().has_value());
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: SetMarkTodayViaViewStack001
 * @tc.desc: Test SetMarkToday via ViewStackProcessor.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetMarkTodayViaViewStack001, TestSize.Level1)
{
    CalendarSettingData settingData;
    CalendarPickerModelNG calendarPickerModel;
    calendarPickerModel.Create(settingData);
    calendarPickerModel.SetMarkToday(true);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    EXPECT_TRUE(pickerPattern->GetMarkToday());
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: SetFirstDayOfWeekViaViewStack001
 * @tc.desc: Test SetFirstDayOfWeek via ViewStackProcessor.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetFirstDayOfWeekViaViewStack001, TestSize.Level1)
{
    CalendarSettingData settingData;
    CalendarPickerModelNG calendarPickerModel;
    calendarPickerModel.Create(settingData);
    calendarPickerModel.SetFirstDayOfWeek(5);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    EXPECT_EQ(pickerPattern->GetFirstDayOfWeek(), 5);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: SetOnChangeAndChangeEventViaViewStack001
 * @tc.desc: Test SetOnChange and SetChangeEvent via ViewStackProcessor.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, SetOnChangeAndChangeEventViaViewStack001, TestSize.Level1)
{
    CalendarSettingData settingData;
    CalendarPickerModelNG calendarPickerModel;
    calendarPickerModel.Create(settingData);
    bool onChangeCalled = false;
    auto onChange = [&onChangeCalled](const std::string& /* info */) { onChangeCalled = true; };
    calendarPickerModel.SetOnChange(onChange);
    calendarPickerModel.SetChangeEvent(onChange);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto eventHub = frameNode->GetEventHub<CalendarPickerEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->UpdateOnChangeEvent("test");
    EXPECT_TRUE(onChangeCalled);
    onChangeCalled = false;
    eventHub->UpdateChangeEvent("test");
    EXPECT_TRUE(onChangeCalled);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: ParseNormalTextStyleResObj001
 * @tc.desc: Test ParseNormalTextStyleResObj when ConfigChangePerform is false (early return).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ParseNormalTextStyleResObj001, TestSize.Level1)
{
    g_isConfigChangePerform = false;
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    PickerTextStyle textStyle;
    textStyle.textColorResObj = AceType::MakeRefPtr<ResourceObject>();
    // ConfigChangePerform is false, so resource should not be registered
    CalendarPickerModelNG::SetTextStyle(rawPtr, textStyle);
    EXPECT_EQ(pickerPattern->resourceMgr_, nullptr);
}

/**
 * @tc.name: ParseNormalTextStyleResObj002
 * @tc.desc: Test ParseNormalTextStyleResObj when ConfigChangePerform is true and no resObjs (RemoveResObj path).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ParseNormalTextStyleResObj002, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->resourceMgr_ = AceType::MakeRefPtr<PatternResourceManager>();
    PickerTextStyle textStyle;
    // No resObjs set, should call RemoveResObj which clears the empty manager
    CalendarPickerModelNG::SetTextStyle(rawPtr, textStyle);
    // After RemoveResObj, the empty resourceMgr_ is set to nullptr
    EXPECT_EQ(pickerPattern->resourceMgr_, nullptr);
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ParseNormalTextStyleResObj003
 * @tc.desc: Test ParseNormalTextStyleResObj registers resource when ConfigChangePerform is true and resObjs exist.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ParseNormalTextStyleResObj003, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->resourceMgr_ = AceType::MakeRefPtr<PatternResourceManager>();
    PickerTextStyle textStyle;
    textStyle.textColorResObj = AceType::MakeRefPtr<ResourceObject>();
    textStyle.fontSizeResObj = AceType::MakeRefPtr<ResourceObject>();
    textStyle.fontFamilyResObj = AceType::MakeRefPtr<ResourceObject>();
    CalendarPickerModelNG::SetTextStyle(rawPtr, textStyle);
    auto& resMap = pickerPattern->resourceMgr_->resMap_;
    EXPECT_FALSE(resMap.find("CalendarPickerNormalTextStyle") == resMap.end());
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ParseEdgeAlignResObjWithNode001
 * @tc.desc: Test ParseEdgeAlignResObj(FrameNode*) when ConfigChangePerform is true.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ParseEdgeAlignResObjWithNode001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->resourceMgr_ = AceType::MakeRefPtr<PatternResourceManager>();
    RefPtr<ResourceObject> dxResObj = AceType::MakeRefPtr<ResourceObject>();
    RefPtr<ResourceObject> dyResObj = AceType::MakeRefPtr<ResourceObject>();
    std::vector<RefPtr<ResourceObject>> resArray = { dxResObj, dyResObj };
    CalendarPickerModelNG::ParseEdgeAlignResObj(rawPtr, resArray);
    auto& resMap = pickerPattern->resourceMgr_->resMap_;
    EXPECT_FALSE(resMap.find("CalendarPicker.EdgeAlign") == resMap.end());
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ParseEdgeAlignResObjWithNode002
 * @tc.desc: Test ParseEdgeAlignResObj(FrameNode*) when ConfigChangePerform is false (early return).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, ParseEdgeAlignResObjWithNode002, TestSize.Level1)
{
    g_isConfigChangePerform = false;
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    RefPtr<ResourceObject> dxResObj;
    RefPtr<ResourceObject> dyResObj;
    std::vector<RefPtr<ResourceObject>> resArray = { dxResObj, dyResObj };
    CalendarPickerModelNG::ParseEdgeAlignResObj(rawPtr, resArray);
    EXPECT_EQ(pickerPattern->resourceMgr_, nullptr);
}

/**
 * @tc.name: CalendarPickerRemoveResObjWithNode001
 * @tc.desc: Test CalendarPickerRemoveResObj(FrameNode*) when ConfigChangePerform is true.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, CalendarPickerRemoveResObjWithNode001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->resourceMgr_ = AceType::MakeRefPtr<PatternResourceManager>();
    RefPtr<ResourceObject> dxResObj = AceType::MakeRefPtr<ResourceObject>();
    RefPtr<ResourceObject> dyResObj = AceType::MakeRefPtr<ResourceObject>();
    std::vector<RefPtr<ResourceObject>> resArray = { dxResObj, dyResObj };
    CalendarPickerModelNG::ParseEdgeAlignResObj(rawPtr, resArray);
    CalendarPickerModelNG::CalendarPickerRemoveResObj(rawPtr, "CalendarPicker.EdgeAlign");
    EXPECT_EQ(pickerPattern->resourceMgr_, nullptr);
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: CalendarPickerRemoveResObjWithNode002
 * @tc.desc: Test CalendarPickerRemoveResObj(FrameNode*) when ConfigChangePerform is false (early return).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, CalendarPickerRemoveResObjWithNode002, TestSize.Level1)
{
    g_isConfigChangePerform = false;
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto* rawPtr = AceType::RawPtr(frameNode);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    CalendarPickerModelNG::CalendarPickerRemoveResObj(rawPtr, "SomeKey");
    EXPECT_EQ(pickerPattern->resourceMgr_, nullptr);
}

/**
 * @tc.name: CreateFrameNode001
 * @tc.desc: Test CreateFrameNode static method creates a valid picker node.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, CreateFrameNode001, TestSize.Level1)
{
    int32_t nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto frameNode = CalendarPickerModelNG::CreateFrameNode(nodeId);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::CALENDAR_PICKER_ETS_TAG);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
}

/**
 * @tc.name: CreateCalendarPickerStatic001
 * @tc.desc: Test CreateCalendarPicker static method creates a valid node with default text style.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, CreateCalendarPickerStatic001, TestSize.Level1)
{
    CalendarSettingData settingData;
    CalendarPickerModelNG::CreateCalendarPicker(settingData);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::CALENDAR_PICKER_ETS_TAG);
    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: NullFrameNodeSafety001
 * @tc.desc: Test that static methods handle null frameNode safely.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, NullFrameNodeSafety001, TestSize.Level1)
{
    FrameNode* nullNode = nullptr;
    // These should not crash
    CalendarPickerModelNG::SetStartDateWithNode(nullNode, 2020, 1, 1);
    CalendarPickerModelNG::SetEndDateWithNode(nullNode, 2020, 1, 1);
    CalendarPickerModelNG::SetSelectDateWithNode(nullNode, 2020, 1, 1);
    auto startDate = CalendarPickerModelNG::GetStartDateWithNode(nullNode);
    EXPECT_EQ(startDate.GetYear(), 0);
    auto endDate = CalendarPickerModelNG::GetEndDateWithNode(nullNode);
    EXPECT_EQ(endDate.GetYear(), 0);
    auto selectedDate = CalendarPickerModelNG::GetSelectDateWithNode(nullNode);
    // Returns PickerDate::Current()
    EXPECT_GE(selectedDate.GetYear(), 1970);
    auto markToday = CalendarPickerModelNG::GetMarkToday(nullNode);
    EXPECT_FALSE(markToday);
    auto firstDay = CalendarPickerModelNG::GetFirstDayOfWeek(nullNode);
    EXPECT_EQ(firstDay, 0);
    auto disabledRange = CalendarPickerModelNG::GetDisabledDateRange(nullNode);
    EXPECT_EQ(disabledRange, "");
    SUCCEED();
}

/**
 * @tc.name: NullFrameNodeSafety002
 * @tc.desc: Test that static getter methods handle null frameNode safely.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, NullFrameNodeSafety002, TestSize.Level1)
{
    FrameNode* nullNode = nullptr;
    auto alignType = CalendarPickerModelNG::GetEdgeAlignType(nullNode);
    EXPECT_EQ(alignType, CalendarEdgeAlign::EDGE_ALIGN_END);
    auto offset = CalendarPickerModelNG::GetEdgeOffset(nullNode);
    EXPECT_EQ(offset.GetX().Value(), 0.0);
    auto textStyle = CalendarPickerModelNG::GetTextStyle(nullNode);
    EXPECT_FALSE(textStyle.textColor.has_value());
    Dimension radius = TEST_HINT_RADIUS;
    CalendarPickerModelNG::SetHintRadiusWithNode(nullNode, radius);
    auto resultRadius = CalendarPickerModelNG::GetHintRadius(nullNode);
    EXPECT_FLOAT_EQ(resultRadius.Value(), 16.0f);
    SUCCEED();
}

/**
 * @tc.name: NullFrameNodeGetYearMonthDay001
 * @tc.desc: Test GetYearNode/MonthNode/DayNode with null returns nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelNgSupplementTest, NullFrameNodeGetYearMonthDay001, TestSize.Level1)
{
    FrameNode* nullNode = nullptr;
    EXPECT_EQ(CalendarPickerModelNG::GetYearNode(nullNode), nullptr);
    EXPECT_EQ(CalendarPickerModelNG::GetMonthNode(nullNode), nullptr);
    EXPECT_EQ(CalendarPickerModelNG::GetDayNode(nullNode), nullptr);
}

} // namespace OHOS::Ace::NG
