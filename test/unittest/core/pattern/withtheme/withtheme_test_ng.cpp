/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/common/resource/resource_object.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/common/properties/color.h"
#include "core/components/theme/theme_constants.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/syntax/with_theme_node.h"
#include "core/components_ng/token_theme/token_theme_storage.h"

#include "core/interfaces/arkoala/arkoala_api.h"
#include "core/interfaces/native/node/theme_modifier.h"
#include "core/pipeline_ng/pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
struct TestProperty {
    const ArkUI_Uint32 colors_[TokenColors::TOTAL_NUMBER] = {
        // id for color value for test
        125830976, /* BRAND = 0 */
        125830979, /* WARNING = 1; */
        125830980, /* ALERT = 2 */
        125830981, /* CONFIRM = 3 */
        125830982, /* FONT_PRIMARY = 4 */
        125830983, /* FONT_SECONDARY = 5 */
        125830984, /* FONT_TERTIARY = 6 */
        125830985, /* FONT_FOURTH = 7 */
        125830986, /* FONT_EMPHASIZE = 8 */
        125830987, /* FONT_ON_PRIMARY = 9 */
        125830988, /* FONT_ON_SECONDARY = 10 */
        125830989, /* FONT_ON_TERTIARY = 11 */
        125830990, /* FONT_ON_FOURTH = 12 */
        125830991, /* ICON_PRIMARY = 13 */
        125830992, /* ICON_SECONDARY = 14 */
        125830993, /* ICON_TERTIARY = 15 */
        125830994, /* ICON_FOURTH = 16 */
        125830995, /* ICON_EMPHASIZE = 17 */
        125830996, /* ICON_SUB_EMPHASIZE = 18 */
        125831057, /* ICON_ON_PRIMARY = 19 */
        125831058, /* ICON_ON_SECONDARY = 20 */
        125831059, /* ICON_ON_TERTIARY = 21 */
        125831060, /* ICON_ON_FOURTH = 22 */
        125831061, /* BACKGROUND_PRIMARY = 23 */
        125831062, /* BACKGROUND_SECONDARY = 24 */
        125831063, /* BACKGROUND_TERTIARY = 25 */
        125831064, /* BACKGROUND_FOURTH = 26 */
        125831065, /* BACKGROUND_EMPHASIZE = 27 */
        125831003, /* COMP_FOREGROUND_PRIMARY = 28 */
        125831004, /* COMP_BACKGROUND_PRIMARY = 29 */
        -1,        /* COMP_BACKGROUND_PRIMARY_TRAN = 30 */
        125831005, /* COMP_BACKGROUND_PRIMARY_CONTRARY = 31 */
        125831006, /* COMP_BACKGROUND_GRAY = 32 */
        125831007, /* COMP_BACKGROUND_SECONDARY = 33 */
        125831008, /* COMP_BACKGROUND_TERTIARY = 34 */
        125831009, /* COMP_BACKGROUND_EMPHASIZE = 35 */
        125831066, /* COMP_BACKGROUND_NEUTRAL = 36 */
        125831011, /* COMP_EMPHASIZE_SECONDARY = 37 */
        125831012, /* COMP_EMPHASIZE_TERTIARY = 38 */
        125831013, /* COMP_DIVIDER = 39 */
        125831014, /* COMP_COMMON_CONTRARY = 40 */
        125831015, /* COMP_BACKGROUND_FOCUS = 41 */
        125831016, /* COMP_FOCUSED_PRIMARY = 42 */
        125831017, /* COMP_FOCUSED_SECONDARY = 43 */
        125831018, /* COMP_FOCUSED_TERTIARY = 44 */
        125831019, /* INTERACTIVE_HOVER = 45 */
        125831020, /* INTERACTIVE_PRESSED = 46 */
        125831021, /* INTERACTIVE_FOCUS = 47 */
        125831022, /* INTERACTIVE_ACTIVE = 48 */
        125831023, /* INTERACTIVE_SELECT = 49 */
        125831024, /* INTERACTIVE_CLICK = 50 */
    };
    RefPtr<WithThemeNode> withThemeNode_;
    RefPtr<TokenColors> tokenColors_;
};
namespace {
    constexpr uint32_t WITH_THEME_NODE_ID = 10086;
    constexpr uint32_t TOKEN_THEME_ID = 10001;
    constexpr ColorMode THEME_COLOR_MODE = ColorMode::DARK;
    TestProperty g_testProperty;

class WithThemeBuildRecordNode : public UINode {
    DECLARE_ACE_TYPE(WithThemeBuildRecordNode, UINode);

public:
    explicit WithThemeBuildRecordNode(int32_t nodeId) : UINode("WithThemeBuildRecordNode", nodeId) {}

    bool IsAtomicNode() const override
    {
        return false;
    }

    bool IsSyntaxNode() const override
    {
        return true;
    }

    void Build(std::shared_ptr<std::list<ExtraInfo>> extraInfos) override
    {
        observedBuildingNodeIds.emplace_back(WithThemeNode::GetCurrentBuildingNodeId().value_or(-1));
        UINode::Build(extraInfos);
    }

    std::vector<int32_t> observedBuildingNodeIds;
};
}

class WithThemeTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp();
    void TearDown() {}

protected:
    static RefPtr<WithThemeNode> CreateWithThemeNode();
};

void WithThemeTestNg::SetUpTestSuite()
{
    g_testProperty.withThemeNode_ = CreateWithThemeNode();
    std::vector<Color> colors;
    colors.reserve(TokenColors::TOTAL_NUMBER);
    for (int i = 0; i < TokenColors::TOTAL_NUMBER; i++) {
        colors.push_back(Color(g_testProperty.colors_[i]));
    }
    auto themeColors = AceType::MakeRefPtr<TokenColors>();
    themeColors->SetColors(std::move(colors));
    g_testProperty.tokenColors_ = themeColors;
}

void WithThemeTestNg::TearDownTestSuite()
{
}

void WithThemeTestNg::SetUp()
{
    ViewStackProcessor::GetInstance()->ClearStack();
}

RefPtr<WithThemeNode> WithThemeTestNg::CreateWithThemeNode()
{
    return WithThemeNode::CreateWithThemeNode(WITH_THEME_NODE_ID);
}

