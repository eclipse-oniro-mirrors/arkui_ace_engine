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
#define protected public
#include "base/memory/ace_type.h"
#include "core/components_ng/pattern/date_picker/picker_theme_wrapper.h"
#include "ui/view/theme/token_colors.h"
#include "ui/view/theme/token_theme.h"
#undef protected

using namespace testing;
using namespace testing::ext;
using OHOS::Ace::ColorMode;
using OHOS::Ace::Color;
using OHOS::Ace::TokenColors;
using OHOS::Ace::TokenTheme;

namespace OHOS::Ace::NG {

class PickerThemeWrapperTestNg : public testing::Test {
public:
    static void SetUpTestSuite() {}
    static void TearDownTestSuite() {}
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @tc.name: PickerThemeWrapperApplyTokenTheme001
 * @tc.desc: ApplyTokenTheme with InteractiveFocus color set — focusColor should follow brand.
 * @tc.type: FUNC
 */
HWTEST_F(PickerThemeWrapperTestNg, PickerThemeWrapperApplyTokenTheme001, TestSize.Level1)
{
    auto wrapper = AceType::MakeRefPtr<PickerThemeWrapper>();
    ASSERT_NE(wrapper, nullptr);

    auto tokenColors = AceType::MakeRefPtr<TokenColors>();
    const Color interactiveFocus = Color::RED;
    const Color fontEmphasize = Color::GREEN;
    const Color fontPrimary = Color::BLUE;
    const Color compDivider = Color::GRAY;
    const Color compBgTertiary = Color::WHITE;
    tokenColors->SetColor(static_cast<uint32_t>(TokenColors::INTERACTIVE_FOCUS), interactiveFocus);
    tokenColors->SetColor(static_cast<uint32_t>(TokenColors::FONT_EMPHASIZE), fontEmphasize);
    tokenColors->SetColor(static_cast<uint32_t>(TokenColors::FONT_PRIMARY), fontPrimary);
    tokenColors->SetColor(static_cast<uint32_t>(TokenColors::COMP_DIVIDER), compDivider);
    tokenColors->SetColor(static_cast<uint32_t>(TokenColors::COMP_BACKGROUND_TERTIARY), compBgTertiary);

    auto tokenTheme = AceType::MakeRefPtr<TokenTheme>(1);
    tokenTheme->SetColors(tokenColors);
    tokenTheme->SetColorMode(ColorMode::LIGHT);

    wrapper->ApplyTokenTheme(*tokenTheme);

    EXPECT_EQ(wrapper->GetFocusColor(), interactiveFocus);
    EXPECT_EQ(wrapper->GetOptionStyle(true, false).GetTextColor(), fontEmphasize);
    EXPECT_EQ(wrapper->GetDisappearOptionStyle().GetTextColor(), fontPrimary);
    EXPECT_EQ(wrapper->GetDividerColor(), compDivider);
    EXPECT_EQ(wrapper->GetSelectedBackgroundColor(), compBgTertiary);
}

/**
 * @tc.name: PickerThemeWrapperApplyTokenTheme002
 * @tc.desc: ApplyTokenTheme without colors — focusColor should remain unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(PickerThemeWrapperTestNg, PickerThemeWrapperApplyTokenTheme002, TestSize.Level1)
{
    auto wrapper = AceType::MakeRefPtr<PickerThemeWrapper>();
    ASSERT_NE(wrapper, nullptr);

    const Color initialFocusColor = wrapper->GetFocusColor();

    auto tokenTheme = AceType::MakeRefPtr<TokenTheme>(2);
    tokenTheme->SetColorMode(ColorMode::LIGHT);

    wrapper->ApplyTokenTheme(*tokenTheme);

    EXPECT_EQ(wrapper->GetFocusColor(), initialFocusColor);
}

/**
 * @tc.name: PickerThemeWrapperApplyTokenTheme003
 * @tc.desc: ApplyTokenTheme called twice — focusColor should reflect latest brand.
 * @tc.type: FUNC
 */
HWTEST_F(PickerThemeWrapperTestNg, PickerThemeWrapperApplyTokenTheme003, TestSize.Level1)
{
    auto wrapper = AceType::MakeRefPtr<PickerThemeWrapper>();
    ASSERT_NE(wrapper, nullptr);

    auto colors1 = AceType::MakeRefPtr<TokenColors>();
    colors1->SetColor(static_cast<uint32_t>(TokenColors::INTERACTIVE_FOCUS), Color::RED);
    auto theme1 = AceType::MakeRefPtr<TokenTheme>(1);
    theme1->SetColors(colors1);
    theme1->SetColorMode(ColorMode::LIGHT);
    wrapper->ApplyTokenTheme(*theme1);
    EXPECT_EQ(wrapper->GetFocusColor(), Color::RED);

    auto colors2 = AceType::MakeRefPtr<TokenColors>();
    colors2->SetColor(static_cast<uint32_t>(TokenColors::INTERACTIVE_FOCUS), Color::BLUE);
    auto theme2 = AceType::MakeRefPtr<TokenTheme>(2);
    theme2->SetDarkColors(colors2);
    theme2->SetColorMode(ColorMode::DARK);
    wrapper->ApplyTokenTheme(*theme2);
    EXPECT_EQ(wrapper->GetFocusColor(), Color::BLUE);
}

} // namespace OHOS::Ace::NG
