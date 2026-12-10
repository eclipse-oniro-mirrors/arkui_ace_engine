/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "text_drag_test_ng.h"

#include "gmock/gmock.h"

#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/text_drag/text_drag_base.h"
#define private public
#include "core/components_ng/pattern/text_drag/text_drag_overlay_modifier.h"
#undef private
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/memory/ace_type.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/pattern/container_modal/container_modal_pattern.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/text_drag/text_drag_pattern.h"
#include "core/components_ng/render/canvas_image.h"
#include "core/components_ng/render/drawing_forward.h"
// ==== t2-round1-includes BEGIN ====
#include "base/utils/system_properties.h"
#include "core/common/ace_application_info.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "test/mock/frameworks/core/common/mock_container.h"
// ==== t2-round1-includes END ====

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
const std::u16string TEXT_CONTENT1 = u"hello";
const std::u16string TEXT_CONTENT2 = u"Winter is a beautiful season\n, especial when it snow.";
constexpr float TEXT_NODE_WIDTH = 200.f;
constexpr float TEXT_NODE_HEIGHT = 100.f;
constexpr Color FRONT_COLOR = Color(0xff0000ff);
constexpr Color BG_COLOR = Color(0xffc0c0c0);
const Dimension LINE_HEIGHT_VALUE = Dimension(30.0, DimensionUnit::PX);
const Dimension FONT_SIZE_VALUE = Dimension(30.0, DimensionUnit::PX);
const Dimension BORDER_WIDTH_VALUE = Dimension(1.0, DimensionUnit::PX);
constexpr float EXPECT_MOCK_HEIGHT = 50.f;
constexpr float EXPECT_MOCK_LONGEST_LINE = 460.f;
constexpr float EXPECT_MOCK_MAX_TEXT_WIDTH = 460.f;
constexpr float EXPECT_MOCK_LINE_COUNT = 1;
constexpr float EXPECT_MOCK_TEXT_WIDTH  = 120.f;
constexpr int32_t PARAGRAPHSIZE_START = -1;
constexpr int32_t PARAGRAPHSIZE_END = 1000;
const RectF DEFAULT_TEXT_CONTENT_RECTF(80.f, 80.f, 100.f, 200.f);
} // namespace

class MockCanvas : public RSCanvas {
public:
    MOCK_METHOD0(Restore, void());
    MOCK_METHOD0(Save, void());
};

void TextDragTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto textTheme = AceType::MakeRefPtr<TextTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(textTheme));
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
}

void TextDragTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockParagraph::TearDown();
}

void TextDragTestNg::SetUp()
{
    paragraph_  = MockParagraph::GetOrCreateMockParagraph();
}

void TextDragTestNg::TearDown()
{
    frameNode_ = nullptr;
    pattern_ = nullptr;
    paragraph_ = nullptr;
    dragNode_ = nullptr;
    dragPattern_ = nullptr;
}

void TextDragTestNg::CreateTextWithDragNode(const std::u16string& textContent, const TextProperty& textProperty)
{
    ViewAbstract::SetWidth(CalcLength(TEXT_NODE_WIDTH));
    ViewAbstract::SetHeight(CalcLength(TEXT_NODE_HEIGHT));
    ViewAbstract::SetForegroundColor(FRONT_COLOR);
    ViewAbstract::SetBackgroundColor(BG_COLOR);
    ViewAbstract::SetBorderWidth(BORDER_WIDTH_VALUE);
    TextModelNG textModel;
    textModel.Create(textContent);
    SetTextProperty(textModel, textProperty);
    GetInstance();
}

void TextDragTestNg::SetTextProperty(TextModelNG& textModel, const TextProperty& textProperty)
{
    if (textProperty.fontSizeValue.has_value()) {
        textModel.SetFontSize(textProperty.fontSizeValue.value());
    }
    if (textProperty.textColorValue.has_value()) {
        textModel.SetTextColor(textProperty.textColorValue.value());
    }
    if (textProperty.italicFontStyleValue.has_value()) {
        textModel.SetItalicFontStyle(textProperty.italicFontStyleValue.value());
    }
    if (textProperty.fontWeightValue.has_value()) {
        textModel.SetFontWeight(textProperty.fontWeightValue.value());
    }
    if (textProperty.fontFamilyValue.has_value()) {
        textModel.SetFontFamily(textProperty.fontFamilyValue.value());
    }
    if (textProperty.textAlignValue.has_value()) {
        textModel.SetTextAlign(textProperty.textAlignValue.value());
    }
    if (textProperty.textOverflowValue.has_value()) {
        textModel.SetTextOverflow(textProperty.textOverflowValue.value());
    }
    if (textProperty.maxLinesValue.has_value()) {
        textModel.SetMaxLines(textProperty.maxLinesValue.value());
    }
    if (textProperty.lineHeightValue.has_value()) {
        textModel.SetLineHeight(textProperty.lineHeightValue.value());
    }
    if (textProperty.textDecorationValue.has_value()) {
        textModel.SetTextDecoration(textProperty.textDecorationValue.value());
    }
    if (textProperty.textDecorationColorValue.has_value()) {
        textModel.SetTextDecorationColor(textProperty.textDecorationColorValue.value());
    }
    if (textProperty.baselineOffsetValue.has_value()) {
        textModel.SetBaselineOffset(textProperty.baselineOffsetValue.value());
    }
    if (textProperty.textIndent.has_value()) {
        textModel.SetTextIndent(textProperty.textIndent.value());
    }
    if (textProperty.wordBreak.has_value()) {
        textModel.SetWordBreak(textProperty.wordBreak.value());
    }
    if (textProperty.textSelectionValue.has_value()) {
        textModel.SetTextSelection(textProperty.textSelectionValue.value().first,
            textProperty.textSelectionValue.value().second);
    }
}

void TextDragTestNg::GetInstance()
{
    frameNode_ = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    pattern_ = frameNode_->GetPattern<TextPattern>();
    std::vector<ParagraphManager::ParagraphInfo> paragraphInfo;
    ParagraphManager::ParagraphInfo pInfo = {
        .paragraph = paragraph_, .start = PARAGRAPHSIZE_START, .end = PARAGRAPHSIZE_END
    };
    paragraphInfo.emplace_back(pInfo);
    pattern_->pManager_->SetParagraphs(paragraphInfo);
    // set textPattern content rect default value.
    pattern_->contentRect_ = DEFAULT_TEXT_CONTENT_RECTF;
    dragNode_ = TextDragPattern::CreateDragNode(frameNode_);
    pattern_->dragNode_ = dragNode_;
    dragPattern_ = dragNode_->GetPattern<TextDragPattern>();
    dragContext_ = dragNode_->GetRenderContext();
    FlushUITasks(frameNode_);
}

void TextDragTestNg::SetMockParagraphExpectCallParas(MockParagraphExpectCallParas params)
{
    EXPECT_CALL(*paragraph_, PushStyle(_)).Times(AnyNumber());
    EXPECT_CALL(*paragraph_, AddText(_)).Times(AnyNumber());
    EXPECT_CALL(*paragraph_, PopStyle()).Times(AnyNumber());
    EXPECT_CALL(*paragraph_, Build()).Times(AnyNumber());
    EXPECT_CALL(*paragraph_, Layout(_)).Times(AnyNumber());
    EXPECT_CALL(*paragraph_, GetAlphabeticBaseline()).WillRepeatedly(Return(0.f));
    if (params.heightValue.has_value()) {
        EXPECT_CALL(*paragraph_, GetHeight()).WillRepeatedly(Return(params.heightValue.value()));
    }
    if (params.longestLineValue.has_value()) {
        EXPECT_CALL(*paragraph_, GetLongestLine()).WillRepeatedly(Return(params.longestLineValue.value()));
    }
    if (params.maxWidthValue.has_value()) {
        EXPECT_CALL(*paragraph_, GetMaxWidth()).WillRepeatedly(Return(params.maxWidthValue.value()));
    }
    if (params.lineCountValue.has_value()) {
        EXPECT_CALL(*paragraph_, GetLineCount()).WillRepeatedly(Return(params.lineCountValue.value()));
    }
    if (params.textWidthValue.has_value()) {
        EXPECT_CALL(*paragraph_, GetTextWidth()).WillRepeatedly(Return(params.textWidthValue.value()));
    }
}