/**
 * @tc.name: WithThemeTestNg001
 * @tc.desc: Create withThemeNode.
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest001, TestSize.Level0)
{
    EXPECT_TRUE(g_testProperty.withThemeNode_);
    EXPECT_EQ(g_testProperty.withThemeNode_->GetTag(), V2::JS_WITH_THEME_ETS_TAG);
}

/**
 * @tc.name: WithThemeTestNg002
 * @tc.desc: Get withThemeNode
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest002, TestSize.Level0)
{
    auto withThemeNode = WithThemeNode::GetWithThemeNode(WITH_THEME_NODE_ID);
    EXPECT_TRUE(withThemeNode);
}

/**
 * @tc.name: WithThemeTestNg003
 * @tc.desc: Create Theme
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest003, TestSize.Level0)
{
    auto theme = AceType::MakeRefPtr<TokenTheme>(TOKEN_THEME_ID);
    theme->SetColors(g_testProperty.tokenColors_);
    theme->SetDarkColors(g_testProperty.tokenColors_);
    theme->SetColorMode(THEME_COLOR_MODE);
    TokenThemeStorage::GetInstance()->CacheSet(theme);
    EXPECT_TRUE(theme);
}

/**
 * @tc.name: WithThemeTestNg004
 * @tc.desc: Get Theme
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest004, TestSize.Level0)
{
    auto theme = TokenThemeStorage::GetInstance()->CacheGet(TOKEN_THEME_ID);
    EXPECT_TRUE(theme);
    EXPECT_EQ(theme->GetColorMode(), ColorMode::DARK);
}

/**
 * @tc.name: WithThemeTestNg005
 * @tc.desc: Get Theme Colors
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest005, TestSize.Level0)
{
    auto theme = TokenThemeStorage::GetInstance()->CacheGet(TOKEN_THEME_ID);
    EXPECT_TRUE(theme);
    auto colors = theme->Colors();
    EXPECT_TRUE(colors);
    auto gColors = g_testProperty.colors_;
    EXPECT_EQ(colors->Brand(), Color(gColors[TokenColors::BRAND]));
    EXPECT_EQ(colors->Warning(), Color(gColors[TokenColors::WARNING]));
    EXPECT_EQ(colors->Alert(), Color(gColors[TokenColors::ALERT]));
    EXPECT_EQ(colors->Confirm(), Color(gColors[TokenColors::CONFIRM]));
    EXPECT_EQ(colors->FontPrimary(), Color(gColors[TokenColors::FONT_PRIMARY]));
    EXPECT_EQ(colors->FontSecondary(), Color(gColors[TokenColors::FONT_SECONDARY]));
    EXPECT_EQ(colors->FontTertiary(), Color(gColors[TokenColors::FONT_TERTIARY]));
    EXPECT_EQ(colors->FontFourth(), Color(gColors[TokenColors::FONT_FOURTH]));
    EXPECT_EQ(colors->FontEmphasize(), Color(gColors[TokenColors::FONT_EMPHASIZE]));
    EXPECT_EQ(colors->FontOnPrimary(), Color(gColors[TokenColors::FONT_ON_PRIMARY]));
    EXPECT_EQ(colors->FontOnSecondary(), Color(gColors[TokenColors::FONT_ON_SECONDARY]));
    EXPECT_EQ(colors->FontOnTertiary(), Color(gColors[TokenColors::FONT_ON_TERTIARY]));
    EXPECT_EQ(colors->FontOnFourth(), Color(gColors[TokenColors::FONT_ON_FOURTH]));
    EXPECT_EQ(colors->IconPrimary(), Color(gColors[TokenColors::ICON_PRIMARY]));
    EXPECT_EQ(colors->IconSecondary(), Color(gColors[TokenColors::ICON_SECONDARY]));
    EXPECT_EQ(colors->IconTertiary(), Color(gColors[TokenColors::ICON_TERTIARY]));
    EXPECT_EQ(colors->IconFourth(), Color(gColors[TokenColors::ICON_FOURTH]));
    EXPECT_EQ(colors->IconEmphasize(), Color(gColors[TokenColors::ICON_EMPHASIZE]));
    EXPECT_EQ(colors->IconSubEmphasize(), Color(gColors[TokenColors::ICON_SUB_EMPHASIZE]));
    EXPECT_EQ(colors->IconOnPrimary(), Color(gColors[TokenColors::ICON_ON_PRIMARY]));
    EXPECT_EQ(colors->IconOnSecondary(), Color(gColors[TokenColors::ICON_ON_SECONDARY]));
    EXPECT_EQ(colors->IconOnTertiary(), Color(gColors[TokenColors::ICON_ON_TERTIARY]));
    EXPECT_EQ(colors->IconOnFourth(), Color(gColors[TokenColors::ICON_ON_FOURTH]));
    EXPECT_EQ(colors->BackgroundPrimary(), Color(gColors[TokenColors::BACKGROUND_PRIMARY]));
    EXPECT_EQ(colors->BackgroundSecondary(), Color(gColors[TokenColors::BACKGROUND_SECONDARY]));
    EXPECT_EQ(colors->BackgroundTertiary(), Color(gColors[TokenColors::BACKGROUND_TERTIARY]));
    EXPECT_EQ(colors->BackgroundFourth(), Color(gColors[TokenColors::BACKGROUND_FOURTH]));
    EXPECT_EQ(colors->BackgroundEmphasize(), Color(gColors[TokenColors::BACKGROUND_EMPHASIZE]));
    EXPECT_EQ(colors->CompForegroundPrimary(), Color(gColors[TokenColors::COMP_FOREGROUND_PRIMARY]));
    EXPECT_EQ(colors->CompBackgroundPrimary(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY]));
    EXPECT_EQ(colors->CompBackgroundPrimaryTran(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY_TRAN]));
    EXPECT_EQ(colors->CompBackgroundPrimaryContrary(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY_CONTRARY]));
    EXPECT_EQ(colors->CompBackgroundGray(), Color(gColors[TokenColors::COMP_BACKGROUND_GRAY]));
    EXPECT_EQ(colors->CompBackgroundSecondary(), Color(gColors[TokenColors::COMP_BACKGROUND_SECONDARY]));
    EXPECT_EQ(colors->CompBackgroundTertiary(), Color(gColors[TokenColors::COMP_BACKGROUND_TERTIARY]));
    EXPECT_EQ(colors->CompBackgroundEmphasize(), Color(gColors[TokenColors::COMP_BACKGROUND_EMPHASIZE]));
    EXPECT_EQ(colors->CompBackgroundNeutral(), Color(gColors[TokenColors::COMP_BACKGROUND_NEUTRAL]));
    EXPECT_EQ(colors->CompEmphasizeSecondary(), Color(gColors[TokenColors::COMP_EMPHASIZE_SECONDARY]));
    EXPECT_EQ(colors->CompEmphasizeTertiary(), Color(gColors[TokenColors::COMP_EMPHASIZE_TERTIARY]));
    EXPECT_EQ(colors->CompDivider(), Color(gColors[TokenColors::COMP_DIVIDER]));
    EXPECT_EQ(colors->CompCommonContrary(), Color(gColors[TokenColors::COMP_COMMON_CONTRARY]));
    EXPECT_EQ(colors->CompBackgroundFocus(), Color(gColors[TokenColors::COMP_BACKGROUND_FOCUS]));
    EXPECT_EQ(colors->CompFocusedPrimary(), Color(gColors[TokenColors::COMP_FOCUSED_PRIMARY]));
    EXPECT_EQ(colors->CompFocusedSecondary(), Color(gColors[TokenColors::COMP_FOCUSED_SECONDARY]));
    EXPECT_EQ(colors->CompFocusedTertiary(), Color(gColors[TokenColors::COMP_FOCUSED_TERTIARY]));
    EXPECT_EQ(colors->InteractiveHover(), Color(gColors[TokenColors::INTERACTIVE_HOVER]));
    EXPECT_EQ(colors->InteractivePressed(), Color(gColors[TokenColors::INTERACTIVE_PRESSED]));
    EXPECT_EQ(colors->InteractiveFocus(), Color(gColors[TokenColors::INTERACTIVE_FOCUS]));
    EXPECT_EQ(colors->InteractiveActive(), Color(gColors[TokenColors::INTERACTIVE_ACTIVE]));
    EXPECT_EQ(colors->InteractiveSelect(), Color(gColors[TokenColors::INTERACTIVE_SELECT]));
    EXPECT_EQ(colors->InteractiveClick(), Color(gColors[TokenColors::INTERACTIVE_CLICK]));
}

/**
 * @tc.name: WithThemeTestNg006
 * @tc.desc: Obtain System Theme
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest006, TestSize.Level0)
{
    // container is not inited, can not obtain system theme
    auto basisTheme = TokenThemeStorage::GetInstance()->ObtainSystemTheme();
    EXPECT_FALSE(basisTheme);
}

/**
 * @tc.name: ObtainSystemTheme002
 * @tc.desc: Obtain System Theme
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, ObtainSystemTheme002, TestSize.Level0)
{
    // container is not inited, can not obtain system theme
    auto basisTheme = TokenThemeStorage::GetInstance()->ObtainSystemTheme(ColorMode::DARK);
    EXPECT_FALSE(basisTheme);
}

/**
 * @tc.name: WithThemeTestNg007
 * @tc.desc: Set Default Theme
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest007, TestSize.Level0)
{
    auto theme = TokenThemeStorage::GetInstance()->CacheGet(TOKEN_THEME_ID);
    EXPECT_TRUE(theme);
    TokenThemeStorage::GetInstance()->SetDefaultTheme(theme, ColorMode::DARK);
    theme->SetColorMode(ColorMode::LIGHT);
    TokenThemeStorage::GetInstance()->SetDefaultTheme(theme, ColorMode::LIGHT);
    auto defaultTheme = TokenThemeStorage::GetInstance()->GetDefaultTheme();
    EXPECT_TRUE(defaultTheme);
}

/**
 * @tc.name: WithThemeTestNg008
 * @tc.desc: Get Default Theme Colors
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest008, TestSize.Level0)
{
    auto defaultTheme = TokenThemeStorage::GetInstance()->GetDefaultTheme();
    EXPECT_TRUE(defaultTheme);
    auto colors = defaultTheme->Colors();
    EXPECT_TRUE(colors);
    auto gColors = g_testProperty.colors_;
    EXPECT_EQ(colors->Brand(), Color(gColors[TokenColors::BRAND]));
    EXPECT_EQ(colors->Warning(), Color(gColors[TokenColors::WARNING]));
    EXPECT_EQ(colors->Alert(), Color(gColors[TokenColors::ALERT]));
    EXPECT_EQ(colors->Confirm(), Color(gColors[TokenColors::CONFIRM]));
    EXPECT_EQ(colors->FontPrimary(), Color(gColors[TokenColors::FONT_PRIMARY]));
    EXPECT_EQ(colors->FontSecondary(), Color(gColors[TokenColors::FONT_SECONDARY]));
    EXPECT_EQ(colors->FontTertiary(), Color(gColors[TokenColors::FONT_TERTIARY]));
    EXPECT_EQ(colors->FontFourth(), Color(gColors[TokenColors::FONT_FOURTH]));
    EXPECT_EQ(colors->FontEmphasize(), Color(gColors[TokenColors::FONT_EMPHASIZE]));
    EXPECT_EQ(colors->FontOnPrimary(), Color(gColors[TokenColors::FONT_ON_PRIMARY]));
    EXPECT_EQ(colors->FontOnSecondary(), Color(gColors[TokenColors::FONT_ON_SECONDARY]));
    EXPECT_EQ(colors->FontOnTertiary(), Color(gColors[TokenColors::FONT_ON_TERTIARY]));
    EXPECT_EQ(colors->FontOnFourth(), Color(gColors[TokenColors::FONT_ON_FOURTH]));
    EXPECT_EQ(colors->IconPrimary(), Color(gColors[TokenColors::ICON_PRIMARY]));
    EXPECT_EQ(colors->IconSecondary(), Color(gColors[TokenColors::ICON_SECONDARY]));
    EXPECT_EQ(colors->IconTertiary(), Color(gColors[TokenColors::ICON_TERTIARY]));
    EXPECT_EQ(colors->IconFourth(), Color(gColors[TokenColors::ICON_FOURTH]));
    EXPECT_EQ(colors->IconEmphasize(), Color(gColors[TokenColors::ICON_EMPHASIZE]));
    EXPECT_EQ(colors->IconSubEmphasize(), Color(gColors[TokenColors::ICON_SUB_EMPHASIZE]));
    EXPECT_EQ(colors->IconOnPrimary(), Color(gColors[TokenColors::ICON_ON_PRIMARY]));
    EXPECT_EQ(colors->IconOnSecondary(), Color(gColors[TokenColors::ICON_ON_SECONDARY]));
    EXPECT_EQ(colors->IconOnTertiary(), Color(gColors[TokenColors::ICON_ON_TERTIARY]));
    EXPECT_EQ(colors->IconOnFourth(), Color(gColors[TokenColors::ICON_ON_FOURTH]));
    EXPECT_EQ(colors->BackgroundPrimary(), Color(gColors[TokenColors::BACKGROUND_PRIMARY]));
    EXPECT_EQ(colors->BackgroundSecondary(), Color(gColors[TokenColors::BACKGROUND_SECONDARY]));
    EXPECT_EQ(colors->BackgroundTertiary(), Color(gColors[TokenColors::BACKGROUND_TERTIARY]));
    EXPECT_EQ(colors->BackgroundFourth(), Color(gColors[TokenColors::BACKGROUND_FOURTH]));
    EXPECT_EQ(colors->BackgroundEmphasize(), Color(gColors[TokenColors::BACKGROUND_EMPHASIZE]));
    EXPECT_EQ(colors->CompForegroundPrimary(), Color(gColors[TokenColors::COMP_FOREGROUND_PRIMARY]));
    EXPECT_EQ(colors->CompBackgroundPrimary(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY]));
    EXPECT_EQ(colors->CompBackgroundPrimaryTran(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY_TRAN]));
    EXPECT_EQ(colors->CompBackgroundPrimaryContrary(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY_CONTRARY]));
    EXPECT_EQ(colors->CompBackgroundGray(), Color(gColors[TokenColors::COMP_BACKGROUND_GRAY]));
    EXPECT_EQ(colors->CompBackgroundSecondary(), Color(gColors[TokenColors::COMP_BACKGROUND_SECONDARY]));
    EXPECT_EQ(colors->CompBackgroundTertiary(), Color(gColors[TokenColors::COMP_BACKGROUND_TERTIARY]));
    EXPECT_EQ(colors->CompBackgroundEmphasize(), Color(gColors[TokenColors::COMP_BACKGROUND_EMPHASIZE]));
    EXPECT_EQ(colors->CompBackgroundNeutral(), Color(gColors[TokenColors::COMP_BACKGROUND_NEUTRAL]));
    EXPECT_EQ(colors->CompEmphasizeSecondary(), Color(gColors[TokenColors::COMP_EMPHASIZE_SECONDARY]));
    EXPECT_EQ(colors->CompEmphasizeTertiary(), Color(gColors[TokenColors::COMP_EMPHASIZE_TERTIARY]));
    EXPECT_EQ(colors->CompDivider(), Color(gColors[TokenColors::COMP_DIVIDER]));
    EXPECT_EQ(colors->CompCommonContrary(), Color(gColors[TokenColors::COMP_COMMON_CONTRARY]));
    EXPECT_EQ(colors->CompBackgroundFocus(), Color(gColors[TokenColors::COMP_BACKGROUND_FOCUS]));
    EXPECT_EQ(colors->CompFocusedPrimary(), Color(gColors[TokenColors::COMP_FOCUSED_PRIMARY]));
    EXPECT_EQ(colors->CompFocusedSecondary(), Color(gColors[TokenColors::COMP_FOCUSED_SECONDARY]));
    EXPECT_EQ(colors->CompFocusedTertiary(), Color(gColors[TokenColors::COMP_FOCUSED_TERTIARY]));
    EXPECT_EQ(colors->InteractiveHover(), Color(gColors[TokenColors::INTERACTIVE_HOVER]));
    EXPECT_EQ(colors->InteractivePressed(), Color(gColors[TokenColors::INTERACTIVE_PRESSED]));
    EXPECT_EQ(colors->InteractiveFocus(), Color(gColors[TokenColors::INTERACTIVE_FOCUS]));
    EXPECT_EQ(colors->InteractiveActive(), Color(gColors[TokenColors::INTERACTIVE_ACTIVE]));
    EXPECT_EQ(colors->InteractiveSelect(), Color(gColors[TokenColors::INTERACTIVE_SELECT]));
    EXPECT_EQ(colors->InteractiveClick(), Color(gColors[TokenColors::INTERACTIVE_CLICK]));
}

/**
 * @tc.name: WithThemeTestNg009
 * @tc.desc: Obtain System Theme
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest009, TestSize.Level0)
{
    /**
     * @tc.steps1: initialize parameters and call the function SetIsThemeColorAvailable.
     * @tc.expected: The value of idx is valid, isColorAvailable is false.
     */
    bool isDark = false;
    int32_t idx = 1;
    bool isColorAvailable = false;
    TokenThemeStorage::GetInstance()->SetIsThemeColorAvailable(isDark, idx, isColorAvailable);
    EXPECT_FALSE(isColorAvailable);
}

