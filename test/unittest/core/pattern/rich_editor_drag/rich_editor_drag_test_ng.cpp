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

#include "rich_editor_drag_test_ng.h"

#include "gtest/gtest.h"
#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_canvas_image.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_content_pattern.h"
#include "core/components_ng/pattern/text/span_node.h"
#include "core/components_ng/render/adapter/pixelmap_image.h"
#include "core/components_ng/syntax/for_each_node.h"
#include "frameworks/core/components_ng/pattern/rich_editor_drag/rich_editor_drag_overlay_modifier.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_pattern.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_event_hub.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_layout_property.h"
#include "core/components_ng/pattern/text_field/text_input_response_area.h"
#include "core/components_ng/pattern/text/span/mutable_span_string.h"
#include "core/components_ng/event/input_event_hub.h"
#include "core/components_ng/pattern/linear_layout/row_model_ng.h"
#include "core/common/text_field_manager_ng.h"
#include "core/components_ng/pattern/rich_editor/plain_text_span_string.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "core/components_ng/pattern/dialog/dialog_pattern.h"
#include "base/view_data/view_data_wrap.h"
#include "base/view_data/page_node_info_wrap.h"
#include "base/view_data/ace_auto_fill_error.h"
#include "base/view_data/ace_auto_fill_type.h"
#include "core/components_ng/pattern/text_field/auto_fill_controller.h"
#include "core/components_ng/pattern/text/paragraph_manager.h"
#include "core/components_ng/render/text_effect.h"

#define private public
#define protected public

namespace OHOS::Ace::NG {
namespace {
using namespace testing;
using namespace testing::ext;
constexpr float ROOT_WIDTH = 400.f;
constexpr float ROOT_HEIGHT = 800.f;
const std::string IMAGE_VALUE = "image1";
const std::string BUNDLE_NAME = "bundleName";
const std::string MODULE_NAME = "moduleName";
} // namespace

void RichEditorDragTestNG::SetUpTestSuite()
{
    TestNG::SetUpTestSuite();
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
}

void RichEditorDragTestNG::TearDownTestSuite()
{
    TestNG::TearDownTestSuite();
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void RichEditorDragTestNG::SetUp() {}

void RichEditorDragTestNG::TearDown()
{
    frameNode_ = nullptr;
    pattern_ = nullptr;
    dragNode_ = nullptr;
    dragPattern_ = nullptr;
}

void RichEditorDragTestNG::CreateRichEditor(Callback&& callback, uint32_t childSpanNum)
{
    ViewAbstract::SetWidth(CalcLength(ROOT_WIDTH));
    ViewAbstract::SetHeight(CalcLength(ROOT_HEIGHT));
    RichEditorModelNG model;
    model.Create();
    if (callback) {
        callback(model);
    }
    CreateDragNodeWithImageSpan(childSpanNum);
    FlushUITasks(frameNode_);
}

void RichEditorDragTestNG::CreateDragNodeWithImageSpan(uint32_t childSpanNum)
{
    frameNode_ = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    pattern_ = frameNode_->GetPattern<RichEditorPattern>();
    for (uint32_t index = 0; index < childSpanNum; ++index) {
        AddImageSpan();
    }

    auto children = frameNode_->GetChildren();
    std::list<RefPtr<FrameNode>> imageChildren;
    for (const auto& child : children) {
        auto node = AceType::DynamicCast<FrameNode>(child);
        if (!node) {
            continue;
        }
        auto image = node->GetPattern<ImagePattern>();
        if (image) {
            imageChildren.emplace_back(node);
        }
    }
    pattern_->dragNode_ = RichEditorDragPattern::CreateDragNode(frameNode_, imageChildren);
    dragNode_ = pattern_->dragNode_;
}

void RichEditorDragTestNG::AddImageSpan()
{
    ASSERT_NE(pattern_, nullptr);
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto imageNode = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<ImagePattern>(); });
    auto imageLayoutProperty = imageNode->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(imageLayoutProperty, nullptr);
    ImageSourceInfo imageInfo(IMAGE_VALUE, BUNDLE_NAME, MODULE_NAME);
    imageLayoutProperty->UpdateImageSourceInfo(imageInfo);
    imageNode->MountToParent(frameNode_, frameNode_->children_.size());
    auto spanItem = AceType::MakeRefPtr<ImageSpanItem>();
    spanItem->content = u" ";
    spanItem->placeholderIndex = 0;
    pattern_->spans_.emplace_back(spanItem);
    int32_t spanTextLength = 0;
    for (auto& span : pattern_->spans_) {
        spanTextLength += span->content.length();
        span->position = spanTextLength;
    }
}

void RichEditorDragTestNG::ClearSpan()
{
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    frameNode_->children_.clear();
    pattern_->spans_.clear();
    pattern_->caretPosition_ = 0;
}

/**
 * @tc.name: RichEditorDragTestNG001
 * @tc.desc: Test FolderStackTestNG properties & ToJsonValue.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, RichEditorDragTestNG001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Init FolderStack node with Aniamtion/AutoHalfFold props false, itemId not null.
     */
    CreateRichEditor([](RichEditorModelNG model) { model.SetTextDetectEnable(true); });
    EXPECT_TRUE(true);
}

