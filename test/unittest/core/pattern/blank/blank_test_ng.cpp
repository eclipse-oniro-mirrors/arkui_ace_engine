/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include "gtest/gtest.h"

#define private public
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/accessibility/accessibility_manager.h"

#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/layout/layout_wrapper.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/blank/blank_layout_property.h"
#include "core/components_ng/pattern/blank/blank_model_ng.h"
#include "core/components_ng/pattern/blank/blank_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_utils.h"
#include "core/components_v2/inspector/inspector_constants.h"
#undef private

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const InspectorFilter filter;
constexpr float COLUMN_HEIGHT = 200.0f;
constexpr float FULL_SCREEN_WIDTH = 720.0f;
constexpr float FULL_SCREEN_HEIGHT = 1136.0f;
constexpr float ZERO = 0.0f;
constexpr float ROW_HEIGHT = 120.0f;
constexpr float SMALL_ITEM_WIDTH = 150.0f;
constexpr float SMALL_ITEM_HEIGHT = 60.0f;
constexpr Dimension BLANK_MIN(10.0f);
constexpr Dimension SMALL_BLANK_HEIGHT(5.0f);
constexpr Dimension LARGE_BLANK_HEIGHT(20.0f);
const OffsetF ORIGIN_POINT(ZERO, ZERO);
const SizeF SMALL_ITEM_SIZE(SMALL_ITEM_WIDTH, SMALL_ITEM_HEIGHT);
const std::string COLOR_WHITE = "#00000000";
const SizeF CONTAINER_SIZE(FULL_SCREEN_WIDTH, FULL_SCREEN_HEIGHT);
constexpr int32_t PLATFORM_VERSION_10 = 10;
constexpr int32_t PLATFORM_VERSION_9 = 9;
constexpr Dimension NEGATIVE_BLANK_MIN(-10.0f);
} // namespace

class BlankTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
    }

    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
    }

protected:
    std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> CreateRow();
    std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> CreateColumn();
    std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> CreateFlexRow();
    std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> CreateFlexColumn();
    PaddingProperty CreatePadding(float left, float top, float right, float bottom);
};

std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> BlankTestNg::CreateRow()
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto rowFrameNode =
        FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, nodeId, AceType::MakeRefPtr<LinearLayoutPattern>(false));
    EXPECT_NE(rowFrameNode, nullptr);
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    EXPECT_NE(geometryNode, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(rowFrameNode, geometryNode, rowFrameNode->GetLayoutProperty());

    auto rowLayoutPattern = rowFrameNode->GetPattern<LinearLayoutPattern>();
    EXPECT_NE(rowLayoutPattern, nullptr);
    auto rowLayoutProperty = rowLayoutPattern->GetLayoutProperty<LinearLayoutProperty>();
    EXPECT_NE(rowLayoutProperty, nullptr);

    layoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(FULL_SCREEN_WIDTH), CalcLength(ROW_HEIGHT)));
    LayoutConstraintF parentLayoutConstraint;
    parentLayoutConstraint.maxSize = CONTAINER_SIZE;
    parentLayoutConstraint.percentReference = CONTAINER_SIZE;

    PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
    layoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    layoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(parentLayoutConstraint);
    layoutWrapper->GetLayoutProperty()->UpdateContentConstraint();

    return { rowFrameNode, layoutWrapper };
}

std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> BlankTestNg::CreateColumn()
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto columnFrameNode =
        FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, nodeId, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    EXPECT_NE(columnFrameNode, nullptr);
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    EXPECT_NE(geometryNode, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(columnFrameNode, geometryNode, columnFrameNode->GetLayoutProperty());

    auto columnLayoutPattern = columnFrameNode->GetPattern<LinearLayoutPattern>();
    EXPECT_NE(columnLayoutPattern, nullptr);
    auto rowLayoutProperty = columnLayoutPattern->GetLayoutProperty<LinearLayoutProperty>();
    EXPECT_NE(rowLayoutProperty, nullptr);

    layoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(FULL_SCREEN_WIDTH), CalcLength(COLUMN_HEIGHT)));
    LayoutConstraintF parentLayoutConstraint;
    parentLayoutConstraint.maxSize = CONTAINER_SIZE;
    parentLayoutConstraint.percentReference = CONTAINER_SIZE;

    PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
    layoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    layoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(parentLayoutConstraint);
    layoutWrapper->GetLayoutProperty()->UpdateContentConstraint();

    return { columnFrameNode, layoutWrapper };
}

std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> BlankTestNg::CreateFlexRow()
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto rowFrameNode =
        FrameNode::CreateFrameNode(V2::FLEX_ETS_TAG, nodeId, AceType::MakeRefPtr<LinearLayoutPattern>(false));
    EXPECT_NE(rowFrameNode, nullptr);
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    EXPECT_NE(geometryNode, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(rowFrameNode, geometryNode, rowFrameNode->GetLayoutProperty());
    auto rowLayoutPattern = rowFrameNode->GetPattern<LinearLayoutPattern>();
    EXPECT_NE(rowLayoutPattern, nullptr);
    auto rowLayoutProperty = rowLayoutPattern->GetLayoutProperty<LinearLayoutProperty>();
    EXPECT_NE(rowLayoutProperty, nullptr);
    rowLayoutProperty->UpdateFlexDirection(FlexDirection::ROW);
    rowLayoutProperty->UpdateCrossAxisAlign(FlexAlign::CENTER);
    auto rowLayoutAlgorithm = rowLayoutPattern->CreateLayoutAlgorithm();
    EXPECT_NE(rowLayoutAlgorithm, nullptr);
    layoutWrapper->SetLayoutAlgorithm(AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(rowLayoutAlgorithm));
    layoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(FULL_SCREEN_WIDTH), CalcLength(ROW_HEIGHT)));
    LayoutConstraintF parentLayoutConstraint;
    parentLayoutConstraint.maxSize = CONTAINER_SIZE;
    parentLayoutConstraint.percentReference = CONTAINER_SIZE;

    PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
    layoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    layoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(parentLayoutConstraint);
    layoutWrapper->GetLayoutProperty()->UpdateContentConstraint();

    return { rowFrameNode, layoutWrapper };
}

std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> BlankTestNg::CreateFlexColumn()
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto columnFrameNode =
        FrameNode::CreateFrameNode(V2::FLEX_ETS_TAG, nodeId, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    EXPECT_NE(columnFrameNode, nullptr);
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    EXPECT_NE(geometryNode, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(columnFrameNode, geometryNode, columnFrameNode->GetLayoutProperty());
    auto columnLayoutPattern = columnFrameNode->GetPattern<LinearLayoutPattern>();
    EXPECT_NE(columnLayoutPattern, nullptr);
    auto columnLayoutProperty = columnLayoutPattern->GetLayoutProperty<LinearLayoutProperty>();
    EXPECT_NE(columnLayoutProperty, nullptr);
    columnLayoutProperty->UpdateFlexDirection(FlexDirection::COLUMN);
    columnLayoutProperty->UpdateCrossAxisAlign(FlexAlign::CENTER);
    auto columnLayoutAlgorithm = columnLayoutPattern->CreateLayoutAlgorithm();
    EXPECT_NE(columnLayoutAlgorithm, nullptr);
    layoutWrapper->SetLayoutAlgorithm(AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(columnLayoutAlgorithm));
    layoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(FULL_SCREEN_WIDTH), CalcLength(COLUMN_HEIGHT)));
    LayoutConstraintF parentLayoutConstraint;
    parentLayoutConstraint.maxSize = CONTAINER_SIZE;
    parentLayoutConstraint.percentReference = CONTAINER_SIZE;

    PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
    layoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    layoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(parentLayoutConstraint);
    layoutWrapper->GetLayoutProperty()->UpdateContentConstraint();

    return { columnFrameNode, layoutWrapper };
}

