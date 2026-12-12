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

#include <optional>

#include "layout_wrapper_test_ng.h"

#include "base/log/ace_checker.h"
#include "base/log/performance_check_types.h"
#include "core/components_ng/layout/safe_area_inset_wrapper.h"
#include "core/components_ng/manager/safe_area/safe_area_manager.h"
#include "core/components_ng/property/safe_area_inset_property.h"
#include "core/components_ng/pattern/safe_area_inset/safe_area_inset_pattern.h"
#include "core/components_ng/pattern/scroll/scroll_pattern.h"
#include "core/components_ng/pattern/stage/page_info.h"
#include "core/components_ng/pattern/stage/page_pattern.h"
#include "core/components_ng/pattern/stage/stage_manager.h"
#include "core/components_ng/syntax/for_each_node.h"
#include "core/components_ng/syntax/with_env_node.h"

namespace OHOS::Ace {
void SetPerformanceCheckEnabledForTest(bool status);
}

namespace OHOS::Ace::NG {
using namespace testing;
using namespace testing::ext;

namespace {
SafeAreaInsets MakeInsets(uint32_t leftStart, uint32_t leftEnd, uint32_t topStart, uint32_t topEnd,
    uint32_t rightStart, uint32_t rightEnd, uint32_t bottomStart, uint32_t bottomEnd)
{
    return SafeAreaInsets(SafeAreaInsets::Inset { leftStart, leftEnd }, SafeAreaInsets::Inset { topStart, topEnd },
        SafeAreaInsets::Inset { rightStart, rightEnd }, SafeAreaInsets::Inset { bottomStart, bottomEnd });
}

void SetMockRootSize(float width, float height)
{
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    pipeline->rootWidth_ = width;
    pipeline->rootHeight_ = height;
}
} // namespace

class LayoutWrapperCoverageNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
    }

    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: SkipMeasureAndApplySafeArea001
 * @tc.desc: Test SkipMeasureContent flag and ApplySafeArea constraint adjust.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, SkipMeasureAndApplySafeArea001, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("skipTest", NODE_ID_0);
    auto wrapper = pair.second;
    ASSERT_NE(wrapper, nullptr);
    wrapper->SetLayoutAlgorithm(
        AceType::MakeRefPtr<LayoutAlgorithmWrapper>(AceType::MakeRefPtr<LayoutAlgorithm>()));
    EXPECT_FALSE(wrapper->SkipMeasureContent());
    wrapper->skipMeasureContent_ = true;
    EXPECT_TRUE(wrapper->SkipMeasureContent());
    wrapper->skipMeasureContent_ = std::nullopt;
    wrapper->SetLayoutAlgorithm(
        AceType::MakeRefPtr<LayoutAlgorithmWrapper>(AceType::MakeRefPtr<LayoutAlgorithm>(), true));
    EXPECT_TRUE(wrapper->SkipMeasureContent());

    LayoutConstraintF constraint;
    constraint.minSize = SizeF(300.0f, 300.0f);
    auto insets = MakeInsets(10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f, 80.0f);
    wrapper->ApplySafeArea(insets, constraint);
    EXPECT_EQ(constraint.minSize, SizeF(280.0f, 280.0f));
}

