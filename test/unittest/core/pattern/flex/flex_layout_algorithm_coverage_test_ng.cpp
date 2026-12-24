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

#include "flex_new_test_common.h"

#include "base/utils/system_properties.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/pattern/blank/blank_model_ng.h"
#include "core/components_ng/pattern/container_reader/container_reader_model_ng.h"
#include "core/components_ng/pattern/flex/flex_layout_property.h"
#include "core/components_ng/property/safe_area_inset_property.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

namespace OHOS::Ace::NG {
using namespace testing;
using namespace testing::ext;

namespace {
constexpr int32_t API_VERSION_26 = 26;
constexpr int32_t MIN_PLATFORM_VERSION_TEN_PLUS = 12; // >= VERSION_TEN for blank/main-axis paths

void SetApiTargetVersion26()
{
    PipelineContext::GetCurrentContext()->SetApiTargetVersion(API_VERSION_26);
    MockContainer::Current()->SetApiTargetVersion(API_VERSION_26);
}

struct ApiVersionGuard {
    int32_t oldTargetVersion_ = PipelineContext::GetCurrentContext()->GetApiTargetVersion();
    int32_t oldContainerVersion_ = MockContainer::Current()->GetApiTargetVersion();
    int32_t oldMinPlatformVersion_ = PipelineContext::GetCurrentContext()->GetMinPlatformVersion();
    ~ApiVersionGuard()
    {
        PipelineContext::GetCurrentContext()->SetApiTargetVersion(oldTargetVersion_);
        MockContainer::Current()->SetApiTargetVersion(oldContainerVersion_);
        PipelineContext::GetCurrentContext()->SetMinPlatformVersion(oldMinPlatformVersion_);
    }
};

struct DebugBoundaryGuard {
    bool oldValue_ = SystemProperties::GetDebugBoundaryEnabled();
    ~DebugBoundaryGuard()
    {
        SystemProperties::SetDebugBoundaryEnabled(oldValue_);
    }
};

void AttachToContext(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_VOID(node);
    auto context = PipelineContext::GetCurrentContext();
    node->AttachContext(AceType::RawPtr(context), true);
}

void SetWrapContentPolicy()
{
    ViewAbstractModelNG parentViewModel;
    parentViewModel.UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, true);
    parentViewModel.UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, false);
}

void SetChildMatchParent(bool isWidth)
{
    ViewAbstractModelNG viewModel;
    viewModel.UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, isWidth);
}

void SetChildFixPolicy(bool isWidth)
{
    ViewAbstractModelNG viewModel;
    viewModel.UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, isWidth);
}

RefPtr<FrameNode> CreateBlankChild(const std::function<void()>& callback = nullptr)
{
    BlankModelNG model;
    model.Create();
    if (callback) {
        callback();
    }
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ViewStackProcessor::GetInstance()->Pop();
    return AceType::DynamicCast<FrameNode>(element);
}

RefPtr<FrameNode> CreateContainerReaderChild(const std::function<void()>& callback = nullptr)
{
    ContainerReaderModelNG model;
    model.Create();
    if (callback) {
        callback();
    }
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ViewStackProcessor::GetInstance()->Pop();
    return AceType::DynamicCast<FrameNode>(element);
}

PaddingProperty MakePadding(float left, float top, float right, float bottom)
{
    PaddingProperty padding;
    padding.left = CalcLength(left);
    padding.top = CalcLength(top);
    padding.right = CalcLength(right);
    padding.bottom = CalcLength(bottom);
    return padding;
}
} // namespace