/**
 * @tc.name: TextDragCreateNodeTestNg001
 * @tc.desc: Test TextDragPattern::CreateDragNode.
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragCreateNodeTestNg001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. init Text with dragNode, EXPECT_CALL mockparagraph GetRectsForRange
     *     return empty selected text range vector.
     * @tc.expected: call CreatDragNode and test dragNode property.
     */
    MockParagraphExpectCallParas params = {
        .heightValue = std::make_optional(EXPECT_MOCK_HEIGHT),
        .longestLineValue = std::make_optional(EXPECT_MOCK_LONGEST_LINE),
        .maxWidthValue = std::make_optional(EXPECT_MOCK_MAX_TEXT_WIDTH),
        .lineCountValue = std::make_optional(EXPECT_MOCK_LINE_COUNT),
        .textWidthValue = std::make_optional(EXPECT_MOCK_TEXT_WIDTH),
    };
    SetMockParagraphExpectCallParas(params);
    std::vector<RectF> rects; // return null select range
    EXPECT_CALL(*paragraph_, GetRectsForRange(_, _, _)).WillRepeatedly(SetArgReferee<2>(rects));
    const TextProperty textProperty = {
        .fontSizeValue = std::make_optional(FONT_SIZE_VALUE),
        .textAlignValue = std::make_optional(TextAlign::START),
        .maxLinesValue = std::make_optional(1),
        .lineHeightValue = std::make_optional(LINE_HEIGHT_VALUE),
    };

    /**
     * @tc.steps: step2. construct context and call onDraw().
     * @tc.expected: call C and result is expected.
     */
    CreateTextWithDragNode(TEXT_CONTENT1, textProperty);
    EXPECT_EQ(dragPattern_->GetContentOffset(),  OffsetF(0.f, 0.f));
    EXPECT_EQ(dragPattern_->GetTextRect(),  RectF(0.f, 0.f, 0.f, 0.f));
}

/**
 * @tc.name: TextDragCreateNodeTestNg002
 * @tc.desc: Test CreateDragNode properties with one-line-selected.
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragCreateNodeTestNg002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init Text with dragNode, EXPECT_CALL mockparagraph GetRectsForRange
     *     return one-line-seleced rect.
     * @tc.expected: call CreatDragNode success.
     */
    MockParagraphExpectCallParas params = {
        .heightValue = std::make_optional(EXPECT_MOCK_HEIGHT),
        .longestLineValue = std::make_optional(EXPECT_MOCK_LONGEST_LINE),
        .maxWidthValue = std::make_optional(EXPECT_MOCK_MAX_TEXT_WIDTH),
        .lineCountValue = std::make_optional(EXPECT_MOCK_LINE_COUNT),
        .textWidthValue = std::make_optional(EXPECT_MOCK_TEXT_WIDTH),
    };
    SetMockParagraphExpectCallParas(params);
    std::vector<RectF> rects { RectF(40, 40, 60, 80) };
    EXPECT_CALL(*paragraph_, GetRectsForRange(_, _, _)).WillRepeatedly(SetArgReferee<2>(rects));
    const TextProperty textProperty = {
        .fontSizeValue = std::make_optional(FONT_SIZE_VALUE),
        .textAlignValue = std::make_optional(TextAlign::START),
        .maxLinesValue = std::make_optional(1),
        .lineHeightValue = std::make_optional(LINE_HEIGHT_VALUE),
    };
    CreateTextWithDragNode(TEXT_CONTENT1, textProperty);

    /**
     * @tc.steps: step2. construct drageNode.
     * @tc.expected: dragNode lastLineHeight, textRect as expected
     */
    EXPECT_EQ(dragPattern_->GetContentOffset(),  OffsetF(32.f, 32.f));
    EXPECT_EQ(dragPattern_->GetTextRect(),  RectF(-32.f, -32.f, 60.f, 80.f));
}

/**
 * @tc.name: TextDragCreateNodeTestNg003
 * @tc.desc: Test CreateDragNode with multi-lines-selected.
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragCreateNodeTestNg003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init Text with dragNode.
     * @tc.expected: call CreatDragNode, EXPECT_CALL mockparagraph GetRectsForRange
     *     return multi-lines-selected rect.
     */
    MockParagraphExpectCallParas params = {
        .heightValue = std::make_optional(EXPECT_MOCK_HEIGHT),
        .longestLineValue = std::make_optional(EXPECT_MOCK_LONGEST_LINE),
        .maxWidthValue = std::make_optional(EXPECT_MOCK_MAX_TEXT_WIDTH),
        .lineCountValue = std::make_optional(EXPECT_MOCK_LINE_COUNT + 2), // 2: multi-lines
        .textWidthValue = std::make_optional(EXPECT_MOCK_TEXT_WIDTH),
    };
    SystemProperties::SetDevicePhysicalHeight(2000);
    SetMockParagraphExpectCallParas(params);
    std::vector<RectF> rects { RectF(40, 40, 60, 60), RectF(100, 100, 60, 100)};
    EXPECT_CALL(*paragraph_, GetRectsForRange(_, _, _)).WillRepeatedly(SetArgReferee<2>(rects));
    const TextProperty textProperty = {
        .fontSizeValue = std::make_optional(FONT_SIZE_VALUE),
        .textAlignValue = std::make_optional(TextAlign::START),
        .maxLinesValue = std::make_optional(10),
        .lineHeightValue = std::make_optional(LINE_HEIGHT_VALUE),
        .textSelectionValue = std::make_optional(std::make_pair(0, TEXT_CONTENT2.size())),
    };
    CreateTextWithDragNode(TEXT_CONTENT2, textProperty);

    /**
     * @tc.steps: step1. construct dragNode.
     * @tc.expected: lastLineHeight/textRect/contentoffset as expected.
     */
    EXPECT_EQ(dragPattern_->GetContentOffset(),  OffsetF(-8.f, 32.f));
    EXPECT_EQ(dragPattern_->GetTextRect(),  RectF(8.f, -32.f, 160.f, 160.f));
}

/**
 * @tc.name: TextDragTestNg004
 * @tc.desc: Test TextDragPattern::CreateDragNode.
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragTestNg004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init Text with dragNode.
     * @tc.expected: call CreatDragNode and flush.
     */
    MockParagraphExpectCallParas params = {
        .heightValue = std::make_optional(EXPECT_MOCK_HEIGHT),
        .longestLineValue = std::make_optional(EXPECT_MOCK_LONGEST_LINE),
        .maxWidthValue = std::make_optional(EXPECT_MOCK_MAX_TEXT_WIDTH),
        .lineCountValue = std::make_optional(EXPECT_MOCK_LINE_COUNT), // 2: multi-lines
        .textWidthValue = std::make_optional(EXPECT_MOCK_TEXT_WIDTH),
    };
    SetMockParagraphExpectCallParas(params);
    std::vector<RectF> rects { RectF(80, 40, 20, 60) };
    EXPECT_CALL(*paragraph_, GetRectsForRange(_, _, _)).WillRepeatedly(SetArgReferee<2>(rects));
    const TextProperty textProperty = {
        .fontSizeValue = std::make_optional(FONT_SIZE_VALUE),
        .textAlignValue = std::make_optional(TextAlign::START),
        .maxLinesValue = std::make_optional(10),
        .lineHeightValue = std::make_optional(LINE_HEIGHT_VALUE),
        .textSelectionValue = std::make_optional(std::make_pair(0, TEXT_CONTENT2.size())),
    };
    CreateTextWithDragNode(TEXT_CONTENT2, textProperty);

    /**
     * @tc.steps: step2. construct context and call onDraw().
     * @tc.expected: expect frame width & height
     */
    EXPECT_EQ(dragPattern_->GetFrameWidth(), 64.f);
    EXPECT_EQ(dragPattern_->GetFrameHeight(), 76.f);
}