/**
 * @tc.name: WithThemeTestNg010
 * @tc.desc: Obtain System Theme
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest010, TestSize.Level0)
{
    /**
     * @tc.steps1: initialize parameters.
     */
    bool isDark = false;
    int32_t idx = -1;
    bool isColorAvailable = false;

    /**
     * @tc.steps2: call the function SetIsThemeColorAvailable.
     * @tc.expected: The value of idx is not valid, isColorAvailable is false.
     */
    TokenThemeStorage::GetInstance()->SetIsThemeColorAvailable(isDark, idx, isColorAvailable);

    idx = 100;
    TokenThemeStorage::GetInstance()->SetIsThemeColorAvailable(isDark, idx, isColorAvailable);
    EXPECT_FALSE(isColorAvailable);
}

/**
 * @tc.name: WithThemeTestNg011
 * @tc.desc: Obtain System Theme
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest011, TestSize.Level0)
{
    /**
     * @tc.steps1: initialize parameters.
     */
    auto theme = AceType::MakeRefPtr<TokenTheme>(TOKEN_THEME_ID);
    EXPECT_NE(theme, nullptr);
    ColorMode colorMode = ColorMode::LIGHT;

    /**
     * @tc.steps2: call the function UpdateDefaultThemeBySystemTheme.
     * @tc.expected: The value of theme is valid and systheme is not null.
     */
    TokenThemeStorage::GetInstance()->UpdateDefaultThemeBySystemTheme(colorMode);

    /**
     * @tc.steps3: call the function UpdateDefaultThemeBySystemTheme again.
     * @tc.expected: The value of theme is not valid.
     */
    colorMode = ColorMode::DARK;
    TokenThemeStorage::GetInstance()->defaultDarkTheme_ = nullptr;
    TokenThemeStorage::GetInstance()->UpdateDefaultThemeBySystemTheme(colorMode);

    /**
     * @tc.steps4: The function is called and the value of defaultDarkTheme_ is not nullptr.
     */
    EXPECT_EQ(TokenThemeStorage::GetInstance()->defaultDarkTheme_, nullptr);
}