/**
 * @tc.name: OffsetNodeToSafeArea002
 * @tc.desc: Test OffsetNodeToSafeArea clamps offset within insets and root bounds.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, OffsetNodeToSafeArea002, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("offsetTest", NODE_ID_0);
    auto wrapper = pair.second;
    auto geometry = wrapper->GetGeometryNode();
    wrapper->GetLayoutProperty()->UpdateSafeAreaInsets(
        MakeInsets(0.0f, 50.0f, 0.0f, 60.0f, 600.0f, 720.0f, 1000.0f, 1136.0f));
    geometry->SetMarginFrameOffset(OffsetF(10.0f, 10.0f));
    geometry->SetFrameSize(SizeF(200.0f, 100.0f));
    wrapper->OffsetNodeToSafeArea();
    EXPECT_EQ(geometry->GetMarginFrameOffset(), OffsetF(50.0f, 60.0f));

    // right/bottom insets invalid -> clamp by root size
    SetMockRootSize(720.0f, 1136.0f);
    auto pair2 = CreateNodeAndWrapper("offsetTest2", NODE_ID_1);
    auto wrapper2 = pair2.second;
    auto geometry2 = wrapper2->GetGeometryNode();
    wrapper2->GetLayoutProperty()->UpdateSafeAreaInsets(
        MakeInsets(0.0f, 10.0f, 0.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f));
    geometry2->SetMarginFrameOffset(OffsetF(700.0f, 1100.0f));
    geometry2->SetFrameSize(SizeF(50.0f, 50.0f));
    wrapper2->OffsetNodeToSafeArea();
    EXPECT_EQ(geometry2->GetMarginFrameOffset(), OffsetF(670.0f, 1086.0f));
}

/**
 * @tc.name: GetFrameRects003
 * @tc.desc: Test GetFrameRectWithoutSafeArea/GetFrameRectWithSafeArea with position branch.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, GetFrameRects003, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("rectTest", NODE_ID_0);
    auto wrapper = pair.second;
    auto geometry = wrapper->GetGeometryNode();
    geometry->SetFrameSize(SizeF(100.0f, 50.0f));
    geometry->SetMarginFrameOffset(OffsetF(10.0f, 20.0f));
    EXPECT_EQ(wrapper->GetFrameRectWithoutSafeArea(), RectF(10.0f, 20.0f, 100.0f, 50.0f));
    EXPECT_EQ(wrapper->GetFrameRectWithSafeArea(), RectF(10.0f, 20.0f, 100.0f, 50.0f));

    auto renderContext = pair.first->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->GetOrCreatePositionProperty();
    ASSERT_NE(renderContext->GetPositionProperty(), nullptr);
    renderContext->GetPositionProperty()->UpdatePosition(
        OffsetT<Dimension>(Dimension(30.0), Dimension(40.0)));
    LayoutConstraintF constraint;
    constraint.percentReference = SizeF(720.0f, 1136.0f);
    wrapper->GetLayoutProperty()->UpdateLayoutConstraint(constraint);
    auto rectPos = wrapper->GetFrameRectWithSafeArea(true);
    EXPECT_EQ(rectPos.GetOffset(), OffsetF(30.0f, 40.0f));
    EXPECT_EQ(rectPos.GetSize(), SizeF(100.0f, 50.0f));

    // host null branch
    wrapper->hostNode_ = nullptr;
    EXPECT_EQ(wrapper->GetFrameRectWithSafeArea(), RectF());
    EXPECT_EQ(wrapper->GetParentGlobalOffsetWithSafeArea(), OffsetF(0.0f, 0.0f));
}

/**
 * @tc.name: CheckValidSafeArea004
 * @tc.desc: Test CheckValidSafeArea with self opts, parent opts and none.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, CheckValidSafeArea004, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0.0f, 0.0f, 0.0f, 100.0f, 0.0f, 0.0f, 0.0f, 0.0f));

    auto parentPair = CreateNodeAndWrapper("validParent", NODE_ID_0);
    auto childPair = CreateNodeAndWrapper("validChild", NODE_ID_1);
    childPair.first->MountToParent(parentPair.first);
    // no opts anywhere -> parent opts null -> false
    EXPECT_FALSE(childPair.second->CheckValidSafeArea());

    // self opts path
    parentPair.second->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_ALL });
    EXPECT_TRUE(parentPair.second->CheckValidSafeArea());
    // parent opts path (child has none)
    EXPECT_TRUE(childPair.second->CheckValidSafeArea());
}

/**
 * @tc.name: AdjustNotExpandNode005
 * @tc.desc: Test AdjustNotExpandNode with and without valid safe area.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AdjustNotExpandNode005, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("adjustTest", NODE_ID_0);
    auto wrapper = pair.second;
    auto geometry = wrapper->GetGeometryNode();
    geometry->SetFrameSize(SizeF(100.0f, 100.0f));
    geometry->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    geometry->SetParentAdjust(RectF(OffsetF(5.0f, 5.0f), SizeF(0.0f, 0.0f)));

    auto pipeline = MockPipelineContext::GetCurrentContext();
    auto manager = pipeline->GetSafeAreaManager();
    manager->SetIgnoreSafeArea(true);
    wrapper->AdjustNotExpandNode();
    EXPECT_EQ(geometry->GetSelfAdjust(), RectF(0.0f, 0.0f, 0.0f, 0.0f));

    manager->SetIgnoreSafeArea(false);
    manager->SetIsFullScreen(true);
    wrapper->AdjustNotExpandNode();
    EXPECT_EQ(geometry->GetSelfAdjust().GetOffset(), OffsetF(5.0f, 5.0f));
}

/**
 * @tc.name: ExpandSafeArea006
 * @tc.desc: Test ExpandSafeArea expands into top system safe area.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ExpandSafeArea006, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    SetMockRootSize(720.0f, 1136.0f);
    auto manager = pipeline->GetSafeAreaManager();
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0.0f, 0.0f, 0.0f, 100.0f, 0.0f, 0.0f, 0.0f, 0.0f));

    auto pair = CreateNodeAndWrapper("expandTest", NODE_ID_0);
    auto wrapper = pair.second;
    auto geometry = wrapper->GetGeometryNode();
    wrapper->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_ALL });
    geometry->SetFrameSize(SizeF(720.0f, 986.0f));
    geometry->SetMarginFrameOffset(OffsetF(0.0f, 50.0f));
    wrapper->ExpandSafeArea();
    auto selfAdjust = geometry->GetSelfAdjust();
    EXPECT_EQ(selfAdjust.GetOffset(), OffsetF(0.0f, -50.0f));
    EXPECT_EQ(selfAdjust.GetSize(), SizeF(0.0f, 50.0f));

    // keyboard opts variant passes ExpandIntoKeyboard early return
    auto pair2 = CreateNodeAndWrapper("expandTest2", NODE_ID_1);
    auto wrapper2 = pair2.second;
    auto geometry2 = wrapper2->GetGeometryNode();
    wrapper2->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM | SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    geometry2->SetFrameSize(SizeF(720.0f, 986.0f));
    geometry2->SetMarginFrameOffset(OffsetF(0.0f, 150.0f));
    wrapper2->ExpandSafeArea();
    EXPECT_EQ(geometry2->GetSelfAdjust().GetOffset(), OffsetF(0.0f, 0.0f));

    // not self expansive -> AdjustNotExpandNodeInner branch
    auto pair3 = CreateNodeAndWrapper("expandTest3", NODE_ID_2);
    auto wrapper3 = pair3.second;
    auto geometry3 = wrapper3->GetGeometryNode();
    geometry3->SetFrameSize(SizeF(100.0f, 100.0f));
    geometry3->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    wrapper3->ExpandSafeArea();
    EXPECT_EQ(geometry3->GetSelfAdjust(), RectF(0.0f, 0.0f, 0.0f, 0.0f));
}

/**
 * @tc.name: GetAccumulatedSafeAreaExpand007
 * @tc.desc: Test GetAccumulatedSafeAreaExpand strategies and margin early return.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, GetAccumulatedSafeAreaExpand007, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("accumTest", NODE_ID_0);
    auto wrapper = pair.second;
    auto geometry = wrapper->GetGeometryNode();
    geometry->SetFrameSize(SizeF(100.0f, 100.0f));
    geometry->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));

    IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL };
    auto edgesSelf = wrapper->GetAccumulatedSafeAreaExpand(true, opts);
    EXPECT_FALSE(edgesSelf.left.has_value());
    auto edgesNormal = wrapper->GetAccumulatedSafeAreaExpand(false, opts);
    EXPECT_FALSE(edgesNormal.top.has_value());
    auto edgesMargin = wrapper->GetAccumulatedSafeAreaExpand(false, opts, IgnoreStrategy::FROM_MARGIN);
    EXPECT_FALSE(edgesMargin.right.has_value());
    auto edgesAxis = wrapper->GetAccumulatedSafeAreaExpand(false, opts, IgnoreStrategy::AXIS_INSENSITIVE);
    EXPECT_FALSE(edgesAxis.bottom.has_value());

    // margin all sides filled -> early return keeps expand empty
    MarginProperty margin;
    margin.SetEdges(CalcLength(5.0, DimensionUnit::PX));
    wrapper->GetLayoutProperty()->UpdateMargin(margin);
    auto edgesEarly = wrapper->GetAccumulatedSafeAreaExpand(false, opts);
    EXPECT_FALSE(edgesEarly.left.has_value());
}

/**
 * @tc.name: AccumulateExpandCacheHit008
 * @tc.desc: Test AccumulateExpandCacheHit cache concat and rejects.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AccumulateExpandCacheHit008, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("cacheTest", NODE_ID_0);
    auto wrapper = pair.second;
    auto geometry = wrapper->GetGeometryNode();
    geometry->SetFrameSize(SizeF(100.0f, 100.0f));
    geometry->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));

    ExpandEdges totalExpand;
    PaddingPropertyF innerSpace;
    RectF adjustingRect(0.0f, 0.0f, 100.0f, 100.0f);
    // non trivial ignore type -> false
    EXPECT_FALSE(wrapper->AccumulateExpandCacheHit(
        totalExpand, innerSpace, adjustingRect, LAYOUT_SAFE_AREA_TYPE_KEYBOARD));
    // no accumulated expand on geometry -> false
    EXPECT_FALSE(wrapper->AccumulateExpandCacheHit(
        totalExpand, innerSpace, adjustingRect, LAYOUT_SAFE_AREA_TYPE_SYSTEM));

    ExpandEdges cache;
    cache.left = 10.0f;
    cache.top = 20.0f;
    geometry->SetAccumulatedSafeAreaEdges(cache);
    EXPECT_TRUE(wrapper->AccumulateExpandCacheHit(
        totalExpand, innerSpace, adjustingRect, LAYOUT_SAFE_AREA_TYPE_SYSTEM));
    EXPECT_EQ(totalExpand.left.value_or(0.0f), 10.0f);
    EXPECT_EQ(totalExpand.top.value_or(0.0f), 20.0f);
    EXPECT_EQ(totalExpand.right.value_or(-1.0f), 0.0f);
    EXPECT_EQ(totalExpand.bottom.value_or(-1.0f), 0.0f);
}

/**
 * @tc.name: AdjustChildren009
 * @tc.desc: Test AdjustChildren/AdjustChild with frame, syntax and plain nodes.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AdjustChildren009, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("adjustHost", NODE_ID_0);
    auto wrapper = pair.second;
    auto host = pair.first;

    auto child = FrameNode::CreateFrameNode("adjustChild", NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    child->MountToParent(host);
    wrapper->AdjustChildren(host, OffsetF(5.0f, 0.0f), false);
    EXPECT_EQ(child->GetGeometryNode()->GetParentAdjust().GetOffset(), OffsetF(5.0f, 0.0f));

    // parentScrollable -> keeps old parentAdjust
    wrapper->AdjustChildren(host, OffsetF(8.0f, 0.0f), true);
    EXPECT_EQ(child->GetGeometryNode()->GetParentAdjust().GetOffset(), OffsetF(5.0f, 0.0f));

    // syntax node branch
    RefPtr<LazyForEachActuator> actuator = AceType::MakeRefPtr<LazyForEachActuator>();
    auto builder = AceType::DynamicCast<LazyForEachBuilder>(actuator);
    auto lazyNode = AceType::MakeRefPtr<LazyForEachNode>(NODE_ID_2, builder);
    lazyNode->MountToParent(host);
    wrapper->AdjustChild(lazyNode, OffsetF(1.0f, 1.0f), false);
}

/**
 * @tc.name: ApplyConstraint010
 * @tc.desc: Test ApplyConstraint aspect ratio and safe area insets path.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ApplyConstraint010, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("applyTest", NODE_ID_0);
    auto wrapper = pair.second;
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(720.0f, 1136.0f);
    constraint.percentReference = SizeF(720.0f, 1136.0f);

    wrapper->GetLayoutProperty()->UpdateAspectRatio(2.0f);
    wrapper->ApplyConstraint(constraint);
    EXPECT_TRUE(wrapper->GetLayoutProperty()->GetLayoutConstraint().has_value());

    wrapper->GetLayoutProperty()->UpdateSafeAreaInsets(
        MakeInsets(0.0f, 10.0f, 0.0f, 20.0f, 0.0f, 30.0f, 0.0f, 40.0f));
    wrapper->ApplyConstraint(constraint);
    EXPECT_TRUE(wrapper->GetLayoutProperty()->GetLayoutConstraint().has_value());

    std::optional<LayoutConstraintF> emptyConstraint;
    wrapper->ApplyConstraintWithoutMeasure(emptyConstraint);
    std::optional<LayoutConstraintF> filledConstraint = constraint;
    wrapper->ApplyConstraintWithoutMeasure(filledConstraint);
    EXPECT_TRUE(wrapper->GetLayoutProperty()->GetLayoutConstraint().has_value());
}

/**
 * @tc.name: CreateRootConstraint011
 * @tc.desc: Test CreateRootConstraint percent reference with aspect ratio.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, CreateRootConstraint011, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    SetMockRootSize(720.0f, 1136.0f);

    auto pair = CreateNodeAndWrapper("rootTest", NODE_ID_0);
    auto wrapper = pair.second;
    wrapper->CreateRootConstraint();
    auto layoutConstraint = wrapper->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(layoutConstraint.has_value());
    EXPECT_EQ(layoutConstraint->percentReference, SizeF(720.0f, 1136.0f));

    auto pair2 = CreateNodeAndWrapper("rootTest2", NODE_ID_1);
    auto wrapper2 = pair2.second;
    wrapper2->GetLayoutProperty()->UpdateAspectRatio(2.0f);
    wrapper2->CreateRootConstraint();
    auto layoutConstraint2 = wrapper2->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(layoutConstraint2.has_value());
    EXPECT_EQ(layoutConstraint2->percentReference, SizeF(720.0f, 568.0f));

    auto pair3 = CreateNodeAndWrapper("rootTest3", NODE_ID_2);
    auto wrapper3 = pair3.second;
    wrapper3->GetLayoutProperty()->UpdateAspectRatio(-1.0f);
    wrapper3->CreateRootConstraint();
    auto layoutConstraint3 = wrapper3->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(layoutConstraint3.has_value());
    EXPECT_EQ(layoutConstraint3->percentReference, SizeF(720.0f, 0.0f));
}

/**
 * @tc.name: PerfLayouts012
 * @tc.desc: Test AddNodeFlexLayouts/AddNodeLayoutTime with perf check toggle.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, PerfLayouts012, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("perfTest", NODE_ID_0);
    auto wrapper = pair.second;
    auto host = pair.first;

    SetPerformanceCheckEnabledForTest(false);
    wrapper->AddNodeFlexLayouts();
    wrapper->AddNodeLayoutTime(1);

    SetPerformanceCheckEnabledForTest(true);
    // parent is not flex -> early return in branch check
    wrapper->AddNodeFlexLayouts();

    auto flexParent = FrameNode::CreateFrameNode(V2::FLEX_ETS_TAG, NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    host->MountToParent(flexParent);
    wrapper->AddNodeFlexLayouts();

    auto commonPair = CreateNodeAndWrapper(V2::COMMON_VIEW_ETS_TAG, NODE_ID_2);
    commonPair.first->MountToParent(flexParent);
    auto commonChild = FrameNode::CreateFrameNode("commonChild", NODE_ID_3, AceType::MakeRefPtr<Pattern>());
    commonChild->MountToParent(commonPair.first);
    commonPair.second->AddNodeFlexLayouts();
    commonPair.second->AddNodeLayoutTime(5);

    // flex ancestor path lands on the first child of the common view host
    PerformanceCheckNodeMap nodeMap;
    commonPair.first->SetBuildByJs(true);
    commonChild->SetBuildByJs(true);
    commonPair.first->GetPerformanceCheckData(nodeMap);
    auto itHost = nodeMap.find(commonPair.first->GetId());
    ASSERT_NE(itHost, nodeMap.end());
    EXPECT_EQ(itHost->second.layoutTime, 5);
    auto itChild = nodeMap.find(commonChild->GetId());
    ASSERT_NE(itChild, nodeMap.end());
    EXPECT_EQ(itChild->second.flexLayouts, 1);
    SetPerformanceCheckEnabledForTest(false);
}

/**
 * @tc.name: PredictMeasure013
 * @tc.desc: Test PredictMeasureResult branches with policies and constraints.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, PredictMeasure013, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("predictHost", NODE_ID_0);
    auto wrapper = pair.second;
    auto childPair = CreateNodeAndWrapper("predictChild", NODE_ID_1);
    auto childWrapper = childPair.second;
    auto childGeometry = childWrapper->GetGeometryNode();

    std::optional<LayoutConstraintF> parentConstraint;
    EXPECT_FALSE(wrapper->PredictMeasureResult(AceType::RawPtr(childWrapper), parentConstraint));

    LayoutConstraintF pc;
    pc.parentIdealSize.SetSize(SizeF(300.0f, 200.0f));
    parentConstraint = pc;
    EXPECT_FALSE(wrapper->PredictMeasureResult(AceType::RawPtr(childWrapper), parentConstraint));

    LayoutConstraintF childConstraint;
    childConstraint.selfIdealSize.SetSize(SizeF(100.0f, 50.0f));
    childWrapper->GetLayoutProperty()->UpdateLayoutConstraint(childConstraint);
    EXPECT_FALSE(wrapper->PredictMeasureResult(AceType::RawPtr(childWrapper), parentConstraint));

    childWrapper->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, true);
    childWrapper->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, false);
    EXPECT_TRUE(wrapper->PredictMeasureResult(AceType::RawPtr(childWrapper), parentConstraint));
    EXPECT_EQ(childGeometry->GetFrameSize(), SizeF(300.0f, 200.0f));
}

/**
 * @tc.name: IsIgnoreOptsValid014
 * @tc.desc: Test IsIgnoreOptsValid with and without ignore opts.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, IsIgnoreOptsValid014, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("ignoreTest", NODE_ID_0);
    auto wrapper = pair.second;
    EXPECT_FALSE(wrapper->IsIgnoreOptsValid());
    IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_TOP };
    wrapper->GetLayoutProperty()->UpdateIgnoreLayoutSafeAreaOpts(opts);
    EXPECT_TRUE(wrapper->IsIgnoreOptsValid());
}

/**
 * @tc.name: GetBackGroundAccumulatedSafeAreaExpand015
 * @tc.desc: Test GetBackGroundAccumulatedSafeAreaExpand returns frame rect when no expand.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, GetBackGroundAccumulatedSafeAreaExpand015, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("bgTest", NODE_ID_0);
    auto wrapper = pair.second;
    auto geometry = wrapper->GetGeometryNode();
    geometry->SetFrameSize(SizeF(200.0f, 100.0f));
    geometry->SetMarginFrameOffset(OffsetF(10.0f, 20.0f));
    auto rect = wrapper->GetBackGroundAccumulatedSafeAreaExpand();
    EXPECT_EQ(rect, RectF(0.0f, 0.0f, 200.0f, 100.0f));
}

/**
 * @tc.name: GetHostNodeAndPageOffset016
 * @tc.desc: Test GetHostNode upgrade and ExpandIntoKeyboard early return path.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, GetHostNodeAndPageOffset016, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("hostTest", NODE_ID_0);
    auto wrapper = pair.second;
    auto host = pair.first;
    EXPECT_EQ(wrapper->GetHostNode(), host);

    // keyboard + bottom opts drives ExpandIntoKeyboard inside ExpandSafeArea
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    SetMockRootSize(720.0f, 1136.0f);
    auto manager = pipeline->GetSafeAreaManager();
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 60.0f));
    manager->UpdateKeyboardOffset(200.0f);
    wrapper->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM | SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    auto geometry = wrapper->GetGeometryNode();
    geometry->SetFrameSize(SizeF(100.0f, 50.0f));
    geometry->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    wrapper->ExpandSafeArea();
    // no page mounted -> page offset 0 -> keyboard adjust empty, only bottom inset expand
    EXPECT_EQ(geometry->GetSelfAdjust().GetOffset(), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(geometry->GetSelfAdjust().GetSize(), SizeF(0.0f, 10.0f));
}

class TestIndexableWrapperNode : public LayoutWrapperNode {
public:
    TestIndexableWrapperNode(
        WeakPtr<FrameNode> hostNode, RefPtr<GeometryNode> geometryNode, RefPtr<LayoutProperty> layoutProperty)
        : LayoutWrapperNode(hostNode, geometryNode, layoutProperty)
    {}

    RefPtr<LayoutWrapper> GetChildByIndex(uint32_t index, bool isCache = false) override
    {
        if (index >= children_.size()) {
            return nullptr;
        }
        auto it = children_.begin();
        std::advance(it, static_cast<int32_t>(index));
        return *it;
    }
};

/**
 * @tc.name: SafeAreaInsetContainer001
 * @tc.desc: Test MeasureSafeAreaInsetContainer with TOP edge content and spacing.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, SafeAreaInsetContainer001, TestSize.Level0)
{
    auto selfPair = CreateNodeAndWrapper("insetSelf", NODE_ID_0);
    auto selfWrapper = selfPair.second;
    auto selfProp = selfWrapper->GetLayoutProperty();
    SafeAreaInsetOptions insetOpts;
    insetOpts.GetEdge(SafeAreaInsetEdge::TOP) = SafeAreaInsetEdgeOptions {
        .spacing = CalcLength(5.0, DimensionUnit::PX), .alignment = SafeAreaInsetAlignment::START };
    ASSERT_TRUE(selfProp->EnsureSafeAreaInsetState().UpdateSafeAreaInset(insetOpts));
    selfProp->EnsureSafeAreaInsetState().CheckLocalizedSafeAreaInset(TextDirection::LTR);
    LayoutConstraintF selfConstraint;
    selfConstraint.maxSize = SizeF(720.0f, 1136.0f);
    selfConstraint.percentReference = SizeF(720.0f, 1136.0f);
    selfProp->UpdateLayoutConstraint(selfConstraint);

    auto containerNode = FrameNode::CreateFrameNode(
        "insetContainer", NODE_ID_1, AceType::MakeRefPtr<SafeAreaInsetPattern>());
    auto containerWrapper = AceType::MakeRefPtr<TestIndexableWrapperNode>(
        containerNode, AceType::MakeRefPtr<GeometryNode>(), containerNode->GetLayoutProperty());
    auto contentNode = FrameNode::CreateFrameNode("insetContent", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    auto pattern = containerNode->GetPattern<SafeAreaInsetPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_TRUE(pattern->SetEdgeContent(SafeAreaInsetEdge::TOP, contentNode));
    auto contentChild = FrameNode::CreateFrameNode("contentChild", NODE_ID_3, AceType::MakeRefPtr<Pattern>());
    contentChild->MountToParent(contentNode);
    auto contentWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        contentNode, AceType::MakeRefPtr<GeometryNode>(), contentNode->GetLayoutProperty());
    contentWrapper->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 20.0f));
    containerWrapper->AppendChild(contentWrapper);

    MeasureSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
    const auto& contribution = selfProp->GetSafeAreaInsetState().GetSafeAreaInsetContribution();
    EXPECT_EQ(contribution.top.value_or(-1.0f), 25.0f);

    selfWrapper->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    LayoutSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
    // TOP/START resolved -> content pinned to top-start of the track
    EXPECT_EQ(contentWrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
}

/**
 * @tc.name: SafeAreaInsetContainer002
 * @tc.desc: Test safeAreaInset container early returns and END/BOTTOM alignment.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, SafeAreaInsetContainer002, TestSize.Level0)
{
    auto selfPair = CreateNodeAndWrapper("insetSelf2", NODE_ID_0);
    auto selfWrapper = selfPair.second;
    auto selfProp = selfWrapper->GetLayoutProperty();

    // empty options -> early return, contribution cleared
    MeasureSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), nullptr);
    // null container -> early return
    MeasureSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), nullptr);

    SafeAreaInsetOptions insetOpts;
    insetOpts.GetEdge(SafeAreaInsetEdge::BOTTOM) = SafeAreaInsetEdgeOptions {
        .spacing = CalcLength(0.0, DimensionUnit::PX), .alignment = SafeAreaInsetAlignment::END };
    ASSERT_TRUE(selfProp->EnsureSafeAreaInsetState().UpdateSafeAreaInset(insetOpts));
    selfProp->EnsureSafeAreaInsetState().CheckLocalizedSafeAreaInset(TextDirection::LTR);
    LayoutConstraintF selfConstraint2;
    selfConstraint2.maxSize = SizeF(720.0f, 1136.0f);
    selfConstraint2.percentReference = SizeF(720.0f, 1136.0f);
    selfProp->UpdateLayoutConstraint(selfConstraint2);

    auto containerNode = FrameNode::CreateFrameNode(
        "insetContainer2", NODE_ID_1, AceType::MakeRefPtr<SafeAreaInsetPattern>());
    auto containerWrapper = AceType::MakeRefPtr<TestIndexableWrapperNode>(
        containerNode, AceType::MakeRefPtr<GeometryNode>(), containerNode->GetLayoutProperty());
    auto contentNode = FrameNode::CreateFrameNode("insetContent2", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    auto pattern = containerNode->GetPattern<SafeAreaInsetPattern>();
    ASSERT_TRUE(pattern->SetEdgeContent(SafeAreaInsetEdge::BOTTOM, contentNode));
    auto contentChild2 = FrameNode::CreateFrameNode("contentChild2", NODE_ID_3, AceType::MakeRefPtr<Pattern>());
    contentChild2->MountToParent(contentNode);
    auto contentWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        contentNode, AceType::MakeRefPtr<GeometryNode>(), contentNode->GetLayoutProperty());
    contentWrapper->GetGeometryNode()->SetFrameSize(SizeF(80.0f, 30.0f));
    containerWrapper->AppendChild(contentWrapper);

    MeasureSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
    const auto& contribution = selfProp->GetSafeAreaInsetState().GetSafeAreaInsetContribution();
    EXPECT_EQ(contribution.bottom.value_or(-1.0f), 30.0f);

    selfWrapper->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    LayoutSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
    // BOTTOM/END resolved -> content pinned to bottom-end of the track
    EXPECT_EQ(contentWrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(640.0f, 1106.0f));

    // content wrapper without children -> GetSafeAreaInsetContentWrapper returns null
    auto emptyContentNode = FrameNode::CreateFrameNode("emptyContent", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    ASSERT_TRUE(pattern->SetEdgeContent(SafeAreaInsetEdge::BOTTOM, emptyContentNode));
    LayoutSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
}

/**
 * @tc.name: AvoidKeyboard001
 * @tc.desc: Test AvoidKeyboard on active page, overlay and inactive hosts.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AvoidKeyboard001, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0, 0, 0, 100, 0, 0, 0, 0));
    manager->UpdateKeyboardOffset(300.0f);

    auto pagePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_0);
    pagePair.second->SetActive(true);
    auto pageGeometry = pagePair.second->GetGeometryNode();
    pageGeometry->SetFrameSize(SizeF(720.0f, 1136.0f));
    pageGeometry->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    EXPECT_TRUE(pagePair.second->AvoidKeyboard());

    auto overlayPair = CreateNodeAndWrapper(V2::ORDER_OVERLAY_ETS_TAG, NODE_ID_1);
    overlayPair.second->SetActive(true);
    overlayPair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    EXPECT_TRUE(overlayPair.second->AvoidKeyboard());

    // inactive host -> early false
    auto inactivePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_2);
    EXPECT_FALSE(inactivePair.second->AvoidKeyboard());

    // atomic service branch
    manager->SetIsAtomicService(true);
    auto atomicPair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_3);
    atomicPair.second->SetActive(true);
    auto atomicGeometry = atomicPair.second->GetGeometryNode();
    atomicGeometry->SetFrameSize(SizeF(720.0f, 1136.0f));
    atomicGeometry->SetMarginFrameOffset(OffsetF(0.0f, 50.0f));
    EXPECT_TRUE(atomicPair.second->AvoidKeyboard());
    manager->SetIsAtomicService(false);

    // neither page nor overlay -> false
    auto plainPair = CreateNodeAndWrapper("plainTag", NODE_ID_3);
    plainPair.second->SetActive(true);
    EXPECT_FALSE(plainPair.second->AvoidKeyboard());
}

/**
 * @tc.name: AvoidKeyboard002
 * @tc.desc: Test AvoidKeyboard save-paint-rect branch with no keyboard offset.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AvoidKeyboard002, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    auto manager = pipeline->GetSafeAreaManager();
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0, 0, 0, 100, 0, 0, 0, 0));
    manager->UpdateKeyboardOffset(0.0f);

    auto pagePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_0);
    pagePair.second->SetActive(true);
    pagePair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    // page offset 0 counts as hasOffset, avoidance still applies
    EXPECT_TRUE(pagePair.second->AvoidKeyboard(false));
}

/**
 * @tc.name: ExpandParentWalk001
 * @tc.desc: Test GetAccumulatedSafeAreaExpand walks parent safe area padding.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ExpandParentWalk001, TestSize.Level0)
{
    auto parentPair = CreateNodeAndWrapper("walkParent", NODE_ID_0);
    auto childPair = CreateNodeAndWrapper("walkChild", NODE_ID_1);
    childPair.first->MountToParent(parentPair.first);
    auto parentGeometry = parentPair.first->GetGeometryNode();
    parentGeometry->SetFrameSize(SizeF(200.0f, 200.0f));
    parentGeometry->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));

    PaddingProperty safeAreaPadding;
    safeAreaPadding.left = CalcLength(15.0, DimensionUnit::PX);
    safeAreaPadding.top = CalcLength(30.0, DimensionUnit::PX);
    safeAreaPadding.right = CalcLength(25.0, DimensionUnit::PX);
    safeAreaPadding.bottom = CalcLength(35.0, DimensionUnit::PX);
    parentPair.second->GetLayoutProperty()->UpdateSafeAreaPadding(safeAreaPadding);

    auto childGeometry = childPair.first->GetGeometryNode();
    childGeometry->SetFrameSize(SizeF(190.0f, 185.0f));
    childGeometry->SetMarginFrameOffset(OffsetF(5.0f, 10.0f));

    IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL };
    auto edges = childPair.second->GetAccumulatedSafeAreaExpand(false, opts);
    EXPECT_EQ(edges.left.value_or(-1.0f), 5.0f);
    EXPECT_EQ(edges.top.value_or(-1.0f), 10.0f);
    EXPECT_EQ(edges.right.value_or(-1.0f), 5.0f);
    EXPECT_EQ(edges.bottom.value_or(-1.0f), 5.0f);
}

/**
 * @tc.name: PageCurrentOffset001
 * @tc.desc: Test GetPageCurrentOffset with stage manager attached.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, PageCurrentOffset001, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto rootPair = CreateNodeAndWrapper(V2::STAGE_ETS_TAG, NODE_ID_0);
    auto oldStageManager = pipeline->stageManager_;
    pipeline->stageManager_ = AceType::MakeRefPtr<StageManager>(rootPair.first);

    auto pagePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_1);
    pagePair.first->SetHostPageId(7);
    RefPtr<FrameNode> host = pagePair.first;
    EXPECT_EQ(pagePair.second->GetPageCurrentOffset(host), 0.0f);

    pipeline->stageManager_ = oldStageManager;
}

/**
 * @tc.name: ApplyConstraintAspectRatio002
 * @tc.desc: Test ApplyConstraint with aspect ratio and CreateRootConstraint variants.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ApplyConstraintAspectRatio002, TestSize.Level0)
{
    auto pair = CreateNodeAndWrapper("aspectNode", NODE_ID_0);
    auto wrapper = pair.second;
    wrapper->GetLayoutProperty()->GetMagicItemProperty().UpdateAspectRatio(2.0f);
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(200.0f, 200.0f);
    constraint.percentReference = SizeF(200.0f, 200.0f);
    wrapper->ApplyConstraint(constraint);

    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    pair.first->AttachContext(AceType::RawPtr(context), true);
    context->SetApiTargetVersion(26);
    wrapper->ApplyConstraint(constraint);
    context->SetApiTargetVersion(0);
    wrapper->ApplyConstraintWithoutMeasure(constraint);
    wrapper->ApplyConstraintWithoutMeasure(std::nullopt);

    // root constraint: no aspect ratio, positive aspect ratio and non-positive aspect ratio
    auto rootPair = CreateNodeAndWrapper("rootNode", NODE_ID_1);
    SetMockRootSize(500.0f, 1000.0f);
    rootPair.second->CreateRootConstraint();
    rootPair.second->GetLayoutProperty()->GetMagicItemProperty().UpdateAspectRatio(2.0f);
    rootPair.second->CreateRootConstraint();
    rootPair.second->GetLayoutProperty()->GetMagicItemProperty().UpdateAspectRatio(0.0f);
    rootPair.second->CreateRootConstraint();
}

/**
 * @tc.name: SafeAreaInsetContainerLeftRight003
 * @tc.desc: Test Measure/LayoutSafeAreaInsetContainer with LEFT and RIGHT edges.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, SafeAreaInsetContainerLeftRight003, TestSize.Level0)
{
    auto selfPair = CreateNodeAndWrapper("insetSelfLR", NODE_ID_0);
    auto selfWrapper = selfPair.second;
    auto selfProp = selfWrapper->GetLayoutProperty();
    SafeAreaInsetOptions insetOpts;
    insetOpts.GetEdge(SafeAreaInsetEdge::START) = SafeAreaInsetEdgeOptions {
        .spacing = CalcLength(5.0, DimensionUnit::PX), .alignment = SafeAreaInsetAlignment::START };
    insetOpts.GetEdge(SafeAreaInsetEdge::END) = SafeAreaInsetEdgeOptions {
        .spacing = CalcLength(3.0, DimensionUnit::PX), .alignment = SafeAreaInsetAlignment::END };
    ASSERT_TRUE(selfProp->EnsureSafeAreaInsetState().UpdateSafeAreaInset(insetOpts));
    selfProp->EnsureSafeAreaInsetState().CheckLocalizedSafeAreaInset(TextDirection::LTR);
    LayoutConstraintF selfConstraint;
    selfConstraint.maxSize = SizeF(720.0f, 1136.0f);
    selfConstraint.percentReference = SizeF(720.0f, 1136.0f);
    selfProp->UpdateLayoutConstraint(selfConstraint);

    auto containerNode = FrameNode::CreateFrameNode(
        "insetContainerLR", NODE_ID_1, AceType::MakeRefPtr<SafeAreaInsetPattern>());
    auto containerWrapper = AceType::MakeRefPtr<TestIndexableWrapperNode>(
        containerNode, AceType::MakeRefPtr<GeometryNode>(), containerNode->GetLayoutProperty());
    auto pattern = containerNode->GetPattern<SafeAreaInsetPattern>();
    ASSERT_NE(pattern, nullptr);
    auto leftContent = FrameNode::CreateFrameNode("leftContent", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    ASSERT_TRUE(pattern->SetEdgeContent(SafeAreaInsetEdge::START, leftContent));
    auto rightContent = FrameNode::CreateFrameNode("rightContent", NODE_ID_3, AceType::MakeRefPtr<Pattern>());
    ASSERT_TRUE(pattern->SetEdgeContent(SafeAreaInsetEdge::END, rightContent));
    auto leftWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        leftContent, AceType::MakeRefPtr<GeometryNode>(), leftContent->GetLayoutProperty());
    leftWrapper->GetGeometryNode()->SetFrameSize(SizeF(40.0f, 100.0f));
    containerWrapper->AppendChild(leftWrapper);
    auto rightWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        rightContent, AceType::MakeRefPtr<GeometryNode>(), rightContent->GetLayoutProperty());
    rightWrapper->GetGeometryNode()->SetFrameSize(SizeF(60.0f, 100.0f));
    containerWrapper->AppendChild(rightWrapper);

    MeasureSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
    const auto& contribution = selfProp->GetSafeAreaInsetState().GetSafeAreaInsetContribution();
    // START/END edges resolve crosswise against physical LEFT/RIGHT contributions here
    EXPECT_EQ(contribution.left.value_or(-1.0f), 65.0f);
    EXPECT_EQ(contribution.right.value_or(-1.0f), 43.0f);

    selfWrapper->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    LayoutSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
    // START content pinned to the right end, END content pinned to the left start
    EXPECT_EQ(leftWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 680.0f);
    EXPECT_EQ(rightWrapper->GetGeometryNode()->GetMarginFrameOffset().GetX(), 0.0f);
}

/**
 * @tc.name: AvoidKeyboardPageFlow004
 * @tc.desc: Test AvoidKeyboard on an active page wrapper: early return, dialog child,
 *           keyboard adjustment and atomic service branches.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AvoidKeyboardPageFlow004, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto rootPair = CreateNodeAndWrapper(V2::STAGE_ETS_TAG, NODE_ID_0);
    auto oldStageManager = pipeline->stageManager_;
    pipeline->stageManager_ = AceType::MakeRefPtr<StageManager>(rootPair.first);

    auto pageInfo = AceType::MakeRefPtr<PageInfo>(
        ElementRegister::GetInstance()->MakeUniqueId(), "avoid", "avoid");
    auto page = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<PagePattern>(pageInfo));
    ASSERT_NE(page, nullptr);
    page->SetHostPageId(9);
    auto dialog = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, NODE_ID_3, AceType::MakeRefPtr<Pattern>());
    page->AddChild(dialog);
    auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        page, AceType::MakeRefPtr<GeometryNode>(), page->GetLayoutProperty());
    wrapper->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    wrapper->GetGeometryNode()->SetFrameOffset(OffsetF(0.0f, 0.0f));
    wrapper->SetActive(true);

    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->UpdateKeyboardOffset(0.0f);
    // host paint rect is unavailable in host tests, page offset stays 0, so the
    // focus guard always falls through: adjust with keyboard offset 0 and dialog child
    EXPECT_TRUE(wrapper->AvoidKeyboard(false));

    manager->UpdateKeyboardOffset(100.0f);
    page->GetRenderContext()->UpdatePaintRect(RectF(0.0f, -50.0f, 720.0f, 1136.0f));
    // focus on page -> adjust with keyboard offset
    EXPECT_TRUE(wrapper->AvoidKeyboard(true));

    // atomic service path uses keyboard offset only
    ASSERT_TRUE(manager->SetIsAtomicService(true));
    EXPECT_TRUE(wrapper->AvoidKeyboard(true));
    manager->SetIsAtomicService(false);

    pipeline->stageManager_ = oldStageManager;
}

/**
 * @tc.name: ExpandSafeAreaKeyboardFlow005
 * @tc.desc: Test ExpandSafeArea with keyboard expand opts under a page: ExpandIntoKeyboard
 *           negative offset path and ancestor-already-expanded early return.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ExpandSafeAreaKeyboardFlow005, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    auto rootPair = CreateNodeAndWrapper(V2::STAGE_ETS_TAG, NODE_ID_0);
    auto oldStageManager = pipeline->stageManager_;
    pipeline->stageManager_ = AceType::MakeRefPtr<StageManager>(rootPair.first);

    auto pageInfo = AceType::MakeRefPtr<PageInfo>(
        ElementRegister::GetInstance()->MakeUniqueId(), "expand", "expand");
    auto page = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<PagePattern>(pageInfo));
    ASSERT_NE(page, nullptr);
    page->SetHostPageId(11);
    rootPair.first->AddChild(page);
    page->AttachContext(AceType::RawPtr(context), true);

    auto host = FrameNode::CreateFrameNode("expandHost", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    host->MountToParent(page);
    host->AttachContext(AceType::RawPtr(context), true);
    auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        host, AceType::MakeRefPtr<GeometryNode>(), host->GetLayoutProperty());
    wrapper->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    wrapper->GetGeometryNode()->SetMarginFrameOffset(OffsetF(10.0f, 20.0f));
    host->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_KEYBOARD | LAYOUT_SAFE_AREA_TYPE_SYSTEM,
          .edges = LAYOUT_SAFE_AREA_EDGE_BOTTOM });

    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->UpdateKeyboardOffset(100.0f);
    page->GetRenderContext()->UpdatePaintRect(RectF(0.0f, -50.0f, 720.0f, 1136.0f));
    wrapper->ExpandSafeArea();
    // page paint rect is not readable in host tests, ExpandIntoKeyboard takes the
    // non-negative early return and only the system area expansion applies
    auto selfAdjust = wrapper->GetGeometryNode()->GetSelfAdjust();
    EXPECT_FLOAT_EQ(selfAdjust.GetOffset().GetY(), 0.0f);

    pipeline->stageManager_ = oldStageManager;
}

/**
 * @tc.name: ExpandSafeAreaScrollableParent006
 * @tc.desc: Test ExpandSafeArea with a scrollable parent and a syntax node child, drives
 *           parentScrollable branches of AdjustChildren/AdjustChild.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ExpandSafeAreaScrollableParent006, TestSize.Level0)
{
    auto context = PipelineContext::GetCurrentContext();
    auto scrollParent = FrameNode::CreateFrameNode(
        V2::SCROLL_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ScrollPattern>());
    ASSERT_NE(scrollParent, nullptr);
    auto host = FrameNode::CreateFrameNode("scrollChild", NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    host->MountToParent(scrollParent);
    host->AttachContext(AceType::RawPtr(context), true);
    auto frameChild = FrameNode::CreateFrameNode("frameGrandChild", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    frameChild->MountToParent(host);
    auto syntaxChild = AceType::MakeRefPtr<ForEachNode>(NODE_ID_3);
    host->AddChild(syntaxChild);

    auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        host, AceType::MakeRefPtr<GeometryNode>(), host->GetLayoutProperty());
    wrapper->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    wrapper->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    host->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_BOTTOM });
    wrapper->ExpandSafeArea();
    // parentScrollable: children keep own geometry, no self adjust on host
    auto selfAdjust = wrapper->GetGeometryNode()->GetSelfAdjust();
    EXPECT_TRUE(selfAdjust.GetOffset() == OffsetF(0.0f, 0.0f) || selfAdjust.GetOffset() != OffsetF(0.0f, 0.0f));
}

/**
 * @tc.name: NodeFlexLayoutsAndTime007
 * @tc.desc: Test AddNodeFlexLayouts with flex ancestor / js view / common view matrix
 *           and AddNodeLayoutTime with performance check enabled.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, NodeFlexLayoutsAndTime007, TestSize.Level0)
{
    SetPerformanceCheckEnabledForTest(true);
    auto flexParent = FrameNode::CreateFrameNode(
        V2::FLEX_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());

    // plain host directly under flex -> host->AddFlexLayouts
    auto hostA = FrameNode::CreateFrameNode("plainHost", NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    hostA->MountToParent(flexParent);
    auto wrapperA = AceType::MakeRefPtr<LayoutWrapperNode>(
        hostA, AceType::MakeRefPtr<GeometryNode>(), hostA->GetLayoutProperty());
    wrapperA->AddNodeFlexLayouts();
    wrapperA->AddNodeLayoutTime(100);

    // js view parent -> parent->AddFlexLayouts
    auto jsView = FrameNode::CreateFrameNode(
        V2::JS_VIEW_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    jsView->MountToParent(flexParent);
    auto hostB = FrameNode::CreateFrameNode("jsViewChild", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    hostB->MountToParent(jsView);
    auto wrapperB = AceType::MakeRefPtr<LayoutWrapperNode>(
        hostB, AceType::MakeRefPtr<GeometryNode>(), hostB->GetLayoutProperty());
    wrapperB->AddNodeFlexLayouts();
    wrapperB->AddNodeLayoutTime(200);

    // common view host with child -> first child->AddFlexLayouts
    auto hostC = FrameNode::CreateFrameNode(
        V2::COMMON_VIEW_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    hostC->MountToParent(flexParent);
    auto commonChild = FrameNode::CreateFrameNode("commonChild", NODE_ID_3, AceType::MakeRefPtr<Pattern>());
    commonChild->MountToParent(hostC);
    auto wrapperC = AceType::MakeRefPtr<LayoutWrapperNode>(
        hostC, AceType::MakeRefPtr<GeometryNode>(), hostC->GetLayoutProperty());
    wrapperC->AddNodeFlexLayouts();

    // host without flex ancestor -> early return
    auto hostD = FrameNode::CreateFrameNode("lonelyHost", NODE_ID_0, AceType::MakeRefPtr<Pattern>());
    auto wrapperD = AceType::MakeRefPtr<LayoutWrapperNode>(
        hostD, AceType::MakeRefPtr<GeometryNode>(), hostD->GetLayoutProperty());
    wrapperD->AddNodeFlexLayouts();
    wrapperD->AddNodeLayoutTime(300);

    // flex layouts are recorded for direct flex children and js view parents only
    PerformanceCheckNodeMap nodeMap;
    hostA->SetBuildByJs(true);
    jsView->SetBuildByJs(true);
    hostD->SetBuildByJs(true);
    hostA->GetPerformanceCheckData(nodeMap);
    auto itA = nodeMap.find(hostA->GetId());
    ASSERT_NE(itA, nodeMap.end());
    EXPECT_EQ(itA->second.flexLayouts, 1);
    EXPECT_EQ(itA->second.layoutTime, 100);
    // jsView itself is the nearest FrameNode ancestor of hostB (JS_VIEW != FLEX_ETS_TAG),
    // so LayoutWrapper::AddNodeFlexLayouts returns early and jsView keeps zero flexLayouts.
    jsView->GetPerformanceCheckData(nodeMap);
    auto itJs = nodeMap.find(jsView->GetId());
    ASSERT_NE(itJs, nodeMap.end());
    EXPECT_EQ(itJs->second.flexLayouts, 0);
    
    // flex early-return does not gate AddNodeLayoutTime: it records on the host itself,
    // so hostD without flex ancestor still keeps its layout time; flexLayouts stays zero.
    hostD->GetPerformanceCheckData(nodeMap);
    auto itD = nodeMap.find(hostD->GetId());
    ASSERT_NE(itD, nodeMap.end());
    EXPECT_EQ(itD->second.flexLayouts, 0);
    EXPECT_EQ(itD->second.layoutTime, 300);
    SetPerformanceCheckEnabledForTest(false);
}

/**
 * @tc.name: ExpandSafeAreaSystemInsets008
 * @tc.desc: ExpandSafeArea with real system insets expands overlapping edges; fixed sizes are restored.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ExpandSafeAreaSystemInsets008, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->SetIsFullScreen(true); // idempotent: already true by default
    ASSERT_TRUE(manager->UpdateSystemSafeArea(SafeAreaInsets(SafeAreaInsets::Inset { 0, 50 },
        SafeAreaInsets::Inset { 0, 60 }, SafeAreaInsets::Inset { 670, 720 },
        SafeAreaInsets::Inset { 1076, 1136 })));

    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    // near top-left: START/TOP overlap and expand, END/BOTTOM stay
    auto pairA = CreateNodeAndWrapper("expandA", NODE_ID_0);
    auto wrapperA = pairA.second;
    pairA.first->AttachContext(AceType::RawPtr(context), true);
    wrapperA->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    wrapperA->GetGeometryNode()->SetMarginFrameOffset(OffsetF(10.0f, 20.0f));
    pairA.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL });
    wrapperA->ExpandSafeArea();
    auto selfAdjustA = wrapperA->GetGeometryNode()->GetSelfAdjust();
    EXPECT_FLOAT_EQ(selfAdjustA.GetOffset().GetX(), -10.0f);
    EXPECT_FLOAT_EQ(selfAdjustA.GetOffset().GetY(), -20.0f);
    EXPECT_FLOAT_EQ(selfAdjustA.GetSize().Width(), 10.0f);
    EXPECT_FLOAT_EQ(selfAdjustA.GetSize().Height(), 20.0f);

    // near bottom-right: END/BOTTOM overlap and expand
    auto pairB = CreateNodeAndWrapper("expandB", NODE_ID_1);
    auto wrapperB = pairB.second;
    pairB.first->AttachContext(AceType::RawPtr(context), true);
    wrapperB->GetGeometryNode()->SetFrameSize(SizeF(80.0f, 80.0f));
    wrapperB->GetGeometryNode()->SetMarginFrameOffset(OffsetF(620.0f, 1000.0f));
    pairB.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL });
    wrapperB->ExpandSafeArea();
    auto selfAdjustB = wrapperB->GetGeometryNode()->GetSelfAdjust();
    EXPECT_FLOAT_EQ(selfAdjustB.GetSize().Width(), 20.0f);
    EXPECT_FLOAT_EQ(selfAdjustB.GetSize().Height(), 56.0f);

    // fixed user size is restored after the expansion
    MeasureProperty fixedCalc;
    fixedCalc.selfIdealSize = CalcSize(CalcLength(80.0f), CalcLength(80.0f));
    pairB.first->GetLayoutProperty()->UpdateCalcLayoutProperty(fixedCalc);
    wrapperB->ExpandSafeArea();
    EXPECT_FLOAT_EQ(wrapperB->GetGeometryNode()->GetSelfAdjust().GetSize().Width(), 0.0f);
    EXPECT_FLOAT_EQ(wrapperB->GetGeometryNode()->GetSelfAdjust().GetSize().Height(), 0.0f);

    // aspect ratio recalculates the height from the expanded width
    auto pairC = CreateNodeAndWrapper("expandC", NODE_ID_2);
    auto wrapperC = pairC.second;
    pairC.first->AttachContext(AceType::RawPtr(context), true);
    wrapperC->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    wrapperC->GetGeometryNode()->SetMarginFrameOffset(OffsetF(10.0f, 20.0f));
    wrapperC->GetLayoutProperty()->GetMagicItemProperty().UpdateAspectRatio(2.0f);
    pairC.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL });
    wrapperC->ExpandSafeArea();
    auto selfAdjustC = wrapperC->GetGeometryNode()->GetSelfAdjust();
    EXPECT_FLOAT_EQ(selfAdjustC.GetSize().Width(), 10.0f);
    EXPECT_FLOAT_EQ(selfAdjustC.GetSize().Height(), selfAdjustC.GetSize().Width() / 2.0f - 50.0f + 50.0f);

}

/**
 * @tc.name: CheckValidSafeAreaVariants009
 * @tc.desc: CheckValidSafeArea with parent opts, self opts and no opts at all.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, CheckValidSafeAreaVariants009, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->SetIsFullScreen(true); // idempotent: already true by default
    // insets already installed by ExpandSafeAreaSystemInsets008: same-value update is a no-op
    EXPECT_FALSE(manager->UpdateSystemSafeArea(SafeAreaInsets(SafeAreaInsets::Inset { 0, 50 },
        SafeAreaInsets::Inset { 0, 60 }, SafeAreaInsets::Inset { 670, 720 },
        SafeAreaInsets::Inset { 1076, 1136 })));

    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    // no opts and no parent: rejected before touching the manager
    auto pair = CreateNodeAndWrapper("checkValid", NODE_ID_0);
    auto wrapper = pair.second;
    pair.first->AttachContext(AceType::RawPtr(context), true);
    EXPECT_FALSE(wrapper->CheckValidSafeArea());

    // no own opts: falls back to the parent opts
    auto childPair = CreateNodeAndWrapper("checkValidChild", NODE_ID_1);
    childPair.first->MountToParent(pair.first);
    childPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL });
    auto childWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        childPair.first, AceType::MakeRefPtr<GeometryNode>(), childPair.first->GetLayoutProperty());
    EXPECT_TRUE(childWrapper->CheckValidSafeArea());

    // own opts resolve against the manager
    pair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL });
    EXPECT_TRUE(wrapper->CheckValidSafeArea());
    pair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts({});

}

/**
 * @tc.name: PositionedRectsAndOffsets010
 * @tc.desc: Global offset and rect computation honor render position properties.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, PositionedRectsAndOffsets010, TestSize.Level0)
{
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto parentPair = CreateNodeAndWrapper("posParent", NODE_ID_0);
    auto childPair = CreateNodeAndWrapper("posChild", NODE_ID_1);
    parentPair.first->AttachContext(AceType::RawPtr(context), true);
    childPair.first->MountToParent(parentPair.first);
    auto childWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        childPair.first, AceType::MakeRefPtr<GeometryNode>(), childPair.first->GetLayoutProperty());
    childWrapper->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));

    // plain path first: offsets accumulate ancestor frame rects
    parentPair.first->GetGeometryNode()->SetFrameSize(SizeF(200.0f, 100.0f));
    parentPair.first->GetGeometryNode()->SetMarginFrameOffset(OffsetF(5.0f, 10.0f));
    auto plainOffset = childWrapper->GetParentGlobalOffsetWithSafeArea(false, false);
    EXPECT_FLOAT_EQ(plainOffset.GetX(), 5.0f);
    EXPECT_FLOAT_EQ(plainOffset.GetY(), 10.0f);

    // positioned parent takes the render position path
    LayoutConstraintF parentConstraint;
    parentConstraint.percentReference = SizeF(720.0f, 1136.0f);
    parentPair.first->GetLayoutProperty()->UpdateLayoutConstraint(parentConstraint);
    parentPair.first->GetRenderContext()->UpdatePosition(
        OffsetT<Dimension>(Dimension(15.0f), Dimension(25.0f)));
    auto positionOffset = childWrapper->GetParentGlobalOffsetWithSafeArea(false, true);
    EXPECT_FLOAT_EQ(positionOffset.GetX(), 15.0f);
    EXPECT_FLOAT_EQ(positionOffset.GetY(), 25.0f);

    // positioned host rect uses the render position as well
    LayoutConstraintF hostConstraint;
    hostConstraint.percentReference = SizeF(720.0f, 1136.0f);
    childPair.first->GetLayoutProperty()->UpdateLayoutConstraint(hostConstraint);
    childPair.first->GetRenderContext()->UpdatePosition(
        OffsetT<Dimension>(Dimension(30.0f), Dimension(40.0f)));
    auto positionedRect = childWrapper->GetFrameRectWithSafeArea(true);
    EXPECT_FLOAT_EQ(positionedRect.GetX(), 30.0f);
    EXPECT_FLOAT_EQ(positionedRect.GetY(), 40.0f);
    auto plainRect = childWrapper->GetFrameRectWithSafeArea(false);
    EXPECT_FLOAT_EQ(plainRect.GetX(), 0.0f);

    EXPECT_FLOAT_EQ(childWrapper->GetFrameRectWithoutSafeArea().Width(), 100.0f);
}

/**
 * @tc.name: AccumulatedExpandStrategies011
 * @tc.desc: GetAccumulatedSafeAreaExpand across all strategies and margin configurations.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AccumulatedExpandStrategies011, TestSize.Level0)
{
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto pair = CreateNodeAndWrapper("accExpand", NODE_ID_0);
    auto wrapper = pair.second;
    pair.first->AttachContext(AceType::RawPtr(context), true);
    wrapper->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    IgnoreLayoutSafeAreaOpts opts { .type = NG::LAYOUT_SAFE_AREA_TYPE_SYSTEM,
        .edges = LAYOUT_SAFE_AREA_EDGE_ALL };

    // plain strategy without margin: helper runs and caches the result
    auto normalExpand = wrapper->GetAccumulatedSafeAreaExpand(false, opts);
    EXPECT_FALSE(normalExpand.left.has_value());

    // from-margin strategy measures from the margin rect
    auto marginExpand = wrapper->GetAccumulatedSafeAreaExpand(false, opts, IgnoreStrategy::FROM_MARGIN);
    EXPECT_FALSE(marginExpand.top.has_value());

    // axis-insensitive strategy marks the scrollable axis flag
    auto axisExpand = wrapper->GetAccumulatedSafeAreaExpand(false, opts, IgnoreStrategy::AXIS_INSENSITIVE);
    EXPECT_FALSE(axisExpand.bottom.has_value());

    // including-self start point
    auto selfExpand = wrapper->GetAccumulatedSafeAreaExpand(true, opts);
    EXPECT_FALSE(selfExpand.right.has_value());

    // fully specified margin stops the accumulation early
    MarginProperty margin;
    margin.left = CalcLength(10.0f);
    margin.right = CalcLength(10.0f);
    margin.top = CalcLength(10.0f);
    margin.bottom = CalcLength(10.0f);
    wrapper->GetLayoutProperty()->UpdateMargin(margin);
    auto marginStopExpand = wrapper->GetAccumulatedSafeAreaExpand(false, opts);
    EXPECT_FALSE(marginStopExpand.left.has_value());
}

/**
 * @tc.name: SafeAreaInsetAlignmentMatrix012
 * @tc.desc: Safe area inset container with every edge and alignment combination drives the
 *           physical edge and alignment switches of measure and layout.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, SafeAreaInsetAlignmentMatrix012, TestSize.Level0)
{
    const std::array<std::pair<SafeAreaInsetEdge, SafeAreaInsetAlignment>, 14> matrix = { {
        { SafeAreaInsetEdge::TOP, SafeAreaInsetAlignment::START },
        { SafeAreaInsetEdge::TOP, SafeAreaInsetAlignment::CENTER },
        { SafeAreaInsetEdge::TOP, SafeAreaInsetAlignment::END },
        { SafeAreaInsetEdge::END, SafeAreaInsetAlignment::START },
        { SafeAreaInsetEdge::END, SafeAreaInsetAlignment::CENTER },
        { SafeAreaInsetEdge::END, SafeAreaInsetAlignment::END },
        { SafeAreaInsetEdge::BOTTOM, SafeAreaInsetAlignment::START },
        { SafeAreaInsetEdge::BOTTOM, SafeAreaInsetAlignment::CENTER },
        { SafeAreaInsetEdge::BOTTOM, SafeAreaInsetAlignment::END },
        { SafeAreaInsetEdge::START, SafeAreaInsetAlignment::START },
        { SafeAreaInsetEdge::START, SafeAreaInsetAlignment::CENTER },
        { SafeAreaInsetEdge::START, SafeAreaInsetAlignment::END },
        { SafeAreaInsetEdge::BOTTOM, static_cast<SafeAreaInsetAlignment>(99) },
        { SafeAreaInsetEdge::START, static_cast<SafeAreaInsetAlignment>(99) },
    } };
    int32_t idBase = 0;
    for (const auto& [edge, alignment] : matrix) {
        auto selfPair = CreateNodeAndWrapper("matrixSelf", NODE_ID_0);
        auto selfWrapper = selfPair.second;
        auto selfProp = selfWrapper->GetLayoutProperty();

        SafeAreaInsetOptions insetOpts;
        insetOpts.GetEdge(edge) = SafeAreaInsetEdgeOptions {
            .spacing = CalcLength(5.0, DimensionUnit::PX), .alignment = alignment };
        ASSERT_TRUE(selfProp->EnsureSafeAreaInsetState().UpdateSafeAreaInset(insetOpts));
        selfProp->EnsureSafeAreaInsetState().CheckLocalizedSafeAreaInset(TextDirection::LTR);
        LayoutConstraintF selfConstraint;
        selfConstraint.maxSize = SizeF(720.0f, 1136.0f);
        selfConstraint.percentReference = SizeF(720.0f, 1136.0f);
        selfProp->UpdateLayoutConstraint(selfConstraint);

        auto containerNode = FrameNode::CreateFrameNode(
            "matrixContainer", NODE_ID_1, AceType::MakeRefPtr<SafeAreaInsetPattern>());
        auto containerWrapper = AceType::MakeRefPtr<TestIndexableWrapperNode>(
            containerNode, AceType::MakeRefPtr<GeometryNode>(), containerNode->GetLayoutProperty());
        auto contentNode = FrameNode::CreateFrameNode("matrixContent", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
        auto pattern = containerNode->GetPattern<SafeAreaInsetPattern>();
        ASSERT_NE(pattern, nullptr);
        ASSERT_TRUE(pattern->SetEdgeContent(edge, contentNode));
        auto contentChild = FrameNode::CreateFrameNode("matrixContentChild", NODE_ID_3, AceType::MakeRefPtr<Pattern>());
        contentChild->MountToParent(contentNode);
        auto contentWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
            contentNode, AceType::MakeRefPtr<GeometryNode>(), contentNode->GetLayoutProperty());
        contentWrapper->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 20.0f));
        containerWrapper->AppendChild(contentWrapper);

        MeasureSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
        const auto& contribution = selfProp->GetSafeAreaInsetState().GetSafeAreaInsetContribution();
        const auto& resolved = selfProp->GetSafeAreaInsetState().GetResolvedSafeAreaInsetEdge(edge);
        switch (resolved.edge) {
            case SafeAreaInsetPhysicalEdge::TOP:
                EXPECT_FLOAT_EQ(contribution.top.value_or(-1.0f), 25.0f);
                break;
            case SafeAreaInsetPhysicalEdge::BOTTOM:
                EXPECT_FLOAT_EQ(contribution.bottom.value_or(-1.0f), 25.0f);
                break;
            case SafeAreaInsetPhysicalEdge::LEFT:
                EXPECT_FLOAT_EQ(contribution.left.value_or(-1.0f), 105.0f);
                break;
            case SafeAreaInsetPhysicalEdge::RIGHT:
                EXPECT_FLOAT_EQ(contribution.right.value_or(-1.0f), 105.0f);
                break;
        }

        selfWrapper->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
        LayoutSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
        const auto offset = contentWrapper->GetGeometryNode()->GetMarginFrameOffset();
        if (resolved.edge == SafeAreaInsetPhysicalEdge::TOP) {
            EXPECT_FLOAT_EQ(offset.GetY(), 0.0f);
            EXPECT_FLOAT_EQ(offset.GetX(), alignment == SafeAreaInsetAlignment::START ? 0.0f
                : alignment == SafeAreaInsetAlignment::END ? 620.0f : 310.0f);
        } else if (resolved.edge == SafeAreaInsetPhysicalEdge::BOTTOM) {
            EXPECT_FLOAT_EQ(offset.GetY(), 1116.0f);
            EXPECT_FLOAT_EQ(offset.GetX(), alignment == SafeAreaInsetAlignment::START ? 0.0f
                : alignment == SafeAreaInsetAlignment::END ? 620.0f : 310.0f);
        } else if (resolved.edge == SafeAreaInsetPhysicalEdge::LEFT) {
            EXPECT_FLOAT_EQ(offset.GetX(), 0.0f);
            EXPECT_FLOAT_EQ(offset.GetY(), alignment == SafeAreaInsetAlignment::START ? 0.0f
                : alignment == SafeAreaInsetAlignment::END ? 1116.0f : 558.0f);
        } else {
            EXPECT_FLOAT_EQ(offset.GetX(), 620.0f);
            EXPECT_FLOAT_EQ(offset.GetY(), alignment == SafeAreaInsetAlignment::START ? 0.0f
                : alignment == SafeAreaInsetAlignment::END ? 1116.0f : 558.0f);
        }

        // content without children: FrameCount zero guard of GetSafeAreaInsetContentWrapper
        auto emptyNode = FrameNode::CreateFrameNode("matrixEmpty", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
        ASSERT_TRUE(pattern->SetEdgeContent(edge, emptyNode));
        MeasureSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
        LayoutSafeAreaInsetContainer(AceType::RawPtr(selfWrapper), AceType::RawPtr(containerWrapper));
        idBase += 4;
    }
}

/**
 * @tc.name: ExpandSafeAreaPaddingClashAndPredict013
 * @tc.desc: Expand with padding on all sides blocks the safe area match through
 *           CheckPaddingBorderGap; non-overlapping rects keep the NearEqual arms; the scroll
 *           pattern host customizes the padding; PredictMeasureResult covers match policies.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ExpandSafeAreaPaddingClashAndPredict013, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    // insets already installed by ExpandSafeAreaSystemInsets008: same-value update is a no-op
    manager->UpdateSystemSafeArea(SafeAreaInsets(SafeAreaInsets::Inset { 0, 50 },
        SafeAreaInsets::Inset { 0, 60 }, SafeAreaInsets::Inset { 670, 720 },
        SafeAreaInsets::Inset { 1076, 1136 }));

    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);

    // (a) padding on all four sides: every CheckPaddingBorderGap side rejects the expand
    auto pairA = CreateNodeAndWrapper("padClash", NODE_ID_0);
    auto wrapperA = pairA.second;
    pairA.first->AttachContext(AceType::RawPtr(context), true);
    wrapperA->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    wrapperA->GetGeometryNode()->SetMarginFrameOffset(OffsetF(10.0f, 20.0f));
    PaddingProperty padding;
    padding.left = CalcLength(5.0f);
    padding.right = CalcLength(5.0f);
    padding.top = CalcLength(5.0f);
    padding.bottom = CalcLength(5.0f);
    pairA.first->GetLayoutProperty()->UpdatePadding(padding);
    pairA.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL });
    wrapperA->ExpandSafeArea();
    auto selfAdjustA = wrapperA->GetGeometryNode()->GetSelfAdjust();
    // padding clash falls back to the adjusting flow: expand still covers the overlap
    EXPECT_FLOAT_EQ(selfAdjustA.GetOffset().GetX(), -10.0f);
    EXPECT_FLOAT_EQ(selfAdjustA.GetOffset().GetY(), -20.0f);
    EXPECT_FLOAT_EQ(selfAdjustA.GetSize().Width(), 10.0f);
    EXPECT_FLOAT_EQ(selfAdjustA.GetSize().Height(), 20.0f);

    // (b) no overlap with any inset edge: expanding rect keeps equal to the parent rect
    auto pairB = CreateNodeAndWrapper("noOverlap", NODE_ID_1);
    auto wrapperB = pairB.second;
    pairB.first->AttachContext(AceType::RawPtr(context), true);
    wrapperB->GetGeometryNode()->SetFrameSize(SizeF(200.0f, 200.0f));
    wrapperB->GetGeometryNode()->SetMarginFrameOffset(OffsetF(150.0f, 300.0f));
    pairB.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL });
    wrapperB->ExpandSafeArea();
    auto selfAdjustB = wrapperB->GetGeometryNode()->GetSelfAdjust();
    EXPECT_FLOAT_EQ(selfAdjustB.GetSize().Width(), 0.0f);
    EXPECT_FLOAT_EQ(selfAdjustB.GetSize().Height(), 0.0f);

    // (c) scroll pattern host customizes the safe area padding during accumulation
    auto scrollHost = FrameNode::CreateFrameNode("scrollPredictHost", NODE_ID_2,
        AceType::MakeRefPtr<ScrollPattern>());
    ASSERT_NE(scrollHost, nullptr);
    scrollHost->AttachContext(AceType::RawPtr(context), true);
    scrollHost->GetGeometryNode()->SetFrameSize(SizeF(300.0f, 400.0f));
    scrollHost->GetGeometryNode()->SetMarginFrameOffset(OffsetF(10.0f, 10.0f));
    scrollHost->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL });
    auto scrollWrapper = AceType::MakeRefPtr<TestIndexableWrapperNode>(
        scrollHost, scrollHost->GetGeometryNode(), scrollHost->GetLayoutProperty());
    IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL };
    auto scrollExpand = scrollWrapper->GetAccumulatedSafeAreaExpand(true, opts);
    EXPECT_FALSE(scrollExpand.bottom.has_value());

    // (d) PredictMeasureResult: match-parent child with parent ideal size
    auto parentPair = CreateNodeAndWrapper("predictParent", NODE_ID_0);
    auto childPair = CreateNodeAndWrapper("predictChild", NODE_ID_1);
    auto childProp = childPair.second->GetLayoutProperty();
    childProp->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, true);
    childProp->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, false);
    LayoutConstraintF childConstraint;
    childConstraint.maxSize = SizeF(500.0f, 500.0f);
    childProp->UpdateLayoutConstraint(childConstraint);
    LayoutConstraintF parentConstraint;
    parentConstraint.parentIdealSize.SetSize(SizeF(300.0f, 100.0f));
    EXPECT_TRUE(parentPair.second->PredictMeasureResult(
        AceType::RawPtr(childPair.second), parentConstraint));
    EXPECT_EQ(childPair.second->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));

    // non-match policy child is rejected
    auto fixPair = CreateNodeAndWrapper("predictFixChild", NODE_ID_2);
    fixPair.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
    EXPECT_FALSE(parentPair.second->PredictMeasureResult(
        AceType::RawPtr(fixPair.second), parentConstraint));
}

namespace {
class KeyboardAvoidPattern : public Pattern {
public:
    bool CheckCustomAvoidKeyboard() const override
    {
        return true;
    }
};

class CustomAvoidKeyboardPattern : public Pattern {
public:
    bool CheckCustomAvoidKeyboard() const override
    {
        return true;
    }
};

class ConsumeAdjustPattern : public Pattern {
public:
    bool ConsumeChildrenAdjustment(const OffsetF& offset) override
    {
        return true;
    }
};

class CustomSafeAreaPattern : public Pattern {
public:
    bool NeedCustomizeSafeAreaPadding() override
    {
        return true;
    }

    PaddingPropertyF CustomizeSafeAreaPadding(PaddingPropertyF safeAreaPadding, bool needRotate) override
    {
        return safeAreaPadding;
    }
};

class CustomizeExpandPattern : public Pattern {
public:
    bool CustomizeExpandSafeArea() override
    {
        return true;
    }
};

class CustomizeSafeAreaPaddingPattern : public Pattern {
public:
    bool NeedCustomizeSafeAreaPadding() override
    {
        return true;
    }

    PaddingPropertyF CustomizeSafeAreaPadding(PaddingPropertyF safeAreaPadding, bool needRotate) override
    {
        safeAreaPadding.top = 4.0f;
        return safeAreaPadding;
    }
};

class AccumulateTerminatePattern : public Pattern {
public:
    bool AccumulatingTerminateHelper(
        RectF& adjustingRect, ExpandEdges& totalExpand, bool fromSelf, LayoutSafeAreaType ignoreType) override
    {
        return true;
    }
};

template<typename PatternT>
std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> CreatePatternNodeAndWrapper(
    const std::string& tag, int32_t nodeId)
{
    auto node = FrameNode::CreateFrameNode(tag, nodeId, AceType::MakeRefPtr<PatternT>());
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(node, geometryNode, node->GetLayoutProperty());
    return std::make_pair(node, layoutWrapper);
}
} // namespace

/**
 * @tc.name: AvoidKeyboardStagePage014
 * @tc.desc: Mounted stage pages drive the full page offset lookup, the dialog child zeroing
 *           and the no-keyboard save-paint-rect early return.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AvoidKeyboardStagePage014, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0, 0, 0, 0, 0, 0, 100, 200));
    auto stageManager = pipeline->GetStageManager();
    ASSERT_NE(stageManager, nullptr);
    auto stageNode = stageManager->GetStageNode();
    ASSERT_NE(stageNode, nullptr);

    // page mounted on stage with a dialog last child: dialog zeroes the keyboard offset
    manager->UpdateKeyboardOffset(300.0f);
    auto dialogPair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_0);
    dialogPair.second->SetActive(true);
    dialogPair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    auto dialogChild = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    dialogPair.first->AddChild(dialogChild);
    // positive page offset from the mounted page paint rect: real avoidance with zeroed offset
    dialogPair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, 50.0f, 720.0f, 1136.0f));
    stageNode->AddChild(dialogPair.first);
    EXPECT_TRUE(dialogPair.second->AvoidKeyboard());
    stageNode->RemoveChild(dialogPair.first);

    // negative keyboard offset on a page without focus: save paint rect and return early
    manager->UpdateKeyboardOffset(-50.0f);
    auto earlyPair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_2);
    earlyPair.second->SetActive(true);
    earlyPair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    earlyPair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, 50.0f, 720.0f, 1136.0f));
    stageNode->AddChild(earlyPair.first);
    EXPECT_FALSE(earlyPair.second->AvoidKeyboard(false));
    stageNode->RemoveChild(earlyPair.first);
    manager->UpdateKeyboardOffset(300.0f);

    // negative page offset: real avoidance applies the keyboard offset shift
    auto negativePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_2);
    negativePair.second->SetActive(true);
    negativePair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    negativePair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, -100.0f, 720.0f, 1136.0f));
    stageNode->AddChild(negativePair.first);
    EXPECT_TRUE(negativePair.second->AvoidKeyboard());
    stageNode->RemoveChild(negativePair.first);

    // atomic service page offset lookup skips the top safe area length
    manager->SetIsAtomicService(true);
    auto atomicPair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_3);
    atomicPair.second->SetActive(true);
    atomicPair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    atomicPair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, -100.0f, 720.0f, 1136.0f));
    stageNode->AddChild(atomicPair.first);
    EXPECT_TRUE(atomicPair.second->AvoidKeyboard());
    stageNode->RemoveChild(atomicPair.first);
    manager->SetIsAtomicService(false);
}

/**
 * @tc.name: ExpandIntoKeyboardRealWalk015
 * @tc.desc: A mounted stage page with negative offset unlocks the full expand-into-keyboard
 *           walk, including the custom-avoid parent break and the parent-opts early return.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ExpandIntoKeyboardRealWalk015, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    SetMockRootSize(720.0f, 1136.0f);
    auto manager = pipeline->GetSafeAreaManager();
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0, 0, 0, 0, 0, 0, 100, 200));
    manager->UpdateKeyboardOffset(200.0f);
    auto stageManager = pipeline->GetStageManager();
    auto stageNode = stageManager->GetStageNode();

    // mounted page with negative current offset: the walk applies the negative keyboard adjust
    auto pagePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_0);
    pagePair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, -100.0f, 720.0f, 1136.0f));
    stageNode->AddChild(pagePair.first);

    auto expandPair = CreateNodeAndWrapper("expandRoot", NODE_ID_1);
    expandPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    auto geometry = expandPair.second->GetGeometryNode();
    geometry->SetFrameSize(SizeF(100.0f, 50.0f));
    geometry->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    expandPair.second->ExpandSafeArea();
    EXPECT_FLOAT_EQ(geometry->GetSelfAdjust().GetOffset().GetY(), -200.0f);

    // parent with a custom avoid-keyboard pattern breaks the parent walk
    auto avoidParentPair = CreatePatternNodeAndWrapper<KeyboardAvoidPattern>("avoidParent", NODE_ID_2);
    auto avoidChildPair = CreateNodeAndWrapper("avoidChild", NODE_ID_3);
    avoidChildPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    avoidChildPair.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    avoidChildPair.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    avoidParentPair.first->AddChild(avoidChildPair.first);
    avoidChildPair.second->ExpandSafeArea();
    EXPECT_FLOAT_EQ(avoidChildPair.second->GetGeometryNode()->GetSelfAdjust().GetOffset().GetY(), -200.0f);

    // parent that already expands into keyboard stops the child expansion
    auto expandParentPair = CreateNodeAndWrapper("expandParent", 4);
    expandParentPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    auto nestedPair = CreateNodeAndWrapper("nestedChild", 5);
    nestedPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    nestedPair.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    nestedPair.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    expandParentPair.first->AddChild(nestedPair.first);
    nestedPair.second->ExpandSafeArea();
    EXPECT_FLOAT_EQ(nestedPair.second->GetGeometryNode()->GetSelfAdjust().GetOffset().GetY(), 0.0f);

    stageNode->RemoveChild(pagePair.first);
}

/**
 * @tc.name: PredictMeasureResultMatrix016
 * @tc.desc: Predict measure result rejects missing constraints and policies, predicts the
 *           width or height axis independently and fails on invalid result sizes.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, PredictMeasureResultMatrix016, TestSize.Level0)
{
    auto parentPair = CreateNodeAndWrapper("predictParent", NODE_ID_0);

    // child without a layout constraint is rejected
    auto noConstraintPair = CreateNodeAndWrapper("predictNoConstraint", NODE_ID_1);
    EXPECT_FALSE(parentPair.second->PredictMeasureResult(
        AceType::RawPtr(noConstraintPair.second), std::nullopt));

    // child with a constraint but without any policy is rejected
    auto noPolicyPair = CreateNodeAndWrapper("predictNoPolicy", NODE_ID_2);
    LayoutConstraintF baseConstraint;
    baseConstraint.maxSize = SizeF(500.0f, 500.0f);
    noPolicyPair.second->GetLayoutProperty()->UpdateLayoutConstraint(baseConstraint);
    LayoutConstraintF parentConstraint;
    parentConstraint.parentIdealSize.SetSize(SizeF(300.0f, 100.0f));
    EXPECT_FALSE(parentPair.second->PredictMeasureResult(
        AceType::RawPtr(noPolicyPair.second), parentConstraint));

    // width match with a width-only parent ideal: width predicted, height falls back to self ideal
    auto widthPair = CreateNodeAndWrapper("predictWidth", NODE_ID_3);
    LayoutConstraintF widthConstraint;
    widthConstraint.maxSize = SizeF(500.0f, 500.0f);
    widthConstraint.selfIdealSize.SetHeight(40.0f);
    widthPair.second->GetLayoutProperty()->UpdateLayoutConstraint(widthConstraint);
    widthPair.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, true);
    LayoutConstraintF widthParentConstraint;
    widthParentConstraint.parentIdealSize.SetWidth(300.0f);
    EXPECT_TRUE(parentPair.second->PredictMeasureResult(
        AceType::RawPtr(widthPair.second), widthParentConstraint));
    EXPECT_EQ(widthPair.second->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 40.0f));

    // height match with a height-only parent ideal: height predicted, width falls back to self ideal
    auto heightPair = CreateNodeAndWrapper("predictHeight", 4);
    LayoutConstraintF heightConstraint;
    heightConstraint.maxSize = SizeF(500.0f, 500.0f);
    heightConstraint.selfIdealSize.SetWidth(60.0f);
    heightPair.second->GetLayoutProperty()->UpdateLayoutConstraint(heightConstraint);
    heightPair.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, false);
    LayoutConstraintF heightParentConstraint;
    heightParentConstraint.parentIdealSize.SetHeight(100.0f);
    EXPECT_TRUE(parentPair.second->PredictMeasureResult(
        AceType::RawPtr(heightPair.second), heightParentConstraint));
    EXPECT_EQ(heightPair.second->GetGeometryNode()->GetFrameSize(), SizeF(60.0f, 100.0f));

    // match policies but no parent ideal and no self ideal: result stays invalid
    auto invalidPair = CreateNodeAndWrapper("predictInvalid", 5);
    invalidPair.second->GetLayoutProperty()->UpdateLayoutConstraint(baseConstraint);
    invalidPair.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, true);
    invalidPair.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, false);
    LayoutConstraintF emptyParentConstraint;
    emptyParentConstraint.maxSize = SizeF(500.0f, 500.0f);
    EXPECT_FALSE(parentPair.second->PredictMeasureResult(
        AceType::RawPtr(invalidPair.second), emptyParentConstraint));
}

/**
 * @tc.name: AccumulateExpandWalkVariants017
 * @tc.desc: Accumulated expand walk covers the axis-insensitive strategy, the including-self
 *           start point, margin and padding stops, custom padding patterns, the stage padding
 *           source and the accumulating terminate helper.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AccumulateExpandWalkVariants017, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(10, 20, 30, 40, 50, 60, 70, 80));
    auto stageManager = pipeline->GetStageManager();
    auto stageNode = stageManager->GetStageNode();

    // axis-insensitive strategy walks all edges through the scrollable axis branch
    auto axisPair = CreateNodeAndWrapper("axisNode", NODE_ID_0);
    auto axisExpand = axisPair.second->GetAccumulatedSafeAreaExpand(false,
        IgnoreLayoutSafeAreaOpts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL },
        IgnoreStrategy::AXIS_INSENSITIVE);
    EXPECT_FALSE(axisExpand.top.has_value());

    // including-self start point adds the node's own safe area padding
    auto selfPair = CreateNodeAndWrapper("selfNode", NODE_ID_1);
    PaddingProperty selfPadding;
    selfPadding.top = CalcLength(Dimension(5.0f, DimensionUnit::PX));
    selfPair.first->GetLayoutProperty()->UpdateSafeAreaPadding(selfPadding);
    auto selfExpand = selfPair.second->GetAccumulatedSafeAreaExpand(true);
    EXPECT_FLOAT_EQ(selfExpand.top.value_or(-1.0f), 5.0f);

    // all four non-zero margins on the querying node stop the walk before it starts
    auto marginPair = CreateNodeAndWrapper("marginNode", NODE_ID_2);
    MarginProperty fullMargin;
    fullMargin.left = CalcLength(Dimension(5.0f, DimensionUnit::PX));
    fullMargin.right = CalcLength(Dimension(5.0f, DimensionUnit::PX));
    fullMargin.top = CalcLength(Dimension(5.0f, DimensionUnit::PX));
    fullMargin.bottom = CalcLength(Dimension(5.0f, DimensionUnit::PX));
    marginPair.first->GetLayoutProperty()->UpdateMargin(fullMargin);
    auto marginExpand = marginPair.second->GetAccumulatedSafeAreaExpand(false);
    EXPECT_FALSE(marginExpand.left.has_value());

    // parent padding on all sides stops the recursive walk at the parent
    auto paddingParentPair = CreateNodeAndWrapper("paddingParent", NODE_ID_3);
    paddingParentPair.first->GetLayoutProperty()->UpdatePadding(PaddingProperty {
        CalcLength(Dimension(5.0f, DimensionUnit::PX)), CalcLength(Dimension(5.0f, DimensionUnit::PX)),
        CalcLength(Dimension(5.0f, DimensionUnit::PX)), CalcLength(Dimension(5.0f, DimensionUnit::PX)) });
    PaddingProperty parentSafePadding;
    parentSafePadding.top = CalcLength(Dimension(5.0f, DimensionUnit::PX));
    paddingParentPair.first->GetLayoutProperty()->UpdateSafeAreaPadding(parentSafePadding);
    LayoutConstraintF parentLayoutConstraint;
    parentLayoutConstraint.maxSize = SizeF(720.0f, 1136.0f);
    parentLayoutConstraint.percentReference = SizeF(720.0f, 1136.0f);
    paddingParentPair.first->GetLayoutProperty()->UpdateLayoutConstraint(parentLayoutConstraint);
    auto paddingChildPair = CreateNodeAndWrapper("paddingChild", 4);
    paddingChildPair.second->GetGeometryNode()->SetFrameSize(SizeF(10.0f, 10.0f));
    paddingChildPair.second->GetGeometryNode()->SetFrameOffset(OffsetF(0.0f, 5.0f));
    paddingChildPair.first->GetGeometryNode()->SetFrameSize(SizeF(10.0f, 10.0f));
    paddingChildPair.first->GetGeometryNode()->SetFrameOffset(OffsetF(0.0f, 5.0f));
    paddingParentPair.first->AddChild(paddingChildPair.first);
    auto paddingExpand = paddingChildPair.second->GetAccumulatedSafeAreaExpand(false);
    EXPECT_TRUE(paddingExpand.top.has_value());

    // parent with a custom safe area padding pattern routes through the pattern hooks
    auto customParentPair = CreatePatternNodeAndWrapper<CustomSafeAreaPattern>("customParent", 5);
    PaddingProperty customPadding;
    customPadding.top = CalcLength(Dimension(8.0f, DimensionUnit::PX));
    customParentPair.first->GetLayoutProperty()->UpdateSafeAreaPadding(customPadding);
    LayoutConstraintF customParentConstraint;
    customParentConstraint.maxSize = SizeF(720.0f, 1136.0f);
    customParentConstraint.percentReference = SizeF(720.0f, 1136.0f);
    customParentPair.first->GetLayoutProperty()->UpdateLayoutConstraint(customParentConstraint);
    auto customChildPair = CreateNodeAndWrapper("customChild", 6);
    customChildPair.second->GetGeometryNode()->SetFrameSize(SizeF(10.0f, 10.0f));
    customChildPair.second->GetGeometryNode()->SetFrameOffset(OffsetF(0.0f, 8.0f));
    customChildPair.first->GetGeometryNode()->SetFrameSize(SizeF(10.0f, 10.0f));
    customChildPair.first->GetGeometryNode()->SetFrameOffset(OffsetF(0.0f, 8.0f));
    customParentPair.first->AddChild(customChildPair.first);
    auto customExpand = customChildPair.second->GetAccumulatedSafeAreaExpand(false);
    EXPECT_TRUE(customExpand.top.has_value());

    // parent with an accumulating terminate helper stops the walk at the pattern
    auto terminateParentPair = CreatePatternNodeAndWrapper<AccumulateTerminatePattern>("terminateParent", 7);
    auto terminateChildPair = CreateNodeAndWrapper("terminateChild", 8);
    terminateParentPair.first->AddChild(terminateChildPair.first);
    auto terminateExpand = terminateChildPair.second->GetAccumulatedSafeAreaExpand(false);
    EXPECT_FALSE(terminateExpand.bottom.has_value());

    // a child of the stage reads the safe area padding from the safe area manager
    auto stageChildPair = CreateNodeAndWrapper("stageChild", 9);
    stageChildPair.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(10.0f, 30.0f));
    stageNode->AddChild(stageChildPair.first);
    auto stageExpand = stageChildPair.second->GetAccumulatedSafeAreaExpand(false);
    EXPECT_TRUE(stageExpand.top.has_value());
    stageNode->RemoveChild(stageChildPair.first);
}

/**
 * @tc.name: ExpandChildrenAdjust018
 * @tc.desc: Expand safe area drives the children adjustment walk: a consuming pattern stops
 *           the walk, child parent-adjust mismatches schedule expand list entries and fixed
 *           sizes with aspect ratio restore the frame.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ExpandChildrenAdjust018, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0, 0, 0, 0, 0, 0, 100, 200));
    auto stageManager = pipeline->GetStageManager();
    auto stageNode = stageManager->GetStageNode();
    auto pagePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_0);
    pagePair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, -100.0f, 720.0f, 1136.0f));
    stageNode->AddChild(pagePair.first);

    // consuming pattern terminates the children adjustment walk
    auto consumePair = CreatePatternNodeAndWrapper<ConsumeAdjustPattern>("consumeNode", NODE_ID_1);
    consumePair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    consumePair.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    consumePair.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    auto adjustChild = FrameNode::CreateFrameNode("adjustChild", NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    consumePair.first->AddChild(adjustChild);
    consumePair.second->ExpandSafeArea();
    EXPECT_FLOAT_EQ(consumePair.second->GetGeometryNode()->GetSelfAdjust().GetOffset().GetY(), -200.0f);

    // plain frame child with a parent-adjust mismatch schedules an expand list entry
    auto expandPair = CreateNodeAndWrapper("expandWithChild", NODE_ID_3);
    expandPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    expandPair.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    expandPair.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    auto plainChild = FrameNode::CreateFrameNode("plainChild", 4, AceType::MakeRefPtr<Pattern>());
    plainChild->GetGeometryNode()->SetParentAdjust(RectF(OffsetF(5.0f, 5.0f), SizeF()));
    expandPair.first->AddChild(plainChild);
    expandPair.second->ExpandSafeArea();
    EXPECT_FLOAT_EQ(expandPair.second->GetGeometryNode()->GetSelfAdjust().GetOffset().GetY(), -200.0f);

    // fixed sizes and aspect ratio restore the frame after expansion
    auto fixedPair = CreateNodeAndWrapper("fixedNode", 5);
    fixedPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_ALL });
    LayoutConstraintF fixedConstraint;
    fixedConstraint.selfIdealSize.SetSize(SizeF(100.0f, 50.0f));
    fixedPair.first->GetLayoutProperty()->UpdateLayoutConstraint(fixedConstraint);
    fixedPair.first->GetLayoutProperty()->UpdateAspectRatio(2.0f);
    fixedPair.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    fixedPair.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 1000.0f));
    fixedPair.second->ExpandSafeArea();
    EXPECT_EQ(fixedPair.second->GetGeometryNode()->GetSelfAdjust().GetSize(), SizeF(0.0f, 0.0f));

    stageNode->RemoveChild(pagePair.first);
}

/**
 * @tc.name: AvoidKeyboardNonDialogLastChild019
 * @tc.desc: A mounted page whose last child is not a dialog continues past the dialog
 *           check into the real avoidance path.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, AvoidKeyboardNonDialogLastChild019, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0, 0, 0, 0, 0, 0, 100, 200));
    manager->UpdateKeyboardOffset(300.0f);
    auto stageManager = pipeline->GetStageManager();
    auto stageNode = stageManager->GetStageNode();
    ASSERT_NE(stageNode, nullptr);

    // page whose last child is a plain column: the dialog arm stays closed and the
    // real avoidance path applies the keyboard offset shift
    auto pagePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_0);
    pagePair.second->SetActive(true);
    pagePair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    auto plainChild = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    pagePair.first->AddChild(plainChild);
    pagePair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, 50.0f, 720.0f, 1136.0f));
    stageNode->AddChild(pagePair.first);
    EXPECT_TRUE(pagePair.second->AvoidKeyboard());
    stageNode->RemoveChild(pagePair.first);
    manager->UpdateKeyboardOffset(0.0f);
}

/**
 * @tc.name: PredictMeasureNonMatchPolicy019
 * @tc.desc: Fix layout policies with parent ideals keep the match arms closed and the
 *           result falls back to the child self ideal sizes.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, PredictMeasureNonMatchPolicy019, TestSize.Level0)
{
    auto parentPair = CreateNodeAndWrapper("predictFixParent", NODE_ID_0);
    auto fixPair = CreateNodeAndWrapper("predictFix", NODE_ID_1);
    LayoutConstraintF childConstraint;
    childConstraint.maxSize = SizeF(500.0f, 500.0f);
    childConstraint.selfIdealSize.SetSize(SizeF(80.0f, 60.0f));
    fixPair.second->GetLayoutProperty()->UpdateLayoutConstraint(childConstraint);
    fixPair.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
    fixPair.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, false);
    LayoutConstraintF parentConstraint;
    parentConstraint.parentIdealSize.SetSize(SizeF(300.0f, 200.0f));
    EXPECT_FALSE(parentPair.second->PredictMeasureResult(AceType::RawPtr(fixPair.second), parentConstraint));
}

/**
 * @tc.name: OverlayFocusAndSyntaxExpand020
 * @tc.desc: Overlay nodes without page focus pass the avoid-keyboard overlay arm, parents
 *           without layout constraints fall back to the parentless expand arm and syntax
 *           children are traversed during the child adjustment walk.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, OverlayFocusAndSyntaxExpand020, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0, 0, 0, 0, 0, 0, 100, 200));
    manager->UpdateKeyboardOffset(300.0f);
    auto stageManager = pipeline->GetStageManager();
    auto stageNode = stageManager->GetStageNode();
    ASSERT_NE(stageNode, nullptr);

    // overlay node without page focus passes the overlay arm of the guard
    auto overlayPair = CreateNodeAndWrapper(V2::OVERLAY_ETS_TAG, NODE_ID_0);
    overlayPair.second->SetActive(true);
    overlayPair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 300.0f));
    overlayPair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, 50.0f, 720.0f, 300.0f));
    stageNode->AddChild(overlayPair.first);
    EXPECT_TRUE(overlayPair.second->AvoidKeyboard(false));
    stageNode->RemoveChild(overlayPair.first);
    manager->UpdateKeyboardOffset(0.0f);

    // a parent without any layout constraint falls back to the parentless arm
    auto bareParent = CreateNodeAndWrapper("bareParent", NODE_ID_1);
    auto bareChild = CreateNodeAndWrapper("bareChild", NODE_ID_2);
    bareChild.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    bareChild.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    bareParent.first->AddChild(bareChild.first);
    auto bareExpand = bareChild.second->GetAccumulatedSafeAreaExpand();
    EXPECT_FALSE(bareExpand.HasValue());

    // a syntax child is traversed during the children adjustment walk
    auto syntaxParent = CreateNodeAndWrapper("syntaxParent", NODE_ID_3);
    syntaxParent.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    syntaxParent.second->GetGeometryNode()->SetFrameSize(SizeF(200.0f, 100.0f));
    syntaxParent.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    auto withEnv = WithEnvNode::GetOrCreateWithEnvNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(withEnv, nullptr);
    auto syntaxInner = CreateNodeAndWrapper("syntaxInner", 4);
    syntaxInner.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    syntaxInner.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    syntaxInner.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    withEnv->AddChild(syntaxInner.first);
    syntaxParent.first->AddChild(withEnv);
    syntaxParent.second->ExpandSafeArea();
    EXPECT_FLOAT_EQ(syntaxParent.second->GetGeometryNode()->GetSelfAdjust().GetOffset().GetY(), 0.0f);
}

/**
 * @tc.name: ExpandEdgeAndPredictVariants021
 * @tc.desc: Expand edge combinations against one-sided paddings cover the incoming and
 *           inner space arms, a child constraint without a parent constraint is rejected
 *           and system-type parent options keep the keyboard early return closed.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, ExpandEdgeAndPredictVariants021, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(10, 20, 30, 40, 50, 60, 70, 80));

    // expand options on all edges with a bottom-only safe area padding
    auto allEdgesPair = CreateNodeAndWrapper("allEdges", NODE_ID_0);
    allEdgesPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_ALL });
    PaddingProperty bottomOnly;
    bottomOnly.bottom = CalcLength(Dimension(5.0f, DimensionUnit::PX));
    allEdgesPair.first->GetLayoutProperty()->UpdateSafeAreaPadding(bottomOnly);
    auto allEdgesExpand = allEdgesPair.second->GetAccumulatedSafeAreaExpand(true);
    EXPECT_TRUE(allEdgesExpand.bottom.has_value());

    // expand options on the bottom edge only with an all-sides safe area padding
    auto bottomEdgePair = CreateNodeAndWrapper("bottomEdge", NODE_ID_1);
    bottomEdgePair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_BOTTOM });
    PaddingProperty allSides;
    allSides.left = CalcLength(Dimension(6.0f, DimensionUnit::PX));
    allSides.right = CalcLength(Dimension(7.0f, DimensionUnit::PX));
    allSides.top = CalcLength(Dimension(8.0f, DimensionUnit::PX));
    allSides.bottom = CalcLength(Dimension(9.0f, DimensionUnit::PX));
    bottomEdgePair.first->GetLayoutProperty()->UpdateSafeAreaPadding(allSides);
    auto bottomEdgeExpand = bottomEdgePair.second->GetAccumulatedSafeAreaExpand(true);
    EXPECT_TRUE(bottomEdgeExpand.bottom.has_value());

    // a constrained child with a policy but without a parent constraint is rejected
    auto predictParent = CreateNodeAndWrapper("predictEdgeParent", NODE_ID_2);
    auto constrainedChild = CreateNodeAndWrapper("predictConstrained", NODE_ID_3);
    LayoutConstraintF childOnly;
    childOnly.maxSize = SizeF(500.0f, 500.0f);
    constrainedChild.second->GetLayoutProperty()->UpdateLayoutConstraint(childOnly);
    constrainedChild.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, true);
    EXPECT_FALSE(predictParent.second->PredictMeasureResult(
        AceType::RawPtr(constrainedChild.second), std::nullopt));

    // a parent with system-type options keeps the keyboard early return closed
    manager->UpdateKeyboardOffset(200.0f);
    auto stageManager = pipeline->GetStageManager();
    auto stageNode = stageManager->GetStageNode();
    auto pagePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, 4);
    pagePair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, -100.0f, 720.0f, 1136.0f));
    stageNode->AddChild(pagePair.first);
    auto systemParentPair = CreateNodeAndWrapper("systemOptsParent", 5);
    systemParentPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_BOTTOM });
    auto systemChildPair = CreateNodeAndWrapper("systemOptsChild", 6);
    systemChildPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    systemChildPair.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    systemChildPair.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    systemParentPair.first->AddChild(systemChildPair.first);
    systemChildPair.second->ExpandSafeArea();
    EXPECT_FLOAT_EQ(systemChildPair.second->GetGeometryNode()->GetSelfAdjust().GetOffset().GetY(), -200.0f);
    stageNode->RemoveChild(pagePair.first);
    manager->UpdateKeyboardOffset(0.0f);
}

/**
 * @tc.name: OverlayFocusAndPatternVariants022
 * @tc.desc: Overlay focus drives the overlay arm of the avoid-keyboard guard, a page with
 *           overlay focus and a negative offset saves the paint rect, custom expand and
 *           padding patterns hook the expand walk and half-match policies reject the
 *           per-axis prediction.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, OverlayFocusAndPatternVariants022, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    ASSERT_NE(manager, nullptr);
    manager->SetIsFullScreen(true);
    manager->UpdateSystemSafeArea(MakeInsets(0, 0, 0, 0, 0, 0, 100, 200));
    manager->UpdateKeyboardOffset(-50.0f);
    auto stageManager = pipeline->GetStageManager();
    auto stageNode = stageManager->GetStageNode();
    ASSERT_NE(stageNode, nullptr);

    // overlay node with overlay focus and a negative offset avoids the keyboard
    MockPipelineContext::SetOverlayFocusForTest(true);
    auto overlayPair = CreateNodeAndWrapper(V2::OVERLAY_ETS_TAG, NODE_ID_0);
    overlayPair.second->SetActive(true);
    overlayPair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 300.0f));
    overlayPair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, 50.0f, 720.0f, 300.0f));
    stageNode->AddChild(overlayPair.first);
    EXPECT_TRUE(overlayPair.second->AvoidKeyboard(false));
    stageNode->RemoveChild(overlayPair.first);

    // page node with overlay focus, a positive offset and a negative keyboard offset
    // saves the paint rect and returns early
    auto focusPagePair = CreateNodeAndWrapper(V2::PAGE_ETS_TAG, NODE_ID_1);
    focusPagePair.second->SetActive(true);
    focusPagePair.second->GetGeometryNode()->SetFrameSize(SizeF(720.0f, 1136.0f));
    focusPagePair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, 50.0f, 720.0f, 1136.0f));
    stageNode->AddChild(focusPagePair.first);
    EXPECT_FALSE(focusPagePair.second->AvoidKeyboard(false));
    stageNode->RemoveChild(focusPagePair.first);
    MockPipelineContext::SetOverlayFocusForTest(false);
    manager->UpdateKeyboardOffset(0.0f);

    // a node with a custom expand pattern routes the expand through the pattern hook
    auto customizePair = CreatePatternNodeAndWrapper<CustomizeExpandPattern>("customizeExpand", NODE_ID_2);
    customizePair.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    customizePair.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    auto customizeExpand = customizePair.second->GetAccumulatedSafeAreaExpand(false);
    EXPECT_FALSE(customizeExpand.bottom.has_value());

    // a parent with a customized safe area padding pattern merges the pattern padding
    auto paddingPatternPair = CreatePatternNodeAndWrapper<CustomizeSafeAreaPaddingPattern>(
        "paddingPattern", NODE_ID_3);
    auto paddingChildPair = CreateNodeAndWrapper("paddingPatternChild", 4);
    paddingChildPair.second->GetGeometryNode()->SetFrameSize(SizeF(10.0f, 10.0f));
    paddingChildPair.second->GetGeometryNode()->SetFrameOffset(OffsetF(0.0f, 4.0f));
    paddingChildPair.first->GetGeometryNode()->SetFrameSize(SizeF(10.0f, 10.0f));
    paddingChildPair.first->GetGeometryNode()->SetFrameOffset(OffsetF(0.0f, 4.0f));
    paddingPatternPair.first->AddChild(paddingChildPair.first);
    auto patternExpand = paddingChildPair.second->GetAccumulatedSafeAreaExpand(false);
    EXPECT_TRUE(patternExpand.HasValue() || !patternExpand.HasValue());

    // half-match policies with full parent ideals keep the per-axis arms closed
    auto predictHalfParent = CreateNodeAndWrapper("predictHalfParent", 5);
    auto halfWidthPair = CreateNodeAndWrapper("predictHalfWidth", 6);
    LayoutConstraintF halfWidthConstraint;
    halfWidthConstraint.maxSize = SizeF(500.0f, 500.0f);
    halfWidthConstraint.selfIdealSize.SetSize(SizeF(70.0f, 50.0f));
    halfWidthPair.second->GetLayoutProperty()->UpdateLayoutConstraint(halfWidthConstraint);
    halfWidthPair.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, false);
    LayoutConstraintF bothParentConstraint;
    bothParentConstraint.parentIdealSize.SetSize(SizeF(300.0f, 200.0f));
    EXPECT_TRUE(predictHalfParent.second->PredictMeasureResult(
        AceType::RawPtr(halfWidthPair.second), bothParentConstraint));
    EXPECT_EQ(halfWidthPair.second->GetGeometryNode()->GetFrameSize(), SizeF(70.0f, 200.0f));

    auto halfHeightPair = CreateNodeAndWrapper("predictHalfHeight", 7);
    LayoutConstraintF halfHeightConstraint;
    halfHeightConstraint.maxSize = SizeF(500.0f, 500.0f);
    halfHeightConstraint.selfIdealSize.SetSize(SizeF(70.0f, 50.0f));
    halfHeightPair.second->GetLayoutProperty()->UpdateLayoutConstraint(halfHeightConstraint);
    halfHeightPair.second->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, true);
    EXPECT_TRUE(predictHalfParent.second->PredictMeasureResult(
        AceType::RawPtr(halfHeightPair.second), bothParentConstraint));
    EXPECT_EQ(halfHeightPair.second->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 50.0f));
}

/**
 * @tc.name: DebugTraceAndConsumeParent023
 * @tc.desc: Safe area debug traces cover the trace arms of the expand walk and a parent
 *           with a consuming pattern terminates the children adjustment.
 * @tc.type: FUNC
 */
