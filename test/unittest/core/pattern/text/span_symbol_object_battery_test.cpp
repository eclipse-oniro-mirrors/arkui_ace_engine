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
#include "core/components_ng/pattern/text/span/symbol_span_model_ng.h"
#include "core/components_ng/pattern/text/span_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Dimension TEST_DIMENSION(5.0);
const uint32_t TEST_SYMBOL_ID = 1;
const std::string TEST_SYMBOL_FAMILY = "CustomFont";
std::vector<std::string> TEST_FONT_FAMILIES = { "TestSans" };
constexpr int32_t TEST_MAX_LINES = 3;
constexpr int32_t TEST_VARIABLE_FONT_WEIGHT = 100;
constexpr int32_t TEST_SPAN_END = 10;
constexpr int32_t TEST_SUBSPAN_END = 5;
std::vector<Color> TEST_SYMBOL_COLORS = { Color::RED, Color::GREEN };

void CheckFontSpanToStringArms()
{
    auto fontEmpty = AceType::MakeRefPtr<FontSpan>(Font());
    EXPECT_FALSE(fontEmpty->ToString().empty());
    auto fontEmpty2 = AceType::MakeRefPtr<FontSpan>(Font());
    EXPECT_TRUE(fontEmpty->IsAttributesEqual(fontEmpty2));
    Font richFont;
    richFont.fontColor = Color::RED;
    richFont.fontFamiliesNG = TEST_FONT_FAMILIES;
    richFont.fontSize = TEST_DIMENSION;
    richFont.fontStyle = OHOS::Ace::FontStyle::ITALIC;
    richFont.fontWeight = FontWeight::BOLD;
    richFont.strokeWidth = TEST_DIMENSION;
    richFont.strokeColor = Color::BLUE;
    richFont.variableFontWeight = TEST_VARIABLE_FONT_WEIGHT;
    richFont.enableVariableFontWeight = true;
    richFont.enableDeviceFontWeightCategory = true;
    richFont.fontVariations = FONT_VARIATIONS_LIST {
        FontVariation { "wght", 400.0, std::nullopt },
        FontVariation { "wght", 500.0, std::optional<bool>(true) },
        FontVariation { "wght", 600.0, std::optional<bool>(false) }
    };
    auto fontRich = AceType::MakeRefPtr<FontSpan>(richFont, 0, TEST_SPAN_END);
    EXPECT_FALSE(fontRich->ToString().empty());
    EXPECT_FALSE(fontRich->IsAttributesEqual(fontEmpty));
}

void CheckCommonSpanToStringArms()
{
    auto gestureEmpty = AceType::MakeRefPtr<GestureSpan>(GestureStyle());
    EXPECT_FALSE(gestureEmpty->ToString().empty());
    EXPECT_FALSE(gestureEmpty->IsAttributesEqual(AceType::MakeRefPtr<GestureSpan>(GestureStyle())));
    auto shadowSpan = AceType::MakeRefPtr<TextShadowSpan>(
        std::vector<Shadow> { Shadow(1.0), Shadow(2.0) }, 0, TEST_SPAN_END);
    EXPECT_FALSE(shadowSpan->ToString().empty());
    EXPECT_FALSE(shadowSpan->IsAttributesEqual(
        AceType::MakeRefPtr<TextShadowSpan>(std::vector<Shadow> { Shadow(3.0) }, 0, TEST_SPAN_END)));
    ImageSpanOptions imageOptions;
    imageOptions.image = "picture.png";
    auto imageSpan1 = AceType::MakeRefPtr<ImageSpan>(imageOptions, 0);
    auto imageSpan2 = AceType::MakeRefPtr<ImageSpan>(imageOptions, 0);
    EXPECT_FALSE(imageSpan1->IsAttributesEqual(imageSpan2));
    ImageSpanOptions otherOptions;
    otherOptions.image = "other.png";
    EXPECT_FALSE(imageSpan1->IsAttributesEqual(AceType::MakeRefPtr<ImageSpan>(otherOptions, 0)));
    auto customSpanFull = AceType::MakeRefPtr<CustomSpan>(
        std::optional<std::function<CustomSpanMetrics(CustomSpanMeasureInfo)>>(nullptr),
        std::optional<std::function<void(NG::DrawingContext&, CustomSpanOptions)>>(nullptr), 0, TEST_SPAN_END);
    EXPECT_FALSE(customSpanFull->ToString().empty());
    EXPECT_NE(customSpanFull->GetSubSpan(0, 1), nullptr);
}

