/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "flex_new_test_common.h"

#include "base/utils/system_properties.h"
#include "core/common/ace_application_info.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/pattern/flex/flex_layout_pattern.h"
#include "core/components_ng/pattern/blank/blank_model_ng.h"
#include "core/components_ng/pattern/flex/flex_layout_property.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

namespace OHOS::Ace::NG {
using namespace testing;
using namespace testing::ext;

namespace {
constexpr int32_t API_VERSION_TWELVE = 12;

struct AppApiVersionGuard {
    int32_t oldValue_ = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    explicit AppApiVersionGuard(int32_t version)
    {
        AceApplicationInfo::GetInstance().SetApiTargetVersion(version);
    }
    ~AppApiVersionGuard()
    {
        AceApplicationInfo::GetInstance().SetApiTargetVersion(oldValue_);
    }
};

struct DebugBoundaryGuard {
    bool oldValue_ = SystemProperties::GetDebugBoundaryEnabled();
    ~DebugBoundaryGuard()
    {
        SystemProperties::SetDebugBoundaryEnabled(oldValue_);
    }
};

void SetWrapContentPolicy()
{
    ViewAbstractModelNG parentViewModel;
    parentViewModel.UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, true);
    parentViewModel.UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, false);
}

void SetFixPolicy(bool isWidth)
{
    ViewAbstractModelNG viewModel;
    viewModel.UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, isWidth);
}

// Creates a plain sized box child (row flex container used as a generic box).
RefPtr<FrameNode> CreateBlankChild()
{
    BlankModelNG model;
    model.Create();
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ViewStackProcessor::GetInstance()->Pop();
    return AceType::DynamicCast<FrameNode>(element);
}

RefPtr<FrameNode> CreateBoxChild(float width, float height)
{
    FlexModelNG model;
    model.CreateFlexRow();
    ViewAbstract::SetWidth(CalcLength(width));
    ViewAbstract::SetHeight(CalcLength(height));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ViewStackProcessor::GetInstance()->PopContainer();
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
 * @tc.name: WrapAlgoCoverage_MainAlignMatrix
 * @tc.desc: Horizontal wrap with two rows and every main alignment value, drives
 *           CalcItemMainAxisStartAndSpaceBetween and LayoutContent main-axis span arms.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_MainAlignMatrix, TestSize.Level1)
{
    const std::vector<WrapAlignment> mainAligns = { WrapAlignment::START, WrapAlignment::END,
        WrapAlignment::CENTER, WrapAlignment::SPACE_BETWEEN, WrapAlignment::SPACE_EVENLY,
        WrapAlignment::SPACE_AROUND };
    for (auto mainAlign : mainAligns) {
        auto frameNode = CreateFlexWrapRow([this, mainAlign](FlexModelNG model) {
            model.SetWrapDirection(WrapDirection::HORIZONTAL);
            model.SetWrapMainAlignment(mainAlign);
            ViewAbstract::SetWidth(CalcLength(300.0f));
            ViewAbstract::SetHeight(CalcLength(100.0f));
            CreateBoxChild(150.0f, 40.0f);
            CreateBoxChild(150.0f, 40.0f);
            CreateBoxChild(150.0f, 40.0f);
            CreateBoxChild(150.0f, 40.0f);
        });
        ASSERT_NE(frameNode, nullptr);
        CreateLayoutTask(frameNode);
        auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
        EXPECT_EQ(hostSize, SizeF(300.0f, 100.0f));
        auto firstGeo = GetChildFrameNode(frameNode, 0)->GetGeometryNode();
        ASSERT_NE(firstGeo, nullptr);
        EXPECT_EQ(firstGeo->GetFrameSize(), SizeF(150.0f, 40.0f));
    }
}

