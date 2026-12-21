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
#include "core/components_ng/pattern/text/span_node.h"
#include "core/components_ng/property/gradient_property.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string TEST_IMAGE_SRC = "picture.png";
constexpr double TEST_GRADIENT_COLOR_STOP = 0.3;
constexpr double TEST_RADIAL_CENTER_X = 0.5;
constexpr double TEST_RADIAL_CENTER_Y = 0.6;
constexpr double TEST_RADIAL_VERTICAL_SIZE = 0.7;
constexpr double TEST_LINEAR_GRADIENT_ANGLE = 45.0;

void ResetTlvBuffer(std::vector<uint8_t>& buff, int32_t& cursor)
{
    buff.clear();
    cursor = 0;
}

NG::GradientColor MakeGradientColor()
{
    NG::GradientColor gradientColor;
    gradientColor.SetColor(Color::RED);
    gradientColor.SetHasValue(true);
    gradientColor.SetDimension(Dimension(TEST_GRADIENT_COLOR_STOP));
    return gradientColor;
}

void CheckGradientColorsRoundtrip(std::vector<uint8_t>& buff, int32_t& cursor, const NG::GradientColor& color)
{
    NG::Gradient gradient;
    gradient.AddColor(color);
    gradient.SetRepeat(true);
    ResetTlvBuffer(buff, cursor);
    TLVUtil::WriteGradientColors(buff, gradient);
    auto readGradient = TLVUtil::ReadGradientColors(buff, cursor);
    ASSERT_TRUE(readGradient.has_value());
    EXPECT_EQ(readGradient->GetColors().size(), 1);
}

void CheckRadialGradientRoundtrip(std::vector<uint8_t>& buff, int32_t& cursor, const NG::GradientColor& color)
{
    NG::Gradient radial;
    radial.CreateGradientWithType(NG::GradientType::RADIAL);
    radial.GetRadialGradient()->radialCenterX = Dimension(TEST_RADIAL_CENTER_X);
    radial.GetRadialGradient()->radialCenterY = Dimension(TEST_RADIAL_CENTER_Y);
    radial.GetRadialGradient()->radialVerticalSize = Dimension(TEST_RADIAL_VERTICAL_SIZE);
    radial.AddColor(color);
    ResetTlvBuffer(buff, cursor);
    TLVUtil::WriteRadialGradient(buff, radial);
    cursor = 1; // parent reader consumes the outer tag first
    auto readRadial = TLVUtil::ReadRadialGradient(buff, cursor);
    ASSERT_TRUE(readRadial.has_value());
    ASSERT_NE(readRadial->GetRadialGradient(), nullptr);
}

void CheckLinearGradientRoundtrip(std::vector<uint8_t>& buff, int32_t& cursor, const NG::GradientColor& color)
{
    NG::Gradient linear;
    linear.CreateGradientWithType(NG::GradientType::LINEAR);
    linear.GetLinearGradient()->linearX = NG::GradientDirection::START_TO_END;
    linear.GetLinearGradient()->angle = Dimension(TEST_LINEAR_GRADIENT_ANGLE);
    linear.AddColor(color);
    ResetTlvBuffer(buff, cursor);
    TLVUtil::WriteLinearGradient(buff, linear);
    cursor = 1; // parent reader consumes the outer tag first
    auto readLinear = TLVUtil::ReadLinearGradient(buff, cursor);
    ASSERT_TRUE(readLinear.has_value());
    ASSERT_NE(readLinear->GetLinearGradient(), nullptr);
}
} // namespace

class SpanObjectBatteryTest : public testing::Test {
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

protected:
    RefPtr<SpanItem> MakeSpanItem()
    {
        auto spanItem = AceType::MakeRefPtr<SpanItem>();
        spanItem->position = 0;
        return spanItem;
    }
};

