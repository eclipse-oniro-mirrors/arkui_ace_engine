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

#include <vector>

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/common/ace_application_info.h"
#include "core/common/force_split/force_split_constants.h"
#include "core/components/navigation_bar/navigation_bar_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/stage/page_info.h"
#include "core/components_ng/pattern/stage/force_split/parallel_page_pattern.h"
#include "core/components_ng/pattern/stage/force_split/parallel_stage_layout_algorithm.h"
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
constexpr float PRIMARY_WIDTH = 300.0f;
constexpr float SECONDARY_WIDTH = 699.0f;
constexpr float DIVIDER_WIDTH_PX = 1.0f;
constexpr float SIZE_EPSILON = 0.01f;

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
    mgr->isRouter_ = false;
    mgr->mode_ = ForceSplitMode::NOT_SPLIT;
    mgr->wideSplitIsDraggable_ = false;
    mgr->squareSplitIsDraggable_ = false;
    mgr->splitRatio_ = 0.5f;
    mgr->ClearTemporarySplitRatio();
    mgr->SetIsForceSplitDragging(false);
}

RefPtr<FrameNode> CreateLayoutPage(const std::string& url,
    RouterPageType pageType = RouterPageType::DETAIL_PAGE,
    ForceSplitPageColumnType columnType = ForceSplitPageColumnType::NONE)
{
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(ElementRegister::GetInstance()->MakeUniqueId(), url, url);
    auto pagePattern = AceType::MakeRefPtr<ParallelPagePattern>(pageInfo);
    pagePattern->SetPageType(pageType);
    pagePattern->SetColumnType(columnType);
    return FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pagePattern);
}

RefPtr<LayoutWrapperNode> MakeWrapper(const RefPtr<FrameNode>& node)
{
    auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(node, node->GetGeometryNode(), node->GetLayoutProperty());
    wrapper->SetLayoutAlgorithm(
        AceType::MakeRefPtr<LayoutAlgorithmWrapper>(AceType::MakeRefPtr<BoxLayoutAlgorithm>()));
    return wrapper;
}

// Stage node with a fixed frame/constraint plus the child wrappers the algorithm walks.
struct LayoutStage {
    RefPtr<FrameNode> stageNode;
    RefPtr<ParallelStagePattern> stagePattern;
    RefPtr<ParallelStageManager> stageManager;
    RefPtr<LayoutWrapperNode> wrapper;
    std::vector<RefPtr<FrameNode>> children;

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
        stageNode->GetGeometryNode()->SetFrameSize(SizeF(STAGE_WIDTH, STAGE_HEIGHT));
        LayoutConstraintF constraint;
        constraint.maxSize = SizeF(STAGE_WIDTH, STAGE_HEIGHT);
        constraint.percentReference = SizeF(STAGE_WIDTH, STAGE_HEIGHT);
        stageNode->GetLayoutProperty()->UpdateLayoutConstraint(constraint);
        stageNode->GetLayoutProperty()->UpdateContentConstraint();
    }

    RefPtr<FrameNode> AddChild(const RefPtr<FrameNode>& child)
    {
        child->MountToParent(stageNode);
        children.push_back(child);
        return child;
    }

    RefPtr<FrameNode> AddPage(const std::string& url, RouterPageType pageType = RouterPageType::DETAIL_PAGE,
        ForceSplitPageColumnType columnType = ForceSplitPageColumnType::NONE)
    {
        return AddChild(CreateLayoutPage(url, pageType, columnType));
    }

    RefPtr<FrameNode> AddDivider()
    {
        auto dividerNode = FrameNode::CreateFrameNode("divider",
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
        return AddChild(dividerNode);
    }

    RefPtr<FrameNode> AddPlain(const std::string& tag)
    {
        auto node = FrameNode::CreateFrameNode(
            tag, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
        return AddChild(node);
    }

    // Build the wrapper tree after all children are mounted.
    void MakeWrapperTree()
    {
        wrapper = MakeWrapper(stageNode);
        for (const auto& child : children) {
            wrapper->AppendChild(MakeWrapper(child));
        }
    }
};

void SetAlgorithmSizes(ParallelStageLayoutAlgorithm& algorithm)
{
    algorithm.primarySize_ = SizeF(PRIMARY_WIDTH, STAGE_HEIGHT);
    algorithm.secondarySize_ = SizeF(SECONDARY_WIDTH, STAGE_HEIGHT);
    algorithm.dividerSize_ = SizeF(DIVIDER_WIDTH_PX, STAGE_HEIGHT);
}
} // namespace

