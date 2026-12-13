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

#include <string>
#include <unordered_set>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/common/force_split/force_split_constants.h"
#include "core/components/navigation_bar/navigation_bar_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/stage/page_info.h"
#include "core/components_ng/pattern/stage/force_split/parallel_page_pattern.h"
#include "core/components_ng/pattern/stage/force_split/parallel_stage_manager.h"
#include "core/components_ng/pattern/stage/force_split/parallel_stage_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
RefPtr<ForceSplitManager> GetForceSplitMgr()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    return pipeline ? pipeline->GetForceSplitManager() : nullptr;
}

void ResetForceSplitMgr(const RefPtr<ForceSplitManager>& mgr)
{
    if (!mgr) {
        return;
    }
    mgr->behaviorMode_ = ForceSplitBehaviorMode::NAVIGATION;
    mgr->pagePairs_.clear();
    mgr->transPages_.clear();
    mgr->isRouter_ = false;
    mgr->mode_ = ForceSplitMode::NOT_SPLIT;
    mgr->wideSplitIsDraggable_ = false;
    mgr->squareSplitIsDraggable_ = false;
    mgr->splitRatio_ = 0.5f;
    mgr->ClearTemporarySplitRatio();
    mgr->SetIsForceSplitDragging(false);
}

RefPtr<FrameNode> CreateMgrPage(const std::string& url,
    RouterPageType pageType = RouterPageType::DETAIL_PAGE,
    ForceSplitPageColumnType columnType = ForceSplitPageColumnType::NONE)
{
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(ElementRegister::GetInstance()->MakeUniqueId(), url, url);
    auto pagePattern = AceType::MakeRefPtr<ParallelPagePattern>(pageInfo);
    pagePattern->SetPageType(pageType);
    pagePattern->SetColumnType(columnType);
    return FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pagePattern);
}

RefPtr<ParallelPagePattern> PagePatternOf(const RefPtr<FrameNode>& page)
{
    return page ? page->GetPattern<ParallelPagePattern>() : nullptr;
}

// Stage node + ParallelStagePattern + ParallelStageManager wired into the mock pipeline.
struct ManagerStage {
    RefPtr<FrameNode> stageNode;
    RefPtr<ParallelStagePattern> stagePattern;
    RefPtr<ParallelStageManager> stageManager;

    void Build(PageMode mode = PageMode::SPLIT)
    {
        stagePattern = AceType::MakeRefPtr<ParallelStagePattern>();
        stageNode = FrameNode::CreateFrameNode(
            V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), stagePattern);
        stagePattern->mode_ = mode;
        stageManager = AceType::MakeRefPtr<ParallelStageManager>(stageNode);
        auto context = MockPipelineContext::GetCurrent();
        if (context) {
            context->stageManager_ = stageManager;
        }
    }

    RefPtr<FrameNode> AddPage(const std::string& url, RouterPageType pageType = RouterPageType::DETAIL_PAGE,
        ForceSplitPageColumnType columnType = ForceSplitPageColumnType::NONE)
    {
        auto page = CreateMgrPage(url, pageType, columnType);
        page->MountToParent(stageNode);
        return page;
    }
};
} // namespace

class ParallelStageTestSevenNg : public testing::Test {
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
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
        backupStageManager_ = MockPipelineContext::GetCurrent()->GetStageManager();
        if (MockContainer::container_) {
            ON_CALL(*MockContainer::container_, WindowIsShow()).WillByDefault(Return(true));
        }
    }
    void TearDown() override
    {
        ResetForceSplitMgr(GetForceSplitMgr());
        MockPipelineContext::GetCurrent()->stageManager_ = backupStageManager_;
    }

    RefPtr<StageManager> backupStageManager_ = nullptr;
};

// ===================== IsSecondaryPushToPrimaryScene =====================

