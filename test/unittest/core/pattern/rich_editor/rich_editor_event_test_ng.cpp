/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "test/unittest/core/pattern/rich_editor/rich_editor_common_test_ng.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_clipboard.h"
#include "core/common/text_field_manager_ng.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_model_ng.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_theme.h"
 
using namespace testing;
using namespace testing::ext;
 
namespace OHOS::Ace::NG {
namespace {
bool g_isOnEditChangeCalled = false;
bool g_isAboutToIMEInputCalled = false;
bool g_isAboutToDeleteCalled = false;
bool g_isOnWillChangeCalled = false;
bool g_isOnStyledStringWillChangeCalled = false;
constexpr float TEST_OFFSET_X = 10.0f;
constexpr float TEST_OFFSET_Y = 20.0f;
constexpr float TEST_WIDTH = 100.0f;
constexpr float TEST_HEIGHT = 200.0f;
} // namespace
 
class RichEditorEventTestNg : public RichEditorCommonTestNg {
public:
    void SetUp() override;
    void TearDown() override;
    static void TearDownTestSuite();
    RefPtr<RichEditorPattern> GetRichEditorPattern();
};
 
void RichEditorEventTestNg::SetUp()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    richEditorNode_ = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    richEditorPattern->SetRichEditorController(AceType::MakeRefPtr<RichEditorController>());
    richEditorPattern->GetRichEditorController()->SetPattern(AceType::WeakClaim(AceType::RawPtr(richEditorPattern)));
    richEditorPattern->CreateNodePaintMethod();
    richEditorNode_->GetGeometryNode()->SetContentSize({});
}
 
void RichEditorEventTestNg::TearDown()
{
    richEditorNode_ = nullptr;
    MockParagraph::TearDown();
}
 
void RichEditorEventTestNg::TearDownTestSuite()
{
    TestNG::TearDownTestSuite();
}
 
RefPtr<RichEditorPattern> RichEditorEventTestNg::GetRichEditorPattern()
{
    CHECK_NULL_RETURN(richEditorNode_, nullptr);
    return richEditorNode_->GetPattern<RichEditorPattern>();
}

 /**
 * @tc.name: AddSpanHoverEvent001
 * @tc.desc: test AddSpanHoverEven
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, AddSpanHoverEvent001, TestSize.Level0)
{
    // 0: Get richEditor Node and richEditor Pattern
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->spans_.clear();

    // 1: addImageSpan
    ImageSpanOptions options;
    UserMouseOptions mouseOption;
    UserGestureOptions gestureOption;
    auto gestureFunc = [](GestureEvent& info) -> void {};
    auto hoverFunc = [](bool, HoverInfo& info) -> void {};
    gestureOption.onDoubleClick = gestureFunc;
    mouseOption.onHover = hoverFunc;
    options.userMouseOption = mouseOption;
    options.userGestureOption = gestureOption;
    richEditorPattern->AddImageSpan(options);

    // 2: check doubleClick and hover func.
    EXPECT_EQ(richEditorPattern->spans_.size(), 1);
    auto it = richEditorPattern->spans_.begin();
    auto imageSpanItem = AceType::DynamicCast<ImageSpanItem>(*it);
    ASSERT_NE(imageSpanItem, nullptr);
    EXPECT_NE(imageSpanItem->options.userMouseOption.onHover, nullptr);
    EXPECT_NE(imageSpanItem->options.userGestureOption.onDoubleClick, nullptr);
}

/**
 * @tc.name: HandleBlurEvent001
 * @tc.desc: test HandleBlurEvent
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, HandleBlurEvent001, TestSize.Level0)
{
    // 0: Get richEditor Node and richEditor Pattern.
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto focusHub = richEditorNode_->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);

    // 1: set custom keyboard builder and test blur event.
    auto func = []() {};

    richEditorPattern->customKeyboardBuilder_ = func;
    richEditorPattern->isCustomKeyboardAttached_ = true;
    focusHub->blurReason_ = BlurReason::FRAME_DESTROY;
    richEditorPattern->HandleBlurEvent();

    richEditorPattern->customKeyboardBuilder_ = nullptr;
    richEditorPattern->isCustomKeyboardAttached_ = true;
    focusHub->blurReason_ = BlurReason::FRAME_DESTROY;
    richEditorPattern->HandleBlurEvent();

    richEditorPattern->customKeyboardBuilder_ = func;
    richEditorPattern->isCustomKeyboardAttached_ = true;
    focusHub->blurReason_ = BlurReason::WINDOW_BLUR;
    richEditorPattern->HandleBlurEvent();

    richEditorPattern->customKeyboardBuilder_ = nullptr;
    richEditorPattern->isCustomKeyboardAttached_ = true;
    focusHub->blurReason_ = BlurReason::WINDOW_BLUR;
    richEditorPattern->HandleBlurEvent();

    // 3: check rich editor editing status.
    EXPECT_EQ(richEditorPattern->isEditing_, false);
}

/**
 * @tc.name: HandleBlurEvent002
 * @tc.desc: test HandleBlurEvent
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, HandleBlurEvent002, TestSize.Level0)
{
    auto richEditorPattern = GetRichEditorPattern();
    ASSERT_NE(richEditorPattern, nullptr);
    WeakPtr<Pattern> pattern;
    richEditorPattern->magnifierController_ = nullptr;
    richEditorPattern->textSelector_.Update(3, 4);
    richEditorPattern->HandleBlurEvent();
    EXPECT_FALSE(richEditorPattern->isEditing_);
}

/**
 * @tc.name: RichEditorEventTestNg
 * @tc.desc: test HandleBlurEvent
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, HandleBlurEvent003, TestSize.Level0)
{
    /**
     * @tc.steps: step1. get richEditor pattern.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    /**
     * @tc.steps: step2. add span and select.
     */
    AddSpan(u"test");
    richEditorPattern->textSelector_.Update(1, 3);
    EXPECT_EQ(richEditorPattern->textSelector_.GetTextEnd(), 3);

    /**
     * @tc.step: step3. Request focus and set blurReason_.
     */
    auto focusHub = richEditorNode_->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->RequestFocusImmediately();
    focusHub->blurReason_ = BlurReason::FRAME_DESTROY;

    /**
     * @tc.step: step4. call the callback function.
     */
    auto textFieldManager = AceType::MakeRefPtr<TextFieldManagerNG>();
    MockPipelineContext::GetCurrent()->SetTextFieldManager(textFieldManager);
    richEditorPattern->textDetectEnable_ = true;
    richEditorPattern->HandleBlurEvent();
    EXPECT_EQ(richEditorPattern->textSelector_.baseOffset, -1);
    EXPECT_EQ(richEditorPattern->textSelector_.destinationOffset, -1);
}