void CheckParagraphSpanToStringArms()
{
    SpanParagraphStyle paragraphStyle;
    paragraphStyle.align = OHOS::Ace::TextAlign::CENTER;
    paragraphStyle.maxLines = TEST_MAX_LINES;
    paragraphStyle.textOverflow = OHOS::Ace::TextOverflow::ELLIPSIS;
    paragraphStyle.wordBreak = OHOS::Ace::WordBreak::BREAK_ALL;
    paragraphStyle.textIndent = TEST_DIMENSION;
    paragraphStyle.paragraphSpacing = TEST_DIMENSION;
    paragraphStyle.textDirection = OHOS::Ace::TextDirection::LTR;
    auto paragraphSpan = AceType::MakeRefPtr<ParagraphStyleSpan>(paragraphStyle, 0, TEST_SPAN_END);
    auto paragraphItem = AceType::MakeRefPtr<SpanItem>();
    paragraphSpan->ApplyToSpanItem(paragraphItem, SpanOperation::ADD);
    auto pixelMap = AceType::MakeRefPtr<MockPixelMap>();
    paragraphSpan->SetPixelMap(pixelMap);
    EXPECT_FALSE(paragraphSpan->ToString().empty());
    EXPECT_NE(paragraphSpan->GetSubSpan(0, TEST_SUBSPAN_END), nullptr);
    auto napiParagraph = AceType::MakeRefPtr<NapiParagraphStyleSpan>();
    EXPECT_NE(napiParagraph->GetSubSpan(0, TEST_SUBSPAN_END), nullptr);
    napiParagraph->ClearSpecialData();
}

void CheckLineBackgroundSpanToStringArms()
{
    auto lineHeightDefault = AceType::MakeRefPtr<LineHeightSpan>();
    EXPECT_FALSE(lineHeightDefault->ToString().empty());
    auto lineHeightFull = AceType::MakeRefPtr<LineHeightSpan>(
        TEST_DIMENSION, std::optional<double>(1.5), 0, TEST_SPAN_END);
    EXPECT_FALSE(lineHeightFull->IsAttributesEqual(
        AceType::MakeRefPtr<LineHeightSpan>(TEST_DIMENSION, std::nullopt, 0, TEST_SPAN_END)));
    auto lineSpacingDefault = AceType::MakeRefPtr<LineSpacingSpan>();
    EXPECT_FALSE(lineSpacingDefault->ToString().empty());
    auto lineSpacingFull = AceType::MakeRefPtr<LineSpacingSpan>(
        TEST_DIMENSION, std::optional<LineSpacingOptions>(LineSpacingOptions { true }), 0, TEST_SPAN_END);
    EXPECT_FALSE(lineSpacingFull->IsAttributesEqual(
        AceType::MakeRefPtr<LineSpacingSpan>(TEST_DIMENSION, std::nullopt, 0, TEST_SPAN_END)));
    auto backgroundDefault = AceType::MakeRefPtr<BackgroundColorSpan>(std::nullopt);
    EXPECT_FALSE(backgroundDefault->ToString().empty());
    TextBackgroundStyle backgroundStyle;
    backgroundStyle.backgroundColor = Color::RED;
    auto backgroundFull = AceType::MakeRefPtr<BackgroundColorSpan>(
        std::optional<TextBackgroundStyle>(backgroundStyle), 0, TEST_SPAN_END);
    EXPECT_FALSE(backgroundFull->IsAttributesEqual(backgroundDefault));
    auto napiGesture = AceType::MakeRefPtr<NapiGestureSpan>();
    EXPECT_FALSE(napiGesture->IsAttributesEqual(AceType::MakeRefPtr<NapiGestureSpan>()));
    napiGesture->ClearSpecialData();
}
} // namespace

