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

#include <cmath>
#include <optional>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/utils/system_properties.h"
#include "core/common/ace_application_info.h"
#include "core/common/force_split/force_split_constants.h"
#include "core/components/navigation_bar/navigation_bar_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "core/components_ng/pattern/navigation/navigation_drag_bar_pattern.h"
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
constexpr float STAGE_WIDTH = 1000.0f;
constexpr float STAGE_HEIGHT = 800.0f;
constexpr float RATIO_EPSILON = 0.01f;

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
    mgr->wideSplitIsDraggable_ = false;
    mgr->squareSplitIsDraggable_ = false;
    mgr->wideSplitRatio_.reset();
    mgr->squareSplitRatio_.reset();
    mgr->splitRatio_ = 0.5f;
    mgr->ClearTemporarySplitRatio();
    mgr->SetIsForceSplitDragging(false);
    mgr->splitDividerColorLight_.reset();
    mgr->splitDividerColorDark_.reset();
}

RefPtr<FrameNode> CreateSplitPage(const std::string& url,
    RouterPageType pageType = RouterPageType::DETAIL_PAGE,
    ForceSplitPageColumnType columnType = ForceSplitPageColumnType::NONE)
{
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(ElementRegister::GetInstance()->MakeUniqueId(), url, url);
    auto pagePattern = AceType::MakeRefPtr<ParallelPagePattern>(pageInfo);
    pagePattern->SetPageType(pageType);
    pagePattern->SetColumnType(columnType);
    return FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pagePattern);
}

// Stage node + ParallelStagePattern + ParallelStageManager wired into the mock pipeline.
struct SplitStage {
    RefPtr<FrameNode> stageNode;
    RefPtr<ParallelStagePattern> stagePattern;
    RefPtr<ParallelStageManager> stageManager;

    void Build(PageMode mode = PageMode::SPLIT, float width = STAGE_WIDTH)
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
        stageNode->GetGeometryNode()->SetFrameSize(SizeF(width, STAGE_HEIGHT));
    }

    RefPtr<FrameNode> AddPage(const std::string& url, RouterPageType pageType = RouterPageType::DETAIL_PAGE,
        ForceSplitPageColumnType columnType = ForceSplitPageColumnType::NONE)
    {
        auto page = CreateSplitPage(url, pageType, columnType);
        page->MountToParent(stageNode);
        return page;
    }
};

SafeAreaInsets MakeSafeAreaInsets()
{
    SafeAreaInsets insets;
    insets.left_ = { 10, 20 };
    insets.right_ = { 30, 40 };
    return insets;
}

// PagePattern::BeforeCreateLayoutWrapper re-derives the page safe area from the pipeline
// SafeAreaManager (ContentRootPattern::BeforeCreateLayoutWrapper overwrites the layout
// property value), so the insets have to be installed as the system safe area of a full
// screen window to survive the re-derivation.
void InstallSystemSafeAreaInsets(const SafeAreaInsets& insets)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    ASSERT_NE(safeAreaManager, nullptr);
    safeAreaManager->UpdateSystemSafeArea(insets);
    safeAreaManager->SetIsFullScreen(true);
}

float ReadScaleX(const RefPtr<FrameNode>& node)
{
    auto renderContext = node ? node->GetRenderContext() : nullptr;
    if (!renderContext) {
        return -1.0f;
    }
    auto scale = renderContext->GetTransformScale();
    return scale.has_value() ? scale.value().x : -1.0f;
}

float ReadTranslateX(const RefPtr<FrameNode>& node)
{
    auto renderContext = node ? node->GetRenderContext() : nullptr;
    if (!renderContext) {
        return -1.0f;
    }
    auto translate = renderContext->GetTransformTranslate();
    return translate.has_value() ? translate.value().x.Value() : -1.0f;
}
} // namespace

class ParallelStageTestFiveNg : public testing::Test {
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
        backupColorMode_ = MockPipelineContext::GetCurrent()->colorMode_;
        backupMockColorMode_ = MockContainer::GetMockColorMode();
        auto safeAreaManager = MockPipelineContext::GetCurrent()->GetSafeAreaManager();
        if (safeAreaManager) {
            backupSystemSafeArea_ = safeAreaManager->GetSystemSafeArea();
            backupIsFullScreen_ = safeAreaManager->IsFullScreen();
        }
        backupRtl_ = AceApplicationInfo::GetInstance().isRightToLeft_;
        AceApplicationInfo::GetInstance().isRightToLeft_ = false;
        preOrientation_ = SystemProperties::orientation_;
        SystemProperties::orientation_ = DeviceOrientation::LANDSCAPE;
        preDeviceType_ = SystemProperties::deviceType_;
        SystemProperties::deviceType_ = DeviceType::TABLET;
    }
    void TearDown() override
    {
        SystemProperties::orientation_ = preOrientation_;
        SystemProperties::deviceType_ = preDeviceType_;
        AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl_;
        MockPipelineContext::GetCurrent()->colorMode_ = backupColorMode_;
        MockContainer::SetMockColorMode(backupMockColorMode_);
        auto safeAreaManager = MockPipelineContext::GetCurrent()->GetSafeAreaManager();
        if (safeAreaManager) {
            safeAreaManager->UpdateSystemSafeArea(backupSystemSafeArea_);
            safeAreaManager->SetIsFullScreen(backupIsFullScreen_);
        }
        ResetForceSplitMgr(GetForceSplitMgr());
        MockPipelineContext::GetCurrent()->stageManager_ = backupStageManager_;
    }

    RefPtr<StageManager> backupStageManager_ = nullptr;
    ColorMode backupColorMode_ = ColorMode::LIGHT;
    ColorMode backupMockColorMode_ = ColorMode::LIGHT;
    SafeAreaInsets backupSystemSafeArea_;
    bool backupIsFullScreen_ = false;
    bool backupRtl_ = false;
    DeviceOrientation preOrientation_ = DeviceOrientation::LANDSCAPE;
    DeviceType preDeviceType_ = DeviceType::UNKNOWN;
};

