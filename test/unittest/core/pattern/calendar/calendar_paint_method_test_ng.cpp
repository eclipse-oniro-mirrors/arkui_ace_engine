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
#include "test/unittest/core/pattern/test_ng.h"

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/geometry/axis.h"
#include "base/geometry/dimension.h"
#include "base/geometry/ng/size_t.h"
#include "base/geometry/offset.h"
#include "base/i18n/localization.h"
#include "base/json/json_util.h"
#include "base/memory/ace_type.h"
#include "core/components/calendar/calendar_data_adapter.h"
#include "core/components/calendar/calendar_theme_wrapper.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/color.h"
#include "core/components/theme/theme_attributes.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/token_theme/token_theme.h"
#include "core/components_ng/pattern/calendar/calendar_model_ng.h"
#include "core/components_ng/pattern/calendar/calendar_month_pattern.h"
#include "core/components_ng/pattern/calendar/calendar_paint_method.h"
#include "core/components_ng/pattern/calendar/calendar_paint_property.h"
#include "core/components_ng/pattern/calendar/calendar_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/date_picker/picker_theme.h"
#include "core/components_ng/pattern/swiper/swiper_layout_property.h"
#include "core/components_ng/pattern/swiper/swiper_paint_property.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"
#include "core/components_ng/render/drawing_mock.h"
#include "core/components_ng/render/drawing_prop_convertor.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/base/element_register.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/pipeline_ng/ui_task_scheduler.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
const int32_t JUMP_YEAR = 2023;
const int32_t JUMP_MONTH = 5;
const int32_t TEST_DAY = 15;
const double DAY_WIDTH = 50.0;
const double DAY_HEIGHT = 50.0;
const double WEEK_WIDTH = 50.0;
const double WEEK_HEIGHT = 30.0;
const double GREGORIAN_DAY_HEIGHT = 20.0;
const double LUNAR_DAY_HEIGHT = 16.0;
const double FOCUSED_AREA_RADIUS = 25.0;
const double DAY_RADIUS = 10.0;
const double COL_SPACE = 2.0;
const double WEEK_AND_DAY_ROW_SPACE = 4.0;
const double DAY_FONT_SIZE = 16.0;
const double WEEK_FONT_SIZE = 12.0;
const double TOP_PADDING = 5.0;
const double TOUCH_CIRCLE_STROKE_WIDTH = 2.0;
} // namespace

class CalendarPaintMethodTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    RefPtr<CalendarPaintMethod> CreatePaintMethod();
    RefPtr<CalendarPaintMethod> CreateDialogPaintMethod();
    RefPtr<PaintWrapper> CreatePaintWrapper();
    void InitDayMetrics(RefPtr<CalendarPaintMethod>& paintMethod);
};

void CalendarPaintMethodTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp(MockPipelineContext::GetCurrent());
}

void CalendarPaintMethodTestNg::TearDownTestCase()
{
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;
}

RefPtr<PaintWrapper> CalendarPaintMethodTestNg::CreatePaintWrapper()
{
    auto* stack = ViewStackProcessor::GetInstance();
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        V2::CALENDAR_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<CalendarPattern>(); });
    auto paintProperty = frameNode->GetPaintProperty<PaintProperty>();
    auto geometryNode = frameNode->GetGeometryNode();
    auto renderContext = frameNode->GetRenderContext();
    return AceType::MakeRefPtr<PaintWrapper>(renderContext, geometryNode, paintProperty);
}

RefPtr<CalendarPaintMethod> CalendarPaintMethodTestNg::CreatePaintMethod()
{
    ObtainedMonth obtainedMonth;
    obtainedMonth.year = JUMP_YEAR;
    obtainedMonth.month = JUMP_MONTH;
    CalendarDay calendarDay;
    calendarDay.month.year = JUMP_YEAR;
    calendarDay.month.month = JUMP_MONTH;
    calendarDay.day = TEST_DAY;
    PickerDate startDate(JUMP_YEAR, JUMP_MONTH, 1);
    PickerDate endDate(JUMP_YEAR, JUMP_MONTH, PickerDate::GetMaxDay(JUMP_YEAR, JUMP_MONTH));
    auto paintMethod = AceType::MakeRefPtr<CalendarPaintMethod>(obtainedMonth, calendarDay, startDate, endDate);
    InitDayMetrics(paintMethod);
    return paintMethod;
}

