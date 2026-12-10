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
#include "tabs_test_ng.h"

#include "core/components_ng/base/inspector_filter.h"
#include "core/animation/curves.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/swiper/swiper_layout_property.h"
#include "core/components_ng/pattern/swiper/swiper_paint_property.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t INVALID_ELEMENT_ID = -1;
} // namespace

class TabsNodeTddTestNg : public TabsTestNg {};

/**
 * @tc.name: GettersWithoutChildNodes001
 * @tc.desc: All TabsNode getters return defaults when child ids are unset or unresolvable.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, GettersWithoutChildNodes001, TestSize.Level1)
{
    auto tabsNode = AceType::MakeRefPtr<TabsNode>(V2::TABS_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsPattern>(), false);
    ASSERT_NE(tabsNode, nullptr);

    // Ids unset -> early returns.
    EXPECT_TRUE(tabsNode->Scrollable());
    auto curve = Curves::LINEAR;
    EXPECT_EQ(tabsNode->GetAnimationCurve(curve), curve);
    EXPECT_EQ(tabsNode->GetAnimationCurveStr(curve), curve->ToString());
    EXPECT_EQ(tabsNode->GetAnimationDuration(), 0);
    EXPECT_EQ(tabsNode->GetIndex(), 0);
    EXPECT_EQ(tabsNode->GetTabBarMode(), TabBarMode::FIXED);
    EXPECT_EQ(tabsNode->GetBarWidth(), 0.0_vp);
    EXPECT_FALSE(tabsNode->GetBarAdaptiveHeight());
    EXPECT_EQ(tabsNode->GetBarHeight(), 0.0_vp);
    EXPECT_TRUE(tabsNode->GetFadingEdge());
    EXPECT_TRUE(tabsNode->GetEdgeEffect() == "EdgeEffect::SPRING");

    // Ids set but nodes not registered -> CHECK_NULL_RETURN defaults.
    tabsNode->tabBarId_ = INVALID_ELEMENT_ID;
    tabsNode->swiperId_ = INVALID_ELEMENT_ID;
    EXPECT_EQ(tabsNode->GetAnimationCurve(curve), curve);
    EXPECT_EQ(tabsNode->GetAnimationDuration(), 0);
    EXPECT_EQ(tabsNode->GetIndex(), 0);
    EXPECT_EQ(tabsNode->GetTabBarMode(), TabBarMode::FIXED);
    EXPECT_EQ(tabsNode->GetBarWidth(), 0.0_vp);
    EXPECT_EQ(tabsNode->GetBarHeight(), 0.0_vp);
    EXPECT_EQ(tabsNode->GetBarBackgroundColor(), Color::BLACK.BlendOpacity(0.0f));
    EXPECT_EQ(tabsNode->GetBarBackgroundBlurStyle(), BlurStyle::NO_MATERIAL);
    EXPECT_NE(tabsNode->GetBarBackgroundBlurStyleOptions(), nullptr);
    EXPECT_NE(tabsNode->GetBarBackgroundEffect(), nullptr);
    EXPECT_TRUE(tabsNode->GetFadingEdge());
    BarGridColumnOptions defaultOption;
    EXPECT_EQ(tabsNode->GetBarGridAlign().sm, defaultOption.sm);
    EXPECT_EQ(tabsNode->GetScrollableBarModeOptions().margin, defaultOption.margin);
    EXPECT_TRUE(tabsNode->GetEdgeEffect() == "EdgeEffect::SPRING");
}

/**
 * @tc.name: GettersWithChildNodes001
 * @tc.desc: Getters resolve values from tab bar / swiper children when present.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, GettersWithChildNodes001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);

    // Scrollable follows swiper disable-swipe property.
    swiperLayoutProperty_->UpdateDisableSwipe(false);
    EXPECT_TRUE(frameNode_->Scrollable());
    swiperLayoutProperty_->UpdateDisableSwipe(true);
    EXPECT_FALSE(frameNode_->Scrollable());

    // Animation curve resolves from swiper paint property.
    auto curve = Curves::LINEAR;
    swiperPaintProperty_->UpdateCurve(nullptr);
    EXPECT_EQ(frameNode_->GetAnimationCurve(curve), curve);
    swiperPaintProperty_->UpdateCurve(curve);
    EXPECT_EQ(frameNode_->GetAnimationCurve(curve), curve);

    // Animation duration resolves from tab bar pattern.
    tabBarPattern_->animationDuration_ = 300;
    EXPECT_EQ(frameNode_->GetAnimationDuration(), 300);

    // Index resolves from swiper layout property.
    swiperLayoutProperty_->UpdateIndex(2);
    EXPECT_EQ(frameNode_->GetIndex(), 2);

    // Tab bar mode resolves from tab bar layout property.
    tabBarLayoutProperty_->UpdateTabBarMode(TabBarMode::SCROLLABLE);
    EXPECT_EQ(frameNode_->GetTabBarMode(), TabBarMode::SCROLLABLE);

    // Bar background color resolves from render context.
    Color expectColor(Color::FromARGB(255, 255, 0, 0));
    tabBarNode_->GetRenderContext()->UpdateBackgroundColor(expectColor);
    EXPECT_EQ(frameNode_->GetBarBackgroundColor(), expectColor);

    // Bar background blur style resolves from render context.
    BlurStyleOption blurOption;
    blurOption.blurStyle = BlurStyle::COMPONENT_THICK;
    tabBarNode_->GetRenderContext()->UpdateBackBlurStyle(blurOption);
    EXPECT_EQ(frameNode_->GetBarBackgroundBlurStyle(), BlurStyle::COMPONENT_THICK);
    EXPECT_NE(frameNode_->GetBarBackgroundBlurStyleOptions(), nullptr);

    // Fading edge resolves from tab bar paint property.
    tabBarPaintProperty_->UpdateFadingEdge(false);
    EXPECT_FALSE(frameNode_->GetFadingEdge());
}

/**
 * @tc.name: GetEdgeEffectBranches001
 * @tc.desc: GetEdgeEffect maps each EdgeEffect value to its string form.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, GetEdgeEffectBranches001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(swiperPaintProperty_, nullptr);

    swiperPaintProperty_->UpdateEdgeEffect(EdgeEffect::FADE);
    EXPECT_EQ(frameNode_->GetEdgeEffect(), "EdgeEffect::FADE");
    swiperPaintProperty_->UpdateEdgeEffect(EdgeEffect::NONE);
    EXPECT_EQ(frameNode_->GetEdgeEffect(), "EdgeEffect::NONE");
    swiperPaintProperty_->UpdateEdgeEffect(EdgeEffect::SPRING);
    EXPECT_EQ(frameNode_->GetEdgeEffect(), "EdgeEffect::SPRING");
}

/**
 * @tc.name: GetAnimationModeBranches001
 * @tc.desc: GetAnimationMode maps each TabAnimateMode to its string form; null pattern returns default.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, GetAnimationModeBranches001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);

    pattern_->SetAnimateMode(TabAnimateMode::ACTION_FIRST);
    EXPECT_EQ(frameNode_->GetAnimationMode(), "AnimationMode.ACTION_FIRST");
    pattern_->SetAnimateMode(TabAnimateMode::NO_ANIMATION);
    EXPECT_EQ(frameNode_->GetAnimationMode(), "AnimationMode.NO_ANIMATION");
    pattern_->SetAnimateMode(TabAnimateMode::CONTENT_FIRST_WITH_JUMP);
    EXPECT_EQ(frameNode_->GetAnimationMode(), "AnimationMode.CONTENT_FIRST_WITH_JUMP");
    pattern_->SetAnimateMode(TabAnimateMode::ACTION_FIRST_WITH_JUMP);
    EXPECT_EQ(frameNode_->GetAnimationMode(), "AnimationMode.ACTION_FIRST_WITH_JUMP");
    pattern_->SetAnimateMode(TabAnimateMode::CONTENT_FIRST);
    EXPECT_EQ(frameNode_->GetAnimationMode(), "AnimationMode.CONTENT_FIRST");

    // Pattern of a non-tabs node cannot be fetched -> default string.
    auto plainNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto plainTabs = AceType::MakeRefPtr<TabsNode>(V2::TABS_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), false);
    EXPECT_EQ(plainTabs->GetAnimationMode(), "AnimationMode.CONTENT_FIRST");
    EXPECT_NE(plainNode, nullptr);
}

/**
 * @tc.name: GetBarBackgroundEffectGrayscale001
 * @tc.desc: GetBarBackgroundEffect serializes grayscale when more than one stop is provided.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, GetBarBackgroundEffectGrayscale001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(tabBarNode_, nullptr);

    EffectOption option;
    option.radius = Dimension(10.0f);
    option.blurOption.grayscale = { 0.2f, 0.8f };
    tabBarNode_->GetRenderContext()->UpdateBackgroundEffect(option);
    auto jsonEffect = frameNode_->GetBarBackgroundEffect();
    ASSERT_NE(jsonEffect, nullptr);
    EXPECT_EQ(jsonEffect->GetString("blurOption"), "[0.200000,0.800000]");

    option.blurOption.grayscale = { 0.2f };
    tabBarNode_->GetRenderContext()->UpdateBackgroundEffect(option);
    jsonEffect = frameNode_->GetBarBackgroundEffect();
    ASSERT_NE(jsonEffect, nullptr);
    EXPECT_EQ(jsonEffect->GetString("blurOption"), "[0,0]");
}

/**
 * @tc.name: ToJsonValueFastFilter001
 * @tc.desc: ToJsonValue writes only fixed attrs when the inspector filter is fast.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, ToJsonValueFastFilter001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);

    InspectorFilter filter;
    filter.AddFilterAttr("scrollable");
    auto json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_TRUE(json->Contains("scrollable"));
    EXPECT_FALSE(json->Contains("barWidth"));
}

/**
 * @tc.name: ToJsonValueScrollableOptions001
 * @tc.desc: ToJsonValue emits layout style variants and adaptive bar height.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, ToJsonValueScrollableOptions001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    TabsModelNG::SetTabBarMode(AceType::RawPtr(frameNode_), TabBarMode::SCROLLABLE);
    ScrollableBarModeOptions options;
    options.margin = Dimension(10.0f);
    options.nonScrollableLayoutStyle = LayoutStyle::SPACE_BETWEEN_OR_CENTER;
    TabsModelNG::SetScrollableBarModeOptions(AceType::RawPtr(frameNode_), options);
    TabsModelNG::SetBarAdaptiveHeight(AceType::RawPtr(frameNode_), true);
    CreateTabsDone(model);

    InspectorFilter filter;
    auto json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("barHeight"), "auto");
    EXPECT_TRUE(json->GetString("barMode").find("SPACE_BETWEEN_OR_CENTER") != std::string::npos);

    options.nonScrollableLayoutStyle = LayoutStyle::ALWAYS_AVERAGE_SPLIT;
    TabsModelNG::SetScrollableBarModeOptions(AceType::RawPtr(frameNode_), options);
    json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_TRUE(json->GetString("barMode").find("ALWAYS_AVERAGE_SPLIT") != std::string::npos);

    options.nonScrollableLayoutStyle = LayoutStyle::ALWAYS_CENTER;
    TabsModelNG::SetScrollableBarModeOptions(AceType::RawPtr(frameNode_), options);
    json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_TRUE(json->GetString("barMode").find("ALWAYS_CENTER") != std::string::npos);
}

/**
 * @tc.name: SidebarInfoToJsonValueBranches001
 * @tc.desc: Sidebar info json covers TOP/SIDEBAR/SIDEBAR_ADAPTABLE styles and sidebar position.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, SidebarInfoToJsonValueBranches001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(layoutProperty_, nullptr);

    InspectorFilter filter;
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::TOP);
    auto json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("barStyle"), "TabBarStyle.TOP");

    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("barStyle"), "TabBarStyle.SIDEBAR");

    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR_ADAPTABLE);
    json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("barStyle"), "TabBarStyle.SIDEBAR_ADAPTABLE");

    layoutProperty_->UpdateSidebarPosition(BarPosition::END);
    json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("sidebarPosition"), "BarPosition.End");
}

/**
 * @tc.name: SidebarInfoToJsonValueBranches002
 * @tc.desc: Sidebar info json covers searchable options, breakpoints and sidebar colors.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, SidebarInfoToJsonValueBranches002, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);

    pattern_->showSidebarControlButton_ = true;
    pattern_->sidebarHeaderNode_ = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());

    TabsSidebarSearchableOptions searchable;
    searchable.isNull = false;
    searchable.searchText = "abc";
    searchable.placeholder = "search";
    searchable.searchCallback = [](const std::string&) {};
    searchable.searchFilter = [](int32_t, const std::string&) { return true; };
    pattern_->SetTabsSidebarSearchableOptions(searchable);

    TabBarDisplayModeBreakpoint breakpoint;
    breakpoint.isNull = false;
    breakpoint.sm = TabBarDisplayMode::SIDEBAR;
    breakpoint.md = TabBarDisplayMode::TOP_TABBAR;
    breakpoint.lg = TabBarDisplayMode::BOTTOMTABBAR;
    layoutProperty_->UpdateBarDisplayModeBreakpoint(breakpoint);

    layoutProperty_->UpdateSidebarSelectedIconColor(Color::RED);
    layoutProperty_->UpdateSidebarSelectedTextColor(Color::BLUE);
    layoutProperty_->UpdateSidebarUnselectedIconColor(Color::GREEN);
    layoutProperty_->UpdateSidebarUnselectedTextColor(Color::GRAY);
    Color boardColor(Color::FromARGB(255, 255, 165, 0));
    layoutProperty_->UpdateSidebarSelectedBoardColor(boardColor);

    InspectorFilter filter;
    auto json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("showSidebarControlButton"), "true");
    EXPECT_EQ(json->GetString("sidebarHeader"), "hasHeader");
    auto searchableJson = json->GetValue("sidebarSearchable");
    EXPECT_EQ(searchableJson->GetString("searchText"), "abc");
    EXPECT_EQ(searchableJson->GetString("searchCallback"), "set");
    EXPECT_EQ(searchableJson->GetString("searchFilter"), "set");
    auto breakpointJson = json->GetValue("barDisplayModeBreakpoint");
    EXPECT_EQ(breakpointJson->GetString("sm"), "TabBarDisplayMode.SIDEBAR");
    EXPECT_EQ(breakpointJson->GetString("md"), "TabBarDisplayMode.TOP_TABBAR");
    EXPECT_EQ(breakpointJson->GetString("lg"), "TabBarDisplayMode.BOTTOM_TABBAR");
    EXPECT_EQ(json->GetString("sidebarSelectedIconColor"), Color::RED.ColorToString());
    EXPECT_EQ(json->GetString("sidebarUnselectedTextColor"), Color::GRAY.ColorToString());
    EXPECT_EQ(json->GetString("sidebarSelectedBoardColor"), boardColor.ColorToString());

    // Reset to defaults -> null representations.
    TabsSidebarSearchableOptions nullSearchable;
    pattern_->SetTabsSidebarSearchableOptions(nullSearchable);
    layoutProperty_->ResetBarDisplayModeBreakpoint();
    layoutProperty_->ResetSidebarSelectedIconColor();
    layoutProperty_->ResetSidebarSelectedTextColor();
    layoutProperty_->ResetSidebarUnselectedIconColor();
    layoutProperty_->ResetSidebarUnselectedTextColor();
    layoutProperty_->ResetSidebarSelectedBoardColor();
    json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("sidebarSearchable"), "null");
    EXPECT_EQ(json->GetString("barDisplayModeBreakpoint"), "null");
    EXPECT_EQ(json->GetString("sidebarSelectedIconColor"), "null");
    EXPECT_EQ(json->GetString("sidebarSelectedTextColor"), "null");
    EXPECT_EQ(json->GetString("sidebarUnselectedIconColor"), "null");
    EXPECT_EQ(json->GetString("sidebarUnselectedTextColor"), "null");
    EXPECT_EQ(json->GetString("sidebarSelectedBoardColor"), "null");
}

/**
 * @tc.name: TabViewCustomizationToJsonValue001
 * @tc.desc: Tab view customization json covers visibility/section/order maps.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, TabViewCustomizationToJsonValue001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);

    // No customization applied -> "null".
    InspectorFilter filter;
    auto json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("tabViewCustomization"), "null");

    TabViewCustomization customization;
    customization.visibilityMap[0] = TabVisibility::HIDDEN;
    customization.visibilityMap[1] = TabVisibility::VISIBLE;
    SidebarSection section;
    section.title = "section";
    section.order = 2;
    section.titleStyle = SidebarSectionTitleStyle::EMPHASIZED;
    customization.sectionMap[0] = section;
    SidebarSection sectionNoOrder;
    sectionNoOrder.title = "section2";
    customization.sectionMap[1] = sectionNoOrder;
    customization.orderMap[0] = 3;
    pattern_->appliedTabViewCustomization_ = customization;

    json = JsonUtil::Create(true);
    frameNode_->ToJsonValue(json, filter);
    auto customizationJson = json->GetValue("tabViewCustomization");
    ASSERT_NE(customizationJson, nullptr);
    auto visibilityJson = customizationJson->GetValue("visibilityMap");
    EXPECT_EQ(visibilityJson->GetString("0"), "TabVisibility.HIDDEN");
    EXPECT_EQ(visibilityJson->GetString("1"), "TabVisibility.VISIBLE");
    auto sectionJson = customizationJson->GetValue("sectionMap");
    EXPECT_EQ(sectionJson->GetValue("0")->GetString("title"), "section");
    EXPECT_EQ(sectionJson->GetValue("0")->GetString("order"), "2");
    EXPECT_EQ(sectionJson->GetValue("0")->GetString("titleStyle"), "SidebarSectionTitleStyle.EMPHASIZED");
    EXPECT_EQ(sectionJson->GetValue("1")->GetString("title"), "section2");
    auto orderJson = customizationJson->GetValue("orderMap");
    EXPECT_EQ(orderJson->GetInt("0"), 3);
}

/**
 * @tc.name: AddChildToGroupBranches001
 * @tc.desc: AddChildToGroup ignores duplicates and mounts to swiper when available.
 * @tc.type: FUNC
 */
HWTEST_F(TabsNodeTddTestNg, AddChildToGroupBranches001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(swiperNode_, nullptr);

    auto child = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    int32_t swiperChildCount = static_cast<int32_t>(swiperNode_->GetChildren().size());
    frameNode_->AddChildToGroup(child, 0);
    EXPECT_EQ(static_cast<int32_t>(swiperNode_->GetChildren().size()), swiperChildCount + 1);

    // Duplicate id is rejected.
    frameNode_->AddChildToGroup(child, 0);
    EXPECT_EQ(static_cast<int32_t>(swiperNode_->GetChildren().size()), swiperChildCount + 1);

    // Node without a swiper child mounts nothing but records the id.
    auto bareNode = AceType::MakeRefPtr<TabsNode>(V2::TABS_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsPattern>(), false);
    auto child2 = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    bareNode->AddChildToGroup(child2, 0);
    EXPECT_TRUE(bareNode->swiperChildren_.find(child2->GetId()) != bareNode->swiperChildren_.end());
}
} // namespace OHOS::Ace::NG