/**
 * @tc.name: RichEditorDragOverlayModifierTestNG001
 * @tc.desc: Test onDraw.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, RichEditorDragOverlayModifierTestNG001, TestSize.Level0)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    TextDragInfo info;
    auto dragNode = RichEditorDragPattern::CreateDragNode(richEditorNode, info);
    ASSERT_NE(dragNode, nullptr);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(richEditorDragPattern, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    WeakPtr<RichEditorDragPattern> pattern = std::move(richEditorDragPattern);
    WeakPtr<TextPattern> hostPattern = std::move(richEditorPattern);
    auto dragOverlayModifier = AceType::MakeRefPtr<RichEditorDragOverlayModifier>(pattern, hostPattern);
    ASSERT_NE(dragOverlayModifier, nullptr);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));

    DrawingContext context { rsCanvas, 50.0f, 50.0f };

    dragOverlayModifier->onDraw(context);
    dragOverlayModifier->isAnimating_ = true;
    dragOverlayModifier->onDraw(context);
    dragOverlayModifier->type_ = DragAnimType::FLOATING;
    dragOverlayModifier->onDraw(context);

    auto firstHandle = AceType::MakeRefPtr<PropertyRectF>(RectF(10.0f, 10.0f, 10.0f, 10.0f));
    auto secondHandle = AceType::MakeRefPtr<PropertyRectF>(RectF(10.0f, 10.0f, 10.0f, 10.0f));
    auto handleOpacity = AceType::MakeRefPtr<AnimatablePropertyFloat>(5.0f);

    dragOverlayModifier->handleOpacity_ = handleOpacity;
    dragOverlayModifier->firstHandle_ = firstHandle;
    dragOverlayModifier->secondHandle_ = secondHandle;
    dragOverlayModifier->onDraw(context);
    EXPECT_EQ(dragOverlayModifier->handleRadius_->Get(), 0.0f);

    auto selectedBackgroundOpacity = AceType::MakeRefPtr<AnimatablePropertyFloat>(7.0f);
    dragOverlayModifier->selectedBackgroundOpacity_ = selectedBackgroundOpacity;

    dragOverlayModifier->onDraw(context);
    dragOverlayModifier->isAnimating_ = false;
    dragOverlayModifier->onDraw(context);
    dragOverlayModifier->firstHandle_ = nullptr;
    dragOverlayModifier->secondHandle_ = nullptr;
    dragOverlayModifier->onDraw(context);
    EXPECT_EQ(dragOverlayModifier->handleColor_->Get(), Color::BLACK);
}

/**
 * @tc.name: RichEditorDragOverlayModifierTestNG002
 * @tc.desc: Test onDraw.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, RichEditorDragOverlayModifierTestNG002, TestSize.Level0)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    TextDragInfo info;
    auto dragNode = RichEditorDragPattern::CreateDragNode(richEditorNode, info);
    ASSERT_NE(dragNode, nullptr);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(richEditorDragPattern, nullptr);

    WeakPtr<RichEditorDragPattern> pattern = std::move(richEditorDragPattern);
    WeakPtr<TextPattern> hostPattern;
    auto dragOverlayModifier = AceType::MakeRefPtr<RichEditorDragOverlayModifier>(pattern, hostPattern);
    ASSERT_NE(dragOverlayModifier, nullptr);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));

    DrawingContext context { rsCanvas, 50.0f, 50.0f };
    dragOverlayModifier->isAnimating_ = true;

    dragOverlayModifier->type_ = DragAnimType::FLOATING_CANCEL;
    dragOverlayModifier->onDraw(context);
    EXPECT_EQ(dragOverlayModifier->handleOpacity_->Get(), 0.0f);
}

/**
 * @tc.name: RichEditorDragOverlayModifierTestNG003
 * @tc.desc: Test PaintFrameNode.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, RichEditorDragOverlayModifierTestNG003, TestSize.Level0)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    TextDragInfo info;
    auto dragNode = RichEditorDragPattern::CreateDragNode(richEditorNode, info);
    ASSERT_NE(dragNode, nullptr);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(richEditorDragPattern, nullptr);
    richEditorDragPattern->CreateNodePaintMethod();
    ASSERT_NE(richEditorDragPattern->overlayModifier_, nullptr);
    auto richEditorDragOverlayModifier =
        AceType::DynamicCast<RichEditorDragOverlayModifier>(richEditorDragPattern->overlayModifier_);
    ASSERT_NE(richEditorDragOverlayModifier, nullptr);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));

    DrawingContext context { rsCanvas, 50.0f, 50.0f };
    OffsetF Offset = { 1.0f, 1.0f };

    auto imageNode =
        FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG, 2, []() { return AceType::MakeRefPtr<ImagePattern>(); });
    ASSERT_NE(imageNode, nullptr);
    auto imagePattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(imagePattern, nullptr);

    void* voidPtr = static_cast<void*>(new char[0]);
    auto pixelMap = MockPixelMap::CreatePixelMap(voidPtr);
    ASSERT_NE(pixelMap, nullptr);

    auto gestureHub = imageNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    gestureHub->SetPixelMap(pixelMap);

    auto imageLayoutProperty = imagePattern->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(imageLayoutProperty, nullptr);

    imagePattern->image_ = AceType::MakeRefPtr<PixelMapImage>(pixelMap);
    richEditorDragOverlayModifier->PaintImageNode(context, imageNode, imagePattern, Offset);
    richEditorDragOverlayModifier->PaintFrameNode(context, imageNode, imagePattern, Offset);
    EXPECT_FALSE(imageLayoutProperty->GetMarginProperty());

    PaddingProperty testPadding;
    auto marginProperty = std::make_unique<MarginProperty>(std::move(testPadding));
    ASSERT_NE(marginProperty, nullptr);
    imageLayoutProperty->margin_ = std::move(marginProperty);
    richEditorDragOverlayModifier->PaintImageNode(context, imageNode, imagePattern, Offset);
    richEditorDragOverlayModifier->PaintFrameNode(context, imageNode, imagePattern, Offset);
    EXPECT_TRUE(imageLayoutProperty->GetMarginProperty());
}

/**
 * @tc.name: RichEditorDragOverlayModifierTestNG004
 * @tc.desc: Test StartFloatingAnimate.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, RichEditorDragOverlayModifierTestNG004, TestSize.Level0)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    TextDragInfo info;
    auto dragNode = RichEditorDragPattern::CreateDragNode(richEditorNode, info);
    ASSERT_NE(dragNode, nullptr);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(richEditorDragPattern, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    WeakPtr<RichEditorDragPattern> pattern1 = richEditorDragPattern;
    WeakPtr<TextPattern> hostPattern1;
    auto dragOverlayModifier1 = AceType::MakeRefPtr<RichEditorDragOverlayModifier>(pattern1, hostPattern1);
    ASSERT_NE(dragOverlayModifier1, nullptr);
    dragOverlayModifier1->StartFloatingAnimate();
    EXPECT_EQ(dragOverlayModifier1->type_, DragAnimType::FLOATING);

    WeakPtr<RichEditorDragPattern> pattern2 = richEditorDragPattern;
    WeakPtr<TextPattern> hostPattern2 = std::move(richEditorPattern);
    auto dragOverlayModifier2 = AceType::MakeRefPtr<RichEditorDragOverlayModifier>(pattern2, hostPattern2);
    ASSERT_NE(dragOverlayModifier2, nullptr);
    dragOverlayModifier2->StartFloatingAnimate();
    EXPECT_EQ(dragOverlayModifier2->type_, DragAnimType::FLOATING);
}

/**
 * @tc.name: CreateDragNode001
 * @tc.desc: test CreateDragNode
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateDragNode001, TestSize.Level0)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    TextDragInfo info;
    auto textPattern = richEditorNode->GetPattern<TextPattern>();
    ASSERT_NE(textPattern, nullptr);
    std::list<RefPtr<FrameNode>> imageChildren;
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto newFrameNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    auto newAddFrameNodeOne = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    auto newAddFrameNodeTwo = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    imageChildren.push_back(newFrameNode);
    imageChildren.push_back(newAddFrameNodeOne);
    imageChildren.push_back(newAddFrameNodeTwo);
    textPattern->placeholderIndex_ = { 1, 2, 3, 4 };
    textPattern->rectsForPlaceholders_ = { RectF(0.0f, 0.0f, 100.0f, 100.0f) };
    RichEditorDragPattern::CreateDragNode(richEditorNode, imageChildren, info);
    auto dragNode = RichEditorDragPattern::CreateDragNode(richEditorNode, imageChildren, info);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    EXPECT_EQ(richEditorDragPattern->rectsForPlaceholders_.size(), 0);
}

/**
 * @tc.name: CreateDragNode002
 * @tc.desc: test CreateDragNode
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateDragNode002, TestSize.Level0)
{
    auto hostNode =
        FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG, 1, []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(hostNode, nullptr);
    TextDragInfo info;
    auto textPattern = hostNode->GetPattern<TextPattern>();
    ASSERT_NE(textPattern, nullptr);
    std::list<RefPtr<FrameNode>> imageChildren;
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto newFrameNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    auto newAddFrameNodeOne = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    imageChildren.push_back(newFrameNode);
    imageChildren.push_back(newAddFrameNodeOne);
    textPattern->placeholderIndex_ = { 1, 2, 3 };
    textPattern->rectsForPlaceholders_ = { RectF(0.0f, 0.0f, 100.0f, 100.0f), RectF(20.0f, 20.0f, 200.0f, 200.0f),
        RectF(0.0f, 0.0f, 50.0f, 50.0f) };
    textPattern->textSelector_.baseOffset = 0;
    textPattern->textSelector_.destinationOffset = 10;
    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(0, 0, 100, 20));
        }));
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    textPattern->pManager_->paragraphs_.emplace_back(paragraphInfo);
    textPattern->pManager_->paragraphs_.emplace_back(paragraphInfo1);
    auto dragNode = RichEditorDragPattern::CreateDragNode(hostNode, imageChildren, info);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    EXPECT_EQ(richEditorDragPattern->rectsForPlaceholders_.size(), 0);
}

/**
 * @tc.name: CreateDragNode003
 * @tc.desc: test CreateDragNode
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateDragNode003, TestSize.Level0)
{
    auto hostNode =
        FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG, 1, []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(hostNode, nullptr);
    TextDragInfo info;
    auto textPattern = hostNode->GetPattern<TextPattern>();
    ASSERT_NE(textPattern, nullptr);
    std::list<RefPtr<FrameNode>> imageChildren;
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto newFrameNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    auto newAddFrameNodeOne = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    imageChildren.push_back(newFrameNode);
    imageChildren.push_back(newAddFrameNodeOne);
    textPattern->placeholderIndex_ = { 1, 2, 3 };
    textPattern->rectsForPlaceholders_ = { RectF(0.0f, 0.0f, 100.0f, 100.0f), RectF(20.0f, 20.0f, 200.0f, 200.0f),
        RectF(0.0f, 0.0f, 50.0f, 50.0f) };
    textPattern->textSelector_.baseOffset = 0;
    textPattern->textSelector_.destinationOffset = 10;
    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(10, 10, 250, 250));
        }));
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    textPattern->pManager_->paragraphs_.emplace_back(paragraphInfo);
    textPattern->pManager_->paragraphs_.emplace_back(paragraphInfo1);
    auto dragNode = RichEditorDragPattern::CreateDragNode(hostNode, imageChildren, info);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    EXPECT_EQ(richEditorDragPattern->rectsForPlaceholders_.size(), 4);
}

/**
 * @tc.name: CreateDragNode004
 * @tc.desc: test CreateDragNode
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateDragNode004, TestSize.Level0)
{
    auto hostNode = FrameNode::GetOrCreateFrameNode(V2::RICH_EDITOR_ETS_TAG, 1,
        []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(hostNode, nullptr);
    auto richPattern = hostNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richPattern, nullptr);
    std::list<RefPtr<FrameNode>> imageChildren;
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto imageNode = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<ImagePattern>(); });
    auto imageNode1 = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<ImagePattern>(); });
    imageChildren.push_back(imageNode);
    imageChildren.push_back(imageNode1);
    richPattern->placeholderIndex_ = { 1, 2, 3 };
    richPattern->rectsForPlaceholders_ = { RectF(0.0f, 0.0f, 100.0f, 100.0f), RectF(20.0f, 20.0f, 200.0f, 200.0f),
        RectF(0.0f, 0.0f, 50.0f, 50.0f) };
    richPattern->textSelector_.baseOffset = 0;
    richPattern->textSelector_.destinationOffset = 10;
    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(10, 10, 250, 250));
        }));
    const OHOS::Ace::NG::ParagraphStyle expectedStyle;
    mockParagraph->paraStyle_ = expectedStyle;
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    richPattern->paragraphs_.paragraphs_.emplace_back(paragraphInfo);
    richPattern->paragraphs_.paragraphs_.emplace_back(paragraphInfo1);
    TextDragInfo info;
    info.isDragShadowNeeded = false;
    auto dragNode = RichEditorDragPattern::CreateDragNode(hostNode, imageChildren, info);
    ASSERT_NE(dragNode, nullptr);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    EXPECT_FALSE(richEditorDragPattern->info_->dragBackgroundColor.has_value());
    EXPECT_FALSE(richEditorDragPattern->info_->isDragShadowNeeded);
}

/**
 * @tc.name: CreateDragNode005
 * @tc.desc: test CreateDragNode
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateDragNode005, TestSize.Level0)
{
    auto hostNode = FrameNode::GetOrCreateFrameNode(V2::RICH_EDITOR_ETS_TAG, 1,
        []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(hostNode, nullptr);
    auto richPattern = hostNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richPattern, nullptr);
    std::list<RefPtr<FrameNode>> imageChildren;
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto imageNode = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<ImagePattern>(); });
    auto imageNode1 = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<ImagePattern>(); });
    imageChildren.push_back(imageNode);
    imageChildren.push_back(imageNode1);
    richPattern->placeholderIndex_ = { 1, 2, 3 };
    richPattern->rectsForPlaceholders_ = { RectF(0.0f, 0.0f, 100.0f, 100.0f), RectF(20.0f, 20.0f, 200.0f, 200.0f),
        RectF(0.0f, 0.0f, 50.0f, 50.0f) };
    richPattern->textSelector_.baseOffset = 0;
    richPattern->textSelector_.destinationOffset = 10;
    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(10, 10, 250, 250));
        }));
    const OHOS::Ace::NG::ParagraphStyle expectedStyle;
    mockParagraph->paraStyle_ = expectedStyle;
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    richPattern->paragraphs_.paragraphs_.emplace_back(paragraphInfo);
    richPattern->paragraphs_.paragraphs_.emplace_back(paragraphInfo1);
    TextDragInfo info;
    info.isDragShadowNeeded = true;
    info.dragBackgroundColor = Color::RED;
    auto dragNode = RichEditorDragPattern::CreateDragNode(hostNode, imageChildren, info);
    ASSERT_NE(dragNode, nullptr);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    EXPECT_TRUE(richEditorDragPattern->info_->dragBackgroundColor.has_value());
    EXPECT_TRUE(richEditorDragPattern->info_->isDragShadowNeeded);
}

/**
 * @tc.name: InitDragShadow001
 * @tc.desc: test InitDragShadow
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, InitDragShadow001, TestSize.Level0)
{
    auto hostNode = FrameNode::GetOrCreateFrameNode(V2::RICH_EDITOR_ETS_TAG, 1,
        []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(hostNode, nullptr);
    auto richPattern = hostNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richPattern, nullptr);
    richPattern->InitDragShadow(hostNode, nullptr, false, false);
    auto option = hostNode->GetDragPreviewOption();
    EXPECT_TRUE(option.options.shadowPath.empty());
    EXPECT_FALSE(option.options.shadow.has_value());
}

/**
 * @tc.name: CreateDragNodeIsFilled001
 * @tc.desc: test CreateDragNode isFilled when drag background color is not explicitly configured.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateDragNodeIsFilled001, TestSize.Level0)
{
    CreateRichEditor([](RichEditorModelNG model) { model.SetTextDetectEnable(true); });
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    pattern_->textSelector_.baseOffset = 0;
    pattern_->textSelector_.destinationOffset = 10;
    pattern_->paragraphs_.paragraphs_.clear();

    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(10, 10, 250, 250));
        }));
    const OHOS::Ace::NG::ParagraphStyle expectedStyle;
    mockParagraph->paraStyle_ = expectedStyle;
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    pattern_->paragraphs_.paragraphs_.emplace_back(paragraphInfo);
    pattern_->paragraphs_.paragraphs_.emplace_back(paragraphInfo1);

    auto layoutProperty = pattern_->GetLayoutProperty<RichEditorLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->ResetSelectedDragPreviewStyle();
    ASSERT_FALSE(layoutProperty->HasSelectedDragPreviewStyle());

    pattern_->CreateDragNode();
    ASSERT_NE(pattern_->dragNode_, nullptr);
    auto option = frameNode_->GetDragPreviewOption();
    EXPECT_TRUE(option.options.shadow.has_value());
    EXPECT_TRUE(option.options.isFilled);
}

/**
 * @tc.name: CreateDragNodeIsFilled002
 * @tc.desc: test CreateDragNode isFilled when drag background color is explicitly configured.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateDragNodeIsFilled002, TestSize.Level0)
{
    CreateRichEditor([](RichEditorModelNG model) { model.SetTextDetectEnable(true); });
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    pattern_->textSelector_.baseOffset = 0;
    pattern_->textSelector_.destinationOffset = 10;
    pattern_->paragraphs_.paragraphs_.clear();

    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(10, 10, 250, 250));
        }));
    const OHOS::Ace::NG::ParagraphStyle expectedStyle;
    mockParagraph->paraStyle_ = expectedStyle;
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    pattern_->paragraphs_.paragraphs_.emplace_back(paragraphInfo);
    pattern_->paragraphs_.paragraphs_.emplace_back(paragraphInfo1);

    auto layoutProperty = pattern_->GetLayoutProperty<RichEditorLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateSelectedDragPreviewStyle(Color::RED);
    ASSERT_TRUE(layoutProperty->HasSelectedDragPreviewStyle());

    pattern_->CreateDragNode();
    ASSERT_NE(pattern_->dragNode_, nullptr);
    auto option = frameNode_->GetDragPreviewOption();
    EXPECT_TRUE(option.options.shadow.has_value());
    EXPECT_FALSE(option.options.isFilled);
}

/**
 * @tc.name: GetDragImageChildren001
 * @tc.desc: test GetDragImageChildren collects IMAGE_ETS_TAG and PLACEHOLDER_SPAN_ETS_TAG
 *           frame node children only, non-frame child and mismatched tag child are skipped
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, GetDragImageChildren001, TestSize.Level0)
{
    CreateRichEditor([](RichEditorModelNG model) { model.SetTextDetectEnable(true); });
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    auto contentHost = pattern_->GetContentHost();
    ASSERT_NE(contentHost, nullptr);
    pattern_->dragNode_ = nullptr;

    // children order on content host: [TEXT-tag FrameNode, non-FrameNode ForEachNode, IMAGE, PLACEHOLDER_SPAN]
    auto textTagNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<Pattern>(); });
    textTagNode->MountToParent(contentHost);
    auto forEachNode = AceType::MakeRefPtr<ForEachNode>(ElementRegister::GetInstance()->MakeUniqueId());
    forEachNode->MountToParent(contentHost);
    auto imageNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    imageNode->MountToParent(contentHost);
    auto placeholderNode = PlaceholderSpanNode::GetOrCreateSpanNode(V2::PLACEHOLDER_SPAN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<PlaceholderSpanPattern>(); });
    placeholderNode->MountToParent(contentHost);

    pattern_->textSelector_.baseOffset = 0;
    pattern_->textSelector_.destinationOffset = 10;
    pattern_->paragraphs_.paragraphs_.clear();
    // single paragraph so GetTextBoxes returns one selection box: each matched child is collected exactly once
    ParagraphManager::ParagraphInfo paragraphInfo;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(10, 10, 250, 250));
        }));
    const OHOS::Ace::NG::ParagraphStyle expectedStyle;
    mockParagraph->paraStyle_ = expectedStyle;
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    pattern_->paragraphs_.paragraphs_.emplace_back(paragraphInfo);
    // both matched children map to a placeholder rect whose center is inside the selection box
    pattern_->InitSpanImageLayout({ 0, 1 }, { RectF(20, 20, 10, 10), RectF(30, 30, 10, 10) }, OffsetF());

    pattern_->CreateDragNode();
    ASSERT_NE(pattern_->dragNode_, nullptr);
    auto dragPattern = pattern_->dragNode_->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(dragPattern, nullptr);
    const auto& imageChildren = dragPattern->GetImageChildren();
    // TEXT-tag FrameNode and non-FrameNode ForEachNode must be filtered out
    ASSERT_EQ(imageChildren.size(), 2);
    auto iter = imageChildren.begin();
    EXPECT_EQ((*iter)->GetTag(), V2::IMAGE_ETS_TAG);
    EXPECT_EQ((*iter)->GetId(), imageNode->GetId());
    ++iter;
    EXPECT_EQ((*iter)->GetTag(), V2::PLACEHOLDER_SPAN_ETS_TAG);
    EXPECT_EQ((*iter)->GetId(), placeholderNode->GetId());
}

/**
 * @tc.name: GetDragImageChildren002
 * @tc.desc: test GetDragImageChildren returns empty list when content host has no
 *           IMAGE_ETS_TAG/PLACEHOLDER_SPAN_ETS_TAG children, drag node is still created
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, GetDragImageChildren002, TestSize.Level0)
{
    CreateRichEditor([](RichEditorModelNG model) { model.SetTextDetectEnable(true); });
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    auto contentHost = pattern_->GetContentHost();
    ASSERT_NE(contentHost, nullptr);
    pattern_->dragNode_ = nullptr;

    // only non-matching children: TEXT-tag FrameNode and non-FrameNode ForEachNode
    auto textTagNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<Pattern>(); });
    textTagNode->MountToParent(contentHost);
    auto forEachNode = AceType::MakeRefPtr<ForEachNode>(ElementRegister::GetInstance()->MakeUniqueId());
    forEachNode->MountToParent(contentHost);

    pattern_->textSelector_.baseOffset = 0;
    pattern_->textSelector_.destinationOffset = 10;
    pattern_->paragraphs_.paragraphs_.clear();
    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(10, 10, 250, 250));
        }));
    const OHOS::Ace::NG::ParagraphStyle expectedStyle;
    mockParagraph->paraStyle_ = expectedStyle;
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    pattern_->paragraphs_.paragraphs_.emplace_back(paragraphInfo);
    pattern_->paragraphs_.paragraphs_.emplace_back(paragraphInfo1);

    pattern_->CreateDragNode();
    // empty imageChildren: size(0) <= placeholderIndex(0), drag node is created
    ASSERT_NE(pattern_->dragNode_, nullptr);
    auto dragPattern = pattern_->dragNode_->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(dragPattern, nullptr);
    EXPECT_EQ(dragPattern->GetImageChildren().size(), 0);
}

/**
 * @tc.name: GetDragImageChildren003
 * @tc.desc: test GetDragImageChildren collects exactly the IMAGE_ETS_TAG and
 *           PLACEHOLDER_SPAN_ETS_TAG children: collected count(2) exceeds empty
 *           placeholderIndex so CreateDragNode returns null
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, GetDragImageChildren003, TestSize.Level0)
{
    CreateRichEditor([](RichEditorModelNG model) { model.SetTextDetectEnable(true); });
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    auto contentHost = pattern_->GetContentHost();
    ASSERT_NE(contentHost, nullptr);
    pattern_->dragNode_ = nullptr;

    // 1 IMAGE child + 1 PLACEHOLDER_SPAN child, mismatched children are not collected
    auto imageNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    imageNode->MountToParent(contentHost);
    auto placeholderNode = PlaceholderSpanNode::GetOrCreateSpanNode(V2::PLACEHOLDER_SPAN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<PlaceholderSpanPattern>(); });
    placeholderNode->MountToParent(contentHost);
    auto textTagNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<Pattern>(); });
    textTagNode->MountToParent(contentHost);
    auto forEachNode = AceType::MakeRefPtr<ForEachNode>(ElementRegister::GetInstance()->MakeUniqueId());
    forEachNode->MountToParent(contentHost);

    pattern_->textSelector_.baseOffset = 0;
    pattern_->textSelector_.destinationOffset = 10;
    pattern_->paragraphs_.paragraphs_.clear();
    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(10, 10, 250, 250));
        }));
    const OHOS::Ace::NG::ParagraphStyle expectedStyle;
    mockParagraph->paraStyle_ = expectedStyle;
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    pattern_->paragraphs_.paragraphs_.emplace_back(paragraphInfo);
    pattern_->paragraphs_.paragraphs_.emplace_back(paragraphInfo1);
    // placeholderIndex stays empty: collected imageChildren(2) > placeholderIndex(0)

    pattern_->CreateDragNode();
    // imageChildren(2) > placeholderIndex(0) makes RichEditorDragPattern::CreateDragNode return null
    EXPECT_EQ(pattern_->dragNode_, nullptr);
}

/**
 * @tc.name: GetDragImageChildren004
 * @tc.desc: test GetDragImageChildren returns empty list when content host is null
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, GetDragImageChildren004, TestSize.Level0)
{
    CreateRichEditor([](RichEditorModelNG model) { model.SetTextDetectEnable(true); });
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    pattern_->dragNode_ = nullptr;
    pattern_->contentPattern_ = nullptr;

    pattern_->CreateDragNode();
    // null content host: GetDragImageChildren is not reachable, drag node keeps null
    EXPECT_EQ(pattern_->dragNode_, nullptr);
}

/**
 * @tc.name: GetMaxSelectedWidth001
 * @tc.desc: test GetMaxSelectedWidth
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, GetMaxSelectedWidth001, TestSize.Level0)
{
    auto hostNode = FrameNode::GetOrCreateFrameNode(V2::RICH_EDITOR_ETS_TAG, 1,
        []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(hostNode, nullptr);
    auto richPattern = hostNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richPattern, nullptr);
    auto ret = richPattern->GetMaxSelectedWidth();
    EXPECT_EQ(ret, 0.0f);
}

/**
 * @tc.name: RichEditorDragStart001
 * @tc.desc: test dragstart
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, RichEditorDragStart001, TestSize.Level0)
{
    auto hostNode = FrameNode::GetOrCreateFrameNode(V2::RICH_EDITOR_ETS_TAG, 1,
        []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(hostNode, nullptr);
    auto richPattern = hostNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richPattern, nullptr);
    richPattern->HandleDragStart(nullptr, "");
    EXPECT_TRUE(richPattern->isDragSponsor_);
}

/**
 * @tc.name: CreateTextDragData001
 * @tc.desc: Test CreateTextDragData with horizontal scrolling enabled and disabled.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateTextDragData001, TestSize.Level0)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditor = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditor, nullptr);
    auto dragInfo = std::make_shared<TextDragInfo>();
    auto dragPattern = AceType::MakeRefPtr<RichEditorDragPattern>(richEditor, dragInfo);
    RectF textRect(0, 0, 100, 50);
    OffsetF localDragOffset(10.0f, 20.0f);
    OffsetF globalDragOffset(30.0f, 40.0f);
    RectF leftHandler(0, 0, 0, 20);
    RectF rightHandler(100, 0, 0, 20);

    // Branch: GetHorizontalScrolling() is false -> contentLeft_ stays nullopt
    richEditor->isHorizontalScrolling_ = false;
    auto data = dragPattern->CreateTextDragData(
        textRect, localDragOffset, globalDragOffset, leftHandler, rightHandler);
    EXPECT_FALSE(data.contentLeft_.has_value());

    // Branch: GetHorizontalScrolling() is true -> contentLeft_ = contentRect.Left() + offsetXValue
    richEditor->isHorizontalScrolling_ = true;
    richEditor->contentRect_ = RectF(50, 0, 200, 100);
    data = dragPattern->CreateTextDragData(
        textRect, localDragOffset, globalDragOffset, leftHandler, rightHandler);
    EXPECT_TRUE(data.contentLeft_.has_value());
    EXPECT_EQ(data.contentLeft_.value(), 40.0f);
}

/**
 * @tc.name: AdjustHandlers001
 * @tc.desc: Test AdjustHandlers with different handler Y positions and horizontal scrolling states.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, AdjustHandlers001, TestSize.Level0)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditor = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditor, nullptr);
    auto dragInfo = std::make_shared<TextDragInfo>();
    auto dragPattern = AceType::MakeRefPtr<RichEditorDragPattern>(richEditor, dragInfo);
    RectF contentRect(10, 0, 200, 100);

    // Branch: leftHandler.Y != rightHandler.Y && !isHorizontalScrolling -> early return, no adjustment
    richEditor->isHorizontalScrolling_ = false;
    RectF leftHandler(5, 0, 0, 20);
    RectF rightHandler(250, 30, 0, 20);
    dragPattern->AdjustHandlers(contentRect, leftHandler, rightHandler);
    EXPECT_EQ(leftHandler.GetX(), 5.0f);
    EXPECT_EQ(rightHandler.GetX(), 250.0f);

    // Branch: leftHandler.Y == rightHandler.Y -> handlers adjusted to contentRect bounds
    leftHandler = RectF(5, 0, 0, 20);
    rightHandler = RectF(250, 0, 0, 20);
    dragPattern->AdjustHandlers(contentRect, leftHandler, rightHandler);
    EXPECT_EQ(leftHandler.GetX(), 10.0f);
    EXPECT_EQ(rightHandler.GetX(), 210.0f);

    // Branch: leftHandler.Y != rightHandler.Y && isHorizontalScrolling -> handlers adjusted
    richEditor->isHorizontalScrolling_ = true;
    leftHandler = RectF(5, 0, 0, 20);
    rightHandler = RectF(250, 30, 0, 20);
    dragPattern->AdjustHandlers(contentRect, leftHandler, rightHandler);
    EXPECT_EQ(leftHandler.GetX(), 10.0f);
    EXPECT_EQ(rightHandler.GetX(), 210.0f);
}

/**
 * @tc.name: AdjustMaxWidth001
 * @tc.desc: Test AdjustMaxWidth.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, AdjustMaxWidth001, TestSize.Level0)
{
    auto info = std::make_shared<TextDragInfo>();
    RectF contentRect(0.0f, 0.0f, 100.0f, 50.0f);
    std::vector<RectF> boxes;
    float width = 0.0f;

    // Branch: richEditor null
    auto textNode = FrameNode::GetOrCreateFrameNode(
        V2::TEXT_ETS_TAG, 1, []() { return AceType::MakeRefPtr<TextPattern>(); });
    auto textPattern = textNode->GetPattern<TextPattern>();
    auto dragPattern = AceType::MakeRefPtr<RichEditorDragPattern>(textPattern, info);
    dragPattern->AdjustMaxWidth(width, contentRect, boxes);
    EXPECT_EQ(width, 100.0f);

    // Branch: NearZero(maxSelectedWidth) + !isHorizontalScrolling
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 2, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    dragPattern = AceType::MakeRefPtr<RichEditorDragPattern>(richEditorPattern, info);
    info->maxSelectedWidth = 0.0f;
    richEditorPattern->isHorizontalScrolling_ = false;
    width = 0.0f;
    dragPattern->AdjustMaxWidth(width, contentRect, boxes);
    EXPECT_EQ(width, 100.0f);

    // Branch: !NearZero(maxSelectedWidth) + !isHorizontalScrolling
    info->maxSelectedWidth = 200.0f;
    width = 0.0f;
    dragPattern->AdjustMaxWidth(width, contentRect, boxes);
    EXPECT_EQ(width, 200.0f);

    // Branch: NearZero(maxSelectedWidth) + isHorizontalScrolling
    info->maxSelectedWidth = 0.0f;
    richEditorPattern->isHorizontalScrolling_ = true;
    width = 0.0f;
    dragPattern->AdjustMaxWidth(width, contentRect, boxes);
    EXPECT_EQ(width, 100.0f);

    // Branch: !NearZero(maxSelectedWidth) + isHorizontalScrolling
    info->maxSelectedWidth = 200.0f;
    width = 0.0f;
    dragPattern->AdjustMaxWidth(width, contentRect, boxes);
    EXPECT_EQ(width, 100.0f);
}

/**
 * @tc.name: RichEditorDragOverlayModifierTestNG005
 * @tc.desc: Test PaintImage when imageChildren size exceeds rectsForPlaceholders size
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, RichEditorDragOverlayModifierTestNG005, TestSize.Level1)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    TextDragInfo info;
    auto dragNode = RichEditorDragPattern::CreateDragNode(richEditorNode, info);
    ASSERT_NE(dragNode, nullptr);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(richEditorDragPattern, nullptr);
    richEditorDragPattern->CreateNodePaintMethod();
    ASSERT_NE(richEditorDragPattern->overlayModifier_, nullptr);
    auto richEditorDragOverlayModifier =
        AceType::DynamicCast<RichEditorDragOverlayModifier>(richEditorDragPattern->overlayModifier_);
    ASSERT_NE(richEditorDragOverlayModifier, nullptr);

    auto* stack = ViewStackProcessor::GetInstance();
    std::list<RefPtr<FrameNode>> imageChildren;
    auto imageNode1 = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    auto imageNode2 = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    auto imageNode3 = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    imageChildren.push_back(imageNode1);
    imageChildren.push_back(imageNode2);
    imageChildren.push_back(imageNode3);

    std::vector<RectF> rectsForPlaceholders = { RectF(0.0f, 0.0f, 100.0f, 100.0f) };
    richEditorDragPattern->InitSpanImageLayout(imageChildren, rectsForPlaceholders);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));

    DrawingContext context { rsCanvas, 50.0f, 50.0f };
    richEditorDragOverlayModifier->PaintImage(context);
    // The test verifies that PaintImage does not crash when imageChildren size exceeds rectsForPlaceholders size
    EXPECT_TRUE(true);
}

/**
 * @tc.name: CreateDragNode006
 * @tc.desc: test CreateDragNode when placeholderIndex contains negative index
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateDragNode006, TestSize.Level1)
{
    auto hostNode =
        FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG, 1, []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(hostNode, nullptr);
    TextDragInfo info;
    auto textPattern = hostNode->GetPattern<TextPattern>();
    ASSERT_NE(textPattern, nullptr);
    std::list<RefPtr<FrameNode>> imageChildren;
    auto* stack = ViewStackProcessor::GetInstance();
    auto imageNode = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    auto imageNode1 = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    imageChildren.push_back(imageNode);
    imageChildren.push_back(imageNode1);
    textPattern->placeholderIndex_ = { -1, 1 };
    textPattern->rectsForPlaceholders_ = { RectF(0.0f, 0.0f, 100.0f, 100.0f), RectF(20.0f, 20.0f, 200.0f, 200.0f) };
    textPattern->textSelector_.baseOffset = 0;
    textPattern->textSelector_.destinationOffset = 10;
    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(0, 0, 100, 20));
        }));
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    textPattern->pManager_->paragraphs_.emplace_back(paragraphInfo);
    textPattern->pManager_->paragraphs_.emplace_back(paragraphInfo1);
    auto dragNode = RichEditorDragPattern::CreateDragNode(hostNode, imageChildren, info);
    EXPECT_NE(dragNode, nullptr);
}

/**
 * @tc.name: CreateDragNode007
 * @tc.desc: test CreateDragNode when imageChildren size exceeds rectsForPlaceholders size
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, CreateDragNode007, TestSize.Level1)
{
    auto hostNode =
        FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG, 1, []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(hostNode, nullptr);
    TextDragInfo info;
    auto textPattern = hostNode->GetPattern<TextPattern>();
    ASSERT_NE(textPattern, nullptr);
    std::list<RefPtr<FrameNode>> imageChildren;
    auto* stack = ViewStackProcessor::GetInstance();
    auto imageNode = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    auto imageNode1 = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    auto imageNode2 = FrameNode::GetOrCreateFrameNode(
        V2::IMAGE_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
    imageChildren.push_back(imageNode);
    imageChildren.push_back(imageNode1);
    imageChildren.push_back(imageNode2);
    // placeholderIndex size must >= imageChildren size
    // but some indices exceed rectsForPlaceholders size to trigger the bounds check
    textPattern->placeholderIndex_ = { 0, 100, 200 };
    textPattern->rectsForPlaceholders_ = { RectF(0.0f, 0.0f, 100.0f, 100.0f) };
    textPattern->textSelector_.baseOffset = 0;
    textPattern->textSelector_.destinationOffset = 10;
    ParagraphManager::ParagraphInfo paragraphInfo;
    ParagraphManager::ParagraphInfo paragraphInfo1;
    RefPtr<MockParagraph> mockParagraph = AceType::MakeRefPtr<MockParagraph>();
    EXPECT_CALL(*mockParagraph, GetRectsForRange(_, _, _))
        .WillRepeatedly(Invoke([](int32_t start, int32_t end, std::vector<RectF>& selectedRects) {
            selectedRects.emplace_back(RectF(0, 0, 100, 20));
        }));
    paragraphInfo.paragraph = mockParagraph;
    paragraphInfo1.paragraph = mockParagraph;
    paragraphInfo.start = 0;
    paragraphInfo.end = 10;
    paragraphInfo1.end = 10;
    textPattern->pManager_->paragraphs_.emplace_back(paragraphInfo);
    textPattern->pManager_->paragraphs_.emplace_back(paragraphInfo1);
    auto dragNode = RichEditorDragPattern::CreateDragNode(hostNode, imageChildren, info);
    EXPECT_NE(dragNode, nullptr);
}

/**
 * @tc.name: BeforeStyledStringChange001
 * @tc.desc: Test BeforeStyledStringChange without OnStyledStringWillChange listener, return true.
 * @tc.type: FUNC
 */

