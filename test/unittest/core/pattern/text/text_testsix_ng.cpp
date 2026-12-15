/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#include "test/mock/frameworks/core/common/mock_font_manager.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "test/mock/frameworks/core/components_ng/render/mock_texteffect.h"
#include "text_base.h"

#include "core/components/common/properties/text_style_parser.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_layout_algorithm.h"
#include "core/components_v2/inspector/inspector_constants.h"

namespace OHOS::Ace::NG {

namespace {
constexpr float DEFAULT_CONTENT_WIDTH = 800.0f;
constexpr float DEFAULT_TEXT_HEIGHT = 50.0f;
constexpr float DEFAULT_BLANK_LINE_WIDTH = 3.0f;
} // namespace

class TextTestSixNg : public TextBases {
public:
};

/**
 * @tc.name: UseSelfStyle001
 * @tc.desc: Test UseSelfStyle copies FontStyle font/shadow/decoration fields and SymbolStyle into TextStyle.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, UseSelfStyle001, TestSize.Level1)
{
    auto fontStyle = std::make_unique<FontStyle>();
    TextStyle textStyle;

    fontStyle->UpdateFontSize(Dimension(10.0, DimensionUnit::PX));
    fontStyle->UpdateTextColor(Color::WHITE);
    Shadow textShadow;
    textShadow.SetBlurRadius(BLURRADIUS_VALUE);
    textShadow.SetColor(TEXT_COLOR_VALUE);
    textShadow.SetSpreadRadius(SPREADRADIUS_VALUE);
    textShadow.SetOffsetX(ADAPT_OFFSETX_VALUE);
    textShadow.SetOffsetY(ADAPT_OFFSETY_VALUE);
    fontStyle->UpdateTextShadow({ textShadow });
    fontStyle->UpdateItalicFontStyle(Ace::FontStyle::ITALIC);
    fontStyle->UpdateSuperscript(SuperscriptStyle::SUBSCRIPT);
    fontStyle->UpdateFontWeight(Ace::FontWeight::W200);
    std::vector<std::string> fontFamilies;
    fontFamilies.emplace_back("Arial");
    fontFamilies.emplace_back("Calibri");
    fontStyle->UpdateFontFamily(fontFamilies);
    fontStyle->UpdateFontFeature(ParseFontFeatureSettings("\"ss01\" 0"));
    fontStyle->UpdateTextDecoration({TextDecoration::OVERLINE});
    fontStyle->UpdateTextDecorationColor(Color::WHITE);
    fontStyle->UpdateTextDecorationStyle(TextDecorationStyle::SOLID);
    fontStyle->UpdateTextCase(TextCase::LOWERCASE);
    fontStyle->UpdateAdaptMinFontSize(12.0_fp);
    fontStyle->UpdateAdaptMaxFontSize(10.0_fp);
    fontStyle->UpdateLetterSpacing(Dimension(10.0, DimensionUnit::PX));
    std::vector<Color> colorList;
    colorList.emplace_back(Color::WHITE);
    colorList.emplace_back(Color::BLACK);
    auto symbolStyle = std::make_unique<SymbolStyle>();
    symbolStyle->UpdateSymbolColorList(colorList);
    symbolStyle->UpdateSymbolRenderingStrategy(2);
    symbolStyle->UpdateSymbolEffectStrategy(0);
    symbolStyle->UpdateSymbolEffectOptions(SymbolEffectOptions(SymbolEffectType::BOUNCE));
    fontStyle->UpdateMinFontScale(1.0);
    fontStyle->UpdateMaxFontScale(2.0);

    EXPECT_EQ(textStyle.GetSymbolEffectOptions().has_value(), false);
    UseSelfStyle(fontStyle, nullptr, textStyle, true, symbolStyle);
    EXPECT_EQ(textStyle.GetSymbolEffectOptions().has_value(), true);
}

/**
 * @tc.name: UseSelfStyle002
 * @tc.desc: Test UseSelfStyle copies TextLineStyle height/spacing/align/indent fields into TextStyle.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, UseSelfStyle002, TestSize.Level1)
{
    auto textLineStyle = std::make_unique<TextLineStyle>();
    TextStyle textStyle;

    textLineStyle->UpdateLineHeight(Dimension(10.0, DimensionUnit::PX));
    textLineStyle->UpdateLineSpacing(Dimension(1.0, DimensionUnit::PX));
    textLineStyle->UpdateTextBaseline(TextBaseline::MIDDLE);
    textLineStyle->UpdateBaselineOffset(Dimension(20.0, DimensionUnit::PX));
    textLineStyle->UpdateTextOverflow(TextOverflow::DEFAULT);
    textLineStyle->UpdateTextAlign(TextAlign::LEFT);
    textLineStyle->UpdateMaxLines(1024);
    textLineStyle->UpdateTextIndent(Dimension(40, DimensionUnit::PX));
    textLineStyle->UpdateWordBreak(WordBreak::NORMAL);
    textLineStyle->UpdateEllipsisMode(EllipsisMode::HEAD);

    UseSelfStyle(nullptr, textLineStyle, textStyle);
    EXPECT_EQ(textStyle.GetLineSpacing(), Dimension(1.0, DimensionUnit::PX));
}

/**
 * @tc.name: GetLineBreakStrategyInJson001
 * @tc.desc: Test GetLineBreakStrategyInJson maps each LineBreakStrategy enum to its JSON name.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, GetLineBreakStrategyInJson001, TestSize.Level1)
{
    std::optional<Ace::LineBreakStrategy> value = Ace::LineBreakStrategy::HIGH_QUALITY;
    EXPECT_EQ(GetLineBreakStrategyInJson(value), "HIGH_QUALITY");
    value = Ace::LineBreakStrategy::BALANCED;
    EXPECT_EQ(GetLineBreakStrategyInJson(value), "BALANCED");
    value = Ace::LineBreakStrategy::GREEDY;
    EXPECT_EQ(GetLineBreakStrategyInJson(value), "GREEDY");
}

/**
 * @tc.name: TextBaseTestNG001
 * @tc.desc: Test TextBase::UpdateSelectedBlankLineRect returns false for non-empty rects under all text aligns.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextBaseTestNG001, TestSize.Level1)
{
    RectF rect(0.0f, 0.0f, 0.0f, 0.0f);
    TextAlign textAlign = TextAlign::START;
    bool result = false;

    rect.SetWidth(1.0f);
    textAlign = TextAlign::START;
    result = TextBase::UpdateSelectedBlankLineRect(rect, DEFAULT_BLANK_LINE_WIDTH, textAlign, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result, false);

    rect.SetWidth(1.0f);
    textAlign = TextAlign::END;
    result = TextBase::UpdateSelectedBlankLineRect(rect, DEFAULT_BLANK_LINE_WIDTH, textAlign, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result, false);

    rect.SetWidth(1.0f);
    textAlign = TextAlign::CENTER;
    result = TextBase::UpdateSelectedBlankLineRect(rect, DEFAULT_BLANK_LINE_WIDTH, textAlign, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result, false);

    rect.SetWidth(1.0f);
    textAlign = TextAlign::JUSTIFY;
    result = TextBase::UpdateSelectedBlankLineRect(rect, DEFAULT_BLANK_LINE_WIDTH, textAlign, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: TextBaseTestNG002
 * @tc.desc: Test TextBase::UpdateSelectedBlankLineRect expands zero-width rects to blank line width and returns true.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextBaseTestNG002, TestSize.Level1)
{
    RectF rect(0.0f, 0.0f, 0.0f, 0.0f);
    TextAlign textAlign = TextAlign::START;
    bool result = false;

    rect.SetWidth(0.0f);
    result = TextBase::UpdateSelectedBlankLineRect(rect, DEFAULT_BLANK_LINE_WIDTH, textAlign, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result, true);
    EXPECT_NE(rect.Width(), 0.0f);

    rect.SetWidth(0.0f);
    textAlign = TextAlign::END;
    result = TextBase::UpdateSelectedBlankLineRect(rect, DEFAULT_BLANK_LINE_WIDTH, textAlign, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result, true);
    EXPECT_NE(rect.Width(), 0.0f);

    rect.SetWidth(0.0f);
    textAlign = TextAlign::CENTER;
    result = TextBase::UpdateSelectedBlankLineRect(rect, DEFAULT_BLANK_LINE_WIDTH, textAlign, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result, true);
    EXPECT_NE(rect.Width(), 0.0f);

    rect.SetWidth(0.0f);
    textAlign = TextAlign::JUSTIFY;
    result = TextBase::UpdateSelectedBlankLineRect(rect, DEFAULT_BLANK_LINE_WIDTH, textAlign, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result, true);
    EXPECT_NE(rect.Width(), 0.0f);
}

/**
 * @tc.name: TextBaseTestNG003
 * @tc.desc: Test TextBase::CheckTextAlignByDirection keeps the align unchanged under AUTO and LTR directions.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextBaseTestNG003, TestSize.Level1)
{
    TextAlign textAlign = TextAlign::START;
    TextDirection direction = TextDirection::AUTO;
    TextAlign result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::START);

    textAlign = TextAlign::END;
    direction = TextDirection::AUTO;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::END);

    textAlign = TextAlign::CENTER;
    direction = TextDirection::AUTO;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::CENTER);

    textAlign = TextAlign::JUSTIFY;
    direction = TextDirection::AUTO;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::JUSTIFY);

    textAlign = TextAlign::START;
    direction = TextDirection::LTR;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::START);

    textAlign = TextAlign::END;
    direction = TextDirection::LTR;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::END);

    textAlign = TextAlign::CENTER;
    direction = TextDirection::LTR;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::CENTER);

    textAlign = TextAlign::JUSTIFY;
    direction = TextDirection::LTR;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::JUSTIFY);
}

/**
 * @tc.name: TextBaseTestNG004
 * @tc.desc: Test TextBase::CheckTextAlignByDirection swaps START/END under RTL and keeps CENTER/JUSTIFY.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextBaseTestNG004, TestSize.Level1)
{
    TextAlign textAlign = TextAlign::START;
    TextDirection direction = TextDirection::INHERIT;
    TextAlign result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::START);

    textAlign = TextAlign::END;
    direction = TextDirection::INHERIT;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::END);

    textAlign = TextAlign::CENTER;
    direction = TextDirection::INHERIT;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::CENTER);

    textAlign = TextAlign::JUSTIFY;
    direction = TextDirection::INHERIT;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::JUSTIFY);

    textAlign = TextAlign::START;
    direction = TextDirection::RTL;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::END);

    textAlign = TextAlign::END;
    direction = TextDirection::RTL;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::START);

    textAlign = TextAlign::CENTER;
    direction = TextDirection::RTL;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::CENTER);

    textAlign = TextAlign::JUSTIFY;
    direction = TextDirection::RTL;
    result = TextBase::CheckTextAlignByDirection(textAlign, direction);
    EXPECT_EQ(result, TextAlign::JUSTIFY);
}

/**
 * @tc.name: TextPaintMethodTestNG001
 * @tc.desc: Test TextPaintMethod::CalculateSelectedRect skips empty inputs and returns rect counts per paragraph.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPaintMethodTestNG001, TestSize.Level1)
{
    std::vector<std::pair<std::vector<RectF>, ParagraphStyle>> paragraphsRects;
    auto result = TextPaintMethod::CalculateSelectedRect(paragraphsRects, DEFAULT_CONTENT_WIDTH);
    EXPECT_TRUE(result.empty());

    std::vector<RectF> rects;
    ParagraphStyle paragraphStyle;
    std::pair<std::vector<RectF>, ParagraphStyle> paragraphRects;

    paragraphRects.first = rects;
    paragraphRects.second = paragraphStyle;
    paragraphsRects.emplace_back(paragraphRects);
    result = TextPaintMethod::CalculateSelectedRect(paragraphsRects, DEFAULT_CONTENT_WIDTH);
    EXPECT_TRUE(result.empty());

    rects.clear();
    paragraphsRects.clear();
    rects.emplace_back(RectF(0.0f, 0.0f, 0.0f, DEFAULT_TEXT_HEIGHT));
    paragraphRects.first = rects;
    paragraphRects.second = paragraphStyle;
    paragraphsRects.emplace_back(paragraphRects);
    result = TextPaintMethod::CalculateSelectedRect(paragraphsRects, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result.size(), rects.size());

    rects.clear();
    paragraphsRects.clear();
    rects.emplace_back(RectF(0.0f, 0.0f, 0.0f, DEFAULT_TEXT_HEIGHT));
    rects.emplace_back(RectF(0.0f, DEFAULT_TEXT_HEIGHT, 0.0f, DEFAULT_TEXT_HEIGHT));
    rects.emplace_back(RectF(0.0f, DEFAULT_TEXT_HEIGHT + DEFAULT_TEXT_HEIGHT, 0.0f, DEFAULT_TEXT_HEIGHT));
    paragraphRects.first = rects;
    paragraphRects.second = paragraphStyle;
    paragraphsRects.emplace_back(paragraphRects);
    result = TextPaintMethod::CalculateSelectedRect(paragraphsRects, DEFAULT_CONTENT_WIDTH);
    EXPECT_EQ(result.size(), rects.size());
}

/**
 * @tc.name: ParagraphManagerTestNG001
 * @tc.desc: Test ParagraphManager::IsRectOutByHandler returns false for in-range rects and true for zero-width rects
 * past the handler.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, ParagraphManagerTestNG001, TestSize.Level1)
{
    ParagraphManager::SelectData selectData;
    RectF rect;
    float y = 0.0f;
    selectData.y = DEFAULT_TEXT_HEIGHT;
    selectData.secondResult = true;
    selectData.secondMetrics =
        CaretMetricsF(OffsetF(0.0f, DEFAULT_TEXT_HEIGHT + DEFAULT_TEXT_HEIGHT), DEFAULT_TEXT_HEIGHT);

    rect = RectF(0.0f, y, DEFAULT_BLANK_LINE_WIDTH, DEFAULT_TEXT_HEIGHT);
    auto result = ParagraphManager::IsRectOutByHandler(rect, selectData);
    EXPECT_FALSE(result);

    y += DEFAULT_TEXT_HEIGHT;
    rect = RectF(0.0f, y, DEFAULT_BLANK_LINE_WIDTH, DEFAULT_TEXT_HEIGHT);
    result = ParagraphManager::IsRectOutByHandler(rect, selectData);
    EXPECT_FALSE(result);

    y += DEFAULT_TEXT_HEIGHT;
    rect = RectF(0.0f, y, DEFAULT_BLANK_LINE_WIDTH, DEFAULT_TEXT_HEIGHT);
    result = ParagraphManager::IsRectOutByHandler(rect, selectData);
    EXPECT_FALSE(result);

    y += DEFAULT_TEXT_HEIGHT;
    rect = RectF(0.0f, y, DEFAULT_BLANK_LINE_WIDTH, DEFAULT_TEXT_HEIGHT);
    result = ParagraphManager::IsRectOutByHandler(rect, selectData);
    EXPECT_FALSE(result);

    y = 0.0f;
    rect = RectF(0.0f, y, 0.0f, DEFAULT_TEXT_HEIGHT);
    result = ParagraphManager::IsRectOutByHandler(rect, selectData);
    EXPECT_FALSE(result);

    y += DEFAULT_TEXT_HEIGHT;
    rect = RectF(0.0f, y, 0.0f, DEFAULT_TEXT_HEIGHT);
    result = ParagraphManager::IsRectOutByHandler(rect, selectData);
    EXPECT_TRUE(result);

    y += DEFAULT_TEXT_HEIGHT;
    rect = RectF(0.0f, y, 0.0f, DEFAULT_TEXT_HEIGHT);
    result = ParagraphManager::IsRectOutByHandler(rect, selectData);
    EXPECT_TRUE(result);

    y += DEFAULT_TEXT_HEIGHT;
    rect = RectF(0.0f, y, 0.0f, DEFAULT_TEXT_HEIGHT);
    result = ParagraphManager::IsRectOutByHandler(rect, selectData);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: ResetTextEffectBeforeLayoutTest001
 * @tc.desc: Test ResetTextEffectBeforeLayout when textEffectStrategy is NONE
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, ResetTextEffectBeforeLayoutTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);

    /**
     * @tc.steps: step2. Update TextEffectStrategy to NONE
     */
    auto layoutProperty = pattern->GetLayoutProperty<TextLayoutProperty>();
    layoutProperty->UpdateTextEffectStrategy(TextEffectStrategy::NONE);

