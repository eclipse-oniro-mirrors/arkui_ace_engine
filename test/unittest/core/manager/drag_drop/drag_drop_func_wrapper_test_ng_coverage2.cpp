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

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "gtest/gtest.h"
#define private public

#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/base/subwindow/mock_subwindow.h"
#include "test/mock/frameworks/base/window/mock_drag_window.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_interaction_interface.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/common/mock_udmf.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/image/pixel_map.h"
#include "base/memory/ace_type.h"
#include "base/subwindow/subwindow_manager.h"
#include "core/common/interaction/interaction_interface.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/components_ng/manager/drag_drop/drag_drop_func_wrapper.h"
#include "core/components_ng/manager/drag_drop/drag_drop_global_controller.h"
#include "core/components_ng/manager/drag_drop/drag_drop_manager.h"
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "core/components_ng/pattern/pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TEST_CONTAINER_ID = 100;
// Child container id reported by the menu subwindow mock, see ScopedMenuSubwindow.
constexpr int32_t MENU_CHILD_CONTAINER_ID = 101;
constexpr float NODE_WIDTH = 100.0f;
constexpr float NODE_HEIGHT = 80.0f;

RefPtr<FrameNode> CreatePlainFrameNode(const std::string& tag = V2::TEXT_ETS_TAG)
{
    return FrameNode::CreateFrameNode(tag, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>(), false);
}

// Registers a menu subwindow for the current container and unregisters it on scope exit, so the
// process wide SubwindowManager singleton is left as it was found.
class ScopedMenuSubwindow {
public:
    explicit ScopedMenuSubwindow(const RefPtr<Subwindow>& subwindow)
    {
        SubwindowManager::GetInstance()->AddSubwindow(
            Container::CurrentId(), SubwindowType::TYPE_MENU, subwindow);
    }

    ~ScopedMenuSubwindow()
    {
        auto manager = SubwindowManager::GetInstance();
        manager->RemoveSubwindow(Container::CurrentId(), SubwindowType::TYPE_MENU);
        // AddSubwindow also indexes the subwindow by its child container id, and the public remover
        // ignores ids below MIN_SUBCONTAINER_ID, so drop that index entry here.
        manager->instanceSubwindowMap_.erase(MENU_CHILD_CONTAINER_ID);
    }
};

RefPtr<DragDropManager> GetCurrentDragDropManager()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    if (!pipeline) {
        return nullptr;
    }
    if (!pipeline->GetDragDropManager()) {
        pipeline->dragDropManager_ = AceType::MakeRefPtr<DragDropManager>();
    }
    return pipeline->GetDragDropManager();
}
} // namespace

class DragDropFuncWrapperTestNgCoverageV2 : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
    }

    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

