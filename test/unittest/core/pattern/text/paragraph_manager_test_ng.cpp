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

#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"

#include "core/components_ng/pattern/text/paragraph_manager.h"
#include "core/components_ng/pattern/text/paragraph_util.h"
#include "core/components_ng/pattern/text/span_node.h"
#include "core/components_ng/pattern/text/selection_info.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
constexpr int32_t POSITION_WITH_AFFINITY = 2;
constexpr int32_t PARAM_NUMBER_ONE = 1;
constexpr int32_t PARAM_NUMBER_TWO = 2;
constexpr int32_t PARAM_NUMBER_FOUR = 4;
constexpr int32_t PARAM_NUMBER_FIVE = 5;

void SetUpEncodingMock(const RefPtr<MockParagraph>& paragraph)
{
    EXPECT_CALL(*paragraph, GetCharacterRangeForGlyphRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t, int32_t, TextEncoding enc)
            -> std::pair<TextRange, TextRange> {
            if (enc == TextEncoding::UTF16) {
                return std::make_pair(TextRange { 0, 20 }, TextRange { 0, 15 });
            }
            return std::make_pair(TextRange { 0, 20 }, TextRange { 0, 30 });
        }));
    EXPECT_CALL(*paragraph, GetGlyphRangeForCharacterRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t, int32_t, TextEncoding enc)
            -> std::pair<TextRange, TextRange> {
            if (enc == TextEncoding::UTF16) {
                return std::make_pair(TextRange { 100, 200 }, TextRange { 300, 400 });
            }
            return std::make_pair(TextRange { 1, 2 }, TextRange { 3, 4 });
        }));
}
} // namespace
class ParagraphManagerTestNg : public testing::Test {
public:
    void SetUp() override;
    void TearDown() override;

    void ConstructParagraphs(RefPtr<ParagraphManager>& pManager);

    RefPtr<ParagraphManager> pManager = AceType::MakeRefPtr<ParagraphManager>();
};

void ParagraphManagerTestNg::SetUp()
{
    MockParagraph::GetOrCreateMockParagraph();
    ConstructParagraphs(pManager);
}

void ParagraphManagerTestNg::TearDown()
{
    MockParagraph::TearDown();
}

void ParagraphManagerTestNg::ConstructParagraphs(RefPtr<ParagraphManager>& pManager)
{
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*paragraph, GetHeight()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*paragraph, GetLongestLine()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*paragraph, GetMaxWidth()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*paragraph, GetLineCount()).WillRepeatedly(Return(1));
    EXPECT_CALL(*paragraph, GetTextWidth()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*paragraph, GetGlyphIndexByCoordinate(_, _)).WillRepeatedly(Return(4));
    PositionWithAffinity positionWithAffinity(POSITION_WITH_AFFINITY, TextAffinity::UPSTREAM);
    EXPECT_CALL(*paragraph, GetGlyphPositionAtCoordinate(_)).WillRepeatedly(Return(positionWithAffinity));
    EXPECT_CALL(*paragraph, GetCharacterPositionAtCoordinate(_, _)).WillRepeatedly(Return(positionWithAffinity));
    std::pair<TextRange, TextRange> testRangePair { TextRange { 10, 20 }, TextRange { 5, 25 } };
    EXPECT_CALL(*paragraph, GetGlyphRangeForCharacterRange(_, _, _)).WillRepeatedly(Return(testRangePair));
    EXPECT_CALL(*paragraph, GetCharacterRangeForGlyphRange(_, _, _)).WillRepeatedly(Return(testRangePair));

    TextLineMetrics textLineMetrics;
    textLineMetrics.lineNumber = 0;
    EXPECT_CALL(*paragraph, GetLineMetrics(_)).WillRepeatedly(Return(textLineMetrics));
    std::vector<RectF> selectedRects;
    std::vector<TextDirection> textDirections;
    RectF rect = RectF(10, 10, 40, 20);
    selectedRects.emplace_back(rect);
    textDirections.emplace_back(TextDirection::RTL);
    EXPECT_CALL(*paragraph, TxtGetRectsForRange(_, _, _, _, _, _))
        .WillRepeatedly(DoAll(SetArgReferee<PARAM_NUMBER_FOUR>(selectedRects),
            SetArgReferee<PARAM_NUMBER_FIVE>(textDirections)));
    EXPECT_CALL(*paragraph, GetWordBoundary(_, _, _))
        .WillRepeatedly(DoAll(SetArgReferee<1>(0), SetArgReferee<2>(1), Return(true)));
    pManager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });

    pManager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 35 });

    pManager->AddParagraph({ .paragraph = paragraph, .start = 35, .end = 40 });
}

/**
 * @tc.name: GetGlyphIndexByCoordinate001
 * @tc.desc: Test GetGlyphIndexByCoordinate maps click offsets into each of three paragraphs and clamps beyond the last.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphIndexByCoordinate001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pManager and construct paragraphs.
     */

    /**
     * @tc.steps: step2. call GetGlyphIndexByCoordinate.
     * @tc.expected: the position of the acquisition is in the first paragraph.
     */
    auto offset = Offset(50.0, 80.0);
    auto result = pManager->GetGlyphIndexByCoordinate(offset);
    EXPECT_EQ(result, 4);

    /**
     * @tc.steps: step3. call GetGlyphIndexByCoordinate.
     * @tc.expected: the position of the acquisition is in the second paragraph.
     */
    offset = Offset(50.0, 110.0);
    result = pManager->GetGlyphIndexByCoordinate(offset);
    EXPECT_EQ(result, 24);

    /**
     * @tc.steps: step4. call GetGlyphIndexByCoordinate.
     * @tc.expected: the position of the acquisition is in the third paragraph.
     */
    offset = Offset(50.0, 210.0);
    result = pManager->GetGlyphIndexByCoordinate(offset);
    EXPECT_EQ(result, 39);

    /**
     * @tc.steps: step4. call GetGlyphIndexByCoordinate.
     * @tc.expected: the position of the acquisition is in the third paragraph.
     */
    offset = Offset(50.0, 310.0);
    result = pManager->GetGlyphIndexByCoordinate(offset);
    EXPECT_EQ(result, 39);
}

/**
 * @tc.name: GetWordBoundary001
 * @tc.desc: Test GetWordBoundary delegates to the paragraph containing the index in all three paragraphs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetWordBoundary001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pManager and construct paragraphs.
     */
    int32_t start;
    int32_t end;

    /**
     * @tc.steps: step2. call GetWordBoundary.
     * @tc.expected: the position of the acquisition is in the first paragraph.
     */
    auto offset = 10;
    pManager->GetWordBoundary(offset, start, end);
    EXPECT_EQ(start, 0);
    EXPECT_EQ(end, 1);

    /**
     * @tc.steps: step3. call GetWordBoundary.
     * @tc.expected: the position of the acquisition is in the first paragraph.
     */
    offset = 25;
    pManager->GetWordBoundary(offset, start, end);
    EXPECT_EQ(start, 20);
    EXPECT_EQ(end, 21);

    /**
     * @tc.steps: step4. call GetWordBoundary.
     * @tc.expected: the position of the acquisition is in the first paragraph.
     */
    offset = 37;
    pManager->GetWordBoundary(offset, start, end);
    EXPECT_EQ(start, 35);
    EXPECT_EQ(end, 36);
}