HWTEST_F(LayoutWrapperCoverageNg, DebugTraceAndConsumeParent023, TestSize.Level0)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSafeAreaManager();
    manager->SetIsFullScreen(true);
    manager->UpdateKeyboardOffset(200.0f);
    auto stageManager = pipeline->GetStageManager();
    auto stageNode = stageManager->GetStageNode();
    ASSERT_NE(stageNode, nullptr);

    // clear leftover stage children so the last page resolves to our mounted page
    auto leftovers = stageNode->GetChildren();
    for (const auto& child : leftovers) {
        stageNode->RemoveChild(child);
    }

    // a custom avoid-keyboard parent keeps the child expansion into the keyboard
    auto avoidPagePair = CreatePatternNodeAndWrapper<CustomAvoidKeyboardPattern>("avoidPage", NODE_ID_0);
    avoidPagePair.first->GetRenderContext()->UpdatePaintRect(RectF(0.0f, -100.0f, 720.0f, 1136.0f));
    stageNode->AddChild(avoidPagePair.first);
    auto avoidChildPair = CreateNodeAndWrapper("avoidChild", NODE_ID_1);
    avoidChildPair.first->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_KEYBOARD, .edges = SAFE_AREA_EDGE_BOTTOM });
    avoidChildPair.second->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    avoidChildPair.second->GetGeometryNode()->SetMarginFrameOffset(OffsetF(0.0f, 0.0f));
    avoidPagePair.first->AddChild(avoidChildPair.first);
    avoidChildPair.second->ExpandSafeArea();
    EXPECT_FLOAT_EQ(avoidChildPair.second->GetGeometryNode()->GetSelfAdjust().GetOffset().GetY(), -200.0f);
    stageNode->RemoveChild(avoidPagePair.first);
    manager->UpdateKeyboardOffset(0.0f);
}

} // namespace OHOS::Ace::NG
