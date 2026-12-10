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

#include <cstddef>
#include <cstdint>
#include <functional>
#include <list>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "test/mock/frameworks/core/common/mock_image_analyzer_manager.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_surface.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/json/json_util.h"
#include "base/memory/ace_type.h"
#include "base/utils/utils.h"
#include "core/accessibility/accessibility_session_adapter.h"
#include "core/accessibility/native_interface_accessibility_provider.h"
#include "core/accessibility/third_provider_tree_exporter.h"
#include "core/components/xcomponent/native_interface_xcomponent_impl.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/inspector_tree_request_context.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/xcomponent/xcomponent_controller_ng.h"
#include "core/components_ng/pattern/xcomponent/xcomponent_event_hub.h"
#include "core/components_ng/pattern/xcomponent/xcomponent_ext_surface_callback_client.h"
#include "core/components_ng/pattern/xcomponent/xcomponent_model_ng.h"
#include "core/components_ng/pattern/xcomponent/xcomponent_pattern.h"
#include "core/components_ng/pattern/xcomponent/xcomponent_pattern_v2.h"
#include "core/components_ng/pattern/xcomponent/xcomponent_surface_holder.h"
#include "core/components_ng/syntax/for_each_node.h"
#include "core/event/axis_event.h"
#include "core/event/key_event.h"
#include "core/event/touch_event.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "interfaces/inner_api/ui_session/param_config.h"
#include "interfaces/native/native_interface_xcomponent.h"
#include "interfaces/native/ui_input_event.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string XCOMPONENT_ID = "xcomponent";
const std::string XCOMPONENT_LIBRARY_NAME = "native_render";
constexpr XComponentType XCOMPONENT_SURFACE_TYPE_VALUE = XComponentType::SURFACE;
const std::string BRANCH_TWO_SURFACE_ID = "branch_two_surface";
constexpr int32_t TOUCH_ID_BASE = 0;
constexpr int32_t TOUCH_OVER_MAX_COUNT = 12;
constexpr int64_t TOUCH_TIME_STAMP = 123456;

int32_t g_surfaceCreateCount = 0;
int32_t g_surfaceDestroyCount = 0;
int32_t g_controllerDestroyCount = 0;
int32_t g_mouseDispatchCount = 0;
int32_t g_axisDispatchCount = 0;
int32_t g_focusDispatchCount = 0;
int32_t g_blurDispatchCount = 0;
int32_t g_keyVoidCount = 0;
int32_t g_keyWithResultCount = 0;
int32_t g_surfaceShowCount = 0;
int32_t g_surfaceHideCount = 0;
int32_t g_reentryCreateCount = 0;

RefPtr<XComponentPattern> g_reentryPattern;

void OnSurfaceCreatedCallback(OH_NativeXComponent* /*component*/, void* /*window*/)
{
    ++g_surfaceCreateCount;
}

void ReentryOnSurfaceDestroyedCallback(OH_NativeXComponent* /*component*/, void* /*window*/)
{
    ++g_surfaceDestroyCount;
    if (g_reentryPattern) {
        g_reentryPattern->OnVisibilityLifecycleChange(true);
        ++g_reentryCreateCount;
    }
}

void OnMouseDispatchCallback(OH_NativeXComponent* /*component*/, void* /*window*/)
{
    ++g_mouseDispatchCount;
}

void OnAxisDispatchCallback(OH_NativeXComponent* /*component*/, ArkUI_UIInputEvent* /*event*/,
    ArkUI_UIInputEvent_Type /*type*/)
{
    ++g_axisDispatchCount;
}

void OnFocusDispatchCallback(OH_NativeXComponent* /*component*/, void* /*window*/)
{
    ++g_focusDispatchCount;
}

void OnBlurDispatchCallback(OH_NativeXComponent* /*component*/, void* /*window*/)
{
    ++g_blurDispatchCount;
}

bool OnKeyEventWithResultCallback(OH_NativeXComponent* /*component*/, void* /*window*/)
{
    ++g_keyWithResultCount;
    return true;
}

void OnKeyEventCallback(OH_NativeXComponent* /*component*/, void* /*window*/)
{
    ++g_keyVoidCount;
}

void OnSurfaceShowCallback(OH_NativeXComponent* /*component*/, void* /*window*/)
{
    ++g_surfaceShowCount;
}

void OnSurfaceHideCallback(OH_NativeXComponent* /*component*/, void* /*window*/)
{
    ++g_surfaceHideCount;
}