/**
 * @tc.name: HandleBlurEvent004
 * @tc.desc: test HandleBlurEvent
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, HandleBlurEvent004, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto textFieldManager = AceType::MakeRefPtr<TextFieldManagerNG>();
    textFieldManager->continueFeature_ = true;
    MockPipelineContext::GetCurrent()->SetTextFieldManager(textFieldManager);
    auto host = richEditorPattern->GetHost();
    auto curFocusHub = host->GetFocusHub();
    curFocusHub->blurReason_ = BlurReason::WINDOW_BLUR;
    auto func = []() {};
    richEditorPattern->customKeyboardBuilder_ = func;
    richEditorPattern->isCustomKeyboardAttached_ = true;

    richEditorPattern->HandleBlurEvent();
    EXPECT_EQ(richEditorPattern->HasConnection(), false);
}

/**
 * @tc.name: HandleBlurEvent005
 * @tc.desc: test HandleBlurEvent
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, HandleBlurEvent005, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto textFieldManager = AceType::MakeRefPtr<TextFieldManagerNG>();
    textFieldManager->continueFeature_ = false;
    MockPipelineContext::GetCurrent()->SetTextFieldManager(textFieldManager);
    auto host = richEditorPattern->GetHost();
    auto func = []() {};
    richEditorPattern->customKeyboardBuilder_ = func;
    richEditorPattern->isCustomKeyboardAttached_ = true;

    richEditorPattern->HandleBlurEvent();
    EXPECT_EQ(richEditorPattern->HasConnection(), false);
}


/**
 * @tc.name: HandleUserGestureEvent001
 * @tc.desc: test HandleUserGestureEvent
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, HandleUserGestureEvent001, TestSize.Level0)
{
    auto richEditorPattern = GetRichEditorPattern();
    ASSERT_NE(richEditorPattern, nullptr);
    AddSpan(EXCEPT_VALUE);
    ASSERT_FALSE(richEditorPattern->spans_.empty());
    auto firstSpanItem = richEditorPattern->spans_.front();
    ASSERT_NE(firstSpanItem, nullptr);
    firstSpanItem->leadingMargin = std::make_optional<NG::LeadingMargin>();
    auto paragraph = MockParagraph::GetOrCreateMockParagraph();
    ASSERT_NE(paragraph, nullptr);
    richEditorPattern->paragraphs_.AddParagraph({ .paragraph = paragraph, .start = 0, .end = 10 });

    std::vector<RectF> rects { RectF(0, 0, 5, 5) };
    EXPECT_CALL(*paragraph, GetRectsForRange(_, _, _)).WillRepeatedly(SetArgReferee<THIRD_PARAM>(rects));
    EXPECT_CALL(*paragraph, GetHeight).WillRepeatedly(Return(50));
    GestureEvent info;
    info.SetLocalLocation(Offset(3, 3));
    richEditorPattern->contentRect_ = RectF(0, 0, 20.0, 20.0);
    auto gestureFunc = [](RefPtr<SpanItem> item, GestureEvent& info) -> bool { return true; };
    EXPECT_TRUE(richEditorPattern->HandleUserGestureEvent(info, std::move(gestureFunc)));
}

/**
 * @tc.name: SetGestureOptions001
 * @tc.desc: test SetGestureOptions
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, SetGestureOptions001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    OHOS::Ace::UserGestureOptions userGestureOptions;
    userGestureOptions.onLongPress = [](GestureEvent& info) {};
    auto spanItem = AceType::MakeRefPtr<SpanItem>();

    richEditorPattern->SetGestureOptions(userGestureOptions, spanItem);

    EXPECT_NE(userGestureOptions.onLongPress, nullptr);
}

/**
 * @tc.name: HandleFocusEvent001
 * @tc.desc: test HandleFocusEvent
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, HandleFocusEvent001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    /**
     * @tc.step: step1. set previewLongPress_ true and false
     */
    richEditorPattern->previewLongPress_ = true;
    richEditorPattern->HandleFocusEvent();

    richEditorPattern->previewLongPress_ = false;

    /**
     * @tc.step: step2. set usingMouseRightButton_ true and false
     */
    richEditorPattern->usingMouseRightButton_ = true;
    richEditorPattern->isLongPress_ = true;
    richEditorPattern->dataDetectorAdapter_->hasClickedMenuOption_ = true;
    richEditorPattern->HandleFocusEvent();

    richEditorPattern->usingMouseRightButton_ = false;
    richEditorPattern->isLongPress_ = true;
    richEditorPattern->dataDetectorAdapter_->hasClickedMenuOption_ = true;
    richEditorPattern->HandleFocusEvent();

    /**
     * @tc.step: step3. set isLongPress_ true and false
     */
    richEditorPattern->usingMouseRightButton_ = true;
    richEditorPattern->isLongPress_ = false;
    richEditorPattern->dataDetectorAdapter_->hasClickedMenuOption_ = true;
    richEditorPattern->HandleFocusEvent();

    richEditorPattern->usingMouseRightButton_ = true;
    richEditorPattern->isLongPress_ = true;
    richEditorPattern->dataDetectorAdapter_->hasClickedMenuOption_ = true;
    richEditorPattern->HandleFocusEvent();

    /**
     * @tc.step: step4. set usingMouseRightButton_, isLongPress_ and hasClickedMenuOption_ true and false
     */
    richEditorPattern->usingMouseRightButton_ = true;
    richEditorPattern->isLongPress_ = true;
    richEditorPattern->dataDetectorAdapter_->hasClickedMenuOption_ = false;
    richEditorPattern->HandleFocusEvent();

    richEditorPattern->usingMouseRightButton_ = false;
    richEditorPattern->isLongPress_ = false;
    richEditorPattern->dataDetectorAdapter_->hasClickedMenuOption_ = true;
    richEditorPattern->HandleFocusEvent();

    richEditorPattern->usingMouseRightButton_ = false;
    richEditorPattern->isLongPress_ = false;
    richEditorPattern->dataDetectorAdapter_->hasClickedMenuOption_ = true;
    richEditorPattern->HandleFocusEvent();

    richEditorPattern->usingMouseRightButton_ = false;
    richEditorPattern->isLongPress_ = false;
    richEditorPattern->dataDetectorAdapter_->hasClickedMenuOption_ = false;
    richEditorPattern->HandleFocusEvent();

    EXPECT_EQ(richEditorPattern->textSelector_.SelectNothing(), true);
}