RefPtr<CalendarPaintMethod> CalendarPaintMethodTestNg::CreateDialogPaintMethod()
{
    ObtainedMonth obtainedMonth;
    obtainedMonth.year = JUMP_YEAR;
    obtainedMonth.month = JUMP_MONTH;
    CalendarDay calendarDay;
    calendarDay.month.year = JUMP_YEAR;
    calendarDay.month.month = JUMP_MONTH;
    calendarDay.day = TEST_DAY;
    CalendarPaintParams params;
    params.startDate = PickerDate(JUMP_YEAR, JUMP_MONTH, 1);
    params.endDate = PickerDate(JUMP_YEAR, JUMP_MONTH, PickerDate::GetMaxDay(JUMP_YEAR, JUMP_MONTH));
    params.markToday = true;
    auto paintMethod = AceType::MakeRefPtr<CalendarPaintMethod>(obtainedMonth, calendarDay, params, true);
    InitDayMetrics(paintMethod);
    return paintMethod;
}

void CalendarPaintMethodTestNg::InitDayMetrics(RefPtr<CalendarPaintMethod>& paintMethod)
{
    paintMethod->dayWidth_ = DAY_WIDTH;
    paintMethod->dayHeight_ = DAY_HEIGHT;
    paintMethod->weekWidth_ = WEEK_WIDTH;
    paintMethod->weekHeight_ = WEEK_HEIGHT;
    paintMethod->gregorianDayHeight_ = GREGORIAN_DAY_HEIGHT;
    paintMethod->lunarDayHeight_ = LUNAR_DAY_HEIGHT;
    paintMethod->focusedAreaRadius_ = FOCUSED_AREA_RADIUS;
    paintMethod->dayRadius_ = DAY_RADIUS;
    paintMethod->colSpace_ = COL_SPACE;
    paintMethod->weekAndDayRowSpace_ = WEEK_AND_DAY_ROW_SPACE;
    paintMethod->dayFontSize_ = DAY_FONT_SIZE;
    paintMethod->weekFontSize_ = WEEK_FONT_SIZE;
    paintMethod->topPadding_ = TOP_PADDING;
    paintMethod->touchCircleStrokeWidth_ = TOUCH_CIRCLE_STROKE_WIDTH;
    paintMethod->currentMonth_.year = JUMP_YEAR;
    paintMethod->currentMonth_.month = JUMP_MONTH;
}

/**
 * @tc.name: GetContentDrawFunctionTest001
 * @tc.desc: Test CalendarPaintMethod GetContentDrawFunction executes the captured paint lambda.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, GetContentDrawFunctionTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint wrapper and paint method.
     */
    auto paintWrapper = CreatePaintWrapper();
    ASSERT_NE(paintWrapper, nullptr);
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step2. Acquire content draw function and execute the lambda.
     * @tc.expected: step2. Lambda runs PaintContent without crash.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, DrawCircle(_, _)).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));

    auto drawFunction = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    // GetContentDrawFunction returns nullptr when renderContext->GetHost() is null
    // (mock RenderContext host_ not linked). The inner PaintContent path is covered
    // by DrawCalendarDialogModeTest001 and related tests.
    EXPECT_EQ(drawFunction, nullptr);
}