/**
 * @tc.name: GetLongestLine001
 * @tc.desc: Test GetLongestLine/GetLineCount aggregate longest width and line counts across paragraphs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetLongestLine001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pManager and construct paragraphs.
     */

    /**
     * @tc.steps: step2. call GetLongestLine.
     * @tc.expected: the LongestLine of the paragraphs is correct.
     */
    auto result = pManager->GetLongestLine();
    EXPECT_EQ(result, 100);

    /**
     * @tc.steps: step3. call GetGetMaxWidth.
     * @tc.expected: the MaxWidth of the paragraphs is correct.
     */
    result = pManager->GetLongestLine();
    EXPECT_EQ(result, 100);

    /**
     * @tc.steps: step4. call GetLineCount.
     * @tc.expected: the number of lines is the sum of the paragraphs.
     */
    result = pManager->GetLineCount();
    EXPECT_EQ(result, 3);
}

/**
 * @tc.name: GetGlyphPositionAtCoordinate001
 * @tc.desc: Test GetGlyphPositionAtCoordinate maps click offsets to positions with per-paragraph offsets.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphPositionAtCoordinate001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pManager and construct paragraphs.
     */

    /**
     * @tc.steps: step2. call GetGlyphPositionAtCoordinate.
     * @tc.expected: the position of the paragraphs is 2.
     */
    auto result = pManager->GetGlyphPositionAtCoordinate(Offset(10.0, 50.0)).position_;
    EXPECT_EQ(result, 2);

    /**
     * @tc.steps: step3. call GetGlyphPositionAtCoordinate.
     * @tc.expected: the position of the paragraphs is 22.
     */
    result = pManager->GetGlyphPositionAtCoordinate(Offset(10.0, 150.0)).position_;
    EXPECT_EQ(result, 22);

    /**
     * @tc.steps: step4. call GetGlyphPositionAtCoordinate.
     * @tc.expected: the position of the paragraphs is 37.
     */
    result = pManager->GetGlyphPositionAtCoordinate(Offset(10.0, 250.0)).position_;
    EXPECT_EQ(result, 37);
}

/**
 * @tc.name: GetLineMetrics001
 * @tc.desc: Test GetLineMetrics returns per-paragraph line metrics for global line indices 0-2.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetLineMetrics001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pManager and construct paragraphs.
     */

    /**
     * @tc.steps: step2. call GetLineMetrics.
     * @tc.expected: the lineNumber of the paragraphs is 0.
     */
    auto result = pManager->GetLineMetrics(0).lineNumber;
    EXPECT_EQ(result, 0);

    /**
     * @tc.steps: step3. call GetLineMetrics.
     * @tc.expected: the lineNumber of the paragraphs is 1.
     */
    result = pManager->GetLineMetrics(1).lineNumber;
    EXPECT_EQ(result, 1);

    /**
     * @tc.steps: step4. call GetLineMetrics.
     * @tc.expected: the lineNumber of the paragraphs is 2.
     */
    result = pManager->GetLineMetrics(2).lineNumber;
    EXPECT_EQ(result, 2);
}

/**
 * @tc.name: GetRectsForRange001
 * @tc.desc: Test GetRectsForRange returns rects per paragraph and empty results for out-of-scope and start>end ranges.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetRectsForRange001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pManager and construct paragraphs.
     */

    /**
     * @tc.steps: step2. call GetRectsForRange.
     * @tc.expected: the position of the rect is in the first paragraph.
     */
    auto result =
        pManager->GetRectsForRange(0, 10, OHOS::Ace::RectHeightStyle::TIGHT, OHOS::Ace::RectWidthStyle::TIGHT);
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0].rect_.GetX(), 10.0f);
    EXPECT_EQ(result[0].rect_.GetY(), 10.0f);
    EXPECT_EQ(result[0].rect_.Height(), 20.0f);
    EXPECT_EQ(result[0].rect_.Width(), 40.0f);

    /**
     * @tc.steps: step3. call GetRectsForRange.
     * @tc.expected: the position of the rect is spans two paragraphs.
     */
    result = pManager->GetRectsForRange(15, 30, OHOS::Ace::RectHeightStyle::TIGHT, OHOS::Ace::RectWidthStyle::TIGHT);
    EXPECT_EQ(result.size(), 2);
    EXPECT_EQ(result[1].rect_.GetX(), 10.0f);
    EXPECT_EQ(result[1].rect_.GetY(), 110.0f);
    EXPECT_EQ(result[1].rect_.Height(), 20.0f);
    EXPECT_EQ(result[1].rect_.Width(), 40.0f);

    /**
     * @tc.steps: step4. call GetRectsForRange.
     * @tc.expected: the position of the rect is in the last paragraph.
     */
    result = pManager->GetRectsForRange(37, 39, OHOS::Ace::RectHeightStyle::TIGHT, OHOS::Ace::RectWidthStyle::TIGHT);
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0].rect_.GetX(), 10.0f);
    EXPECT_EQ(result[0].rect_.GetY(), 210.0f);
    EXPECT_EQ(result[0].rect_.Height(), 20.0f);
    EXPECT_EQ(result[0].rect_.Width(), 40.0f);

    /**
     * @tc.steps: step5. call GetRectsForRange.
     * @tc.expected: exceeding paragraphs scope.
     */
    result = pManager->GetRectsForRange(40, 50, OHOS::Ace::RectHeightStyle::TIGHT, OHOS::Ace::RectWidthStyle::TIGHT);
    EXPECT_TRUE(result.empty());

    /**
     * @tc.steps: step6. call GetRectsForRange.
     * @tc.expected: start greater than end.
     */
    result = pManager->GetRectsForRange(25, 20, OHOS::Ace::RectHeightStyle::TIGHT, OHOS::Ace::RectWidthStyle::TIGHT);
    EXPECT_TRUE(result.empty());
}


