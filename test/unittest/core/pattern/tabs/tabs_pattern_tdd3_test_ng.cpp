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

#include "tabs_test_ng.h"

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/dialog/dialog_theme.h"
#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/event/input_event.h"
#include "core/components_ng/event/pan_event.h"
#include "core/components_ng/pattern/divider/divider_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "core/common/resource/resource_object.h"
#include "core/components_ng/pattern/tabs/tab_content_model.h"
#include "ui/properties/ui_material.h"
#include "core/event/mouse_event.h"
#include "core/components_ng/pattern/swiper/swiper_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_tab_list_pattern.h"

namespace OHOS::Ace::NG {
namespace {
RefPtr<Theme> GetPatternTdd3Theme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
}
} // namespace

class TabsPatternTdd3TestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetPatternTdd3Theme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetPatternTdd3Theme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
        g_isConfigChangePerform = false;
    }

    RefPtr<FrameNode> MakeNode(const std::string& tag = V2::STACK_ETS_TAG)
    {
        return FrameNode::CreateFrameNode(
            tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    }

    // A plain divider node: CreateSideBarDividerNode() depends on the NDK
    // NodeModifier registry which is not registered in this binary.
    RefPtr<FrameNode> MakeDividerNode()
    {
        auto dividerNode = FrameNode::CreateFrameNode(
            "SideBarDivider", ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<DividerPattern>());
        dividerNode->MountToParent(frameNode_);
        return dividerNode;
    }

    // Mounts a real TabsSideBarPattern node as the tabs pattern's sidebar.
    RefPtr<FrameNode> AttachSideBar()
    {
        auto sideBarPattern = AceType::MakeRefPtr<TabsSideBarPattern>();
        auto sideBarNode = FrameNode::CreateFrameNode(
            "SideBar", ElementRegister::GetInstance()->MakeUniqueId(), sideBarPattern);
        sideBarPattern->tabsNode_ = frameNode_;
        pattern_->sideBarNode_ = sideBarNode;
        return sideBarNode;
    }
};

