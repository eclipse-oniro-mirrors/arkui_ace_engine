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

#include "gtest/gtest.h"

#define private public // NOLINT
#define protected public // NOLINT
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/web/web_pattern.h"
#include "core/components_ng/pattern/web/web_select_overlay.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_node.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/pattern/select_overlay/magnifier_controller.h"
#include "core/components_ng/manager/safe_area/safe_area_manager.h"
#include "core/components_v2/inspector/inspector_constants.h"
#undef protected
#undef private
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace;
using namespace OHOS::NWeb;
using namespace OHOS::Rosen;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TEST_CENTER_X = 100;
constexpr int32_t TEST_CENTER_Y = 200;
constexpr float TEST_WEB_OFFSET_X = 10.0f;
constexpr float TEST_WEB_OFFSET_Y = 20.0f;
constexpr float TEST_HANDLE_X = 50.0f;
constexpr float TEST_HANDLE_Y = 100.0f;
constexpr float TEST_HANDLE_WIDTH = 20.0f;
constexpr float TEST_HANDLE_HEIGHT = 40.0f;
constexpr uint32_t TEST_KEYBOARD_START = 800;
constexpr uint32_t TEST_KEYBOARD_END = 1200;
constexpr float EPSILON = 0.001f;
} // namespace

class WebMagnifierTest : public testing::Test {
public:
    void SetUp() override
    {
        MockPipelineContext::SetUp();
    }
    void TearDown() override
    {
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: WebPattern_OnMagnifierHandleMove_ShowMagnifier
 * @tc.desc: Test OnMagnifierHandleMove shows magnifier when no keyboard overlap.
 * @tc.type: FUNC
 */
HWTEST_F(WebMagnifierTest, WebPattern_OnMagnifierHandleMove_ShowMagnifier, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();

    webPattern->magnifierController_ = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(webPattern));
    ASSERT_NE(webPattern->magnifierController_, nullptr);

    webPattern->OnMagnifierHandleMove(TEST_CENTER_X, TEST_CENTER_Y);

    auto offset = webPattern->magnifierController_->GetLocalOffset();
    EXPECT_NEAR(offset.GetX(), static_cast<float>(TEST_CENTER_X), EPSILON);
    EXPECT_NEAR(offset.GetY(), static_cast<float>(TEST_CENTER_Y), EPSILON);
#endif
}

/**
 * @tc.name: WebPattern_OnMagnifierHandleMove_KeyboardClosesMagnifier
 * @tc.desc: Test OnMagnifierHandleMove does not update offset when y is within keyboard area.
 * @tc.type: FUNC
 */
HWTEST_F(WebMagnifierTest, WebPattern_OnMagnifierHandleMove_KeyboardClosesMagnifier, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();

    webPattern->magnifierController_ = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(webPattern));
    ASSERT_NE(webPattern->magnifierController_, nullptr);

    webPattern->magnifierController_->SetLocalOffset(OffsetF(0.0f, 0.0f));

    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    ASSERT_NE(safeAreaManager, nullptr);
    safeAreaManager->keyboardWebInset_ = { TEST_KEYBOARD_START, TEST_KEYBOARD_END };

    webPattern->webOffset_ = OffsetF(TEST_WEB_OFFSET_X, TEST_WEB_OFFSET_Y);

    int y = static_cast<int>(TEST_KEYBOARD_START - TEST_WEB_OFFSET_Y + 1);
    webPattern->OnMagnifierHandleMove(TEST_CENTER_X, y);

    auto offset = webPattern->magnifierController_->GetLocalOffset();
    EXPECT_NEAR(offset.GetX(), 0.0f, EPSILON);
    EXPECT_NEAR(offset.GetY(), 0.0f, EPSILON);
#endif
}

/**
 * @tc.name: WebPattern_OnMagnifierHandleMove_NoKeyboardInset
 * @tc.desc: Test OnMagnifierHandleMove shows magnifier when keyboard inset length is zero.
 * @tc.type: FUNC
 */