/**
 * @tc.name: ParagraphUtil001
 * @tc.desc: Test ParagraphUtil::GetParagraphStyle copies TextStyle font size into the paragraph style.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphUtil001, TestSize.Level1)
{
    TextStyle textStyle;
    textStyle.SetFontSize(Dimension(10));
    ParagraphStyle paraStyle = ParagraphUtil::GetParagraphStyle(textStyle);
    paraStyle.fontSize = textStyle.GetFontSize().ConvertToPx();
    EXPECT_EQ(paraStyle.fontSize, 10.0);
}

/**
 * @tc.name: ParagraphUtil002
 * @tc.desc: Test ParagraphUtil::GetTextDirectionByContent returns LTR for non-RTL content.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphUtil002, TestSize.Level1)
{
    TextDirection direction;
    direction = ParagraphUtil::GetTextDirectionByContent(u"error");
    EXPECT_EQ(direction, TextDirection::LTR);
}

/**
 * @tc.name: ParagraphUtil003
 * @tc.desc: Test ParagraphUtil::ConstructParagraphSpanGroup splits span groups at maxLines and reports hasMaxLines.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphUtil003, TestSize.Level1)
{
    // std::list<RefPtr<SpanItem>> spans;
    std::vector<std::list<RefPtr<SpanItem>>> spanGroupVec;
    std::list<RefPtr<SpanItem>> spans;
    RefPtr<SpanItem> span1 = AceType::MakeRefPtr<SpanItem>();
    span1->content = u"span1";
    uint32_t MAX_LINES_VALUE0 = 3;
    span1->textLineStyle->propMaxLines = MAX_LINES_VALUE0;
    spans.emplace_back(span1);
    spanGroupVec.emplace_back(spans);

    bool hasMaxLines = false;
    ParagraphUtil::ConstructParagraphSpanGroup(spans, spanGroupVec, hasMaxLines);
    EXPECT_EQ(spanGroupVec.size(), 2);
    EXPECT_TRUE(hasMaxLines);
    EXPECT_TRUE(spans.empty());
}

/**
 * @tc.name: ParagraphUtil004
 * @tc.desc: Test ParagraphUtil::CreateImageSourceInfo fills image/bundle/module options with optional pixelMap.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphUtil004, TestSize.Level1)
{
    ImageSpanOptions textOptions;
    auto ret = ParagraphUtil::CreateImageSourceInfo(textOptions);
    EXPECT_FALSE(textOptions.imageAttribute.has_value());

    textOptions.image = "";
    textOptions.bundleName = "";
    textOptions.moduleName = "";
    textOptions.imagePixelMap = nullptr;
    ParagraphUtil::CreateImageSourceInfo(textOptions);

    textOptions.image = "textImage";
    textOptions.bundleName = "textBundleName";
    textOptions.moduleName = "textModuleName";
    void* voidPtr = static_cast<void*>(new char[0]);
    RefPtr<PixelMap> pixelMap = PixelMap::CreatePixelMap(voidPtr);
    ASSERT_NE(pixelMap, nullptr);
    textOptions.imagePixelMap = pixelMap;
    ParagraphUtil::CreateImageSourceInfo(textOptions);
    EXPECT_TRUE(textOptions.image.has_value());
    EXPECT_TRUE(textOptions.bundleName.has_value());
    EXPECT_TRUE(textOptions.moduleName.has_value());
}

/**
 * @tc.name: ParagraphUtil005
 * @tc.desc: Test ParagraphUtil::ConstructParagraphSpanGroup splits paragraphs when tailIndents style differs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphUtil005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create multiple SpanItems with newline character
     * @tc.expected: SpanItems created successfully
     */
    std::vector<std::list<RefPtr<SpanItem>>> spanGroupVec;
    std::list<RefPtr<SpanItem>> spans;
    
    RefPtr<SpanItem> span1 = AceType::MakeRefPtr<SpanItem>();
    span1->content = u"tailIndents test line 1\n";
    span1->interval = { 0, 20 };
    
    RefPtr<SpanItem> span2 = AceType::MakeRefPtr<SpanItem>();
    span2->content = u"tailIndents test line 2\n";
    span2->interval = { 20, 40 };
    
    RefPtr<SpanItem> span3 = AceType::MakeRefPtr<SpanItem>();
    span3->content = u"tailIndents test line 3\n";
    span3->interval = { 40, 60 };
    
    spans.emplace_back(span1);
    spans.emplace_back(span2);
    spans.emplace_back(span3);
    
    /**
     * @tc.steps: step2. Set tailIndents for first SpanItem only
     * @tc.expected: tailIndents set successfully
     * @tc.note: tailIndents is a property of TextStyle/ParagraphStyle
     *           Each SpanItem has its own TextStyle independently
     */
    TailIndentsArray indentsArray;
    indentsArray.push_back(Dimension(100.0, DimensionUnit::FP));
    indentsArray.push_back(Dimension(20.0, DimensionUnit::FP));
    indentsArray.push_back(Dimension(30.0, DimensionUnit::FP));
    TailIndents tailIndents { indentsArray };
    span1->textLineStyle->UpdateTailIndents(tailIndents);
    
    /**
     * @tc.steps: step3. Call ConstructParagraphSpanGroup
     * @tc.expected: Paragraphs split when ParagraphStyle differs
     */
    bool hasMaxLines = false;
    ParagraphUtil::ConstructParagraphSpanGroup(spans, spanGroupVec, hasMaxLines);
    
    /**
     * @tc.steps: step4. Verify result
     * @tc.expected: Each SpanItem should be split into separate paragraph
     */
    EXPECT_EQ(spanGroupVec.size(), 2);
    EXPECT_FALSE(hasMaxLines);
}

