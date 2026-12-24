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

#include "core/common/ace_application_info.h"
#include "core/common/agingadapation/aging_adapation_dialog_theme.h"
#include "core/common/agingadapation/aging_adapation_dialog_util.h"
#include "core/common/visual_effect/transparency_utils.h"
#include "core/components/common/properties/ui_material.h"
#include "core/components/dialog/dialog_theme.h"
#include "core/components/navigation_bar/navigation_bar_theme.h"
#include "core/components/theme/theme_constants.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/components_ng/event/long_press_event.h"
#include "core/components_ng/gestures/recognizers/long_press_recognizer.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/dialog/dialog_view.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/components_ng/pattern/navigation/bar_item_node.h"
#include "core/components_ng/pattern/navigation/bar_item_pattern.h"
#include "core/components_ng/pattern/navigation/nav_bar_node.h"
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/pattern/navigation/navdestination_layout_property_base.h"
#include "core/components_ng/pattern/navigation/navigation_title_util.h"
#include "core/components_ng/pattern/navigation/title_bar_node.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_group_node.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/token_theme/token_colors.h"
#include "core/components_ng/token_theme/token_theme.h"
#include "core/components_ng/token_theme/token_theme_storage.h"
#include "core/gestures/gesture_event.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr Color THEME_ICON_COLOR = Color(0xFF112233);
constexpr Color THEME_BACK_BUTTON_ICON_COLOR = Color(0xFF123456);
constexpr Color THEME_COMP_BG_COLOR = Color(0xFFDDEEFF);
constexpr double THEME_ALPHA_DISABLED = 0.4;
constexpr uint32_t THEME_BACK_SYMBOL_ID = 0x1234;
constexpr int32_t API_VERSION_TWELVE = 12;
constexpr uint32_t LUMA_BRIGHT = 250; // > LUMINANCE_THRESHOLD_HIGH(220) -> light background
constexpr double TEST_SCROLL_SCALE_MID = 0.5;
constexpr int32_t TEST_THEME_ID_BASE = 20000;
constexpr int32_t TEST_THEME_SCOPE_ID_BASE = 30000;
const Color TEST_LIGHT_BG_GRAY = Color(0xFFF5F5F5);
const Color TEST_DARK_BG_GRAY = Color(0xFF202020);
const Color TEST_LIGHT_BG_TERTIARY = Color(0xFFE7E7E7);
const Color TEST_DARK_BG_TERTIARY = Color(0xFF303030);
const Color TEST_LIGHT_FONT = Color(0xFF111111);
const Color TEST_DARK_FONT = Color(0xFFF2F2F2);
const Color TEST_LIGHT_ICON = Color(0xFF2A2A2A);
const Color TEST_DARK_ICON = Color(0xFFEAEAEA);
constexpr double TEST_COORD_OFFSET = 20.0f;

bool g_themeNullFlag = false;
bool g_themeScopeNullFlag = false;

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

// Forces a specific transparency level for a material level, so IsColorInvertEnabled()
// can reach the transparency comparison deterministically.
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

class ScopeUIMaterialState {
public:
    explicit ScopeUIMaterialState(const std::string& state)
    {
        backupState_ = AceApplicationInfo::GetInstance().GetUIMaterialState();
        AceApplicationInfo::GetInstance().SetUIMaterialState(state);
    }
    ~ScopeUIMaterialState()
    {
        AceApplicationInfo::GetInstance().SetUIMaterialState(backupState_);
    }

private:
    std::string backupState_;
};