HWTEST_F(WebMagnifierTest, WebPattern_OnMagnifierHandleMove_NoKeyboardInset, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();

    webPattern->magnifierController_ = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(webPattern));
    ASSERT_NE(webPattern->magnifierController_, nullptr);

    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    ASSERT_NE(safeAreaManager, nullptr);
    safeAreaManager->keyboardWebInset_ = { 0, 0 };

    webPattern->OnMagnifierHandleMove(TEST_CENTER_X, TEST_CENTER_Y);

    auto offset = webPattern->magnifierController_->GetLocalOffset();
    EXPECT_NEAR(offset.GetX(), static_cast<float>(TEST_CENTER_X), EPSILON);
    EXPECT_NEAR(offset.GetY(), static_cast<float>(TEST_CENTER_Y), EPSILON);
#endif
}

/**
 * @tc.name: WebPattern_OnMagnifierHandleMove_NullMagnifierController
 * @tc.desc: Test OnMagnifierHandleMove when magnifierController_ is null, keyboard condition is true but skipped.
 * @tc.type: FUNC
 */
HWTEST_F(WebMagnifierTest, WebPattern_OnMagnifierHandleMove_NullMagnifierController, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();

    webPattern->magnifierController_ = nullptr;

    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    ASSERT_NE(safeAreaManager, nullptr);
    safeAreaManager->keyboardWebInset_ = { TEST_KEYBOARD_START, TEST_KEYBOARD_END };

    webPattern->webOffset_ = OffsetF(TEST_WEB_OFFSET_X, TEST_WEB_OFFSET_Y);

    int y = static_cast<int>(TEST_KEYBOARD_START - TEST_WEB_OFFSET_Y + 1);
    webPattern->OnMagnifierHandleMove(TEST_CENTER_X, y);
    EXPECT_EQ(webPattern->magnifierController_, nullptr);
#endif
}

/**
 * @tc.name: WebPattern_OnMagnifierHandleMove_YAboveKeyboard
 * @tc.desc: Test OnMagnifierHandleMove shows magnifier when y is above keyboard area.
 * @tc.type: FUNC
 */
HWTEST_F(WebMagnifierTest, WebPattern_OnMagnifierHandleMove_YAboveKeyboard, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();

    webPattern->magnifierController_ = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(webPattern));
    ASSERT_NE(webPattern->magnifierController_, nullptr);

    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    ASSERT_NE(safeAreaManager, nullptr);
    safeAreaManager->keyboardWebInset_ = { TEST_KEYBOARD_START, TEST_KEYBOARD_END };

    webPattern->webOffset_ = OffsetF(TEST_WEB_OFFSET_X, TEST_WEB_OFFSET_Y);

    int y = static_cast<int>(TEST_KEYBOARD_START - TEST_WEB_OFFSET_Y - 1);
    webPattern->OnMagnifierHandleMove(TEST_CENTER_X, y);

    auto offset = webPattern->magnifierController_->GetLocalOffset();
    EXPECT_NEAR(offset.GetX(), static_cast<float>(TEST_CENTER_X), EPSILON);
    EXPECT_NEAR(offset.GetY(), static_cast<float>(y), EPSILON);
#endif
}

/**
 * @tc.name: WebSelectOverlay_OnMagnifierHandleMove_NullPattern
 * @tc.desc: Test WebSelectOverlay::OnMagnifierHandleMove when pattern is null.
 * @tc.type: FUNC
 */
HWTEST_F(WebMagnifierTest, WebSelectOverlay_OnMagnifierHandleMove_NullPattern, TestSize.Level1)
{
    WeakPtr<TextBase> textBase = nullptr;
    WebSelectOverlay overlay(textBase);
    RectF handleRect;
    overlay.OnMagnifierHandleMove(handleRect);
    EXPECT_EQ(overlay.GetPattern<WebPattern>(), nullptr);
}

/**
 * @tc.name: WebSelectOverlay_OnMagnifierHandleMove_ValidPattern
 * @tc.desc: Test WebSelectOverlay::OnMagnifierHandleMove calculates correct local coordinates.
 * @tc.type: FUNC
 */
