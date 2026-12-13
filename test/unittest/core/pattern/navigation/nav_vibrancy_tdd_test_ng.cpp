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
#define private public

#include "base/utils/system_properties.h"
#include "core/components/navigation_bar/navigation_bar_theme.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/navigation/nav_bar_node.h"
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_model_ng.h"
#include "core/components_ng/pattern/navigation/title_bar_node.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_options.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/menu/menu_pattern.h"
#include "core/components/select/select_theme.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "ui/properties/ui_material_enums.h"
#include "core/common/visual_effect/transparency_utils.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string TITLE_BAR_TAG = "title_bar";
const std::string NAV_BAR_NODE_MENU = "menu";
const std::string NAV_BAR_NODE_BACK_BUTTON = "back_button";

// RAII helper to force a specific transparency level for a material level,
// so IsColorInvertEnabled() can reach the transparency comparison deterministically.
class ScopeUiMaterialTransparency {
public:
    ScopeUiMaterialTransparency(UiMaterialLevel level, UiMaterialTransparency transparency)
    {
        backupLevelMap_ = TransparencyUtils::GetLevelMap();
        backupTransparencyLevelGet_ = TransparencyUtils::transparencyLevelGet_;
        TransparencyUtils::GetLevelMap()[level] = transparency;
        TransparencyUtils::transparencyLevelGet_ = true;
    }
    ~ScopeUiMaterialTransparency()
    {
        TransparencyUtils::GetLevelMap() = backupLevelMap_;
        TransparencyUtils::transparencyLevelGet_ = backupTransparencyLevelGet_;
    }

private:
    TransparencyLevelMap backupLevelMap_;
    bool backupTransparencyLevelGet_ = false;
};
} // namespace

class NavVibrancyTddTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        ASSERT_NE(themeManager, nullptr);
        auto pipeline = MockPipelineContext::GetCurrent();
        ASSERT_NE(pipeline, nullptr);
        pipeline->SetThemeManager(themeManager);
        auto navBarTheme = AceType::MakeRefPtr<NavigationBarTheme>();
        ASSERT_NE(navBarTheme, nullptr);
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(navBarTheme));
        auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
        EXPECT_CALL(*themeManager, GetTheme(SelectTheme::TypeId())).WillRepeatedly(Return(selectTheme));
        g_uiMaterialLevel = UiMaterialLevel::EXQUISITE;
    }
    static void TearDownTestSuite()
    {
        g_uiMaterialLevel = UiMaterialLevel::DEFAULT;
        MockPipelineContext::TearDown();
    }

    RefPtr<TitleBarNode> CreateTitleBarWithChildren()
    {
        auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
            V2::TITLE_BAR_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
        EXPECT_NE(titleBarNode, nullptr);

        auto title = FrameNode::GetOrCreateFrameNode(
            V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<TextPattern>(); });
        titleBarNode->SetTitle(title);

        auto subTitle = FrameNode::GetOrCreateFrameNode(
            V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<TextPattern>(); });
        titleBarNode->SetSubtitle(subTitle);

        auto backButton = FrameNode::CreateFrameNode(
            NAV_BAR_NODE_BACK_BUTTON, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<Pattern>());
        titleBarNode->SetBackButton(backButton);

        auto menu = FrameNode::CreateFrameNode(
            NAV_BAR_NODE_MENU, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<Pattern>());
        auto menuItem = FrameNode::CreateFrameNode(
            V2::MENU_ITEM_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<MenuPattern>(0, "menu", MenuType::MENU));
        menu->AddChild(menuItem);
        titleBarNode->SetMenu(menu);

        return titleBarNode;
    }

    // Set up a material with colorInvert enabled and a deterministic color-picker result,
    // so IsColorInvertEnabled() returns true and ResolveVibrancyMode resolves AUTO.
    void EnableColorInvert(const RefPtr<TitleBarPattern>& pattern,
        TitleBarPattern::TitleBarAreaType areaType, bool isDark)
    {
        auto material = AceType::MakeRefPtr<UiMaterial>();
        ASSERT_NE(material, nullptr);
        ImmersiveOptions opts;
        opts.colorInvert = true;
        opts.userColorMode = ThemeColorMode::SYSTEM;
        material->SetImmersiveOptions(opts);
        pattern->options_.material = material;
        if (areaType == TitleBarPattern::TitleBarAreaType::MENU) {
            pattern->menuColorPickerCtx_.isColorPickerDark = isDark;
        } else {
            pattern->backBtnAndTextColorPickerCtx_.isColorPickerDark = isDark;
        }
    }
};