/**
 * @tc.name: FontSpanBattery001
 * @tc.desc: Test font span apply/toString/equal family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, FontSpanBattery001, TestSize.Level1)
{
    Font font { OHOS::Ace::FontWeight::BOLD, Dimension(20.0, DimensionUnit::VP), OHOS::Ace::FontStyle::ITALIC,
        std::vector<std::string> { "TestSans" }, Color::RED };
    font.fontVariations = FONT_VARIATIONS_LIST { FontVariation { "wght", 400.0f, std::nullopt } };
    auto fontSpan = AceType::MakeRefPtr<FontSpan>(font, 0, 10);
    EXPECT_EQ(fontSpan->GetLength(), 10);
    fontSpan->UpdateStartIndex(2);
    fontSpan->UpdateEndIndex(8);
    EXPECT_EQ(fontSpan->GetStartIndex(), 2);
    EXPECT_EQ(fontSpan->GetEndIndex(), 8);
    EXPECT_EQ(fontSpan->GetSpanType(), SpanType::Font);
    auto spanItem = MakeSpanItem();
    fontSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    fontSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(fontSpan->ToString().empty());
    EXPECT_TRUE(fontSpan->IsAttributesEqual(AceType::MakeRefPtr<FontSpan>(font, 0, 5)));
    Font otherFont = font;
    otherFont.fontColor = Color::BLUE;
    EXPECT_FALSE(fontSpan->IsAttributesEqual(AceType::MakeRefPtr<FontSpan>(otherFont, 0, 5)));
    EXPECT_FALSE(fontSpan->IsAttributesEqual(AceType::MakeRefPtr<LetterSpacingSpan>(Dimension(1.0), 0, 5)));
}

/**
 * @tc.name: DecorationSpanBattery002
 * @tc.desc: Test decoration span setters, apply and equal family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, DecorationSpanBattery002, TestSize.Level1)
{
    auto decorationSpan = AceType::MakeRefPtr<DecorationSpan>(
        std::vector<TextDecoration>({ TextDecoration::UNDERLINE, TextDecoration::LINE_THROUGH }), Color::BLACK,
        TextDecorationStyle::WAVY, 1.0f, std::optional<TextDecorationOptions>(), 0, 5, nullptr);
    EXPECT_EQ(decorationSpan->GetTextDecorationFirst(), TextDecoration::UNDERLINE);
    decorationSpan->AddTextDecorationType(TextDecoration::OVERLINE);
    decorationSpan->RemoveTextDecorationType(TextDecoration::UNDERLINE);
    decorationSpan->SetTextDecorationTypes(std::vector<TextDecoration>({ TextDecoration::OVERLINE }));
    decorationSpan->SetTextDecorationOptions(TextDecorationOptions { true });
    EXPECT_FALSE(decorationSpan->DecorationTypesToString().empty());
    EXPECT_FALSE(decorationSpan->ToString().empty());
    auto spanItem = MakeSpanItem();
    decorationSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    decorationSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_TRUE(decorationSpan->IsAttributesEqual(AceType::MakeRefPtr<DecorationSpan>(
        std::vector<TextDecoration>({ TextDecoration::OVERLINE }), Color::BLACK,
        TextDecorationStyle::WAVY, 1.0f, std::optional<TextDecorationOptions>(TextDecorationOptions { true }),
        0, 5, nullptr)));
    EXPECT_FALSE(decorationSpan->IsAttributesEqual(AceType::MakeRefPtr<DecorationSpan>(
        std::vector<TextDecoration>({ TextDecoration::OVERLINE }), Color::BLACK,
        TextDecorationStyle::WAVY, 5.0f, std::optional<TextDecorationOptions>(), 0, 5, nullptr)));
    EXPECT_FALSE(decorationSpan->IsAttributesEqual(AceType::MakeRefPtr<DecorationSpan>(
        std::vector<TextDecoration>({ TextDecoration::OVERLINE }), Color::BLACK,
        TextDecorationStyle::DOTTED, 1.0f, std::optional<TextDecorationOptions>(), 0, 5, nullptr)));
    EXPECT_EQ(decorationSpan->GetSpanType(), SpanType::Decoration);
}

/**
 * @tc.name: BaselineLetterSpacingBattery003
 * @tc.desc: Test baseline offset and letter spacing span family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, BaselineLetterSpacingBattery003, TestSize.Level1)
{
    auto baselineSpan = AceType::MakeRefPtr<BaselineOffsetSpan>(Dimension(10.0), 0, 5);
    EXPECT_FLOAT_EQ(baselineSpan->GetBaselineOffset().Value(), 10.0f);
    auto spanItem = MakeSpanItem();
    baselineSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    baselineSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(baselineSpan->ToString().empty());
    EXPECT_TRUE(baselineSpan->IsAttributesEqual(AceType::MakeRefPtr<BaselineOffsetSpan>(Dimension(10.0), 1, 3)));
    EXPECT_FALSE(baselineSpan->IsAttributesEqual(AceType::MakeRefPtr<BaselineOffsetSpan>(Dimension(4.0), 1, 3)));
    EXPECT_NE(baselineSpan->GetSubSpan(1, 3), nullptr);
    EXPECT_EQ(baselineSpan->GetSpanType(), SpanType::BaselineOffset);

    auto letterSpan = AceType::MakeRefPtr<LetterSpacingSpan>(Dimension(2.0), 0, 5);
    EXPECT_FLOAT_EQ(letterSpan->GetLetterSpacing().Value(), 2.0f);
    letterSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    letterSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(letterSpan->ToString().empty());
    EXPECT_TRUE(letterSpan->IsAttributesEqual(AceType::MakeRefPtr<LetterSpacingSpan>(Dimension(2.0), 1, 3)));
    EXPECT_FALSE(letterSpan->IsAttributesEqual(AceType::MakeRefPtr<LetterSpacingSpan>(Dimension(6.0), 1, 3)));
    EXPECT_NE(letterSpan->GetSubSpan(1, 3), nullptr);
    EXPECT_EQ(letterSpan->GetSpanType(), SpanType::LetterSpacing);
}

/**
 * @tc.name: GestureSpanBattery004
 * @tc.desc: Test gesture span and napi gesture span family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, GestureSpanBattery004, TestSize.Level1)
{
    GestureStyle gestureInfo;
    gestureInfo.onClick = [](GestureEvent& info) {};
    gestureInfo.onLongPress = [](GestureEvent& info) {};
    auto gestureSpan = AceType::MakeRefPtr<GestureSpan>(gestureInfo, 0, 5);
    gestureSpan->SetGestureSpanId(7);
    EXPECT_EQ(gestureSpan->GetGestureSpanId(), 7);
    auto spanItem = MakeSpanItem();
    gestureSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    gestureSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(gestureSpan->ToString().empty());
    auto sameIdSpan = AceType::MakeRefPtr<GestureSpan>(GestureStyle(), 0, 5);
    sameIdSpan->SetGestureSpanId(7);
    EXPECT_TRUE(gestureSpan->IsAttributesEqual(sameIdSpan));
    EXPECT_FALSE(gestureSpan->IsAttributesEqual(AceType::MakeRefPtr<GestureSpan>(GestureStyle(), 0, 5)));
    EXPECT_EQ(gestureSpan->GetSpanType(), SpanType::Gesture);

    auto napiSpan = AceType::MakeRefPtr<NapiGestureSpan>(gestureInfo, 0, 5);
    napiSpan->onNapiClick_ = reinterpret_cast<void*>(0x10);
    napiSpan->ClearSpecialData();
    EXPECT_EQ(napiSpan->onNapiClick_, nullptr);
    EXPECT_NE(napiSpan->GetSubSpan(0, 1), nullptr);
}

/**
 * @tc.name: TextShadowSpanBattery005
 * @tc.desc: Test text shadow span apply and equal family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, TextShadowSpanBattery005, TestSize.Level1)
{
    Shadow textShadow;
    textShadow.SetBlurRadius(1.0);
    textShadow.SetOffsetX(2.0);
    textShadow.SetOffsetY(3.0);
    textShadow.SetColor(Color::BLACK);
    std::vector<Shadow> textShadows { textShadow, textShadow };
    auto shadowSpan = AceType::MakeRefPtr<TextShadowSpan>(textShadows, 0, 5);
    auto spanItem = MakeSpanItem();
    shadowSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    shadowSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(shadowSpan->ToString().empty());
    EXPECT_TRUE(shadowSpan->IsAttributesEqual(AceType::MakeRefPtr<TextShadowSpan>(textShadows, 1, 3)));
    EXPECT_FALSE(
        shadowSpan->IsAttributesEqual(AceType::MakeRefPtr<TextShadowSpan>(std::vector<Shadow> { textShadow }, 1, 3)));
    EXPECT_EQ(shadowSpan->GetSpanType(), SpanType::TextShadow);
}

/**
 * @tc.name: BackgroundColorSpanBattery006
 * @tc.desc: Test background color span apply and equal family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, BackgroundColorSpanBattery006, TestSize.Level1)
{
    TextBackgroundStyle style;
    style.backgroundColor = Color::RED;
    style.backgroundRadius = NG::BorderRadiusProperty();
    style.borderWidth = Dimension(1.0);
    style.borderColor = Color::BLACK;
    auto colorSpan = AceType::MakeRefPtr<BackgroundColorSpan>(style, 0, 5);
    colorSpan->SetBackgroundColorGroupId(3);
    EXPECT_EQ(colorSpan->GetBackgroundColor().groupId, 3);
    auto spanItem = MakeSpanItem();
    colorSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    colorSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(colorSpan->ToString().empty());
    auto sameColorSpan = AceType::MakeRefPtr<BackgroundColorSpan>(style, 1, 3);
    sameColorSpan->SetBackgroundColorGroupId(3);
    EXPECT_TRUE(colorSpan->IsAttributesEqual(sameColorSpan));
    EXPECT_EQ(colorSpan->GetSpanType(), SpanType::BackgroundColor);
}

/**
 * @tc.name: ImageSpanBattery007
 * @tc.desc: Test image span apply, toString and equal family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, ImageSpanBattery007, TestSize.Level1)
{
    ImageSpanOptions options;
    options.image = TEST_IMAGE_SRC;
    ImageSpanAttribute attribute;
    attribute.size = ImageSpanSize { CalcDimension(Dimension(30.0)), CalcDimension(Dimension(40.0)) };
    attribute.verticalAlign = VerticalAlign::BOTTOM;
    attribute.objectFit = ImageFit::COVER;
    options.imageAttribute = attribute;
    auto imageSpan = AceType::MakeRefPtr<ImageSpan>(options, 0);
    auto imageSpanItem = AceType::MakeRefPtr<ImageSpanItem>();
    imageSpan->ApplyToSpanItem(imageSpanItem, SpanOperation::ADD);
    imageSpan->ApplyToSpanItem(imageSpanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(imageSpan->ToString().empty());
    EXPECT_TRUE(imageSpan->IsAttributesEqual(AceType::MakeRefPtr<ImageSpan>(options, 0)));
    EXPECT_EQ(imageSpan->GetSpanType(), SpanType::Image);
    EXPECT_NE(imageSpan->GetSubSpan(0, 1), nullptr);
    EXPECT_EQ(imageSpan->GetSubSpan(0, 5), nullptr);
}

/**
 * @tc.name: CustomSpanBattery008
 * @tc.desc: Test custom span setters, apply and equal family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, CustomSpanBattery008, TestSize.Level1)
{
    auto onMeasure = [](CustomSpanMeasureInfo info) {
        CustomSpanMetrics metrics;
        metrics.width = 10.0f;
        return metrics;
    };
    auto onDraw = [](NG::DrawingContext& context, CustomSpanOptions options) {};
    auto customSpan = AceType::MakeRefPtr<CustomSpan>();
    customSpan->SetOnMeasure(onMeasure);
    customSpan->SetOnDraw(onDraw);
    EXPECT_TRUE(customSpan->GetOnMeasure().has_value());
    EXPECT_TRUE(customSpan->GetOnDraw().has_value());
    auto spanItem = MakeSpanItem();
    customSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    customSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(customSpan->ToString().empty());
    EXPECT_FALSE(customSpan->IsAttributesEqual(AceType::MakeRefPtr<CustomSpan>()));
    EXPECT_EQ(customSpan->GetSpanType(), SpanType::CustomSpan);

    auto napiCustom = AceType::MakeRefPtr<NapiCustomSpan>(onMeasure, onDraw, 0, 1);
    napiCustom->onNapiMeasure_ = reinterpret_cast<void*>(0x10);
    napiCustom->ClearSpecialData();
    EXPECT_EQ(napiCustom->onNapiMeasure_, nullptr);
    EXPECT_NE(napiCustom->GetSubSpan(0, 1), nullptr);
}

/**
 * @tc.name: ParagraphStyleSpanBattery009
 * @tc.desc: Test paragraph style span apply, set and equal family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, ParagraphStyleSpanBattery009, TestSize.Level1)
{
    SpanParagraphStyle paragraphStyle;
    paragraphStyle.align = TextAlign::CENTER;
    paragraphStyle.maxLines = 3;
    paragraphStyle.textIndent = Dimension(2.0);
    paragraphStyle.leadingMargin = NG::LeadingMargin();
    paragraphStyle.colorShaderStyle = Color::RED;
    auto styleSpan = AceType::MakeRefPtr<ParagraphStyleSpan>(paragraphStyle, 0, 5);
    auto spanItem = MakeSpanItem();
    styleSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    styleSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(styleSpan->ToString().empty());
    EXPECT_TRUE(styleSpan->IsAttributesEqual(AceType::MakeRefPtr<ParagraphStyleSpan>(paragraphStyle, 1, 3)));
    SpanParagraphStyle otherStyle;
    otherStyle.align = TextAlign::LEFT;
    styleSpan->SetParagraphStyle(otherStyle);
    EXPECT_FALSE(styleSpan->IsAttributesEqual(AceType::MakeRefPtr<ParagraphStyleSpan>(paragraphStyle, 1, 3)));
    EXPECT_EQ(styleSpan->GetSpanType(), SpanType::ParagraphStyle);
    styleSpan->SetPixelMap(AceType::MakeRefPtr<MockPixelMap>());
    auto napiStyle = AceType::MakeRefPtr<NapiParagraphStyleSpan>(paragraphStyle, 0, 5);
    napiStyle->onNapiDrawLeadingMargin_ = reinterpret_cast<void*>(0x10);
    napiStyle->ClearSpecialData();
    EXPECT_EQ(napiStyle->onNapiDrawLeadingMargin_, nullptr);
}

/**
 * @tc.name: LineFamilySpansBattery010
 * @tc.desc: Test line height, line spacing, half leading, url and ext span family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, LineFamilySpansBattery010, TestSize.Level1)
{
    auto spanItem = MakeSpanItem();
    auto lineHeightSpan = AceType::MakeRefPtr<LineHeightSpan>(Dimension(30.0), std::optional<double>(1.5), 0, 3);
    EXPECT_FLOAT_EQ(lineHeightSpan->GetLineHeight().Value(), 30.0f);
    EXPECT_DOUBLE_EQ(lineHeightSpan->GetLineHeightMultiple().value_or(0.0), 1.5);
    lineHeightSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    lineHeightSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(lineHeightSpan->ToString().empty());
    EXPECT_TRUE(lineHeightSpan->IsAttributesEqual(
        AceType::MakeRefPtr<LineHeightSpan>(Dimension(30.0), std::optional<double>(1.5), 1, 2)));
    EXPECT_EQ(lineHeightSpan->GetSpanType(), SpanType::LineHeight);

    auto lineSpacingSpan = AceType::MakeRefPtr<LineSpacingSpan>(Dimension(5.0), std::nullopt, 0, 3);
    lineSpacingSpan->SetLineSpacingOptions(LineSpacingOptions { true });
    EXPECT_TRUE(lineSpacingSpan->GetLineSpacingOptions().has_value());
    lineSpacingSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    lineSpacingSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(lineSpacingSpan->ToString().empty());
    EXPECT_TRUE(lineSpacingSpan->IsAttributesEqual(AceType::MakeRefPtr<LineSpacingSpan>(
        Dimension(5.0), std::optional<LineSpacingOptions>(LineSpacingOptions { true }), 1, 2)));
    EXPECT_EQ(lineSpacingSpan->GetSpanType(), SpanType::LineSpacing);

    auto halfLeadingSpan = AceType::MakeRefPtr<HalfLeadingSpan>(true, 0, 3);
    halfLeadingSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    halfLeadingSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(halfLeadingSpan->ToString().empty());
    EXPECT_TRUE(halfLeadingSpan->IsAttributesEqual(AceType::MakeRefPtr<HalfLeadingSpan>(true, 1, 2)));
    EXPECT_EQ(halfLeadingSpan->GetSpanType(), SpanType::HalfLeading);

    auto urlSpan = AceType::MakeRefPtr<UrlSpan>("http://example.com", 0, 3);
    urlSpan->ApplyToSpanItem(spanItem, SpanOperation::ADD);
    urlSpan->ApplyToSpanItem(spanItem, SpanOperation::REMOVE);
    EXPECT_FALSE(urlSpan->ToString().empty());
    EXPECT_TRUE(urlSpan->IsAttributesEqual(AceType::MakeRefPtr<UrlSpan>("http://example.com", 1, 2)));
    EXPECT_EQ(urlSpan->GetSpanType(), SpanType::Url);

    auto extSpan = AceType::MakeRefPtr<ExtSpan>(reinterpret_cast<void*>(0x10), 0, 3);
    extSpan->ClearSpecialData();
    EXPECT_EQ(extSpan->GetSpanType(), SpanType::ExtSpan);
    EXPECT_NE(extSpan->GetSubSpan(0, 1), nullptr);
}

/**
 * @tc.name: TlvScalarBattery011
 * @tc.desc: Test TLV scalar write/read roundtrip family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, TlvScalarBattery011, TestSize.Level1)
{
    std::vector<uint8_t> buff;
    TLVUtil::WriteString(buff, "hello");
    int32_t cursor = 0;
    EXPECT_EQ(TLVUtil::ReadString(buff, cursor), "hello");
    buff.clear();
    TLVUtil::WriteU16String(buff, u"world");
    cursor = 0;
    EXPECT_EQ(TLVUtil::ReadU16String(buff, cursor), u"world");
    buff.clear();
    TLVUtil::WriteDouble(buff, 3.5);
    cursor = 0;
    EXPECT_DOUBLE_EQ(TLVUtil::ReadDouble(buff, cursor), 3.5);
    buff.clear();
    TLVUtil::WriteFloat(buff, 1.5f);
    cursor = 0;
    EXPECT_FLOAT_EQ(TLVUtil::ReadFloat(buff, cursor), 1.5f);
    buff.clear();
    Color color = Color::RED;
    TLVUtil::WriteColor(buff, color);
    cursor = 0;
    EXPECT_EQ(TLVUtil::ReadColor(buff, cursor), Color::RED);
    buff.clear();
    TLVUtil::WriteDimension(buff, Dimension(10.0, DimensionUnit::VP));
    cursor = 0;
    EXPECT_FLOAT_EQ(TLVUtil::ReadDimension(buff, cursor).Value(), 10.0f);
    buff.clear();
    std::vector<std::string> families { "TestSans" };
    TLVUtil::WriteFontFamily(buff, families);
    cursor = 0;
    auto readFamilies = TLVUtil::ReadFontFamily(buff, cursor);
    ASSERT_EQ(readFamilies.size(), 1);
    EXPECT_EQ(readFamilies[0], "TestSans");
    std::vector<uint8_t> emptyBuff;
    int32_t emptyCursor = 0;
    EXPECT_TRUE(TLVUtil::ReadString(emptyBuff, emptyCursor).empty());
    EXPECT_FLOAT_EQ(TLVUtil::ReadFloat(emptyBuff, emptyCursor), 0.0f);
}

/**
 * @tc.name: TlvStyleBattery012
 * @tc.desc: Test TLV style write family with shadow, decoration, feature, radius, calc and margin.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, TlvStyleBattery012, TestSize.Level1)
{
    std::vector<uint8_t> buff;
    Shadow shadow;
    shadow.SetBlurRadius(1.0);
    shadow.SetOffsetX(2.0);
    shadow.SetOffsetY(3.0);
    shadow.SetColor(Color::BLACK);
    TLVUtil::WriteTextShadow(buff, shadow);
    int32_t cursor = 0;
    auto readShadow = TLVUtil::ReadTextShadow(buff, cursor);
    EXPECT_DOUBLE_EQ(readShadow.GetBlurRadius(), 1.0);
    ResetTlvBuffer(buff, cursor);
    std::vector<Shadow> shadows { shadow, shadow };
    TLVUtil::WriteTextShadows(buff, shadows);
    EXPECT_EQ(TLVUtil::ReadTextShadows(buff, cursor).size(), 2);
    ResetTlvBuffer(buff, cursor);
    TLVUtil::WriteTextDecorations(buff, { TextDecoration::UNDERLINE, TextDecoration::OVERLINE });
    cursor = 1; // parent reader consumes the outer tag first
    EXPECT_EQ(TLVUtil::ReadTextDecorations(buff, cursor).size(), 2);
    ResetTlvBuffer(buff, cursor);
    std::list<std::pair<std::string, int32_t>> features { { "ss01", 1 } };
    TLVUtil::WriteFontFeature(buff, features);
    EXPECT_EQ(TLVUtil::ReadFontFeature(buff, cursor).size(), 1);
    ResetTlvBuffer(buff, cursor);
    NG::BorderRadiusProperty radius;
    radius.radiusTopLeft = Dimension(4.0);
    radius.radiusBottomRight = Dimension(6.0);
    TLVUtil::WriteBorderRadiusProperty(buff, radius);
    auto readRadius = TLVUtil::ReadBorderRadiusProperty(buff, cursor);
    EXPECT_TRUE(readRadius.radiusTopLeft.has_value());
    ResetTlvBuffer(buff, cursor);
    CalcDimension calcDim(Dimension(5.0));
    TLVUtil::WriteCalcDimension(buff, calcDim);
    EXPECT_FLOAT_EQ(TLVUtil::ReadCalcDimension(buff, cursor).Value(), 5.0f);
    ResetTlvBuffer(buff, cursor);
    NG::CalcLength calcLength(Dimension(6.0));
    TLVUtil::WriteCalcLength(buff, calcLength);
    auto readLength = TLVUtil::ReadCalcLength(buff, cursor);
    EXPECT_FLOAT_EQ(readLength.GetDimension().Value(), 6.0f);
    ResetTlvBuffer(buff, cursor);
    ImageSpanSize imageSpanSize;
    imageSpanSize.width = CalcDimension(Dimension(10.0));
    imageSpanSize.height = CalcDimension(Dimension(20.0));
    TLVUtil::WriteImageSpanSize(buff, imageSpanSize);
    auto readSize = TLVUtil::ReadImageSpanSize(buff, cursor);
    EXPECT_TRUE(readSize.width.has_value());
}

/**
 * @tc.name: TlvImageGradientBattery013
 * @tc.desc: Test TLV padding, image attribute, pixelmap, leading margin and gradient write family.
 * @tc.type: FUNC
 */