TouchLocationInfo MakeTouchPoint(int32_t fingerId, float tiltX, float tiltY)
{
    TouchLocationInfo point(fingerId);
    point.SetGlobalLocation(Offset(10.0f + fingerId, 20.0f + fingerId));
    point.SetLocalLocation(Offset(1.0f + fingerId, 2.0f + fingerId));
    point.SetScreenLocation(Offset(30.0f + fingerId, 40.0f + fingerId));
    if (tiltX != 0.0f || tiltY != 0.0f) {
        point.SetTiltX(tiltX);
        point.SetTiltY(tiltY);
    }
    return point;
}
} // namespace

class XComponentPatternBranchTwoTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();

protected:
    static RefPtr<FrameNode> CreateXComponentNode(XComponentType type);
    static RefPtr<XComponentPattern> CreateHostlessPattern();
};

void XComponentPatternBranchTwoTest::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
}

void XComponentPatternBranchTwoTest::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
}

RefPtr<FrameNode> XComponentPatternBranchTwoTest::CreateXComponentNode(XComponentType type)
{
    auto xcomponentController = std::make_shared<XComponentControllerNG>();
    XComponentModelNG().Create(XCOMPONENT_ID, type, XCOMPONENT_LIBRARY_NAME, xcomponentController);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    return AceType::DynamicCast<FrameNode>(element);
}

RefPtr<XComponentPattern> XComponentPatternBranchTwoTest::CreateHostlessPattern()
{
    return AceType::MakeRefPtr<XComponentPattern>();
}

/**
 * @tc.name: XComponentVisibilityRegisterGuard001
 * @tc.desc: Test Register/UnregisterVisibilityLifecycleCallback guard and null-host branches
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentVisibilityRegisterGuard001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. hostless pattern registration skips on null host
     */
    auto hostless = CreateHostlessPattern();
    ASSERT_TRUE(hostless);
    hostless->RegisterVisibilityLifecycleCallback();
    EXPECT_FALSE(hostless->isVisibilityLifecycleRegistered_);

    /**
     * @tc.steps: step2. hostless unregister resets flag then stops on null host
     */
    hostless->isVisibilityLifecycleRegistered_ = true;
    hostless->UnregisterVisibilityLifecycleCallback();
    EXPECT_FALSE(hostless->isVisibilityLifecycleRegistered_);
    hostless->isVisibilityLifecycle_ = true;
    hostless->UpdateVisibilityLifecycleRegistration();
    EXPECT_FALSE(hostless->isVisibilityLifecycleRegistered_);

    /**
     * @tc.steps: step3. repeated registration is guarded by the registered flag
     */
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    frameNode->onMainTree_ = true;
    pattern->SetSurfaceVisibilityLifecycle(true);
    EXPECT_TRUE(pattern->isVisibilityLifecycleRegistered_);
    pattern->RegisterVisibilityLifecycleCallback();
    EXPECT_TRUE(pattern->isVisibilityLifecycleRegistered_);

    /**
     * @tc.steps: step4. unregister removes callbacks and second unregister is early returned
     */
    pattern->UnregisterVisibilityLifecycleCallback();
    EXPECT_FALSE(pattern->isVisibilityLifecycleRegistered_);
    pattern->UnregisterVisibilityLifecycleCallback();
    EXPECT_FALSE(pattern->isVisibilityLifecycleRegistered_);
    pattern->SetSurfaceVisibilityLifecycle(false);
    EXPECT_FALSE(pattern->isVisibilityLifecycleRegistered_);
}

/**
 * @tc.name: XComponentVisibilityHandleDropBranches002
 * @tc.desc: Test HandleVisibilityLifecycleChange drop/skip branches: disabled, null host,
 *           off-tree, non-surface type and reentrant event
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentVisibilityHandleDropBranches002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. event dropped when the feature is disabled
     */
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    pattern->isVisibilityLifecycle_ = false;
    pattern->OnVisibilityLifecycleChange(true);
    EXPECT_FALSE(pattern->isVisibilityLifecycleDestroyed_);

    /**
     * @tc.steps: step2. event skipped when host is null
     */
    auto hostless = CreateHostlessPattern();
    ASSERT_TRUE(hostless);
    hostless->isVisibilityLifecycle_ = true;
    hostless->OnVisibilityLifecycleChange(false);
    EXPECT_FALSE(hostless->isVisibilityLifecycleDestroyed_);

    /**
     * @tc.steps: step3. event skipped when host is off the main tree
     */
    frameNode->onMainTree_ = false;
    pattern->isVisibilityLifecycle_ = true;
    pattern->hasXComponentInit_ = true;
    pattern->OnVisibilityLifecycleChange(false);
    EXPECT_FALSE(pattern->isVisibilityLifecycleDestroyed_);

    /**
     * @tc.steps: step4. event skipped when type is neither SURFACE nor TEXTURE
     */
    frameNode->onMainTree_ = true;
    pattern->type_ = XComponentType::NODE;
    pattern->OnVisibilityLifecycleChange(false);
    EXPECT_FALSE(pattern->isVisibilityLifecycleDestroyed_);
    pattern->type_ = XCOMPONENT_SURFACE_TYPE_VALUE;
}