/**
 * @tc.name: WithThemeTestNg012
 * @tc.desc: test SetIsThemeColorSetByUser
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest012, TestSize.Level0)
{
    /**
     * @tc.steps1: set invalid index.
     * @tc.expected: themeColorSetByUser_ size is 0.
     */
    EXPECT_EQ(TokenThemeStorage::GetInstance()->themeColorSetByUser_[1].size(), 0);
    TokenThemeStorage::GetInstance()->SetIsThemeColorSetByUser(1, 0, -1, true);
    TokenThemeStorage::GetInstance()->SetIsThemeColorSetByUser(1, 0, 100, true);
    EXPECT_EQ(TokenThemeStorage::GetInstance()->themeColorSetByUser_[1].size(), 0);

    /**
     * @tc.steps2: SetIsThemeColorSetByUser with legal args.
     * @tc.expected: themeColorSetByUser_ can record correct data.
     */
    TokenThemeStorage::GetInstance()->SetIsThemeColorSetByUser(1, 0, 0, true);
    TokenThemeStorage::GetInstance()->SetIsThemeColorSetByUser(1, 0, 1, true);
    EXPECT_TRUE(TokenThemeStorage::GetInstance()->themeColorSetByUser_[1][0][0]);

    /**
     * @tc.steps3: InitDarkThemeMapWithoutUserSet.
     * @tc.expected: DarkThemeMap same as LightThemeMap.
     */
    TokenThemeStorage::GetInstance()->InitDarkThemeMapWithoutUserSet(1, 1);
    EXPECT_TRUE(TokenThemeStorage::GetInstance()->themeColorSetByUser_[1][1][0]);
}

/**
 * @tc.name: CacheRemoveClearsUserFlags
 * @tc.desc: Removing a theme releases its color flags and preserves other themes.
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, CacheRemoveClearsUserFlags, TestSize.Level1)
{
    TokenThemeStorage storage;
    constexpr int32_t removedThemeId = 20001;
    constexpr int32_t retainedThemeId = 20002;
    storage.CacheSet(AceType::MakeRefPtr<TokenTheme>(removedThemeId));
    storage.CacheSet(AceType::MakeRefPtr<TokenTheme>(retainedThemeId));
    storage.SetIsThemeColorSetByUser(removedThemeId, false, 0, true);
    storage.InitDarkThemeMapWithoutUserSet(removedThemeId, true);
    storage.SetIsThemeColorSetByUser(retainedThemeId, false, 0, true);

    storage.CacheRemove(removedThemeId);

    EXPECT_EQ(storage.CacheGet(removedThemeId), nullptr);
    EXPECT_EQ(storage.themeColorSetByUser_.count(removedThemeId), 0);
    EXPECT_NE(storage.CacheGet(retainedThemeId), nullptr);
    EXPECT_TRUE(storage.GetIsThemeColorSetByUser(retainedThemeId, false, 0));
}

/**
 * @tc.name: CacheRemoveUncachedThemeClearsUserFlags
 * @tc.desc: Flags are released even if theme creation did not populate the cache.
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, CacheRemoveUncachedThemeClearsUserFlags, TestSize.Level1)
{
    TokenThemeStorage storage;
    for (int32_t themeId = 1; themeId <= 1000; ++themeId) {
        storage.SetIsThemeColorSetByUser(themeId, false, 0, true);
        storage.InitDarkThemeMapWithoutUserSet(themeId, true);
        storage.CacheRemove(themeId);
    }
    EXPECT_TRUE(storage.themeColorSetByUser_.empty());
}

/**
 * @tc.name: CacheClearClearsUserFlags
 * @tc.desc: Clearing cached themes also clears their color flags.
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, CacheClearClearsUserFlags, TestSize.Level1)
{
    TokenThemeStorage storage;
    for (int32_t themeId = 1; themeId <= 10; ++themeId) {
        storage.CacheSet(AceType::MakeRefPtr<TokenTheme>(themeId));
        storage.SetIsThemeColorSetByUser(themeId, false, 0, true);
        storage.SetIsThemeColorSetByUser(themeId, true, 0, true);
    }

    storage.CacheClear();

    EXPECT_TRUE(storage.themeCache_.empty());
    EXPECT_TRUE(storage.themeColorSetByUser_.empty());
}

/**
 * @tc.name: WithThemeTestNg013
 * @tc.desc: reset cache color test
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest013, TestSize.Level0)
{
    /**
     * @tc.steps1: reset cached theme with defaultLightTheme_ null.
     */
    TokenThemeStorage::GetInstance()->SetIsThemeColorAvailable(0, 0, true);
    TokenThemeStorage::GetInstance()->SetIsThemeColorAvailable(1, 0, true);
    TokenThemeStorage::GetInstance()->defaultLightTheme_ = nullptr;
    ResourceParseUtils::SetNeedReload(true);
    TokenThemeStorage::GetInstance()->CacheResetColor();

    /**
     * @tc.steps2: reset cached theme with resObj error.
     * @tc.expected: cached color is equal Color::BLACK.
     */
    TokenThemeStorage::GetInstance()->CacheClear();
    std::vector<Color> colors;
    std::vector<RefPtr<ResourceObject>> resObjs =
        std::vector<RefPtr<ResourceObject>> (TokenColors::TOTAL_NUMBER, nullptr);
    colors.reserve(TokenColors::TOTAL_NUMBER);
    for (int i = 0; i < TokenColors::TOTAL_NUMBER; i++) {
        colors.push_back(Color(g_testProperty.colors_[i]));
    }
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>();
    resObj->SetColor(Color::BLACK);
    resObj->SetIsResource(false);
    resObj->SetColorMode(ColorMode::COLOR_MODE_UNDEFINED);
    resObjs[0] = resObj;
    auto themeColors = AceType::MakeRefPtr<TokenColors>();
    themeColors->SetColors(std::move(colors));
    themeColors->SetResObjs(std::move(resObjs));
    auto theme = AceType::MakeRefPtr<TokenTheme>(1);
    theme->SetColors(themeColors);
    theme->SetDarkColors(themeColors);
    theme->SetColorMode(ColorMode::COLOR_MODE_UNDEFINED);
    TokenThemeStorage::GetInstance()->CacheSet(theme);
    TokenThemeStorage::GetInstance()->CacheResetColor();
    EXPECT_EQ(TokenThemeStorage::GetInstance()->CacheGet(1)->Colors()->Brand(), Color::BLACK);

    /**
     * @tc.steps3: reset cached theme with resObj ok.
     * @tc.expected: cached color is equal Color::BLACK.
     */
    auto colorMode = ColorMode::LIGHT;
    std::vector<RefPtr<ResourceObject>> resObjsWithLight =
        std::vector<RefPtr<ResourceObject>> (TokenColors::TOTAL_NUMBER, nullptr);
    resObj->SetColorMode(ColorMode::LIGHT);
    resObjsWithLight[0] = resObj;
    themeColors->SetResObjs(std::move(resObjsWithLight));
    theme->SetColors(themeColors);
    TokenThemeStorage::GetInstance()->CacheSet(theme);
    TokenThemeStorage::GetInstance()->ResetThemeColor(1, theme, theme, colorMode);
    EXPECT_EQ(TokenThemeStorage::GetInstance()->CacheGet(1)->Colors()->Brand(), Color::BLACK);
    colorMode = ColorMode::DARK;
    TokenThemeStorage::GetInstance()->ResetThemeColor(1, theme, theme, colorMode);

    /**
     * @tc.steps4: reset cached theme with resObjs size error.
     * @tc.expected: cached color is equal Color::BLACK.
     */
    std::vector<RefPtr<ResourceObject>> resObjsSizeErr =
        std::vector<RefPtr<ResourceObject>> (TokenColors::TOTAL_NUMBER - 1, nullptr);
    themeColors->SetResObjs(std::move(resObjsSizeErr));
    theme->SetColors(themeColors);
    TokenThemeStorage::GetInstance()->CacheSet(theme);
    TokenThemeStorage::GetInstance()->ResetThemeColor(1, theme, theme, colorMode);
    EXPECT_EQ(TokenThemeStorage::GetInstance()->CacheGet(1)->Colors()->Brand(), Color::BLACK);

    ResourceParseUtils::SetNeedReload(false);
}