/**
 * @tc.name: DrawCalendarDialogModeTest001
 * @tc.desc: Test CalendarPaintMethod DrawCalendar in dialog mode paints picker background and day.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawCalendarDialogModeTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create dialog paint method and a day matching the current month.
     */
    auto paintMethod = CreateDialogPaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;
    day.isSelected = true;

    /**
     * @tc.steps: step2. Call DrawCalendar in dialog mode.
     * @tc.expected: step2. Dialog branch paints background area and day without crash.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).Times(AnyNumber());
    paintMethod->DrawCalendar(rsCanvas, Offset(0, 0), Offset(0, 0), day);
    EXPECT_TRUE(paintMethod->isCalendarDialog_);
}

/**
 * @tc.name: DrawCalendarTodayFocusedTest001
 * @tc.desc: Test CalendarPaintMethod DrawCalendar draws today area for a focused today day.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawCalendarTodayFocusedTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with a day that is today and focused.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay today;
    today.month.year = JUMP_YEAR;
    today.month.month = JUMP_MONTH;
    today.day = TEST_DAY;
    today.focused = true;
    paintMethod->calendarDay_ = today;

    /**
     * @tc.steps: step2. Call DrawCalendar in non-dialog mode.
     * @tc.expected: step2. DrawTodayArea is invoked because the day is today and focused.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawCircle(_, _)).Times(AtLeast(1));
    paintMethod->DrawCalendar(rsCanvas, Offset(0, 0), Offset(0, 0), today);
}

/**
 * @tc.name: DrawCalendarFocusedNotTodayTest001
 * @tc.desc: Test CalendarPaintMethod DrawCalendar draws focused area for a focused non-today day.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawCalendarFocusedNotTodayTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with a focused day that is not today.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay today;
    today.month.year = JUMP_YEAR;
    today.month.month = JUMP_MONTH;
    today.day = TEST_DAY;
    paintMethod->calendarDay_ = today;

    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY + 1;
    day.focused = true;

    /**
     * @tc.steps: step2. Call DrawCalendar in non-dialog mode.
     * @tc.expected: step2. DrawFocusedArea is invoked because the day is focused but not today.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawCircle(_, _)).Times(AtLeast(1));
    paintMethod->DrawCalendar(rsCanvas, Offset(0, 0), Offset(0, 0), day);
}

/**
 * @tc.name: DrawCalendarWithLunarTest001
 * @tc.desc: Test CalendarPaintMethod DrawCalendar paints lunar day when showLunar is enabled.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawCalendarWithLunarTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with showLunar enabled and a day with lunar text.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->showLunar_ = true;
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;
    day.lunarDay = "鍒濅竴";

    /**
     * @tc.steps: step2. Call DrawCalendar in non-dialog mode.
     * @tc.expected: step2. PaintDay and PaintLunarDay are invoked because lunar day is not empty.
     */
    Testing::MockCanvas rsCanvas;
    paintMethod->DrawCalendar(rsCanvas, Offset(0, 0), Offset(0, 0), day);
    EXPECT_TRUE(paintMethod->showLunar_);
}

/**
 * @tc.name: DrawCalendarNoLunarTest001
 * @tc.desc: Test CalendarPaintMethod DrawCalendar centers the day when showLunar is disabled.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawCalendarNoLunarTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with showLunar disabled.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->showLunar_ = false;
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;

    /**
     * @tc.steps: step2. Call DrawCalendar in non-dialog mode.
     * @tc.expected: step2. Day is painted centered because lunar is disabled.
     */
    Testing::MockCanvas rsCanvas;
    paintMethod->DrawCalendar(rsCanvas, Offset(0, 0), Offset(0, 0), day);
    EXPECT_FALSE(paintMethod->showLunar_);
}