/**
 * @tc.name: GetSummaryStringCoverage
 * @tc.desc: Cover GetSummaryString for empty and non-empty summary maps.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetSummaryStringCoverage, TestSize.Level1)
{
    std::map<std::string, int64_t> emptySummary;
    EXPECT_EQ(DragDropFuncWrapper::GetSummaryString(emptySummary), "");

    std::map<std::string, int64_t> summary = { { "key1", 10 }, { "key2", 20 } };
    EXPECT_EQ(DragDropFuncWrapper::GetSummaryString(summary), "key1-10;key2-20;");
}

/**
 * @tc.name: IsTextCategoryComponentCoverage
 * @tc.desc: Cover IsTextCategoryComponent for text tags and non-text tags.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, IsTextCategoryComponentCoverage, TestSize.Level1)
{
    EXPECT_TRUE(DragDropFuncWrapper::IsTextCategoryComponent(V2::TEXT_ETS_TAG));
    EXPECT_TRUE(DragDropFuncWrapper::IsTextCategoryComponent(V2::TEXTAREA_ETS_TAG));
    EXPECT_TRUE(DragDropFuncWrapper::IsTextCategoryComponent(V2::TEXTINPUT_ETS_TAG));
    EXPECT_TRUE(DragDropFuncWrapper::IsTextCategoryComponent(V2::RICH_EDITOR_ETS_TAG));
    EXPECT_TRUE(DragDropFuncWrapper::IsTextCategoryComponent(V2::SEARCH_Field_ETS_TAG));
    EXPECT_FALSE(DragDropFuncWrapper::IsTextCategoryComponent(V2::IMAGE_ETS_TAG));
    EXPECT_FALSE(DragDropFuncWrapper::IsTextCategoryComponent(""));
}

/**
 * @tc.name: ConvertPointerEventCoverage
 * @tc.desc: Cover ConvertPointerEvent field mapping and GetPointerEventAction switch branches.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, ConvertPointerEventCoverage, TestSize.Level1)
{
    const std::pair<TouchType, PointerAction> cases[] = {
        { TouchType::CANCEL, PointerAction::CANCEL },
        { TouchType::DOWN, PointerAction::DOWN },
        { TouchType::MOVE, PointerAction::MOVE },
        { TouchType::UP, PointerAction::UP },
        { TouchType::PULL_MOVE, PointerAction::PULL_MOVE },
        { TouchType::PULL_UP, PointerAction::PULL_UP },
        { TouchType::PULL_IN_WINDOW, PointerAction::PULL_IN_WINDOW },
        { TouchType::PULL_OUT_WINDOW, PointerAction::PULL_OUT_WINDOW },
    };
    for (const auto& [touchType, pointerAction] : cases) {
        TouchEvent touchPoint;
        touchPoint.id = 3;
        touchPoint.touchEventId = 42;
        touchPoint.type = touchType;
        touchPoint.x = 11.0f;
        touchPoint.y = 12.0f;
        touchPoint.screenX = 13.0f;
        touchPoint.screenY = 14.0f;
        touchPoint.globalDisplayX = 15.0f;
        touchPoint.globalDisplayY = 16.0f;
        touchPoint.deviceId = 7;
        touchPoint.targetDisplayId = 9;
        touchPoint.pressedKeyCodes_ = { KeyCode::KEY_CTRL_LEFT, KeyCode::KEY_CTRL_RIGHT };
        DragPointerEvent event;
        DragDropFuncWrapper::ConvertPointerEvent(touchPoint, event);
        EXPECT_EQ(event.pointerId, 3);
        EXPECT_EQ(event.pointerEventId, 42);
        EXPECT_EQ(event.windowX, 11.0f);
        EXPECT_EQ(event.windowY, 12.0f);
        EXPECT_EQ(event.displayX, 13.0f);
        EXPECT_EQ(event.displayY, 14.0f);
        EXPECT_EQ(event.globalDisplayX, 15.0f);
        EXPECT_EQ(event.globalDisplayY, 16.0f);
        EXPECT_EQ(event.deviceId, 7);
        EXPECT_EQ(event.displayId, 9);
        EXPECT_EQ(event.x, 11.0f);
        EXPECT_EQ(event.y, 12.0f);
        ASSERT_EQ(event.pressedKeyCodes.size(), 2UL);
        EXPECT_EQ(event.pressedKeyCodes[0], KeyCode::KEY_CTRL_LEFT);
        EXPECT_EQ(event.action, pointerAction);
    }

    // unknown touch type maps to UNKNOWN action
    TouchEvent touchPoint;
    touchPoint.type = TouchType::PULL_DOWN;
    DragPointerEvent event;
    DragDropFuncWrapper::ConvertPointerEvent(touchPoint, event);
    EXPECT_EQ(event.action, PointerAction::UNKNOWN);
}

/**
 * @tc.name: GetPixelMapScaleFrameNodeCoverage
 * @tc.desc: Cover GetPixelMapScale guards for null frame node and missing pixel map.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetPixelMapScaleFrameNodeCoverage, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    EXPECT_FLOAT_EQ(DragDropFuncWrapper::GetPixelMapScale(nullNode), 1.0f);

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    // no drag pixel map attached -> default scale
    EXPECT_FLOAT_EQ(DragDropFuncWrapper::GetPixelMapScale(frameNode), 1.0f);
}

/**
 * @tc.name: GetScaleWidthCoverage
 * @tc.desc: Cover GetScaleWidth for a container without pipeline state.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetScaleWidthCoverage, TestSize.Level1)
{
    double scale = DragDropFuncWrapper::GetScaleWidth(TEST_CONTAINER_ID);
    EXPECT_DOUBLE_EQ(scale, -1.0);
}

/**
 * @tc.name: ResetNodeCoverage
 * @tc.desc: Cover ResetNode guards for null node and disabled default animation.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, ResetNodeCoverage, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    DragDropFuncWrapper::ResetNode(nullNode);

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    // defaultAnimationBeforeLifting defaults to false -> early return, no crash
    DragDropFuncWrapper::ResetNode(frameNode);

    DragPreviewOption option;
    option.defaultAnimationBeforeLifting = true;
    frameNode->SetDragPreviewOptions(option);
    DragDropFuncWrapper::ResetNode(frameNode);
    EXPECT_EQ(frameNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::VISIBLE);
}

/**
 * @tc.name: GetScreenShotPixelMapCoverage
 * @tc.desc: Cover GetScreenShotPixelMap guards for null node and missing render context.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetScreenShotPixelMapCoverage, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    EXPECT_EQ(DragDropFuncWrapper::GetScreenShotPixelMap(nullNode), nullptr);

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    // render context exists but no snapshot was rendered -> nullptr from mock pipeline
    auto pixelMap = DragDropFuncWrapper::GetScreenShotPixelMap(frameNode);
    EXPECT_EQ(pixelMap, nullptr);
}

/**
 * @tc.name: GetPreviewPixelMapByInspectorIdCoverage
 * @tc.desc: Cover GetPreviewPixelMapByInspectorId guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetPreviewPixelMapByInspectorIdCoverage, TestSize.Level1)
{
    EXPECT_EQ(DragDropFuncWrapper::GetPreviewPixelMapByInspectorId("", nullptr), nullptr);

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    // no pipeline attached to the node -> guard returns nullptr
    EXPECT_EQ(DragDropFuncWrapper::GetPreviewPixelMapByInspectorId("nodeA", frameNode), nullptr);
}

/**
 * @tc.name: GetPreviewPixelMapCoverage
 * @tc.desc: Cover GetPreviewPixelMap fallback to screenshot when inspector lookup fails.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetPreviewPixelMapCoverage, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    EXPECT_EQ(DragDropFuncWrapper::GetPreviewPixelMap("nodeA", nullNode), nullptr);

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(DragDropFuncWrapper::GetPreviewPixelMap("nodeA", frameNode), nullptr);
}

/**
 * @tc.name: GetThumbnailPixelMapAsyncCoverage
 * @tc.desc: Cover GetThumbnailPixelMapAsync guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetThumbnailPixelMapAsyncCoverage, TestSize.Level1)
{
    RefPtr<GestureEventHub> nullHub = nullptr;
    DragDropFuncWrapper::GetThumbnailPixelMapAsync(nullHub);

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->AttachHost(frameNode);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    ASSERT_NE(gestureHub->GetFrameNode(), nullptr);
    ASSERT_NE(frameNode->GetRenderContext(), nullptr);
    // the host render context cannot create the async snapshot task, so no pixel map is set
    DragDropFuncWrapper::GetThumbnailPixelMapAsync(gestureHub);
    EXPECT_EQ(gestureHub->GetPixelMap(), nullptr);
    EXPECT_EQ(gestureHub->GetDragPreviewPixelMap(), nullptr);
}

/**
 * @tc.name: CheckIfNeedGetThumbnailPixelMapCoverage
 * @tc.desc: Cover CheckIfNeedGetThumbnailPixelMap guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, CheckIfNeedGetThumbnailPixelMapCoverage, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    EXPECT_FALSE(DragDropFuncWrapper::CheckIfNeedGetThumbnailPixelMap(nullNode, 1));

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    // no pipeline attached -> guard returns false
    EXPECT_FALSE(DragDropFuncWrapper::CheckIfNeedGetThumbnailPixelMap(frameNode, 1));
}

/**
 * @tc.name: GetFrameNodeByKeyCoverage
 * @tc.desc: Cover GetFrameNodeByKey BFS search for hit and miss paths.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetFrameNodeByKeyCoverage, TestSize.Level1)
{
    // NOTE: passing a null root crashes the upstream implementation (missing null
    // guard before elements.push(root)), so only valid roots are exercised here.

    auto root = CreatePlainFrameNode();
    ASSERT_NE(root, nullptr);
    root->UpdateInspectorId("rootId");
    auto child = CreatePlainFrameNode(V2::COLUMN_ETS_TAG);
    ASSERT_NE(child, nullptr);
    child->UpdateInspectorId("childId");
    root->AddChild(child);

    auto found = DragDropFuncWrapper::GetFrameNodeByKey(root, "childId");
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->GetInspectorId().value_or(""), "childId");

    EXPECT_EQ(DragDropFuncWrapper::GetFrameNodeByKey(root, "missing"), nullptr);
}

/**
 * @tc.name: GetFrameNodeByInspectorIdVisibilityCoverage
 * @tc.desc: Cover GetFrameNodeByInspectorId visibility guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetFrameNodeByInspectorIdVisibilityCoverage, TestSize.Level1)
{
    auto root = CreatePlainFrameNode();
    ASSERT_NE(root, nullptr);
    root->UpdateInspectorId("visRoot");
    auto child = CreatePlainFrameNode();
    ASSERT_NE(child, nullptr);
    child->UpdateInspectorId("hiddenChild");
    child->GetLayoutProperty()->UpdateVisibility(VisibleType::INVISIBLE);
    root->AddChild(child);

    // no pipeline bound: Inspector::GetFrameNodeByKey may fail -> nullptr
    auto result = DragDropFuncWrapper::GetFrameNodeByInspectorId("hiddenChild");
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: GetPaintRectFamilyCoverage
 * @tc.desc: Cover GetPaintRectToScreen family guards for nodes without layout/pipeline.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetPaintRectFamilyCoverage, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    auto rect = DragDropFuncWrapper::GetPaintRectToScreen(nullNode);
    EXPECT_EQ(rect, RectF());
    rect = DragDropFuncWrapper::GetPaintRectToWindowWithoutRotate(nullNode);
    EXPECT_EQ(rect, RectF());
    rect = DragDropFuncWrapper::GetPaintRectToScreenWithoutRotate(nullNode);
    EXPECT_EQ(rect, RectF());
    auto offset = DragDropFuncWrapper::GetFrameNodeOffsetToScreen(nullNode);
    EXPECT_EQ(offset, OffsetF());
    DragDropFuncWrapper::UpdateNodePositionToScreen(nullNode, OffsetF(1.0f, 1.0f));
    DragDropFuncWrapper::UpdateNodePositionToWindow(nullNode, OffsetF(1.0f, 1.0f));

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto geo = frameNode->GetGeometryNode();
    geo->SetFrameSize(SizeF(NODE_WIDTH, NODE_HEIGHT));
    geo->SetFrameOffset(OffsetF(2.0f, 3.0f));
    rect = DragDropFuncWrapper::GetPaintRectToScreen(frameNode);
    EXPECT_EQ(rect, RectF());
    offset = DragDropFuncWrapper::GetFrameNodeOffsetToScreen(frameNode);
    EXPECT_EQ(offset, OffsetF());
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    // no parent and no window offset: both variants write the given offset as the node position
    DragDropFuncWrapper::UpdateNodePositionToScreen(frameNode, OffsetF(5.0f, 6.0f));
    EXPECT_EQ(renderContext->GetPosition(), OffsetT<Dimension>(Dimension(5.0f), Dimension(6.0f)));
    DragDropFuncWrapper::UpdateNodePositionToWindow(frameNode, OffsetF(7.0f, 8.0f));
    EXPECT_EQ(renderContext->GetPosition(), OffsetT<Dimension>(Dimension(7.0f), Dimension(8.0f)));
}

/**
 * @tc.name: UpdatePositionFromFrameNodeCoverage
 * @tc.desc: Cover UpdatePositionFromFrameNode guard and target placement.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, UpdatePositionFromFrameNodeCoverage, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    DragDropFuncWrapper::UpdatePositionFromFrameNode(nullNode, nullNode, 1.0f, 2.0f);

    auto targetNode = CreatePlainFrameNode();
    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(targetNode, nullptr);
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = targetNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    // guard: a null source node leaves the target position untouched
    DragDropFuncWrapper::UpdatePositionFromFrameNode(targetNode, nullNode, 1.0f, 2.0f);
    EXPECT_EQ(renderContext->GetPosition(), std::nullopt);

    // the source node has an empty paint rect, so its center is (0, 0) and the target is placed at
    // the center minus half of the given size
    DragDropFuncWrapper::UpdatePositionFromFrameNode(targetNode, frameNode, 1.0f, 2.0f);
    EXPECT_EQ(renderContext->GetPosition(), OffsetT<Dimension>(Dimension(-0.5f), Dimension(-1.0f)));
}

/**
 * @tc.name: CheckInSceneBoardWindowCoverage
 * @tc.desc: Cover CheckInSceneBoardWindow with and without a scene board window and as a sub container.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, CheckInSceneBoardWindowCoverage, TestSize.Level1)
{
    MockContainer::SetUp();
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    container->SetIsSceneBoardWindow(false);
    container->isSubContainer_ = false;
    EXPECT_FALSE(DragDropFuncWrapper::CheckInSceneBoardWindow());
    container->SetIsSceneBoardWindow(true);
    EXPECT_TRUE(DragDropFuncWrapper::CheckInSceneBoardWindow());
    container->SetIsSceneBoardWindow(false);
    container->isSubContainer_ = true;
    EXPECT_FALSE(DragDropFuncWrapper::CheckInSceneBoardWindow());
    container->isSubContainer_ = false;
}

/**
 * @tc.name: RecordMenuWrapperNodeForDragCoverage
 * @tc.desc: Cover RecordMenuWrapperNodeForDrag without and with a menu subwindow.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, RecordMenuWrapperNodeForDragCoverage, TestSize.Level1)
{
    auto dragDropManager = GetCurrentDragDropManager();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->SetMenuWrapperNode(nullptr);

    // guard: no menu subwindow for the current container, nothing is recorded
    auto menuSubwindow = SubwindowManager::GetInstance()->GetSubwindowByType(
        Container::CurrentId(), SubwindowType::TYPE_MENU);
    ASSERT_EQ(menuSubwindow, nullptr);
    DragDropFuncWrapper::RecordMenuWrapperNodeForDrag(1);
    EXPECT_EQ(dragDropManager->GetMenuWrapperNode(), nullptr);

    // with a menu subwindow, the first MenuWrapper child of the overlay root node is recorded
    auto rootNode = CreatePlainFrameNode();
    auto menuWrapperNode = CreatePlainFrameNode(V2::MENU_WRAPPER_ETS_TAG);
    ASSERT_NE(rootNode, nullptr);
    ASSERT_NE(menuWrapperNode, nullptr);
    rootNode->AddChild(menuWrapperNode);
    auto overlayManager = AceType::MakeRefPtr<OverlayManager>(rootNode);
    ASSERT_NE(overlayManager, nullptr);

    auto subwindow = AceType::MakeRefPtr<testing::NiceMock<MockSubwindow>>();
    ASSERT_NE(subwindow, nullptr);
    ON_CALL(*subwindow, GetChildContainerId()).WillByDefault(testing::Return(MENU_CHILD_CONTAINER_ID));
    ON_CALL(*subwindow, GetOverlayManager()).WillByDefault(testing::Return(overlayManager));
    {
        ScopedMenuSubwindow menuSubwindowGuard(subwindow);
        DragDropFuncWrapper::RecordMenuWrapperNodeForDrag(1);
        EXPECT_EQ(dragDropManager->GetMenuWrapperNode(), menuWrapperNode);
    }
    dragDropManager->SetMenuWrapperNode(nullptr);
}

/**
 * @tc.name: SetMenuSubWindowTouchableCoverage
 * @tc.desc: Cover SetMenuSubWindowTouchable without and with a menu subwindow.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, SetMenuSubWindowTouchableCoverage, TestSize.Level1)
{
    // guard: no menu subwindow for the current container, there is nothing to forward the state to
    auto menuSubwindow = SubwindowManager::GetInstance()->GetSubwindowByType(
        Container::CurrentId(), SubwindowType::TYPE_MENU);
    ASSERT_EQ(menuSubwindow, nullptr);
    DragDropFuncWrapper::SetMenuSubWindowTouchable(true);
    DragDropFuncWrapper::SetMenuSubWindowTouchable(false);

    // with a menu subwindow, the touchable state is forwarded unchanged
    auto subwindow = AceType::MakeRefPtr<testing::NiceMock<MockSubwindow>>();
    ASSERT_NE(subwindow, nullptr);
    ON_CALL(*subwindow, GetChildContainerId()).WillByDefault(testing::Return(MENU_CHILD_CONTAINER_ID));
    EXPECT_CALL(*subwindow, SetWindowTouchable(true)).Times(1);
    EXPECT_CALL(*subwindow, SetWindowTouchable(false)).Times(1);
    {
        ScopedMenuSubwindow menuSubwindowGuard(subwindow);
        DragDropFuncWrapper::SetMenuSubWindowTouchable(true);
        DragDropFuncWrapper::SetMenuSubWindowTouchable(false);
    }
}

/**
 * @tc.name: HandleBackPressHideMenuCoverage
 * @tc.desc: Cover HandleBackPressHideMenu raising the drag node clean flag.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, HandleBackPressHideMenuCoverage, TestSize.Level1)
{
    // in unit tests the main pipeline lookup resolves to the mock pipeline
    auto mainPipeline = PipelineContext::GetMainPipelineContext();
    ASSERT_NE(mainPipeline, nullptr);
    auto dragDropManager = mainPipeline->GetDragDropManager();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->SetIsDragNodeNeedClean(false);

    DragDropFuncWrapper::HandleBackPressHideMenu();

    // the drag node clean flag is raised before the container of the main pipeline is looked up
    EXPECT_TRUE(dragDropManager->IsDragNodeNeedClean());
    dragDropManager->SetIsDragNodeNeedClean(false);
}

/**
 * @tc.name: SetDragStartRequestStatusCoverage
 * @tc.desc: Cover SetDragStartRequestStatus forwarding to the drag drop manager of the current pipeline.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, SetDragStartRequestStatusCoverage, TestSize.Level1)
{
    auto& controller = DragDropGlobalController::GetInstance();
    DragStartRequestStatus originalStatus = controller.GetDragStartRequestStatus();
    controller.SetAsyncDragCallback(nullptr);

    DragDropFuncWrapper::SetDragStartRequestStatus(DragStartRequestStatus::WAITING);
    EXPECT_EQ(controller.GetDragStartRequestStatus(), DragStartRequestStatus::WAITING);

    // without a pending async drag callback, READY is not applied
    DragDropFuncWrapper::SetDragStartRequestStatus(DragStartRequestStatus::READY);
    EXPECT_EQ(controller.GetDragStartRequestStatus(), DragStartRequestStatus::WAITING);

    int32_t asyncDragCallbackCount = 0;
    controller.SetAsyncDragCallback([&asyncDragCallbackCount]() { ++asyncDragCallbackCount; });
    DragDropFuncWrapper::SetDragStartRequestStatus(DragStartRequestStatus::READY);
    EXPECT_EQ(controller.GetDragStartRequestStatus(), DragStartRequestStatus::READY);
    EXPECT_EQ(asyncDragCallbackCount, 1);

    controller.SetAsyncDragCallback(nullptr);
    controller.SetDragStartRequestStatus(originalStatus);
}

/**
 * @tc.name: SetExtraInfoCoverage
 * @tc.desc: Cover SetExtraInfo forwarding the extra info to the drag drop manager.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, SetExtraInfoCoverage, TestSize.Level1)
{
    auto dragDropManager = GetCurrentDragDropManager();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->ClearExtraInfo();

    DragDropFuncWrapper::SetExtraInfo(TEST_CONTAINER_ID, "extra");
    // read the member directly: a unit test mock replaces DragDropManager::GetExtraInfo with an empty string
    EXPECT_EQ(dragDropManager->extraInfo_, "extra");

    dragDropManager->ClearExtraInfo();
}

/**
 * @tc.name: SetDraggingPointerAndPressedStateCoverage
 * @tc.desc: Cover SetDraggingPointerAndPressedState updating the dragging pointer and pressed state.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, SetDraggingPointerAndPressedStateCoverage, TestSize.Level1)
{
    constexpr int32_t POINTER_ID = 1;
    constexpr int32_t PREVIOUS_POINTER_ID = 5;
    auto dragDropManager = GetCurrentDragDropManager();
    ASSERT_NE(dragDropManager, nullptr);
    dragDropManager->SetDraggingPointer(PREVIOUS_POINTER_ID);
    dragDropManager->SetDraggingPressedState(false);

    DragDropFuncWrapper::SetDraggingPointerAndPressedState(POINTER_ID, TEST_CONTAINER_ID);
    EXPECT_TRUE(dragDropManager->IsSameDraggingPointer(POINTER_ID));
    EXPECT_FALSE(dragDropManager->IsSameDraggingPointer(PREVIOUS_POINTER_ID));
    EXPECT_TRUE(dragDropManager->IsDraggingPressed(POINTER_ID));
    EXPECT_FALSE(dragDropManager->IsDraggingPressed(PREVIOUS_POINTER_ID));

    dragDropManager->SetDraggingPointer(-1);
    dragDropManager->SetDraggingPressedState(false);
}

/**
 * @tc.name: IsNeedCreateTiledPixelMapCoverage
 * @tc.desc: Cover IsNeedCreateTiledPixelMap guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, IsNeedCreateTiledPixelMapCoverage, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    RefPtr<DragEventActuator> nullActuator = nullptr;
    EXPECT_FALSE(DragDropFuncWrapper::IsNeedCreateTiledPixelMap(nullNode, nullActuator, SourceType::MOUSE));

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    // multi-selection disabled -> false
    EXPECT_FALSE(DragDropFuncWrapper::IsNeedCreateTiledPixelMap(frameNode, nullActuator, SourceType::MOUSE));
}

/**
 * @tc.name: GetGatherNodePreviewPixelMapCoverage
 * @tc.desc: Cover GetGatherNodePreviewPixelMap inspectorId branch fallback.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, GetGatherNodePreviewPixelMapCoverage, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    EXPECT_EQ(DragDropFuncWrapper::GetGatherNodePreviewPixelMap(nullNode), nullptr);

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    DragDropInfo info;
    info.inspectorId = "someNode";
    frameNode->SetDragPreview(info);
    // inspector lookup without pipeline fails; screenshot fallback also returns null on host
    EXPECT_EQ(DragDropFuncWrapper::GetGatherNodePreviewPixelMap(frameNode), nullptr);

    DragDropInfo emptyInfo;
    frameNode->SetDragPreview(emptyInfo);
    EXPECT_EQ(DragDropFuncWrapper::GetGatherNodePreviewPixelMap(frameNode), nullptr);
}

/**
 * @tc.name: IsGlobalStatusSuitableForDraggingCoverage
 * @tc.desc: Cover IsGlobalStatusSuitableForDragging without pipeline and with idle manager.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, IsGlobalStatusSuitableForDraggingCoverage, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    if (!pipeline->GetDragDropManager()) {
        pipeline->dragDropManager_ = AceType::MakeRefPtr<DragDropManager>();
    }
    pipeline->dragDropManager_->dragDropState_ = DragDropMgrState::IDLE;
    EXPECT_TRUE(DragDropFuncWrapper::IsGlobalStatusSuitableForDragging());

    pipeline->dragDropManager_->dragDropState_ = DragDropMgrState::DRAGGING;
    EXPECT_FALSE(DragDropFuncWrapper::IsGlobalStatusSuitableForDragging());
    pipeline->dragDropManager_->dragDropState_ = DragDropMgrState::IDLE;
}

/**
 * @tc.name: ApplyNewestOptionExecutedFromModifierCoverage
 * @tc.desc: Cover ApplyNewestOptionExecutedFromModifierToNode with default, unfilled shadow and full options.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, ApplyNewestOptionExecutedFromModifierCoverage, TestSize.Level1)
{
    auto holderNode = CreatePlainFrameNode();
    auto targetNode = CreatePlainFrameNode();
    ASSERT_NE(holderNode, nullptr);
    ASSERT_NE(targetNode, nullptr);
    auto renderContext = targetNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    DragPreviewOption emptyOption;
    holderNode->SetDragPreviewOptions(emptyOption);
    // the options are read from the target node: defaults only apply the opacity
    DragDropFuncWrapper::ApplyNewestOptionExecutedFromModifierToNode(holderNode, targetNode);
    ASSERT_TRUE(renderContext->GetOpacity().has_value());
    EXPECT_DOUBLE_EQ(renderContext->GetOpacity().value(), 1.0);
    EXPECT_FALSE(renderContext->GetBackShadow().has_value());
    EXPECT_FALSE(renderContext->GetBorderRadius().has_value());
    EXPECT_FALSE(renderContext->GetClipEdge().value_or(false));

    // an unfilled shadow is set after the lifting animation, so it is not written to the node
    DragPreviewOption shadowOption;
    auto unfilledShadow = Shadow::CreateShadow(ShadowStyle::OuterDefaultXS);
    unfilledShadow.SetIsFilled(false);
    shadowOption.options.shadow = unfilledShadow;
    targetNode->SetDragPreviewOptions(shadowOption);
    DragDropFuncWrapper::ApplyNewestOptionExecutedFromModifierToNode(holderNode, targetNode);
    EXPECT_FALSE(renderContext->GetBackShadow().has_value());

    DragPreviewOption fullOption;
    fullOption.options.opacity = 0.5f;
    auto filledShadow = Shadow::CreateShadow(ShadowStyle::OuterDefaultXS);
    filledShadow.SetIsFilled(true);
    fullOption.options.shadow = filledShadow;
    fullOption.options.borderRadius = BorderRadiusProperty(1.0_vp);
    targetNode->SetDragPreviewOptions(fullOption);
    DragDropFuncWrapper::ApplyNewestOptionExecutedFromModifierToNode(holderNode, targetNode);
    ASSERT_TRUE(renderContext->GetOpacity().has_value());
    EXPECT_DOUBLE_EQ(renderContext->GetOpacity().value(), 0.5);
    ASSERT_TRUE(renderContext->GetBackShadow().has_value());
    EXPECT_DOUBLE_EQ(renderContext->GetBackShadow().value().GetBlurRadius(), filledShadow.GetBlurRadius());
    EXPECT_TRUE(renderContext->GetBorderRadius().has_value());
    EXPECT_TRUE(renderContext->GetClipEdge().value_or(false));
}

/**
 * @tc.name: ResolveAutoHideTargetsCoverage
 * @tc.desc: Cover ResolveAutoHideTargetsByUniqueId and UpdateAutoHideTargetVisibility guards.
 * @tc.type: FUNC
 */
HWTEST_F(DragDropFuncWrapperTestNgCoverageV2, ResolveAutoHideTargetsCoverage, TestSize.Level1)
{
    std::vector<int32_t> emptyIds;
    auto targets = DragDropFuncWrapper::ResolveAutoHideTargetsByUniqueId(emptyIds);
    EXPECT_TRUE(targets.empty());

    auto frameNode = CreatePlainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    EXPECT_TRUE(DragDropFuncWrapper::UpdateAutoHideTargetVisibility(frameNode));
}
} // namespace OHOS::Ace::NG