/**
 * @tc.name: NavVibrancyMode001
 * @tc.desc: Test NavigationTitlebarOptions stores vibrancyMode
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode001, TestSize.Level1)
{
    NavigationTitlebarOptions options;
    EXPECT_FALSE(options.vibrancyMode.has_value());
    options.vibrancyMode = VibrancyMode::BRIGHTEN;
    EXPECT_TRUE(options.vibrancyMode.has_value());
    EXPECT_EQ(options.vibrancyMode.value(), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: NavVibrancyMode002
 * @tc.desc: Test NavigationTitlebarOptions stores DARKEN
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode002, TestSize.Level1)
{
    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::DARKEN;
    EXPECT_EQ(options.vibrancyMode.value(), VibrancyMode::DARKEN);
}

/**
 * @tc.name: NavVibrancyMode003
 * @tc.desc: Test UpdateVibrancyMode applies mode to title node
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode003, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::BRIGHTEN;
    titleBarPattern->SetTitlebarOptions(options);

    titleBarPattern->UpdateVibrancyMode();

    auto titleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle());
    ASSERT_NE(titleNode, nullptr);
    auto rc = titleNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_TRUE(rc->HasVibrancyMode());
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: NavVibrancyMode004
 * @tc.desc: Test UpdateVibrancyMode applies DARKEN to title and subtitle
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode004, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::DARKEN;
    titleBarPattern->SetTitlebarOptions(options);
    titleBarPattern->UpdateVibrancyMode();

    auto titleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle());
    auto subTitleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle());
    ASSERT_NE(titleNode, nullptr);
    ASSERT_NE(subTitleNode, nullptr);

    auto rcTitle = titleNode->GetRenderContext();
    auto rcSub = subTitleNode->GetRenderContext();
    ASSERT_NE(rcTitle, nullptr);
    ASSERT_NE(rcSub, nullptr);
    EXPECT_EQ(rcTitle->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DARKEN);
    EXPECT_EQ(rcSub->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DARKEN);
}

/**
 * @tc.name: NavVibrancyMode005
 * @tc.desc: Test UpdateVibrancyMode applies mode to back button
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode005, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::BRIGHTEN;
    titleBarPattern->SetTitlebarOptions(options);
    titleBarPattern->UpdateVibrancyMode();

    auto backButtonNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetBackButton());
    ASSERT_NE(backButtonNode, nullptr);
    auto rc = backButtonNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: NavVibrancyMode006
 * @tc.desc: Test UpdateMenuVibrancyMode applies mode to menu items
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode006, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::DARKEN;
    titleBarPattern->SetTitlebarOptions(options);
    titleBarPattern->UpdateVibrancyMode();

    auto menuNode = titleBarNode->GetMenu();
    ASSERT_NE(menuNode, nullptr);
    auto menuItemNode = AceType::DynamicCast<FrameNode>(menuNode->GetChildren().front());
    ASSERT_NE(menuItemNode, nullptr);
    auto rc = menuItemNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DARKEN);
}

/**
 * @tc.name: NavVibrancyMode007
 * @tc.desc: Test UpdateVibrancyMode with no vibrancyMode set (default DISABLED)
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode007, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    titleBarPattern->SetTitlebarOptions(options);
    titleBarPattern->UpdateVibrancyMode();

    auto titleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle());
    ASSERT_NE(titleNode, nullptr);
    auto rc = titleNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_FALSE(rc->HasVibrancyMode());
}

/**
 * @tc.name: NavVibrancyMode008
 * @tc.desc: Test switching vibrancyMode from BRIGHTEN to DARKEN updates title
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode008, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::BRIGHTEN;
    titleBarPattern->SetTitlebarOptions(options);
    titleBarPattern->UpdateVibrancyMode();

    auto titleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle());
    ASSERT_NE(titleNode, nullptr);
    auto rc = titleNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);

    options.vibrancyMode = VibrancyMode::DARKEN;
    titleBarPattern->SetTitlebarOptions(options);
    titleBarPattern->UpdateVibrancyMode();
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DARKEN);
}

/**
 * @tc.name: NavVibrancyMode009
 * @tc.desc: Test UpdateMenuUIEffect does NOT apply vibrancy for non-AUTO mode.
 *           After the AUTO-resolution change, UpdateMenuUIEffect only processes
 *           vibrancy when mode == AUTO; BRIGHTEN/DARKEN are handled via
 *           UpdateVibrancyMode (dirty-flag path). So menu items stay unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode009, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::BRIGHTEN;
    titleBarPattern->SetTitlebarOptions(options);

    auto menuNode = titleBarNode->GetMenu();
    ASSERT_NE(menuNode, nullptr);
    titleBarPattern->UpdateMenuUIEffect(menuNode, true);

    auto menuItemNode = AceType::DynamicCast<FrameNode>(menuNode->GetChildren().front());
    ASSERT_NE(menuItemNode, nullptr);
    auto rc = menuItemNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    // Non-AUTO mode: UpdateMenuUIEffect skips UpdateMenuVibrancyMode.
    EXPECT_FALSE(rc->HasVibrancyMode());
}

/**
 * @tc.name: NavVibrancyMode010
 * @tc.desc: Test SetTitlebarOptions detects vibrancyMode change and sets dirty flag
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create titleBar with children and get titleBarPattern.
     * @tc.expected: titleBarNode and titleBarPattern are non-null.
     */
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    /**
     * @tc.steps: step2. Set vibrancyMode to BRIGHTEN and verify needUpdateVibrancyMode_ is set.
     * @tc.expected: needUpdateVibrancyMode_ is true after vibrancyMode changes.
     */
    NavigationTitlebarOptions options1;
    options1.vibrancyMode = VibrancyMode::BRIGHTEN;
    titleBarPattern->SetTitlebarOptions(options1);
    EXPECT_TRUE(titleBarPattern->needUpdateVibrancyMode_);

    /**
     * @tc.steps: step3. Reset dirty flag, set same vibrancyMode and verify flag is NOT set.
     * @tc.expected: needUpdateVibrancyMode_ remains false when vibrancyMode is unchanged.
     */
    titleBarPattern->needUpdateVibrancyMode_ = false;

    NavigationTitlebarOptions options2;
    options2.vibrancyMode = VibrancyMode::BRIGHTEN;
    titleBarPattern->SetTitlebarOptions(options2);
    EXPECT_FALSE(titleBarPattern->needUpdateVibrancyMode_);

    /**
     * @tc.steps: step4. Set different vibrancyMode to DARKEN and verify flag is set again.
     * @tc.expected: needUpdateVibrancyMode_ is true when vibrancyMode changes to a new value.
     */
    NavigationTitlebarOptions options3;
    options3.vibrancyMode = VibrancyMode::DARKEN;
    titleBarPattern->SetTitlebarOptions(options3);
    EXPECT_TRUE(titleBarPattern->needUpdateVibrancyMode_);
}