class SpanSymbolObjectBatteryTest : public testing::Test {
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
 * @tc.name: SymbolPropertyArmsBattery001
 * @tc.desc: Test SymbolSpanModelNG setters with same-value and changed-value calls plus resets.
 * @tc.type: FUNC
 */
HWTEST_F(SpanSymbolObjectBatteryTest, SymbolPropertyArmsBattery001, TestSize.Level1)
{
    SymbolSpanModelNG symbolSpanModelNG;
    symbolSpanModelNG.Create(TEST_SYMBOL_ID);
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(spanNode, nullptr);

    symbolSpanModelNG.SetFontSize(TEST_DIMENSION);
    symbolSpanModelNG.SetFontSize(TEST_DIMENSION);
    symbolSpanModelNG.SetFontSize(Dimension(30.0));
    symbolSpanModelNG.SetFontWeight(FontWeight::BOLD);
    symbolSpanModelNG.SetFontWeight(FontWeight::BOLD);
    symbolSpanModelNG.SetFontWeight(FontWeight::LIGHTER);
    symbolSpanModelNG.SetFontFamilies(TEST_FONT_FAMILIES);
    symbolSpanModelNG.SetFontFamilies(TEST_FONT_FAMILIES);
    std::vector<std::string> otherFamilies { TEST_SYMBOL_FAMILY };
    symbolSpanModelNG.SetFontFamilies(otherFamilies);
    symbolSpanModelNG.SetFontColor(TEST_SYMBOL_COLORS);
    symbolSpanModelNG.SetFontColor(TEST_SYMBOL_COLORS);
    std::vector<Color> otherColors { Color::BLUE };
    symbolSpanModelNG.SetFontColor(otherColors);
    symbolSpanModelNG.SetSymbolType(SymbolType::SYSTEM);
    symbolSpanModelNG.SetSymbolRenderingStrategy(1);
    symbolSpanModelNG.SetSymbolRenderingStrategy(1);
    symbolSpanModelNG.SetSymbolRenderingStrategy(2);
    symbolSpanModelNG.SetSymbolEffect(1);
    symbolSpanModelNG.SetSymbolEffect(1);
    symbolSpanModelNG.SetSymbolEffect(2);
    symbolSpanModelNG.SetVariableFontWeight(100);
    symbolSpanModelNG.SetVariableFontWeight(100);
    symbolSpanModelNG.SetVariableFontWeight(200);
    symbolSpanModelNG.SetEnableVariableFontWeight(true);
    symbolSpanModelNG.SetEnableVariableFontWeight(true);
    symbolSpanModelNG.SetEnableVariableFontWeight(false);
    symbolSpanModelNG.SetEnableDeviceFontWeightCategory(true);
    symbolSpanModelNG.SetEnableDeviceFontWeightCategory(true);
    symbolSpanModelNG.ResetVariableFontWeight();
    symbolSpanModelNG.ResetEnableVariableFontWeight();
    symbolSpanModelNG.ResetEnableDeviceFontWeightCategory();
}

/**
 * @tc.name: SymbolFrameNodeArmsBattery002
 * @tc.desc: Test SymbolSpanModelNG FrameNode* overloads (bridge, null, non-span node branches).
 * @tc.type: FUNC
 */
HWTEST_F(SpanSymbolObjectBatteryTest, SymbolFrameNodeArmsBattery002, TestSize.Level1)
{
    SymbolSpanModelNG symbolSpanModelNG;
    symbolSpanModelNG.Create(TEST_SYMBOL_ID);
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);
    auto* bridgeNode = reinterpret_cast<FrameNode*>(Referenced::RawPtr(spanNode));
    EXPECT_NE(bridgeNode, nullptr);

    symbolSpanModelNG.SetFontSize(nullptr, TEST_DIMENSION);
    symbolSpanModelNG.SetFontSize(bridgeNode, TEST_DIMENSION);
    symbolSpanModelNG.SetFontWeight(nullptr, FontWeight::BOLD);
    symbolSpanModelNG.SetFontWeight(bridgeNode, FontWeight::BOLD);
    symbolSpanModelNG.SetFontColor(nullptr, TEST_SYMBOL_COLORS);
    symbolSpanModelNG.SetFontColor(bridgeNode, TEST_SYMBOL_COLORS);
    symbolSpanModelNG.SetSymbolRenderingStrategy(nullptr, 1);
    symbolSpanModelNG.SetSymbolRenderingStrategy(bridgeNode, 1);
    symbolSpanModelNG.SetSymbolEffect(nullptr, 1);
    symbolSpanModelNG.SetSymbolEffect(bridgeNode, 1);
    symbolSpanModelNG.SetVariableFontWeight(nullptr, 100);
    symbolSpanModelNG.SetVariableFontWeight(bridgeNode, 100);
    symbolSpanModelNG.ResetVariableFontWeight(nullptr);
    symbolSpanModelNG.ResetVariableFontWeight(bridgeNode);
    symbolSpanModelNG.SetEnableVariableFontWeight(nullptr, true);
    symbolSpanModelNG.SetEnableVariableFontWeight(bridgeNode, true);
    symbolSpanModelNG.ResetEnableVariableFontWeight(nullptr);
    symbolSpanModelNG.ResetEnableVariableFontWeight(bridgeNode);
    symbolSpanModelNG.SetEnableDeviceFontWeightCategory(nullptr, true);
    symbolSpanModelNG.SetEnableDeviceFontWeightCategory(bridgeNode, true);
    symbolSpanModelNG.ResetEnableDeviceFontWeightCategory(nullptr);
    symbolSpanModelNG.ResetEnableDeviceFontWeightCategory(bridgeNode);

    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto plainFrameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    auto* plainNode = AceType::RawPtr(plainFrameNode);
    EXPECT_NE(plainNode, nullptr);
    symbolSpanModelNG.SetFontSize(plainNode, TEST_DIMENSION);
    symbolSpanModelNG.SetFontWeight(plainNode, FontWeight::BOLD);
    symbolSpanModelNG.SetFontColor(plainNode, TEST_SYMBOL_COLORS);
    symbolSpanModelNG.SetSymbolRenderingStrategy(plainNode, 1);
    symbolSpanModelNG.SetSymbolEffect(plainNode, 1);
    symbolSpanModelNG.SetVariableFontWeight(plainNode, 100);
    symbolSpanModelNG.ResetVariableFontWeight(plainNode);
    symbolSpanModelNG.SetEnableVariableFontWeight(plainNode, true);
    symbolSpanModelNG.ResetEnableVariableFontWeight(plainNode);
    symbolSpanModelNG.SetEnableDeviceFontWeightCategory(plainNode, true);
    symbolSpanModelNG.ResetEnableDeviceFontWeightCategory(plainNode);
}

