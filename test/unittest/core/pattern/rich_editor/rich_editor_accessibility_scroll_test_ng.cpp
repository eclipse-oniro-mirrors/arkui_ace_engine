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

#include "rich_editor_test_min.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::u16string MULTILINE_TEXT = u"one\ntwo\nthree\nfour\nfive";
constexpr float LINE_HEIGHT = 40.0f;
constexpr float VIEW_HEIGHT = 80.0f;
constexpr float TEXT_HEIGHT = 200.0f;
constexpr float VIEW_WIDTH = 200.0f;
}

class RichEditorAccessibilityScrollTestNg : public RichEditorTestBase {
public:
    void SetUp() override
    {
        RichEditorTestBase::SetUp();
        pattern_ = richEditorNode_->GetPattern<RichEditorPattern>();
        ASSERT_NE(pattern_, nullptr);
        TextSpanOptions options;
        options.value = MULTILINE_TEXT;
        pattern_->GetRichEditorController()->AddTextSpan(options);
        ASSERT_NE(pattern_->GetContentHost(), nullptr);
        pattern_->contentRect_ = RectF(0, 0, VIEW_WIDTH, VIEW_HEIGHT);
        pattern_->frameRect_ = pattern_->contentRect_;
        pattern_->richTextRect_ = RectF(0, 0, VIEW_WIDTH, TEXT_HEIGHT);
        richEditorNode_->GetGeometryNode()->SetFrameSize(SizeF(VIEW_WIDTH, VIEW_HEIGHT));
        richEditorNode_->GetGeometryNode()->SetContentSize(SizeF(VIEW_WIDTH, VIEW_HEIGHT));
        paragraph_ = MockParagraph::GetOrCreateMockParagraph();
        ASSERT_NE(paragraph_, nullptr);
        auto caret = [this](int32_t index, CaretMetricsF& metrics, bool) {
            ++caretQueries_;
            float top = index >= 19 ? lastLineTop_ : 0.0f;
            metrics = { OffsetF(10, top), LINE_HEIGHT };
            return true;
        };
        EXPECT_CALL(*paragraph_, GetHeight()).WillRepeatedly(Invoke([this]() { return textHeight_; }));
        EXPECT_CALL(*paragraph_, GetMaxWidth()).WillRepeatedly(Return(VIEW_WIDTH));
        EXPECT_CALL(*paragraph_, ComputeOffsetForCaretUpstream(_, _, _)).WillRepeatedly(Invoke(caret));
        EXPECT_CALL(*paragraph_, ComputeOffsetForCaretDownstream(_, _, _)).WillRepeatedly(Invoke(caret));
        pattern_->paragraphs_.Reset();
        pattern_->paragraphs_.AddParagraph({ .paragraph = paragraph_, .start = 0,
            .end = static_cast<int32_t>(MULTILINE_TEXT.length()) });
        pattern_->SetAccessibilityAction();
        property_ = richEditorNode_->GetAccessibilityProperty<AccessibilityProperty>();
        ASSERT_NE(property_, nullptr);
        property_->SetAccessibilityFocusState(true);
        pattern_->caretPosition_ = 0;
        pattern_->isRichEditorInit_ = true;
        pattern_->needMoveCaretToContentRect_ = false;
        pattern_->isEditing_ = false;
        richEditorNode_->GetLayoutProperty()->CleanDirty();
        caretQueries_ = 0;
    }

    void TearDown() override
    {
        property_.Reset();
        pattern_.Reset();
        RichEditorTestBase::TearDown();
        paragraph_.Reset();
        MockParagraph::TearDown();
    }

    void FinishLayout(float viewHeight = VIEW_HEIGHT, bool skipMeasure = false)
    {
        auto geometry = AceType::MakeRefPtr<GeometryNode>();
        geometry->SetFrameSize(SizeF(VIEW_WIDTH, viewHeight));
        geometry->SetContentSize(SizeF(VIEW_WIDTH, viewHeight));
        auto wrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
            richEditorNode_, geometry, richEditorNode_->GetLayoutProperty());
        auto algorithm = AceType::MakeRefPtr<RichEditorLayoutAlgorithm>(pattern_);
        algorithm->richTextRect_ = RectF(0, pattern_->richTextRect_.Top(), VIEW_WIDTH, textHeight_);
        wrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algorithm));
        DirtySwapConfig config;
        config.skipMeasure = skipMeasure;
        pattern_->OnDirtyLayoutWrapperSwap(wrapper, config);
    }

    void ExpectLayoutRequested()
    {
        EXPECT_TRUE(pattern_->needMoveCaretToContentRect_);
        EXPECT_NE(richEditorNode_->GetLayoutProperty()->GetPropertyChangeFlag() & PROPERTY_UPDATE_MEASURE, 0);
    }

    void ExpectCaretVisible()
    {
        auto [offset, height] = pattern_->CalculateCaretOffsetAndHeight();
        EXPECT_GE(offset.GetY(), pattern_->contentRect_.Top());
        EXPECT_LE(offset.GetY() + height, pattern_->contentRect_.Bottom());
        EXPECT_EQ(pattern_->GetTextContentLength(), static_cast<int32_t>(MULTILINE_TEXT.length()));
    }

    float lastLineTop_ = 160.0f;
    float textHeight_ = TEXT_HEIGHT;
    int32_t caretQueries_ = 0;
    RefPtr<RichEditorPattern> pattern_;
    RefPtr<AccessibilityProperty> property_;
    RefPtr<MockParagraph> paragraph_;
};