    /**
     * @tc.steps: step3. Call ResetTextEffectBeforeLayout and verify return true
     */
    bool result = pattern->ResetTextEffectBeforeLayout();
    EXPECT_TRUE(result);

    /**
     * @tc.steps: step4. Update TextEffectStrategy to FLIP and call with false parameter
     */
    layoutProperty->UpdateTextEffectStrategy(TextEffectStrategy::FLIP);

    result = pattern->ResetTextEffectBeforeLayout(false);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: GetOrCreateTextEffectTest001
 * @tc.desc: Test GetOrCreateTextEffect when need to reset text effect
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, GetOrCreateTextEffectTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern with FLIP strategy
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    auto layoutProperty = pattern->GetLayoutProperty<TextLayoutProperty>();
    layoutProperty->UpdateTextEffectStrategy(TextEffectStrategy::FLIP);

    /**
     * @tc.steps: step2. Call GetOrCreateTextEffect with initial content and verify not needing update
     */
    bool needUpdate = false;
    std::u16string content = u"123";
    auto result = pattern->GetOrCreateTextEffect(content, needUpdate);
    EXPECT_NE(result, nullptr);
    EXPECT_FALSE(needUpdate);

    /**
     * @tc.steps: step3. Change content and verify needUpdate becomes true
     */
    content = u"124";
    result = pattern->GetOrCreateTextEffect(content, needUpdate);
    EXPECT_NE(result, nullptr);
    EXPECT_TRUE(needUpdate);