PaddingProperty BlankTestNg::CreatePadding(float left, float top, float right, float bottom)
{
    PaddingProperty padding;
    padding.left = CalcLength(left);
    padding.right = CalcLength(right);
    padding.top = CalcLength(top);
    padding.bottom = CalcLength(bottom);
    return padding;
}

/**
 * @tc.name: BlankFrameNodeCreator001
 * @tc.desc: Test blankMin of Blank.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankFrameNodeCreator001, TestSize.Level0)
{
    std::vector<int32_t> platformVersions = { PLATFORM_VERSION_9, PLATFORM_VERSION_10 };
    for (int platformVersion : platformVersions) {
        PipelineBase::GetCurrentContext()->SetMinPlatformVersion(platformVersion);
        BlankModelNG blank;
        blank.Create();
        blank.SetBlankMin(BLANK_MIN);

        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        EXPECT_NE(frameNode, nullptr);
        auto blankLayoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
        EXPECT_NE(blankLayoutProperty, nullptr);
        EXPECT_EQ(blankLayoutProperty->GetMinSize().value_or(Dimension()), BLANK_MIN);
    }
}

/**
 * @tc.name: BlankFrameNodeCreator002
 * @tc.desc: Test negative blankMin of Blank.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankFrameNodeCreator002, TestSize.Level0)
{
    std::vector<int32_t> platformVersions = { PLATFORM_VERSION_9, PLATFORM_VERSION_10 };
    for (int platformVersion : platformVersions) {
        PipelineBase::GetCurrentContext()->SetMinPlatformVersion(platformVersion);
        BlankModelNG blank;
        blank.Create();
        blank.SetBlankMin(NEGATIVE_BLANK_MIN);

        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        EXPECT_NE(frameNode, nullptr);
        auto blankLayoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
        EXPECT_NE(blankLayoutProperty, nullptr);
        EXPECT_EQ(blankLayoutProperty->GetMinSize().value_or(Dimension()).ConvertToVp(),Dimension().ConvertToVp());
    }
}

/**
 * @tc.name: BlankFrameNodeCreator003
 * @tc.desc: Test height of Blank.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankFrameNodeCreator003, TestSize.Level0)
{
    std::vector<int32_t> platformVersions = { PLATFORM_VERSION_9, PLATFORM_VERSION_10 };
    for (int platformVersion : platformVersions) {
        PipelineBase::GetCurrentContext()->SetMinPlatformVersion(platformVersion);
        BlankModelNG blank;
        blank.Create();
        blank.SetHeight(SMALL_BLANK_HEIGHT);

        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        EXPECT_NE(frameNode, nullptr);
        auto blankLayoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
        EXPECT_NE(blankLayoutProperty, nullptr);
        EXPECT_EQ(blankLayoutProperty->GetHeight(), SMALL_BLANK_HEIGHT);

        auto blankPattern = frameNode->GetPattern<BlankPattern>();
        EXPECT_NE(blankPattern, nullptr);
        blankPattern->BeforeCreateLayoutWrapper();
        blankPattern->DumpInfo();
        auto layoutProperty = blankPattern->CreateLayoutProperty();
        EXPECT_NE(layoutProperty, nullptr);
    }
}

/**
 * @tc.name: BlankPatternTest001
 * @tc.desc: Test Blank layout: parent = Row.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest001, TestSize.Level0)
{
    std::vector<int32_t> platformVersions = { PLATFORM_VERSION_9, PLATFORM_VERSION_10 };
    for (int platformVersion : platformVersions) {
        PipelineBase::GetCurrentContext()->SetMinPlatformVersion(platformVersion);
        auto row = CreateRow();
        auto rowFrameNode = row.first;
        EXPECT_NE(rowFrameNode, nullptr);
        auto rowLayoutWrapper = row.second;

        auto childLayoutConstraint = rowLayoutWrapper->GetLayoutProperty()->CreateChildConstraint();
        childLayoutConstraint.maxSize = CONTAINER_SIZE;
        childLayoutConstraint.minSize = SizeF(ZERO, ZERO);

        // create child
        BlankModelNG blank;
        blank.Create();
        blank.SetBlankMin(BLANK_MIN);
        blank.SetHeight(SMALL_BLANK_HEIGHT);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        EXPECT_EQ(frameNode->GetTag(), V2::BLANK_ETS_TAG);
        EXPECT_NE(frameNode, nullptr);
        auto blankLayoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
        EXPECT_NE(blankLayoutProperty, nullptr);
        auto blankPattern = frameNode->GetPattern<BlankPattern>();
        EXPECT_NE(blankPattern, nullptr);
        RefPtr<GeometryNode> firstGeometryNode = AceType::MakeRefPtr<GeometryNode>();
        RefPtr<LayoutWrapperNode> firstLayoutWrapper =
            AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, firstGeometryNode, frameNode->GetLayoutProperty());
        firstLayoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(childLayoutConstraint);
        firstLayoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
            CalcSize(CalcLength(SMALL_ITEM_WIDTH), CalcLength(SMALL_ITEM_HEIGHT)));
        PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
        firstLayoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
        auto blankLayoutAlgorithm = frameNode->GetPattern<BlankPattern>()->CreateLayoutAlgorithm();
        EXPECT_NE(blankLayoutAlgorithm, nullptr);
        firstLayoutWrapper->SetLayoutAlgorithm(
            AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(blankLayoutAlgorithm));

        rowFrameNode->AddChild(frameNode);
        rowLayoutWrapper->AppendChild(firstLayoutWrapper);
        blankPattern->OnMountToParentDone();
        auto parent = frameNode->GetParent();
        EXPECT_EQ(parent->GetTag(), V2::ROW_ETS_TAG);
        blankPattern->BeforeCreateLayoutWrapper();
        LinearLayoutUtils::Measure(AccessibilityManager::RawPtr(rowLayoutWrapper), false);
        LinearLayoutUtils::Layout(
            AccessibilityManager::RawPtr(rowLayoutWrapper), false, FlexAlign::FLEX_START, FlexAlign::FLEX_START);

        EXPECT_EQ(firstLayoutWrapper->GetGeometryNode()->GetFrameSize(), SMALL_ITEM_SIZE);
        EXPECT_EQ(firstLayoutWrapper->GetGeometryNode()->GetFrameOffset(), ORIGIN_POINT);

        blankLayoutProperty->UpdateHeight(LARGE_BLANK_HEIGHT);
        blankPattern->OnModifyDone();
        blankPattern->OnMountToParentDone();

        LinearLayoutUtils::Measure(AccessibilityManager::RawPtr(rowLayoutWrapper), false);
        LinearLayoutUtils::Layout(
            AccessibilityManager::RawPtr(rowLayoutWrapper), false, FlexAlign::FLEX_START, FlexAlign::FLEX_START);
    }
}

/**
 * @tc.name: BlankPatternTest002
 * @tc.desc: Test Blank layout: parent = Column.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest002, TestSize.Level0)
{
    auto column = CreateColumn();
    auto columnFrameNode = column.first;
    auto columnLayoutWrapper = column.second;

    auto childLayoutConstraint = columnLayoutWrapper->GetLayoutProperty()->CreateChildConstraint();
    childLayoutConstraint.maxSize = CONTAINER_SIZE;
    childLayoutConstraint.minSize = SizeF(ZERO, ZERO);

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto blankLayoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(blankLayoutProperty, nullptr);
    auto blankPattern = frameNode->GetPattern<BlankPattern>();
    EXPECT_NE(blankPattern, nullptr);
    RefPtr<GeometryNode> firstGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    RefPtr<LayoutWrapperNode> firstLayoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, firstGeometryNode, frameNode->GetLayoutProperty());
    firstLayoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(childLayoutConstraint);
    firstLayoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(SMALL_ITEM_WIDTH), CalcLength(SMALL_ITEM_HEIGHT)));
    PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
    firstLayoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    auto blankLayoutAlgorithm = frameNode->GetPattern<BlankPattern>()->CreateLayoutAlgorithm();
    EXPECT_NE(blankLayoutAlgorithm, nullptr);
    firstLayoutWrapper->SetLayoutAlgorithm(
        AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(blankLayoutAlgorithm));
    columnFrameNode->AddChild(frameNode);
    columnLayoutWrapper->AppendChild(firstLayoutWrapper);

    blankPattern->OnMountToParentDone();
    auto parent = frameNode->GetParent();
    EXPECT_EQ(parent->GetTag(), V2::COLUMN_ETS_TAG);
    blankPattern->BeforeCreateLayoutWrapper();
    LinearLayoutUtils::Measure(AccessibilityManager::RawPtr(columnLayoutWrapper), true);
    LinearLayoutUtils::Layout(
        AccessibilityManager::RawPtr(columnLayoutWrapper), false, FlexAlign::FLEX_START, FlexAlign::FLEX_START);
    EXPECT_EQ(firstLayoutWrapper->GetGeometryNode()->GetFrameSize(), SMALL_ITEM_SIZE);
    EXPECT_EQ(firstLayoutWrapper->GetGeometryNode()->GetFrameOffset(), ORIGIN_POINT);

    blankLayoutProperty->UpdateHeight(LARGE_BLANK_HEIGHT);
    blankPattern->OnModifyDone();
    blankPattern->OnMountToParentDone();

    LinearLayoutUtils::Measure(AccessibilityManager::RawPtr(columnLayoutWrapper), false);
    LinearLayoutUtils::Layout(
        AccessibilityManager::RawPtr(columnLayoutWrapper), false, FlexAlign::FLEX_START, FlexAlign::FLEX_START);
}

/**
 * @tc.name: BlankPatternTest003
 * @tc.desc: Test Blank layout: parent = Flex_Row.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest003, TestSize.Level0)
{
    auto flexRow = CreateFlexRow();
    auto flexRowFrameNode = flexRow.first;
    auto flexRowLayoutWrapper = flexRow.second;

    auto childLayoutConstraint = flexRowLayoutWrapper->GetLayoutProperty()->CreateChildConstraint();
    childLayoutConstraint.maxSize = CONTAINER_SIZE;
    childLayoutConstraint.minSize = SizeF(ZERO, ZERO);

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto blankLayoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(blankLayoutProperty, nullptr);
    auto blankPattern = frameNode->GetPattern<BlankPattern>();
    EXPECT_NE(blankPattern, nullptr);
    RefPtr<GeometryNode> firstGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    RefPtr<LayoutWrapperNode> firstLayoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, firstGeometryNode, frameNode->GetLayoutProperty());
    firstLayoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(childLayoutConstraint);
    firstLayoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(SMALL_ITEM_WIDTH), CalcLength(SMALL_ITEM_HEIGHT)));
    PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
    firstLayoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    auto blankLayoutAlgorithm = frameNode->GetPattern<BlankPattern>()->CreateLayoutAlgorithm();
    EXPECT_NE(blankLayoutAlgorithm, nullptr);
    firstLayoutWrapper->SetLayoutAlgorithm(
        AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(blankLayoutAlgorithm));
    flexRowFrameNode->AddChild(frameNode);
    flexRowLayoutWrapper->AppendChild(firstLayoutWrapper);

    blankPattern->OnMountToParentDone();
    auto parent = frameNode->GetParent();
    EXPECT_EQ(parent->GetTag(), V2::FLEX_ETS_TAG);
    blankPattern->BeforeCreateLayoutWrapper();
    LinearLayoutUtils::Measure(AccessibilityManager::RawPtr(flexRowLayoutWrapper), false);
    LinearLayoutUtils::Layout(
        AccessibilityManager::RawPtr(flexRowLayoutWrapper), false, FlexAlign::FLEX_START, FlexAlign::FLEX_START);
    EXPECT_EQ(firstLayoutWrapper->GetGeometryNode()->GetFrameSize(), SMALL_ITEM_SIZE);
    EXPECT_EQ(firstLayoutWrapper->GetGeometryNode()->GetFrameOffset(), ORIGIN_POINT);

    blankLayoutProperty->UpdateHeight(LARGE_BLANK_HEIGHT);
    blankPattern->OnModifyDone();
    blankPattern->OnMountToParentDone();

    LinearLayoutUtils::Measure(AccessibilityManager::RawPtr(flexRowLayoutWrapper), false);
    LinearLayoutUtils::Layout(
        AccessibilityManager::RawPtr(flexRowLayoutWrapper), false, FlexAlign::FLEX_START, FlexAlign::FLEX_START);
}

/**
 * @tc.name: BlankPatternTest004
 * @tc.desc: Test Blank layout: parent = Flex_Column.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest004, TestSize.Level0)
{
    auto flexColumn = CreateFlexColumn();
    auto flexColumnFrameNode = flexColumn.first;
    auto flexColumnLayoutWrapper = flexColumn.second;

    auto childLayoutConstraint = flexColumnLayoutWrapper->GetLayoutProperty()->CreateChildConstraint();
    childLayoutConstraint.maxSize = CONTAINER_SIZE;
    childLayoutConstraint.minSize = SizeF(ZERO, ZERO);

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto blankLayoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(blankLayoutProperty, nullptr);
    auto blankPattern = frameNode->GetPattern<BlankPattern>();
    EXPECT_NE(blankPattern, nullptr);
    RefPtr<GeometryNode> firstGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    RefPtr<LayoutWrapperNode> firstLayoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, firstGeometryNode, frameNode->GetLayoutProperty());
    firstLayoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(childLayoutConstraint);
    firstLayoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(SMALL_ITEM_WIDTH), CalcLength(SMALL_ITEM_HEIGHT)));
    PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
    firstLayoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    auto blankLayoutAlgorithm = frameNode->GetPattern<BlankPattern>()->CreateLayoutAlgorithm();
    EXPECT_NE(blankLayoutAlgorithm, nullptr);
    firstLayoutWrapper->SetLayoutAlgorithm(
        AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(blankLayoutAlgorithm));
    flexColumnFrameNode->AddChild(frameNode);
    flexColumnLayoutWrapper->AppendChild(firstLayoutWrapper);

    blankPattern->OnMountToParentDone();
    auto parent = frameNode->GetParent();
    EXPECT_EQ(parent->GetTag(), V2::FLEX_ETS_TAG);

    LinearLayoutUtils::Measure(AccessibilityManager::RawPtr(flexColumnLayoutWrapper), true);
    LinearLayoutUtils::Layout(
        AccessibilityManager::RawPtr(flexColumnLayoutWrapper), false, FlexAlign::FLEX_START, FlexAlign::FLEX_START);
    EXPECT_EQ(firstLayoutWrapper->GetGeometryNode()->GetFrameSize(), SMALL_ITEM_SIZE);
    EXPECT_EQ(firstLayoutWrapper->GetGeometryNode()->GetFrameOffset(), ORIGIN_POINT);

    blankLayoutProperty->UpdateHeight(LARGE_BLANK_HEIGHT);
    blankPattern->OnModifyDone();
    blankPattern->OnMountToParentDone();

    LinearLayoutUtils::Measure(AccessibilityManager::RawPtr(flexColumnLayoutWrapper), true);
    LinearLayoutUtils::Layout(
        AccessibilityManager::RawPtr(flexColumnLayoutWrapper), false, FlexAlign::FLEX_START, FlexAlign::FLEX_START);
}

/**
 * @tc.name: BlankPatternTest005
 * @tc.desc: Test invalid tag of Blank.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest005, TestSize.Level0)
{
    BlankModelNG blank;
    Dimension blankMin;

    auto rowFrameNode =
        FrameNode::CreateFrameNode(V2::BADGE_ETS_TAG, 0, AceType::MakeRefPtr<LinearLayoutPattern>(false));
    EXPECT_NE(rowFrameNode, nullptr);
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    EXPECT_NE(geometryNode, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(rowFrameNode, geometryNode, rowFrameNode->GetLayoutProperty());
    auto rowLayoutPattern = rowFrameNode->GetPattern<LinearLayoutPattern>();
    EXPECT_NE(rowLayoutPattern, nullptr);
    auto rowLayoutProperty = rowLayoutPattern->GetLayoutProperty<LinearLayoutProperty>();
    EXPECT_NE(rowLayoutProperty, nullptr);
    rowLayoutProperty->UpdateFlexDirection(FlexDirection::ROW);
    rowLayoutProperty->UpdateCrossAxisAlign(FlexAlign::CENTER);
    auto rowLayoutAlgorithm = rowLayoutPattern->CreateLayoutAlgorithm();
    EXPECT_NE(rowLayoutAlgorithm, nullptr);
    layoutWrapper->SetLayoutAlgorithm(AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(rowLayoutAlgorithm));
    layoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(FULL_SCREEN_WIDTH), CalcLength(ROW_HEIGHT)));
    LayoutConstraintF parentLayoutConstraint;
    parentLayoutConstraint.maxSize = CONTAINER_SIZE;
    parentLayoutConstraint.percentReference = CONTAINER_SIZE;

    PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
    layoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    layoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(parentLayoutConstraint);
    layoutWrapper->GetLayoutProperty()->UpdateContentConstraint();

    auto childLayoutConstraint = layoutWrapper->GetLayoutProperty()->CreateChildConstraint();
    childLayoutConstraint.maxSize = CONTAINER_SIZE;
    childLayoutConstraint.minSize = SizeF(ZERO, ZERO);

    blank.Create();
    blankMin.SetValue(10);
    blank.SetBlankMin(blankMin);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    RefPtr<GeometryNode> firstGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    RefPtr<LayoutWrapperNode> firstLayoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, firstGeometryNode, frameNode->GetLayoutProperty());
    firstLayoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(childLayoutConstraint);
    firstLayoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(SMALL_ITEM_WIDTH), CalcLength(SMALL_ITEM_HEIGHT)));
    firstLayoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    auto blankLayoutAlgorithm = frameNode->GetPattern<BlankPattern>()->CreateLayoutAlgorithm();
    EXPECT_NE(blankLayoutAlgorithm, nullptr);
    firstLayoutWrapper->SetLayoutAlgorithm(
        AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(blankLayoutAlgorithm));
    rowFrameNode->AddChild(frameNode);
    layoutWrapper->AppendChild(firstLayoutWrapper);

    auto blankPattern = frameNode->GetPattern<BlankPattern>();
    blankPattern->OnMountToParentDone();
    blankPattern->BeforeCreateLayoutWrapper();
    auto parent = frameNode->GetParent();
    EXPECT_EQ(parent->GetTag(), V2::BADGE_ETS_TAG);
}

/**
 * @tc.name: BlankPatternTest006
 * @tc.desc: Test invalid flexDirection of Blank.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest006, TestSize.Level0)
{
    BlankModelNG blank;
    Dimension blankMin;

    auto rowFrameNode =
        FrameNode::CreateFrameNode(V2::FLEX_ETS_TAG, 0, AceType::MakeRefPtr<LinearLayoutPattern>(false));
    EXPECT_NE(rowFrameNode, nullptr);
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    EXPECT_NE(geometryNode, nullptr);
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(rowFrameNode, geometryNode, rowFrameNode->GetLayoutProperty());
    auto rowLayoutPattern = rowFrameNode->GetPattern<LinearLayoutPattern>();
    EXPECT_NE(rowLayoutPattern, nullptr);
    auto rowLayoutProperty = rowLayoutPattern->GetLayoutProperty<LinearLayoutProperty>();
    EXPECT_NE(rowLayoutProperty, nullptr);
    rowLayoutProperty->UpdateFlexDirection(FlexDirection::COLUMN);
    rowLayoutProperty->UpdateCrossAxisAlign(FlexAlign::CENTER);
    auto rowLayoutAlgorithm = rowLayoutPattern->CreateLayoutAlgorithm();
    EXPECT_NE(rowLayoutAlgorithm, nullptr);
    layoutWrapper->SetLayoutAlgorithm(AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(rowLayoutAlgorithm));
    layoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(FULL_SCREEN_WIDTH), CalcLength(ROW_HEIGHT)));
    LayoutConstraintF parentLayoutConstraint;
    parentLayoutConstraint.maxSize = CONTAINER_SIZE;
    parentLayoutConstraint.percentReference = CONTAINER_SIZE;

    PaddingProperty noPadding = CreatePadding(ZERO, ZERO, ZERO, ZERO);
    layoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    layoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(parentLayoutConstraint);
    layoutWrapper->GetLayoutProperty()->UpdateContentConstraint();

    auto childLayoutConstraint = layoutWrapper->GetLayoutProperty()->CreateChildConstraint();
    childLayoutConstraint.maxSize = CONTAINER_SIZE;
    childLayoutConstraint.minSize = SizeF(ZERO, ZERO);

    blank.Create();
    blankMin.SetValue(10);
    blank.SetBlankMin(blankMin);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    RefPtr<GeometryNode> firstGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    RefPtr<LayoutWrapperNode> firstLayoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, firstGeometryNode, frameNode->GetLayoutProperty());
    firstLayoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(childLayoutConstraint);
    firstLayoutWrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(SMALL_ITEM_WIDTH), CalcLength(SMALL_ITEM_HEIGHT)));
    firstLayoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    auto blankLayoutAlgorithm = frameNode->GetPattern<BlankPattern>()->CreateLayoutAlgorithm();
    EXPECT_NE(blankLayoutAlgorithm, nullptr);
    firstLayoutWrapper->SetLayoutAlgorithm(
        AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(blankLayoutAlgorithm));
    rowFrameNode->AddChild(frameNode);
    layoutWrapper->AppendChild(firstLayoutWrapper);

    frameNode->GetPattern<BlankPattern>()->OnMountToParentDone();
    auto parent = frameNode->GetParent();
    EXPECT_EQ(parent->GetTag(), V2::FLEX_ETS_TAG);
}

/**
 * @tc.name: BlankPatternTest007
 * @tc.desc: Test invalid minsize of Blank.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest007, TestSize.Level0)
{
    BlankModelNG blank;
    blank.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto blankLayoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(blankLayoutProperty, nullptr);
    frameNode->GetPattern<BlankPattern>()->OnMountToParentDone();
    EXPECT_NE(blankLayoutProperty->HasMinSize(), true);
}

/**
 * @tc.name: ToJsonValue001
 * @tc.desc: Test ToJsonValue of Blank.
 * @tc.type: FUNC
 * @tc.author:
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, ToJsonValue001, TestSize.Level0)
{
    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);

    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto blankLayoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(blankLayoutProperty, nullptr);

    std::string colorString = frameNode->GetPattern<BlankPattern>()->GetColorString();
    EXPECT_EQ(colorString.c_str(), COLOR_WHITE);

    auto jsonValue = JsonUtil::Create(true);
    frameNode->GetPattern<BlankPattern>()->ToJsonValue(jsonValue, filter);
    EXPECT_EQ(jsonValue->GetValue("color")->GetString().c_str(), COLOR_WHITE);
}

/**
 * @tc.name: SetColor
 * @tc.desc: Test SetColor of Blank
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, SetColorTest1, TestSize.Level0)
{
    BlankModelNG blankModelNG;
    blankModelNG.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<BlankPattern>();
    EXPECT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    blankModelNG.SetColor(resObj);
    std::string blank = pattern->GetResCacheMapByKey("blank.Color");
    EXPECT_EQ(blank, "");
}

/**
 * @tc.name: BlankLpxAttribute001
 * @tc.desc: Test SetHeight with LPX unit registers/unregisters LPX_BLANK_HEIGHT.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankLpxAttribute001, TestSize.Level1)
{
    BlankModelNG blankModelNG;
    blankModelNG.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(frameNode, nullptr);
    frameNode->AttachToMainTree();

    Dimension lpxDim(10.0, DimensionUnit::LPX);
    Dimension vpDim(10.0, DimensionUnit::VP);

    blankModelNG.SetHeight(lpxDim);
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 1);

    blankModelNG.SetHeight(vpDim);
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 0);
}

/**
 * @tc.name: BlankLpxAttribute002
 * @tc.desc: Test SetBlankMin with LPX unit registers/unregisters LPX_BLANK_MIN.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankLpxAttribute002, TestSize.Level1)
{
    BlankModelNG blankModelNG;
    blankModelNG.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(frameNode, nullptr);
    frameNode->AttachToMainTree();

    Dimension lpxDim(10.0, DimensionUnit::LPX);
    Dimension vpDim(10.0, DimensionUnit::VP);

    blankModelNG.SetBlankMin(lpxDim);
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 1);

    blankModelNG.SetBlankMin(vpDim);
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 0);
}

/**
 * @tc.name: BlankModelCreateAPI9
 * @tc.desc: Test BlankModelCreateAPI9
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelCreateAPI9, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(9);
    BlankModelNG model;
    model.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    const auto& flexItem = layoutProp->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_EQ(flexItem->GetFlexGrow().value_or(0.0f), 1.0f);
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelCreateAPI10
 * @tc.desc: Test BlankModelCreateAPI10
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelCreateAPI10, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    BlankModelNG model;
    model.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelCreateFNAPI9
 * @tc.desc: Test BlankModelCreateFNAPI9
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelCreateFNAPI9, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(9);
    auto frameNode = BlankModelNG::CreateFrameNode(100);
    EXPECT_NE(frameNode, nullptr);
}

/**
 * @tc.name: BlankModelCreateFNAPI10
 * @tc.desc: Test BlankModelCreateFNAPI10
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelCreateFNAPI10, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    auto frameNode = BlankModelNG::CreateFrameNode(101);
    EXPECT_NE(frameNode, nullptr);
}

/**
 * @tc.name: BlankModelMinPositive
 * @tc.desc: Test BlankModelMinPositive
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelMinPositive, TestSize.Level1)
{
    BlankModelNG model;
    model.Create();
    model.SetBlankMin(Dimension(10.0f, DimensionUnit::VP));
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    EXPECT_EQ(layoutProp->GetMinSizeValue(Dimension()), Dimension(10.0f, DimensionUnit::VP));
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelMinNegative
 * @tc.desc: Test BlankModelMinNegative
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelMinNegative, TestSize.Level1)
{
    BlankModelNG model;
    model.Create();
    model.SetBlankMin(Dimension(-5.0f, DimensionUnit::VP));
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    // Negative should be clamped to 0
    EXPECT_EQ(layoutProp->GetMinSizeValue(Dimension()), Dimension(0.0f, DimensionUnit::VP));
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelMinAPI9
 * @tc.desc: Test BlankModelMinAPI9
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelMinAPI9, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(9);
    BlankModelNG model;
    model.Create();
    model.SetBlankMin(Dimension(10.0f, DimensionUnit::VP));
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    EXPECT_EQ(layoutProp->GetMinSizeValue(Dimension()), Dimension(10.0f, DimensionUnit::VP));
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelSetHeight
 * @tc.desc: Test BlankModelSetHeight
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetHeight, TestSize.Level1)
{
    BlankModelNG model;
    model.Create();
    model.SetHeight(Dimension(50.0f, DimensionUnit::VP));
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    EXPECT_EQ(layoutProp->GetHeightValue(Dimension()), Dimension(50.0f, DimensionUnit::VP));
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelSetColor
 * @tc.desc: Test BlankModelSetColor
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetColor, TestSize.Level1)
{
    BlankModelNG model;
    model.Create();
    model.SetColor(Color(Color::BLUE));
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    auto paintProp = frameNode->GetPaintProperty<BlankPaintProperty>();
    EXPECT_NE(paintProp, nullptr);
    EXPECT_EQ(paintProp->GetColorValue(), Color(Color::BLUE));
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelSetColorRes
 * @tc.desc: Test BlankModelSetColorRes
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetColorRes, TestSize.Level1)
{
    BlankModelNG model;
    model.Create();
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    EXPECT_NO_FATAL_FAILURE(model.SetColor(resObj));
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelResetRes
 * @tc.desc: Test BlankModelResetRes
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelResetRes, TestSize.Level1)
{
    BlankModelNG model;
    model.Create();
    EXPECT_NO_FATAL_FAILURE(model.ResetResObj("blank.color"));
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelMinFN
 * @tc.desc: Test BlankModelMinFN
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelMinFN, TestSize.Level1)
{
    auto frameNode = BlankModelNG::CreateFrameNode(200);
    EXPECT_NE(frameNode, nullptr);
    BlankModelNG::SetBlankMin(AceType::RawPtr(frameNode), Dimension(15.0f, DimensionUnit::VP));
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    EXPECT_EQ(layoutProp->GetMinSizeValue(Dimension()), Dimension(15.0f, DimensionUnit::VP));
}

/**
 * @tc.name: BlankModelMinFNNeg
 * @tc.desc: Test BlankModelMinFNNeg
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelMinFNNeg, TestSize.Level1)
{
    auto frameNode = BlankModelNG::CreateFrameNode(201);
    EXPECT_NE(frameNode, nullptr);
    BlankModelNG::SetBlankMin(AceType::RawPtr(frameNode), Dimension(-10.0f, DimensionUnit::VP));
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    EXPECT_EQ(layoutProp->GetMinSizeValue(Dimension()), Dimension(0.0f, DimensionUnit::VP));
}

/**
 * @tc.name: BlankModelMinFNAPI9
 * @tc.desc: Test BlankModelMinFNAPI9
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelMinFNAPI9, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(9);
    auto frameNode = BlankModelNG::CreateFrameNode(202);
    EXPECT_NE(frameNode, nullptr);
    BlankModelNG::SetBlankMin(AceType::RawPtr(frameNode), Dimension(20.0f, DimensionUnit::VP));
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    EXPECT_EQ(layoutProp->GetMinSizeValue(Dimension()), Dimension(20.0f, DimensionUnit::VP));
}

/**
 * @tc.name: BlankModelMinFNAPI10
 * @tc.desc: Test BlankModelMinFNAPI10
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelMinFNAPI10, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    auto frameNode = BlankModelNG::CreateFrameNode(203);
    EXPECT_NE(frameNode, nullptr);
    BlankModelNG::SetBlankMin(AceType::RawPtr(frameNode), Dimension(20.0f, DimensionUnit::VP));
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    EXPECT_EQ(layoutProp->GetMinSizeValue(Dimension()), Dimension(20.0f, DimensionUnit::VP));
}

/**
 * @tc.name: BlankModelHeightFN
 * @tc.desc: Test BlankModelHeightFN
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelHeightFN, TestSize.Level1)
{
    auto frameNode = BlankModelNG::CreateFrameNode(204);
    EXPECT_NE(frameNode, nullptr);
    BlankModelNG::SetHeight(AceType::RawPtr(frameNode), Dimension(100.0f, DimensionUnit::VP));
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    EXPECT_EQ(layoutProp->GetHeightValue(Dimension()), Dimension(100.0f, DimensionUnit::VP));
}

/**
 * @tc.name: BlankModelColorFN
 * @tc.desc: Test BlankModelColorFN
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelColorFN, TestSize.Level1)
{
    auto frameNode = BlankModelNG::CreateFrameNode(205);
    EXPECT_NE(frameNode, nullptr);
    BlankModelNG::SetColor(AceType::RawPtr(frameNode), Color(Color::RED));
    auto paintProp = frameNode->GetPaintProperty<BlankPaintProperty>();
    EXPECT_NE(paintProp, nullptr);
    EXPECT_EQ(paintProp->GetColorValue(), Color(Color::RED));
}

/**
 * @tc.name: BlankModelColorFNRes
 * @tc.desc: Test BlankModelColorFNRes
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelColorFNRes, TestSize.Level1)
{
    auto frameNode = BlankModelNG::CreateFrameNode(206);
    EXPECT_NE(frameNode, nullptr);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    EXPECT_NO_FATAL_FAILURE(BlankModelNG::SetColor(AceType::RawPtr(frameNode), resObj));
}

/**
 * @tc.name: BlankModelResetResFN
 * @tc.desc: Test BlankModelResetResFN
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelResetResFN, TestSize.Level1)
{
    auto frameNode = BlankModelNG::CreateFrameNode(207);
    EXPECT_NE(frameNode, nullptr);
    EXPECT_NO_FATAL_FAILURE(BlankModelNG::ResetResObj(AceType::RawPtr(frameNode), "blank.color"));
}
/**
 * @tc.name: BlankPatternStandalone002
 * @tc.desc: Test BlankPattern::ToJsonValue with fast filter.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternStandalone002, TestSize.Level0)
{
    /**
     * @tc.steps: step1. call ToJsonValue with fast filter
     * @tc.expected: nothing is written to json.
     */
    BlankModelNG blank;
    blank.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<BlankPattern>();
    EXPECT_NE(pattern, nullptr);

    InspectorFilter fastFilter;
    fastFilter.AddFilterAttr("id");
    auto json = JsonUtil::Create(true);
    pattern->ToJsonValue(json, fastFilter);
    EXPECT_EQ(json->GetString("color"), "");
}
/**
 * @tc.name: BlankPatternTest008
 * @tc.desc: Test BeforeCreateLayoutWrapper: parent without parent node and flex parent without
 *           FlexLayoutProperty.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest008, TestSize.Level0)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    BlankModelNG flexHostModel;
    flexHostModel.Create();
    auto flexHost = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ViewStackProcessor::GetInstance()->PopContainer();

    BlankModelNG blank;
    blank.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<BlankPattern>();
    EXPECT_NE(pattern, nullptr);

    /**
     * @tc.steps: step1. call BeforeCreateLayoutWrapper without parent node
     * @tc.expected: return safely.
     */
    pattern->BeforeCreateLayoutWrapper();

    /**
     * @tc.steps: step2. add frame node to flex host whose layout property is not FlexLayoutProperty
     * @tc.expected: GetFlexDirection returns ROW and flex properties are set.
     */
    flexHost->AddChild(frameNode);
    pattern->BeforeCreateLayoutWrapper();

    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    const auto& flexItem = layoutProp->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_EQ(flexItem->GetAlignSelf().value_or(FlexAlign::AUTO), FlexAlign::STRETCH);
    EXPECT_EQ(flexItem->GetFlexGrow().value_or(0.0f), 1.0f);
}
/**
 * @tc.name: BlankPatternTest010
 * @tc.desc: Test BeforeCreateLayoutWrapper: parent Row, width-only ideal size.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest010, TestSize.Level0)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    auto row = CreateRow();
    auto rowFrameNode = row.first;

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    rowFrameNode->AddChild(frameNode);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    layoutProp->UpdateUserDefinedIdealSize(CalcSize(CalcLength(SMALL_ITEM_WIDTH), std::nullopt));

    /**
     * @tc.steps: step1. main axis has size but cross axis does not
     * @tc.expected: alignSelf is set to stretch and flexGrow is not set.
     */
    frameNode->GetPattern<BlankPattern>()->BeforeCreateLayoutWrapper();
    const auto& flexItem = layoutProp->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_TRUE(flexItem->HasAlignSelf());
    EXPECT_EQ(flexItem->GetAlignSelf().value_or(FlexAlign::AUTO), FlexAlign::STRETCH);
    EXPECT_FALSE(flexItem->HasFlexGrow());
}

