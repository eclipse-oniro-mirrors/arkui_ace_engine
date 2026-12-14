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

#include "test/unittest/core/pattern/flex/flex_base_test_ng.h"

#include "base/geometry/dimension.h"
#include "core/components/common/layout/constants.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t ALIGN_VALUE = 1;
constexpr double SPACE_POSITIVE = 10.0;
constexpr double SPACE_NEGATIVE = -1.0;
} // namespace

/**
 * @tc.name: FlexModelNgInstanceSettersNoStack001
 * @tc.desc: Call every instance setter with an empty view stack to cover the null-frame guards.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgInstanceSettersNoStack001, TestSize.Level1)
{
    FlexModelNG model;
    model.SetDirection(FlexDirection::COLUMN);
    model.SetWrapDirection(WrapDirection::VERTICAL);
    model.SetMainAxisAlign(FlexAlign::FLEX_END);
    model.SetWrapMainAlignment(WrapAlignment::END);
    model.SetCrossAxisAlign(FlexAlign::BASELINE);
    model.SetWrapCrossAlignment(WrapAlignment::END);
    model.SetWrapAlignment(WrapAlignment::CENTER);
    model.SetAlignItems(ALIGN_VALUE);
    model.SetJustifyContent(ALIGN_VALUE);
    model.SetAlignContent(ALIGN_VALUE);
    model.SetMainSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    model.SetCrossSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    model.SetMainSpace(std::nullopt);
    model.SetCrossSpace(std::nullopt);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
}

/**
 * @tc.name: FlexModelNgInstanceSettersFlexStack002
 * @tc.desc: Call every instance setter with a flex frame on the stack to cover property updates.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgInstanceSettersFlexStack002, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        model.SetWrapDirection(WrapDirection::VERTICAL);
        model.SetMainAxisAlign(FlexAlign::FLEX_END);
        model.SetWrapMainAlignment(WrapAlignment::END);
        model.SetCrossAxisAlign(FlexAlign::BASELINE);
        model.SetWrapCrossAlignment(WrapAlignment::END);
        model.SetWrapAlignment(WrapAlignment::CENTER);
        model.SetAlignItems(ALIGN_VALUE);
        model.SetJustifyContent(ALIGN_VALUE);
        model.SetAlignContent(ALIGN_VALUE);
        model.SetMainSpace(Dimension(SPACE_NEGATIVE, DimensionUnit::PX));
        model.SetCrossSpace(Dimension(SPACE_NEGATIVE, DimensionUnit::PX));
        model.SetMainSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
        model.SetCrossSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    });
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::AUTO), static_cast<FlexAlign>(ALIGN_VALUE));
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::AUTO), static_cast<FlexAlign>(ALIGN_VALUE));
    auto space = layoutProperty->GetSpaceValue(Dimension(0.0, DimensionUnit::PX));
    EXPECT_DOUBLE_EQ(space.Value(), SPACE_POSITIVE);
    auto crossSpace = layoutProperty->GetCrossSpaceValue(Dimension(0.0, DimensionUnit::PX));
    EXPECT_DOUBLE_EQ(crossSpace.Value(), SPACE_POSITIVE);
}

/**
 * @tc.name: FlexModelNgInstanceSettersWrapStack003
 * @tc.desc: Call wrap-specific setters with a wrap frame on the stack to cover wrap branches.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgInstanceSettersWrapStack003, TestSize.Level1)
{
    auto frameNode = CreateFlexWrapRow([](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
        model.SetWrapMainAlignment(WrapAlignment::END);
        model.SetWrapCrossAlignment(WrapAlignment::END);
        model.SetWrapAlignment(WrapAlignment::CENTER);
        model.SetAlignItems(ALIGN_VALUE);
        model.SetJustifyContent(ALIGN_VALUE);
        model.SetAlignContent(ALIGN_VALUE);
        model.SetMainSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
        model.SetCrossSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    });
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetWrapDirectionValue(WrapDirection::HORIZONTAL), WrapDirection::VERTICAL);
    EXPECT_EQ(layoutProperty->GetMainAlignmentValue(WrapAlignment::START), static_cast<WrapAlignment>(ALIGN_VALUE));
    EXPECT_EQ(layoutProperty->GetCrossAlignmentValue(WrapAlignment::START), static_cast<WrapAlignment>(ALIGN_VALUE));
    EXPECT_EQ(layoutProperty->GetAlignmentValue(WrapAlignment::START), static_cast<WrapAlignment>(ALIGN_VALUE));
}

/**
 * @tc.name: FlexModelNgCreateRepeatOnSameNode004
 * @tc.desc: Repeat CreateFlexRow / CreateWrap on an existing node to cover the push-and-return path.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgCreateRepeatOnSameNode004, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(nodeId);
    FlexModelNG model;
    model.CreateFlexRow();
    ViewStackProcessor::GetInstance()->PopContainer();

    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(nodeId);
    model.CreateFlexRow();
    ViewStackProcessor::GetInstance()->PopContainer();

    auto frameNode = FrameNode::GetFrameNode(V2::FLEX_ETS_TAG, nodeId);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<FlexLayoutPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_FALSE(pattern->GetIsWrap());

    auto wrapNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(wrapNodeId);
    FlexModelNG wrapModel;
    wrapModel.CreateWrap();
    ViewStackProcessor::GetInstance()->PopContainer();

    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(wrapNodeId);
    wrapModel.CreateWrap();
    ViewStackProcessor::GetInstance()->PopContainer();

    auto wrapNode = FrameNode::GetFrameNode(V2::FLEX_ETS_TAG, wrapNodeId);
    ASSERT_NE(wrapNode, nullptr);
    auto wrapPattern = wrapNode->GetPattern<FlexLayoutPattern>();
    ASSERT_NE(wrapPattern, nullptr);
    EXPECT_TRUE(wrapPattern->GetIsWrap());
}

/**
 * @tc.name: FlexModelNgStaticNodeApisFlex005
 * @tc.desc: Cover the static node-based setters and getters on a non-wrap flex node.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgStaticNodeApisFlex005, TestSize.Level1)
{
    auto flexNode = CreateFlexRow(nullptr);
    ASSERT_NE(flexNode, nullptr);
    auto* rawNode = AceType::RawPtr(flexNode);

    FlexModelNG::SetFlexRow(nullptr);
    FlexModelNG::SetFlexDirection(nullptr, FlexDirection::COLUMN);
    FlexModelNG::SetMainSpace(nullptr, Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    FlexModelNG::SetCrossSpace(nullptr, Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    EXPECT_DOUBLE_EQ(FlexModelNG::GetFlexMainSpace(nullptr), 0.0);
    EXPECT_DOUBLE_EQ(FlexModelNG::GetFlexCrossSpace(nullptr), 0.0);

    FlexModelNG::SetFlexRow(rawNode);
    FlexModelNG::SetFlexDirection(rawNode, FlexDirection::COLUMN);
    FlexModelNG::SetFlexJustifyContent(rawNode, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignItems(rawNode, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignContent(rawNode, ALIGN_VALUE);
    FlexModelNG::SetMainSpace(rawNode, Dimension(SPACE_NEGATIVE, DimensionUnit::PX));
    FlexModelNG::SetMainSpace(rawNode, std::nullopt);
    FlexModelNG::SetMainSpace(rawNode, Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    FlexModelNG::SetCrossSpace(rawNode, Dimension(SPACE_POSITIVE, DimensionUnit::PX));

    auto layoutProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);
    EXPECT_EQ(FlexModelNG::GetFlexWrap(rawNode), static_cast<int>(FlexWrap::NO_WRAP));
    EXPECT_EQ(FlexModelNG::GetFlexDirection(rawNode), static_cast<int>(FlexDirection::COLUMN));
    EXPECT_NE(FlexModelNG::GetFlexJustifyContent(rawNode), static_cast<int>(FlexAlign::AUTO));
    EXPECT_NE(FlexModelNG::GetFlexAlignItems(rawNode), static_cast<int>(FlexAlign::AUTO));
    EXPECT_EQ(FlexModelNG::GetFlexAlignContent(rawNode), 0);
    EXPECT_DOUBLE_EQ(FlexModelNG::GetFlexMainSpace(rawNode), SPACE_POSITIVE);
    EXPECT_DOUBLE_EQ(FlexModelNG::GetFlexCrossSpace(rawNode), SPACE_POSITIVE);
}

/**
 * @tc.name: FlexModelNgStaticNodeApisWrap006
 * @tc.desc: Cover the static node-based setters and getters on a wrap node, including wrap directions.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgStaticNodeApisWrap006, TestSize.Level1)
{
    auto wrapNode = CreateFlexWrapRow(nullptr);
    ASSERT_NE(wrapNode, nullptr);
    auto* rawNode = AceType::RawPtr(wrapNode);

    FlexModelNG::SetFlexWrap(nullptr);
    FlexModelNG::SetFlexWrapDirection(nullptr, WrapDirection::VERTICAL);

    FlexModelNG::SetFlexWrap(rawNode);
    FlexModelNG::SetFlexWrapDirection(rawNode, WrapDirection::HORIZONTAL);
    FlexModelNG::SetFlexJustifyContent(rawNode, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignItems(rawNode, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignContent(rawNode, ALIGN_VALUE);

    EXPECT_EQ(FlexModelNG::GetFlexWrap(rawNode), static_cast<int>(FlexWrap::WRAP));
    FlexModelNG::SetFlexWrapDirection(rawNode, WrapDirection::VERTICAL_REVERSE);
    EXPECT_EQ(FlexModelNG::GetFlexWrap(rawNode), static_cast<int>(FlexWrap::WRAP_REVERSE));
    EXPECT_NE(FlexModelNG::GetFlexJustifyContent(rawNode), static_cast<int>(WrapAlignment::START));
    EXPECT_NE(FlexModelNG::GetFlexAlignItems(rawNode), static_cast<int>(WrapAlignment::START));
    EXPECT_NE(FlexModelNG::GetFlexAlignContent(rawNode), static_cast<int>(WrapAlignment::START));
    FlexModelNG::SetMainSpace(rawNode, Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    FlexModelNG::SetCrossSpace(rawNode, Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    EXPECT_DOUBLE_EQ(FlexModelNG::GetFlexMainSpace(rawNode), SPACE_POSITIVE);
    EXPECT_DOUBLE_EQ(FlexModelNG::GetFlexCrossSpace(rawNode), SPACE_POSITIVE);

    FlexModelNG::SetFlexRow(rawNode);
    EXPECT_EQ(FlexModelNG::GetFlexWrap(rawNode), static_cast<int>(FlexWrap::NO_WRAP));
}

/**
 * @tc.name: FlexModelNgIdempotentSetters007
 * @tc.desc: Re-setting the same values hits the value-unchanged arms of every setter flavor.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgIdempotentSetters007, TestSize.Level1)
{
    // stack setters: creation defaults then same-value repeats
    auto flexNode = CreateFlexRow([](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetDirection(FlexDirection::ROW);
        model.SetMainAxisAlign(FlexAlign::FLEX_START);
        model.SetMainAxisAlign(FlexAlign::FLEX_START);
        model.SetCrossAxisAlign(FlexAlign::FLEX_START);
        model.SetCrossAxisAlign(FlexAlign::FLEX_START);
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        model.SetWrapMainAlignment(WrapAlignment::START);
        model.SetWrapMainAlignment(WrapAlignment::START);
        model.SetWrapCrossAlignment(WrapAlignment::START);
        model.SetWrapCrossAlignment(WrapAlignment::START);
        model.SetWrapAlignment(WrapAlignment::START);
        model.SetWrapAlignment(WrapAlignment::START);
        model.SetAlignItems(ALIGN_VALUE);
        model.SetAlignItems(ALIGN_VALUE);
        model.SetJustifyContent(ALIGN_VALUE);
        model.SetJustifyContent(ALIGN_VALUE);
        model.SetAlignContent(ALIGN_VALUE);
        model.SetAlignContent(ALIGN_VALUE);
        model.SetMainSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
        model.SetMainSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
        model.SetCrossSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
        model.SetCrossSpace(Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    });
    ASSERT_NE(flexNode, nullptr);

    // wrap creation defaults re-set on the stack
    auto wrapNode = CreateFlexWrapRow([](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        model.SetWrapMainAlignment(WrapAlignment::START);
        model.SetWrapMainAlignment(WrapAlignment::START);
        model.SetWrapCrossAlignment(WrapAlignment::START);
        model.SetWrapCrossAlignment(WrapAlignment::START);
        model.SetWrapAlignment(WrapAlignment::START);
        model.SetWrapAlignment(WrapAlignment::START);
    });
    ASSERT_NE(wrapNode, nullptr);

    auto* rawNode = AceType::RawPtr(flexNode);
    // node setters with defaults already stored: value-unchanged arms
    FlexModelNG::SetFlexRow(rawNode);
    FlexModelNG::SetFlexRow(rawNode);
    FlexModelNG::SetFlexDirection(rawNode, FlexDirection::ROW);
    FlexModelNG::SetFlexDirection(rawNode, FlexDirection::ROW);
    FlexModelNG::SetFlexWrapDirection(rawNode, WrapDirection::HORIZONTAL);
    FlexModelNG::SetFlexWrapDirection(rawNode, WrapDirection::HORIZONTAL);
    FlexModelNG::SetFlexJustifyContent(rawNode, ALIGN_VALUE);
    FlexModelNG::SetFlexJustifyContent(rawNode, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignItems(rawNode, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignItems(rawNode, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignContent(rawNode, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignContent(rawNode, ALIGN_VALUE);
    FlexModelNG::SetMainSpace(rawNode, Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    FlexModelNG::SetMainSpace(rawNode, Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    FlexModelNG::SetCrossSpace(rawNode, Dimension(SPACE_POSITIVE, DimensionUnit::PX));
    FlexModelNG::SetCrossSpace(rawNode, Dimension(SPACE_POSITIVE, DimensionUnit::PX));

    // wrap node: wrap branches of the mixed setters take unchanged arms too
    auto* rawWrap = AceType::RawPtr(wrapNode);
    FlexModelNG::SetFlexWrap(rawWrap);
    FlexModelNG::SetFlexWrap(rawWrap);
    FlexModelNG::SetFlexWrapDirection(rawWrap, WrapDirection::HORIZONTAL);
    FlexModelNG::SetFlexWrapDirection(rawWrap, WrapDirection::HORIZONTAL);
    FlexModelNG::SetFlexJustifyContent(rawWrap, ALIGN_VALUE);
    FlexModelNG::SetFlexJustifyContent(rawWrap, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignItems(rawWrap, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignItems(rawWrap, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignContent(rawWrap, ALIGN_VALUE);
    FlexModelNG::SetFlexAlignContent(rawWrap, ALIGN_VALUE);
}
/**
 * @tc.name: FlexModelNgEqualValueSetters004
 * @tc.desc: Setting the flex and wrap attributes to their current values keeps the
 *           equal-value early return arms covered.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgEqualValueSetters004, TestSize.Level1)
{
    auto frameNode = CreateFlexRow([](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW);
        model.SetMainAxisAlign(FlexAlign::FLEX_START);
        model.SetCrossAxisAlign(FlexAlign::FLEX_START);
    });
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFlexDirection().value_or(FlexDirection::ROW), FlexDirection::ROW);

    auto wrapNode = CreateFlexWrapRow([](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        model.SetWrapAlignment(WrapAlignment::START);
        model.SetWrapMainAlignment(WrapAlignment::START);
        model.SetWrapCrossAlignment(WrapAlignment::START);
    });
    ASSERT_NE(wrapNode, nullptr);
    auto wrapProperty = wrapNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(wrapProperty, nullptr);
    EXPECT_EQ(wrapProperty->GetWrapDirection().value_or(WrapDirection::VERTICAL),
        WrapDirection::HORIZONTAL);
}

} // namespace OHOS::Ace::NG