/**
 * @tc.name: BeforeStyledStringChange002
 * @tc.desc: Test BeforeStyledStringChange with listener returning false, result is false.
 * @tc.type: FUNC
 */

/**
 * @tc.name: BeforeStyledStringChange003
 * @tc.desc: Test BeforeStyledStringChange with listener returning true, result is true.
 * @tc.type: FUNC
 */

/**
 * @tc.name: InitPasswordMode001
 * @tc.desc: Test InitPasswordMode with dynamic input type switch aligned, TypeChanged flag is reset.
 * @tc.type: FUNC
 */

/**
 * @tc.name: InitPasswordMode002
 * @tc.desc: Test InitPasswordMode without span string mode, TypeChanged flag keeps true.
 * @tc.type: FUNC
 */

/**
 * @tc.name: HandleCleanNodeClicked001
 * @tc.desc: Test HandleCleanNodeClicked in preview text state, preview record is reset.
 * @tc.type: FUNC
 */

/**
 * @tc.name: HandleCleanNodeClicked002
 * @tc.desc: Test HandleCleanNodeClicked with content, all content is deleted.
 * @tc.type: FUNC
 */

/**
 * @tc.name: HandleCleanNodeClicked003
 * @tc.desc: Test HandleCleanNodeClicked without content, nothing is deleted.
 * @tc.type: FUNC
 */