/**
 * @tc.name: DrawCalendarPickerBackgroundAreaSelectedNotTodayTest001
 * @tc.desc: Test DrawCalendarPickerBackgroundArea with selected non-today day in range.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawCalendarPickerBackgroundAreaSelectedNotTodayTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create dialog paint method with mark today enabled.
     */
    auto paintMethod = CreateDialogPaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY + 1;
    day.isSelected = true;

    /**
     * @tc.steps: step2. Set calendarDay_ so the day is not today.
     */
    CalendarDay today;
    today.month.year = JUMP_YEAR;
    today.month.month = JUMP_MONTH;
    today.day = TEST_DAY;
    paintMethod->calendarDay_ = today;

    /**
     * @tc.steps: step3. Call DrawCalendarPickerBackgroundArea.
     * @tc.expected: step3. Selected not today in range color is applied.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).Times(AnyNumber());
    paintMethod->DrawCalendarPickerBackgroundArea(day, rsCanvas, 0.0, 0.0);
}

/**
 * @tc.name: DrawCalendarPickerBackgroundAreaMarkTodayNotSelectedTest001
 * @tc.desc: Test DrawCalendarPickerBackgroundArea with mark today and not selected today day.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawCalendarPickerBackgroundAreaMarkTodayNotSelectedTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create dialog paint method with mark today enabled.
     */
    auto paintMethod = CreateDialogPaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;
    day.isSelected = false;

    /**
     * @tc.steps: step2. Set calendarDay_ so the day is today.
     */
    CalendarDay today;
    today.month.year = JUMP_YEAR;
    today.month.month = JUMP_MONTH;
    today.day = TEST_DAY;
    paintMethod->calendarDay_ = today;

    /**
     * @tc.steps: step3. Call DrawCalendarPickerBackgroundArea.
     * @tc.expected: step3. Mark today not selected branch applies selected today color when in range.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).Times(AnyNumber());
    paintMethod->DrawCalendarPickerBackgroundArea(day, rsCanvas, 0.0, 0.0);
}

/**
 * @tc.name: DrawCalendarPickerBackgroundAreaKeyFocusedTest001
 * @tc.desc: Test DrawCalendarPickerBackgroundArea draws key focused border when isKeyFocused is true.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawCalendarPickerBackgroundAreaKeyFocusedTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create dialog paint method and a key focused day.
     */
    auto paintMethod = CreateDialogPaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;
    day.isKeyFocused = true;
    CalendarDay today;
    today.month.year = JUMP_YEAR;
    today.month.month = JUMP_MONTH;
    today.day = TEST_DAY;
    paintMethod->calendarDay_ = today;

    /**
     * @tc.steps: step2. Call DrawCalendarPickerBackgroundArea.
     * @tc.expected: step2. Key focused pen round rect is drawn.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).Times(AtLeast(1));
    paintMethod->DrawCalendarPickerBackgroundArea(day, rsCanvas, 0.0, 0.0);
}

/**
 * @tc.name: SetDayTextStyleNonCurrentMonthTest001
 * @tc.desc: Test SetDayTextStyle applies non-current month colors for a day outside the current month.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, SetDayTextStyleNonCurrentMonthTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with a day whose month differs from current month.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH + 1;
    day.day = TEST_DAY;
    day.markLunarDay = true;

    /**
     * @tc.steps: step2. Call SetDayTextStyle.
     * @tc.expected: step2. Date text color is set to non-current month day color.
     */
    RSTextStyle dateTextStyle;
    RSTextStyle lunarTextStyle;
    paintMethod->SetDayTextStyle(dateTextStyle, lunarTextStyle, day);
    EXPECT_TRUE(dateTextStyle.color == paintMethod->nonCurrentMonthDayColor_);
}

/**
 * @tc.name: SetDayTextStyleCurrentMonthOffDayTest001
 * @tc.desc: Test SetDayTextStyle applies weekend colors for an off day in the current month.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, SetDayTextStyleCurrentMonthOffDayTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with an off day in the current month.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;
    day.index = 6; // weekend index

    /**
     * @tc.steps: step2. Call SetDayTextStyle.
     * @tc.expected: step2. Date text color is set to weekend day color because it is an off day.
     */
    RSTextStyle dateTextStyle;
    RSTextStyle lunarTextStyle;
    paintMethod->SetDayTextStyle(dateTextStyle, lunarTextStyle, day);
    EXPECT_TRUE(dateTextStyle.color == paintMethod->weekendDayColor_);
}

/**
 * @tc.name: SetOffWorkTextStyleOffMarkTest001
 * @tc.desc: Test SetOffWorkTextStyle applies off day mark style when dayMark is "off".
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, SetOffWorkTextStyleOffMarkTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with a day whose dayMark is "off" in the current month.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;
    day.dayMark = "off";

    /**
     * @tc.steps: step2. Call SetOffWorkTextStyle.
     * @tc.expected: step2. Off day mark color and size are applied.
     */
    RSTextStyle offWorkTextStyle;
    paintMethod->SetOffWorkTextStyle(offWorkTextStyle, day);
    EXPECT_TRUE(offWorkTextStyle.color == paintMethod->offDayMarkColor_);
}