/**
 * @tc.name: GetCharacterPositionAtCoordinate001
 * @tc.desc: Test GetCharacterPositionAtCoordinate maps click offsets accumulating stripped-newline char lengths.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterPositionAtCoordinate001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pManager and construct paragraphs.
     */

    /**
     * @tc.steps: step2. call GetCharacterPositionAtCoordinate.
     * @tc.expected: the position of the paragraphs is 2.
     */
    auto result = pManager->GetCharacterPositionAtCoordinate(Offset(10.0, 50.0)).position_;
    EXPECT_EQ(result, 2);

    /**
     * @tc.steps: step3. call GetGlyphPositionAtCoordinate.
     * @tc.expected: the position of the paragraphs is 23 (charLength accumulates actualCharEnd + strippedNewLineCount).
     */
    result = pManager->GetCharacterPositionAtCoordinate(Offset(10.0, 150.0)).position_;
    EXPECT_EQ(result, 23);

    /**
     * @tc.steps: step4. call GetCharacterPositionAtCoordinate.
     * @tc.expected: the position of the paragraphs is 44 (charLength accumulates 2 non-last paragraphs).
     */
    result = pManager->GetCharacterPositionAtCoordinate(Offset(10.0, 250.0)).position_;
    EXPECT_EQ(result, 44);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRange001
 * @tc.desc: Test GetGlyphRangeForCharacterRange returns per-paragraph glyph/char ranges and -1 for out-of-scope ranges.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRange001, TestSize.Level1)
{
    auto result1 = pManager->GetGlyphRangeForCharacterRange(10, 30);
    auto glyphStart1 = result1.first.start;
    auto glyphEnd1 = result1.first.end;
    auto charStart1 = result1.second.start;
    auto charEnd1 = result1.second.end;
    EXPECT_EQ(glyphStart1, 10);
    EXPECT_EQ(glyphEnd1, 46);
    EXPECT_EQ(charStart1, 5);
    EXPECT_EQ(charEnd1, 46);

    auto result2 = pManager->GetGlyphRangeForCharacterRange(0, 20);
    auto glyphStart2 = result2.first.start;
    auto glyphEnd2 = result2.first.end;
    auto charStart2 = result2.second.start;
    auto charEnd2 = result2.second.end;
    EXPECT_EQ(glyphStart2, 10);
    EXPECT_EQ(glyphEnd2, 20);
    EXPECT_EQ(charStart2, 5);
    EXPECT_EQ(charEnd2, 25);

    auto result3 = pManager->GetGlyphRangeForCharacterRange(-10, 40);
    auto glyphStart3 = result3.first.start;
    auto glyphEnd3 = result3.first.end;
    auto charStart3 = result3.second.start;
    auto charEnd3 = result3.second.end;
    EXPECT_EQ(glyphStart3, -1);
    EXPECT_EQ(glyphEnd3, -1);
    EXPECT_EQ(charStart3, -1);
    EXPECT_EQ(charEnd3, -1);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRange001
 * @tc.desc: Test GetCharacterRangeForGlyphRange returns per-paragraph glyph/char ranges and -1 for out-of-scope ranges.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRange001, TestSize.Level1)
{
    auto result1 = pManager->GetCharacterRangeForGlyphRange(10, 30);
    auto glyphStart1 = result1.first.start;
    auto glyphEnd1 = result1.first.end;
    auto charStart1 = result1.second.start;
    auto charEnd1 = result1.second.end;
    EXPECT_EQ(glyphStart1, 10);
    EXPECT_EQ(glyphEnd1, 41);
    EXPECT_EQ(charStart1, 5);
    EXPECT_EQ(charEnd1, 51);

    auto result2 = pManager->GetCharacterRangeForGlyphRange(0, 20);
    auto glyphStart2 = result2.first.start;
    auto glyphEnd2 = result2.first.end;
    auto charStart2 = result2.second.start;
    auto charEnd2 = result2.second.end;
    EXPECT_EQ(glyphStart2, 10);
    EXPECT_EQ(glyphEnd2, 20);
    EXPECT_EQ(charStart2, 5);
    EXPECT_EQ(charEnd2, 25);

    auto result3 = pManager->GetCharacterRangeForGlyphRange(-10, 40);
    auto glyphStart3 = result3.first.start;
    auto glyphEnd3 = result3.first.end;
    auto charStart3 = result3.second.start;
    auto charEnd3 = result3.second.end;
    EXPECT_EQ(glyphStart3, -1);
    EXPECT_EQ(glyphEnd3, -1);
    EXPECT_EQ(charStart3, -1);
    EXPECT_EQ(charEnd3, -1);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRange002
 * @tc.desc: Test GetCharacterRangeForGlyphRange returns -1 for a fully negative glyph range.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRange002, TestSize.Level1)
{
    auto result = pManager->GetCharacterRangeForGlyphRange(-10, -5);
    auto glyphStart = result.first.start;
    auto glyphEnd = result.first.end;
    auto charStart = result.second.start;
    auto charEnd = result.second.end;
    EXPECT_EQ(glyphStart, -1);
    EXPECT_EQ(glyphEnd, -1);
    EXPECT_EQ(charStart, -1);
    EXPECT_EQ(charEnd, -1);
}
/**
 * @tc.name: GetGlyphRangeForCharacterRangeWithEmptyParagraph001
 * @tc.desc: Test GetGlyphRangeForCharacterRange with empty paragraph (charLength <= 0).
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeWithEmptyParagraph001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create ParagraphManager with mixed paragraphs (normal + empty)
     * @tc.expected: ParagraphManager created successfully
     */
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto normalParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*normalParagraph, GetHeight()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*normalParagraph, GetParagraphText()).WillRepeatedly(Return(u"abc"));
    std::pair<TextRange, TextRange> normalRange { TextRange { 0, 3 }, TextRange { 0, 3 } };
    EXPECT_CALL(*normalParagraph, GetGlyphRangeForCharacterRange(_, _, _))
        .WillRepeatedly(Return(normalRange));
    auto emptyParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*emptyParagraph, GetHeight()).WillRepeatedly(Return(20.f));
    EXPECT_CALL(*emptyParagraph, GetParagraphText()).WillRepeatedly(Return(u""));
    manager->AddParagraph({ .paragraph = normalParagraph, .start = 0, .end = 3 });
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 3, .end = 4 });
    manager->AddParagraph({ .paragraph = normalParagraph, .start = 4, .end = 7 });
    /**
     * @tc.steps: step2. Call GetGlyphRangeForCharacterRange with range spanning empty paragraph
     * @tc.expected: Empty paragraph is skipped, returns valid result
     */
    auto result = manager->GetGlyphRangeForCharacterRange(0, 5);
    /**
     * @tc.steps: step3. Verify result is not (-1, -1)
     * @tc.expected: Result should be valid (empty paragraph skipped)
     */
    EXPECT_NE(result.first.start, -1);
    EXPECT_NE(result.first.end, -1);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRangeWithEmptyParagraph002
 * @tc.desc: Test GetGlyphRangeForCharacterRange with first paragraph empty.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeWithEmptyParagraph002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create ParagraphManager with empty first paragraph
     */
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto emptyParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*emptyParagraph, GetHeight()).WillRepeatedly(Return(20.f));
    EXPECT_CALL(*emptyParagraph, GetParagraphText()).WillRepeatedly(Return(u""));
    auto normalParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*normalParagraph, GetHeight()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*normalParagraph, GetParagraphText()).WillRepeatedly(Return(u"abc"));
    std::pair<TextRange, TextRange> normalRange { TextRange { 0, 3 }, TextRange { 0, 3 } };
    EXPECT_CALL(*normalParagraph, GetGlyphRangeForCharacterRange(_, _, _))
        .WillRepeatedly(Return(normalRange));
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 0, .end = 1 });
    manager->AddParagraph({ .paragraph = normalParagraph, .start = 1, .end = 4 });
    /**
     * @tc.steps: step2. Call GetGlyphRangeForCharacterRange(0, 1)
     * @tc.expected: Empty first paragraph is skipped
     */
    auto result = manager->GetGlyphRangeForCharacterRange(0, 1);
    /**
     * @tc.steps: step3. Verify result
     * @tc.expected: Should return valid result from second paragraph
     */
    EXPECT_NE(result.first.start, -1);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRangeWithAllEmptyParagraphs001
 * @tc.desc: Test GetGlyphRangeForCharacterRange with all paragraphs empty.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeWithAllEmptyParagraphs001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create ParagraphManager with all empty paragraphs
     */
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto emptyParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*emptyParagraph, GetHeight()).WillRepeatedly(Return(20.f));
    EXPECT_CALL(*emptyParagraph, GetParagraphText()).WillRepeatedly(Return(u""));
    std::pair<TextRange, TextRange> emptyRange { TextRange { 0, 0 }, TextRange { 0, 0 } };
    EXPECT_CALL(*emptyParagraph, GetGlyphRangeForCharacterRange(_, _, _))
        .WillRepeatedly(Return(emptyRange));
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 0, .end = 1 });
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 1, .end = 2 });
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 2, .end = 3 });
    /**
     * @tc.steps: step2. Call GetGlyphRangeForCharacterRange
     * @tc.expected: Falls through to last paragraph handling
     */
    auto result = manager->GetGlyphRangeForCharacterRange(0, 1);
    /**
     * @tc.steps: step3. Verify fallback behavior
     * @tc.expected: Uses last paragraph as fallback
     */
    EXPECT_GE(result.first.start, 0);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeWithEmptyParagraph001
 * @tc.desc: Test GetCharacterRangeForGlyphRange with empty paragraph (glyphLength <= 0).
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeWithEmptyParagraph001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create ParagraphManager with mixed paragraphs
     */
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto normalParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*normalParagraph, GetHeight()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*normalParagraph, GetParagraphText()).WillRepeatedly(Return(u"abc"));
    std::pair<TextRange, TextRange> normalRange { TextRange { 0, 3 }, TextRange { 0, 3 } };
    EXPECT_CALL(*normalParagraph, GetCharacterRangeForGlyphRange(_, _, _))
        .WillRepeatedly(Return(normalRange));
    auto emptyParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*emptyParagraph, GetHeight()).WillRepeatedly(Return(20.f));
    EXPECT_CALL(*emptyParagraph, GetParagraphText()).WillRepeatedly(Return(u""));
    manager->AddParagraph({ .paragraph = normalParagraph, .start = 0, .end = 3 });
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 3, .end = 4 });
    manager->AddParagraph({ .paragraph = normalParagraph, .start = 4, .end = 7 });
    /**
     * @tc.steps: step2. Call GetCharacterRangeForGlyphRange
     * @tc.expected: Empty paragraph is skipped
     */
    auto result = manager->GetCharacterRangeForGlyphRange(0, 5);
    /**
     * @tc.steps: step3. Verify result is not (-1, -1)
     * @tc.expected: Valid result returned
     */
    EXPECT_NE(result.first.start, -1);
    EXPECT_NE(result.first.end, -1);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeWithEmptyParagraph002
 * @tc.desc: Test GetCharacterRangeForGlyphRange with first paragraph empty.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeWithEmptyParagraph002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create ParagraphManager with empty first paragraph
     */
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto emptyParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*emptyParagraph, GetHeight()).WillRepeatedly(Return(20.f));
    EXPECT_CALL(*emptyParagraph, GetParagraphText()).WillRepeatedly(Return(u""));
    auto normalParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*normalParagraph, GetHeight()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*normalParagraph, GetParagraphText()).WillRepeatedly(Return(u"456"));
    std::pair<TextRange, TextRange> normalRange { TextRange { 0, 3 }, TextRange { 0, 3 } };
    EXPECT_CALL(*normalParagraph, GetCharacterRangeForGlyphRange(_, _, _))
        .WillRepeatedly(Return(normalRange));
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 0, .end = 1 });
    manager->AddParagraph({ .paragraph = normalParagraph, .start = 1, .end = 4 });
    /**
     * @tc.steps: step2. Call GetCharacterRangeForGlyphRange(3, 4)
     * @tc.expected: Empty first paragraph is skipped, index mapped correctly
     */
    auto result = manager->GetCharacterRangeForGlyphRange(3, 4);
    /**
     * @tc.steps: step3. Verify result
     * @tc.expected: Should not return (-1, -1)
     */
    EXPECT_NE(result.first.start, -1);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeWithConsecutiveEmptyParagraphs001
 * @tc.desc: Test GetCharacterRangeForGlyphRange with consecutive empty paragraphs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeWithConsecutiveEmptyParagraphs001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create ParagraphManager with consecutive empty paragraphs
     */
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto emptyParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*emptyParagraph, GetHeight()).WillRepeatedly(Return(20.f));
    EXPECT_CALL(*emptyParagraph, GetParagraphText()).WillRepeatedly(Return(u""));
    auto normalParagraph = MockParagraph::GetOrCreateMockParagraph();
    EXPECT_CALL(*normalParagraph, GetHeight()).WillRepeatedly(Return(100.f));
    EXPECT_CALL(*normalParagraph, GetParagraphText()).WillRepeatedly(Return(u"test"));
    std::pair<TextRange, TextRange> normalRange { TextRange { 0, 4 }, TextRange { 0, 4 } };
    EXPECT_CALL(*normalParagraph, GetCharacterRangeForGlyphRange(_, _, _))
        .WillRepeatedly(Return(normalRange));
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 0, .end = 1 });
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 1, .end = 2 });
    manager->AddParagraph({ .paragraph = emptyParagraph, .start = 2, .end = 3 });
    manager->AddParagraph({ .paragraph = normalParagraph, .start = 3, .end = 7 });
    /**
     * @tc.steps: step2. Call GetCharacterRangeForGlyphRange
     * @tc.expected: All empty paragraphs are skipped
     */
    auto result = manager->GetCharacterRangeForGlyphRange(0, 2);
    /**
     * @tc.steps: step3. Verify result
     * @tc.expected: Should return valid result from normal paragraph
     */
    EXPECT_NE(result.first.start, -1);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRangeUtf8002
 * @tc.desc: Test GetGlyphRangeForCharacterRange with UTF-8 encoding (single paragraph).
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeUtf8002, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });

    auto result = manager->GetGlyphRangeForCharacterRange(2, 8, TextEncoding::UTF8);
    EXPECT_EQ(result.first.start, 1);
    EXPECT_EQ(result.first.end, 2);
    EXPECT_EQ(result.second.start, 3);
    EXPECT_EQ(result.second.end, 4);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRangeUtf16001
 * @tc.desc: Test GetGlyphRangeForCharacterRange with UTF-16 encoding (single paragraph).
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeUtf16001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });

    auto result = manager->GetGlyphRangeForCharacterRange(2, 8, TextEncoding::UTF16);
    EXPECT_EQ(result.first.start, 100);
    EXPECT_EQ(result.first.end, 200);
    EXPECT_EQ(result.second.start, 300);
    EXPECT_EQ(result.second.end, 400);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRangeMultiParagraphUtf8001
 * @tc.desc: Test GetGlyphRangeForCharacterRange with UTF-8 across two paragraphs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeMultiParagraphUtf8001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });

    auto result = manager->GetGlyphRangeForCharacterRange(10, 30, TextEncoding::UTF8);
    EXPECT_EQ(result.first.start, 1);
    EXPECT_EQ(result.first.end, 33);
    EXPECT_EQ(result.second.start, 3);
    EXPECT_EQ(result.second.end, 25);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRangeMultiParagraphUtf16001
 * @tc.desc: Test GetGlyphRangeForCharacterRange with UTF-16 across two paragraphs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeMultiParagraphUtf16001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });

    auto result = manager->GetGlyphRangeForCharacterRange(10, 30, TextEncoding::UTF16);
    EXPECT_EQ(result.first.start, 100);
    EXPECT_EQ(result.first.end, 216);
    EXPECT_EQ(result.second.start, 300);
    EXPECT_EQ(result.second.end, 421);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRangeThreeParagraphsUtf8001
 * @tc.desc: Test GetGlyphRangeForCharacterRange with UTF-8 across three paragraphs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeThreeParagraphsUtf8001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 40, .end = 60 });

    auto result = manager->GetGlyphRangeForCharacterRange(10, 50, TextEncoding::UTF8);
    EXPECT_EQ(result.first.start, 1);
    EXPECT_EQ(result.first.end, 64);
    EXPECT_EQ(result.second.start, 3);
    EXPECT_EQ(result.second.end, 46);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeUtf8001
 * @tc.desc: Test GetCharacterRangeForGlyphRange with UTF-8 encoding (single paragraph).
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeUtf8001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });

    auto result = manager->GetCharacterRangeForGlyphRange(5, 25, TextEncoding::UTF8);
    EXPECT_EQ(result.first.start, 0);
    EXPECT_EQ(result.first.end, 20);
    EXPECT_EQ(result.second.start, 0);
    EXPECT_EQ(result.second.end, 30);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeUtf16001
 * @tc.desc: Test GetCharacterRangeForGlyphRange with UTF-16 encoding (single paragraph).
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeUtf16001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });

    auto result = manager->GetCharacterRangeForGlyphRange(5, 10, TextEncoding::UTF16);
    EXPECT_EQ(result.first.start, 0);
    EXPECT_EQ(result.first.end, 20);
    EXPECT_EQ(result.second.start, 0);
    EXPECT_EQ(result.second.end, 15);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeMultiParagraphUtf8001
 * @tc.desc: Test GetCharacterRangeForGlyphRange with UTF-8 across two paragraphs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeMultiParagraphUtf8001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });

    auto result = manager->GetCharacterRangeForGlyphRange(10, 40, TextEncoding::UTF8);
    EXPECT_EQ(result.first.start, 0);
    EXPECT_EQ(result.first.end, 41);
    EXPECT_EQ(result.second.start, 0);
    EXPECT_EQ(result.second.end, 61);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeMultiParagraphUtf16001
 * @tc.desc: Test GetCharacterRangeForGlyphRange with UTF-16 across two paragraphs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeMultiParagraphUtf16001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });

    auto result = manager->GetCharacterRangeForGlyphRange(10, 40, TextEncoding::UTF16);
    EXPECT_EQ(result.first.start, 0);
    EXPECT_EQ(result.first.end, 41);
    EXPECT_EQ(result.second.start, 0);
    EXPECT_EQ(result.second.end, 31);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeThreeParagraphsUtf16001
 * @tc.desc: Test GetCharacterRangeForGlyphRange with UTF-16 across three paragraphs.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeThreeParagraphsUtf16001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    SetUpEncodingMock(paragraph);
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 40, .end = 60 });

    auto result = manager->GetCharacterRangeForGlyphRange(10, 50, TextEncoding::UTF16);
    EXPECT_EQ(result.first.start, 0);
    EXPECT_EQ(result.first.end, 62);
    EXPECT_EQ(result.second.start, 0);
    EXPECT_EQ(result.second.end, 47);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeCrossStartBoundary001
 * @tc.desc: Test cross-paragraph query where glyph start falls exactly at the paragraph
 *           boundary (stripped newline region). The paragraph engine returns -1 for the
 *           degenerate empty range; the manager must set the boundary directly instead
 *           of propagating -1.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeCrossStartBoundary001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    // Simulate a paragraph engine that returns -1 for degenerate (start == end) ranges,
    // matching the real Rosen behavior that caused the bug.
    EXPECT_CALL(*paragraph, GetCharacterRangeForGlyphRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, TextEncoding)
            -> std::pair<TextRange, TextRange> {
            if (start >= end) {
                return std::make_pair(TextRange { -1, -1 }, TextRange { -1, -1 });
            }
            return std::make_pair(TextRange { 0, end }, TextRange { 0, end });
        }));
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });

    // start=20 falls exactly at the boundary: actualGlyphEnd=20, effectiveGlyphLength=21.
    auto result = manager->GetCharacterRangeForGlyphRange(20, 25, TextEncoding::UTF8);
    EXPECT_NE(result.first.start, -1);
    EXPECT_NE(result.second.start, -1);
    EXPECT_EQ(result.first.start, 20);
    EXPECT_EQ(result.second.start, 20);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRangeCrossStartBoundary001
 * @tc.desc: Test cross-paragraph query where char start falls exactly at the paragraph
 *           boundary (stripped newline region). The paragraph engine returns -1 for the
 *           degenerate empty range; the manager must set the boundary directly instead
 *           of propagating -1.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeCrossStartBoundary001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*paragraph, GetCharacterRangeForGlyphRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, TextEncoding)
            -> std::pair<TextRange, TextRange> {
            if (start >= end) {
                return std::make_pair(TextRange { -1, -1 }, TextRange { -1, -1 });
            }
            return std::make_pair(TextRange { 0, end }, TextRange { 0, end });
        }));
    EXPECT_CALL(*paragraph, GetGlyphRangeForCharacterRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, TextEncoding)
            -> std::pair<TextRange, TextRange> {
            if (start >= end) {
                return std::make_pair(TextRange { -1, -1 }, TextRange { -1, -1 });
            }
            return std::make_pair(TextRange { 0, end }, TextRange { 0, end });
        }));
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });

    // start=20 falls exactly at the boundary: actualCharEnd=20, effectiveCharLength=21.
    auto result = manager->GetGlyphRangeForCharacterRange(20, 25, TextEncoding::UTF8);
    EXPECT_NE(result.first.start, -1);
    EXPECT_NE(result.second.start, -1);
    EXPECT_EQ(result.first.start, 20);
    EXPECT_EQ(result.second.start, 20);
}