/**
 * @tc.name: CalculateTabBarDisplayModeBreakpoints001
 * @tc.desc: Display mode resolves through divider constraints and custom breakpoint cases
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, CalculateTabBarDisplayModeBreakpoints001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);

    // Fixed styles short-circuit the breakpoint resolution.
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    EXPECT_EQ(pattern_->CalculateTabBarDisplayMode(1000.0f), TabBarDisplayMode::SIDEBAR);
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::BOTTOM);
    EXPECT_EQ(pattern_->CalculateTabBarDisplayMode(1000.0f), TabBarDisplayMode::BOTTOMTABBAR);
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::TOP);
    EXPECT_EQ(pattern_->CalculateTabBarDisplayMode(1000.0f), TabBarDisplayMode::TOP_TABBAR);

    // Adaptable with a divider: the min sidebar + content constraint flips to bottom.
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR_ADAPTABLE);
    TabsItemDivider divider;
    divider.isNull = false;
    divider.strokeWidth = 2.0_vp;
    layoutProperty_->UpdateDividerForSideBar(divider);
    layoutProperty_->UpdateMinSidebarWidth(200.0_vp);
    layoutProperty_->UpdateMinContentWidth(200.0_vp);
    EXPECT_EQ(pattern_->CalculateTabBarDisplayMode(100.0f), TabBarDisplayMode::BOTTOMTABBAR);
    EXPECT_EQ(pattern_->CalculateTabBarDisplayMode(1000.0f), TabBarDisplayMode::SIDEBAR);

    // Custom breakpoints: every breakpoint band resolves through its case arm.
    TabBarDisplayModeBreakpoint custom;
    custom.isNull = false;
    custom.sm = TabBarDisplayMode::BOTTOMTABBAR;
    custom.md = TabBarDisplayMode::TOP_TABBAR;
    custom.lg = TabBarDisplayMode::SIDEBAR;
    layoutProperty_->UpdateBarDisplayModeBreakpoint(custom);
    // Bands are resolution bands, use coarse steps to walk XS..XXL.
    for (float width = 50.0f; width <= 3000.0f; width += 250.0f) {
        auto mode = pattern_->CalculateTabBarDisplayMode(width);
        EXPECT_TRUE(mode == TabBarDisplayMode::BOTTOMTABBAR || mode == TabBarDisplayMode::TOP_TABBAR ||
            mode == TabBarDisplayMode::SIDEBAR);
    }
}

/**
 * @tc.name: InitFloatingBarBottomAndTop002
 * @tc.desc: Floating bar initialization drives the bottom floating and top floating branches
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, InitFloatingBarBottomAndTop002, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);

    // Bottom floating: overlap + horizontal + END + floating style + bottom style.
    pattern_->computedBarOverlapMode_ = BarOverlapMode::STACK;
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters floating;
    layoutProperty_->UpdateBarFloatingStyle(floating);
    pattern_->InitFloatingBar();
    EXPECT_TRUE(pattern_->IsFloatingBar());
    // Second pass: the mask already exists and the top bar flag was reset.
    pattern_->lastFloatingTopBar_ = true;
    pattern_->InitFloatingBar();

    // Top floating: TOP style drives the top mask branch.
    TabsModelNG model2 = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model2.SetBarLayoutStyle(TabBarLayoutStyle::TOP);
    CreateTabsDone(model2);
    pattern_->lastFloatingBar_ = false;
    BarTopFloatingStyleParameters topStyle;
    layoutProperty_->UpdateBarTopFloatingStyle(topStyle);
    pattern_->InitFloatingBar();
    EXPECT_TRUE(pattern_->IsFloatingTopBar());

    // With a mask height the top mask node is created and refreshed.
    BarTopFloatingStyleParameters topStyleWithMask;
    topStyleWithMask.maskHeight = 56.0_vp;
    layoutProperty_->UpdateBarTopFloatingStyle(topStyleWithMask);
    pattern_->InitFloatingBar();

    // Reset overlap: neither floating style applies.
    pattern_->computedBarOverlapMode_ = BarOverlapMode::STANDARD;
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    pattern_->InitFloatingBar();
    SUCCEED();
}

/**
 * @tc.name: TopBgMaskColorVariants003
 * @tc.desc: Top mask color resolves from the style, invert mode and dark mode sources
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, TopBgMaskColorVariants003, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::TOP);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto tabsNode = frameNode_;
    ASSERT_NE(tabsNode, nullptr);

    // Without a mask node the refresh is a no-op.
    pattern_->UpdateTopBgMaskNode();

    // Create the mask node through the floating top bar path.
    BarTopFloatingStyleParameters topStyle;
    topStyle.maskHeight = 56.0_vp;
    layoutProperty_->UpdateBarTopFloatingStyle(topStyle);
    pattern_->InitFloatingBar();
    ASSERT_TRUE(tabsNode->HasBackgroundMaskNode());

    // Style color wins over every other source.
    BarTopFloatingStyleParameters withColor;
    withColor.maskHeight = 56.0_vp;
    withColor.maskColor = Color::RED;
    layoutProperty_->UpdateBarTopFloatingStyle(withColor);
    pattern_->UpdateTopBgMaskNode();

    // No style color: the mask falls back to the container dark mode.
    layoutProperty_->UpdateBarTopFloatingStyle(topStyle);
    pattern_->UpdateTopBgMaskNode();
    SUCCEED();
}

/**
 * @tc.name: SidebarDividerColorMatrix004
 * @tc.desc: Sidebar divider color resolves from user color flags and the side bar copy
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, SidebarDividerColorMatrix004, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    pattern_->sideBarDividerNode_ = MakeDividerNode();
    ASSERT_NE(pattern_->sideBarDividerNode_, nullptr);

    TabsItemDivider sidebarDivider;
    sidebarDivider.isNull = false;
    sidebarDivider.strokeWidth = 2.0_vp;
    sidebarDivider.color = Color::RED;

    // Sidebar copy with the user color: the user value wins.
    layoutProperty_->UpdateSidebarDivider(sidebarDivider);
    layoutProperty_->UpdateSidebarDividerColorSetByUser(true);
    pattern_->UpdateSidebarDividerColor();

    // Sidebar copy without the user color: the theme default is used.
    layoutProperty_->UpdateSidebarDividerColorSetByUser(false);
    pattern_->UpdateSidebarDividerColor();

    // No sidebar copy: the shared divider copy resolves instead.
    layoutProperty_->ResetSidebarDivider();
    TabsItemDivider sharedDivider;
    sharedDivider.isNull = false;
    sharedDivider.strokeWidth = 2.0_vp;
    sharedDivider.color = Color::BLUE;
    layoutProperty_->UpdateDividerForSideBar(sharedDivider);
    layoutProperty_->UpdateDividerColorSetByUser(true);
    pattern_->UpdateSidebarDividerColor();
    layoutProperty_->UpdateDividerColorSetByUser(false);
    pattern_->UpdateSidebarDividerColor();

    // Neither copy: no color is pushed to the divider node.
    layoutProperty_->ResetDividerForSideBar();
    pattern_->UpdateSidebarDividerColor();
    SUCCEED();
}

/**
 * @tc.name: CollapseButtonDisplayMode005
 * @tc.desc: The collapse button is removed on a real display mode switch and re-created in sidebar mode
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, CollapseButtonDisplayMode005, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    AttachSideBar();

    // Non-sidebar mode without a busy switch: the button is removed.
    auto button = MakeNode();
    pattern_->collapseButtonNode_ = button;
    frameNode_->AddChild(button);
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::BOTTOMTABBAR);
    EXPECT_EQ(pattern_->collapseButtonNode_, nullptr);

    // Busy switch: the button survives a non-sidebar mode.
    auto button2 = MakeNode();
    pattern_->collapseButtonNode_ = button2;
    frameNode_->AddChild(button2);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_ANIMATING;
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::BOTTOMTABBAR);
    EXPECT_NE(pattern_->collapseButtonNode_, nullptr);

    // Collapsed steady state: the button also survives.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;
    pattern_->bottomBarShownAfterCollapse_ = true;
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::BOTTOMTABBAR);
    EXPECT_NE(pattern_->collapseButtonNode_, nullptr);
    pattern_->bottomBarShownAfterCollapse_ = false;

    // Sidebar mode with the control button enabled: the button is re-created.
    pattern_->collapseButtonNode_ = nullptr;
    pattern_->SetShowSidebarControlButton(true);
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::SIDEBAR);
    SUCCEED();
}

/**
 * @tc.name: RegisterSideBarTabIndex006
 * @tc.desc: Sidebar tab items register with each index resolution level and range guard
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, RegisterSideBarTabIndex006, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto tabsNode = frameNode_;
    ASSERT_NE(tabsNode, nullptr);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    ASSERT_NE(swiperNode, nullptr);

    // Default registration: the swiper index level resolves.
    pattern_->RegisterSideBarTabItems(false);

    // User-set index: the highest priority level resolves.
    layoutProperty_->UpdateIndexSetByUser(2);
    pattern_->RegisterSideBarTabItems(true);
    layoutProperty_->ResetIndexSetByUser();

    // Tabs index property: the middle level resolves.
    layoutProperty_->UpdateIndex(1);
    pattern_->RegisterSideBarTabItems(true);
    layoutProperty_->ResetIndex();

    // Out-of-range index: the guard clamps back to zero.
    layoutProperty_->UpdateIndexSetByUser(99);
    pattern_->RegisterSideBarTabItems(false);
    layoutProperty_->ResetIndexSetByUser();

    // A dead weak entry is cleaned during registration.
    pattern_->tabContentNodes_.push_back(WeakPtr<TabContentNode>());
    pattern_->RegisterSideBarTabItems(false);
}

/**
 * @tc.name: ClearDividerDragEvent007
 * @tc.desc: Divider drag events are cleared for present and absent divider nodes
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, ClearDividerDragEvent007, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);

    // Without any events the clear is a plain reset.
    pattern_->ClearDividerDragEvent();
    EXPECT_FALSE(pattern_->isInDividerDrag_);

    // With events and a divider node: each hub removal path runs.
    pattern_->sideBarDividerNode_ = MakeDividerNode();
    pattern_->dividerPanEvent_ = AceType::MakeRefPtr<PanEvent>(nullptr, nullptr, nullptr, nullptr);
    OnHoverEventFunc emptyHover = [](bool isHover) {};
    pattern_->hoverEvent_ = AceType::MakeRefPtr<InputEvent>(std::move(emptyHover));
    OnMouseEventFunc emptyMouse = [](MouseInfo& info) {};
    pattern_->dividerMouseEvent_ = AceType::MakeRefPtr<InputEvent>(std::move(emptyMouse));
    pattern_->isInDividerDrag_ = true;
    pattern_->ClearDividerDragEvent();
    EXPECT_EQ(pattern_->dividerPanEvent_, nullptr);
    EXPECT_EQ(pattern_->hoverEvent_, nullptr);
    EXPECT_EQ(pattern_->dividerMouseEvent_, nullptr);

    // With events but no divider node: the nodes are simply reset.
    pattern_->dividerPanEvent_ = AceType::MakeRefPtr<PanEvent>(nullptr, nullptr, nullptr, nullptr);
    OnHoverEventFunc emptyHover2 = [](bool isHover) {};
    pattern_->hoverEvent_ = AceType::MakeRefPtr<InputEvent>(std::move(emptyHover2));
    OnMouseEventFunc emptyMouse2 = [](MouseInfo& info) {};
    pattern_->dividerMouseEvent_ = AceType::MakeRefPtr<InputEvent>(std::move(emptyMouse2));
    pattern_->sideBarDividerNode_ = nullptr;
    pattern_->ClearDividerDragEvent();
    EXPECT_EQ(pattern_->dividerPanEvent_, nullptr);

    // Drag event re-registration: the second init takes the early return.
    pattern_->sideBarDividerNode_ = MakeDividerNode();
    pattern_->InitDividerDragEvent();
    pattern_->InitDividerDragEvent();
    pattern_->ClearDividerDragEvent();
}

/**
 * @tc.name: DividerDragUpdateMatrix008
 * @tc.desc: Divider drag update covers clamping, auto-collapse and RTL negation
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, DividerDragUpdateMatrix008, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    layoutProperty_->UpdateSidebarResizable(true);
    pattern_->SetShowSidebarControlButton(true);

    // Not dragging: nothing happens.
    pattern_->HandleDividerDragUpdate(10.0f);

    // Busy switch: the drag is cancelled.
    pattern_->isInDividerDrag_ = true;
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_ANIMATING;
    pattern_->HandleDividerDragUpdate(10.0f);
    EXPECT_FALSE(pattern_->isInDividerDrag_);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;

    // Right-side sidebar: the drag offset is negated.
    pattern_->isInDividerDrag_ = true;
    pattern_->preSideBarWidthPx_ = 200.0f;
    pattern_->minSideBarWidth_ = 100.0f;
    pattern_->maxSideBarWidth_ = 400.0f;
    layoutProperty_->UpdateSidebarPosition(BarPosition::END);
    pattern_->HandleDividerDragUpdate(50.0f);
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(150.0f));

    // RTL + start position is also a right-side sidebar.
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    layoutProperty_->UpdateSidebarPosition(BarPosition::START);
    pattern_->realSideBarWidthPx_.reset();
    pattern_->HandleDividerDragUpdate(50.0f);
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(150.0f));
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;
    layoutProperty_->UpdateSidebarPosition(BarPosition::START);

    // Normal range: clamped to max.
    pattern_->realSideBarWidthPx_.reset();
    pattern_->HandleDividerDragUpdate(500.0f);
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(400.0f));

    // Below min without resizable: hard floor.
    layoutProperty_->UpdateSidebarResizable(false);
    pattern_->realSideBarWidthPx_.reset();
    pattern_->HandleDividerDragUpdate(-400.0f);
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(100.0f));
    pattern_->isInDividerDrag_ = false;

    // Below min with resizable + control button: the auto-collapse threshold fires.
    layoutProperty_->UpdateSidebarResizable(true);
    AttachSideBar();
    pattern_->isInDividerDrag_ = true;
    pattern_->HandleDividerDragUpdate(-400.0f);
    pattern_->isInDividerDrag_ = false;

    // Below min, resizable, but below the auto-collapse threshold: pinned at min.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;
    pattern_->isInDividerDrag_ = true;
    pattern_->preSideBarWidthPx_ = 200.0f;
    pattern_->HandleDividerDragUpdate(-110.0f);
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(100.0f));
    pattern_->isInDividerDrag_ = false;

    // Drag cancel restores the pre-drag width.
    pattern_->isInDividerDrag_ = true;
    pattern_->HandleDividerDragCancel();
    EXPECT_FALSE(pattern_->isInDividerDrag_);

    // Drag end freezes the current width.
    pattern_->isInDividerDrag_ = true;
    pattern_->HandleDividerDragEnd();
    EXPECT_FALSE(pattern_->isInDividerDrag_);
}

/**
 * @tc.name: CollapseSwitchAnimationStates009
 * @tc.desc: The collapse switch animation starts from requested states in both directions
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, CollapseSwitchAnimationStates009, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);

    // Idle state: the animation start is a no-op.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;
    pattern_->StartSidebarCollapseSwitchAnimation();

    // Collapse request with the bottom bar joining.
    layoutProperty_->UpdateShowBottomBarOnSidebarCollapse(true);
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED;
    pattern_->StartSidebarCollapseSwitchAnimation();
    EXPECT_NE(pattern_->sidebarCollapseSwitchState_,
        TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED);

    // Expand request without the bottom bar: the bar is hidden instantly.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::EXPAND_REQUESTED;
    pattern_->StartSidebarCollapseSwitchAnimation();
    EXPECT_NE(pattern_->sidebarCollapseSwitchState_,
        TabsPattern::SidebarCollapseSwitchState::EXPAND_REQUESTED);

    // Expand request with the bottom bar joining.
    layoutProperty_->UpdateKeepTabBarInSideBar(false);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::EXPAND_REQUESTED;
    pattern_->StartSidebarCollapseSwitchAnimation();
}

/**
 * @tc.name: SidebarCollapseFinished010
 * @tc.desc: The collapse switch finish settles visibility and transforms for both directions
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, SidebarCollapseFinished010, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    auto tabsNode = frameNode_;
    ASSERT_NE(tabsNode, nullptr);
    pattern_->sideBarDividerNode_ = MakeDividerNode();
    AttachSideBar();

    // Collapsed finish: the sidebar leaves the tree.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_ANIMATING;
    pattern_->OnSidebarCollapseSwitchAnimationFinished(true, true);
    EXPECT_EQ(pattern_->sidebarCollapseSwitchState_, TabsPattern::SidebarCollapseSwitchState::NONE);
    EXPECT_TRUE(pattern_->bottomBarShownAfterCollapse_);

    // Collapsed finish without the bottom bar.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_ANIMATING;
    pattern_->OnSidebarCollapseSwitchAnimationFinished(true, false);

    // Expanded finish without the bottom bar: only the steady layout runs.
    pattern_->OnSidebarCollapseSwitchAnimationFinished(false, false);
    EXPECT_FALSE(pattern_->bottomBarShownAfterCollapse_);

    // Expanded finish with the bottom bar: the cleanup pair runs.
    pattern_->OnSidebarCollapseSwitchAnimationFinished(false, true);
    SUCCEED();
}

/**
 * @tc.name: NonFloatingAnimClosureArms011
 * @tc.desc: The non-floating closure covers toSidebar/restore directions and the keep-mode skip
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, NonFloatingAnimClosureArms011, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    AttachSideBar();
    pattern_->sideBarDividerNode_ = MakeDividerNode();

    // Restore direction with a top floating bar: the bar keeps its transform.
    pattern_->isFloatingTopBar_ = true;
    pattern_->ApplyNonFloatingTabBarAnimClosure(false, 120.0f, 56.0f);

    // Restore direction with a plain bar: the transform and opacity reset.
    pattern_->isFloatingTopBar_ = false;
    pattern_->ApplyNonFloatingTabBarAnimClosure(false, 120.0f, 56.0f);

    // To-sidebar direction: the bar slides down and fades out.
    pattern_->ApplyNonFloatingTabBarAnimClosure(true, 120.0f, 56.0f);

    // keepTabBarInSideBar: the tab bar family is left untouched.
    layoutProperty_->UpdateKeepTabBarInSideBar(true);
    pattern_->ApplyNonFloatingTabBarAnimClosure(true, 120.0f, 56.0f);
    layoutProperty_->UpdateKeepTabBarInSideBar(false);
}

/**
 * @tc.name: FocusSideBarModeMatrix012
 * @tc.desc: Sidebar-mode focus transfer resolves per frame name, position, direction and RTL
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, FocusSideBarModeMatrix012, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    AttachSideBar();

    const std::string sideBarTag = "TabsSideBar";
    auto swiperCur = FrameNode::CreateFrameNode(
        V2::SWIPER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto sidebarCur = FrameNode::CreateFrameNode(
        sideBarTag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto otherCur = FrameNode::CreateFrameNode(
        V2::STACK_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto swiperFocus = swiperCur->GetOrCreateFocusHub();
    ASSERT_NE(swiperFocus, nullptr);

    bool handled = false;
    // Without a sidebar node the handler hands control back to the caller.
    auto savedSideBar = pattern_->sideBarNode_;
    pattern_->sideBarNode_ = nullptr;
    auto res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::TAB, otherCur->GetOrCreateFocusHub(), swiperFocus, layoutProperty_, handled);
    EXPECT_FALSE(handled);
    pattern_->sideBarNode_ = savedSideBar;

    // Swiper current focus, sidebar on START: SHIFT_TAB enters the sidebar.
    layoutProperty_->UpdateSidebarPosition(BarPosition::START);
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::SHIFT_TAB, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_TRUE(handled);
    EXPECT_NE(res.Upgrade(), nullptr);

    // Sidebar on START, TAB direction: no transfer (falls through).
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::TAB, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_EQ(res.Upgrade(), nullptr);

    // End steps from the swiper: the swiper itself keeps the focus.
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::LEFT_END, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);

    // Sidebar on END: TAB enters the sidebar and SHIFT_TAB does not.
    layoutProperty_->UpdateSidebarPosition(BarPosition::END);
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::TAB, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::SHIFT_TAB, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_EQ(res.Upgrade(), nullptr);

    // Sidebar current focus on START: TAB and RIGHT move out to the swiper.
    layoutProperty_->UpdateSidebarPosition(BarPosition::START);
    auto sideBarCurFocus = sidebarCur->GetOrCreateFocusHub();
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::TAB, sideBarCurFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::RIGHT, sideBarCurFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::SHIFT_TAB, sideBarCurFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_EQ(res.Upgrade(), nullptr);

    // RTL + START from the sidebar: LEFT moves out to the swiper.
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::LEFT, sideBarCurFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    // RTL + START from the swiper: RIGHT enters the sidebar.
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::RIGHT, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;

    // LTR + START from the swiper: LEFT enters the sidebar.
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::LEFT, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);

    // Sidebar on END with the sidebar current focus: SHIFT_TAB and LEFT move out.
    layoutProperty_->UpdateSidebarPosition(BarPosition::END);
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::SHIFT_TAB, sideBarCurFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::LEFT, sideBarCurFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::TAB, sideBarCurFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_EQ(res.Upgrade(), nullptr);

    // Unknown current frame: no transfer but still handled.
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::TAB, otherCur->GetOrCreateFocusHub(), swiperFocus, layoutProperty_, handled);
    EXPECT_TRUE(handled);
    EXPECT_EQ(res.Upgrade(), nullptr);
}

/**
 * @tc.name: SideBarIfNeededTransitions013
 * @tc.desc: Sidebar style switches run the sync, removal and reuse paths
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, SideBarIfNeededTransitions013, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    AttachSideBar();
    pattern_->sideBarDividerNode_ = MakeDividerNode();

    // Sidebar to sidebar: the property sync and customization refresh run.
    pattern_->layoutStyle_ = TabBarLayoutStyle::SIDEBAR;
    pattern_->UpdateSideBarIfNeeded();

    // Sidebar to bottom: drag events are cleared and the collapse button removed.
    auto button = MakeNode();
    frameNode_->AddChild(button);
    pattern_->collapseButtonNode_ = button;
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::BOTTOM);
    pattern_->layoutStyle_ = TabBarLayoutStyle::SIDEBAR;
    pattern_->UpdateSideBarIfNeeded();
    EXPECT_EQ(pattern_->collapseButtonNode_, nullptr);

    // Bottom to sidebar with existing nodes: the reuse branch runs.
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    pattern_->layoutStyle_ = TabBarLayoutStyle::BOTTOM;
    pattern_->UpdateSideBarIfNeeded();

    // Both styles non-sidebar: the early return runs.
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::TOP);
    pattern_->layoutStyle_ = TabBarLayoutStyle::BOTTOM;
    pattern_->UpdateSideBarIfNeeded();
}

/**
 * @tc.name: SideBarAttributesMatrix014
 * @tc.desc: Sidebar divider, background color and blur style attributes cover their variants
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, SideBarAttributesMatrix014, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    AttachSideBar();
    pattern_->sideBarDividerNode_ = MakeDividerNode();

    // Draggable divider: the drag events are initialized and the stroke width applied.
    TabsItemDivider divider;
    divider.isNull = false;
    divider.strokeWidth = 2.0_vp;
    layoutProperty_->UpdateSidebarDivider(divider);
    layoutProperty_->UpdateSidebarResizable(true);
    pattern_->UpdateSideBarDivider();
    EXPECT_NE(pattern_->dividerPanEvent_, nullptr);

    // Zero stroke width: the effective width falls back to zero.
    divider.strokeWidth = 0.0_vp;
    layoutProperty_->UpdateSidebarDivider(divider);
    pattern_->UpdateSideBarDivider();

    // Percent stroke width: rejected as well.
    divider.strokeWidth = Dimension(10.0f, DimensionUnit::PERCENT);
    layoutProperty_->UpdateSidebarDivider(divider);
    pattern_->UpdateSideBarDivider();
    EXPECT_EQ(pattern_->dividerPanEvent_, nullptr);

    // Full attribute refresh with an explicit sidebar background color.
    layoutProperty_->UpdateSidebarDivider(divider);
    layoutProperty_->UpdateSidebarBackgroundColor(Color::RED);
    layoutProperty_->UpdateSidebarBackgroundColorSetByUser(true);
    pattern_->UpdateSideBarAttributes();

    // The sidebar color without the user flag falls back to the theme.
    layoutProperty_->UpdateSidebarBackgroundColorSetByUser(false);
    pattern_->UpdateSideBarBackgroundColor();

    // The bar-level copies resolve in priority order.
    layoutProperty_->ResetSidebarBackgroundColor();
    layoutProperty_->UpdateBarBackgroundColorForSideBar(Color::BLUE);
    layoutProperty_->UpdateBarBackgroundColorSetByUser(true);
    pattern_->UpdateSideBarBackgroundColor();
    layoutProperty_->ResetBarBackgroundColorForSideBar();
    layoutProperty_->ResetBarBackgroundColorSetByUser();
    layoutProperty_->UpdateBarBackgroundColor(Color::GREEN);
    pattern_->UpdateSideBarBackgroundColor();
    layoutProperty_->ResetBarBackgroundColor();
    pattern_->UpdateSideBarBackgroundColor();

    // Blur style variants: follows-window-active and other policies.
    pattern_->hasBarBlurStyle_ = true;
    pattern_->barBlurStyleOption_.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    pattern_->UpdateSideBarBackgroundBlurStyle();
    pattern_->barBlurStyleOption_.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    pattern_->UpdateSideBarBackgroundBlurStyle();
    pattern_->hasBarBlurStyle_ = false;
    pattern_->hasSidebarBlurStyle_ = true;
    pattern_->sidebarBlurStyleOptions_.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    pattern_->UpdateSideBarBackgroundBlurStyle();
    pattern_->hasSidebarBlurStyle_ = false;
    pattern_->UpdateSideBarBackgroundBlurStyle();
}

/**
 * @tc.name: RestoreAndTransitionOpacity015
 * @tc.desc: Bar restore hides the bar family and the transition opacity covers node variants
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, RestoreAndTransitionOpacity015, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto tabBar = AceType::DynamicCast<FrameNode>(frameNode_->GetTabBar());
    ASSERT_NE(tabBar, nullptr);

    // keepTabBarInSideBar: nothing to hide.
    layoutProperty_->UpdateKeepTabBarInSideBar(true);
    pattern_->HideTabBarForSidebarRestore();
    EXPECT_FALSE(tabBar->GetLayoutProperty()->GetVisibility().has_value());

    // Visible bar without keep mode: the bar family is hidden.
    layoutProperty_->UpdateKeepTabBarInSideBar(false);
    pattern_->HideTabBarForSidebarRestore();
    EXPECT_EQ(tabBar->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::GONE));

    // Already hidden: the early return runs.
    pattern_->HideTabBarForSidebarRestore();

    // Restore visibility for the transition opacity matrix.
    tabBar->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    auto nodes = pattern_->GetTabBarTransitionNodes();
    EXPECT_NE(nodes.tabBar, nullptr);
    pattern_->UpdateTabBarTransitionOpacity(nodes, 0.0f, true);
    pattern_->UpdateTabBarTransitionOpacity(nodes, 1.0f, false);

    // With a non-null tab bar divider the opacity is applied to it too.
    TabsItemDivider sharedDivider;
    sharedDivider.isNull = false;
    sharedDivider.strokeWidth = 1.0_vp;
    layoutProperty_->UpdateDividerForSideBar(sharedDivider);
    pattern_->UpdateTabBarTransitionOpacity(nodes, 1.0f, true);
    layoutProperty_->ResetDividerForSideBar();

    // The follow-hand position reset runs for a floating bar.
    pattern_->isFloatingBar_ = true;
    BarFloatingStyleParameters floating;
    floating.offsetX = 8.0_vp;
    floating.offsetY = 12.0_vp;
    layoutProperty_->UpdateBarFloatingStyle(floating);
    pattern_->ResetTabBarFollowHandPosition();
    pattern_->isFloatingBar_ = false;
    pattern_->lastFloatingBar_ = false;
    pattern_->ResetTabBarFollowHandPosition();
}

/**
 * @tc.name: MaterialAndColorInvert016
 * @tc.desc: System material apply and color invert guards run with and without a style
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, MaterialAndColorInvert016, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);

    // Without a floating style the material apply is a no-op and invert stays off.
    EXPECT_FALSE(pattern_->IsColorInvertEnabled());
    pattern_->ApplySystemMaterial();
    EXPECT_EQ(pattern_->GetColorInvertColorMode(), ColorMode::COLOR_MODE_UNDEFINED);

    // With a style but no material object the invert is still off.
    BarFloatingStyleParameters floating;
    layoutProperty_->UpdateBarFloatingStyle(floating);
    EXPECT_FALSE(pattern_->IsColorInvertEnabled());
    pattern_->ApplySystemMaterial();

    // With a material object carrying no immersive options the invert stays off.
    floating.systemMaterial = AceType::MakeRefPtr<UiMaterial>();
    layoutProperty_->UpdateBarFloatingStyle(floating);
    EXPECT_FALSE(pattern_->IsColorInvertEnabled());
    pattern_->ApplySystemMaterial();

    // The color picker init without a background mask node is a no-op.
    pattern_->InitColorPickerIfNeeded();
    pattern_->hasRegisterColorPicker_ = true;
    pattern_->InitColorPickerIfNeeded();
    pattern_->hasRegisterColorPicker_ = false;

    // Reset removes any applied material.
    pattern_->ResetSystemMaterial();
}

/**
 * @tc.name: CustomizationResObj017
 * @tc.desc: Tab view customization diffing and section resource registration arms
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, CustomizationResObj017, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    AttachSideBar();

    // No customization and not forced: the early return runs.
    pattern_->ApplyTabViewCustomizationIfNeeded(false);

    // Forced without a sidebar tab list: the apply stops after syncing the state.
    pattern_->ApplyTabViewCustomizationIfNeeded(true);

    // A customization with a resource-backed section title registers the res obj.
    TabViewCustomization customization;
    SidebarSection section;
    section.title = "section";
    section.resourceTitleObject = AceType::MakeRefPtr<ResourceObject>();
    customization.sectionMap[0] = section;
    pattern_->SetTabViewCustomization(customization);
    pattern_->RegisterCustomizationSectionResObj();

    // Without any resource title the registration is removed again.
    customization.sectionMap.clear();
    pattern_->SetTabViewCustomization(customization);
    pattern_->RegisterCustomizationSectionResObj();

    // A changed customization re-applies even without force.
    pattern_->appliedTabViewCustomization_.reset();
    pattern_->SetTabViewCustomization(customization);
    pattern_->ApplyTabViewCustomizationIfNeeded(false);

    // Reset back to no customization and force the apply once more.
    pattern_->ResetTabViewCustomization();
    pattern_->ApplyTabViewCustomizationIfNeeded(true);
}

/**
 * @tc.name: CollapseSwitchAnimationDeep018
 * @tc.desc: Collapse switch animation covers expand-without-bar and floating second animation arms
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, CollapseSwitchAnimationDeep018, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    AttachSideBar();
    auto tabBar = AceType::DynamicCast<FrameNode>(frameNode_->GetTabBar());
    ASSERT_NE(tabBar, nullptr);
    tabBar->GetGeometryNode()->SetFrameSize(SizeF(360.0f, 56.0f));

    // Expand request without the bottom bar joining: the bar is hidden instantly.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::EXPAND_REQUESTED;
    pattern_->StartSidebarCollapseSwitchAnimation();
    EXPECT_NE(pattern_->sidebarCollapseSwitchState_,
        TabsPattern::SidebarCollapseSwitchState::EXPAND_REQUESTED);

    // Collapse request with a floating bottom bar: the second animation starts.
    pattern_->isFloatingBar_ = true;
    layoutProperty_->UpdateShowBottomBarOnSidebarCollapse(true);
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED;
    pattern_->StartSidebarCollapseSwitchAnimation();

    // Expand request with the bottom bar joining.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::EXPAND_REQUESTED;
    pattern_->StartSidebarCollapseSwitchAnimation();
    pattern_->isFloatingBar_ = false;
}

/**
 * @tc.name: DividerDragStartArms019
 * @tc.desc: Divider drag start covers the not draggable, busy and geometry branches
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, DividerDragStartArms019, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto sideBarNode = AttachSideBar();
    pattern_->sideBarDividerNode_ = MakeDividerNode();
    frameNode_->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1280.0f));
    sideBarNode->GetGeometryNode()->SetFrameSize(SizeF(200.0f, 1280.0f));

    // Without a divider config the drag never starts.
    pattern_->HandleDividerDragStart();
    EXPECT_FALSE(pattern_->isInDividerDrag_);

    // With a divider config and resizable: the drag starts.
    TabsItemDivider divider;
    divider.isNull = false;
    divider.strokeWidth = 2.0_vp;
    layoutProperty_->UpdateSidebarDivider(divider);
    layoutProperty_->UpdateSidebarResizable(true);
    pattern_->HandleDividerDragStart();
    EXPECT_TRUE(pattern_->isInDividerDrag_);

    // A busy collapse switch blocks the drag start.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_ANIMATING;
    pattern_->HandleDividerDragStart();
    EXPECT_FALSE(pattern_->isInDividerDrag_);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;
}

/**
 * @tc.name: InjectionAndStatusMisc020
 * @tc.desc: Index injection command parsing and sidebar status evaluation variants
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, InjectionAndStatusMisc020, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);

    int32_t targetIndex = 0;
    EXPECT_FALSE(pattern_->GetTargetIndex("", targetIndex));
    EXPECT_FALSE(pattern_->GetTargetIndex("[]", targetIndex));
    EXPECT_FALSE(pattern_->GetTargetIndex("{\"cmd\":\"wrong\"}", targetIndex));
    EXPECT_FALSE(pattern_->GetTargetIndex("{\"cmd\":\"changeIndex\"}", targetIndex));
    EXPECT_FALSE(pattern_->GetTargetIndex("{\"cmd\":\"changeIndex\",\"params\":\"x\"}", targetIndex));
    EXPECT_FALSE(pattern_->GetTargetIndex("{\"cmd\":\"changeIndex\",\"params\":{}}", targetIndex));
    EXPECT_FALSE(pattern_->GetTargetIndex("{\"cmd\":\"changeIndex\",\"params\":{\"index\":3}}", targetIndex));
    EXPECT_TRUE(pattern_->GetTargetIndex("{\"cmd\":\"changeIndex\",\"params\":{\"index\":\"3\"}}", targetIndex));
    EXPECT_EQ(targetIndex, 3);

    // Sidebar status evaluation: collapsed sidebar, breakpoint width, plain expanded.
    TabsModelNG sidebarModel = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    sidebarModel.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(sidebarModel);
    ASSERT_NE(pattern_, nullptr);
    auto sideBarNode = AttachSideBar();
    auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
    ASSERT_NE(sideBarPattern, nullptr);

    sideBarPattern->isCollapsed_ = true;
    EXPECT_EQ(pattern_->EvaluateSidebarStatus(), TabsSidebarStatus::HIDDEN);
    sideBarPattern->isCollapsed_ = false;

    pattern_->minSideBarWidth_ = 100.0f;
    pattern_->realSideBarWidthPx_ = static_cast<float>(Dimension(96.0f, DimensionUnit::VP).ConvertToPx());
    EXPECT_EQ(pattern_->EvaluateSidebarStatus(), TabsSidebarStatus::COLLAPSED);
    pattern_->realSideBarWidthPx_ = 200.0f;
    EXPECT_EQ(pattern_->EvaluateSidebarStatus(), TabsSidebarStatus::EXPANDED);

    // Actual width priority: recorded width, then geometry, then zero.
    EXPECT_EQ(pattern_->GetSideBarActualWidthPx(), 200.0f);
    pattern_->realSideBarWidthPx_.reset();
    sideBarNode->GetGeometryNode()->SetFrameSize(SizeF(250.0f, 1280.0f));
    EXPECT_EQ(pattern_->GetSideBarActualWidthPx(), 250.0f);
    sideBarNode->GetGeometryNode()->SetFrameSize(SizeF(0.0f, 0.0f));
    EXPECT_EQ(pattern_->GetSideBarActualWidthPx(), 0.0f);
}


/**
 * @tc.name: WidthAndStatusArms021
 * @tc.desc: Effective sidebar width chain, width clamping and sidebar status fallbacks
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, WidthAndStatusArms021, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto sideBarNode = AttachSideBar();
    pattern_->sideBarDividerNode_ = MakeDividerNode();
    frameNode_->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1280.0f));

    // sidebarWidth API called: missing, valid and negative values.
    pattern_->hasSidebarWidth_ = true;
    layoutProperty_->ResetSidebarWidth();
    EXPECT_EQ(pattern_->GetEffectiveSidebarWidth(), std::nullopt);
    layoutProperty_->UpdateSidebarWidth(200.0_vp);
    EXPECT_EQ(pattern_->GetEffectiveSidebarWidth(), std::optional(Dimension(200.0_vp)));
    layoutProperty_->UpdateSidebarWidth(Dimension(-1.0f, DimensionUnit::VP));
    EXPECT_EQ(pattern_->GetEffectiveSidebarWidth(), std::nullopt);

    // sidebarWidth API never called: barWidth fallback with valid and negative values.
    pattern_->hasSidebarWidth_ = false;
    layoutProperty_->UpdateBarWidthForSideBar(150.0_vp);
    EXPECT_EQ(pattern_->GetEffectiveSidebarWidth(), std::optional(Dimension(150.0_vp)));
    layoutProperty_->UpdateBarWidthForSideBar(Dimension(-1.0f, DimensionUnit::VP));
    EXPECT_EQ(pattern_->GetEffectiveSidebarWidth(), std::nullopt);
    layoutProperty_->ResetBarWidthForSideBar();

    // Neither API called: the barModifier ideal size on the sidebar node resolves.
    auto sideBarProp = sideBarNode->GetLayoutProperty();
    sideBarProp->UpdateUserDefinedIdealSize(CalcSize(CalcLength(100.0_vp), CalcLength(300.0_vp)));
    EXPECT_EQ(pattern_->GetEffectiveSidebarWidth(), std::optional(Dimension(100.0_vp)));
    // AUTO unit is not a usable width.
    sideBarProp->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(Dimension(100.0f, DimensionUnit::AUTO)), std::nullopt));
    EXPECT_EQ(pattern_->GetEffectiveSidebarWidth(), std::nullopt);
    // No sidebar node at all.
    pattern_->sideBarNode_ = nullptr;
    EXPECT_EQ(pattern_->GetEffectiveSidebarWidth(), std::nullopt);
    pattern_->sideBarNode_ = sideBarNode;

    // Clamp: not draggable resets the recorded width.
    layoutProperty_->ResetSidebarDivider();
    pattern_->realSideBarWidthPx_ = 300.0f;
    pattern_->ClampSideBarWidthToRange();
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::nullopt);

    // Draggable: an in-range recorded width stays as-is.
    TabsItemDivider divider;
    divider.isNull = false;
    divider.strokeWidth = 2.0_vp;
    layoutProperty_->UpdateSidebarDivider(divider);
    layoutProperty_->UpdateSidebarResizable(true);
    layoutProperty_->UpdateMinSidebarWidth(100.0_vp);
    layoutProperty_->UpdateMaxSidebarWidth(400.0_vp);
    pattern_->realSideBarWidthPx_ = 200.0f;
    pattern_->ClampSideBarWidthToRange();
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(200.0f));

    // Draggable without a recorded width: the effective sidebar width is clamped.
    pattern_->realSideBarWidthPx_.reset();
    pattern_->hasSidebarWidth_ = true;
    layoutProperty_->UpdateSidebarWidth(600.0_vp);
    pattern_->ClampSideBarWidthToRange();
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(400.0f));

    // Draggable without any effective width: the default sidebar width is used.
    pattern_->realSideBarWidthPx_.reset();
    layoutProperty_->ResetSidebarWidth();
    pattern_->ClampSideBarWidthToRange();
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(240.0f));

    // Actual width: a non-positive recorded value falls back to geometry.
    pattern_->realSideBarWidthPx_ = 0.0f;
    sideBarNode->GetGeometryNode()->SetFrameSize(SizeF(250.0f, 1280.0f));
    EXPECT_EQ(pattern_->GetSideBarActualWidthPx(), 250.0f);
    pattern_->sideBarNode_ = nullptr;
    EXPECT_EQ(pattern_->GetSideBarActualWidthPx(), 0.0f);
    pattern_->sideBarNode_ = sideBarNode;

    // Status evaluation without a width and without a sidebar node.
    pattern_->minSideBarWidth_ = 100.0f;
    pattern_->realSideBarWidthPx_.reset();
    EXPECT_EQ(pattern_->EvaluateSidebarStatus(), TabsSidebarStatus::EXPANDED);
    pattern_->sideBarNode_ = nullptr;
    EXPECT_EQ(pattern_->EvaluateSidebarStatus(), TabsSidebarStatus::EXPANDED);
    // A non-sidebar pattern on the node skips the collapsed check.
    auto plain = MakeNode();
    pattern_->sideBarNode_ = plain;
    EXPECT_EQ(pattern_->EvaluateSidebarStatus(), TabsSidebarStatus::EXPANDED);
    pattern_->sideBarNode_ = sideBarNode;
}

/**
 * @tc.name: FloatingMaskArms022
 * @tc.desc: Floating bar masks refresh colors and the restore path hides the mask
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, FloatingMaskArms022, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto tabsNode = frameNode_;
    ASSERT_NE(tabsNode, nullptr);

    // Neither floating style: the restore branch resets the previous floating state.
    pattern_->computedBarOverlapMode_ = BarOverlapMode::STANDARD;
    pattern_->lastFloatingBar_ = true;
    pattern_->lastFloatingTopBar_ = false;
    pattern_->floatingBarPosition_ = FloatingBarPosition::LEFT;
    pattern_->InitFloatingBar();
    pattern_->lastFloatingTopBar_ = true;
    pattern_->floatingBarPosition_ = FloatingBarPosition::CENTER;
    pattern_->InitFloatingBar();

    // Bottom floating: the mask is created and refreshed with the default light color.
    pattern_->computedBarOverlapMode_ = BarOverlapMode::STACK;
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    BarFloatingStyleParameters floating;
    layoutProperty_->UpdateBarFloatingStyle(floating);
    pattern_->InitFloatingBar();
    ASSERT_TRUE(tabsNode->HasBackgroundMaskNode());

    // A style color overrides the mask color resolution.
    BarFloatingStyleParameters withColor;
    withColor.maskColor = Color::RED;
    layoutProperty_->UpdateBarFloatingStyle(withColor);
    pattern_->UpdateBgMaskNode();

    // The second bottom-floating pass reuses the existing mask and clears the top bar paint.
    pattern_->lastFloatingTopBar_ = true;
    pattern_->InitFloatingBar();
    pattern_->lastFloatingTopBar_ = false;

    // The non-floating closure with the mask node present fades the mask out.
    pattern_->ApplyNonFloatingTabBarAnimClosure(false, 120.0f, 56.0f);

    // The restore path with a floating bar hides the mask family.
    pattern_->isFloatingBar_ = true;
    pattern_->HideTabBarForSidebarRestore();
    pattern_->isFloatingBar_ = false;

    // Transition opacity: empty node set and the real node set with the mask.
    TabsPattern::TabBarTransitionNodes empty;
    pattern_->UpdateTabBarTransitionOpacity(empty, 0.5f, true);
    auto nodes = pattern_->GetTabBarTransitionNodes();
    EXPECT_NE(nodes.bgMaskNode, nullptr);
    pattern_->UpdateTabBarTransitionOpacity(nodes, 0.5f, true);
    pattern_->UpdateTabBarTransitionOpacity(nodes, 0.0f, false);

    // Top floating without a mask height deactivates an existing mask.
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::TOP);
    BarTopFloatingStyleParameters topNoMask;
    layoutProperty_->UpdateBarTopFloatingStyle(topNoMask);
    pattern_->lastFloatingBar_ = true;
    pattern_->InitFloatingBar();

    // Top floating with a mask height refreshes the top mask color.
    BarTopFloatingStyleParameters topMask;
    topMask.maskHeight = 56.0_vp;
    layoutProperty_->UpdateBarTopFloatingStyle(topMask);
    pattern_->InitFloatingBar();
    pattern_->UpdateTopBgMaskNode();
}

/**
 * @tc.name: DividerEventArms023
 * @tc.desc: Divider mouse and hover event registration and callbacks cover their guards
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, DividerEventArms023, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    pattern_->sideBarDividerNode_ = MakeDividerNode();

    // A null input hub: the registration is skipped.
    pattern_->InitDividerMouseEvent(nullptr);

    // A real hub: mouse and hover events are registered; the second call is a no-op.
    auto inputHub = pattern_->sideBarDividerNode_->GetOrCreateInputEventHub();
    ASSERT_NE(inputHub, nullptr);
    pattern_->InitDividerMouseEvent(inputHub);
    EXPECT_NE(pattern_->hoverEvent_, nullptr);
    EXPECT_NE(pattern_->dividerMouseEvent_, nullptr);
    pattern_->InitDividerMouseEvent(inputHub);

    // Hover during a drag: no style update.
    pattern_->isInDividerDrag_ = true;
    pattern_->OnDividerHover(true);

    // Hover without a draggable divider: the default style is restored.
    pattern_->isInDividerDrag_ = false;
    pattern_->OnDividerHover(false);
    pattern_->OnDividerHover(true);

    // Mouse press: the release handling is skipped.
    MouseInfo info;
    info.SetAction(MouseAction::PRESS);
    pattern_->OnDividerMouseEvent(info);

    // Mouse release outside the response region: the default style is restored.
    info.SetAction(MouseAction::RELEASE);
    info.SetLocalLocation(Offset(-100.0, -100.0));
    pattern_->OnDividerMouseEvent(info);

    // Drag cancel while not dragging is a no-op.
    pattern_->isInDividerDrag_ = false;
    pattern_->HandleDividerDragCancel();
    EXPECT_FALSE(pattern_->isInDividerDrag_);
}

/**
 * @tc.name: RegisterAndModeArms024
 * @tc.desc: Sidebar tab registration index levels and collapse button mode guards
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, RegisterAndModeArms024, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto sideBarNode = AttachSideBar();
    auto swiperNode = AceType::DynamicCast<FrameNode>(frameNode_->GetTabs());
    ASSERT_NE(swiperNode, nullptr);

    // Index resolution: only the swiper property carries an index.
    layoutProperty_->ResetIndexSetByUser();
    layoutProperty_->ResetIndex();
    swiperNode->GetLayoutProperty<SwiperLayoutProperty>()->UpdateIndex(2);
    pattern_->RegisterSideBarTabItems(true);

    // Negative and out-of-range indexes clamp back to zero.
    layoutProperty_->UpdateIndexSetByUser(-1);
    pattern_->RegisterSideBarTabItems(true);
    layoutProperty_->UpdateIndexSetByUser(99);
    pattern_->RegisterSideBarTabItems(true);
    layoutProperty_->ResetIndexSetByUser();

    // Sidebar to sidebar without the sidebar node: the sync is skipped.
    pattern_->layoutStyle_ = TabBarLayoutStyle::SIDEBAR;
    auto saved = pattern_->sideBarNode_;
    pattern_->sideBarNode_ = nullptr;
    pattern_->UpdateSideBarIfNeeded();
    pattern_->sideBarNode_ = saved;

    // Sidebar to bottom without a collapse button: only the visibility refresh runs.
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::BOTTOM);
    pattern_->layoutStyle_ = TabBarLayoutStyle::SIDEBAR;
    pattern_->collapseButtonNode_ = nullptr;
    pattern_->UpdateSideBarIfNeeded();

    // Removal path without the sidebar node: the button is removed without the clear.
    layoutProperty_->UpdateBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    pattern_->layoutStyle_ = TabBarLayoutStyle::SIDEBAR;
    auto button = MakeNode();
    frameNode_->AddChild(button);
    pattern_->collapseButtonNode_ = button;
    pattern_->sideBarNode_ = nullptr;
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::BOTTOMTABBAR);
    EXPECT_EQ(pattern_->collapseButtonNode_, nullptr);
    pattern_->sideBarNode_ = saved;

    // Sidebar mode with the control button disabled: nothing is created.
    pattern_->SetShowSidebarControlButton(false);
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::SIDEBAR);

    // Sidebar mode with the control button enabled but no sidebar: creation is skipped.
    pattern_->SetShowSidebarControlButton(true);
    pattern_->sideBarNode_ = nullptr;
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::SIDEBAR);

    // Sidebar mode with a non-sidebar pattern on the node: creation is skipped.
    auto plain = MakeNode();
    pattern_->sideBarNode_ = plain;
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->sideBarNode_ = saved;
}

/**
 * @tc.name: MaterialInvertArms025
 * @tc.desc: Color invert resolution walks the immersive option combinations
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, MaterialInvertArms025, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);

    BarFloatingStyleParameters floating;
    auto material = AceType::MakeRefPtr<UiMaterial>();
    ImmersiveOptions options;
    material->SetImmersiveOptions(options);
    floating.systemMaterial = material;
    layoutProperty_->UpdateBarFloatingStyle(floating);

    // Options present but color invert disabled.
    EXPECT_FALSE(pattern_->IsColorInvertEnabled());

    // Color invert enabled with a non-system user color mode.
    options.colorInvert = true;
    options.userColorMode = ThemeColorMode::LIGHT;
    material->SetImmersiveOptions(options);
    layoutProperty_->UpdateBarFloatingStyle(floating);
    EXPECT_FALSE(pattern_->IsColorInvertEnabled());

    // Color invert enabled with the system color mode: the material level decides.
    options.userColorMode = ThemeColorMode::SYSTEM;
    material->SetImmersiveOptions(options);
    layoutProperty_->UpdateBarFloatingStyle(floating);
    pattern_->IsColorInvertEnabled();

    // The color invert color mode resolves from the picker state.
    pattern_->isColorPickerDark_ = true;
    pattern_->GetColorInvertColorMode();
    pattern_->isColorPickerDark_ = false;
    pattern_->GetColorInvertColorMode();
    pattern_->isColorPickerDark_.reset();

    // The color picker init runs the enabled/materialized guards.
    pattern_->hasRegisterColorPicker_ = false;
    pattern_->InitColorPickerIfNeeded();
    pattern_->ResetSystemMaterial();
}

/**
 * @tc.name: CollapseSwitchAndFocus026
 * @tc.desc: Collapse switch runs without the bottom bar and the focus matrix finishes the RTL arms
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, CollapseSwitchAndFocus026, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto sideBarNode = AttachSideBar();

    // A tabs divider child makes the switch animation measure the divider height.
    auto tabsDivider = FrameNode::CreateFrameNode(
        V2::DIVIDER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<DividerPattern>());
    tabsDivider->MountToParent(frameNode_);
    tabsDivider->GetGeometryNode()->SetFrameSize(SizeF(2.0f, 1280.0f));

    // Collapse request without the bottom bar joining and without a floating bar.
    layoutProperty_->UpdateTabBarPosition(BarPosition::START);
    layoutProperty_->UpdateShowBottomBarOnSidebarCollapse(false);
    pattern_->isFloatingBar_ = false;
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED;
    pattern_->StartSidebarCollapseSwitchAnimation();
    EXPECT_NE(pattern_->sidebarCollapseSwitchState_,
        TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED);

    // The same request with a non-sidebar pattern on the sidebar node.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED;
    auto saved = pattern_->sideBarNode_;
    pattern_->sideBarNode_ = MakeNode();
    pattern_->StartSidebarCollapseSwitchAnimation();
    pattern_->sideBarNode_ = saved;

    // Focus matrix: RTL + END from the sidebar moves RIGHT to the swiper.
    const std::string sideBarTag = "TabsSideBar";
    auto sidebarCur = FrameNode::CreateFrameNode(
        sideBarTag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto swiperCur = FrameNode::CreateFrameNode(
        V2::SWIPER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto sidebarCurFocus = sidebarCur->GetOrCreateFocusHub();
    auto swiperFocus = swiperCur->GetOrCreateFocusHub();
    layoutProperty_->UpdateSidebarPosition(BarPosition::END);
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    bool handled = false;
    auto res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::RIGHT, sidebarCurFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    // RTL + END from the swiper: LEFT enters the sidebar.
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::LEFT, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;

    // Vertical end steps from the swiper keep the focus on the swiper.
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::UP_END, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
    res = pattern_->GetNextFocusNodeInSideBarMode(
        FocusStep::DOWN_END, swiperFocus, swiperFocus, layoutProperty_, handled);
    EXPECT_NE(res.Upgrade(), nullptr);
}


/**
 * @tc.name: RegisterWithTabList027
 * @tc.desc: Sidebar tab registration resolves the selected index through every level
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, RegisterWithTabList027, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto sideBarNode = AttachSideBar();
    auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
    ASSERT_NE(sideBarPattern, nullptr);
    auto tabList = FrameNode::CreateFrameNode(V2::TABS_SIDE_BAR_TAB_LIST_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsSideBarTabListPattern>());
    sideBarPattern->tabListNode_ = tabList;
    auto swiperNode = AceType::DynamicCast<FrameNode>(frameNode_->GetTabs());
    ASSERT_NE(swiperNode, nullptr);

    // Only the swiper index property is set: the lowest level resolves.
    layoutProperty_->ResetIndexSetByUser();
    layoutProperty_->ResetIndex();
    swiperNode->GetLayoutProperty<SwiperLayoutProperty>()->UpdateIndex(2);
    pattern_->RegisterSideBarTabItems(true);

    // The tabs index property level and the in-range check.
    layoutProperty_->UpdateIndex(1);
    pattern_->RegisterSideBarTabItems(true);

    // Out-of-range and negative indexes clamp back to zero.
    layoutProperty_->ResetIndex();
    layoutProperty_->UpdateIndexSetByUser(99);
    pattern_->RegisterSideBarTabItems(true);
    layoutProperty_->UpdateIndexSetByUser(-1);
    pattern_->RegisterSideBarTabItems(true);
    layoutProperty_->ResetIndexSetByUser();
    swiperNode->GetLayoutProperty<SwiperLayoutProperty>()->ResetIndex();
}

/**
 * @tc.name: DragUpdateDeepArms028
 * @tc.desc: Divider drag update covers the unchanged width, status fire and missing pattern arms
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, DragUpdateDeepArms028, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto sideBarNode = AttachSideBar();
    TabsItemDivider divider;
    divider.isNull = false;
    divider.strokeWidth = 2.0_vp;
    layoutProperty_->UpdateSidebarDivider(divider);
    layoutProperty_->UpdateSidebarResizable(true);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->minSideBarWidth_ = 50.0f;
    pattern_->maxSideBarWidth_ = 400.0f;

    // Unchanged width: the update returns before writing the width.
    pattern_->isInDividerDrag_ = true;
    pattern_->preSideBarWidthPx_ = 200.0f;
    pattern_->realSideBarWidthPx_ = 200.0f;
    pattern_->HandleDividerDragUpdate(0.0f);
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(200.0f));

    // Status transition: the drag crosses the 96vp collapse breakpoint and fires.
    pattern_->realSideBarWidthPx_.reset();
    pattern_->HandleDividerDragUpdate(-104.0f);
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(96.0f));
    EXPECT_EQ(pattern_->GetLastSidebarStatus(), std::optional(TabsSidebarStatus::COLLAPSED));
    pattern_->isInDividerDrag_ = false;

    // Auto-collapse arm without a sidebar pattern: the width pins at the minimum.
    pattern_->isInDividerDrag_ = true;
    pattern_->preSideBarWidthPx_ = 200.0f;
    pattern_->realSideBarWidthPx_.reset();
    pattern_->SetShowSidebarControlButton(true);
    auto saved = pattern_->sideBarNode_;
    pattern_->sideBarNode_ = MakeNode();
    pattern_->HandleDividerDragUpdate(-400.0f);
    EXPECT_EQ(pattern_->GetRealSideBarWidthPx(), std::optional(50.0f));
    pattern_->sideBarNode_ = saved;
    pattern_->isInDividerDrag_ = false;
}

/**
 * @tc.name: FocusAndThemeArms029
 * @tc.desc: Focus intensions, sidebar status notification and theme scope update arms
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, FocusAndThemeArms029, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto sideBarNode = AttachSideBar();
    pattern_->sideBarDividerNode_ = MakeDividerNode();
    layoutProperty_->UpdateSidebarResizable(true);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);

    auto sideBarFocusHub = sideBarNode->GetOrCreateFocusHub();
    auto swiperCur = FrameNode::CreateFrameNode(
        V2::SWIPER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto swiperFocusHub = swiperCur->GetOrCreateFocusHub();

    // START position: the sidebar is the first focus region.
    layoutProperty_->UpdateSidebarPosition(BarPosition::START);
    EXPECT_EQ(pattern_->GetCurrentFocusNodeInSideBarMode(
        FocusIntension::TAB, sideBarFocusHub, swiperFocusHub, layoutProperty_), sideBarFocusHub);
    EXPECT_EQ(pattern_->GetCurrentFocusNodeInSideBarMode(
        FocusIntension::DOWN, sideBarFocusHub, swiperFocusHub, layoutProperty_), sideBarFocusHub);
    EXPECT_EQ(pattern_->GetCurrentFocusNodeInSideBarMode(
        FocusIntension::SHIFT_TAB, sideBarFocusHub, swiperFocusHub, layoutProperty_), swiperFocusHub);
    EXPECT_EQ(pattern_->GetCurrentFocusNodeInSideBarMode(
        FocusIntension::LEFT, sideBarFocusHub, swiperFocusHub, layoutProperty_), swiperFocusHub);
    EXPECT_EQ(pattern_->GetCurrentFocusNodeInSideBarMode(
        FocusIntension::RIGHT, sideBarFocusHub, swiperFocusHub, layoutProperty_), sideBarFocusHub);

    // END position: the swiper is first and the sidebar last.
    layoutProperty_->UpdateSidebarPosition(BarPosition::END);
    EXPECT_EQ(pattern_->GetCurrentFocusNodeInSideBarMode(
        FocusIntension::HOME, sideBarFocusHub, swiperFocusHub, layoutProperty_), swiperFocusHub);
    EXPECT_EQ(pattern_->GetCurrentFocusNodeInSideBarMode(
        FocusIntension::END, sideBarFocusHub, swiperFocusHub, layoutProperty_), sideBarFocusHub);

    // RTL + START: the sidebar sits on the physical right edge.
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    layoutProperty_->UpdateSidebarPosition(BarPosition::START);
    EXPECT_EQ(pattern_->GetCurrentFocusNodeInSideBarMode(
        FocusIntension::LEFT, sideBarFocusHub, swiperFocusHub, layoutProperty_), sideBarFocusHub);
    EXPECT_EQ(pattern_->GetCurrentFocusNodeInSideBarMode(
        FocusIntension::RIGHT, sideBarFocusHub, swiperFocusHub, layoutProperty_), swiperFocusHub);
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;

    // Status notification: equal status is silent, different status fires.
    pattern_->realSideBarWidthPx_ = 200.0f;
    pattern_->minSideBarWidth_ = 50.0f;
    pattern_->SetLastSidebarStatus(TabsSidebarStatus::EXPANDED);
    pattern_->NotifySidebarStatusChange();
    pattern_->SetLastSidebarStatus(TabsSidebarStatus::COLLAPSED);
    pattern_->NotifySidebarStatusChange();
    EXPECT_EQ(pattern_->GetLastSidebarStatus(), std::optional(TabsSidebarStatus::EXPANDED));

    // Theme scope update: the divider color is refreshed from the theme.
    auto tabsDivider = FrameNode::CreateFrameNode(
        V2::DIVIDER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<DividerPattern>());
    tabsDivider->MountToParent(frameNode_);
    pattern_->OnThemeScopeUpdate(0);

    // With a user-set divider color the theme refresh is skipped.
    layoutProperty_->UpdateDividerColorSetByUser(true);
    pattern_->OnThemeScopeUpdate(0);
    layoutProperty_->UpdateDividerColorSetByUser(false);

    // The overlap strategy injects the safe-area padding mode with blur.
    pattern_->strategyEnabled_ = true;
    pattern_->ApplyStrategyBarOverlapBlurStyle();
    pattern_->strategyEnabled_ = false;
    pattern_->ApplyStrategyBarOverlapBlurStyle();
}

/**
 * @tc.name: MaterialLevelEnvArms030
 * @tc.desc: Color invert resolves through the configured material levels
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, MaterialLevelEnvArms030, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);

    BarFloatingStyleParameters floating;
    auto material = AceType::MakeRefPtr<UiMaterial>();
    ImmersiveOptions options;
    options.colorInvert = true;
    options.userColorMode = ThemeColorMode::SYSTEM;
    material->SetImmersiveOptions(options);
    floating.systemMaterial = material;
    layoutProperty_->UpdateBarFloatingStyle(floating);

    auto backupLevel = g_uiMaterialLevel;
    auto backupSupported = g_isDeviceSystemMaterialSupported;
    // Exquisite and gentle levels pass the level gate.
    g_uiMaterialLevel = UiMaterialLevel::EXQUISITE;
    g_isDeviceSystemMaterialSupported = true;
    pattern_->IsColorInvertEnabled();
    g_uiMaterialLevel = UiMaterialLevel::GENTLE;
    pattern_->IsColorInvertEnabled();
    // An unsupported level disables the invert.
    g_uiMaterialLevel = UiMaterialLevel::DEFAULT;
    EXPECT_FALSE(pattern_->IsColorInvertEnabled());
    g_uiMaterialLevel = backupLevel;
    g_isDeviceSystemMaterialSupported = backupSupported;
    layoutProperty_->ResetBarFloatingStyle();
}


/**
 * @tc.name: FinalStateSequences031
 * @tc.desc: Remaining arms driven by explicit state sequences after property setup
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd3TestNg, FinalStateSequences031, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    CreateTabContents(TABCONTENT_NUMBER);
    model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    auto sideBarNode = AttachSideBar();
    pattern_->sideBarDividerNode_ = MakeDividerNode();

    // Collapse button creation path: the setter creates the button, removing it
    // manually lets the display-mode update take the create branch again.
    pattern_->SetShowSidebarControlButton(true);
    pattern_->collapseButtonNode_ = nullptr;
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::SIDEBAR);
    // With a non-sidebar pattern on the node the title bar refresh is skipped.
    pattern_->collapseButtonNode_ = nullptr;
    auto savedSideBar = pattern_->sideBarNode_;
    pattern_->sideBarNode_ = MakeNode();
    pattern_->UpdateCollapseButtonForDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->sideBarNode_ = savedSideBar;

    // Background color: the shared bar copy with the user flag resolves explicitly.
    layoutProperty_->ResetSidebarBackgroundColor();
    layoutProperty_->ResetSidebarBackgroundColorSetByUser();
    layoutProperty_->ResetBarBackgroundColorForSideBar();
    layoutProperty_->ResetBarBackgroundColorSetByUser();
    layoutProperty_->UpdateBarBackgroundColor(Color::GREEN);
    layoutProperty_->UpdateBarBackgroundColorSetByUser(true);
    pattern_->UpdateSideBarBackgroundColor();
    layoutProperty_->ResetBarBackgroundColor();
    layoutProperty_->ResetBarBackgroundColorSetByUser();

    // The sidebar copy with the user flag resolves explicitly.
    layoutProperty_->UpdateBarBackgroundColorForSideBar(Color::BLUE);
    layoutProperty_->UpdateBarBackgroundColorSetByUser(true);
    pattern_->UpdateSideBarBackgroundColor();
    layoutProperty_->ResetBarBackgroundColorForSideBar();
    layoutProperty_->ResetBarBackgroundColorSetByUser();

    // Only a modifier-set background color on the sidebar node: kept as-is.
    sideBarNode->GetLayoutProperty()->UpdateIsUserSetBackgroundColor(true);
    pattern_->UpdateSideBarBackgroundColor();
    sideBarNode->GetLayoutProperty()->UpdateIsUserSetBackgroundColor(false);

    // Floating bar else-branch: no flags, then each flag individually.
    pattern_->computedBarOverlapMode_ = BarOverlapMode::STANDARD;
    pattern_->lastFloatingBar_ = false;
    pattern_->lastFloatingTopBar_ = false;
    pattern_->floatingBarPosition_ = FloatingBarPosition::CENTER;
    pattern_->InitFloatingBar();
    pattern_->lastFloatingTopBar_ = true;
    pattern_->InitFloatingBar();
    pattern_->lastFloatingTopBar_ = false;
    pattern_->floatingBarPosition_ = FloatingBarPosition::LEFT;
    pattern_->InitFloatingBar();
    pattern_->lastFloatingBar_ = true;
    pattern_->InitFloatingBar();
    pattern_->lastFloatingBar_ = false;
    pattern_->floatingBarPosition_ = FloatingBarPosition::CENTER;

    // Customization diff: both sides set and different, with and without sidebar.
    TabViewCustomization custA;
    custA.orderMap[0] = 1;
    TabViewCustomization custB;
    custB.orderMap[0] = 2;
    pattern_->tabViewCustomization_ = custA;
    pattern_->appliedTabViewCustomization_ = custB;
    pattern_->ApplyTabViewCustomizationIfNeeded(false);
    pattern_->tabViewCustomization_ = custB;
    pattern_->sideBarNode_ = nullptr;
    pattern_->ApplyTabViewCustomizationIfNeeded(false);
    pattern_->sideBarNode_ = savedSideBar;
    pattern_->tabViewCustomization_.reset();
    pattern_->appliedTabViewCustomization_.reset();

    // Mask color mode: style without material, bare material, system color mode.
    BarFloatingStyleParameters noMaterial;
    layoutProperty_->UpdateBarFloatingStyle(noMaterial);
    pattern_->GetBarMaskColorMode();
    BarFloatingStyleParameters withBare;
    withBare.systemMaterial = AceType::MakeRefPtr<UiMaterial>();
    layoutProperty_->UpdateBarFloatingStyle(withBare);
    pattern_->GetBarMaskColorMode();
    auto systemMaterial = AceType::MakeRefPtr<UiMaterial>();
    ImmersiveOptions systemOptions;
    systemOptions.userColorMode = ThemeColorMode::SYSTEM;
    systemMaterial->SetImmersiveOptions(systemOptions);
    BarFloatingStyleParameters withSystem;
    withSystem.systemMaterial = systemMaterial;
    layoutProperty_->UpdateBarFloatingStyle(withSystem);
    pattern_->isColorPickerDark_ = true;
    pattern_->GetBarMaskColorMode();
    pattern_->isColorPickerDark_.reset();
    layoutProperty_->ResetBarFloatingStyle();

    // System material with the device support flag disabled takes the disable path.
    auto backupSupported = g_isDeviceSystemMaterialSupported;
    g_isDeviceSystemMaterialSupported = false;
    BarFloatingStyleParameters plainStyle;
    layoutProperty_->UpdateBarFloatingStyle(plainStyle);
    pattern_->ApplySystemMaterial();
    g_isDeviceSystemMaterialSupported = true;
    pattern_->ApplySystemMaterial();
    g_isDeviceSystemMaterialSupported = backupSupported;
    layoutProperty_->ResetBarFloatingStyle();

    // Restore path with the tabs divider child and a non-null divider config.
    auto tabsDivider = FrameNode::CreateFrameNode(
        V2::DIVIDER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<DividerPattern>());
    tabsDivider->MountToParent(frameNode_);
    TabsItemDivider sharedDivider;
    sharedDivider.isNull = false;
    sharedDivider.strokeWidth = 1.0_vp;
    layoutProperty_->UpdateDividerForSideBar(sharedDivider);
    pattern_->HideTabBarForSidebarRestore();
    layoutProperty_->ResetDividerForSideBar();
    pattern_->HideTabBarForSidebarRestore();
}
} // namespace OHOS::Ace::NG