/**
 * @tc.name: XComponentVisibilityReentryDrop003
 * @tc.desc: Test reentrant visibility event is dropped while outer transition owns the state
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentVisibilityReentryDrop003, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);

    pattern->isNativeXComponent_ = true;
    auto [nativeXComponentImpl, nativeXComponentWeak] = pattern->GetNativeXComponent();
    ASSERT_TRUE(nativeXComponentImpl);
    auto nativeXComponent = nativeXComponentWeak.lock();
    ASSERT_TRUE(nativeXComponent);
    OH_NativeXComponent_Callback surfaceCallback = {};
    surfaceCallback.OnSurfaceCreated = OnSurfaceCreatedCallback;
    surfaceCallback.OnSurfaceChanged = [](OH_NativeXComponent*, void*) {};
    surfaceCallback.OnSurfaceDestroyed = ReentryOnSurfaceDestroyedCallback;
    surfaceCallback.DispatchTouchEvent = [](OH_NativeXComponent*, void*) {};
    EXPECT_EQ(nativeXComponent->RegisterCallback(&surfaceCallback), OH_NATIVEXCOMPONENT_RESULT_SUCCESS);

    pattern->SetSurfaceVisibilityLifecycle(true);
    pattern->hasXComponentInit_ = true;
    frameNode->onMainTree_ = true;
    auto mockRenderSurface = AceType::MakeRefPtr<MockRenderSurface>();
    pattern->renderSurface_ = mockRenderSurface;

    g_surfaceCreateCount = 0;
    g_surfaceDestroyCount = 0;
    g_reentryCreateCount = 0;
    g_reentryPattern = pattern;
    EXPECT_CALL(*mockRenderSurface, ReleaseSurfaceBuffers()).Times(1);
    pattern->OnVisibilityLifecycleChange(false);
    g_reentryPattern = nullptr;

    /**
     * @tc.steps: step1. destroy fired once and the reentrant create was dropped
     * @tc.expected: create not fired during the outer destroy transition
     */
    EXPECT_EQ(g_surfaceDestroyCount, 1);
    EXPECT_EQ(g_surfaceCreateCount, 0);
    EXPECT_EQ(g_reentryCreateCount, 1);
    EXPECT_TRUE(pattern->isVisibilityLifecycleDestroyed_);

    /**
     * @tc.steps: step2. outer recovery still fires create once
     */
    pattern->OnVisibilityLifecycleChange(true);
    EXPECT_EQ(g_surfaceCreateCount, 1);
    EXPECT_FALSE(pattern->isVisibilityLifecycleDestroyed_);
}

/**
 * @tc.name: XComponentVisibilityDestroyPaths004
 * @tc.desc: Test OnVisibilityLifecycleDestroy typed/plain paths and backstop registration
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentVisibilityDestroyPaths004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. typed node destroy dispatches controller destroyed event
     */
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    auto eventHub = frameNode->GetEventHub<XComponentEventHub>();
    ASSERT_TRUE(eventHub);
    g_controllerDestroyCount = 0;
    eventHub->SetControllerDestroyedEvent(
        [](const std::string& /*surfaceId*/, const std::string& /*id*/) { ++g_controllerDestroyCount; });
    pattern->isTypedNode_ = true;
    pattern->isNativeXComponent_ = false;
    pattern->OnVisibilityLifecycleDestroy();
    EXPECT_EQ(g_controllerDestroyCount, 1);

    /**
     * @tc.steps: step2. plain destroy with null renderSurface registers callbacks by backstop
     */
    auto plainNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(plainNode);
    auto plainPattern = plainNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(plainPattern);
    auto plainEventHub = plainNode->GetEventHub<XComponentEventHub>();
    ASSERT_TRUE(plainEventHub);
    plainEventHub->SetControllerDestroyedEvent(
        [](const std::string& /*surfaceId*/, const std::string& /*id*/) { ++g_controllerDestroyCount; });
    plainPattern->SetSurfaceVisibilityLifecycle(true);
    plainPattern->isVisibilityLifecycleRegistered_ = false;
    plainPattern->hasXComponentInit_ = true;
    plainNode->onMainTree_ = true;
    plainPattern->isNativeXComponent_ = false;
    plainPattern->isTypedNode_ = false;
    plainPattern->renderSurface_ = nullptr;
    plainPattern->OnVisibilityLifecycleChange(false);
    EXPECT_TRUE(plainPattern->isVisibilityLifecycleRegistered_);
    EXPECT_TRUE(plainPattern->isVisibilityLifecycleDestroyed_);
    EXPECT_EQ(g_controllerDestroyCount, 2);

    /**
     * @tc.steps: step3. hostless destroy returns before event hub dispatch
     */
    auto hostless = CreateHostlessPattern();
    ASSERT_TRUE(hostless);
    hostless->isNativeXComponent_ = false;
    hostless->isTypedNode_ = false;
    hostless->OnVisibilityLifecycleDestroy();
    EXPECT_EQ(g_controllerDestroyCount, 2);
}

