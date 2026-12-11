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

#include "gtest/gtest.h"
#include "indexer_test_ng.h"

#include "core/components_ng/pattern/indexer/arc_indexer_pattern.h"
#include "core/components_ng/pattern/indexer/indexer_layout_property.h"

namespace OHOS::Ace::NG {
namespace {
constexpr Dimension TEST_FONT_SIZE = Dimension(20.0f, DimensionUnit::FP);
constexpr FontWeight TEST_FONT_WEIGHT = FontWeight::BOLD;
} // namespace

class IndexerModelTddTestNg : public IndexerTestNg {
public:
    RefPtr<FrameNode> CreateStaticIndexer(std::vector<std::string>& arrayValue, int32_t selected, bool isArc)
    {
        ResetElmtId();
        ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(GetElmtId());
        IndexerModelNG model;
        model.CreateStatic(arrayValue, selected, isArc);
        return AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    }
};

/**
 * @tc.name: IndexerCreateStatic001
 * @tc.desc: CreateStatic creates an arc or linear indexer node with the given array and
 *           clamps an out-of-range selected index to 0
 * @tc.type: FUNC
 */
HWTEST_F(IndexerModelTddTestNg, IndexerCreateStatic001, TestSize.Level1)
{
    auto arrayValue = GetShortArrayValue();

    // Arc indexer with a valid selected index.
    auto arcNode = CreateStaticIndexer(arrayValue, 2, true);
    ASSERT_NE(arcNode, nullptr);
    EXPECT_EQ(arcNode->GetTag(), ARC_INDEXER_ETS_TAG);
    EXPECT_NE(arcNode->GetPattern<ArcIndexerPattern>(), nullptr);
    auto arcProperty = arcNode->GetLayoutProperty<IndexerLayoutProperty>();
    ASSERT_NE(arcProperty, nullptr);
    EXPECT_EQ(arcProperty->GetSelectedValue(0), 2);

    // Linear indexer with an out-of-range selected index: clamped to 0.
    auto linearNode = CreateStaticIndexer(arrayValue, -1, false);
    ASSERT_NE(linearNode, nullptr);
    EXPECT_EQ(linearNode->GetTag(), INDEXER_ETS_TAG);
    EXPECT_NE(linearNode->GetPattern<IndexerPattern>(), nullptr);
    auto linearProperty = linearNode->GetLayoutProperty<IndexerLayoutProperty>();
    ASSERT_NE(linearProperty, nullptr);
    EXPECT_EQ(linearProperty->GetSelectedValue(-1), 0);

    // Selected index equal to the array size is also out of range.
    auto overflowNode = CreateStaticIndexer(arrayValue, static_cast<int32_t>(arrayValue.size()), false);
    ASSERT_NE(overflowNode, nullptr);
    auto overflowProperty = overflowNode->GetLayoutProperty<IndexerLayoutProperty>();
    ASSERT_NE(overflowProperty, nullptr);
    EXPECT_EQ(overflowProperty->GetSelectedValue(-1), 0);
}

/**
 * @tc.name: IndexerCreateFrameNode001
 * @tc.desc: CreateFrameNode creates the node with the arc or linear indexer pattern
 * @tc.type: FUNC
 */
HWTEST_F(IndexerModelTddTestNg, IndexerCreateFrameNode001, TestSize.Level1)
{
    auto arcNode = IndexerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId(), true);
    ASSERT_NE(arcNode, nullptr);
    EXPECT_NE(arcNode->GetPattern<ArcIndexerPattern>(), nullptr);

    auto linearNode = IndexerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId(), false);
    ASSERT_NE(linearNode, nullptr);
    EXPECT_NE(linearNode->GetPattern<IndexerPattern>(), nullptr);
}

/**
 * @tc.name: IndexerSetSelectedFont001
 * @tc.desc: SetSelectedFont uses the given font size and falls back to the theme's select text
 *           style when the size is not set
 * @tc.type: FUNC
 */