/**
 * @tc.name: HandleFocusEvent002
 * @tc.desc: test HandleFocusEvent
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, HandleFocusEvent002, TestSize.Level0)
{
    auto richEditorPattern = GetRichEditorPattern();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->isOnlyRequestFocus_ = true;
    auto textFieldManager = AceType::MakeRefPtr<TextFieldManagerNG>();
    MockPipelineContext::GetCurrent()->SetTextFieldManager(textFieldManager);
    richEditorPattern->HandleFocusEvent();
    EXPECT_FALSE(richEditorPattern->isOnlyRequestFocus_);
}

/**
 * @tc.name: GetThumbnailCallback001
 * @tc.desc: test GetThumbnailCallback
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, GetThumbnailCallback001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    auto host = richEditorPattern->GetHost();
    CHECK_NULL_VOID(host);
    auto gestureHub = host->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);

    gestureHub->InitDragDropEvent();
    gestureHub->SetThumbnailCallback(richEditorPattern->GetThumbnailCallback());
    EXPECT_EQ(richEditorPattern->dragNode_, nullptr);
}


/**
 * @tc.name: GetThumbnailCallback002
 * @tc.desc: test GetThumbnailCallback
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, GetThumbnailCallback002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();

    richEditorPattern->InitDragDropEvent();
    EXPECT_EQ(richEditorPattern->dragNode_, nullptr);
}

/**
 * @tc.name: GetThumbnailCallback003
 * @tc.desc: test GetThumbnailCallback
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, GetThumbnailCallback003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();

    richEditorPattern->InitDragDropEvent();
    EXPECT_EQ(richEditorPattern->dragNode_, nullptr);
}

/**
 * @tc.name: GetThumbnailCallback004
 * @tc.desc: test GetThumbnailCallback
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, GetThumbnailCallback004, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->GetThumbnailCallback()(Offset(1.0f, 10.0f));
    EXPECT_EQ(richEditorPattern->dragNode_, nullptr);
}

/**
 * @tc.name: GetThumbnailCallback005
 * @tc.desc: test GetThumbnailCallback
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, GetThumbnailCallback005, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->textSelector_.baseOffset = 0;
    richEditorPattern->textSelector_.destinationOffset = 10;
    richEditorPattern->copyOption_ = CopyOptions::InApp;
    ParagraphManager::ParagraphInfo paragraphInfo;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(0, 0, 100, 20));
        }));
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    richEditorPattern->paragraphs_.paragraphs_.emplace_back(paragraphInfo);
    auto thumbnailCallback = richEditorPattern->GetThumbnailCallback();
    Offset point(10, 10);
    thumbnailCallback(point);
    EXPECT_TRUE(richEditorPattern->textSelector_.IsValid());
}

/**
 * @tc.name: ExpandDefaultResponseRegion001
 * @tc.desc: test ExpandDefaultResponseRegion
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, ExpandDefaultResponseRegion001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    RectF rect(0, 0, 5, 5);
    RectF retRect;
    retRect = richEditorPattern->ExpandDefaultResponseRegion(rect);
    EXPECT_EQ(rect.Width(), retRect.Width());
}

/**
 * @tc.name: IsResponseRegionExpandingNeededForStylus001
 * @tc.desc: test IsResponseRegionExpandingNeededForStylus
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, IsResponseRegionExpandingNeededForStylus001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    TouchEvent touchEvent;
    touchEvent.sourceTool = SourceTool::UNKNOWN;
    bool ret = true;
    ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: IsResponseRegionExpandingNeededForStylus002
 * @tc.desc: test IsResponseRegionExpandingNeededForStylus
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, IsResponseRegionExpandingNeededForStylus002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    TouchEvent touchEvent;
    touchEvent.type = TouchType::UNKNOWN;
    bool ret = true;
    ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: IsResponseRegionExpandingNeededForStylus003
 * @tc.desc: test IsResponseRegionExpandingNeededForStylus
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, IsResponseRegionExpandingNeededForStylus003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    TouchEvent touchEvent;
    touchEvent.sourceTool = SourceTool::PEN;
    touchEvent.type = TouchType::DOWN;
    bool ret = false;
    ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_TRUE(ret);
}

/**
 * @tc.name: IsResponseRegionExpandingNeededForStylus004
 * @tc.desc: test IsResponseRegionExpandingNeededForStylus
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, IsResponseRegionExpandingNeededForStylus004, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    TouchEvent touchEvent;
    touchEvent.sourceTool = SourceTool::PEN;
    touchEvent.type = TouchType::UNKNOWN;
    bool ret = true;
    ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: IsResponseRegionExpandingNeededForStylus005
 * @tc.desc: test IsResponseRegionExpandingNeededForStylus
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, IsResponseRegionExpandingNeededForStylus005, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->GetHost()->GetFocusHub()->SetFocusType(FocusType::DISABLE);
    TouchEvent touchEvent;
    touchEvent.sourceTool = SourceTool::PEN;
    touchEvent.type = TouchType::DOWN;
    bool ret = true;
    ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: IsResponseRegionExpandingNeededForStylus006
 * @tc.desc: test testInput text IsResponseRegionExpandingNeededForStylus001
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, IsResponseRegionExpandingNeededForStylus006, TestSize.Level0)
{
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    TouchEvent touchEvent;
    touchEvent.type = TouchType::DOWN;
    touchEvent.x = 10;
    touchEvent.y = 10;
    auto ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_FALSE(ret);
    touchEvent.sourceTool = SourceTool::PEN;
    ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_TRUE(ret);
    touchEvent.sourceTool = SourceTool::FINGER;
    touchEvent.type = TouchType::MOVE;
    ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_FALSE(ret);
    touchEvent.sourceTool = SourceTool::PEN;
    touchEvent.type = TouchType::MOVE;
    ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_FALSE(ret);
    touchEvent.type = TouchType::DOWN;
    touchEvent.sourceTool = SourceTool::PEN;
    EXPECT_TRUE(richEditorNode_->IsVisible());
    richEditorNode_->layoutProperty_->OnVisibilityUpdate(VisibleType::INVISIBLE);
    EXPECT_FALSE(richEditorNode_->IsVisible());
    ret = richEditorPattern->IsResponseRegionExpandingNeededForStylus(touchEvent);
    EXPECT_FALSE(ret);
}

/**
 * @tc.name: RichEditorEventHub001
 * @tc.desc: test get insert
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, RichEditorEventHub001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. set insert value
     */
    RichEditorInsertValue insertValueInfo;
    insertValueInfo.SetInsertOffset(1);
    insertValueInfo.SetInsertValue(INIT_VALUE_1);
    /**
     * @tc.steps: step2. get insert value
     */
    EXPECT_EQ(insertValueInfo.GetInsertOffset(), 1);
    EXPECT_EQ(insertValueInfo.GetInsertValue(), INIT_VALUE_1);
}

/**
 * @tc.name: RichEditorEventHub002
 * @tc.desc: test span result
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, RichEditorEventHub002, TestSize.Level0)
{
    /**
     * @tc.steps: step1. set span result
     */
    RichEditorAbstractSpanResult result;
    FONT_FEATURES_LIST fontFeature;
    RefPtr<ResourceObject> valueResource;
    SymbolSpanStyle symbolSpanStyle = SymbolSpanStyle(TEXT_STYLE_1);

    result.SetSpanRangeEnd(1);
    result.SetFontFeature(fontFeature);
    result.SetLineHeight(20.0);
    result.SetLetterspacing(20.0);
    result.SetValueResource(valueResource);
    result.SetValueString(TEST_STR);
    result.SetSymbolSpanStyle(symbolSpanStyle);
    result.SetTextDecoration(TextDecoration::UNDERLINE);
    result.SetColor("");

    /**
     * @tc.steps: step2. get span result
     */
    EXPECT_EQ(result.GetSpanRangeEnd(), 1);
    EXPECT_EQ(result.GetFontFeatures(), fontFeature);
    EXPECT_EQ(result.GetLineHeight(), 20.0);
    EXPECT_EQ(result.GetLetterspacing(), 20.0);
    EXPECT_EQ(result.GetFontColor(), "");
    EXPECT_EQ(result.GetFontSize(), 0);
    EXPECT_EQ(result.GetValueResource(), valueResource);
    EXPECT_EQ(result.GetValueString(), TEST_STR);
    EXPECT_EQ(result.GetSymbolSpanStyle().lineHeight, 0.0);
    EXPECT_EQ(result.GetSymbolSpanStyle(), SymbolSpanStyle(TEXT_STYLE_1));
    EXPECT_EQ(result.GetFontWeight(), 0);
    EXPECT_EQ(result.GetFontFamily(), "");
    EXPECT_EQ(result.GetTextDecoration(), TextDecoration::UNDERLINE);
    EXPECT_EQ(result.GetColor(), "");
}

/**
 * @tc.name: RichEditorEventHub003
 * @tc.desc: test edit change event
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, RichEditorEventHub003, TestSize.Level0)
{
    /**
     * @tc.steps: step1. set OnEditingChange func
     */
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();
    auto func = [](bool value) {
        g_isOnEditChangeCalled = value;
    };
    richEditorModel.SetOnEditingChange(std::move(func));

    auto richEditorNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    /**
     * @tc.steps: step2. fire OnEditingChange func
     * @tc.expected: expect g_isOnEditChangeCalled is true
     */
    eventHub->FireOnEditingChange(true);
    EXPECT_EQ(g_isOnEditChangeCalled, true);

    while (!ViewStackProcessor::GetInstance()->elementsStack_.empty()) {
        ViewStackProcessor::GetInstance()->elementsStack_.pop();
    }
}

/**
 * @tc.name: RichEditorEventHub004
 * @tc.desc: test GetDragExtraParams
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, RichEditorEventHub004, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    /**
     * @tc.cases: case. call GetDragExtraParams(), cover branch !extraInfo.empty()
     * @tc.expected: expect return jsonStr is {"extraInfo":"info"}
     */
    auto jsonStr = eventHub->GetDragExtraParams("info", Point(0, 250.f), DragEventType::MOVE);
    EXPECT_EQ(jsonStr, "{\"extraInfo\":\"info\"}");

    /**
     * @tc.cases: case. call GetDragExtraParams(), cover branch type == DragEventType::DROP
     * @tc.expected: expect return jsonStr is {"extraInfo":"info"}
     */
    jsonStr = eventHub->GetDragExtraParams("info", Point(0, 250.f), DragEventType::DROP);
    EXPECT_EQ(jsonStr, "{\"extraInfo\":\"info\"}");

    /**
     * @tc.cases: case. call GetDragExtraParams(), cover branch timestamp_ != 0
     * @tc.expected: expect return jsonStr is {}
     */
    auto timestamp = std::chrono::system_clock::now().time_since_epoch().count();
    eventHub->timestamp_ = timestamp;
    jsonStr = eventHub->GetDragExtraParams("", Point(0, 250.f), DragEventType::DROP);
    EXPECT_EQ(jsonStr, "{}");

    /**
     * @tc.cases: case. call GetDragExtraParams(), cover branch pattern->GetTimestamp() == timestamp_
     * @tc.expected: expect return jsonStr is {"isInComponent":true}
     */
    richEditorPattern->timestamp_ = timestamp;
    jsonStr = eventHub->GetDragExtraParams("", Point(0, 250.f), DragEventType::DROP);
    EXPECT_EQ(jsonStr, "{\"isInComponent\":true}");
    EXPECT_EQ(eventHub->timestamp_, 0);
}