/**
 * @tc.name: GetInnerFocusPaintRect001
 * @tc.desc: Test GetInnerFocusPaintRect in LTR and api below 18, rect is stack pos with image size.
 * @tc.type: FUNC
 */

/**
 * @tc.name: GetInnerFocusPaintRect002
 * @tc.desc: Test GetInnerFocusPaintRect in RTL, rect x is mirrored by stack rect.
 * @tc.type: FUNC
 */

/**
 * @tc.name: GetInnerFocusPaintRect003
 * @tc.desc: Test GetInnerFocusPaintRect on api 18, rect is built by CreateIconRect.
 * @tc.type: FUNC
 */

/**
 * @tc.name: IsOnCleanNodeByPosition001
 * @tc.desc: Test IsOnCleanNodeByPosition without clean node response area, return false.
 * @tc.type: FUNC
 */

/**
 * @tc.name: IsOnCleanNodeByPosition002
 * @tc.desc: Test IsOnCleanNodeByPosition inside and outside clean node rect.
 * @tc.type: FUNC
 */

/**
 * @tc.name: AddSpanHoverEvent001
 * @tc.desc: Test AddSpanHoverEvent with no hover callback / null span.
 */

/**
 * @tc.name: AddSpanHoverEvent002
 * @tc.desc: Test AddSpanHoverEvent registers span hover and fires on hover event.
 */