/**
 * @tc.name: WithThemeTestNg014
 * @tc.desc: test GetColorWithResourceObject
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest014, TestSize.Level0)
{
    /**
     * @tc.steps1: GetColorWithResourceObject with invalid index.
     * @tc.expected: return Color().
     */
    auto theme = TokenThemeStorage::GetInstance()->CacheGet(1);
    EXPECT_TRUE(theme);
    auto colors = theme->Colors();
    EXPECT_EQ(colors->GetColorWithResourceObject(-1), Color());
    EXPECT_EQ(colors->GetColorWithResourceObject(100), Color());
}

/**
 * @tc.name: WithThemeTestNg015
 * @tc.desc: reset cache color test
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest015, TestSize.Level0)
{
    /**
     * @tc.steps1: reset cahced theme with no cache.
     * @tc.expected: do not CreateSystemTokenTheme.
     */
    TokenThemeStorage::GetInstance()->CacheClear();
    TokenThemeStorage::GetInstance()->CacheResetColor();
    EXPECT_EQ(TokenThemeStorage::GetInstance()->themeCache_.size(), 0);

    /**
     * @tc.steps2: add theme cache.
     */
    auto theme = AceType::MakeRefPtr<TokenTheme>(TOKEN_THEME_ID);
    theme->SetColors(g_testProperty.tokenColors_);
    theme->SetDarkColors(g_testProperty.tokenColors_);
    theme->SetColorMode(THEME_COLOR_MODE);
    TokenThemeStorage::GetInstance()->CacheSet(theme);
    EXPECT_EQ(TokenThemeStorage::GetInstance()->themeCache_.size(), 1);
}

