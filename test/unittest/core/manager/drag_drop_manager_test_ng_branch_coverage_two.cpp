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

#include "test/unittest/core/manager/drag_drop_manager_test_ng.h"
#include "core/components_ng/manager/drag_drop/drag_drop_manager.h"
#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_udmf.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"
#include "core/common/ace_engine.h"
#include "core/components_ng/manager/drag_drop/drag_drop_behavior_reporter/drag_drop_behavior_reporter.h"
#include "core/components_ng/manager/drag_drop/drag_drop_func_wrapper.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TEST_NODE_ID = -1;
constexpr int32_t TEST_UNIQUE_ID = 100;
constexpr int32_t TEST_PULL_ID = 123;
constexpr int32_t TEST_NEW_PULL_ID = 456;
constexpr int32_t TEST_INSTANCE_ID = 0;
constexpr float TEST_WIDTH = 400.0f;
constexpr float TEST_HEIGHT = 400.0f;
constexpr float TEST_POINT_X = 10.0f;
constexpr float TEST_POINT_Y = 20.0f;
constexpr float TEST_INVALID_SCALE = -1.0f;
constexpr float TEST_ZERO_SCALE = 0.0f;
constexpr float TEST_POS_X = 50.0f;
constexpr float TEST_POS_Y = 50.0f;
} // namespace