/**
 * @tc.name: TextDragOverlayModifierPaintShadow001
 * @tc.desc: test PaintShadow
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragOverlayModifierPaintShadow001, TestSize.Level1)
{
    std::shared_ptr<OHOS::Ace::NG::Pattern> pattern = std::make_shared<OHOS::Ace::NG::Pattern>();
    RefPtr<OHOS::Ace::NG::Pattern> refPattern(pattern.get(), false);
    WeakPtr<OHOS::Ace::NG::Pattern> weakPattern(refPattern);
    TextDragOverlayModifier modifier(weakPattern);
    RSPath path;
    MockCanvas mockCanvas;
    Shadow shadow;
    modifier.type_ = DragAnimType::DEFAULT;
    EXPECT_CALL(mockCanvas, Restore()).Times(0);
    modifier.PaintShadow(path, shadow, mockCanvas);
}

/**
 * @tc.name: TextDragOverlayModifierPaintShadow002
 * @tc.desc: test PaintShadow
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragOverlayModifierPaintShadow002, TestSize.Level1)
{
    std::shared_ptr<OHOS::Ace::NG::Pattern> pattern = std::make_shared<OHOS::Ace::NG::Pattern>();
    RefPtr<OHOS::Ace::NG::Pattern> refPattern(pattern.get(), false);
    WeakPtr<OHOS::Ace::NG::Pattern> weakPattern(refPattern);
    TextDragOverlayModifier modifier(weakPattern);
    RSPath path;
    MockCanvas mockCanvas;
    Shadow shadow;
    modifier.type_ = DragAnimType::FLOATING;
    EXPECT_CALL(mockCanvas, Restore()).Times(1);
    modifier.PaintShadow(path, shadow, mockCanvas);
}

/**
 * @tc.name: TextDragOverlayModifierPaintBackground001
 * @tc.desc: test PaintBackground
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragOverlayModifierPaintBackground001, TestSize.Level1)
{
    auto textDragPattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> pattern(textDragPattern);
    TextDragOverlayModifier modifier(pattern);
    RSPath path;
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(0);
    modifier.PaintBackground(path, mockCanvas, textDragPattern);
}

/**
 * @tc.name: TextDragOverlayModifierPaintBackground002
 * @tc.desc: test PaintBackground
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragOverlayModifierPaintBackground002, TestSize.Level1)
{
    auto textDragPattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> pattern(textDragPattern);
    TextDragOverlayModifier modifier(pattern);
    RSPath path;
    MockCanvas mockCanvas;
    modifier.type_ = DragAnimType::FLOATING_CANCEL;
    EXPECT_CALL(mockCanvas, Restore()).Times(2);
    EXPECT_CALL(mockCanvas, Save()).Times(1);
    modifier.PaintBackground(path, mockCanvas, textDragPattern);
}

/**
 * @tc.name: TextDragOverlayModifierPaintBackground003
 * @tc.desc: test PaintBackground
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragOverlayModifierPaintBackground003, TestSize.Level1)
{
    auto textDragPattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> pattern(textDragPattern);
    TextDragOverlayModifier modifier(pattern);
    RSPath path;
    MockCanvas mockCanvas;
    modifier.type_ = DragAnimType::FLOATING;
    EXPECT_CALL(mockCanvas, Restore()).Times(2);
    EXPECT_CALL(mockCanvas, Save()).Times(1);
    modifier.PaintBackground(path, mockCanvas, textDragPattern);
}

/**
 * @tc.name: TextDragPatternGenerateBackgroundPoints001
 * @tc.desc: test GenerateBackgroundPoints
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragPatternGenerateBackgroundPoints001, TestSize.Level1)
{
    TextDragPattern textDragPattern;
    RectF textRect = RectF(0.0f, 0.0f, 300.0f, 200.0f);
    TextDragData textDragData = TextDragData(textRect, 300.0f, 200.0f, 20.0f, 20.0f);
    textDragPattern.textDragData_ = textDragData;
    std::vector<TextPoint> points;
    TextPoint textPoint = TextPoint(5.0f, 10.0f);
    textDragPattern.textDragData_.textRect_ = textRect;
    SelectPositionInfo selectPositionInfo = SelectPositionInfo(60.0f, 10.0f, 295.0f, 150.0f);
    textDragPattern.textDragData_.selectPosition_ = selectPositionInfo;
    points.emplace_back(textPoint);
    textDragPattern.textDragData_.oneLineSelected_ = true;
    textDragPattern.GenerateBackgroundPoints(points, 5.0f, true);
    EXPECT_EQ(points[3].x, 300);
    EXPECT_EQ(points[3].y, 175);
    EXPECT_EQ(points[4].x, 55);
    EXPECT_EQ(points[4].y, 175);
}

/**
 * @tc.name: TextDragPatternGenerateBackgroundPoints002
 * @tc.desc: test GenerateBackgroundPoints
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragPatternGenerateBackgroundPoints002, TestSize.Level1)
{
    TextDragPattern textDragPattern;
    RectF textRect = RectF(0.0f, 0.0f, 300.0f, 200.0f);
    TextDragData textDragData = TextDragData(textRect, 300.0f, 200.0f, 20.0f, 20.0f);
    textDragPattern.textDragData_ = textDragData;
    std::vector<TextPoint> points;
    TextPoint textPoint = TextPoint(5.0f, 10.0f);
    textDragPattern.textDragData_.textRect_ = textRect;
    SelectPositionInfo selectPositionInfo = SelectPositionInfo(60.0f, 10.0f, 105.0f, 50.0f);
    textDragPattern.textDragData_.selectPosition_ = selectPositionInfo;
    points.emplace_back(textPoint);
    textDragPattern.textDragData_.oneLineSelected_ = true;
    textDragPattern.GenerateBackgroundPoints(points, 5.0f, false);
    EXPECT_EQ(points[3].x, 110);
    EXPECT_EQ(points[3].y, 75);
    EXPECT_EQ(points[4].x, 55);
    EXPECT_EQ(points[4].y, 75);
}

/**
 * @tc.name: TextDragPatternGenerateBackgroundPoints003
 * @tc.desc: test GenerateBackgroundPoints
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragPatternGenerateBackgroundPoints003, TestSize.Level1)
{
    TextDragPattern textDragPattern;
    RectF textRect = RectF(0.0f, 0.0f, 300.0f, 200.0f);
    TextDragData textDragData = TextDragData(textRect, 300.0f, 200.0f, 20.0f, 20.0f);
    textDragPattern.textDragData_ = textDragData;
    std::vector<TextPoint> points;
    TextPoint textPoint = TextPoint(5.0f, 10.0f);
    textDragPattern.textDragData_.textRect_ = textRect;
    SelectPositionInfo selectPositionInfo = SelectPositionInfo(60.0f, 10.0f, 295.0f, 150.0f);
    textDragPattern.textDragData_.selectPosition_ = selectPositionInfo;
    points.emplace_back(textPoint);
    textDragPattern.GenerateBackgroundPoints(points, 5.0f, true);
    EXPECT_EQ(points[1].x, 55);
    EXPECT_EQ(points[1].y, 5);
    EXPECT_EQ(points[2].x, 305);
    EXPECT_EQ(points[2].y, 5);
}

/**
 * @tc.name: TextDragPatternGenerateBackgroundPoints004
 * @tc.desc: test GenerateBackgroundPoints
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragPatternGenerateBackgroundPoints004, TestSize.Level1)
{
    TextDragPattern textDragPattern;
    RectF textRect = RectF(0.0f, 0.0f, 300.0f, 200.0f);
    TextDragData textDragData = TextDragData(textRect, 400.0f, 600.0f, 30.0f, 30.0f);
    textDragPattern.textDragData_ = textDragData;
    std::vector<TextPoint> points;
    TextPoint textPoint = TextPoint(5.0f, 10.0f);
    textDragPattern.textDragData_.textRect_ = textRect;
    SelectPositionInfo selectPositionInfo = SelectPositionInfo(50.0f, 50.0f, 150.0f, 110.0f);
    textDragPattern.textDragData_.selectPosition_ = selectPositionInfo;
    points.emplace_back(textPoint);
    textDragPattern.GenerateBackgroundPoints(points, 5.0f, true);
    EXPECT_EQ(points[1].x, 45);
    EXPECT_EQ(points[1].y, 45);
    EXPECT_EQ(points[4].x, 155);
    EXPECT_EQ(points[4].y, 115);
}

/**
 * @tc.name: TextDragPatternGenerateBackgroundPoints005
 * @tc.desc: test GenerateBackgroundPoints
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragPatternGenerateBackgroundPoints005, TestSize.Level1)
{
    TextDragPattern textDragPattern;
    RectF textRect = RectF(0.0f, 0.0f, 300.0f, 200.0f);
    TextDragData textDragData = TextDragData(textRect, 300.0f, 200.0f, 20.0f, 20.0f);
    textDragPattern.textDragData_ = textDragData;
    std::vector<TextPoint> points;
    TextPoint textPoint = TextPoint(5.0f, 10.0f);
    textDragPattern.textDragData_.textRect_ = textRect;
    SelectPositionInfo selectPositionInfo = SelectPositionInfo(10.0f, 10.0f, 295.0f, 150.0f);
    textDragPattern.textDragData_.selectPosition_ = selectPositionInfo;
    points.emplace_back(textPoint);
    textDragPattern.GenerateBackgroundPoints(points, 5.0f, true);
    EXPECT_EQ(points[0].x, -5);
    EXPECT_EQ(points[0].y, 5);
    EXPECT_EQ(points[2].x, 305);
    EXPECT_EQ(points[2].y, 5);
}

/**
 * @tc.name: TextDragPatternCalculateOverlayOffset001
 * @tc.desc: test CalculateOverlayOffset pattern not is ContainerModalPattern
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragPatternCalculateOverlayOffset001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create textDragPattern and rootNode, containerModalNode
     */
    TextDragPattern textDragPattern;
    auto dragNode =
        FrameNode::GetOrCreateFrameNode(V2::TEXTDRAG_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto rootNode = pipeline->rootNode_;
    ASSERT_NE(rootNode, nullptr);
    auto rootGeometryNode = rootNode->GetGeometryNode();
    ASSERT_NE(rootGeometryNode, nullptr);
    rootGeometryNode->SetFrameOffset(OffsetF(10.f, 10.f));

    /**
     * @tc.steps2: call CalculateOverlayOffset when pipeline->windowModal_ = WindowModal::NORMAL.
     * @tc.expected: offset is OffsetF(20.f, 20.f).
     */
    OffsetF offset(30.f, 30.f);
    textDragPattern.CalculateOverlayOffset(dragNode, offset, nullptr);
    EXPECT_EQ(offset, OffsetF(20.f, 20.f));

    /**
     * @tc.steps3: call CalculateOverlayOffset when pipeline->windowModal_ = WindowModal::CONTAINER_MODAL.
     * @tc.expected: containerModalPattern is nullptr, offset is OffsetF(10.f, 10.f).
     */
    pipeline->windowModal_ = WindowModal::CONTAINER_MODAL;
    textDragPattern.CalculateOverlayOffset(dragNode, offset, nullptr);
    EXPECT_EQ(offset, OffsetF(10.f, 10.f));
    pipeline->windowModal_ = WindowModal::NORMAL;
}