HWTEST_F(IndexerModelTddTestNg, IndexerSetSelectedFont001, TestSize.Level1)
{
    IndexerModelNG model = CreateIndexer(GetShortArrayValue(), 0);
    CreateDone();
    ASSERT_NE(frameNode_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<IndexerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    // Font size set: applied to the selected font style.
    std::optional<Dimension> fontSize = TEST_FONT_SIZE;
    std::optional<FontWeight> fontWeight = TEST_FONT_WEIGHT;
    std::optional<std::vector<std::string>> fontFamily;
    std::optional<OHOS::Ace::FontStyle> fontStyle;
    IndexerModelNG::SetSelectedFont(AceType::RawPtr(frameNode_), fontSize, fontWeight, fontFamily, fontStyle);
    auto selectedFont = layoutProperty->GetSelectedFontValue(TextStyle());
    EXPECT_EQ(selectedFont.GetFontSize(), TEST_FONT_SIZE);
    EXPECT_EQ(selectedFont.GetFontWeight(), TEST_FONT_WEIGHT);

    // Font size unset: the theme's select text style is used.
    std::optional<Dimension> emptySize;
    auto emptyWeight = std::optional<FontWeight>();
    IndexerModelNG::SetSelectedFont(AceType::RawPtr(frameNode_), emptySize, emptyWeight, fontFamily, fontStyle);
    selectedFont = layoutProperty->GetSelectedFontValue(TextStyle());
    EXPECT_EQ(selectedFont.GetFontSize(), indexerTheme_->GetSelectTextStyle().GetFontSize());
}

/**
 * @tc.name: IndexerSetPopupFont001
 * @tc.desc: SetPopupFont uses the given font size and falls back to the theme's popup text
 *           style when the size is not set
 * @tc.type: FUNC
 */
HWTEST_F(IndexerModelTddTestNg, IndexerSetPopupFont001, TestSize.Level1)
{
    IndexerModelNG model = CreateIndexer(GetShortArrayValue(), 0);
    CreateDone();
    ASSERT_NE(frameNode_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<IndexerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    std::optional<Dimension> fontSize = TEST_FONT_SIZE;
    std::optional<FontWeight> fontWeight = TEST_FONT_WEIGHT;
    std::optional<std::vector<std::string>> fontFamily;
    std::optional<OHOS::Ace::FontStyle> fontStyle;
    IndexerModelNG::SetPopupFont(AceType::RawPtr(frameNode_), fontSize, fontWeight, fontFamily, fontStyle);
    auto popupFont = layoutProperty->GetPopupFontValue(TextStyle());
    EXPECT_EQ(popupFont.GetFontSize(), TEST_FONT_SIZE);
    EXPECT_EQ(popupFont.GetFontWeight(), TEST_FONT_WEIGHT);

    std::optional<Dimension> emptySize;
    auto emptyWeight = std::optional<FontWeight>();
    IndexerModelNG::SetPopupFont(AceType::RawPtr(frameNode_), emptySize, emptyWeight, fontFamily, fontStyle);
    popupFont = layoutProperty->GetPopupFontValue(TextStyle());
    EXPECT_EQ(popupFont.GetFontSize(), indexerTheme_->GetPopupTextStyle().GetFontSize());
}

/**
 * @tc.name: IndexerSetFont001
 * @tc.desc: SetFont uses the given font size and falls back to the theme's default text
 *           style when the size is not set
 * @tc.type: FUNC
 */
HWTEST_F(IndexerModelTddTestNg, IndexerSetFont001, TestSize.Level1)
{
    IndexerModelNG model = CreateIndexer(GetShortArrayValue(), 0);
    CreateDone();
    ASSERT_NE(frameNode_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<IndexerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    std::optional<Dimension> fontSize = TEST_FONT_SIZE;
    std::optional<FontWeight> fontWeight = TEST_FONT_WEIGHT;
    std::optional<std::vector<std::string>> fontFamily;
    std::optional<OHOS::Ace::FontStyle> fontStyle;
    IndexerModelNG::SetFont(AceType::RawPtr(frameNode_), fontSize, fontWeight, fontFamily, fontStyle);
    auto font = layoutProperty->GetFontValue(TextStyle());
    EXPECT_EQ(font.GetFontSize(), TEST_FONT_SIZE);
    EXPECT_EQ(font.GetFontWeight(), TEST_FONT_WEIGHT);

    std::optional<Dimension> emptySize;
    auto emptyWeight = std::optional<FontWeight>();
    IndexerModelNG::SetFont(AceType::RawPtr(frameNode_), emptySize, emptyWeight, fontFamily, fontStyle);
    font = layoutProperty->GetFontValue(TextStyle());
    EXPECT_EQ(font.GetFontSize(), indexerTheme_->GetDefaultTextStyle().GetFontSize());
}

/**
 * @tc.name: IndexerChangeFlagForSetByUser001
 * @tc.desc: ChangeFlagForSetByUser updates the matching set-by-user flag on the indexer
 * @tc.type: FUNC
 */
HWTEST_F(IndexerModelTddTestNg, IndexerChangeFlagForSetByUser001, TestSize.Level1)
{
    IndexerModelNG model = CreateIndexer(GetShortArrayValue(), 0);
    CreateDone();
    ASSERT_NE(frameNode_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<IndexerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    IndexerModelNG::ChangeFlagForSetByUser(AceType::RawPtr(frameNode_), "SelectedColor", true);
    EXPECT_TRUE(layoutProperty->GetSetSelectedColorByUserValue(false));

    IndexerModelNG::ChangeFlagForSetByUser(AceType::RawPtr(frameNode_), "SelectedColor", false);
    EXPECT_FALSE(layoutProperty->GetSetSelectedColorByUserValue(true));

    IndexerModelNG::ChangeFlagForSetByUser(AceType::RawPtr(frameNode_), "PopupBackground", true);
    EXPECT_TRUE(layoutProperty->GetSetPopupBackgroundColorByUserValue(false));

    // Unknown type: no flag is touched.
    IndexerModelNG::ChangeFlagForSetByUser(AceType::RawPtr(frameNode_), "Unknown", true);
    EXPECT_FALSE(layoutProperty->GetSetSelectedColorByUserValue(false));
}
} // namespace OHOS::Ace::NG