/**
 * @tc.name: AddSpanHoverEvent003
 * @tc.desc: Test span hover lambda is safe after span destroyed.
 */

/**
 * @tc.name: RequestKeyboardForStylus001
 * @tc.desc: Test RequestKeyboardForStylus does not crash.
 */

/**
 * @tc.name: OnInjectionEventWithResult001
 * @tc.desc: Test requestKeyboard command with disabled event hub.
 */

/**
 * @tc.name: OnInjectionEventWithResult002
 * @tc.desc: Test requestKeyboard command when RequestKeyboard fails.
 */

/**
 * @tc.name: OnInjectionEventWithResult003
 * @tc.desc: Test requestKeyboard command succeeds with custom keyboard.
 */

/**
 * @tc.name: OnInjectionEventWithResult004
 * @tc.desc: Test unknown command and malformed json.
 */

/**
 * @tc.name: OnInjectionEventWithResult005
 * @tc.desc: Test copy command with copyOption None.
 */

/**
 * @tc.name: AdjustAddPosition001
 * @tc.desc: Test AdjustAddPosition early return when not preview inputting.
 */

/**
 * @tc.name: AdjustAddPosition002
 * @tc.desc: Test AdjustAddPosition clamps offset by preview range.
 */

/**
 * @tc.name: RegisiterCaretChangeListener001
 * @tc.desc: Test caret change listener fires when caret position changes.
 */