/**
 * @tc.name: TextDragPatternCalculateOverlayOffset002
 * @tc.desc: test CalculateOverlayOffset when pattern is ContainerModalPattern
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragPatternCalculateOverlayOffset002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create textDragPattern and rootNode
     */
    TextDragPattern textDragPattern;
    auto dragNode =
        FrameNode::GetOrCreateFrameNode(V2::TEXTDRAG_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    pipeline->windowModal_ = WindowModal::CONTAINER_MODAL;
    auto rootNode = pipeline->rootNode_;
    ASSERT_NE(rootNode, nullptr);
    auto rootGeometryNode = rootNode->GetGeometryNode();
    ASSERT_NE(rootGeometryNode, nullptr);
    rootGeometryNode->SetFrameOffset(OffsetF(10.f, 10.f));
    auto containerModalNode = FrameNode::CreateFrameNode(
        "ContainerModal", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ContainerModalPattern>());
    rootNode->AddChild(containerModalNode, 0);
    auto containerNodeGeometryNode = containerModalNode->GetGeometryNode();
    ASSERT_NE(containerNodeGeometryNode, nullptr);
    containerNodeGeometryNode->SetFrameOffset(OffsetF(20.f, 20.f));

    /**
     * @tc.steps2: call CalculateOverlayOffset when hostNode is nullptr.
     * @tc.expected: offset is OffsetF(20.f, 20.f).
     */
    OffsetF offset(30.f, 30.f);
    textDragPattern.CalculateOverlayOffset(dragNode, offset, nullptr);
    EXPECT_EQ(offset, OffsetF(20.f, 20.f));

    /**
     * @tc.steps3: call CalculateOverlayOffset when hostNode parent is toolbarItem.
     * @tc.expected: offset is OffsetF(0.f, 0.f).
     */
    auto hostNode =
        FrameNode::GetOrCreateFrameNode(V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    auto toolbarItem = FrameNode::GetOrCreateFrameNode(
        V2::TOOLBARITEM_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    toolbarItem->AddChild(hostNode);
    textDragPattern.CalculateOverlayOffset(dragNode, offset, hostNode);
    EXPECT_EQ(offset, OffsetF(0.f, 0.f));
    pipeline->windowModal_ = WindowModal::NORMAL;
    rootNode->RemoveChild(containerModalNode);
}

/**
 * @tc.name: TextDragPatternGetFirstBoxRect001
 * @tc.desc: Test TextDragPattern::GetFirstBoxRect with empty boxes
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, TextDragPatternGetFirstBoxRect001, TestSize.Level1)
{
    std::vector<RectF> boxes;
    RectF contentRect(0.0f, 0.0f, 100.0f, 200.0f);
    float textStartY = 0.0f;

    auto result = TextDragPattern::GetFirstBoxRect(boxes, contentRect, textStartY);

    EXPECT_TRUE(result.IsEmpty());
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetFirstBoxRect002
 * @tc.desc: Test TextDragPattern::GetFirstBoxRect with first box in visible area
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetFirstBoxRect002, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 30.0f),
        RectF(30.0f, 40.0f, 40.0f, 50.0f),
        RectF(50.0f, 60.0f, 60.0f, 70.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 200.0f);
    float textStartY = 0.0f;

    auto result = TextDragPattern::GetFirstBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[0]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetFirstBoxRect003
 * @tc.desc: Test TextDragPattern::GetFirstBoxRect with first box outside visible area
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetFirstBoxRect003, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 10.0f),  // Bottom = 20
        RectF(30.0f, 30.0f, 40.0f, 40.0f),  // Bottom = 70
        RectF(50.0f, 50.0f, 60.0f, 60.0f)   // Bottom = 110
    };
    RectF contentRect(0.0f, 25.0f, 100.0f, 200.0f);  // Top = 25
    float textStartY = 0.0f;

    auto result = TextDragPattern::GetFirstBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[1]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetFirstBoxRect004
 * @tc.desc: Test TextDragPattern::GetFirstBoxRect with textStartY offset
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetFirstBoxRect004, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 20.0f),
        RectF(30.0f, 30.0f, 40.0f, 40.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 200.0f);
    float textStartY = 10.0f;

    auto result = TextDragPattern::GetFirstBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[0]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetFirstBoxRect005
 * @tc.desc: Test TextDragPattern::GetFirstBoxRect with third box as first visible
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetFirstBoxRect005, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 10.0f),  // Bottom = 20
        RectF(30.0f, 20.0f, 40.0f, 10.0f),  // Bottom = 30
        RectF(50.0f, 30.0f, 60.0f, 40.0f)   // Bottom = 70
    };
    RectF contentRect(0.0f, 25.0f, 100.0f, 200.0f);  // Top = 25
    float textStartY = 0.0f;

    auto result = TextDragPattern::GetFirstBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[1]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetFirstBoxRect006
 * @tc.desc: Test TextDragPattern::GetFirstBoxRect with single box at exact boundary
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetFirstBoxRect006, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 30.0f)
    };
    RectF contentRect(0.0f, 30.0f, 100.0f, 200.0f);
    float textStartY = 0.0f;

    auto result = TextDragPattern::GetFirstBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[0]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetLastBoxRect001
 * @tc.desc: Test TextDragPattern::GetLastBoxRect with empty boxes
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetLastBoxRect001, TestSize.Level1)
{
    std::vector<RectF> boxes;
    RectF contentRect(0.0f, 0.0f, 100.0f, 200.0f);
    float textStartY = 0.0f;

    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, textStartY);

    EXPECT_TRUE(result.IsEmpty());
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetLastBoxRect002
 * @tc.desc: Test TextDragPattern::GetLastBoxRect with all boxes in visible area
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetLastBoxRect002, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 30.0f),
        RectF(30.0f, 40.0f, 40.0f, 50.0f),
        RectF(50.0f, 60.0f, 60.0f, 70.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 200.0f);
    float textStartY = 0.0f;
    SystemProperties::SetDevicePhysicalHeight(1000);

    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[2]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetLastBoxRect003
 * @tc.desc: Test TextDragPattern::GetLastBoxRect with box at contentRect bottom
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetLastBoxRect003, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 30.0f),  // Bottom = 40
        RectF(30.0f, 40.0f, 40.0f, 50.0f),  // Bottom = 90
        RectF(50.0f, 60.0f, 60.0f, 70.0f)   // Bottom = 130
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 70.0f);  // Bottom = 70
    float textStartY = 0.0f;
    SystemProperties::SetDevicePhysicalHeight(1000);

    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[1]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetLastBoxRect004
 * @tc.desc: Test TextDragPattern::GetLastBoxRect with box exceeding contentRect bottom
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetLastBoxRect004, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 30.0f),
        RectF(30.0f, 40.0f, 40.0f, 50.0f),
        RectF(50.0f, 60.0f, 60.0f, 80.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 70.0f);
    float textStartY = 0.0f;
    SystemProperties::SetDevicePhysicalHeight(1000);

    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[1]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetLastBoxRect005
 * @tc.desc: Test TextDragPattern::GetLastBoxRect with box exceeding device height
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetLastBoxRect005, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 30.0f),
        RectF(30.0f, 40.0f, 40.0f, 50.0f),
        RectF(50.0f, 60.0f, 60.0f, 95.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 100.0f);
    float textStartY = 0.0f;
    SystemProperties::SetDevicePhysicalHeight(90);

    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[1]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetLastBoxRect006
 * @tc.desc: Test TextDragPattern::GetLastBoxRect with single box
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetLastBoxRect006, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 30.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 200.0f);
    float textStartY = 0.0f;
    SystemProperties::SetDevicePhysicalHeight(1000);

    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[0]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetLastBoxRect007
 * @tc.desc: Test TextDragPattern::GetLastBoxRect with multiple boxes on same line
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetLastBoxRect007, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 20.0f),
        RectF(30.0f, 10.0f, 40.0f, 20.0f),
        RectF(50.0f, 10.0f, 60.0f, 20.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 200.0f);
    float textStartY = 0.0f;
    SystemProperties::SetDevicePhysicalHeight(1000);

    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[2]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetLastBoxRect008
 * @tc.desc: Test TextDragPattern::GetLastBoxRect with textStartY offset
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetLastBoxRect008, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 20.0f),
        RectF(30.0f, 30.0f, 40.0f, 40.0f),
        RectF(50.0f, 50.0f, 60.0f, 60.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 200.0f);
    float textStartY = 50.0f;
    SystemProperties::SetDevicePhysicalHeight(1000);

    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, textStartY);

    EXPECT_EQ(result, boxes[2]);
}

/**
 * @tc.name: TextDragPatternTextDragPattern::GetLastBoxRect009
 * @tc.desc: Test TextDragPattern::GetLastBoxRect with all boxes exceeding contentRect bottom
 * @tc.type: FUNC
 */
HWTEST_F(TextDragTestNg, GetLastBoxRect009, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 15.0f),
        RectF(30.0f, 20.0f, 40.0f, 25.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 10.0f);
    float textStartY = 0.0f;
    SystemProperties::SetDevicePhysicalHeight(1000);

    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, textStartY);

    EXPECT_TRUE(result.IsEmpty());
}

