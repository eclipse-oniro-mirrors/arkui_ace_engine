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
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/search/bridge/search_custom_modifier.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/shape/polygon_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_tab_list_pattern.h"

namespace OHOS::Ace::NG {
namespace {
RefPtr<Theme> GetSideBarTddTheme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
}

float CollapseBreakpointPx()
{
    return static_cast<float>(Dimension(96.0f, DimensionUnit::VP).ConvertToPx());
}

float IconHideBreakpointPx()
{
    return static_cast<float>(Dimension(116.0f, DimensionUnit::VP).ConvertToPx());
}

RefPtr<FrameNode> MakeStackNode()
{
    return FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
}
} // namespace

class TabsSideBarPatternTddTestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetSideBarTddTheme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetSideBarTddTheme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        TestNG::TearDownTestSuite();
        g_isConfigChangePerform = false;
    }

    // Build the real sidebar through the tabs pipeline: SetBarLayoutStyle(SIDEBAR)
    // makes CreateTabsDone mount a TabsSideBarPattern side bar with containers,
    // tab list and item column fully assembled.
    RefPtr<TabsSideBarPattern> CreateRealSideBar()
    {
        TabsModelNG model = CreateTabs();
        CreateTabContents(TABCONTENT_NUMBER);
        model.SetBarLayoutStyle(TabBarLayoutStyle::SIDEBAR);
        CreateTabsDone(model);
        auto sideBarNode = pattern_->GetSideBarNode();
        EXPECT_NE(sideBarNode, nullptr);
        return sideBarNode ? sideBarNode->GetPattern<TabsSideBarPattern>() : nullptr;
    }
};