/**
 * @tc.name: SpanObjectToStringArmsBattery003
 * @tc.desc: Test span family ToString/IsAttributesEqual branches with minimal and rich variants.
 * @tc.type: FUNC
 */
HWTEST_F(SpanSymbolObjectBatteryTest, SpanObjectToStringArmsBattery003, TestSize.Level1)
{
    CheckFontSpanToStringArms();
    CheckCommonSpanToStringArms();
    CheckParagraphSpanToStringArms();
    CheckLineBackgroundSpanToStringArms();
}

/**
 * @tc.name: DecorationSpanTypeOpsBattery004
 * @tc.desc: Test DecorationSpan type add/remove branches and thickness scale getter.
 * @tc.type: FUNC
 */
HWTEST_F(SpanSymbolObjectBatteryTest, DecorationSpanTypeOpsBattery004, TestSize.Level1)
{
    std::vector<TextDecoration> noneTypes { TextDecoration::NONE };
    auto decoSpan = AceType::MakeRefPtr<DecorationSpan>(noneTypes, std::nullopt,
        std::nullopt, std::nullopt, std::nullopt, 0, 10, nullptr);
    decoSpan->AddTextDecorationType(TextDecoration::NONE);
    EXPECT_EQ(decoSpan->GetTextDecorationTypes().size(), 1);
    decoSpan->AddTextDecorationType(TextDecoration::UNDERLINE);
    EXPECT_EQ(decoSpan->GetTextDecorationTypes().size(), 1);
    EXPECT_EQ(decoSpan->GetTextDecorationTypes()[0], TextDecoration::UNDERLINE);
    decoSpan->AddTextDecorationType(TextDecoration::UNDERLINE);
    EXPECT_EQ(decoSpan->GetTextDecorationTypes().size(), 1);
    decoSpan->AddTextDecorationType(TextDecoration::LINE_THROUGH);
    EXPECT_EQ(decoSpan->GetTextDecorationTypes().size(), 2);
    decoSpan->RemoveTextDecorationType(TextDecoration::OVERLINE);
    EXPECT_EQ(decoSpan->GetTextDecorationTypes().size(), 2);
    decoSpan->RemoveTextDecorationType(TextDecoration::LINE_THROUGH);
    EXPECT_EQ(decoSpan->GetTextDecorationTypes().size(), 1);
    EXPECT_EQ(decoSpan->GetTextDecorationFirst(), TextDecoration::UNDERLINE);
    EXPECT_FALSE(decoSpan->GetLineThicknessScale().has_value());
    auto decoThick = AceType::MakeRefPtr<DecorationSpan>(noneTypes, std::nullopt,
        std::nullopt, 1.5f, std::nullopt, 0, 10, nullptr);
    EXPECT_TRUE(decoThick->GetLineThicknessScale().has_value());
    EXPECT_EQ(decoThick->GetLineThicknessScale().value(), 1.5f);
}
} // namespace OHOS::Ace::NG