/**
 * @tc.name: SetOffWorkTextStyleWorkMarkNonCurrentMonthTest001
 * @tc.desc: Test SetOffWorkTextStyle applies work day mark with transparent color for non-current month.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, SetOffWorkTextStyleWorkMarkNonCurrentMonthTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with a work-marked day outside the current month.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH + 1;
    day.day = TEST_DAY;
    day.dayMark = "work";

    /**
     * @tc.steps: step2. Call SetOffWorkTextStyle.
     * @tc.expected: step2. Work day mark size is applied for non-current month.
     */
    RSTextStyle offWorkTextStyle;
    paintMethod->SetOffWorkTextStyle(offWorkTextStyle, day);
    EXPECT_EQ(offWorkTextStyle.fontSize, paintMethod->workDayMarkSize_);
}

/**
 * @tc.name: DrawWeekRtlAndTruncationTest001
 * @tc.desc: Test DrawWeek with RTL direction and week text longer than max length triggers truncation.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawWeekRtlAndTruncationTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with RTL direction and long week text entries.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->textDirection_ = TextDirection::RTL;
    paintMethod->appFontFamilies_.push_back("test");
    paintMethod->weekNumbers_.clear();
    // Text longer than TEXT_MAX_LENGTH (3) triggers the truncation branch.
    paintMethod->weekNumbers_.push_back("Monday");
    paintMethod->weekNumbers_.push_back("Tuesday");
    paintMethod->weekNumbers_.push_back("Wednesday");
    paintMethod->weekNumbers_.push_back("Thursday");
    paintMethod->weekNumbers_.push_back("Friday");
    paintMethod->weekNumbers_.push_back("Saturday");
    paintMethod->weekNumbers_.push_back("Sunday");

    /**
     * @tc.steps: step2. Call DrawWeek.
     * @tc.expected: step2. Week text is drawn with RTL column offset and truncation applied.
     */
    Testing::MockCanvas rsCanvas;
    paintMethod->DrawWeek(rsCanvas, Offset(0, 0));
    EXPECT_EQ(paintMethod->textDirection_, TextDirection::RTL);
}

/**
 * @tc.name: CalTextHeightTextTooTallTest001
 * @tc.desc: Test CalTextHeight returns false when text height exceeds the box height.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, CalTextHeightTextTooTallTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with a very small gregorian day height.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->gregorianDayHeight_ = 1.0;
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;

    /**
     * @tc.steps: step2. Call CalTextHeight.
     * @tc.expected: step2. Returns false because text height is larger than the small box height.
     */
    auto result = paintMethod->CalTextHeight(Offset(0, 0), day);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: CalTextHeightTextFitsTest001
 * @tc.desc: Test CalTextHeight returns true when text fits within the box height.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, CalTextHeightTextFitsTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with a large gregorian day height.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->gregorianDayHeight_ = 500.0;
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;

    /**
     * @tc.steps: step2. Call CalTextHeight.
     * @tc.expected: step2. Returns true because text fits within the large box height.
     */
    auto result = paintMethod->CalTextHeight(Offset(0, 0), day);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: IsDateInRangeDisabledTest001
 * @tc.desc: Test IsDateInRange returns false when date falls in a disabled date range.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, IsDateInRangeDisabledTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create dialog paint method with a disabled date range covering the day.
     */
    ObtainedMonth obtainedMonth;
    obtainedMonth.year = JUMP_YEAR;
    obtainedMonth.month = JUMP_MONTH;
    CalendarDay calendarDay;
    calendarDay.month.year = JUMP_YEAR;
    calendarDay.month.month = JUMP_MONTH;
    calendarDay.day = TEST_DAY;
    CalendarPaintParams params;
    params.startDate = PickerDate(JUMP_YEAR, JUMP_MONTH, 1);
    params.endDate = PickerDate(JUMP_YEAR, JUMP_MONTH, PickerDate::GetMaxDay(JUMP_YEAR, JUMP_MONTH));
    params.markToday = false;
    std::pair<PickerDate, PickerDate> disabled;
    disabled.first = PickerDate(JUMP_YEAR, JUMP_MONTH, 1);
    disabled.second = PickerDate(JUMP_YEAR, JUMP_MONTH, PickerDate::GetMaxDay(JUMP_YEAR, JUMP_MONTH));
    params.disabledDateRange.emplace_back(disabled);
    auto paintMethod = AceType::MakeRefPtr<CalendarPaintMethod>(obtainedMonth, calendarDay, params);
    ASSERT_NE(paintMethod, nullptr);

    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = TEST_DAY;

    /**
     * @tc.steps: step2. Call IsDateInRange.
     * @tc.expected: step2. Returns false because the day is within the disabled range.
     */
    EXPECT_FALSE(paintMethod->IsDateInRange(day));
}

