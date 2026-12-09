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

#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "text_input_base.h"

#include "base/geometry/ng/rect_t.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/text_style.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/common_text/counter_decorator.h"
#include "core/components_ng/pattern/text/span/span_string.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text_area/text_area_layout_algorithm.h"
#include "core/components_ng/pattern/text_field/text_field_layout_algorithm.h"
#include "core/components_ng/pattern/text_field/text_field_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr float PREFERRED_HEIGHT_P = 20.0f;
constexpr float CONTENT_HEIGHT_SMALL_P = 10.0f;
constexpr float CONTENT_HEIGHT_P = 50.0f;
constexpr float CONTENT_WIDTH_P = 100.0f;
constexpr float PARAGRAPH_HEIGHT_P = 50.0f;
constexpr float PARAGRAPH_HEIGHT_SMALL_P = 10.0f;
constexpr float VOICE_FRAME_WIDTH_P = 60.0f;
constexpr float VOICE_FRAME_HEIGHT_P = 90.0f;
constexpr float COUNTER_NODE_HEIGHT_P = 20.0f;
constexpr float PARAGRAPH_SAVE_BOUNDARY_P = 1.0f;
constexpr int32_t MIN_LINES_P = 3;
constexpr int32_t MIN_LINES_SMALL_P = 2;
constexpr int32_t NORMAL_MAX_VIEW_LINES_P = 2;
constexpr uint32_t TEXT_OVERFLOW_MAX_LINES_P = 3;
constexpr uint32_t MAX_LENGTH_P = 10;
constexpr int32_t LINE_COUNT_MULTI_P = 3;
constexpr int32_t LINE_COUNT_ONE_P = 1;
constexpr float ADAPT_MIN_FONT_SIZE_P = 10.0f;
constexpr float ADAPT_MAX_FONT_SIZE_P = 30.0f;
constexpr float SIZE_HEIGHT_SMALL_P = 40.0f;
constexpr float SIZE_HEIGHT_LARGE_P = 100.0f;
constexpr float MIN_HEIGHT_CLAMP_P = 10.0f;
constexpr float MAX_HEIGHT_CLAMP_P = 500.0f;

struct ParagraphConfigP {
    float maxWidth = 100.0f;
    float height = PARAGRAPH_HEIGHT_P;
    float longestLine = 100.0f;
    float longestLineWithIndent = 100.0f;
    int32_t lineCount = LINE_COUNT_ONE_P;
};

struct ConstraintConfigP {
    float minWidth = 0.0f;
    float minHeight = 0.0f;
    float maxWidth = 300.0f;
    float maxHeight = 500.0f;
    float selfIdealWidth = 0.0f;
    float selfIdealHeight = 0.0f;
};
} // namespace

class TextAreaAlgorithmAccessor : public TextAreaLayoutAlgorithm {
public:
    static void SetParagraph(TextAreaLayoutAlgorithm* algorithm, const RefPtr<Paragraph>& paragraph)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        helper->paragraph_ = paragraph;
    }

    static RefPtr<Paragraph> GetParagraph(TextAreaLayoutAlgorithm* algorithm)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        return helper->paragraph_;
    }

    static void SetPreferredHeight(TextAreaLayoutAlgorithm* algorithm, float preferredHeight)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        helper->preferredHeight_ = preferredHeight;
    }

    static void SetShowPlaceHolder(TextAreaLayoutAlgorithm* algorithm, bool showPlaceHolder)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        helper->showPlaceHolder_ = showPlaceHolder;
    }

    static void SetPlaceHolderOverSize(TextAreaLayoutAlgorithm* algorithm, bool isPlaceHolderOverSize)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        helper->isPlaceHolderOverSize_ = isPlaceHolderOverSize;
    }

    static bool GetInlineFocus(TextAreaLayoutAlgorithm* algorithm)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        return helper->isInlineFocus_;
    }

    static void CallStyledPlaceHolderConstraintWithMinLines(TextAreaLayoutAlgorithm* algorithm,
        LayoutWrapper* layoutWrapper, const RefPtr<TextFieldPattern>& pattern, float& contentHeight)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        helper->StyledPlaceHolderConstraintWithMinLines(layoutWrapper, pattern, contentHeight);
    }

    static bool CallCreateParagraphEx(TextAreaLayoutAlgorithm* algorithm, const TextStyle& textStyle,
        const std::u16string& content, const LayoutConstraintF& contentConstraint, LayoutWrapper* layoutWrapper)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        return helper->CreateParagraphEx(textStyle, content, contentConstraint, layoutWrapper);
    }

    static void CallCalcMeasureContentWithMinLines(TextAreaLayoutAlgorithm* algorithm,
        std::optional<SizeF>& size, LayoutWrapper* layoutWrapper, const LayoutConstraintF& contentConstraint)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        helper->CalcMeasureContentWithMinLines(size, layoutWrapper, contentConstraint);
    }

    static void CallLayoutCounterAndVoiceButton(TextAreaLayoutAlgorithm* algorithm, LayoutWrapper* layoutWrapper)
    {
        auto* helper = reinterpret_cast<TextAreaAlgorithmAccessor*>(algorithm);
        helper->LayoutCounterAndVoiceButton(layoutWrapper);
    }
};

class TextAreaLayoutAlgorithmBatteryTest : public TextInputBases {
protected:
    void TearDown() override
    {
        TextInputBases::TearDown();
        layoutWrapper_ = nullptr;
        textAreaAlgorithm_ = nullptr;
    }