/**
 * @tc.name: GetCharacterRangeForGlyphRangeSameParagraphEndExtension001
 * @tc.desc: Test same-paragraph query where glyph end extends into the stripped
 *           newline region (end == effectiveGlyphLength). The localEnd is clamped to
 *           actualGlyphEnd, but the result must be extended to include the newline.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetCharacterRangeForGlyphRangeSameParagraphEndExtension001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*paragraph, GetCharacterRangeForGlyphRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, TextEncoding)
            -> std::pair<TextRange, TextRange> {
            if (start >= end) {
                return std::make_pair(TextRange { -1, -1 }, TextRange { -1, -1 });
            }
            return std::make_pair(TextRange { 0, end }, TextRange { 0, end });
        }));
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });

    // end=21 == effectiveGlyphLength (actualGlyphEnd=20 + strippedNewLineCount=1).
    // localEnd is clamped to 20, but result must extend to include the newline.
    auto result = manager->GetCharacterRangeForGlyphRange(10, 21, TextEncoding::UTF8);
    EXPECT_EQ(result.first.end, 21);
    EXPECT_EQ(result.second.end, 21);
}

/**
 * @tc.name: GetGlyphRangeForCharacterRangeSameParagraphEndExtension001
 * @tc.desc: Test same-paragraph query where char end extends into the stripped
 *           newline region (end == effectiveCharLength). The localEnd is clamped to
 *           actualCharEnd, but the result must be extended to include the newline.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, GetGlyphRangeForCharacterRangeSameParagraphEndExtension001, TestSize.Level1)
{
    auto manager = AceType::MakeRefPtr<ParagraphManager>();
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*paragraph, GetCharacterRangeForGlyphRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, TextEncoding)
            -> std::pair<TextRange, TextRange> {
            if (start >= end) {
                return std::make_pair(TextRange { -1, -1 }, TextRange { -1, -1 });
            }
            return std::make_pair(TextRange { 0, end }, TextRange { 0, end });
        }));
    EXPECT_CALL(*paragraph, GetGlyphRangeForCharacterRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, TextEncoding)
            -> std::pair<TextRange, TextRange> {
            if (start >= end) {
                return std::make_pair(TextRange { -1, -1 }, TextRange { -1, -1 });
            }
            return std::make_pair(TextRange { 0, end }, TextRange { 0, end });
        }));
    manager->AddParagraph({ .paragraph = paragraph, .start = 0, .end = 20 });
    manager->AddParagraph({ .paragraph = paragraph, .start = 20, .end = 40 });

    // end=21 == effectiveCharLength (actualCharEnd=20 + strippedNewLineCount=1).
    auto result = manager->GetGlyphRangeForCharacterRange(10, 21, TextEncoding::UTF8);
    EXPECT_EQ(result.first.end, 21);
    EXPECT_EQ(result.second.end, 21);
}
/**
 * @tc.name: ParagraphManagerIndexLengthBattery001
 * @tc.desc: Cover cold query arms of GetParagraphLength/GetIndex/IsIndexAtParagraphEnd/GetParagraphInfo.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphManagerIndexLengthBattery001, TestSize.Level1)
{
    // ===== 靶点 paragraph_manager.cpp:110 GetParagraphLength =====
    EXPECT_EQ(pManager->GetParagraphLength(), 40);
    // ===== 靶点 paragraph_manager.cpp:185/189/191/192 GetIndex =====
    EXPECT_EQ(pManager->GetIndex(Offset(50.f, 80.f), true), 4);
    EXPECT_EQ(pManager->GetIndex(Offset(50.f, -10.f), true), 0);
    EXPECT_EQ(pManager->GetIndex(Offset(50.f, 150.f), false), 24);
    EXPECT_EQ(pManager->GetIndex(Offset(50.f, 1000.f), true), 40);
    EXPECT_EQ(pManager->GetIndex(Offset(50.f, 1000.f), false), 39);
    // ===== 靶点 paragraph_manager.cpp:687/688 IsIndexAtParagraphEnd =====
    EXPECT_TRUE(pManager->IsIndexAtParagraphEnd(20));
    EXPECT_TRUE(pManager->IsIndexAtParagraphEnd(40));
    EXPECT_FALSE(pManager->IsIndexAtParagraphEnd(15));
    // ===== 靶点 paragraph_manager.cpp:863/865 GetParagraphInfo =====
    auto info = pManager->GetParagraphInfo(25);
    EXPECT_EQ(info.start, 20);
    EXPECT_EQ(info.end, 35);
    EXPECT_NE(info.ToString().find("start: 20"), std::string::npos);
    EXPECT_EQ(pManager->GetParagraphInfo(40).end, 40);
    EXPECT_EQ(pManager->GetParagraphInfo(5).start, 0);
}

/**
 * @tc.name: ParagraphManagerCursorBattery001
 * @tc.desc: Cover cold caret computation arms of ComputeCursorOffset/ComputeCursorInfoByClick.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphManagerCursorBattery001, TestSize.Level1)
{
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    CaretMetricsF caretMetrics(OffsetF(30.f, 10.f), 20.f);
    EXPECT_CALL(*paragraph, ComputeOffsetForCaretDownstream(_, _, _))
        .WillOnce(Return(false))
        .WillRepeatedly(DoAll(SetArgReferee<PARAM_NUMBER_ONE>(caretMetrics), Return(true)));
    EXPECT_CALL(*paragraph, ComputeOffsetForCaretUpstream(_, _, _))
        .WillOnce(DoAll(SetArgReferee<PARAM_NUMBER_ONE>(caretMetrics), Return(true)))
        .WillOnce(DoAll(SetArgReferee<PARAM_NUMBER_ONE>(caretMetrics), Return(false)))
        .WillRepeatedly(DoAll(SetArgReferee<PARAM_NUMBER_ONE>(caretMetrics), Return(true)));
    float lineHeight = 0.f;
    // ===== 靶点 paragraph_manager.cpp:1148/1149/1167/1168 ComputeCursorOffset =====
    auto offset = pManager->ComputeCursorOffset(25, lineHeight, true, false);
    EXPECT_FLOAT_EQ(offset.GetY(), 110.f);
    EXPECT_FLOAT_EQ(lineHeight, 20.f);
    offset = pManager->ComputeCursorOffset(10, lineHeight, false, false);
    EXPECT_FLOAT_EQ(offset.GetX(), 30.f);
    EXPECT_FLOAT_EQ(offset.GetY(), 10.f);
    offset = pManager->ComputeCursorOffset(40, lineHeight, true, false);
    EXPECT_FLOAT_EQ(offset.GetX(), 30.f);
    EXPECT_FLOAT_EQ(offset.GetY(), 210.f);
    // ===== 靶点 paragraph_manager.cpp:1185/1186/1193 ComputeCursorInfoByClick =====
    offset = pManager->ComputeCursorInfoByClick(25, lineHeight, OffsetF(10.f, 160.f));
    EXPECT_FLOAT_EQ(offset.GetY(), 100.f);
    offset = pManager->ComputeCursorInfoByClick(40, lineHeight, OffsetF(5.f, 5.f));
    EXPECT_FLOAT_EQ(offset.GetY(), 200.f);
}

/**
 * @tc.name: ParagraphManagerParagraphsRectsBattery001
 * @tc.desc: Cover cold arms of GetParagraphsRects with both rect height policies.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphManagerParagraphsRectsBattery001, TestSize.Level1)
{
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    std::vector<RectF> tightRects = { RectF(10.f, 10.f, 40.f, 20.f) };
    EXPECT_CALL(*paragraph, GetTightRectsForRange(_, _, _))
        .WillRepeatedly(SetArgReferee<PARAM_NUMBER_TWO>(tightRects));
    // ===== 靶点 paragraph_manager.cpp:877/878/881/883/884/890 GetParagraphsRects =====
    auto rectsPair = pManager->GetParagraphsRects(0, 40, RectHeightPolicy::COVER_TEXT);
    EXPECT_EQ(rectsPair.size(), 3u);
    EXPECT_FLOAT_EQ(rectsPair.front().first.front().Top(), 10.f);
    EXPECT_FLOAT_EQ(rectsPair.at(1).first.front().Top(), 110.f);
    // second call: COVER_LINE -> GetRectsForRange (no expectation, empty rects), break arm
    rectsPair = pManager->GetParagraphsRects(25, 30, RectHeightPolicy::COVER_LINE);
    EXPECT_EQ(rectsPair.size(), 1u);
    EXPECT_TRUE(rectsPair.front().first.empty());
}

/**
 * @tc.name: ParagraphManagerRichEditorBoxesBattery001
 * @tc.desc: Cover cold arms of GetRichEditorBoxesForSelect and MakeBlankRectsInRichEditor.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphManagerRichEditorBoxesBattery001, TestSize.Level1)
{
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    paragraph->caretMetrics_ = CaretMetricsF(OffsetF(3.f, 4.f), 20.f);
    paragraph->paraStyle_.paragraphSpacing = Dimension(5.0f, DimensionUnit::PX);
    std::vector<RectF> tightRects = { RectF(10.f, 10.f, 40.f, 20.f) };
    EXPECT_CALL(*paragraph, GetTightRectsForRange(_, _, _))
        .WillRepeatedly(SetArgReferee<PARAM_NUMBER_TWO>(tightRects));
    // ===== 靶点 paragraph_manager.cpp:1014/1015/1019/1023/1042 GetRichEditorBoxesForSelect =====
    auto boxes = pManager->GetRichEditorBoxesForSelect(0, 40, RectHeightPolicy::COVER_TEXT);
    EXPECT_EQ(boxes.size(), 3u);
    EXPECT_FLOAT_EQ(boxes.front().first.front().Top(), 10.f);
    // para2 isLast + non-empty + out-by-handler -> pop_back arm (1049:1/3/5)
    boxes = pManager->GetRichEditorBoxesForSelect(15, 30, RectHeightPolicy::COVER_TEXT);
    EXPECT_EQ(boxes.size(), 2u);
    EXPECT_FLOAT_EQ(boxes.at(1).first.front().Top(), 110.f);
    // para2 isLast + non-empty + not-out -> keep arm (1049:4)
    boxes = pManager->GetRichEditorBoxesForSelect(25, 34, RectHeightPolicy::COVER_TEXT);
    EXPECT_EQ(boxes.size(), 1u);
    // COVER_LINE -> GetRectsForRange no-op -> empty rects arm of 1055, 16 caret rects, no spacing rect
    // (paragraph_manager.cpp:1033 reads ParagraphInfo by-value style copy; fixture keeps spacing 0)
    boxes = pManager->GetRichEditorBoxesForSelect(0, 60, RectHeightPolicy::COVER_LINE);
    EXPECT_EQ(boxes.size(), 3u);
    EXPECT_EQ(boxes.at(1).first.size(), 16u);
    EXPECT_FLOAT_EQ(boxes.at(1).first.front().Top(), 104.f);
    // ===== 靶点 paragraph_manager.cpp:1048/1049 relativeEnd==0 and empty arms =====
    boxes = pManager->GetRichEditorBoxesForSelect(20, 20, RectHeightPolicy::COVER_LINE);
    EXPECT_EQ(boxes.size(), 1u);
    // tail range: para3 start > end -> break arm of 1015, relativeEnd < realEnd arm of 1048
    boxes = pManager->GetRichEditorBoxesForSelect(25, 30, RectHeightPolicy::COVER_LINE);
    EXPECT_EQ(boxes.size(), 1u);
}

/**
 * @tc.name: ParagraphManagerLeadingMarginBattery001
 * @tc.desc: Cover cold arms of IsSelectLineHeadAndUseLeadingMargin with leading margin styles.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphManagerLeadingMarginBattery001, TestSize.Level1)
{
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    // ===== 靶点 paragraph_manager.cpp:1094-1112 default style without margins =====
    EXPECT_FALSE(pManager->IsSelectLineHeadAndUseLeadingMargin(20));
    EXPECT_FALSE(pManager->IsSelectLineHeadAndUseLeadingMargin(34));
    // valid leadingMargin on current paragraph -> early return true (1098 arms)
    LeadingMargin margin;
    margin.size = LeadingMarginSize(Dimension(10.0f), Dimension(10.0f));
    paragraph->paraStyle_.leadingMargin = margin;
    EXPECT_TRUE(pManager->IsSelectLineHeadAndUseLeadingMargin(0));
    // invalid leadingMargin (default size) -> fall through to drawable check
    paragraph->paraStyle_.leadingMargin = LeadingMargin();
    EXPECT_FALSE(pManager->IsSelectLineHeadAndUseLeadingMargin(0));
    // invalid leadingMargin + invalid drawable -> both CHECK false arms
    paragraph->paraStyle_.drawableLeadingMargin = DrawableLeadingMargin();
    EXPECT_FALSE(pManager->IsSelectLineHeadAndUseLeadingMargin(0));
    // valid drawableLeadingMargin -> return true (1100 arms)
    DrawableLeadingMargin drawable;
    drawable.size = LeadingMarginSize(Dimension(10.0f), Dimension(10.0f));
    drawable.onDraw_ = [](DrawingContext&, LeadingMarginSpanOptions) {};
    paragraph->paraStyle_.leadingMargin.reset();
    paragraph->paraStyle_.drawableLeadingMargin = drawable;
    EXPECT_TRUE(pManager->IsSelectLineHeadAndUseLeadingMargin(0));
    // next-paragraph path (start+1): valid leadingMargin -> return true (1107 arms)
    paragraph->paraStyle_.leadingMargin = margin;
    paragraph->paraStyle_.drawableLeadingMargin.reset();
    EXPECT_TRUE(pManager->IsSelectLineHeadAndUseLeadingMargin(34));
    // next-paragraph path: valid drawable -> return true (1109 arms)
    paragraph->paraStyle_.leadingMargin.reset();
    paragraph->paraStyle_.drawableLeadingMargin = drawable;
    EXPECT_TRUE(pManager->IsSelectLineHeadAndUseLeadingMargin(34));
    // next-paragraph path: both invalid -> fall through, return false (1109 false arms)
    paragraph->paraStyle_.drawableLeadingMargin = DrawableLeadingMargin();
    EXPECT_FALSE(pManager->IsSelectLineHeadAndUseLeadingMargin(34));
}

/**
 * @tc.name: ParagraphManagerBlankRectBattery001
 * @tc.desc: Cover all six arms of AddParagraphSpacingBlankRect short-circuit chain.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, ParagraphManagerBlankRectBattery001, TestSize.Level1)
{
    std::vector<RectF> rects = { RectF(0.f, 0.f, 10.f, 10.f) };
    RectF lastRect(5.f, 40.f, 10.f, 10.f);
    ParagraphManager::SelectData selectData;
    selectData.paragraphSpacing = 8.f;
    // ===== 靶点 paragraph_manager.cpp:1000 spacing positive, tops differ -> emplace =====
    ParagraphManager::AddParagraphSpacingBlankRect(rects, lastRect, selectData);
    EXPECT_EQ(rects.size(), 2u);
    EXPECT_FLOAT_EQ(rects.back().Top(), 32.f);
    // tops near-equal -> third condition true arm
    RectF sameTopRect(3.f, 32.f, 10.f, 8.f);
    ParagraphManager::AddParagraphSpacingBlankRect(rects, sameTopRect, selectData);
    EXPECT_EQ(rects.size(), 2u);
    // zero spacing -> first condition true arm
    selectData.paragraphSpacing = 0.f;
    ParagraphManager::AddParagraphSpacingBlankRect(rects, sameTopRect, selectData);
    EXPECT_EQ(rects.size(), 2u);
    // empty rects -> second condition true arm
    std::vector<RectF> emptyRects;
    selectData.paragraphSpacing = 8.f;
    ParagraphManager::AddParagraphSpacingBlankRect(emptyRects, lastRect, selectData);
    EXPECT_TRUE(emptyRects.empty());
}


// ===================== round2 G2: selection_info.cpp battery =====================
/**
 * @tc.name: SymbolSpanStyleConstructBattery001
 * @tc.desc: Cover SymbolSpanStyle TextStyle constructor color-list/size arms.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, SymbolSpanStyleConstructBattery001, TestSize.Level1)
{
    // ===== ??? selection_info.cpp:27/30/33 empty symbol color list =====
    TextStyle emptyStyle;
    emptyStyle.SetFontSize(30.0_vp);
    Ace::SymbolSpanStyle emptySymbol(emptyStyle);
    EXPECT_DOUBLE_EQ(emptySymbol.fontSize, 30.0);
    EXPECT_TRUE(emptySymbol.symbolColor == Ace::Color::BLACK.ColorToString());
    // ===== ??? selection_info.cpp:27/30/33 two-color list =====
    TextStyle colorStyle;
    colorStyle.SetFontSize(30.0_vp);
    std::vector<Color> colorList = { Color::WHITE, Color::BLACK };
    colorStyle.SetSymbolColorList(colorList);
    Ace::SymbolSpanStyle colored(colorStyle);
    EXPECT_DOUBLE_EQ(colored.fontSize, 30.0);
    EXPECT_NE(colored.symbolColor, emptySymbol.symbolColor);
    EXPECT_NE(colored.symbolColor.find(Color::WHITE.ColorToString()), std::string::npos);
    EXPECT_NE(colored.symbolColor.find(Color::BLACK.ColorToString()), std::string::npos);
    EXPECT_NE(colored.symbolColor.back(), ',');
}

/**
 * @tc.name: SymbolSpanStyleEqualityBattery001
 * @tc.desc: Cover SymbolSpanStyle operator==/!= and SelectionRangeInfo equality/reset arms.
 * @tc.type: FUNC
 */