/**
 * @tc.name: RichEditorEventHub005
 * @tc.desc: test fire event
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, RichEditorEventHub005, TestSize.Level0)
{
    /**
     * @tc.steps: step1. init eventHub
     */
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();
    auto richEditorNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    /**
     * @tc.steps: step2. fire event when there is null func
     */
    RichEditorChangeValue value;
    StyledStringChangeValue info;
    TextCommonEvent event;
    eventHub->FireOnDidChange(value);
    eventHub->FireOnCut(event);
    eventHub->FireOnCopy(event);
    EXPECT_FALSE(event.IsPreventDefault());
    EXPECT_TRUE(eventHub->FireOnWillChange(value));
    EXPECT_TRUE(eventHub->FireOnStyledStringWillChange(info));

    /**
     * @tc.steps: step3. FireOnStyledStringDidChange event when callback is null
     */
    EXPECT_FALSE(eventHub->HasOnStyledStringDidChange());
    eventHub->FireOnStyledStringDidChange(info);

    while (!ViewStackProcessor::GetInstance()->elementsStack_.empty()) {
        ViewStackProcessor::GetInstance()->elementsStack_.pop();
    }
}

/**
 * @tc.name: RichEditorEventHub006
 * @tc.desc: test fire event
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, RichEditorEventHub006, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto onPaste = [](OHOS::Ace::NG::TextCommonEvent& event) {
        event.SetPreventDefault(true);
        return;
    };
    auto onCut = [](OHOS::Ace::NG::TextCommonEvent& event) {
        event.SetPreventDefault(false);
        return;
    };
    auto onCopy = [](OHOS::Ace::NG::TextCommonEvent& event) {
        event.SetPreventDefault(true);
        return;
    };
    eventHub->SetOnPaste(onPaste);
    eventHub->SetOnCut(onCut);
    eventHub->SetOnCopy(onCopy);
    TextCommonEvent event;
    EXPECT_FALSE(event.IsPreventDefault());
    eventHub->FireOnPaste(event);
    EXPECT_TRUE(event.IsPreventDefault());
    eventHub->FireOnCut(event);
    EXPECT_FALSE(event.IsPreventDefault());
    eventHub->FireOnCopy(event);
    EXPECT_TRUE(event.IsPreventDefault());
}

/**
 * @tc.name: PreventDefault001
 * @tc.desc: test PreventDefault001 in ImageSpan and TextSpan
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, PreventDefault001, TestSize.Level0)
{
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();
    auto richEditorNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto richEditorController = richEditorPattern->GetRichEditorController();
    ASSERT_NE(richEditorController, nullptr);

    // add imageSpan
    ClearSpan();
    ImageSpanOptions imageSpanOptions;
    GestureEventFunc callback2 = [](GestureEvent& info) {
        info.SetPreventDefault(true);
    };
    imageSpanOptions.userGestureOption.onClick = callback2;
    richEditorController->AddImageSpan(imageSpanOptions);

    /**
     * @tc.steps: step1. Click on imagespan
     */
    GestureEvent info2;
    info2.localLocation_ = Offset(0, 0);
    richEditorPattern->HandleClickEvent(info2);
    EXPECT_FALSE(richEditorPattern->HasFocus());
}

HWTEST_F(RichEditorEventTestNg, HandleLongPressTest001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
 
    GestureEvent info;
    richEditorPattern->touchedFingers_.clear();
    richEditorPattern->HandleLongPress(info);
    EXPECT_EQ(richEditorPattern->caretUpdateType_, CaretUpdateType::NONE);
}
 
HWTEST_F(RichEditorEventTestNg, HandleLongPressTest002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
 
    GestureEvent info;
 
    richEditorPattern->caretUpdateType_ = CaretUpdateType::LONG_PRESSED;
    richEditorPattern->touchedFingers_.clear();
    richEditorPattern->touchedFingers_.insert(0);
    richEditorPattern->selectOverlay_->isHandleMoving_ = false;
    std::list<FingerInfo> fingetList;
    fingetList.push_back(FingerInfo());
    info.SetFingerList(fingetList);
    richEditorPattern->HandleLongPress(info);
    EXPECT_EQ(richEditorPattern->caretUpdateType_, CaretUpdateType::NONE);
 
    richEditorPattern->sourceType_ = SourceType::NONE;
    richEditorPattern->hasUrlSpan_ = true;
    richEditorPattern->HandleLongPress(info);
 
    richEditorPattern->sourceType_ = SourceType::NONE;
    richEditorPattern->hasUrlSpan_ = false;
    richEditorPattern->HandleLongPress(info);
 
    richEditorPattern->sourceType_ = SourceType::MOUSE;
    richEditorPattern->hasUrlSpan_ = true;
    richEditorPattern->HandleLongPress(info);
 
    richEditorPattern->sourceType_ = SourceType::MOUSE;
    richEditorPattern->hasUrlSpan_ = false;
    richEditorPattern->HandleLongPress(info);
}