    void SetupTextArea(const std::string& text = "", const std::string& placeHolder = "placeholder",
        const std::function<void(TextFieldModelNG&)>& setup = nullptr)
    {
        auto* stack = ViewStackProcessor::GetInstance();
        stack->StartGetAccessRecordingFor(DEFAULT_NODE_ID);
        TextFieldModelNG textFieldModelNG;
        textFieldModelNG.CreateTextArea(StringUtils::Str8ToStr16(placeHolder), StringUtils::Str8ToStr16(text));
        if (setup) {
            setup(textFieldModelNG);
        }
        stack->StopGetAccessRecording();
        frameNode_ = AceType::DynamicCast<FrameNode>(stack->Finish());
        ASSERT_NE(frameNode_, nullptr);
        pattern_ = frameNode_->GetPattern<TextFieldPattern>();
        ASSERT_NE(pattern_, nullptr);
        layoutProperty_ = frameNode_->GetLayoutProperty<TextFieldLayoutProperty>();
        ASSERT_NE(layoutProperty_, nullptr);
    }

    void CreateWrapper()
    {
        layoutWrapper_ = frameNode_->CreateLayoutWrapper(true, true);
        ASSERT_NE(layoutWrapper_, nullptr);
        auto layoutAlgorithmWrapper = layoutWrapper_->GetLayoutAlgorithm();
        if (layoutAlgorithmWrapper) {
            textAreaAlgorithm_ =
                AceType::DynamicCast<TextAreaLayoutAlgorithm>(layoutAlgorithmWrapper->GetLayoutAlgorithm());
        }
        ASSERT_NE(textAreaAlgorithm_, nullptr);
    }

    TextAreaLayoutAlgorithm* GetTextAreaAlgorithm()
    {
        return textAreaAlgorithm_.GetRawPtr();
    }

    TextAreaLayoutAlgorithm* PrepareMeasureAlgorithm(const std::string& text = "",
        const std::string& placeHolder = "placeholder",
        const std::function<void(TextFieldModelNG&)>& setup = nullptr, bool withParagraph = true)
    {
        SetupTextArea(text, placeHolder, setup);
        CreateWrapper();
        if (withParagraph) {
            TextAreaAlgorithmAccessor::SetParagraph(GetTextAreaAlgorithm(), CreateMockParagraph());
        }
        return GetTextAreaAlgorithm();
    }