/**
 * @tc.name: WithThemeTestNg016
 * @tc.desc: Get Theme Colors with LIGHT color mode
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest016, TestSize.Level0)
{
    constexpr uint32_t LIGHT_THEME_ID = 20001;

    // Create theme with LIGHT color mode
    auto theme = AceType::MakeRefPtr<TokenTheme>(LIGHT_THEME_ID);
    theme->SetColors(g_testProperty.tokenColors_);
    theme->SetDarkColors(g_testProperty.tokenColors_);
    theme->SetColorMode(ColorMode::LIGHT);
    TokenThemeStorage::GetInstance()->CacheSet(theme);
    EXPECT_TRUE(theme);

    // Get theme and verify color mode
    auto cachedTheme = TokenThemeStorage::GetInstance()->CacheGet(LIGHT_THEME_ID);
    EXPECT_TRUE(cachedTheme);
    EXPECT_EQ(cachedTheme->GetColorMode(), ColorMode::LIGHT);

    // Verify all theme colors
    auto colors = cachedTheme->Colors();
    EXPECT_TRUE(colors);
    auto gColors = g_testProperty.colors_;
    EXPECT_EQ(colors->Brand(), Color(gColors[TokenColors::BRAND]));
    EXPECT_EQ(colors->Warning(), Color(gColors[TokenColors::WARNING]));
    EXPECT_EQ(colors->Alert(), Color(gColors[TokenColors::ALERT]));
    EXPECT_EQ(colors->Confirm(), Color(gColors[TokenColors::CONFIRM]));
    EXPECT_EQ(colors->FontPrimary(), Color(gColors[TokenColors::FONT_PRIMARY]));
    EXPECT_EQ(colors->FontSecondary(), Color(gColors[TokenColors::FONT_SECONDARY]));
    EXPECT_EQ(colors->FontTertiary(), Color(gColors[TokenColors::FONT_TERTIARY]));
    EXPECT_EQ(colors->FontFourth(), Color(gColors[TokenColors::FONT_FOURTH]));
    EXPECT_EQ(colors->FontEmphasize(), Color(gColors[TokenColors::FONT_EMPHASIZE]));
    EXPECT_EQ(colors->FontOnPrimary(), Color(gColors[TokenColors::FONT_ON_PRIMARY]));
    EXPECT_EQ(colors->FontOnSecondary(), Color(gColors[TokenColors::FONT_ON_SECONDARY]));
    EXPECT_EQ(colors->FontOnTertiary(), Color(gColors[TokenColors::FONT_ON_TERTIARY]));
    EXPECT_EQ(colors->FontOnFourth(), Color(gColors[TokenColors::FONT_ON_FOURTH]));
    EXPECT_EQ(colors->IconPrimary(), Color(gColors[TokenColors::ICON_PRIMARY]));
    EXPECT_EQ(colors->IconSecondary(), Color(gColors[TokenColors::ICON_SECONDARY]));
    EXPECT_EQ(colors->IconTertiary(), Color(gColors[TokenColors::ICON_TERTIARY]));
    EXPECT_EQ(colors->IconFourth(), Color(gColors[TokenColors::ICON_FOURTH]));
    EXPECT_EQ(colors->IconEmphasize(), Color(gColors[TokenColors::ICON_EMPHASIZE]));
    EXPECT_EQ(colors->IconSubEmphasize(), Color(gColors[TokenColors::ICON_SUB_EMPHASIZE]));
    EXPECT_EQ(colors->IconOnPrimary(), Color(gColors[TokenColors::ICON_ON_PRIMARY]));
    EXPECT_EQ(colors->IconOnSecondary(), Color(gColors[TokenColors::ICON_ON_SECONDARY]));
    EXPECT_EQ(colors->IconOnTertiary(), Color(gColors[TokenColors::ICON_ON_TERTIARY]));
    EXPECT_EQ(colors->IconOnFourth(), Color(gColors[TokenColors::ICON_ON_FOURTH]));
    EXPECT_EQ(colors->BackgroundPrimary(), Color(gColors[TokenColors::BACKGROUND_PRIMARY]));
    EXPECT_EQ(colors->BackgroundSecondary(), Color(gColors[TokenColors::BACKGROUND_SECONDARY]));
    EXPECT_EQ(colors->BackgroundTertiary(), Color(gColors[TokenColors::BACKGROUND_TERTIARY]));
    EXPECT_EQ(colors->BackgroundFourth(), Color(gColors[TokenColors::BACKGROUND_FOURTH]));
    EXPECT_EQ(colors->BackgroundEmphasize(), Color(gColors[TokenColors::BACKGROUND_EMPHASIZE]));
    EXPECT_EQ(colors->CompForegroundPrimary(), Color(gColors[TokenColors::COMP_FOREGROUND_PRIMARY]));
    EXPECT_EQ(colors->CompBackgroundPrimary(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY]));
    EXPECT_EQ(colors->CompBackgroundPrimaryTran(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY_TRAN]));
    EXPECT_EQ(colors->CompBackgroundPrimaryContrary(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY_CONTRARY]));
    EXPECT_EQ(colors->CompBackgroundGray(), Color(gColors[TokenColors::COMP_BACKGROUND_GRAY]));
    EXPECT_EQ(colors->CompBackgroundSecondary(), Color(gColors[TokenColors::COMP_BACKGROUND_SECONDARY]));
    EXPECT_EQ(colors->CompBackgroundTertiary(), Color(gColors[TokenColors::COMP_BACKGROUND_TERTIARY]));
    EXPECT_EQ(colors->CompBackgroundEmphasize(), Color(gColors[TokenColors::COMP_BACKGROUND_EMPHASIZE]));
    EXPECT_EQ(colors->CompBackgroundNeutral(), Color(gColors[TokenColors::COMP_BACKGROUND_NEUTRAL]));
    EXPECT_EQ(colors->CompEmphasizeSecondary(), Color(gColors[TokenColors::COMP_EMPHASIZE_SECONDARY]));
    EXPECT_EQ(colors->CompEmphasizeTertiary(), Color(gColors[TokenColors::COMP_EMPHASIZE_TERTIARY]));
    EXPECT_EQ(colors->CompDivider(), Color(gColors[TokenColors::COMP_DIVIDER]));
    EXPECT_EQ(colors->CompCommonContrary(), Color(gColors[TokenColors::COMP_COMMON_CONTRARY]));
    EXPECT_EQ(colors->CompBackgroundFocus(), Color(gColors[TokenColors::COMP_BACKGROUND_FOCUS]));
    EXPECT_EQ(colors->CompFocusedPrimary(), Color(gColors[TokenColors::COMP_FOCUSED_PRIMARY]));
    EXPECT_EQ(colors->CompFocusedSecondary(), Color(gColors[TokenColors::COMP_FOCUSED_SECONDARY]));
    EXPECT_EQ(colors->CompFocusedTertiary(), Color(gColors[TokenColors::COMP_FOCUSED_TERTIARY]));
    EXPECT_EQ(colors->InteractiveHover(), Color(gColors[TokenColors::INTERACTIVE_HOVER]));
    EXPECT_EQ(colors->InteractivePressed(), Color(gColors[TokenColors::INTERACTIVE_PRESSED]));
    EXPECT_EQ(colors->InteractiveFocus(), Color(gColors[TokenColors::INTERACTIVE_FOCUS]));
    EXPECT_EQ(colors->InteractiveActive(), Color(gColors[TokenColors::INTERACTIVE_ACTIVE]));
    EXPECT_EQ(colors->InteractiveSelect(), Color(gColors[TokenColors::INTERACTIVE_SELECT]));
    EXPECT_EQ(colors->InteractiveClick(), Color(gColors[TokenColors::INTERACTIVE_CLICK]));
}

/**
 * @tc.name: WithThemeTestNg017
 * @tc.desc: Get Theme Colors with COLOR_MODE_UNDEFINED color mode
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeTest017, TestSize.Level0)
{
    constexpr uint32_t UNDEFINED_THEME_ID = 30001;

    // Create theme with COLOR_MODE_UNDEFINED color mode
    auto theme = AceType::MakeRefPtr<TokenTheme>(UNDEFINED_THEME_ID);
    theme->SetColors(g_testProperty.tokenColors_);
    theme->SetDarkColors(g_testProperty.tokenColors_);
    theme->SetColorMode(ColorMode::COLOR_MODE_UNDEFINED);
    TokenThemeStorage::GetInstance()->CacheSet(theme);
    EXPECT_TRUE(theme);

    // Get theme and verify color mode
    auto cachedTheme = TokenThemeStorage::GetInstance()->CacheGet(UNDEFINED_THEME_ID);
    EXPECT_TRUE(cachedTheme);
    EXPECT_EQ(cachedTheme->GetColorMode(), ColorMode::COLOR_MODE_UNDEFINED);

    // Verify all theme colors
    auto colors = cachedTheme->Colors();
    EXPECT_TRUE(colors);
    auto gColors = g_testProperty.colors_;
    EXPECT_EQ(colors->Brand(), Color(gColors[TokenColors::BRAND]));
    EXPECT_EQ(colors->Warning(), Color(gColors[TokenColors::WARNING]));
    EXPECT_EQ(colors->Alert(), Color(gColors[TokenColors::ALERT]));
    EXPECT_EQ(colors->Confirm(), Color(gColors[TokenColors::CONFIRM]));
    EXPECT_EQ(colors->FontPrimary(), Color(gColors[TokenColors::FONT_PRIMARY]));
    EXPECT_EQ(colors->FontSecondary(), Color(gColors[TokenColors::FONT_SECONDARY]));
    EXPECT_EQ(colors->FontTertiary(), Color(gColors[TokenColors::FONT_TERTIARY]));
    EXPECT_EQ(colors->FontFourth(), Color(gColors[TokenColors::FONT_FOURTH]));
    EXPECT_EQ(colors->FontEmphasize(), Color(gColors[TokenColors::FONT_EMPHASIZE]));
    EXPECT_EQ(colors->FontOnPrimary(), Color(gColors[TokenColors::FONT_ON_PRIMARY]));
    EXPECT_EQ(colors->FontOnSecondary(), Color(gColors[TokenColors::FONT_ON_SECONDARY]));
    EXPECT_EQ(colors->FontOnTertiary(), Color(gColors[TokenColors::FONT_ON_TERTIARY]));
    EXPECT_EQ(colors->FontOnFourth(), Color(gColors[TokenColors::FONT_ON_FOURTH]));
    EXPECT_EQ(colors->IconPrimary(), Color(gColors[TokenColors::ICON_PRIMARY]));
    EXPECT_EQ(colors->IconSecondary(), Color(gColors[TokenColors::ICON_SECONDARY]));
    EXPECT_EQ(colors->IconTertiary(), Color(gColors[TokenColors::ICON_TERTIARY]));
    EXPECT_EQ(colors->IconFourth(), Color(gColors[TokenColors::ICON_FOURTH]));
    EXPECT_EQ(colors->IconEmphasize(), Color(gColors[TokenColors::ICON_EMPHASIZE]));
    EXPECT_EQ(colors->IconSubEmphasize(), Color(gColors[TokenColors::ICON_SUB_EMPHASIZE]));
    EXPECT_EQ(colors->IconOnPrimary(), Color(gColors[TokenColors::ICON_ON_PRIMARY]));
    EXPECT_EQ(colors->IconOnSecondary(), Color(gColors[TokenColors::ICON_ON_SECONDARY]));
    EXPECT_EQ(colors->IconOnTertiary(), Color(gColors[TokenColors::ICON_ON_TERTIARY]));
    EXPECT_EQ(colors->IconOnFourth(), Color(gColors[TokenColors::ICON_ON_FOURTH]));
    EXPECT_EQ(colors->BackgroundPrimary(), Color(gColors[TokenColors::BACKGROUND_PRIMARY]));
    EXPECT_EQ(colors->BackgroundSecondary(), Color(gColors[TokenColors::BACKGROUND_SECONDARY]));
    EXPECT_EQ(colors->BackgroundTertiary(), Color(gColors[TokenColors::BACKGROUND_TERTIARY]));
    EXPECT_EQ(colors->BackgroundFourth(), Color(gColors[TokenColors::BACKGROUND_FOURTH]));
    EXPECT_EQ(colors->BackgroundEmphasize(), Color(gColors[TokenColors::BACKGROUND_EMPHASIZE]));
    EXPECT_EQ(colors->CompForegroundPrimary(), Color(gColors[TokenColors::COMP_FOREGROUND_PRIMARY]));
    EXPECT_EQ(colors->CompBackgroundPrimary(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY]));
    EXPECT_EQ(colors->CompBackgroundPrimaryTran(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY_TRAN]));
    EXPECT_EQ(colors->CompBackgroundPrimaryContrary(), Color(gColors[TokenColors::COMP_BACKGROUND_PRIMARY_CONTRARY]));
    EXPECT_EQ(colors->CompBackgroundGray(), Color(gColors[TokenColors::COMP_BACKGROUND_GRAY]));
    EXPECT_EQ(colors->CompBackgroundSecondary(), Color(gColors[TokenColors::COMP_BACKGROUND_SECONDARY]));
    EXPECT_EQ(colors->CompBackgroundTertiary(), Color(gColors[TokenColors::COMP_BACKGROUND_TERTIARY]));
    EXPECT_EQ(colors->CompBackgroundEmphasize(), Color(gColors[TokenColors::COMP_BACKGROUND_EMPHASIZE]));
    EXPECT_EQ(colors->CompBackgroundNeutral(), Color(gColors[TokenColors::COMP_BACKGROUND_NEUTRAL]));
    EXPECT_EQ(colors->CompEmphasizeSecondary(), Color(gColors[TokenColors::COMP_EMPHASIZE_SECONDARY]));
    EXPECT_EQ(colors->CompEmphasizeTertiary(), Color(gColors[TokenColors::COMP_EMPHASIZE_TERTIARY]));
    EXPECT_EQ(colors->CompDivider(), Color(gColors[TokenColors::COMP_DIVIDER]));
    EXPECT_EQ(colors->CompCommonContrary(), Color(gColors[TokenColors::COMP_COMMON_CONTRARY]));
    EXPECT_EQ(colors->CompBackgroundFocus(), Color(gColors[TokenColors::COMP_BACKGROUND_FOCUS]));
    EXPECT_EQ(colors->CompFocusedPrimary(), Color(gColors[TokenColors::COMP_FOCUSED_PRIMARY]));
    EXPECT_EQ(colors->CompFocusedSecondary(), Color(gColors[TokenColors::COMP_FOCUSED_SECONDARY]));
    EXPECT_EQ(colors->CompFocusedTertiary(), Color(gColors[TokenColors::COMP_FOCUSED_TERTIARY]));
    EXPECT_EQ(colors->InteractiveHover(), Color(gColors[TokenColors::INTERACTIVE_HOVER]));
    EXPECT_EQ(colors->InteractivePressed(), Color(gColors[TokenColors::INTERACTIVE_PRESSED]));
    EXPECT_EQ(colors->InteractiveFocus(), Color(gColors[TokenColors::INTERACTIVE_FOCUS]));
    EXPECT_EQ(colors->InteractiveActive(), Color(gColors[TokenColors::INTERACTIVE_ACTIVE]));
    EXPECT_EQ(colors->InteractiveSelect(), Color(gColors[TokenColors::INTERACTIVE_SELECT]));
    EXPECT_EQ(colors->InteractiveClick(), Color(gColors[TokenColors::INTERACTIVE_CLICK]));
}

/**
 * @tc.name: WithThemeNodeTest001
 * @tc.desc: Test SetThemeScopeId basic functionality
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeNodeTest001, TestSize.Level0)
{
    // Create WithThemeNode and reset themeScopeId_ to 0
    auto withThemeNode = WithThemeNode::CreateWithThemeNode(60086);
    withThemeNode->themeScopeId_ = 0;
    
    // Test SetThemeScopeId when themeScopeId_ is 0
    withThemeNode->SetThemeScopeId(12345);
    EXPECT_EQ(withThemeNode->GetThemeScopeId(), 12345);
    
    // Test SetThemeScopeId when themeScopeId_ is not 0 (should not change)
    withThemeNode->SetThemeScopeId(67890);
    EXPECT_EQ(withThemeNode->GetThemeScopeId(), 12345);
}

/**
 * @tc.name: WithThemeNodeBuildStackTest001
 * @tc.desc: Verify current building node id is empty when no WithThemeNode is building
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeNodeBuildStackTest001, TestSize.Level1)
{
    EXPECT_FALSE(WithThemeNode::GetCurrentBuildingNodeId().has_value());
}

/**
 * @tc.name: WithThemeNodeBuildStackTest002
 * @tc.desc: Verify single WithThemeNode build pushes and pops node id
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeNodeBuildStackTest002, TestSize.Level1)
{
    constexpr int32_t singleThemeNodeId = 61001;
    constexpr int32_t observerNodeId = 61002;
    auto withThemeNode = WithThemeNode::CreateWithThemeNode(singleThemeNodeId);
    auto observerNode = AceType::MakeRefPtr<WithThemeBuildRecordNode>(observerNodeId);
    withThemeNode->AddChild(observerNode);

    withThemeNode->Build(nullptr);

    ASSERT_EQ(observerNode->observedBuildingNodeIds.size(), 1u);
    EXPECT_EQ(observerNode->observedBuildingNodeIds.front(), singleThemeNodeId);
    EXPECT_FALSE(WithThemeNode::GetCurrentBuildingNodeId().has_value());
}

/**
 * @tc.name: WithThemeNodeBuildStackTest003
 * @tc.desc: Verify nested WithThemeNode build always exposes the innermost node id
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, WithThemeNodeBuildStackTest003, TestSize.Level1)
{
    constexpr int32_t outerThemeNodeId = 62001;
    constexpr int32_t innerThemeNodeId = 62002;
    auto outerWithThemeNode = WithThemeNode::CreateWithThemeNode(outerThemeNodeId);
    auto innerWithThemeNode = WithThemeNode::CreateWithThemeNode(innerThemeNodeId);
    auto beforeInnerObserver = AceType::MakeRefPtr<WithThemeBuildRecordNode>(62003);
    auto innerObserver = AceType::MakeRefPtr<WithThemeBuildRecordNode>(62004);
    auto afterInnerObserver = AceType::MakeRefPtr<WithThemeBuildRecordNode>(62005);

    innerWithThemeNode->AddChild(innerObserver);
    outerWithThemeNode->AddChild(beforeInnerObserver);
    outerWithThemeNode->AddChild(innerWithThemeNode);
    outerWithThemeNode->AddChild(afterInnerObserver);

    outerWithThemeNode->Build(nullptr);

    ASSERT_EQ(beforeInnerObserver->observedBuildingNodeIds.size(), 1u);
    ASSERT_EQ(innerObserver->observedBuildingNodeIds.size(), 1u);
    ASSERT_EQ(afterInnerObserver->observedBuildingNodeIds.size(), 1u);
    EXPECT_EQ(beforeInnerObserver->observedBuildingNodeIds.front(), outerThemeNodeId);
    EXPECT_EQ(innerObserver->observedBuildingNodeIds.front(), innerThemeNodeId);
    EXPECT_EQ(afterInnerObserver->observedBuildingNodeIds.front(), outerThemeNodeId);
    EXPECT_FALSE(WithThemeNode::GetCurrentBuildingNodeId().has_value());
}

/**
 * @tc.name: CreateSystemTokenThemeWithoutSpecifiedId001
 * @tc.desc: When specifiedThemeId is empty, CreateSystemTokenTheme uses the system theme id
 *           derived from colorMode and fills colors via the single-arg GetColor overload
 *           (legacy path unaffected by the colorMode-aware GetColor change).
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, CreateSystemTokenThemeWithoutSpecifiedId001, TestSize.Level0)
{
    // Set up container -> pipeline -> themeManager -> themeConstants chain so
    // CreateSystemTokenTheme can reach themeConstants->GetColor.
    MockPipelineContext::SetUp();
    auto pipeline = MockPipelineContext::GetCurrent();
    MockContainer::SetUp(pipeline);
    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto themeConstants = AceType::MakeRefPtr<ThemeConstants>(nullptr);
    pipeline->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetThemeConstants()).WillRepeatedly(Return(themeConstants));

    // Legacy path: do not pass specifiedThemeId. Expected themeId = SYSTEM_THEME_DARK_ID.
    auto theme = TokenThemeStorage::GetInstance()->CreateSystemTokenTheme(ColorMode::DARK);
    ASSERT_TRUE(theme);
    EXPECT_EQ(theme->GetId(), TokenThemeStorage::SYSTEM_THEME_DARK_ID);

    // Both colors and darkColors vectors must be fully filled (TOTAL_NUMBER entries).
    // private members are exposed via the test macro; access them directly since
    // Colors() depends on the static IsDarkMode() which is not controlled here.
    ASSERT_TRUE(theme->colors_);
    ASSERT_TRUE(theme->darkColors_);
    // Mock GetColor returns Color::RED when no theme style is loaded.
    EXPECT_EQ(theme->colors_->Brand(), Color::RED);
    EXPECT_EQ(theme->darkColors_->Brand(), Color::RED);

    pipeline->SetThemeManager(nullptr);
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: CreateSystemTokenThemeWithSpecifiedId001
 * @tc.desc: When specifiedThemeId has a value, CreateSystemTokenTheme uses the specified id
 *           and fills colors via the colorMode-aware GetColor overload (new scenario path).
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, CreateSystemTokenThemeWithSpecifiedId001, TestSize.Level0)
{
    constexpr int32_t SPECIFIED_THEME_ID = 50001;

    MockPipelineContext::SetUp();
    auto pipeline = MockPipelineContext::GetCurrent();
    MockContainer::SetUp(pipeline);
    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto themeConstants = AceType::MakeRefPtr<ThemeConstants>(nullptr);
    pipeline->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetThemeConstants()).WillRepeatedly(Return(themeConstants));

    // New scenario: pass specifiedThemeId. Expected themeId = SPECIFIED_THEME_ID (not system id).
    std::optional<int32_t> specifiedId = SPECIFIED_THEME_ID;
    auto theme = TokenThemeStorage::GetInstance()->CreateSystemTokenTheme(ColorMode::DARK, specifiedId);
    ASSERT_TRUE(theme);
    EXPECT_EQ(theme->GetId(), SPECIFIED_THEME_ID);
    EXPECT_NE(theme->GetId(), TokenThemeStorage::SYSTEM_THEME_DARK_ID);

    ASSERT_TRUE(theme->colors_);
    ASSERT_TRUE(theme->darkColors_);
    EXPECT_EQ(theme->colors_->Brand(), Color::RED);
    EXPECT_EQ(theme->darkColors_->Brand(), Color::RED);

    pipeline->SetThemeManager(nullptr);
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: CacheResetColorForSkin001
 * @tc.desc: CacheResetColorForSkin with empty cache does not crash and keeps the cache empty.
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, CacheResetColorForSkin003, TestSize.Level0)
{
    auto* storage = TokenThemeStorage::GetInstance();
    storage->CacheClear();
    storage->defaultDarkTheme_ = nullptr;
    storage->defaultLightTheme_ = nullptr;
    storage->systemTokenThemeCreated_[static_cast<uint32_t>(ColorMode::DARK)] = false;
    storage->systemTokenThemeCreated_[static_cast<uint32_t>(ColorMode::LIGHT)] = false;

    // container is not inited, system theme cannot be created
    storage->CacheResetColorForSkin();

    EXPECT_EQ(storage->themeCache_.size(), 0);
}

/**
 * @tc.name: UpdateInstanceDefaultThemeSkipWhenNoInstanceTheme001
 * @tc.desc: When no instance theme is cached for the instanceId, UpdateInstanceDefaultTheme
 *           should skip rebuilding and must NOT create a new entry in instanceDefaultThemerMap_,
 *           so that dark/light switching is not overwritten by a freshly built instance theme.
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, UpdateInstanceDefaultThemeSkipWhenNoInstanceTheme001, TestSize.Level0)
{
    constexpr int32_t TEST_INSTANCE_ID = 100001;

    // Set up container -> pipeline -> themeManager -> themeConstants chain so that
    // CreateSystemTokenTheme would return a non-null theme IF it were called.
    MockPipelineContext::SetUp();
    auto pipeline = MockPipelineContext::GetCurrent();
    MockContainer::SetUp(pipeline);
    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto themeConstants = AceType::MakeRefPtr<ThemeConstants>(nullptr);
    pipeline->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetThemeConstants()).WillRepeatedly(Return(themeConstants));

    auto storage = TokenThemeStorage::GetInstance();
    storage->ClearAllInstanceBrandColors();

    // Precondition: no instance theme cached for TEST_INSTANCE_ID.
    EXPECT_EQ(storage->instanceDefaultThemerMap_.count(TEST_INSTANCE_ID), 0);

    // With the fix, the absent path skips rebuild and returns early instead of
    // unconditionally creating instanceDefaultThemerMap_[TEST_INSTANCE_ID].
    storage->UpdateInstanceDefaultTheme(TEST_INSTANCE_ID);

    // No entry should be created: the instance must keep falling back to the default theme.
    EXPECT_EQ(storage->instanceDefaultThemerMap_.count(TEST_INSTANCE_ID), 0);
    EXPECT_EQ(storage->GetDefaultThemeWithInstance(TEST_INSTANCE_ID), storage->GetDefaultTheme());

    storage->ClearAllInstanceBrandColors();
    pipeline->SetThemeManager(nullptr);
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: UpdateInstanceDefaultThemeRefreshWhenInstanceThemeExists001
 * @tc.desc: When an instance theme is already cached (created via StoreInstanceBrandColor),
 *           UpdateInstanceDefaultTheme should refresh it in place (it->second = theme) and
 *           must NOT erase the entry when the rebuilt theme is non-null.
 * @tc.type: FUNC
 */