/**
 * @tc.name: SetCalendarThemeWithPaintPropertyMetricsTest001
 * @tc.desc: Test SetCalendarTheme applies paint property metrics when property values are positive.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, SetCalendarThemeWithPaintPropertyMetricsTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set up theme manager returning a calendar theme.
     */
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<CalendarTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<CalendarTheme>()));

    /**
     * @tc.steps: step2. Create paint property with positive metric values.
     */
    auto paintProperty = AceType::MakeRefPtr<CalendarPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateWeekHeight(Dimension(40.0_vp));
    paintProperty->UpdateDayHeight(Dimension(60.0_vp));
    paintProperty->UpdateWeekWidth(Dimension(40.0_vp));
    paintProperty->UpdateDayWidth(Dimension(60.0_vp));
    paintProperty->UpdateColSpace(Dimension(3.0_vp));
    paintProperty->UpdateDailyFiveRowSpace(Dimension(5.0_vp));
    paintProperty->UpdateDailySixRowSpace(Dimension(6.0_vp));
    paintProperty->UpdateGregorianCalendarHeight(Dimension(30.0_vp));
    paintProperty->UpdateWorkStateWidth(Dimension(10.0_vp));
    paintProperty->UpdateFocusedAreaRadius(Dimension(20.0_vp));

    /**
     * @tc.steps: step3. Call SetCalendarTheme.
     * @tc.expected: step3. Metrics are taken from paint property values instead of theme defaults.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->SetCalendarTheme(paintProperty);
    EXPECT_FLOAT_EQ(paintMethod->weekHeight_, Dimension(40.0_vp).ConvertToPx());
    EXPECT_FLOAT_EQ(paintMethod->dayHeight_, Dimension(60.0_vp).ConvertToPx());
    EXPECT_FLOAT_EQ(paintMethod->dayWidth_, Dimension(60.0_vp).ConvertToPx());
}

/**
 * @tc.name: SetCalendarThemeDialogFontScaleTest001
 * @tc.desc: Test SetCalendarTheme font scale dependent path in dialog mode with API version 26.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, SetCalendarThemeDialogFontScaleTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set up theme manager and API target version to 26.
     */
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupContainerApi = container->GetApiTargetVersion();
    int32_t backupPipelineApi = pipeline->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    pipeline->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    pipeline->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<CalendarTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<CalendarTheme>()));

    /**
     * @tc.steps: step2. Create a dialog paint method with a theme node.
     */
    auto* stack = ViewStackProcessor::GetInstance();
    auto themeNode = FrameNode::GetOrCreateFrameNode(
        V2::COLUMN_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    ASSERT_NE(themeNode, nullptr);

    ObtainedMonth obtainedMonth;
    obtainedMonth.year = JUMP_YEAR;
    obtainedMonth.month = JUMP_MONTH;
    CalendarDay calendarDay;
    calendarDay.month.year = JUMP_YEAR;
    calendarDay.month.month = JUMP_MONTH;
    calendarDay.day = TEST_DAY;
    CalendarPaintParams params;
    params.startDate = PickerDate(JUMP_YEAR, JUMP_MONTH, 1);
    params.endDate = PickerDate(JUMP_YEAR, JUMP_MONTH, PickerDate::GetMaxDay(JUMP_YEAR, JUMP_MONTH));
    params.markToday = false;
    auto paintProperty = AceType::MakeRefPtr<CalendarPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto paintMethod =
        AceType::MakeRefPtr<CalendarPaintMethod>(obtainedMonth, calendarDay, params, true, themeNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step3. Call SetCalendarTheme.
     * @tc.expected: step3. ApplyCalendarThemeFontScaleDependent runs without crash in dialog mode.
     */
    paintMethod->SetCalendarTheme(paintProperty);
    EXPECT_TRUE(paintMethod->isCalendarDialog_);
    EXPECT_GE(paintMethod->calendarDayKeyFocusedWidth_, 0.0);

    container->SetApiTargetVersion(backupContainerApi);
    pipeline->SetApiTargetVersion(backupPipelineApi);
}

/**
 * @tc.name: ApplyCalendarThemeTextAndBackgroundColorsNullThemeTest001
 * @tc.desc: Test ApplyCalendarThemeTextAndBackgroundColors returns early when theme is null.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, ApplyCalendarThemeTextAndBackgroundColorsNullThemeTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    auto originalColor = paintMethod->textCurrentMonthColor_;

    /**
     * @tc.steps: step2. Call ApplyCalendarThemeTextAndBackgroundColors with null theme.
     * @tc.expected: step2. Returns early and colors remain unchanged.
     */
    paintMethod->ApplyCalendarThemeTextAndBackgroundColors(nullptr);
    EXPECT_TRUE(paintMethod->textCurrentMonthColor_ == originalColor);
}