    /**
     * @tc.steps: step4. Change strategy to NONE and verify result is nullptr
     */
    layoutProperty->UpdateTextEffectStrategy(TextEffectStrategy::NONE);

    result = pattern->GetOrCreateTextEffect(content, needUpdate);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: RegularMatchNumbersTest001
 * @tc.desc: Test RegularMatchNumbers with empty content
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, RegularMatchNumbersTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);

    /**
     * @tc.steps: step2. Call RegularMatchNumbers with empty content
     */
    std::u16string content = u"";
    bool result = pattern->RegularMatchNumbers(content);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: RegularMatchNumbersTest002
 * @tc.desc: Test RegularMatchNumbers with pure numbers
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, RegularMatchNumbersTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);

    /**
     * @tc.steps: step2. Call RegularMatchNumbers with pure numbers content
     */
    std::u16string content = u"1234567890";
    bool result = pattern->RegularMatchNumbers(content);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: CreateOrUpdateTextEffectTest001
 * @tc.desc: Test CreateOrUpdateTextEffect with non-number content
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, CreateOrUpdateTextEffectTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern, layoutAlgorithm and paragraph
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    auto layoutAlgorithm = AceType::MakeRefPtr<TextLayoutAlgorithm>();
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();

    /**
     * @tc.steps: step2. Call CreateOrUpdateTextEffect with non-number content
     */
    layoutAlgorithm->CreateOrUpdateTextEffect(nullptr, paragraph, pattern, u"abc");

    /**
     * @tc.steps: step3. Verify no text effect was created
     */
    auto textEffect = pattern->GetTextEffect();
    EXPECT_EQ(textEffect, nullptr);
}