class TestTextOverlayTheme : public TextOverlayTheme {};

namespace {
constexpr int32_t T2_API_VERSION_BELOW_TWELVE = 11;
constexpr int32_t T2_API_VERSION_TWELVE = 12;
constexpr int32_t T2_NODE_ID_BASE = 92000;

void T2SetApiVersion(int32_t version)
{
    auto container = MockContainer::Current();
    if (container) {
        container->SetApiTargetVersion(version);
    }
    MockPipelineContext::GetCurrent()->SetMinPlatformVersion(version);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(version);
}

RefPtr<TextDragPattern> T2MakeAttachedDragPattern(int32_t nodeId)
{
    auto node = FrameNode::GetOrCreateFrameNode(V2::TEXTDRAG_ETS_TAG, nodeId,
        []() { return AceType::MakeRefPtr<TextDragPattern>(); });
    return node->GetPattern<TextDragPattern>();
}
} // namespace

/**
 * @tc.name: TextDragR1PaintMethodUpdateHandleInfo001
 * @tc.desc: Test UpdateHandleInfo with api version below 12, modifier uses theme handle color.
 * @tc.type: FUNC
 * @tc.target: text_drag_paint_method.cpp L42 if-true arm (GreatOrEqualTargetAPIVersion false)
 */
HWTEST_F(TextDragTestNg, TextDragR1PaintMethodUpdateHandleInfo001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    auto oldManager = pipeline->GetThemeManager();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto overlayTheme = AceType::MakeRefPtr<TestTextOverlayTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(overlayTheme));
    pipeline->SetThemeManager(themeManager);
    T2SetApiVersion(T2_API_VERSION_BELOW_TWELVE);

    auto pattern = T2MakeAttachedDragPattern(T2_NODE_ID_BASE + 1);
    TextDragData data(RectF(0.0f, 0.0f, 300.0f, 200.0f), 300.0f, 200.0f, 20.0f, 20.0f);
    data.selectPosition_ = SelectPositionInfo(10.0f, 10.0f, 100.0f, 50.0f);
    pattern->textDragData_ = data;
    TextDragInfo info;
    info.handleColor = Color(0xFF123456);
    info.firstHandle = RectF(0.0f, 0.0f, 8.0f, 20.0f);
    info.secondHandle = RectF(50.0f, 30.0f, 8.0f, 20.0f);
    pattern->UpdateHandleAnimationInfo(info);

    auto paintMethod = pattern->CreateNodePaintMethod();
    auto modifier = pattern->GetOverlayModifier();
    EXPECT_NE(paintMethod, nullptr);
    EXPECT_NE(modifier, nullptr);
    EXPECT_EQ(modifier->handleColor_->Get(), overlayTheme->GetHandleColor());
    EXPECT_EQ(modifier->innerHandleColor_->Get(), overlayTheme->GetHandleColorInner());

    pipeline->SetThemeManager(oldManager);
    T2SetApiVersion(T2_API_VERSION_TWELVE);
}