HWTEST_F(WebMagnifierTest, WebSelectOverlay_OnMagnifierHandleMove_ValidPattern, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();

    webPattern->magnifierController_ = AceType::MakeRefPtr<MagnifierController>(WeakPtr<Pattern>(webPattern));
    ASSERT_NE(webPattern->magnifierController_, nullptr);

    webPattern->webOffset_ = OffsetF(TEST_WEB_OFFSET_X, TEST_WEB_OFFSET_Y);

    WebSelectOverlay overlay(webPattern);
    RectF handleRect(TEST_HANDLE_X, TEST_HANDLE_Y, TEST_HANDLE_WIDTH, TEST_HANDLE_HEIGHT);

    overlay.OnMagnifierHandleMove(handleRect);

    float expectedX = TEST_HANDLE_X - TEST_WEB_OFFSET_X + TEST_HANDLE_WIDTH / 2.0f;
    float expectedY = TEST_HANDLE_Y - TEST_WEB_OFFSET_Y + TEST_HANDLE_HEIGHT / 2.0f;
    auto offset = webPattern->magnifierController_->GetLocalOffset();
    EXPECT_NEAR(offset.GetX(), expectedX, EPSILON);
    EXPECT_NEAR(offset.GetY(), expectedY, EPSILON);
#endif
}

/**
 * @tc.name: WebSelectOverlay_OnHandleMoveStart_SetsHandleCircleHidden
 * @tc.desc: Test OnHandleMoveStart calls SetHandleCircleIsShow with false.
 * @tc.type: FUNC
 */
HWTEST_F(WebMagnifierTest, WebSelectOverlay_OnHandleMoveStart_SetsHandleCircleHidden, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();
    WebSelectOverlay overlay(webPattern);

    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSelectOverlayManager();
    ASSERT_NE(manager, nullptr);
    SelectOverlayInfo info;
    info.isSingleHandle = false;
    auto infoPtr = std::make_shared<SelectOverlayInfo>(info);
    auto selectOverlayNode = SelectOverlayNode::CreateSelectOverlayNode(infoPtr);
    manager->selectOverlayItem_ = selectOverlayNode;
    auto current = manager->selectOverlayItem_.Upgrade();
    ASSERT_NE(current, nullptr);
    manager->selectContentManager_ = AceType::MakeRefPtr<SelectContentOverlayManager>(frameNode);

    GestureEvent event;
    EXPECT_FALSE(overlay.selectOverlayDragging_);
    overlay.OnHandleMoveStart(event, true);
    EXPECT_TRUE(overlay.selectOverlayDragging_);
#endif
}

/**
 * @tc.name: WebSelectOverlay_OnHandleMoveDone_SetsHandleCircleShown
 * @tc.desc: Test OnHandleMoveDone calls SetHandleCircleIsShow with true and resets dragging.
 * @tc.type: FUNC
 */
HWTEST_F(WebMagnifierTest, WebSelectOverlay_OnHandleMoveDone_SetsHandleCircleShown, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();
    WebSelectOverlay overlay(webPattern);

    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto manager = pipeline->GetSelectOverlayManager();
    ASSERT_NE(manager, nullptr);
    SelectOverlayInfo info;
    info.isSingleHandle = false;
    auto infoPtr = std::make_shared<SelectOverlayInfo>(info);
    auto selectOverlayNode = SelectOverlayNode::CreateSelectOverlayNode(infoPtr);
    manager->selectOverlayItem_ = selectOverlayNode;
    auto current = manager->selectOverlayItem_.Upgrade();
    ASSERT_NE(current, nullptr);
    manager->selectContentManager_ = AceType::MakeRefPtr<SelectContentOverlayManager>(frameNode);

    overlay.selectOverlayDragging_ = true;
    RectF handleRect;
    overlay.OnHandleMoveDone(handleRect, true);
    EXPECT_FALSE(overlay.selectOverlayDragging_);
#endif
}
} // namespace OHOS::Ace::NG
