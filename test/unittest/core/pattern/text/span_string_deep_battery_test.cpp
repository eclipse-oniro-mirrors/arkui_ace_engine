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
} // namespace

class SpanStringDeepBatteryTest : public testing::Test {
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
 * @tc.name: MultiOverlapDecorationBattery001
 * @tc.desc: Test multi-decoration merge with multi-overlap and removeOriginStyle arm.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringDeepBatteryTest, MultiOverlapDecorationBattery001, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"01234567890123456789");
    std::vector<TextDecoration> types1 { TextDecoration::OVERLINE, TextDecoration::UNDERLINE };
    std::vector<TextDecoration> types2 { TextDecoration::UNDERLINE, TextDecoration::LINE_THROUGH };
    std::vector<TextDecoration> types3 { TextDecoration::OVERLINE, TextDecoration::LINE_THROUGH };
    std::vector<TextDecoration> types4 { TextDecoration::OVERLINE, TextDecoration::UNDERLINE };
    auto decoA = AceType::MakeRefPtr<DecorationSpan>(types1, Color::RED,
        OHOS::Ace::TextDecorationStyle::SOLID, 1.0f, std::nullopt, 0, 10, nullptr);
    auto decoB = AceType::MakeRefPtr<DecorationSpan>(types2, Color::BLUE,
        OHOS::Ace::TextDecorationStyle::DOUBLE, 1.5f, std::nullopt, 2, 8, nullptr);
    auto decoC = AceType::MakeRefPtr<DecorationSpan>(types3, Color::GREEN,
        OHOS::Ace::TextDecorationStyle::DOTTED, 2.0f, std::nullopt, 9, 20, nullptr);
    auto decoD = AceType::MakeRefPtr<DecorationSpan>(types4, Color::BLACK,
        OHOS::Ace::TextDecorationStyle::WAVY, 1.0f, std::nullopt, 5, 15, nullptr);
    spanString->AddSpan(decoA);
    spanString->AddSpan(decoB);
    spanString->AddSpan(decoC);
    spanString->AddSpan(decoD, true, false, true);
    auto found = spanString->GetSpan(0, 20, SpanType::Decoration);
    EXPECT_NE(found, nullptr);
    auto decoSingle = AceType::MakeRefPtr<DecorationSpan>(types1, Color::RED,
        OHOS::Ace::TextDecorationStyle::SOLID, 1.0f, std::nullopt, 12, 18, nullptr);
    spanString->AddSpan(decoSingle);
    EXPECT_NE(spanString->GetSpan(12, 6, SpanType::Decoration), nullptr);
}

/**
 * @tc.name: GetSubSpanListDeepBattery002
 * @tc.desc: Test GetSubSpanString splitting across multiple spans.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringDeepBatteryTest, GetSubSpanListDeepBattery002, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    Font font1;
    font1.fontColor = Color::RED;
    Font font2;
    font2.fontColor = Color::BLUE;
    spanString->AddSpan(AceType::MakeRefPtr<FontSpan>(font1, 0, 5));
    spanString->AddSpan(AceType::MakeRefPtr<FontSpan>(font2, 5, 10));
    spanString->AddSpan(AceType::MakeRefPtr<LineHeightSpan>(TEST_DIMENSION, std::nullopt, 2, 8));
    GestureStyle gestureStyle;
    gestureStyle.onClick = [](GestureEvent&) {};
    spanString->AddSpan(AceType::MakeRefPtr<GestureSpan>(gestureStyle, 1, 3));
    auto sub = spanString->GetSubSpanString(3, 4);
    ASSERT_NE(sub, nullptr);
    EXPECT_EQ(sub->GetSpans(0, 4, SpanType::Font).size(), 2);
    EXPECT_EQ(sub->GetSpans(0, 4, SpanType::LineHeight).size(), 1);
    EXPECT_EQ(sub->GetSpans(0, 4, SpanType::Gesture).size(), 0);
    auto subAll = spanString->GetSubSpanString(0, 10);
    ASSERT_NE(subAll, nullptr);
    EXPECT_EQ(subAll->GetSpans(0, 10, SpanType::Font).size(), 2);
    EXPECT_EQ(subAll->GetSpans(0, 10, SpanType::Gesture).size(), 1);
    auto subInside = spanString->GetSubSpanString(4, 1);
    ASSERT_NE(subInside, nullptr);
}

/**
 * @tc.name: AddSpecialSpanVariantsBattery003
 * @tc.desc: Test AddSpecialSpan insert positions (head/middle/tail) for image and custom spans.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringDeepBatteryTest, AddSpecialSpanVariantsBattery003, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    ImageSpanOptions options;
    options.image = "picture.png";
    spanString->AddSpan(AceType::MakeRefPtr<ImageSpan>(options, 5));
    spanString->AddSpan(AceType::MakeRefPtr<ImageSpan>(options, 2));
    spanString->AddSpan(AceType::MakeRefPtr<ImageSpan>(options, 9));
    auto customTail = AceType::MakeRefPtr<CustomSpan>();
    customTail->UpdateStartIndex(8);
    customTail->UpdateEndIndex(9);
    spanString->AddSpan(customTail);
    auto customHead = AceType::MakeRefPtr<CustomSpan>();
    customHead->UpdateStartIndex(0);
    customHead->UpdateEndIndex(1);
    spanString->AddSpan(customHead);
    auto customMid = AceType::MakeRefPtr<CustomSpan>();
    customMid->UpdateStartIndex(4);
    customMid->UpdateEndIndex(6);
    spanString->AddSpan(customMid);
    EXPECT_TRUE(spanString->ContainSpecialNode(0, 10));
    EXPECT_TRUE(spanString->ContainSpecialNode(5, 1));
    EXPECT_TRUE(spanString->ContainSpecialNode(8, 2));
    auto sub = spanString->GetSubSpanString(0, 10);
    ASSERT_NE(sub, nullptr);
    EXPECT_TRUE(sub->ContainSpecialNode(0, 10));
}

/**
 * @tc.name: ParagraphGradientBattery004
 * @tc.desc: Test ToParagraphStyleSpan gradient and colorShaderStyle branches via UpdateSpansMap.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStringDeepBatteryTest, ParagraphGradientBattery004, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    auto item = AceType::MakeRefPtr<SpanItem>();
    item->interval = { 0, 10 };
    item->content = u"0123456789";
    ASSERT_NE(item->textLineStyle, nullptr);
    NG::Gradient gradient;
    gradient.CreateGradientWithType(NG::GradientType::RADIAL);
    gradient.AddColor(NG::GradientColor(Color::RED));
    gradient.SetRepeat(true);
    item->textLineStyle->SetGradient(gradient);
    item->textLineStyle->UpdateColorShaderStyle(Color::BLUE);
    item->textLineStyle->UpdateTextAlign(OHOS::Ace::TextAlign::END);
    item->textLineStyle->UpdateMaxLines(5);
    std::list<RefPtr<SpanItem>> spanItems;
    spanItems.push_back(item);
    spanString->SetSpanItems(std::move(spanItems));
    spanString->UpdateSpansMap();
    auto spansMap = spanString->GetSpansMap();
    EXPECT_GT(spansMap.count(SpanType::ParagraphStyle), 0);
    auto paragraphSpan = spanString->GetSpan(0, 10, SpanType::ParagraphStyle);
    EXPECT_NE(paragraphSpan, nullptr);
    EXPECT_FALSE(paragraphSpan->ToString().empty());
}
} // namespace OHOS::Ace::NG