HWTEST_F(WithThemeTestNg, UpdateInstanceDefaultThemeRefreshWhenInstanceThemeExists001, TestSize.Level0)
{
    constexpr int32_t TEST_INSTANCE_ID = 100002;

    MockPipelineContext::SetUp();
    auto pipeline = MockPipelineContext::GetCurrent();
    MockContainer::SetUp(pipeline);
    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto themeConstants = AceType::MakeRefPtr<ThemeConstants>(nullptr);
    pipeline->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetThemeConstants()).WillRepeatedly(Return(themeConstants));

    auto storage = TokenThemeStorage::GetInstance();
    storage->ClearAllInstanceBrandColors();

    // Cache an instance theme by storing a brand color (StoreInstanceBrandColor creates
    // instanceDefaultThemerMap_[TEST_INSTANCE_ID] via CreateSystemTokenTheme).
    NG::BrandColorInfo info;
    info.brandColor = Color::RED;
    info.colorStrategy = NG::BrandColorStrategy::BRAND_COLOR_FOLLOW_SYSTEM;
    storage->StoreInstanceBrandColor(TEST_INSTANCE_ID, info);
    ASSERT_EQ(storage->instanceDefaultThemerMap_.count(TEST_INSTANCE_ID), 1);
    ASSERT_TRUE(storage->instanceDefaultThemerMap_[TEST_INSTANCE_ID]);

    // Refresh in place: entry must remain (not erased) and still hold a valid theme.
    storage->UpdateInstanceDefaultTheme(TEST_INSTANCE_ID);
    EXPECT_EQ(storage->instanceDefaultThemerMap_.count(TEST_INSTANCE_ID), 1);
    EXPECT_TRUE(storage->instanceDefaultThemerMap_[TEST_INSTANCE_ID]);

    // The instance theme must be returned by GetDefaultThemeWithInstance, not the default.
    EXPECT_NE(storage->GetDefaultThemeWithInstance(TEST_INSTANCE_ID), storage->GetDefaultTheme());

    storage->ClearAllInstanceBrandColors();
    pipeline->SetThemeManager(nullptr);
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
}
} //namespace OHOS::Ace::NG
