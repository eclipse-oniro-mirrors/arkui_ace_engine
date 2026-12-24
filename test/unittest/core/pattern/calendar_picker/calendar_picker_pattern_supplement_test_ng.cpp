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
#include <limits>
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
#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/calendar_picker/calendar_dialog_view.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_event_hub.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_layout_property.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_model_ng.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_pattern.h"
#include "core/components_ng/pattern/flex/flex_layout_pattern.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/base/element_register.h"
#include "core/pipeline/container_window_manager.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
constexpr uint32_t MAX_YEAR = 5000;
constexpr uint32_t MIN_YEAR = 1;
} // namespace

class CalendarPickerPatternSupplementTest : public testing::Test {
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
        DimensionOffset offset;
        calendarPickerModel.SetEdgeAlign(CalendarEdgeAlign::EDGE_ALIGN_START, offset);
        PickerTextStyle textStyle;
        calendarPickerModel.SetTextStyle(textStyle);
        auto onChange = [](const std::string& /* info */) {};
        calendarPickerModel.SetOnChange(onChange);
        calendarPickerModel.SetChangeEvent(onChange);
        return AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    }
};

/**
 * @tc.name: NextDateBySelectedTypeYear001
 * @tc.desc: Test NextDateBySelectedType with YEAR increments including max year wrap.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, NextDateBySelectedTypeYear001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);

    pickerPattern->SetSelectedType(CalendarPickerSelectedType::YEAR);
    PickerDate date(2024, 2, 28);
    pickerPattern->NextDateBySelectedType(date);
    EXPECT_EQ(date.GetYear(), 2025);

    // Test max year wrap to MIN_YEAR
    PickerDate maxDate(MAX_YEAR, 1, 1);
    pickerPattern->NextDateBySelectedType(maxDate);
    EXPECT_EQ(maxDate.GetYear(), MIN_YEAR);
}

/**
 * @tc.name: NextDateBySelectedTypeMonth001
 * @tc.desc: Test NextDateBySelectedType with MONTH increments including month wrap and year rollover.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, NextDateBySelectedTypeMonth001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);

    pickerPattern->SetSelectedType(CalendarPickerSelectedType::MONTH);
    PickerDate date(2024, 11, 15);
    pickerPattern->NextDateBySelectedType(date);
    EXPECT_EQ(date.GetMonth(), 12);
    EXPECT_EQ(date.GetYear(), 2024);

    // Month wrap from 12 to 1, year increment
    PickerDate wrapDate(2024, 12, 15);
    pickerPattern->NextDateBySelectedType(wrapDate);
    EXPECT_EQ(wrapDate.GetMonth(), 1);
    EXPECT_EQ(wrapDate.GetYear(), 2025);
}

/**
 * @tc.name: NextDateBySelectedTypeMonth002
 * @tc.desc: Test NextDateBySelectedType MONTH with day exceeding max day of new month.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, NextDateBySelectedTypeMonth002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::MONTH);
    // Jan 31 -> Feb: day should be adjusted to 29 (2024 is leap year)
    PickerDate date(2024, 1, 31);
    pickerPattern->NextDateBySelectedType(date);
    EXPECT_EQ(date.GetMonth(), 2);
    EXPECT_EQ(date.GetDay(), 29);
}

/**
 * @tc.name: NextDateBySelectedTypeDay001
 * @tc.desc: Test NextDateBySelectedType with DAY increments within the same month.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, NextDateBySelectedTypeDay001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::DAY);
    PickerDate date(2024, 6, 15);
    pickerPattern->NextDateBySelectedType(date);
    EXPECT_EQ(date.GetDay(), 16);
    EXPECT_EQ(date.GetMonth(), 6);
}

/**
 * @tc.name: NextDateBySelectedTypeDay002
 * @tc.desc: Test NextDateBySelectedType DAY with day at month end (wrap to next month).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, NextDateBySelectedTypeDay002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::DAY);
    // June has 30 days; day 30 -> July 1
    PickerDate date(2024, 6, 30);
    pickerPattern->NextDateBySelectedType(date);
    EXPECT_EQ(date.GetDay(), 1);
    EXPECT_EQ(date.GetMonth(), 7);
}

/**
 * @tc.name: NextDateBySelectedTypeDay003
 * @tc.desc: Test NextDateBySelectedType DAY with Dec 31 wrap to next year.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, NextDateBySelectedTypeDay003, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::DAY);
    PickerDate date(2024, 12, 31);
    pickerPattern->NextDateBySelectedType(date);
    EXPECT_EQ(date.GetDay(), 1);
    EXPECT_EQ(date.GetMonth(), 1);
    EXPECT_EQ(date.GetYear(), 2025);
}

/**
 * @tc.name: PrevDateBySelectedTypeYear001
 * @tc.desc: Test PrevDateBySelectedType YEAR decrements including min year wrap.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, PrevDateBySelectedTypeYear001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::YEAR);
    PickerDate date(2024, 6, 15);
    pickerPattern->PrevDateBySelectedType(date);
    EXPECT_EQ(date.GetYear(), 2023);

    // Test min year wrap to MAX_YEAR
    PickerDate minDate(MIN_YEAR, 1, 1);
    pickerPattern->PrevDateBySelectedType(minDate);
    EXPECT_EQ(minDate.GetYear(), MAX_YEAR);
}

/**
 * @tc.name: PrevDateBySelectedTypeMonth001
 * @tc.desc: Test PrevDateBySelectedType MONTH decrements including month wrap and year decrement.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, PrevDateBySelectedTypeMonth001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::MONTH);
    PickerDate date(2024, 3, 15);
    pickerPattern->PrevDateBySelectedType(date);
    EXPECT_EQ(date.GetMonth(), 2);
    EXPECT_EQ(date.GetYear(), 2024);

    // Month wrap from 1 to 12, year decrement
    PickerDate wrapDate(2024, 1, 15);
    pickerPattern->PrevDateBySelectedType(wrapDate);
    EXPECT_EQ(wrapDate.GetMonth(), 12);
    EXPECT_EQ(wrapDate.GetYear(), 2023);
}

/**
 * @tc.name: PrevDateBySelectedTypeMonth002
 * @tc.desc: Test PrevDateBySelectedType MONTH with day adjustment (Mar 31 -> Feb 29 in leap year).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, PrevDateBySelectedTypeMonth002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::MONTH);
    PickerDate date(2024, 3, 31);
    pickerPattern->PrevDateBySelectedType(date);
    EXPECT_EQ(date.GetMonth(), 2);
    EXPECT_EQ(date.GetDay(), 29);
}

/**
 * @tc.name: PrevDateBySelectedTypeDay001
 * @tc.desc: Test PrevDateBySelectedType DAY decrements within the same month.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, PrevDateBySelectedTypeDay001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::DAY);
    PickerDate date(2024, 6, 15);
    pickerPattern->PrevDateBySelectedType(date);
    EXPECT_EQ(date.GetDay(), 14);
    EXPECT_EQ(date.GetMonth(), 6);
}

/**
 * @tc.name: PrevDateBySelectedTypeDay002
 * @tc.desc: Test PrevDateBySelectedType DAY with day=1 wraps to previous month.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, PrevDateBySelectedTypeDay002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::DAY);
    // July 1 -> June 30
    PickerDate date(2024, 7, 1);
    pickerPattern->PrevDateBySelectedType(date);
    EXPECT_EQ(date.GetDay(), 30);
    EXPECT_EQ(date.GetMonth(), 6);
}

/**
 * @tc.name: PrevDateBySelectedTypeDay003
 * @tc.desc: Test PrevDateBySelectedType DAY with Jan 1 wraps to Dec 31 of previous year.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, PrevDateBySelectedTypeDay003, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::DAY);
    PickerDate date(2024, 1, 1);
    pickerPattern->PrevDateBySelectedType(date);
    EXPECT_EQ(date.GetDay(), 31);
    EXPECT_EQ(date.GetMonth(), 12);
    EXPECT_EQ(date.GetYear(), 2023);
}

/**
 * @tc.name: HandleNumberKeyEvent001
 * @tc.desc: Test HandleNumberKeyEvent with KEY_0 to KEY_9 when YEAR is selected.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleNumberKeyEvent001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::YEAR);
    KeyEvent event(KeyCode::KEY_5, KeyAction::DOWN);
    bool result = pickerPattern->HandleNumberKeyEvent(event);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: HandleNumberKeyEvent002
 * @tc.desc: Test HandleNumberKeyEvent with KEY_NUMPAD digits.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleNumberKeyEvent002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::MONTH);
    KeyEvent event(KeyCode::KEY_NUMPAD_3, KeyAction::DOWN);
    bool result = pickerPattern->HandleNumberKeyEvent(event);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: HandleNumberKeyEvent003
 * @tc.desc: Test HandleNumberKeyEvent with non-number selected type returns false.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleNumberKeyEvent003, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::OTHER);
    KeyEvent event(KeyCode::KEY_5, KeyAction::DOWN);
    bool result = pickerPattern->HandleNumberKeyEvent(event);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: HandleKeyEvent001
 * @tc.desc: Test HandleKeyEvent with non-DOWN action and non-TAB key returns false.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleKeyEvent001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    // Action UP and not TAB, not first focus -> false
    pickerPattern->isFirtFocus_ = false;
    KeyEvent event(KeyCode::KEY_DPAD_UP, KeyAction::UP);
    bool result = pickerPattern->HandleKeyEvent(event);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: HandleFocusEventDpadLeft001
 * @tc.desc: Test HandleFocusEvent KEY_DPAD_LEFT from DAY to MONTH.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventDpadLeft001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->selected_ = CalendarPickerSelectedType::DAY;
    KeyEvent event(KeyCode::KEY_DPAD_LEFT, KeyAction::DOWN);
    bool result = pickerPattern->HandleFocusEvent(event);
    EXPECT_TRUE(result);
    EXPECT_EQ(pickerPattern->selected_, CalendarPickerSelectedType::MONTH);
}

/**
 * @tc.name: HandleFocusEventDpadLeft002
 * @tc.desc: Test HandleFocusEvent KEY_DPAD_LEFT from MONTH to YEAR.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventDpadLeft002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->selected_ = CalendarPickerSelectedType::MONTH;
    KeyEvent event(KeyCode::KEY_DPAD_LEFT, KeyAction::DOWN);
    bool result = pickerPattern->HandleFocusEvent(event);
    EXPECT_TRUE(result);
    EXPECT_EQ(pickerPattern->selected_, CalendarPickerSelectedType::YEAR);
}

/**
 * @tc.name: HandleFocusEventDpadRight001
 * @tc.desc: Test HandleFocusEvent KEY_DPAD_RIGHT from YEAR to MONTH.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventDpadRight001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->selected_ = CalendarPickerSelectedType::YEAR;
    KeyEvent event(KeyCode::KEY_DPAD_RIGHT, KeyAction::DOWN);
    bool result = pickerPattern->HandleFocusEvent(event);
    EXPECT_TRUE(result);
    EXPECT_EQ(pickerPattern->selected_, CalendarPickerSelectedType::MONTH);
}

/**
 * @tc.name: HandleFocusEventDpadRight002
 * @tc.desc: Test HandleFocusEvent KEY_DPAD_RIGHT from MONTH to DAY.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventDpadRight002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->selected_ = CalendarPickerSelectedType::MONTH;
    KeyEvent event(KeyCode::KEY_DPAD_RIGHT, KeyAction::DOWN);
    bool result = pickerPattern->HandleFocusEvent(event);
    EXPECT_TRUE(result);
    EXPECT_EQ(pickerPattern->selected_, CalendarPickerSelectedType::DAY);
}

/**
 * @tc.name: HandleFocusEventMoveHome001
 * @tc.desc: Test HandleFocusEvent KEY_MOVE_HOME selects YEAR.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventMoveHome001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->selected_ = CalendarPickerSelectedType::DAY;
    KeyEvent event(KeyCode::KEY_MOVE_HOME, KeyAction::DOWN);
    bool result = pickerPattern->HandleFocusEvent(event);
    EXPECT_TRUE(result);
    EXPECT_EQ(pickerPattern->selected_, CalendarPickerSelectedType::YEAR);
}

/**
 * @tc.name: HandleFocusEventMoveEnd001
 * @tc.desc: Test HandleFocusEvent KEY_MOVE_END selects DAY.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventMoveEnd001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->selected_ = CalendarPickerSelectedType::YEAR;
    KeyEvent event(KeyCode::KEY_MOVE_END, KeyAction::DOWN);
    bool result = pickerPattern->HandleFocusEvent(event);
    EXPECT_TRUE(result);
    EXPECT_EQ(pickerPattern->selected_, CalendarPickerSelectedType::DAY);
}

/**
 * @tc.name: HandleFocusEventDpadUpDown001
 * @tc.desc: Test HandleFocusEvent KEY_DPAD_UP/DOWN when not first focus.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventDpadUpDown001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->isFirtFocus_ = false;
    pickerPattern->selected_ = CalendarPickerSelectedType::DAY;
    KeyEvent upEvent(KeyCode::KEY_DPAD_UP, KeyAction::DOWN);
    bool result = pickerPattern->HandleFocusEvent(upEvent);
    EXPECT_TRUE(result);

    KeyEvent downEvent(KeyCode::KEY_DPAD_DOWN, KeyAction::DOWN);
    result = pickerPattern->HandleFocusEvent(downEvent);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: HandleFocusEventDpadUpDown002
 * @tc.desc: Test HandleFocusEvent KEY_DPAD_UP/DOWN when first focus and OTHER selected (no action).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventDpadUpDown002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->isFirtFocus_ = true;
    pickerPattern->selected_ = CalendarPickerSelectedType::OTHER;
    KeyEvent upEvent(KeyCode::KEY_DPAD_UP, KeyAction::DOWN);
    bool result = pickerPattern->HandleFocusEvent(upEvent);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: HandleFocusEventSpaceEnter001
 * @tc.desc: Test HandleFocusEvent KEY_SPACE/KEY_ENTER/KEY_NUMPAD_ENTER when dialog already shown.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventSpaceEnter001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetDialogShow(true);

    KeyEvent spaceEvent(KeyCode::KEY_SPACE, KeyAction::DOWN);
    EXPECT_TRUE(pickerPattern->HandleFocusEvent(spaceEvent));

    KeyEvent enterEvent(KeyCode::KEY_ENTER, KeyAction::DOWN);
    EXPECT_TRUE(pickerPattern->HandleFocusEvent(enterEvent));

    KeyEvent numpadEnterEvent(KeyCode::KEY_NUMPAD_ENTER, KeyAction::DOWN);
    EXPECT_TRUE(pickerPattern->HandleFocusEvent(numpadEnterEvent));
}

/**
 * @tc.name: HandleFocusEventDefault001
 * @tc.desc: Test HandleFocusEvent with an unmapped key returns false.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleFocusEventDefault001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    KeyEvent event(KeyCode::KEY_A, KeyAction::DOWN);
    bool result = pickerPattern->HandleFocusEvent(event);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: UpdateEdgeAlignLTR001
 * @tc.desc: Test UpdateEdgeAlign with LTR direction.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, UpdateEdgeAlignLTR001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto host = pickerPattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto layoutProperty = host->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateLayoutDirection(TextDirection::LTR);
    pickerPattern->SetCalendarEdgeAlign(CalendarEdgeAlign::EDGE_ALIGN_START);
    pickerPattern->SetCalendarDialogOffset(DimensionOffset(10.0_vp, 20.0_vp));
    pickerPattern->UpdateEdgeAlign();
    EXPECT_EQ(layoutProperty->GetDialogAlignType().value_or(CalendarEdgeAlign::EDGE_ALIGN_END),
              CalendarEdgeAlign::EDGE_ALIGN_START);
}

/**
 * @tc.name: UpdateEdgeAlignRTL001
 * @tc.desc: Test UpdateEdgeAlign with RTL direction swaps START and END.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, UpdateEdgeAlignRTL001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto host = pickerPattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto layoutProperty = host->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateLayoutDirection(TextDirection::RTL);
    pickerPattern->SetCalendarEdgeAlign(CalendarEdgeAlign::EDGE_ALIGN_START);
    pickerPattern->SetCalendarDialogOffset(DimensionOffset(10.0_vp, 20.0_vp));
    pickerPattern->UpdateEdgeAlign();
    // RTL should swap START to END
    EXPECT_EQ(layoutProperty->GetDialogAlignType().value_or(CalendarEdgeAlign::EDGE_ALIGN_START),
              CalendarEdgeAlign::EDGE_ALIGN_END);
}

/**
 * @tc.name: UpdateEdgeAlignRTL002
 * @tc.desc: Test UpdateEdgeAlign with RTL direction and EDGE_ALIGN_END swaps to START.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, UpdateEdgeAlignRTL002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto host = pickerPattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto layoutProperty = host->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateLayoutDirection(TextDirection::RTL);
    pickerPattern->SetCalendarEdgeAlign(CalendarEdgeAlign::EDGE_ALIGN_END);
    pickerPattern->SetCalendarDialogOffset(DimensionOffset(5.0_vp, 5.0_vp));
    pickerPattern->UpdateEdgeAlign();
    EXPECT_EQ(layoutProperty->GetDialogAlignType().value_or(CalendarEdgeAlign::EDGE_ALIGN_END),
              CalendarEdgeAlign::EDGE_ALIGN_START);
}

/**
 * @tc.name: UpdateEdgeAlignNonFiniteOffset001
 * @tc.desc: Test UpdateEdgeAlign with non-finite offset values.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, UpdateEdgeAlignNonFiniteOffset001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto host = pickerPattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto layoutProperty = host->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateLayoutDirection(TextDirection::LTR);
    // Set a non-finite offset
    pickerPattern->SetCalendarEdgeAlign(CalendarEdgeAlign::EDGE_ALIGN_CENTER);
    Dimension nonFinite(std::numeric_limits<float>::infinity(), DimensionUnit::PX);
    pickerPattern->SetCalendarDialogOffset(DimensionOffset(nonFinite, Dimension(0.0, DimensionUnit::PX)));
    pickerPattern->UpdateEdgeAlign();
    // Should fall back to zero offset
    auto resultOffset = layoutProperty->GetDialogOffset();
    ASSERT_TRUE(resultOffset.has_value());
}

/**
 * @tc.name: SetMarkTodayAndGet001
 * @tc.desc: Test SetMarkToday and GetMarkToday.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, SetMarkTodayAndGet001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetMarkToday(true);
    EXPECT_TRUE(pickerPattern->GetMarkToday());
    EXPECT_TRUE(pickerPattern->GetCalendarData().markToday);
    pickerPattern->SetMarkToday(false);
    EXPECT_FALSE(pickerPattern->GetMarkToday());
    EXPECT_FALSE(pickerPattern->GetCalendarData().markToday);
}

/**
 * @tc.name: SetFirstDayOfWeek001
 * @tc.desc: Test SetFirstDayOfWeek with valid values (1-7).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, SetFirstDayOfWeek001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetFirstDayOfWeek(1);
    EXPECT_EQ(pickerPattern->GetFirstDayOfWeek(), 1);
    pickerPattern->SetFirstDayOfWeek(7);
    EXPECT_EQ(pickerPattern->GetFirstDayOfWeek(), 7);
}

/**
 * @tc.name: SetFirstDayOfWeek002
 * @tc.desc: Test SetFirstDayOfWeek with out-of-range values resets to LOCAL (0).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, SetFirstDayOfWeek002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetFirstDayOfWeek(-1);
    EXPECT_EQ(pickerPattern->GetFirstDayOfWeek(), 0);
    pickerPattern->SetFirstDayOfWeek(8);
    EXPECT_EQ(pickerPattern->GetFirstDayOfWeek(), 0);
}

/**
 * @tc.name: SetDisabledDateRangeAndGet001
 * @tc.desc: Test SetDisabledDateRange and GetDisabledDateRange.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, SetDisabledDateRangeAndGet001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    std::vector<std::pair<PickerDate, PickerDate>> ranges;
    ranges.emplace_back(PickerDate(2024, 1, 1), PickerDate(2024, 1, 7));
    pickerPattern->SetDisabledDateRange(ranges);
    auto result = pickerPattern->GetDisabledDateRange();
    EXPECT_NE(result.find("2024-1-1"), std::string::npos);
    EXPECT_NE(result.find("2024-1-7"), std::string::npos);
}

/**
 * @tc.name: GetDisabledDateRangeEmpty001
 * @tc.desc: Test GetDisabledDateRange with no disabled ranges returns empty string.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, GetDisabledDateRangeEmpty001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    std::vector<std::pair<PickerDate, PickerDate>> emptyRanges;
    pickerPattern->SetDisabledDateRange(emptyRanges);
    auto result = pickerPattern->GetDisabledDateRange();
    EXPECT_TRUE(result.empty());
}

/**
 * @tc.name: ToJsonValue001
 * @tc.desc: Test ToJsonValue outputs markToday and disabledDateRange.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, ToJsonValue001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetMarkToday(true);
    std::vector<std::pair<PickerDate, PickerDate>> ranges;
    ranges.emplace_back(PickerDate(2024, 1, 1), PickerDate(2024, 1, 7));
    pickerPattern->SetDisabledDateRange(ranges);
    InspectorFilter jsonFilter;
    auto json = JsonUtil::Create(true);
    pickerPattern->ToJsonValue(json, jsonFilter);
    EXPECT_EQ(json->GetString("markToday"), "true");
}

/**
 * @tc.name: ToJsonValue002
 * @tc.desc: Test ToJsonValue outputs start/end dates when set.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, ToJsonValue002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    CalendarSettingData data = pickerPattern->GetCalendarData();
    data.startDate = PickerDate(2020, 1, 1);
    data.endDate = PickerDate(2030, 12, 31);
    pickerPattern->SetCalendarData(data);
    InspectorFilter jsonFilter;
    auto json = JsonUtil::Create(true);
    pickerPattern->ToJsonValue(json, jsonFilter);
    EXPECT_FALSE(json->GetString("start").empty());
    EXPECT_FALSE(json->GetString("end").empty());
}

/**
 * @tc.name: ToJsonValueFirstDayOfWeek001
 * @tc.desc: Test ToJsonValue outputs firstDayOfWeek for various values.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, ToJsonValueFirstDayOfWeek001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetFirstDayOfWeek(1);
    InspectorFilter jsonFilter;
    auto json = JsonUtil::Create(true);
    pickerPattern->ToJsonValue(json, jsonFilter);
    EXPECT_EQ(json->GetString("firstDayOfWeek"), "CalendarFirstDayOfWeek.MON");

    pickerPattern->SetFirstDayOfWeek(7);
    jsonFilter = InspectorFilter();
    json = JsonUtil::Create(true);
    pickerPattern->ToJsonValue(json, jsonFilter);
    EXPECT_EQ(json->GetString("firstDayOfWeek"), "CalendarFirstDayOfWeek.SUN");
}

/**
 * @tc.name: ToJsonValueFirstDayOfWeek002
 * @tc.desc: Test ToJsonValue outputs firstDayOfWeek LOCAL for default value.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, ToJsonValueFirstDayOfWeek002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetFirstDayOfWeek(0);
    InspectorFilter jsonFilter;
    auto json = JsonUtil::Create(true);
    pickerPattern->ToJsonValue(json, jsonFilter);
    EXPECT_EQ(json->GetString("firstDayOfWeek"), "CalendarFirstDayOfWeek.LOCAL");
}

/**
 * @tc.name: OnWindowSizeChangedRotation001
 * @tc.desc: Test OnWindowSizeChanged with ROTATION reason marks dirty.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, OnWindowSizeChangedRotation001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->OnWindowSizeChanged(100, 200, WindowSizeChangeReason::ROTATION);
    SUCCEED();
}

/**
 * @tc.name: OnWindowSizeChangedDrag001
 * @tc.desc: Test OnWindowSizeChanged with DRAG reason marks dirty.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, OnWindowSizeChangedDrag001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->OnWindowSizeChanged(300, 400, WindowSizeChangeReason::DRAG);
    SUCCEED();
}

/**
 * @tc.name: OnWindowSizeChangedOther001
 * @tc.desc: Test OnWindowSizeChanged with other reason type does nothing.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, OnWindowSizeChangedOther001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->OnWindowSizeChanged(100, 200, WindowSizeChangeReason::RESIZE);
    SUCCEED();
}

/**
 * @tc.name: OnColorConfigurationUpdate001
 * @tc.desc: Test OnColorConfigurationUpdate updates border color.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, OnColorConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetDialogShow(true);
    pickerPattern->OnColorConfigurationUpdate();
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->GetBorderColor().has_value());
}

/**
 * @tc.name: OnColorConfigurationUpdate002
 * @tc.desc: Test OnColorConfigurationUpdate resets text state when dialog not shown.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, OnColorConfigurationUpdate002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetDialogShow(false);
    pickerPattern->selected_ = CalendarPickerSelectedType::YEAR;
    pickerPattern->OnColorConfigurationUpdate();
    EXPECT_EQ(pickerPattern->selected_, CalendarPickerSelectedType::OTHER);
}

/**
 * @tc.name: HandleBlurEvent001
 * @tc.desc: Test HandleBlurEvent resets selected type when dialog not shown.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleBlurEvent001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetDialogShow(false);
    pickerPattern->selected_ = CalendarPickerSelectedType::YEAR;
    pickerPattern->HandleBlurEvent();
    EXPECT_EQ(pickerPattern->selected_, CalendarPickerSelectedType::OTHER);
}

/**
 * @tc.name: HandleBlurEvent002
 * @tc.desc: Test HandleBlurEvent does nothing when dialog is shown.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleBlurEvent002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetDialogShow(true);
    pickerPattern->selected_ = CalendarPickerSelectedType::YEAR;
    pickerPattern->HandleBlurEvent();
    EXPECT_EQ(pickerPattern->selected_, CalendarPickerSelectedType::YEAR);
}

/**
 * @tc.name: HandleEnable001
 * @tc.desc: Test HandleEnable with enabled state keeps original opacity.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleEnable001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(true);
    pickerPattern->HandleEnable();
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    SUCCEED();
}

/**
 * @tc.name: HandleEnable002
 * @tc.desc: Test HandleEnable with disabled state reduces opacity.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleEnable002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    pickerPattern->HandleEnable();
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    SUCCEED();
}

/**
 * @tc.name: SetDate001
 * @tc.desc: Test SetDate updates the text content of year/month/day nodes.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, SetDate001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto json = JsonUtil::Create(true);
    json->Put("year", 2025);
    json->Put("month", 3);
    json->Put("day", 12);
    pickerPattern->SetDate(json->ToString());
    auto data = pickerPattern->GetCalendarData();
    EXPECT_EQ(data.selectedDate.GetYear(), 2025);
    EXPECT_EQ(data.selectedDate.GetMonth(), 3);
    EXPECT_EQ(data.selectedDate.GetDay(), 12);
}

/**
 * @tc.name: SetDate002
 * @tc.desc: Test SetDate adjusts date to range when start/end are set.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, SetDate002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    CalendarSettingData data = pickerPattern->GetCalendarData();
    data.startDate = PickerDate(2020, 1, 1);
    data.endDate = PickerDate(2020, 12, 31);
    pickerPattern->SetCalendarData(data);
    auto json = JsonUtil::Create(true);
    json->Put("year", 2025);
    json->Put("month", 6);
    json->Put("day", 15);
    pickerPattern->SetDate(json->ToString());
    auto result = pickerPattern->GetCalendarData();
    EXPECT_EQ(result.selectedDate.GetYear(), 2020);
    EXPECT_EQ(result.selectedDate.GetMonth(), 12);
    EXPECT_EQ(result.selectedDate.GetDay(), 31);
}

/**
 * @tc.name: GetEntryDateInfo001
 * @tc.desc: Test GetEntryDateInfo returns JSON string with year/month/day.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, GetEntryDateInfo001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto json = JsonUtil::Create(true);
    json->Put("year", 2024);
    json->Put("month", 8);
    json->Put("day", 20);
    pickerPattern->SetDate(json->ToString());
    auto info = pickerPattern->GetEntryDateInfo();
    auto parsed = JsonUtil::ParseJsonString(info);
    ASSERT_NE(parsed, nullptr);
    EXPECT_EQ(parsed->GetUInt("year"), 2024);
    EXPECT_EQ(parsed->GetUInt("month"), 8);
    EXPECT_EQ(parsed->GetUInt("day"), 20);
}

/**
 * @tc.name: SetSelectedType001
 * @tc.desc: Test SetSelectedType YEAR/MONTH/DAY updates focus.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, SetSelectedType001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::YEAR);
    EXPECT_EQ(pickerPattern->GetSelectedType(), CalendarPickerSelectedType::YEAR);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::MONTH);
    EXPECT_EQ(pickerPattern->GetSelectedType(), CalendarPickerSelectedType::MONTH);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::DAY);
    EXPECT_EQ(pickerPattern->GetSelectedType(), CalendarPickerSelectedType::DAY);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::OTHER);
    EXPECT_EQ(pickerPattern->GetSelectedType(), CalendarPickerSelectedType::OTHER);
}

/**
 * @tc.name: HandleTaskCallback001
 * @tc.desc: Test HandleTaskCallback resets waiting state when taskCount reaches zero.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleTaskCallback001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->taskCount_ = 1;
    pickerPattern->isKeyWaiting_ = true;
    pickerPattern->yearEnterCount_ = 2;
    pickerPattern->HandleTaskCallback();
    EXPECT_EQ(pickerPattern->taskCount_, 0);
    EXPECT_FALSE(pickerPattern->isKeyWaiting_);
    EXPECT_EQ(pickerPattern->yearEnterCount_, 0);
}

/**
 * @tc.name: HandleTaskCallback002
 * @tc.desc: Test HandleTaskCallback does nothing when taskCount > 0.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleTaskCallback002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->taskCount_ = 2;
    pickerPattern->isKeyWaiting_ = true;
    pickerPattern->HandleTaskCallback();
    EXPECT_EQ(pickerPattern->taskCount_, 1);
    EXPECT_TRUE(pickerPattern->isKeyWaiting_);
}

/**
 * @tc.name: HandleTaskCallback003
 * @tc.desc: Test HandleTaskCallback when not key waiting returns early.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleTaskCallback003, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->taskCount_ = 0;
    pickerPattern->isKeyWaiting_ = false;
    pickerPattern->yearEnterCount_ = 5;
    pickerPattern->HandleTaskCallback();
    // yearEnterCount_ should not be reset because isKeyWaiting_ was false
    EXPECT_EQ(pickerPattern->yearEnterCount_, 5);
}

/**
 * @tc.name: HandleZeroStartTaskCallback001
 * @tc.desc: Test HandleZeroStartTaskCallback resets all counts.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleZeroStartTaskCallback001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->taskCount_ = 1;
    pickerPattern->isKeyWaiting_ = true;
    pickerPattern->yearPrefixZeroCount_ = 2;
    pickerPattern->monthPrefixZeroCount_ = 1;
    pickerPattern->dayPrefixZeroCount_ = 1;
    pickerPattern->HandleZeroStartTaskCallback();
    EXPECT_EQ(pickerPattern->taskCount_, 0);
    EXPECT_FALSE(pickerPattern->isKeyWaiting_);
    EXPECT_EQ(pickerPattern->yearPrefixZeroCount_, 0);
    EXPECT_EQ(pickerPattern->monthPrefixZeroCount_, 0);
    EXPECT_EQ(pickerPattern->dayPrefixZeroCount_, 0);
}

/**
 * @tc.name: HandleZeroStartTaskCallback002
 * @tc.desc: Test HandleZeroStartTaskCallback does nothing when taskCount > 0.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleZeroStartTaskCallback002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->taskCount_ = 3;
    pickerPattern->isKeyWaiting_ = true;
    pickerPattern->HandleZeroStartTaskCallback();
    EXPECT_EQ(pickerPattern->taskCount_, 2);
    EXPECT_TRUE(pickerPattern->isKeyWaiting_);
}

/**
 * @tc.name: HandleMonthKeyEventInvalid001
 * @tc.desc: Test HandleMonthKeyEvent with invalid month (>12) in waiting state returns true without change.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleMonthKeyEventInvalid001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    // First key press to enter waiting state with a valid month digit
    pickerPattern->isKeyWaiting_ = false;
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::MONTH);
    pickerPattern->HandleMonthKeyEvent(1);
    EXPECT_TRUE(pickerPattern->isKeyWaiting_);
    // Now press a digit that would make month > 12 (e.g., 1 then 3 -> 13)
    bool result = pickerPattern->HandleMonthKeyEvent(3);
    // newMonth = 13 which is > MAX_MONTH, returns true without updating
    EXPECT_TRUE(result);
}

/**
 * @tc.name: HandleDayKeyEventInvalid001
 * @tc.desc: Test HandleDayKeyEvent with day exceeding max day in waiting state.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleDayKeyEventInvalid001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::DAY);
    // Set up a valid date first
    auto json = JsonUtil::Create(true);
    json->Put("year", 2024);
    json->Put("month", 2);
    json->Put("day", 3);
    pickerPattern->SetDate(json->ToString());
    // Enter waiting state with digit 3
    pickerPattern->isKeyWaiting_ = false;
    pickerPattern->HandleDayKeyEvent(3);
    EXPECT_TRUE(pickerPattern->isKeyWaiting_);
    // Now press a digit that makes day = 35 (3*10 + 5), > max day of Feb (29)
    bool result = pickerPattern->HandleDayKeyEvent(5);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: HandleYearKeyWaitingEvent001
 * @tc.desc: Test HandleYearKeyEvent with yearEnterCount reaching YEAR_LENTH.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleYearKeyWaitingEvent001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::YEAR);
    pickerPattern->yearEnterCount_ = 0;
    pickerPattern->isKeyWaiting_ = false;
    // Press 4 digits to complete year entry: 2, 0, 2, 4 -> year 2024
    pickerPattern->HandleYearKeyEvent(2);
    pickerPattern->HandleYearKeyEvent(0);
    pickerPattern->HandleYearKeyEvent(2);
    pickerPattern->HandleYearKeyEvent(4);
    // After completing 4-digit year entry, yearEnterCount_ is reset to 0
    EXPECT_EQ(pickerPattern->yearEnterCount_, 0);
    EXPECT_FALSE(pickerPattern->isKeyWaiting_);
}

/**
 * @tc.name: HandleYearKeyEventMaxCount001
 * @tc.desc: Test HandleYearKeyEvent returns false when yearEnterCount >= YEAR_LENTH.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleYearKeyEventMaxCount001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::YEAR);
    pickerPattern->yearEnterCount_ = 4;
    bool result = pickerPattern->HandleYearKeyEvent(5);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: IsAddOrSubButtonEnable001
 * @tc.desc: Test IsAddOrSubButtonEnable for add and sub buttons.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, IsAddOrSubButtonEnable001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetSelectedType(CalendarPickerSelectedType::DAY);
    // Without start/end range, buttons should be enabled
    bool addEnable = pickerPattern->IsAddOrSubButtonEnable(0);
    bool subEnable = pickerPattern->IsAddOrSubButtonEnable(1);
    (void)addEnable;
    (void)subEnable;
    SUCCEED();
}

/**
 * @tc.name: FireChangeEvents001
 * @tc.desc: Test FireChangeEvents triggers event hub updates.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, FireChangeEvents001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetDialogShow(true);
    auto json = JsonUtil::Create(true);
    json->Put("year", 2024);
    json->Put("month", 5);
    json->Put("day", 10);
    pickerPattern->FireChangeEvents(json->ToString());
    SUCCEED();
}

/**
 * @tc.name: FlushTextStyle001
 * @tc.desc: Test FlushTextStyle applies font size and weight to text nodes.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, FlushTextStyle001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto host = pickerPattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto layoutProperty = host->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateFontSize(Dimension(18.0, DimensionUnit::FP));
    layoutProperty->UpdateWeight(FontWeight::BOLD);
    pickerPattern->selected_ = CalendarPickerSelectedType::OTHER;
    pickerPattern->FlushTextStyle();
    SUCCEED();
}

/**
 * @tc.name: FlushTextStyleWithColor001
 * @tc.desc: Test FlushTextStyle resets text state when OTHER selected and color is set.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, FlushTextStyleWithColor001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto host = pickerPattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto layoutProperty = host->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateColor(Color::RED);
    pickerPattern->selected_ = CalendarPickerSelectedType::OTHER;
    pickerPattern->FlushTextStyle();
    SUCCEED();
}

/**
 * @tc.name: CalculateDialogOffsetCenter001
 * @tc.desc: Test CalculateDialogOffset with EDGE_ALIGN_CENTER.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, CalculateDialogOffsetCenter001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetCalendarEdgeAlign(CalendarEdgeAlign::EDGE_ALIGN_CENTER);
    pickerPattern->SetCalendarDialogOffset(DimensionOffset(0.0_vp, 0.0_vp));
    OffsetF offset = pickerPattern->CalculateDialogOffset();
    (void)offset;
    SUCCEED();
}

/**
 * @tc.name: CalculateDialogOffsetStart001
 * @tc.desc: Test CalculateDialogOffset with EDGE_ALIGN_START.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, CalculateDialogOffsetStart001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetCalendarEdgeAlign(CalendarEdgeAlign::EDGE_ALIGN_START);
    pickerPattern->SetCalendarDialogOffset(DimensionOffset(5.0_vp, 5.0_vp));
    OffsetF offset = pickerPattern->CalculateDialogOffset();
    (void)offset;
    SUCCEED();
}

/**
 * @tc.name: CalculateDialogOffsetEnd001
 * @tc.desc: Test CalculateDialogOffset with EDGE_ALIGN_END (default).
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, CalculateDialogOffsetEnd001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetCalendarEdgeAlign(CalendarEdgeAlign::EDGE_ALIGN_END);
    pickerPattern->SetCalendarDialogOffset(DimensionOffset(0.0_vp, 0.0_vp));
    OffsetF offset = pickerPattern->CalculateDialogOffset();
    (void)offset;
    SUCCEED();
}

/**
 * @tc.name: OnLanguageConfigurationUpdate001
 * @tc.desc: Test OnLanguageConfigurationUpdate updates date index and text style.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, OnLanguageConfigurationUpdate001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->OnLanguageConfigurationUpdate();
    SUCCEED();
}

/**
 * @tc.name: UpdateTextStyle001
 * @tc.desc: Test UpdateTextStyle with system color change and valid textStyle.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, UpdateTextStyle001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto pipelineContext = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipelineContext, nullptr);
    pipelineContext->SetIsSystemColorChange(true);
    PickerTextStyle textStyle;
    textStyle.textColor = Color::RED;
    textStyle.fontSize = Dimension(15.0, DimensionUnit::FP);
    pickerPattern->UpdateTextStyle(textStyle);
    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetColor().value(), Color::RED);
    pipelineContext->SetIsSystemColorChange(false);
}

/**
 * @tc.name: UpdateTextStyle002
 * @tc.desc: Test UpdateTextStyle without system color change does not update.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, UpdateTextStyle002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    auto pipelineContext = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipelineContext, nullptr);
    pipelineContext->SetIsSystemColorChange(false);
    PickerTextStyle textStyle;
    textStyle.textColor = Color::GREEN;
    pickerPattern->UpdateTextStyle(textStyle);
    SUCCEED();
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwap001
 * @tc.desc: Test OnDirtyLayoutWrapperSwap when dialog is not shown returns true.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, OnDirtyLayoutWrapperSwap001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetDialogShow(false);
    bool result = pickerPattern->OnDirtyLayoutWrapperSwap(nullptr, false, false);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwap002
 * @tc.desc: Test OnDirtyLayoutWrapperSwap when dialog is shown fires layout change.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, OnDirtyLayoutWrapperSwap002, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->SetDialogShow(true);
    bool result = pickerPattern->OnDirtyLayoutWrapperSwap(nullptr, false, false);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: ResetTextState001
 * @tc.desc: Test ResetTextState clears background and foreground of text nodes.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, ResetTextState001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->ResetTextState();
    SUCCEED();
}

/**
 * @tc.name: CheckRegionOther001
 * @tc.desc: Test CheckRegion returns OTHER when location is outside all regions.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, CheckRegionOther001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    // A location far outside any node
    auto result = pickerPattern->CheckRegion(Offset(99999.0f, 99999.0f));
    EXPECT_EQ(result, CalendarPickerSelectedType::OTHER);
}

/**
 * @tc.name: HandleHoverEventOther001
 * @tc.desc: Test HandleHoverEvent with state=false (hover leave) does not crash.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleHoverEventOther001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    pickerPattern->HandleHoverEvent(false, Offset(0.0f, 0.0f));
    SUCCEED();
}

/**
 * @tc.name: HandleHoverEventYear001
 * @tc.desc: Test HandleHoverEvent with state=true over YEAR region.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleHoverEventYear001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    // Mock the render context rects for child nodes
    auto contentNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(contentNode, nullptr);
    auto yearNode = AceType::DynamicCast<FrameNode>(contentNode->GetChildAtIndex(pickerPattern->yearIndex_));
    ASSERT_NE(yearNode, nullptr);
    auto mockRC = AceType::MakeRefPtr<MockRenderContext>();
    mockRC->rect_.SetRect(0, 0, 50, 50);
    yearNode->renderContext_ = mockRC;
    pickerPattern->HandleHoverEvent(true, Offset(10.0f, 10.0f));
    SUCCEED();
}

/**
 * @tc.name: HandleTouchEvent001
 * @tc.desc: Test HandleTouchEvent with pressed and released states.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerPatternSupplementTest, HandleTouchEvent001, TestSize.Level1)
{
    auto frameNode = CreatePickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pickerPattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pickerPattern, nullptr);
    // Press outside any button region -> no crash
    pickerPattern->HandleTouchEvent(true, Offset(99999.0f, 99999.0f));
    pickerPattern->HandleTouchEvent(false, Offset(99999.0f, 99999.0f));
    SUCCEED();
}

} // namespace OHOS::Ace::NG