    SizeF MeasureFrameSize(bool withContentSize)
    {
        SetupTextArea(DEFAULT_TEXT);
        CreateWrapper();
        auto algorithm = GetTextAreaAlgorithm();
        if (withContentSize) {
            layoutWrapper_->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH_P, CONTENT_HEIGHT_P));
        }
        algorithm->Measure(AceType::RawPtr(layoutWrapper_));
        return layoutWrapper_->GetGeometryNode()->GetFrameSize();
    }

    SizeF MeasureStyledPlaceholderSize()
    {
        SetupTextArea("", "placeholder");
        RefPtr<SpanString> spanString = AceType::MakeRefPtr<SpanString>(u"styled placeholder");
        pattern_->SetPlaceholderStyledString(spanString);
        CreateWrapper();
        auto algorithm = GetTextAreaAlgorithm();
        TextAreaAlgorithmAccessor::SetPreferredHeight(algorithm, PREFERRED_HEIGHT_P);
        TextAreaAlgorithmAccessor::SetParagraph(algorithm, CreateMockParagraph());
        layoutWrapper_->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH_P, CONTENT_HEIGHT_P));
        algorithm->Measure(AceType::RawPtr(layoutWrapper_));
        return layoutWrapper_->GetGeometryNode()->GetFrameSize();
    }

    SizeF MeasureCounterSize()
    {
        SetupTextArea(DEFAULT_TEXT);
        pattern_->AddCounterNode();
        auto counterDecorator = AceType::DynamicCast<CounterDecorator>(pattern_->GetCounterDecorator());
        if (counterDecorator == nullptr) {
            return SizeF(0.0f, 0.0f);
        }
        auto counterTextNode = counterDecorator->textNode_.Upgrade();
        if (counterTextNode == nullptr) {
            return SizeF(0.0f, 0.0f);
        }
        counterTextNode->GetGeometryNode()->SetFrameSize(SizeF(CONTENT_WIDTH_P, COUNTER_NODE_HEIGHT_P));
        CreateWrapper();
        auto algorithm = GetTextAreaAlgorithm();
        layoutWrapper_->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH_P, CONTENT_HEIGHT_P));
        algorithm->Measure(AceType::RawPtr(layoutWrapper_));
        return layoutWrapper_->GetGeometryNode()->GetFrameSize();
    }

    void MeasureInlineFocused()
    {
        SetupTextArea(DEFAULT_TEXT, "", [](TextFieldModelNG& model) { model.SetInputStyle(InputStyle::INLINE); });
        CreateWrapper();
        auto algorithm = GetTextAreaAlgorithm();
        ASSERT_NE(algorithm, nullptr);
        layoutWrapper_->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH_P, CONTENT_HEIGHT_P));
        pattern_->GetFocusHub()->currentFocus_ = true;
        algorithm->Measure(AceType::RawPtr(layoutWrapper_));
    }

    float MeasureInlineRefocusWidthDiff()
    {
        SetupTextArea(DEFAULT_TEXT, "", [](TextFieldModelNG& model) { model.SetInputStyle(InputStyle::INLINE); });
        pattern_->AddCounterNode();
        CreateWrapper();
        auto algorithm = GetTextAreaAlgorithm();
        layoutWrapper_->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH_P, CONTENT_HEIGHT_P));
        pattern_->GetFocusHub()->currentFocus_ = false;
        algorithm->Measure(AceType::RawPtr(layoutWrapper_));
        auto sizeInlineNoFocus = layoutWrapper_->GetGeometryNode()->GetFrameSize();
        pattern_->GetFocusHub()->currentFocus_ = true;
        algorithm->Measure(AceType::RawPtr(layoutWrapper_));
        auto sizeInlineRefocused = layoutWrapper_->GetGeometryNode()->GetFrameSize();
        return sizeInlineRefocused.Width() - sizeInlineNoFocus.Width();
    }

    SizeF MeasureVoiceSize()
    {
        SetupTextArea(DEFAULT_TEXT, "placeholder",
            [](TextFieldModelNG& model) { model.SetInputStyle(InputStyle::DEFAULT); });
        layoutProperty_->UpdateIsShowVoiceButton(true);
        pattern_->ProcessVoiceButton();
        if (pattern_->GetVoiceResponseArea() == nullptr) {
            return SizeF(0.0f, 0.0f);
        }
        auto voiceFrameNode = pattern_->GetVoiceResponseArea()->GetFrameNode();
        if (voiceFrameNode == nullptr) {
            return SizeF(0.0f, 0.0f);
        }
        voiceFrameNode->GetGeometryNode()->SetFrameSize(SizeF(VOICE_FRAME_WIDTH_P, VOICE_FRAME_HEIGHT_P));
        CreateWrapper();
        auto algorithm = GetTextAreaAlgorithm();
        layoutWrapper_->GetGeometryNode()->SetContentSize(SizeF(CONTENT_WIDTH_P, CONTENT_HEIGHT_P));
        algorithm->Measure(AceType::RawPtr(layoutWrapper_));
        return layoutWrapper_->GetGeometryNode()->GetFrameSize();
    }

    void CallMinLinesMeasure(TextAreaLayoutAlgorithm* algorithm, const LayoutConstraintF& constraint,
        float paragraphHeight, std::optional<SizeF>& size)
    {
        TextAreaAlgorithmAccessor::SetParagraph(algorithm,
            CreateMockParagraph({ .height = paragraphHeight, .lineCount = LINE_COUNT_ONE_P }));
        TextAreaAlgorithmAccessor::CallCalcMeasureContentWithMinLines(
            algorithm, size, AceType::RawPtr(layoutWrapper_), constraint);
    }

    RefPtr<Paragraph> CreateMockParagraph(const ParagraphConfigP& config = {})
    {
        auto mockParagraph = MockParagraph::GetOrCreateMockParagraph();
        testing::Mock::VerifyAndClear(mockParagraph.GetRawPtr());
        EXPECT_CALL(*mockParagraph, PushStyle(_)).Times(AnyNumber());
        EXPECT_CALL(*mockParagraph, AddText(_)).Times(AnyNumber());
        EXPECT_CALL(*mockParagraph, PopStyle()).Times(AnyNumber());
        EXPECT_CALL(*mockParagraph, Build()).Times(AnyNumber());
        EXPECT_CALL(*mockParagraph, Layout(_)).Times(AnyNumber());
        EXPECT_CALL(*mockParagraph, GetTextWidth()).WillRepeatedly(Return(config.maxWidth));
        EXPECT_CALL(*mockParagraph, GetAlphabeticBaseline()).WillRepeatedly(Return(0.f));
        EXPECT_CALL(*mockParagraph, GetMaxWidth()).WillRepeatedly(Return(config.maxWidth));
        EXPECT_CALL(*mockParagraph, GetHeight()).WillRepeatedly(Return(config.height));
        EXPECT_CALL(*mockParagraph, GetLongestLine()).WillRepeatedly(Return(config.longestLine));
        EXPECT_CALL(*mockParagraph, GetLongestLineWithIndent()).WillRepeatedly(Return(config.longestLineWithIndent));
        EXPECT_CALL(*mockParagraph, GetLineCount()).WillRepeatedly(Return(config.lineCount));
        return mockParagraph;
    }

    LayoutConstraintF CreateContentConstraintP(const ConstraintConfigP& config = {})
    {
        LayoutConstraintF constraint;
        constraint.minSize = SizeF(config.minWidth, config.minHeight);
        constraint.maxSize = SizeF(config.maxWidth, config.maxHeight);
        if (config.selfIdealWidth > 0.0f) {
            constraint.selfIdealSize.SetWidth(config.selfIdealWidth);
        }
        if (config.selfIdealHeight > 0.0f) {
            constraint.selfIdealSize.SetHeight(config.selfIdealHeight);
        }
        return constraint;
    }

    RefPtr<LayoutWrapper> layoutWrapper_;
    RefPtr<TextAreaLayoutAlgorithm> textAreaAlgorithm_;
};