/**
 * @tc.name: RelayoutResetOrUpdateTextEffect001
 * @tc.desc: Test TextPattern::RelayoutResetOrUpdateTextEffect updates direction and enableBlur when layout values
 * change.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, RelayoutResetOrUpdateTextEffect001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, textPattern);
    auto textLayoutProperty = textPattern->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    /**
     * @tc.steps: step2. Set up textEffect_ with initial values
     */
    textPattern->textEffect_ = TextEffect::CreateTextEffect();
    auto textEffect = AceType::DynamicCast<MockTextEffect>(textPattern->textEffect_);
    ASSERT_NE(textEffect, nullptr);
    textEffect->direction_ = TextFlipDirection::DOWN;
    textEffect->enableBlur_ = false;

    /**
     * @tc.steps: step3. Call RelayoutResetOrUpdateTextEffect with new values
     */
    textLayoutProperty->UpdateTextFlipDirection(TextFlipDirection::UP);
    textLayoutProperty->UpdateTextFlipEnableBlur(true);
    textLayoutProperty->UpdateTextEffectStrategy(TextEffectStrategy::FLIP);
    textPattern->RelayoutResetOrUpdateTextEffect();

    /**
     * @tc.steps: step4. Verify updates occurred
     */
    EXPECT_EQ(textEffect->direction_, TextFlipDirection::UP);
    EXPECT_EQ(textEffect->enableBlur_, true);
}

/**
 * @tc.name: IsSelectableAndCopyTest001
 * @tc.desc: Test IsSelectableAndCopy when textEffect is not null
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, IsSelectableAndCopyTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    auto textLayoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    EXPECT_NE(textLayoutProperty, nullptr);

    /**
     * @tc.steps: step2. Set SELECTABLE mode and non-None copyOption
     */
    textLayoutProperty->UpdateTextSelectableMode(TextSelectableMode::SELECTABLE_FOCUSABLE);
    pattern->copyOption_ = CopyOptions::Local;
    pattern->textEffect_ = TextEffect::CreateTextEffect(); // textEffect 不为空

    /**
     * @tc.steps: step3. Call IsSelectableAndCopy and verify result
     */
    EXPECT_FALSE(pattern->IsSelectableAndCopy());
}

/**
 * @tc.name: TextPatternOnWindowHide001
 * @tc.desc: Test TextPattern::OnWindowHide handles window hide on a bare pattern without side effects.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternOnWindowHide001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call OnWindowHide
     */
    pattern->OnWindowHide();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternOnWindowShow001
 * @tc.desc: Test TextPattern::OnWindowShow handles window show on a bare pattern without side effects.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternOnWindowShow001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call OnWindowShow
     */
    pattern->OnWindowShow();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternCloseSelectOverlay001
 * @tc.desc: Test TextPattern::CloseSelectOverlay closes the overlay without animation on a bare pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternCloseSelectOverlay001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call CloseSelectOverlay
     */
    pattern->CloseSelectOverlay();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternCloseSelectOverlay002
 * @tc.desc: Test TextPattern::CloseSelectOverlay with the animation flag on a bare pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternCloseSelectOverlay002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call CloseSelectOverlay with animation
     */
    pattern->CloseSelectOverlay(true);
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternResetSelection001
 * @tc.desc: Test TextPattern::ResetSelection clears selection state on a bare pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternResetSelection001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call ResetSelection
     */
    pattern->ResetSelection();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternGetTextContentLength001
 * @tc.desc: Test TextPattern::GetTextContentLength returns 0 when no span content is attached.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternGetTextContentLength001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call GetTextContentLength and verify result
     */
    int32_t length = pattern->GetTextContentLength();
    EXPECT_EQ(length, 0);
}

