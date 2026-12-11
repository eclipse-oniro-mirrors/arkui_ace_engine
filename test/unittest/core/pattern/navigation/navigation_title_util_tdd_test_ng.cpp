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
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/navigation_bar/navigation_bar_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_property.h" 
#include "core/components_ng/pattern/navigation/navigation_title_util.h"
#include "core/components_ng/pattern/navigation/title_bar_node.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_group_node.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
// MENU_LIGHT_THEME_SCOPE_ID / MENU_DARK_THEME_SCOPE_ID in navigation_title_util.cpp
constexpr int32_t MENU_LIGHT_THEME_SCOPE_ID = -100000000;
constexpr int32_t MENU_DARK_THEME_SCOPE_ID = -100000001;

void MockNavigationBarTheme(const RefPtr<NavigationBarTheme>& theme)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(theme));
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

RefPtr<TitleBarNode> CreateTitleBarNode()
{
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    return titleBarNode;
}

RefPtr<NavDestinationGroupNode> CreateNavDestination(const bool withPattern)
{
    if (withPattern) {
        return NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    }
    return NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<Pattern>(); });
}
} // namespace

class NavigationTitleUtilTddTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        MockNavigationBarTheme(AceType::MakeRefPtr<NavigationBarTheme>());
    }

    static void TearDownTestSuite()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: TitleUtilEnsureNodeThemeScopeId001
 * @tc.desc: EnsureNodeThemeScopeId assigns the light/dark menu theme scope id to the node
 * @tc.type: FUNC
 */
HWTEST_F(NavigationTitleUtilTddTestNg, TitleUtilEnsureNodeThemeScopeId001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(
        "MenuItem", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);

    NavigationTitleUtil::EnsureNodeThemeScopeId(node, ColorMode::LIGHT);
    EXPECT_EQ(node->GetThemeScopeId(), MENU_LIGHT_THEME_SCOPE_ID);

    NavigationTitleUtil::EnsureNodeThemeScopeId(node, ColorMode::DARK);
    EXPECT_EQ(node->GetThemeScopeId(), MENU_DARK_THEME_SCOPE_ID);
}

/**
 * @tc.name: TitleUtilCreateBarItemIconNode001
 * @tc.desc: CreateBarItemIconNode builds a symbol node for a symbol icon and an image node with
 *           fill color and ideal size for a plain icon
 * @tc.type: FUNC
 */
HWTEST_F(NavigationTitleUtilTddTestNg, TitleUtilCreateBarItemIconNode001, TestSize.Level1)
{
    auto theme = AceType::MakeRefPtr<NavigationBarTheme>();
    ASSERT_NE(theme, nullptr);

    // Plain icon: an image node with image source info and user defined ideal size.
    NG::BarItem barItem;
    barItem.icon = "icon.png";
    auto iconNode = NavigationTitleUtil::CreateBarItemIconNode(barItem, true, theme);
    ASSERT_NE(iconNode, nullptr);
    EXPECT_EQ(iconNode->GetTag(), V2::IMAGE_ETS_TAG);
    auto imageLayoutProperty = iconNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(imageLayoutProperty, nullptr);
    EXPECT_TRUE(imageLayoutProperty->GetImageSourceInfoValue(ImageSourceInfo()).IsValid());
    const auto& calcLayout = imageLayoutProperty->GetCalcLayoutConstraint();
    ASSERT_NE(calcLayout, nullptr);
    ASSERT_TRUE(calcLayout->selfIdealSize.has_value());
    EXPECT_TRUE(calcLayout->selfIdealSize->Width().has_value());
    EXPECT_TRUE(calcLayout->selfIdealSize->Height().has_value());

    // Symbol icon: a text node with symbol color list.
    NG::BarItem symbolItem;
    symbolItem.icon = "symbol.png";
    symbolItem.iconSymbol = [](const WeakPtr<NG::FrameNode>& node) {};
    auto symbolNode = NavigationTitleUtil::CreateBarItemIconNode(symbolItem, true, theme);
    ASSERT_NE(symbolNode, nullptr);
    EXPECT_EQ(symbolNode->GetTag(), V2::SYMBOL_ETS_TAG);
    auto symbolProperty = symbolNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(symbolProperty, nullptr);
    EXPECT_TRUE(symbolProperty->GetSymbolColorListValue({}).size() > 0);
}