// ===================== mask / non-page child position helpers =====================

/**
 * @tc.name: GetLeftMaskNodePosition001
 * @tc.desc: The left mask slot follows the divider and drag bar flags.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, GetLeftMaskNodePosition001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    EXPECT_EQ(stage.stagePattern->GetLeftMaskNodePosition(), 0);

    stage.stagePattern->hasDividerNode_ = true;
    EXPECT_EQ(stage.stagePattern->GetLeftMaskNodePosition(), 1);

    stage.stagePattern->hasDragBarNode_ = true;
    EXPECT_EQ(stage.stagePattern->GetLeftMaskNodePosition(), 2);
}

/**
 * @tc.name: GetRightMaskNodePosition001
 * @tc.desc: The right mask slot additionally accounts for an already mounted left mask.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, GetRightMaskNodePosition001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    EXPECT_EQ(stage.stagePattern->GetRightMaskNodePosition(), 0);

    stage.stagePattern->hasDragBarNode_ = true;
    EXPECT_EQ(stage.stagePattern->GetRightMaskNodePosition(), 1);

    stage.stagePattern->hasLeftMaskNode_ = true;
    EXPECT_EQ(stage.stagePattern->GetRightMaskNodePosition(), 2);

    stage.stagePattern->hasDividerNode_ = true;
    EXPECT_EQ(stage.stagePattern->GetRightMaskNodePosition(), 3);
}

/**
 * @tc.name: GetNonPageChildrenSize001
 * @tc.desc: Every non-page child flag contributes one to the reported size.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, GetNonPageChildrenSize001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    EXPECT_EQ(stage.stagePattern->GetNonPageChildrenSize(), 0);

    stage.stagePattern->hasDividerNode_ = true;
    stage.stagePattern->hasDragBarNode_ = true;
    EXPECT_EQ(stage.stagePattern->GetNonPageChildrenSize(), 2);

    stage.stagePattern->hasLeftMaskNode_ = true;
    stage.stagePattern->hasRightMaskNode_ = true;
    EXPECT_EQ(stage.stagePattern->GetNonPageChildrenSize(), 4);
}

// ===================== GetOrCreateMaskNode =====================

/**
 * @tc.name: GetOrCreateMaskNodeCachesPerSide001
 * @tc.desc: Each side creates its mask node once and reuses it on later calls.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, GetOrCreateMaskNodeCachesPerSide001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto leftMask = stage.stagePattern->GetOrCreateMaskNode(true);
    ASSERT_NE(leftMask, nullptr);
    auto rightMask = stage.stagePattern->GetOrCreateMaskNode(false);
    ASSERT_NE(rightMask, nullptr);

    EXPECT_NE(leftMask, rightMask);
    EXPECT_EQ(stage.stagePattern->GetOrCreateMaskNode(true), leftMask);
    EXPECT_EQ(stage.stagePattern->GetOrCreateMaskNode(false), rightMask);
    EXPECT_EQ(stage.stagePattern->leftMaskNode_, leftMask);
    EXPECT_EQ(stage.stagePattern->rightMaskNode_, rightMask);
}

// ===================== ShowForceSplitMask / RemoveForceSplitMask =====================

/**
 * @tc.name: ShowForceSplitMaskAddsBothMasks001
 * @tc.desc: Showing the masks mounts one node per side at the computed slots and is
 *           idempotent on a second call.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, ShowForceSplitMaskAddsBothMasks001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    ASSERT_EQ(stage.stageNode->TotalChildCount(), 0);

    stage.stagePattern->ShowForceSplitMask();

    EXPECT_TRUE(stage.stagePattern->hasLeftMaskNode_);
    EXPECT_TRUE(stage.stagePattern->hasRightMaskNode_);
    ASSERT_EQ(stage.stageNode->TotalChildCount(), 2);
    EXPECT_EQ(stage.stageNode->GetChildAtIndex(0), stage.stagePattern->leftMaskNode_);
    EXPECT_EQ(stage.stageNode->GetChildAtIndex(1), stage.stagePattern->rightMaskNode_);

    stage.stagePattern->ShowForceSplitMask();
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 2);
}

/**
 * @tc.name: RemoveForceSplitMaskRemovesBoth001
 * @tc.desc: Removing the masks detaches both nodes and clears the flags; a second call
 *           without masks changes nothing.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, RemoveForceSplitMaskRemovesBoth001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    stage.stagePattern->ShowForceSplitMask();
    ASSERT_EQ(stage.stageNode->TotalChildCount(), 2);

    stage.stagePattern->RemoveForceSplitMask();

    EXPECT_FALSE(stage.stagePattern->hasLeftMaskNode_);
    EXPECT_FALSE(stage.stagePattern->hasRightMaskNode_);
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 0);

    stage.stagePattern->RemoveForceSplitMask();
    EXPECT_EQ(stage.stageNode->TotalChildCount(), 0);
}

// ===================== HandleTouchDown / HandleTouchUp =====================

/**
 * @tc.name: HandleTouchDownLightSplitColor001
 * @tc.desc: In light mode with a configured split color the divider background uses that
 *           color and no gradient is applied.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleTouchDownLightSplitColor001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    stage.stagePattern->CreateDividerNodeIfNeeded();
    auto dividerNode = stage.stagePattern->GetDividerNode();
    ASSERT_NE(dividerNode, nullptr);
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->splitDividerColorLight_ = Color::RED;
    mgr->splitDividerColorDark_ = Color::BLUE;
    // PipelineContext::GetColorMode() reads the color mode of the current container.
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    auto renderContext = dividerNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    stage.stagePattern->HandleTouchDown();

    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::TRANSPARENT), Color::RED);
    // HandleTouchDown only creates and caches the drag bar node; hasDragBarNode_ is the
    // mounted flag set by InitForceSplitDragIfNeeded, so assert the cached node here.
    EXPECT_NE(stage.stagePattern->GetDragBarNode(), nullptr);
}

/**
 * @tc.name: HandleTouchDownDarkSplitColor001
 * @tc.desc: In dark mode the dark split color wins over the light one.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleTouchDownDarkSplitColor001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    stage.stagePattern->CreateDividerNodeIfNeeded();
    auto dividerNode = stage.stagePattern->GetDividerNode();
    ASSERT_NE(dividerNode, nullptr);
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->splitDividerColorLight_ = Color::RED;
    mgr->splitDividerColorDark_ = Color::BLUE;
    // PipelineContext::GetColorMode() reads the color mode of the current container, so
    // the dark mode has to be installed on the mock container.
    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto renderContext = dividerNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    stage.stagePattern->HandleTouchDown();

    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::TRANSPARENT), Color::BLUE);
}

/**
 * @tc.name: HandleTouchDownGradientFallback001
 * @tc.desc: Without any configured split color the pressed divider falls back to the
 *           transparent background plus a linear gradient.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleTouchDownGradientFallback001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    stage.stagePattern->CreateDividerNodeIfNeeded();
    auto dividerNode = stage.stagePattern->GetDividerNode();
    ASSERT_NE(dividerNode, nullptr);
    auto renderContext = dividerNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    stage.stagePattern->HandleTouchDown();

    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::RED), Color::TRANSPARENT);
    EXPECT_TRUE(renderContext->GetLinearGradient().has_value());
}

/**
 * @tc.name: HandleTouchUpRestoresThemeColor001
 * @tc.desc: On touch up the divider returns to the navigation theme divider color when no
 *           split color is configured.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleTouchUpRestoresThemeColor001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    stage.stagePattern->CreateDividerNodeIfNeeded();
    auto dividerNode = stage.stagePattern->GetDividerNode();
    ASSERT_NE(dividerNode, nullptr);
    stage.stagePattern->HandleTouchDown();
    auto renderContext = dividerNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto expectedColor = AceType::MakeRefPtr<NavigationBarTheme>()->GetNavigationDividerColor();

    stage.stagePattern->HandleTouchUp();

    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::TRANSPARENT), expectedColor);
    EXPECT_TRUE(renderContext->GetLinearGradient().has_value());
}

/**
 * @tc.name: HandleTouchUpUsesSplitColor001
 * @tc.desc: With a configured light split color, touch up restores that color instead of
 *           the theme color.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleTouchUpUsesSplitColor001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    stage.stagePattern->CreateDividerNodeIfNeeded();
    auto dividerNode = stage.stagePattern->GetDividerNode();
    ASSERT_NE(dividerNode, nullptr);
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->splitDividerColorLight_ = Color::GREEN;
    MockPipelineContext::GetCurrent()->colorMode_ = ColorMode::LIGHT;
    auto renderContext = dividerNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    stage.stagePattern->HandleTouchUp();

    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::TRANSPARENT), Color::GREEN);
}

// ===================== HandleForceSplitDragStart =====================

/**
 * @tc.name: HandleForceSplitDragStartSkipsWhenNotDisplaySplit001
 * @tc.desc: Without a display split (no home page, no virtual stack) the drag never
 *           starts and no mask is shown.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragStartSkipsWhenNotDisplaySplit001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;

    stage.stagePattern->HandleForceSplitDragStart();

    EXPECT_FALSE(mgr->IsForceSplitDragging());
    EXPECT_FALSE(stage.stagePattern->hasLeftMaskNode_);
}

/**
 * @tc.name: HandleForceSplitDragStartSkipsWhenNotDraggable001
 * @tc.desc: A non draggable split mode keeps the manager out of the dragging state.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragStartSkipsWhenNotDraggable001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::NOT_SPLIT;
    ASSERT_TRUE(mgr->IsSplitDraggable() == false);

    stage.stagePattern->HandleForceSplitDragStart();

    EXPECT_FALSE(mgr->IsForceSplitDragging());
    EXPECT_FALSE(stage.stagePattern->hasLeftMaskNode_);
}

/**
 * @tc.name: HandleForceSplitDragStartComputesPartitions001
 * @tc.desc: A draggable split starts the drag, shows both masks and derives the primary
 *           and secondary partition widths from the stage frame and split ratio.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragStartComputesPartitions001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    mgr->splitRatio_ = 0.5f;

    stage.stagePattern->HandleForceSplitDragStart();

    EXPECT_TRUE(mgr->IsForceSplitDragging());
    EXPECT_TRUE(stage.stagePattern->hasLeftMaskNode_);
    EXPECT_TRUE(stage.stagePattern->hasRightMaskNode_);
    auto dividerWidth = stage.stagePattern->forceSplitDividerWidth_;
    EXPECT_NEAR(stage.stagePattern->secondaryPartitionWidth_, (STAGE_WIDTH - dividerWidth) * 0.5f, RATIO_EPSILON);
    EXPECT_NEAR(stage.stagePattern->primaryPartitionWidth_,
        STAGE_WIDTH - stage.stagePattern->secondaryPartitionWidth_ - dividerWidth, RATIO_EPSILON);
}

/**
 * @tc.name: HandleForceSplitDragStartSkipsWhenAlreadyDragging001
 * @tc.desc: A second drag start while already dragging does not recompute the partitions.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragStartSkipsWhenAlreadyDragging001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    mgr->SetIsForceSplitDragging(true);
    ASSERT_NEAR(stage.stagePattern->primaryPartitionWidth_, 0.0f, RATIO_EPSILON);

    stage.stagePattern->HandleForceSplitDragStart();

    EXPECT_TRUE(mgr->IsForceSplitDragging());
    EXPECT_NEAR(stage.stagePattern->primaryPartitionWidth_, 0.0f, RATIO_EPSILON);
    EXPECT_FALSE(stage.stagePattern->hasLeftMaskNode_);
}

// ===================== HandleForceSplitDragUpdate =====================

/**
 * @tc.name: HandleForceSplitDragUpdateSkipsWhenNotDragging001
 * @tc.desc: Outside a drag the temporary ratio is never written.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragUpdateSkipsWhenNotDragging001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    ASSERT_FALSE(mgr->IsForceSplitDragging());

    stage.stagePattern->HandleForceSplitDragUpdate(100.0f);

    EXPECT_FALSE(mgr->GetTemporarySplitRatio().has_value());
}

/**
 * @tc.name: HandleForceSplitDragUpdateSkipsZeroWidth001
 * @tc.desc: A zero-width stage cannot produce a ratio delta, so nothing is written.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragUpdateSkipsZeroWidth001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build(PageMode::SPLIT, 0.0f);
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->SetIsForceSplitDragging(true);

    stage.stagePattern->HandleForceSplitDragUpdate(100.0f);

    EXPECT_FALSE(mgr->GetTemporarySplitRatio().has_value());
}

/**
 * @tc.name: HandleForceSplitDragUpdateLtr001
 * @tc.desc: In LTR a positive offset shrinks the secondary ratio by offset / frameWidth.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragUpdateLtr001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->SetIsForceSplitDragging(true);
    mgr->splitRatio_ = 0.5f;

    stage.stagePattern->HandleForceSplitDragUpdate(100.0f);

    ASSERT_TRUE(mgr->GetTemporarySplitRatio().has_value());
    EXPECT_NEAR(mgr->GetTemporarySplitRatio().value(), 0.4f, RATIO_EPSILON);
}

/**
 * @tc.name: HandleForceSplitDragUpdateRtl001
 * @tc.desc: In RTL the same offset grows the secondary ratio instead.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragUpdateRtl001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->SetIsForceSplitDragging(true);
    mgr->splitRatio_ = 0.5f;
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;

    stage.stagePattern->HandleForceSplitDragUpdate(100.0f);

    ASSERT_TRUE(mgr->GetTemporarySplitRatio().has_value());
    EXPECT_NEAR(mgr->GetTemporarySplitRatio().value(), 0.6f, RATIO_EPSILON);
}

/**
 * @tc.name: HandleForceSplitDragUpdateClamps001
 * @tc.desc: The ratio is clamped into the draggable range on both ends.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragUpdateClamps001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->SetIsForceSplitDragging(true);
    mgr->splitRatio_ = 0.5f;

    stage.stagePattern->HandleForceSplitDragUpdate(STAGE_WIDTH);
    ASSERT_TRUE(mgr->GetTemporarySplitRatio().has_value());
    EXPECT_NEAR(mgr->GetTemporarySplitRatio().value(), MIN_SPLIT_DRAG_RATIO, RATIO_EPSILON);

    stage.stagePattern->HandleForceSplitDragUpdate(-STAGE_WIDTH);
    EXPECT_NEAR(mgr->GetTemporarySplitRatio().value(), MAX_SPLIT_DRAG_RATIO, RATIO_EPSILON);
}

// ===================== UpdateForceSplitScaleAndTranslateByRatio =====================

/**
 * @tc.name: UpdateForceSplitScaleAndTranslateByRatioSkipsZeroFrame001
 * @tc.desc: Without a frame width no transform is written to the pages.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, UpdateForceSplitScaleAndTranslateByRatioSkipsZeroFrame001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build(PageMode::SPLIT, 0.0f);
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    stage.stagePattern->primaryPartitionWidth_ = 400.0f;
    stage.stagePattern->secondaryPartitionWidth_ = 400.0f;

    stage.stagePattern->UpdateForceSplitScaleAndTranslateByRatio(0.5f);

    EXPECT_FALSE(homePage->GetRenderContext()->GetTransformScale().has_value());
}

/**
 * @tc.name: UpdateForceSplitScaleAndTranslateByRatioSkipsZeroPartition001
 * @tc.desc: Without cached partition widths the ratio cannot be scaled, so nothing happens.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, UpdateForceSplitScaleAndTranslateByRatioSkipsZeroPartition001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    ASSERT_NEAR(stage.stagePattern->primaryPartitionWidth_, 0.0f, RATIO_EPSILON);

    stage.stagePattern->UpdateForceSplitScaleAndTranslateByRatio(0.5f);

    EXPECT_FALSE(homePage->GetRenderContext()->GetTransformScale().has_value());
}

/**
 * @tc.name: UpdateForceSplitScaleAndTranslateByRatioIdentity001
 * @tc.desc: Feeding back the ratio the partitions were computed from yields scale 1 and
 *           zero translation on both pages.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, UpdateForceSplitScaleAndTranslateByRatioIdentity001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    mgr->splitRatio_ = 0.5f;
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto detailPage = stage.AddPage("detail");
    stage.stagePattern->SetHomePage(homePage);
    stage.stagePattern->HandleForceSplitDragStart();
    ASSERT_GT(stage.stagePattern->primaryPartitionWidth_, 0.0f);

    stage.stagePattern->UpdateForceSplitScaleAndTranslateByRatio(0.5f);

    EXPECT_NEAR(ReadScaleX(homePage), 1.0f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(homePage), 0.0f, RATIO_EPSILON);
    EXPECT_NEAR(ReadScaleX(detailPage), 1.0f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(detailPage), 0.0f, RATIO_EPSILON);
}

/**
 * @tc.name: UpdateForceSplitScaleAndTranslateByRatioComputes001
 * @tc.desc: A different ratio scales both pages by the new/old width ratio and shifts them
 *           by half of the width delta in LTR.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, UpdateForceSplitScaleAndTranslateByRatioComputes001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto detailPage = stage.AddPage("detail");
    stage.stagePattern->SetHomePage(homePage);
    stage.stagePattern->forceSplitDividerWidth_ = 1.0f;
    stage.stagePattern->primaryPartitionWidth_ = 400.0f;
    stage.stagePattern->secondaryPartitionWidth_ = 400.0f;
    constexpr float ratio = 0.6f;
    float newSecondary = (STAGE_WIDTH - 1.0f) * ratio;
    float newPrimary = STAGE_WIDTH - 1.0f - newSecondary;
    float expectedScale = newPrimary / 400.0f;
    float expectedPrimaryX = (newPrimary - 400.0f) / 2.0f;
    float expectedSecondaryX = (newPrimary + newSecondary / 2.0f) - (400.0f + 200.0f);

    stage.stagePattern->UpdateForceSplitScaleAndTranslateByRatio(ratio);

    EXPECT_NEAR(ReadScaleX(homePage), expectedScale, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(homePage), expectedPrimaryX, RATIO_EPSILON);
    EXPECT_NEAR(ReadScaleX(detailPage), newSecondary / 400.0f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(detailPage), expectedSecondaryX, RATIO_EPSILON);
}

/**
 * @tc.name: UpdateForceSplitScaleAndTranslateByRatioRtl001
 * @tc.desc: RTL mirrors the translation formulas of the two columns.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, UpdateForceSplitScaleAndTranslateByRatioRtl001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto detailPage = stage.AddPage("detail");
    stage.stagePattern->SetHomePage(homePage);
    stage.stagePattern->forceSplitDividerWidth_ = 1.0f;
    stage.stagePattern->primaryPartitionWidth_ = 400.0f;
    stage.stagePattern->secondaryPartitionWidth_ = 400.0f;
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    constexpr float ratio = 0.6f;
    float newSecondary = (STAGE_WIDTH - 1.0f) * ratio;
    float newPrimary = STAGE_WIDTH - 1.0f - newSecondary;

    stage.stagePattern->UpdateForceSplitScaleAndTranslateByRatio(ratio);

    EXPECT_NEAR(ReadTranslateX(detailPage), (newSecondary - 400.0f) / 2.0f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(homePage),
        (newSecondary + newPrimary / 2.0f) - (400.0f + 200.0f), RATIO_EPSILON);
}

// ===================== UpdateForceSplitScaleAndTranslate =====================

/**
 * @tc.name: UpdateForceSplitScaleAndTranslateSkipsSamePage001
 * @tc.desc: When the last page is the home page there is no secondary node, so only the
 *           primary page receives a transform.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, UpdateForceSplitScaleAndTranslateSkipsSamePage001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    ASSERT_EQ(stage.stageManager->GetLastPage(), homePage);

    stage.stagePattern->UpdateForceSplitScaleAndTranslate(0.8f, 12.0f, 0.9f, 34.0f);

    EXPECT_NEAR(ReadScaleX(homePage), 0.8f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(homePage), 12.0f, RATIO_EPSILON);
}

/**
 * @tc.name: UpdateForceSplitScaleAndTranslateBothPages001
 * @tc.desc: With a distinct last page both columns are scaled and translated independently.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, UpdateForceSplitScaleAndTranslateBothPages001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto detailPage = stage.AddPage("detail");
    stage.stagePattern->SetHomePage(homePage);

    stage.stagePattern->UpdateForceSplitScaleAndTranslate(0.8f, 12.0f, 0.9f, 34.0f);

    EXPECT_NEAR(ReadScaleX(homePage), 0.8f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(homePage), 12.0f, RATIO_EPSILON);
    EXPECT_NEAR(ReadScaleX(detailPage), 0.9f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(detailPage), 34.0f, RATIO_EPSILON);
}

/**
 * @tc.name: UpdateForceSplitScaleAndTranslateVirtualStack001
 * @tc.desc: In the virtual stack flow the transformed pages come from the current split
 *           tree columns instead of home/last page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, UpdateForceSplitScaleAndTranslateVirtualStack001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
    ASSERT_TRUE(mgr->CanPushPageToPrimary());
    // Without a home page every stack page is temporarily assigned to the primary column,
    // so a home page must exist before the PRIMARY/SECONDARY column types take effect.
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto primaryPage = stage.AddPage("primary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto secondaryPage = stage.AddPage("secondary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.stageManager->InvalidateRouterColumnNodes();

    stage.stagePattern->UpdateForceSplitScaleAndTranslate(0.7f, 11.0f, 0.6f, 22.0f);

    EXPECT_NEAR(ReadScaleX(primaryPage), 0.7f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(primaryPage), 11.0f, RATIO_EPSILON);
    EXPECT_NEAR(ReadScaleX(secondaryPage), 0.6f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(secondaryPage), 22.0f, RATIO_EPSILON);
    // The transforms come from the split tree columns, not from the home page.
    EXPECT_FALSE(homePage->GetRenderContext()->GetTransformScale().has_value());
}

// ===================== HandleForceSplitDragEnd =====================

/**
 * @tc.name: HandleForceSplitDragEndNotDragging001
 * @tc.desc: Outside a drag the call is a no-op and keeps the temporary ratio.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragEndNotDragging001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->SetTemporarySplitRatio(0.6f);
    ASSERT_FALSE(mgr->IsForceSplitDragging());

    stage.stagePattern->HandleForceSplitDragEnd(false);

    ASSERT_TRUE(mgr->GetTemporarySplitRatio().has_value());
    EXPECT_NEAR(mgr->GetTemporarySplitRatio().value(), 0.6f, RATIO_EPSILON);
}

/**
 * @tc.name: HandleForceSplitDragEndCanceled001
 * @tc.desc: A canceled drag snaps back to the committed ratio, clears the temporary value,
 *           removes the masks and leaves the dragging state.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragEndCanceled001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    mgr->splitRatio_ = 0.4f;
    mgr->wideSplitRatio_ = 0.7f;
    mgr->SetIsForceSplitDragging(true);
    mgr->SetTemporarySplitRatio(0.6f);
    stage.stagePattern->ShowForceSplitMask();
    ASSERT_TRUE(stage.stagePattern->hasLeftMaskNode_);

    stage.stagePattern->HandleForceSplitDragEnd(true);

    EXPECT_FALSE(mgr->IsForceSplitDragging());
    EXPECT_FALSE(mgr->GetTemporarySplitRatio().has_value());
    EXPECT_NEAR(mgr->wideSplitRatio_.value_or(0.0f), 0.4f, RATIO_EPSILON);
    EXPECT_FALSE(stage.stagePattern->hasLeftMaskNode_);
    EXPECT_FALSE(stage.stagePattern->hasRightMaskNode_);
}

/**
 * @tc.name: HandleForceSplitDragEndAtSnapPoint001
 * @tc.desc: A temporary ratio that already sits on a snap point finishes immediately
 *           without playing the snap animation.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragEndAtSnapPoint001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    mgr->wideSplitRatio_ = 0.7f;
    mgr->SetIsForceSplitDragging(true);
    mgr->SetTemporarySplitRatio(0.5f);
    stage.stagePattern->forceSplitSnapAnimationAborted_ = true;
    ASSERT_NEAR(mgr->FindNearestSnapRatio(0.5f), 0.5f, RATIO_EPSILON);

    stage.stagePattern->HandleForceSplitDragEnd(false);

    EXPECT_FALSE(mgr->IsForceSplitDragging());
    EXPECT_FALSE(mgr->GetTemporarySplitRatio().has_value());
    EXPECT_NEAR(mgr->wideSplitRatio_.value_or(0.0f), 0.5f, RATIO_EPSILON);
    // The direct path never touches the abort flag, the snap animation path resets it.
    EXPECT_TRUE(stage.stagePattern->forceSplitSnapAnimationAborted_);
}

/**
 * @tc.name: HandleForceSplitDragEndPlaysSnapAnimation001
 * @tc.desc: A temporary ratio between snap points starts the snap animation, which resets
 *           the abort flag and leaves the drag state to the animation finish callback.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, HandleForceSplitDragEndPlaysSnapAnimation001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->SetIsForceSplitDragging(true);
    mgr->SetTemporarySplitRatio(0.2f);
    stage.stagePattern->forceSplitSnapAnimationAborted_ = true;
    ASSERT_NEAR(mgr->FindNearestSnapRatio(0.2f), MIN_SPLIT_RATIO, RATIO_EPSILON);

    stage.stagePattern->HandleForceSplitDragEnd(false);

    EXPECT_FALSE(stage.stagePattern->forceSplitSnapAnimationAborted_);
}

// ===================== OnForceSplitSnapAnimationFinish =====================

/**
 * @tc.name: OnForceSplitSnapAnimationFinishAborted001
 * @tc.desc: An aborted animation discards the requested ratio, commits the current split
 *           ratio and leaves the dragging state.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, OnForceSplitSnapAnimationFinishAborted001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    mgr->splitRatio_ = 0.4f;
    mgr->wideSplitRatio_ = 0.7f;
    mgr->SetIsForceSplitDragging(true);
    mgr->SetTemporarySplitRatio(0.55f);
    stage.stagePattern->forceSplitSnapAnimationAborted_ = true;
    stage.stagePattern->ShowForceSplitMask();

    stage.stagePattern->OnForceSplitSnapAnimationFinish(ForceSplitMode::WIDE_SPLIT, 0.55f);

    EXPECT_FALSE(mgr->IsForceSplitDragging());
    EXPECT_FALSE(mgr->GetTemporarySplitRatio().has_value());
    EXPECT_NEAR(mgr->wideSplitRatio_.value_or(0.0f), 0.4f, RATIO_EPSILON);
    EXPECT_FALSE(stage.stagePattern->forceSplitSnapAnimationAborted_);
    EXPECT_FALSE(stage.stagePattern->hasLeftMaskNode_);
}

/**
 * @tc.name: OnForceSplitSnapAnimationFinishModeChanged001
 * @tc.desc: When the split mode changed during the animation the requested ratio is
 *           discarded exactly like in the aborted case.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, OnForceSplitSnapAnimationFinishModeChanged001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    mgr->splitRatio_ = 0.4f;
    mgr->wideSplitRatio_ = 0.7f;
    mgr->SetIsForceSplitDragging(true);

    stage.stagePattern->OnForceSplitSnapAnimationFinish(ForceSplitMode::SQUARE_SPLIT, 0.55f);

    EXPECT_FALSE(mgr->IsForceSplitDragging());
    EXPECT_NEAR(mgr->wideSplitRatio_.value_or(0.0f), 0.4f, RATIO_EPSILON);
    EXPECT_FALSE(stage.stagePattern->forceSplitSnapAnimationAborted_);
}

/**
 * @tc.name: OnForceSplitSnapAnimationFinishNormal001
 * @tc.desc: A regular finish commits the ratio the animation targeted and resets the drag
 *           transforms and masks.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, OnForceSplitSnapAnimationFinishNormal001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    mgr->splitRatio_ = 0.4f;
    mgr->wideSplitRatio_ = 0.7f;
    mgr->SetIsForceSplitDragging(true);
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    stage.stagePattern->ShowForceSplitMask();

    stage.stagePattern->OnForceSplitSnapAnimationFinish(ForceSplitMode::WIDE_SPLIT, 0.4f);

    EXPECT_FALSE(mgr->IsForceSplitDragging());
    EXPECT_NEAR(mgr->wideSplitRatio_.value_or(0.0f), 0.4f, RATIO_EPSILON);
    EXPECT_FALSE(stage.stagePattern->hasLeftMaskNode_);
    // OnForceSplitDragEnd resets the page transforms to identity.
    EXPECT_NEAR(ReadScaleX(homePage), 1.0f, RATIO_EPSILON);
    EXPECT_NEAR(ReadTranslateX(homePage), 0.0f, RATIO_EPSILON);
}

// ===================== AbortForceSplitDragging =====================

/**
 * @tc.name: AbortForceSplitDraggingNotRouter001
 * @tc.desc: For navigation force split the abort is ignored, so no drag bar is created and
 *           the drag state is untouched.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, AbortForceSplitDraggingNotRouter001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->isRouter_ = false;
    mgr->SetIsForceSplitDragging(true);

    stage.stagePattern->AbortForceSplitDragging();

    EXPECT_TRUE(mgr->IsForceSplitDragging());
    EXPECT_FALSE(stage.stagePattern->hasDragBarNode_);
}

/**
 * @tc.name: AbortForceSplitDraggingEndsDrag001
 * @tc.desc: For router force split without a running snap animation the abort ends the drag
 *           and restores the committed ratio.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, AbortForceSplitDraggingEndsDrag001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->isRouter_ = true;
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    mgr->splitRatio_ = 0.4f;
    mgr->wideSplitRatio_ = 0.7f;
    mgr->SetIsForceSplitDragging(true);
    mgr->SetTemporarySplitRatio(0.6f);
    stage.stagePattern->ShowForceSplitMask();

    stage.stagePattern->AbortForceSplitDragging();

    EXPECT_FALSE(mgr->IsForceSplitDragging());
    EXPECT_FALSE(mgr->GetTemporarySplitRatio().has_value());
    EXPECT_NEAR(mgr->wideSplitRatio_.value_or(0.0f), 0.4f, RATIO_EPSILON);
    EXPECT_FALSE(stage.stagePattern->hasLeftMaskNode_);
}

// ===================== OnDetachFromMainTree =====================

/**
 * @tc.name: OnDetachFromMainTreeRelatedPageDetached001
 * @tc.desc: A related page that already left the tree is notified about to disappear and
 *           the reference is dropped.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, OnDetachFromMainTreeRelatedPageDetached001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto relatedPage = CreateSplitPage("related", RouterPageType::RELATED_PAGE);
    auto relatedPattern = relatedPage->GetPattern<ParallelPagePattern>();
    ASSERT_NE(relatedPattern, nullptr);
    stage.stagePattern->SetRelatedPage(relatedPage);
    ASSERT_LT(stage.stageNode->GetChildIndex(relatedPage), 0);

    stage.stagePattern->OnDetachFromMainTree();

    EXPECT_EQ(stage.stagePattern->relatedPage_, nullptr);
    EXPECT_TRUE(relatedPattern->needNotifyRelatedPageAboutToAppear_);
    EXPECT_EQ(relatedPattern->state_, RouterPageState::ABOUT_TO_DISAPPEAR);
}

/**
 * @tc.name: OnDetachFromMainTreeRelatedPageStillMounted001
 * @tc.desc: A related page still mounted defers the notification to its own detach.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, OnDetachFromMainTreeRelatedPageStillMounted001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto relatedPage = stage.AddPage("related", RouterPageType::RELATED_PAGE);
    auto relatedPattern = relatedPage->GetPattern<ParallelPagePattern>();
    ASSERT_NE(relatedPattern, nullptr);
    // A page mounted in a live main tree has already fired its about-to-appear
    // notification on attach, which clears the pending appear flag.
    relatedPattern->OnAttachToMainTree();
    ASSERT_FALSE(relatedPattern->needNotifyRelatedPageAboutToAppear_);
    stage.stagePattern->SetRelatedPage(relatedPage);
    ASSERT_GE(stage.stageNode->GetChildIndex(relatedPage), 0);

    stage.stagePattern->OnDetachFromMainTree();

    EXPECT_EQ(stage.stagePattern->relatedPage_, relatedPage);
    EXPECT_TRUE(relatedPattern->needNotifyRelatedPageAboutToDisappear_);
    EXPECT_FALSE(relatedPattern->needNotifyRelatedPageAboutToAppear_);
}

// ===================== OnColorConfigurationUpdate =====================

/**
 * @tc.name: OnColorConfigurationUpdateRefreshesDivider001
 * @tc.desc: A color configuration change repaints the divider with the configured split
 *           color of the new color mode.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, OnColorConfigurationUpdateRefreshesDivider001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    stage.stagePattern->CreateDividerNodeIfNeeded();
    auto dividerNode = stage.stagePattern->GetDividerNode();
    ASSERT_NE(dividerNode, nullptr);
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->isRouter_ = true;
    mgr->isForceSplitEnable_ = true;
    mgr->splitDividerColorLight_ = Color::RED;
    MockPipelineContext::GetCurrent()->colorMode_ = ColorMode::LIGHT;
    auto renderContext = dividerNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    stage.stagePattern->OnColorConfigurationUpdate();

    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::TRANSPARENT), Color::RED);
}

/**
 * @tc.name: OnColorConfigurationUpdateWithoutDivider001
 * @tc.desc: Without a divider node the color update is a no-op.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, OnColorConfigurationUpdateWithoutDivider001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    ASSERT_EQ(stage.stagePattern->dividerNode_, nullptr);

    stage.stagePattern->OnColorConfigurationUpdate();

    EXPECT_EQ(stage.stagePattern->dividerNode_, nullptr);
    EXPECT_FALSE(stage.stagePattern->HasDividerNode());
}

// ===================== ParallelPagePattern::BeforeCreateLayoutWrapper =====================

/**
 * @tc.name: BeforeCreateLayoutWrapperNotSplit001
 * @tc.desc: In stack mode the page safe area is left untouched.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, BeforeCreateLayoutWrapperNotSplit001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build(PageMode::STACK);
    auto page = stage.AddPage("detail");
    auto props = page->GetLayoutProperty();
    ASSERT_NE(props, nullptr);
    InstallSystemSafeAreaInsets(MakeSafeAreaInsets());

    page->GetPattern<ParallelPagePattern>()->BeforeCreateLayoutWrapper();

    const auto& safeArea = props->GetSafeAreaInsets();
    ASSERT_NE(safeArea, nullptr);
    EXPECT_EQ(safeArea->right_.end, 40u);
    EXPECT_EQ(safeArea->left_.start, 10u);
}

/**
 * @tc.name: BeforeCreateLayoutWrapperNoHomePage001
 * @tc.desc: In split mode without a home page there is nothing to align to, so the safe
 *           area stays as it was.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, BeforeCreateLayoutWrapperNoHomePage001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto page = stage.AddPage("detail");
    auto props = page->GetLayoutProperty();
    ASSERT_NE(props, nullptr);
    InstallSystemSafeAreaInsets(MakeSafeAreaInsets());
    ASSERT_EQ(stage.stagePattern->GetHomePage(), nullptr);

    page->GetPattern<ParallelPagePattern>()->BeforeCreateLayoutWrapper();

    const auto& safeArea = props->GetSafeAreaInsets();
    ASSERT_NE(safeArea, nullptr);
    EXPECT_EQ(safeArea->right_.end, 40u);
    EXPECT_EQ(safeArea->left_.start, 10u);
}

/**
 * @tc.name: BeforeCreateLayoutWrapperHomePageKeepsLeftInset001
 * @tc.desc: The home page keeps the outer left inset and collapses the right inset to the
 *           divider edge.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, BeforeCreateLayoutWrapperHomePageKeepsLeftInset001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    auto props = homePage->GetLayoutProperty();
    ASSERT_NE(props, nullptr);
    InstallSystemSafeAreaInsets(MakeSafeAreaInsets());

    homePage->GetPattern<ParallelPagePattern>()->BeforeCreateLayoutWrapper();

    const auto& safeArea = props->GetSafeAreaInsets();
    ASSERT_NE(safeArea, nullptr);
    EXPECT_EQ(safeArea->right_.end, safeArea->right_.start);
    EXPECT_EQ(safeArea->left_.start, 10u);
}

/**
 * @tc.name: BeforeCreateLayoutWrapperDetailPageKeepsRightInset001
 * @tc.desc: A non home page keeps the outer right inset and collapses the left inset to the
 *           divider edge.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, BeforeCreateLayoutWrapperDetailPageKeepsRightInset001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    auto detailPage = stage.AddPage("detail", RouterPageType::DETAIL_PAGE);
    auto props = detailPage->GetLayoutProperty();
    ASSERT_NE(props, nullptr);
    InstallSystemSafeAreaInsets(MakeSafeAreaInsets());

    detailPage->GetPattern<ParallelPagePattern>()->BeforeCreateLayoutWrapper();

    const auto& safeArea = props->GetSafeAreaInsets();
    ASSERT_NE(safeArea, nullptr);
    EXPECT_EQ(safeArea->left_.start, safeArea->left_.end);
    EXPECT_EQ(safeArea->right_.end, 40u);
}

/**
 * @tc.name: BeforeCreateLayoutWrapperVirtualStackNoPrimary001
 * @tc.desc: In the virtual stack flow without a primary column page the safe area is not
 *           adjusted.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, BeforeCreateLayoutWrapperVirtualStackNoPrimary001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
    ASSERT_TRUE(mgr->CanPushPageToPrimary());
    // Only stack pages participate in the router columns: a related page is excluded from
    // them, so a stage holding just a related page has an empty primary column.
    auto page = stage.AddPage("related", RouterPageType::RELATED_PAGE);
    auto props = page->GetLayoutProperty();
    ASSERT_NE(props, nullptr);
    InstallSystemSafeAreaInsets(MakeSafeAreaInsets());
    stage.stageManager->InvalidateRouterColumnNodes();
    ASSERT_EQ(stage.stageManager->GetTopPrimaryColumnPage(), nullptr);

    page->GetPattern<ParallelPagePattern>()->BeforeCreateLayoutWrapper();

    const auto& safeArea = props->GetSafeAreaInsets();
    ASSERT_NE(safeArea, nullptr);
    EXPECT_EQ(safeArea->right_.end, 40u);
    EXPECT_EQ(safeArea->left_.start, 10u);
}

/**
 * @tc.name: BeforeCreateLayoutWrapperVirtualStackPrimaryPage001
 * @tc.desc: In the virtual stack flow the primary column page collapses its right inset,
 *           while a non primary page collapses its left inset.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageTestFiveNg, BeforeCreateLayoutWrapperVirtualStackPrimaryPage001, TestSize.Level1)
{
    SplitStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
    // Without a home page every stack page is temporarily assigned to the primary column,
    // so a home page must exist before the PRIMARY/SECONDARY column types take effect.
    stage.AddPage("home", RouterPageType::HOME_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto primaryPage = stage.AddPage("primary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto secondaryPage = stage.AddPage("secondary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.stageManager->InvalidateRouterColumnNodes();
    ASSERT_EQ(stage.stageManager->GetTopPrimaryColumnPage(), primaryPage);
    auto primaryProps = primaryPage->GetLayoutProperty();
    auto secondaryProps = secondaryPage->GetLayoutProperty();
    ASSERT_NE(primaryProps, nullptr);
    ASSERT_NE(secondaryProps, nullptr);
    InstallSystemSafeAreaInsets(MakeSafeAreaInsets());

    primaryPage->GetPattern<ParallelPagePattern>()->BeforeCreateLayoutWrapper();
    secondaryPage->GetPattern<ParallelPagePattern>()->BeforeCreateLayoutWrapper();

    const auto& primarySafeArea = primaryProps->GetSafeAreaInsets();
    const auto& secondarySafeArea = secondaryProps->GetSafeAreaInsets();
    ASSERT_NE(primarySafeArea, nullptr);
    ASSERT_NE(secondarySafeArea, nullptr);
    EXPECT_EQ(primarySafeArea->right_.end, primarySafeArea->right_.start);
    EXPECT_EQ(secondarySafeArea->left_.start, secondarySafeArea->left_.end);
}
} // namespace OHOS::Ace::NG
