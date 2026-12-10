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

#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/pattern/text/span/span_object.h"
#include "core/components_ng/pattern/text/span/span_string.h"
#include "core/components_ng/pattern/text/span_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Dimension TEST_DIMENSION(5.0);
const int32_t TEST_MAX_LINES = 3;
} // namespace

class SpanStringMapBatteryTest : public testing::Test {
public:
    void SetUp() override
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<TextTheme>()));
    }

    void TearDown() override
    {
        MockPipelineContext::TearDown();
    }

    static RefPtr<SpanItem> MakeStyledItem(int32_t start, int32_t end)
    {
        auto item = AceType::MakeRefPtr<SpanItem>();
        item->interval = { start, end };
        item->content = u"0123456789";
        item->spanItemType = SpanItemType::NORMAL;
        EXPECT_NE(item->fontStyle, nullptr);
        item->fontStyle->UpdateTextColor(Color::RED);
        item->fontStyle->UpdateFontSize(TEST_DIMENSION);
        item->fontStyle->UpdateFontWeight(OHOS::Ace::FontWeight::BOLD);
        item->fontStyle->UpdateItalicFontStyle(OHOS::Ace::FontStyle::ITALIC);
        item->fontStyle->UpdateLetterSpacing(TEST_DIMENSION);
        item->fontStyle->UpdateTextDecoration(std::vector<TextDecoration> { TextDecoration::UNDERLINE });
        item->fontStyle->UpdateTextDecorationColor(Color::BLUE);
        item->fontStyle->UpdateTextDecorationStyle(OHOS::Ace::TextDecorationStyle::SOLID);
        item->fontStyle->UpdateLineThicknessScale(1.2f);
        item->fontStyle->UpdateStrokeWidth(TEST_DIMENSION);
        item->fontStyle->UpdateStrokeColor(Color::GREEN);
        item->onClick = [](GestureEvent&) {};
        item->onLongPress = [](GestureEvent&) {};
        item->urlAddress = u"https://example.com";
        item->urlOnRelease = []() {};
        EXPECT_NE(item->textLineStyle, nullptr);
        item->textLineStyle->UpdateLineHeight(TEST_DIMENSION);
        item->textLineStyle->UpdateBaselineOffset(TEST_DIMENSION);
        item->textLineStyle->UpdateLineSpacing(TEST_DIMENSION);
        item->textLineStyle->UpdateIsOnlyBetweenLines(true);
        item->textLineStyle->UpdateTextAlign(OHOS::Ace::TextAlign::CENTER);
        item->textLineStyle->UpdateTextOverflow(OHOS::Ace::TextOverflow::ELLIPSIS);
        item->textLineStyle->UpdateMaxLines(TEST_MAX_LINES);
        item->textLineStyle->UpdateTextIndent(TEST_DIMENSION);
        item->textLineStyle->UpdateWordBreak(OHOS::Ace::WordBreak::BREAK_ALL);
        item->textLineStyle->UpdateParagraphSpacing(TEST_DIMENSION);
        item->textLineStyle->UpdateTextDirection(OHOS::Ace::TextDirection::LTR);
        TextBackgroundStyle backgroundStyle;
        backgroundStyle.backgroundColor = Color::RED;
        item->backgroundStyle = backgroundStyle;
        return item;
    }
};