/**
 * @tc.name: WrapAlgoCoverage_CrossAlignMatrix
 * @tc.desc: Horizontal wrap with every cross alignment value, drives CalcItemCrossAxisOffset
 *           branches and baseline/stretch measure paths.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_CrossAlignMatrix, TestSize.Level1)
{
    const std::vector<WrapAlignment> crossAligns = { WrapAlignment::START, WrapAlignment::END,
        WrapAlignment::CENTER, WrapAlignment::STRETCH, WrapAlignment::BASELINE };
    for (auto crossAlign : crossAligns) {
        auto frameNode = CreateFlexWrapRow([this, crossAlign](FlexModelNG model) {
            model.SetWrapDirection(WrapDirection::HORIZONTAL);
            model.SetWrapCrossAlignment(crossAlign);
            ViewAbstract::SetWidth(CalcLength(300.0f));
            ViewAbstract::SetHeight(CalcLength(100.0f));
            CreateBoxChild(100.0f, 40.0f);
            CreateBoxChild(100.0f, 60.0f);
            CreateBoxChild(100.0f, 50.0f);
        });
        ASSERT_NE(frameNode, nullptr);
        CreateLayoutTask(frameNode);
        auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
        EXPECT_EQ(hostSize, SizeF(300.0f, 100.0f));
    }
}

/**
 * @tc.name: WrapAlgoCoverage_AlignContentMatrix
 * @tc.desc: Horizontal wrap with fixed height, two rows and every alignContent value, drives
 *           the LayoutWholeWrap cross-axis remain space distribution branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_AlignContentMatrix, TestSize.Level1)
{
    const std::vector<WrapAlignment> alignments = { WrapAlignment::START, WrapAlignment::END,
        WrapAlignment::CENTER, WrapAlignment::SPACE_BETWEEN, WrapAlignment::SPACE_EVENLY,
        WrapAlignment::SPACE_AROUND };
    for (auto alignment : alignments) {
        auto frameNode = CreateFlexWrapRow([this, alignment](FlexModelNG model) {
            model.SetWrapDirection(WrapDirection::HORIZONTAL);
            model.SetWrapAlignment(alignment);
            ViewAbstract::SetWidth(CalcLength(300.0f));
            ViewAbstract::SetHeight(CalcLength(200.0f));
            CreateBoxChild(200.0f, 40.0f);
            CreateBoxChild(200.0f, 40.0f);
            CreateBoxChild(200.0f, 40.0f);
        });
        ASSERT_NE(frameNode, nullptr);
        CreateLayoutTask(frameNode);
        auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
        EXPECT_EQ(hostSize, SizeF(300.0f, 200.0f));
    }
}

/**
 * @tc.name: WrapAlgoCoverage_ReverseAndRtl
 * @tc.desc: Horizontal reverse / RTL wrap directions drive IsStartTopLeft false paths,
 *           AddExtraSpaceToStartPosition and reverse main-axis span arms.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_ReverseAndRtl, TestSize.Level1)
{
    const std::vector<std::pair<WrapDirection, TextDirection>> cases = {
        { WrapDirection::HORIZONTAL_REVERSE, TextDirection::LTR },
        { WrapDirection::HORIZONTAL, TextDirection::RTL },
        { WrapDirection::HORIZONTAL_REVERSE, TextDirection::RTL },
    };
    // reverse direction or RTL text each flip the start to the right edge; both together cancel out
    const std::vector<float> expectedRightEdge = { 300.0f, 300.0f, 100.0f };
    for (size_t idx = 0; idx < cases.size(); ++idx) {
        auto& item = cases[idx];
        SCOPED_TRACE("case dir=" + std::to_string(static_cast<int>(item.first)) +
            " textDir=" + std::to_string(static_cast<int>(item.second)));
        auto frameNode = CreateFlexWrapRow([this, &item](FlexModelNG model) {
            model.SetWrapDirection(item.first);
            ViewStackProcessor::GetInstance()->GetMainFrameNode()->GetLayoutProperty()->UpdateLayoutDirection(
                item.second);
            ViewAbstract::SetWidth(CalcLength(300.0f));
            ViewAbstract::SetHeight(CalcLength(100.0f));
            CreateBoxChild(100.0f, 40.0f);
            CreateBoxChild(100.0f, 40.0f);
            CreateBoxChild(100.0f, 40.0f);
        });
        ASSERT_NE(frameNode, nullptr);
        auto wrapProp = frameNode->GetLayoutProperty<FlexLayoutProperty>();
        ASSERT_NE(wrapProp, nullptr);
        EXPECT_EQ(wrapProp->GetWrapDirectionValue(WrapDirection::HORIZONTAL), item.first);
        CreateLayoutTask(frameNode);
        auto firstGeo = GetChildFrameNode(frameNode, 0)->GetGeometryNode();
        ASSERT_NE(firstGeo, nullptr);
        EXPECT_FLOAT_EQ(firstGeo->GetFrameOffset().GetX() + firstGeo->GetFrameSize().Width(),
            expectedRightEdge[idx]);
    }
}

/**
 * @tc.name: WrapAlgoCoverage_ColumnWrapMatrix
 * @tc.desc: Vertical wrap directions with padding and alignments drive the column wrap
 *           layout family and AddPaddingToStartPositionForColumn branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_ColumnWrapMatrix, TestSize.Level1)
{
    const std::vector<WrapDirection> directions = { WrapDirection::VERTICAL, WrapDirection::VERTICAL_REVERSE };
    for (auto direction : directions) {
        for (auto alignment : { WrapAlignment::START, WrapAlignment::CENTER, WrapAlignment::END }) {
            auto frameNode = CreateFlexWrapRow([this, direction, alignment](FlexModelNG model) {
                model.SetWrapDirection(direction);
                model.SetWrapAlignment(alignment);
                ViewAbstract::SetWidth(CalcLength(200.0f));
                ViewAbstract::SetHeight(CalcLength(300.0f));
                ViewAbstract::SetPadding(MakePadding(5.0f, 6.0f, 7.0f, 8.0f));
                CreateBoxChild(40.0f, 150.0f);
                CreateBoxChild(40.0f, 150.0f);
                CreateBoxChild(40.0f, 150.0f);
            });
            ASSERT_NE(frameNode, nullptr);
            CreateLayoutTask(frameNode);
            auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
            EXPECT_EQ(hostSize, SizeF(200.0f, 300.0f));
        }
    }
}

/**
 * @tc.name: WrapAlgoCoverage_ColumnWrapRtlAndGrow
 * @tc.desc: Vertical RTL wrap with flexible grow children drives isRightDirection_ / column
 *           cross remain arms and CalcFlexGrowLayout growth distribution.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_ColumnWrapRtlAndGrow, TestSize.Level1)
{
    auto frameNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        model.SetWrapAlignment(WrapAlignment::SPACE_BETWEEN);
        ViewAbstract::SetLayoutDirection(TextDirection::RTL);
        ViewAbstract::SetWidth(CalcLength(200.0f));
        ViewAbstract::SetHeight(CalcLength(300.0f));
        ViewAbstract::SetPadding(MakePadding(5.0f, 6.0f, 7.0f, 8.0f));
        auto child1 = CreateFlexRow([](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(40.0f));
            ViewAbstract::SetHeight(CalcLength(150.0f));
            ViewAbstract::SetFlexGrow(1.0f);
        });
        ASSERT_NE(child1, nullptr);
        auto child2 = CreateFlexRow([](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(60.0f));
            ViewAbstract::SetHeight(CalcLength(150.0f));
            ViewAbstract::SetFlexGrow(1.0f);
        });
        ASSERT_NE(child2, nullptr);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
    EXPECT_EQ(hostSize, SizeF(200.0f, 300.0f));
    auto firstGeo = GetChildFrameNode(frameNode, 0)->GetGeometryNode();
    ASSERT_NE(firstGeo, nullptr);
    // grown child fills the vertical axis: 300 - paddings(6+8) = 286
    EXPECT_FLOAT_EQ(firstGeo->GetFrameSize().Height(), 286.0f);
}

/**
 * @tc.name: WrapAlgoCoverage_GoneOutOfLayoutAndSpacing
 * @tc.desc: Wrap container with a gone child, an out-of-layout child and item/content spacing
 *           drives measure skip branches and spacing accumulation.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_GoneOutOfLayoutAndSpacing, TestSize.Level1)
{
    auto frameNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        model.SetMainSpace(Dimension(5.0, DimensionUnit::PX));
        model.SetCrossSpace(Dimension(10.0, DimensionUnit::PX));
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto goneChild = CreateBoxChild(100.0f, 40.0f);
        goneChild->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        auto positionedChild = CreateFlexRow([](FlexModelNG m) {
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(40.0f));
            ViewAbstract::SetPosition(Dimension(10.0f), Dimension(20.0f), nullptr, nullptr);
        });
        ASSERT_NE(positionedChild, nullptr);
        CreateBoxChild(150.0f, 40.0f);
        CreateBoxChild(150.0f, 40.0f);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
    EXPECT_EQ(hostSize, SizeF(300.0f, 100.0f));
    // gone and out-of-layout children do not participate in the wrap flow
    auto visibleGeo = GetChildFrameNode(frameNode, 2)->GetGeometryNode();
    ASSERT_NE(visibleGeo, nullptr);
    EXPECT_EQ(visibleGeo->GetFrameSize(), SizeF(150.0f, 40.0f));
}

/**
 * @tc.name: WrapAlgoCoverage_EmptyChildren
 * @tc.desc: Wrap container without children drives the measure empty and layout empty branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_EmptyChildren, TestSize.Level1)
{
    auto frameNode = CreateFlexWrapRow([](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    // measure of an empty wrap resets frame size regardless of the ideal size
    auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
    EXPECT_EQ(hostSize, SizeF(0.0f, 0.0f));
}

/**
 * @tc.name: WrapAlgoCoverage_OverflowDebugBoundary
 * @tc.desc: Wrap container whose content overflows with debug boundary enabled drives the
 *           overflow collector and the debug boundary log arm.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_OverflowDebugBoundary, TestSize.Level1)
{
    DebugBoundaryGuard debugGuard;
    SystemProperties::SetDebugBoundaryEnabled(true);
    auto frameNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(50.0f));
        CreateBoxChild(150.0f, 40.0f);
        CreateBoxChild(150.0f, 40.0f);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
    EXPECT_EQ(hostSize, SizeF(100.0f, 50.0f));
}

/**
 * @tc.name: WrapAlgoCoverage_PercentSensitiveAndVersion12
 * @tc.desc: Unsized wrap inside a wrap-content parent with api target version >= 12 drives the
 *           percent sensitive initialization and UpdatePercentSensitive branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_PercentSensitiveAndVersion12, TestSize.Level1)
{
    AppApiVersionGuard versionGuard(API_VERSION_TWELVE);
    auto outer = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        SetWrapContentPolicy();
        auto inner = CreateFlexWrapRow([](FlexModelNG m) {
            m.SetWrapDirection(WrapDirection::VERTICAL);
            CreateBoxChild(50.0f, 30.0f);
            CreateBoxChild(50.0f, 30.0f);
        });
        ASSERT_NE(inner, nullptr);
        CreateBoxChild(100.0f, 40.0f);
    });
    ASSERT_NE(outer, nullptr);
    CreateLayoutTask(outer);
    auto hostSize = outer->GetGeometryNode()->GetFrameSize();
    // wrap-content outer sizes main axis to children: inner (50x60) beside box (100x40)
    EXPECT_FLOAT_EQ(hostSize.Width(), 150.0f);
    // unsized vertical wrap takes the unbounded main axis limit from the parent constraint
    EXPECT_FLOAT_EQ(hostSize.Height(), 1280.0f);
}

/**
 * @tc.name: WrapAlgoCoverage_FixPolicyLimits
 * @tc.desc: Wrap container with fix layout policy and calc constraints drives
 *           UpdateFixLengthLimit and UpdateFrameSizeWhenAdaptive branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_FixPolicyLimits, TestSize.Level1)
{
    // horizontal + width fix: main axis limit falls back to calc max size (infinite here)
    auto frameNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        SetFixPolicy(true);
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateBoxChild(150.0f, 40.0f);
        CreateBoxChild(150.0f, 40.0f);
        CreateBoxChild(150.0f, 40.0f);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
    // width-fix adaptive wrap sizes main axis to children
    EXPECT_FLOAT_EQ(hostSize.Width(), 450.0f);
    EXPECT_FLOAT_EQ(hostSize.Height(), 100.0f);

    // vertical + height fix with wrap-content cross axis
    auto columnNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        SetFixPolicy(false);
        SetWrapContentPolicy();
        CreateBoxChild(40.0f, 150.0f);
        CreateBoxChild(40.0f, 150.0f);
        CreateBoxChild(40.0f, 150.0f);
    });
    ASSERT_NE(columnNode, nullptr);
    CreateLayoutTask(columnNode);
    auto columnSize = columnNode->GetGeometryNode()->GetFrameSize();
    // height-fix adaptive wrap sizes main axis to children
    EXPECT_FLOAT_EQ(columnSize.Height(), 450.0f);
}

/**
 * @tc.name: WrapAlgoCoverage_VerticalAlignContentMatrix
 * @tc.desc: Vertical wrap with an ideal width walks LayoutWholeColumnWrap cross-axis alignment
 *           matrix (UpdateStartPositionByAlign) plus overflow and unsized early-return arms.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_VerticalAlignContentMatrix, TestSize.Level1)
{
    const std::vector<WrapAlignment> alignments = { WrapAlignment::START, WrapAlignment::END,
        WrapAlignment::CENTER, WrapAlignment::SPACE_BETWEEN, WrapAlignment::SPACE_EVENLY,
        WrapAlignment::SPACE_AROUND, static_cast<WrapAlignment>(99) };
    for (auto alignment : alignments) {
        auto frameNode = CreateFlexWrapRow([this, alignment](FlexModelNG model) {
            model.SetWrapDirection(WrapDirection::VERTICAL);
            model.SetWrapAlignment(alignment);
            ViewAbstract::SetWidth(CalcLength(100.0f));
            CreateBoxChild(20.0f, 60.0f);
            CreateBoxChild(30.0f, 60.0f);
            CreateBoxChild(25.0f, 60.0f);
        });
        ASSERT_NE(frameNode, nullptr);
        CreateLayoutTask(frameNode);
        auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
        EXPECT_FLOAT_EQ(hostSize.Width(), 100.0f);
    }

    // cross axis overflows the ideal width: early return arm of LayoutWholeColumnWrap
    auto overflowNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        model.SetWrapAlignment(WrapAlignment::CENTER);
        ViewAbstract::SetWidth(CalcLength(50.0f));
        CreateBoxChild(20.0f, 60.0f);
        CreateBoxChild(30.0f, 60.0f);
        CreateBoxChild(25.0f, 60.0f);
    });
    ASSERT_NE(overflowNode, nullptr);
    CreateLayoutTask(overflowNode);
    EXPECT_FLOAT_EQ(overflowNode->GetGeometryNode()->GetFrameSize().Width(), 50.0f);

    // vertical wrap without ideal width: unsized early-return arm
    auto unsizedNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        model.SetWrapAlignment(WrapAlignment::CENTER);
        CreateBoxChild(20.0f, 60.0f);
        CreateBoxChild(30.0f, 60.0f);
    });
    ASSERT_NE(unsizedNode, nullptr);
    CreateLayoutTask(unsizedNode);
    // cross axis sizes to the widest item of the single content column
    EXPECT_FLOAT_EQ(unsizedNode->GetGeometryNode()->GetFrameSize().Width(), 30.0f);
}

/**
 * @tc.name: WrapAlgoCoverage_VerticalReverseAndRtl
 * @tc.desc: Vertical-reverse wrap with RTL text direction drives the column reverse start
 *           position, right-direction offsets and reverse item main-axis span arms.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_VerticalReverseAndRtl, TestSize.Level1)
{
    auto frameNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL_REVERSE);
        model.SetWrapMainAlignment(WrapAlignment::START);
        model.SetWrapCrossAlignment(WrapAlignment::START);
        ViewAbstract::SetLayoutDirection(TextDirection::RTL);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(200.0f));
        CreateBoxChild(30.0f, 80.0f);
        CreateBoxChild(30.0f, 80.0f);
        CreateBoxChild(30.0f, 80.0f);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
    EXPECT_EQ(hostSize, SizeF(100.0f, 200.0f));
    auto firstGeo = GetChildFrameNode(frameNode, 0)->GetGeometryNode();
    ASSERT_NE(firstGeo, nullptr);
    EXPECT_EQ(firstGeo->GetFrameSize(), SizeF(30.0f, 80.0f));
}

/**
 * @tc.name: WrapAlgoCoverage_GoneOnlyChildrenEmptyContent
 * @tc.desc: Wrap whose children are all gone keeps the content list empty, driving the
 *           empty-content guards in both horizontal and vertical layout paths.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_GoneOnlyChildrenEmptyContent, TestSize.Level1)
{
    auto makeGoneOnly = [this](WrapDirection direction) {
        return CreateFlexWrapRow([this, direction](FlexModelNG model) {
            model.SetWrapDirection(direction);
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(80.0f));
            auto childA = CreateBoxChild(30.0f, 20.0f);
            childA->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
            auto childB = CreateBoxChild(30.0f, 20.0f);
            childB->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        });
    };
    auto horizontal = makeGoneOnly(WrapDirection::HORIZONTAL);
    ASSERT_NE(horizontal, nullptr);
    CreateLayoutTask(horizontal);
    // both axes keep their ideal sizes while the content list stays empty
    EXPECT_EQ(horizontal->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 80.0f));

    auto vertical = makeGoneOnly(WrapDirection::VERTICAL);
    ASSERT_NE(vertical, nullptr);
    CreateLayoutTask(vertical);
    EXPECT_EQ(vertical->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 80.0f));
}

/**
 * @tc.name: WrapAlgoCoverage_FlexGrowInWrap
 * @tc.desc: Wrap children with flex grow fill the remain space on the main axis through
 *           CalcFlexGrowLayout in both horizontal and vertical directions.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_FlexGrowInWrap, TestSize.Level1)
{
    // horizontal: grow children share the remain space of one content line
    auto rowNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        ViewAbstract::SetWidth(CalcLength(400.0f));
        auto growA = CreateBoxChild(100.0f, 40.0f);
        ViewAbstract::SetFlexGrow(AceType::RawPtr(growA), 1.0f);
        auto growB = CreateBoxChild(100.0f, 40.0f);
        ViewAbstract::SetFlexGrow(AceType::RawPtr(growB), 1.0f);
        // a plain child without flex grow keeps the zero-grow arm
        CreateBoxChild(100.0f, 40.0f);
    });
    ASSERT_NE(rowNode, nullptr);
    CreateLayoutTask(rowNode);
    EXPECT_FLOAT_EQ(rowNode->GetGeometryNode()->GetFrameSize().Width(), 400.0f);
    // remain space (400 - 300) is shared by two grow children: each gains 50
    auto firstGeo = GetChildFrameNode(rowNode, 0)->GetGeometryNode();
    ASSERT_NE(firstGeo, nullptr);
    EXPECT_EQ(firstGeo->GetFrameSize(), SizeF(150.0f, 40.0f));
    auto secondGeo = GetChildFrameNode(rowNode, 1)->GetGeometryNode();
    ASSERT_NE(secondGeo, nullptr);
    EXPECT_EQ(secondGeo->GetFrameSize(), SizeF(150.0f, 40.0f));

    // vertical: bounded height makes grow children stretch on the vertical main axis
    auto columnNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(300.0f));
        auto growA = CreateBoxChild(30.0f, 100.0f);
        ViewAbstract::SetFlexGrow(AceType::RawPtr(growA), 1.0f);
        auto growB = CreateBoxChild(30.0f, 100.0f);
        ViewAbstract::SetFlexGrow(AceType::RawPtr(growB), 1.0f);
    });
    ASSERT_NE(columnNode, nullptr);
    CreateLayoutTask(columnNode);
    auto firstChildGeo = GetChildFrameNode(columnNode, 0)->GetGeometryNode();
    ASSERT_NE(firstChildGeo, nullptr);
    // remain space (300 - 200) is shared by two grow children: each gains 50
    EXPECT_EQ(firstChildGeo->GetFrameSize(), SizeF(30.0f, 150.0f));
    auto secondChildGeo = GetChildFrameNode(columnNode, 1)->GetGeometryNode();
    ASSERT_NE(secondChildGeo, nullptr);
    EXPECT_EQ(secondChildGeo->GetFrameSize(), SizeF(30.0f, 150.0f));
}

/**
 * @tc.name: WrapAlgoCoverage_InvalidMainAndCrossAlign
 * @tc.desc: Invalid main/cross alignment enum values hit the default log arms, and a single
 *           content line drives the count<=1 guard of the SPACE_BETWEEN main distribution.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_InvalidMainAndCrossAlign, TestSize.Level1)
{
    auto frameNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        model.SetWrapMainAlignment(static_cast<WrapAlignment>(99));
        model.SetWrapCrossAlignment(static_cast<WrapAlignment>(99));
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateBoxChild(150.0f, 40.0f);
    });
    ASSERT_NE(frameNode, nullptr);
    CreateLayoutTask(frameNode);
    auto hostSize = frameNode->GetGeometryNode()->GetFrameSize();
    EXPECT_EQ(hostSize, SizeF(300.0f, 100.0f));
    // single content with SPACE_BETWEEN: count == 1 keeps the distributed space zero
    auto singleNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        model.SetWrapMainAlignment(WrapAlignment::SPACE_BETWEEN);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateBoxChild(150.0f, 40.0f);
    });
    ASSERT_NE(singleNode, nullptr);
    CreateLayoutTask(singleNode);
    auto firstGeo = GetChildFrameNode(singleNode, 0)->GetGeometryNode();
    ASSERT_NE(firstGeo, nullptr);
    EXPECT_EQ(firstGeo->GetFrameOffset(), OffsetF(0.0f, 0.0f));

    // invalid wrap direction hits the unknown-direction default of AddPaddingToStartPosition
    auto unknownDirectionNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(static_cast<WrapDirection>(99));
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetHeight(CalcLength(80.0f));
        CreateBoxChild(30.0f, 20.0f);
    });
    ASSERT_NE(unknownDirectionNode, nullptr);
    CreateLayoutTask(unknownDirectionNode);
    EXPECT_EQ(unknownDirectionNode->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 80.0f));

    // vertical wrap distributes SPACE_BETWEEN/EVENLY/AROUND on the vertical main axis
    for (auto mainAlign : { WrapAlignment::SPACE_BETWEEN, WrapAlignment::SPACE_EVENLY,
             WrapAlignment::SPACE_AROUND, static_cast<WrapAlignment>(99) }) {
        auto columnNode = CreateFlexWrapRow([this, mainAlign](FlexModelNG model) {
            model.SetWrapDirection(WrapDirection::VERTICAL);
            model.SetWrapMainAlignment(mainAlign);
            ViewAbstract::SetWidth(CalcLength(100.0f));
            ViewAbstract::SetHeight(CalcLength(300.0f));
            CreateBoxChild(30.0f, 80.0f);
            CreateBoxChild(30.0f, 80.0f);
            CreateBoxChild(30.0f, 80.0f);
        });
        ASSERT_NE(columnNode, nullptr);
        CreateLayoutTask(columnNode);
        EXPECT_FLOAT_EQ(columnNode->GetGeometryNode()->GetFrameSize().Height(), 300.0f);
    }
}

/**
 * @tc.name: WrapAlgoCoverage_DialogStretchAndPixelRound
 * @tc.desc: Dialog stretch wrap returns before measuring children, and pixel round after
 *           measure mode reads margin pre frame sizes in GetItemMainAxisLength.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_DialogStretchAndPixelRound, TestSize.Level1)
{
    auto stretched = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateBoxChild(150.0f, 40.0f);
    });
    ASSERT_NE(stretched, nullptr);
    auto pattern = stretched->GetPattern<FlexLayoutPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetDialogStretch(true);
    CreateLayoutTask(stretched);
    // dialog stretch returns before the frame size update
    EXPECT_EQ(stretched->GetGeometryNode()->GetFrameSize(), SizeF(0.0f, 0.0f));
    pattern->SetDialogStretch(false);

    MockPipelineContext::GetCurrent()->SetPixelRoundMode(PixelRoundMode::PIXEL_ROUND_AFTER_MEASURE);
    auto rounded = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateBoxChild(150.0f, 40.0f);
        CreateBoxChild(150.0f, 40.0f);
    });
    ASSERT_NE(rounded, nullptr);
    CreateLayoutTask(rounded);
    auto hostSize = rounded->GetGeometryNode()->GetFrameSize();
    EXPECT_EQ(hostSize, SizeF(300.0f, 100.0f));
    MockPipelineContext::GetCurrent()->SetPixelRoundMode(PixelRoundMode::PIXEL_ROUND_ON_LAYOUT_FINISH);
}

/**
 * @tc.name: WrapAlgoCoverage_FillMainAxisWithFixPolicy
 * @tc.desc: Fix-policy wraps with a bounded calc max size wrap their children and fill the
 *           main axis through the needFillMainAxis arms of UpdateFrameSizeWhenAdaptive.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_FillMainAxisWithFixPolicy, TestSize.Level1)
{
    // horizontal + width fix + calc max width forces a wrap and fills the main axis
    auto rowNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        SetFixPolicy(true);
        ViewAbstract::SetMaxWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateBoxChild(150.0f, 40.0f);
        CreateBoxChild(150.0f, 40.0f);
        CreateBoxChild(150.0f, 40.0f);
    });
    ASSERT_NE(rowNode, nullptr);
    CreateLayoutTask(rowNode);
    auto rowSize = rowNode->GetGeometryNode()->GetFrameSize();
    // wrapped contents cap the adaptive main axis at the calc max width
    EXPECT_FLOAT_EQ(rowSize.Width(), 300.0f);
    EXPECT_FLOAT_EQ(rowSize.Height(), 100.0f);

    // vertical + height fix + calc max height wraps on the vertical main axis
    auto columnNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        SetFixPolicy(false);
        ViewAbstract::SetWidth(CalcLength(100.0f));
        ViewAbstract::SetMaxHeight(CalcLength(300.0f));
        CreateBoxChild(30.0f, 150.0f);
        CreateBoxChild(30.0f, 150.0f);
        CreateBoxChild(30.0f, 150.0f);
    });
    ASSERT_NE(columnNode, nullptr);
    CreateLayoutTask(columnNode);
    auto columnSize = columnNode->GetGeometryNode()->GetFrameSize();
    EXPECT_FLOAT_EQ(columnSize.Height(), 300.0f);
    EXPECT_FLOAT_EQ(columnSize.Width(), 100.0f);

    // vertical + width fix limits the cross axis by the calc max width
    auto crossFixNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        SetFixPolicy(true);
        ViewAbstract::SetMaxWidth(CalcLength(40.0f));
        CreateBoxChild(30.0f, 60.0f);
        CreateBoxChild(30.0f, 60.0f);
    });
    ASSERT_NE(crossFixNode, nullptr);
    CreateLayoutTask(crossFixNode);
    auto crossFixSize = crossFixNode->GetGeometryNode()->GetFrameSize();
    // width fix limits the cross axis; without an ideal size the frame sizes to children
    EXPECT_FLOAT_EQ(crossFixSize.Width(), 30.0f);
}
/**
 * @tc.name: WrapAlgoCoverage_DirectionVariants019
 * @tc.desc: Vertical, reverse and right-to-left wrap variants drive the column measure
 *           and layout arms, the reverse start positions and the RTL offset arms.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_DirectionVariants019, TestSize.Level1)
{
    // vertical wrap drives the column measure and layout paths
    auto verticalNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        CreateBoxChild(100.0f, 60.0f);
        CreateBoxChild(80.0f, 60.0f);
        CreateBoxChild(90.0f, 40.0f);
    });
    ASSERT_NE(verticalNode, nullptr);
    CreateLayoutTask(verticalNode);
    EXPECT_EQ(verticalNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 400.0f));

    // vertical wrap with a calc max size drives the vertical fix length limit arm
    auto verticalCalcNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        CreateBoxChild(100.0f, 60.0f);
        CreateBoxChild(80.0f, 60.0f);
    });
    ASSERT_NE(verticalCalcNode, nullptr);
    MeasureProperty calc;
    calc.maxSize = CalcSize(CalcLength(Dimension(200.0f, DimensionUnit::PX)),
        CalcLength(Dimension(500.0f, DimensionUnit::PX)));
    verticalCalcNode->GetLayoutProperty()->UpdateCalcLayoutProperty(calc);
    CreateLayoutTask(verticalCalcNode);
    // the vertical main axis limit is the calc max height and the cross axis wraps at 100
    EXPECT_EQ(verticalCalcNode->GetGeometryNode()->GetFrameSize(), SizeF(100.0f, 500.0f));

    // horizontal reverse wrap drives the reverse start position and item offset arms
    auto reverseNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL_REVERSE);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateBoxChild(150.0f, 40.0f);
        CreateBoxChild(150.0f, 40.0f);
    });
    ASSERT_NE(reverseNode, nullptr);
    CreateLayoutTask(reverseNode);
    EXPECT_EQ(reverseNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));

    // vertical reverse wrap drives the column reverse arms
    auto verticalReverseNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL_REVERSE);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        CreateBoxChild(100.0f, 60.0f);
        CreateBoxChild(80.0f, 60.0f);
    });
    ASSERT_NE(verticalReverseNode, nullptr);
    CreateLayoutTask(verticalReverseNode);
    EXPECT_EQ(verticalReverseNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 400.0f));

    // right-to-left horizontal wrap drives the RTL padding and column offsets
    auto rtlNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateBoxChild(100.0f, 40.0f);
        CreateBoxChild(100.0f, 40.0f);
    });
    ASSERT_NE(rtlNode, nullptr);
    ViewAbstract::SetLayoutDirection(AceType::RawPtr(rtlNode), TextDirection::RTL);
    CreateLayoutTask(rtlNode);
    EXPECT_EQ(rtlNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));

    // right-to-left vertical wrap drives the right direction column arms
    auto rtlVerticalNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        CreateBoxChild(100.0f, 60.0f);
        CreateBoxChild(80.0f, 60.0f);
    });
    ASSERT_NE(rtlVerticalNode, nullptr);
    ViewAbstract::SetLayoutDirection(AceType::RawPtr(rtlVerticalNode), TextDirection::RTL);
    CreateLayoutTask(rtlVerticalNode);
    EXPECT_EQ(rtlVerticalNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 400.0f));
}

/**
 * @tc.name: WrapAlgoCoverage_SingleRowAndGrow020
 * @tc.desc: Single-row spacing alignments cover the single content cross space arms and
 *           grow items with negative or positive weights cover the flex grow collection.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_SingleRowAndGrow020, TestSize.Level1)
{
    const std::vector<WrapAlignment> alignments = { WrapAlignment::SPACE_BETWEEN,
        WrapAlignment::SPACE_EVENLY, WrapAlignment::SPACE_AROUND };
    for (auto alignment : alignments) {
        // a single row of items keeps the content count at one for each spacing alignment
        auto frameNode = CreateFlexWrapRow([this, alignment](FlexModelNG model) {
            model.SetWrapDirection(WrapDirection::HORIZONTAL);
            model.SetWrapAlignment(alignment);
            ViewAbstract::SetWidth(CalcLength(300.0f));
            ViewAbstract::SetHeight(CalcLength(200.0f));
            CreateBoxChild(100.0f, 40.0f);
            CreateBoxChild(100.0f, 40.0f);
        });
        ASSERT_NE(frameNode, nullptr);
        CreateLayoutTask(frameNode);
        EXPECT_EQ(frameNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 200.0f));
    }

    // a negative grow weight is skipped in the total grow collection
    auto negativeGrowNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        CreateBoxChild(100.0f, 40.0f);
        auto child = CreateBoxChild(100.0f, 40.0f);
        ViewAbstract::SetFlexGrow(AceType::RawPtr(child), -1.0f);
    });
    ASSERT_NE(negativeGrowNode, nullptr);
    CreateLayoutTask(negativeGrowNode);
    EXPECT_EQ(negativeGrowNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));

    // a positive grow weight in a vertical wrap drives the vertical grow layout arm
    auto verticalGrowNode = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(400.0f));
        auto child = CreateBoxChild(100.0f, 60.0f);
        ViewAbstract::SetFlexGrow(AceType::RawPtr(child), 1.0f);
        CreateBoxChild(80.0f, 60.0f);
    });
    ASSERT_NE(verticalGrowNode, nullptr);
    CreateLayoutTask(verticalGrowNode);
    EXPECT_EQ(verticalGrowNode->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 400.0f));
}

/**
 * @tc.name: WrapAlgoCoverage_BlankGrowZeroSpace021
 * @tc.desc: A blank child with a grow weight and no remaining space drives the
 *           zero-flex-size second measure arm.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_BlankGrowZeroSpace021, TestSize.Level1)
{
    auto node = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(40.0f));
        auto blank = CreateBlankChild();
        ViewAbstract::SetFlexGrow(AceType::RawPtr(blank), 1.0f);
    });
    ASSERT_NE(node, nullptr);
    CreateLayoutTask(node);
    EXPECT_EQ(node->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 40.0f));
}

/**
 * @tc.name: WrapAlgoCoverage_ReverseGrow022
 * @tc.desc: A horizontal reverse wrap with a grow item drives the reverse direction arm
 *           of the flex grow layout.
 * @tc.type: FUNC
 */
HWTEST_F(FlexNewTestNG, WrapAlgoCoverage_ReverseGrow022, TestSize.Level1)
{
    auto node = CreateFlexWrapRow([this](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL_REVERSE);
        ViewAbstract::SetWidth(CalcLength(300.0f));
        ViewAbstract::SetHeight(CalcLength(100.0f));
        auto child = CreateBoxChild(100.0f, 40.0f);
        ViewAbstract::SetFlexGrow(AceType::RawPtr(child), 1.0f);
        CreateBoxChild(100.0f, 40.0f);
    });
    ASSERT_NE(node, nullptr);
    CreateLayoutTask(node);
    EXPECT_EQ(node->GetGeometryNode()->GetFrameSize(), SizeF(300.0f, 100.0f));
}

} // namespace OHOS::Ace::NG