/**
 * @tc.name: TitleUtilCreateOrUpdateSubtitle001
 * @tc.desc: CreateOrUpdateSubtitle creates, updates and removes the subtitle node
 * @tc.type: FUNC
 */
HWTEST_F(NavigationTitleUtilTddTestNg, TitleUtilCreateOrUpdateSubtitle001, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    NG::NavigationTitleInfo titleInfo;
    titleInfo.hasSubTitle = true;
    titleInfo.subtitle = "subtitle";

    // No subtitle yet: created and attached to the title bar.
    NavigationTitleUtil::CreateOrUpdateSubtitle(titleBarNode, titleInfo);
    auto subtitle = AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle());
    ASSERT_NE(subtitle, nullptr);
    EXPECT_EQ(subtitle->GetTag(), V2::TEXT_ETS_TAG);
    EXPECT_EQ(subtitle->GetLayoutProperty<TextLayoutProperty>()->GetContentValue(u""), u"subtitle");

    // Existing subtitle: content updated in place.
    titleInfo.subtitle = "newSubtitle";
    NavigationTitleUtil::CreateOrUpdateSubtitle(titleBarNode, titleInfo);
    subtitle = AceType::DynamicCast<FrameNode>(titleBarNode->GetSubtitle());
    ASSERT_NE(subtitle, nullptr);
    EXPECT_EQ(subtitle->GetLayoutProperty<TextLayoutProperty>()->GetContentValue(u""), u"newSubtitle");

    // hasSubTitle false: subtitle removed.
    titleInfo.hasSubTitle = false;
    NavigationTitleUtil::CreateOrUpdateSubtitle(titleBarNode, titleInfo);
    EXPECT_EQ(titleBarNode->GetSubtitle(), nullptr);
}

/**
 * @tc.name: TitleUtilCreateMenuItems001
 * @tc.desc: CreateMenuItems adds one menu item node per bar item when they fit and returns
 *           nullptr when the more button build fails on a patternless node
 * @tc.type: FUNC
 */
HWTEST_F(NavigationTitleUtilTddTestNg, TitleUtilCreateMenuItems001, TestSize.Level1)
{
    auto theme = AceType::MakeRefPtr<NavigationBarTheme>();
    ASSERT_NE(theme, nullptr);
    theme->mostMenuItemCountInBar_ = 8; // two items fit without a more button
    MockNavigationBarTheme(theme);

    auto navDestination = CreateNavDestination(true);
    ASSERT_NE(navDestination, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    navDestination->titleBarNode_ = titleBarNode;
    auto menuNodeId = ElementRegister::GetInstance()->MakeUniqueId();

    std::vector<NG::BarItem> menuItems(2);
    menuItems[0].text = "item0";
    menuItems[0].icon = "icon0.png";
    menuItems[1].text = "item1";
    menuItems[1].icon = "icon1.png";
    auto menuNode = NavigationTitleUtil::CreateMenuItems(
        menuNodeId, menuItems, navDestination, true, "field", "parentId");
    ASSERT_NE(menuNode, nullptr);
    EXPECT_EQ(menuNode->GetChildren().size(), 2u);
    auto rowProperty = menuNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(rowProperty, nullptr);
    EXPECT_EQ(rowProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::SPACE_BETWEEN);

    // More-button path on a node without a NavDestinationPattern: build fails, returns nullptr.
    theme->mostMenuItemCountInBar_ = 0; // one item always overflows
    auto patternless = CreateNavDestination(false);
    ASSERT_NE(patternless, nullptr);
    patternless->titleBarNode_ = titleBarNode;
    auto failedMenu = NavigationTitleUtil::CreateMenuItems(
        ElementRegister::GetInstance()->MakeUniqueId(), menuItems, patternless, true, "field", "parentId");
    EXPECT_EQ(failedMenu, nullptr);
}
} // namespace OHOS::Ace::NG