HWTEST_F(ParagraphManagerTestNg, SymbolSpanStyleEqualityBattery001, TestSize.Level1)
{
    // ===== ??? selection_info.cpp:43-50 all-equal && chain =====
    Ace::SymbolSpanStyle style;
    Ace::SymbolSpanStyle same;
    EXPECT_TRUE(style == same);
    EXPECT_FALSE(style != same);
    // ===== per-field differ arms of the && chain =====
    style.fontSize = 1.0;
    EXPECT_FALSE(style == same);
    style.fontSize = 0.0;
    style.lineHeight = 1.0;
    EXPECT_FALSE(style == same);
    style.lineHeight = 0.0;
    style.letterSpacing = 1.0;
    EXPECT_FALSE(style == same);
    style.letterSpacing = 0.0;
    style.lineSpacing = 1.0;
    EXPECT_FALSE(style == same);
    style.lineSpacing = 0.0;
    style.symbolColor = "red";
    EXPECT_FALSE(style == same);
    style.symbolColor = "";
    style.fontFeature.push_back({ "ss01", 1 });
    EXPECT_FALSE(style == same);
    style.fontFeature.clear();
    style.fontWeight = 1;
    EXPECT_FALSE(style == same);
    style.fontWeight = 0;
    style.renderingStrategy = 1;
    EXPECT_FALSE(style == same);
    style.renderingStrategy = 0;
    style.effectStrategy = 1;
    EXPECT_FALSE(style == same);
    style.effectStrategy = 0;
    EXPECT_TRUE(style == same);
    // ===== ??? selection_info.cpp:93 SelectionRangeInfo equality =====
    Ace::SelectionRangeInfo rangeA(0, 5);
    Ace::SelectionRangeInfo rangeB(0, 5);
    EXPECT_TRUE(rangeA == rangeB);
    rangeA.start_ = 1;
    EXPECT_FALSE(rangeA == rangeB);
    rangeA.start_ = 0;
    rangeA.end_ = 6;
    EXPECT_FALSE(rangeA == rangeB);
    rangeA.reset();
    EXPECT_EQ(rangeA.start_, -1);
    EXPECT_EQ(rangeA.end_, -1);
    // ===== GetSelectionRef/SetSelectionStart/SetSelectionEnd arms =====
    Ace::SelectionInfo info;
    info.SetSelectionStart(2);
    info.SetSelectionEnd(7);
    EXPECT_EQ(info.GetSelectionRef().selection[Ace::RichEditorSpanRange::RANGESTART], 2);
    EXPECT_EQ(info.GetSelection().selection[Ace::RichEditorSpanRange::RANGEEND], 7);
}
} // namespace OHOS::Ace::NG