/**
 * @tc.name: FlexSystemPropertiesDefault001
 * @tc.desc: Pin the default value of the switches used by flex module.
 *           Usage: pattern/flex/flex_layout_algorithm.cpp:1615 GetDebugBoundaryEnabled
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexSystemPropertiesDefault001, TestSize.Level1)
{
    EXPECT_FALSE(SystemProperties::GetDebugBoundaryEnabled());
    EXPECT_FALSE(SystemProperties::GetGestureDebugBoundaryEnabled());
}

/**
 * @tc.name: FlexAlgoCoverage_MatchParentFlow_API26
 * @tc.desc: Row with wrap_content size, contains fixed / main-axis / cross-axis / bidirectional
 *           match_parent children and an expand-constraint child. Drives the
 *           MeasureMatchParentChildren / HandleExpandAndNonCrossMatchChildren / bidirectional
 *           measure flow which requires api target version >= 26.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_MatchParentFlow_API26, TestSize.Level1)
{
    ApiVersionGuard apiGuard;
    SetApiTargetVersion26();
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        SetWrapContentPolicy();
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            SetChildMatchParent(true);
            ViewAbstract::SetHeight(CalcLength(60.0f));
        });
        auto text3 = CreateFlexRow([this](FlexModelNG m) {
            SetChildMatchParent(false);
            ViewAbstract::SetWidth(CalcLength(70.0f));
        });
        auto text4 = CreateFlexRow([this](FlexModelNG m) {
            SetChildMatchParent(true);
            SetChildMatchParent(false);
        });
        // expand-constraint child: cross-axis match + ignore layout safe area with vertical edges
        auto text5 = CreateFlexRow([this](FlexModelNG m) {
            SetChildMatchParent(false);
            IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM,
                .edges = LAYOUT_SAFE_AREA_EDGE_TOP | LAYOUT_SAFE_AREA_EDGE_BOTTOM };
            ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()
                ->UpdateIgnoreLayoutSafeAreaOpts(opts);
        });
    });
    ASSERT_NE(frameNode, nullptr);
    AttachToContext(frameNode);
    CreateLayoutTask(frameNode);
    // fixed child keeps its own size; match-parent children are laid out without crash
    auto firstGeo = GetChildFrameNode(frameNode, 0)->GetGeometryNode();
    ASSERT_NE(firstGeo, nullptr);
    EXPECT_EQ(firstGeo->GetFrameSize(), SizeF(100.0f, 50.0f));
}

/**
 * @tc.name: FlexAlgoCoverage_MatchParent_MainAxisOnly_Wrap
 * @tc.desc: Row with wrap_content main axis and width-match-parent children, main axis is
 *           corrected by cross-axis match children so MeasureMainAxisMatchChildren runs.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_MatchParent_MainAxisOnly_Wrap, TestSize.Level1)
{
    ApiVersionGuard apiGuard;
    SetApiTargetVersion26();
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        SetWrapContentPolicy();
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            SetChildMatchParent(true);
            ViewAbstract::SetHeight(CalcLength(60.0f));
        });
        auto text3 = CreateFlexRow([this](FlexModelNG m) {
            SetChildMatchParent(true);
            SetChildMatchParent(false);
        });
    });
    ASSERT_NE(frameNode, nullptr);
    AttachToContext(frameNode);
    CreateLayoutTask(frameNode);
    EXPECT_GT(frameNode->GetGeometryNode()->GetFrameSize().Width(), 0.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_MatchParent_CrossAxisContainerReader
 * @tc.desc: Row with wrap_content size and cross-axis match children including a
 *           ContainerReader, drives MeasureCrossAxisMatchChildrenAndCorrect and
 *           MeasureContainerReaderCrossAxisMatchParent (with and without user defined size).
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_MatchParent_CrossAxisContainerReader, TestSize.Level1)
{
    ApiVersionGuard apiGuard;
    SetApiTargetVersion26();
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        SetWrapContentPolicy();
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            SetChildMatchParent(false);
            ViewAbstract::SetWidth(CalcLength(70.0f));
        });
        auto reader1 = CreateContainerReaderChild([this]() { SetChildMatchParent(false); });
        auto reader2 = CreateContainerReaderChild([this]() {
            SetChildMatchParent(false);
            ViewAbstract::SetWidth(CalcLength(80.0f));
        });
    });
    ASSERT_NE(frameNode, nullptr);
    AttachToContext(frameNode);
    CreateLayoutTask(frameNode);
    EXPECT_GT(frameNode->GetGeometryNode()->GetFrameSize().Height(), 0.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_ContainerReader_InWeightMode
 * @tc.desc: Flex row with a weighted ContainerReader child (with and without user defined main
 *           axis size) and a weighted normal child, drives MeasureContainerReaderNodesInWeight.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_ContainerReader_InWeightMode, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto reader1 = CreateContainerReaderChild();
        reader1->GetLayoutProperty()->UpdateLayoutWeight(1);
        auto reader2 = CreateContainerReaderChild([this]() { ViewAbstract::SetWidth(CalcLength(60.0f)); });
        reader2->GetLayoutProperty()->UpdateLayoutWeight(1);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // weighted readers share the remaining main axis space (200px in total), the user defined
    // width on the second reader is preserved in its calc constraint
    auto reader1Geo = GetChildFrameNode(frameNode, 1)->GetGeometryNode();
    auto reader2Geo = GetChildFrameNode(frameNode, 2)->GetGeometryNode();
    EXPECT_NEAR(reader1Geo->GetFrameSize().Width(), 100.0f, 0.5f);
    EXPECT_NEAR(reader2Geo->GetFrameSize().Width(), 100.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_ContainerReader_InPriorityMode
 * @tc.desc: Flex row with displayIndex children and a ContainerReader with flex grow, drives
 *           MeasureInPriorityMode and MeasureContainerReaderNodesInPriority.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_ContainerReader_InPriorityMode, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text1->GetLayoutProperty()->UpdateDisplayIndex(1);
        auto reader1 = CreateContainerReaderChild();
        reader1->GetLayoutProperty()->UpdateDisplayIndex(2);
        reader1->GetLayoutProperty()->UpdateFlexGrow(1.0f);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    EXPECT_GT(GetChildFrameNode(frameNode, 1)->GetGeometryNode()->GetFrameSize().Width(), 0.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_ContainerReader_PriorityOverflow
 * @tc.desc: Flex row too small for its display priority groups, the lower priority group is
 *           popped out of display, drives PopOutOfDispayMagicNodesInPriorityMode with flex
 *           grow compensation and the out-of-display apply-constraint path.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_ContainerReader_PriorityOverflow, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text1->GetLayoutProperty()->UpdateDisplayIndex(1);
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text2->GetLayoutProperty()->UpdateDisplayIndex(1);
        text2->GetLayoutProperty()->UpdateFlexGrow(1.0f);
        auto reader1 = CreateContainerReaderChild();
        reader1->GetLayoutProperty()->UpdateDisplayIndex(2);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // priority 2 group (reader) is laid out, priority 1 group is deactivated
    EXPECT_TRUE(IsExistAndInActive(frameNode, 0));
    EXPECT_TRUE(IsExistAndInActive(frameNode, 1));
}

/**
 * @tc.name: FlexAlgoCoverage_ContainerReader_InGrowShrink
 * @tc.desc: Flex row with overflow caused by a normal child and a ContainerReader with flex
 *           basis, drives MeasureContainerReaderNodesInGrowShrink and
 *           UpdateChildLayoutConstrainByFlexBasis horizontal branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_ContainerReader_InGrowShrink, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(600.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto reader1 = CreateContainerReaderChild();
        reader1->GetLayoutProperty()->UpdateFlexBasis(Dimension(80.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // reader keeps flex basis main axis size
    EXPECT_NEAR(GetChildFrameNode(frameNode, 0)->GetGeometryNode()->GetFrameSize().Width(), 80.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_FlexBasis_ColumnVariants
 * @tc.desc: Flex column with flex basis variants (auto unit / valid value / value smaller than
 *           user defined size), drives UpdateChildLayoutConstrainByFlexBasis vertical branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_FlexBasis_ColumnVariants, TestSize.Level1)
{
    ApiVersionGuard apiGuard;
    PipelineContext::GetCurrentContext()->SetMinPlatformVersion(MIN_PLATFORM_VERSION_TEN_PLUS);
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(500.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetHeight(CalcLength(60.0f));
            ViewAbstract::SetWidth(CalcLength(50.0f));
        });
        text1->GetLayoutProperty()->UpdateFlexBasis(Dimension(0.0f, DimensionUnit::AUTO));
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetHeight(CalcLength(60.0f));
            ViewAbstract::SetWidth(CalcLength(50.0f));
        });
        text2->GetLayoutProperty()->UpdateFlexBasis(Dimension(100.0f));
        auto blank1 = CreateBlankChild([this]() {
            ViewAbstract::SetHeight(CalcLength(80.0f));
            ViewAbstract::SetWidth(CalcLength(40.0f));
        });
        blank1->GetLayoutProperty()->UpdateFlexBasis(Dimension(50.0f));
        blank1->GetLayoutProperty()->UpdateDisplayIndex(2);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // flex basis overrides user defined ideal size on main axis
    EXPECT_NEAR(GetChildFrameNode(frameNode, 1)->GetGeometryNode()->GetFrameSize().Height(), 100.0f, 0.5f);
    // blank with self ideal height (80) larger than flex basis (50) keeps its own height
    EXPECT_NEAR(GetChildFrameNode(frameNode, 2)->GetGeometryNode()->GetFrameSize().Height(), 80.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_Blank_InFlex_OverflowClamp
 * @tc.desc: Flex container with an overflowing child and blank children: blank with min size
 *           (clamped by CheckBlankAndKeepMin) and illegal blank (fix layout policy, collapsed
 *           to zero), drives HandleBlankFirstTimeMeasure non-adaptive path,
 *           CheckBlankIllegality and blank second measure branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_Blank_InFlex_OverflowClamp, TestSize.Level1)
{
    ApiVersionGuard apiGuard;
    PipelineContext::GetCurrentContext()->SetMinPlatformVersion(MIN_PLATFORM_VERSION_TEN_PLUS);
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(280.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto blank1 = CreateBlankChild([this]() {
            BlankModelNG().SetBlankMin(Dimension(150.0f));
            ViewAbstract::SetWidth(CalcLength(60.0f));
            ViewAbstract::SetHeight(CalcLength(20.0f));
        });
        auto blank2 = CreateBlankChild([this]() { SetChildFixPolicy(true); });
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // blank with min size 150 is clamped back to its minimum after shrink
    EXPECT_NEAR(GetChildFrameNode(frameNode, 1)->GetGeometryNode()->GetFrameSize().Width(), 150.0f, 0.5f);
    // illegal blank (fix layout policy) collapses to zero on main axis
    EXPECT_EQ(GetChildFrameNode(frameNode, 2)->GetGeometryNode()->GetFrameSize().Width(), 0.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_Blank_InFlex_FitContainer
 * @tc.desc: Flex container with enough remaining space and a blank child with user defined
 *           size, drives the NearZero flex size branch of SecondaryMeasureByProperty for
 *           blank and the calc constraint path of HandleBlankFirstTimeMeasure.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_Blank_InFlex_FitContainer, TestSize.Level1)
{
    ApiVersionGuard apiGuard;
    PipelineContext::GetCurrentContext()->SetMinPlatformVersion(MIN_PLATFORM_VERSION_TEN_PLUS);
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto blank1 = CreateBlankChild([this]() {
            ViewAbstract::SetWidth(CalcLength(5.0f));
            ViewAbstract::SetHeight(CalcLength(20.0f));
        });
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // blank without grow keeps its own size when no remaining space is distributed
    EXPECT_NEAR(GetChildFrameNode(frameNode, 1)->GetGeometryNode()->GetFrameSize().Width(), 5.0f, 0.5f);
    EXPECT_NEAR(GetChildFrameNode(frameNode, 1)->GetGeometryNode()->GetFrameSize().Height(), 20.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_Blank_InRow_Adaptive
 * @tc.desc: Row (linear layout feature) with blank child, drives the self adaptive branch of
 *           HandleBlankFirstTimeMeasure with calc constraint sizes.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_Blank_InRow_Adaptive, TestSize.Level1)
{
    ApiVersionGuard apiGuard;
    PipelineContext::GetCurrentContext()->SetMinPlatformVersion(MIN_PLATFORM_VERSION_TEN_PLUS);
    auto frameNode = CreateRow([this](RowModelNG model) {
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateText(u"A", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto blank1 = CreateBlankChild([this]() {
            BlankModelNG().SetBlankMin(Dimension(20.0f));
            ViewAbstract::SetHeight(CalcLength(30.0f));
        });
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // blank is laid out in the row through the adaptive first measure path
    auto blankGeo = GetChildFrameNode(frameNode, 1)->GetGeometryNode();
    ASSERT_NE(blankGeo, nullptr);
    EXPECT_GE(blankGeo->GetFrameSize().Width(), 0.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_WeightMode_Distribute
 * @tc.desc: Flex row with an unweighted child and a weighted child in separate priority
 *           groups, drives SecondMeasureInWeightMode distribution loop and the weighted
 *           final measure with layout weight.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_WeightMode_Distribute, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text1->GetLayoutProperty()->UpdateDisplayIndex(1);
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text2->GetLayoutProperty()->UpdateLayoutWeight(1);
        text2->GetLayoutProperty()->UpdateDisplayIndex(2);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // weighted child gets all the remaining main axis space
    EXPECT_NEAR(GetChildFrameNode(frameNode, 1)->GetGeometryNode()->GetFrameSize().Width(), 200.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_WeightMode_FirstMeasureOverflow
 * @tc.desc: Flex row whose unweighted high priority children overflow the main axis, drives
 *           the out-of-display path of FirstMeasureInWeightMode and inactive skip of
 *           FinalMeasureInWeightMode.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_WeightMode_FirstMeasureOverflow, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text1->GetLayoutProperty()->UpdateDisplayIndex(2);
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text2->GetLayoutProperty()->UpdateDisplayIndex(2);
        auto text3 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text3->GetLayoutProperty()->UpdateLayoutWeight(1);
        text3->GetLayoutProperty()->UpdateDisplayIndex(1);
        auto text4 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(50.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text4->GetLayoutProperty()->UpdateDisplayIndex(0);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // the overflowed priority-2 group is deactivated and lower priority groups follow
    EXPECT_TRUE(IsExistAndInActive(frameNode, 0));
    EXPECT_TRUE(IsExistAndInActive(frameNode, 1));
    EXPECT_TRUE(IsExistAndInActive(frameNode, 2));
    EXPECT_TRUE(IsExistAndInActive(frameNode, 3));
}

/**
 * @tc.name: FlexAlgoCoverage_SecondaryMeasure_ShrinkDeactivate
 * @tc.desc: Flex row with children shrunk below zero, drives the deactivation branch of
 *           SecondaryMeasureByProperty and the re-measure loop with inactive children.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_SecondaryMeasure_ShrinkDeactivate, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text1->GetLayoutProperty()->UpdateFlexShrink(5.0f);
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text2->GetLayoutProperty()->UpdateFlexShrink(1.0f);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // heavy shrink child is deactivated, the other child fits the remaining space
    EXPECT_TRUE(IsExistAndInActive(frameNode, 0));
    EXPECT_NEAR(GetChildFrameNode(frameNode, 1)->GetGeometryNode()->GetFrameSize().Width(), 100.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_SecondaryMeasure_StretchKeepMin
 * @tc.desc: Flex row with self ideal cross size and padding, children with alignSelf stretch
 *           and minimum main axis size, drives the cross axis re-measure, IsKeepMinSize and
 *           selfIdealCrossAxisSize branches of SecondaryMeasureByProperty.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_SecondaryMeasure_StretchKeepMin, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        ViewAbstract::SetPadding(MakePadding(10.0f, 20.0f, 10.0f, 30.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(150.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            SetChildFixPolicy(true);
        });
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(30.0f));
        });
        text2->GetLayoutProperty()->UpdateAlignSelf(FlexAlign::STRETCH);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // fix-policy child keeps its ideal main axis size (IsKeepMinSize branch)
    auto firstSize = GetChildFrameNode(frameNode, 0)->GetGeometryNode()->GetFrameSize();
    EXPECT_NEAR(firstSize.Width(), 150.0f, 0.5f);
    // stretch child stretches to content height (100 - 20 - 30)
    auto secondSize = GetChildFrameNode(frameNode, 1)->GetGeometryNode()->GetFrameSize();
    EXPECT_NEAR(secondSize.Height(), 50.0f, 0.5f);
    EXPECT_NEAR(secondSize.Width(), 130.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_Layout_SpaceAligns
 * @tc.desc: Flex row with SPACE_AROUND / SPACE_EVENLY / SPACE_BETWEEN (single and multiple
 *           children) / FLEX_END / CENTER alignments, drives all CalculateSpace branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_Layout_SpaceAligns, TestSize.Level1)
{
    auto aroundNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetMainAxisAlign(FlexAlign::SPACE_AROUND);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        for (int32_t i = 0; i < 2; i++) {
            CreateFlexRow([this](FlexModelNG m) {
                ViewAbstract::SetWidth(CalcLength(100.0f));
                ViewAbstract::SetHeight(CalcLength(50.0f));
            });
        }
    });
    ASSERT_NE(aroundNode, nullptr);
    CreateLayoutTask(aroundNode);
    auto aroundOffset = GetChildFrameNode(aroundNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(aroundOffset.GetX(), 25.0f, 0.5f);

    auto evenlyNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetMainAxisAlign(FlexAlign::SPACE_EVENLY);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        for (int32_t i = 0; i < 2; i++) {
            CreateFlexRow([this](FlexModelNG m) {
                ViewAbstract::SetWidth(CalcLength(100.0f));
                ViewAbstract::SetHeight(CalcLength(50.0f));
            });
        }
    });
    ASSERT_NE(evenlyNode, nullptr);
    CreateLayoutTask(evenlyNode);
    auto evenlyOffset = GetChildFrameNode(evenlyNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(evenlyOffset.GetX(), 100.0f / 3.0f, 0.5f);

    auto betweenNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetMainAxisAlign(FlexAlign::SPACE_BETWEEN);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(betweenNode, nullptr);
    CreateLayoutTask(betweenNode);
    auto betweenOffset = GetChildFrameNode(betweenNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(betweenOffset.GetX(), 0.0f, 0.5f);

    auto endNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetMainAxisAlign(FlexAlign::FLEX_END);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(endNode, nullptr);
    CreateLayoutTask(endNode);
    auto endOffset = GetChildFrameNode(endNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(endOffset.GetX(), 200.0f, 0.5f);

    auto centerNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetMainAxisAlign(FlexAlign::CENTER);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(centerNode, nullptr);
    CreateLayoutTask(centerNode);
    auto centerOffset = GetChildFrameNode(centerNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(centerOffset.GetX(), 100.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_Layout_SelfAlignCross
 * @tc.desc: Flex row with BASELINE cross axis align and children using alignSelf FLEX_END /
 *           CENTER / STRETCH / BASELINE, drives CheckBaselineProperties and all SetCrossPos
 *           branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_Layout_SelfAlignCross, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetCrossAxisAlign(FlexAlign::BASELINE);
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateText(u"AB", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto text2 = CreateText(u"CD", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(30.0f));
        });
        text2->GetLayoutProperty()->UpdateAlignSelf(FlexAlign::FLEX_END);
        auto text3 = CreateText(u"EF", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(30.0f));
        });
        text3->GetLayoutProperty()->UpdateAlignSelf(FlexAlign::CENTER);
        auto text4 = CreateText(u"GH", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(30.0f));
        });
        text4->GetLayoutProperty()->UpdateAlignSelf(FlexAlign::STRETCH);
        auto text5 = CreateText(u"IJ", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(30.0f));
        });
        text5->GetLayoutProperty()->UpdateAlignSelf(FlexAlign::BASELINE);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // alignSelf FLEX_END child is not higher than the CENTER child
    auto secondOffset = GetChildFrameNode(frameNode, 1)->GetGeometryNode()->GetFrameOffset();
    auto thirdOffset = GetChildFrameNode(frameNode, 2)->GetGeometryNode()->GetFrameOffset();
    EXPECT_GE(secondOffset.GetY(), thirdOffset.GetY());
    EXPECT_GE(thirdOffset.GetY(), 0.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_Layout_ReverseAndRtl
 * @tc.desc: Flex row with RTL text direction, ROW_REVERSE / COLUMN_REVERSE directions and the
 *           isReverse layout attribute, drives ReverseFlexDirection, IsStartTopLeft reverse
 *           branches and reverse child placement.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_Layout_ReverseAndRtl, TestSize.Level1)
{
    auto rtlNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetLayoutDirection(TextDirection::RTL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(rtlNode, nullptr);
    CreateLayoutTask(rtlNode);
    // first child starts from the right edge in RTL row
    auto rtlOffset = GetChildFrameNode(rtlNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(rtlOffset.GetX(), 200.0f, 0.5f);

    auto reverseNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW_REVERSE);
        ViewAbstract::SetLayoutDirection(TextDirection::RTL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(reverseNode, nullptr);
    CreateLayoutTask(reverseNode);
    // ROW_REVERSE with RTL starts from the left edge again
    auto reverseOffset = GetChildFrameNode(reverseNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(reverseOffset.GetX(), 0.0f, 0.5f);

    auto columnReverseNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN_REVERSE);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(200.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(columnReverseNode, nullptr);
    CreateLayoutTask(columnReverseNode);
    // COLUMN_REVERSE starts from the bottom edge
    auto columnReverseOffset = GetChildFrameNode(columnReverseNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(columnReverseOffset.GetY(), 150.0f, 0.5f);

    auto attrReverseNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(200.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(attrReverseNode, nullptr);
    attrReverseNode->GetLayoutProperty<FlexLayoutProperty>()->UpdateIsReverse(true);
    CreateLayoutTask(attrReverseNode);
    // isReverse attribute flips COLUMN to COLUMN_REVERSE
    auto attrReverseOffset = GetChildFrameNode(attrReverseNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(attrReverseOffset.GetY(), 150.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_Layout_OutOfLayoutAndGone
 * @tc.desc: Flex row with a positioned (out of layout) child, a visibility gone child with
 *           display priority and normal children, drives out-of-layout measure/layout paths
 *           and IsVisibleGone branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_Layout_OutOfLayoutAndGone, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            ViewAbstract::SetPosition(Dimension(10.0f), Dimension(20.0f), nullptr, nullptr);
        });
        auto text3 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        text3->GetLayoutProperty()->UpdateDisplayIndex(2);
        text3->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        auto text4 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // out-of-layout child is laid out independently of the flex flow
    auto secondGeo = GetChildFrameNode(frameNode, 1)->GetGeometryNode();
    ASSERT_NE(secondGeo, nullptr);
    EXPECT_GE(secondGeo->GetFrameOffset().GetX(), 0.0f);
    // normal children are laid out ignoring the gone and out-of-layout children
    auto firstOffset = GetChildFrameNode(frameNode, 0)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(firstOffset.GetX(), 0.0f, 0.5f);
    auto fourthOffset = GetChildFrameNode(frameNode, 3)->GetGeometryNode()->GetFrameOffset();
    EXPECT_NEAR(fourthOffset.GetX(), 100.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_Layout_OverflowDebugBoundary
 * @tc.desc: Flex and Row containers with overflowing children while the debug boundary switch
 *           is on, drives the overflow warning and content overflow logging branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_Layout_OverflowDebugBoundary, TestSize.Level1)
{
    DebugBoundaryGuard debugGuard;
    SystemProperties::SetDebugBoundaryEnabled(true);
    auto flexNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(200.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(150.0f));
            ViewAbstract::SetHeight(CalcLength(60.0f));
        });
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(150.0f));
            ViewAbstract::SetHeight(CalcLength(60.0f));
        });
    });
    ASSERT_NE(flexNode, nullptr);
    CreateLayoutTask(flexNode);

    auto rowNode = CreateRow([this](RowModelNG model) {
        ViewAbstract::SetWidth(CalcLength(200.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateText(u"A", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(150.0f));
            ViewAbstract::SetHeight(CalcLength(60.0f));
        });
        CreateText(u"B", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(150.0f));
            ViewAbstract::SetHeight(CalcLength(60.0f));
        });
    });
    ASSERT_NE(rowNode, nullptr);
    CreateLayoutTask(rowNode);
    SUCCEED();
}

/**
 * @tc.name: FlexAlgoCoverage_SetInitMainAxisSize_LinearMinSize
 * @tc.desc: Row / Column with minimum main axis size and negative margins, drives the linear
 *           feature min size branches and margin-on-main-axis-negative branch of
 *           SetInitMainAxisSize.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_SetInitMainAxisSize_LinearMinSize, TestSize.Level1)
{
    auto rowNode = CreateRow([this](RowModelNG model) {
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetMinWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateText(u"A", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(rowNode, nullptr);
    CreateLayoutTask(rowNode);
    // linear row main axis size honors min width
    EXPECT_NEAR(rowNode->GetGeometryNode()->GetFrameSize().Width(), 300.0f, 0.5f);

    auto columnNode = CreateColumn([this](ColumnModelNG model) {
        ViewAbstract::SetHeight(CalcLength(100.0f));
        ViewAbstract::SetMinHeight(CalcLength(400.0f));
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetMargin(PaddingProperty { .top = CalcLength(-5.0f), .bottom = CalcLength(-5.0f) });
        CreateText(u"B", [](TextModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(columnNode, nullptr);
    CreateLayoutTask(columnNode);
    // column with negative main axis margin falls back to max size, still clamped by min height
    EXPECT_NEAR(columnNode->GetGeometryNode()->GetFrameSize().Height(), 400.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_CheckMainAxisSizeAuto
 * @tc.desc: Flex row with auto width and wrap content policy, drives CheckMainAxisSizeAuto
 *           branches and CalcSizeHelper vertical branch via a column variant.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_CheckMainAxisSizeAuto, TestSize.Level1)
{
    auto autoNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(Dimension(0.0f, DimensionUnit::AUTO)));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(120.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(autoNode, nullptr);
    CreateLayoutTask(autoNode);
    // auto main axis size equals allocated children size
    EXPECT_NEAR(autoNode->GetGeometryNode()->GetFrameSize().Width(), 220.0f, 0.5f);

    auto wrapColumnNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        SetWrapContentPolicy();
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(wrapColumnNode, nullptr);
    CreateLayoutTask(wrapColumnNode);
    EXPECT_NEAR(wrapColumnNode->GetGeometryNode()->GetFrameSize().Height(), 50.0f, 0.5f);
}

/**
 * @tc.name: FlexAlgoCoverage_SetFinalRealSize_FixPolicy
 * @tc.desc: Flex row/column with FIX_AT_IDEAL_SIZE layout policies, drives the fix-ideal-size
 *           branches of SetFinalRealSize on both directions.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_SetFinalRealSize_FixPolicy, TestSize.Level1)
{
    auto rowNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        SetChildFixPolicy(true);
        SetChildFixPolicy(false);
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(rowNode, nullptr);
    CreateLayoutTask(rowNode);
    EXPECT_GT(rowNode->GetGeometryNode()->GetFrameSize().Width(), 0.0f);

    auto columnNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        SetChildFixPolicy(true);
        SetChildFixPolicy(false);
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(columnNode, nullptr);
    CreateLayoutTask(columnNode);
    EXPECT_GT(columnNode->GetGeometryNode()->GetFrameSize().Height(), 0.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_IgnoreLayoutSafeArea_Child
 * @tc.desc: Flex row/column with children holding ignore layout safe area options, drives
 *           UpdateChildPositionWidthIgnoreLayoutSafeArea, CalcMainExpand and
 *           CheckReCalcMainExpand branches on both directions with different alignments.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_IgnoreLayoutSafeArea_Child, TestSize.Level1)
{
    auto rowNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM,
                .edges = LAYOUT_SAFE_AREA_EDGE_ALL };
            ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()
                ->UpdateIgnoreLayoutSafeAreaOpts(opts);
        });
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM,
                .edges = LAYOUT_SAFE_AREA_EDGE_ALL };
            ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()
                ->UpdateIgnoreLayoutSafeAreaOpts(opts);
        });
        text2->GetLayoutProperty()->UpdateAlignSelf(FlexAlign::BASELINE);
    });
    ASSERT_NE(rowNode, nullptr);
    CreateLayoutTask(rowNode);

    auto endNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetMainAxisAlign(FlexAlign::FLEX_END);
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM,
                .edges = LAYOUT_SAFE_AREA_EDGE_ALL };
            ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()
                ->UpdateIgnoreLayoutSafeAreaOpts(opts);
        });
    });
    ASSERT_NE(endNode, nullptr);
    CreateLayoutTask(endNode);

    auto baselineNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetCrossAxisAlign(FlexAlign::BASELINE);
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM,
                .edges = LAYOUT_SAFE_AREA_EDGE_ALL };
            ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()
                ->UpdateIgnoreLayoutSafeAreaOpts(opts);
        });
    });
    ASSERT_NE(baselineNode, nullptr);
    CreateLayoutTask(baselineNode);

    auto columnNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(200.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM,
                .edges = LAYOUT_SAFE_AREA_EDGE_ALL };
            ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()
                ->UpdateIgnoreLayoutSafeAreaOpts(opts);
        });
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM,
                .edges = LAYOUT_SAFE_AREA_EDGE_ALL };
            ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()
                ->UpdateIgnoreLayoutSafeAreaOpts(opts);
        });
        text2->GetLayoutProperty()->UpdateAlignSelf(FlexAlign::BASELINE);
    });
    ASSERT_NE(columnNode, nullptr);
    CreateLayoutTask(columnNode);
    SUCCEED();
}

/**
 * @tc.name: FlexAlgoCoverage_MeasureAdaptive_ExpandConstraintChild
 * @tc.desc: Flex row (api target version below 26) with a cross-axis match parent child that
 *           needs expand constraint, drives the ignore-layout-safe-area bundle path of
 *           MeasureAdaptiveLayoutChildren.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_MeasureAdaptive_ExpandConstraintChild, TestSize.Level1)
{
    ApiVersionGuard apiGuard;
    // keep api target version below 26 to take the adaptive branch
    PipelineContext::GetCurrentContext()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto text1 = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        auto text2 = CreateFlexRow([this](FlexModelNG m) {
            SetChildMatchParent(false);
            ViewAbstract::SetWidth(CalcLength(70.0f));
            IgnoreLayoutSafeAreaOpts opts { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM,
                .edges = LAYOUT_SAFE_AREA_EDGE_TOP | LAYOUT_SAFE_AREA_EDGE_BOTTOM };
            ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()
                ->UpdateIgnoreLayoutSafeAreaOpts(opts);
        });
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // expand-constraint child is collected into the ignore layout safe area bundle
    auto secondChild = GetChildFrameNode(frameNode, 1);
    ASSERT_NE(secondChild, nullptr);
    ASSERT_NE(secondChild->GetGeometryNode(), nullptr);
}

/**
 * @tc.name: FlexAlgoCoverage_Layout_WithoutMeasure
 * @tc.desc: Layout a flex wrapper without measuring it first, drives the
 *           RESTORE_MEASURE_RESULT branch of ApplyPatternOperation in Layout.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_Layout_WithoutMeasure, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(frameNode, nullptr);
    frameNode->SetActive();
    frameNode->SetLayoutDirtyMarked(true);
    auto wrapper = frameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(wrapper, nullptr);
    wrapper->Layout();
    SUCCEED();
}

/**
 * @tc.name: FlexAlgoCoverage_FlexBasisAutoInvalidBlank
 * @tc.desc: Flex basis with AUTO / invalid values hits the early return of
 *           UpdateChildLayoutConstrainByFlexBasis, and blank children keep their ideal
 *           main axis size when it exceeds the basis in both directions.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_FlexBasisAutoInvalidBlank, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto childAuto = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(120.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetFlexBasis(AceType::RawPtr(childAuto), Dimension(1.0, DimensionUnit::AUTO));
        auto childZero = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(120.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        // zero basis is not a valid dimension: same early return arm
        ViewAbstract::SetFlexBasis(AceType::RawPtr(childZero), Dimension(0.0, DimensionUnit::VP));
        auto childValid = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(200.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetFlexBasis(AceType::RawPtr(childValid), Dimension(80.0, DimensionUnit::VP));
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    EXPECT_EQ(frameNode->GetGeometryNode()->GetFrameSize(), SizeF(400.0f, 100.0f));
    // AUTO and invalid bases keep the child self size; valid basis overrides the main axis size
    EXPECT_EQ(GetChildFrameNode(frameNode, 0)->GetGeometryNode()->GetFrameSize(), SizeF(120.0f, 50.0f));
    EXPECT_EQ(GetChildFrameNode(frameNode, 2)->GetGeometryNode()->GetFrameSize(), SizeF(80.0f, 50.0f));

    // blank with a self ideal width larger than the basis keeps its own size (row)
    auto rowNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto blankLarge = CreateBlankChild([]() { ViewAbstract::SetWidth(CalcLength(200.0f)); });
        ViewAbstract::SetFlexBasis(AceType::RawPtr(blankLarge), Dimension(100.0, DimensionUnit::VP));
        auto blankSmall = CreateBlankChild([]() { ViewAbstract::SetWidth(CalcLength(50.0f)); });
        ViewAbstract::SetFlexBasis(AceType::RawPtr(blankSmall), Dimension(100.0, DimensionUnit::VP));
    });
    ASSERT_NE(rowNode, nullptr);
    CreateLayoutTask(rowNode);
    EXPECT_EQ(GetChildFrameNode(rowNode, 0)->GetGeometryNode()->GetFrameSize().Width(), 200.0f);
    EXPECT_EQ(GetChildFrameNode(rowNode, 1)->GetGeometryNode()->GetFrameSize().Width(), 100.0f);

    // blank with a self ideal height larger than the basis keeps its own size (column)
    auto columnNode = CreateColumn([](ColumnModelNG model) {
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(300.0f));
        auto blankLarge = CreateBlankChild([]() { ViewAbstract::SetHeight(CalcLength(200.0f)); });
        ViewAbstract::SetFlexBasis(AceType::RawPtr(blankLarge), Dimension(100.0, DimensionUnit::VP));
        auto blankSmall = CreateBlankChild([]() { ViewAbstract::SetHeight(CalcLength(50.0f)); });
        ViewAbstract::SetFlexBasis(AceType::RawPtr(blankSmall), Dimension(100.0, DimensionUnit::VP));
    });
    ASSERT_NE(columnNode, nullptr);
    CreateLayoutTask(columnNode);
    EXPECT_EQ(GetChildFrameNode(columnNode, 0)->GetGeometryNode()->GetFrameSize().Height(), 200.0f);
    EXPECT_EQ(GetChildFrameNode(columnNode, 1)->GetGeometryNode()->GetFrameSize().Height(), 100.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_DisplayPriorityGoneVariants
 * @tc.desc: Display index children with overflow drop the lowest priority group, and gone
 *           children are skipped by the magic node update and the container reader loops.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_DisplayPriorityGoneVariants, TestSize.Level1)
{
    // priority mode: overflow drops the highest display index group
    auto frameNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto childA = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetDisplayIndex(AceType::RawPtr(childA), 1);
        auto childB = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetDisplayIndex(AceType::RawPtr(childB), 1);
        ViewAbstract::SetFlexGrow(AceType::RawPtr(childB), 1.0f);
        auto childC = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetDisplayIndex(AceType::RawPtr(childC), 2);
        auto childD = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(150.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetDisplayIndex(AceType::RawPtr(childD), 1);
        // gone child joins the magic node map through the childGone branch
        auto childGone = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        childGone->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
    EXPECT_EQ(hostSize, SizeF(300.0f, 100.0f));

    // weight mode with a gone container reader child
    auto weightNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto childA = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetLayoutWeight(AceType::RawPtr(childA), 1.0f);
        auto reader = CreateContainerReaderChild([]() {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        reader->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    });
    ASSERT_NE(weightNode, nullptr);
    CreateLayoutTask(weightNode);
    EXPECT_EQ(weightNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));

    // priority mode with a gone container reader child
    auto readerNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto childA = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetDisplayIndex(AceType::RawPtr(childA), 2);
        auto reader = CreateContainerReaderChild([]() {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        reader->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    });
    ASSERT_NE(readerNode, nullptr);
    CreateLayoutTask(readerNode);
    EXPECT_EQ(readerNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));
}

/**
 * @tc.name: FlexAlgoCoverage_MatchParentApi20AndCrossVariants
 * @tc.desc: A row host with api target version twenty enters the adaptive padding branch
 *           through the version arm, and match-parent children cover the cross axis
 *           combinations of GetMatchParentFlagAlongMainAndCrossAxis.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_MatchParentApi20AndCrossVariants, TestSize.Level1)
{
    {
        ApiVersionGuard apiGuard;
        // api 20 with a ROW host tag drives the version arm of MeasureAdaptiveLayoutChildren
        PipelineContext::GetCurrentContext()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY));
        MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY));
        auto rowNode = CreateRow([this](RowModelNG model) {
            SetWrapContentPolicy();
            CreateFlexRow([this](FlexModelNG m) {
                SetChildMatchParent(false);
                ViewAbstract::SetWidth(CalcLength(100.0f));
            });
            CreateFlexRow([this](FlexModelNG m) {
                ViewAbstract::SetWidth(CalcLength(120.0f));
                ViewAbstract::SetHeight(CalcLength(40.0f));
            });
        });
        ASSERT_NE(rowNode, nullptr);
        CreateLayoutTask(rowNode);
        auto hostSize = rowNode->GetGeometryNode()->GetFrameSize();
        // wrap-content row sizes to the plain child only: match-parent children do not
        // contribute to the adaptive content size
        EXPECT_FLOAT_EQ(hostSize.Width(), 120.0f);
    }

    {
        ApiVersionGuard apiGuard;
        SetApiTargetVersion26();
        // horizontal flex: child matching the cross axis (height match)
        auto hNode = CreateFlexRow([this](FlexModelNG model) {
            model.SetDirection(FlexDirection::ROW);
            ViewAbstract::SetWidth(CalcLength(300.0f));
            ViewAbstract::SetHeight(CalcLength(100.0f));
            CreateFlexRow([this](FlexModelNG m) {
                SetChildMatchParent(false);
                ViewAbstract::SetWidth(CalcLength(100.0f));
            });
        });
        ASSERT_NE(hNode, nullptr);
        CreateLayoutTask(hNode);
        EXPECT_EQ(GetChildFrameNode(hNode, 0)->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 100.0f));

        // vertical flex: child matching the cross axis (width match)
        auto vNode = CreateColumn([this](ColumnModelNG model) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(300.0f));
            CreateFlexRow([this](FlexModelNG m) {
                SetChildMatchParent(true);
                ViewAbstract::SetHeight(CalcLength(50.0f));
            });
        });
        ASSERT_NE(vNode, nullptr);
        CreateLayoutTask(vNode);
        EXPECT_EQ(GetChildFrameNode(vNode, 0)->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 50.0f));
    }
}

/**
 * @tc.name: FlexAlgoCoverage_AlignSelfAndSecondaryVariants030
 * @tc.desc: Cross axis alignment combinations (container baseline, alignSelf baseline/auto,
 *           invalid justify) plus blank shrink second measure and linear overflow logs.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_AlignSelfAndSecondaryVariants030, TestSize.Level1)
{
    // container alignItems BASELINE drives CheckReCalcMainExpand early false
    auto baselineNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetCrossAxisAlign(FlexAlign::BASELINE);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(baselineNode, nullptr);
    CreateLayoutTask(baselineNode);
    EXPECT_EQ(GetChildFrameNode(baselineNode, 0)->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 50.0f));

    // child alignSelf BASELINE with a start-aligned container keeps the child baseline path
    auto selfBaselineNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetCrossAxisAlign(FlexAlign::FLEX_START);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto child = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetAlignSelf(AceType::RawPtr(child), FlexAlign::BASELINE);
    });
    ASSERT_NE(selfBaselineNode, nullptr);
    CreateLayoutTask(selfBaselineNode);
    EXPECT_EQ(GetChildFrameNode(selfBaselineNode, 0)->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 50.0f));

    // child alignSelf AUTO falls back to the container alignment
    auto selfAutoNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetCrossAxisAlign(FlexAlign::FLEX_END);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto child = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetAlignSelf(AceType::RawPtr(child), FlexAlign::AUTO);
        auto plainChild = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetAlignSelf(AceType::RawPtr(plainChild), static_cast<FlexAlign>(99));
    });
    ASSERT_NE(selfAutoNode, nullptr);
    CreateLayoutTask(selfAutoNode);
    EXPECT_EQ(GetChildFrameNode(selfAutoNode, 0)->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 50.0f));

    // invalid justify value falls to the default of CalculateSpace
    auto invalidJustifyNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetMainAxisAlign(static_cast<FlexAlign>(99));
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(invalidJustifyNode, nullptr);
    CreateLayoutTask(invalidJustifyNode);
    EXPECT_EQ(GetChildFrameNode(invalidJustifyNode, 0)->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 50.0f));

    // container alignItems AUTO resolves to flex start
    auto autoCrossNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetCrossAxisAlign(FlexAlign::AUTO);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(autoCrossNode, nullptr);
    CreateLayoutTask(autoCrossNode);
    EXPECT_EQ(GetChildFrameNode(autoCrossNode, 0)->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 50.0f));

    // blank without size shrinks to zero through the second measure blank branch
    auto blankShrinkNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(40.0f));
        auto overflowChild = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(120.0f));
            ViewAbstract::SetHeight(CalcLength(40.0f));
        });
        ViewAbstract::SetFlexShrink(AceType::RawPtr(overflowChild), 1.0f);
        CreateBlankChild();
    });
    ASSERT_NE(blankShrinkNode, nullptr);
    CreateLayoutTask(blankShrinkNode);
    auto blankGeo = GetChildFrameNode(blankShrinkNode, 1)->GetGeometryNode();
    ASSERT_NE(blankGeo, nullptr);
    EXPECT_FLOAT_EQ(blankGeo->GetFrameSize().Width(), 0.0f);

    // flex container overflow with debug boundary enabled logs the flex overflow warning
    {
        DebugBoundaryGuard debugGuard;
        SystemProperties::SetDebugBoundaryEnabled(true);
        auto overflowNode = CreateFlexRow([this](FlexModelNG model) {
            model.SetDirection(FlexDirection::ROW);
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            auto overflowChild = CreateFlexRow([this](FlexModelNG m) {
                ViewAbstract::SetWidth(CalcLength(200.0f));
                ViewAbstract::SetHeight(CalcLength(50.0f));
            });
            ViewAbstract::SetFlexShrink(AceType::RawPtr(overflowChild), 0.0f);
        });
        ASSERT_NE(overflowNode, nullptr);
        CreateLayoutTask(overflowNode);
        auto firstGeo = GetChildFrameNode(overflowNode, 0)->GetGeometryNode();
        ASSERT_NE(firstGeo, nullptr);
        EXPECT_EQ(firstGeo->GetFrameSize(), SizeF(200.0f, 50.0f));
    }

    // linear container overflow with debug boundary logs the row overflow warning
    {
        DebugBoundaryGuard debugGuard;
        SystemProperties::SetDebugBoundaryEnabled(true);
        auto rowNode = CreateRow([this](RowModelNG model) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
            auto overflowChild = CreateFlexRow([this](FlexModelNG m) {
                ViewAbstract::SetWidth(CalcLength(200.0f));
                ViewAbstract::SetHeight(CalcLength(50.0f));
            });
            ViewAbstract::SetFlexShrink(AceType::RawPtr(overflowChild), 0.0f);
        });
        ASSERT_NE(rowNode, nullptr);
        CreateLayoutTask(rowNode);
        auto firstGeo = GetChildFrameNode(rowNode, 0)->GetGeometryNode();
        ASSERT_NE(firstGeo, nullptr);
        EXPECT_EQ(firstGeo->GetFrameSize(), SizeF(200.0f, 50.0f));
    }
}

/**
 * @tc.name: FlexAlgoCoverage_GoneReaderBlankMinAndFix031
 * @tc.desc: Gone container reader in the grow/shrink walk, blank min size keeps the
 *           distributed size, fix-policy child keeps its min size, and a reader with a
 *           self-ideal calc width skips the user-defined overwrite.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_GoneReaderBlankMinAndFix031, TestSize.Level1)
{
    // gone reader under a grow child: IsVisibleGone skips the grow-shrink update
    auto growNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto growChild = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetFlexGrow(AceType::RawPtr(growChild), 1.0f);
        auto reader = CreateContainerReaderChild([]() {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        reader->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    });
    ASSERT_NE(growNode, nullptr);
    CreateLayoutTask(growNode);
    EXPECT_EQ(growNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));
    auto growGeo = GetChildFrameNode(growNode, 0)->GetGeometryNode();
    ASSERT_NE(growGeo, nullptr);
    // grow child stretches over the invisible reader space
    EXPECT_FLOAT_EQ(growGeo->GetFrameSize().Width(), 300.0f);

    // blank keeps its min size when the distributed size is smaller
    auto blankMinNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(120.0f));
        ViewAbstract::SetHeight(CalcLength(40.0f));
        auto fixedChild = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(40.0f));
        });
        ViewAbstract::SetFlexShrink(AceType::RawPtr(fixedChild), 0.0f);
        auto blank = CreateBlankChild();
        blank->GetLayoutProperty<BlankLayoutProperty>()->UpdateMinSize(Dimension(50.0, DimensionUnit::VP));
    });
    ASSERT_NE(blankMinNode, nullptr);
    CreateLayoutTask(blankMinNode);
    auto blankGeo = GetChildFrameNode(blankMinNode, 1)->GetGeometryNode();
    ASSERT_NE(blankGeo, nullptr);
    // remain space is 20 but the blank min size keeps 50
    EXPECT_FLOAT_EQ(blankGeo->GetFrameSize().Width(), 50.0f);

    // fix-policy child keeps its frame size as the min during shrink
    auto fixShrinkNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(50.0f));
        ViewAbstract::SetHeight(CalcLength(40.0f));
        auto fixChild = CreateFlexRow([this](FlexModelNG m) {
            SetChildFixPolicy(true);
            ViewAbstract::SetWidth(CalcLength(80.0f));
            ViewAbstract::SetHeight(CalcLength(40.0f));
        });
        ViewAbstract::SetFlexShrink(AceType::RawPtr(fixChild), 1.0f);
    });
    ASSERT_NE(fixShrinkNode, nullptr);
    CreateLayoutTask(fixShrinkNode);
    auto fixGeo = GetChildFrameNode(fixShrinkNode, 0)->GetGeometryNode();
    ASSERT_NE(fixGeo, nullptr);
    EXPECT_FLOAT_EQ(fixGeo->GetFrameSize().Width(), 80.0f);

    // linear column with a non-zero min size keeps the main axis from the constraint min
    auto columnMinNode = CreateColumn([this](ColumnModelNG model) {
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(40.0f));
        LayoutConstraintF minConstraint;
        minConstraint.minSize = SizeF(200.0f, 300.0f);
        ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()->UpdateLayoutConstraint(
            minConstraint);
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(50.0f));
            ViewAbstract::SetHeight(CalcLength(20.0f));
        });
    });
    ASSERT_NE(columnMinNode, nullptr);
    CreateLayoutTask(columnMinNode);
    EXPECT_EQ(columnMinNode->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 40.0f));

    // row with a negative margin on the main axis falls back to the max size branch
    auto negativeMarginRow = CreateRow([this](RowModelNG model) {
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        LayoutConstraintF minConstraint;
        minConstraint.minSize = SizeF(200.0f, 300.0f);
        ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()->UpdateLayoutConstraint(
            minConstraint);
        auto child = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetMargin(AceType::RawPtr(child), CalcLength(-10.0));
    });
    ASSERT_NE(negativeMarginRow, nullptr);
    CreateLayoutTask(negativeMarginRow);
    EXPECT_EQ(negativeMarginRow->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));

    // container reader with its own width: weight walk keeps the user-defined ideal size
    auto readerCalcNode = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto weightChild = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
        ViewAbstract::SetLayoutWeight(AceType::RawPtr(weightChild), 1.0f);
        CreateContainerReaderChild([]() {
            ViewAbstract::SetWidth(CalcLength(120.0f));
            ViewAbstract::SetHeight(CalcLength(50.0f));
        });
    });
    ASSERT_NE(readerCalcNode, nullptr);
    CreateLayoutTask(readerCalcNode);
    auto readerGeo = GetChildFrameNode(readerCalcNode, 1)->GetGeometryNode();
    ASSERT_NE(readerGeo, nullptr);
    EXPECT_FLOAT_EQ(readerGeo->GetFrameSize().Width(), 120.0f);
}
/**
 * @tc.name: FlexAlgoCoverage_WeightModeUserDefined033
 * @tc.desc: Weight mode children with fix layout policies keep their own min sizes and
 *           children with user-defined calc ideal widths keep the user width.
 * @tc.type: FUNC
 */
