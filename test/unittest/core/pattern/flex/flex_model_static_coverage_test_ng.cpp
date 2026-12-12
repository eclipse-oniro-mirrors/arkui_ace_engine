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

#include "test/unittest/core/pattern/flex/flex_base_test_ng.h"

#include "core/pipeline/base/element_register.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/flex/flex_model_ng_static.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr double FLEX_TEST_MAIN_SPACE = 5.0;
constexpr double FLEX_TEST_CROSS_SPACE = 6.0;
} // namespace

/**
 * @tc.name: FlexModelNgPropertySetterBattery001
 * @tc.desc: Test all ViewStackProcessor based FlexModelNG property setters.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgPropertySetterBattery001, TestSize.Level1)
{
    auto flexNode = CreateFlexRow([](FlexModelNG model) {
        model.SetDirection(FlexDirection::ROW_REVERSE);
        model.SetWrapDirection(WrapDirection::VERTICAL_REVERSE);
        model.SetMainAxisAlign(FlexAlign::CENTER);
        model.SetWrapMainAlignment(WrapAlignment::CENTER);
        model.SetCrossAxisAlign(FlexAlign::STRETCH);
        model.SetWrapCrossAlignment(WrapAlignment::STRETCH);
        model.SetWrapAlignment(WrapAlignment::END);
    });
    ASSERT_NE(flexNode, nullptr);
    auto layoutProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::ROW_REVERSE);
    EXPECT_EQ(layoutProperty->GetWrapDirectionValue(WrapDirection::HORIZONTAL), WrapDirection::VERTICAL_REVERSE);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::CENTER);
    EXPECT_EQ(layoutProperty->GetMainAlignmentValue(WrapAlignment::START), WrapAlignment::CENTER);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::STRETCH);
    EXPECT_EQ(layoutProperty->GetCrossAlignmentValue(WrapAlignment::START), WrapAlignment::STRETCH);
    EXPECT_EQ(layoutProperty->GetAlignmentValue(WrapAlignment::START), WrapAlignment::END);
}

/**
 * @tc.name: FlexModelNgIntSetterOnFlex002
 * @tc.desc: Test SetAlignItems/SetJustifyContent/SetAlignContent on non wrap flex node.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgIntSetterOnFlex002, TestSize.Level1)
{
    auto flexNode = CreateFlexRow([](FlexModelNG model) {
        model.SetAlignItems(static_cast<int32_t>(FlexAlign::CENTER));
        model.SetJustifyContent(static_cast<int32_t>(FlexAlign::SPACE_AROUND));
        model.SetAlignContent(static_cast<int32_t>(WrapAlignment::CENTER));
    });
    ASSERT_NE(flexNode, nullptr);
    auto layoutProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::CENTER);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::SPACE_AROUND);
    EXPECT_EQ(layoutProperty->GetAlignmentValue(WrapAlignment::START), WrapAlignment::START);
}

/**
 * @tc.name: FlexModelNgIntSetterOnWrap003
 * @tc.desc: Test SetAlignItems/SetJustifyContent/SetAlignContent on wrap node.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgIntSetterOnWrap003, TestSize.Level1)
{
    auto wrapNode = CreateFlexWrapRow([](FlexModelNG model) {
        model.SetAlignItems(static_cast<int32_t>(WrapAlignment::SPACE_AROUND));
        model.SetJustifyContent(static_cast<int32_t>(WrapAlignment::SPACE_BETWEEN));
        model.SetAlignContent(static_cast<int32_t>(WrapAlignment::CENTER));
    });
    ASSERT_NE(wrapNode, nullptr);
    auto layoutProperty = wrapNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetCrossAlignmentValue(WrapAlignment::START), WrapAlignment::SPACE_AROUND);
    EXPECT_EQ(layoutProperty->GetMainAlignmentValue(WrapAlignment::START), WrapAlignment::SPACE_BETWEEN);
    EXPECT_EQ(layoutProperty->GetAlignmentValue(WrapAlignment::START), WrapAlignment::CENTER);
}

/**
 * @tc.name: FlexModelNgSetterWithoutFrame004
 * @tc.desc: Test int setters when no main frame node is on the stack.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgSetterWithoutFrame004, TestSize.Level1)
{
    FlexModelNG model;
    model.SetAlignItems(static_cast<int32_t>(FlexAlign::CENTER));
    model.SetJustifyContent(static_cast<int32_t>(FlexAlign::CENTER));
    model.SetAlignContent(static_cast<int32_t>(WrapAlignment::CENTER));
    model.SetDirection(FlexDirection::ROW_REVERSE);
    model.SetWrapDirection(WrapDirection::VERTICAL_REVERSE);
    model.SetMainAxisAlign(FlexAlign::CENTER);
    model.SetWrapMainAlignment(WrapAlignment::CENTER);
    model.SetCrossAxisAlign(FlexAlign::STRETCH);
    model.SetWrapCrossAlignment(WrapAlignment::STRETCH);
    model.SetWrapAlignment(WrapAlignment::END);
    model.SetMainSpace(Dimension(FLEX_TEST_MAIN_SPACE, DimensionUnit::VP));
    model.SetCrossSpace(Dimension(FLEX_TEST_CROSS_SPACE, DimensionUnit::VP));

    // frame-less calls are safe no-ops; a later scoped setter still applies
    auto wrapNode = CreateFlexWrapRow([](FlexModelNG model) {
        model.SetAlignItems(static_cast<int32_t>(WrapAlignment::SPACE_AROUND));
    });
    ASSERT_NE(wrapNode, nullptr);
    auto wrapLayoutProperty = wrapNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(wrapLayoutProperty, nullptr);
    EXPECT_EQ(wrapLayoutProperty->GetCrossAlignmentValue(WrapAlignment::START), WrapAlignment::Center);
}

/**
 * @tc.name: FlexModelNgNodeSetterFlex005
 * @tc.desc: Test static node based setters on a non wrap flex node.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgNodeSetterFlex005, TestSize.Level1)
{
    auto flexNode = CreateFlexRow(nullptr);
    ASSERT_NE(flexNode, nullptr);
    auto* node = AceType::RawPtr(flexNode);
    FlexModelNG::SetFlexDirection(node, FlexDirection::COLUMN);
    FlexModelNG::SetFlexWrapDirection(node, WrapDirection::HORIZONTAL_REVERSE);
    FlexModelNG::SetFlexJustifyContent(node, static_cast<int32_t>(FlexAlign::SPACE_BETWEEN));
    FlexModelNG::SetFlexAlignItems(node, static_cast<int32_t>(FlexAlign::STRETCH));
    FlexModelNG::SetFlexAlignContent(node, static_cast<int32_t>(WrapAlignment::SPACE_AROUND));
    auto layoutProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);
    EXPECT_EQ(layoutProperty->GetWrapDirectionValue(WrapDirection::HORIZONTAL), WrapDirection::HORIZONTAL_REVERSE);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::SPACE_BETWEEN);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::STRETCH);
    EXPECT_EQ(layoutProperty->GetAlignmentValue(WrapAlignment::START), WrapAlignment::START);
}

/**
 * @tc.name: FlexModelNgNodeSetterWrap006
 * @tc.desc: Test static node based setters on a wrap node.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgNodeSetterWrap006, TestSize.Level1)
{
    auto wrapNode = CreateFlexWrapRow(nullptr);
    ASSERT_NE(wrapNode, nullptr);
    auto* node = AceType::RawPtr(wrapNode);
    FlexModelNG::SetFlexDirection(node, FlexDirection::ROW_REVERSE);
    FlexModelNG::SetFlexWrapDirection(node, WrapDirection::VERTICAL);
    FlexModelNG::SetFlexJustifyContent(node, static_cast<int32_t>(WrapAlignment::SPACE_EVENLY));
    FlexModelNG::SetFlexAlignItems(node, static_cast<int32_t>(WrapAlignment::STRETCH));
    FlexModelNG::SetFlexAlignContent(node, static_cast<int32_t>(WrapAlignment::END));
    auto layoutProperty = wrapNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::ROW_REVERSE);
    EXPECT_EQ(layoutProperty->GetWrapDirectionValue(WrapDirection::HORIZONTAL), WrapDirection::VERTICAL);
    EXPECT_EQ(layoutProperty->GetMainAlignmentValue(WrapAlignment::START), WrapAlignment::SPACE_EVENLY);
    EXPECT_EQ(layoutProperty->GetCrossAlignmentValue(WrapAlignment::START), WrapAlignment::STRETCH);
    EXPECT_EQ(layoutProperty->GetAlignmentValue(WrapAlignment::START), WrapAlignment::END);
}

/**
 * @tc.name: FlexModelNgSetFlexRowAndWrap007
 * @tc.desc: Test SetFlexRow/SetFlexWrap mode conversion on existing nodes.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgSetFlexRowAndWrap007, TestSize.Level1)
{
    auto flexNode = CreateFlexRow(nullptr);
    auto wrapNode = CreateFlexWrapRow(nullptr);
    ASSERT_NE(flexNode, nullptr);
    ASSERT_NE(wrapNode, nullptr);

    FlexModelNG::SetFlexRow(AceType::RawPtr(wrapNode));
    auto wrapPattern = wrapNode->GetPattern<FlexLayoutPattern>();
    ASSERT_NE(wrapPattern, nullptr);
    EXPECT_FALSE(wrapPattern->GetIsWrap());
    auto wrapProperty = wrapNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(wrapProperty, nullptr);
    EXPECT_EQ(wrapProperty->GetFlexDirectionValue(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_EQ(wrapProperty->GetMainAxisAlignValue(FlexAlign::AUTO), FlexAlign::FLEX_START);
    EXPECT_EQ(wrapProperty->GetCrossAxisAlignValue(FlexAlign::AUTO), FlexAlign::FLEX_START);

    FlexModelNG::SetFlexWrap(AceType::RawPtr(flexNode));
    auto flexPattern = flexNode->GetPattern<FlexLayoutPattern>();
    ASSERT_NE(flexPattern, nullptr);
    EXPECT_TRUE(flexPattern->GetIsWrap());
    auto flexProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(flexProperty, nullptr);
    EXPECT_EQ(flexProperty->GetWrapDirectionValue(WrapDirection::VERTICAL), WrapDirection::HORIZONTAL);
    EXPECT_EQ(flexProperty->GetAlignmentValue(WrapAlignment::END), WrapAlignment::START);
    EXPECT_EQ(flexProperty->GetMainAlignmentValue(WrapAlignment::END), WrapAlignment::START);
    EXPECT_EQ(flexProperty->GetCrossAlignmentValue(WrapAlignment::END), WrapAlignment::START);
}

/**
 * @tc.name: FlexModelNgGetterBattery008
 * @tc.desc: Test all static getters on flex and wrap nodes.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgGetterBattery008, TestSize.Level1)
{
    auto flexNode = CreateFlexRow([](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN_REVERSE);
        model.SetMainAxisAlign(FlexAlign::FLEX_END);
        model.SetCrossAxisAlign(FlexAlign::STRETCH);
    });
    ASSERT_NE(flexNode, nullptr);
    auto* node = AceType::RawPtr(flexNode);
    EXPECT_EQ(FlexModelNG::GetFlexWrap(node), static_cast<int32_t>(FlexWrap::NO_WRAP));
    EXPECT_EQ(FlexModelNG::GetFlexDirection(node), static_cast<int32_t>(FlexDirection::COLUMN_REVERSE));
    EXPECT_EQ(FlexModelNG::GetFlexJustifyContent(node), static_cast<int32_t>(FlexAlign::FLEX_END));
    EXPECT_EQ(FlexModelNG::GetFlexAlignItems(node), static_cast<int32_t>(FlexAlign::STRETCH));
    EXPECT_EQ(FlexModelNG::GetFlexAlignContent(node), 0);

    auto wrapNode = CreateFlexWrapRow([](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::HORIZONTAL);
        model.SetWrapMainAlignment(WrapAlignment::SPACE_BETWEEN);
        model.SetWrapCrossAlignment(WrapAlignment::SPACE_AROUND);
        model.SetWrapAlignment(WrapAlignment::CENTER);
    });
    ASSERT_NE(wrapNode, nullptr);
    auto* wrapPtr = AceType::RawPtr(wrapNode);
    EXPECT_EQ(FlexModelNG::GetFlexWrap(wrapPtr), static_cast<int32_t>(FlexWrap::WRAP));
    EXPECT_EQ(FlexModelNG::GetFlexJustifyContent(wrapPtr), static_cast<int32_t>(WrapAlignment::SPACE_BETWEEN));
    EXPECT_EQ(FlexModelNG::GetFlexAlignItems(wrapPtr), static_cast<int32_t>(WrapAlignment::SPACE_AROUND));
    EXPECT_EQ(FlexModelNG::GetFlexAlignContent(wrapPtr), static_cast<int32_t>(WrapAlignment::CENTER));

    auto verticalWrapNode = CreateFlexWrapRow([](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL);
    });
    ASSERT_NE(verticalWrapNode, nullptr);
    EXPECT_EQ(FlexModelNG::GetFlexWrap(AceType::RawPtr(verticalWrapNode)), static_cast<int32_t>(FlexWrap::WRAP));

    auto reverseWrapNode = CreateFlexWrapRow([](FlexModelNG model) {
        model.SetWrapDirection(WrapDirection::VERTICAL_REVERSE);
    });
    ASSERT_NE(reverseWrapNode, nullptr);
    EXPECT_EQ(FlexModelNG::GetFlexWrap(AceType::RawPtr(reverseWrapNode)), static_cast<int32_t>(FlexWrap::WRAP_REVERSE));
}

/**
 * @tc.name: FlexModelNgSpaceBattery009
 * @tc.desc: Test SetMainSpace/SetCrossSpace guards and updates with both overloads.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgSpaceBattery009, TestSize.Level1)
{
    auto flexNode = CreateFlexRow([](FlexModelNG model) {
        model.SetMainSpace(std::nullopt);
        model.SetCrossSpace(std::nullopt);
        model.SetMainSpace(Dimension(-1.0, DimensionUnit::VP));
        model.SetCrossSpace(Dimension(-1.0, DimensionUnit::VP));
        model.SetMainSpace(Dimension(FLEX_TEST_MAIN_SPACE, DimensionUnit::VP));
        model.SetCrossSpace(Dimension(FLEX_TEST_CROSS_SPACE, DimensionUnit::VP));
    });
    ASSERT_NE(flexNode, nullptr);
    auto layoutProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetSpaceValue(Dimension(0.0)).Value(), FLEX_TEST_MAIN_SPACE);
    EXPECT_EQ(layoutProperty->GetCrossSpaceValue(Dimension(0.0)).Value(), FLEX_TEST_CROSS_SPACE);

    auto* node = AceType::RawPtr(flexNode);
    FlexModelNG::SetMainSpace(node, std::nullopt);
    FlexModelNG::SetCrossSpace(node, std::nullopt);
    FlexModelNG::SetMainSpace(node, Dimension(-2.0, DimensionUnit::VP));
    FlexModelNG::SetCrossSpace(node, Dimension(-2.0, DimensionUnit::VP));
    EXPECT_EQ(layoutProperty->GetSpaceValue(Dimension(0.0)).Value(), FLEX_TEST_MAIN_SPACE);
    EXPECT_EQ(layoutProperty->GetCrossSpaceValue(Dimension(0.0)).Value(), FLEX_TEST_CROSS_SPACE);
    FlexModelNG::SetMainSpace(node, Dimension(FLEX_TEST_MAIN_SPACE + 1.0, DimensionUnit::VP));
    FlexModelNG::SetCrossSpace(node, Dimension(FLEX_TEST_CROSS_SPACE + 1.0, DimensionUnit::VP));
    EXPECT_EQ(FlexModelNG::GetFlexMainSpace(node), FLEX_TEST_MAIN_SPACE + 1.0);
    EXPECT_EQ(FlexModelNG::GetFlexCrossSpace(node), FLEX_TEST_CROSS_SPACE + 1.0);
    EXPECT_EQ(FlexModelNG::GetFlexMainSpace(nullptr), 0.0);
    EXPECT_EQ(FlexModelNG::GetFlexCrossSpace(nullptr), 0.0);
}

/**
 * @tc.name: FlexModelNgCreateFrameNode010
 * @tc.desc: Test FlexModelNG::CreateFrameNode creates node with flex defaults.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgCreateFrameNode010, TestSize.Level1)
{
    constexpr int32_t nodeId = 20001;
    auto frameNode = FlexModelNG::CreateFrameNode(nodeId);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::FLEX_ETS_TAG);
    auto layoutProperty = frameNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::COLUMN), FlexDirection::ROW);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::AUTO), FlexAlign::FLEX_START);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::AUTO), FlexAlign::FLEX_START);
}

/**
 * @tc.name: FlexModelNgWrapToFlexConversion011
 * @tc.desc: CreateFlexRow on an existing wrap node converts it to flex and resets wrap attributes.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgWrapToFlexConversion011, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(nodeId);
    FlexModelNG wrapModel;
    wrapModel.CreateWrap();
    wrapModel.SetWrapDirection(WrapDirection::VERTICAL_REVERSE);
    wrapModel.SetWrapAlignment(WrapAlignment::END);
    wrapModel.SetWrapMainAlignment(WrapAlignment::SPACE_BETWEEN);
    wrapModel.SetWrapCrossAlignment(WrapAlignment::SPACE_AROUND);
    ViewStackProcessor::GetInstance()->PopContainer();

    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(nodeId);
    FlexModelNG flexModel;
    flexModel.CreateFlexRow();
    ViewStackProcessor::GetInstance()->PopContainer();

    auto frameNode = FrameNode::GetFrameNode(V2::FLEX_ETS_TAG, nodeId);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<FlexLayoutPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_FALSE(pattern->GetIsWrap());
    auto layoutProperty = frameNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetWrapDirectionValue(WrapDirection::HORIZONTAL), WrapDirection::HORIZONTAL);
    EXPECT_EQ(layoutProperty->GetAlignmentValue(WrapAlignment::START), WrapAlignment::START);
    EXPECT_EQ(layoutProperty->GetMainAlignmentValue(WrapAlignment::START), WrapAlignment::START);
    EXPECT_EQ(layoutProperty->GetCrossAlignmentValue(WrapAlignment::START), WrapAlignment::START);
}

/**
 * @tc.name: FlexModelNgFlexToWrapConversion012
 * @tc.desc: CreateWrap on an existing flex node converts it to wrap and resets flex attributes.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgFlexToWrapConversion012, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(nodeId);
    FlexModelNG flexModel;
    flexModel.CreateFlexRow();
    flexModel.SetDirection(FlexDirection::ROW_REVERSE);
    flexModel.SetMainAxisAlign(FlexAlign::FLEX_END);
    flexModel.SetCrossAxisAlign(FlexAlign::STRETCH);
    ViewStackProcessor::GetInstance()->PopContainer();

    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(nodeId);
    FlexModelNG wrapModel;
    wrapModel.CreateWrap();
    ViewStackProcessor::GetInstance()->PopContainer();

    auto frameNode = FrameNode::GetFrameNode(V2::FLEX_ETS_TAG, nodeId);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<FlexLayoutPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_TRUE(pattern->GetIsWrap());
    auto layoutProperty = frameNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::ROW);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::AUTO), FlexAlign::AUTO);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::AUTO), FlexAlign::AUTO);
}

/**
 * @tc.name: FlexModelNgStaticApi013
 * @tc.desc: Test FlexModelNGStatic setters with value, nullopt and null node.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgStaticApi013, TestSize.Level1)
{
    auto flexNode = CreateFlexRow(nullptr);
    ASSERT_NE(flexNode, nullptr);
    auto* node = AceType::RawPtr(flexNode);

    std::optional<FlexAlign> mainAlign = FlexAlign::CENTER;
    std::optional<FlexAlign> crossAlign = FlexAlign::STRETCH;
    std::optional<WrapAlignment> wrapMainAlign = WrapAlignment::CENTER;
    std::optional<WrapAlignment> wrapCrossAlign = WrapAlignment::STRETCH;
    std::optional<WrapAlignment> alignContent = WrapAlignment::END;
    std::optional<FlexDirection> direction = FlexDirection::COLUMN;
    FlexModelNGStatic::SetMainAxisAlign(node, mainAlign);
    FlexModelNGStatic::SetCrossAxisAlign(node, crossAlign);
    FlexModelNGStatic::SetWrapMainAlignment(node, wrapMainAlign);
    FlexModelNGStatic::SetWrapCrossAlignment(node, wrapCrossAlign);
    FlexModelNGStatic::SetFlexAlignContent(node, alignContent);
    FlexModelNGStatic::SetFlexDirection(node, direction);

    auto layoutProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::CENTER);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::STRETCH);
    EXPECT_EQ(layoutProperty->GetMainAlignmentValue(WrapAlignment::START), WrapAlignment::CENTER);
    EXPECT_EQ(layoutProperty->GetCrossAlignmentValue(WrapAlignment::START), WrapAlignment::STRETCH);
    EXPECT_EQ(layoutProperty->GetAlignmentValue(WrapAlignment::START), WrapAlignment::END);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);
}

/**
 * @tc.name: FlexModelNgStaticApiReset014
 * @tc.desc: Test FlexModelNGStatic setters with nullopt reset properties.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgStaticApiReset014, TestSize.Level1)
{
    auto flexNode = CreateFlexRow([](FlexModelNG model) {
        model.SetDirection(FlexDirection::COLUMN);
        model.SetMainAxisAlign(FlexAlign::CENTER);
        model.SetCrossAxisAlign(FlexAlign::STRETCH);
        model.SetWrapMainAlignment(WrapAlignment::CENTER);
        model.SetWrapCrossAlignment(WrapAlignment::STRETCH);
        model.SetWrapAlignment(WrapAlignment::END);
    });
    ASSERT_NE(flexNode, nullptr);
    auto* node = AceType::RawPtr(flexNode);

    std::optional<FlexAlign> emptyAlign;
    std::optional<WrapAlignment> emptyWrapAlign;
    std::optional<FlexDirection> emptyDirection;
    FlexModelNGStatic::SetMainAxisAlign(node, emptyAlign);
    FlexModelNGStatic::SetCrossAxisAlign(node, emptyAlign);
    FlexModelNGStatic::SetWrapMainAlignment(node, emptyWrapAlign);
    FlexModelNGStatic::SetWrapCrossAlignment(node, emptyWrapAlign);
    FlexModelNGStatic::SetFlexAlignContent(node, emptyWrapAlign);
    FlexModelNGStatic::SetFlexDirection(node, emptyDirection);

    auto layoutProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::FLEX_START);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::FLEX_START);
    EXPECT_EQ(layoutProperty->GetMainAlignmentValue(WrapAlignment::START), WrapAlignment::START);
    EXPECT_EQ(layoutProperty->GetCrossAlignmentValue(WrapAlignment::START), WrapAlignment::START);
    EXPECT_EQ(layoutProperty->GetAlignmentValue(WrapAlignment::START), WrapAlignment::START);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::ROW);
}

/**
 * @tc.name: FlexModelNgStaticApiNullNode015
 * @tc.desc: Test FlexModelNGStatic setters with null frame node.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgStaticApiNullNode015, TestSize.Level1)
{
    std::optional<FlexAlign> align = FlexAlign::CENTER;
    std::optional<WrapAlignment> wrapAlign = WrapAlignment::CENTER;
    std::optional<FlexDirection> direction = FlexDirection::COLUMN;
    FlexModelNGStatic::SetMainAxisAlign(nullptr, align);
    FlexModelNGStatic::SetCrossAxisAlign(nullptr, align);
    FlexModelNGStatic::SetWrapMainAlignment(nullptr, wrapAlign);
    FlexModelNGStatic::SetWrapCrossAlignment(nullptr, wrapAlign);
    FlexModelNGStatic::SetFlexAlignContent(nullptr, wrapAlign);
    FlexModelNGStatic::SetFlexDirection(nullptr, direction);

    // the same setters take effect on a real frame node
    auto flexNode = CreateFlexRow(nullptr);
    ASSERT_NE(flexNode, nullptr);
    auto* node = AceType::RawPtr(flexNode);
    FlexModelNGStatic::SetMainAxisAlign(node, align);
    FlexModelNGStatic::SetFlexDirection(node, direction);
    auto layoutProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::CENTER);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::COLUMN);
}

/**
 * @tc.name: FlexModelNgStaticNullResetArms016
 * @tc.desc: Static setters with null node plus nullopt reach the reset expansion guard.
 * @tc.type: FUNC
 */