class ScopeNeedSymbol {
public:
    explicit ScopeNeedSymbol(bool needSymbol)
    {
        backupNeedSymbol_ = g_isNeedSymbol;
        g_isNeedSymbol = needSymbol;
    }
    ~ScopeNeedSymbol()
    {
        g_isNeedSymbol = backupNeedSymbol_;
    }

private:
    bool backupNeedSymbol_ = true;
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

class ScopeThemeScopeNull {
public:
    ScopeThemeScopeNull()
    {
        backupFlag_ = g_themeScopeNullFlag;
        g_themeScopeNullFlag = true;
    }
    ~ScopeThemeScopeNull()
    {
        g_themeScopeNullFlag = backupFlag_;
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

class ScopedTitleBarTokenTheme {
public:
    explicit ScopedTitleBarTokenTheme(const RefPtr<TitleBarNode>& titleBarNode)
        : storage_(TokenThemeStorage::GetInstance()),
          backupColorMode_(MockContainer::GetMockColorMode()),
          themeId_(TEST_THEME_ID_BASE + ElementRegister::GetInstance()->MakeUniqueId()),
          themeScopeId_(TEST_THEME_SCOPE_ID_BASE + ElementRegister::GetInstance()->MakeUniqueId())
    {
        CHECK_NULL_VOID(titleBarNode);
        auto lightColors = AceType::MakeRefPtr<TokenColors>();
        lightColors->SetColors(CreateScrollEffectTokenColors(
            TEST_LIGHT_BG_GRAY, TEST_LIGHT_BG_TERTIARY, TEST_LIGHT_FONT, TEST_LIGHT_ICON));
        auto darkColors = AceType::MakeRefPtr<TokenColors>();
        darkColors->SetColors(
            CreateScrollEffectTokenColors(TEST_DARK_BG_GRAY, TEST_DARK_BG_TERTIARY, TEST_DARK_FONT, TEST_DARK_ICON));
        theme_ = AceType::MakeRefPtr<TokenTheme>(themeId_);
        theme_->SetColors(lightColors);
        theme_->SetDarkColors(darkColors);
        storage_->CacheSet(theme_);
        storage_->StoreThemeScope(themeScopeId_, themeId_);
        titleBarNode->SetThemeScopeId(themeScopeId_);
    }

    ~ScopedTitleBarTokenTheme()
    {
        storage_->RemoveThemeScope(themeScopeId_, true);
        MockContainer::SetMockColorMode(backupColorMode_);
    }

    void SetColorMode(ColorMode mode) const
    {
        CHECK_NULL_VOID(theme_);
        theme_->SetColorMode(mode);
        MockContainer::SetMockColorMode(mode);
    }

private:
    static std::vector<Color> CreateScrollEffectTokenColors(
        const Color& bgGray, const Color& bgTertiary, const Color& font, const Color& icon)
    {
        std::vector<Color> colors(TokenColors::TOTAL_NUMBER, Color::TRANSPARENT);
        colors[TokenColors::COMP_BACKGROUND_GRAY] = bgGray;
        colors[TokenColors::COMP_BACKGROUND_TERTIARY] = bgTertiary;
        colors[TokenColors::FONT_PRIMARY] = font;
        colors[TokenColors::ICON_PRIMARY] = icon;
        return colors;
    }

    TokenThemeStorage* storage_ = nullptr;
    ColorMode backupColorMode_ = ColorMode::COLOR_MODE_UNDEFINED;
    RefPtr<TokenTheme> theme_;
    int32_t themeId_ = 0;
    int32_t themeScopeId_ = 0;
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

RefPtr<FrameNode> CreateSymbolIconNode()
{
    return FrameNode::CreateFrameNode(
        V2::SYMBOL_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
}

RefPtr<FrameNode> CreateImageIconNode(const std::string& tag, bool isSvg, bool withSourceInfo)
{
    auto node = FrameNode::CreateFrameNode(
        tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ImagePattern>());
    if (withSourceInfo) {
        auto layoutProperty = node->GetLayoutProperty<ImageLayoutProperty>();
        if (layoutProperty) {
            ImageSourceInfo sourceInfo;
            sourceInfo.SetSrc(isSvg ? "test.svg" : "test.png");
            layoutProperty->UpdateImageSourceInfo(sourceInfo);
        }
    }
    return node;
}

RefPtr<FrameNode> CreateDialogFrameNode()
{
    auto contentNode = FrameNode::CreateFrameNode(V2::BLANK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    DialogProperties dialogProperties {
        .title = "Title",
        .content = "Content",
        .width = 300,
        .height = 200,
    };
    return DialogView::CreateDialogNode(dialogProperties, contentNode);
}

RefPtr<FrameNode> FindChildByTag(const RefPtr<FrameNode>& parent, const std::string& tag)
{
    for (const auto& child : parent->GetChildren()) {
        auto frameChild = AceType::DynamicCast<FrameNode>(child);
        if (frameChild && frameChild->GetTag() == tag) {
            return frameChild;
        }
    }
    return nullptr;
}

RefPtr<UiMaterial> MakeUserMaterial()
{
    auto material = AceType::MakeRefPtr<UiMaterial>();
    material->SetType(static_cast<int32_t>(MaterialType::IMMERSIVE));
    ImmersiveOptions options;
    options.style = UiMaterialStyle::ULTRA_THIN;
    options.colorInvert = false;
    options.userColorMode = ThemeColorMode::SYSTEM;
    material->SetImmersiveOptions(options);
    material->SetEmpty(false);
    return material;
}

// Immersive material with colorInvert on (system color mode), for back-symbol color tests.
RefPtr<UiMaterial> MakeColorInvertMaterial()
{
    auto material = MakeUserMaterial();
    auto options = material->GetImmersiveOptions();
    if (options) {
        options->colorInvert = true;
        material->SetImmersiveOptions(*options);
    }
    return material;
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

// Marks the title bar as belonging to a NavDestination so back-button mount paths treat it as NavDest.
RefPtr<TitleBarLayoutProperty> MarkNavDestTitleBar(const RefPtr<TitleBarNode>& host)
{
    auto layoutProperty = host->GetLayoutProperty<TitleBarLayoutProperty>();
    if (layoutProperty) {
        layoutProperty->UpdateTitleBarParentType(TitleBarParentType::NAV_DESTINATION);
    }
    return layoutProperty;
}

struct ScrollEffectTestContext {
    RefPtr<NavBarNode> navBarNode;
    RefPtr<TitleBarNode> titleBarNode;
    RefPtr<TitleBarPattern> titleBarPattern;
    RefPtr<FrameNode> maskNode;
    RefPtr<FrameNode> maskBlurNode;
};

ScrollEffectTestContext CreateScrollEffectTestContext(ScrollEffectType scrollEffectType)
{
    ScrollEffectTestContext context;
    context.navBarNode = NavBarNode::GetOrCreateNavBarNode(
        V2::NAVBAR_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    context.navBarNode->InitializePatternAndContext();
    auto host = CreateTitleBarHost();
    context.titleBarNode = host.node;
    context.titleBarPattern = host.pattern;
    if (!context.navBarNode || !context.titleBarNode || !context.titleBarPattern) {
        return context;
    }
    context.navBarNode->SetTitleBarNode(context.titleBarNode);
    context.navBarNode->AddChild(context.titleBarNode);
    context.titleBarPattern->options_.bgOptions.scrollEffectOptions = ScrollEffectOptions();
    context.titleBarPattern->options_.bgOptions.scrollEffectOptions->scrollEffectType = scrollEffectType;
    return context;
}

void InitScrollEffectForContext(ScrollEffectTestContext& context)
{
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.titleBarPattern->InitScrollEffectOptions();
    context.maskNode = context.titleBarPattern->GetTitleBarMaskNode();
    context.maskBlurNode = context.titleBarPattern->GetTitleBarMaskBlurNode();
    ASSERT_NE(context.maskNode, nullptr);
    ASSERT_NE(context.maskBlurNode, nullptr);
}
} // namespace

class TitleBarPatternTestFourNg : public testing::Test {
public:
    static RefPtr<NavigationBarTheme> navigationBarTheme_;
    static RefPtr<AgingAdapationDialogTheme> agingDialogTheme_;
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

RefPtr<NavigationBarTheme> TitleBarPatternTestFourNg::navigationBarTheme_ = nullptr;
RefPtr<AgingAdapationDialogTheme> TitleBarPatternTestFourNg::agingDialogTheme_ = nullptr;

void TitleBarPatternTestFourNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->pipelineContext_ = PipelineBase::GetCurrentContext();

    navigationBarTheme_ = AceType::MakeRefPtr<NavigationBarTheme>();
    navigationBarTheme_->iconColor_ = THEME_ICON_COLOR;
    navigationBarTheme_->backButtonIconColor_ = THEME_BACK_BUTTON_ICON_COLOR;
    navigationBarTheme_->alphaDisabled_ = THEME_ALPHA_DISABLED;
    navigationBarTheme_->backSymbolId_ = THEME_BACK_SYMBOL_ID;
    navigationBarTheme_->iconWidth_ = Dimension(24, DimensionUnit::VP);
    navigationBarTheme_->compBackgroundColor_ = THEME_COMP_BG_COLOR;
    navigationBarTheme_->navigationBack_ = "GoBack";

    // AgingAdapationDialogTheme default ctor leaves bigFontSizeScale_ uninitialized
    // (aging_adapation_dialog_theme.h:184); zero it so HandleMenuLongPress early-exit
    // (title_bar_pattern.cpp:3627 LessNotEqual(scale, bigScale)) is deterministic.
    agingDialogTheme_ = AceType::MakeRefPtr<AgingAdapationDialogTheme>();
    agingDialogTheme_->bigFontSizeScale_ = 0.0;
    agingDialogTheme_->largeFontSizeScale_ = 0.0;
    agingDialogTheme_->maxFontSizeScale_ = 0.0;

    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (g_themeNullFlag) {
                return nullptr;
            }
            if (type == NavigationBarTheme::TypeId()) {
                return navigationBarTheme_;
            }
            if (type == AgingAdapationDialogTheme::TypeId()) {
                return agingDialogTheme_;
            }
            if (type == DialogTheme::TypeId()) {
                return AceType::MakeRefPtr<DialogTheme>();
            }
            return AceType::MakeRefPtr<NavigationBarTheme>();
        });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
            if (g_themeNullFlag || g_themeScopeNullFlag) {
                return nullptr;
            }
            if (type == NavigationBarTheme::TypeId()) {
                return navigationBarTheme_;
            }
            if (type == AgingAdapationDialogTheme::TypeId()) {
                return agingDialogTheme_;
            }
            if (type == DialogTheme::TypeId()) {
                return AceType::MakeRefPtr<DialogTheme>();
            }
            return AceType::MakeRefPtr<NavigationBarTheme>();
        });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void TitleBarPatternTestFourNg::TearDownTestSuite()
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
 * @tc.name: TitleBarMountBackButtonNavDestBattery001
 * @tc.desc: Battery for MountBackButton NavDestination chain and CreateDefaultBackButton paths
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarMountBackButtonNavDestBattery001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetFontScale(1.0f);

    {
        ScopeApiVersion apiGuard(API_VERSION_TWELVE);
        ScopeNeedSymbol needSymbolGuard(false);
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, false);
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        MarkNavDestTitleBar(titleBarNode);

        pattern->OnModifyDone();
        auto iconLayoutProperty = iconNode->GetLayoutProperty<ImageLayoutProperty>();
        ASSERT_NE(iconLayoutProperty, nullptr);
        auto sourceInfo = iconLayoutProperty->GetImageSourceInfo();
        ASSERT_TRUE(sourceInfo.has_value());
        EXPECT_EQ(sourceInfo->GetResourceId(), navigationBarTheme_->GetBackResourceId());
        ASSERT_TRUE(sourceInfo->GetFillColor().has_value());
        EXPECT_EQ(sourceInfo->GetFillColor().value(), THEME_BACK_BUTTON_ICON_COLOR);
    }

    {
        ScopeApiVersion apiGuard(API_VERSION_TWELVE);
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, false);
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        MarkNavDestTitleBar(titleBarNode);

        pattern->OnModifyDone();
        auto symbolNode = FindChildByTag(backButton, V2::SYMBOL_ETS_TAG);
        ASSERT_NE(symbolNode, nullptr);
        auto symbolProperty = symbolNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(symbolProperty, nullptr);
        ASSERT_TRUE(symbolProperty->GetSymbolSourceInfo().has_value());
        EXPECT_EQ(symbolProperty->GetSymbolSourceInfo().value().GetUnicode(), THEME_BACK_SYMBOL_ID);
        auto colorList = symbolProperty->GetSymbolColorList();
        ASSERT_TRUE(colorList.has_value());
        EXPECT_EQ(colorList.value()[0], THEME_ICON_COLOR);
    }

    {
        bool symbolApplied = false;
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto iconNode = CreateImageIconNode("custom_icon", true, false);
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        auto titleBarLayoutProperty = MarkNavDestTitleBar(titleBarNode);
        titleBarLayoutProperty->SetBackIconSymbol(
            [&symbolApplied](const WeakPtr<FrameNode>& node) { symbolApplied = true; });

        pattern->OnModifyDone();
        EXPECT_TRUE(symbolApplied);
        auto symbolNode = FindChildByTag(backButton, V2::SYMBOL_ETS_TAG);
        ASSERT_NE(symbolNode, nullptr);
        auto symbolProperty = symbolNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(symbolProperty, nullptr);
        auto colorList = symbolProperty->GetSymbolColorList();
        ASSERT_TRUE(colorList.has_value());
        EXPECT_EQ(colorList.value()[0], THEME_ICON_COLOR);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, true);
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        auto titleBarLayoutProperty = MarkNavDestTitleBar(titleBarNode);
        titleBarLayoutProperty->UpdateIsValidImage(true);
        // UpdateImageBackButton bails out at CHECK_NULL_VOID(HasImageSource()) (title_bar_pattern.cpp:556)
        // unless the layout property carries an image source.
        ImageSourceInfo userImageSource;
        userImageSource.SetSrc("back.svg");
        titleBarLayoutProperty->UpdateImageSource(userImageSource);

        pattern->OnModifyDone();
        auto imageNode = FindChildByTag(backButton, V2::BACK_BUTTON_IMAGE_ETS_TAG);
        ASSERT_NE(imageNode, nullptr);
        auto imageLayoutProperty = imageNode->GetLayoutProperty<ImageLayoutProperty>();
        ASSERT_NE(imageLayoutProperty, nullptr);
        auto sourceInfo = imageLayoutProperty->GetImageSourceInfo();
        ASSERT_TRUE(sourceInfo.has_value());
        ASSERT_TRUE(sourceInfo->GetFillColor().has_value());
        EXPECT_EQ(sourceInfo->GetFillColor().value(), THEME_ICON_COLOR);
    }