/**
 * @tc.name: BlankPatternTest011
 * @tc.desc: Test BeforeCreateLayoutWrapper: parent Row, height-only ideal size and calc min width.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest011, TestSize.Level0)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    auto row = CreateRow();
    auto rowFrameNode = row.first;

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    rowFrameNode->AddChild(frameNode);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    layoutProp->UpdateUserDefinedIdealSize(CalcSize(std::nullopt, CalcLength(SMALL_BLANK_HEIGHT)));
    layoutProp->UpdateCalcMinSize(CalcSize(CalcLength(8.0f), std::nullopt));

    /**
     * @tc.steps: step1. cross axis has size and calc min size width is set
     * @tc.expected: flexGrow is set to one and alignSelf is not set.
     */
    frameNode->GetPattern<BlankPattern>()->BeforeCreateLayoutWrapper();
    const auto& flexItem = layoutProp->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_FALSE(flexItem->HasAlignSelf());
    EXPECT_TRUE(flexItem->HasFlexGrow());
    EXPECT_EQ(flexItem->GetFlexGrow().value_or(0.0f), 1.0f);
}

/**
 * @tc.name: BlankPatternTest012
 * @tc.desc: Test BeforeCreateLayoutWrapper: parent Row, both width and height ideal size.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest012, TestSize.Level0)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    auto row = CreateRow();
    auto rowFrameNode = row.first;

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    rowFrameNode->AddChild(frameNode);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    layoutProp->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(SMALL_ITEM_WIDTH), CalcLength(SMALL_BLANK_HEIGHT)));

    /**
     * @tc.steps: step1. both main axis and cross axis have size
     * @tc.expected: neither alignSelf nor flexGrow is set, calc min size is updated.
     */
    frameNode->GetPattern<BlankPattern>()->BeforeCreateLayoutWrapper();
    const auto& flexItem = layoutProp->GetFlexItemProperty();
    if (flexItem) {
        EXPECT_FALSE(flexItem->HasAlignSelf());
        EXPECT_FALSE(flexItem->HasFlexGrow());
    }
}