/**
 * @tc.name: XComponentVisibilityNonFrameParent005
 * @tc.desc: Test IsNodeVisibleInTree walks through non-FrameNode parent and hidden ancestor
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentVisibilityNonFrameParent005, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);

    /**
     * @tc.steps: step1. non-frame syntax parent is skipped and visibility stays true
     */
    auto forEach = AceType::MakeRefPtr<ForEachNode>(42);
    ASSERT_TRUE(forEach);
    forEach->AddChild(frameNode);
    EXPECT_TRUE(pattern->IsNodeVisibleInTree(frameNode));

    /**
     * @tc.steps: step2. hidden frame ancestor behind the syntax parent makes it invisible
     */
    auto grandParent = FrameNode::CreateFrameNode(V2::BLANK_ETS_TAG, 43, AceType::MakeRefPtr<Pattern>());
    ASSERT_TRUE(grandParent);
    grandParent->AddChild(forEach);
    grandParent->GetLayoutProperty()->UpdateVisibility(VisibleType::INVISIBLE);
    EXPECT_FALSE(pattern->IsNodeVisibleInTree(frameNode));
    grandParent->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    EXPECT_TRUE(pattern->IsNodeVisibleInTree(frameNode));
}

/**
 * @tc.name: XComponentDispatchMouseBranch006
 * @tc.desc: Test NativeXComponentDispatchMouseEvent null and normal dispatch branches
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentDispatchMouseBranch006, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    g_mouseDispatchCount = 0;

    /**
     * @tc.steps: step1. null nativeXComponent or null impl returns without dispatch
     */
    pattern->nativeXComponent_ = nullptr;
    pattern->NativeXComponentDispatchMouseEvent(OH_NativeXComponent_MouseEvent(), {});
    EXPECT_EQ(g_mouseDispatchCount, 0);

    auto [nativeXComponentImpl, nativeXComponentWeak] = pattern->GetNativeXComponent();
    ASSERT_TRUE(nativeXComponentImpl);
    auto nativeXComponent = nativeXComponentWeak.lock();
    ASSERT_TRUE(nativeXComponent);
    pattern->nativeXComponentImpl_ = nullptr;
    pattern->NativeXComponentDispatchMouseEvent(OH_NativeXComponent_MouseEvent(), {});
    EXPECT_EQ(g_mouseDispatchCount, 0);
    pattern->nativeXComponentImpl_ = nativeXComponentImpl;

    /**
     * @tc.steps: step2. no registered mouse callback returns without dispatch
     */
    pattern->NativeXComponentDispatchMouseEvent(OH_NativeXComponent_MouseEvent(), {});
    EXPECT_EQ(g_mouseDispatchCount, 0);

    /**
     * @tc.steps: step3. callback registered without DispatchMouseEvent returns without dispatch
     */
    OH_NativeXComponent_MouseEvent_Callback hoverOnlyCallback = {};
    hoverOnlyCallback.DispatchHoverEvent = [](OH_NativeXComponent*, bool) {};
    EXPECT_EQ(nativeXComponent->RegisterMouseEventCallback(&hoverOnlyCallback),
        OH_NATIVEXCOMPONENT_RESULT_SUCCESS);
    pattern->NativeXComponentDispatchMouseEvent(OH_NativeXComponent_MouseEvent(), {});
    EXPECT_EQ(g_mouseDispatchCount, 0);

    /**
     * @tc.steps: step4. full mouse callback dispatches and stores the event
     */
    OH_NativeXComponent_MouseEvent_Callback mouseCallback = {};
    mouseCallback.DispatchMouseEvent = OnMouseDispatchCallback;
    mouseCallback.DispatchHoverEvent = [](OH_NativeXComponent*, bool) {};
    EXPECT_EQ(nativeXComponent->RegisterMouseEventCallback(&mouseCallback), OH_NATIVEXCOMPONENT_RESULT_SUCCESS);
    OH_NativeXComponent_MouseEvent mouseEvent = {};
    mouseEvent.x = 5.0f;
    mouseEvent.y = 6.0f;
    OH_NativeXComponent_ExtraMouseEventInfo extraInfo = {};
    pattern->NativeXComponentDispatchMouseEvent(mouseEvent, extraInfo);
    EXPECT_EQ(g_mouseDispatchCount, 1);
    EXPECT_EQ(pattern->nativeXComponentImpl_->GetMouseEvent().x, 5.0f);
}