/**
 * @tc.name: MeasureContentNormalTextBattery001
 * @tc.desc: MeasureContent normal-text polarity: non-inline focus flag, normal-max-view-lines guard, adapt-font skip
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, MeasureContentNormalTextBattery001, TestSize.Level1)
{
    SetupTextArea(DEFAULT_TEXT);
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetParagraph(algorithm, CreateMockParagraph());
    auto result = algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(result.has_value());
    EXPECT_GT(result->Height(), 0.0f);
    EXPECT_FALSE(TextAreaAlgorithmAccessor::GetInlineFocus(algorithm));

    // normal max view lines set: 51 true side on non-inline node
    layoutProperty_->UpdateNormalMaxViewLines(NORMAL_MAX_VIEW_LINES_P);
    auto resultWithMaxLines = algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultWithMaxLines.has_value());
    EXPECT_GT(resultWithMaxLines->Height(), 0.0f);
}

/**
 * @tc.name: MeasureContentInlineStyleBattery002
 * @tc.desc: MeasureContent inline-style polarity: text-overflow/max-lines guards and inline focus flag
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, MeasureContentInlineStyleBattery002, TestSize.Level1)
{
    auto algorithm = PrepareMeasureAlgorithm(DEFAULT_TEXT, "",
        [](TextFieldModelNG& model) { model.SetInputStyle(InputStyle::INLINE); });
    ASSERT_NE(algorithm, nullptr);
    layoutProperty_->UpdateTextOverflow(TextOverflow::ELLIPSIS);
    layoutProperty_->UpdateTextOverflowMaxLines(TEXT_OVERFLOW_MAX_LINES_P);
    pattern_->GetFocusHub()->currentFocus_ = true;
    auto resultInlineOverflowMaxLines =
        algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultInlineOverflowMaxLines.has_value());
    EXPECT_TRUE(TextAreaAlgorithmAccessor::GetInlineFocus(algorithm));

    algorithm = PrepareMeasureAlgorithm(DEFAULT_TEXT, "",
        [](TextFieldModelNG& model) { model.SetInputStyle(InputStyle::INLINE); });
    ASSERT_NE(algorithm, nullptr);
    layoutProperty_->UpdateTextOverflow(TextOverflow::ELLIPSIS);
    layoutProperty_->UpdateNormalMaxViewLines(NORMAL_MAX_VIEW_LINES_P);
    pattern_->GetFocusHub()->currentFocus_ = false;
    auto resultInlineNormalMaxLines =
        algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultInlineNormalMaxLines.has_value());
    EXPECT_FALSE(TextAreaAlgorithmAccessor::GetInlineFocus(algorithm));

    // inline style without text-overflow: 55 false side on inline node
    algorithm = PrepareMeasureAlgorithm(DEFAULT_TEXT, "",
        [](TextFieldModelNG& model) { model.SetInputStyle(InputStyle::INLINE); });
    ASSERT_NE(algorithm, nullptr);
    auto resultInlineNoOverflow =
        algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultInlineNoOverflow.has_value());

    // non-inline node with text-overflow: 55 false side on non-inline node
    algorithm = PrepareMeasureAlgorithm(DEFAULT_TEXT);
    ASSERT_NE(algorithm, nullptr);
    layoutProperty_->UpdateTextOverflow(TextOverflow::ELLIPSIS);
    auto resultNonInlineOverflow =
        algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultNonInlineOverflow.has_value());
}

/**
 * @tc.name: MeasureContentStyledPlaceholderBattery003
 * @tc.desc: MeasureContent styled-placeholder polarity: max-lines update and skip of paragraph/min-lines helpers
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, MeasureContentStyledPlaceholderBattery003, TestSize.Level1)
{
    SetupTextArea("", "placeholder");
    RefPtr<SpanString> spanString = AceType::MakeRefPtr<SpanString>(u"styled placeholder");
    pattern_->SetPlaceholderStyledString(spanString);
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetParagraph(algorithm, CreateMockParagraph());
    auto resultStyled = algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultStyled.has_value());

    // styled placeholder set with non-empty text: isStyledPlaceholder becomes false
    SetupTextArea(DEFAULT_TEXT, "placeholder");
    pattern_->SetPlaceholderStyledString(spanString);
    CreateWrapper();
    algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetParagraph(algorithm, CreateMockParagraph());
    auto resultStyledWithText = algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultStyledWithText.has_value());
}

/**
 * @tc.name: MeasureContentPlaceholderBattery004
 * @tc.desc: MeasureContent placeholder polarity: placeholder shown path and empty-content preferred height
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, MeasureContentPlaceholderBattery004, TestSize.Level1)
{
    SetupTextArea("", "placeholder");
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetParagraph(algorithm, CreateMockParagraph());
    auto resultPlaceholder = algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultPlaceholder.has_value());
    EXPECT_GT(resultPlaceholder->Height(), 0.0f);

    // empty text without placeholder: textContent stays empty
    SetupTextArea("", "");
    CreateWrapper();
    algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetParagraph(algorithm, CreateMockParagraph());
    auto resultEmpty = algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultEmpty.has_value());
    EXPECT_GT(resultEmpty->Height(), 0.0f);
}

/**
 * @tc.name: MeasureContentAdaptFontBattery005
 * @tc.desc: MeasureContent adapt-font guard polarity with height adaptive policy and adapt font size properties
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, MeasureContentAdaptFontBattery005, TestSize.Level1)
{
    SetupTextArea(DEFAULT_TEXT, "", [](TextFieldModelNG& model) {
        model.SetHeightAdaptivePolicy(TextHeightAdaptivePolicy::MIN_FONT_SIZE_FIRST);
    });
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    layoutProperty_->UpdateAdaptMinFontSize(Dimension(ADAPT_MIN_FONT_SIZE_P, DimensionUnit::FP));
    layoutProperty_->UpdateAdaptMaxFontSize(Dimension(ADAPT_MAX_FONT_SIZE_P, DimensionUnit::FP));
    TextAreaAlgorithmAccessor::SetParagraph(algorithm, CreateMockParagraph());
    auto result = algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(result.has_value());
    EXPECT_GT(result->Height(), 0.0f);
}

/**
 * @tc.name: MeasureContentReMeasurePlaceholderBattery006
 * @tc.desc: MeasureContent placeholder re-measure polarity with counter decorator and over-size placeholder
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, MeasureContentReMeasurePlaceholderBattery006, TestSize.Level1)
{
    SetupTextArea("", "placeholder", [](TextFieldModelNG& model) {
        model.SetShowCounter(true);
        model.SetMaxLength(MAX_LENGTH_P);
    });
    pattern_->AddCounterNode();
    auto counterDecorator = AceType::DynamicCast<CounterDecorator>(pattern_->GetCounterDecorator());
    ASSERT_NE(counterDecorator, nullptr);
    auto counterTextNode = counterDecorator->textNode_.Upgrade();
    ASSERT_NE(counterTextNode, nullptr);
    counterTextNode->GetLayoutProperty<TextLayoutProperty>()->UpdateContent(u"1/10");
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetParagraph(algorithm, CreateMockParagraph({ .lineCount = LINE_COUNT_MULTI_P }));
    TextAreaAlgorithmAccessor::SetPlaceHolderOverSize(algorithm, true);
    auto result = algorithm->MeasureContent(CreateContentConstraintP(), AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(result.has_value());
    EXPECT_GT(result->Height(), 0.0f);
}

/**
 * @tc.name: StyledPlaceHolderMinLinesBattery007
 * @tc.desc: StyledPlaceHolderConstraintWithMinLines polarity: min-lines floor, inline focus clamp
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, StyledPlaceHolderMinLinesBattery007, TestSize.Level1)
{
    // no min lines: contentHeight keeps its value
    auto algorithm = PrepareMeasureAlgorithm("", "placeholder", nullptr, false);
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetPreferredHeight(algorithm, PREFERRED_HEIGHT_P);
    float contentHeight = CONTENT_HEIGHT_SMALL_P;
    TextAreaAlgorithmAccessor::CallStyledPlaceHolderConstraintWithMinLines(
        algorithm, AceType::RawPtr(layoutWrapper_), pattern_, contentHeight);
    EXPECT_EQ(contentHeight, CONTENT_HEIGHT_SMALL_P);

    // min lines raises contentHeight to preferred height times min lines
    algorithm = PrepareMeasureAlgorithm("", "placeholder",
        [](TextFieldModelNG& model) { model.SetMinLines(MIN_LINES_P); }, false);
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetPreferredHeight(algorithm, PREFERRED_HEIGHT_P);
    contentHeight = CONTENT_HEIGHT_SMALL_P;
    TextAreaAlgorithmAccessor::CallStyledPlaceHolderConstraintWithMinLines(
        algorithm, AceType::RawPtr(layoutWrapper_), pattern_, contentHeight);
    EXPECT_EQ(contentHeight, PREFERRED_HEIGHT_P * MIN_LINES_P);

    // inline without focus: clamp branch not entered.
    // ClaimNodeId pins element id 1 so CreateNode reuses the same frame node inside one test:
    // the MinLines set by the previous sub-case persists on the node property (read via pattern),
    // reset it to keep the no-min-lines polarity (height stays CONTENT_HEIGHT_SMALL_P).
    algorithm = PrepareMeasureAlgorithm("", "placeholder",
        [](TextFieldModelNG& model) { model.SetInputStyle(InputStyle::INLINE); }, false);
    ASSERT_NE(algorithm, nullptr);
    layoutProperty_->ResetMinLines();
    TextAreaAlgorithmAccessor::SetPreferredHeight(algorithm, PREFERRED_HEIGHT_P);
    contentHeight = CONTENT_HEIGHT_SMALL_P;
    TextAreaAlgorithmAccessor::CallStyledPlaceHolderConstraintWithMinLines(
        algorithm, AceType::RawPtr(layoutWrapper_), pattern_, contentHeight);
    EXPECT_EQ(contentHeight, CONTENT_HEIGHT_SMALL_P);

    // inline with focus: clamp branch entered, min lines value survives clamp
    algorithm = PrepareMeasureAlgorithm("", "placeholder", [](TextFieldModelNG& model) {
        model.SetInputStyle(InputStyle::INLINE);
        model.SetMinLines(MIN_LINES_P);
    }, false);
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetPreferredHeight(algorithm, PREFERRED_HEIGHT_P);
    pattern_->GetFocusHub()->currentFocus_ = true;
    contentHeight = CONTENT_HEIGHT_SMALL_P;
    TextAreaAlgorithmAccessor::CallStyledPlaceHolderConstraintWithMinLines(
        algorithm, AceType::RawPtr(layoutWrapper_), pattern_, contentHeight);
    EXPECT_EQ(contentHeight, PREFERRED_HEIGHT_P * MIN_LINES_P);
}

/**
 * @tc.name: MeasureDirectBattery008
 * @tc.desc: Measure polarity: content geometry, styled placeholder, counter decorator, inline focus, voice area
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, MeasureDirectBattery008, TestSize.Level1)
{
    auto sizeNoContent = MeasureFrameSize(false);
    auto sizeWithContent = MeasureFrameSize(true);
    EXPECT_GT(sizeWithContent.Height(), sizeNoContent.Height());
    EXPECT_GT(MeasureStyledPlaceholderSize().Height(), 0.0f);
    EXPECT_GT(MeasureCounterSize().Height(), sizeWithContent.Height());
    MeasureInlineFocused();
    // finalWidth is int-truncated in both branches: on the SAME wrapper the focus toggle
    // changes the width by exactly PARAGRAPH_SAVE_BOUNDARY (voice area is null there)
    EXPECT_FLOAT_EQ(MeasureInlineRefocusWidthDiff(), PARAGRAPH_SAVE_BOUNDARY_P);
    EXPECT_GT(MeasureVoiceSize().Width(), sizeWithContent.Width());
}


/**
 * @tc.name: ConstraintHeightDirectBattery009
 * @tc.desc: ConstraintHeight polarity: voice area min height, API version guard, layout rect guard
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, ConstraintHeightDirectBattery009, TestSize.Level1)
{
    // no voice area: 262 first-false side.
    // Production prerequisite: the parent measure seeds layoutConstraint_ before Measure/ConstraintHeight;
    // seed it here so the API<10 Constrain branch clamps into a real range instead of an empty optional
    SetupTextArea(DEFAULT_TEXT);
    layoutProperty_->UpdateLayoutConstraint(CreateContentConstraintP());
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    OptionalSizeF frameSizePlain;
    frameSizePlain.SetWidth(CONTENT_WIDTH_P);
    frameSizePlain.SetHeight(CONTENT_HEIGHT_P);
    algorithm->ConstraintHeight(AceType::RawPtr(layoutWrapper_), frameSizePlain, CONTENT_HEIGHT_P);
    EXPECT_TRUE(frameSizePlain.Height().has_value());
    EXPECT_GE(frameSizePlain.Height().value(), CONTENT_HEIGHT_P);

    // API version below ten: constrain branch
    MockPipelineContext::GetCurrent()->SetMinPlatformVersion(9);
    OptionalSizeF frameSizeLowApi;
    frameSizeLowApi.SetWidth(CONTENT_WIDTH_P);
    frameSizeLowApi.SetHeight(CONTENT_HEIGHT_P);
    algorithm->ConstraintHeight(AceType::RawPtr(layoutWrapper_), frameSizeLowApi, CONTENT_HEIGHT_P);
    MockPipelineContext::GetCurrent()->SetMinPlatformVersion(MIN_PLATFORM_VERSION);
    EXPECT_TRUE(frameSizeLowApi.Height().has_value());
    EXPECT_GE(frameSizeLowApi.Height().value(), CONTENT_HEIGHT_P);

    // layout rect set: 272 false side skips calc layout constraint update
    layoutProperty_->SetLayoutRect(RectF(0.0f, 0.0f, CONTENT_WIDTH_P, CONTENT_HEIGHT_P));
    OptionalSizeF frameSizeWithRect;
    frameSizeWithRect.SetWidth(CONTENT_WIDTH_P);
    frameSizeWithRect.SetHeight(CONTENT_HEIGHT_P);
    algorithm->ConstraintHeight(AceType::RawPtr(layoutWrapper_), frameSizeWithRect, CONTENT_HEIGHT_P);
    EXPECT_TRUE(frameSizeWithRect.Height().has_value());
    EXPECT_GE(frameSizeWithRect.Height().value(), CONTENT_HEIGHT_P);

}

/**
 * @tc.name: ConstraintHeightVoiceAreaBattery013
 * @tc.desc: ConstraintHeight voice-area polarity: area present lifts frame height to voice min height
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, ConstraintHeightVoiceAreaBattery013, TestSize.Level1)
{
    // voice area with frame height: 262 both-true side lifts frame height to voice min height
    SetupTextArea(DEFAULT_TEXT);
    layoutProperty_->UpdateIsShowVoiceButton(true);
    pattern_->ProcessVoiceButton();
    ASSERT_NE(pattern_->GetVoiceResponseArea(), nullptr);
    auto voiceFrameNode = pattern_->GetVoiceResponseArea()->GetFrameNode();
    ASSERT_NE(voiceFrameNode, nullptr);
    voiceFrameNode->GetGeometryNode()->SetFrameSize(SizeF(VOICE_FRAME_WIDTH_P, VOICE_FRAME_HEIGHT_P));
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    OptionalSizeF frameSizeVoice;
    frameSizeVoice.SetWidth(CONTENT_WIDTH_P);
    frameSizeVoice.SetHeight(CONTENT_HEIGHT_P);
    algorithm->ConstraintHeight(AceType::RawPtr(layoutWrapper_), frameSizeVoice, CONTENT_HEIGHT_P);
    EXPECT_TRUE(frameSizeVoice.Height().has_value());
    EXPECT_GE(frameSizeVoice.Height().value(), VOICE_FRAME_HEIGHT_P);
}

/**
 * @tc.name: LayoutCounterVoiceButtonBattery010
 * @tc.desc: LayoutCounterAndVoiceButton voice-area polarity: area present and area absent under voice button mode
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, LayoutCounterVoiceButtonBattery010, TestSize.Level1)
{
    // voice button mode with response area: layout area branch
    SetupTextArea(DEFAULT_TEXT);
    layoutProperty_->UpdateIsShowVoiceButton(true);
    pattern_->ProcessVoiceButton();
    ASSERT_NE(pattern_->GetVoiceResponseArea(), nullptr);
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::CallLayoutCounterAndVoiceButton(algorithm, AceType::RawPtr(layoutWrapper_));
    EXPECT_NE(pattern_->GetVoiceResponseArea(), nullptr);

    // voice button mode without response area: area branch skipped.
    // The reused frame keeps voiceResponseArea_ created by the previous sub-case, clear it
    // via protected-member write (suite prescription) to reach the null-area polarity
    SetupTextArea(DEFAULT_TEXT);
    layoutProperty_->UpdateIsShowVoiceButton(true);
    pattern_->voiceResponseArea_ = nullptr;
    ASSERT_EQ(pattern_->GetVoiceResponseArea(), nullptr);
    CreateWrapper();
    algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::CallLayoutCounterAndVoiceButton(algorithm, AceType::RawPtr(layoutWrapper_));
    EXPECT_EQ(pattern_->GetVoiceResponseArea(), nullptr);
}

/**
 * @tc.name: CreateParagraphExBattery011
 * @tc.desc: CreateParagraphEx polarity: drag-contents path, placeholder and inline guards, null pattern guard
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, CreateParagraphExBattery011, TestSize.Level1)
{
    TextStyle textStyle;
    auto constraint = CreateContentConstraintP();
    std::u16string content = StringUtils::Str8ToStr16(DEFAULT_TEXT);

    // not dragging: 371 first-false side, single content paragraph is created
    SetupTextArea(DEFAULT_TEXT);
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto resultNormal = TextAreaAlgorithmAccessor::CallCreateParagraphEx(
        algorithm, textStyle, content, constraint, AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultNormal);
    EXPECT_NE(TextAreaAlgorithmAccessor::GetParagraph(algorithm), nullptr);

    // dragging with placeholder shown: 371 second-false side, single content paragraph is created
    SetupTextArea(DEFAULT_TEXT);
    CreateWrapper();
    algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    TextAreaAlgorithmAccessor::SetShowPlaceHolder(algorithm, true);
    pattern_->dragStatus_ = DragStatus::DRAGGING;
    auto resultDraggingPlaceholder = TextAreaAlgorithmAccessor::CallCreateParagraphEx(
        algorithm, textStyle, content, constraint, AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultDraggingPlaceholder);

    // dragging without placeholder on inline node: 371 third-false side
    SetupTextArea(DEFAULT_TEXT, "", [](TextFieldModelNG& model) { model.SetInputStyle(InputStyle::INLINE); });
    CreateWrapper();
    algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    pattern_->dragStatus_ = DragStatus::DRAGGING;
    auto resultDraggingInline = TextAreaAlgorithmAccessor::CallCreateParagraphEx(
        algorithm, textStyle, content, constraint, AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultDraggingInline);

}

/**
 * @tc.name: CreateParagraphExDragGuardBattery014
 * @tc.desc: CreateParagraphEx drag-contents path and null-pattern guard polarity
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, CreateParagraphExDragGuardBattery014, TestSize.Level1)
{
    TextStyle textStyle;
    auto constraint = CreateContentConstraintP();
    std::u16string content = StringUtils::Str8ToStr16(DEFAULT_TEXT);
    // dragging without placeholder on non-inline node: drag contents path
    SetupTextArea(DEFAULT_TEXT);
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    pattern_->dragStatus_ = DragStatus::DRAGGING;
    pattern_->dragContents_ = { u"aaa", u"bbb" };
    auto resultDraggingContents = TextAreaAlgorithmAccessor::CallCreateParagraphEx(
        algorithm, textStyle, content, constraint, AceType::RawPtr(layoutWrapper_));
    EXPECT_TRUE(resultDraggingContents);
    EXPECT_NE(TextAreaAlgorithmAccessor::GetParagraph(algorithm), nullptr);

    // wrapper hosted by styled placeholder child node: null pattern guard returns false
    SetupTextArea("", "placeholder");
    RefPtr<SpanString> spanString = AceType::MakeRefPtr<SpanString>(u"styled placeholder");
    pattern_->SetPlaceholderStyledString(spanString);
    CreateWrapper();
    algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto placeholderResponseArea = pattern_->GetPlaceholderResponseArea();
    ASSERT_NE(placeholderResponseArea, nullptr);
    auto placeholderFrameNode = placeholderResponseArea->GetFrameNode();
    ASSERT_NE(placeholderFrameNode, nullptr);
    auto placeholderWrapper = placeholderFrameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(placeholderWrapper, nullptr);
    auto resultNullPattern = TextAreaAlgorithmAccessor::CallCreateParagraphEx(
        algorithm, textStyle, content, constraint, AceType::RawPtr(placeholderWrapper));
    EXPECT_FALSE(resultNullPattern);
}

/**
 * @tc.name: CalcMinLinesBattery012
 * @tc.desc: CalcMeasureContentWithMinLines polarity: size/property guards, paragraph height, min-lines floor
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, CalcMinLinesBattery012, TestSize.Level1)
{
    auto constraint = CreateContentConstraintP({ .minHeight = MIN_HEIGHT_CLAMP_P, .maxHeight = MAX_HEIGHT_CLAMP_P });

    // size without value: early return keeps size empty
    SetupTextArea(DEFAULT_TEXT, "placeholder", [](TextFieldModelNG& model) { model.SetMinLines(MIN_LINES_SMALL_P); });
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    // CalcMeasureContentWithMinLines reads the wrapper property: TextFieldLayoutProperty::Clone
    // does not copy propMinLines_, arm the min-lines guard on the cloned wrapper property directly
    auto wrapperLayoutProperty = AceType::DynamicCast<TextFieldLayoutProperty>(layoutWrapper_->GetLayoutProperty());
    ASSERT_NE(wrapperLayoutProperty, nullptr);
    wrapperLayoutProperty->UpdateMinLines(MIN_LINES_SMALL_P);
    std::optional<SizeF> sizeEmpty;
    CallMinLinesMeasure(algorithm, constraint, PARAGRAPH_HEIGHT_P, sizeEmpty);
    EXPECT_FALSE(sizeEmpty.has_value());

    // min lines floor exceeds current height: height is lifted
    std::optional<SizeF> sizeSmall = SizeF(CONTENT_WIDTH_P, SIZE_HEIGHT_SMALL_P);
    CallMinLinesMeasure(algorithm, constraint, PARAGRAPH_HEIGHT_P, sizeSmall);
    EXPECT_TRUE(sizeSmall.has_value());
    EXPECT_EQ(sizeSmall->Height(), SIZE_HEIGHT_LARGE_P);

    // paragraph height not greater than zero: early return keeps height
    std::optional<SizeF> sizeZeroHeight = SizeF(CONTENT_WIDTH_P, SIZE_HEIGHT_SMALL_P);
    CallMinLinesMeasure(algorithm, constraint, 0.0f, sizeZeroHeight);
    EXPECT_EQ(sizeZeroHeight->Height(), SIZE_HEIGHT_SMALL_P);

    // min lines floor not greater than current height: height is kept
    std::optional<SizeF> sizeLarge = SizeF(CONTENT_WIDTH_P, SIZE_HEIGHT_SMALL_P);
    CallMinLinesMeasure(algorithm, constraint, PARAGRAPH_HEIGHT_SMALL_P, sizeLarge);
    EXPECT_EQ(sizeLarge->Height(), SIZE_HEIGHT_SMALL_P);

}

/**
 * @tc.name: CalcMinLinesGuardBattery015
 * @tc.desc: CalcMeasureContentWithMinLines guard polarity: zero min lines, missing property, plain property
 * @tc.type: FUNC
 */