/**
 * @tc.name: BlankPatternTest013
 * @tc.desc: Test BeforeCreateLayoutWrapper: parent Column, height-only ideal size and calc min height.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest013, TestSize.Level0)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    auto column = CreateColumn();
    auto columnFrameNode = column.first;

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    columnFrameNode->AddChild(frameNode);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    layoutProp->UpdateUserDefinedIdealSize(CalcSize(std::nullopt, CalcLength(ROW_HEIGHT)));
    layoutProp->UpdateCalcMinSize(CalcSize(std::nullopt, CalcLength(8.0f)));

    /**
     * @tc.steps: step1. column main axis has size and calc min size height is set
     * @tc.expected: alignSelf is set to stretch and flexGrow is not set.
     */
    frameNode->GetPattern<BlankPattern>()->BeforeCreateLayoutWrapper();
    const auto& flexItem = layoutProp->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_TRUE(flexItem->HasAlignSelf());
    EXPECT_EQ(flexItem->GetAlignSelf().value_or(FlexAlign::AUTO), FlexAlign::STRETCH);
    EXPECT_FALSE(flexItem->HasFlexGrow());
}

/**
 * @tc.name: BlankPatternTest014
 * @tc.desc: Test BeforeCreateLayoutWrapper: parent Column, width-only ideal size.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest014, TestSize.Level0)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    auto column = CreateColumn();
    auto columnFrameNode = column.first;

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    columnFrameNode->AddChild(frameNode);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    layoutProp->UpdateUserDefinedIdealSize(CalcSize(CalcLength(SMALL_ITEM_WIDTH), std::nullopt));

    /**
     * @tc.steps: step1. column cross axis has size but main axis does not
     * @tc.expected: flexGrow is set to one and alignSelf is not set, calc min size is updated.
     */
    frameNode->GetPattern<BlankPattern>()->BeforeCreateLayoutWrapper();
    const auto& flexItem = layoutProp->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_FALSE(flexItem->HasAlignSelf());
    EXPECT_TRUE(flexItem->HasFlexGrow());
    EXPECT_EQ(flexItem->GetFlexGrow().value_or(0.0f), 1.0f);
}