/**
 * @tc.name: XComponentDispatchAxisBranch007
 * @tc.desc: Test NativeXComponentDispatchAxisEvent null and normal dispatch branches
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentDispatchAxisBranch007, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    g_axisDispatchCount = 0;

    /**
     * @tc.steps: step1. null nativeXComponent returns without dispatch
     */
    AxisEvent axisEvent;
    pattern->nativeXComponent_ = nullptr;
    pattern->NativeXComponentDispatchAxisEvent(&axisEvent);
    EXPECT_EQ(g_axisDispatchCount, 0);

    /**
     * @tc.steps: step2. no registered axis callback returns without dispatch
     */
    auto [nativeXComponentImpl, nativeXComponentWeak] = pattern->GetNativeXComponent();
    ASSERT_TRUE(nativeXComponentImpl);
    auto nativeXComponent = nativeXComponentWeak.lock();
    ASSERT_TRUE(nativeXComponent);
    pattern->NativeXComponentDispatchAxisEvent(&axisEvent);
    EXPECT_EQ(g_axisDispatchCount, 0);

    /**
     * @tc.steps: step3. registered axis callback dispatches
     */
    EXPECT_EQ(nativeXComponent->RegisterUIAxisEventCallback(OnAxisDispatchCallback),
        OH_NATIVEXCOMPONENT_RESULT_SUCCESS);
    pattern->NativeXComponentDispatchAxisEvent(&axisEvent);
    EXPECT_EQ(g_axisDispatchCount, 1);
}

/**
 * @tc.name: XComponentFocusBlurNullBranch008
 * @tc.desc: Test HandleFocusEvent/HandleBlurEvent null members and registered dispatch
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentFocusBlurNullBranch008, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    g_focusDispatchCount = 0;
    g_blurDispatchCount = 0;

    auto [nativeXComponentImpl, nativeXComponentWeak] = pattern->GetNativeXComponent();
    ASSERT_TRUE(nativeXComponentImpl);
    auto nativeXComponent = nativeXComponentWeak.lock();
    ASSERT_TRUE(nativeXComponent);

    /**
     * @tc.steps: step1. null members or null callbacks never dispatch
     */
    auto savedComponent = pattern->nativeXComponent_;
    pattern->nativeXComponent_ = nullptr;
    pattern->HandleFocusEvent();
    pattern->HandleBlurEvent();
    pattern->nativeXComponent_ = savedComponent;
    pattern->nativeXComponentImpl_ = nullptr;
    pattern->HandleFocusEvent();
    pattern->HandleBlurEvent();
    pattern->nativeXComponentImpl_ = nativeXComponentImpl;
    pattern->HandleFocusEvent();
    pattern->HandleBlurEvent();
    EXPECT_EQ(g_focusDispatchCount, 0);
    EXPECT_EQ(g_blurDispatchCount, 0);

    /**
     * @tc.steps: step2. registered focus and blur callbacks dispatch
     */
    nativeXComponent->RegisterFocusEventCallback(OnFocusDispatchCallback);
    nativeXComponent->RegisterBlurEventCallback(OnBlurDispatchCallback);
    pattern->HandleFocusEvent();
    EXPECT_EQ(g_focusDispatchCount, 1);
    pattern->HandleBlurEvent();
    EXPECT_EQ(g_blurDispatchCount, 1);
}

/**
 * @tc.name: XComponentKeyEventPriorityBranch009
 * @tc.desc: Test HandleKeyEvent prefers KeyEventCallbackWithResult over KeyEventCallback
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentKeyEventPriorityBranch009, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    g_keyVoidCount = 0;
    g_keyWithResultCount = 0;

    auto [nativeXComponentImpl, nativeXComponentWeak] = pattern->GetNativeXComponent();
    ASSERT_TRUE(nativeXComponentImpl);
    auto nativeXComponent = nativeXComponentWeak.lock();
    ASSERT_TRUE(nativeXComponent);
    nativeXComponent->RegisterKeyEventCallbackWithResult(OnKeyEventWithResultCallback);
    nativeXComponent->RegisterKeyEventCallback(OnKeyEventCallback);
    KeyEvent event;

    /**
     * @tc.steps: step1. callback with result takes priority and returns its result
     */
    EXPECT_TRUE(pattern->HandleKeyEvent(event));
    EXPECT_EQ(g_keyWithResultCount, 1);
    EXPECT_EQ(g_keyVoidCount, 0);

    /**
     * @tc.steps: step2. plain key callback is used when the with-result one is absent
     */
    nativeXComponent->RegisterKeyEventCallbackWithResult(nullptr);
    EXPECT_FALSE(pattern->HandleKeyEvent(event));
    EXPECT_EQ(g_keyWithResultCount, 1);
    EXPECT_EQ(g_keyVoidCount, 1);
}

