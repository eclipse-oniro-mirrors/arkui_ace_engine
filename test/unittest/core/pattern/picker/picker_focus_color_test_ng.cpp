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

#include "gtest/gtest.h"
#define private public
#define protected public
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_default.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "core/components/button/button_theme.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components/dialog/dialog_theme.h"
#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/pattern/date_picker/datepicker_model_ng.h"
#include "core/components_ng/pattern/date_picker/datepicker_pattern.h"
#include "core/components_ng/pattern/date_picker/picker_theme.h"
#include "core/components_ng/pattern/text_picker/textpicker_model_ng.h"
#include "core/components_ng/pattern/text_picker/textpicker_pattern.h"
#include "core/components_ng/pattern/text_picker/textpicker_types.h"
#include "core/components_ng/pattern/time_picker/timepicker_model_ng.h"
#include "core/components_ng/pattern/time_picker/timepicker_row_pattern.h"
#include "core/components_ng/token_theme/token_theme_storage.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
// TextPickerModel static member definitions (not defined elsewhere in test target)
std::unique_ptr<TextPickerModel> TextPickerModel::textPickerInstance_ = nullptr;
std::once_flag TextPickerModel::onceFlag_;
TextPickerModel* TextPickerModel::GetInstance()
{
    if (!textPickerInstance_) {
        textPickerInstance_.reset(new NG::TextPickerModelNG());
    }
    return textPickerInstance_.get();
}
} // namespace OHOS::Ace