/**
 * @tc.name: BlankPatternTest015
 * @tc.desc: Test BeforeCreateLayoutWrapper: parent Column, calc min size without self ideal size.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest015, TestSize.Level0)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    auto column = CreateColumn();
    auto columnFrameNode = column.first;

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    columnFrameNode->AddChild(frameNode);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);
    layoutProp->UpdateCalcMinSize(CalcSize(CalcLength(8.0f), CalcLength(9.0f)));

    /**
     * @tc.steps: step1. calc constraint exists but self ideal size is not set
     * @tc.expected: both alignSelf and flexGrow are set.
     */
    frameNode->GetPattern<BlankPattern>()->BeforeCreateLayoutWrapper();
    const auto& flexItem = layoutProp->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_EQ(flexItem->GetAlignSelf().value_or(FlexAlign::AUTO), FlexAlign::STRETCH);
    EXPECT_EQ(flexItem->GetFlexGrow().value_or(0.0f), 1.0f);
}

/**
 * @tc.name: BlankPatternTest016
 * @tc.desc: Test BeforeCreateLayoutWrapper: flex parent without flex direction.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankPatternTest016, TestSize.Level0)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(10);
    auto flexFrameNode = FrameNode::CreateFrameNode(V2::FLEX_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));

    BlankModelNG blank;
    blank.Create();
    blank.SetBlankMin(BLANK_MIN);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    flexFrameNode->AddChild(frameNode);
    auto layoutProp = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProp, nullptr);

    /**
     * @tc.steps: step1. flex parent without direction setting, call BeforeCreateLayoutWrapper
     * @tc.expected: GetFlexDirection falls back to ROW and properties are set.
     */
    frameNode->GetPattern<BlankPattern>()->BeforeCreateLayoutWrapper();
    const auto& flexItem = layoutProp->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_EQ(flexItem->GetAlignSelf().value_or(FlexAlign::AUTO), FlexAlign::STRETCH);
    EXPECT_EQ(flexItem->GetFlexGrow().value_or(0.0f), 1.0f);
}

