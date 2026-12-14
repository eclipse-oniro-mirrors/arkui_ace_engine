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

#include "test/unittest/core/pattern/linear_layout/linear_layout_base_test_ng.h"

#include "core/pipeline/base/element_register.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/linear_layout/column_model_ng_static.h"
#include "core/components_ng/pattern/linear_layout/row_model_ng_static.h"
#include "core/components_ng/pattern/flex/flex_layout_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr double LINEAR_TEST_SPACE = 5.0;
} // namespace

/**
 * @tc.name: ColumnModelNgStaticSpace001
 * @tc.desc: Test ColumnModelNGStatic::SetSpace with valid, nullopt and negative values.
 * @tc.type: FUNC
 */
HWTEST_F(LinearLayoutBaseTestNG, ColumnModelNgStaticSpace001, TestSize.Level1)
{
    auto columnNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(columnNode, nullptr);
    auto* node = AceType::RawPtr(columnNode);
    auto layoutProperty = columnNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    ColumnModelNGStatic::SetSpace(node, Dimension(LINEAR_TEST_SPACE, DimensionUnit::VP));
    EXPECT_EQ(layoutProperty->GetSpaceValue(Dimension(0.0)).Value(), LINEAR_TEST_SPACE);

    ColumnModelNGStatic::SetSpace(node, Dimension(-1.0, DimensionUnit::VP));
    EXPECT_EQ(layoutProperty->GetSpaceValue(Dimension(0.0)).Value(), 0.0);

    ColumnModelNGStatic::SetSpace(node, Dimension(LINEAR_TEST_SPACE, DimensionUnit::VP));
    ColumnModelNGStatic::SetSpace(node, std::nullopt);
    EXPECT_EQ(layoutProperty->GetSpaceValue(Dimension(0.0)).Value(), 0.0);

    ColumnModelNGStatic::SetSpace(nullptr, Dimension(LINEAR_TEST_SPACE, DimensionUnit::VP));
}

/**
 * @tc.name: ColumnModelNgStaticAlign002
 * @tc.desc: Test ColumnModelNGStatic::SetJustifyContent/SetAlignItems with value, nullopt and null node.
 * @tc.type: FUNC
 */
HWTEST_F(LinearLayoutBaseTestNG, ColumnModelNgStaticAlign002, TestSize.Level1)
{
    auto columnNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(columnNode, nullptr);
    auto* node = AceType::RawPtr(columnNode);
    auto layoutProperty = columnNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    std::optional<FlexAlign> mainAlign = FlexAlign::CENTER;
    std::optional<FlexAlign> crossAlign = FlexAlign::STRETCH;
    ColumnModelNGStatic::SetJustifyContent(node, mainAlign);
    ColumnModelNGStatic::SetAlignItems(node, crossAlign);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::CENTER);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::STRETCH);

    std::optional<FlexAlign> emptyAlign;
    ColumnModelNGStatic::SetJustifyContent(node, emptyAlign);
    ColumnModelNGStatic::SetAlignItems(node, emptyAlign);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::FLEX_START);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::FLEX_START);

    ColumnModelNGStatic::SetJustifyContent(nullptr, mainAlign);
    ColumnModelNGStatic::SetAlignItems(nullptr, crossAlign);
}

/**
 * @tc.name: RowModelNgStaticApi003
 * @tc.desc: Test RowModelNGStatic setters with value, nullopt and null node.
 * @tc.type: FUNC
 */
HWTEST_F(LinearLayoutBaseTestNG, RowModelNgStaticApi003, TestSize.Level1)
{
    auto rowNode = FrameNode::CreateFrameNode(
        V2::ROW_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(false));
    ASSERT_NE(rowNode, nullptr);
    auto* node = AceType::RawPtr(rowNode);
    auto layoutProperty = rowNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    std::optional<FlexAlign> mainAlign = FlexAlign::FLEX_END;
    std::optional<FlexAlign> crossAlign = FlexAlign::CENTER;
    RowModelNGStatic::SetJustifyContent(node, mainAlign);
    RowModelNGStatic::SetAlignItems(node, crossAlign);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::FLEX_END);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::CENTER);

    std::optional<FlexAlign> emptyAlign;
    RowModelNGStatic::SetJustifyContent(node, emptyAlign);
    RowModelNGStatic::SetAlignItems(node, emptyAlign);
    EXPECT_EQ(layoutProperty->GetMainAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::FLEX_START);
    EXPECT_EQ(layoutProperty->GetCrossAxisAlignValue(FlexAlign::FLEX_START), FlexAlign::FLEX_START);

    RowModelNGStatic::SetJustifyContent(nullptr, mainAlign);
    RowModelNGStatic::SetAlignItems(nullptr, crossAlign);
}

/**
 * @tc.name: RowModelNgStaticIsReverse004
 * @tc.desc: Test RowModelNGStatic::SetIsReverse with value, nullopt and null node.
 * @tc.type: FUNC
 */
HWTEST_F(LinearLayoutBaseTestNG, RowModelNgStaticIsReverse004, TestSize.Level1)
{
    auto rowNode = FrameNode::CreateFrameNode(
        V2::ROW_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(false));
    ASSERT_NE(rowNode, nullptr);
    auto* node = AceType::RawPtr(rowNode);
    auto flexProperty = rowNode->GetLayoutProperty<FlexLayoutProperty>();
    ASSERT_NE(flexProperty, nullptr);

    RowModelNGStatic::SetIsReverse(node, true);
    EXPECT_EQ(flexProperty->GetIsReverseValue(false), true);

    RowModelNGStatic::SetIsReverse(node, false);
    EXPECT_EQ(flexProperty->GetIsReverseValue(true), false);

    RowModelNGStatic::SetIsReverse(node, std::nullopt);
    EXPECT_FALSE(flexProperty->GetIsReverse().has_value());

    RowModelNGStatic::SetIsReverse(nullptr, true);
}

/**
 * @tc.name: LinearModelNgStaticNullResetArms005
 * @tc.desc: Static setters with null node plus nullopt reach the reset expansion guard.
 * @tc.type: FUNC
 */
HWTEST_F(LinearLayoutBaseTestNG, LinearModelNgStaticNullResetArms005, TestSize.Level1)
{
    std::optional<FlexAlign> emptyAlign;
    std::optional<bool> emptyReverse;
    std::optional<Dimension> emptySpace;

    // reset expansion on a null node
    ColumnModelNGStatic::SetSpace(nullptr, emptySpace);
    ColumnModelNGStatic::SetJustifyContent(nullptr, emptyAlign);
    ColumnModelNGStatic::SetAlignItems(nullptr, emptyAlign);
    RowModelNGStatic::SetJustifyContent(nullptr, emptyAlign);
    RowModelNGStatic::SetAlignItems(nullptr, emptyAlign);
    RowModelNGStatic::SetIsReverse(nullptr, emptyReverse);

    // the reset arm on a real node collapses the property back to default
    auto columnNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(columnNode, nullptr);
    auto layoutProperty = columnNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    std::optional<Dimension> space = Dimension(LINEAR_TEST_SPACE, DimensionUnit::VP);
    ColumnModelNGStatic::SetSpace(AceType::RawPtr(columnNode), space);
    EXPECT_EQ(layoutProperty->GetSpaceValue(Dimension(0.0)).Value(), LINEAR_TEST_SPACE);
    ColumnModelNGStatic::SetSpace(AceType::RawPtr(columnNode), emptySpace);
    EXPECT_EQ(layoutProperty->GetSpaceValue(Dimension(0.0)).Value(), 0.0);
}
} // namespace OHOS::Ace::NG