/**
 * @tc.name: SetIndex_001
 * @tc.desc: SetIndex moves the caret to a line below the viewport.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, SetIndex_001, TestSize.Level1)
{
    ASSERT_TRUE(property_->ActActionSetIndex(19));
    EXPECT_EQ(pattern_->GetCaretPosition(), 19);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
    ExpectLayoutRequested();
    FinishLayout();
    EXPECT_FALSE(pattern_->needMoveCaretToContentRect_);
    EXPECT_LT(pattern_->richTextRect_.Top(), 0);
    ExpectCaretVisible();
}

/**
 * @tc.name: SetIndex_002
 * @tc.desc: SetIndex moves the caret to a line above the viewport.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, SetIndex_002, TestSize.Level1)
{
    pattern_->richTextRect_.SetTop(-120);
    pattern_->caretPosition_ = 19;
    ASSERT_TRUE(property_->ActActionSetIndex(0));
    EXPECT_EQ(pattern_->GetCaretPosition(), 0);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), -120);
    ExpectLayoutRequested();
    FinishLayout();
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
    ExpectCaretVisible();
}

/**
 * @tc.name: SetIndex_003
 * @tc.desc: A visible caret does not cause unnecessary scrolling.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, SetIndex_003, TestSize.Level1)
{
    ASSERT_TRUE(property_->ActActionSetIndex(1));
    ExpectLayoutRequested();
    FinishLayout();
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
    ExpectCaretVisible();
}

/**
 * @tc.name: SetIndex_004
 * @tc.desc: Rejected caret movement during preview text must not scroll.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, SetIndex_004, TestSize.Level2)
{
    pattern_->caretPosition_ = 19;
    pattern_->previewTextRecord_.previewContent = u"preview";
    pattern_->previewTextRecord_.previewTextHasStarted = true;
    pattern_->previewTextRecord_.startOffset = 0;
    pattern_->previewTextRecord_.endOffset = 7;
    ASSERT_TRUE(pattern_->IsPreviewTextInputting());
    property_->ActActionSetIndex(0);
    EXPECT_EQ(pattern_->GetCaretPosition(), 19);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
    EXPECT_FALSE(pattern_->needMoveCaretToContentRect_);
    EXPECT_EQ(richEditorNode_->GetLayoutProperty()->GetPropertyChangeFlag() & PROPERTY_UPDATE_MEASURE, 0);
}

/**
 * @tc.name: SetCaretOffset_001
 * @tc.desc: Direct pattern caret placement retains its existing non-scrolling behavior.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, SetCaretOffset_001, TestSize.Level2)
{
    ASSERT_TRUE(pattern_->SetCaretOffset(19));
    EXPECT_EQ(pattern_->GetCaretPosition(), 19);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
}

/**
 * @tc.name: AccessibilityClick_001
 * @tc.desc: A screen-reader activation followed by cursor placement reveals the target line.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, AccessibilityClick_001, TestSize.Level1)
{
    auto focusHub = richEditorNode_->GetOrCreateFocusHub();
    focusHub->SetFocusable(true);
    focusHub->currentFocus_ = true;
    auto gestureHub = richEditorNode_->GetOrCreateGestureEventHub();
    pattern_->InitClickEvent(gestureHub);
    EXPECT_CALL(*paragraph_, GetGlyphIndexByCoordinate(_, _)).WillRepeatedly(Return(0));
    EXPECT_CALL(*paragraph_, GetGlyphPositionAtCoordinate(_))
        .WillRepeatedly(Return(PositionWithAffinity(0, TextAffinity::DOWNSTREAM)));
    ASSERT_TRUE(gestureHub->ActClick());
    auto activate = property_->GetSwitchEditableModeFunc();
    ASSERT_TRUE(activate);
    activate(true);
    ASSERT_TRUE(property_->ActActionSetIndex(19));
    EXPECT_EQ(pattern_->GetCaretPosition(), 19);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
    ExpectLayoutRequested();
    FinishLayout();
    EXPECT_FALSE(pattern_->needMoveCaretToContentRect_);
    EXPECT_LT(pattern_->richTextRect_.Top(), 0);
    ExpectCaretVisible();
}

/**
 * @tc.name: AccessibilityClick_002
 * @tc.desc: Click activation retains the existing scrolling behavior before cursor actions.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, AccessibilityClick_002, TestSize.Level2)
{
    pattern_->richTextRect_.SetTop(-120);
    auto focusHub = richEditorNode_->GetOrCreateFocusHub();
    focusHub->SetFocusable(true);
    focusHub->currentFocus_ = true;
    auto gestureHub = richEditorNode_->GetOrCreateGestureEventHub();
    pattern_->InitClickEvent(gestureHub);
    EXPECT_CALL(*paragraph_, GetGlyphIndexByCoordinate(_, _)).WillRepeatedly(Return(0));
    EXPECT_CALL(*paragraph_, GetGlyphPositionAtCoordinate(_))
        .WillRepeatedly(Return(PositionWithAffinity(0, TextAffinity::DOWNSTREAM)));
    ASSERT_TRUE(gestureHub->ActClick());
    EXPECT_EQ(pattern_->GetCaretPosition(), 0);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
    ExpectCaretVisible();
}

/**
 * @tc.name: DeferredLayout_001
 * @tc.desc: Cursor actions wait for updated paragraph and viewport geometry.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, DeferredLayout_001, TestSize.Level1)
{
    ASSERT_TRUE(property_->ActActionSetIndex(19));
    EXPECT_EQ(caretQueries_, 0);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
    ExpectLayoutRequested();
    lastLineTop_ = 240.0f;
    textHeight_ = 280.0f;
    FinishLayout(120.0f);
    EXPECT_FLOAT_EQ(pattern_->contentRect_.Height(), 120.0f);
    EXPECT_LT(pattern_->richTextRect_.Top(), 0);
    EXPECT_FALSE(pattern_->needMoveCaretToContentRect_);
    ExpectCaretVisible();
}

/**
 * @tc.name: DeferredLayout_002
 * @tc.desc: A cursor request before onReady survives until the first layout.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, DeferredLayout_002, TestSize.Level1)
{
    pattern_->isRichEditorInit_ = false;
    pattern_->contentRect_ = RectF();
    pattern_->richTextRect_ = RectF();
    ASSERT_TRUE(property_->ActActionSetIndex(19));
    EXPECT_EQ(caretQueries_, 0);
    ExpectLayoutRequested();
    FinishLayout();
    EXPECT_TRUE(pattern_->isRichEditorInit_);
    EXPECT_FALSE(pattern_->needMoveCaretToContentRect_);
    ExpectCaretVisible();
}

/**
 * @tc.name: DeferredLayout_003
 * @tc.desc: Repeated requests coalesce with an existing request and are consumed after layout.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, DeferredLayout_003, TestSize.Level1)
{
    pattern_->needMoveCaretToContentRect_ = true;
    pattern_->isEditing_ = true;
    ASSERT_TRUE(property_->ActActionSetIndex(19));
    ASSERT_TRUE(property_->ActActionSetIndex(0));
    ASSERT_TRUE(property_->ActActionSetIndex(19));
    EXPECT_EQ(caretQueries_, 0);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
    ExpectLayoutRequested();
    FinishLayout();
    EXPECT_EQ(pattern_->GetCaretPosition(), 19);
    EXPECT_FALSE(pattern_->needMoveCaretToContentRect_);
    ExpectCaretVisible();
    pattern_->isEditing_ = false;
    auto queries = caretQueries_;
    auto textTop = pattern_->richTextRect_.Top();
    pattern_->MoveCaretOnLayoutSwap();
    EXPECT_EQ(caretQueries_, queries);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), textTop);
}

/**
 * @tc.name: DeferredLayout_004
 * @tc.desc: A skipped measure keeps the cursor request pending for a valid layout.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorAccessibilityScrollTestNg, DeferredLayout_004, TestSize.Level1)
{
    ASSERT_TRUE(property_->ActActionSetIndex(19));
    FinishLayout(VIEW_HEIGHT, true);
    EXPECT_TRUE(pattern_->needMoveCaretToContentRect_);
    EXPECT_EQ(caretQueries_, 0);
    EXPECT_FLOAT_EQ(pattern_->richTextRect_.Top(), 0);
    FinishLayout();
    EXPECT_FALSE(pattern_->needMoveCaretToContentRect_);
    ExpectCaretVisible();
}
} // namespace OHOS::Ace::NG