// =====================================================================================
// Branch coverage supplements for BlankModelNG
// =====================================================================================
} // namespace OHOS::Ace::NG
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
namespace OHOS::Ace::NG {

/**
 * @tc.name: BlankModelCreateAPI9Properties001
 * @tc.desc: Test Create with API9 sets default flex properties.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelCreateAPI9Properties001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_9);
    BlankModelNG model;
    model.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    const auto& flexItem = layoutProperty->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_EQ(flexItem->GetFlexGrow().value_or(0.0f), 1.0f);
    EXPECT_EQ(flexItem->GetFlexShrink().value_or(1.0f), 0.0f);
    EXPECT_EQ(flexItem->GetAlignSelf().value_or(FlexAlign::AUTO), FlexAlign::STRETCH);
    EXPECT_EQ(layoutProperty->GetHeightValue(Dimension()), Dimension(0.0, DimensionUnit::VP));
}
/**
 * @tc.name: BlankModelCreateFrameNodeAPI9Properties001
 * @tc.desc: Test static CreateFrameNode with API9 sets flex properties.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelCreateFrameNodeAPI9Properties001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_9);
    auto frameNode = BlankModelNG::CreateFrameNode(300);
    EXPECT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    const auto& flexItem = layoutProperty->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_EQ(flexItem->GetFlexGrow().value_or(0.0f), 1.0f);
    EXPECT_EQ(flexItem->GetFlexShrink().value_or(1.0f), 0.0f);
    EXPECT_EQ(flexItem->GetAlignSelf().value_or(FlexAlign::AUTO), FlexAlign::STRETCH);
    EXPECT_EQ(layoutProperty->GetHeightValue(Dimension()), Dimension(0.0, DimensionUnit::VP));
}

/**
 * @tc.name: BlankModelSetBlankMinAPI9FlexBasis001
 * @tc.desc: Test member SetBlankMin with API9 updates MinSize and FlexBasis.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetBlankMinAPI9FlexBasis001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_9);
    BlankModelNG model;
    model.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(frameNode, nullptr);
    model.SetBlankMin(BLANK_MIN);
    auto layoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetMinSizeValue(Dimension()), BLANK_MIN);
    const auto& flexItem = layoutProperty->GetFlexItemProperty();
    EXPECT_NE(flexItem, nullptr);
    EXPECT_TRUE(flexItem->GetFlexBasis().has_value());
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelSetBlankMinAPI10NoFlexBasis001
 * @tc.desc: Test member SetBlankMin with API10 updates MinSize only.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetBlankMinAPI10NoFlexBasis001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    BlankModelNG model;
    model.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(frameNode, nullptr);
    model.SetBlankMin(BLANK_MIN);
    auto layoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetMinSizeValue(Dimension()), BLANK_MIN);
    EXPECT_FALSE(layoutProperty->GetFlexItemProperty());
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelSetBlankMinNegativeClamp001
 * @tc.desc: Test member SetBlankMin with negative value is clamped to zero.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetBlankMinNegativeClamp001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    BlankModelNG model;
    model.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(frameNode, nullptr);
    frameNode->AttachToMainTree();
    // negative LPX value: clamped to 0 VP and no LPX attribute registered
    model.SetBlankMin(Dimension(-10.0f, DimensionUnit::LPX));
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 0u);
    auto layoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetMinSizeValue(Dimension()), Dimension(0.0, DimensionUnit::VP));
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelSetBlankMinFNNegative001
 * @tc.desc: Test static SetBlankMin with negative value is clamped to zero.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetBlankMinFNNegative001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    auto frameNode = BlankModelNG::CreateFrameNode(301);
    EXPECT_NE(frameNode, nullptr);
    BlankModelNG::SetBlankMin(AceType::RawPtr(frameNode), NEGATIVE_BLANK_MIN);
    auto layoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetMinSizeValue(Dimension()), Dimension(0.0, DimensionUnit::VP));
}

/**
 * @tc.name: BlankModelSetBlankMinFNLPX001
 * @tc.desc: Test static SetBlankMin with LPX unit registers/unregisters attribute.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetBlankMinFNLPX001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    auto frameNode = BlankModelNG::CreateFrameNode(302);
    EXPECT_NE(frameNode, nullptr);
    frameNode->AttachToMainTree();
    BlankModelNG::SetBlankMin(AceType::RawPtr(frameNode), Dimension(10.0f, DimensionUnit::LPX));
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 1u);
    BlankModelNG::SetBlankMin(AceType::RawPtr(frameNode), Dimension(10.0f, DimensionUnit::VP));
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 0u);
}

/**
 * @tc.name: BlankModelSetHeightFNLPX001
 * @tc.desc: Test static SetHeight with LPX unit registers/unregisters attribute.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetHeightFNLPX001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    auto frameNode = BlankModelNG::CreateFrameNode(303);
    EXPECT_NE(frameNode, nullptr);
    frameNode->AttachToMainTree();
    BlankModelNG::SetHeight(AceType::RawPtr(frameNode), Dimension(10.0f, DimensionUnit::LPX));
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 1u);
    BlankModelNG::SetHeight(AceType::RawPtr(frameNode), Dimension(10.0f, DimensionUnit::VP));
    EXPECT_EQ(frameNode->lpxAttributes_.size(), 0u);
}

/**
 * @tc.name: BlankModelSetColorResCacheFlow001
 * @tc.desc: Test member SetColor(resObj) cache miss then cache hit flow.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetColorResCacheFlow001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    BlankModelNG model;
    model.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<BlankPattern>();
    EXPECT_NE(pattern, nullptr);
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>("bundle", "module", 0);

    // first call: cache miss -> parse and add cache
    model.SetColor(resObj);
    std::string cached = pattern->GetResCacheMapByKey("blank.color");
    EXPECT_NE(cached, "");

    // second call: cache hit -> color built from cached string
    model.SetColor(resObj);
    auto paintProperty = frameNode->GetPaintProperty<BlankPaintProperty>();
    EXPECT_NE(paintProperty, nullptr);
    EXPECT_TRUE(paintProperty->HasColor());
    ViewStackProcessor::GetInstance()->PopContainer();
}

/**
 * @tc.name: BlankModelSetColorFNCacheFlow001
 * @tc.desc: Test static SetColor(frameNode, resObj) with pre-populated cache.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetColorFNCacheFlow001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    auto frameNode = BlankModelNG::CreateFrameNode(304);
    EXPECT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<BlankPattern>();
    EXPECT_NE(pattern, nullptr);
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>();
    // pre-populate cache -> hit branch, color parsed from cached string
    pattern->AddResCache("blank.color", "#FF0000FF");
    BlankModelNG::SetColor(AceType::RawPtr(frameNode), resObj);
    auto paintProperty = frameNode->GetPaintProperty<BlankPaintProperty>();
    EXPECT_NE(paintProperty, nullptr);
    EXPECT_TRUE(paintProperty->HasColor());
    EXPECT_EQ(paintProperty->GetColorValue(Color(Color::WHITE)), Color(Color::BLUE));
}

/**
 * @tc.name: BlankModelSetColorFNNonBlankNode001
 * @tc.desc: Test static SetColor(resObj) on non-blank node returns early.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetColorFNNonBlankNode001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    auto rowNode = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    EXPECT_NE(rowNode, nullptr);
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>();
    // GetPattern<BlankPattern> is null on a row node -> early return
    BlankModelNG::SetColor(AceType::RawPtr(rowNode), resObj);
}
/**
 * @tc.name: BlankModelResetResObjFNConfigTrue001
 * @tc.desc: Test static ResetResObj with ConfigChangePerform enabled on non-blank node.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelResetResObjFNConfigTrue001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    auto rowNode = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<LinearLayoutPattern>(false));
    EXPECT_NE(rowNode, nullptr);
    g_isConfigChangePerform = true;
    // GetPattern<BlankPattern> is null -> early return inside config-change branch
    BlankModelNG::ResetResObj(AceType::RawPtr(rowNode), "blank.color");
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: BlankModelResetResObjFNConfigFalse001
 * @tc.desc: Test static ResetResObj with ConfigChangePerform disabled returns early.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelResetResObjFNConfigFalse001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    g_isConfigChangePerform = false;
    auto frameNode = BlankModelNG::CreateFrameNode(305);
    EXPECT_NE(frameNode, nullptr);
    BlankModelNG::ResetResObj(AceType::RawPtr(frameNode), "blank.color");
}

/**
 * @tc.name: BlankModelSetBlankMinFNAPI10NoFlexBasis001
 * @tc.desc: Test static SetBlankMin with API10 does not set FlexBasis.
 * @tc.type: FUNC
 * @tc.target: blank_model_ng.cpp:1:0
 */
HWTEST_F(BlankTestNg, BlankModelSetBlankMinFNAPI10NoFlexBasis001, TestSize.Level1)
{
    PipelineBase::GetCurrentContext()->SetMinPlatformVersion(PLATFORM_VERSION_10);
    auto frameNode = BlankModelNG::CreateFrameNode(306);
    EXPECT_NE(frameNode, nullptr);
    BlankModelNG::SetBlankMin(AceType::RawPtr(frameNode), Dimension(15.0f, DimensionUnit::VP));
    auto layoutProperty = frameNode->GetLayoutProperty<BlankLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetMinSizeValue(Dimension()), Dimension(15.0f, DimensionUnit::VP));
    EXPECT_FALSE(layoutProperty->GetFlexItemProperty());
}
} // namespace OHOS::Ace::NG
