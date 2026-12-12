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
#include <unordered_map>
#include <unordered_set>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/utils/system_properties.h"
#include "core/common/force_split/force_split_constants.h"
#include "core/components/navigation_bar/navigation_bar_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "core/components_ng/pattern/stage/page_info.h"
#include "core/components_ng/pattern/stage/page_pattern.h"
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
constexpr float STAGE_WIDTH = 1000.0f;
constexpr float STAGE_HEIGHT = 800.0f;

RefPtr<ForceSplitManager> GetForceSplitMgr()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    return pipeline ? pipeline->GetForceSplitManager() : nullptr;
}

// Restore every ForceSplitManager knob the cases below touch, so leakage between
// cases cannot change a later expectation.
void ResetForceSplitMgr(const RefPtr<ForceSplitManager>& mgr)
{
    if (!mgr) {
        return;
    }
    mgr->behaviorMode_ = ForceSplitBehaviorMode::NAVIGATION;
    mgr->pagePairs_.clear();
    mgr->transPages_.clear();
    mgr->fullScreenPages_.clear();
    mgr->isRouter_ = false;
    mgr->mode_ = ForceSplitMode::NOT_SPLIT;
    mgr->splitRatio_ = 0.5f;
    mgr->ClearTemporarySplitRatio();
    mgr->SetIsForceSplitDragging(false);
}

RefPtr<ParallelPagePattern> PatternOf(const RefPtr<FrameNode>& page)
{
    return page ? page->GetPattern<ParallelPagePattern>() : nullptr;
}

RefPtr<FrameNode> CreateSplitPage(const std::string& url,
    RouterPageType pageType = RouterPageType::DETAIL_PAGE,
    ForceSplitPageColumnType columnType = ForceSplitPageColumnType::NONE)
{
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(ElementRegister::GetInstance()->MakeUniqueId(), url, url);
    auto pagePattern = AceType::MakeRefPtr<ParallelPagePattern>(pageInfo);
    pagePattern->SetPageType(pageType);
    pagePattern->SetColumnType(columnType);
    // PagePattern::OnShow returns before the first render is done.
    pagePattern->isRenderDone_ = true;
    return FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pagePattern);
}

// Stage node + ParallelStagePattern + ParallelStageManager wired into the mock pipeline.
struct RouterStage {
    RefPtr<FrameNode> stageNode;
    RefPtr<ParallelStagePattern> stagePattern;
    RefPtr<ParallelStageManager> stageManager;

    void Build(PageMode mode = PageMode::SPLIT, bool hasFrameSize = true)
    {
        stagePattern = AceType::MakeRefPtr<ParallelStagePattern>();
        stageNode = FrameNode::CreateFrameNode(
            V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), stagePattern);
        stagePattern->mode_ = mode;
        stageManager = AceType::MakeRefPtr<ParallelStageManager>(stageNode);
        // The linked StageManager base constructor is compiled without ENABLE_SPLIT_MODE, so
        // isNewPageReplacing_ falls into layout padding and keeps the recycled byte value of the
        // previous test. Reset it explicitly so a freshly built stage never looks like a replacing
        // operation, otherwise push/pop/move decisions read a stale "true" flag.
        stageManager->isNewPageReplacing_ = false;
        auto context = MockPipelineContext::GetCurrent();
        if (context) {
            context->stageManager_ = stageManager;
        }
        if (hasFrameSize) {
            stageNode->GetGeometryNode()->SetFrameSize(SizeF(STAGE_WIDTH, STAGE_HEIGHT));
        }
        // Page show/hide callbacks only run inside a stage operation.
        stageManager->isInStageOperation_ = true;
    }

    RefPtr<FrameNode> MakePage(const std::string& url, RouterPageType pageType = RouterPageType::DETAIL_PAGE,
        ForceSplitPageColumnType columnType = ForceSplitPageColumnType::NONE)
    {
        return CreateSplitPage(url, pageType, columnType);
    }

    RefPtr<FrameNode> AddPage(const std::string& url, RouterPageType pageType = RouterPageType::DETAIL_PAGE,
        ForceSplitPageColumnType columnType = ForceSplitPageColumnType::NONE)
    {
        auto page = MakePage(url, pageType, columnType);
        page->MountToParent(stageNode);
        return page;
    }

    // Registers the fallback page on the stage pattern and mounts it only when asked to.
    RefPtr<FrameNode> AddFallback(
        RouterPageType pageType, bool mount, const std::string& url = "fallback")
    {
        auto page = MakePage(url, pageType);
        if (pageType == RouterPageType::RELATED_PAGE) {
            stagePattern->SetRelatedPage(page);
        } else {
            stagePattern->SetPlaceholderPage(page);
        }
        if (mount) {
            page->MountToParent(stageNode);
        }
        return page;
    }

    void UseVirtualStack()
    {
        auto mgr = GetForceSplitMgr();
        if (mgr) {
            mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
        }
    }
};
} // namespace