HWTEST_F(FlexBaseTestNG, FlexModelNgStaticNullResetArms016, TestSize.Level1)
{
    std::optional<FlexAlign> emptyAlign;
    std::optional<WrapAlignment> emptyWrapAlign;
    std::optional<FlexDirection> emptyDirection;

    // reset expansion on a null node
    FlexModelNGStatic::SetMainAxisAlign(nullptr, emptyAlign);
    FlexModelNGStatic::SetCrossAxisAlign(nullptr, emptyAlign);
    FlexModelNGStatic::SetWrapMainAlignment(nullptr, emptyWrapAlign);
    FlexModelNGStatic::SetWrapCrossAlignment(nullptr, emptyWrapAlign);
    FlexModelNGStatic::SetFlexAlignContent(nullptr, emptyWrapAlign);
    FlexModelNGStatic::SetFlexDirection(nullptr, emptyDirection);

    // the reset arm collapses values previously set on a real node
    auto flexNode = CreateFlexRow([](FlexModelNG model) {
        model.SetMainAxisAlign(FlexAlign::CENTER);
        model.SetDirection(FlexDirection::ROW_REVERSE);
    });
    ASSERT_NE(flexNode, nullptr);
    auto* node = AceType::RawPtr(flexNode);
    auto layoutProperty = flexNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::CENTER);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::ROW_REVERSE);

    FlexModelNGStatic::SetMainAxisAlign(node, emptyAlign);
    FlexModelNGStatic::SetFlexDirection(node, emptyDirection);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::FLEX_START);
    EXPECT_EQ(layoutProperty->GetFlexDirectionValue(FlexDirection::ROW), FlexDirection::ROW);
}
} // namespace OHOS::Ace::NG