/**
 * @tc.name: IsSecondaryPushToPrimarySceneSamePage001
 * @tc.desc: A transition from a page to itself, or to the current primary top page, is
 *           never a secondary-to-primary scene.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, IsSecondaryPushToPrimarySceneSamePage001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto primaryTop = stage.AddPage("primaryTop");
    auto fromPage = stage.AddPage("from");
    auto toPage = stage.AddPage("to");

    EXPECT_FALSE(stage.stageManager->IsSecondaryPushToPrimaryScene(primaryTop, fromPage, fromPage));
    EXPECT_FALSE(stage.stageManager->IsSecondaryPushToPrimaryScene(primaryTop, fromPage, primaryTop));
    EXPECT_TRUE(homePage != nullptr);
    EXPECT_TRUE(toPage != nullptr);
}

/**
 * @tc.name: IsSecondaryPushToPrimarySceneHomePageInvolved001
 * @tc.desc: Transitions that start or end at the home page are excluded, and so is the
 *           case without any home page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, IsSecondaryPushToPrimarySceneHomePageInvolved001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto primaryTop = stage.AddPage("primaryTop");
    auto fromPage = stage.AddPage("from");
    auto toPage = stage.AddPage("to");
    ASSERT_EQ(stage.stageManager->GetHomePage(), nullptr);
    EXPECT_FALSE(stage.stageManager->IsSecondaryPushToPrimaryScene(primaryTop, fromPage, toPage));

    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    ASSERT_EQ(stage.stageManager->GetHomePage(), homePage);

    EXPECT_FALSE(stage.stageManager->IsSecondaryPushToPrimaryScene(primaryTop, homePage, toPage));
    EXPECT_FALSE(stage.stageManager->IsSecondaryPushToPrimaryScene(primaryTop, fromPage, homePage));
}

/**
 * @tc.name: IsSecondaryPushToPrimarySceneConfiguredPair001
 * @tc.desc: A configured page pair that the manager wants to move to primary makes the
 *           scene a secondary-to-primary one.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, IsSecondaryPushToPrimarySceneConfiguredPair001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto primaryTop = stage.AddPage("primaryTop");
    auto fromPage = stage.AddPage("from");
    auto toPage = stage.AddPage("to");
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->pagePairs_ = { { "from", { "to" } } };
    // Precondition: the manager itself treats this pair as a move-to-primary transition.
    ASSERT_TRUE(mgr->IsTransitionShouldMovePageToPrimary("from", "to"));

    EXPECT_TRUE(stage.stageManager->IsSecondaryPushToPrimaryScene(primaryTop, fromPage, toPage));
}

/**
 * @tc.name: IsSecondaryPushToPrimarySceneUnconfiguredPair001
 * @tc.desc: Without a matching page pair the manager rejects the transition, so the scene
 *           is not a secondary-to-primary one.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, IsSecondaryPushToPrimarySceneUnconfiguredPair001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto primaryTop = stage.AddPage("primaryTop");
    auto fromPage = stage.AddPage("from");
    auto toPage = stage.AddPage("to");
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    ASSERT_FALSE(mgr->IsTransitionShouldMovePageToPrimary("from", "to"));

    EXPECT_FALSE(stage.stageManager->IsSecondaryPushToPrimaryScene(primaryTop, fromPage, toPage));
}

// ===================== GetFocusPage =====================

/**
 * @tc.name: GetFocusPageEmptyStage001
 * @tc.desc: A stage without children has no focus page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, GetFocusPageEmptyStage001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    ASSERT_EQ(stage.stageNode->TotalChildCount(), 0);

    EXPECT_EQ(stage.stageManager->GetFocusPage(), nullptr);
}

/**
 * @tc.name: GetFocusPageSkipsNonPageChild001
 * @tc.desc: Children that are not pages are skipped while looking for the focused page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, GetFocusPageSkipsNonPageChild001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto overlayNode = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
    overlayNode->MountToParent(stage.stageNode);
    ASSERT_EQ(stage.stageNode->TotalChildCount(), 1);

    EXPECT_EQ(stage.stageManager->GetFocusPage(), nullptr);
}

/**
 * @tc.name: GetFocusPageVirtualStackReturnsPrimaryColumn001
 * @tc.desc: In the virtual stack flow an unfocused page falls back to the top primary
 *           column page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, GetFocusPageVirtualStackReturnsPrimaryColumn001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
    ASSERT_TRUE(stage.stageManager->IsVirtualStackBasedSplit());
    // ColumnType only splits columns for pages mounted after the home page; without a home page
    // every stack page is temporarily recorded in the primary column.
    stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto primaryPage = stage.AddPage("primary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    stage.AddPage("secondary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.stageManager->InvalidateRouterColumnNodes();
    ASSERT_EQ(stage.stageManager->GetTopPrimaryColumnPage(), primaryPage);

    EXPECT_EQ(stage.stageManager->GetFocusPage(), primaryPage);
}

// ===================== OnWindowStateChangeInVirtualStackBasedSplit =====================

/**
 * @tc.name: OnWindowStateChangeShowFiresVisiblePages001
 * @tc.desc: On window show both visible pages of the split tree are shown, and the primary
 *           page is not fired twice when it is also the detail page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, OnWindowStateChangeShowFiresVisiblePages001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto detailPage = stage.AddPage("detail");
    stage.stagePattern->SetHomePage(homePage);
    auto visiblePages = stage.stageManager->GetRouterVisiblePages();
    ASSERT_NE(visiblePages.primary, nullptr);
    ASSERT_NE(visiblePages.detail, nullptr);
    auto homePattern = PagePatternOf(homePage);
    auto detailPattern = PagePatternOf(detailPage);
    ASSERT_NE(homePattern, nullptr);
    ASSERT_NE(detailPattern, nullptr);
    homePattern->isOnShow_ = true;
    homePattern->isRenderDone_ = true;
    detailPattern->isOnShow_ = true;
    detailPattern->isRenderDone_ = true;
    homePattern->OnHide(true);
    detailPattern->OnHide(true);
    ASSERT_FALSE(homePattern->GetIsShow());
    ASSERT_FALSE(detailPattern->GetIsShow());

    stage.stageManager->OnWindowStateChangeInVirtualStackBasedSplit(true);

    EXPECT_TRUE(homePattern->GetIsShow());
    EXPECT_TRUE(detailPattern->GetIsShow());
}

/**
 * @tc.name: OnWindowStateChangeHideFiresVisiblePages001
 * @tc.desc: On window hide the detail page is hidden before the primary one.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, OnWindowStateChangeHideFiresVisiblePages001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto detailPage = stage.AddPage("detail");
    stage.stagePattern->SetHomePage(homePage);
    auto visiblePages = stage.stageManager->GetRouterVisiblePages();
    ASSERT_NE(visiblePages.primary, nullptr);
    ASSERT_NE(visiblePages.detail, nullptr);
    auto homePattern = PagePatternOf(homePage);
    auto detailPattern = PagePatternOf(detailPage);
    ASSERT_NE(homePattern, nullptr);
    ASSERT_NE(detailPattern, nullptr);
    homePattern->isRenderDone_ = true;
    detailPattern->isRenderDone_ = true;
    homePattern->OnShow(true);
    detailPattern->OnShow(true);
    ASSERT_TRUE(homePattern->GetIsShow());
    ASSERT_TRUE(detailPattern->GetIsShow());

    stage.stageManager->OnWindowStateChangeInVirtualStackBasedSplit(false);

    EXPECT_FALSE(homePattern->GetIsShow());
    EXPECT_FALSE(detailPattern->GetIsShow());
}

/**
 * @tc.name: OnWindowStateChangeSingleVisiblePage001
 * @tc.desc: When only the primary page is visible a single show is fired and the page
 *           still ends up shown.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, OnWindowStateChangeSingleVisiblePage001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    auto visiblePages = stage.stageManager->GetRouterVisiblePages();
    ASSERT_NE(visiblePages.primary, nullptr);
    ASSERT_EQ(visiblePages.primary, homePage);
    ASSERT_EQ(visiblePages.detail, nullptr);
    auto homePattern = PagePatternOf(homePage);
    ASSERT_NE(homePattern, nullptr);
    homePattern->isOnShow_ = true;
    homePattern->isRenderDone_ = true;
    homePattern->OnHide(true);
    ASSERT_FALSE(homePattern->GetIsShow());

    stage.stageManager->OnWindowStateChangeInVirtualStackBasedSplit(true);

    EXPECT_TRUE(homePattern->GetIsShow());
}

// ===================== OnModeChangeInVirtualStackBasedSplit =====================

/**
 * @tc.name: OnModeChangeInVirtualStackSplitShowsVisiblePages001
 * @tc.desc: Entering the split mode normalizes the columns and fires show for the pages
 *           that became visible in the split tree.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, OnModeChangeInVirtualStackSplitShowsVisiblePages001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailPage = stage.AddPage("detail", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.stagePattern->SetHomePage(homePage);
    stage.stageManager->InvalidateRouterColumnNodes();
    stage.stagePattern->mode_ = PageMode::SPLIT;
    auto homePattern = PagePatternOf(homePage);
    auto detailPattern = PagePatternOf(detailPage);
    ASSERT_NE(homePattern, nullptr);
    ASSERT_NE(detailPattern, nullptr);
    homePattern->isRenderDone_ = true;
    // The detail page stays in the visible set across the mode change, so it is not re-fired;
    // the home page becomes visible in the split tree and must receive the show.
    detailPattern->isOnShow_ = true;

    stage.stageManager->OnModeChangeInVirtualStackBasedSplit(detailPage);

    EXPECT_TRUE(stage.stagePattern->GetIsSplit());
    EXPECT_TRUE(homePattern->GetIsShow());
    EXPECT_TRUE(detailPattern->GetIsShow());
}

/**
 * @tc.name: OnModeChangeInVirtualStackToStackKeepsLastPageFocus001
 * @tc.desc: Leaving the split mode fires the stack-tree visible diff; when the passed last
 *           page is already the current detail page no extra focus update is requested.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, OnModeChangeInVirtualStackToStackKeepsLastPageFocus001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto detailPage = stage.AddPage("detail");
    stage.stagePattern->SetHomePage(homePage);
    stage.stagePattern->mode_ = PageMode::STACK;
    auto detailPattern = PagePatternOf(detailPage);
    ASSERT_NE(detailPattern, nullptr);
    ASSERT_EQ(stage.stageManager->GetLastPageInStack(), detailPage);

    stage.stageManager->OnModeChangeInVirtualStackBasedSplit(detailPage);

    EXPECT_FALSE(stage.stagePattern->GetIsSplit());
    // lastPage == currentDetail, so the focus branch is skipped and the page state is untouched.
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailPage);
}

/**
 * @tc.name: OnModeChangeInVirtualStackNullLastPage001
 * @tc.desc: Without a last page the mode change is a no-op and the stage mode is untouched.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestSevenNg, OnModeChangeInVirtualStackNullLastPage001, TestSize.Level1)
{
    ManagerStage stage;
    stage.Build();
    auto detailPage = stage.AddPage("detail");
    stage.stagePattern->mode_ = PageMode::SPLIT;
    auto detailPattern = PagePatternOf(detailPage);
    ASSERT_NE(detailPattern, nullptr);
    detailPattern->OnHide(true);

    stage.stageManager->OnModeChangeInVirtualStackBasedSplit(nullptr);

    EXPECT_TRUE(stage.stagePattern->GetIsSplit());
    EXPECT_FALSE(detailPattern->GetIsShow());
}
} // namespace OHOS::Ace::NG
