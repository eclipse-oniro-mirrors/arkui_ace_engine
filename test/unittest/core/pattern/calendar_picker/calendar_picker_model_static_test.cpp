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

#include <optional>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/calendar/calendar_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components/dialog/dialog_theme.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_layout_property.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_model_ng.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_model_static.h"
#include "core/components_ng/pattern/calendar_picker/calendar_picker_pattern.h"
#include "core/components_ng/pattern/date_picker/picker_theme.h"
#include "core/components_ng/pattern/text/text_pattern.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const InspectorFilter filter;
}

class CalendarPickerModelStaticTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    static RefPtr<FrameNode> CreateCalendarPickerNode();
};

void CalendarPickerModelStaticTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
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

void CalendarPickerModelStaticTest::TearDownTestSuite()
{
    MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
    MockPipelineContext::TearDown();
}

RefPtr<FrameNode> CalendarPickerModelStaticTest::CreateCalendarPickerNode()
{
    CalendarSettingData settingData;
    CalendarPickerModelNG calendarPickerModel;
    calendarPickerModel.Create(settingData);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    CHECK_NULL_RETURN(frameNode, nullptr);
    return AceType::Claim(frameNode);
}

/**
 * @tc.name: SetCalendarDataStaticTest001
 * @tc.desc: Test SetCalendarData with null, has_value and nullopt
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetCalendarDataStaticTest001, TestSize.Level1)
{
    CalendarSettingData data;
    CalendarPickerModelStatic::SetCalendarData(nullptr, data);
    EXPECT_TRUE(true);

    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);

    CalendarPickerModelStatic::SetCalendarData(AceType::RawPtr(frameNode), data);
    auto pattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_NE(pattern->GetCalendarData().selectedDate.GetYear(), 0);

    CalendarPickerModelStatic::SetCalendarData(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: InitCalendarPickerStaticTest001
 * @tc.desc: Test InitCalendarPicker with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, InitCalendarPickerStaticTest001, TestSize.Level1)
{
    CalendarSettingData data;
    CalendarPickerModelStatic::InitCalendarPicker(nullptr, data);
    EXPECT_TRUE(true);

    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);
    CalendarPickerModelStatic::InitCalendarPicker(AceType::RawPtr(frameNode), data);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: SetTextStyleStaticTest001
 * @tc.desc: Test SetTextStyle with valid fontSize
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetTextStyleStaticTest001, TestSize.Level1)
{
    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::VP);
    style.textColor = Color::RED;
    style.fontWeight = FontWeight::BOLD;

    CalendarPickerModelStatic::SetTextStyle(AceType::RawPtr(frameNode), style);

    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasFontSize());
    EXPECT_EQ(layoutProperty->GetFontSizeValue(Dimension()), Dimension(20.0, DimensionUnit::VP));
    EXPECT_TRUE(layoutProperty->HasColor());
    EXPECT_EQ(layoutProperty->GetColorValue(Color::BLACK), Color::RED);
    EXPECT_TRUE(layoutProperty->HasWeight());
    EXPECT_EQ(layoutProperty->GetWeightValue(FontWeight::NORMAL), FontWeight::BOLD);
}

/**
 * @tc.name: SetTextStyleStaticTest002
 * @tc.desc: Test SetTextStyle with fontSize not set (theme default)
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetTextStyleStaticTest002, TestSize.Level1)
{
    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);

    PickerTextStyle style;

    CalendarPickerModelStatic::SetTextStyle(AceType::RawPtr(frameNode), style);

    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasFontSize());
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<CalendarTheme>();
    ASSERT_NE(theme, nullptr);
    EXPECT_EQ(layoutProperty->GetFontSizeValue(Dimension()), theme->GetEntryFontSize());
}

/**
 * @tc.name: SetTextStyleStaticTest003
 * @tc.desc: Test SetTextStyle with invalid fontSize
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetTextStyleStaticTest003, TestSize.Level1)
{
    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(-1.0, DimensionUnit::VP);

    CalendarPickerModelStatic::SetTextStyle(AceType::RawPtr(frameNode), style);

    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasFontSize());
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<CalendarTheme>();
    ASSERT_NE(theme, nullptr);
    EXPECT_EQ(layoutProperty->GetFontSizeValue(Dimension()), theme->GetEntryFontSize());
}

/**
 * @tc.name: SetTextStyleStaticTest004
 * @tc.desc: Test SetTextStyle with nullopt
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetTextStyleStaticTest004, TestSize.Level1)
{
    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);

    CalendarPickerModelStatic::SetTextStyle(AceType::RawPtr(frameNode), std::nullopt);

    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasFontSize());
    EXPECT_TRUE(layoutProperty->HasColor());
    EXPECT_TRUE(layoutProperty->HasWeight());
    EXPECT_EQ(layoutProperty->GetWeightValue(FontWeight::NORMAL), FontWeight::NORMAL);
}

/**
 * @tc.name: SetEdgeAlignStaticTest001
 * @tc.desc: Test SetEdgeAlign with both offset and alignType set
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetEdgeAlignStaticTest001, TestSize.Level1)
{
    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);

    DimensionOffset offset(Dimension(10.0), Dimension(20.0));
    CalendarPickerModelStatic::SetEdgeAlign(
        AceType::RawPtr(frameNode), CalendarEdgeAlign::EDGE_ALIGN_START, offset);

    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasDialogOffset());
    EXPECT_TRUE(layoutProperty->HasDialogAlignType());
    EXPECT_EQ(layoutProperty->GetDialogAlignTypeValue(), CalendarEdgeAlign::EDGE_ALIGN_START);
}

/**
 * @tc.name: SetEdgeAlignStaticTest002
 * @tc.desc: Test SetEdgeAlign with both nullopt
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetEdgeAlignStaticTest002, TestSize.Level1)
{
    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);

    CalendarPickerModelStatic::SetEdgeAlign(
        AceType::RawPtr(frameNode), std::nullopt, std::nullopt);

    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_FALSE(layoutProperty->HasDialogOffset());
    EXPECT_FALSE(layoutProperty->HasDialogAlignType());
    auto pattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->align_, CalendarEdgeAlign::EDGE_ALIGN_END);
}

/**
 * @tc.name: SetEdgeAlignStaticTest003
 * @tc.desc: Test SetEdgeAlign with offset set and alignType nullopt
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetEdgeAlignStaticTest003, TestSize.Level1)
{
    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);

    DimensionOffset offset(Dimension(5.0), Dimension(0.0));
    CalendarPickerModelStatic::SetEdgeAlign(
        AceType::RawPtr(frameNode), std::nullopt, offset);

    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasDialogOffset());
    EXPECT_FALSE(layoutProperty->HasDialogAlignType());
}

/**
 * @tc.name: SetEdgeAlignStaticTest004
 * @tc.desc: Test SetEdgeAlign with offset nullopt and alignType set
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetEdgeAlignStaticTest004, TestSize.Level1)
{
    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);

    CalendarPickerModelStatic::SetEdgeAlign(
        AceType::RawPtr(frameNode), CalendarEdgeAlign::EDGE_ALIGN_CENTER, std::nullopt);

    auto layoutProperty = frameNode->GetLayoutProperty<CalendarPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_FALSE(layoutProperty->HasDialogOffset());
    EXPECT_TRUE(layoutProperty->HasDialogAlignType());
    EXPECT_EQ(layoutProperty->GetDialogAlignTypeValue(), CalendarEdgeAlign::EDGE_ALIGN_CENTER);
}

/**
 * @tc.name: SetMarkTodayStaticTest001
 * @tc.desc: Test SetMarkToday with null, has_value and nullopt
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetMarkTodayStaticTest001, TestSize.Level1)
{
    CalendarPickerModelStatic::SetMarkToday(nullptr, true);
    EXPECT_TRUE(true);

    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    CalendarPickerModelStatic::SetMarkToday(AceType::RawPtr(frameNode), true);
    EXPECT_TRUE(pattern->isMarkToday_);

    CalendarPickerModelStatic::SetMarkToday(AceType::RawPtr(frameNode), false);
    EXPECT_FALSE(pattern->isMarkToday_);

    CalendarPickerModelStatic::SetMarkToday(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(pattern->isMarkToday_);
}

/**
 * @tc.name: SetFirstDayOfWeekStaticTest001
 * @tc.desc: Test SetFirstDayOfWeek with null, has_value and nullopt
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, SetFirstDayOfWeekStaticTest001, TestSize.Level1)
{
    CalendarPickerModelStatic::SetFirstDayOfWeek(nullptr, 1);
    EXPECT_TRUE(true);

    auto frameNode = CreateCalendarPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CalendarPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    CalendarPickerModelStatic::SetFirstDayOfWeek(AceType::RawPtr(frameNode), 3);
    EXPECT_EQ(pattern->GetFirstDayOfWeek(), 3);

    CalendarPickerModelStatic::SetFirstDayOfWeek(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_EQ(pattern->GetFirstDayOfWeek(), 0);
}

/**
 * @tc.name: NullPatternStaticTest001
 * @tc.desc: Test static methods with non-CalendarPicker FrameNode (null pattern)
 * @tc.type: FUNC
 */
HWTEST_F(CalendarPickerModelStaticTest, NullPatternStaticTest001, TestSize.Level1)
{
    auto textNode = FrameNode::CreateFrameNode(
        "Text", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);

    CalendarSettingData data;
    CalendarPickerModelStatic::SetCalendarData(AceType::RawPtr(textNode), data);
    CalendarPickerModelStatic::InitCalendarPicker(AceType::RawPtr(textNode), data);

    PickerTextStyle style;
    std::optional<PickerTextStyle> styleOpt = style;
    CalendarPickerModelStatic::SetTextStyle(AceType::RawPtr(textNode), styleOpt);

    CalendarPickerModelStatic::SetEdgeAlign(
        AceType::RawPtr(textNode), CalendarEdgeAlign::EDGE_ALIGN_START, DimensionOffset());

    CalendarPickerModelStatic::SetMarkToday(AceType::RawPtr(textNode), true);
    CalendarPickerModelStatic::SetFirstDayOfWeek(AceType::RawPtr(textNode), 1);

    EXPECT_TRUE(true);
}
} // namespace OHOS::Ace::NG