/**
 * @tc.name: RegisiterCaretChangeListener002
 * @tc.desc: Test SetCaretPosition is safe without caret change listener.
 */

/**
 * @tc.name: OnWindowHide001
 * @tc.desc: Test OnWindowHide does not crash.
 */

/**
 * @tc.name: SyncTypingStyleToPlainText001
 * @tc.desc: Test SyncTypingStyleToPlainText early return when not in plain mode.
 */

/**
 * @tc.name: SyncTypingStyleToPlainText002
 * @tc.desc: Test SyncTypingStyleToPlainText in plain text input mode.
 */

/**
 * @tc.name: GetHostScale001
 * @tc.desc: Test GetHostScale returns default scale without transforms.
 */

/**
 * @tc.name: UpdateStyledStringByColorMode001
 * @tc.desc: Test UpdateStyledStringByColorMode early return without span string mode.
 */

/**
 * @tc.name: UpdateStyledStringByColorMode002
 * @tc.desc: Test UpdateStyledStringByColorMode in span string mode does not crash.
 */

/**
 * @tc.name: HandleColorConfigurationUpdate001
 * @tc.desc: Test HandleColorConfigurationUpdate without focus does not update border.
 */

/**
 * @tc.name: HandleColorConfigurationUpdate002
 * @tc.desc: Test HandleColorConfigurationUpdate updates over-count border color on focus.
 */

/**
 * @tc.name: GetInputFilter001
 * @tc.desc: Test GetInputFilter returns empty by default and value when set.
 */

/**
 * @tc.name: HandleSetSelection001
 * @tc.desc: Test HandleSetSelection with showHandle true.
 */

