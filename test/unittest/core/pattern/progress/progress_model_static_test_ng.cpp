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

#include "progress_test_ng.h"

#include "base/i18n/localization.h"
#include "core/components_ng/pattern/progress/progress_model_static.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

namespace OHOS::Ace::NG {
namespace {
constexpr double INIT_MIN = 0.0;
constexpr double INIT_CACHED = 0.0;
} // namespace

/**
 * @tc.name: ProgressModelStaticPaintColorBattery
 * @tc.desc: Test model static color style setters with value set and reset
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelStaticPaintColorBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);
    std::optional<Color> color = FRONT_COLOR;
    ProgressModelStatic::SetColor(AceType::RawPtr(frameNode_), color);
    EXPECT_TRUE(paintProperty_->HasColor());
    color.reset();
    ProgressModelStatic::SetColor(AceType::RawPtr(frameNode_), color);
    EXPECT_FALSE(paintProperty_->HasColor());

    std::optional<Gradient> gradient = Gradient();
    ProgressModelStatic::SetGradientColor(AceType::RawPtr(frameNode_), gradient);
    EXPECT_TRUE(paintProperty_->HasGradientColor());
    gradient.reset();
    ProgressModelStatic::SetGradientColor(AceType::RawPtr(frameNode_), gradient);
    EXPECT_FALSE(paintProperty_->HasGradientColor());

    std::optional<Color> borderColor = BORDER_COLOR;
    ProgressModelStatic::SetBorderColor(AceType::RawPtr(frameNode_), borderColor);
    EXPECT_TRUE(paintProperty_->HasBorderColor());
    borderColor.reset();
    ProgressModelStatic::SetBorderColor(AceType::RawPtr(frameNode_), borderColor);
    EXPECT_FALSE(paintProperty_->HasBorderColor());

    std::optional<Color> bgColor = BG_COLOR;
    ProgressModelStatic::SetBackgroundColor(AceType::RawPtr(frameNode_), bgColor);
    EXPECT_TRUE(paintProperty_->HasBackgroundColor());
    bgColor.reset();
    ProgressModelStatic::SetBackgroundColor(AceType::RawPtr(frameNode_), bgColor);
    EXPECT_FALSE(paintProperty_->HasBackgroundColor());
}

/**
 * @tc.name: ProgressModelStaticPaintEffectBattery
 * @tc.desc: Test model static effect and status setters with value set and reset
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelStaticPaintEffectBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);
    std::optional<bool> boolValue = true;
    ProgressModelStatic::SetSmoothEffect(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_TRUE(paintProperty_->GetEnableSmoothEffectValue(false));
    boolValue.reset();
    ProgressModelStatic::SetSmoothEffect(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_FALSE(paintProperty_->HasEnableSmoothEffect());

    boolValue = true;
    ProgressModelStatic::SetLinearSweepingEffect(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_TRUE(paintProperty_->GetEnableLinearScanEffectValue(false));
    boolValue.reset();
    ProgressModelStatic::SetLinearSweepingEffect(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_FALSE(paintProperty_->HasEnableLinearScanEffect());

    boolValue = true;
    ProgressModelStatic::SetRingSweepingEffect(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_TRUE(paintProperty_->GetEnableRingScanEffectValue(false));
    boolValue.reset();
    ProgressModelStatic::SetRingSweepingEffect(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_FALSE(paintProperty_->HasEnableRingScanEffect());

    boolValue = true;
    ProgressModelStatic::SetPaintShadow(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_TRUE(paintProperty_->GetPaintShadowValue(false));
    boolValue.reset();
    ProgressModelStatic::SetPaintShadow(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_FALSE(paintProperty_->HasPaintShadow());

    std::optional<ProgressStatus> status = ProgressStatus::LOADING;
    ProgressModelStatic::SetProgressStatus(AceType::RawPtr(frameNode_), status);
    EXPECT_TRUE(paintProperty_->HasProgressStatus());
    status.reset();
    ProgressModelStatic::SetProgressStatus(AceType::RawPtr(frameNode_), status);
    EXPECT_FALSE(paintProperty_->HasProgressStatus());

    boolValue = true;
    ProgressModelStatic::SetSweepingEffect(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_TRUE(paintProperty_->GetEnableScanEffectValue(false));
    boolValue.reset();
    ProgressModelStatic::SetSweepingEffect(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_FALSE(paintProperty_->HasEnableScanEffect());

    boolValue = true;
    ProgressModelStatic::SetShowText(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_TRUE(paintProperty_->GetEnableShowTextValue(false));
    boolValue.reset();
    ProgressModelStatic::SetShowText(AceType::RawPtr(frameNode_), boolValue);
    EXPECT_FALSE(paintProperty_->HasEnableShowText());
}

/**
 * @tc.name: ProgressModelStaticPaintDimensionBattery
 * @tc.desc: Test model static dimension setters with value set and reset
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelStaticPaintDimensionBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(paintProperty_, nullptr);
    ASSERT_NE(layoutProperty_, nullptr);
    std::optional<Dimension> dimension = STROKE_WIDTH;
    ProgressModelStatic::SetStrokeWidth(AceType::RawPtr(frameNode_), dimension);
    EXPECT_TRUE(layoutProperty_->HasStrokeWidth());
    dimension.reset();
    ProgressModelStatic::SetStrokeWidth(AceType::RawPtr(frameNode_), dimension);
    EXPECT_FALSE(layoutProperty_->HasStrokeWidth());

    std::optional<int32_t> scaleCount = SCALE_COUNT;
    ProgressModelStatic::SetScaleCount(AceType::RawPtr(frameNode_), scaleCount);
    EXPECT_TRUE(paintProperty_->HasScaleCount());
    scaleCount.reset();
    ProgressModelStatic::SetScaleCount(AceType::RawPtr(frameNode_), scaleCount);
    EXPECT_FALSE(paintProperty_->HasScaleCount());

    dimension = SCALE_WIDTH;
    ProgressModelStatic::SetScaleWidth(AceType::RawPtr(frameNode_), dimension);
    EXPECT_TRUE(paintProperty_->HasScaleWidth());
    dimension.reset();
    ProgressModelStatic::SetScaleWidth(AceType::RawPtr(frameNode_), dimension);
    EXPECT_FALSE(paintProperty_->HasScaleWidth());

    dimension = STROKE_WIDTH;
    ProgressModelStatic::SetBorderWidth(AceType::RawPtr(frameNode_), dimension);
    EXPECT_TRUE(paintProperty_->HasBorderWidth());
    dimension.reset();
    ProgressModelStatic::SetBorderWidth(AceType::RawPtr(frameNode_), dimension);
    EXPECT_FALSE(paintProperty_->HasBorderWidth());

    dimension = STROKE_WIDTH;
    ProgressModelStatic::SetBorderRadius(AceType::RawPtr(frameNode_), dimension);
    EXPECT_TRUE(paintProperty_->HasBorderRadius());
    dimension.reset();
    ProgressModelStatic::SetBorderRadius(AceType::RawPtr(frameNode_), dimension);
    EXPECT_FALSE(paintProperty_->HasBorderRadius());

    dimension = STROKE_WIDTH;
    ProgressModelStatic::SetStrokeRadius(AceType::RawPtr(frameNode_), dimension);
    EXPECT_TRUE(paintProperty_->HasStrokeRadius());
    dimension.reset();
    ProgressModelStatic::SetStrokeRadius(AceType::RawPtr(frameNode_), dimension);
    EXPECT_FALSE(paintProperty_->HasStrokeRadius());
}

/**
 * @tc.name: ProgressModelStaticInitializeBattery
 * @tc.desc: Test model static Initialize with linear ring and capsule types
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelStaticInitializeBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    EXPECT_TRUE(frameNode_->GetChildren().empty());
    EXPECT_FALSE(frameNode_->GetFocusHub()->IsFocusable());

    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    EXPECT_EQ(frameNode_->GetChildren().size(), 1UL);
    EXPECT_TRUE(frameNode_->GetFocusHub()->IsFocusable());
    EXPECT_TRUE(paintProperty_->HasText());

    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    EXPECT_EQ(frameNode_->GetChildren().size(), 1UL);

    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    EXPECT_TRUE(frameNode_->GetChildren().empty());

    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, 0.0, PROGRESS_TYPE_CAPSULE);
    EXPECT_EQ(frameNode_->GetChildren().size(), 1UL);

    std::optional<bool> showText = true;
    ProgressModelStatic::SetShowText(AceType::RawPtr(frameNode_), showText);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    EXPECT_EQ(frameNode_->GetChildren().size(), 1UL);
}

/**
 * @tc.name: ProgressModelStaticTextFontBattery
 * @tc.desc: Test model static text and font setters on capsule progress text node
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelStaticTextFontBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    ASSERT_NE(paintProperty_, nullptr);
    auto textHost = AceType::DynamicCast<FrameNode>(frameNode_->GetChildAtIndex(0));
    ASSERT_NE(textHost, nullptr);

    std::optional<std::string> text = std::string("36%");
    ProgressModelStatic::SetText(AceType::RawPtr(frameNode_), text);
    EXPECT_EQ(textHost->GetLayoutProperty<TextLayoutProperty>()->GetContentValue(u""), std::u16string(u"36%"));
    text.reset();
    ProgressModelStatic::SetText(AceType::RawPtr(frameNode_), text);
    EXPECT_EQ(textHost->GetLayoutProperty<TextLayoutProperty>()->GetContentValue(u""), std::u16string(u""));

    std::optional<Color> fontColor = FRONT_COLOR;
    ProgressModelStatic::SetFontColor(AceType::RawPtr(frameNode_), fontColor);
    EXPECT_TRUE(paintProperty_->HasTextColor());
    fontColor.reset();
    ProgressModelStatic::SetFontColor(AceType::RawPtr(frameNode_), fontColor);
    EXPECT_FALSE(paintProperty_->HasTextColor());

    std::optional<Dimension> fontSize = STROKE_WIDTH;
    ProgressModelStatic::SetFontSize(AceType::RawPtr(frameNode_), fontSize);
    EXPECT_TRUE(paintProperty_->HasTextSize());
    fontSize.reset();
    ProgressModelStatic::SetFontSize(AceType::RawPtr(frameNode_), fontSize);
    EXPECT_FALSE(paintProperty_->HasTextSize());

    std::optional<FontWeight> fontWeight = FontWeight::BOLD;
    ProgressModelStatic::SetFontWeight(AceType::RawPtr(frameNode_), fontWeight);
    EXPECT_TRUE(paintProperty_->HasFontWeight());
    fontWeight.reset();
    ProgressModelStatic::SetFontWeight(AceType::RawPtr(frameNode_), fontWeight);
    EXPECT_FALSE(paintProperty_->HasFontWeight());

    std::optional<std::vector<std::string>> fontFamily = FONT_FAMILY;
    ProgressModelStatic::SetFontFamily(AceType::RawPtr(frameNode_), fontFamily);
    EXPECT_TRUE(paintProperty_->HasFontFamily());
    fontFamily.reset();
    ProgressModelStatic::SetFontFamily(AceType::RawPtr(frameNode_), fontFamily);
    EXPECT_FALSE(paintProperty_->HasFontFamily());

    std::optional<Ace::FontStyle> italic = Ace::FontStyle::ITALIC;
    ProgressModelStatic::SetItalicFontStyle(AceType::RawPtr(frameNode_), italic);
    EXPECT_TRUE(paintProperty_->HasItalicFontStyle());
    italic.reset();
    ProgressModelStatic::SetItalicFontStyle(AceType::RawPtr(frameNode_), italic);
    EXPECT_FALSE(paintProperty_->HasItalicFontStyle());
}

/**
 * @tc.name: ProgressModelStaticBurmesePercentTest001
 * @tc.desc: Test SetText percent output in Burmese (my) locale uses the plain "N%" path, same as zh.
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelStaticBurmesePercentTest001, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(paintProperty_, nullptr);
    paintProperty_->UpdateMaxValue(100);
    paintProperty_->UpdateValue(50);
    std::optional<bool> showText = true;
    ProgressModelStatic::SetShowText(AceType::RawPtr(frameNode_), showText);
    auto textHost = AceType::DynamicCast<FrameNode>(frameNode_->GetChildAtIndex(0));
    ASSERT_NE(textHost, nullptr);

    // "my" (Burmese) => plain "50%" path (same as zh); bypasses ICU FormatPercent native digits.
    Localization::GetInstance()->SetLocaleImpl("my", "", "", "", "");
    ProgressModelStatic::SetText(AceType::RawPtr(frameNode_), std::nullopt);
    EXPECT_EQ(textHost->GetLayoutProperty<TextLayoutProperty>()->GetContentValue(u""),
        std::u16string(u"50%"));

    // "zh" => plain "50%" (regression: adding "my" did not break zh).
    Localization::GetInstance()->SetLocaleImpl("zh", "", "", "", "");
    ProgressModelStatic::SetText(AceType::RawPtr(frameNode_), std::nullopt);
    EXPECT_EQ(textHost->GetLayoutProperty<TextLayoutProperty>()->GetContentValue(u""),
        std::u16string(u"50%"));

    // restore
    Localization::GetInstance()->SetLocaleImpl("", "", "", "", "");
}
} // namespace OHOS::Ace::NG