/**
 * @tc.name: NavVibrancyMode011
 * @tc.desc: ResolveVibrancyMode returns mode as-is when mode is not AUTO (BRIGHTEN/DARKEN/DISABLED).
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode011, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    EXPECT_EQ(titleBarPattern->ResolveVibrancyMode(VibrancyMode::BRIGHTEN,
        TitleBarPattern::TitleBarAreaType::MENU), VibrancyMode::BRIGHTEN);
    EXPECT_EQ(titleBarPattern->ResolveVibrancyMode(VibrancyMode::DARKEN,
        TitleBarPattern::TitleBarAreaType::MENU), VibrancyMode::DARKEN);
    EXPECT_EQ(titleBarPattern->ResolveVibrancyMode(VibrancyMode::DISABLED,
        TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT), VibrancyMode::DISABLED);
}

/**
 * @tc.name: NavVibrancyMode012
 * @tc.desc: ResolveVibrancyMode returns AUTO when mode is AUTO but colorInvert is disabled.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode012, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    // No material/colorInvert setup: IsColorInvertEnabled() returns false.
    EXPECT_EQ(titleBarPattern->ResolveVibrancyMode(VibrancyMode::AUTO,
        TitleBarPattern::TitleBarAreaType::MENU), VibrancyMode::AUTO);
}

/**
 * @tc.name: NavVibrancyMode013
 * @tc.desc: ResolveVibrancyMode resolves AUTO to BRIGHTEN when colorInvert enabled and background is DARK.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode013, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    ScopeUiMaterialTransparency transparency(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    EnableColorInvert(titleBarPattern, TitleBarPattern::TitleBarAreaType::MENU, true);

    EXPECT_EQ(titleBarPattern->ResolveVibrancyMode(VibrancyMode::AUTO,
        TitleBarPattern::TitleBarAreaType::MENU), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: NavVibrancyMode014
 * @tc.desc: ResolveVibrancyMode resolves AUTO to DARKEN when colorInvert enabled and background is LIGHT.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode014, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    ScopeUiMaterialTransparency transparency(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    EnableColorInvert(titleBarPattern, TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT, false);

    EXPECT_EQ(titleBarPattern->ResolveVibrancyMode(VibrancyMode::AUTO,
        TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT), VibrancyMode::DARKEN);
}

/**
 * @tc.name: NavVibrancyMode015
 * @tc.desc: UpdateMenuUIEffect applies resolved BRIGHTEN to menu items when mode is AUTO and background is DARK.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode015, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::AUTO;
    titleBarPattern->SetTitlebarOptions(options);

    ScopeUiMaterialTransparency transparency(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    EnableColorInvert(titleBarPattern, TitleBarPattern::TitleBarAreaType::MENU, true);

    auto menuNode = titleBarNode->GetMenu();
    ASSERT_NE(menuNode, nullptr);
    titleBarPattern->UpdateMenuUIEffect(menuNode, true);

    auto menuItemNode = AceType::DynamicCast<FrameNode>(menuNode->GetChildren().front());
    ASSERT_NE(menuItemNode, nullptr);
    auto rc = menuItemNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: NavVibrancyMode016
 * @tc.desc: UpdateVibrancyMode resolves AUTO to BRIGHTEN for all nodes when colorInvert enabled and DARK.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode016, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::AUTO;
    titleBarPattern->SetTitlebarOptions(options);

    ScopeUiMaterialTransparency transparency(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    EnableColorInvert(titleBarPattern, TitleBarPattern::TitleBarAreaType::MENU, true);
    EnableColorInvert(titleBarPattern, TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT, true);

    titleBarPattern->UpdateVibrancyMode();

    auto titleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle());
    ASSERT_NE(titleNode, nullptr);
    EXPECT_EQ(titleNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);

    auto subTitleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle());
    ASSERT_NE(subTitleNode, nullptr);
    EXPECT_EQ(subTitleNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);

    auto backButtonNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetBackButton());
    ASSERT_NE(backButtonNode, nullptr);
    EXPECT_EQ(backButtonNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED),
        VibrancyMode::BRIGHTEN);

    auto menuNode = titleBarNode->GetMenu();
    ASSERT_NE(menuNode, nullptr);
    auto menuItemNode = AceType::DynamicCast<FrameNode>(menuNode->GetChildren().front());
    ASSERT_NE(menuItemNode, nullptr);
    EXPECT_EQ(menuItemNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED),
        VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: NavVibrancyMode017
 * @tc.desc: UpdateVibrancyMode resolves AUTO to DARKEN for all nodes when colorInvert enabled and LIGHT.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode017, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::AUTO;
    titleBarPattern->SetTitlebarOptions(options);

    ScopeUiMaterialTransparency transparency(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    EnableColorInvert(titleBarPattern, TitleBarPattern::TitleBarAreaType::MENU, false);
    EnableColorInvert(titleBarPattern, TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT, false);

    titleBarPattern->UpdateVibrancyMode();

    auto titleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle());
    ASSERT_NE(titleNode, nullptr);
    EXPECT_EQ(titleNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DARKEN);

    auto backButtonNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetBackButton());
    ASSERT_NE(backButtonNode, nullptr);
    EXPECT_EQ(backButtonNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED),
        VibrancyMode::DARKEN);

    auto menuNode = titleBarNode->GetMenu();
    ASSERT_NE(menuNode, nullptr);
    auto menuItemNode = AceType::DynamicCast<FrameNode>(menuNode->GetChildren().front());
    ASSERT_NE(menuItemNode, nullptr);
    EXPECT_EQ(menuItemNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED),
        VibrancyMode::DARKEN);
}

/**
 * @tc.name: NavVibrancyMode018
 * @tc.desc: HandleColorInvert(MENU) updates menu vibrancy to BRIGHTEN when AUTO and background is DARK.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode018, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::AUTO;
    titleBarPattern->SetTitlebarOptions(options);

    ScopeUiMaterialTransparency transparency(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    EnableColorInvert(titleBarPattern, TitleBarPattern::TitleBarAreaType::MENU, true);

    titleBarPattern->HandleColorInvert(TitleBarPattern::TitleBarAreaType::MENU);

    auto menuNode = titleBarNode->GetMenu();
    ASSERT_NE(menuNode, nullptr);
    auto menuItemNode = AceType::DynamicCast<FrameNode>(menuNode->GetChildren().front());
    ASSERT_NE(menuItemNode, nullptr);
    auto rc = menuItemNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: NavVibrancyMode019
 * @tc.desc: HandleColorInvert(MENU) skips vibrancy update when mode is not AUTO.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode019, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::DARKEN;
    titleBarPattern->SetTitlebarOptions(options);

    titleBarPattern->HandleColorInvert(TitleBarPattern::TitleBarAreaType::MENU);

    auto menuNode = titleBarNode->GetMenu();
    ASSERT_NE(menuNode, nullptr);
    auto menuItemNode = AceType::DynamicCast<FrameNode>(menuNode->GetChildren().front());
    ASSERT_NE(menuItemNode, nullptr);
    auto rc = menuItemNode->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    // Non-AUTO: HandleColorInvert does not touch vibrancy.
    EXPECT_FALSE(rc->HasVibrancyMode());
}

/**
 * @tc.name: NavVibrancyMode020
 * @tc.desc: HandleColorInvert(BACK_BUTTON_AND_TEXT) updates title/subTitle/backButton vibrancy to BRIGHTEN
 *           when AUTO and background is DARK.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode020, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::AUTO;
    titleBarPattern->SetTitlebarOptions(options);

    ScopeUiMaterialTransparency transparency(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    EnableColorInvert(titleBarPattern, TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT, true);

    titleBarPattern->HandleColorInvert(TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT);

    auto titleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle());
    ASSERT_NE(titleNode, nullptr);
    EXPECT_EQ(titleNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED),
        VibrancyMode::BRIGHTEN);

    auto subTitleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle());
    ASSERT_NE(subTitleNode, nullptr);
    EXPECT_EQ(subTitleNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED),
        VibrancyMode::BRIGHTEN);

    auto backButtonNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetBackButton());
    ASSERT_NE(backButtonNode, nullptr);
    EXPECT_EQ(backButtonNode->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED),
        VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: NavVibrancyMode021
 * @tc.desc: HandleColorInvert(BACK_BUTTON_AND_TEXT) skips vibrancy update when mode is not AUTO.
 * @tc.type: FUNC
 */
HWTEST_F(NavVibrancyTddTestNg, NavVibrancyMode021, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarWithChildren();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    NavigationTitlebarOptions options;
    options.vibrancyMode = VibrancyMode::BRIGHTEN;
    titleBarPattern->SetTitlebarOptions(options);

    titleBarPattern->HandleColorInvert(TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT);

    auto titleNode = AceType::DynamicCast<FrameNode>(titleBarNode->GetTitle());
    ASSERT_NE(titleNode, nullptr);
    // Non-AUTO: HandleColorInvert does not touch vibrancy.
    EXPECT_FALSE(titleNode->GetRenderContext()->HasVibrancyMode());
}
} // namespace OHOS::Ace::NG