/**
 * @tc.name: HandleSetSelection002
 * @tc.desc: Test HandleSetSelection with showHandle false.
 */

/**
 * @tc.name: ScheduleFirstClickResetAfterWindowFocus001
 * @tc.desc: Test ScheduleFirstClickResetAfterWindowFocus sets first click flag.
 */

/**
 * @tc.name: ScheduleFirstClickResetAfterWindowFocus002
 * @tc.desc: Test ScheduleFirstClickResetAfterWindowFocus early return without task executor.
 */

/**
 * @tc.name: HandleTouchCancelAfterLongPress001
 * @tc.desc: Test HandleTouchCancelAfterLongPress early return without long press flags.
 */

/**
 * @tc.name: HandleTouchCancelAfterLongPress002
 * @tc.desc: Test HandleTouchCancelAfterLongPress normalizes selector in editing long press.
 */

/**
 * @tc.name: HandleTouchCancelAfterLongPress003
 * @tc.desc: Test HandleTouchCancelAfterLongPress with preview long press.
 */


/**
 * @tc.name: GetAutoFillParagraph001
 * @tc.desc: Test GetAutoFillParagraph with empty controller content
 */

/**
 * @tc.name: GetAutoFillParagraph002
 * @tc.desc: Test GetAutoFillParagraph with non-empty content in mock pipeline
 */

/**
 * @tc.name: GetAutoFillParagraphDirection001
 * @tc.desc: Test GetAutoFillParagraphDirection with no paragraphs
 */

/**
 * @tc.name: GetAutoFillParagraphDirection002
 * @tc.desc: Test GetAutoFillParagraphDirection with a paragraph present
 */

/**
 * @tc.name: GetAutoFillHostNode001
 * @tc.desc: Test GetAutoFillHostNode returns the content host
 */

/**
 * @tc.name: GetAutoFillTextContentRect001
 * @tc.desc: Test GetAutoFillTextContentRect does not crash and returns valid rect
 */

/**
 * @tc.name: GetAutoFillTextRect001
 * @tc.desc: Test GetAutoFillTextRect does not crash and returns valid rect
 */

/**
 * @tc.name: GetAutoFillContentModifier001
 * @tc.desc: Test GetAutoFillContentModifier when content modifier is not created
 */

/**
 * @tc.name: ExecuteAutoFillInsert001
 * @tc.desc: Test ExecuteAutoFillInsert with cancel-blocked space insert
 */

/**
 * @tc.name: NotifyFillRequestSuccess001
 * @tc.desc: Test NotifyFillRequestSuccess with null view data wrap
 */

/**
 * @tc.name: NotifyFillRequestSuccess002
 * @tc.desc: Test NotifyFillRequestSuccess with PASTE trigger
 */

/**
 * @tc.name: NotifyFillRequestSuccess003
 * @tc.desc: Test NotifyFillRequestSuccess with MANUAL trigger
 */

/**
 * @tc.name: NotifyFillRequestSuccess004
 * @tc.desc: Test NotifyFillRequestSuccess with AUTO trigger and equal value
 */

/**
 * @tc.name: HandleOnAutoFillSecurePaste001
 * @tc.desc: Test HandleOnAutoFillSecurePaste with cancel-blocked insert
 */

/**
 * @tc.name: HandleAutoRequestFill001
 * @tc.desc: Test HandleAutoRequestFill records value and skips equal insert
 */

/**
 * @tc.name: HandleAutoRequestFill002
 * @tc.desc: Test HandleAutoRequestFill with NEW_PASSWORD type keeps value empty
 */

/**
 * @tc.name: HandleAutoRequestFill003
 * @tc.desc: Test HandleAutoRequestFill from other account keeps value empty
 */

/**
 * @tc.name: HandleAutoRequestFill004
 * @tc.desc: Test HandleAutoRequestFill with focused node wrap sets skip flag
 */

/**
 * @tc.name: NotifyFillRequestFailed001
 * @tc.desc: Test NotifyFillRequestFailed with UNSPECIFIED type returns early
 */

/**
 * @tc.name: NotifyFillRequestFailed002
 * @tc.desc: Test NotifyFillRequestFailed with non-popup default error
 */

/**
 * @tc.name: NotifyFillRequestFailed003
 * @tc.desc: Test NotifyFillRequestFailed with CANCEL error, json content and popup
 */

/**
 * @tc.name: NotifyFillRequestFailed004
 * @tc.desc: Test NotifyFillRequestFailed with popup but non-cancel error skips keyboard
 */

/**
 * @tc.name: AutoFillValueChanged001
 * @tc.desc: Test AutoFillValueChanged returns early when request finished
 */

/**
 * @tc.name: AutoFillValueChanged002
 * @tc.desc: Test AutoFillValueChanged with invalid auto fill type does not request popup
 */

/**
 * @tc.name: CheckAutoSave001
 * @tc.desc: Test CheckAutoSave returns false when auto fill is not enabled
 */

/**
 * @tc.name: CheckAutoSave002
 * @tc.desc: Test CheckAutoSave returns false when text is empty
 */

/**
 * @tc.name: CheckAutoSave003
 * @tc.desc: Test CheckAutoSave returns false with UNSPECIFIED type
 */

/**
 * @tc.name: CheckAutoSave004
 * @tc.desc: Test CheckAutoSave returns true when password text changed
 */

/**
 * @tc.name: CheckAutoSave005
 * @tc.desc: Test CheckAutoSave returns false when text is unchanged
 */

/**
 * @tc.name: DumpViewDataPageNode001
 * @tc.desc: Test DumpViewDataPageNode with null view data wrap
 */

/**
 * @tc.name: DumpViewDataPageNode002
 * @tc.desc: Test DumpViewDataPageNode records node info but skips text record by default
 */

/**
 * @tc.name: DumpViewDataPageNode003
 * @tc.desc: Test DumpViewDataPageNode records text value with auto fill enabled
 */

/**
 * @tc.name: FillAutoFillPageNodeInfo001
 * @tc.desc: Test FillAutoFillPageNodeInfo with null info wrap
 */

/**
 * @tc.name: FillAutoFillPageNodeInfo002
 * @tc.desc: Test FillAutoFillPageNodeInfo without auto fill enabled
 */

/**
 * @tc.name: FillAutoFillPageNodeInfo003
 * @tc.desc: Test FillAutoFillPageNodeInfo with password input type
 */

/**
 * @tc.name: FillAutoFillPageNodeInfo004
 * @tc.desc: Test FillAutoFillPageNodeInfo with other account flag
 */

/**
 * @tc.name: FillAutoFillPageNodeInfo005
 * @tc.desc: Test FillAutoFillPageNodeInfo with text content type
 */

/**
 * @tc.name: FillAutoFillPageNodeInfo006
 * @tc.desc: Test FillAutoFillPageNodeInfo with unspecified types writes metadata
 */

/**
 * @tc.name: GenerateTextFieldInfo001
 * @tc.desc: Test GenerateTextFieldInfo without auto fill container
 */

/**
 * @tc.name: GenerateTextFieldInfo002
 * @tc.desc: Test GenerateTextFieldInfo with auto fill container
 */

/**
 * @tc.name: AddAutoFillNodeInfo001
 * @tc.desc: Test AddAutoFillNodeInfo without auto fill enabled
 */

/**
 * @tc.name: AddAutoFillNodeInfo002
 * @tc.desc: Test AddAutoFillNodeInfo without container ancestor
 */

/**
 * @tc.name: AddAutoFillNodeInfo003
 * @tc.desc: Test AddAutoFillNodeInfo with dialog container ancestor
 */

/**
 * @tc.name: UpdateAutoFillNodeInfo001
 * @tc.desc: Test UpdateAutoFillNodeInfo without auto fill container
 */

/**
 * @tc.name: UpdateAutoFillNodeInfo002
 * @tc.desc: Test UpdateAutoFillNodeInfo with auto fill container and manager
 */

/**
 * @tc.name: SyncAutoFillNodeInfo001
 * @tc.desc: Test SyncAutoFillNodeInfo without auto fill enabled
 */

/**
 * @tc.name: SyncAutoFillNodeInfo002
 * @tc.desc: Test SyncAutoFillNodeInfo without container ancestor
 */