/**
 * @tc.name: UpdateSpansMapBattery001
 * @tc.desc: Test UpdateSpansMap driving the whole To*Span converter family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringMapBatteryTest, UpdateSpansMapBattery001, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    std::list<RefPtr<SpanItem>> spanItems;
    spanItems.push_back(MakeStyledItem(0, 10));
    spanItems.push_back(MakeStyledItem(5, 10));
    spanString->SetSpanItems(std::move(spanItems));
    spanString->UpdateSpansMap();
    auto spansMap = spanString->GetSpansMap();
    EXPECT_GT(spansMap.size(), 0);
    EXPECT_GT(spansMap.count(SpanType::Font), 0);
    EXPECT_GT(spansMap.count(SpanType::Decoration), 0);
    EXPECT_GT(spansMap.count(SpanType::BaselineOffset), 0);
    EXPECT_GT(spansMap.count(SpanType::LetterSpacing), 0);
    EXPECT_GT(spansMap.count(SpanType::Gesture), 0);
    EXPECT_GT(spansMap.count(SpanType::ParagraphStyle), 0);
    EXPECT_GT(spansMap.count(SpanType::LineHeight), 0);
    EXPECT_GT(spansMap.count(SpanType::BackgroundColor), 0);
    EXPECT_GT(spansMap.count(SpanType::Url), 0);
    EXPECT_EQ(spansMap.find(SpanType::Font)->second.size(), 2);
    EXPECT_FALSE(spanString->ToString().empty());
}

/**
 * @tc.name: AddSpanMultiDecorationBattery002
 * @tc.desc: Test AddSpan multi-decoration merge paths (intersection + no-intersection).
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringMapBatteryTest, AddSpanMultiDecorationBattery002, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    std::vector<TextDecoration> types1 { TextDecoration::OVERLINE, TextDecoration::UNDERLINE };
    std::vector<TextDecoration> types2 { TextDecoration::UNDERLINE, TextDecoration::LINE_THROUGH };
    auto deco1 = AceType::MakeRefPtr<DecorationSpan>(types1, Color::RED,
        OHOS::Ace::TextDecorationStyle::SOLID, 1.0f, std::nullopt, 0, 8, nullptr);
    auto deco2 = AceType::MakeRefPtr<DecorationSpan>(types2, Color::BLUE,
        OHOS::Ace::TextDecorationStyle::DOUBLE, 1.5f, std::nullopt, 4, 10, nullptr);
    spanString->AddSpan(deco1);
    spanString->AddSpan(deco2, true, true);
    auto fontSpan = AceType::MakeRefPtr<FontSpan>(Font(), 2, 6);
    spanString->AddSpan(fontSpan, false, false);
    auto found = spanString->GetSpan(0, 10, SpanType::Decoration);
    EXPECT_NE(found, nullptr);
    auto foundFont = spanString->GetSpan(2, 4, SpanType::Font);
    EXPECT_NE(foundFont, nullptr);
}

/**
 * @tc.name: GetSpanBoundsBattery003
 * @tc.desc: Test GetSpan/GetSpans bounds and GetDefaultSpan fallback branches.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringMapBatteryTest, GetSpanBoundsBattery003, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    auto lineHeightSpan = AceType::MakeRefPtr<LineHeightSpan>(
        TEST_DIMENSION, std::optional<double>(1.5), 0, 10);
    spanString->AddSpan(lineHeightSpan);
    EXPECT_NE(spanString->GetSpan(0, 10, SpanType::LineHeight), nullptr);
    EXPECT_EQ(spanString->GetSpan(-1, 5, SpanType::LineHeight), nullptr);
    EXPECT_EQ(spanString->GetSpan(0, -5, SpanType::LineHeight), nullptr);
    EXPECT_EQ(spanString->GetSpan(0, 10, SpanType::Font), nullptr);
    EXPECT_EQ(spanString->GetSpan(0, 0, SpanType::LineHeight), nullptr);
    EXPECT_EQ(spanString->GetSpans(0, 10).size(), 1);
    EXPECT_EQ(spanString->GetSpans(2, 3, SpanType::LineHeight).size(), 1);
    EXPECT_EQ(spanString->GetSpans(0, 10, SpanType::Font).size(), 0);
    EXPECT_EQ(spanString->GetSpans(-1, 5).size(), 0);
}

/**
 * @tc.name: GetSubSpanStringEdgesBattery004
 * @tc.desc: Test GetSubSpanString boundary branches (negative/out-of-range/half coverage).
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringMapBatteryTest, GetSubSpanStringEdgesBattery004, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    auto fontSpan = AceType::MakeRefPtr<FontSpan>(Font(), 2, 7);
    spanString->AddSpan(fontSpan);
    EXPECT_NE(spanString->GetSubSpanString(-1, 5), nullptr);
    EXPECT_NE(spanString->GetSubSpanString(0, -1), nullptr);
    EXPECT_NE(spanString->GetSubSpanString(0, 0), nullptr);
    EXPECT_NE(spanString->GetSubSpanString(0, 4), nullptr);
    EXPECT_NE(spanString->GetSubSpanString(0, 5, true, true), nullptr);
    auto subAll = spanString->GetSubSpanString(0, 10);
    EXPECT_NE(subAll, nullptr);
    auto subHalf = spanString->GetSubSpanString(2, 5, false, true);
    EXPECT_NE(subHalf, nullptr);
    auto subTail = spanString->GetSubSpanString(8, 2);
    EXPECT_NE(subTail, nullptr);
}

/**
 * @tc.name: OperatorEqualBattery005
 * @tc.desc: Test SpanString operator== deep compare branches.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringMapBatteryTest, OperatorEqualBattery005, TestSize.Level1)
{
    auto spanString1 = AceType::MakeRefPtr<SpanString>(u"0123456789");
    auto spanString2 = AceType::MakeRefPtr<SpanString>(u"0123456789");
    EXPECT_TRUE(*spanString1 == *spanString2);
    auto fontSpan1 = AceType::MakeRefPtr<FontSpan>(Font(), 0, 10);
    spanString1->AddSpan(fontSpan1);
    EXPECT_FALSE(*spanString1 == *spanString2);
    auto fontSpan2 = AceType::MakeRefPtr<FontSpan>(Font(), 0, 10);
    spanString2->AddSpan(fontSpan2);
    EXPECT_TRUE(*spanString1 == *spanString2);
    auto spanString3 = AceType::MakeRefPtr<SpanString>(u"9876543210");
    EXPECT_FALSE(*spanString1 == *spanString3);
    auto gestureSpan1 = AceType::MakeRefPtr<GestureSpan>(GestureStyle(), 0, 10);
    auto gestureSpan2 = AceType::MakeRefPtr<GestureSpan>(GestureStyle(), 0, 10);
    spanString1->AddSpan(gestureSpan1);
    spanString2->AddSpan(gestureSpan2);
    EXPECT_TRUE(*spanString1 == *spanString2);
}

/**
 * @tc.name: RemoveSpecialSpanBattery006
 * @tc.desc: Test RemoveSpan partial-overlap special span removal and type vectors.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringMapBatteryTest, RemoveSpecialSpanBattery006, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    auto customSpan = AceType::MakeRefPtr<CustomSpan>();
    customSpan->UpdateStartIndex(2);
    customSpan->UpdateEndIndex(7);
    spanString->AddSpan(customSpan);
    EXPECT_TRUE(spanString->ContainSpecialNode(0, 10));
    EXPECT_TRUE(spanString->ContainSpecialNode(3, 2));
    EXPECT_FALSE(spanString->ContainSpecialNode(8, 2));
    spanString->RemoveSpan(4, 2, SpanType::CustomSpan);
    EXPECT_TRUE(spanString->ContainSpecialNode(2, 2));
    spanString->RemoveSpan(0, 10, SpanType::CustomSpan);
    EXPECT_FALSE(spanString->ContainSpecialNode(2, 2));
    spanString->RemoveSpan(0, 10, SpanType::Font);
    EXPECT_FALSE(spanString->ContainSpecialNode(0, 10));
}

/**
 * @tc.name: TlvExtRoundtripBattery007
 * @tc.desc: Test EncodeTlv/DecodeTlv with attached spanItems to drive Ext decode paths.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringMapBatteryTest, TlvExtRoundtripBattery007, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    std::list<RefPtr<SpanItem>> spanItems;
    spanItems.push_back(MakeStyledItem(0, 10));
    spanString->SetSpanItems(std::move(spanItems));
    spanString->UpdateSpansMap();
    auto fontSpan = AceType::MakeRefPtr<FontSpan>(Font(), 0, 10);
    spanString->AddSpan(fontSpan);
    std::vector<uint8_t> buff;
    EXPECT_TRUE(spanString->EncodeTlv(buff));
    EXPECT_FALSE(buff.empty());
    auto decoded = SpanString::DecodeTlv(buff);
    EXPECT_NE(decoded, nullptr);
}
} // namespace OHOS::Ace::NG