/**
 * @tc.name: TextDragR1ModifierPaintHandle001
 * @tc.desc: Test PaintHandle returns early when not animating.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L190 !isAnimating_ true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintHandle001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(0);
    modifier.SetAnimateFlag(false);
    modifier.PaintHandle(mockCanvas, RectF(0.0f, 0.0f, 20.0f, 40.0f), true, 0.0f, 0.0f);
    EXPECT_FALSE(modifier.IsAnimating());
}

/**
 * @tc.name: TextDragR1ModifierPaintHandle002
 * @tc.desc: Test PaintHandle returns early when type is DEFAULT while animating.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L190 type_==DEFAULT true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintHandle002, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(0);
    modifier.SetAnimateFlag(true);
    modifier.type_ = DragAnimType::DEFAULT;
    modifier.PaintHandle(mockCanvas, RectF(0.0f, 0.0f, 20.0f, 40.0f), true, 0.0f, 0.0f);
    EXPECT_TRUE(modifier.IsAnimating());
}

/**
 * @tc.name: TextDragR1ModifierPaintHandle003
 * @tc.desc: Test PaintHandle returns early when handle opacity is zero.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L193 NearZero(handleOpacity) true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintHandle003, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(0);
    modifier.SetAnimateFlag(true);
    modifier.type_ = DragAnimType::FLOATING;
    modifier.SetHandleOpacity(0.0f);
    modifier.PaintHandle(mockCanvas, RectF(0.0f, 0.0f, 20.0f, 40.0f), true, 0.0f, 0.0f);
}

/**
 * @tc.name: TextDragR1ModifierPaintHandle004
 * @tc.desc: Test PaintHandle returns early when handle rect width is zero.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L193 NearZero(handleRect.Width()) true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintHandle004, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(0);
    modifier.SetAnimateFlag(true);
    modifier.type_ = DragAnimType::FLOATING;
    modifier.SetHandleOpacity(1.0f);
    modifier.PaintHandle(mockCanvas, RectF(0.0f, 0.0f, 0.0f, 40.0f), true, 0.0f, 0.0f);
}

/**
 * @tc.name: TextDragR1ModifierPaintHandle005
 * @tc.desc: Test PaintHandle draws first handle ring and hold line.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L203 isFirstHandle true arm + PaintHandleRing/PaintHandleHold
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintHandle005, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(1);
    EXPECT_CALL(mockCanvas, Restore()).Times(1);
    modifier.SetAnimateFlag(true);
    modifier.type_ = DragAnimType::FLOATING;
    modifier.SetHandleOpacity(1.0f);
    modifier.SetHandleRadius(10.0f);
    modifier.SetInnerHandleRadius(5.0f);
    modifier.SetHandleColor(Color::RED);
    modifier.SetInnerHandleColor(Color::BLUE);
    modifier.SetBackgroundOffset(4.0f);
    modifier.PaintHandle(mockCanvas, RectF(0.0f, 0.0f, 20.0f, 40.0f), true, 10.0f, 5.0f);
}

/**
 * @tc.name: TextDragR1ModifierPaintHandle006
 * @tc.desc: Test PaintHandle draws second handle ring and hold line.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L203 isFirstHandle false arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintHandle006, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(1);
    EXPECT_CALL(mockCanvas, Restore()).Times(1);
    modifier.SetAnimateFlag(true);
    modifier.type_ = DragAnimType::FLOATING;
    modifier.SetHandleOpacity(1.0f);
    modifier.SetHandleRadius(10.0f);
    modifier.SetInnerHandleRadius(5.0f);
    modifier.SetHandleColor(Color::RED);
    modifier.SetInnerHandleColor(Color::BLUE);
    modifier.SetBackgroundOffset(4.0f);
    modifier.PaintHandle(mockCanvas, RectF(0.0f, 0.0f, 20.0f, 40.0f), false, 10.0f, 5.0f);
}

/**
 * @tc.name: TextDragR1ModifierPaintSelBackground001
 * @tc.desc: Test PaintSelBackground returns early when type is DEFAULT.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L267 type_==DEFAULT true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintSelBackground001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(0);
    modifier.PaintSelBackground(mockCanvas, pattern);
}

/**
 * @tc.name: TextDragR1ModifierPaintSelBackground002
 * @tc.desc: Test PaintSelBackground returns early when selected background opacity is zero.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L267 NearZero(selectedBackgroundOpacity) true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintSelBackground002, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    modifier.type_ = DragAnimType::FLOATING;
    modifier.SetSelectedBackgroundOpacity(0.0f);
    modifier.PaintSelBackground(mockCanvas, pattern);
}

/**
 * @tc.name: TextDragR1ModifierPaintSelBackground003
 * @tc.desc: Test PaintSelBackground generates sel background path when animating with offset.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L271 isAnimating_ true arm + L272 !NearZero(offset) true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintSelBackground003, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    TextDragData data(RectF(0.0f, 0.0f, 300.0f, 200.0f), 300.0f, 200.0f, 20.0f, 20.0f);
    data.selectPosition_ = SelectPositionInfo(10.0f, 10.0f, 295.0f, 150.0f);
    data.oneLineSelected_ = true;
    pattern->textDragData_ = data;
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    modifier.type_ = DragAnimType::FLOATING;
    modifier.SetSelectedBackgroundOpacity(0.6f);
    modifier.SetSelectedColor(0xFF112233);
    modifier.SetAnimateFlag(true);
    modifier.SetBackgroundOffset(30.0f);
    EXPECT_TRUE(modifier.IsAnimating());
    modifier.PaintSelBackground(mockCanvas, pattern);
}

/**
 * @tc.name: TextDragR1ModifierPaintSelBackground004
 * @tc.desc: Test PaintSelBackground uses stored path when not animating (offset zero).
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L271 isAnimating_ false arm + L272 !NearZero(offset) false arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintSelBackground004, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    TextDragData data(RectF(0.0f, 0.0f, 300.0f, 200.0f), 300.0f, 200.0f, 20.0f, 20.0f);
    data.selectPosition_ = SelectPositionInfo(10.0f, 10.0f, 295.0f, 150.0f);
    data.oneLineSelected_ = true;
    pattern->textDragData_ = data;
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    modifier.type_ = DragAnimType::FLOATING;
    modifier.SetSelectedBackgroundOpacity(0.6f);
    modifier.SetSelectedColor(0xFF112233);
    modifier.SetAnimateFlag(false);
    auto storedPath = pattern->GetSelBackgroundPath();
    EXPECT_NE(storedPath, nullptr);
    modifier.PaintSelBackground(mockCanvas, pattern);
    EXPECT_EQ(pattern->GetSelBackgroundPath(), storedPath);
}

/**
 * @tc.name: TextDragR1ModifierPaintBackground001
 * @tc.desc: Test PaintBackground uses dragBackgroundColor_ when it has value.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L157 dragBackgroundColor_.has_value() true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintBackground001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    RSPath path;
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(0);
    modifier.SetSelectedDragPreviewColor(Color(0xFF112233));
    modifier.PaintBackground(path, mockCanvas, pattern);
    EXPECT_TRUE(modifier.dragBackgroundColor_.has_value());
}

/**
 * @tc.name: TextDragR1ModifierOnDraw001
 * @tc.desc: Test onDraw with default type, no paragraph, no handles.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierOnDraw001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    TextDragData data(RectF(0.0f, 0.0f, 100.0f, 50.0f), 100.0f, 50.0f, 20.0f, 20.0f);
    data.selectPosition_ = SelectPositionInfo(10.0f, 10.0f, 60.0f, 30.0f);
    pattern->textDragData_ = data;
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(2);
    EXPECT_CALL(mockCanvas, Restore()).Times(2);
    DrawingContext context { mockCanvas, 100.0f, 50.0f };
    modifier.onDraw(context);
}

/**
 * @tc.name: TextDragR1ModifierOnDraw002
 * @tc.desc: Test onDraw full floating animation path with paragraph and both handles.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L291 true arm + L300 true arm + L309/L315 true arms + PaintImage loop
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierOnDraw002, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    TextDragData data(RectF(0.0f, 0.0f, 300.0f, 200.0f), 300.0f, 200.0f, 20.0f, 20.0f);
    data.selectPosition_ = SelectPositionInfo(60.0f, 10.0f, 295.0f, 150.0f);
    data.oneLineSelected_ = false;
    pattern->textDragData_ = data;
    pattern->SetLastLineHeight(18.0f);
    pattern->Initialize(paragraph_, data);
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    EXPECT_CALL(mockCanvas, Save()).Times(5);
    EXPECT_CALL(mockCanvas, Restore()).Times(6);
    EXPECT_CALL(*paragraph_, Paint(An<RSCanvas&>(), _, _)).Times(1);
    modifier.type_ = DragAnimType::FLOATING;
    modifier.SetAnimateFlag(true);
    modifier.SetHandleOpacity(1.0f);
    modifier.SetSelectedBackgroundOpacity(0.6f);
    modifier.SetBackgroundOffset(30.0f);
    modifier.SetFirstHandle(RectF(10.0f, 10.0f, 8.0f, 20.0f));
    modifier.SetSecondHandle(RectF(50.0f, 40.0f, 8.0f, 20.0f));
    modifier.SetIsFirstHandleAnimated(true);
    modifier.SetIsSecondHandleAnimated(true);
    DrawingContext context { mockCanvas, 300.0f, 200.0f };
    modifier.onDraw(context);
}

/**
 * @tc.name: TextDragR1ModifierPaintImage001
 * @tc.desc: Test PaintImage iterates image children and skips non-image pattern child.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L331 loop arms + L335 imageChild true/false arms
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierPaintImage001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    auto imageNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG, T2_NODE_ID_BASE + 11,
        []() { return AceType::MakeRefPtr<ImagePattern>(); });
    auto plainNode = FrameNode::GetOrCreateFrameNode(V2::TEXTDRAG_ETS_TAG, T2_NODE_ID_BASE + 12,
        []() { return AceType::MakeRefPtr<TextDragPattern>(); });
    std::list<RefPtr<FrameNode>> children = { imageNode, plainNode };
    std::vector<RectF> rects = { RectF(10.0f, 10.0f, 20.0f, 20.0f), RectF(40.0f, 10.0f, 20.0f, 20.0f) };
    pattern->InitSpanImageLayout(children, rects);
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    MockCanvas mockCanvas;
    modifier.PaintImage(mockCanvas);
    EXPECT_EQ(pattern->GetImageChildren().size(), 2);
}

/**
 * @tc.name: TextDragR1ModifierStartFloatingAnimate001
 * @tc.desc: Test StartFloatingAnimate with null pattern and hidden handles.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L71 IsHandlesShow false arm + L83/L84 pattern/host null arms
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierStartFloatingAnimate001, TestSize.Level1)
{
    WeakPtr<OHOS::Ace::NG::Pattern> nullWeak;
    TextDragOverlayModifier modifier(nullWeak);
    modifier.UpdateHandlesShowFlag(false);
    modifier.StartFloatingAnimate();
    EXPECT_TRUE(modifier.IsAnimating());
}

/**
 * @tc.name: TextDragR1ModifierStartFloatingAnimate002
 * @tc.desc: Test StartFloatingAnimate with attached pattern and shown handles.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L71 IsHandlesShow true arm + L83/L84 pattern/host true arms
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierStartFloatingAnimate002, TestSize.Level1)
{
    auto pattern = T2MakeAttachedDragPattern(T2_NODE_ID_BASE + 31);
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    modifier.UpdateHandlesShowFlag(true);
    modifier.StartFloatingAnimate();
    EXPECT_TRUE(modifier.IsAnimating());
}

/**
 * @tc.name: TextDragR1ModifierSetAnimateFlag001
 * @tc.desc: Test SetAnimateFlag toggles animating state and resets animating paragraph.
 * @tc.type: FUNC
 * @tc.target: text_drag_overlay_modifier.cpp L360 !isAnimating_ true arm (ResetAnimatingParagraph)
 */