/**
 * @tc.name: SyncAutoFillNodeInfo003
 * @tc.desc: Test SyncAutoFillNodeInfo with container and manager goes update path
 */

/**
 * @tc.name: ProcessAutoFill001
 * @tc.desc: Test ProcessAutoFill with AUTO trigger and auto fill disabled
 */

/**
 * @tc.name: ProcessAutoFill002
 * @tc.desc: Test ProcessAutoFill with MANUAL trigger and USER_NAME type
 */

/**
 * @tc.name: ProcessAutoFill003
 * @tc.desc: Test ProcessAutoFill with AUTO trigger and UNSPECIFIED type
 */

/**
 * @tc.name: ProcessAutoFillTrigger001
 * @tc.desc: Test ProcessAutoFillTrigger with MANUAL trigger
 */

/**
 * @tc.name: ProcessAutoFillTrigger002
 * @tc.desc: Test ProcessAutoFillTrigger with AUTO trigger ignoring fill type
 */

/**
 * @tc.name: ProcessAutoFillAndKeyboard001
 * @tc.desc: Test ProcessAutoFillAndKeyboard with popup result returns false
 */

/**
 * @tc.name: ProcessAutoFillAndKeyboard002
 * @tc.desc: Test ProcessAutoFillAndKeyboard with SINGLE_CLICK and non-popup success
 */

/**
 * @tc.name: ProcessAutoFillAndKeyboard003
 * @tc.desc: Test ProcessAutoFillAndKeyboard with EDITOR_FOCUS and non-popup success
 */

/**
 * @tc.name: ProcessAutoFillAndKeyboard004
 * @tc.desc: Test ProcessAutoFillAndKeyboard resets success flag on SINGLE_CLICK failure
 */

/**
 * @tc.name: IsAutoFillPasswordType001
 * @tc.desc: Test IsAutoFillPasswordType for all relevant types
 */

/**
 * @tc.name: HasAutoFillPasswordNode001
 * @tc.desc: Test HasAutoFillPasswordNode without auto fill container
 */

/**
 * @tc.name: HasAutoFillPasswordNode002
 * @tc.desc: Test HasAutoFillPasswordNode with container but no password sibling
 */

/**
 * @tc.name: HasAutoFillPasswordNode003
 * @tc.desc: Test HasAutoFillPasswordNode with password sibling in container
 */

/**
 * @tc.name: IsAutoFillUserName001
 * @tc.desc: Test IsAutoFillUserName without password node
 */

/**
 * @tc.name: IsTriggerAutoFillPassword001
 * @tc.desc: Test IsTriggerAutoFillPassword with different auto fill types
 */

/**
 * @tc.name: IsTriggerAutoFillPassword002
 * @tc.desc: Test IsTriggerAutoFillPassword with UNSPECIFIED type
 */

/**
 * @tc.name: CheckAutoFill001
 * @tc.desc: Test CheckAutoFill with MANUAL and PASTE triggers
 */

/**
 * @tc.name: CheckAutoFill002
 * @tc.desc: Test CheckAutoFill with AUTO trigger and auto fill disabled
 */

/**
 * @tc.name: CheckAutoFill003
 * @tc.desc: Test CheckAutoFill with AUTO trigger ignoring fill type
 */

/**
 * @tc.name: CheckAutoFill004
 * @tc.desc: Test CheckAutoFill with AUTO trigger and UNSPECIFIED type
 */

/**
 * @tc.name: CheckAutoFill005
 * @tc.desc: Test CheckAutoFill with AUTO trigger and password type without container
 */

/**
 * @tc.name: SetAutoFillTriggeredStateByType001
 * @tc.desc: Test SetAutoFillTriggeredStateByType without container
 */

/**
 * @tc.name: SetAutoFillTriggeredStateByType002
 * @tc.desc: Test SetAutoFillTriggeredStateByType sets password triggered on dialog
 */

/**
 * @tc.name: GetAutoFillTriggeredStateByType001
 * @tc.desc: Test GetAutoFillTriggeredStateByType without container
 */

/**
 * @tc.name: GetAutoFillTriggeredStateByType002
 * @tc.desc: Test GetAutoFillTriggeredStateByType with password and new password types
 */

/**
 * @tc.name: SetSelectedDragPreviewColor001
 * @tc.desc: Test SetSelectedDragPreviewColor updates drag preview style
 */
HWTEST_F(RichEditorDragTestNG, SetSelectedDragPreviewColor001, TestSize.Level1)
{
    CreateRichEditor([](RichEditorModelNG model) {}, 1);
    pattern_->SetSelectedDragPreviewColor(Color::RED);
    auto layoutProperty = frameNode_->GetLayoutProperty<RichEditorLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasSelectedDragPreviewStyle());
    EXPECT_EQ(layoutProperty->GetSelectedDragPreviewStyleValue(Color()), Color::RED);
}

/**
 * @tc.name: CloseSelectionMenu001
 * @tc.desc: Test CloseSelectionMenu closes overlay safely
 */

/**
 * @tc.name: OnDragNodeFloating001
 * @tc.desc: Test OnDragNodeFloating sets floating status
 */
HWTEST_F(RichEditorDragTestNG, OnDragNodeFloating001, TestSize.Level1)
{
    CreateRichEditor([](RichEditorModelNG model) {}, 1);
    pattern_->OnDragNodeFloating();
    EXPECT_EQ(pattern_->status_, Status::FLOATING);
}

/**
 * @tc.name: CalculateDefaultHandleHeight001
 * @tc.desc: Test CalculateDefaultHandleHeight does not crash and returns non-negative
 */

/**
 * @tc.name: ScrollToVisible001
 * @tc.desc: Test ScrollToVisible with explicit value
 */

/**
 * @tc.name: ScrollToVisible002
 * @tc.desc: Test ScrollToVisible with default nullopt value
 */

/**
 * @tc.name: CreateNewLineRect001
 * @tc.desc: Test CreateNewLineRect with empty paragraphs
 */

/**
 * @tc.name: CreateNewLineRect002
 * @tc.desc: Test CreateNewLineRect with mocked paragraph cursor metrics
 */

/**
 * @tc.name: RichEditorDragOverlayModifierImageSpanOnDraw
 * @tc.desc: Test onDraw with drag node containing image spans.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, RichEditorDragOverlayModifierImageSpanOnDraw, TestSize.Level0)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    TextDragInfo info;
    auto dragNode = RichEditorDragPattern::CreateDragNode(richEditorNode, info);
    ASSERT_NE(dragNode, nullptr);
    auto dragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(dragPattern, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    WeakPtr<RichEditorDragPattern> pattern = std::move(dragPattern);
    WeakPtr<TextPattern> hostPattern = std::move(richEditorPattern);
    auto dragOverlayModifier = AceType::MakeRefPtr<RichEditorDragOverlayModifier>(pattern, hostPattern);
    ASSERT_NE(dragOverlayModifier, nullptr);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));

    DrawingContext context { rsCanvas, 50.0f, 50.0f };
    dragOverlayModifier->onDraw(context);
    dragOverlayModifier->isAnimating_ = true;
    dragOverlayModifier->onDraw(context);
}

/**
 * @tc.name: RichEditorDragOverlayModifierTextEffectOnDraw
 * @tc.desc: Test onDraw with text effect set on host pattern.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragTestNG, RichEditorDragOverlayModifierTextEffectOnDraw, TestSize.Level0)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    TextDragInfo info;
    auto dragNode = RichEditorDragPattern::CreateDragNode(richEditorNode, info);
    ASSERT_NE(dragNode, nullptr);
    auto dragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(dragPattern, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->textEffect_ = TextEffect::CreateTextEffect();

    WeakPtr<RichEditorDragPattern> pattern = std::move(dragPattern);
    WeakPtr<TextPattern> hostPattern = std::move(richEditorPattern);
    auto dragOverlayModifier = AceType::MakeRefPtr<RichEditorDragOverlayModifier>(pattern, hostPattern);
    ASSERT_NE(dragOverlayModifier, nullptr);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));

    DrawingContext context { rsCanvas, 50.0f, 50.0f };
    dragOverlayModifier->onDraw(context);
    dragOverlayModifier->isAnimating_ = true;
    dragOverlayModifier->onDraw(context);
}
} // namespace OHOS::Ace::NG