class ParallelStageLayoutTestSixNg : public testing::Test {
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
        backupRtl_ = AceApplicationInfo::GetInstance().isRightToLeft_;
        AceApplicationInfo::GetInstance().isRightToLeft_ = false;
    }
    void TearDown() override
    {
        AceApplicationInfo::GetInstance().isRightToLeft_ = backupRtl_;
        ResetForceSplitMgr(GetForceSplitMgr());
        MockPipelineContext::GetCurrent()->stageManager_ = backupStageManager_;
    }

    RefPtr<StageManager> backupStageManager_ = nullptr;
    bool backupRtl_ = false;
};

// ===================== MeasurePageInColumn =====================

/**
 * @tc.name: MeasurePageInColumnPrimary001
 * @tc.desc: A PRIMARY column page is measured with the primary size.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasurePageInColumnPrimary001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
    ASSERT_NE(node, nullptr);
    auto wrapper = MakeWrapper(node);
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);

    algorithm.MeasurePageInColumn(wrapper, ForceSplitPageColumnType::PRIMARY);

    EXPECT_EQ(node->GetGeometryNode()->GetFrameSize(), SizeF(PRIMARY_WIDTH, STAGE_HEIGHT));
}

/**
 * @tc.name: MeasurePageInColumnSecondary001
 * @tc.desc: A SECONDARY column page is measured with the secondary size.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasurePageInColumnSecondary001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
    ASSERT_NE(node, nullptr);
    auto wrapper = MakeWrapper(node);
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);

    algorithm.MeasurePageInColumn(wrapper, ForceSplitPageColumnType::SECONDARY);

    EXPECT_EQ(node->GetGeometryNode()->GetFrameSize(), SizeF(SECONDARY_WIDTH, STAGE_HEIGHT));
}

/**
 * @tc.name: MeasurePageInColumnNone001
 * @tc.desc: A NONE column type is ignored, so the node keeps its untouched geometry.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasurePageInColumnNone001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
    ASSERT_NE(node, nullptr);
    auto wrapper = MakeWrapper(node);
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);

    algorithm.MeasurePageInColumn(wrapper, ForceSplitPageColumnType::NONE);

    EXPECT_EQ(node->GetGeometryNode()->GetFrameSize(), SizeF(0.0f, 0.0f));
}

// ===================== LayoutPageInColumn =====================

/**
 * @tc.name: LayoutPageInColumnPrimaryLtr001
 * @tc.desc: In LTR a narrower primary page is right-aligned inside the primary slot.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutPageInColumnPrimaryLtr001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
    ASSERT_NE(node, nullptr);
    node->GetGeometryNode()->SetFrameSize(SizeF(200.0f, STAGE_HEIGHT));
    auto wrapper = MakeWrapper(node);
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);

    algorithm.LayoutPageInColumn(wrapper, ForceSplitPageColumnType::PRIMARY);

    EXPECT_EQ(node->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(PRIMARY_WIDTH - 200.0f, 0.0f));
}

/**
 * @tc.name: LayoutPageInColumnSecondaryLtr001
 * @tc.desc: In LTR the secondary slot starts after the primary slot and the divider.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutPageInColumnSecondaryLtr001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
    ASSERT_NE(node, nullptr);
    auto wrapper = MakeWrapper(node);
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);

    algorithm.LayoutPageInColumn(wrapper, ForceSplitPageColumnType::SECONDARY);

    EXPECT_EQ(node->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(PRIMARY_WIDTH + DIVIDER_WIDTH_PX, 0.0f));
}

/**
 * @tc.name: LayoutPageInColumnRtl001
 * @tc.desc: In RTL the secondary slot is at the origin and the primary slot follows it.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutPageInColumnRtl001, TestSize.Level1)
{
    auto primaryNode = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
    auto secondaryNode = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
    ASSERT_NE(primaryNode, nullptr);
    ASSERT_NE(secondaryNode, nullptr);
    primaryNode->GetGeometryNode()->SetFrameSize(SizeF(200.0f, STAGE_HEIGHT));
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;

    algorithm.LayoutPageInColumn(MakeWrapper(secondaryNode), ForceSplitPageColumnType::SECONDARY);
    algorithm.LayoutPageInColumn(MakeWrapper(primaryNode), ForceSplitPageColumnType::PRIMARY);

    EXPECT_EQ(secondaryNode->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(primaryNode->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(SECONDARY_WIDTH + DIVIDER_WIDTH_PX + (PRIMARY_WIDTH - 200.0f), 0.0f));
}

/**
 * @tc.name: LayoutPageInColumnNone001
 * @tc.desc: A NONE column type leaves the node offset untouched.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutPageInColumnNone001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StackPattern>());
    ASSERT_NE(node, nullptr);
    auto wrapper = MakeWrapper(node);
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);

    algorithm.LayoutPageInColumn(wrapper, ForceSplitPageColumnType::NONE);

    EXPECT_EQ(node->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
}

// ===================== MeasureDragBar / LayoutDragBar =====================

/**
 * @tc.name: MeasureDragBarNotDraggable001
 * @tc.desc: When the split is not draggable the drag bar and its item collapse to zero size.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureDragBarNotDraggable001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto dragBarNode = stage.stagePattern->GetOrCreateDragBarNode();
    ASSERT_NE(dragBarNode, nullptr);
    stage.AddChild(dragBarNode);
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    auto dragBarItem = AceType::DynamicCast<FrameNode>(dragBarNode->GetChildAtIndex(0));
    ASSERT_NE(dragBarItem, nullptr);

    algorithm.MeasureDragBar(AceType::RawPtr(stage.wrapper), stage.stageNode);

    const auto& constraint = dragBarItem->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(constraint, nullptr);
    ASSERT_TRUE(constraint->selfIdealSize.has_value());
    auto idealWidth = constraint->selfIdealSize->Width().value_or(CalcLength(1.0f)).GetDimension().Value();
    EXPECT_NEAR(idealWidth, 0.0f, SIZE_EPSILON);
}

/**
 * @tc.name: MeasureDragBarDraggable001
 * @tc.desc: A draggable split measures the drag bar item at 2vp x 24vp.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureDragBarDraggable001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto dragBarNode = stage.stagePattern->GetOrCreateDragBarNode();
    ASSERT_NE(dragBarNode, nullptr);
    stage.AddChild(dragBarNode);
    stage.MakeWrapperTree();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->mode_ = ForceSplitMode::WIDE_SPLIT;
    mgr->wideSplitIsDraggable_ = true;
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    auto dragBarItem = AceType::DynamicCast<FrameNode>(dragBarNode->GetChildAtIndex(0));
    ASSERT_NE(dragBarItem, nullptr);

    algorithm.MeasureDragBar(AceType::RawPtr(stage.wrapper), stage.stageNode);

    const auto& constraint = dragBarItem->GetLayoutProperty()->GetCalcLayoutConstraint();
    ASSERT_NE(constraint, nullptr);
    ASSERT_TRUE(constraint->selfIdealSize.has_value());
    auto idealWidth = constraint->selfIdealSize->Width().value_or(CalcLength(0.0f)).GetDimension().Value();
    auto idealHeight = constraint->selfIdealSize->Height().value_or(CalcLength(0.0f)).GetDimension().Value();
    EXPECT_NEAR(idealWidth, 2.0, SIZE_EPSILON);
    EXPECT_NEAR(idealHeight, 24.0, SIZE_EPSILON);
}

/**
 * @tc.name: LayoutDragBarLtr001
 * @tc.desc: In LTR the drag bar is centered on the divider and vertically on the stage.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutDragBarLtr001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto dragBarNode = stage.stagePattern->GetOrCreateDragBarNode();
    ASSERT_NE(dragBarNode, nullptr);
    stage.AddChild(dragBarNode);
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    dragBarNode->GetGeometryNode()->SetFrameSize(SizeF(12.0f, 48.0f));

    algorithm.LayoutDragBar(AceType::RawPtr(stage.wrapper), stage.stageNode, PRIMARY_WIDTH);

    EXPECT_EQ(dragBarNode->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(PRIMARY_WIDTH - 6.0f, STAGE_HEIGHT / 2.0f - 24.0f));
}

/**
 * @tc.name: LayoutDragBarRtl001
 * @tc.desc: In RTL the drag bar mirrors to the secondary side of the stage.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutDragBarRtl001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto dragBarNode = stage.stagePattern->GetOrCreateDragBarNode();
    ASSERT_NE(dragBarNode, nullptr);
    stage.AddChild(dragBarNode);
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    dragBarNode->GetGeometryNode()->SetFrameSize(SizeF(12.0f, 48.0f));
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;

    algorithm.LayoutDragBar(AceType::RawPtr(stage.wrapper), stage.stageNode, PRIMARY_WIDTH);

    EXPECT_EQ(dragBarNode->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(STAGE_WIDTH - PRIMARY_WIDTH - 6.0f, STAGE_HEIGHT / 2.0f - 24.0f));
}

// ===================== MeasureRouterSplitPages / LayoutRouterSplitPages =====================

/**
 * @tc.name: MeasureRouterSplitPagesSkipsNonColumnChildren001
 * @tc.desc: The divider slot, non page children and pages without a column type are all
 *           skipped; only the primary column page is measured.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureRouterSplitPagesSkipsNonColumnChildren001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    stage.AddDivider();
    auto primaryPage = stage.AddPage("primary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto plainNode = stage.AddPlain("not_a_page");
    auto nonePage = stage.AddPage("none");
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    algorithm.primaryIndex_ = 1;
    algorithm.secondaryIndex_ = -1;

    algorithm.MeasureRouterSplitPages(stage.stageNode, AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(primaryPage->GetGeometryNode()->GetFrameSize(), SizeF(PRIMARY_WIDTH, STAGE_HEIGHT));
    EXPECT_EQ(nonePage->GetGeometryNode()->GetFrameSize(), SizeF(0.0f, 0.0f));
    EXPECT_EQ(plainNode->GetGeometryNode()->GetFrameSize(), SizeF(0.0f, 0.0f));
}

/**
 * @tc.name: MeasureRouterSplitPagesSecondary001
 * @tc.desc: A page at the secondary index is measured with the secondary size.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureRouterSplitPagesSecondary001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    stage.AddDivider();
    stage.AddPage("primary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto secondaryPage =
        stage.AddPage("secondary", RouterPageType::PLACEHOLDER_PAGE, ForceSplitPageColumnType::NONE);
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    algorithm.primaryIndex_ = 1;
    algorithm.secondaryIndex_ = 2;

    algorithm.MeasureRouterSplitPages(stage.stageNode, AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(secondaryPage->GetGeometryNode()->GetFrameSize(), SizeF(SECONDARY_WIDTH, STAGE_HEIGHT));
}

/**
 * @tc.name: LayoutRouterSplitPagesOffsets001
 * @tc.desc: Primary and secondary pages are placed in their own slots, other children keep
 *           their offset.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutRouterSplitPagesOffsets001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    stage.AddDivider();
    auto primaryPage = stage.AddPage("primary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto secondaryPage =
        stage.AddPage("secondary", RouterPageType::RELATED_PAGE, ForceSplitPageColumnType::NONE);
    auto nonePage = stage.AddPage("none");
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    algorithm.primaryIndex_ = 1;
    algorithm.secondaryIndex_ = 2;
    primaryPage->GetGeometryNode()->SetFrameSize(SizeF(200.0f, STAGE_HEIGHT));

    algorithm.LayoutRouterSplitPages(stage.stageNode, AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(primaryPage->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(PRIMARY_WIDTH - 200.0f, 0.0f));
    EXPECT_EQ(secondaryPage->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(PRIMARY_WIDTH + DIVIDER_WIDTH_PX, 0.0f));
    EXPECT_EQ(nonePage->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
}

// ===================== MeasureInNewRouterSplitFlow =====================

/**
 * @tc.name: MeasureInNewRouterSplitFlowResolvesIndexes001
 * @tc.desc: The virtual stack flow resolves the primary/secondary child indexes from the
 *           manager and measures the divider with the divider size.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureInNewRouterSplitFlowResolvesIndexes001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
    mgr->splitRatio_ = SECONDARY_WIDTH / (STAGE_WIDTH - DIVIDER_WIDTH_PX);
    auto dividerNode = stage.AddDivider();
    stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto primaryPage = stage.AddPage("primary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    auto secondaryPage = stage.AddPage("secondary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.MakeWrapperTree();
    stage.stageManager->InvalidateRouterColumnNodes();
    ASSERT_EQ(stage.stageManager->GetTopPrimaryColumnPage(), primaryPage);
    ParallelStageLayoutAlgorithm algorithm;

    algorithm.MeasureInNewRouterSplitFlow(stage.stageNode, AceType::RawPtr(stage.wrapper), stage.stagePattern);

    EXPECT_EQ(algorithm.primaryIndex_, 2);
    EXPECT_EQ(algorithm.secondaryIndex_, 3);
    EXPECT_NEAR(dividerNode->GetGeometryNode()->GetFrameSize().Width(), algorithm.dividerSize_.Width(), SIZE_EPSILON);
    EXPECT_EQ(secondaryPage->GetGeometryNode()->GetFrameSize().Width(), algorithm.secondarySize_.Width());
}

/**
 * @tc.name: MeasureInNewRouterSplitFlowNoPrimary001
 * @tc.desc: Without a resolvable primary page the flow stops before measuring the divider.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureInNewRouterSplitFlowNoPrimary001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
    auto dividerNode = stage.AddDivider();
    stage.AddPage("detail", RouterPageType::PLACEHOLDER_PAGE);
    stage.MakeWrapperTree();
    stage.stageManager->InvalidateRouterColumnNodes();
    ASSERT_EQ(stage.stageManager->GetTopPrimaryColumnPage(), nullptr);
    ParallelStageLayoutAlgorithm algorithm;
    algorithm.primaryIndex_ = 7;

    algorithm.MeasureInNewRouterSplitFlow(stage.stageNode, AceType::RawPtr(stage.wrapper), stage.stagePattern);

    EXPECT_EQ(algorithm.primaryIndex_, -1);
    EXPECT_EQ(dividerNode->GetGeometryNode()->GetFrameSize(), SizeF(0.0f, 0.0f));
}

// ===================== LayoutInSplitMode =====================

/**
 * @tc.name: LayoutInSplitModeEmptyStage001
 * @tc.desc: An empty stage returns without touching any geometry.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutInSplitModeEmptyStage001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    algorithm.primaryIndex_ = 0;

    algorithm.LayoutInSplitMode(stage.stageNode, AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(stage.stageNode->TotalChildCount(), 0);
}

/**
 * @tc.name: LayoutInSplitModeVirtualWithoutPrimaryIndex001
 * @tc.desc: In the virtual stack flow an unresolved primary index skips the layout pass.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutInSplitModeVirtualWithoutPrimaryIndex001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
    auto dividerNode = stage.AddDivider();
    stage.AddPage("detail");
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    algorithm.primaryIndex_ = -1;

    algorithm.LayoutInSplitMode(stage.stageNode, AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(dividerNode->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
}

/**
 * @tc.name: LayoutInSplitModeCentersSinglePage001
 * @tc.desc: Legacy split without a home page centers the single router page in the stage.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutInSplitModeCentersSinglePage001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto page = stage.AddPage("detail");
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    algorithm.primaryIndex_ = -1;
    page->GetGeometryNode()->SetFrameSize(SizeF(400.0f, STAGE_HEIGHT));
    stage.wrapper->GetGeometryNode()->SetFrameSize(SizeF(STAGE_WIDTH, STAGE_HEIGHT));

    algorithm.LayoutInSplitMode(stage.stageNode, AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(page->GetGeometryNode()->GetMarginFrameOffset(), OffsetF((STAGE_WIDTH - 400.0f) / 2.0f, 0.0f));
}

/**
 * @tc.name: LayoutInSplitModePlacesPrimaryDividerSecondary001
 * @tc.desc: With a home page the primary page, divider and secondary page are placed in
 *           their LTR slots.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutInSplitModePlacesPrimaryDividerSecondary001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto detailPage = stage.AddPage("detail");
    stage.stagePattern->SetHomePage(homePage);
    auto dividerNode = stage.stagePattern->GetDividerNode();
    ASSERT_NE(dividerNode, nullptr);
    stage.children.insert(stage.children.begin(), dividerNode);
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    algorithm.primaryIndex_ = 1;
    homePage->GetGeometryNode()->SetFrameSize(SizeF(200.0f, STAGE_HEIGHT));
    detailPage->GetGeometryNode()->SetFrameSize(SizeF(SECONDARY_WIDTH, STAGE_HEIGHT));

    algorithm.LayoutInSplitMode(stage.stageNode, AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(homePage->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(PRIMARY_WIDTH - 200.0f, 0.0f));
    EXPECT_EQ(dividerNode->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(PRIMARY_WIDTH, 0.0f));
    EXPECT_EQ(detailPage->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(PRIMARY_WIDTH + DIVIDER_WIDTH_PX, 0.0f));
}

/**
 * @tc.name: LayoutInSplitModeSamePrimaryAndDetail001
 * @tc.desc: When the last child is the primary page itself the secondary layout step is
 *           skipped after the divider is placed.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutInSplitModeSamePrimaryAndDetail001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto dividerNode = stage.AddDivider();
    auto homePage = stage.AddPage("home", RouterPageType::HOME_PAGE);
    stage.stagePattern->SetHomePage(homePage);
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    algorithm.primaryIndex_ = 1;
    homePage->GetGeometryNode()->SetFrameSize(SizeF(PRIMARY_WIDTH, STAGE_HEIGHT));

    algorithm.LayoutInSplitMode(stage.stageNode, AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(dividerNode->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(PRIMARY_WIDTH, 0.0f));
    EXPECT_EQ(homePage->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
}

// ===================== Measure / Layout =====================

/**
 * @tc.name: MeasureNotSplitSkipsSplitSizes001
 * @tc.desc: In stack mode the split sizes are never computed and no primary index is set.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureNotSplitSkipsSplitSizes001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build(PageMode::STACK);
    stage.AddPage("detail");
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    algorithm.primaryIndex_ = -1;

    algorithm.Measure(AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(algorithm.primaryIndex_, -1);
    EXPECT_NEAR(algorithm.primarySize_.Width(), 0.0f, SIZE_EPSILON);
    EXPECT_NEAR(algorithm.dividerSize_.Width(), 0.0f, SIZE_EPSILON);
}

/**
 * @tc.name: MeasureSplitDraggingMeasuresDividerAndMasks001
 * @tc.desc: While a force split drag is active, Measure sizes the divider, the drag bar and
 *           both mask nodes and returns before measuring the pages.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureSplitDraggingMeasuresDividerAndMasks001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->SetIsForceSplitDragging(true);
    mgr->splitRatio_ = 0.5f;
    auto dividerNode = stage.AddDivider();
    auto page = stage.AddPage("detail");
    auto dragBarNode = stage.stagePattern->GetOrCreateDragBarNode();
    ASSERT_NE(dragBarNode, nullptr);
    stage.AddChild(dragBarNode);
    stage.AddChild(stage.stagePattern->GetOrCreateMaskNode(true));
    stage.AddChild(stage.stagePattern->GetOrCreateMaskNode(false));
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;

    algorithm.Measure(AceType::RawPtr(stage.wrapper));

    EXPECT_NEAR(algorithm.dividerSize_.Width(), DIVIDER_WIDTH_PX, SIZE_EPSILON);
    EXPECT_NEAR(dividerNode->GetGeometryNode()->GetFrameSize().Width(), DIVIDER_WIDTH_PX, SIZE_EPSILON);
    EXPECT_EQ(page->GetGeometryNode()->GetFrameSize(), SizeF(0.0f, 0.0f));
    EXPECT_GT(algorithm.primarySize_.Width(), 0.0f);
}

/**
 * @tc.name: MeasureSplitVirtualStackFlow001
 * @tc.desc: In the virtual stack flow Measure resolves the column indexes through the
 *           manager instead of the home page.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureSplitVirtualStackFlow001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->behaviorMode_ = ForceSplitBehaviorMode::DISPLACE;
    mgr->splitRatio_ = 0.5f;
    stage.AddDivider();
    stage.AddPage("home", RouterPageType::HOME_PAGE);
    auto primaryPage = stage.AddPage("primary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::PRIMARY);
    stage.AddPage("secondary", RouterPageType::DETAIL_PAGE, ForceSplitPageColumnType::SECONDARY);
    stage.MakeWrapperTree();
    stage.stageManager->InvalidateRouterColumnNodes();
    ParallelStageLayoutAlgorithm algorithm;
    algorithm.primaryIndex_ = -1;

    algorithm.Measure(AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(algorithm.primaryIndex_, 2);
    EXPECT_NEAR(primaryPage->GetGeometryNode()->GetFrameSize().Width(),
        algorithm.primarySize_.Width(), SIZE_EPSILON);
}

/**
 * @tc.name: MeasureSplitWithoutHomePage001
 * @tc.desc: Without a home page the legacy path keeps primaryIndex_ at -1 and never
 *           computes the split sizes.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, MeasureSplitWithoutHomePage001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    stage.AddDivider();
    stage.AddPage("detail");
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;

    algorithm.Measure(AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(algorithm.primaryIndex_, -1);
    EXPECT_NEAR(algorithm.dividerSize_.Width(), 0.0f, SIZE_EPSILON);
}

/**
 * @tc.name: LayoutSplitDraggingPlacesDividerAndDragBar001
 * @tc.desc: While dragging, Layout puts the divider at the primary width, lays out the drag
 *           bar and the masks and returns without laying out the pages.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutSplitDraggingPlacesDividerAndDragBar001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->SetIsForceSplitDragging(true);
    auto dividerNode = stage.AddDivider();
    auto page = stage.AddPage("detail");
    auto dragBarNode = stage.stagePattern->GetOrCreateDragBarNode();
    ASSERT_NE(dragBarNode, nullptr);
    stage.AddChild(dragBarNode);
    stage.AddChild(stage.stagePattern->GetOrCreateMaskNode(true));
    stage.AddChild(stage.stagePattern->GetOrCreateMaskNode(false));
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    dragBarNode->GetGeometryNode()->SetFrameSize(SizeF(12.0f, 48.0f));

    algorithm.Layout(AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(dividerNode->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(PRIMARY_WIDTH, 0.0f));
    EXPECT_EQ(dragBarNode->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(PRIMARY_WIDTH - 6.0f, STAGE_HEIGHT / 2.0f - 24.0f));
    EXPECT_EQ(page->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
}

/**
 * @tc.name: LayoutSplitDraggingRtl001
 * @tc.desc: While dragging in RTL the divider follows the secondary width instead.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutSplitDraggingRtl001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto mgr = GetForceSplitMgr();
    ASSERT_NE(mgr, nullptr);
    mgr->SetIsForceSplitDragging(true);
    auto dividerNode = stage.AddDivider();
    auto dragBarNode = stage.stagePattern->GetOrCreateDragBarNode();
    ASSERT_NE(dragBarNode, nullptr);
    stage.AddChild(dragBarNode);
    stage.AddChild(stage.stagePattern->GetOrCreateMaskNode(true));
    stage.AddChild(stage.stagePattern->GetOrCreateMaskNode(false));
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    dragBarNode->GetGeometryNode()->SetFrameSize(SizeF(12.0f, 48.0f));
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;

    algorithm.Layout(AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(dividerNode->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(SECONDARY_WIDTH, 0.0f));
    EXPECT_EQ(dragBarNode->GetGeometryNode()->GetMarginFrameOffset(),
        OffsetF(STAGE_WIDTH - PRIMARY_WIDTH - 6.0f, STAGE_HEIGHT / 2.0f - 24.0f));
}

/**
 * @tc.name: LayoutSplitDelegatesToSplitMode001
 * @tc.desc: Outside a drag, Layout delegates to the split-mode layout which centers the
 *           single page when no primary index is known.
 * @tc.type: FUNC
 */
HWTEST_F(ParallelStageLayoutTestSixNg, LayoutSplitDelegatesToSplitMode001, TestSize.Level1)
{
    LayoutStage stage;
    stage.Build();
    auto page = stage.AddPage("detail");
    stage.MakeWrapperTree();
    ParallelStageLayoutAlgorithm algorithm;
    SetAlgorithmSizes(algorithm);
    algorithm.primaryIndex_ = -1;
    page->GetGeometryNode()->SetFrameSize(SizeF(400.0f, STAGE_HEIGHT));

    algorithm.Layout(AceType::RawPtr(stage.wrapper));

    EXPECT_EQ(page->GetGeometryNode()->GetMarginFrameOffset(), OffsetF((STAGE_WIDTH - 400.0f) / 2.0f, 0.0f));
}
} // namespace OHOS::Ace::NG
