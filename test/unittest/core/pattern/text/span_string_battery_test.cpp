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
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"

#include "core/components_ng/pattern/text/span/span_object.h"
#include "core/components_ng/pattern/text/span/span_string.h"
#include "core/components_ng/pattern/text/span_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string TEST_IMAGE_SRC = "picture.png";
} // namespace

class SpanStringBatteryTest : public testing::Test {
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
};

/**
 * @tc.name: CustomSpanStringBattery001
 * @tc.desc: Test span string custom span lifecycle and span query.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringBatteryTest, CustomSpanStringBattery001, TestSize.Level1)
{
    auto customSpan = AceType::MakeRefPtr<CustomSpan>();
    auto spanString = AceType::MakeRefPtr<SpanString>(customSpan);
    EXPECT_EQ(spanString->GetLength(), 1);
    spanString->AddCustomSpan();
    spanString->RemoveCustomSpan();
    auto spans = spanString->GetSpans(0, 1);
    EXPECT_EQ(spans.size(), 1);
    EXPECT_NE(spanString->GetSpan(0, 1, SpanType::CustomSpan), nullptr);
    EXPECT_EQ(spanString->GetSpans(0, 1, SpanType::Font).size(), 0);
    EXPECT_EQ(spanString->GetSpan(0, 1, SpanType::Image), nullptr);
}

/**
 * @tc.name: FrameNodeDirtyBattery002
 * @tc.desc: Test span string frame node weak ref and dirty mark.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringBatteryTest, FrameNodeDirtyBattery002, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"abc");
    auto frameNode = AceType::MakeRefPtr<FrameNode>(V2::TEXT_ETS_TAG, -1, AceType::MakeRefPtr<Pattern>());
    spanString->SetFramNode(Referenced::WeakClaim(AceType::RawPtr(frameNode)));
    spanString->MarkDirtyFrameNode();
    WeakPtr<FrameNode> nullNode;
    spanString->SetFramNode(nullNode);
    spanString->MarkDirtyFrameNode();
    EXPECT_EQ(spanString->GetLength(), 3);
}

/**
 * @tc.name: ImageSpanStringBattery003
 * @tc.desc: Test span string with image options builds span items and layout info.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringBatteryTest, ImageSpanStringBattery003, TestSize.Level1)
{
    ImageSpanOptions options;
    options.image = TEST_IMAGE_SRC;
    ImageSpanAttribute attribute;
    attribute.size = ImageSpanSize { CalcDimension(Dimension(30.0)), CalcDimension(Dimension(40.0)) };
    attribute.verticalAlign = VerticalAlign::BOTTOM;
    attribute.objectFit = ImageFit::COVER;
    attribute.borderRadius = NG::BorderRadiusProperty();
    attribute.resizableSlice = ImageResizableSlice { Dimension(1.0), Dimension(2.0), Dimension(3.0), Dimension(4.0) };
    options.imageAttribute = attribute;
    auto spanString = AceType::MakeRefPtr<SpanString>(options);
    EXPECT_EQ(spanString->GetLength(), 1);
    auto spanItems = spanString->GetSpanItems();
    EXPECT_EQ(spanItems.size(), 1);
    std::optional<double> maxWidth = 100.0;
    auto layoutInfo = SpanString::GetLayoutInfo(spanString, maxWidth);
    (void)layoutInfo;
}

/**
 * @tc.name: SubStringBattery004
 * @tc.desc: Test sub span string extraction and typed span queries.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringBatteryTest, SubStringBattery004, TestSize.Level1)
{
    Font font { OHOS::Ace::FontWeight::BOLD, Dimension(20.0, DimensionUnit::VP), OHOS::Ace::FontStyle::ITALIC,
        std::vector<std::string> { "TestSans" }, Color::RED };
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    spanString->BindWithSpans({ AceType::MakeRefPtr<FontSpan>(font, 0, 5) });
    auto subWhole = spanString->GetSubSpanString(0, 10);
    EXPECT_NE(subWhole, nullptr);
    auto subHalf = spanString->GetSubSpanString(1, 3, true, true);
    EXPECT_NE(subHalf, nullptr);
    auto subHalfOnly = spanString->GetSubSpanString(1, 3, false, false);
    EXPECT_NE(subHalfOnly, nullptr);
    auto subZero = spanString->GetSubSpanString(0, 0);
    EXPECT_NE(subZero, nullptr);
    EXPECT_EQ(spanString->GetSpans(0, 10).size(), 1);
    EXPECT_EQ(spanString->GetSpans(0, 10, SpanType::Font).size(), 1);
    EXPECT_EQ(spanString->GetSpans(0, 10, SpanType::Image).size(), 0);
    EXPECT_NE(spanString->GetSpan(0, 10, SpanType::Font), nullptr);
    EXPECT_EQ(spanString->GetSpan(0, 10, SpanType::Image), nullptr);
    EXPECT_FALSE(spanString->GetWholeSpans(0, 10, SpanType::Font).empty());
}

/**
 * @tc.name: TlvRoundtripBattery005
 * @tc.desc: Test span string tlv encode and decode roundtrip.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringBatteryTest, TlvRoundtripBattery005, TestSize.Level1)
{
    Font font { OHOS::Ace::FontWeight::BOLD, Dimension(20.0, DimensionUnit::VP), OHOS::Ace::FontStyle::ITALIC,
        std::vector<std::string> { "TestSans" }, Color::RED };
    auto spanString = AceType::MakeRefPtr<SpanString>(u"abc");
    spanString->BindWithSpans({ AceType::MakeRefPtr<FontSpan>(font, 0, 3) });
    std::vector<uint8_t> buff;
    EXPECT_TRUE(spanString->EncodeTlv(buff));
    EXPECT_FALSE(buff.empty());
    auto decoded = SpanString::DecodeTlv(buff);
    ASSERT_NE(decoded, nullptr);
    EXPECT_EQ(decoded->GetU16string(), u"abc");
    auto decodedWithCallback = SpanString::DecodeTlv(buff,
        [](const std::vector<uint8_t>& data, int32_t start, int32_t end) {
            return AceType::MakeRefPtr<ExtSpan>();
        }, -1);
    EXPECT_NE(decodedWithCallback, nullptr);
}

/**
 * @tc.name: SetItemsBattery006
 * @tc.desc: Test span string set span items, span map and equality.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringBatteryTest, SetItemsBattery006, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"abc");
    auto spanItem = AceType::MakeRefPtr<SpanItem>();
    spanItem->position = 0;
    spanItem->content = u"a";
    std::list<RefPtr<SpanItem>> spanItems { spanItem };
    spanString->SetSpanItems(std::move(spanItems));
    Font font { OHOS::Ace::FontWeight::BOLD, Dimension(20.0, DimensionUnit::VP), OHOS::Ace::FontStyle::ITALIC,
        std::vector<std::string> { "TestSans" }, Color::RED };
    std::unordered_map<SpanType, std::list<RefPtr<SpanBase>>> spansMap;
    spansMap[SpanType::Font] = { AceType::MakeRefPtr<FontSpan>(font, 0, 3) };
    spanString->SetSpanMap(std::move(spansMap));
    spanString->AppendSpanItem(spanItem);
    spanString->SetString(u"xyz");
    EXPECT_EQ(spanString->GetU16string(), u"xyz");
    auto spanStringA = AceType::MakeRefPtr<SpanString>(u"xyz");
    spanStringA->BindWithSpans({ AceType::MakeRefPtr<FontSpan>(font, 0, 3) });
    auto spanStringB = AceType::MakeRefPtr<SpanString>(u"xyz");
    spanStringB->BindWithSpans({ AceType::MakeRefPtr<FontSpan>(font, 0, 3) });
    EXPECT_TRUE(spanStringA->IsEqualToSpanString(spanStringB));
    EXPECT_TRUE(*spanStringA == *spanStringB);
    auto diffString = AceType::MakeRefPtr<SpanString>(u"other");
    EXPECT_FALSE(spanStringA->IsEqualToSpanString(diffString));
}

/**
 * @tc.name: ToSpanFamilyBattery007
 * @tc.desc: Test span string to-x-span converters for span items.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringBatteryTest, ToSpanFamilyBattery007, TestSize.Level1)
{
    Font font { OHOS::Ace::FontWeight::BOLD, Dimension(20.0, DimensionUnit::VP), OHOS::Ace::FontStyle::ITALIC,
        std::vector<std::string> { "TestSans" }, Color::RED };
    auto spanString = AceType::MakeRefPtr<SpanString>(u"abcdef");
    spanString->BindWithSpans({ AceType::MakeRefPtr<FontSpan>(font, 0, 6),
        AceType::MakeRefPtr<BaselineOffsetSpan>(Dimension(2.0), 0, 6),
        AceType::MakeRefPtr<LetterSpacingSpan>(Dimension(1.0), 0, 6) });
    auto spanItems = spanString->GetSpanItems();
    ASSERT_FALSE(spanItems.empty());
    auto spanItem = spanItems.front();
    EXPECT_NE(spanString->ToFontSpan(spanItem, 0, 1), nullptr);
    EXPECT_NE(spanString->ToBaselineOffsetSpan(spanItem, 0, 1), nullptr);
    EXPECT_NE(spanString->ToLetterSpacingSpan(spanItem, 0, 1), nullptr);
    EXPECT_NE(spanString->ToDecorationSpan(spanItem, 0, 1), nullptr);
    EXPECT_NE(spanString->ToLineHeightSpan(spanItem, 0, 1), nullptr);
    EXPECT_NE(spanString->ToLineSpacingSpan(spanItem, 0, 1), nullptr);
    EXPECT_NE(spanString->ToBackgroundColorSpan(spanItem, 0, 1), nullptr);
    EXPECT_NE(spanString->ToTextShadowSpan(spanItem, 0, 1), nullptr);
    EXPECT_NE(spanString->ToGestureSpan(spanItem, 0, 1), nullptr);
    spanString->ToUrlSpan(spanItem, 0, 1);
    EXPECT_NE(spanString->ToParagraphStyleSpan(spanItem, 0, 1), nullptr);
    spanString->UpdateSpansMap();
    EXPECT_FALSE(spanString->ToString().empty());
}
} // namespace OHOS::Ace::NG