HWTEST_F(TextDragTestNg, TextDragR1ModifierSetAnimateFlag001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextDragPattern>();
    WeakPtr<OHOS::Ace::NG::Pattern> weak(pattern);
    TextDragOverlayModifier modifier(weak);
    modifier.SetAnimateFlag(true);
    EXPECT_TRUE(modifier.IsAnimating());
    modifier.SetAnimateFlag(false);
    EXPECT_FALSE(modifier.IsAnimating());
}

/**
 * @tc.name: TextDragR1GetFirstBoxRectFallback001
 * @tc.desc: Test GetFirstBoxRect returns front box when no box reaches visible area.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L48 false arm + L52 return boxes.front()
 */
HWTEST_F(TextDragTestNg, TextDragR1GetFirstBoxRectFallback001, TestSize.Level1)
{
    std::vector<RectF> boxes = { RectF(10.0f, 10.0f, 20.0f, 30.0f) };
    RectF contentRect(0.0f, 100.0f, 200.0f, 100.0f);
    auto result = TextDragPattern::GetFirstBoxRect(boxes, contentRect, 0.0f);
    EXPECT_EQ(result, boxes.front());
}

/**
 * @tc.name: TextDragR1GetLastBoxRectTie001
 * @tc.desc: Test GetLastBoxRect updates result when consecutive boxes share same bottom.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L84 ==true arm + L85 + L86 false arm
 */
HWTEST_F(TextDragTestNg, TextDragR1GetLastBoxRectTie001, TestSize.Level1)
{
    SystemProperties::SetDevicePhysicalHeight(1000);
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 30.0f),
        RectF(30.0f, 10.0f, 40.0f, 30.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 40.0f);
    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, 0.0f);
    EXPECT_EQ(result, boxes[1]);
}

/**
 * @tc.name: TextDragR1GetLastBoxRectExceed001
 * @tc.desc: Test GetLastBoxRect returns preBox when box exceeds content bottom.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L74/L76 isBoxExceedContent true arms + L78 return preBox
 */
HWTEST_F(TextDragTestNg, TextDragR1GetLastBoxRectExceed001, TestSize.Level1)
{
    SystemProperties::SetDevicePhysicalHeight(1000);
    std::vector<RectF> boxes = {
        RectF(0.0f, 0.0f, 10.0f, 30.0f),
        RectF(0.0f, 45.0f, 10.0f, 5.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 40.0f);
    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, 0.0f);
    EXPECT_EQ(result, boxes[0]);
}

/**
 * @tc.name: TextDragR1GetLastBoxRectDisplayInfo001
 * @tc.desc: Test GetLastBoxRect uses container display info height path.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L64 container && displayInfo true arm + L65
 */
HWTEST_F(TextDragTestNg, TextDragR1GetLastBoxRectDisplayInfo001, TestSize.Level1)
{
    auto container = MockContainer::Current();
    auto displayInfo = AceType::MakeRefPtr<DisplayInfo>();
    if (container) {
        container->SetDisplayInfo(displayInfo);
    }
    std::vector<RectF> boxes = {
        RectF(10.0f, 10.0f, 20.0f, 30.0f),
        RectF(30.0f, 10.0f, 40.0f, 30.0f)
    };
    RectF contentRect(0.0f, 0.0f, 100.0f, 40.0f);
    auto result = TextDragPattern::GetLastBoxRect(boxes, contentRect, 0.0f);
    EXPECT_EQ(result, boxes[1]);
    if (container) {
        container->SetDisplayInfo(AceType::MakeRefPtr<DisplayInfo>());
    }
}

/**
 * @tc.name: TextDragR1DropBlankLines001
 * @tc.desc: Test DropBlankLines removes blank boxes from both front and back.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L155/L158 while true arms (blank pop/erase)
 */
HWTEST_F(TextDragTestNg, TextDragR1DropBlankLines001, TestSize.Level1)
{
    std::vector<RectF> boxes = {
        RectF(0.0f, 0.0f, 0.0f, 10.0f),
        RectF(5.0f, 5.0f, 10.0f, 10.0f),
        RectF(20.0f, 5.0f, 0.0f, 10.0f)
    };
    TextDragPattern::DropBlankLines(boxes);
    EXPECT_EQ(boxes.size(), 1);
    EXPECT_EQ(boxes[0], RectF(5.0f, 5.0f, 10.0f, 10.0f));
}

/**
 * @tc.name: TextDragR1CreateDragNodeFgColor001
 * @tc.desc: Test CreateDragNode propagates foreground color and strategy from host.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L103/L106 true arms + L104/L107
 */
HWTEST_F(TextDragTestNg, TextDragR1CreateDragNodeFgColor001, TestSize.Level1)
{
    MockParagraphExpectCallParas params = {
        .heightValue = std::make_optional(EXPECT_MOCK_HEIGHT),
        .longestLineValue = std::make_optional(EXPECT_MOCK_LONGEST_LINE),
        .maxWidthValue = std::make_optional(EXPECT_MOCK_MAX_TEXT_WIDTH),
        .lineCountValue = std::make_optional(EXPECT_MOCK_LINE_COUNT),
        .textWidthValue = std::make_optional(EXPECT_MOCK_TEXT_WIDTH),
    };
    SetMockParagraphExpectCallParas(params);
    std::vector<RectF> rects = {
        RectF(80.0f, 80.0f, 50.0f, 20.0f),
        RectF(80.0f, 100.0f, 60.0f, 20.0f)
    };
    EXPECT_CALL(*paragraph_, GetRectsForRange(_, _, _)).WillRepeatedly(SetArgReferee<2>(rects));
    const TextProperty textProperty = {
        .fontSizeValue = std::make_optional(FONT_SIZE_VALUE),
        .textAlignValue = std::make_optional(TextAlign::START),
        .maxLinesValue = std::make_optional(1),
        .lineHeightValue = std::make_optional(LINE_HEIGHT_VALUE),
    };
    CreateTextWithDragNode(TEXT_CONTENT1, textProperty);
    frameNode_->GetRenderContext()->UpdateForegroundColor(Color::RED);
    frameNode_->GetRenderContext()->UpdateForegroundColorStrategy(static_cast<ForegroundColorStrategy>(1));
    auto dragNode = TextDragPattern::CreateDragNode(frameNode_);
    EXPECT_NE(dragNode, nullptr);
    EXPECT_EQ(dragNode->GetRenderContext()->GetForegroundColor().value(), Color::RED);
    EXPECT_EQ(dragNode->GetRenderContext()->GetForegroundColorStrategy().value(),
        static_cast<ForegroundColorStrategy>(1));
}

/**
 * @tc.name: TextDragR1CreateDragNodeNull001
 * @tc.desc: Test CreateDragNode returns nullptr for null host node.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L95 hostNode null early return + L129 exit edge
 */
HWTEST_F(TextDragTestNg, TextDragR1CreateDragNodeNull001, TestSize.Level1)
{
    EXPECT_EQ(TextDragPattern::CreateDragNode(nullptr), nullptr);
}