/**
 * @tc.name: GetWindowIdNotSceneBoard001
 * @tc.desc: Test GetWindowId when SceneBoard is not enabled
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcGetWindowIdNotSceneBoard001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto result = dragDropManager->GetWindowId();
    EXPECT_EQ(result, TEST_NODE_ID);
    EXPECT_FALSE(dragDropManager->isDragWindowSubWindow_);
}

/**
 * @tc.name: DoDragReset001
 * @tc.desc: Test DoDragReset clears all drag state fields
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcDoDragReset001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->isPullThrow_ = true;
    dragDropManager->isDragWithContextMenu_ = true;
    dragDropManager->dampingOverflowCount_ = 10;
    dragDropManager->DoDragReset();
    EXPECT_FALSE(dragDropManager->isPullThrow_);
    EXPECT_FALSE(dragDropManager->isDragWithContextMenu_);
    EXPECT_EQ(dragDropManager->dampingOverflowCount_, 0);
}

/**
 * @tc.name: ResetPreTargetFrameNodeSceneBoard001
 * @tc.desc: Test ResetPreTargetFrameNode when container is SceneBoardWindow
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcResetPreTargetFrameSceneBoard001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::ROW_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    dragDropManager->preTargetFrameNode_ = frameNode;
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    container->isSceneBoardWindow_ = true;
    dragDropManager->ResetPreTargetFrameNode(container->GetInstanceId());
    EXPECT_EQ(dragDropManager->preTargetFrameNode_, frameNode);
    container->isSceneBoardWindow_ = false;
}

/**
 * @tc.name: ResetPreTargetFrameNodeSubwindow001
 * @tc.desc: Test ResetPreTargetFrameNode for subwindow sets isDragFwkShow
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcResetPreTargetFrameSubwindow001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    dragDropManager->preTargetFrameNode_ = frameNode;
    dragDropManager->isDragFwkShow_ = false;
    dragDropManager->ResetPreTargetFrameNode(TEST_INSTANCE_ID);
    EXPECT_EQ(dragDropManager->preTargetFrameNode_, nullptr);
}

/**
 * @tc.name: CheckDragDropProxy001
 * @tc.desc: Test CheckDragDropProxy with matching and non-matching id
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckDragDropProxy001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->currentId_ = TEST_PULL_ID;
    EXPECT_TRUE(dragDropManager->CheckDragDropProxy(TEST_PULL_ID));
    EXPECT_FALSE(dragDropManager->CheckDragDropProxy(TEST_NEW_PULL_ID));
}

/**
 * @tc.name: SetIsDraggedWithCallback001
 * @tc.desc: Test SetIsDragged with notifyInDraggedCallback
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcSetIsDraggedWithCallback001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    bool callbackCalled = false;
    dragDropManager->notifyInDraggedCallback_ = [&callbackCalled]() { callbackCalled = true; };
    dragDropManager->isDragged_ = false;
    dragDropManager->SetIsDragged(true);
    EXPECT_TRUE(callbackCalled);
    EXPECT_TRUE(dragDropManager->isDragged_);
}

/**
 * @tc.name: SetIsDraggedSameValue001
 * @tc.desc: Test SetIsDragged when value is same (no callback)
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcSetIsDraggedSameValue001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    bool callbackCalled = false;
    dragDropManager->notifyInDraggedCallback_ = [&callbackCalled]() { callbackCalled = true; };
    dragDropManager->isDragged_ = true;
    dragDropManager->SetIsDragged(true);
    EXPECT_FALSE(callbackCalled);
}

/**
 * @tc.name: IsDistanceLimited001
 * @tc.desc: Test isDistanceLimited when distance is below limit
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcIsDistanceLimited001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->preMovePoint_ = Point(0, 0);
    Point point(5, 5);
    EXPECT_TRUE(dragDropManager->isDistanceLimited(point));
}

/**
 * @tc.name: IsDistanceLimitedNotLimited001
 * @tc.desc: Test isDistanceLimited when distance exceeds limit
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcIsDistanceLimitedNotLimited001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->preMovePoint_ = Point(0, 0);
    Point point(100, 100);
    EXPECT_FALSE(dragDropManager->isDistanceLimited(point));
}

/**
 * @tc.name: CheckIsNewDrag001
 * @tc.desc: Test CheckIsNewDrag with valid and same pullId
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckIsNewDrag001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    DragPointerEvent pointerEvent;
    pointerEvent.pullId = TEST_PULL_ID;
    dragDropManager->currentPullId_ = TEST_NODE_ID;
    EXPECT_TRUE(dragDropManager->CheckIsNewDrag(pointerEvent));
    dragDropManager->currentPullId_ = TEST_PULL_ID;
    EXPECT_FALSE(dragDropManager->CheckIsNewDrag(pointerEvent));
}

/**
 * @tc.name: IsNeedDoDragMoveAnimateFwkShow001
 * @tc.desc: Test IsNeedDoDragMoveAnimate when isDragFwkShow is true
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcIsNeedDoDragMoveAnimateFwkShow001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->isDragFwkShow_ = true;
    DragPointerEvent pointerEvent;
    EXPECT_FALSE(dragDropManager->IsNeedDoDragMoveAnimate(pointerEvent));
}

/**
 * @tc.name: IsNeedDoDragMoveAnimateNotFwkShow001
 * @tc.desc: Test IsNeedDoDragMoveAnimate when isDragFwkShow is false
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcIsNeedDoDragMoveAnimateNotFwkShow001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->isDragFwkShow_ = false;
    DragPointerEvent pointerEvent;
    EXPECT_TRUE(dragDropManager->IsNeedDoDragMoveAnimate(pointerEvent));
}

/**
 * @tc.name: IsNeedScaleDragPreview001
 * @tc.desc: Test IsNeedScaleDragPreview with various scale values
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcIsNeedScaleDragPreview001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->info_.scale = TEST_ZERO_SCALE;
    EXPECT_FALSE(dragDropManager->IsNeedScaleDragPreview());
    dragDropManager->info_.scale = 0.5f;
    EXPECT_TRUE(dragDropManager->IsNeedScaleDragPreview());
    dragDropManager->info_.scale = TEST_INVALID_SCALE;
    EXPECT_FALSE(dragDropManager->IsNeedScaleDragPreview());
}

/**
 * @tc.name: CheckExtraSituationNullDragged001
 * @tc.desc: Test CheckExtraSituation when draggedFrameNode is null
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckExtraSituationNullDragged001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    dragDropManager->draggedFrameNode_ = nullptr;
    EXPECT_FALSE(dragDropManager->CheckExtraSituation(frameNode));
}

/**
 * @tc.name: CheckInRichEditorNotRich001
 * @tc.desc: Test CheckInRichEditor when parent tag is not RICH_EDITOR
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckInRichEditorNotRich001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto draggedNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    auto parent = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, TEST_UNIQUE_ID + 1, AceType::MakeRefPtr<Pattern>());
    parent->AddChild(draggedNode);
    dragDropManager->draggedFrameNode_ = draggedNode;
    auto targetNode = FrameNode::CreateFrameNode(
        V2::ROW_ETS_TAG, TEST_UNIQUE_ID + 2, AceType::MakeRefPtr<Pattern>());
    EXPECT_FALSE(dragDropManager->CheckInRichEditor(targetNode));
}

/**
 * @tc.name: RegisterDragStatusListener001
 * @tc.desc: Test RegisterDragStatusListener adds and updates nodes
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcRegisterDragStatusListener001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    dragDropManager->RegisterDragStatusListener(TEST_UNIQUE_ID, frameNode);
    EXPECT_EQ(dragDropManager->nodesForDragNotify_.size(), static_cast<size_t>(1));
    auto frameNode2 = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    dragDropManager->RegisterDragStatusListener(TEST_UNIQUE_ID, frameNode2);
    EXPECT_EQ(dragDropManager->nodesForDragNotify_.size(), static_cast<size_t>(1));
}

/**
 * @tc.name: RegisterPullEventListener001
 * @tc.desc: Test RegisterPullEventListener and NotifyPullEventListener
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcRegisterPullEventListener001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    bool called = false;
    dragDropManager->RegisterPullEventListener(
        TEST_UNIQUE_ID, [&called](const DragPointerEvent&) { called = true; });
    DragPointerEvent pointerEvent;
    dragDropManager->NotifyPullEventListener(pointerEvent);
    EXPECT_TRUE(called);
}

/**
 * @tc.name: NotifyPullEventListenerEmpty001
 * @tc.desc: Test NotifyPullEventListener when no listeners registered
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcNotifyPullEventListenerEmpty001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    DragPointerEvent pointerEvent;
    dragDropManager->NotifyPullEventListener(pointerEvent);
    EXPECT_TRUE(dragDropManager->pullEventListener_.empty());
}

/**
 * @tc.name: UnRegisterPullEventListener001
 * @tc.desc: Test UnRegisterPullEventListener removes listener
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcUnRegisterPullEventListener001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->RegisterPullEventListener(
        TEST_UNIQUE_ID, [](const DragPointerEvent&) {});
    EXPECT_EQ(dragDropManager->pullEventListener_.size(), static_cast<size_t>(1));
    dragDropManager->UnRegisterPullEventListener(TEST_UNIQUE_ID);
    EXPECT_TRUE(dragDropManager->pullEventListener_.empty());
}

/**
 * @tc.name: RemoveDragFrameNode001
 * @tc.desc: Test RemoveDragFrameNode removes from all maps
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcRemoveDragFrameNode001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    dragDropManager->AddGridDragFrameNode(TEST_UNIQUE_ID, frameNode);
    dragDropManager->RemoveDragFrameNode(TEST_UNIQUE_ID);
    EXPECT_EQ(dragDropManager->gridDragFrameNodes_.size(), static_cast<size_t>(0));
}

/**
 * @tc.name: IsDraggingPressedSamePointer001
 * @tc.desc: Test IsDraggingPressed with same and different pointer id
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcIsDraggingPressedSame001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->currentPointerId_ = TEST_UNIQUE_ID;
    dragDropManager->draggingPressedState_ = true;
    EXPECT_TRUE(dragDropManager->IsDraggingPressed(TEST_UNIQUE_ID));
    EXPECT_FALSE(dragDropManager->IsDraggingPressed(TEST_NEW_PULL_ID));
}

/**
 * @tc.name: HandleMouseEventSetDragCancel001
 * @tc.desc: Test HandleMouseEvent sets isDragCancel for right button press
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcHandleMouseEventSetDragCancel001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    MouseEvent event;
    event.button = MouseButton::RIGHT_BUTTON;
    event.action = MouseAction::PRESS;
    dragDropManager->HandleMouseEvent(event);
    EXPECT_TRUE(dragDropManager->isDragCancel_);
}

/**
 * @tc.name: HandleMouseEventNotCancel001
 * @tc.desc: Test HandleMouseEvent does not set isDragCancel for left button
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcHandleMouseEventNotCancel001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    MouseEvent event;
    event.button = MouseButton::LEFT_BUTTON;
    event.action = MouseAction::PRESS;
    dragDropManager->HandleMouseEvent(event);
    EXPECT_FALSE(dragDropManager->isDragCancel_);
}

/**
 * @tc.name: ResetDragEndOption001
 * @tc.desc: Test ResetDragEndOption resets dragging state
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcResetDragEndOption001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto dragEvent = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    ASSERT_NE(dragEvent, nullptr);
    DragNotifyMsgCore notifyMsg;
    notifyMsg.result = DragRet::DRAG_SUCCESS;
    dragDropManager->isDragged_ = true;
    dragDropManager->currentPointerId_ = TEST_UNIQUE_ID;
    dragDropManager->draggingPressedState_ = true;
    dragDropManager->ResetDragEndOption(notifyMsg, dragEvent, TEST_INSTANCE_ID);
    EXPECT_FALSE(dragDropManager->isDragged_);
    EXPECT_EQ(dragDropManager->currentPointerId_, TEST_NODE_ID);
    EXPECT_FALSE(dragDropManager->draggingPressedState_);
}

/**
 * @tc.name: FindHitFrameNodesInactiveNode001
 * @tc.desc: Test FindHitFrameNodes skips inactive nodes
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcFindHitFrameNodesInactive001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->SetActive(false);
    dragDropManager->RegisterDragStatusListener(TEST_UNIQUE_ID, frameNode);
    Point point(TEST_POINT_X, TEST_POINT_Y);
    auto result = dragDropManager->FindHitFrameNodes(point);
    EXPECT_TRUE(result.empty());
}

/**
 * @tc.name: FindHitFrameNodesNoGeometry001
 * @tc.desc: Test FindHitFrameNodes skips nodes without geometryNode
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcFindHitFrameNodesNoGeometry001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    frameNode->SetActive(true);
    frameNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetFrameSize(SizeF(0, 0));
    frameNode->SetGeometryNode(geometryNode);
    dragDropManager->RegisterDragStatusListener(TEST_UNIQUE_ID, frameNode);
    Point point(TEST_POS_X, TEST_POS_Y);
    auto result = dragDropManager->FindHitFrameNodes(point);
    EXPECT_TRUE(result.empty());
}

/**
 * @tc.name: CheckFrameNodeCanDropNullNode001
 * @tc.desc: Test CheckFrameNodeCanDrop when node is null
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckFrameNodeCanDropNull001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    EXPECT_FALSE(dragDropManager->CheckFrameNodeCanDrop(nullptr));
}

/**
 * @tc.name: CheckFrameNodeCanDropNoCallbacks001
 * @tc.desc: Test CheckFrameNodeCanDrop when no drop callbacks
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckFrameNodeCanDropNoCallbacks001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_FALSE(dragDropManager->CheckFrameNodeCanDrop(frameNode));
}

/**
 * @tc.name: CheckFrameNodeCanDropWithOnDrop001
 * @tc.desc: Test CheckFrameNodeCanDrop when HasOnDrop is true
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckFrameNodeCanDropWithOnDrop001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto onDragDrop = [](const RefPtr<OHOS::Ace::DragEvent>&, const std::string&) {};
    eventHub->SetOnDrop(std::move(onDragDrop));
    EXPECT_TRUE(dragDropManager->CheckFrameNodeCanDrop(frameNode));
}

/**
 * @tc.name: CheckFrameNodeCanDropUIExtension001
 * @tc.desc: Test CheckFrameNodeCanDrop with UI_EXTENSION_COMPONENT tag
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckFrameNodeCanDropUIExt001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::UI_EXTENSION_COMPONENT_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_FALSE(dragDropManager->CheckFrameNodeCanDrop(frameNode));
}

/**
 * @tc.name: CheckFrameNodeCanDropIsolated001
 * @tc.desc: Test CheckFrameNodeCanDrop with ISOLATED_COMPONENT tag
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckFrameNodeCanDropIsolated001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::ISOLATED_COMPONENT_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_TRUE(dragDropManager->CheckFrameNodeCanDrop(frameNode));
}

/**
 * @tc.name: CheckFrameNodeCanDropDynamic001
 * @tc.desc: Test CheckFrameNodeCanDrop with DYNAMIC_COMPONENT tag
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCheckFrameNodeCanDropDynamic001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::DYNAMIC_COMPONENT_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    EXPECT_TRUE(dragDropManager->CheckFrameNodeCanDrop(frameNode));
}

/**
 * @tc.name: FindTargetInChildNodesNullParent001
 * @tc.desc: Test FindTargetInChildNodes when parentNode is null
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcFindTargetInChildNodesNullParent001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    std::vector<RefPtr<FrameNode>> hitFrameNodes;
    auto result = dragDropManager->FindTargetInChildNodes(nullptr, hitFrameNodes, true);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: FindTargetInChildNodesInactiveParent001
 * @tc.desc: Test FindTargetInChildNodes when parent is not active
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcFindTargetInChildNodesInactiveParent001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::ROW_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    parentNode->SetActive(false);
    std::vector<RefPtr<FrameNode>> hitFrameNodes;
    auto result = dragDropManager->FindTargetInChildNodes(parentNode, hitFrameNodes, true);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: FindTargetInChildNodesNoDropCallback001
 * @tc.desc: Test FindTargetInChildNodes when node has no drop callback
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcFindTargetInChildNodesNoDrop001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    parentNode->SetActive(true);
    parentNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    std::vector<RefPtr<FrameNode>> hitFrameNodes;
    hitFrameNodes.push_back(parentNode);
    auto result = dragDropManager->FindTargetInChildNodes(parentNode, hitFrameNodes, true);
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: FindTargetInChildNodesWithOnDrop001
 * @tc.desc: Test FindTargetInChildNodes when node has OnDrop callback
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcFindTargetInChildNodesWithOnDrop001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    parentNode->SetActive(true);
    parentNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    auto eventHub = parentNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto onDragDrop = [](const RefPtr<OHOS::Ace::DragEvent>&, const std::string&) {};
    eventHub->SetOnDrop(std::move(onDragDrop));
    std::vector<RefPtr<FrameNode>> hitFrameNodes;
    hitFrameNodes.push_back(parentNode);
    auto result = dragDropManager->FindTargetInChildNodes(parentNode, hitFrameNodes, true);
    EXPECT_NE(result, nullptr);
}

/**
 * @tc.name: GetMaxWidthBaseOnGridSystemNullPipeline001
 * @tc.desc: Test GetMaxWidthBaseOnGridSystem when pipeline is null
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcGetMaxWidthGridNullPipeline001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto result = dragDropManager->GetMaxWidthBaseOnGridSystem(nullptr);
    EXPECT_EQ(result, TEST_INVALID_SCALE);
}

/**
 * @tc.name: GetScaleInfoZeroPreview001
 * @tc.desc: Test GetScaleInfo with zero preview size (no scale needed)
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcGetScaleInfoZeroPreview001, TestSize.Level1)
{
    auto result = DragDropManager::GetScaleInfo(TEST_ZERO_SCALE, TEST_ZERO_SCALE, false);
    ASSERT_NE(result, nullptr);
    EXPECT_FALSE(result->isNeedScale);
}

/**
 * @tc.name: CalculateScaleNoScaleNeeded001
 * @tc.desc: Test CalculateScale when width/height within limits
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCalculateScaleNoScaleNeeded001, TestSize.Level1)
{
    auto result = DragDropManager::CalculateScale(
        TEST_WIDTH, TEST_HEIGHT, TEST_WIDTH * 2, TEST_HEIGHT * 2);
    ASSERT_NE(result, nullptr);
    EXPECT_FALSE(result->isNeedScale);
}

/**
 * @tc.name: CalculateScaleNeeded001
 * @tc.desc: Test CalculateScale when width exceeds limit
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcCalculateScaleNeeded001, TestSize.Level1)
{
    auto result = DragDropManager::CalculateScale(
        TEST_WIDTH * 2, TEST_HEIGHT, TEST_WIDTH, TEST_HEIGHT);
    ASSERT_NE(result, nullptr);
    EXPECT_TRUE(result->isNeedScale);
}

/**
 * @tc.name: AddNewDragAnimation001
 * @tc.desc: Test AddNewDragAnimation increments counters
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcAddNewDragAnimation001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    EXPECT_EQ(dragDropManager->currentAnimationCnt_, 0);
    dragDropManager->AddNewDragAnimation();
    EXPECT_EQ(dragDropManager->currentAnimationCnt_, 1);
}

/**
 * @tc.name: IsAllAnimationFinished001
 * @tc.desc: Test IsAllAnimationFinished decrements and checks zero
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcIsAllAnimationFinished001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->AddNewDragAnimation();
    dragDropManager->AddNewDragAnimation();
    EXPECT_FALSE(dragDropManager->IsAllAnimationFinished());
    EXPECT_TRUE(dragDropManager->IsAllAnimationFinished());
}

/**
 * @tc.name: AddNewDragStartAnimation001
 * @tc.desc: Test AddNewDragStartAnimation increments start animation counters
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcAddNewDragStartAnimation001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    EXPECT_EQ(dragDropManager->currentStartAnimationCnt_, 0);
    dragDropManager->AddNewDragStartAnimation();
    EXPECT_EQ(dragDropManager->currentStartAnimationCnt_, 1);
}

/**
 * @tc.name: IsAllStartAnimationFinished001
 * @tc.desc: Test IsAllStartAnimationFinished decrements and checks zero
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcIsAllStartAnimationFinished001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->AddNewDragStartAnimation();
    EXPECT_TRUE(dragDropManager->IsAllStartAnimationFinished());
    EXPECT_EQ(dragDropManager->currentStartAnimationCnt_, 0);
}

/**
 * @tc.name: ResetContextMenuDragPosition001
 * @tc.desc: Test ResetContextMenuDragPosition resets all position fields
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcResetContextMenuDragPosition001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->dragMovePosition_ = OffsetF(TEST_POS_X, TEST_POS_Y);
    dragDropManager->lastDragMovePosition_ = OffsetF(TEST_POS_X, TEST_POS_Y);
    dragDropManager->dragTotalMovePosition_ = OffsetF(TEST_POS_X, TEST_POS_Y);
    dragDropManager->ResetContextMenuDragPosition();
    EXPECT_EQ(dragDropManager->dragMovePosition_.GetX(), 0);
    EXPECT_EQ(dragDropManager->lastDragMovePosition_.GetX(), 0);
}

/**
 * @tc.name: ResetContextMenuRedragPosition001
 * @tc.desc: Test ResetContextMenuRedragPosition resets move positions
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcResetContextMenuRedragPosition001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->dragMovePosition_ = OffsetF(TEST_POS_X, TEST_POS_Y);
    dragDropManager->ResetContextMenuRedragPosition();
    EXPECT_EQ(dragDropManager->dragMovePosition_.GetX(), 0);
}

/**
 * @tc.name: ClearVelocityInfo001
 * @tc.desc: Test ClearVelocityInfo resets velocity tracker
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcClearVelocityInfo001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->ClearVelocityInfo();
    SUCCEED();
}

/**
 * @tc.name: ClearExtraInfo001
 * @tc.desc: Test ClearExtraInfo clears the extraInfo string
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcClearExtraInfo001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->extraInfo_ = "test info";
    dragDropManager->ClearExtraInfo();
    EXPECT_TRUE(dragDropManager->extraInfo_.empty());
}

/**
 * @tc.name: ClearSummary001
 * @tc.desc: Test ClearSummary clears the summary map
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcClearSummary001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->summaryMap_["key"] = 1;
    dragDropManager->ClearSummary();
    EXPECT_TRUE(dragDropManager->summaryMap_.empty());
}

/**
 * @tc.name: onDragCancel001
 * @tc.desc: Test onDragCancel resets target and dragged nodes
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcOnDragCancel001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    dragDropManager->preTargetFrameNode_ = frameNode;
    dragDropManager->draggedFrameNode_ = frameNode;
    dragDropManager->onDragCancel();
    EXPECT_EQ(dragDropManager->preTargetFrameNode_, nullptr);
    EXPECT_EQ(dragDropManager->draggedFrameNode_, nullptr);
}

/**
 * @tc.name: FireOnDragSpringLoadingNoCallback001
 * @tc.desc: Test FireOnDragSpringLoadingEventWithDragType when no spring loading callback
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcFireOnDragSpringLoadingNoCallback001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto dragEvent = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    dragDropManager->FireOnDragSpringLoadingEventWithDragType(
        frameNode, eventHub, DragEventType::ENTER, "");
    SUCCEED();
}

/**
 * @tc.name: HandleOnDragMoveSameTarget001
 * @tc.desc: Test HandleOnDragMove when dragFrameNode equals preTargetFrameNode
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcHandleOnDragMoveSameTarget001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    dragDropManager->preTargetFrameNode_ = frameNode;
    DragPointerEvent pointerEvent;
    dragDropManager->HandleOnDragMove(pointerEvent, "", frameNode);
    EXPECT_EQ(dragDropManager->preTargetFrameNode_, frameNode);
}

/**
 * @tc.name: HandleOnDragMoveNewTarget001
 * @tc.desc: Test HandleOnDragMove when dragFrameNode differs from preTarget
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcHandleOnDragMoveNewTarget001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto preNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    auto newNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, TEST_UNIQUE_ID + 1, AceType::MakeRefPtr<Pattern>());
    dragDropManager->preTargetFrameNode_ = preNode;
    DragPointerEvent pointerEvent;
    dragDropManager->HandleOnDragMove(pointerEvent, "", newNode);
    EXPECT_EQ(dragDropManager->preTargetFrameNode_, newNode);
}

/**
 * @tc.name: HandleOnDragMoveNoTargetClearsPreTarget001
 * @tc.desc: Test HandleOnDragMoveNoTarget clears preTargetFrameNode
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcHandleOnDragMoveNoTarget001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto preNode = FrameNode::CreateFrameNode(
        V2::BUTTON_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<Pattern>());
    dragDropManager->preTargetFrameNode_ = preNode;
    DragPointerEvent pointerEvent;
    pointerEvent.pointerEventId = 1;
    dragDropManager->HandleOnDragMoveNoTarget(pointerEvent, "", TEST_INSTANCE_ID);
    EXPECT_EQ(dragDropManager->preTargetFrameNode_, nullptr);
}

/**
 * @tc.name: GetItemIndexNullNode001
 * @tc.desc: Test GetItemIndex when frameNode is null
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcGetItemIndexNullNode001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto result = dragDropManager->GetItemIndex(nullptr, DragType::GRID, TEST_POINT_X, TEST_POINT_Y);
    EXPECT_EQ(result, TEST_NODE_ID);
}

/**
 * @tc.name: GetItemIndexListType001
 * @tc.desc: Test GetItemIndex with LIST drag type returns 0 for empty list
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcGetItemIndexListType001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::LIST_ETS_TAG, TEST_UNIQUE_ID, AceType::MakeRefPtr<ListPattern>());
    auto result = dragDropManager->GetItemIndex(frameNode, DragType::LIST, TEST_POINT_X, TEST_POINT_Y);
    EXPECT_EQ(result, 0);
}

/**
 * @tc.name: ResetPullId001
 * @tc.desc: Test ResetPullId resets currentPullId to -1
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcResetPullId001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->currentPullId_ = TEST_PULL_ID;
    dragDropManager->ResetPullId();
    EXPECT_EQ(dragDropManager->currentPullId_, TEST_NODE_ID);
}

/**
 * @tc.name: SetDragCursorStyleCore001
 * @tc.desc: Test SetDragCursorStyleCore sets the cursor style
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcSetDragCursorStyleCore001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->SetDragCursorStyleCore(DragCursorStyleCore::MOVE);
    EXPECT_EQ(dragDropManager->dragCursorStyleCore_, DragCursorStyleCore::MOVE);
}

/**
 * @tc.name: SetIsDragWindowShow001
 * @tc.desc: Test SetIsDragWindowShow and IsDragWindowShow
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcSetIsDragWindowShow001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->SetIsDragWindowShow(false);
    EXPECT_FALSE(dragDropManager->IsDragWindowShow());
    dragDropManager->SetIsDragWindowShow(true);
    EXPECT_TRUE(dragDropManager->IsDragWindowShow());
}

/**
 * @tc.name: SetIsWindowConsumed001
 * @tc.desc: Test SetIsWindowConsumed and IsWindowConsumed
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcSetIsWindowConsumed001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->SetIsWindowConsumed(true);
    EXPECT_TRUE(dragDropManager->IsWindowConsumed());
    dragDropManager->SetIsWindowConsumed(false);
    EXPECT_FALSE(dragDropManager->IsWindowConsumed());
}

/**
 * @tc.name: DestroyDragWindow001
 * @tc.desc: Test DestroyDragWindow resets drag state
 * @tc.type: FUNC
 */
HWTEST_F(DragDropManagerTestNgCoverage, BcDestroyDragWindow001, TestSize.Level1)
{
    auto dragDropManager = AceType::MakeRefPtr<DragDropManager>();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->isDragged_ = true;
    dragDropManager->DestroyDragWindow();
    EXPECT_FALSE(dragDropManager->isDragged_);
}
} // namespace OHOS::Ace::NG
