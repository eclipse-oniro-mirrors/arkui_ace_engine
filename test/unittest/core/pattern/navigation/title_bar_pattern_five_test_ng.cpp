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
#include "mock_navigation_route.h"

#define protected public
#define private public

#include "base/log/dump_log.h"
#include "base/log/log_wrapper.h"
#include "core/common/ace_application_info.h"
#include "core/common/visual_effect/transparency_utils.h"
#include "core/components/common/properties/ui_material.h"
#include "core/components/navigation_bar/navigation_bar_theme.h"
#include "core/components_ng/manager/navigation/navigation_manager.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/navigation/nav_bar_node.h"
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/pattern/navigation/navdestination_layout_property_base.h"
#include "core/components_ng/pattern/navigation/navdestination_node_base.h"
#include "core/components_ng/pattern/navigation/title_bar_node.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_group_node.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/token_theme/token_theme_storage.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr Color THEME_TITLE_COLOR = Color(0xFF334455);
constexpr Color THEME_SUB_TITLE_COLOR = Color(0xFF667788);
constexpr double THEME_SUB_OPACITY_PRESET = 0.6;
constexpr int32_t API_VERSION_ELEVEN = 11;
const Dimension THEME_TITLE_FONT_SIZE = Dimension(25.0);
const Dimension THEME_TITLE_FONT_SIZE_MIN = Dimension(12.0);
const Dimension THEME_TITLE_FONT_SIZE_BIG = Dimension(30.0);
const Dimension THEME_PRESET_FONT_SIZE = Dimension(21.0);
const Dimension THEME_BACKUP_FONT_SIZE = Dimension(30.0);
const Dimension THEME_BACKUP_MIN_FONT_SIZE = Dimension(9.0);
const Dimension THEME_BACKUP_MAX_FONT_SIZE = Dimension(40.0);
constexpr uint32_t LUMINANCE_MID = 200;
constexpr uint32_t LUMINANCE_LOW = 100;

bool g_themeNullFlag = false;

class ScopeUiMaterialLevel {
public:
    explicit ScopeUiMaterialLevel(UiMaterialLevel level)
    {
        backupLevel_ = g_uiMaterialLevel;
        g_uiMaterialLevel = level;
    }
    ~ScopeUiMaterialLevel()
    {
        g_uiMaterialLevel = backupLevel_;
    }

private:
    UiMaterialLevel backupLevel_;
};

class ScopeUiMaterialTransparency {
public:
    explicit ScopeUiMaterialTransparency(UiMaterialLevel level, UiMaterialTransparency transparency)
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

class ScopeThemeNull {
public:
    ScopeThemeNull()
    {
        backupFlag_ = g_themeNullFlag;
        g_themeNullFlag = true;
    }
    ~ScopeThemeNull()
    {
        g_themeNullFlag = backupFlag_;
    }

private:
    bool backupFlag_ = false;
};

class ScopeApiVersion {
public:
    explicit ScopeApiVersion(int32_t version)
    {
        backupVersion_ = AceApplicationInfo::GetInstance().GetApiTargetVersion();
        AceApplicationInfo::GetInstance().SetApiTargetVersion(version);
    }
    ~ScopeApiVersion()
    {
        AceApplicationInfo::GetInstance().SetApiTargetVersion(backupVersion_);
    }

private:
    int32_t backupVersion_ = 0;
};

class ScopeLogLevel {
public:
    explicit ScopeLogLevel(LogLevel level) : backupLevel_(LogWrapper::GetLogLevel())
    {
        LogWrapper::SetLogLevel(level);
    }
    ~ScopeLogLevel()
    {
        LogWrapper::SetLogLevel(backupLevel_);
    }

private:
    LogLevel backupLevel_;
};

class ScopeDebugEnabled {
public:
    ScopeDebugEnabled()
    {
        backupEnabled_ = SystemProperties::debugEnabled_;
        SystemProperties::debugEnabled_ = true;
    }
    ~ScopeDebugEnabled()
    {
        SystemProperties::debugEnabled_ = backupEnabled_;
    }

private:
    bool backupEnabled_ = false;
};

struct TitleBarHost {
    RefPtr<TitleBarNode> node;
    RefPtr<TitleBarPattern> pattern;
};

TitleBarHost CreateTitleBarHost()
{
    TitleBarHost host;
    host.node = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    host.node->InitializePatternAndContext();
    host.pattern = host.node->GetPattern<TitleBarPattern>();
    return host;
}

RefPtr<NavDestinationGroupNode> AttachNavDestParent(const RefPtr<TitleBarNode>& titleBarNode)
{
    auto navDest = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDest->AddChild(titleBarNode);
    return navDest;
}

RefPtr<NavBarNode> AttachNavBarParent(const RefPtr<TitleBarNode>& titleBarNode)
{
    auto navBar = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    navBar->AddChild(titleBarNode);
    return navBar;
}

RefPtr<FrameNode> CreateFrameTagNode(const std::string& tag)
{
    return FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
}

RefPtr<FrameNode> CreateButtonTagNode(const std::string& tag)
{
    return FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
}

RefPtr<FrameNode> CreateTextTagNode()
{
    return FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
}

RefPtr<FrameNode> CreateSymbolIconNode()
{
    return FrameNode::CreateFrameNode(
        V2::SYMBOL_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
}

RefPtr<UiMaterial> MakeUserMaterial(bool colorInvert, ThemeColorMode userColorMode)
{
    auto material = AceType::MakeRefPtr<UiMaterial>();
    material->SetType(static_cast<int32_t>(MaterialType::IMMERSIVE));
    ImmersiveOptions options;
    options.style = UiMaterialStyle::ULTRA_THIN;
    options.colorInvert = colorInvert;
    options.userColorMode = userColorMode;
    material->SetImmersiveOptions(options);
    return material;
}

void SetUserMaterial(const RefPtr<TitleBarPattern>& pattern, const RefPtr<UiMaterial>& material)
{
    pattern->options_.material = material;
    pattern->options_.bgOptions.blurStyleOption = BlurStyleOption {};
}

// Creates main title + subtitle nodes and attaches both to the title bar.
std::pair<RefPtr<FrameNode>, RefPtr<FrameNode>> AttachTitleAndSubtitle(const RefPtr<TitleBarNode>& host)
{
    auto title = CreateTextTagNode();
    auto subTitle = CreateTextTagNode();
    host->SetTitle(title);
    host->SetSubtitle(subTitle);
    return { title, subTitle };
}

RefPtr<FrameNode> AttachBackButton(const RefPtr<TitleBarNode>& host, const RefPtr<FrameNode>& iconNode = nullptr)
{
    auto backButton = CreateButtonTagNode("back_button");
    if (iconNode) {
        backButton->AddChild(iconNode);
    }
    host->SetBackButton(backButton);
    return backButton;
}

bool HasChildNode(const RefPtr<UINode>& parent, const RefPtr<UINode>& child)
{
    CHECK_NULL_RETURN(parent && child, false);
    for (const auto& node : parent->GetChildren()) {
        if (node == child) {
            return true;
        }
    }
    return false;
}
} // namespace

class TitleBarPatternTestFiveNg : public testing::Test {
public:
    static RefPtr<NavigationBarTheme> navigationBarTheme_;
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

RefPtr<NavigationBarTheme> TitleBarPatternTestFiveNg::navigationBarTheme_ = nullptr;

void TitleBarPatternTestFiveNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->pipelineContext_ = PipelineBase::GetCurrentContext();