/**
 * @tc.name: XComponentNativeSurfaceShowHideBranch010
 * @tc.desc: Test NativeSurfaceShow/Hide null member, null callback and dispatch branches
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentNativeSurfaceShowHideBranch010, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    g_surfaceShowCount = 0;
    g_surfaceHideCount = 0;

    auto [nativeXComponentImpl, nativeXComponentWeak] = pattern->GetNativeXComponent();
    ASSERT_TRUE(nativeXComponentImpl);
    auto nativeXComponent = nativeXComponentWeak.lock();
    ASSERT_TRUE(nativeXComponent);

    /**
     * @tc.steps: step1. no registered show/hide callbacks never dispatch
     */
    pattern->NativeSurfaceShow();
    pattern->NativeSurfaceHide();
    EXPECT_EQ(g_surfaceShowCount, 0);
    EXPECT_EQ(g_surfaceHideCount, 0);

    /**
     * @tc.steps: step2. null impl or null nativeXComponent returns without dispatch
     */
    nativeXComponent->RegisterSurfaceShowCallback(OnSurfaceShowCallback);
    nativeXComponent->RegisterSurfaceHideCallback(OnSurfaceHideCallback);
    pattern->nativeXComponentImpl_ = nullptr;
    pattern->NativeSurfaceShow();
    pattern->NativeSurfaceHide();
    pattern->nativeXComponentImpl_ = nativeXComponentImpl;
    auto savedComponent = pattern->nativeXComponent_;
    pattern->nativeXComponent_ = nullptr;
    pattern->NativeSurfaceShow();
    pattern->NativeSurfaceHide();
    pattern->nativeXComponent_ = savedComponent;
    EXPECT_EQ(g_surfaceShowCount, 0);
    EXPECT_EQ(g_surfaceHideCount, 0);

    /**
     * @tc.steps: step3. show dispatches; hide dispatches with null renderSurface
     */
    pattern->renderSurface_ = nullptr;
    pattern->NativeSurfaceShow();
    EXPECT_EQ(g_surfaceShowCount, 1);
    pattern->NativeSurfaceHide();
    EXPECT_EQ(g_surfaceHideCount, 1);

    /**
     * @tc.steps: step4. hide with renderSurface releases surface buffers
     */
    auto mockRenderSurface = AceType::MakeRefPtr<MockRenderSurface>();
    pattern->renderSurface_ = mockRenderSurface;
    EXPECT_CALL(*mockRenderSurface, ReleaseSurfaceBuffers()).Times(1);
    pattern->NativeSurfaceHide();
    EXPECT_EQ(g_surfaceHideCount, 2);
}

/**
 * @tc.name: XComponentSetTouchPointBranch011
 * @tc.desc: Test SetTouchPoint truncation, tilt value_or and isPressed branches
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentSetTouchPointBranch011, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);

    /**
     * @tc.steps: step1. more points than OH_MAX_TOUCH_POINTS_NUMBER are truncated
     */
    std::list<TouchLocationInfo> touchInfoList;
    for (int32_t i = TOUCH_ID_BASE; i < TOUCH_ID_BASE + TOUCH_OVER_MAX_COUNT; ++i) {
        touchInfoList.push_back(MakeTouchPoint(i, i == 0 ? 0.5f : 0.0f, i == 0 ? -0.5f : 0.0f));
    }
    pattern->SetTouchPoint(touchInfoList, TOUCH_TIME_STAMP, TouchType::DOWN);
    EXPECT_EQ(pattern->touchEventPoint_.numPoints, OH_MAX_TOUCH_POINTS_NUMBER);
    EXPECT_EQ(pattern->nativeXComponentTouchPoints_.size(), OH_MAX_TOUCH_POINTS_NUMBER);
    EXPECT_TRUE(pattern->touchEventPoint_.touchPoints[0].isPressed);
    EXPECT_FLOAT_EQ(pattern->nativeXComponentTouchPoints_[0].tiltX, 0.5f);
    EXPECT_FLOAT_EQ(pattern->nativeXComponentTouchPoints_[0].tiltY, -0.5f);
    EXPECT_FLOAT_EQ(pattern->nativeXComponentTouchPoints_[1].tiltX, 0.0f);

    /**
     * @tc.steps: step2. unset tilt falls back to zero and non-DOWN type is not pressed
     */
    std::list<TouchLocationInfo> moveList;
    moveList.push_back(MakeTouchPoint(1, 0.0f, 0.0f));
    moveList.push_back(MakeTouchPoint(2, 0.0f, 0.0f));
    pattern->SetTouchPoint(moveList, TOUCH_TIME_STAMP, TouchType::MOVE);
    EXPECT_EQ(pattern->touchEventPoint_.numPoints, 2);
    EXPECT_EQ(pattern->nativeXComponentTouchPoints_.size(), 2);
    EXPECT_FALSE(pattern->touchEventPoint_.touchPoints[0].isPressed);
    EXPECT_FLOAT_EQ(pattern->nativeXComponentTouchPoints_[0].tiltX, 0.0f);
    EXPECT_FLOAT_EQ(pattern->nativeXComponentTouchPoints_[1].tiltY, 0.0f);
}