HWTEST_F(SpanObjectBatteryTest, TlvImageGradientBattery013, TestSize.Level1)
{
    std::vector<uint8_t> buff;
    NG::PaddingProperty padding;
    padding.left = NG::CalcLength(Dimension(1.0));
    padding.right = NG::CalcLength(Dimension(2.0));
    padding.top = NG::CalcLength(Dimension(3.0));
    padding.bottom = NG::CalcLength(Dimension(4.0));
    TLVUtil::WritePaddingProperty(buff, padding);
    int32_t cursor = 0;
    auto readPadding = TLVUtil::ReadPaddingProperty(buff, cursor);
    EXPECT_TRUE(readPadding.left.has_value());
    ResetTlvBuffer(buff, cursor);
    ImageSpanAttribute attribute;
    attribute.size = ImageSpanSize { CalcDimension(Dimension(30.0)), CalcDimension(Dimension(40.0)) };
    attribute.verticalAlign = VerticalAlign::BOTTOM;
    attribute.objectFit = ImageFit::COVER;
    attribute.marginProp = padding;
    attribute.borderRadius = NG::BorderRadiusProperty();
    attribute.paddingProp = padding;
    attribute.resizableSlice = ImageResizableSlice { Dimension(1.0), Dimension(2.0), Dimension(3.0), Dimension(4.0) };
    attribute.supportSvg2 = true;
    TLVUtil::WriteImageSpanAttribute(buff, attribute);
    auto readAttribute = TLVUtil::ReadImageSpanAttribute(buff, cursor);
    EXPECT_TRUE(readAttribute.size.has_value());
    ResetTlvBuffer(buff, cursor);
    RefPtr<PixelMap> pixelMap = AceType::MakeRefPtr<MockPixelMap>();
    TLVUtil::WritePixelMap(buff, pixelMap);
    ResetTlvBuffer(buff, cursor);
    NG::LeadingMargin leadingMargin;
    leadingMargin.size = NG::LeadingMarginSize(Dimension(3.0), Dimension(4.0));
    leadingMargin.pixmap = pixelMap;
    TLVUtil::WriteLeadingMargin(buff, leadingMargin);
    auto readMargin = TLVUtil::ReadLeadingMargin(buff, cursor);
    EXPECT_FLOAT_EQ(readMargin.size.Width().Value(), 3.0f);
    auto gradientColor = MakeGradientColor();
    CheckGradientColorsRoundtrip(buff, cursor, gradientColor);
    CheckRadialGradientRoundtrip(buff, cursor, gradientColor);
    CheckLinearGradientRoundtrip(buff, cursor, gradientColor);
}
} // namespace OHOS::Ace::NG