    {
        ScopeNeedSymbol needSymbolGuard(false);
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, true);
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        MarkNavDestTitleBar(titleBarNode);

        pattern->OnModifyDone();
        auto paintProperty = iconNode->GetPaintProperty<ImageRenderProperty>();
        ASSERT_NE(paintProperty, nullptr);
        ASSERT_TRUE(paintProperty->GetSvgFillColor().has_value());
        EXPECT_EQ(paintProperty->GetSvgFillColor().value(), THEME_BACK_BUTTON_ICON_COLOR);
    }

    {
        ScopeNeedSymbol needSymbolGuard(false);
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto eventHub = navDest->GetEventHub<EventHub>();
        ASSERT_NE(eventHub, nullptr);
        eventHub->SetEnabled(false);
        auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, true);
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        MarkNavDestTitleBar(titleBarNode);

        pattern->OnModifyDone();
        auto paintProperty = iconNode->GetPaintProperty<ImageRenderProperty>();
        ASSERT_NE(paintProperty, nullptr);
        ASSERT_TRUE(paintProperty->GetSvgFillColor().has_value());
        EXPECT_EQ(paintProperty->GetSvgFillColor().value(),
            THEME_BACK_BUTTON_ICON_COLOR.BlendOpacity(THEME_ALPHA_DISABLED));
    }

    {
        ScopeNeedSymbol needSymbolGuard(false);
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, true);
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        auto titleBarLayoutProperty = MarkNavDestTitleBar(titleBarNode);
        titleBarLayoutProperty->UpdateNoPixMap(true);

        pattern->OnModifyDone();
        auto paintProperty = iconNode->GetPaintProperty<ImageRenderProperty>();
        ASSERT_NE(paintProperty, nullptr);
        EXPECT_FALSE(paintProperty->GetSvgFillColor().has_value());
    }
}