/**
 * @tc.name: TextDragR1CreateDragNodeOneLineNarrow001
 * @tc.desc: Test CreateDragNode widens narrow one-line selection to min drag width.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L187 true arm + L188 true arm (min width adjust)
 */
HWTEST_F(TextDragTestNg, TextDragR1CreateDragNodeOneLineNarrow001, TestSize.Level1)
{
    MockParagraphExpectCallParas params = {
        .heightValue = std::make_optional(EXPECT_MOCK_HEIGHT),
        .longestLineValue = std::make_optional(EXPECT_MOCK_LONGEST_LINE),
        .maxWidthValue = std::make_optional(EXPECT_MOCK_MAX_TEXT_WIDTH),
        .lineCountValue = std::make_optional(EXPECT_MOCK_LINE_COUNT),
        .textWidthValue = std::make_optional(EXPECT_MOCK_TEXT_WIDTH),
    };
    SetMockParagraphExpectCallParas(params);
    std::vector<RectF> rects = { RectF(80.0f, 80.0f, 10.0f, 20.0f) };
    EXPECT_CALL(*paragraph_, GetRectsForRange(_, _, _)).WillRepeatedly(SetArgReferee<2>(rects));
    const TextProperty textProperty = {
        .fontSizeValue = std::make_optional(FONT_SIZE_VALUE),
        .textAlignValue = std::make_optional(TextAlign::START),
        .maxLinesValue = std::make_optional(1),
        .lineHeightValue = std::make_optional(LINE_HEIGHT_VALUE),
    };
    CreateTextWithDragNode(TEXT_CONTENT1, textProperty);
    auto dragNode = TextDragPattern::CreateDragNode(frameNode_);
    EXPECT_NE(dragNode, nullptr);
    EXPECT_GT(dragPattern_->GetFrameWidth(), 10.0f);
}

/**
 * @tc.name: TextDragR1GenerateClipPath001
 * @tc.desc: Test GenerateClipPath multi-line with contentLeft on attached host, cached on second call.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L262 host true arm + L269 contentLeft true arm + L275 false arm
 */
HWTEST_F(TextDragTestNg, TextDragR1GenerateClipPath001, TestSize.Level1)
{
    auto pattern = T2MakeAttachedDragPattern(T2_NODE_ID_BASE + 21);
    TextDragData data(RectF(10.0f, 20.0f, 100.0f, 50.0f), 100.0f, 50.0f, 20.0f, 18.0f);
    data.selectPosition_ = SelectPositionInfo(8.0f, 25.0f, 60.0f, 45.0f);
    data.contentLeft_ = 5.0f;
    data.oneLineSelected_ = false;
    pattern->textDragData_ = data;
    pattern->SetLastLineHeight(18.0f);
    auto path = pattern->GetClipPath();
    EXPECT_NE(path, nullptr);
    EXPECT_EQ(pattern->GetClipPath(), path);
}

/**
 * @tc.name: TextDragR1GenerateClipPath002
 * @tc.desc: Test GenerateClipPath one-line selection without contentLeft.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L269 nullopt arm + L275 OneLineSelected true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1GenerateClipPath002, TestSize.Level1)
{
    TextDragPattern pattern;
    TextDragData data(RectF(10.0f, 20.0f, 100.0f, 50.0f), 100.0f, 50.0f, 20.0f, 18.0f);
    data.selectPosition_ = SelectPositionInfo(8.0f, 25.0f, 60.0f, 45.0f);
    data.oneLineSelected_ = true;
    pattern.textDragData_ = data;
    auto path = pattern.GetClipPath();
    EXPECT_NE(path, nullptr);
}

/**
 * @tc.name: TextDragR1GenerateBackgroundPath001
 * @tc.desc: Test GenerateBackgroundPath multi-line, end folded (textEnd-radius < endX+radius).
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L299 host true arm + L351 true arm + L359 false arm + CalculateLineAndArc
 */
HWTEST_F(TextDragTestNg, TextDragR1GenerateBackgroundPath001, TestSize.Level1)
{
    SystemProperties::SetDeviceType(DeviceType::PHONE);
    auto pattern = T2MakeAttachedDragPattern(T2_NODE_ID_BASE + 22);
    TextDragData data(RectF(0.0f, 0.0f, 300.0f, 200.0f), 300.0f, 200.0f, 20.0f, 20.0f);
    data.selectPosition_ = SelectPositionInfo(60.0f, 10.0f, 295.0f, 150.0f);
    data.oneLineSelected_ = false;
    pattern->textDragData_ = data;
    pattern->SetLastLineHeight(18.0f);
    auto path = pattern->GenerateBackgroundPath(5.0f, 0.5f);
    EXPECT_NE(path, nullptr);
}

/**
 * @tc.name: TextDragR1GenerateBackgroundPath002
 * @tc.desc: Test GenerateBackgroundPath multi-line, start folded (startX-radius < textStart+radius).
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L351 false arm + L359 true arm + CalculateLineAndArc else-side arms
 */
HWTEST_F(TextDragTestNg, TextDragR1GenerateBackgroundPath002, TestSize.Level1)
{
    SystemProperties::SetDeviceType(DeviceType::PHONE);
    auto pattern = T2MakeAttachedDragPattern(T2_NODE_ID_BASE + 23);
    TextDragData data(RectF(0.0f, 0.0f, 300.0f, 200.0f), 300.0f, 200.0f, 20.0f, 20.0f);
    data.selectPosition_ = SelectPositionInfo(10.0f, 10.0f, 100.0f, 150.0f);
    data.oneLineSelected_ = false;
    pattern->textDragData_ = data;
    pattern->SetLastLineHeight(18.0f);
    auto path = pattern->GenerateBackgroundPath(5.0f);
    EXPECT_NE(path, nullptr);
}

/**
 * @tc.name: TextDragR1GenerateSelBackgroundPath001
 * @tc.desc: Test GetSelBackgroundPath generates on attached host and caches result.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L312 host true arm + CalculateLine L424 loop arms
 */
HWTEST_F(TextDragTestNg, TextDragR1GenerateSelBackgroundPath001, TestSize.Level1)
{
    auto pattern = T2MakeAttachedDragPattern(T2_NODE_ID_BASE + 24);
    TextDragData data(RectF(0.0f, 0.0f, 300.0f, 200.0f), 300.0f, 200.0f, 20.0f, 20.0f);
    data.selectPosition_ = SelectPositionInfo(60.0f, 10.0f, 295.0f, 150.0f);
    data.oneLineSelected_ = false;
    pattern->textDragData_ = data;
    pattern->SetLastLineHeight(18.0f);
    auto path = pattern->GetSelBackgroundPath();
    EXPECT_NE(path, nullptr);
    EXPECT_EQ(pattern->GetSelBackgroundPath(), path);
}

/**
 * @tc.name: TextDragR1GetDragCornerRadius001
 * @tc.desc: Test GetDragCornerRadius returns 2in1 radius for TWO_IN_ONE device and default otherwise.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L442 deviceType==TWO_IN_ONE true arm
 */
HWTEST_F(TextDragTestNg, TextDragR1GetDragCornerRadius001, TestSize.Level1)
{
    TextDragPattern pattern;
    SystemProperties::SetDeviceType(DeviceType::TWO_IN_ONE);
    EXPECT_EQ(pattern.GetDragCornerRadius().Value(), TEXT_DRAG_RADIUS_2IN1.Value());
    SystemProperties::SetDeviceType(DeviceType::PHONE);
    EXPECT_EQ(pattern.GetDragCornerRadius().Value(), TEXT_DRAG_RADIUS.Value());
}

/**
 * @tc.name: TextDragR1OnDetachFromMainTree001
 * @tc.desc: Test OnDetachFromMainTree resets animating paragraph and fires registered callback.
 * @tc.type: FUNC
 * @tc.target: text_drag_pattern.cpp L452 onDetachFromMainTree_ callback invocation
 */
HWTEST_F(TextDragTestNg, TextDragR1OnDetachFromMainTree001, TestSize.Level1)
{
    TextDragPattern pattern;
    bool callbackFired = false;
    pattern.SetOnDetachFromMainTree([&callbackFired]() { callbackFired = true; });
    pattern.OnDetachFromMainTree();
    EXPECT_TRUE(callbackFired);
}

// ==== t2-round1 tests END ====

} // namespace OHOS::Ace::NG