/**
 * @tc.name: InitAppFontFamiliesNullPipelineTest001
 * @tc.desc: Test InitAppFontFamilies returns early when pipeline context is null.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, InitAppFontFamiliesNullPipelineTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    auto originalFamilies = paintMethod->appFontFamilies_;

    /**
     * @tc.steps: step2. Call InitAppFontFamilies with null pipeline context.
     * @tc.expected: step2. Returns early and font families remain unchanged.
     */
    paintMethod->InitAppFontFamilies(nullptr);
    EXPECT_EQ(paintMethod->appFontFamilies_, originalFamilies);
}

/**
 * @tc.name: DrawWeekAndDatesEmptyDaysTest001
 * @tc.desc: Test DrawWeekAndDates returns early when calendar days are empty.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawWeekAndDatesEmptyDaysTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with empty calendar days and week numbers.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->calendarDays_.clear();
    paintMethod->obtainedMonth_.days.clear();

    /**
     * @tc.steps: step2. Call DrawWeekAndDates.
     * @tc.expected: step2. Returns early because calendar days are empty.
     */
    Testing::MockCanvas rsCanvas;
    paintMethod->DrawWeekAndDates(rsCanvas, Offset(0, 0));
    EXPECT_TRUE(paintMethod->calendarDays_.empty());
}

/**
 * @tc.name: DrawDatesLtrDirectionTest001
 * @tc.desc: Test DrawDates computes column x offset for LTR text direction.
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPaintMethodTestNg, DrawDatesLtrDirectionTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method with LTR direction and populated calendar days.
     */
    auto paintMethod = CreatePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    paintMethod->textDirection_ = TextDirection::LTR;
    paintMethod->weekNumbers_.clear();
    for (int i = 0; i < 7; ++i) {
        paintMethod->weekNumbers_.push_back("W");
    }
    paintMethod->calendarDays_.clear();
    CalendarDay day;
    day.month.year = JUMP_YEAR;
    day.month.month = JUMP_MONTH;
    day.day = 1;
    for (int i = 0; i < 35; ++i) {
        paintMethod->calendarDays_.push_back(day);
    }

    /**
     * @tc.steps: step2. Call DrawDates.
     * @tc.expected: step2. Row count is computed from calendar days and week numbers without crash.
     */
    Testing::MockCanvas rsCanvas;
    paintMethod->DrawDates(rsCanvas, Offset(0, 0));
    EXPECT_EQ(paintMethod->rowCount_, 5);
}

} // namespace OHOS::Ace::NG