HWTEST_F(TextAreaLayoutAlgorithmBatteryTest, CalcMinLinesGuardBattery015, TestSize.Level1)
{
    auto constraint = CreateContentConstraintP({ .minHeight = MIN_HEIGHT_CLAMP_P, .maxHeight = MAX_HEIGHT_CLAMP_P });
    // min lines below one: guard returns early
    SetupTextArea(DEFAULT_TEXT, "placeholder", [](TextFieldModelNG& model) { model.SetMinLines(0); });
    CreateWrapper();
    auto algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    // Same clone gap as above: arm HasMinLines on the clone so the value guard (>= 1),
    // not a dropped property, is the reason for the early return
    auto wrapperLayoutProperty = AceType::DynamicCast<TextFieldLayoutProperty>(layoutWrapper_->GetLayoutProperty());
    ASSERT_NE(wrapperLayoutProperty, nullptr);
    wrapperLayoutProperty->UpdateMinLines(0);
    std::optional<SizeF> sizeZeroMinLines = SizeF(CONTENT_WIDTH_P, SIZE_HEIGHT_SMALL_P);
    CallMinLinesMeasure(algorithm, constraint, PARAGRAPH_HEIGHT_P, sizeZeroMinLines);
    EXPECT_EQ(sizeZeroMinLines->Height(), SIZE_HEIGHT_SMALL_P);

    // no min lines property: guard returns early
    SetupTextArea(DEFAULT_TEXT);
    CreateWrapper();
    algorithm = GetTextAreaAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    std::optional<SizeF> sizeNoMinLines = SizeF(CONTENT_WIDTH_P, SIZE_HEIGHT_SMALL_P);
    CallMinLinesMeasure(algorithm, constraint, PARAGRAPH_HEIGHT_P, sizeNoMinLines);
    EXPECT_EQ(sizeNoMinLines->Height(), SIZE_HEIGHT_SMALL_P);

    // wrapper with plain layout property: null text field layout property guard returns early
    LayoutWrapperNode plainWrapper(
        frameNode_, AceType::MakeRefPtr<GeometryNode>(), AceType::MakeRefPtr<LayoutProperty>());
    std::optional<SizeF> sizePlainProperty = SizeF(CONTENT_WIDTH_P, SIZE_HEIGHT_SMALL_P);
    TextAreaAlgorithmAccessor::CallCalcMeasureContentWithMinLines(
        algorithm, sizePlainProperty, &plainWrapper, constraint);
    EXPECT_EQ(sizePlainProperty->Height(), SIZE_HEIGHT_SMALL_P);
}
} // namespace OHOS::Ace::NG