class ParallelStageTestEightNg : public testing::Test {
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
        preOrientation_ = SystemProperties::orientation_;
        SystemProperties::orientation_ = DeviceOrientation::LANDSCAPE;
        preDeviceType_ = SystemProperties::deviceType_;
        SystemProperties::deviceType_ = DeviceType::TABLET;
        if (MockContainer::container_) {
            ON_CALL(*MockContainer::container_, WindowIsShow()).WillByDefault(Return(true));
        }
    }
    void TearDown() override
    {
        SystemProperties::orientation_ = preOrientation_;
        SystemProperties::deviceType_ = preDeviceType_;
        ResetForceSplitMgr(GetForceSplitMgr());
        MockPipelineContext::GetCurrent()->stageManager_ = backupStageManager_;
    }

    RefPtr<StageManager> backupStageManager_ = nullptr;
    DeviceOrientation preOrientation_ = DeviceOrientation::LANDSCAPE;
    DeviceType preDeviceType_ = DeviceType::UNKNOWN;
};

// ===================== EnsureSplitSecondaryPageIfNeeded =====================

/**
 * @tc.name: EnsureSplitSecondaryStackModeSkips001
 * @tc.desc: Outside the split mode no fallback page is mounted on the secondary side.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, EnsureSplitSecondaryStackModeSkips001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build(PageMode::STACK);
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto fallback = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    ASSERT_FALSE(stage.stagePattern->GetIsSplit());

    stage.stageManager->EnsureSplitSecondaryPageIfNeeded();

    EXPECT_LT(stage.stageNode->GetChildIndex(fallback), 0);
    EXPECT_FALSE(PatternOf(fallback)->GetIsShow());
}

/**
 * @tc.name: EnsureSplitSecondaryNoHomeMounts001
 * @tc.desc: Without a home page the placeholder is mounted and shown on the secondary side.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, EnsureSplitSecondaryNoHomeMounts001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.AddPage("detail", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto fallback = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    auto fallbackPattern = PatternOf(fallback);
    ASSERT_NE(fallbackPattern, nullptr);
    fallbackPattern->isOnShow_ = false;
    ASSERT_EQ(stage.stageManager->GetHomePage(), nullptr);

    stage.stageManager->EnsureSplitSecondaryPageIfNeeded();

    EXPECT_GE(stage.stageNode->GetChildIndex(fallback), 0);
    EXPECT_TRUE(fallbackPattern->GetIsShow());
}

/**
 * @tc.name: EnsureSplitSecondaryKeepsExistingSecondary001
 * @tc.desc: A home page plus a real secondary page needs no placeholder at all.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, EnsureSplitSecondaryKeepsExistingSecondary001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto secondary = stage.AddPage("secondary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto fallback = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    stage.stageManager->InvalidateRouterColumnNodes();
    ASSERT_EQ(stage.stageManager->GetTopSecondaryColumnPage(), secondary);

    stage.stageManager->EnsureSplitSecondaryPageIfNeeded();

    EXPECT_LT(stage.stageNode->GetChildIndex(fallback), 0);
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), secondary);
}

/**
 * @tc.name: EnsureSplitSecondaryHomeWithoutSecondaryMounts001
 * @tc.desc: A lone home page gets the placeholder mounted and shown as secondary page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, EnsureSplitSecondaryHomeWithoutSecondaryMounts001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto fallback = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    auto fallbackPattern = PatternOf(fallback);
    ASSERT_NE(fallbackPattern, nullptr);
    fallbackPattern->isOnShow_ = false;
    ASSERT_EQ(stage.stageManager->GetHomePage(), home);
    ASSERT_EQ(stage.stageManager->GetTopSecondaryColumnPage(), nullptr);

    stage.stageManager->EnsureSplitSecondaryPageIfNeeded();

    EXPECT_GE(stage.stageNode->GetChildIndex(fallback), 0);
    EXPECT_TRUE(fallbackPattern->GetIsShow());
}

/**
 * @tc.name: EnsureSplitSecondaryMountedFallbackNotReshown001
 * @tc.desc: An already mounted placeholder is left alone, so a hidden one stays hidden.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, EnsureSplitSecondaryMountedFallbackNotReshown001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto fallback = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, true, "placeholder");
    auto fallbackPattern = PatternOf(fallback);
    ASSERT_NE(fallbackPattern, nullptr);
    fallbackPattern->isOnShow_ = false;
    ASSERT_GE(stage.stageNode->GetChildIndex(fallback), 0);

    stage.stageManager->EnsureSplitSecondaryPageIfNeeded();

    EXPECT_GE(stage.stageNode->GetChildIndex(fallback), 0);
    EXPECT_FALSE(fallbackPattern->GetIsShow());
}

// ===================== PopPageInSplitMode =====================

/**
 * @tc.name: PopPageInSplitModeEmptyStage001
 * @tc.desc: Popping from a stage without any page fails and keeps the tree untouched.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInSplitModeEmptyStage001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    ASSERT_EQ(stage.stageNode->TotalChildCount(), 0);

    EXPECT_FALSE(stage.stageManager->PopPageInSplitMode(true, false));
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 0);
    EXPECT_EQ(stage.stageManager->GetLastPage(), nullptr);
}

/**
 * @tc.name: PopPageInSplitModeDetailTopHidesOnly001
 * @tc.desc: Popping a detail top page removes and hides it, and does not show the next
 *           page when needShowNext is false.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInSplitModeDetailTopHidesOnly001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(detailB)->isOnShow_ = true;
    PatternOf(detailA)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->PopPageInSplitMode(false, false));

    EXPECT_LT(stage.stageNode->GetChildIndex(detailB), 0);
    EXPECT_FALSE(PatternOf(detailB)->GetIsShow());
    EXPECT_FALSE(PatternOf(detailA)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPage(), detailA);
    EXPECT_EQ(stage.stagePattern->GetHomePage(), home);
}

/**
 * @tc.name: PopPageInSplitModeShowsNewTop001
 * @tc.desc: With two stack pages left the new top page receives onPageShow.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInSplitModeShowsNewTop001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(detailB)->isOnShow_ = true;
    PatternOf(detailA)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->PopPageInSplitMode(true, false));

    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_FALSE(PatternOf(detailB)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPage(), detailA);
    // SetHomePage keeps the home page visible in split mode, so the divider node is mounted at
    // index 0 besides the home page and the new top detail page.
    EXPECT_TRUE(stage.stagePattern->HasDividerNode());
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 3);
}

/**
 * @tc.name: PopPageInSplitModeHomeTopHidesRelated001
 * @tc.desc: Popping a home top page hides the related page and the home page, then shows
 *           the remaining detail page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInSplitModeHomeTopHidesRelated001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto related = stage.AddFallback(RouterPageType::RELATED_PAGE, true, "related");
    PatternOf(home)->isOnShow_ = true;
    PatternOf(related)->isOnShow_ = true;
    PatternOf(detailA)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->PopPageInSplitMode(true, false));

    EXPECT_LT(stage.stageNode->GetChildIndex(related), 0);
    EXPECT_LT(stage.stageNode->GetChildIndex(home), 0);
    EXPECT_FALSE(PatternOf(related)->GetIsShow());
    EXPECT_FALSE(PatternOf(home)->GetIsShow());
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPage(), detailA);
}

/**
 * @tc.name: PopPageInSplitModeReplacingMountsFallback001
 * @tc.desc: While replacing a page the fallback of the new home top page is mounted and
 *           shown during pop instead of during push.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInSplitModeReplacingMountsFallback001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.stageManager->isNewPageReplacing_ = true;
    auto homeOld = stage.AddPage("homeOld", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto homeNew = stage.AddPage("homeNew", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, true, "placeholder");
    PatternOf(homeNew)->isOnShow_ = true;
    PatternOf(placeholder)->isOnShow_ = true;
    PatternOf(homeOld)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->PopPageInSplitMode(false, false));

    EXPECT_LT(stage.stageNode->GetChildIndex(homeNew), 0);
    EXPECT_FALSE(PatternOf(homeNew)->GetIsShow());
    EXPECT_FALSE(PatternOf(homeOld)->GetIsShow());
    EXPECT_GE(stage.stageNode->GetChildIndex(placeholder), 0);
    EXPECT_TRUE(PatternOf(placeholder)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPage(), placeholder);
    EXPECT_EQ(stage.stagePattern->GetHomePage(), homeOld);
}

// ===================== PopPageToIndexInSplitMode =====================

/**
 * @tc.name: PopPageToIndexInSplitModeNegativePopSize001
 * @tc.desc: An index above the stack top pops nothing and reports failure.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageToIndexInSplitModeNegativePopSize001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    ASSERT_EQ(stage.stageNode->TotalChildCount(), 2);

    EXPECT_FALSE(stage.stageManager->PopPageToIndexInSplitMode(5, true, false));
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 2);
    EXPECT_EQ(stage.stageManager->GetLastPage(), detailA);
}

/**
 * @tc.name: PopPageToIndexInSplitModeZeroPopSize001
 * @tc.desc: Popping to the current stack top succeeds without touching the tree.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageToIndexInSplitModeZeroPopSize001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(detailA)->isOnShow_ = true;

    EXPECT_TRUE(stage.stageManager->PopPageToIndexInSplitMode(1, true, false));

    EXPECT_EQ(stage.stageNode->TotalChildCount(), 2);
    EXPECT_EQ(stage.stageManager->GetLastPage(), detailA);
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
}

/**
 * @tc.name: PopPageToIndexInSplitModeShowsDetailDest001
 * @tc.desc: Popping one detail page hides it and shows the detail destination page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageToIndexInSplitModeShowsDetailDest001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(detailB)->isOnShow_ = true;
    PatternOf(detailA)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->PopPageToIndexInSplitMode(1, true, false));

    EXPECT_LT(stage.stageNode->GetChildIndex(detailB), 0);
    EXPECT_FALSE(PatternOf(detailB)->GetIsShow());
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_TRUE(stage.stagePattern->HasDividerNode());
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 3);
    EXPECT_EQ(stage.stagePattern->GetHomePage(), home);
}

/**
 * @tc.name: PopPageToIndexInSplitModeHomeDestMountsFallback001
 * @tc.desc: A home destination page mounts the placeholder, which then stays on the
 *           stack while the popped pages are removed below it.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageToIndexInSplitModeHomeDestMountsFallback001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    PatternOf(detailA)->isOnShow_ = true;
    PatternOf(detailB)->isOnShow_ = true;
    PatternOf(home)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->PopPageToIndexInSplitMode(0, true, false));

    EXPECT_LT(stage.stageNode->GetChildIndex(detailA), 0);
    EXPECT_LT(stage.stageNode->GetChildIndex(detailB), 0);
    EXPECT_FALSE(PatternOf(detailA)->GetIsShow());
    EXPECT_FALSE(PatternOf(home)->GetIsShow());
    EXPECT_TRUE(PatternOf(placeholder)->GetIsShow());
    EXPECT_TRUE(stage.stagePattern->HasDividerNode());
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 3);
    EXPECT_EQ(stage.stageManager->GetLastPage(), placeholder);
}

/**
 * @tc.name: PopPageToIndexInSplitModePoppedFallbackAborts001
 * @tc.desc: A fallback page inside the popped range aborts the operation, but the pages
 *           hidden before it stay hidden.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageToIndexInSplitModePoppedFallbackAborts001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, true, "placeholder");
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(detailA)->isOnShow_ = true;

    EXPECT_FALSE(stage.stageManager->PopPageToIndexInSplitMode(0, true, false));

    EXPECT_EQ(stage.stageNode->TotalChildCount(), 3);
    EXPECT_FALSE(PatternOf(detailA)->GetIsShow());
    EXPECT_GE(stage.stageNode->GetChildIndex(placeholder), 0);
    EXPECT_GE(stage.stageNode->GetChildIndex(home), 0);
}

// ===================== MovePageToFrontInSplitMode =====================

/**
 * @tc.name: MovePageToFrontInSplitModeTooFewChildren001
 * @tc.desc: A mounted fallback page needs a home page below it, otherwise the move fails.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontInSplitModeTooFewChildren001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, true, "placeholder");
    ASSERT_EQ(stage.stageNode->TotalChildCount(), 2);

    EXPECT_FALSE(stage.stageManager->MovePageToFrontInSplitMode(home, true, false));

    EXPECT_EQ(stage.stageNode->TotalChildCount(), 2);
    EXPECT_EQ(stage.stageManager->GetLastPage(), placeholder);
}

/**
 * @tc.name: MovePageToFrontInSplitModePrePageNotHome001
 * @tc.desc: The page below a mounted fallback must be a home page, otherwise the move
 *           fails and the tree stays untouched.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontInSplitModePrePageNotHome001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, true, "placeholder");

    EXPECT_FALSE(stage.stageManager->MovePageToFrontInSplitMode(detailA, true, false));

    EXPECT_EQ(stage.stageNode->TotalChildCount(), 3);
    EXPECT_EQ(stage.stageNode->GetChildIndex(detailA), 0);
    EXPECT_EQ(stage.stageManager->GetLastPage(), placeholder);
}

/**
 * @tc.name: MovePageToFrontInSplitModeNodeIsPreTop001
 * @tc.desc: Moving the page that is already the visible primary top is a no-op success.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontInSplitModeNodeIsPreTop001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, true, "placeholder");
    PatternOf(home)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->MovePageToFrontInSplitMode(home, true, false));

    EXPECT_EQ(stage.stageNode->TotalChildCount(), 3);
    EXPECT_EQ(stage.stageNode->GetChildIndex(home), 1);
    EXPECT_FALSE(PatternOf(home)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPage(), placeholder);
}

/**
 * @tc.name: MovePageToFrontInSplitModeDetailToFront001
 * @tc.desc: Moving a detail page to front hides the old top page and shows the new one.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontInSplitModeDetailToFront001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(detailB)->isOnShow_ = true;
    PatternOf(detailA)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->MovePageToFrontInSplitMode(detailA, true, false));

    EXPECT_TRUE(stage.stagePattern->HasDividerNode());
    EXPECT_EQ(stage.stageNode->GetChildIndex(detailA), 3);
    EXPECT_EQ(stage.stageManager->GetLastPage(), detailA);
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_FALSE(PatternOf(detailB)->GetIsShow());
    EXPECT_EQ(stage.stagePattern->GetHomePage(), home);
}

/**
 * @tc.name: MovePageToFrontInSplitModeHomeToFrontMountsFallback001
 * @tc.desc: Moving a home page to front mounts and shows the placeholder behind it.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontInSplitModeHomeToFrontMountsFallback001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    PatternOf(detailB)->isOnShow_ = true;

    EXPECT_TRUE(stage.stageManager->MovePageToFrontInSplitMode(home, true, false));

    EXPECT_TRUE(stage.stagePattern->HasDividerNode());
    EXPECT_EQ(stage.stageNode->GetChildIndex(home), 3);
    EXPECT_EQ(stage.stageManager->GetLastPage(), placeholder);
    EXPECT_TRUE(PatternOf(placeholder)->GetIsShow());
    EXPECT_FALSE(PatternOf(detailB)->GetIsShow());
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 5);
}

/**
 * @tc.name: MovePageToFrontInSplitModeRemovesMountedFallback001
 * @tc.desc: A mounted fallback page is detached when another page moves to front, and
 *           the previous home page is used as the outgoing transition page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontInSplitModeRemovesMountedFallback001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, true, "placeholder");
    PatternOf(placeholder)->isOnShow_ = true;
    PatternOf(detailA)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->MovePageToFrontInSplitMode(detailA, true, false));

    EXPECT_LT(stage.stageNode->GetChildIndex(placeholder), 0);
    EXPECT_FALSE(PatternOf(placeholder)->GetIsShow());
    EXPECT_TRUE(stage.stagePattern->HasDividerNode());
    EXPECT_EQ(stage.stageNode->GetChildIndex(detailA), 2);
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPage(), detailA);
    EXPECT_EQ(stage.stagePattern->GetHomePage(), home);
}

// ===================== PushPageInVirtualStackBasedSplit =====================

/**
 * @tc.name: PushPageInVirtualStackFirstLoadSkipsLayout001
 * @tc.desc: Before the window size is known the new page is mounted and shown, but the
 *           stage is not marked for measure.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PushPageInVirtualStackFirstLoadSkipsLayout001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build(PageMode::SPLIT, false);
    stage.UseVirtualStack();
    ASSERT_FALSE(stage.stageNode->GetGeometryNode()->GetMarginFrameSize().IsPositive());
    auto detail = stage.MakePage("detail", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);

    EXPECT_TRUE(stage.stageManager->PushPageInVirtualStackBasedSplit(detail, true, false));

    EXPECT_GE(stage.stageNode->GetChildIndex(detail), 0);
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detail);
    EXPECT_TRUE(PatternOf(detail)->GetIsShow());
    EXPECT_EQ(stage.stagePattern->currentPageIndex_, PatternOf(detail)->GetPageInfo()->GetPageId());
}

/**
 * @tc.name: PushPageInVirtualStackSwapsSecondary001
 * @tc.desc: Pushing a new secondary page hides the previous one and shows the new one
 *           while the primary page stays visible.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PushPageInVirtualStackSwapsSecondary001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.MakePage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(home)->isOnShow_ = true;
    PatternOf(detailA)->isOnShow_ = true;

    EXPECT_TRUE(stage.stageManager->PushPageInVirtualStackBasedSplit(detailB, true, false));

    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailB);
    EXPECT_TRUE(PatternOf(detailB)->GetIsShow());
    EXPECT_FALSE(PatternOf(detailA)->GetIsShow());
    EXPECT_TRUE(PatternOf(home)->GetIsShow());
    EXPECT_EQ(stage.stagePattern->currentPageIndex_, PatternOf(detailB)->GetPageInfo()->GetPageId());
}

/**
 * @tc.name: PushPageInVirtualStackKeepsLastVisible001
 * @tc.desc: With needHideLast false the previous secondary page keeps its shown state.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PushPageInVirtualStackKeepsLastVisible001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.MakePage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(detailA)->isOnShow_ = true;

    EXPECT_TRUE(stage.stageManager->PushPageInVirtualStackBasedSplit(detailB, false, false));

    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_TRUE(PatternOf(detailB)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailB);
}

/**
 * @tc.name: PushPageInVirtualStackPushToPrimaryFlow001
 * @tc.desc: A push triggered from the touched secondary column promotes the current top
 *           page to primary and puts the new page on the secondary side.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PushPageInVirtualStackPushToPrimaryFlow001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.MakePage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.stageManager->touchedSecondaryColumnPage_ = detailA;
    PatternOf(home)->isOnShow_ = true;
    PatternOf(detailA)->isOnShow_ = true;
    ASSERT_EQ(stage.stageManager->GetLastPageInStack(), detailA);

    EXPECT_TRUE(stage.stageManager->PushPageInVirtualStackBasedSplit(detailB, true, false));

    EXPECT_EQ(PatternOf(detailA)->GetColumnType(), ForceSplitPageColumnType::PRIMARY);
    EXPECT_EQ(PatternOf(detailB)->GetColumnType(), ForceSplitPageColumnType::SECONDARY);
    EXPECT_EQ(stage.stageManager->GetTopPrimaryColumnPage(), detailA);
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailB);
    EXPECT_TRUE(PatternOf(detailB)->GetIsShow());
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_FALSE(PatternOf(home)->GetIsShow());
}

/**
 * @tc.name: PushPageInVirtualStackMountsFallbackWithoutHome001
 * @tc.desc: Without a home page the fallback page is mounted as the primary fallback and
 *           then shown as the secondary result of the push.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PushPageInVirtualStackMountsFallbackWithoutHome001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    auto detailB = stage.MakePage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(detailA)->isOnShow_ = true;
    ASSERT_EQ(stage.stageManager->GetHomePage(), nullptr);

    EXPECT_TRUE(stage.stageManager->PushPageInVirtualStackBasedSplit(detailB, true, false));

    EXPECT_GE(stage.stageNode->GetChildIndex(placeholder), 0);
    EXPECT_TRUE(PatternOf(placeholder)->GetIsShow());
    EXPECT_TRUE(PatternOf(detailB)->GetIsShow());
    EXPECT_FALSE(PatternOf(detailA)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailB);
}

// ===================== PopPageInVirtualStackBasedSplit =====================

/**
 * @tc.name: PopPageInVirtualStackEmptyStage001
 * @tc.desc: Popping from an empty virtual stack stage fails.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInVirtualStackEmptyStage001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    ASSERT_EQ(stage.stageNode->TotalChildCount(), 0);

    EXPECT_FALSE(stage.stageManager->PopPageInVirtualStackBasedSplit(true, false));

    EXPECT_EQ(stage.stageNode->TotalChildCount(), 0);
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), nullptr);
}

/**
 * @tc.name: PopPageInVirtualStackOnlyFallback001
 * @tc.desc: A stage holding only the fallback page has no stack page to pop.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInVirtualStackOnlyFallback001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, true, "placeholder");
    PatternOf(placeholder)->isOnShow_ = false;
    ASSERT_EQ(stage.stageManager->CollectRouterStackPages().size(), 0U);

    EXPECT_FALSE(stage.stageManager->PopPageInVirtualStackBasedSplit(true, false));

    EXPECT_GE(stage.stageNode->GetChildIndex(placeholder), 0);
    EXPECT_FALSE(PatternOf(placeholder)->GetIsShow());
}

/**
 * @tc.name: PopPageInVirtualStackSecondaryTop001
 * @tc.desc: Popping the secondary top page hides it, shows the next secondary page and
 *           keeps the existing secondary side without mounting a fallback.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInVirtualStackSecondaryTop001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    PatternOf(detailB)->isOnShow_ = true;
    PatternOf(home)->isOnShow_ = true;
    ASSERT_FALSE(stage.stageManager->HasRouterPushPageToPrimaryState());

    EXPECT_TRUE(stage.stageManager->PopPageInVirtualStackBasedSplit(true, false));

    EXPECT_LT(stage.stageNode->GetChildIndex(detailB), 0);
    EXPECT_FALSE(PatternOf(detailB)->GetIsShow());
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_TRUE(PatternOf(home)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailA);
    EXPECT_LT(stage.stageNode->GetChildIndex(placeholder), 0);
}

/**
 * @tc.name: PopPageInVirtualStackPushPrimaryState001
 * @tc.desc: In a push-to-primary stack the popped page loses its column state and the
 *           remaining detail page is demoted back to the secondary side.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInVirtualStackPushPrimaryState001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    PatternOf(detailB)->isOnShow_ = true;
    PatternOf(home)->isOnShow_ = false;
    ASSERT_TRUE(stage.stageManager->HasRouterPushPageToPrimaryState());

    EXPECT_TRUE(stage.stageManager->PopPageInVirtualStackBasedSplit(true, false));

    EXPECT_LT(stage.stageNode->GetChildIndex(detailB), 0);
    EXPECT_FALSE(PatternOf(detailB)->GetIsShow());
    EXPECT_TRUE(PatternOf(home)->GetIsShow());
    EXPECT_EQ(PatternOf(detailA)->GetColumnType(), ForceSplitPageColumnType::SECONDARY);
    EXPECT_EQ(stage.stageManager->GetTopPrimaryColumnPage(), home);
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailA);
}

/**
 * @tc.name: PopPageInVirtualStackMountsFallback001
 * @tc.desc: Popping the last secondary page mounts and shows the placeholder as the new
 *           secondary result.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, PopPageInVirtualStackMountsFallback001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    PatternOf(detailA)->isOnShow_ = true;
    PatternOf(home)->isOnShow_ = true;

    EXPECT_TRUE(stage.stageManager->PopPageInVirtualStackBasedSplit(true, true));

    EXPECT_LT(stage.stageNode->GetChildIndex(detailA), 0);
    EXPECT_FALSE(PatternOf(detailA)->GetIsShow());
    EXPECT_GE(stage.stageNode->GetChildIndex(placeholder), 0);
    EXPECT_TRUE(PatternOf(placeholder)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), home);
    EXPECT_TRUE(PatternOf(home)->GetIsShow());
}

// ===================== MovePageToFrontInVirtualStackBasedSplit =====================

/**
 * @tc.name: MovePageToFrontVirtualStackSameTop001
 * @tc.desc: Moving the current stack top to front succeeds without changes and consumes
 *           the touched secondary column record.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontVirtualStackSameTop001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.stageManager->touchedSecondaryColumnPage_ = detailA;
    ASSERT_EQ(stage.stageManager->GetLastPageInStack(), detailA);

    EXPECT_TRUE(stage.stageManager->MovePageToFrontInVirtualStackBasedSplit(detailA, true, false));

    EXPECT_EQ(stage.stageNode->TotalChildCount(), 2);
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailA);
    EXPECT_EQ(stage.stageManager->touchedSecondaryColumnPage_.Upgrade(), nullptr);
}

/**
 * @tc.name: MovePageToFrontVirtualStackBeforeFallback001
 * @tc.desc: The moved page is placed below a mounted fallback page, and the fallback is
 *           detached once it is no longer part of the visible result.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontVirtualStackBeforeFallback001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, true, "placeholder");
    PatternOf(detailB)->isOnShow_ = true;
    PatternOf(detailA)->isOnShow_ = false;

    EXPECT_TRUE(stage.stageManager->MovePageToFrontInVirtualStackBasedSplit(detailA, true, false));

    EXPECT_LT(stage.stageNode->GetChildIndex(placeholder), 0);
    EXPECT_TRUE(stage.stagePattern->HasDividerNode());
    EXPECT_EQ(stage.stageNode->GetChildIndex(detailA), 3);
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailA);
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_FALSE(PatternOf(detailB)->GetIsShow());
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 4);
}

/**
 * @tc.name: MovePageToFrontVirtualStackPromotesTouchedTop001
 * @tc.desc: A move triggered from the touched secondary column promotes that column page
 *           to primary and hides the primary page that leaves the visible result.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontVirtualStackPromotesTouchedTop001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->pagePairs_ = { { "detailB", { "detailA" } } };
    ASSERT_TRUE(stage.stageManager->IsVirtualStackBasedSplit());
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.stageManager->touchedSecondaryColumnPage_ = detailB;
    PatternOf(home)->isOnShow_ = true;
    PatternOf(detailB)->isOnShow_ = true;
    ASSERT_EQ(stage.stageManager->GetLastPageInStack(), detailB);

    EXPECT_TRUE(stage.stageManager->MovePageToFrontInVirtualStackBasedSplit(detailA, true, false));

    EXPECT_EQ(PatternOf(detailB)->GetColumnType(), ForceSplitPageColumnType::PRIMARY);
    EXPECT_EQ(stage.stageManager->GetTopPrimaryColumnPage(), detailB);
    EXPECT_TRUE(PatternOf(detailB)->GetIsShow());
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_FALSE(PatternOf(home)->GetIsShow());
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailA);
}

/**
 * @tc.name: MovePageToFrontVirtualStackTransitionWithoutAnimation001
 * @tc.desc: When the visible result does not change, a transition move reports the
 *           transition end without starting the column animation.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontVirtualStackTransitionWithoutAnimation001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto detailB = stage.AddPage("detailB", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    stage.stageManager->touchedSecondaryColumnPage_ = detailB;
    PatternOf(detailA)->isOnShow_ = true;
    PatternOf(detailB)->isOnShow_ = true;
    ASSERT_TRUE(stage.stageManager->HasRouterPushPageToPrimaryState());

    EXPECT_TRUE(stage.stageManager->MovePageToFrontInVirtualStackBasedSplit(detailA, true, true));

    EXPECT_TRUE(stage.stagePattern->HasDividerNode());
    EXPECT_EQ(stage.stageNode->GetChildIndex(detailA), 3);
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), detailA);
    EXPECT_EQ(stage.stageManager->GetTopPrimaryColumnPage(), detailB);
    EXPECT_TRUE(PatternOf(detailA)->GetIsShow());
    EXPECT_TRUE(PatternOf(detailB)->GetIsShow());
}

/**
 * @tc.name: MovePageToFrontVirtualStackMountsFallback001
 * @tc.desc: Moving the home page to front leaves no secondary page, so the placeholder
 *           is mounted and shown instead.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestEightNg, MovePageToFrontVirtualStackMountsFallback001, TestSize.Level1)
{
    RouterStage stage;
    stage.Build();
    stage.UseVirtualStack();
    auto home = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto detailA = stage.AddPage("detailA", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    auto placeholder = stage.AddFallback(RouterPageType::PLACEHOLDER_PAGE, false, "placeholder");
    PatternOf(detailA)->isOnShow_ = true;
    PatternOf(home)->isOnShow_ = true;

    EXPECT_TRUE(stage.stageManager->MovePageToFrontInVirtualStackBasedSplit(home, true, false));

    EXPECT_GE(stage.stageNode->GetChildIndex(placeholder), 0);
    EXPECT_TRUE(PatternOf(placeholder)->GetIsShow());
    EXPECT_FALSE(PatternOf(detailA)->GetIsShow());
    EXPECT_TRUE(stage.stagePattern->HasDividerNode());
    EXPECT_EQ(stage.stageNode->GetChildIndex(home), 2);
    EXPECT_EQ(stage.stageManager->GetLastPageInStack(), home);
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 4);
}
} // namespace OHOS::Ace::NG