/**
 * @tc.name: TitleBarUpdateSymbolBackButtonBattery001
 * @tc.desc: Battery for UpdateSymbolBackButton symbol, image and default icon paths
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarUpdateSymbolBackButtonBattery001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetFontScale(1.0f);

    {
        bool symbolApplied = false;
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto iconNode = CreateSymbolIconNode();
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(titleBarLayoutProperty, nullptr);
        titleBarLayoutProperty->SetBackIconSymbol(
            [&symbolApplied](const WeakPtr<FrameNode>& node) { symbolApplied = true; });

        ScopeThemeScopeNull themeScopeNullGuard;
        pattern->OnModifyDone();
        EXPECT_TRUE(symbolApplied);
        auto symbolProperty = iconNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(symbolProperty, nullptr);
        EXPECT_FALSE(symbolProperty->GetSymbolColorList().has_value());
        EXPECT_EQ(symbolProperty->GetMeasureType(), MeasureType::MATCH_PARENT);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto iconNode = CreateSymbolIconNode();
        auto backButton = AttachBackButton(titleBarNode, iconNode);

        ScopeThemeScopeNull themeScopeNullGuard;
        pattern->OnModifyDone();
        auto symbolProperty = iconNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(symbolProperty, nullptr);
        EXPECT_FALSE(symbolProperty->GetSymbolSourceInfo().has_value());
        EXPECT_FALSE(symbolProperty->GetSymbolColorList().has_value());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto iconNode = CreateSymbolIconNode();
        auto backButton = AttachBackButton(titleBarNode, iconNode);

        pattern->OnModifyDone();
        auto symbolProperty = iconNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(symbolProperty, nullptr);
        ASSERT_TRUE(symbolProperty->GetSymbolSourceInfo().has_value());
        EXPECT_EQ(symbolProperty->GetSymbolSourceInfo().value().GetUnicode(), THEME_BACK_SYMBOL_ID);
        auto colorList = symbolProperty->GetSymbolColorList();
        ASSERT_TRUE(colorList.has_value());
        EXPECT_EQ(colorList.value()[0], THEME_BACK_BUTTON_ICON_COLOR);
        ASSERT_TRUE(symbolProperty->GetFontSize().has_value());
        EXPECT_EQ(symbolProperty->GetFontSize().value(), navigationBarTheme_->GetIconWidth());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto iconNode = CreateSymbolIconNode();
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(titleBarLayoutProperty, nullptr);
        titleBarLayoutProperty->UpdateIsValidImage(true);
        ImageSourceInfo sourceInfo;
        sourceInfo.SetSrc("back.svg");
        titleBarLayoutProperty->UpdateImageSource(sourceInfo);

        pattern->OnModifyDone();
        auto imageNode = FindChildByTag(backButton, V2::BACK_BUTTON_IMAGE_ETS_TAG);
        ASSERT_NE(imageNode, nullptr);
        auto imageLayoutProperty = imageNode->GetLayoutProperty<ImageLayoutProperty>();
        ASSERT_NE(imageLayoutProperty, nullptr);
        auto appliedSource = imageLayoutProperty->GetImageSourceInfo();
        ASSERT_TRUE(appliedSource.has_value());
        ASSERT_TRUE(appliedSource->GetFillColor().has_value());
        EXPECT_EQ(appliedSource->GetFillColor().value(), THEME_ICON_COLOR);
    }
}

/**
 * @tc.name: TitleBarColorInvertSymbolColor001
 * @tc.desc: With colorInvert enabled, UpdateSymbolBackButton (OnModifyDone chain) must not
 *           overwrite the invert-owned back symbol color with the theme color
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarColorInvertSymbolColor001, TestSize.Level1)
{
    ScopeUiMaterialLevel materialGuard(UiMaterialLevel::EXQUISITE);
    ScopeUiMaterialTransparency transparencyGuard(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetFontScale(1.0f);

    auto [titleBarNode, pattern] = CreateTitleBarHost();
    ASSERT_NE(pattern, nullptr);
    auto navDest = AttachNavDestParent(titleBarNode);
    ASSERT_NE(navDest, nullptr);
    auto iconNode = CreateSymbolIconNode();
    auto backButton = AttachBackButton(titleBarNode, iconNode);
    MarkNavDestTitleBar(titleBarNode);

    pattern->options_.material = MakeColorInvertMaterial();
    pattern->options_.bgOptions.blurStyleOption = BlurStyleOption {};
    ASSERT_TRUE(pattern->IsColorInvertEnabled());

    pipeline->colorMode_ = ColorMode::LIGHT;
    const auto& area = TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT;
    pattern->OnLuminanceUpdate(area, LUMA_BRIGHT);
    pattern->HandleColorInvert(area);
    TitleBarPattern::IconColorParam expectParam;
    ASSERT_TRUE(pattern->GetColorParamWithColorInvertSupported(expectParam, area));

    auto symbolProperty = iconNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(symbolProperty, nullptr);
    auto stableColors = symbolProperty->GetSymbolColorList();
    ASSERT_TRUE(stableColors.has_value());
    ASSERT_EQ(stableColors->size(), 1u);
    EXPECT_EQ(stableColors->at(0), expectParam.iconColor);
    EXPECT_NE(stableColors->at(0), THEME_BACK_BUTTON_ICON_COLOR);

    // First OnModifyDone: the back button is newly attached (lastBackButtonNodeId_
    // changes) and the effect flags are set, so the invert color is re-applied after
    // MountBackButton. A second pass must keep the invert-owned color without relying on
    // that first-attach refresh.
    pattern->OnModifyDone();
    pattern->OnModifyDone();
    auto afterColors = symbolProperty->GetSymbolColorList();
    ASSERT_TRUE(afterColors.has_value());
    ASSERT_EQ(afterColors->size(), 1u);
    EXPECT_EQ(afterColors->at(0), stableColors->at(0))
        << "invert-owned symbol color was overwritten by UpdateSymbolBackButton";
    EXPECT_NE(afterColors->at(0), THEME_BACK_BUTTON_ICON_COLOR)
        << "symbol color fell back to theme color";
}

/**
 * @tc.name: TitleBarColorInvertSymbolColor002
 * @tc.desc: With colorInvert enabled and a fixed background (no luminance change), the
 *           back symbol color must NOT change across repeated system dark/light switches
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarColorInvertSymbolColor002, TestSize.Level1)
{
    ScopeUiMaterialLevel materialGuard(UiMaterialLevel::EXQUISITE);
    ScopeUiMaterialTransparency transparencyGuard(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetFontScale(1.0f);

    auto [titleBarNode, pattern] = CreateTitleBarHost();
    ASSERT_NE(pattern, nullptr);
    auto navDest = AttachNavDestParent(titleBarNode);
    ASSERT_NE(navDest, nullptr);
    auto iconNode = CreateSymbolIconNode();
    auto backButton = AttachBackButton(titleBarNode, iconNode);
    MarkNavDestTitleBar(titleBarNode);

    pattern->options_.material = MakeColorInvertMaterial();
    pattern->options_.bgOptions.blurStyleOption = BlurStyleOption {};
    ASSERT_TRUE(pattern->IsColorInvertEnabled());

    pipeline->colorMode_ = ColorMode::LIGHT;
    const auto& area = TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT;
    pattern->OnLuminanceUpdate(area, LUMA_BRIGHT);
    pattern->HandleColorInvert(area);
    TitleBarPattern::IconColorParam expectParam;
    ASSERT_TRUE(pattern->GetColorParamWithColorInvertSupported(expectParam, area));

    auto symbolProperty = iconNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(symbolProperty, nullptr);
    auto stableColors = symbolProperty->GetSymbolColorList();
    ASSERT_TRUE(stableColors.has_value());
    ASSERT_EQ(stableColors->size(), 1u);
    EXPECT_EQ(stableColors->at(0), expectParam.iconColor);
    EXPECT_NE(stableColors->at(0), THEME_BACK_BUTTON_ICON_COLOR);

    // Repeated system dark/light switches with the background unchanged: the color
    // picker result still says light, so the symbol color must stay unchanged through
    // both the color-mode-change pass and the subsequent OnModifyDone passes.
    for (int32_t round = 0; round < 3; ++round) {
        pipeline->colorMode_ = ColorMode::DARK;
        pattern->OnColorConfigurationUpdate();
        pattern->OnModifyDone();
        auto darkColors = symbolProperty->GetSymbolColorList();
        ASSERT_TRUE(darkColors.has_value());
        ASSERT_EQ(darkColors->size(), 1u);
        EXPECT_EQ(darkColors->at(0), stableColors->at(0))
            << "symbol color changed on dark switch with fixed background at round " << round;
        EXPECT_NE(darkColors->at(0), THEME_BACK_BUTTON_ICON_COLOR)
            << "symbol color fell back to theme color on dark switch at round " << round;

        pipeline->colorMode_ = ColorMode::LIGHT;
        pattern->OnColorConfigurationUpdate();
        pattern->OnModifyDone();
        auto lightColors = symbolProperty->GetSymbolColorList();
        ASSERT_TRUE(lightColors.has_value());
        ASSERT_EQ(lightColors->size(), 1u);
        EXPECT_EQ(lightColors->at(0), stableColors->at(0))
            << "symbol color changed on light switch with fixed background at round " << round;
        EXPECT_NE(lightColors->at(0), THEME_BACK_BUTTON_ICON_COLOR)
            << "symbol color fell back to theme color on light switch at round " << round;
    }
}

/**
 * @tc.name: TitleBarColorInvertImageColor001
 * @tc.desc: With colorInvert enabled, HandleDefaultIconForNavDestination (OnModifyDone
 *           chain) must not overwrite the invert-owned back image fill color
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarColorInvertImageColor001, TestSize.Level1)
{
    ScopeNeedSymbol needSymbolGuard(false);
    ScopeUiMaterialLevel materialGuard(UiMaterialLevel::EXQUISITE);
    ScopeUiMaterialTransparency transparencyGuard(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetFontScale(1.0f);

    auto [titleBarNode, pattern] = CreateTitleBarHost();
    ASSERT_NE(pattern, nullptr);
    auto navDest = AttachNavDestParent(titleBarNode);
    ASSERT_NE(navDest, nullptr);
    auto iconNode = CreateImageIconNode(V2::BACK_BUTTON_IMAGE_ETS_TAG, true, true);
    auto backButton = AttachBackButton(titleBarNode, iconNode);
    MarkNavDestTitleBar(titleBarNode);

    pattern->options_.material = MakeColorInvertMaterial();
    pattern->options_.bgOptions.blurStyleOption = BlurStyleOption {};
    ASSERT_TRUE(pattern->IsColorInvertEnabled());

    pipeline->colorMode_ = ColorMode::LIGHT;
    const auto& area = TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT;
    pattern->OnLuminanceUpdate(area, LUMA_BRIGHT);
    pattern->HandleColorInvert(area);
    TitleBarPattern::IconColorParam expectParam;
    ASSERT_TRUE(pattern->GetColorParamWithColorInvertSupported(expectParam, area));

    auto paintProperty = iconNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto stableFill = paintProperty->GetSvgFillColor();
    ASSERT_TRUE(stableFill.has_value());
    EXPECT_EQ(stableFill.value(), expectParam.iconColor);
    EXPECT_NE(stableFill.value(), THEME_BACK_BUTTON_ICON_COLOR);

    // First OnModifyDone: the back button is newly attached (lastBackButtonNodeId_
    // changes) and the effect flags are set, so the invert color is re-applied after
    // MountBackButton. A second pass must keep the invert-owned fill without relying
    // on that first-attach refresh.
    pattern->OnModifyDone();
    pattern->OnModifyDone();
    auto afterFill = paintProperty->GetSvgFillColor();
    ASSERT_TRUE(afterFill.has_value());
    EXPECT_EQ(afterFill.value(), stableFill.value())
        << "invert-owned image fill color was overwritten by HandleDefaultIconForNavDestination";
    EXPECT_NE(afterFill.value(), THEME_BACK_BUTTON_ICON_COLOR)
        << "image fill color fell back to theme color";
}

/**
 * @tc.name: TitleBarColorInvertImageColor002
 * @tc.desc: With colorInvert enabled and a fixed background (no luminance change), the
 *           back image fill color must NOT change across repeated system dark/light switches
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarColorInvertImageColor002, TestSize.Level1)
{
    ScopeNeedSymbol needSymbolGuard(false);
    ScopeUiMaterialLevel materialGuard(UiMaterialLevel::EXQUISITE);
    ScopeUiMaterialTransparency transparencyGuard(UiMaterialLevel::EXQUISITE, UiMaterialTransparency::THIN);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetFontScale(1.0f);

    auto [titleBarNode, pattern] = CreateTitleBarHost();
    ASSERT_NE(pattern, nullptr);
    auto navDest = AttachNavDestParent(titleBarNode);
    ASSERT_NE(navDest, nullptr);
    auto iconNode = CreateImageIconNode(V2::BACK_BUTTON_IMAGE_ETS_TAG, true, true);
    auto backButton = AttachBackButton(titleBarNode, iconNode);
    MarkNavDestTitleBar(titleBarNode);

    pattern->options_.material = MakeColorInvertMaterial();
    pattern->options_.bgOptions.blurStyleOption = BlurStyleOption {};
    ASSERT_TRUE(pattern->IsColorInvertEnabled());

    pipeline->colorMode_ = ColorMode::LIGHT;
    const auto& area = TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT;
    pattern->OnLuminanceUpdate(area, LUMA_BRIGHT);
    pattern->HandleColorInvert(area);
    TitleBarPattern::IconColorParam expectParam;
    ASSERT_TRUE(pattern->GetColorParamWithColorInvertSupported(expectParam, area));

    auto paintProperty = iconNode->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto stableFill = paintProperty->GetSvgFillColor();
    ASSERT_TRUE(stableFill.has_value());
    EXPECT_EQ(stableFill.value(), expectParam.iconColor);
    EXPECT_NE(stableFill.value(), THEME_BACK_BUTTON_ICON_COLOR);

    // Repeated system dark/light switches with the background unchanged: the color
    // picker result still says light, so the image fill color must stay unchanged
    // through both the color-mode-change pass and the subsequent OnModifyDone passes.
    for (int32_t round = 0; round < 3; ++round) {
        pipeline->colorMode_ = ColorMode::DARK;
        pattern->OnColorConfigurationUpdate();
        pattern->OnModifyDone();
        auto darkFill = paintProperty->GetSvgFillColor();
        ASSERT_TRUE(darkFill.has_value());
        EXPECT_EQ(darkFill.value(), stableFill.value())
            << "image fill color changed on dark switch with fixed background at round " << round;
        EXPECT_NE(darkFill.value(), THEME_BACK_BUTTON_ICON_COLOR)
            << "image fill color fell back to theme color on dark switch at round " << round;

        pipeline->colorMode_ = ColorMode::LIGHT;
        pattern->OnColorConfigurationUpdate();
        pattern->OnModifyDone();
        auto lightFill = paintProperty->GetSvgFillColor();
        ASSERT_TRUE(lightFill.has_value());
        EXPECT_EQ(lightFill.value(), stableFill.value())
            << "image fill color changed on light switch with fixed background at round " << round;
        EXPECT_NE(lightFill.value(), THEME_BACK_BUTTON_ICON_COLOR)
            << "image fill color fell back to theme color on light switch at round " << round;
    }
}

/**
 * @tc.name: TitleBarHandleLongPressDialogBattery001
 * @tc.desc: Battery for HandleLongPress dialog close and image source routing paths
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarHandleLongPressDialogBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto backButton = CreateButtonTagNode(V2::BACK_BUTTON_ETS_TAG);
        titleBarNode->SetBackButton(backButton);
        pattern->SetBackButtonDialogNode(CreateDialogFrameNode());
        ASSERT_NE(pattern->GetBackButtonDialogNode(), nullptr);

        pattern->HandleLongPress(backButton);
        // BackButton without icon child returns at CHECK_NULL_VOID(backButtonIconNode)
        // (title_bar_pattern.cpp:3444-3445), so no new dialog is opened.
        EXPECT_EQ(pattern->GetBackButtonDialogNode(), nullptr);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, true);
        auto backButton = AttachBackButton(titleBarNode, iconNode);
        auto oldDialog = CreateDialogFrameNode();
        pattern->SetBackButtonDialogNode(oldDialog);
        ASSERT_NE(pattern->GetBackButtonDialogNode(), nullptr);

        pattern->HandleLongPress(backButton);
        // HandleLongPress closes the existing dialog (3440-3442) then re-opens a new one
        // via ShowLongPressDialog (title_bar_pattern.cpp:3459).
        auto newDialog = pattern->GetBackButtonDialogNode();
        ASSERT_NE(newDialog, nullptr);
        EXPECT_NE(newDialog, oldDialog);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, false);
        auto backButton = AttachBackButton(titleBarNode, iconNode);

        pattern->HandleLongPress(backButton);
        // Icon without image source info falls into the warning branch (3455:0) and the dialog is
        // still created through the text-node path (aging_adapation_dialog_util.cpp:73-74).
        ASSERT_NE(pattern->GetBackButtonDialogNode(), nullptr);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto iconNode = CreateImageIconNode("custom_icon", true, true);
        auto backButton = AttachBackButton(titleBarNode, iconNode);

        pattern->HandleLongPress(backButton);
        // Valid image source takes the else branch (3456-3458) and the dialog is created with
        // the image node (aging_adapation_dialog_util.cpp:39-71).
        ASSERT_NE(pattern->GetBackButtonDialogNode(), nullptr);
    }
}

/**
 * @tc.name: TitleBarBackButtonLongPressCallback001
 * @tc.desc: Test long press callbacks registered by InitBackButtonLongPressEvent
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarBackButtonLongPressCallback001, TestSize.Level1)
{
    auto [titleBarNode, pattern] = CreateTitleBarHost();
    ASSERT_NE(pattern, nullptr);
    auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, true);
    auto backButton = AttachBackButton(titleBarNode, iconNode);
    auto oldCallbackDialog = CreateDialogFrameNode();
    pattern->SetBackButtonDialogNode(oldCallbackDialog);
    ASSERT_NE(pattern->GetBackButtonDialogNode(), nullptr);

    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetFontScale(AgingAdapationDialogUtil::GetDialogBigFontSizeScale() + 1.0f);
    pattern->InitBackButtonLongPressEvent(backButton);

    auto gestureHub = backButton->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    ASSERT_NE(pattern->longPressEvent_, nullptr);
    GestureEvent info;
    // The long press callback runs HandleLongPress: the pre-set dialog is closed
    // (title_bar_pattern.cpp:3440-3442) and a new one is opened (3459).
    (*pattern->longPressEvent_)(info);
    auto reopenedDialog = pattern->GetBackButtonDialogNode();
    ASSERT_NE(reopenedDialog, nullptr);
    EXPECT_NE(reopenedDialog, oldCallbackDialog);

    pattern->SetBackButtonDialogNode(CreateDialogFrameNode());
    ASSERT_NE(pattern->GetBackButtonDialogNode(), nullptr);
    auto recognizer = gestureHub->GetLongPressRecognizer();
    ASSERT_NE(recognizer, nullptr);
    ASSERT_TRUE(recognizer->onActionEnd_);
    (*recognizer->onActionEnd_)(info);
    EXPECT_EQ(pattern->GetBackButtonDialogNode(), nullptr);
    pipeline->SetFontScale(1.0f);
}

/**
 * @tc.name: TitleBarHandleMenuLongPressBigScale001
 * @tc.desc: Test HandleMenuLongPress with big font scale and located menu item
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarHandleMenuLongPressBigScale001, TestSize.Level1)
{
    auto [titleBarNode, pattern] = CreateTitleBarHost();
    ASSERT_NE(pattern, nullptr);
    auto menu = CreateFrameTagNode(V2::NAVIGATION_MENU_ETS_TAG);
    auto menuItem = CreateButtonTagNode(V2::MENU_ITEM_ETS_TAG);
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(V2::BAR_ITEM_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    ASSERT_NE(barItemNode, nullptr);
    menuItem->AddChild(barItemNode);
    menuItem->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 100.0f));
    menuItem->SetActive(true);
    menu->AddChild(menuItem);
    titleBarNode->SetMenu(menu);
    std::vector<NG::BarItem> menuItems;
    NG::BarItem item;
    item.text = "item1";
    item.icon = "icon1";
    menuItems.push_back(item);

    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    // GetFontScaleFromEnv reads PipelineBase::fontScale_ (mock_pipeline_context.cpp:2000);
    // MockPipelineContext::fontScale_ shadows the base member, so the scale must be set
    // through SetFontScale() to reach the base member and trigger the early return at 3627.
    pipeline->SetFontScale(-1.0f);
    GestureEvent info;
    info.SetGlobalLocation(Offset(50.0f, 50.0f));
    pattern->HandleMenuLongPress(info, menu, menuItems);
    EXPECT_EQ(pattern->GetLargeFontPopUpDialogNode(), nullptr);

    pipeline->SetFontScale(AgingAdapationDialogUtil::GetDialogBigFontSizeScale() + 1.0f);
    pattern->HandleMenuLongPress(info, menu, menuItems);
    // With a located menu item the popup dialog is created (title_bar_pattern.cpp:3636-3642).
    ASSERT_NE(pattern->GetLargeFontPopUpDialogNode(), nullptr);
    auto gestureHub = menu->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    pattern->InitMenuDragAndLongPressEvent(menu, menuItems);
    ASSERT_NE(gestureHub->longPressEventActuator_, nullptr);
    ASSERT_NE(gestureHub->longPressEventActuator_->longPressEvent_, nullptr);
    (*gestureHub->longPressEventActuator_->longPressEvent_)(info);
    pipeline->SetFontScale(1.0f);
}

/**
 * @tc.name: TitleBarHandleMenuLongPressActionEnd001
 * @tc.desc: Test HandleMenuLongPressActionEnd with moveIndex and dialog close
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarHandleMenuLongPressActionEnd001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto menu = CreateFrameTagNode(V2::NAVIGATION_MENU_ETS_TAG);
        auto menuItem = CreateButtonTagNode(V2::MENU_ITEM_ETS_TAG);
        menu->AddChild(menuItem);
        titleBarNode->SetMenu(menu);
        // largeFontPopUpDialogNode_ is a WeakPtr (title_bar_pattern.h:693); the unmounted test dialog
        // needs a strong reference to stay alive until the assertions below.
        auto dialog1 = CreateDialogFrameNode();
        pattern->SetLargeFontPopUpDialogNode(dialog1);
        ASSERT_NE(pattern->GetLargeFontPopUpDialogNode(), nullptr);

        pattern->HandleMenuLongPressActionEnd();
        EXPECT_EQ(pattern->GetLargeFontPopUpDialogNode(), nullptr);
        EXPECT_FALSE(pattern->GetMoveIndex().has_value());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto menu = CreateFrameTagNode(V2::NAVIGATION_MENU_ETS_TAG);
        auto menuItem = CreateButtonTagNode(V2::MENU_ITEM_ETS_TAG);
        menu->AddChild(menuItem);
        titleBarNode->SetMenu(menu);
        auto dialog2 = CreateDialogFrameNode();
        pattern->SetLargeFontPopUpDialogNode(dialog2);
        ASSERT_NE(pattern->GetLargeFontPopUpDialogNode(), nullptr);
        pattern->SetMoveIndex(0);
        ASSERT_TRUE(pattern->GetMoveIndex().has_value());

        auto pipeline = MockPipelineContext::GetCurrent();
        ASSERT_NE(pipeline, nullptr);
        pipeline->SetFontScale(AgingAdapationDialogUtil::GetDialogBigFontSizeScale() + 1.0f);
        std::vector<NG::BarItem> menuItems;
        pattern->InitMenuDragAndLongPressEvent(menu, menuItems);
        auto gestureHub = menu->GetOrCreateGestureEventHub();
        ASSERT_NE(gestureHub, nullptr);
        auto recognizer = gestureHub->GetLongPressRecognizer();
        ASSERT_NE(recognizer, nullptr);
        ASSERT_TRUE(recognizer->onActionEnd_);
        GestureEvent info;
        (*recognizer->onActionEnd_)(info);

        auto menuItemRenderContext = menuItem->GetRenderContext();
        ASSERT_NE(menuItemRenderContext, nullptr);
        ASSERT_TRUE(menuItemRenderContext->GetBackgroundColor().has_value());
        EXPECT_EQ(menuItemRenderContext->GetBackgroundColor().value(), THEME_COMP_BG_COLOR);
        EXPECT_FALSE(pattern->GetMoveIndex().has_value());
        EXPECT_EQ(pattern->GetLargeFontPopUpDialogNode(), nullptr);
        pipeline->SetFontScale(1.0f);
    }
}

/**
 * @tc.name: TitleBarMenuMountEffectBattery001
 * @tc.desc: Battery for MountTitleBarMenu / UnmountTitleBarMenu / MoveTitleBarMenu / ReconcileEffectComponent
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarMenuMountEffectBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto menu = CreateFrameTagNode(V2::NAVIGATION_MENU_ETS_TAG);
        pattern->MountTitleBarMenu(menu);
        auto menuParent1 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent1), AceType::RawPtr(titleBarNode));
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto menu = CreateFrameTagNode(V2::NAVIGATION_MENU_ETS_TAG);
        {
            ScopeUIMaterialState stateGuard("enable");
            pattern->MountTitleBarMenu(menu);
        }
        auto effectNode = pattern->GetTitleBarEffectNode();
        ASSERT_NE(effectNode, nullptr);
        auto menuParent2 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent2), AceType::RawPtr(effectNode));

        pattern->UnmountTitleBarMenu(menu);
        EXPECT_EQ(menu->GetParent(), nullptr);

        pattern->MountTitleBarMenu(menu);
        auto menuParent3 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent3), AceType::RawPtr(titleBarNode));
        pattern->UnmountTitleBarMenu(menu);
        EXPECT_EQ(menu->GetParent(), nullptr);

        titleBarNode->SetMenu(menu);
        pattern->MountTitleBarMenu(menu);
        auto menuParent4 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent4), AceType::RawPtr(titleBarNode));
        pattern->MoveTitleBarMenu(titleBarNode, effectNode);
        auto menuParent5 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent5), AceType::RawPtr(effectNode));
        pattern->MoveTitleBarMenu(titleBarNode, effectNode);
        auto menuParent6 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent6), AceType::RawPtr(effectNode));
        pattern->MoveTitleBarMenu(effectNode, titleBarNode);
        auto menuParent7 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent7), AceType::RawPtr(titleBarNode));
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto menu = CreateFrameTagNode(V2::NAVIGATION_MENU_ETS_TAG);
        titleBarNode->SetMenu(menu);
        {
            ScopeUIMaterialState stateGuard("enable");
            pattern->MountTitleBarMenu(menu);
        }
        auto effectNode = pattern->GetTitleBarEffectNode();
        ASSERT_NE(effectNode, nullptr);
        auto menuParent8 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent8), AceType::RawPtr(effectNode));

        pattern->ReconcileEffectComponent();
        EXPECT_EQ(pattern->GetTitleBarEffectNode(), nullptr);
        auto menuParent9 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent9), AceType::RawPtr(titleBarNode));
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto menu = CreateFrameTagNode(V2::NAVIGATION_MENU_ETS_TAG);
        titleBarNode->SetMenu(menu);
        pattern->MountTitleBarMenu(menu);
        auto menuParent10 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent10), AceType::RawPtr(titleBarNode));
        {
            ScopeUIMaterialState stateGuard("enable");
            pattern->ReconcileEffectComponent();
        }
        auto effectNode = pattern->GetTitleBarEffectNode();
        ASSERT_NE(effectNode, nullptr);
        auto menuParent11 = menu->GetParent();
        EXPECT_EQ(AceType::RawPtr(menuParent11), AceType::RawPtr(effectNode));
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto node = CreateFrameTagNode(V2::EFFECT_COMPONENT_ETS_TAG);
        pattern->EnsureTitleBarEffectNode(node, 5);
        auto nodeParent1 = node->GetParent();
        EXPECT_EQ(AceType::RawPtr(nodeParent1), AceType::RawPtr(titleBarNode));
        auto renderContext = node->GetRenderContext();
        ASSERT_NE(renderContext, nullptr);
        EXPECT_EQ(renderContext->GetZIndexValue(0), 5);
        pattern->EnsureTitleBarEffectNode(node, 6);
        auto nodeParent2 = node->GetParent();
        EXPECT_EQ(AceType::RawPtr(nodeParent2), AceType::RawPtr(titleBarNode));
    }
}

/**
 * @tc.name: TitleBarScrollEffectBgStylesBattery001
 * @tc.desc: Battery for PrepareScrollEffectTitleBarBgStyles, UpdateBackgroundBlurStyle and mask blend effect
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarScrollEffectBgStylesBattery001, TestSize.Level1)
{
    // SMOOTH_*_BG_COLOR file-scope constants (title_bar_pattern.cpp:69-72) are initialized via
    // Color::FromString before color.cpp's std::regex globals are constructed (color.cpp:38-41),
    // so in this test binary they fall back to Color::BLACK (color.cpp:166-168) and parsed color
    // expectations are unreachable; assert the token-driven and opacity fields instead.

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::GRADUAL_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        {
            ScopeUiMaterialLevel levelGuard(UiMaterialLevel::SMOOTH);
            scopedTheme.SetColorMode(ColorMode::LIGHT);
            context.titleBarPattern->PrepareScrollEffectTitleBarBgStyles(ScrollEffectType::GRADUAL_BLUR);
            EXPECT_EQ(context.titleBarPattern->GetOriginalTitleBarBgStyle().titleColor, TEST_LIGHT_FONT);
            EXPECT_DOUBLE_EQ(context.titleBarPattern->GetOriginalTitleBarBgStyle().backgroundStyle.opacity, 0.0);
            EXPECT_DOUBLE_EQ(context.titleBarPattern->GetScrollEffectTitleBarBgStyle().backgroundStyle.opacity, 0.8);
            scopedTheme.SetColorMode(ColorMode::DARK);
            context.titleBarPattern->PrepareScrollEffectTitleBarBgStyles(ScrollEffectType::GRADUAL_BLUR);
            EXPECT_EQ(context.titleBarPattern->GetOriginalTitleBarBgStyle().titleColor, TEST_DARK_FONT);
            EXPECT_DOUBLE_EQ(context.titleBarPattern->GetScrollEffectTitleBarBgStyle().backgroundStyle.opacity, 0.4);
        }
    }

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::COMMON_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        {
            ScopeUiMaterialLevel levelGuard(UiMaterialLevel::SMOOTH);
            scopedTheme.SetColorMode(ColorMode::LIGHT);
            context.titleBarPattern->PrepareScrollEffectTitleBarBgStyles(ScrollEffectType::COMMON_BLUR);
            EXPECT_EQ(context.titleBarPattern->GetOriginalTitleBarBgStyle().titleColor, TEST_LIGHT_FONT);
            EXPECT_DOUBLE_EQ(context.titleBarPattern->GetOriginalTitleBarBgStyle().backgroundStyle.opacity, 1.0);
            EXPECT_DOUBLE_EQ(context.titleBarPattern->GetScrollEffectTitleBarBgStyle().backgroundStyle.opacity, 1.0);
            scopedTheme.SetColorMode(ColorMode::DARK);
            context.titleBarPattern->PrepareScrollEffectTitleBarBgStyles(ScrollEffectType::COMMON_BLUR);
            EXPECT_EQ(context.titleBarPattern->GetOriginalTitleBarBgStyle().titleColor, TEST_DARK_FONT);
            EXPECT_DOUBLE_EQ(context.titleBarPattern->GetScrollEffectTitleBarBgStyle().backgroundStyle.opacity, 1.0);
        }
    }

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::COMMON_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        {
            ScopeUiMaterialLevel levelGuard(UiMaterialLevel::EXQUISITE);
            scopedTheme.SetColorMode(ColorMode::DARK);
            context.titleBarPattern->PrepareScrollEffectTitleBarBgStyles(ScrollEffectType::COMMON_BLUR);
            EXPECT_EQ(context.titleBarPattern->GetOriginalTitleBarBgStyle().backgroundStyle.backgroundColor,
                TEST_DARK_BG_GRAY);
        }
    }

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::GRADUAL_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        scopedTheme.SetColorMode(ColorMode::LIGHT);
        {
            ScopeUiMaterialLevel levelGuard(UiMaterialLevel::SMOOTH);
            InitScrollEffectForContext(context);
            context.titleBarPattern->SetScrollScale(TEST_SCROLL_SCALE_MID);
            context.titleBarPattern->UpdateBackgroundBlurStyle();
            auto maskRenderContext = context.maskNode->GetRenderContext();
            ASSERT_NE(maskRenderContext, nullptr);
            auto linearGradient = maskRenderContext->GetLinearGradient();
            ASSERT_TRUE(linearGradient.has_value());
            EXPECT_FALSE(linearGradient->GetColors().empty());
            ASSERT_TRUE(maskRenderContext->GetBackgroundColor().has_value());
            EXPECT_EQ(maskRenderContext->GetBackgroundColor().value(), Color::TRANSPARENT);
            auto maskBlurRenderContext = context.maskBlurNode->GetRenderContext();
            ASSERT_NE(maskBlurRenderContext, nullptr);
            // UpdateBackBlurRadius (title_bar_pattern.cpp:3226) is a base RenderContext no-op in
            // this test binary (render_context.h:324), so the blur radius is not observable here.
            ASSERT_TRUE(maskBlurRenderContext->GetBackgroundColor().has_value());
            EXPECT_EQ(maskBlurRenderContext->GetBackgroundColor().value(), Color::TRANSPARENT);
        }
    }

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::GRADUAL_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        scopedTheme.SetColorMode(ColorMode::LIGHT);
        {
            ScopeUiMaterialLevel levelGuard(UiMaterialLevel::EXQUISITE);
            InitScrollEffectForContext(context);
            context.titleBarPattern->SetScrollScale(TEST_SCROLL_SCALE_MID);
            context.titleBarPattern->UpdateBackgroundBlurStyle();
            auto maskRenderContext = context.maskNode->GetRenderContext();
            ASSERT_NE(maskRenderContext, nullptr);
            ASSERT_TRUE(maskRenderContext->GetBackgroundColor().has_value());
            EXPECT_EQ(maskRenderContext->GetBackgroundColor().value(), Color::TRANSPARENT);
            // UpdateBackBlurRadius/UpdateRadiusGradientBlur (title_bar_pattern.cpp:3230-3231) are
            // base RenderContext no-ops in this test binary (render_context.h:324/990), so only
            // the transparent background set at 3208-3210 is observable.
            auto maskBlurRenderContext = context.maskBlurNode->GetRenderContext();
            ASSERT_NE(maskBlurRenderContext, nullptr);
            ASSERT_TRUE(maskBlurRenderContext->GetBackgroundColor().has_value());
            EXPECT_EQ(maskBlurRenderContext->GetBackgroundColor().value(), Color::TRANSPARENT);
        }
    }

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::COMMON_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        scopedTheme.SetColorMode(ColorMode::LIGHT);
        InitScrollEffectForContext(context);
        auto maskRenderContext = context.maskNode->GetRenderContext();
        ASSERT_NE(maskRenderContext, nullptr);
        {
            ScopeUiMaterialLevel levelGuard(UiMaterialLevel::SMOOTH);
            context.titleBarPattern->UpdateTitleBarMaskBlendEffect(ScrollEffectType::COMMON_BLUR);
            ASSERT_TRUE(maskRenderContext->GetBackBlendApplyType().has_value());
            EXPECT_EQ(maskRenderContext->GetBackBlendApplyType().value(), BlendApplyType::FAST);
        }
        {
            ScopeUiMaterialLevel levelGuard(UiMaterialLevel::GENTLE);
            context.titleBarPattern->UpdateTitleBarMaskBlendEffect(ScrollEffectType::COMMON_BLUR);
            ASSERT_TRUE(maskRenderContext->GetBackBlendApplyType().has_value());
            EXPECT_EQ(maskRenderContext->GetBackBlendApplyType().value(), BlendApplyType::OFFSCREEN);
        }
    }
}

/**
 * @tc.name: TitleBarScrollEffectNodesBattery001
 * @tc.desc: Battery for InitScrollEffectOptions reset path and ResetTitleBarMaskNodes branches
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarScrollEffectNodesBattery001, TestSize.Level1)
{
    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::COMMON_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        scopedTheme.SetColorMode(ColorMode::LIGHT);
        InitScrollEffectForContext(context);
        ASSERT_NE(context.titleBarPattern->GetTitleBarMaskBlurNode(), nullptr);

        context.titleBarPattern->titleBarMaskNode_ = nullptr;
        context.titleBarPattern->options_.bgOptions.scrollEffectOptions.reset();
        context.titleBarPattern->InitScrollEffectOptions();
        EXPECT_FALSE(context.titleBarPattern->IsScrollEffectEnabled());
        EXPECT_EQ(context.titleBarPattern->GetTitleBarMaskNode(), nullptr);
        EXPECT_EQ(context.titleBarPattern->GetTitleBarMaskBlurNode(), nullptr);
        EXPECT_EQ(context.maskBlurNode->GetParent(), nullptr);
    }

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::COMMON_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        scopedTheme.SetColorMode(ColorMode::LIGHT);
        InitScrollEffectForContext(context);
        ASSERT_NE(context.titleBarPattern->GetTitleBarMaskNode(), nullptr);

        context.titleBarPattern->titleBarMaskBlurNode_ = nullptr;
        context.titleBarPattern->options_.bgOptions.scrollEffectOptions.reset();
        context.titleBarPattern->InitScrollEffectOptions();
        EXPECT_EQ(context.titleBarPattern->GetTitleBarMaskNode(), nullptr);
        EXPECT_EQ(context.titleBarPattern->GetTitleBarMaskBlurNode(), nullptr);
        EXPECT_EQ(context.maskNode->GetParent(), nullptr);
    }
}

/**
 * @tc.name: TitleBarSetIsFlingingBattery001
 * @tc.desc: Battery for SetIsFlinging under different scroll effect option states
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarSetIsFlingingBattery001, TestSize.Level1)
{
    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::GRADUAL_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        scopedTheme.SetColorMode(ColorMode::LIGHT);
        InitScrollEffectForContext(context);
        context.titleBarPattern->SetIsFlinging(false);
        EXPECT_FALSE(context.titleBarPattern->isFlinging_);
    }

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::GRADUAL_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        scopedTheme.SetColorMode(ColorMode::LIGHT);
        InitScrollEffectForContext(context);
        context.titleBarPattern->options_.bgOptions.scrollEffectOptions.reset();
        context.titleBarPattern->SetIsFlinging(true);
        EXPECT_TRUE(context.titleBarPattern->isFlinging_);
    }

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::COMMON_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        scopedTheme.SetColorMode(ColorMode::LIGHT);
        InitScrollEffectForContext(context);
        context.titleBarPattern->SetIsFlinging(true);
        EXPECT_TRUE(context.titleBarPattern->isFlinging_);
    }

    {
        auto context = CreateScrollEffectTestContext(ScrollEffectType::GRADUAL_BLUR);
        ASSERT_NE(context.titleBarNode, nullptr);
        ScopedTitleBarTokenTheme scopedTheme(context.titleBarNode);
        scopedTheme.SetColorMode(ColorMode::LIGHT);
        InitScrollEffectForContext(context);
        context.titleBarPattern->SetScrollScale(TEST_SCROLL_SCALE_MID);
        context.titleBarPattern->SetIsFlinging(true);
        EXPECT_TRUE(context.titleBarPattern->isFlinging_);
        auto maskRenderContext = context.maskNode->GetRenderContext();
        ASSERT_NE(maskRenderContext, nullptr);
        EXPECT_FALSE(maskRenderContext->GetLinearGradient().has_value());
        context.titleBarPattern->SetIsFlinging(false);
        EXPECT_FALSE(context.titleBarPattern->isFlinging_);
        auto linearGradient = maskRenderContext->GetLinearGradient();
        ASSERT_TRUE(linearGradient.has_value());
        EXPECT_FALSE(linearGradient->GetColors().empty());
    }
}

/**
 * @tc.name: TitleBarCoordScrollBattery001
 * @tc.desc: Battery for OnCoordScrollStart/Update/End and OnDirtyLayoutWrapperSwap branches
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarCoordScrollBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto layoutWrapper = titleBarNode->CreateLayoutWrapper();
        ASSERT_NE(layoutWrapper, nullptr);
        DirtySwapConfig skipAll = { .skipMeasure = true, .skipLayout = true };
        EXPECT_FALSE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, skipAll));
        DirtySwapConfig skipLayoutOnly = { .skipMeasure = true, .skipLayout = false };
        EXPECT_TRUE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, skipLayoutOnly));
        DirtySwapConfig skipMeasureOnly = { .skipMeasure = false, .skipLayout = true };
        EXPECT_TRUE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, skipMeasureOnly));
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(titleBarLayoutProperty, nullptr);
        titleBarLayoutProperty->UpdateTitleMode(NavigationTitleMode::FULL);
        pattern->OnCoordScrollStart();
        EXPECT_TRUE(pattern->isFreeTitleUpdated_);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(titleBarLayoutProperty, nullptr);
        titleBarLayoutProperty->UpdateTitleMode(NavigationTitleMode::FULL);
        pattern->SetTitleStyleByCoordScrollOffset(TEST_COORD_OFFSET);
        EXPECT_DOUBLE_EQ(pattern->GetTempTitleBarHeight(), 0.0);

        titleBarLayoutProperty->UpdateTitleMode(NavigationTitleMode::FREE);
        pattern->options_.brOptions.barStyle = BarStyle::STACK;
        float handled = pattern->OnCoordScrollUpdate(TEST_COORD_OFFSET);
        EXPECT_FLOAT_EQ(handled, 0.0f);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto title = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
        titleBarNode->SetTitle(title);
        auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(titleBarLayoutProperty, nullptr);
        titleBarLayoutProperty->UpdateTitleMode(NavigationTitleMode::FREE);
        float singleLinePx = static_cast<float>(SINGLE_LINE_TITLEBAR_HEIGHT.ConvertToPx());
        pattern->defaultTitleBarHeight_ = singleLinePx;
        pattern->maxTitleBarHeight_ = static_cast<float>(FULL_DOUBLE_LINE_TITLEBAR_HEIGHT.ConvertToPx());
        pattern->SetTitleStyleByCoordScrollOffset(TEST_COORD_OFFSET);
        EXPECT_DOUBLE_EQ(pattern->GetTempTitleBarHeight(), singleLinePx + TEST_COORD_OFFSET);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(titleBarLayoutProperty, nullptr);
        titleBarLayoutProperty->UpdateTitleMode(NavigationTitleMode::FREE);
        float singleLinePx = static_cast<float>(SINGLE_LINE_TITLEBAR_HEIGHT.ConvertToPx());
        pattern->defaultTitleBarHeight_ = singleLinePx;
        pattern->maxTitleBarHeight_ = static_cast<float>(FULL_DOUBLE_LINE_TITLEBAR_HEIGHT.ConvertToPx());
        pattern->coordScrollOffset_ = singleLinePx * 0.25f;
        pattern->coordScrollFinalOffset_ = singleLinePx * 0.25f;
        ASSERT_EQ(pattern->animation_, nullptr);
        pattern->OnCoordScrollEnd();
        ASSERT_NE(pattern->animation_, nullptr);
    }
}

/**
 * @tc.name: TitleBarUpdateBackButtonColorBattery001
 * @tc.desc: Battery for UpdateBackButtonColor with Navigator wrapper and image icon
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarUpdateBackButtonColorBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navigator = CreateFrameTagNode("Navigator");
        auto innerButton = CreateButtonTagNode("back_button");
        auto iconNode = CreateImageIconNode(V2::IMAGE_ETS_TAG, true, true);
        innerButton->AddChild(iconNode);
        navigator->AddChild(innerButton);
        titleBarNode->SetBackButton(navigator);

        ScopeApiVersion apiGuard(API_VERSION_TWELVE);
        pattern->UpdateBackButtonColor();
        auto paintProperty = iconNode->GetPaintProperty<ImageRenderProperty>();
        ASSERT_NE(paintProperty, nullptr);
        ASSERT_TRUE(paintProperty->GetSvgFillColor().has_value());
        EXPECT_EQ(paintProperty->GetSvgFillColor().value(), THEME_ICON_COLOR);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto iconNode = CreateImageIconNode("custom_icon", true, true);
        auto backButton = AttachBackButton(titleBarNode, iconNode);

        ScopeApiVersion apiGuard(API_VERSION_TWELVE);
        pattern->UpdateBackButtonColor();
        auto paintProperty = iconNode->GetPaintProperty<ImageRenderProperty>();
        ASSERT_NE(paintProperty, nullptr);
        EXPECT_FALSE(paintProperty->GetSvgFillColor().has_value());
    }
}

/**
 * @tc.name: TitleBarMaterialQueryBattery001
 * @tc.desc: Battery for IsTransparencyListenerNeeded, UnregisterTransparencyListener and UpdateTitleTextUIEffect
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarMaterialQueryBattery001, TestSize.Level1)
{
    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto material = AceType::MakeRefPtr<UiMaterial>();
        material->SetType(static_cast<int32_t>(MaterialType::IMMERSIVE));
        material->SetEmpty(false);
        pattern->options_.material = material;
        ScopeUiMaterialLevel levelGuard(UiMaterialLevel::EXQUISITE);
        EXPECT_FALSE(pattern->IsTransparencyListenerNeeded());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        pattern->options_.material = MakeUserMaterial();
        ScopeUiMaterialLevel levelGuard(UiMaterialLevel::EXQUISITE);
        EXPECT_FALSE(pattern->IsTransparencyListenerNeeded());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        pattern->transparencyListenerId_ = 1;
        pattern->UnregisterTransparencyListener();
        EXPECT_FALSE(pattern->transparencyListenerId_.has_value());
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto navDest = AttachNavDestParent(titleBarNode);
        ASSERT_NE(navDest, nullptr);
        ScopeUIMaterialState stateGuard("enable");
        pattern->UpdateTitleTextUIEffect();
        EXPECT_EQ(pattern->GetColorPickerContext(TitleBarPattern::TitleBarAreaType::BACK_BUTTON_AND_TEXT),
            &pattern->backBtnAndTextColorPickerCtx_);
    }

    {
        auto [titleBarNode, pattern] = CreateTitleBarHost();
        ASSERT_NE(pattern, nullptr);
        auto menu = CreateFrameTagNode(V2::NAVIGATION_MENU_ETS_TAG);
        titleBarNode->SetMenu(menu);
        auto pipeline = MockPipelineContext::GetCurrent();
        ASSERT_NE(pipeline, nullptr);
        pipeline->SetFontScale(AgingAdapationDialogUtil::GetDialogBigFontSizeScale() + 1.0f);
        std::vector<NG::BarItem> menuItems;
        pattern->InitMenuDragAndLongPressEvent(menu, menuItems);
        auto gestureHub = menu->GetOrCreateGestureEventHub();
        ASSERT_NE(gestureHub, nullptr);
        EXPECT_NE(gestureHub->GetLongPressRecognizer(), nullptr);
        pipeline->SetFontScale(1.0f);
    }
}

/**
 * @tc.name: TitleBarBackgroundStyleBattery001
 * @tc.desc: Battery for SetTitlebarOptions with UpdateBackgroundStyle blur and effect options
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarPatternTestFourNg, TitleBarBackgroundStyleBattery001, TestSize.Level1)
{
    auto [titleBarNode, pattern] = CreateTitleBarHost();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    NavigationTitlebarOptions first;
    first.textOptions.mainTitleApplyFunc = [](const WeakPtr<FrameNode>& node) {};
    first.textOptions.subTitleApplyFunc = [](const WeakPtr<FrameNode>& node) {};
    BlurStyleOption blurStyleOption;
    blurStyleOption.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    blurStyleOption.blurStyle = BlurStyle::BACKGROUND_THIN;
    first.bgOptions.blurStyleOption = blurStyleOption;
    pattern->SetTitlebarOptions(first);
    ASSERT_TRUE(renderContext->GetBackBlurStyle().has_value());
    EXPECT_EQ(renderContext->GetBackBlurStyle().value().blurStyle, BlurStyle::BACKGROUND_THIN);
    EXPECT_FALSE(renderContext->GetBackgroundEffect().has_value());

    RefPtr<FrameNode> hostNode = titleBarNode;
    // RenderContext::UpdateBackBlurRadius is a base no-op in this test binary (render_context.h:324);
    // preset propBlurRadius through MockRenderContext::UpdateBackBlur, which stores it
    // (mock_render_context.h:226-232), so the reset branch at 633 is reachable.
    renderContext->UpdateBackBlur(Dimension(30.0, DimensionUnit::VP), BlurOption {}, SysOptions {});
    ASSERT_TRUE(renderContext->GetBackBlurRadius().has_value());
    pattern->UpdateBackgroundStyle(hostNode);
    ASSERT_TRUE(renderContext->GetBackBlurRadius().has_value());
    // UpdateBackgroundBlurStyle re-applies the blur style (632) and the reset at 633-634 calls the
    // no-op UpdateBackBlurRadius, so the preset radius survives in this mock environment.
    EXPECT_DOUBLE_EQ(renderContext->GetBackBlurRadius().value().Value(), 30.0);
    EXPECT_EQ(renderContext->GetBackBlurStyle().value().blurStyle, BlurStyle::BACKGROUND_THIN);

    NavigationTitlebarOptions second;
    second.textOptions.mainTitleApplyFunc = nullptr;
    second.textOptions.subTitleApplyFunc = nullptr;
    EffectOption effectOption;
    effectOption.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    effectOption.radius = Dimension(20.0);
    second.bgOptions.effectOption = effectOption;
    {
        ScopeUIMaterialState stateGuard("enable");
        pattern->SetTitlebarOptions(second);
    }
    EXPECT_TRUE(pattern->shouldResetMainTitleProperty_);
    EXPECT_TRUE(pattern->shouldResetSubTitleProperty_);
    ASSERT_TRUE(renderContext->GetBackgroundEffect().has_value());
    EXPECT_FALSE(renderContext->GetBackBlurStyle().has_value());
    EXPECT_DOUBLE_EQ(renderContext->GetBackgroundEffect().value().radius.Value(), 20.0);

    {
        auto backupRenderContext = titleBarNode->renderContext_;
        titleBarNode->renderContext_ = nullptr;
        RefPtr<FrameNode> nullRcHost = titleBarNode;
        pattern->UpdateBackgroundStyle(nullRcHost);
        titleBarNode->renderContext_ = backupRenderContext;
        ASSERT_NE(titleBarNode->GetRenderContext(), nullptr);
        EXPECT_TRUE(renderContext->GetBackgroundEffect().has_value());
    }

    {
        ScopeUIMaterialState stateGuard("enable");
        NavigationTitlebarOptions third;
        auto material = MakeUserMaterial();
        third.material = material;
        pattern->SetTitlebarOptions(third);
        EXPECT_TRUE(pattern->needUpdateBackButtonEffect_);
        EXPECT_TRUE(pattern->needUpdateBackButtonMaterial_);
        EXPECT_TRUE(pattern->needUpdateMenuEffect_);
        EXPECT_TRUE(pattern->needUpdateMenuMaterial_);
    }
}
} // namespace OHOS::Ace::NG