/**
 * @tc.name: BreakpointTransitionMatrix001
 * @tc.desc: Width breakpoint transitions drive the layout mode, title bar, tab list, divider and search node updates
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, BreakpointTransitionMatrix001, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    layoutProperty_->UpdateSidebarResizable(true);

    TabsSidebarTitleBarOptions options;
    options.isNull = false;
    options.icon = "icon.png";
    options.text = "title";
    sb->SetSidebarTitleBarOptions(options);
    sb->SetShowSidebarControlButton(true);
    sb->UpdateTitleBarContent();
    ASSERT_NE(sb->titleBarRowNode_, nullptr);
    ASSERT_NE(sb->titleBarIconNode_, nullptr);
    ASSERT_NE(sb->titleBarTextNode_, nullptr);
    ASSERT_NE(sb->headerContainerNode_, nullptr);

    auto searchNode = MakeStackNode();
    searchNode->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(120.0_vp), CalcLength(40.0_vp)));
    searchNode->MountToParent(sb->headerContainerNode_);
    sb->searchContainerNode_ = searchNode;

    // Expanded width: no breakpoint transition happens on the first pass.
    pattern_->realSideBarWidthPx_ = IconHideBreakpointPx() * 2.0f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_FALSE(sb->IsCollapsedLayoutMode());

    // Narrow width: both breakpoints flip, title bar hides, divider appears, search hides.
    pattern_->realSideBarWidthPx_ = CollapseBreakpointPx() * 0.5f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_TRUE(sb->IsCollapsedLayoutMode());
    EXPECT_EQ(sb->titleBarIconNode_->GetLayoutProperty()->GetVisibility(),
        std::optional(VisibleType::GONE));
    EXPECT_NE(sb->GetHeaderTabListDividerNode(), nullptr);
    EXPECT_EQ(searchNode->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::GONE));

    // Intermediate width: only the collapse breakpoint flips back.
    pattern_->realSideBarWidthPx_ = (CollapseBreakpointPx() + IconHideBreakpointPx()) / 2.0f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_FALSE(sb->IsCollapsedLayoutMode());

    // Expanded again: the divider flips back to GONE and the search area is restored.
    pattern_->realSideBarWidthPx_ = IconHideBreakpointPx() * 2.0f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_EQ(searchNode->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));
    EXPECT_EQ(sb->titleBarIconNode_->GetLayoutProperty()->GetVisibility(),
        std::optional(VisibleType::VISIBLE));
}

/**
 * @tc.name: TitleBarContentVariants002
 * @tc.desc: UpdateTitleBarContent creates, reuses and removes the icon and text nodes for each options variant
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, TitleBarContentVariants002, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    sb->SetShowSidebarControlButton(false);

    // Empty options: no icon and no text nodes, the row is gone.
    sb->UpdateTitleBarContent();
    EXPECT_EQ(sb->titleBarIconNode_, nullptr);
    EXPECT_EQ(sb->titleBarTextNode_, nullptr);

    // Icon only: the icon node is created, no text node.
    TabsSidebarTitleBarOptions options;
    options.isNull = false;
    options.icon = "icon.png";
    sb->SetSidebarTitleBarOptions(options);
    sb->UpdateTitleBarContent();
    EXPECT_NE(sb->titleBarIconNode_, nullptr);
    EXPECT_EQ(sb->titleBarTextNode_, nullptr);

    // Text only: the icon node is removed, the text node is created.
    TabsSidebarTitleBarOptions textOnly;
    textOnly.isNull = false;
    textOnly.text = "title";
    sb->SetSidebarTitleBarOptions(textOnly);
    sb->UpdateTitleBarContent();
    EXPECT_EQ(sb->titleBarIconNode_, nullptr);
    EXPECT_NE(sb->titleBarTextNode_, nullptr);

    // Icon + text: both nodes exist and the icon gets the trailing margin.
    TabsSidebarTitleBarOptions both;
    both.isNull = false;
    both.icon = "icon.png";
    both.text = "title";
    sb->SetSidebarTitleBarOptions(both);
    sb->UpdateTitleBarContent();
    EXPECT_NE(sb->titleBarIconNode_, nullptr);
    EXPECT_NE(sb->titleBarTextNode_, nullptr);

    // Icon only again: the text node is removed.
    sb->SetSidebarTitleBarOptions(options);
    sb->UpdateTitleBarContent();
    EXPECT_EQ(sb->titleBarTextNode_, nullptr);

    // Collapsed layout mode tail: the breakpoint state is re-applied to the nodes.
    // No-button collapsed: the icon stays visible; the text hides; the row
    // carries the symmetric 20vp centering paddings.
    pattern_->realSideBarWidthPx_ = CollapseBreakpointPx() * 0.5f;
    sb->isCollapsedLayoutMode_ = true;
    // 48px is below the 116vp icon-hide breakpoint too, so both flags are set
    // (UpdateTitleBarByWidth now takes the two breakpoint states, not the width).
    sb->isTitleBarContentHidden_ = true;
    sb->SetSidebarTitleBarOptions(both);
    sb->UpdateTitleBarContent();
    EXPECT_EQ(sb->titleBarIconNode_->GetLayoutProperty()->GetVisibility(),
        std::optional(VisibleType::VISIBLE));
    EXPECT_EQ(sb->titleBarTextNode_->GetLayoutProperty()->GetVisibility(),
        std::optional(VisibleType::GONE));
    auto tailRowProp = sb->titleBarRowNode_->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(tailRowProp, nullptr);
    ASSERT_NE(tailRowProp->GetPaddingProperty(), nullptr);
    EXPECT_EQ(tailRowProp->GetPaddingProperty()->start, std::optional(CalcLength(20.0_vp)));
    EXPECT_EQ(tailRowProp->GetPaddingProperty()->end, std::optional(CalcLength(20.0_vp)));

    // Missing header container: CreateTitleBarRowIfNeeded keeps the existing row.
    auto headerContainer = sb->headerContainerNode_;
    sb->headerContainerNode_ = nullptr;
    sb->UpdateTitleBarContent();
    EXPECT_NE(sb->titleBarRowNode_, nullptr);
    sb->headerContainerNode_ = headerContainer;
}

/**
 * @tc.name: HeaderTabListDividerArms003
 * @tc.desc: EnsureHeaderTabListDivider creates, reorders, re-creates and toggles the divider
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, HeaderTabListDividerArms003, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(sb->tabListNode_, nullptr);
    auto tabListPattern = sb->tabListNode_->GetPattern<TabsSideBarTabListPattern>();
    ASSERT_NE(tabListPattern, nullptr);
    auto columnNode = tabListPattern->GetTabItemContainerNode();
    ASSERT_NE(columnNode, nullptr);

    // First call: the divider is created and becomes visible.
    sb->EnsureHeaderTabListDivider(true);
    auto divider = sb->GetHeaderTabListDividerNode();
    ASSERT_NE(divider, nullptr);
    EXPECT_EQ(divider->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));

    // Second call: already mounted at index 0 and already visible, nothing changes.
    sb->EnsureHeaderTabListDivider(true);
    EXPECT_EQ(sb->GetHeaderTabListDividerNode(), divider);

    // A child inserted at index 0 pushes the divider away; it is moved back to slot 0.
    auto other = MakeStackNode();
    columnNode->AddChild(other, 0);
    sb->EnsureHeaderTabListDivider(true);
    EXPECT_EQ(columnNode->GetChildIndexById(other->GetId()), 1);

    // Detached divider: it is re-created and mounted again.
    columnNode->RemoveChild(divider);
    sb->EnsureHeaderTabListDivider(true);
    EXPECT_NE(sb->GetHeaderTabListDividerNode(), nullptr);

    // Hidden: the divider flips to GONE.
    sb->EnsureHeaderTabListDivider(false);
    EXPECT_EQ(sb->GetHeaderTabListDividerNode()->GetLayoutProperty()->GetVisibility(),
        std::optional(VisibleType::GONE));

    // Tab list without a column: the reordering block is skipped entirely.
    auto savedTabList = sb->tabListNode_;
    auto bareTabList = FrameNode::CreateFrameNode(V2::TABS_SIDE_BAR_TAB_LIST_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsSideBarTabListPattern>());
    sb->tabListNode_ = bareTabList;
    sb->EnsureHeaderTabListDivider(true);
    sb->tabListNode_ = savedTabList;
}

/**
 * @tc.name: SearchNodeMatrix004
 * @tc.desc: UpdateSearchNodeIfNeeded handles null, clearing, re-creation and no-change options
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, SearchNodeMatrix004, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(sb->headerContainerNode_, nullptr);
    ASSERT_NE(sb->tabListNode_, nullptr);

    // No incoming options: nothing happens.
    sb->UpdateSearchNodeIfNeeded();
    EXPECT_EQ(sb->searchContainerNode_, nullptr);

    // Identical valid options: the no-recreate early return runs before any
    // search component creation.
    TabsSidebarSearchableOptions options;
    options.isNull = false;
    options.searchText = "abc";
    options.placeholder = "ph";
    sb->searchableOptions_ = options;
    sb->SetSideBarSearchableOptions(options);
    sb->UpdateSearchNodeIfNeeded();
    EXPECT_EQ(sb->searchContainerNode_, nullptr);

    // A change callback wired through OnSearchChange runs the filter path.
    std::string received;
    TabsSidebarSearchableOptions withCallback = options;
    withCallback.searchCallback = [&received](const std::string& text) { received = text; };
    sb->searchableOptions_ = withCallback;
    sb->searchContainerNode_ = MakeStackNode();
    sb->OnSearchChange(u"def");
    EXPECT_EQ(received, "def");

    // Without a callback only the filter is refreshed.
    sb->searchableOptions_ = options;
    sb->OnSearchChange(u"ghi");
    EXPECT_EQ(received, "def");

    // Null searchable options: OnSearchChange returns early.
    TabsSidebarSearchableOptions nullOptions;
    sb->searchableOptions_ = nullOptions;
    sb->OnSearchChange(u"xyz");

    // Null options with a mounted container: the container is removed and the
    // search filter is cleared.
    sb->SetSideBarSearchableOptions(nullOptions);
    sb->UpdateSearchNodeIfNeeded();
    EXPECT_EQ(sb->searchContainerNode_, nullptr);

    // Null options without a container: the early return path.
    sb->SetSideBarSearchableOptions(nullOptions);
    sb->UpdateSearchNodeIfNeeded();
    EXPECT_EQ(sb->searchContainerNode_, nullptr);
}

/**
 * @tc.name: SearchNodeByWidthArms005
 * @tc.desc: UpdateSearchNodeByWidth hides (GONE) and restores (VISIBLE) the search container
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, SearchNodeByWidthArms005, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(sb->headerContainerNode_, nullptr);

    auto searchNode = MakeStackNode();
    searchNode->MountToParent(sb->headerContainerNode_);
    sb->searchContainerNode_ = searchNode;
    auto headerProp = sb->headerContainerNode_->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(headerProp, nullptr);

    // Collapsed layout: the search container becomes GONE and the header centers.
    sb->UpdateSearchNodeByWidth(true);
    EXPECT_EQ(searchNode->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::GONE));
    EXPECT_EQ(headerProp->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::CENTER);

    // Expanded layout: the search container is restored and the header re-aligns to start.
    sb->UpdateSearchNodeByWidth(false);
    EXPECT_EQ(searchNode->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));
    EXPECT_EQ(headerProp->GetCrossAxisAlignValue(FlexAlign::CENTER), FlexAlign::FLEX_START);

    // A missing search container is guarded.
    sb->searchContainerNode_ = nullptr;
    sb->UpdateSearchNodeByWidth(true);
    sb->UpdateSearchNodeByWidth(false);
}

/**
 * @tc.name: CollapseSideBarGuards006
 * @tc.desc: CollapseSideBar and OnCollapseButtonClick honor the collapsed and busy guards
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, CollapseSideBarGuards006, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(pattern_, nullptr);

    // Already collapsed: nothing happens.
    sb->isCollapsed_ = true;
    sb->CollapseSideBar();
    EXPECT_TRUE(sb->isCollapsed_);

    // Busy switch: the request is rejected.
    sb->isCollapsed_ = false;
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED;
    sb->CollapseSideBar();
    EXPECT_FALSE(sb->isCollapsed_);
    sb->OnCollapseButtonClick();

    // Free switch: the collapse runs and the state machine records the request.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;
    sb->CollapseSideBar();
    EXPECT_TRUE(sb->isCollapsed_);
    EXPECT_EQ(pattern_->sidebarCollapseSwitchState_, TabsPattern::SidebarCollapseSwitchState::COLLAPSE_REQUESTED);
}

/**
 * @tc.name: SpringAnimationArms007
 * @tc.desc: PlayCollapseButtonPositionAnimation skips without an offset and animates with one
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, SpringAnimationArms007, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);

    auto button = MakeStackNode();
    button->MountToParent(sb->GetHeaderContainerNode());
    sb->collapseButtonNode_ = button;

    // No previous offset: the first animation request is skipped.
    sb->lastCollapseButtonOffset_.reset();
    sb->PlayCollapseButtonPositionAnimation();

    // Non-zero offset delta: the spring animation runs synchronously.
    sb->lastCollapseButtonOffset_ = OffsetF(10.0f, 10.0f);
    sb->PlayCollapseButtonPositionAnimation();

    // Zero offset delta: the animation exits on the NearZero check.
    sb->lastCollapseButtonOffset_ = OffsetF(0.0f, 0.0f);
    sb->PlayCollapseButtonPositionAnimation();
    SUCCEED();
}

/**
 * @tc.name: ColorConfigurationAndMaterial008
 * @tc.desc: OnColorConfigurationUpdate re-applies colors and scroll effects for both enabled flags
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, ColorConfigurationAndMaterial008, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);

    // RTL + end-side sidebar: the collapse icon glyph is mirrored and the
    // triangle rings are selected accordingly.
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    layoutProperty_->UpdateSidebarPosition(BarPosition::END);
    auto iconNode = sb->CreateCollapseButtonIcon();
    ASSERT_NE(iconNode, nullptr);
    sb->collapseButtonIconNode_ = iconNode;
    ASSERT_NE(sb->collapseButtonTriangleNode_, nullptr);
    iconNode->MountToParent(sb->GetHeaderContainerNode());
    sb->UpdateCollapseButtonIcon();

    // LTR + start-side sidebar: the other mirror direction.
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;
    layoutProperty_->UpdateSidebarPosition(BarPosition::START);
    sb->UpdateCollapseButtonIcon();

    // Both scroll effects disabled: only the button color path runs.
    sb->OnColorConfigurationUpdate();

    // Header scroll effect enabled: the header mask blur is refreshed.
    sb->isScrollEffectEnabled_ = true;
    sb->headerContainerMaskBlurNode_ = MakeStackNode();
    sb->headerContainerMaskNode_ = MakeStackNode();
    sb->OnColorConfigurationUpdate();

    // Bottom bar scroll effect enabled: the bottom mask blur is refreshed.
    sb->isScrollEffectEnabled_ = false;
    sb->isBottomBarScrollEffectEnabled_ = true;
    sb->bottomBarMaskBlurNode_ = MakeStackNode();
    sb->bottomBarMaskNode_ = MakeStackNode();
    sb->OnColorConfigurationUpdate();

    // The immersive material application is guarded by the enable flag.
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    layoutProperty_->UpdateEnableSidebarImmersiveMaterial(true);
    sb->ApplySidebarSystemMaterial();
    sb->ResetSidebarSystemMaterial();
    SUCCEED();
}

/**
 * @tc.name: TabListAndHeaderGuards009
 * @tc.desc: CreateTabListIfNeeded is idempotent and header sync mounts and removes headers
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, TabListAndHeaderGuards009, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(frameNode_, nullptr);
    auto savedTabList = sb->tabListNode_;

    // Existing tab list: the creation path is skipped.
    sb->CreateTabListIfNeeded(frameNode_);
    EXPECT_EQ(sb->tabListNode_, savedTabList);

    // Header changes are applied: mount, replace and remove.
    auto header1 = MakeStackNode();
    sb->SetHeaderNode(header1);
    sb->UpdateHeaderNodeIfNeeded();
    EXPECT_EQ(sb->curHeaderNode_, header1);

    // Same header: nothing changes.
    sb->UpdateHeaderNodeIfNeeded();
    EXPECT_EQ(sb->curHeaderNode_, header1);

    auto header2 = MakeStackNode();
    sb->SetHeaderNode(header2);
    sb->UpdateHeaderNodeIfNeeded();
    EXPECT_EQ(sb->curHeaderNode_, header2);

    sb->SetHeaderNode(nullptr);
    sb->UpdateHeaderNodeIfNeeded();
    EXPECT_EQ(sb->curHeaderNode_, nullptr);

    // Footer and bottom bar follow the same sync semantics.
    auto footer1 = MakeStackNode();
    sb->SetFooterNode(footer1);
    sb->UpdateFooterNodeIfNeeded();
    EXPECT_EQ(sb->curFooterNode_, footer1);

    auto bottomBar1 = MakeStackNode();
    sb->SetBottomBarNode(bottomBar1);
    sb->UpdateBottomBarNodeIfNeeded();
    EXPECT_EQ(sb->curBottomBarNode_, bottomBar1);
}

/**
 * @tc.name: ModifyDoneVisibilityMatrix010
 * @tc.desc: OnModifyDone flips container visibility for the empty and populated header variants
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, ModifyDoneVisibilityMatrix010, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(sb->headerContainerNode_, nullptr);
    ASSERT_NE(sb->bottomBarContainerNode_, nullptr);

    // No header/search/collapse/title nodes at all: containers are hidden.
    sb->curHeaderNode_ = nullptr;
    sb->searchContainerNode_ = nullptr;
    sb->collapseButtonNode_ = nullptr;
    sb->titleBarRowNode_ = nullptr;
    sb->OnModifyDone();
    EXPECT_EQ(sb->headerContainerNode_->GetLayoutProperty()->GetVisibility(),
        std::optional(VisibleType::GONE));

    // With a title bar row: the header container becomes visible.
    TabsSidebarTitleBarOptions options;
    options.isNull = false;
    options.text = "title";
    sb->SetSidebarTitleBarOptions(options);
    sb->SetShowSidebarControlButton(true);
    sb->OnModifyDone();
    EXPECT_NE(sb->titleBarRowNode_, nullptr);
    EXPECT_EQ(sb->headerContainerNode_->GetLayoutProperty()->GetVisibility(),
        std::optional(VisibleType::VISIBLE));

    // With a bottom bar node: the bottom container becomes visible.
    sb->SetBottomBarNode(MakeStackNode());
    sb->OnModifyDone();
    EXPECT_EQ(sb->bottomBarContainerNode_->GetLayoutProperty()->GetVisibility(),
        std::optional(VisibleType::VISIBLE));
}

/**
 * @tc.name: CollapseClickStatusArms011
 * @tc.desc: OnCollapseButtonClick fires the sidebar status change on first, changed and unchanged states
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, CollapseClickStatusArms011, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(pattern_, nullptr);
    layoutProperty_->UpdateSidebarResizable(true);
    pattern_->SetCurrentBarDisplayMode(TabBarDisplayMode::SIDEBAR);
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;
    pattern_->SetLastSidebarStatus(TabsSidebarStatus::COLLAPSED);

    // First click: no stored status, the callback fires and stores HIDDEN.
    sb->isCollapsed_ = false;
    pattern_->lastSidebarStatus_.reset();
    sb->OnCollapseButtonClick();
    EXPECT_EQ(pattern_->GetLastSidebarStatus(), std::optional(TabsSidebarStatus::HIDDEN));

    // Second click: the stored status differs from the new target, fires again.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;
    sb->OnCollapseButtonClick();
    EXPECT_EQ(pattern_->GetLastSidebarStatus(), std::optional(TabsSidebarStatus::EXPANDED));

    // Third click: the stored status already matches the target, no fire.
    pattern_->sidebarCollapseSwitchState_ = TabsPattern::SidebarCollapseSwitchState::NONE;
    pattern_->SetLastSidebarStatus(TabsSidebarStatus::HIDDEN);
    sb->OnCollapseButtonClick();
    EXPECT_EQ(pattern_->GetLastSidebarStatus(), std::optional(TabsSidebarStatus::HIDDEN));
}

/**
 * @tc.name: TitleBarByWidthVariantArms012
 * @tc.desc: UpdateTitleBarByWidth covers text-only, empty and node-less variants with both control button states
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, TitleBarByWidthVariantArms012, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(sb->headerContainerNode_, nullptr);

    // Text-only options without a control button: no breakpoint handling — the
    // text stays visible and simply truncates.
    TabsSidebarTitleBarOptions textOnly;
    textOnly.isNull = false;
    textOnly.text = "title";
    sb->SetSidebarTitleBarOptions(textOnly);
    sb->UpdateTitleBarContent();
    ASSERT_NE(sb->titleBarTextNode_, nullptr);
    sb->UpdateTitleBarByWidth(true, true);
    EXPECT_EQ(sb->titleBarTextNode_->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));
    sb->UpdateTitleBarByWidth(false, false);
    EXPECT_EQ(sb->titleBarTextNode_->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));
    EXPECT_EQ(sb->titleBarTextNode_->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));

    // Node-less pass: both icon and text nodes are absent.
    sb->titleBarIconNode_ = nullptr;
    sb->titleBarTextNode_ = nullptr;
    sb->UpdateTitleBarByWidth(true, true);

    // Empty options: neither icon nor text drives the hide rule.
    TabsSidebarTitleBarOptions empty;
    sb->SetSidebarTitleBarOptions(empty);
    sb->UpdateTitleBarByWidth(true, true);

    // Icon-only options without a control button: nothing hides at any width —
    // even ≤116vp — and at the collapsed breakpoint the row's symmetric
    // paddings center the icon (the sidebar layout algorithm insets the row
    // symmetrically, so a padding-centered icon is centered in the sidebar).
    TabsSidebarTitleBarOptions iconOnly;
    iconOnly.isNull = false;
    iconOnly.icon = "icon.png";
    sb->SetSidebarTitleBarOptions(iconOnly);
    sb->SetShowSidebarControlButton(false);
    sb->UpdateTitleBarByWidth(true, true);
    EXPECT_EQ(sb->titleBarRowNode_->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));
    auto rowProp = sb->titleBarRowNode_->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(rowProp, nullptr);
    // Collapsed: 20vp symmetric row paddings plus main-axis CENTER center the icon.
    ASSERT_NE(rowProp->GetPaddingProperty(), nullptr);
    EXPECT_EQ(rowProp->GetPaddingProperty()->start, std::optional(CalcLength(20.0_vp)));
    EXPECT_EQ(rowProp->GetPaddingProperty()->end, std::optional(CalcLength(20.0_vp)));
    EXPECT_EQ(rowProp->GetMainAxisAlign(), std::optional(FlexAlign::CENTER));
    // Expanded: regular paddings and creation-default alignment restored.
    sb->UpdateTitleBarByWidth(false, false);
    EXPECT_EQ(sb->titleBarRowNode_->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));
    EXPECT_EQ(rowProp->GetPaddingProperty()->start, std::optional(CalcLength(8.0_vp)));
    EXPECT_EQ(rowProp->GetPaddingProperty()->end, std::optional(CalcLength(8.0_vp)));
    EXPECT_EQ(rowProp->GetMainAxisAlign(), std::optional(FlexAlign::FLEX_START));

    // Control button shown: the row stays visible even when the content hides.
    sb->SetShowSidebarControlButton(true);
    sb->UpdateTitleBarByWidth(true, true);
    EXPECT_EQ(sb->titleBarRowNode_->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));
    sb->UpdateTitleBarByWidth(false, false);
    EXPECT_EQ(sb->titleBarRowNode_->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));

    // Tab list without the tab list pattern: the layout mode switch is skipped.
    auto savedTabList = sb->tabListNode_;
    auto plainTabList = FrameNode::CreateFrameNode(V2::TABS_SIDE_BAR_TAB_LIST_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    sb->tabListNode_ = plainTabList;
    sb->UpdateTabListLayoutByWidth(true);
    sb->tabListNode_ = savedTabList;

    // Missing header container: the search node update is skipped.
    auto savedHeader = sb->headerContainerNode_;
    sb->headerContainerNode_ = nullptr;
    sb->UpdateSearchNodeByWidth(true);
    sb->headerContainerNode_ = savedHeader;

    // Collapsed pass hides the search area; expanded pass restores it.
    auto searchNode = MakeStackNode();
    searchNode->MountToParent(sb->headerContainerNode_);
    sb->searchContainerNode_ = searchNode;
    sb->UpdateSearchNodeByWidth(true);
    EXPECT_EQ(searchNode->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::GONE));
    sb->UpdateSearchNodeByWidth(false);
    EXPECT_EQ(searchNode->GetLayoutProperty()->GetVisibility(), std::optional(VisibleType::VISIBLE));
}

/**
 * @tc.name: MiscGuardArms013
 * @tc.desc: Idempotent child creation, zero width, bare pattern and OnModifyDone header combinations
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, MiscGuardArms013, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(frameNode_, nullptr);

    // Second child creation pass: every Create*IfNeeded takes its early return.
    sb->CreateChildNodeIfNeeded(frameNode_);

    // Zero width: the breakpoint update is skipped.
    layoutProperty_->UpdateSidebarResizable(true);
    pattern_->realSideBarWidthPx_.reset();
    sb->UpdateLayoutModeByWidth();

    // With a collapse button node the offset snapshot is captured.
    auto button = MakeStackNode();
    sb->collapseButtonNode_ = button;
    pattern_->realSideBarWidthPx_ = CollapseBreakpointPx() * 0.5f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_TRUE(sb->lastCollapseButtonOffset_.has_value());

    // Mixed spring deltas: only one axis is zero.
    sb->PlayNodePositionSpringAnimation(button, OffsetF(0.0f, 10.0f));
    sb->PlayNodePositionSpringAnimation(button, OffsetF(10.0f, 0.0f));

    // A pattern without tabsNode: the RTL helpers take their null guards.
    auto barePattern = AceType::MakeRefPtr<TabsSideBarPattern>();
    auto bareNode = FrameNode::CreateFrameNode(
        V2::TABS_SIDE_BAR_TAG, ElementRegister::GetInstance()->MakeUniqueId(), barePattern);
    EXPECT_NE(barePattern->CreateCollapseButtonIcon(), nullptr);

    // OnModifyDone with only the header node set.
    sb->curHeaderNode_ = MakeStackNode();
    sb->searchContainerNode_ = nullptr;
    sb->collapseButtonNode_ = nullptr;
    sb->titleBarRowNode_ = nullptr;
    sb->OnModifyDone();

    // OnModifyDone with only the search container set.
    sb->curHeaderNode_ = nullptr;
    sb->searchContainerNode_ = MakeStackNode();
    sb->OnModifyDone();

    // OnModifyDone with only the collapse button set.
    sb->searchContainerNode_ = nullptr;
    sb->collapseButtonNode_ = MakeStackNode();
    sb->OnModifyDone();
    sb->collapseButtonNode_ = nullptr;

    // Icon color refresh without a triangle node.
    auto iconNode = sb->CreateCollapseButtonIcon();
    ASSERT_NE(iconNode, nullptr);
    sb->collapseButtonIconNode_ = iconNode;
    sb->collapseButtonTriangleNode_ = nullptr;
    sb->OnColorConfigurationUpdate();

    // Extra bar-tagged children: the bar index bound is exceeded.
    sb->collapseButtonTriangleNode_ = AceType::DynamicCast<FrameNode>(iconNode->GetChildAtIndex(3));
    auto extra1 = MakeStackNode();
    auto extra2 = MakeStackNode();
    iconNode->AddChild(extra1);
    iconNode->AddChild(extra2);
    sb->UpdateCollapseButtonIcon();

    // Title bar tail with the hidden flag and no width.
    TabsSidebarTitleBarOptions options;
    options.isNull = false;
    options.text = "title";
    sb->SetSidebarTitleBarOptions(options);
    sb->isCollapsedLayoutMode_ = false;
    sb->isTitleBarContentHidden_ = true;
    pattern_->realSideBarWidthPx_.reset();
    sb->UpdateTitleBarContent();
}

/**
/**
 * @tc.name: TitleBarNoControlButtonBreakpoints014
 * @tc.desc: Without a control button the titlebar icon never hides; the text
 *           hides at ≤116vp; at ≤96vp the icon centers (symmetric row
 *           paddings); text-only keeps the text visible at all widths
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, TitleBarNoControlButtonBreakpoints014, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    layoutProperty_->UpdateSidebarResizable(true);

    // icon+text titlebar WITHOUT the control button.
    TabsSidebarTitleBarOptions both;
    both.isNull = false;
    both.icon = "icon.png";
    both.text = "title";
    sb->SetSidebarTitleBarOptions(both);
    sb->SetShowSidebarControlButton(false);
    sb->UpdateTitleBarContent();
    ASSERT_NE(sb->titleBarRowNode_, nullptr);
    ASSERT_NE(sb->titleBarIconNode_, nullptr);
    ASSERT_NE(sb->titleBarTextNode_, nullptr);

    auto nodeVisibility = [](const RefPtr<FrameNode>& node) {
        return node->GetLayoutProperty()->GetVisibility();
    };
    auto rowProp = sb->titleBarRowNode_->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(rowProp, nullptr);
    auto iconMarginStart = [sb]() -> std::optional<CalcLength> {
        const auto& margin = sb->titleBarIconNode_->GetLayoutProperty()->GetMarginProperty();
        return margin ? margin->start : std::nullopt;
    };
    auto iconMarginEnd = [sb]() -> std::optional<CalcLength> {
        const auto& margin = sb->titleBarIconNode_->GetLayoutProperty()->GetMarginProperty();
        return margin ? margin->end : std::nullopt;
    };

    // Expanded start: icon and text visible.
    pattern_->realSideBarWidthPx_ = IconHideBreakpointPx() * 2.0f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_EQ(nodeVisibility(sb->titleBarIconNode_), std::optional(VisibleType::VISIBLE));

    // Below 116vp but above 96vp: without a control button the text hides at
    // the same 116vp breakpoint; the icon stays visible, no centering yet.
    pattern_->realSideBarWidthPx_ = (CollapseBreakpointPx() + IconHideBreakpointPx()) / 2.0f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_EQ(nodeVisibility(sb->titleBarIconNode_), std::optional(VisibleType::VISIBLE));
    EXPECT_EQ(nodeVisibility(sb->titleBarTextNode_), std::optional(VisibleType::GONE));

    // At ≤96vp: icon centers via the row's symmetric 20vp paddings (icon
    // margins cleared); text hidden.
    pattern_->realSideBarWidthPx_ = CollapseBreakpointPx() * 0.9f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_EQ(nodeVisibility(sb->titleBarIconNode_), std::optional(VisibleType::VISIBLE));
    EXPECT_EQ(nodeVisibility(sb->titleBarTextNode_), std::optional(VisibleType::GONE));
    ASSERT_NE(rowProp->GetPaddingProperty(), nullptr);
    EXPECT_EQ(rowProp->GetPaddingProperty()->start, std::optional(CalcLength(20.0_vp)));
    EXPECT_EQ(rowProp->GetPaddingProperty()->end, std::optional(CalcLength(20.0_vp)));
    EXPECT_EQ(rowProp->GetMainAxisAlign(), std::optional(FlexAlign::CENTER));
    EXPECT_EQ(iconMarginStart(), std::optional(CalcLength(0.0_vp)));
    EXPECT_EQ(iconMarginEnd(), std::optional(CalcLength(0.0_vp)));

    // Back above 96vp: text restored, regular paddings, creation-default
    // alignment and icon-text gap back.
    pattern_->realSideBarWidthPx_ = CollapseBreakpointPx() * 2.0f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_EQ(nodeVisibility(sb->titleBarIconNode_), std::optional(VisibleType::VISIBLE));
    EXPECT_EQ(nodeVisibility(sb->titleBarTextNode_), std::optional(VisibleType::VISIBLE));
    EXPECT_EQ(rowProp->GetPaddingProperty()->start, std::optional(CalcLength(8.0_vp)));
    EXPECT_EQ(rowProp->GetPaddingProperty()->end, std::optional(CalcLength(8.0_vp)));
    EXPECT_EQ(rowProp->GetMainAxisAlign(), std::optional(FlexAlign::FLEX_START));
    EXPECT_EQ(iconMarginStart(), std::optional(CalcLength(0.0_vp)));
    EXPECT_EQ(iconMarginEnd(), std::optional(CalcLength(12.0_vp)));

    // Text-only titlebar: no breakpoint handling — the text never hides.
    TabsSidebarTitleBarOptions textOnly;
    textOnly.isNull = false;
    textOnly.text = "title";
    sb->SetSidebarTitleBarOptions(textOnly);
    sb->UpdateTitleBarContent();
    ASSERT_NE(sb->titleBarTextNode_, nullptr);
    pattern_->realSideBarWidthPx_ = CollapseBreakpointPx() * 0.5f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_EQ(nodeVisibility(sb->titleBarTextNode_), std::optional(VisibleType::VISIBLE));
}

/**
 * @tc.name: LayoutModeNoResizableGate015
 * @tc.desc: Without sidebarResizable a narrow width does not collapse the sidebar layout
 * @tc.type: FUNC
 */
HWTEST_F(TabsSideBarPatternTddTestNg, LayoutModeNoResizableGate015, TestSize.Level1)
{
    auto sb = CreateRealSideBar();
    ASSERT_NE(sb, nullptr);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);

    // sidebarResizable off: even a narrow width keeps the layout expanded.
    layoutProperty_->UpdateSidebarResizable(false);
    pattern_->realSideBarWidthPx_ = CollapseBreakpointPx() * 0.5f;
    sb->UpdateLayoutModeByWidth();
    EXPECT_FALSE(sb->IsCollapsedLayoutMode());
    EXPECT_FALSE(sb->isTitleBarContentHidden_);

    // The same narrow width collapses the layout once sidebarResizable is on.
    layoutProperty_->UpdateSidebarResizable(true);
    sb->UpdateLayoutModeByWidth();
    EXPECT_TRUE(sb->IsCollapsedLayoutMode());
}

} // namespace OHOS::Ace::NG