/**
 * @tc.name: OnWillAttachIME001
 * @tc.desc: test OnWillAttachIME001.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, OnWillAttachIME001, TestSize.Level0)
{
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();
    auto host = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(host, nullptr);
    auto richEditorPattern = host->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    struct ExtraConfig {
        std::string key;
        std::string value;
    };
    IMEAttachCallback attach = [](IMEClient& client) {
        ExtraConfig* extraConfig = new ExtraConfig();
        extraConfig->key = "name";
        extraConfig->value = "test";
        client.extraInfo = AceType::MakeRefPtr<IMEExtraInfo>(extraConfig, [extraConfig]() {
            delete extraConfig;
        });
    };
    richEditorModel.SetOnWillAttachIME(std::move(attach));
    auto clientInfo = richEditorPattern->GetIMEClientInfo();
    richEditorPattern->FireOnWillAttachIME(clientInfo);
    ASSERT_NE(clientInfo.extraInfo, nullptr);
    ASSERT_NE(clientInfo.extraInfo->GetExtraInfo(), nullptr);
    auto parsedConfig = *reinterpret_cast<ExtraConfig*>(clientInfo.extraInfo->GetExtraInfo());
    EXPECT_EQ(parsedConfig.key, "name");
    EXPECT_EQ(parsedConfig.value, "test");
    richEditorModel.SetOnWillAttachIME(nullptr);
    ASSERT_EQ(eventHub->onWillAttachIME_, nullptr);
}

/**
 * @tc.name: OnWillAttachIME002
 * @tc.desc: test OnWillAttachIME002.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, OnWillAttachIME002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    struct ExtraConfig {
        std::string key;
        std::string value;
    };
    IMEAttachCallback attach = [](IMEClient& client) {
        ExtraConfig* extraConfig = new ExtraConfig();
        extraConfig->key = "name";
        extraConfig->value = "test";
        client.extraInfo = AceType::MakeRefPtr<IMEExtraInfo>(extraConfig, [extraConfig]() {
            delete extraConfig;
        });
    };
    RichEditorModelNG::SetOnWillAttachIME(AceType::RawPtr(richEditorNode_), std::move(attach));
    ASSERT_NE(eventHub->onWillAttachIME_, nullptr);
    auto clientInfo = richEditorPattern->GetIMEClientInfo();
    richEditorPattern->FireOnWillAttachIME(clientInfo);
    ASSERT_NE(clientInfo.extraInfo, nullptr);
    ASSERT_NE(clientInfo.extraInfo->GetExtraInfo(), nullptr);
    auto parsedConfig = *reinterpret_cast<ExtraConfig*>(clientInfo.extraInfo->GetExtraInfo());
    EXPECT_EQ(parsedConfig.key, "name");
    EXPECT_EQ(parsedConfig.value, "test");
    RichEditorModelNG::SetOnWillAttachIME(AceType::RawPtr(richEditorNode_), nullptr);
    ASSERT_EQ(eventHub->onWillAttachIME_, nullptr);
}

/**
 * @tc.name: OnFocusNodeChange001
 * @tc.desc: Test OnFocusNodeChange when blockKbInFloatingWindow_ is true
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, OnFocusNodeChange001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    richEditorPattern->blockKbInFloatingWindow_ = true;

    richEditorPattern->OnFocusNodeChange(FocusReason::DEFAULT);
    EXPECT_FALSE(richEditorPattern->blockKbInFloatingWindow_);
}

/**
 * @tc.name: SetStopBackPress001
 * @tc.desc: test SetStopBackPress
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, SetStopBackPress001, TestSize.Level0)
{
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();

    auto richEditorNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    richEditorModel.SetStopBackPress(true);
    EXPECT_TRUE(richEditorPattern->IsStopBackPress());

    richEditorModel.SetStopBackPress(false);
    EXPECT_FALSE(richEditorPattern->IsStopBackPress());
}

/**
 * @tc.name: SetOnCopy001
 * @tc.desc: test SetOnCopy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, SetOnCopy, TestSize.Level0)
{
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();

    auto richEditorNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    auto onCopy = [](OHOS::Ace::NG::TextCommonEvent& event) {
        event.SetPreventDefault(true);
        return;
    };
    auto setOnPaste = [](OHOS::Ace::NG::TextCommonEvent& event) {
        event.SetPreventDefault(false);
        return;
    };

    richEditorModel.SetOnCopy(onCopy);
    richEditorModel.SetOnPaste(setOnPaste);
    TextCommonEvent event;
    eventHub->FireOnCopy(event);
    EXPECT_TRUE(event.IsPreventDefault());
    eventHub->FireOnPaste(event);
    EXPECT_FALSE(event.IsPreventDefault());
}

/**
 * @tc.name: FireAboutToIMEInput001
 * @tc.desc: test FireAboutToIMEInput when aboutToIMEInput_ is null
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToIMEInput001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    // aboutToIMEInput_ is null by default
    RichEditorInsertValue info;
    EXPECT_TRUE(eventHub->FireAboutToIMEInput(info));
}

/**
 * @tc.name: FireAboutToIMEInput002
 * @tc.desc: test FireAboutToIMEInput when callback returns true
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToIMEInput002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    g_isAboutToIMEInputCalled = false;
    auto callback = [](const RichEditorInsertValue& info) {
        g_isAboutToIMEInputCalled = true;
        return true;
    };
    eventHub->SetAboutToIMEInput(std::move(callback));

    RichEditorInsertValue info;
    info.SetInsertOffset(5);
    info.SetInsertValue(INIT_VALUE_1);
    EXPECT_TRUE(eventHub->FireAboutToIMEInput(info));
    EXPECT_TRUE(g_isAboutToIMEInputCalled);
}

/**
 * @tc.name: FireAboutToIMEInput003
 * @tc.desc: test FireAboutToIMEInput when callback returns false
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToIMEInput003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    g_isAboutToIMEInputCalled = false;
    auto callback = [](const RichEditorInsertValue& info) {
        g_isAboutToIMEInputCalled = true;
        return false;
    };
    eventHub->SetAboutToIMEInput(std::move(callback));

    RichEditorInsertValue info;
    EXPECT_FALSE(eventHub->FireAboutToIMEInput(info));
    EXPECT_TRUE(g_isAboutToIMEInputCalled);
}

/**
 * @tc.name: FireAboutToIMEInput004
 * @tc.desc: test SetAboutToIMEInput reset to null, FireAboutToIMEInput returns true
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToIMEInput004, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    auto callback = [](const RichEditorInsertValue& info) { return true; };
    eventHub->SetAboutToIMEInput(std::move(callback));

    // Reset to null
    eventHub->SetAboutToIMEInput(nullptr);
    RichEditorInsertValue info;
    EXPECT_TRUE(eventHub->FireAboutToIMEInput(info));
}

/**
 * @tc.name: FireAboutToDelete001
 * @tc.desc: test FireAboutToDelete when aboutToDelete_ is null
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToDelete001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    // aboutToDelete_ is null by default
    RichEditorDeleteValue info;
    EXPECT_TRUE(eventHub->FireAboutToDelete(info));
}

/**
 * @tc.name: FireAboutToDelete002
 * @tc.desc: test FireAboutToDelete when callback returns true
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToDelete002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    g_isAboutToDeleteCalled = false;
    auto callback = [](const RichEditorDeleteValue& info) {
        g_isAboutToDeleteCalled = true;
        return true;
    };
    eventHub->SetAboutToDelete(std::move(callback));

    RichEditorDeleteValue info;
    info.SetOffset(3);
    info.SetLength(2);
    info.SetRichEditorDeleteDirection(RichEditorDeleteDirection::BACKWARD);
    EXPECT_TRUE(eventHub->FireAboutToDelete(info));
    EXPECT_TRUE(g_isAboutToDeleteCalled);
}

/**
 * @tc.name: FireAboutToDelete003
 * @tc.desc: test FireAboutToDelete when callback returns false
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToDelete003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    g_isAboutToDeleteCalled = false;
    auto callback = [](const RichEditorDeleteValue& info) {
        g_isAboutToDeleteCalled = true;
        return false;
    };
    eventHub->SetAboutToDelete(std::move(callback));

    RichEditorDeleteValue info;
    EXPECT_FALSE(eventHub->FireAboutToDelete(info));
    EXPECT_TRUE(g_isAboutToDeleteCalled);
}

/**
 * @tc.name: FireAboutToDelete004
 * @tc.desc: test SetAboutToDelete reset to null, FireAboutToDelete returns true
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToDelete004, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    auto callback = [](const RichEditorDeleteValue& info) { return true; };
    eventHub->SetAboutToDelete(std::move(callback));

    // Reset to null
    eventHub->SetAboutToDelete(nullptr);
    RichEditorDeleteValue info;
    EXPECT_TRUE(eventHub->FireAboutToDelete(info));
}

/**
 * @tc.name: FireOnWillChange001
 * @tc.desc: test FireOnWillChange when onWillChange_ is null
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnWillChange001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    // onWillChange_ is null by default
    RichEditorChangeValue info;
    EXPECT_TRUE(eventHub->FireOnWillChange(info));
    EXPECT_FALSE(eventHub->HasOnWillChange());
}

/**
 * @tc.name: FireOnWillChange002
 * @tc.desc: test FireOnWillChange when callback returns true
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnWillChange002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    g_isOnWillChangeCalled = false;
    auto callback = [](const RichEditorChangeValue& info) {
        g_isOnWillChangeCalled = true;
        return true;
    };
    eventHub->SetOnWillChange(std::move(callback));

    EXPECT_TRUE(eventHub->HasOnWillChange());

    RichEditorChangeValue info;
    EXPECT_TRUE(eventHub->FireOnWillChange(info));
    EXPECT_TRUE(g_isOnWillChangeCalled);
}

/**
 * @tc.name: FireOnWillChange003
 * @tc.desc: test FireOnWillChange when callback returns false
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnWillChange003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    g_isOnWillChangeCalled = false;
    auto callback = [](const RichEditorChangeValue& info) {
        g_isOnWillChangeCalled = true;
        return false;
    };
    eventHub->SetOnWillChange(std::move(callback));

    EXPECT_TRUE(eventHub->HasOnWillChange());

    RichEditorChangeValue info;
    EXPECT_FALSE(eventHub->FireOnWillChange(info));
    EXPECT_TRUE(g_isOnWillChangeCalled);
}

/**
 * @tc.name: FireOnWillChange004
 * @tc.desc: test SetOnWillChange reset to null
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnWillChange004, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    auto callback = [](const RichEditorChangeValue& info) { return true; };
    eventHub->SetOnWillChange(std::move(callback));
    EXPECT_TRUE(eventHub->HasOnWillChange());

    // Reset to null
    eventHub->SetOnWillChange(nullptr);
    EXPECT_FALSE(eventHub->HasOnWillChange());

    RichEditorChangeValue info;
    EXPECT_TRUE(eventHub->FireOnWillChange(info));
}

/**
 * @tc.name: FireOnStyledStringWillChange001
 * @tc.desc: test FireOnStyledStringWillChange when onStyledStringWillChange_ is null
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnStyledStringWillChange001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    // onStyledStringWillChange_ is null by default
    StyledStringChangeValue info;
    EXPECT_TRUE(eventHub->FireOnStyledStringWillChange(info));
    EXPECT_FALSE(eventHub->HasOnStyledStringWillChange());
}

/**
 * @tc.name: FireOnStyledStringWillChange002
 * @tc.desc: test FireOnStyledStringWillChange when callback returns true
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnStyledStringWillChange002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    g_isOnStyledStringWillChangeCalled = false;
    auto callback = [](const StyledStringChangeValue& info) {
        g_isOnStyledStringWillChangeCalled = true;
        return true;
    };
    eventHub->SetOnStyledStringWillChange(std::move(callback));

    EXPECT_TRUE(eventHub->HasOnStyledStringWillChange());

    StyledStringChangeValue info;
    EXPECT_TRUE(eventHub->FireOnStyledStringWillChange(info));
    EXPECT_TRUE(g_isOnStyledStringWillChangeCalled);
}

/**
 * @tc.name: FireOnStyledStringWillChange003
 * @tc.desc: test FireOnStyledStringWillChange when callback returns false
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnStyledStringWillChange003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    g_isOnStyledStringWillChangeCalled = false;
    auto callback = [](const StyledStringChangeValue& info) {
        g_isOnStyledStringWillChangeCalled = true;
        return false;
    };
    eventHub->SetOnStyledStringWillChange(std::move(callback));

    EXPECT_TRUE(eventHub->HasOnStyledStringWillChange());

    StyledStringChangeValue info;
    EXPECT_FALSE(eventHub->FireOnStyledStringWillChange(info));
    EXPECT_TRUE(g_isOnStyledStringWillChangeCalled);
}

/**
 * @tc.name: FireOnStyledStringWillChange004
 * @tc.desc: test SetOnStyledStringWillChange reset to null
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnStyledStringWillChange004, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    auto callback = [](const StyledStringChangeValue& info) { return true; };
    eventHub->SetOnStyledStringWillChange(std::move(callback));
    EXPECT_TRUE(eventHub->HasOnStyledStringWillChange());

    // Reset to null
    eventHub->SetOnStyledStringWillChange(nullptr);
    EXPECT_FALSE(eventHub->HasOnStyledStringWillChange());

    StyledStringChangeValue info;
    EXPECT_TRUE(eventHub->FireOnStyledStringWillChange(info));
}

/**
 * @tc.name: HasOnStyledStringDidChange001
 * @tc.desc: test HasOnStyledStringDidChange
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, HasOnStyledStringDidChange001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    EXPECT_FALSE(eventHub->HasOnStyledStringDidChange());

    auto callback = [](const StyledStringChangeValue& info) {};
    eventHub->SetOnStyledStringDidChange(std::move(callback));
    EXPECT_TRUE(eventHub->HasOnStyledStringDidChange());

    eventHub->SetOnStyledStringDidChange(nullptr);
    EXPECT_FALSE(eventHub->HasOnStyledStringDidChange());
}

/**
 * @tc.name: FireEventNullCallback001
 * @tc.desc: test Fire* methods with null callback (early return path)
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireEventNullCallback001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    // All callbacks are null by default - verify early return without crash
    eventHub->FireOnReady();
    RichEditorAbstractSpanResult spanResult;
    eventHub->FireOnIMEInputComplete(spanResult);
    TextRange range { 0, 5 };
    eventHub->FireOnDidIMEInput(range);
    eventHub->FireOnDeleteComplete();
    eventHub->FireOnEditingChange(true);
    TextCommonEvent textEvent;
    eventHub->FireOnShare(textEvent);
    RichEditorInsertValue selectInfo;
    eventHub->FireOnSelect(&selectInfo);
    eventHub->FireOnSelectionChange(&selectInfo);
    TextFieldCommonEvent submitEvent;
    eventHub->FireOnSubmit(0, submitEvent);
    IMEClient imeClient;
    eventHub->FireOnWillAttachIME(imeClient);
    SUCCEED();
}

/**
 * @tc.name: FireEventWithCallback001
 * @tc.desc: test Fire* methods with callback set (callback execution path)
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireEventWithCallback001, TestSize.Level0)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool ready = false, imeComplete = false, didIme = false, delComplete = false;
    bool didChange = false, share = false, styledDid = false;
    bool select = false, selChange = false, submit = false;
    eventHub->SetOnReady([&]() { ready = true; });
    eventHub->SetOnIMEInputComplete([&](const RichEditorAbstractSpanResult&) { imeComplete = true; });
    eventHub->SetOnDidIMEInput([&](const TextRange&) { didIme = true; });
    eventHub->SetOnDeleteComplete([&]() { delComplete = true; });
    eventHub->SetOnDidChange([&](const RichEditorChangeValue&) { didChange = true; });
    eventHub->SetOnShare([&](TextCommonEvent&) { share = true; });
    eventHub->SetOnStyledStringDidChange([&](const StyledStringChangeValue&) { styledDid = true; });
    eventHub->SetOnSelect([&](const BaseEventInfo*) { select = true; });
    eventHub->SetOnSelectionChange([&](const BaseEventInfo*) { selChange = true; });
    eventHub->SetOnSubmit([&](int32_t, TextFieldCommonEvent&) { submit = true; });
    eventHub->FireOnReady();
    RichEditorAbstractSpanResult spanResult;
    eventHub->FireOnIMEInputComplete(spanResult);
    TextRange range { 0, 5 };
    eventHub->FireOnDidIMEInput(range);
    eventHub->FireOnDeleteComplete();
    RichEditorChangeValue changeValue;
    eventHub->FireOnDidChange(changeValue);
    TextCommonEvent textEvent;
    eventHub->FireOnShare(textEvent);
    StyledStringChangeValue styledInfo;
    eventHub->FireOnStyledStringDidChange(styledInfo);
    RichEditorInsertValue selectInfo;
    eventHub->FireOnSelect(&selectInfo);
    eventHub->FireOnSelectionChange(&selectInfo);
    TextFieldCommonEvent submitEvent;
    eventHub->FireOnSubmit(0, submitEvent);
    EXPECT_TRUE(ready && imeComplete && didIme && delComplete);
    EXPECT_TRUE(didChange && share && styledDid && select && selChange && submit);
}

/**
 * @tc.name: FireEventReentrancy001
 * @tc.desc: test reentrancy: callback clears member during execution, local copy ensures safety
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireEventReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    // Reentrancy: callback clears member during execution
    // Refactored code uses local copy, so callback should still execute safely
    bool called = false;
    eventHub->SetOnEditingChange([&](bool) {
        called = true;
        eventHub->SetOnEditingChange(nullptr);
    });
    eventHub->FireOnEditingChange(true);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onEditingChange_));
}

/**
 * @tc.name: FireOnIMEInputCompleteReentrancy001
 * @tc.desc: test onIMEInputComplete_ self-destructive callback: callback clears member during
 *           execution, local copy ensures first call succeeds; second call hits null branch
 *           and original callback is NOT triggered.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnIMEInputCompleteReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    // Step 1: Set onIMEInputComplete_ with a self-destructive callback that clears the member
    // during execution. The refactored code uses a local copy, so the callback should still
    // execute safely on the first call.
    bool called = false;
    eventHub->SetOnIMEInputComplete([&](const RichEditorAbstractSpanResult&) {
        // Dynamically set onIMEInputComplete_ to null during execution (self-destructive)
        eventHub->SetOnIMEInputComplete(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onIMEInputComplete_));

    RichEditorAbstractSpanResult spanResult;
    eventHub->FireOnIMEInputComplete(spanResult);

    // Step 2: Verify the original callback WAS triggered on first call (local copy ensures safety)
    EXPECT_TRUE(called);

    // Step 3: Verify the member is now null after self-destructive clearing
    EXPECT_FALSE(static_cast<bool>(eventHub->onIMEInputComplete_));

    // Step 4: Reset the flag and call FireOnIMEInputComplete again.
    // The member is null, so the null/early-return branch should be hit.
    // The original callback should NOT be triggered.
    called = false;
    eventHub->FireOnIMEInputComplete(spanResult);

    // Step 5: Verify the original callback was NOT triggered on the second call.
    // If called is still false (no callback ran), the null-branch logic holds.
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnReadyReentrancy001
 * @tc.desc: test onReady_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnReadyReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnReady([&]() {
        eventHub->SetOnReady(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onReady_));
    eventHub->FireOnReady();
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onReady_));
    called = false;
    eventHub->FireOnReady();
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireAboutToIMEInputReentrancy001
 * @tc.desc: test aboutToIMEInput_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToIMEInputReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetAboutToIMEInput([&](const RichEditorInsertValue&) {
        eventHub->SetAboutToIMEInput(nullptr);
        called = true;
        return true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->aboutToIMEInput_));
    RichEditorInsertValue info;
    EXPECT_TRUE(eventHub->FireAboutToIMEInput(info));
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->aboutToIMEInput_));
    called = false;
    EXPECT_TRUE(eventHub->FireAboutToIMEInput(info));
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnDidIMEInputReentrancy001
 * @tc.desc: test onDidIMEInput_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnDidIMEInputReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnDidIMEInput([&](const TextRange&) {
        eventHub->SetOnDidIMEInput(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onDidIMEInput_));
    TextRange range { 0, 5 };
    eventHub->FireOnDidIMEInput(range);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onDidIMEInput_));
    called = false;
    eventHub->FireOnDidIMEInput(range);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireAboutToDeleteReentrancy001
 * @tc.desc: test aboutToDelete_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireAboutToDeleteReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetAboutToDelete([&](const RichEditorDeleteValue&) {
        eventHub->SetAboutToDelete(nullptr);
        called = true;
        return true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->aboutToDelete_));
    RichEditorDeleteValue deleteValue;
    EXPECT_TRUE(eventHub->FireAboutToDelete(deleteValue));
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->aboutToDelete_));
    called = false;
    EXPECT_TRUE(eventHub->FireAboutToDelete(deleteValue));
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnDeleteCompleteReentrancy001
 * @tc.desc: test onDeleteComplete_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnDeleteCompleteReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnDeleteComplete([&]() {
        eventHub->SetOnDeleteComplete(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onDeleteComplete_));
    eventHub->FireOnDeleteComplete();
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onDeleteComplete_));
    called = false;
    eventHub->FireOnDeleteComplete();
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnWillChangeReentrancy001
 * @tc.desc: test onWillChange_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnWillChangeReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnWillChange([&](const RichEditorChangeValue&) {
        eventHub->SetOnWillChange(nullptr);
        called = true;
        return true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onWillChange_));
    RichEditorChangeValue changeValue;
    EXPECT_TRUE(eventHub->FireOnWillChange(changeValue));
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onWillChange_));
    called = false;
    EXPECT_TRUE(eventHub->FireOnWillChange(changeValue));
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnDidChangeReentrancy001
 * @tc.desc: test onDidChange_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnDidChangeReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnDidChange([&](const RichEditorChangeValue&) {
        eventHub->SetOnDidChange(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onDidChange_));
    RichEditorChangeValue changeValue;
    eventHub->FireOnDidChange(changeValue);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onDidChange_));
    called = false;
    eventHub->FireOnDidChange(changeValue);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnScrollChangeReentrancy001
 * @tc.desc: test onScrollChangeEvent_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnScrollChangeReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnScrollChangeEvent([&](float, float) {
        eventHub->SetOnScrollChangeEvent(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onScrollChangeEvent_));
    eventHub->FireOnScrollChangeEvent(TEST_OFFSET_X, TEST_OFFSET_Y);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onScrollChangeEvent_));
    called = false;
    eventHub->FireOnScrollChangeEvent(TEST_OFFSET_X, TEST_OFFSET_Y);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnContentSizeChangeReentrancy001
 * @tc.desc: test onContentSizeChangeEvent_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnContentSizeChangeReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnContentSizeChange([&](float, float) {
        eventHub->SetOnContentSizeChange(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onContentSizeChangeEvent_));
    eventHub->FireOnContentSizeChange(TEST_WIDTH, TEST_HEIGHT);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onContentSizeChangeEvent_));
    called = false;
    eventHub->FireOnContentSizeChange(TEST_WIDTH, TEST_HEIGHT);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnCutReentrancy001
 * @tc.desc: test onCut_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnCutReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnCut([&](NG::TextCommonEvent&) {
        eventHub->SetOnCut(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onCut_));
    TextCommonEvent event;
    eventHub->FireOnCut(event);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onCut_));
    called = false;
    eventHub->FireOnCut(event);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnCopyReentrancy001
 * @tc.desc: test onCopy_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnCopyReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnCopy([&](NG::TextCommonEvent&) {
        eventHub->SetOnCopy(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onCopy_));
    TextCommonEvent event;
    eventHub->FireOnCopy(event);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onCopy_));
    called = false;
    eventHub->FireOnCopy(event);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnShareReentrancy001
 * @tc.desc: test onShare_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnShareReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnShare([&](NG::TextCommonEvent&) {
        eventHub->SetOnShare(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onShare_));
    TextCommonEvent event;
    eventHub->FireOnShare(event);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onShare_));
    called = false;
    eventHub->FireOnShare(event);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnStyledStringWillChangeReentrancy001
 * @tc.desc: test onStyledStringWillChange_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnStyledStringWillChangeReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnStyledStringWillChange([&](const StyledStringChangeValue&) {
        eventHub->SetOnStyledStringWillChange(nullptr);
        called = true;
        return true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onStyledStringWillChange_));
    StyledStringChangeValue info;
    EXPECT_TRUE(eventHub->FireOnStyledStringWillChange(info));
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onStyledStringWillChange_));
    called = false;
    EXPECT_TRUE(eventHub->FireOnStyledStringWillChange(info));
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnStyledStringDidChangeReentrancy001
 * @tc.desc: test onStyledStringDidChange_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnStyledStringDidChangeReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnStyledStringDidChange([&](const StyledStringChangeValue&) {
        eventHub->SetOnStyledStringDidChange(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onStyledStringDidChange_));
    StyledStringChangeValue info;
    eventHub->FireOnStyledStringDidChange(info);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onStyledStringDidChange_));
    called = false;
    eventHub->FireOnStyledStringDidChange(info);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnSelectReentrancy001
 * @tc.desc: test onSelect_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnSelectReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnSelect([&](const BaseEventInfo*) {
        eventHub->SetOnSelect(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onSelect_));
    RichEditorInsertValue selectInfo;
    eventHub->FireOnSelect(&selectInfo);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onSelect_));
    called = false;
    eventHub->FireOnSelect(&selectInfo);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnSelectionChangeReentrancy001
 * @tc.desc: test OnSelectionChange_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnSelectionChangeReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnSelectionChange([&](const BaseEventInfo*) {
        eventHub->SetOnSelectionChange(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->OnSelectionChange_));
    RichEditorInsertValue selectInfo;
    eventHub->FireOnSelectionChange(&selectInfo);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->OnSelectionChange_));
    called = false;
    eventHub->FireOnSelectionChange(&selectInfo);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnPasteReentrancy001
 * @tc.desc: test onPaste_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnPasteReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnPaste([&](NG::TextCommonEvent&) {
        eventHub->SetOnPaste(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onPaste_));
    TextCommonEvent event;
    eventHub->FireOnPaste(event);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onPaste_));
    called = false;
    eventHub->FireOnPaste(event);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnSubmitReentrancy001
 * @tc.desc: test onSubmit_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnSubmitReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnSubmit([&](int32_t, NG::TextFieldCommonEvent&) {
        eventHub->SetOnSubmit(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onSubmit_));
    TextFieldCommonEvent event;
    eventHub->FireOnSubmit(0, event);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onSubmit_));
    called = false;
    eventHub->FireOnSubmit(0, event);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnWillAttachIMEReantrancy001
 * @tc.desc: test onWillAttachIME_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnWillAttachIMEReantrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnWillAttachIME([&](IMEClient&) {
        eventHub->SetOnWillAttachIME(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onWillAttachIME_));
    IMEClient imeClient;
    eventHub->FireOnWillAttachIME(imeClient);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onWillAttachIME_));
    called = false;
    eventHub->FireOnWillAttachIME(imeClient);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnInputFilterErrorReentrancy001
 * @tc.desc: test onInputFilterError_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnInputFilterErrorReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnInputFilterError([&](const std::u16string&) {
        eventHub->SetOnInputFilterError(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onInputFilterError_));
    eventHub->FireOnInputFilterError(u"test");
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onInputFilterError_));
    called = false;
    eventHub->FireOnInputFilterError(u"test");
    EXPECT_FALSE(called);
}

/**
 * @tc.name: FireOnSecurityStateChangedReentrancy001
 * @tc.desc: test onSecurityStateChanged_ self-destructive callback reentrancy
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, FireOnSecurityStateChangedReentrancy001, TestSize.Level1)
{
    auto eventHub = richEditorNode_->GetPattern<RichEditorPattern>()->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool called = false;
    eventHub->SetOnSecurityStateChange([&](bool) {
        eventHub->SetOnSecurityStateChange(nullptr);
        called = true;
    });
    ASSERT_TRUE(static_cast<bool>(eventHub->onSecurityStateChanged_));
    eventHub->FireOnSecurityStateChanged(true);
    EXPECT_TRUE(called);
    EXPECT_FALSE(static_cast<bool>(eventHub->onSecurityStateChanged_));
    called = false;
    eventHub->FireOnSecurityStateChanged(true);
    EXPECT_FALSE(called);
}

/**
 * @tc.name: CapiContentScroll001
 * @tc.desc: Test CAPI ContentScroll callback set/reset and trigger via HandleContentScroll.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, CapiContentScroll001, TestSize.Level2)
{
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    float receivedX = 0.0f;
    float receivedY = 0.0f;
    auto callback = [&receivedX, &receivedY](float x, float y) {
        receivedX = x;
        receivedY = y;
    };

    // Branch: set callback via ModelNG
    RichEditorModelNG::SetOnContentScroll(richEditorNode_.GetRawPtr(), std::move(callback));
    EXPECT_TRUE(eventHub->HasOnScrollChange());

    // Branch: offset changed — callback triggered
    OffsetF preOffset(0.0f, 0.0f);
    OffsetF curOffset(TEST_OFFSET_X, TEST_OFFSET_Y);
    richEditorPattern->HandleContentScroll(preOffset, curOffset);
    EXPECT_FLOAT_EQ(receivedX, TEST_OFFSET_X);
    EXPECT_FLOAT_EQ(receivedY, TEST_OFFSET_Y);

    // Branch: offset not changed — callback not triggered
    receivedX = 0.0f;
    receivedY = 0.0f;
    richEditorPattern->HandleContentScroll(curOffset, curOffset);
    EXPECT_FLOAT_EQ(receivedX, 0.0f);
    EXPECT_FLOAT_EQ(receivedY, 0.0f);

    // Branch: reset callback — not triggered
    RichEditorModelNG::SetOnContentScroll(richEditorNode_.GetRawPtr(), nullptr);
    EXPECT_FALSE(eventHub->HasOnScrollChange());
    richEditorPattern->HandleContentScroll(preOffset, curOffset);
    EXPECT_FLOAT_EQ(receivedX, 0.0f);
}

/**
 * @tc.name: CapiContentSizeChange001
 * @tc.desc: Test CAPI ContentSizeChange callback set/reset and trigger via HandleContentSizeChange.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorEventTestNg, CapiContentSizeChange001, TestSize.Level2)
{
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);

    float receivedWidth = 0.0f;
    float receivedHeight = 0.0f;
    auto callback = [&receivedWidth, &receivedHeight](float w, float h) {
        receivedWidth = w;
        receivedHeight = h;
    };

    // Branch: set callback via ModelNG
    RichEditorModelNG::SetOnContentSizeChange(richEditorNode_.GetRawPtr(), std::move(callback));
    EXPECT_TRUE(eventHub->HasOnContentSizeChange());

    // Setup mock paragraph with GetTextWidth=30
    auto paragraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*paragraph, GetTextWidth()).WillRepeatedly(Return(30.0f));
    richEditorPattern->paragraphs_.AddParagraph({ .paragraph = paragraph });

    // Branch: textWidth(30) < textRect.Width(100) — callback returns textWidth
    richEditorPattern->lastContentSizeRect_ = RectF(0.0f, 0.0f, 0.0f, 0.0f);
    RectF smallTextRect(0.0f, 0.0f, TEST_WIDTH, TEST_HEIGHT);
    richEditorPattern->HandleContentSizeChange(smallTextRect);
    EXPECT_FLOAT_EQ(receivedWidth, 30.0f);
    EXPECT_FLOAT_EQ(receivedHeight, TEST_HEIGHT);

    // Branch: textWidth(30) >= textRect.Width(20) — callback returns textRect.Width
    receivedWidth = 0.0f;
    receivedHeight = 0.0f;
    richEditorPattern->lastContentSizeRect_ = RectF(0.0f, 0.0f, 0.0f, 0.0f);
    RectF largeTextRect(0.0f, 0.0f, 20.0f, TEST_HEIGHT);
    richEditorPattern->HandleContentSizeChange(largeTextRect);
    EXPECT_FLOAT_EQ(receivedWidth, 20.0f);
    EXPECT_FLOAT_EQ(receivedHeight, TEST_HEIGHT);

    // Branch: size not changed — callback not triggered
    receivedWidth = 0.0f;
    receivedHeight = 0.0f;
    richEditorPattern->HandleContentSizeChange(largeTextRect);
    EXPECT_FLOAT_EQ(receivedWidth, 0.0f);
    EXPECT_FLOAT_EQ(receivedHeight, 0.0f);

    // Branch: reset callback — not triggered
    RichEditorModelNG::SetOnContentSizeChange(richEditorNode_.GetRawPtr(), nullptr);
    EXPECT_FALSE(eventHub->HasOnContentSizeChange());
    richEditorPattern->HandleContentSizeChange(smallTextRect);
    EXPECT_FLOAT_EQ(receivedWidth, 0.0f);
}

// ---------------------------------------------------------------------
// Cases migrated from rich_editor_drag_test_ng.cpp
// (rich_editor_pattern.cpp branch coverage tests)
// ---------------------------------------------------------------------

HWTEST_F(RichEditorEventTestNg, OnWindowHide001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnWindowHide();
    EXPECT_TRUE(true);
}
}