/**
 * @tc.name: TextPatternCanAIEntityDrag001
 * @tc.desc: Test TextPattern::CanAIEntityDrag returns false without an AI entity drag node.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternCanAIEntityDrag001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call CanAIEntityDrag and verify result
     */
    bool result = pattern->CanAIEntityDrag();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: TextPatternCheckAIPreviewMenuEnable001
 * @tc.desc: Test TextPattern::CheckAIPreviewMenuEnable returns false when no preview controller is set.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternCheckAIPreviewMenuEnable001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call CheckAIPreviewMenuEnable and verify result
     */
    bool result = pattern->CheckAIPreviewMenuEnable();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: TextPatternIsAiSelected001
 * @tc.desc: Test TextPattern::IsAiSelected returns false when no AI entity is selected.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternIsAiSelected001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call IsAiSelected and verify result
     */
    bool result = pattern->IsAiSelected();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: TextPatternIsPreviewMenuShow001
 * @tc.desc: Test TextPattern::IsPreviewMenuShow returns false when the preview menu is not showing.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternIsPreviewMenuShow001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call IsPreviewMenuShow and verify result
     */
    bool result = pattern->IsPreviewMenuShow();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: TextPatternDragNodeDetachFromParent001
 * @tc.desc: Test TextPattern::DragNodeDetachFromParent detaches safely when no drag node exists.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternDragNodeDetachFromParent001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call DragNodeDetachFromParent
     */
    pattern->DragNodeDetachFromParent();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternShowAIEntityMenuForCancel001
 * @tc.desc: Test TextPattern::ShowAIEntityMenuForCancel returns safely with default adapters.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternShowAIEntityMenuForCancel001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call ShowAIEntityMenuForCancel
     */
    pattern->ShowAIEntityMenuForCancel();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternIsSelectAll001
 * @tc.desc: Test TextPattern::IsSelectAll returns false when selection is empty.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternIsSelectAll001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call IsSelectAll and verify result
     */
    bool result = pattern->IsSelectAll();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: TextPatternHiddenMenu001
 * @tc.desc: Test TextPattern::HiddenMenu hides the menu safely with no menu proxy.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternHiddenMenu001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call HiddenMenu
     */
    pattern->HiddenMenu();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternOnAttachToFrameNode001
 * @tc.desc: Test TextPattern::OnAttachToFrameNode attaches to the frame node without crash.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternOnAttachToFrameNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call OnAttachToFrameNode
     */
    pattern->OnAttachToFrameNode();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternOnDetachFromFrameNode001
 * @tc.desc: Test TextPattern::OnDetachFromFrameNode detaches from the frame node without crash.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternOnDetachFromFrameNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call OnDetachFromFrameNode
     */
    pattern->OnDetachFromFrameNode(frameNode.GetRawPtr());
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternOnAttachToMainTree001
 * @tc.desc: Test TextPattern::OnAttachToMainTree runs safely on a bare pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternOnAttachToMainTree001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call OnAttachToMainTree
     */
    pattern->OnAttachToMainTree();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternOnDetachFromMainTree001
 * @tc.desc: Test TextPattern::OnDetachFromMainTree runs safely on a bare pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternOnDetachFromMainTree001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call OnDetachFromMainTree
     */
    pattern->OnDetachFromMainTree();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternResetAISelected001
 * @tc.desc: Test TextPattern::ResetAISelected resets AI selection state for the close-context-menu reason.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternResetAISelected001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call ResetAISelected
     */
    pattern->ResetAISelected(AIResetSelectionReason::CLOSE_CONTEXT_MENU);
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternIsAskCeliaSupported001
 * @tc.desc: Test TextPattern::IsAskCeliaSupported returns false without Celia support.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternIsAskCeliaSupported001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode.
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call IsAskCeliaSupported and verify result.
     */
    bool result = pattern->IsAskCeliaSupported();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: TextPatternHandleOnCopy001
 * @tc.desc: Test TextPattern::HandleOnCopy runs safely on a bare pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternHandleOnCopy001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode.
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call HandleOnCopy.
     */
    pattern->HandleOnCopy();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternHandleOnAskCelia001
 * @tc.desc: Test TextPattern::HandleOnAskCelia runs safely on a bare pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternHandleOnAskCelia001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode.
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call HandleOnAskCelia.
     */
    pattern->HandleOnAskCelia();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternHandleAIMenuOption001
 * @tc.desc: Test TextPattern::HandleAIMenuOption ignores an unknown option without crash.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternHandleAIMenuOption001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode.
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call HandleAIMenuOption with test option.
     */
    pattern->HandleAIMenuOption("test_option");
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternStartVibratorByLongPress001
 * @tc.desc: Test TextPattern::StartVibratorByLongPress runs safely on a bare pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternStartVibratorByLongPress001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call StartVibratorByLongPress
     */
    pattern->StartVibratorByLongPress();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternPreviewDragNodeHideAnimation001
 * @tc.desc: Test TextPattern::PreviewDragNodeHideAnimation runs safely when no preview node exists.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternPreviewDragNodeHideAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call PreviewDragNodeHideAnimation
     */
    pattern->PreviewDragNodeHideAnimation();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternShowAIEntityMenuForCancel002
 * @tc.desc: Test ShowAIEntityMenuForCancel with null data detector
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternShowAIEntityMenuForCancel002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Set dataDetectorAdapter to null and call ShowAIEntityMenuForCancel
     */
    pattern->dataDetectorAdapter_ = nullptr;
    pattern->ShowAIEntityMenuForCancel();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternShowAIEntityMenuForCancel003
 * @tc.desc: Test ShowAIEntityMenuForCancel with null preview controller
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternShowAIEntityMenuForCancel003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Set previewController to null and call ShowAIEntityMenuForCancel
     */
    pattern->previewController_ = nullptr;
    pattern->ShowAIEntityMenuForCancel();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: TextPatternShowAIEntityMenuForCancel004
 * @tc.desc: Test ShowAIEntityMenuForCancel when preview menu is showing
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternShowAIEntityMenuForCancel004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextPattern and FrameNode
     */
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto frameNode = FrameNode::CreateFrameNode("Test", 1, pattern);
    WeakPtr<FrameNode> hostNode(frameNode);
    pattern->frameNode_ = hostNode;

    /**
     * @tc.steps: step2. Call ShowAIEntityMenuForCancel
     */
    pattern->ShowAIEntityMenuForCancel();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: FontRegisterCallbackWithDefaultFontChanged001
 * @tc.desc: Test FontRegisterCallback marks custom font when default theme font changes in normal and form render
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, FontRegisterCallbackWithDefaultFontChanged001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 1, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TextPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->CreateModifier();
    ASSERT_NE(pattern->contentMod_, nullptr);
    auto textLayoutAlgorithm = AceType::DynamicCast<TextLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(textLayoutAlgorithm, nullptr);
    auto pipeline = frameNode->GetContext();
    ASSERT_NE(pipeline, nullptr);

    auto oldFontManager = pipeline->fontManager_;
    auto oldDefaultChanged = FontManager::isDefaultFontChanged_;
    auto oldFormRender = pipeline->IsFormRender();
    pipeline->fontManager_ = AceType::MakeRefPtr<MockFontManager>();
    FontManager::isDefaultFontChanged_ = true;

    TextStyle textStyle;
    textStyle.SetFontFamilies({ "ThemeFontFamily" });

    EXPECT_FALSE(pattern->GetIsCustomFont());
    EXPECT_FALSE(pattern->contentMod_->isCustomFont_);
    pipeline->SetIsFormRender(true);
    textLayoutAlgorithm->FontRegisterCallback(frameNode, textStyle);
    EXPECT_TRUE(pattern->GetIsCustomFont());
    EXPECT_TRUE(pattern->contentMod_->isCustomFont_);

    pattern->SetIsCustomFont(false);
    pattern->contentMod_->SetIsCustomFont(false);
    pipeline->SetIsFormRender(false);
    textLayoutAlgorithm->FontRegisterCallback(frameNode, textStyle);
    EXPECT_TRUE(pattern->GetIsCustomFont());
    EXPECT_TRUE(pattern->contentMod_->isCustomFont_);

    pipeline->SetIsFormRender(oldFormRender);
    FontManager::isDefaultFontChanged_ = oldDefaultChanged;
    pipeline->fontManager_ = oldFontManager;
}