/**
 * @tc.name: XComponentSetHistoryPointTiltBranch012
 * @tc.desc: Test SetHistoryPoint tilt value_or fallback for unset optional tilt
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentSetHistoryPointTiltBranch012, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);

    /**
     * @tc.steps: step1. point without tilt exports zero tilt via value_or fallback
     */
    std::list<TouchLocationInfo> touchInfoList;
    touchInfoList.push_back(MakeTouchPoint(1, 0.0f, 0.0f));
    touchInfoList.push_back(MakeTouchPoint(2, 0.25f, -0.25f));
    auto historicalPoints = pattern->SetHistoryPoint(touchInfoList);
    ASSERT_EQ(historicalPoints.size(), 2);
    EXPECT_FLOAT_EQ(historicalPoints[0].titlX, 0.0f);
    EXPECT_FLOAT_EQ(historicalPoints[0].titlY, 0.0f);
    EXPECT_FLOAT_EQ(historicalPoints[1].titlX, 0.25f);
    EXPECT_FLOAT_EQ(historicalPoints[1].titlY, -0.25f);
}

/**
 * @tc.name: XComponentFireExternalEventNullBranch013
 * @tc.desc: Test FireExternalEvent returns on null context and null frontend
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentFireExternalEventNullBranch013, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);

    /**
     * @tc.steps: step1. null context returns before frontend resolution
     */
    pattern->FireExternalEvent(nullptr, XCOMPONENT_ID, frameNode->GetId(), false);

    /**
     * @tc.steps: step2. mock pipeline frontend is null so the event is dropped
     */
    auto context = frameNode->GetContextRefPtr();
    ASSERT_TRUE(context);
    pattern->FireExternalEvent(context, XCOMPONENT_ID, frameNode->GetId(), true);
    SUCCEED();
}

/**
 * @tc.name: XComponentAnalyzerOverlayBranch014
 * @tc.desc: Test analyzer overlay family null-manager, null-host and enabled combinations
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentAnalyzerOverlayBranch014, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);

    /**
     * @tc.steps: step1. enabled analyzer creates the manager and overlay calls are no-ops
     */
    pattern->imageAnalyzerManager_ = nullptr;
    pattern->EnableAnalyzer(true);
    EXPECT_TRUE(pattern->isEnableAnalyzer_);
    EXPECT_TRUE(pattern->imageAnalyzerManager_);
    pattern->StopImageAnalyzer();
    pattern->ReleaseImageAnalyzer();
    pattern->CreateAnalyzerOverlay();
    pattern->UpdateAnalyzerOverlay();

    /**
     * @tc.steps: step2. null manager early-returns for the whole overlay family
     */
    pattern->imageAnalyzerManager_ = nullptr;
    pattern->StopImageAnalyzer();
    pattern->ReleaseImageAnalyzer();
    pattern->DestroyAnalyzerOverlay();
    EXPECT_FALSE(pattern->imageAnalyzerManager_);

    /**
     * @tc.steps: step3. hostless pattern early-returns on null host
     */
    auto hostless = CreateHostlessPattern();
    ASSERT_TRUE(hostless);
    hostless->CreateAnalyzerOverlay();
    hostless->UpdateAnalyzerOverlay();

    /**
     * @tc.steps: step4. ongoing analysis reports ONGOING status to the callback
     */
    pattern->imageAnalyzerManager_ =
        std::make_shared<MockImageAnalyzerManager>(frameNode, ImageAnalyzerHolder::XCOMPONENT);
    auto mockManager = std::static_pointer_cast<MockImageAnalyzerManager>(pattern->imageAnalyzerManager_);
    mockManager->SetSupportImageAnalyzerFeature(true);
    pattern->isOnTree_ = true;
    pattern->isEnableAnalyzer_ = true;
    pattern->isNativeImageAnalyzing_ = true;
    int32_t statusCode = -1;
    std::function<void(int32_t)> callback = [&statusCode](int32_t code) { statusCode = code; };
    pattern->NativeStartImageAnalyzer(callback);
    EXPECT_NE(statusCode, -1);
    EXPECT_TRUE(pattern->isNativeImageAnalyzing_);
    mockManager->SetSupportImageAnalyzerFeature(false);
}