    navigationBarTheme_ = AceType::MakeRefPtr<NavigationBarTheme>();
    navigationBarTheme_->titleColor_ = THEME_TITLE_COLOR;
    navigationBarTheme_->subTitleColor_ = THEME_SUB_TITLE_COLOR;
    navigationBarTheme_->titleFontSize_ = THEME_TITLE_FONT_SIZE;
    navigationBarTheme_->titleFontSizeMin_ = THEME_TITLE_FONT_SIZE_MIN;
    navigationBarTheme_->titleFontSizeBig_ = THEME_TITLE_FONT_SIZE_BIG;

    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (g_themeNullFlag) {
                return nullptr;
            }
            if (type == NavigationBarTheme::TypeId()) {
                return navigationBarTheme_;
            }
            return AceType::MakeRefPtr<NavigationBarTheme>();
        });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
            if (g_themeNullFlag) {
                return nullptr;
            }
            if (type == NavigationBarTheme::TypeId()) {
                return navigationBarTheme_;
            }
            return AceType::MakeRefPtr<NavigationBarTheme>();
        });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void TitleBarPatternTestFiveNg::TearDownTestSuite()
{
    // Cross-suite hygiene: drop any token theme cached in this suite (e.g. system theme cached by
    // ObtainSystemTheme, token_theme_storage.cpp:228-249) so later suites start with a clean
    // TokenThemeStorage (two_test relies on GetOrCreateDefaultMaterial failing on a clean cache).
    TokenThemeStorage::GetInstance()->CacheClear();
    MockContainer::Current()->pipelineContext_ = nullptr;
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: TitleBarMenuColorPickerLifecycleBattery001
 * @tc.desc: Battery for InitMenuColorPickerIfNeeded register/unregister lifecycle with captured
 *           luminance callback (menu area)
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarMenuColorPickerLifecycleBattery001, TestSize.Level1)
{
    ColorPickerCallback capturedCallback;
    auto navMgr = PipelineContext::GetCurrentContext()->GetNavigationManager();
    ASSERT_NE(navMgr, nullptr);
    navMgr->SetRegisterColorPickerCallback(
        [&capturedCallback](const RefPtr<FrameNode>&, int32_t, int32_t, int32_t, ColorPickerCallback&& callback) {
            capturedCallback = std::move(callback);
        });
    ScopeUiMaterialLevel levelGuard(UiMaterialLevel::EXQUISITE);
    ScopeUiMaterialTransparency transparencyGuard(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        navDest->UpdatePrevMenuIsCustom(true);
        pattern->InitMenuColorPickerIfNeeded();
        EXPECT_FALSE(pattern->menuColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_EQ(pattern->GetMenuColorPickerNode(), nullptr);
    }

    // cycle 1: register (skip-log) -> cached node -> unregister without luminance change (isDark unchanged)
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        SetUserMaterial(pattern, MakeUserMaterial(true, ThemeColorMode::SYSTEM));
        {
            ScopeLogLevel logGuard(LogLevel::WARN);
            pattern->InitMenuColorPickerIfNeeded();
        }
        EXPECT_TRUE(pattern->menuColorPickerCtx_.hasRegisterColorPicker);
        auto pickerNode = pattern->GetMenuColorPickerNode();
        ASSERT_NE(pickerNode, nullptr);
        EXPECT_EQ(pickerNode->GetTag(), "titleMenuColorPickerNode");
        EXPECT_TRUE(HasChildNode(titleBarNode, pickerNode));
        // second call with color invert still enabled -> registered state keeps unchanged
        pattern->InitMenuColorPickerIfNeeded();
        EXPECT_TRUE(pattern->menuColorPickerCtx_.hasRegisterColorPicker);
        // cached branch: second GetOrCreate returns the same node
        EXPECT_EQ(pattern->GetOrCreateMenuColorPickerNode(), pickerNode);
        // unregister: color invert disabled (second operand true side) and isBackgroundDark unchanged
        SetUserMaterial(pattern, MakeUserMaterial(false, ThemeColorMode::SYSTEM));
        pattern->InitMenuColorPickerIfNeeded();
        EXPECT_FALSE(pattern->menuColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_FALSE(HasChildNode(titleBarNode, pickerNode));
        EXPECT_FALSE(pattern->menuColorPickerCtx_.isColorPickerDark.has_value());
        EXPECT_FALSE(pattern->menuColorPickerCtx_.isBackgroundDark);
    }

    // cycle 2: register -> luminance callback (dark) -> custom menu unregister (isDark changed -> animation)
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        SetUserMaterial(pattern, MakeUserMaterial(true, ThemeColorMode::SYSTEM));
        pattern->InitMenuColorPickerIfNeeded();
        EXPECT_TRUE(pattern->menuColorPickerCtx_.hasRegisterColorPicker);
        auto pickerNode = pattern->GetMenuColorPickerNode();
        ASSERT_NE(pickerNode, nullptr);
        EXPECT_TRUE(HasChildNode(titleBarNode, pickerNode));
        ASSERT_TRUE(static_cast<bool>(capturedCallback));
        capturedCallback(LUMINANCE_LOW);
        EXPECT_TRUE(pattern->menuColorPickerCtx_.isColorPickerDark.has_value());
        EXPECT_TRUE(pattern->menuColorPickerCtx_.isColorPickerDark.value());
        EXPECT_TRUE(pattern->menuColorPickerCtx_.isBackgroundDark);
        {
            ScopeLogLevel logGuard(LogLevel::WARN);
            capturedCallback(LUMINANCE_LOW);
        }
        EXPECT_TRUE(pattern->menuColorPickerCtx_.isBackgroundDark);
        navDest->UpdatePrevMenuIsCustom(true);
        {
            ScopeLogLevel logGuard(LogLevel::WARN);
            pattern->InitMenuColorPickerIfNeeded();
        }
        EXPECT_FALSE(pattern->menuColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_FALSE(HasChildNode(titleBarNode, pickerNode));
        EXPECT_FALSE(pattern->menuColorPickerCtx_.isBackgroundDark);
    }
}

/**
 * @tc.name: TitleBarBackBtnColorPickerLifecycleBattery001
 * @tc.desc: Battery for InitBackBtnAndTextColorPickerIfNeeded register/unregister lifecycle with
 *           captured luminance callback (back button and text area)
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarBackBtnColorPickerLifecycleBattery001, TestSize.Level1)
{
    ColorPickerCallback capturedCallback;
    auto navMgr = PipelineContext::GetCurrentContext()->GetNavigationManager();
    ASSERT_NE(navMgr, nullptr);
    navMgr->SetRegisterColorPickerCallback(
        [&capturedCallback](const RefPtr<FrameNode>&, int32_t, int32_t, int32_t, ColorPickerCallback&& callback) {
            capturedCallback = std::move(callback);
        });
    ScopeUiMaterialLevel levelGuard(UiMaterialLevel::EXQUISITE);
    ScopeUiMaterialTransparency transparencyGuard(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navBar = AttachNavBarParent(titleBarNode);
        ASSERT_NE(navBar, nullptr);
        pattern->InitBackBtnAndTextColorPickerIfNeeded();
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_EQ(pattern->GetBackBtnAndTextColorPickerNode(), nullptr);
    }

    // cycle 1: register (skip-log) -> registered re-call (early return) -> callback (dark) -> unregister with isDark changed
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        SetUserMaterial(pattern, MakeUserMaterial(true, ThemeColorMode::SYSTEM));
        {
            ScopeLogLevel logGuard(LogLevel::WARN);
            pattern->InitBackBtnAndTextColorPickerIfNeeded();
        }
        EXPECT_TRUE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
        auto pickerNode = pattern->GetBackBtnAndTextColorPickerNode();
        ASSERT_NE(pickerNode, nullptr);
        EXPECT_EQ(pickerNode->GetTag(), "backBtnAndTextColorPickerNode");
        EXPECT_TRUE(HasChildNode(titleBarNode, pickerNode));
        EXPECT_EQ(pattern->GetOrCreateBackBtnAndTextColorPickerNode(), pickerNode);
        // second call with color invert still enabled -> registered state keeps unchanged
        pattern->InitBackBtnAndTextColorPickerIfNeeded();
        EXPECT_TRUE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_TRUE(HasChildNode(titleBarNode, pickerNode));
        ASSERT_TRUE(static_cast<bool>(capturedCallback));
        capturedCallback(LUMINANCE_LOW);
        EXPECT_TRUE(pattern->backBtnAndTextColorPickerCtx_.isColorPickerDark.has_value());
        EXPECT_TRUE(pattern->backBtnAndTextColorPickerCtx_.isColorPickerDark.value());
        EXPECT_TRUE(pattern->backBtnAndTextColorPickerCtx_.isBackgroundDark);
        SetUserMaterial(pattern, MakeUserMaterial(false, ThemeColorMode::SYSTEM));
        pattern->InitBackBtnAndTextColorPickerIfNeeded();
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_FALSE(HasChildNode(titleBarNode, pickerNode));
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.isBackgroundDark);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        SetUserMaterial(pattern, MakeUserMaterial(true, ThemeColorMode::SYSTEM));
        {
            ScopeLogLevel logGuard(LogLevel::WARN);
            pattern->InitBackBtnAndTextColorPickerIfNeeded();
        }
        EXPECT_TRUE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
        auto pickerNode = pattern->GetBackBtnAndTextColorPickerNode();
        ASSERT_NE(pickerNode, nullptr);
        EXPECT_TRUE(HasChildNode(titleBarNode, pickerNode));
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.isBackgroundDark);
        SetUserMaterial(pattern, MakeUserMaterial(false, ThemeColorMode::SYSTEM));
        pattern->InitBackBtnAndTextColorPickerIfNeeded();
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_FALSE(HasChildNode(titleBarNode, pickerNode));
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.isBackgroundDark);
    }

    // cycle 2: re-register (print-log) -> callback twice (both log sides) -> unregister with isDark changed
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        SetUserMaterial(pattern, MakeUserMaterial(true, ThemeColorMode::SYSTEM));
        pattern->InitBackBtnAndTextColorPickerIfNeeded();
        EXPECT_TRUE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
        ASSERT_TRUE(static_cast<bool>(capturedCallback));
        capturedCallback(LUMINANCE_LOW);
        {
            ScopeLogLevel logGuard(LogLevel::WARN);
            capturedCallback(LUMINANCE_LOW);
        }
        EXPECT_TRUE(pattern->backBtnAndTextColorPickerCtx_.isBackgroundDark);
        {
            ScopeLogLevel logGuard(LogLevel::WARN);
            SetUserMaterial(pattern, MakeUserMaterial(false, ThemeColorMode::SYSTEM));
            pattern->InitBackBtnAndTextColorPickerIfNeeded();
        }
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.isBackgroundDark);
    }
}

/**
 * @tc.name: TitleBarNeedRegisterBackBtnBattery001
 * @tc.desc: Battery for NeedRegisterBackBtnAndTextColorPicker with custom title, NavBar and MINI mode
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarNeedRegisterBackBtnBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        navDest->UpdatePrevTitleIsCustom(true);
        EXPECT_TRUE(pattern->NeedRegisterBackBtnAndTextColorPicker());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navBar = AttachNavBarParent(titleBarNode);
        ASSERT_NE(navBar, nullptr);
        navBar->UpdatePrevTitleIsCustom(true);
        auto layoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(layoutProperty, nullptr);
        layoutProperty->UpdateTitleMode(NavigationTitleMode::FREE);
        EXPECT_FALSE(pattern->NeedRegisterBackBtnAndTextColorPicker());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navBar = AttachNavBarParent(titleBarNode);
        ASSERT_NE(navBar, nullptr);
        navBar->UpdatePrevTitleIsCustom(true);
        auto layoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(layoutProperty, nullptr);
        layoutProperty->UpdateTitleMode(NavigationTitleMode::MINI);
        EXPECT_TRUE(pattern->NeedRegisterBackBtnAndTextColorPicker());
    }
}

/**
 * @tc.name: TitleBarOnLuminanceUpdateBattery001
 * @tc.desc: Battery for OnLuminanceUpdate with mid luminance and preset picker context states
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarOnLuminanceUpdateBattery001, TestSize.Level1)
{
    ScopeUiMaterialLevel levelGuard(UiMaterialLevel::EXQUISITE);
    ScopeUiMaterialTransparency transparencyGuard(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        pattern->menuColorPickerCtx_.isColorPickerDark = true;
        pattern->menuColorPickerCtx_.isBackgroundDark = true;
        SetUserMaterial(pattern, MakeUserMaterial(true, ThemeColorMode::SYSTEM));
        pattern->OnLuminanceUpdate(TitleBarPattern::TitleBarAreaType::MENU, LUMINANCE_MID);
        EXPECT_TRUE(pattern->menuColorPickerCtx_.isColorPickerDark.has_value());
        EXPECT_TRUE(pattern->menuColorPickerCtx_.isColorPickerDark.value());
        EXPECT_TRUE(pattern->menuColorPickerCtx_.isBackgroundDark);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        SetUserMaterial(pattern, MakeUserMaterial(true, ThemeColorMode::SYSTEM));
        pattern->OnLuminanceUpdate(TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT, LUMINANCE_MID);
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.isColorPickerDark.has_value());
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.isBackgroundDark);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        pattern->menuColorPickerCtx_.isColorPickerDark = true;
        pattern->menuColorPickerCtx_.isBackgroundDark = false;
        SetUserMaterial(pattern, MakeUserMaterial(true, ThemeColorMode::SYSTEM));
        pattern->OnLuminanceUpdate(TitleBarPattern::TitleBarAreaType::MENU, LUMINANCE_MID);
        EXPECT_TRUE(pattern->menuColorPickerCtx_.isBackgroundDark);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        pattern->backBtnAndTextColorPickerCtx_.isColorPickerDark = true;
        pattern->backBtnAndTextColorPickerCtx_.isBackgroundDark = false;
        SetUserMaterial(pattern, MakeUserMaterial(true, ThemeColorMode::SYSTEM));
        ScopeLogLevel logGuard(LogLevel::WARN);
        pattern->OnLuminanceUpdate(TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT, LUMINANCE_MID);
        EXPECT_TRUE(pattern->backBtnAndTextColorPickerCtx_.isBackgroundDark);
    }
}

/**
 * @tc.name: TitleBarColorPickerNodeAndContextBattery001
 * @tc.desc: Battery for GetColorPickerContext default branch and UnregisterAllColorPickers
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarColorPickerNodeAndContextBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        EXPECT_EQ(pattern->GetColorPickerContext(TitleBarPattern::TitleBarAreaType::ALL), nullptr);
        EXPECT_NE(pattern->GetColorPickerContext(TitleBarPattern::TitleBarAreaType::MENU), nullptr);
        EXPECT_NE(pattern->GetColorPickerContext(TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT), nullptr);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        pattern->UnregisterAllColorPickers();
        EXPECT_FALSE(pattern->menuColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        ASSERT_NE(pattern->GetOrCreateMenuColorPickerNode(), nullptr);
        ASSERT_NE(pattern->GetOrCreateBackBtnAndTextColorPickerNode(), nullptr);
        pattern->menuColorPickerCtx_.hasRegisterColorPicker = true;
        pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker = true;
        pattern->menuColorPickerCtx_.isColorPickerDark = true;
        pattern->backBtnAndTextColorPickerCtx_.isColorPickerDark = true;
        pattern->UnregisterAllColorPickers();
        EXPECT_FALSE(pattern->menuColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.hasRegisterColorPicker);
        EXPECT_FALSE(pattern->menuColorPickerCtx_.isColorPickerDark.has_value());
        EXPECT_FALSE(pattern->backBtnAndTextColorPickerCtx_.isColorPickerDark.has_value());
    }
}

/**
 * @tc.name: TitleBarHandleColorInvertBattery001
 * @tc.desc: Battery for HandleColorInvert with MENU, BACK_BUTTON_AND_TEXT and ALL area types
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarHandleColorInvertBattery001, TestSize.Level1)
{
    ScopeApiVersion apiGuard(API_VERSION_ELEVEN);

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto menu = CreateFrameTagNode(V2::NAVIGATION_MENU_ETS_TAG);
        auto menuItem = CreateButtonTagNode(V2::MENU_ITEM_ETS_TAG);
        menu->AddChild(menuItem);
        titleBarNode->SetMenu(menu);
        SetUserMaterial(pattern, MakeUserMaterial(false, ThemeColorMode::SYSTEM));
        pattern->HandleColorInvert(TitleBarPattern::TitleBarAreaType::MENU);
        EXPECT_NE(pattern->GetTitleBarEffectNode(), nullptr);
        EXPECT_NE(menuItem->GetRenderContext()->GetSystemMaterial(), nullptr);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto [title, subTitle] = AttachTitleAndSubtitle(titleBarNode);
        auto backButton = AttachBackButton(titleBarNode, CreateSymbolIconNode());
        SetUserMaterial(pattern, MakeUserMaterial(false, ThemeColorMode::SYSTEM));
        pattern->HandleColorInvert(TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT);
        auto titleRender = title->GetRenderContext();
        auto subRender = subTitle->GetRenderContext();
        ASSERT_NE(titleRender, nullptr);
        ASSERT_NE(subRender, nullptr);
        ASSERT_TRUE(titleRender->GetForegroundColor().has_value());
        EXPECT_EQ(titleRender->GetForegroundColor().value(), THEME_TITLE_COLOR);
        ASSERT_TRUE(subRender->GetForegroundColor().has_value());
        EXPECT_EQ(subRender->GetForegroundColor().value(), THEME_SUB_TITLE_COLOR);
        EXPECT_NE(backButton->GetRenderContext()->GetSystemMaterial(), nullptr);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        SetUserMaterial(pattern, MakeUserMaterial(false, ThemeColorMode::SYSTEM));
        pattern->HandleColorInvert(TitleBarPattern::TitleBarAreaType::ALL);
        auto titleRender = title->GetRenderContext();
        ASSERT_NE(titleRender, nullptr);
        EXPECT_FALSE(titleRender->GetForegroundColor().has_value());
    }
}

/**
 * @tc.name: TitleBarUpdateTextColorByColorInvertBattery001
 * @tc.desc: Battery for UpdateTextColorByColorInvert with various title bar structures
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarUpdateTextColorByColorInvertBattery001, TestSize.Level1)
{
    ScopeApiVersion apiGuard(API_VERSION_ELEVEN);

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto [title, subTitle] = AttachTitleAndSubtitle(titleBarNode);
        pattern->UpdateTextColorByColorInvert();
        auto titleRender = title->GetRenderContext();
        auto subRender = subTitle->GetRenderContext();
        ASSERT_NE(titleRender, nullptr);
        ASSERT_NE(subRender, nullptr);
        ASSERT_TRUE(titleRender->GetForegroundColor().has_value());
        EXPECT_EQ(titleRender->GetForegroundColor().value(), THEME_TITLE_COLOR);
        ASSERT_TRUE(subRender->GetForegroundColor().has_value());
        EXPECT_EQ(subRender->GetForegroundColor().value(), THEME_SUB_TITLE_COLOR);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        navDest->UpdatePrevTitleIsCustom(true);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        pattern->UpdateTextColorByColorInvert();
        auto titleRender = title->GetRenderContext();
        ASSERT_NE(titleRender, nullptr);
        EXPECT_FALSE(titleRender->GetForegroundColor().has_value());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto subTitle = CreateTextTagNode();
        titleBarNode->SetSubtitle(subTitle);
        pattern->UpdateTextColorByColorInvert();
        auto subRender = subTitle->GetRenderContext();
        ASSERT_NE(subRender, nullptr);
        ASSERT_TRUE(subRender->GetForegroundColor().has_value());
        EXPECT_EQ(subRender->GetForegroundColor().value(), THEME_SUB_TITLE_COLOR);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        pattern->UpdateTextColorByColorInvert();
        auto titleRender = title->GetRenderContext();
        ASSERT_NE(titleRender, nullptr);
        ASSERT_TRUE(titleRender->GetForegroundColor().has_value());
        EXPECT_EQ(titleRender->GetForegroundColor().value(), THEME_TITLE_COLOR);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto [title, subTitle] = AttachTitleAndSubtitle(titleBarNode);
        ScopeThemeNull themeNullGuard;
        pattern->UpdateTextColorByColorInvert();
        auto titleRender = title->GetRenderContext();
        auto subRender = subTitle->GetRenderContext();
        ASSERT_NE(titleRender, nullptr);
        ASSERT_NE(subRender, nullptr);
        EXPECT_FALSE(titleRender->GetForegroundColor().has_value());
        EXPECT_FALSE(subRender->GetForegroundColor().has_value());
    }
}

/**
 * @tc.name: TitleBarResetMainTitlePropertyBattery001
 * @tc.desc: Battery for ResetMainTitleProperty with MINI hide back button and FREE preset members
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarResetMainTitlePropertyBattery001, TestSize.Level1)
{
    ScopeApiVersion apiGuard(API_VERSION_ELEVEN);

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto [title, subTitle] = AttachTitleAndSubtitle(titleBarNode);
        auto layoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(layoutProperty, nullptr);
        layoutProperty->UpdateHideBackButton(true);
        pattern->ResetMainTitleProperty(title, layoutProperty, NavigationTitleMode::MINI, true, false);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        ASSERT_TRUE(titleProp->GetFontSize().has_value());
        EXPECT_EQ(titleProp->GetFontSize().value(), THEME_TITLE_FONT_SIZE);
        ASSERT_TRUE(titleProp->GetAdaptMaxFontSize().has_value());
        EXPECT_EQ(titleProp->GetAdaptMaxFontSize().value(), THEME_TITLE_FONT_SIZE);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        auto layoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(layoutProperty, nullptr);
        layoutProperty->UpdateHideBackButton(false);
        pattern->ResetMainTitleProperty(title, layoutProperty, NavigationTitleMode::MINI, false, false);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        ASSERT_TRUE(titleProp->GetFontSize().has_value());
        EXPECT_EQ(titleProp->GetFontSize().value(), THEME_TITLE_FONT_SIZE_MIN);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto [title, subTitle] = AttachTitleAndSubtitle(titleBarNode);
        auto layoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(layoutProperty, nullptr);
        pattern->fontSize_ = THEME_PRESET_FONT_SIZE;
        pattern->opacity_ = THEME_SUB_OPACITY_PRESET;
        pattern->ResetMainTitleProperty(title, layoutProperty, NavigationTitleMode::FREE, true, false);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        ASSERT_TRUE(titleProp->GetFontSize().has_value());
        EXPECT_EQ(titleProp->GetFontSize().value(), THEME_PRESET_FONT_SIZE);
        ASSERT_TRUE(titleProp->GetAdaptMaxFontSize().has_value());
        EXPECT_EQ(titleProp->GetAdaptMaxFontSize().value(), THEME_PRESET_FONT_SIZE);
        auto subRender = subTitle->GetRenderContext();
        ASSERT_NE(subRender, nullptr);
        ASSERT_TRUE(subRender->GetOpacity().has_value());
        // opacity_ is std::optional<float> (title_bar_pattern.h:646); the double preset 0.6 is stored
        // as float and read back as double (0.60000002384185791), so compare with tolerance.
        EXPECT_NEAR(subRender->GetOpacity().value(), THEME_SUB_OPACITY_PRESET, 1e-6);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto [title, subTitle] = AttachTitleAndSubtitle(titleBarNode);
        auto layoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(layoutProperty, nullptr);
        pattern->fontSize_.reset();
        pattern->opacity_.reset();
        pattern->ResetMainTitleProperty(title, layoutProperty, NavigationTitleMode::FREE, true, false);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        ASSERT_TRUE(titleProp->GetFontSize().has_value());
        EXPECT_EQ(titleProp->GetFontSize().value(), THEME_TITLE_FONT_SIZE_BIG);
        auto subRender = subTitle->GetRenderContext();
        ASSERT_NE(subRender, nullptr);
        ASSERT_TRUE(subRender->GetOpacity().has_value());
        EXPECT_DOUBLE_EQ(subRender->GetOpacity().value(), 1.0);
    }
}

/**
 * @tc.name: TitleBarUpdateNavBarTitlePropertyBattery001
 * @tc.desc: Battery for UpdateNavBarTitleProperty with custom title and apply func
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarUpdateNavBarTitlePropertyBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navBar = AttachNavBarParent(titleBarNode);
        ASSERT_NE(navBar, nullptr);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        EXPECT_FALSE(titleProp->GetFontSize().has_value());
        EXPECT_TRUE(pattern->shouldResetMainTitleProperty_);
        pattern->UpdateNavBarTitleProperty(titleBarNode);
        EXPECT_FALSE(pattern->shouldResetMainTitleProperty_);
        EXPECT_TRUE(titleProp->GetFontSize().has_value());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navBar = AttachNavBarParent(titleBarNode);
        ASSERT_NE(navBar, nullptr);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        EXPECT_FALSE(titleProp->GetFontSize().has_value());
        pattern->shouldResetMainTitleProperty_ = false;
        pattern->options_.textOptions.mainTitleApplyFunc = [](const WeakPtr<FrameNode>& node) {};
        pattern->UpdateNavBarTitleProperty(titleBarNode);
        EXPECT_FALSE(pattern->shouldResetMainTitleProperty_);
        EXPECT_TRUE(titleProp->GetFontSize().has_value());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navBar = AttachNavBarParent(titleBarNode);
        ASSERT_NE(navBar, nullptr);
        navBar->UpdatePrevTitleIsCustom(true);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        pattern->UpdateNavBarTitleProperty(titleBarNode);
        EXPECT_TRUE(pattern->shouldResetMainTitleProperty_);
        EXPECT_FALSE(titleProp->GetFontSize().has_value());
    }
}

/**
 * @tc.name: TitleBarUpdateNavDesTitlePropertyBattery001
 * @tc.desc: Battery for UpdateNavDesTitleProperty with custom title and apply func
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarUpdateNavDesTitlePropertyBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        EXPECT_FALSE(titleProp->GetFontSize().has_value());
        EXPECT_TRUE(pattern->shouldResetMainTitleProperty_);
        pattern->UpdateNavDesTitleProperty(titleBarNode);
        EXPECT_FALSE(pattern->shouldResetMainTitleProperty_);
        EXPECT_TRUE(titleProp->GetAdaptMaxFontSize().has_value());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        EXPECT_FALSE(titleProp->GetFontSize().has_value());
        pattern->shouldResetMainTitleProperty_ = false;
        pattern->options_.textOptions.mainTitleApplyFunc = [](const WeakPtr<FrameNode>& node) {};
        pattern->UpdateNavDesTitleProperty(titleBarNode);
        EXPECT_FALSE(pattern->shouldResetMainTitleProperty_);
        EXPECT_TRUE(titleProp->GetAdaptMaxFontSize().has_value());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        navDest->UpdatePrevTitleIsCustom(true);
        auto title = CreateTextTagNode();
        titleBarNode->SetTitle(title);
        auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(titleProp, nullptr);
        pattern->UpdateNavDesTitleProperty(titleBarNode);
        EXPECT_TRUE(pattern->shouldResetMainTitleProperty_);
        EXPECT_FALSE(titleProp->GetAdaptMaxFontSize().has_value());
    }
}

/**
 * @tc.name: TitleBarMountSubTitleBattery001
 * @tc.desc: Battery for MountSubTitle with subtitle apply func set
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarMountSubTitleBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto subTitle = CreateTextTagNode();
        titleBarNode->SetSubtitle(subTitle);
        auto subProp = subTitle->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(subProp, nullptr);
        EXPECT_FALSE(subProp->GetFontSize().has_value());
        EXPECT_TRUE(pattern->shouldResetSubTitleProperty_);
        pattern->options_.textOptions.subTitleApplyFunc = [](const WeakPtr<FrameNode>& node) {};
        pattern->MountSubTitle(titleBarNode);
        EXPECT_FALSE(pattern->shouldResetSubTitleProperty_);
        EXPECT_TRUE(subProp->GetFontSize().has_value());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto subTitle = CreateTextTagNode();
        titleBarNode->SetSubtitle(subTitle);
        auto subProp = subTitle->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(subProp, nullptr);
        pattern->shouldResetSubTitleProperty_ = false;
        pattern->MountSubTitle(titleBarNode);
        EXPECT_FALSE(pattern->shouldResetSubTitleProperty_);
        EXPECT_FALSE(subProp->GetFontSize().has_value());
    }
}

/**
 * @tc.name: TitleBarApplyTitleModifierBattery001
 * @tc.desc: Battery for ApplyTitleModifier with backup/restore and modifier set branches
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarApplyTitleModifierBattery001, TestSize.Level1)
{
    auto noopFunc = [](const WeakPtr<FrameNode>& node) {};
    auto setMinFunc = [](const WeakPtr<FrameNode>& node) {
        auto textNode = node.Upgrade();
        CHECK_NULL_VOID(textNode);
        auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
        CHECK_NULL_VOID(textProp);
        textProp->UpdateAdaptMinFontSize(THEME_BACKUP_MIN_FONT_SIZE);
    };
    auto setMaxFunc = [](const WeakPtr<FrameNode>& node) {
        auto textNode = node.Upgrade();
        CHECK_NULL_VOID(textNode);
        auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
        CHECK_NULL_VOID(textProp);
        textProp->UpdateAdaptMaxFontSize(THEME_BACKUP_MAX_FONT_SIZE);
    };
    auto setFontSizeFunc = [](const WeakPtr<FrameNode>& node) {
        auto textNode = node.Upgrade();
        CHECK_NULL_VOID(textNode);
        auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
        CHECK_NULL_VOID(textProp);
        textProp->UpdateFontSize(THEME_BACKUP_FONT_SIZE);
    };

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto textNode = CreateTextTagNode();
        ASSERT_NE(textNode, nullptr);
        titleBarNode->SetTitle(textNode);
        auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textProp, nullptr);
        textProp->UpdateFontSize(THEME_BACKUP_FONT_SIZE);
        textProp->UpdateAdaptMinFontSize(THEME_BACKUP_MIN_FONT_SIZE);
        textProp->UpdateAdaptMaxFontSize(THEME_BACKUP_MAX_FONT_SIZE);
        pattern->ApplyTitleModifier(textNode, noopFunc, true);
        ASSERT_TRUE(textProp->GetFontSize().has_value());
        EXPECT_EQ(textProp->GetFontSize().value(), THEME_BACKUP_FONT_SIZE);
        ASSERT_TRUE(textProp->GetAdaptMinFontSize().has_value());
        EXPECT_EQ(textProp->GetAdaptMinFontSize().value(), THEME_BACKUP_MIN_FONT_SIZE);
        ASSERT_TRUE(textProp->GetAdaptMaxFontSize().has_value());
        EXPECT_EQ(textProp->GetAdaptMaxFontSize().value(), THEME_BACKUP_MAX_FONT_SIZE);
        EXPECT_FALSE(pattern->IsFontSizeSettedByDeveloper());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto textNode = CreateTextTagNode();
        ASSERT_NE(textNode, nullptr);
        titleBarNode->SetTitle(textNode);
        auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textProp, nullptr);
        pattern->ApplyTitleModifier(textNode, noopFunc, true);
        EXPECT_FALSE(textProp->GetFontSize().has_value());
        EXPECT_FALSE(textProp->GetAdaptMinFontSize().has_value());
        EXPECT_FALSE(textProp->GetAdaptMaxFontSize().has_value());
        EXPECT_FALSE(pattern->IsFontSizeSettedByDeveloper());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto textNode = CreateTextTagNode();
        ASSERT_NE(textNode, nullptr);
        titleBarNode->SetTitle(textNode);
        auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textProp, nullptr);
        pattern->ApplyTitleModifier(textNode, setMinFunc, true);
        ASSERT_TRUE(textProp->GetAdaptMinFontSize().has_value());
        EXPECT_EQ(textProp->GetAdaptMinFontSize().value(), THEME_BACKUP_MIN_FONT_SIZE);
        EXPECT_FALSE(textProp->GetFontSize().has_value());
        EXPECT_TRUE(pattern->IsFontSizeSettedByDeveloper());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto textNode = CreateTextTagNode();
        ASSERT_NE(textNode, nullptr);
        titleBarNode->SetTitle(textNode);
        auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textProp, nullptr);
        pattern->ApplyTitleModifier(textNode, setMaxFunc, true);
        ASSERT_TRUE(textProp->GetAdaptMaxFontSize().has_value());
        EXPECT_EQ(textProp->GetAdaptMaxFontSize().value(), THEME_BACKUP_MAX_FONT_SIZE);
        EXPECT_FALSE(textProp->GetAdaptMinFontSize().has_value());
        EXPECT_TRUE(pattern->IsFontSizeSettedByDeveloper());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto textNode = CreateTextTagNode();
        ASSERT_NE(textNode, nullptr);
        titleBarNode->SetTitle(textNode);
        EXPECT_FALSE(pattern->IsFontSizeSettedByDeveloper());
        {
            ScopeDebugEnabled debugGuard;
            pattern->ApplyTitleModifier(textNode, setFontSizeFunc, true);
        }
        auto textProp = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textProp, nullptr);
        ASSERT_TRUE(textProp->GetFontSize().has_value());
        EXPECT_EQ(textProp->GetFontSize().value(), THEME_BACKUP_FONT_SIZE);
        EXPECT_TRUE(pattern->IsFontSizeSettedByDeveloper());
    }
}

/**
 * @tc.name: TitleBarTextLayoutPropertyToStringBattery001
 * @tc.desc: Battery for DumpInfo/TextLayoutPropertyToString with all text properties set
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFiveNg, TitleBarTextLayoutPropertyToStringBattery001, TestSize.Level1)
{
    auto [titleBarNode, pattern] = CreateTitleBarHost();
    ASSERT_NE(pattern, nullptr);
    auto [title, subTitle] = AttachTitleAndSubtitle(titleBarNode);
    auto titleProp = title->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(titleProp, nullptr);
    titleProp->UpdateFontSize(THEME_BACKUP_FONT_SIZE);
    titleProp->UpdateAdaptMinFontSize(THEME_BACKUP_MIN_FONT_SIZE);
    titleProp->UpdateAdaptMaxFontSize(THEME_BACKUP_MAX_FONT_SIZE);
    titleProp->UpdateHeightAdaptivePolicy(TextHeightAdaptivePolicy::MIN_FONT_SIZE_FIRST);
    titleProp->UpdateTextColor(Color::RED);
    titleProp->UpdateFontWeight(FontWeight::BOLD);
    titleProp->UpdateTextShadow(std::vector<Shadow> { Shadow() });
    titleProp->UpdateMaxLines(3);
    DumpLog::GetInstance().description_.clear();

    pattern->DumpInfo();
    ASSERT_EQ(DumpLog::GetInstance().description_.size(), 2);
    const auto& mainDesc = DumpLog::GetInstance().description_[0];
    EXPECT_EQ(mainDesc.substr(0, 9), "MainTitle");
    EXPECT_EQ(mainDesc.find("NA"), std::string::npos);
    EXPECT_NE(mainDesc.find("FontSize: 30"), std::string::npos);
    EXPECT_NE(mainDesc.find("AdaptMinFontSize: 9"), std::string::npos);
    EXPECT_NE(mainDesc.find("AdaptMaxFontSize: 40"), std::string::npos);
    EXPECT_NE(mainDesc.find("TextHeightAdaptivePolicy"), std::string::npos);
    EXPECT_NE(mainDesc.find("TextColor"), std::string::npos);
    EXPECT_NE(mainDesc.find("fontWeight"), std::string::npos);
    EXPECT_NE(mainDesc.find("TextShadow: hasValue"), std::string::npos);
    EXPECT_NE(mainDesc.find("MaxLines: 3"), std::string::npos);
    const auto& subDesc = DumpLog::GetInstance().description_[1];
    EXPECT_EQ(subDesc.substr(0, 8), "SubTitle");
    EXPECT_NE(subDesc.find("NA"), std::string::npos);
    DumpLog::GetInstance().description_.clear();
}
} // namespace OHOS::Ace::NG