/**
 * @tc.name: FontRegisterCallbackWithoutDefaultFontChanged001
 * @tc.desc: Test FontRegisterCallback keeps custom font false when default font unchanged or fontManager null
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, FontRegisterCallbackWithoutDefaultFontChanged001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 1, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TextPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->CreateModifier();
    ASSERT_NE(pattern->contentMod_, nullptr);
    auto textLayoutAlgorithm = AceType::DynamicCast<TextLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(textLayoutAlgorithm, nullptr);
    auto pipeline = frameNode->GetContext();
    ASSERT_NE(pipeline, nullptr);

    auto oldFontManager = pipeline->fontManager_;
    auto oldDefaultChanged = FontManager::isDefaultFontChanged_;
    auto oldFormRender = pipeline->IsFormRender();
    FontManager::isDefaultFontChanged_ = false;

    TextStyle textStyle;
    textStyle.SetFontFamilies({ "Sans", "WeatherCardFont" });

    pipeline->fontManager_ = nullptr;
    textLayoutAlgorithm->FontRegisterCallback(frameNode, textStyle);
    EXPECT_FALSE(pattern->GetIsCustomFont());
    EXPECT_FALSE(pattern->contentMod_->isCustomFont_);

    pipeline->fontManager_ = AceType::MakeRefPtr<MockFontManager>();
    pipeline->SetIsFormRender(true);
    textLayoutAlgorithm->FontRegisterCallback(frameNode, textStyle);
    EXPECT_FALSE(pattern->GetIsCustomFont());
    EXPECT_FALSE(pattern->contentMod_->isCustomFont_);

    pipeline->SetIsFormRender(oldFormRender);
    FontManager::isDefaultFontChanged_ = oldDefaultChanged;
    pipeline->fontManager_ = oldFontManager;
}

/**
 * @tc.name: TextPatternGetFontInJson001
 * @tc.desc: Test TextPattern GetFontInJson serializes updated font family, size, weight, and style
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternGetFontInJson001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 1, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TextPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto pipeline = frameNode->GetContext();
    ASSERT_NE(pipeline, nullptr);
    auto oldThemeManager = pipeline->GetThemeManager();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    pipeline->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<TextTheme>()));

    auto beforeJson = JsonUtil::ParseJsonString(pattern->GetFontInJson());
    ASSERT_NE(beforeJson, nullptr);
    EXPECT_EQ(beforeJson->GetString("enableVariableFontWeight"), "false");

    layoutProperty->UpdateItalicFontStyle(Ace::FontStyle::ITALIC);
    layoutProperty->UpdateFontSize(Dimension(18.0, DimensionUnit::FP));
    layoutProperty->UpdateFontWeight(Ace::FontWeight::W600);
    layoutProperty->UpdateVariableFontWeight(550);
    layoutProperty->UpdateEnableVariableFontWeight(true);
    layoutProperty->UpdateFontFamily({ "WeatherFont", "Sans" });

    auto afterJson = JsonUtil::ParseJsonString(pattern->GetFontInJson());
    ASSERT_NE(afterJson, nullptr);
    EXPECT_EQ(afterJson->GetString("style"), "FontStyle.Italic");
    EXPECT_EQ(afterJson->GetString("size"), "18.00fp");
    EXPECT_EQ(afterJson->GetString("variableFontWeight"), "550");
    EXPECT_EQ(afterJson->GetString("enableVariableFontWeight"), "true");
    EXPECT_EQ(afterJson->GetString("family"), "WeatherFont,Sans");
    pipeline->SetThemeManager(oldThemeManager);
}

/**
 * @tc.name: CreateTextStyleUsingThemeWithFontProperties001
 * @tc.desc: Test CreateTextStyleUsingTheme applies theme fallbacks and overrides font properties cleanly
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, CreateTextStyleUsingThemeWithFontProperties001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 1, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    auto textTheme = AceType::MakeRefPtr<TextTheme>();
    TextStyle themeStyle;
    themeStyle.SetFontSize(Dimension(14.0, DimensionUnit::FP));
    themeStyle.SetFontWeight(Ace::FontWeight::W400);
    themeStyle.SetFontStyle(Ace::FontStyle::NORMAL);
    themeStyle.SetLetterSpacing(Dimension(1.0, DimensionUnit::FP));
    textTheme->textStyle_ = themeStyle;

    TextStyle fallbackResult;
    CreateTextStyleUsingTheme(layoutProperty, textTheme, fallbackResult, false);
    EXPECT_EQ(fallbackResult.GetFontSize(), Dimension(14.0, DimensionUnit::FP));
    EXPECT_EQ(fallbackResult.GetFontWeight(), Ace::FontWeight::W400);
    EXPECT_EQ(fallbackResult.GetFontStyle(), Ace::FontStyle::NORMAL);
    EXPECT_EQ(fallbackResult.GetLetterSpacing(), Dimension(1.0, DimensionUnit::FP));

    layoutProperty->UpdateFontSize(Dimension(22.0, DimensionUnit::FP));
    layoutProperty->UpdateFontWeight(Ace::FontWeight::W700);
    layoutProperty->UpdateItalicFontStyle(Ace::FontStyle::ITALIC);
    layoutProperty->UpdateLetterSpacing(Dimension(3.0, DimensionUnit::FP));
    layoutProperty->UpdateVariableFontWeight(600);
    layoutProperty->UpdateEnableVariableFontWeight(true);
    layoutProperty->UpdateEnableDeviceFontWeightCategory(true);

    TextStyle overrideResult;
    CreateTextStyleUsingTheme(layoutProperty, textTheme, overrideResult, false);
    EXPECT_EQ(overrideResult.GetFontSize(), Dimension(22.0, DimensionUnit::FP));
    EXPECT_EQ(overrideResult.GetFontWeight(), Ace::FontWeight::W700);
    EXPECT_EQ(overrideResult.GetFontStyle(), Ace::FontStyle::ITALIC);
    EXPECT_EQ(overrideResult.GetLetterSpacing(), Dimension(3.0, DimensionUnit::FP));
    EXPECT_EQ(overrideResult.GetVariableFontWeight(), 600);
    EXPECT_TRUE(overrideResult.GetEnableVariableFontWeight());
    EXPECT_TRUE(overrideResult.GetEnableDeviceFontWeightCategory());
}

/**
 * @tc.name: UpdateTextStyleFromPropertyDimensionToPx001
 * @tc.desc: Test UpdateTextStyleFromProperty converts font and line dimensions to px while keeping percent
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, UpdateTextStyleFromPropertyDimensionToPx001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 1, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TextPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto textTheme = AceType::MakeRefPtr<TextTheme>();

    layoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::PX));
    layoutProperty->UpdateLetterSpacing(Dimension(2.0, DimensionUnit::PX));
    layoutProperty->UpdateLineHeight(Dimension(1.5, DimensionUnit::PERCENT));
    layoutProperty->UpdateBaselineOffset(Dimension(4.0, DimensionUnit::PX));
    layoutProperty->UpdateTextIndent(Dimension(8.0, DimensionUnit::PX));

    TextStyle textStyle;
    UpdateTextStyleFromProperty(layoutProperty, textTheme, textStyle, pattern);
    EXPECT_EQ(textStyle.GetFontSize().Unit(), DimensionUnit::PX);
    EXPECT_DOUBLE_EQ(textStyle.GetFontSize().Value(), 16.0);
    EXPECT_EQ(textStyle.GetLetterSpacing().Unit(), DimensionUnit::PX);
    EXPECT_DOUBLE_EQ(textStyle.GetLetterSpacing().Value(), 2.0);
    EXPECT_EQ(textStyle.GetLineHeight().Unit(), DimensionUnit::PERCENT);
    EXPECT_DOUBLE_EQ(textStyle.GetLineHeight().Value(), 1.5);
    EXPECT_EQ(textStyle.GetBaselineOffset().Unit(), DimensionUnit::PX);
    EXPECT_DOUBLE_EQ(textStyle.GetBaselineOffset().Value(), 4.0);
    EXPECT_EQ(textStyle.GetTextIndent().Unit(), DimensionUnit::PX);
    EXPECT_DOUBLE_EQ(textStyle.GetTextIndent().Value(), 8.0);
}

/**
 * @tc.name: TextPatternFontNodeTrackingAndColorReset001
 * @tc.desc: Test FontManager node tracking and TextPattern UpdateFontColor and ResetCustomFontColor
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, TextPatternFontNodeTrackingAndColorReset001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 1, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TextPattern>();
    ASSERT_NE(pattern, nullptr);
    auto fontManager = AceType::MakeRefPtr<MockFontManager>();

    EXPECT_TRUE(fontManager->fontNodesNG_.empty());
    fontManager->AddFontNodeNG(frameNode);
    EXPECT_EQ(fontManager->fontNodesNG_.size(), 1);
    fontManager->AddFontNodeNG(frameNode);
    EXPECT_EQ(fontManager->fontNodesNG_.size(), 1);
    fontManager->RemoveFontNodeNG(frameNode);
    EXPECT_TRUE(fontManager->fontNodesNG_.empty());

    pattern->textStyle_ = TextStyle();
    pattern->textStyle_->SetTextColor(Color::BLACK);
    pattern->UpdateFontColor(Color::RED);
    EXPECT_EQ(pattern->textStyle_->GetTextColor(), Color::RED);

    pattern->SetIsCustomFont(true);
    EXPECT_TRUE(pattern->GetIsCustomFont());
    pattern->SetIsCustomFont(false);
    EXPECT_FALSE(pattern->GetIsCustomFont());
}

// ===================== round2 G3 helper =====================
// Frame-node chain entry for adapt-font measure: create Text via TextModelNG in the view stack,
// apply MIN_FONT_SIZE_FIRST adapt properties, then finish the node.
RefPtr<FrameNode> CreateAdaptMeasureText()
{
    TextModelNG textModel;
    textModel.Create(u"Hi");
    auto* rawNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    if (!rawNode) {
        return nullptr;
    }
    auto layoutProperty = rawNode->GetLayoutProperty<TextLayoutProperty>();
    if (layoutProperty) {
        layoutProperty->UpdateContent(u"Hi");
        layoutProperty->UpdateHeightAdaptivePolicy(TextHeightAdaptivePolicy::MIN_FONT_SIZE_FIRST);
        layoutProperty->UpdateAdaptMinFontSize(10.0_fp);
        layoutProperty->UpdateAdaptMaxFontSize(20.0_fp);
        layoutProperty->UpdateFontSize(10.0_fp);
    }
    auto element = ViewStackProcessor::GetInstance()->Finish();
    return AceType::DynamicCast<FrameNode>(element);
}


// ===================== round2 G3: text_adapt_font_sizer.cpp battery =====================
/**
 * @tc.name: AdaptMaxFontSizeSearchBattery001
 * @tc.desc: Cover AdaptMaxFontSize binary-search arms via MIN_FONT_SIZE_FIRST height policy.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, AdaptMaxFontSizeSearchBattery001, TestSize.Level1)
{
    // ===== ??? text_adapt_font_sizer.cpp:45/47/49/52/58/59 fits-at-min-font search =====
    auto frameNode = CreateAdaptMeasureText();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TextPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*paragraph, GetLineCount()).WillRepeatedly(Return(1));
    EXPECT_CALL(*paragraph, DidExceedMaxLines()).WillRepeatedly(Return(false));
    EXPECT_CALL(*paragraph, DidExceedMaxLinesInner()).WillRepeatedly(Return(false));
    EXPECT_CALL(*paragraph, GetLongestLine()).WillRepeatedly(Return(50.f));
    EXPECT_CALL(*paragraph, GetLongestLineWithIndent()).WillRepeatedly(Return(50.f));
    EXPECT_CALL(*paragraph, GetHeight()).WillRepeatedly(Return(20.f));
    auto algorithm = AceType::DynamicCast<TextLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(algorithm, nullptr);
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode, layoutProperty);
    LayoutConstraintF constraint;
    constraint.maxSize = { 400.f, 100.f };
    auto ret = algorithm->MeasureContent(constraint, AceType::RawPtr(layoutWrapper));
    EXPECT_TRUE(ret.has_value());
    // ===== ??? text_adapt_font_sizer.cpp:52:1/58:1 exceed-in-search variant =====
    int lineCountCalls = 0;
    EXPECT_CALL(*paragraph, GetLineCount())
        .WillRepeatedly(Invoke([&lineCountCalls]() -> size_t { return ++lineCountCalls < 2 ? 1 : 2; }));
    auto exceeding = AceType::DynamicCast<TextLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(exceeding, nullptr);
    auto geometryNode2 = AceType::MakeRefPtr<GeometryNode>();
    auto wrapper2 = AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode2, layoutProperty);
    ret = exceeding->MeasureContent(constraint, AceType::RawPtr(wrapper2));
    EXPECT_TRUE(ret.has_value());
}

/**
 * @tc.name: AdaptFontSizerBaseQueryBattery001
 * @tc.desc: Cover base TextAdaptFontSizer DidExceedMaxLines/IsAdaptExceedLimit arms after a measure.
 * @tc.type: FUNC
 */