/**
 * @tc.name: FlexAlgoCoverage_WeightModeUserDefined033
 * @tc.desc: Grow children with fix layout policies keep their own min sizes, container
 *           reader children with user-defined calc ideal widths keep the user width and
 *           vertical grow children use the height fix policy arm.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_WeightModeUserDefined033, TestSize.Level1)
{
    // grow child with a fix width policy hits the width fix arm of the min size check
    auto fixNode = CreateFlexRow([this](FlexModelNG model) {
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto child = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(30.0f));
            ViewAbstract::SetHeight(CalcLength(20.0f));
        });
        ViewAbstract::SetFlexGrow(AceType::RawPtr(child), 1.0f);
        child->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
    });
    ASSERT_NE(fixNode, nullptr);
    CreateLayoutTask(fixNode);
    auto fixChild = AceType::DynamicCast<FrameNode>(fixNode->GetChildAtIndex(0));
    ASSERT_NE(fixChild, nullptr);
    EXPECT_FLOAT_EQ(fixChild->GetGeometryNode()->GetFrameSize().Width(), 400.0f);

    // grow child in a column with a fix height policy hits the height fix arm
    auto fixColumn = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        auto child = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(20.0f));
            ViewAbstract::SetHeight(CalcLength(30.0f));
        });
        ViewAbstract::SetFlexGrow(AceType::RawPtr(child), 1.0f);
        child->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, false);
    });
    ASSERT_NE(fixColumn, nullptr);
    CreateLayoutTask(fixColumn);
    auto fixColumnChild = AceType::DynamicCast<FrameNode>(fixColumn->GetChildAtIndex(0));
    ASSERT_NE(fixColumnChild, nullptr);
    EXPECT_FLOAT_EQ(fixColumnChild->GetGeometryNode()->GetFrameSize().Height(), 400.0f);

    // container reader child beside a weight child keeps its user-defined calc width
    auto calcNode = CreateFlexRow([this](FlexModelNG model) {
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto weightChild = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(30.0f));
            ViewAbstract::SetHeight(CalcLength(20.0f));
        });
        ViewAbstract::SetLayoutWeight(AceType::RawPtr(weightChild), 1.0f);
        auto readerChild = CreateContainerReaderChild();
        MeasureProperty calc;
        calc.selfIdealSize = CalcSize(CalcLength(Dimension(50.0f, DimensionUnit::PX)), std::nullopt);
        readerChild->GetLayoutProperty()->UpdateCalcLayoutProperty(calc);
    });
    ASSERT_NE(calcNode, nullptr);
    CreateLayoutTask(calcNode);
    auto calcChild = AceType::DynamicCast<FrameNode>(calcNode->GetChildAtIndex(1));
    ASSERT_NE(calcChild, nullptr);
    EXPECT_FLOAT_EQ(calcChild->GetGeometryNode()->GetFrameSize().Width(), 50.0f);

    // container reader child in a column keeps its user-defined calc height
    auto calcColumn = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        auto weightChild = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(20.0f));
            ViewAbstract::SetHeight(CalcLength(30.0f));
        });
        ViewAbstract::SetLayoutWeight(AceType::RawPtr(weightChild), 1.0f);
        auto readerChild = CreateContainerReaderChild();
        MeasureProperty calc;
        calc.selfIdealSize = CalcSize(std::nullopt, CalcLength(Dimension(60.0f, DimensionUnit::PX)));
        readerChild->GetLayoutProperty()->UpdateCalcLayoutProperty(calc);
    });
    ASSERT_NE(calcColumn, nullptr);
    CreateLayoutTask(calcColumn);
    auto calcColumnChild = AceType::DynamicCast<FrameNode>(calcColumn->GetChildAtIndex(1));
    ASSERT_NE(calcColumnChild, nullptr);
    EXPECT_FLOAT_EQ(calcColumnChild->GetGeometryNode()->GetFrameSize().Height(), 60.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_BlankWeightAndFixPolicy034
 * @tc.desc: Blank children with layout weights drive the blank constraint branches in both
 *           orientations and fix-policy children keep the match arms closed.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_BlankWeightAndFixPolicy034, TestSize.Level1)
{
    // blank child with a layout weight in a row
    auto blankRow = CreateFlexRow([this](FlexModelNG model) {
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto blank = CreateBlankChild();
        ViewAbstract::SetLayoutWeight(AceType::RawPtr(blank), 1.0f);
    });
    ASSERT_NE(blankRow, nullptr);
    CreateLayoutTask(blankRow);
    auto blankRowChild = AceType::DynamicCast<FrameNode>(blankRow->GetChildAtIndex(0));
    ASSERT_NE(blankRowChild, nullptr);
    EXPECT_FLOAT_EQ(blankRowChild->GetGeometryNode()->GetFrameSize().Width(), 400.0f);

    // blank child with a layout weight in a column
    auto blankColumn = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        auto blank = CreateBlankChild();
        ViewAbstract::SetLayoutWeight(AceType::RawPtr(blank), 1.0f);
    });
    ASSERT_NE(blankColumn, nullptr);
    CreateLayoutTask(blankColumn);
    auto blankColumnChild = AceType::DynamicCast<FrameNode>(blankColumn->GetChildAtIndex(0));
    ASSERT_NE(blankColumnChild, nullptr);
    EXPECT_FLOAT_EQ(blankColumnChild->GetGeometryNode()->GetFrameSize().Height(), 400.0f);

    // fix-policy child in a row keeps the cross match arm closed
    auto fixRow = CreateFlexRow([this](FlexModelNG model) {
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto child = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(30.0f));
            ViewAbstract::SetHeight(CalcLength(20.0f));
        });
        child->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
        child->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, false);
    });
    ASSERT_NE(fixRow, nullptr);
    CreateLayoutTask(fixRow);
    auto fixRowChild = AceType::DynamicCast<FrameNode>(fixRow->GetChildAtIndex(0));
    ASSERT_NE(fixRowChild, nullptr);
    EXPECT_EQ(fixRowChild->GetGeometryNode()->GetFrameSize(), SizeF(30.0f, 20.0f));

    // fix-policy child in a column keeps the main match arm closed
    auto fixColumn = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        auto child = CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(30.0f));
            ViewAbstract::SetHeight(CalcLength(20.0f));
        });
        child->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
        child->GetLayoutProperty()->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, false);
    });
    ASSERT_NE(fixColumn, nullptr);
    CreateLayoutTask(fixColumn);
    auto fixColumnChild = AceType::DynamicCast<FrameNode>(fixColumn->GetChildAtIndex(0));
    ASSERT_NE(fixColumnChild, nullptr);
    EXPECT_EQ(fixColumnChild->GetGeometryNode()->GetFrameSize(), SizeF(30.0f, 20.0f));
}

/**
 * @tc.name: FlexAlgoCoverage_PriorityReaderAndBlankBasis035
 * @tc.desc: Priority container readers with grow weights keep user calc sizes, blank
 *           children with flex basis skip the basis override and zero-size grow blanks
 *           enter the second measure path.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_PriorityReaderAndBlankBasis035, TestSize.Level1)
{
    // blank grow child with no remaining space keeps a zero flex size
    auto zeroGrowNode = CreateFlexRow([this](FlexModelNG model) {
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateFlexRow([this](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(400.0f));
            ViewAbstract::SetHeight(CalcLength(20.0f));
        });
        auto blank = CreateBlankChild();
        ViewAbstract::SetFlexGrow(AceType::RawPtr(blank), 1.0f);
    });
    ASSERT_NE(zeroGrowNode, nullptr);
    CreateLayoutTask(zeroGrowNode);
    EXPECT_EQ(zeroGrowNode->GetGeometryNode()->GetFrameSize(), SizeF(400.0f, 100.0f));

    // blank child with a flex basis smaller than its calc width skips the basis override
    auto blankRow = CreateFlexRow([this](FlexModelNG model) {
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto blank = CreateBlankChild();
        ViewAbstract::SetFlexBasis(AceType::RawPtr(blank), Dimension(10.0f));
        MeasureProperty calc;
        calc.selfIdealSize = CalcSize(CalcLength(Dimension(50.0f, DimensionUnit::PX)), std::nullopt);
        blank->GetLayoutProperty()->UpdateCalcLayoutProperty(calc);
    });
    ASSERT_NE(blankRow, nullptr);
    CreateLayoutTask(blankRow);

    // blank child in a column with a flex basis smaller than its calc height
    auto blankColumn = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        auto blank = CreateBlankChild();
        ViewAbstract::SetFlexBasis(AceType::RawPtr(blank), Dimension(10.0f));
        MeasureProperty calc;
        calc.selfIdealSize = CalcSize(std::nullopt, CalcLength(Dimension(60.0f, DimensionUnit::PX)));
        blank->GetLayoutProperty()->UpdateCalcLayoutProperty(calc);
    });
    ASSERT_NE(blankColumn, nullptr);
    CreateLayoutTask(blankColumn);

    // priority container reader with a grow weight contributes to the total grow
    auto growReaderRow = CreateFlexRow([this](FlexModelNG model) {
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto reader = CreateContainerReaderChild();
        ViewAbstract::SetDisplayIndex(AceType::RawPtr(reader), 2);
        ViewAbstract::SetFlexGrow(AceType::RawPtr(reader), 1.0f);
    });
    ASSERT_NE(growReaderRow, nullptr);
    CreateLayoutTask(growReaderRow);

    // priority container reader without a grow weight keeps its user-defined calc width
    auto readerRow = CreateFlexRow([this](FlexModelNG model) {
        ViewAbstract::SetWidth(CalcLength(400.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto reader = CreateContainerReaderChild();
        ViewAbstract::SetDisplayIndex(AceType::RawPtr(reader), 2);
        MeasureProperty calc;
        calc.selfIdealSize = CalcSize(CalcLength(Dimension(50.0f, DimensionUnit::PX)), std::nullopt);
        reader->GetLayoutProperty()->UpdateCalcLayoutProperty(calc);
    });
    ASSERT_NE(readerRow, nullptr);
    CreateLayoutTask(readerRow);
    auto readerChild = AceType::DynamicCast<FrameNode>(readerRow->GetChildAtIndex(0));
    ASSERT_NE(readerChild, nullptr);
    EXPECT_FLOAT_EQ(readerChild->GetGeometryNode()->GetFrameSize().Width(), 50.0f);

    // priority container reader in a column keeps its user-defined calc height
    auto readerColumn = CreateFlexRow([this](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        auto reader = CreateContainerReaderChild();
        ViewAbstract::SetDisplayIndex(AceType::RawPtr(reader), 2);
        MeasureProperty calc;
        calc.selfIdealSize = CalcSize(std::nullopt, CalcLength(Dimension(60.0f, DimensionUnit::PX)));
        reader->GetLayoutProperty()->UpdateCalcLayoutProperty(calc);
    });
    ASSERT_NE(readerColumn, nullptr);
    CreateLayoutTask(readerColumn);
    auto readerColumnChild = AceType::DynamicCast<FrameNode>(readerColumn->GetChildAtIndex(0));
    ASSERT_NE(readerColumnChild, nullptr);
    EXPECT_FLOAT_EQ(readerColumnChild->GetGeometryNode()->GetFrameSize().Height(), 60.0f);
}

/**
 * @tc.name: FlexAlgoCoverage_AllGoneSpaceDistribution
 * @tc.desc: SPACE_AROUND and SPACE_EVENLY justify with only gone children keeps zero
 *           between space and still completes the layout.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, FlexAlgoCoverage_AllGoneSpaceDistribution, TestSize.Level1)
{
    const std::vector<FlexAlign> spaceAligns = { FlexAlign::SPACE_AROUND, FlexAlign::SPACE_EVENLY };
    for (auto align : spaceAligns) {
        auto frameNode = CreateFlexRow([this, align](FlexModelNG model) {
            model.SetDirection(FlexDirection::ROW);
            model.SetMainAxisAlign(align);
            ViewAbstract::SetWidth(CalcLength(300.0f));
            ViewAbstract::SetHeight(CalcLength(100.0f));
            auto goneA = CreateFlexRow([this](FlexModelNG m) {
                ViewAbstract::SetWidth(CalcLength(100.0f));
                ViewAbstract::SetHeight(CalcLength(50.0f));
            });
            goneA->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
            auto goneB = CreateFlexRow([this](FlexModelNG m) {
                ViewAbstract::SetWidth(CalcLength(80.0f));
                ViewAbstract::SetHeight(CalcLength(40.0f));
            });
            goneB->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        });
        ASSERT_NE(frameNode, nullptr);
        CreateLayoutTask(frameNode);
        EXPECT_EQ(frameNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));
    }
}

} // namespace OHOS::Ace::NG