namespace OHOS::Ace::NG {
namespace {
RefPtr<Theme> GetPickerTheme(ThemeType type)
{
    if (type == PickerTheme::TypeId()) {
        return MockThemeDefault::GetPickerTheme();
    }
    if (type == DialogTheme::TypeId()) {
        return AceType::MakeRefPtr<DialogTheme>();
    }
    return AceType::MakeRefPtr<Theme>();
}

// PickerTheme with empty focus color so that ResolvePickerFocusColor returns Color().
void SetThemeManagerWithEmptyFocusColor()
{
    auto emptyFocusTheme = MockThemeDefault::GetPickerTheme();
    emptyFocusTheme->SetFocusColor(Color());
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([emptyFocusTheme](ThemeType type) -> RefPtr<Theme> {
        return (type == PickerTheme::TypeId()) ? RefPtr<Theme>(emptyFocusTheme) : GetPickerTheme(type);
    });
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(
        [emptyFocusTheme](ThemeType type, int32_t) -> RefPtr<Theme> {
            return (type == PickerTheme::TypeId()) ? RefPtr<Theme>(emptyFocusTheme) : GetPickerTheme(type);
    });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}
} // namespace

class PickerFocusColorTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
    }
    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
    void SetUp() override
    {
        auto pickerTheme = MockThemeDefault::GetPickerTheme();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_))
            .WillRepeatedly([pickerTheme](ThemeType type) -> RefPtr<Theme> {
                return (type == PickerTheme::TypeId()) ? RefPtr<Theme>(pickerTheme) : GetPickerTheme(type);
            });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([pickerTheme](ThemeType type, int32_t) -> RefPtr<Theme> {
                return (type == PickerTheme::TypeId()) ? RefPtr<Theme>(pickerTheme) : GetPickerTheme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    void TearDown() override
    {
        MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
        ViewStackProcessor::GetInstance()->ClearStack();
    }
};

// ==================== DatePicker ====================

/**
 * @tc.name: DatePickerFocusColorOnThemeScopeUpdate001
 * @tc.desc: API < 26 — OnThemeScopeUpdate returns false, no focus refresh.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerFocusColorOnThemeScopeUpdate001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    EXPECT_FALSE(pattern->OnThemeScopeUpdate(host->GetThemeScopeId()));
}

/**
 * @tc.name: DatePickerFocusColorOnThemeScopeUpdate002
 * @tc.desc: API >= 26, themeScopeId == 0 — fallback path, focusColor from default theme.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerFocusColorOnThemeScopeUpdate002, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    pipelineContext->SetIsSystemColorChange(true);
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    EXPECT_EQ(host->GetThemeScopeId(), 0);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::BLACK);
    focusHub->SetCurrentFocus(true);
    auto result = pattern->OnThemeScopeUpdate(host->GetThemeScopeId());
    EXPECT_TRUE(result);
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

/**
 * @tc.name: DatePickerFocusColorOnThemeScopeUpdate003
 * @tc.desc: API >= 26, themeScopeId != 0 but TokenTheme not cached — fallback path.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerFocusColorOnThemeScopeUpdate003, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    pipelineContext->SetIsSystemColorChange(true);
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->SetThemeScopeId(99);
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    // focusHub not created yet - short-circuit on null focusHub.
    auto result = pattern->OnThemeScopeUpdate(99);
    EXPECT_TRUE(result);
    frameNode->MarkModifyDone();
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    // Paint color already equals resolved focus color - skip focus refresh.
    result = pattern->OnThemeScopeUpdate(99);
    EXPECT_TRUE(result);
    // Theme focus color is empty - ResolvePickerFocusColor returns Color(), skip focus refresh.
    SetThemeManagerWithEmptyFocusColor();
    result = pattern->OnThemeScopeUpdate(99);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: DatePickerFocusColorOnSkinConfigurationUpdate001
 * @tc.desc: OnSkinConfigurationUpdate — focusColor from default theme, focusHub exists.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerFocusColorOnSkinConfigurationUpdate001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    // focusHub not created yet - CHECK_NULL_VOID early return.
    pattern->OnSkinConfigurationUpdate();
    frameNode->MarkModifyDone();
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
    // Paint color already equals resolved focus color - early return.
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
    // Theme focus color is empty - focusColor is Color(), early return.
    SetThemeManagerWithEmptyFocusColor();
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

// ==================== TimePicker ====================

/**
 * @tc.name: TimePickerFocusColorOnThemeScopeUpdate001
 * @tc.desc: API < 26 — OnThemeScopeUpdate returns false.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerFocusColorOnThemeScopeUpdate001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    EXPECT_FALSE(pattern->OnThemeScopeUpdate(host->GetThemeScopeId()));
}

/**
 * @tc.name: TimePickerFocusColorOnThemeScopeUpdate002
 * @tc.desc: API >= 26, themeScopeId == 0 — fallback path.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerFocusColorOnThemeScopeUpdate002, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    pipelineContext->SetIsSystemColorChange(true);
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::BLACK);
    focusHub->SetCurrentFocus(true);
    auto result = pattern->OnThemeScopeUpdate(host->GetThemeScopeId());
    EXPECT_TRUE(result);
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

/**
 * @tc.name: TimePickerFocusColorOnThemeScopeUpdate003
 * @tc.desc: API >= 26, themeScopeId != 0, no cached TokenTheme — fallback.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerFocusColorOnThemeScopeUpdate003, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    pipelineContext->SetIsSystemColorChange(true);
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->SetThemeScopeId(42);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    // focusHub not created yet - short-circuit on null focusHub.
    auto result = pattern->OnThemeScopeUpdate(42);
    EXPECT_TRUE(result);
    frameNode->MarkModifyDone();
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    // Paint color already equals resolved focus color - skip focus refresh.
    result = pattern->OnThemeScopeUpdate(42);
    EXPECT_TRUE(result);
    // Theme focus color is empty - ResolvePickerFocusColor returns Color(), skip focus refresh.
    SetThemeManagerWithEmptyFocusColor();
    result = pattern->OnThemeScopeUpdate(42);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: TimePickerFocusColorOnSkinConfigurationUpdate001
 * @tc.desc: OnSkinConfigurationUpdate — focusColor refreshed.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerFocusColorOnSkinConfigurationUpdate001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    // focusHub not created yet - CHECK_NULL_VOID early return.
    pattern->OnSkinConfigurationUpdate();
    frameNode->MarkModifyDone();
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
    // Paint color already equals resolved focus color - early return.
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
    // Theme focus color is empty - focusColor is Color(), early return.
    SetThemeManagerWithEmptyFocusColor();
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

// ==================== TextPicker ====================

/**
 * @tc.name: TextPickerFocusColorOnThemeScopeUpdate001
 * @tc.desc: API < 26 — OnThemeScopeUpdate returns false.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerFocusColorOnThemeScopeUpdate001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    EXPECT_FALSE(pattern->OnThemeScopeUpdate(host->GetThemeScopeId()));
}

/**
 * @tc.name: TextPickerFocusColorOnThemeScopeUpdate002
 * @tc.desc: API >= 26, themeScopeId == 0 — fallback path.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerFocusColorOnThemeScopeUpdate002, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    pipelineContext->SetIsSystemColorChange(true);
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::BLACK);
    focusHub->SetCurrentFocus(true);
    auto result = pattern->OnThemeScopeUpdate(host->GetThemeScopeId());
    EXPECT_TRUE(result);
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

/**
 * @tc.name: TextPickerFocusColorOnThemeScopeUpdate003
 * @tc.desc: API >= 26, themeScopeId != 0, no cached TokenTheme — fallback.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerFocusColorOnThemeScopeUpdate003, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    pipelineContext->SetIsSystemColorChange(true);
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->SetThemeScopeId(55);
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    // focusHub not created yet - short-circuit on null focusHub.
    auto result = pattern->OnThemeScopeUpdate(55);
    EXPECT_TRUE(result);
    frameNode->MarkModifyDone();
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    // Paint color already equals resolved focus color - skip focus refresh.
    result = pattern->OnThemeScopeUpdate(55);
    EXPECT_TRUE(result);
    // Theme focus color is empty - ResolvePickerFocusColor returns Color(), skip focus refresh.
    SetThemeManagerWithEmptyFocusColor();
    result = pattern->OnThemeScopeUpdate(55);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: TextPickerFocusColorOnSkinConfigurationUpdate001
 * @tc.desc: OnSkinConfigurationUpdate — focusColor refreshed.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerFocusColorOnSkinConfigurationUpdate001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    // focusHub not created yet - CHECK_NULL_VOID early return.
    pattern->OnSkinConfigurationUpdate();
    frameNode->MarkModifyDone();
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
    // Paint color already equals resolved focus color - early return.
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
    // Theme focus color is empty - focusColor is Color(), early return.
    SetThemeManagerWithEmptyFocusColor();
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

// ==================== PickerTheme SetFocusColor ====================

/**
 * @tc.name: PickerThemeSetFocusColor001
 * @tc.desc: SetFocusColor sets focusColor_ correctly.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, PickerThemeSetFocusColor001, TestSize.Level1)
{
    auto theme = AceType::MakeRefPtr<PickerTheme>();
    ASSERT_NE(theme, nullptr);
    const Color testColor = Color::RED;
    theme->SetFocusColor(testColor);
    EXPECT_EQ(theme->GetFocusColor(), testColor);
}

/**
 * @tc.name: PickerThemeSetFocusColor002
 * @tc.desc: SetFocusColor called multiple times — last value wins.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, PickerThemeSetFocusColor002, TestSize.Level1)
{
    auto theme = AceType::MakeRefPtr<PickerTheme>();
    ASSERT_NE(theme, nullptr);
    theme->SetFocusColor(Color::RED);
    EXPECT_EQ(theme->GetFocusColor(), Color::RED);
    theme->SetFocusColor(Color::BLUE);
    EXPECT_EQ(theme->GetFocusColor(), Color::BLUE);
    theme->SetFocusColor(Color::GREEN);
    EXPECT_EQ(theme->GetFocusColor(), Color::GREEN);
}

// ==================== SkinUpdate TextColor ====================

/**
 * @tc.name: DatePickerSkinUpdateTextColor001
 * @tc.desc: OnSkinConfigurationUpdate refreshes text colors from theme when not set by user.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerSkinUpdateTextColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pickerProperty = frameNode->GetLayoutProperty<DataPickerRowLayoutProperty>();
    ASSERT_NE(pickerProperty, nullptr);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    theme->normalOptionStyle_.SetTextColor(Color::GREEN);
    theme->disappearOptionStyle_.SetTextColor(Color::BLUE);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_EQ(pickerProperty->GetSelectedColor().value_or(Color()), Color::RED);
    EXPECT_EQ(pickerProperty->GetColor().value_or(Color()), Color::GREEN);
    EXPECT_EQ(pickerProperty->GetDisappearColor().value_or(Color()), Color::BLUE);
}

/**
 * @tc.name: DatePickerSkinUpdateTextColor002
 * @tc.desc: OnSkinConfigurationUpdate preserves text colors when set by user.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerSkinUpdateTextColor002, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pickerProperty = frameNode->GetLayoutProperty<DataPickerRowLayoutProperty>();
    ASSERT_NE(pickerProperty, nullptr);
    PickerTextStyle textStyle;
    textStyle.textColor = Color::RED;
    textStyle.textColorSetByUser = true;
    DatePickerModelNG::SetSelectedTextStyle(frameNode, theme, textStyle);
    DatePickerModelNG::SetNormalTextStyle(frameNode, theme, textStyle);
    DatePickerModelNG::SetDisappearTextStyle(frameNode, theme, textStyle);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    theme->normalOptionStyle_.SetTextColor(Color::GREEN);
    theme->disappearOptionStyle_.SetTextColor(Color::BLUE);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_EQ(pickerProperty->GetSelectedColor().value_or(Color()), Color::RED);
    EXPECT_EQ(pickerProperty->GetColor().value_or(Color()), Color::RED);
    EXPECT_EQ(pickerProperty->GetDisappearColor().value_or(Color()), Color::RED);
}

/**
 * @tc.name: TimePickerSkinUpdateTextColor001
 * @tc.desc: OnSkinConfigurationUpdate refreshes text colors from theme when not set by user.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerSkinUpdateTextColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pickerProperty = frameNode->GetLayoutProperty<TimePickerLayoutProperty>();
    ASSERT_NE(pickerProperty, nullptr);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    theme->normalOptionStyle_.SetTextColor(Color::GREEN);
    theme->disappearOptionStyle_.SetTextColor(Color::BLUE);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_EQ(pickerProperty->GetSelectedColor().value_or(Color()), Color::RED);
    EXPECT_EQ(pickerProperty->GetColor().value_or(Color()), Color::GREEN);
    EXPECT_EQ(pickerProperty->GetDisappearColor().value_or(Color()), Color::BLUE);
}

/**
 * @tc.name: TimePickerSkinUpdateTextColor002
 * @tc.desc: OnSkinConfigurationUpdate preserves text colors when set by user.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerSkinUpdateTextColor002, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pickerProperty = frameNode->GetLayoutProperty<TimePickerLayoutProperty>();
    ASSERT_NE(pickerProperty, nullptr);
    PickerTextStyle textStyle;
    textStyle.textColor = Color::RED;
    textStyle.textColorSetByUser = true;
    TimePickerModelNG::SetSelectedTextStyle(frameNode, theme, textStyle);
    TimePickerModelNG::SetNormalTextStyle(frameNode, theme, textStyle);
    TimePickerModelNG::SetDisappearTextStyle(frameNode, theme, textStyle);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    theme->normalOptionStyle_.SetTextColor(Color::GREEN);
    theme->disappearOptionStyle_.SetTextColor(Color::BLUE);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_EQ(pickerProperty->GetSelectedColor().value_or(Color()), Color::RED);
    EXPECT_EQ(pickerProperty->GetColor().value_or(Color()), Color::RED);
    EXPECT_EQ(pickerProperty->GetDisappearColor().value_or(Color()), Color::RED);
}

/**
 * @tc.name: TextPickerSkinUpdateTextColor001
 * @tc.desc: OnSkinConfigurationUpdate refreshes text colors from theme when not set by user.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerSkinUpdateTextColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pickerProperty = frameNode->GetLayoutProperty<TextPickerLayoutProperty>();
    ASSERT_NE(pickerProperty, nullptr);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    theme->normalOptionStyle_.SetTextColor(Color::GREEN);
    theme->disappearOptionStyle_.SetTextColor(Color::BLUE);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_EQ(pickerProperty->GetSelectedColor().value_or(Color()), Color::RED);
    EXPECT_EQ(pickerProperty->GetColor().value_or(Color()), Color::GREEN);
    EXPECT_EQ(pickerProperty->GetDisappearColor().value_or(Color()), Color::BLUE);
}

/**
 * @tc.name: TextPickerSkinUpdateTextColor002
 * @tc.desc: OnSkinConfigurationUpdate preserves text colors when set by user.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerSkinUpdateTextColor002, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pickerProperty = frameNode->GetLayoutProperty<TextPickerLayoutProperty>();
    ASSERT_NE(pickerProperty, nullptr);
    PickerTextStyle textStyle;
    textStyle.textColor = Color::RED;
    textStyle.textColorSetByUser = true;
    TextPickerModelNG::SetSelectedTextStyle(frameNode, theme, textStyle);
    TextPickerModelNG::SetNormalTextStyle(frameNode, theme, textStyle);
    TextPickerModelNG::SetDisappearTextStyle(frameNode, theme, textStyle);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    theme->normalOptionStyle_.SetTextColor(Color::GREEN);
    theme->disappearOptionStyle_.SetTextColor(Color::BLUE);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_EQ(pickerProperty->GetSelectedColor().value_or(Color()), Color::RED);
    EXPECT_EQ(pickerProperty->GetColor().value_or(Color()), Color::RED);
    EXPECT_EQ(pickerProperty->GetDisappearColor().value_or(Color()), Color::RED);
}

// ==================== SkinUpdate FocusState ====================

/**
 * @tc.name: DatePickerSkinUpdateFocusState001
 * @tc.desc: OnSkinConfigurationUpdate — IsCurrentFocus true, PaintFocusState triggered.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerSkinUpdateFocusState001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetCurrentFocus(true);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

/**
 * @tc.name: TimePickerSkinUpdateFocusState001
 * @tc.desc: OnSkinConfigurationUpdate — IsCurrentFocus true, PaintFocusState triggered.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerSkinUpdateFocusState001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetCurrentFocus(true);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

/**
 * @tc.name: TextPickerSkinUpdateFocusState001
 * @tc.desc: OnSkinConfigurationUpdate — IsCurrentFocus true, PaintFocusState triggered.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerSkinUpdateFocusState001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetCurrentFocus(true);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnSkinConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

// ==================== OnColorConfigurationUpdate FocusColor ====================

/**
 * @tc.name: DatePickerColorUpdateFocusColor001
 * @tc.desc: OnColorConfigurationUpdate refreshes focus color when changed.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerColorUpdateFocusColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

/**
 * @tc.name: TimePickerColorUpdateFocusColor001
 * @tc.desc: OnColorConfigurationUpdate refreshes focus color when changed.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerColorUpdateFocusColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

/**
 * @tc.name: TextPickerColorUpdateFocusColor001
 * @tc.desc: OnColorConfigurationUpdate refreshes focus color when changed.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerColorUpdateFocusColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

// ==================== Dialog Button TextColor ====================

/**
 * @tc.name: DatePickerDialogButtonTextColor001
 * @tc.desc: OnSkinConfigurationUpdate refreshes dialog button text color from theme.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerDialogButtonTextColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto buttonConfirmNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textConfirmNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textConfirmNode->MountToParent(buttonConfirmNode);
    buttonConfirmNode->MarkModifyDone();
    pattern->SetConfirmNode(buttonConfirmNode);
    auto buttonCancelNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textCancelNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textCancelNode->MountToParent(buttonCancelNode);
    buttonCancelNode->MarkModifyDone();
    pattern->SetCancelNode(buttonCancelNode);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    pattern->OnSkinConfigurationUpdate();
    auto confirmTextProp = textConfirmNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(confirmTextProp, nullptr);
    EXPECT_NE(confirmTextProp->GetTextColor().value_or(Color()), Color::BLACK);
    auto cancelTextProp = textCancelNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(cancelTextProp, nullptr);
    EXPECT_NE(cancelTextProp->GetTextColor().value_or(Color()), Color::BLACK);
}

/**
 * @tc.name: DatePickerDialogButtonTextColor002
 * @tc.desc: OnSkinConfigurationUpdate preserves dialog button text color when set by user.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerDialogButtonTextColor002, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetConfirmButtonFontColorByUser(Color::RED);
    pattern->SetCancelButtonFontColorByUser(Color::GREEN);
    auto buttonConfirmNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textConfirmNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textConfirmNode->MountToParent(buttonConfirmNode);
    buttonConfirmNode->MarkModifyDone();
    pattern->SetConfirmNode(buttonConfirmNode);
    auto buttonCancelNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textCancelNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textCancelNode->MountToParent(buttonCancelNode);
    buttonCancelNode->MarkModifyDone();
    pattern->SetCancelNode(buttonCancelNode);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    pattern->OnSkinConfigurationUpdate();
    auto confirmTextProp = textConfirmNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(confirmTextProp, nullptr);
    EXPECT_EQ(confirmTextProp->GetTextColor().value_or(Color()), Color::RED);
    auto cancelTextProp = textCancelNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(cancelTextProp, nullptr);
    EXPECT_EQ(cancelTextProp->GetTextColor().value_or(Color()), Color::GREEN);
}

/**
 * @tc.name: TimePickerDialogButtonTextColor001
 * @tc.desc: OnSkinConfigurationUpdate refreshes dialog button text color from theme.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerDialogButtonTextColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto buttonConfirmNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textConfirmNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textConfirmNode->MountToParent(buttonConfirmNode);
    buttonConfirmNode->MarkModifyDone();
    pattern->SetConfirmNode(buttonConfirmNode);
    auto buttonCancelNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textCancelNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textCancelNode->MountToParent(buttonCancelNode);
    buttonCancelNode->MarkModifyDone();
    pattern->SetCancelNode(buttonCancelNode);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    pattern->OnSkinConfigurationUpdate();
    auto confirmTextProp = textConfirmNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(confirmTextProp, nullptr);
    EXPECT_NE(confirmTextProp->GetTextColor().value_or(Color()), Color::BLACK);
    auto cancelTextProp = textCancelNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(cancelTextProp, nullptr);
    EXPECT_NE(cancelTextProp->GetTextColor().value_or(Color()), Color::BLACK);
}

/**
 * @tc.name: TextPickerDialogButtonTextColor001
 * @tc.desc: OnSkinConfigurationUpdate refreshes dialog button text color from theme.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerDialogButtonTextColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto buttonConfirmNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textConfirmNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textConfirmNode->MountToParent(buttonConfirmNode);
    buttonConfirmNode->MarkModifyDone();
    pattern->SetConfirmNode(buttonConfirmNode);
    auto buttonCancelNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textCancelNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textCancelNode->MountToParent(buttonCancelNode);
    buttonCancelNode->MarkModifyDone();
    pattern->SetCancelNode(buttonCancelNode);
    theme->selectedOptionStyle_.SetTextColor(Color::RED);
    pattern->OnSkinConfigurationUpdate();
    auto confirmTextProp = textConfirmNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(confirmTextProp, nullptr);
    EXPECT_NE(confirmTextProp->GetTextColor().value_or(Color()), Color::BLACK);
    auto cancelTextProp = textCancelNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(cancelTextProp, nullptr);
    EXPECT_NE(cancelTextProp->GetTextColor().value_or(Color()), Color::BLACK);
}

// ==================== OnColorConfigurationUpdate FocusState ====================

/**
 * @tc.name: DatePickerColorUpdateFocusState001
 * @tc.desc: OnColorConfigurationUpdate — IsCurrentFocus true, PaintFocusState triggered.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerColorUpdateFocusState001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetCurrentFocus(true);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

/**
 * @tc.name: TimePickerColorUpdateFocusState001
 * @tc.desc: OnColorConfigurationUpdate — IsCurrentFocus true, PaintFocusState triggered.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerColorUpdateFocusState001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetCurrentFocus(true);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

/**
 * @tc.name: TextPickerColorUpdateFocusState001
 * @tc.desc: OnColorConfigurationUpdate — IsCurrentFocus true, PaintFocusState triggered.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerColorUpdateFocusState001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetCurrentFocus(true);
    focusHub->SetPaintColor(Color::BLACK);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(focusHub->GetPaintColor(), Color::BLACK);
}

// ==================== ButtonFocusArea ====================

/**
 * @tc.name: DatePickerButtonFocusArea001
 * @tc.desc: OnSkinConfigurationUpdate — useButtonFocusArea_ true, button text color from titleStyle.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerButtonFocusArea001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->useButtonFocusArea_ = true;
    theme->titleStyle_.SetTextColor(Color::RED);
    theme->selectedOptionStyle_.SetTextColor(Color::GREEN);
    auto buttonConfirmNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textConfirmNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textConfirmNode->MountToParent(buttonConfirmNode);
    buttonConfirmNode->MarkModifyDone();
    pattern->SetConfirmNode(buttonConfirmNode);
    pattern->OnSkinConfigurationUpdate();
    auto confirmTextProp = textConfirmNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(confirmTextProp, nullptr);
    EXPECT_EQ(confirmTextProp->GetTextColor().value_or(Color()), Color::RED);
}

/**
 * @tc.name: TimePickerButtonFocusArea001
 * @tc.desc: OnSkinConfigurationUpdate — useButtonFocusArea_ true, button text color from titleStyle.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerButtonFocusArea001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->useButtonFocusArea_ = true;
    theme->titleStyle_.SetTextColor(Color::RED);
    theme->selectedOptionStyle_.SetTextColor(Color::GREEN);
    auto buttonConfirmNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textConfirmNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textConfirmNode->MountToParent(buttonConfirmNode);
    buttonConfirmNode->MarkModifyDone();
    pattern->SetConfirmNode(buttonConfirmNode);
    pattern->OnSkinConfigurationUpdate();
    auto confirmTextProp = textConfirmNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(confirmTextProp, nullptr);
    EXPECT_EQ(confirmTextProp->GetTextColor().value_or(Color()), Color::RED);
}

/**
 * @tc.name: TextPickerButtonFocusArea001
 * @tc.desc: OnSkinConfigurationUpdate — useButtonFocusArea_ true, button text color from titleStyle.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerButtonFocusArea001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->useButtonFocusArea_ = true;
    theme->titleStyle_.SetTextColor(Color::RED);
    theme->selectedOptionStyle_.SetTextColor(Color::GREEN);
    auto buttonConfirmNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    auto textConfirmNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    textConfirmNode->MountToParent(buttonConfirmNode);
    buttonConfirmNode->MarkModifyDone();
    pattern->SetConfirmNode(buttonConfirmNode);
    pattern->OnSkinConfigurationUpdate();
    auto confirmTextProp = textConfirmNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(confirmTextProp, nullptr);
    EXPECT_EQ(confirmTextProp->GetTextColor().value_or(Color()), Color::RED);
}

// ==================== ColorUpdate EmptyFocusColor ====================

/**
 * @tc.name: DatePickerColorUpdateEmptyFocusColor001
 * @tc.desc: OnColorConfigurationUpdate — focusColor is Color(), skip focus refresh.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerColorUpdateEmptyFocusColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::RED);
    SetThemeManagerWithEmptyFocusColor();
    pattern->OnColorConfigurationUpdate();
    EXPECT_EQ(focusHub->GetPaintColor(), Color::RED);
}

/**
 * @tc.name: TimePickerColorUpdateEmptyFocusColor001
 * @tc.desc: OnColorConfigurationUpdate — focusColor is Color(), skip focus refresh.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerColorUpdateEmptyFocusColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::RED);
    SetThemeManagerWithEmptyFocusColor();
    pattern->OnColorConfigurationUpdate();
    EXPECT_EQ(focusHub->GetPaintColor(), Color::RED);
}

/**
 * @tc.name: TextPickerColorUpdateEmptyFocusColor001
 * @tc.desc: OnColorConfigurationUpdate — focusColor is Color(), skip focus refresh.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerColorUpdateEmptyFocusColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->SetPaintColor(Color::RED);
    SetThemeManagerWithEmptyFocusColor();
    pattern->OnColorConfigurationUpdate();
    EXPECT_EQ(focusHub->GetPaintColor(), Color::RED);
}

// ==================== ColorUpdate SameFocusColor ====================

/**
 * @tc.name: DatePickerColorUpdateSameFocusColor001
 * @tc.desc: OnColorConfigurationUpdate — GetPaintColor() == focusColor, skip SetPaintColor.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, DatePickerColorUpdateSameFocusColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    DatePickerModel::GetInstance()->CreateDatePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<DatePickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    pattern->OnColorConfigurationUpdate();
    auto colorAfterFirst = focusHub->GetPaintColor();
    ASSERT_NE(colorAfterFirst, Color());
    pattern->OnColorConfigurationUpdate();
    EXPECT_EQ(focusHub->GetPaintColor(), colorAfterFirst);
}

/**
 * @tc.name: TimePickerColorUpdateSameFocusColor001
 * @tc.desc: OnColorConfigurationUpdate — GetPaintColor() == focusColor, skip SetPaintColor.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TimePickerColorUpdateSameFocusColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TimePickerModel::GetInstance()->CreateTimePicker(theme);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TimePickerRowPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    pattern->OnColorConfigurationUpdate();
    auto colorAfterFirst = focusHub->GetPaintColor();
    ASSERT_NE(colorAfterFirst, Color());
    pattern->OnColorConfigurationUpdate();
    EXPECT_EQ(focusHub->GetPaintColor(), colorAfterFirst);
}

/**
 * @tc.name: TextPickerColorUpdateSameFocusColor001
 * @tc.desc: OnColorConfigurationUpdate — GetPaintColor() == focusColor, skip SetPaintColor.
 * @tc.type: FUNC
 */
HWTEST_F(PickerFocusColorTestNg, TextPickerColorUpdateSameFocusColor001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto pipelineContext = MockPipelineContext::GetCurrent();
    auto theme = pipelineContext->GetTheme<PickerTheme>();
    TextPickerModel::GetInstance()->Create(theme, TEXT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    frameNode->MarkModifyDone();
    auto pattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    pattern->OnColorConfigurationUpdate();
    auto colorAfterFirst = focusHub->GetPaintColor();
    ASSERT_NE(colorAfterFirst, Color());
    pattern->OnColorConfigurationUpdate();
    EXPECT_EQ(focusHub->GetPaintColor(), colorAfterFirst);
}

} // namespace OHOS::Ace::NG