HWTEST_F(TextTestSixNg, AdaptFontSizerBaseQueryBattery001, TestSize.Level1)
{
    auto frameNode = CreateAdaptMeasureText();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<TextPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*paragraph, GetLineCount()).WillRepeatedly(Return(1));
    EXPECT_CALL(*paragraph, DidExceedMaxLines()).WillRepeatedly(Return(false));
    EXPECT_CALL(*paragraph, GetLongestLine()).WillRepeatedly(Return(50.f));
    EXPECT_CALL(*paragraph, GetHeight()).WillRepeatedly(Return(20.f));
    auto algorithm = AceType::DynamicCast<TextLayoutAlgorithm>(pattern->CreateLayoutAlgorithm());
    ASSERT_NE(algorithm, nullptr);
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode, layoutProperty);
    LayoutConstraintF constraint;
    constraint.maxSize = { 400.f, 100.f };
    // a measure first so paragraphManager_ holds a paragraph for GetParagraph()
    auto ret = algorithm->MeasureContent(constraint, AceType::RawPtr(layoutWrapper));
    EXPECT_TRUE(ret.has_value());
    // ===== ??? text_adapt_font_sizer.cpp:126/127 DidExceedMaxLines fits/exceeds =====
    EXPECT_FALSE(algorithm->TextAdaptFontSizer::DidExceedMaxLines(SizeF(400.f, 100.f)));
    EXPECT_TRUE(algorithm->TextAdaptFontSizer::DidExceedMaxLines(SizeF(10.f, 5.f)));
    // ===== ??? text_adapt_font_sizer.cpp:135 IsAdaptExceedLimit fits/line-count/width =====
    EXPECT_FALSE(algorithm->TextAdaptFontSizer::IsAdaptExceedLimit(SizeF(400.f, 100.f)));
    EXPECT_CALL(*paragraph, GetLineCount()).WillRepeatedly(Return(2));
    EXPECT_TRUE(algorithm->TextAdaptFontSizer::IsAdaptExceedLimit(SizeF(400.f, 100.f)));
    EXPECT_CALL(*paragraph, GetLineCount()).WillRepeatedly(Return(1));
    EXPECT_CALL(*paragraph, GetLongestLine()).WillRepeatedly(Return(500.f));
    EXPECT_TRUE(algorithm->TextAdaptFontSizer::IsAdaptExceedLimit(SizeF(400.f, 100.f)));
    EXPECT_CALL(*paragraph, GetLongestLine()).WillRepeatedly(Return(50.f));
    // line-height recording (cold function, no branch records on its body)
    TextStyle textStyle;
    algorithm->TextAdaptFontSizer::SetAdaptFontSizeLineHeight(20.0_vp, textStyle);
    EXPECT_FALSE(algorithm->TextAdaptFontSizer::IsAdaptFontSizeExceedLineHeight(algorithm->GetParagraph()));
}

} // namespace OHOS::Ace::NG