/**
 * @tc.name: XComponentDumpAndExtraInfoBranch015
 * @tc.desc: Test DumpSimplifyInfo and AddExtraInfoWithParamConfig config combinations
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentDumpAndExtraInfoBranch015, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    pattern->surfaceId_ = BRANCH_TWO_SURFACE_ID;

    /**
     * @tc.steps: step1. DumpSimplifyInfo exports the surface id
     */
    std::shared_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_TRUE(json);
    pattern->DumpSimplifyInfo(json);
    EXPECT_EQ(json->GetString("$SurfaceId"), BRANCH_TWO_SURFACE_ID);

    /**
     * @tc.steps: step2. early return without custom content request
     */
    ParamConfig plainConfig;
    plainConfig.withCustomContent = false;
    pattern->AddExtraInfoWithParamConfig(json, plainConfig);
    EXPECT_FALSE(json->Contains(THIRD_PROVIDER_JSON_CHILDREN));

    /**
     * @tc.steps: step3. early return when the config carries a request context
     */
    InspectorWindowSnapshot snapshot;
    ParamConfig contextConfig;
    contextConfig.withCustomContent = true;
    InspectorTreeRequestContext requestContext(contextConfig, snapshot);
    pattern->AddExtraInfoWithParamConfig(json, requestContext.config);
    EXPECT_FALSE(json->Contains(THIRD_PROVIDER_JSON_CHILDREN));

    /**
     * @tc.steps: step4. early return on null json, null host and null provider
     */
    ParamConfig customConfig;
    customConfig.withCustomContent = true;
    std::shared_ptr<JsonValue> nullJson;
    pattern->AddExtraInfoWithParamConfig(nullJson, customConfig);
    auto hostless = CreateHostlessPattern();
    ASSERT_TRUE(hostless);
    hostless->AddExtraInfoWithParamConfig(json, customConfig);
    pattern->AddExtraInfoWithParamConfig(json, customConfig);
    EXPECT_FALSE(json->Contains(THIRD_PROVIDER_JSON_CHILDREN));

    /**
     * @tc.steps: step5. unregistered provider exports no third-party tree
     */
    ArkUI_AccessibilityProvider provider;
    pattern->useNodeHandleAccessibilityProvider_ = true;
    pattern->arkuiAccessibilityProvider_ = &provider;
    pattern->AddExtraInfoWithParamConfig(json, customConfig);
    EXPECT_FALSE(json->Contains(THIRD_PROVIDER_JSON_CHILDREN));
    pattern->arkuiAccessibilityProvider_ = nullptr;
    pattern->useNodeHandleAccessibilityProvider_ = false;
}

/**
 * @tc.name: XComponentAddInspectorTreeInfoBranch016
 * @tc.desc: Test AddInspectorTreeInfo skip, stopped and collected branches
 * @tc.type: FUNC
 */
HWTEST_F(XComponentPatternBranchTwoTest, XComponentAddInspectorTreeInfoBranch016, TestSize.Level1)
{
    auto frameNode = CreateXComponentNode(XCOMPONENT_SURFACE_TYPE_VALUE);
    ASSERT_TRUE(frameNode);
    auto pattern = frameNode->GetPattern<XComponentPattern>();
    ASSERT_TRUE(pattern);
    std::shared_ptr<JsonValue> node = JsonUtil::Create(true);
    ASSERT_TRUE(node);
    InspectorWindowSnapshot snapshot;

    /**
     * @tc.steps: step1. without custom content request nothing is collected
     */
    ParamConfig plainConfig;
    plainConfig.withCustomContent = false;
    InspectorTreeRequestContext plainContext(plainConfig, snapshot);
    pattern->AddInspectorTreeInfo(node, plainContext);
    EXPECT_FALSE(plainContext.ShouldStop());

    /**
     * @tc.steps: step2. stopped request skips collection
     */
    ParamConfig customConfig;
    customConfig.withCustomContent = true;
    InspectorTreeRequestContext stoppedContext(customConfig, snapshot);
    stoppedContext.ReportError(InspectorTreeError::COLLECTION_FAILED);
    pattern->AddInspectorTreeInfo(node, stoppedContext);
    EXPECT_TRUE(stoppedContext.ShouldStop());

    /**
     * @tc.steps: step3. collection with null provider reports no error state
     */
    InspectorTreeRequestContext collectContext(customConfig, snapshot);
    pattern->AddInspectorTreeInfo(node, collectContext);
    EXPECT_FALSE(collectContext.ShouldStop());
}
} // namespace OHOS::Ace::NG
