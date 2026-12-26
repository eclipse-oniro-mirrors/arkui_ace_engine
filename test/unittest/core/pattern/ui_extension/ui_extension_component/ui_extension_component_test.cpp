/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

#define private public
#define protected public

#include "core/common/event_manager.h"
#include "core/components_ng/manager/focus/focus_manager.h"
#include "core/components_ng/pattern/ui_extension/isolated_component/isolated_pattern.h"
#include "core/components_ng/pattern/ui_extension/security_ui_extension_component/security_ui_extension_pattern.h"
#include "core/components_ng/pattern/ui_extension/session_wrapper.h"
#include "core/components_ng/pattern/ui_extension/session_wrapper_factory.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/modal_ui_extension_proxy_impl.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/session_wrapper_impl.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/ui_extension_pattern.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/ui_extension_proxy.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_config.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_manager.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_model_ng.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_utils.h"
#include "core/components_ng/property/accessibility_property.h"
#include "core/event/ace_events.h"
#include "core/event/mouse_event.h"
#include "core/event/touch_event.h"
#include "core/event/pointer_event.h"

#include "session/host/include/session.h"
#include "ui/rs_surface_node.h"

#include "adapter/ohos/entrance/mmi_event_convertor.h"
#include "adapter/ohos/osal/want_wrap_ohos.h"
#include "base/error/error_code.h"
#include "base/geometry/offset.h"
#include "base/log/dump_log.h"
#include "base/utils/utils.h"

#include "core/common/window.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/pattern/pattern.h"

#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"

#include "core/components_ng/render/adapter/rosen_window.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"

#include "test/unittest/core/pattern/ui_extension/mock/mock_accessibility_child_tree_callback.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
    const std::string UI_EXTENSION_COMPONENT_ETS_TAG = "UIExtensionComponent";
    const int32_t CODE = 10001;
    const std::string NAME = "Test name";
    const std::string MSG = "Test msg";
    constexpr char ABILITY_KEY_IS_MODAL[] = "ability.want.params.IsModal";
    constexpr char ATOMIC_SERVICE_PREFIX[] = "com.atomicservice.";
    constexpr double SHOW_START = 0.0;
    constexpr double SHOW_FULL = 1.0;
} // namespace

#ifdef WINDOW_SCENE_SUPPORTED
const RefPtr<UIExtensionManager>& PipelineContext::GetUIExtensionManager()
{
    return uiExtensionManager_;
}
#endif

class FocusRecordingSessionWrapper : public SessionWrapperImpl {
public:
    FocusRecordingSessionWrapper(const WeakPtr<UIExtensionPattern>& hostPattern, int32_t instanceId)
        : SessionWrapperImpl(hostPattern, instanceId, true, SessionType::UI_EXTENSION_ABILITY)
    {
    }
    ~FocusRecordingSessionWrapper() override = default;

    bool NotifyFocusEventAsync(bool isFocus) override
    {
        focusActiveEvents_.push_back(isFocus);
        return true;
    }

    std::vector<bool> focusActiveEvents_;
};

class BackgroundRecordingSessionWrapper : public SessionWrapperImpl {
public:
    BackgroundRecordingSessionWrapper(const WeakPtr<UIExtensionPattern>& hostPattern, int32_t instanceId)
        : SessionWrapperImpl(hostPattern, instanceId, true, SessionType::UI_EXTENSION_ABILITY)
    {
    }
    ~BackgroundRecordingSessionWrapper() override = default;

    bool IsSessionValid() override
    {
        return true;
    }

    void NotifyForeground() override
    {
        ++foregroundCount_;
    }

    void NotifyBackground(bool isHandleError) override
    {
        ++backgroundCount_;
    }

    int32_t foregroundCount_ = 0;
    int32_t backgroundCount_ = 0;
};

class UIExtensionComponentTestNg : public testing::Test {
public:
    void SetUp() override;
    void TearDown() override;
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
        MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
    }
    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
    void ValidSession(RefPtr<UIExtensionPattern> pattern);
    void InValidSession(RefPtr<UIExtensionPattern> pattern);
    void InValidSessionWrapper(RefPtr<UIExtensionPattern> pattern);
    void ValidSessionWrapper(RefPtr<UIExtensionPattern> pattern);
    RefPtr<FrameNode> CreateUecNode();
    void ClearCallbacks(RefPtr<UIExtensionPattern> pattern);
    void SetCallbacks(RefPtr<UIExtensionPattern> pattern);
    void FireCallbacks(RefPtr<UIExtensionPattern> pattern);
    void SetPlaceholder(RefPtr<UIExtensionPattern> pattern);
};

void UIExtensionComponentTestNg::SetUp() {
}

void UIExtensionComponentTestNg::TearDown() {
}

void UIExtensionComponentTestNg::InValidSession(RefPtr<UIExtensionPattern> pattern)
{
    CHECK_NULL_VOID(pattern);
    auto sessionWrapper = AceType::DynamicCast<SessionWrapperImpl>(pattern->sessionWrapper_);
    CHECK_NULL_VOID(sessionWrapper);
    sessionWrapper->session_ = nullptr;
}

void UIExtensionComponentTestNg::ValidSession(RefPtr<UIExtensionPattern> pattern)
{
    CHECK_NULL_VOID(pattern);
    ValidSessionWrapper(pattern);
    auto sessionWrapper = AceType::DynamicCast<SessionWrapperImpl>(pattern->sessionWrapper_);
    CHECK_NULL_VOID(sessionWrapper);
    Rosen::SessionInfo sessionInfo;
    sessionWrapper->session_ = new OHOS::Rosen::ExtensionSession(sessionInfo);
}

void UIExtensionComponentTestNg::InValidSessionWrapper(RefPtr<UIExtensionPattern> pattern)
{
    CHECK_NULL_VOID(pattern);
    pattern->sessionWrapper_ = nullptr;
}

void UIExtensionComponentTestNg::ValidSessionWrapper(RefPtr<UIExtensionPattern> pattern)
{
    CHECK_NULL_VOID(pattern);
    pattern->sessionWrapper_ =
        AceType::MakeRefPtr<SessionWrapperImpl>(pattern, pattern->instanceId_, 1, SessionType::UI_EXTENSION_ABILITY);
}

RefPtr<FrameNode> UIExtensionComponentTestNg::CreateUecNode()
{
    auto onRelease = [](int32_t code) {};
    auto onResult = [](int32_t code, const AAFwk::Want& wantRes) {};
    auto onReceive = [](const AAFwk::WantParams& wantParams) {};
    auto onError = [](int32_t code, const std::string& name, const std::string& message) {};
    auto onModalRemoteReady = [](const std::shared_ptr<Ace::ModalUIExtensionProxy>& proxy) {};
    auto onDestroy = []() {};
    auto onRemoteReady = [](const RefPtr<NG::UIExtensionProxy>&) {};
    auto onModalDestroy = []() {};
    auto onTerminated = [](int32_t code, const RefPtr<WantWrap>&) {};
    auto onDrawReady = []() {};
    std::list<std::function<void(const RefPtr<UIExtensionProxy>&)>> onSyncOnCallbackList;
    auto onSyncOnCallback = [](const RefPtr<UIExtensionProxy>&) {};
    onSyncOnCallbackList.emplace_back(onSyncOnCallback);
    auto bindModalCallback = []() {};

    ModalUIExtensionCallbacks callbacks = {
        .onRelease = onRelease,
        .onResult = onResult,
        .onReceive = onReceive,
        .onError = onError,
        .onRemoteReady = onModalRemoteReady,
        .onDestroy = onDestroy,
        .onDrawReady = onDrawReady,
    };

    OHOS::AAFwk::Want want;
    want.SetElementName("123", "123", "123");
    InnerModalUIExtensionConfig config;
    auto uiExtNode = UIExtensionModelNG::Create(want, callbacks, config);
    return uiExtNode;
}

HWTEST_F(UIExtensionComponentTestNg, UnregisterReceiveDuringDispatch, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    AAFwk::WantParams params;
    std::weak_ptr<int> oldTarget;
    int calls = 0;
    auto unregister = [&pattern, &oldTarget, &params] {
        pattern->SetOnReceiveCallback(nullptr);
        EXPECT_FALSE(oldTarget.expired());
        pattern->FireOnReceiveCallback(params);
    };
    pattern->SetOnReceiveCallback(
        [&oldTarget, &calls, &unregister, token = std::make_shared<int>(0)](const AAFwk::WantParams&) {
            oldTarget = token;
            ++calls;
            unregister();
        });
    pattern->FireOnReceiveCallback(params);
    EXPECT_TRUE(oldTarget.expired());
    pattern->FireOnReceiveCallback(params);
    EXPECT_EQ(calls, 1);
}

void UIExtensionComponentTestNg::ClearCallbacks(RefPtr<UIExtensionPattern> pattern)
{
    pattern->onRemoteReadyCallback_=  nullptr;
    pattern->onModalRemoteReadyCallback_=  nullptr;
    pattern->onReleaseCallback_=  nullptr;
    pattern->onResultCallback_=  nullptr;
    pattern->onReceiveCallback_=  nullptr;
    pattern->onErrorCallback_ = nullptr;
    pattern->onModalDestroy_ = nullptr;
    pattern->onTerminatedCallback_ = nullptr;
    pattern->bindModalCallback_ = nullptr;
    pattern->onDrawReadyCallback_ = nullptr;
}
void UIExtensionComponentTestNg::SetCallbacks(RefPtr<UIExtensionPattern> pattern)
{
    CHECK_NULL_VOID(pattern);
    auto onRelease = [](int32_t code) {};
    auto onResult = [](int32_t code, const AAFwk::Want& wantRes) {};
    auto onReceive = [](const AAFwk::WantParams& wantParams) {};
    auto onError = [](int32_t code, const std::string& name, const std::string& message) {};
    auto onModalRemoteReady = [](const std::shared_ptr<Ace::ModalUIExtensionProxy>& proxy) {};
    auto onDestroy = []() {};
    auto onRemoteReady = [](const RefPtr<NG::UIExtensionProxy>&) {};
    auto onModalDestroy = []() {};
    auto onTerminated = [](int32_t code, const RefPtr<WantWrap>&) {};
    auto onDrawReady = []() {};
    std::list<std::function<void(const RefPtr<UIExtensionProxy>&)>> onSyncOnCallbackList;
    auto onSyncOnCallback = [](const RefPtr<UIExtensionProxy>&) {};
    onSyncOnCallbackList.emplace_back(onSyncOnCallback);
    auto bindModalCallback = []() {};

    pattern->SetOnRemoteReadyCallback(onRemoteReady);
    pattern->SetModalOnDestroy(onDestroy);
    pattern->SetOnReleaseCallback(onRelease);
    pattern->SetOnErrorCallback(onError);
    pattern->SetOnResultCallback(onResult);
    pattern->SetOnTerminatedCallback(onTerminated);
    pattern->SetOnDrawReadyCallback(onDrawReady);
    pattern->SetOnReceiveCallback(onReceive);
    pattern->SetSyncCallbacks(std::move(onSyncOnCallbackList));
    pattern->SetAsyncCallbacks(std::move(onSyncOnCallbackList));
    pattern->SetBindModalCallback(bindModalCallback);
}

void UIExtensionComponentTestNg::FireCallbacks(RefPtr<UIExtensionPattern> pattern)
{
    CHECK_NULL_VOID(pattern);
    RefPtr<WantWrap> wantWrapPtr = AceType::MakeRefPtr<WantWrapOhos>("123", "123");
    AAFwk::WantParams wantParams;
    OHOS::AAFwk::Want want;
    pattern->FireOnRemoteReadyCallback();
    pattern->FireModalOnDestroy();
    pattern->FireOnReleaseCallback(1);
    pattern->FireOnErrorCallback(1, "123", "123");
    pattern->FireOnResultCallback(1, want);
    pattern->FireOnTerminatedCallback(1, wantWrapPtr);
    pattern->FireOnReceiveCallback(wantParams);
    pattern->FireSyncCallbacks();
    pattern->FireAsyncCallbacks();
    pattern->FireBindModalCallback();
    pattern->FireOnDrawReadyCallback();
}

void UIExtensionComponentTestNg::SetPlaceholder(RefPtr<UIExtensionPattern> pattern)
{
    auto placeholderInitialId = ElementRegister::GetInstance()->MakeUniqueId();
    auto placeholderInitial = FrameNode::GetOrCreateFrameNode(
        "placeholderInitial", placeholderInitialId, []() { return AceType::MakeRefPtr<Pattern>(); });
    auto placeholderRotationId = ElementRegister::GetInstance()->MakeUniqueId();
    auto placeholderRotation = FrameNode::GetOrCreateFrameNode(
        "placeholderRotation", placeholderRotationId, []() { return AceType::MakeRefPtr<Pattern>(); });
    auto placeholderFoldId = ElementRegister::GetInstance()->MakeUniqueId();
    auto placeholderFold = FrameNode::GetOrCreateFrameNode(
        "placeholderFold", placeholderFoldId, []() { return AceType::MakeRefPtr<Pattern>(); });
    std::map<PlaceholderType, RefPtr<NG::FrameNode>> placeholderMap = {
        { PlaceholderType::INITIAL, placeholderInitial },
        { PlaceholderType::ROTATION, placeholderRotation },
        { PlaceholderType::FOLD_TO_EXPAND, placeholderFold }
    };
    pattern->SetPlaceholderMap(placeholderMap);
}


/**
 * @tc.name: UIExtensionComponentNgTest
 * @tc.desc: Test UIExtensionComponentNg
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentNgTest, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto onRelease = [](int32_t code) {};
    auto onResult = [](int32_t code, const AAFwk::Want& wantRes) {};
    auto onReceive = [](const AAFwk::WantParams& wantParams) {};
    auto onError = [](int32_t code, const std::string& name, const std::string& message) {};
    auto onModalRemoteReady = [](const std::shared_ptr<Ace::ModalUIExtensionProxy>& proxy) {};
    auto onDestroy = []() {};
    auto onRemoteReady = [](const RefPtr<NG::UIExtensionProxy>&) {};
    auto onModalDestroy = []() {};
    auto onTerminated = [](int32_t code, const RefPtr<WantWrap>&) {};
    auto onDrawReady = []() {};
    std::list<std::function<void(const RefPtr<UIExtensionProxy>&)>> onSyncOnCallbackList;
    auto onSyncOnCallback = [](const RefPtr<UIExtensionProxy>&) {};
    onSyncOnCallbackList.emplace_back(onSyncOnCallback);
    auto bindModalCallback = []() {};

    ModalUIExtensionCallbacks callbacks = {
        .onRelease = onRelease,
        .onResult = onResult,
        .onReceive = onReceive,
        .onError = onError,
        .onRemoteReady = onModalRemoteReady,
        .onDestroy = onDestroy,
        .onDrawReady = onDrawReady,
    };

    RefPtr<WantWrap> want = AceType::MakeRefPtr<WantWrapOhos>("123", "123");
    RefPtr<WantWrap> want2 = AceType::MakeRefPtr<WantWrapOhos>("1234", "1234");
    UIExtensionModelNG uecNG;
    std::map<PlaceholderType, RefPtr<NG::FrameNode>> placeholderMap;
    /**
     * @tc.steps: step1. test Create without return
     */
    uecNG.Create(want, placeholderMap);
    uecNG.Create(want2, placeholderMap);
    uecNG.SetOnError(onError);
    uecNG.SetOnError(onError, NG::SessionType::SECURITY_UI_EXTENSION_ABILITY);
    uecNG.SetOnReceive(onReceive);
    uecNG.SetOnReceive(onReceive, NG::SessionType::SECURITY_UI_EXTENSION_ABILITY);
    uecNG.SetOnTerminated(std::move(onTerminated));
    uecNG.SetOnTerminated(std::move(onTerminated), NG::SessionType::SECURITY_UI_EXTENSION_ABILITY);
    uecNG.SetOnDrawReady(std::move(onDrawReady));

    UIExtensionConfig config;
    config.sessionType = NG::SessionType::UI_EXTENSION_ABILITY;
    uecNG.Create(config);
    config.sessionType = NG::SessionType::SECURITY_UI_EXTENSION_ABILITY;
    uecNG.Create(config);
    /**
     * @tc.steps: step2. test Create with return FrameNode
     */
    OHOS::AAFwk::Want want3;
    want3.SetElementName("com.example", "testuea");
    want3.SetParam("ability.want.params.uiExtensionType", std::string("sys/CommonUI"));
    InnerModalUIExtensionConfig innerConfig;
    EXPECT_NE(uecNG.Create(want3, callbacks, innerConfig), nullptr);
#endif
}

/**
 * @tc.name: patternTest001
 * @tc.desc: Test pattern Test Basic
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternCallbackTest, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->AttachToFrameNode(uiExtNode);
    auto sessionWrapper =
        AceType::DynamicCast<SessionWrapperImpl>(pattern->sessionWrapper_);
    ASSERT_NE(sessionWrapper, nullptr);
    EXPECT_EQ(pattern->instanceId_, Container::CurrentId());
    EXPECT_EQ(pattern->instanceId_, sessionWrapper->instanceId_);
    EXPECT_EQ(sessionWrapper->IsSessionValid(), true);

    SetCallbacks(pattern);
    EXPECT_NE(pattern->onRemoteReadyCallback_, nullptr);
    EXPECT_NE(pattern->onModalRemoteReadyCallback_, nullptr);
    EXPECT_NE(pattern->onReleaseCallback_, nullptr);
    EXPECT_NE(pattern->onResultCallback_, nullptr);
    EXPECT_NE(pattern->onReceiveCallback_, nullptr);
    EXPECT_NE(pattern->onErrorCallback_, nullptr);
    EXPECT_NE(pattern->onModalDestroy_, nullptr);
    EXPECT_NE(pattern->onDrawReadyCallback_, nullptr);
    // Fire CallBack
    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::DESTRUCTION;
    OHOS::AAFwk::Want want;
    pattern->FireOnResultCallback(1, want);
    FireCallbacks(pattern);
    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::FOREGROUND;
    InValidSessionWrapper(pattern);
    EXPECT_EQ(pattern->sessionWrapper_, nullptr);
    FireCallbacks(pattern);
    ValidSession(pattern);
    FireCallbacks(pattern);
    InValidSession(pattern);
    FireCallbacks(pattern);

    pattern->onResultCallback_ = nullptr;
    pattern->onReceiveCallback_ = nullptr;
    pattern->bindModalCallback_ = nullptr;
    pattern->onModalRemoteReadyCallback_ = nullptr;
    pattern->onRemoteReadyCallback_ = nullptr;
    pattern->onReleaseCallback_ = nullptr;
    FireCallbacks(pattern);

    EXPECT_EQ(pattern->ToString(OHOS::Ace::NG::UIExtensionPattern::AbilityState::FOREGROUND), "FOREGROUND");
    EXPECT_EQ(pattern->ToString(OHOS::Ace::NG::UIExtensionPattern::AbilityState::BACKGROUND), "BACKGROUND");
    EXPECT_EQ(pattern->ToString(OHOS::Ace::NG::UIExtensionPattern::AbilityState::DESTRUCTION), "DESTRUCTION");
    EXPECT_EQ(pattern->ToString(OHOS::Ace::NG::UIExtensionPattern::AbilityState::NONE), "NONE");
#endif
}

HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternValidSessionTest, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);

    pattern->OnVisibleChange(true);
    pattern->OnVisibleChange(false);
    pattern->isVisible_ = true;
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_HOST_DPI);
    EXPECT_EQ(pattern->GetDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_HOST_DPI);
    pattern->OnDpiConfigurationUpdate();
    EXPECT_EQ(pattern->GetDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_HOST_DPI);
    pattern->OnWindowShow();
    pattern->OnWindowHide();
    const DirtySwapConfig config;
    pattern->OnSyncGeometryNode(config);
    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::NONE;
    pattern->NotifyForeground();
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::FOREGROUND);
    OHOS::AAFwk::Want want2;
    want2.SetElementName("123", "456", "");
    pattern->instanceId_= 2;
    EXPECT_EQ(pattern->CheckConstraint(), true);
    pattern->UpdateWant(want2);
    pattern->NotifyBackground();
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::BACKGROUND);
    pattern->NotifyBackground();
    OHOS::AAFwk::Want want3;
    want3.SetElementName("123", "789", "");
    pattern->UpdateWant(want3);
    pattern->isModal_ = true;
    pattern->NotifyDestroy();
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::DESTRUCTION);
#endif
}

/**
 * @tc.name: UIExtensionPatternIsVisibleWithAncestors001
 * @tc.desc: Test IsVisibleWithAncestors with self and ancestor visibility
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternIsVisibleWithAncestors001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() {
            return AceType::MakeRefPtr<UIExtensionPattern>();
        });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. node is visible and has no parent
     * @tc.expected: IsVisibleWithAncestors returns true
     */
    EXPECT_TRUE(pattern->IsVisibleWithAncestors());

    /**
     * @tc.steps: step3. node itself is invisible
     * @tc.expected: IsVisibleWithAncestors returns false
     */
    uiExtensionNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    EXPECT_FALSE(pattern->IsVisibleWithAncestors());
    uiExtensionNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    EXPECT_TRUE(pattern->IsVisibleWithAncestors());

    /**
     * @tc.steps: step4. ancestor is invisible
     * @tc.expected: IsVisibleWithAncestors returns false
     */
    auto parentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(parentNode, nullptr);
    parentNode->AddChild(uiExtensionNode);
    EXPECT_TRUE(pattern->IsVisibleWithAncestors());
    parentNode->GetLayoutProperty()->UpdateVisibility(VisibleType::INVISIBLE);
    EXPECT_FALSE(pattern->IsVisibleWithAncestors());
    parentNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    EXPECT_TRUE(pattern->IsVisibleWithAncestors());
#endif
}

/**
 * @tc.name: UIExtensionPatternOnDetachContextBackground001
 * @tc.desc: Test OnDetachContext notifies background when node itself is invisible
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternOnDetachContextBackground001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a foreground UIExtensionComponent Node which is invisible
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() {
            return AceType::MakeRefPtr<UIExtensionPattern>();
        });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    PipelineContext* rawContext = AceType::RawPtr(context);
    pattern->instanceId_ = context->GetInstanceId();
    uiExtensionNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    auto sessionWrapper = AceType::MakeRefPtr<BackgroundRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = sessionWrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->needReNotifyForeground_ = false;
    EXPECT_TRUE(pattern->IsForeground());

    /**
     * @tc.steps: step2. detach context while node is invisible
     * @tc.expected: background is notified without deferring foreground
     */
    pattern->OnDetachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::BACKGROUND);
    EXPECT_FALSE(pattern->needReNotifyForeground_);
    EXPECT_EQ(pattern->hasDetachContext_, true);
    EXPECT_EQ(sessionWrapper->backgroundCount_, 1);
    EXPECT_EQ(sessionWrapper->foregroundCount_, 0);
#endif
}

/**
 * @tc.name: UIExtensionPatternOnDetachContextBackground002
 * @tc.desc: Test OnDetachContext notifies background when ancestor is invisible
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternOnDetachContextBackground002, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a foreground UIExtensionComponent Node with an invisible ancestor
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() {
            return AceType::MakeRefPtr<UIExtensionPattern>();
        });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto parentNode = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(parentNode, nullptr);
    parentNode->AddChild(uiExtensionNode);
    auto context = PipelineContext::GetCurrentContext();
    PipelineContext* rawContext = AceType::RawPtr(context);
    pattern->instanceId_ = context->GetInstanceId();
    parentNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    auto sessionWrapper = AceType::MakeRefPtr<BackgroundRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = sessionWrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->needReNotifyForeground_ = false;

    /**
     * @tc.steps: step2. detach context while ancestor is invisible
     * @tc.expected: background is notified without deferring foreground
     */
    pattern->OnDetachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::BACKGROUND);
    EXPECT_FALSE(pattern->needReNotifyForeground_);
    EXPECT_EQ(pattern->hasDetachContext_, true);
    EXPECT_EQ(sessionWrapper->backgroundCount_, 1);
#endif
}

/**
 * @tc.name: UIExtensionPatternOnDetachContextVisible001
 * @tc.desc: Test OnDetachContext keeps state when node is visible
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternOnDetachContextVisible001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a foreground visible UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() {
            return AceType::MakeRefPtr<UIExtensionPattern>();
        });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    PipelineContext* rawContext = AceType::RawPtr(context);
    pattern->instanceId_ = context->GetInstanceId();
    auto sessionWrapper = AceType::MakeRefPtr<BackgroundRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = sessionWrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->needReNotifyForeground_ = false;

    /**
     * @tc.steps: step2. detach context while node is visible
     * @tc.expected: state keeps foreground and no background is notified
     */
    pattern->OnDetachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::FOREGROUND);
    EXPECT_FALSE(pattern->needReNotifyForeground_);
    EXPECT_EQ(pattern->hasDetachContext_, true);
    EXPECT_EQ(sessionWrapper->backgroundCount_, 0);
#endif
}

/**
 * @tc.name: UIExtensionPatternOnDetachContextBackground003
 * @tc.desc: Test OnDetachContext does not defer foreground when already in background
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternOnDetachContextBackground003, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct an invisible UIExtensionComponent Node already in background
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() {
            return AceType::MakeRefPtr<UIExtensionPattern>();
        });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    PipelineContext* rawContext = AceType::RawPtr(context);
    pattern->instanceId_ = context->GetInstanceId();
    uiExtensionNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    auto sessionWrapper = AceType::MakeRefPtr<BackgroundRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = sessionWrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::BACKGROUND;
    pattern->needReNotifyForeground_ = false;

    /**
     * @tc.steps: step2. detach context while node is invisible and already in background
     * @tc.expected: foreground is not deferred
     */
    pattern->OnDetachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::BACKGROUND);
    EXPECT_FALSE(pattern->needReNotifyForeground_);
    EXPECT_EQ(sessionWrapper->backgroundCount_, 0);
#endif
}

/**
 * @tc.name: UIExtensionPatternOnDetachContextBackground004
 * @tc.desc: Test OnDetachContext does not notify background when node is moving
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternOnDetachContextBackground004, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a foreground invisible UIExtensionComponent Node which is moving
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() {
            return AceType::MakeRefPtr<UIExtensionPattern>();
        });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    PipelineContext* rawContext = AceType::RawPtr(context);
    pattern->instanceId_ = context->GetInstanceId();
    uiExtensionNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    auto sessionWrapper = AceType::MakeRefPtr<BackgroundRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = sessionWrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->needReNotifyForeground_ = false;
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    host->setIsMoving(true);

    /**
     * @tc.steps: step2. detach context while node is moving
     * @tc.expected: background is not notified
     */
    pattern->OnDetachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::FOREGROUND);
    EXPECT_FALSE(pattern->needReNotifyForeground_);
    EXPECT_EQ(pattern->hasDetachContext_, false);
    EXPECT_EQ(sessionWrapper->backgroundCount_, 0);
#endif
}

/**
 * @tc.name: UIExtensionPatternOnDetachContextBackground005
 * @tc.desc: Test foreground is restored by visible notification after invisible detach
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternOnDetachContextBackground005, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a foreground invisible UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() {
            return AceType::MakeRefPtr<UIExtensionPattern>();
        });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    PipelineContext* rawContext = AceType::RawPtr(context);
    pattern->instanceId_ = context->GetInstanceId();
    uiExtensionNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    auto sessionWrapper = AceType::MakeRefPtr<BackgroundRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = sessionWrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->needReNotifyForeground_ = false;

    /**
     * @tc.steps: step2. detach context while node is invisible
     * @tc.expected: background is notified without deferring foreground
     */
    pattern->OnDetachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::BACKGROUND);
    EXPECT_FALSE(pattern->needReNotifyForeground_);

    /**
     * @tc.steps: step3. node becomes visible again
     * @tc.expected: foreground is restored by the visible notification without interception
     */
    uiExtensionNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::FOREGROUND);
    EXPECT_EQ(sessionWrapper->foregroundCount_, 1);
#endif
}

/**
 * @tc.name: UIExtensionPatternOnAttachContextForeground001
 * @tc.desc: Test OnAttachContext notifies foreground when node is visible and window is shown
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternOnAttachContextForeground001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a visible UIExtensionComponent Node in background
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() {
            return AceType::MakeRefPtr<UIExtensionPattern>();
        });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    PipelineContext* rawContext = AceType::RawPtr(context);
    pattern->instanceId_ = context->GetInstanceId();
    context->onShow_ = true;
    auto sessionWrapper = AceType::MakeRefPtr<BackgroundRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = sessionWrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::BACKGROUND;
    pattern->needReNotifyForeground_ = false;
    EXPECT_TRUE(pattern->IsVisibleWithAncestors());

    /**
     * @tc.steps: step2. attach context while node is visible
     * @tc.expected: foreground is compensated on attach
     */
    pattern->OnAttachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::FOREGROUND);
    EXPECT_EQ(sessionWrapper->foregroundCount_, 1);
#endif
}

/**
 * @tc.name: UIExtensionPatternOnAttachContextForeground002
 * @tc.desc: Test OnAttachContext keeps background when guard conditions are not met
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternOnAttachContextForeground002, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a visible UIExtensionComponent Node in background while window is hidden
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() {
            return AceType::MakeRefPtr<UIExtensionPattern>();
        });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto context = PipelineContext::GetCurrentContext();
    PipelineContext* rawContext = AceType::RawPtr(context);
    pattern->instanceId_ = context->GetInstanceId();
    auto sessionWrapper = AceType::MakeRefPtr<BackgroundRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = sessionWrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::BACKGROUND;
    pattern->needReNotifyForeground_ = false;

    /**
     * @tc.steps: step2. attach context while window is hidden
     * @tc.expected: state keeps background
     */
    context->onShow_ = false;
    pattern->OnAttachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::BACKGROUND);
    EXPECT_EQ(sessionWrapper->foregroundCount_, 0);

    /**
     * @tc.steps: step3. attach context while node is invisible
     * @tc.expected: state keeps background
     */
    uiExtensionNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    pattern->state_ = UIExtensionPattern::AbilityState::BACKGROUND;
    context->onShow_ = true;
    pattern->OnAttachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::BACKGROUND);
    EXPECT_EQ(sessionWrapper->foregroundCount_, 0);

    /**
     * @tc.steps: step4. attach context while node is moving
     * @tc.expected: state keeps background
     */
    uiExtensionNode->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    pattern->state_ = UIExtensionPattern::AbilityState::BACKGROUND;
    sessionWrapper->foregroundCount_ = 0;
    auto host = pattern->GetHost();
    ASSERT_NE(host, nullptr);
    host->setIsMoving(true);
    pattern->OnAttachContext(rawContext);
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::BACKGROUND);
    EXPECT_EQ(sessionWrapper->foregroundCount_, 0);
#endif
}

HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternInValidSessionTest, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    InValidSessionWrapper(pattern);
    pattern->OnVisibleChange(true);
    pattern->OnVisibleChange(false);
    pattern->isVisible_ = true;
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_HOST_DPI);
    EXPECT_EQ(pattern->GetDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_HOST_DPI);
    pattern->OnDpiConfigurationUpdate();
    EXPECT_EQ(pattern->GetDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_HOST_DPI);
    pattern->OnWindowShow();
    pattern->OnWindowHide();
    const DirtySwapConfig config;
    pattern->OnSyncGeometryNode(config);
    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::NONE;
    pattern->NotifyForeground();
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::NONE);
    OHOS::AAFwk::Want want2;
    want2.SetElementName("123", "456", "");
    pattern->instanceId_= 1;
    EXPECT_EQ(pattern->CheckConstraint(), false);
    pattern->UpdateWant(want2);
    pattern->NotifyBackground();
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::NONE);
    OHOS::AAFwk::Want want3;
    want3.SetElementName("123", "789", "");
    pattern->UpdateWant(want3);
    pattern->isModal_ = true;
    pattern->NotifyDestroy();
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::NONE);
#endif
}

HWTEST_F(UIExtensionComponentTestNg, UIExtensionUpdateWantTest1, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateWant(nullptr);
    RefPtr<WantWrap> wantOhos = AceType::MakeRefPtr<WantWrapOhos>("123", "123");
    pattern->UpdateWant(wantOhos);
    auto wantOhos2 = wantOhos;
    pattern->UpdateWant(wantOhos2);
#endif
}

HWTEST_F(UIExtensionComponentTestNg, UIExtensionUpdateWantTest2, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->instanceId_= 2;
    OHOS::AAFwk::Want want;
    want.SetElementName("123", "456", "123");
    InValidSession(pattern);
    pattern->UpdateWant(want);
    ValidSession(pattern);
    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::BACKGROUND;
    pattern->UpdateWant(want);
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::DESTRUCTION);
    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->UpdateWant(want);
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::FOREGROUND);
#endif
}

/**
 * @tc.name: UIExtensionUsageTest
 * @tc.desc: Test pattern GetUIExtensionUsage
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionUsageTest, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId,
        []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);

    /**
     * @tc.steps: step2. get pattern
     */
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtensionNode);
    pattern->OnModifyDone();
    uiExtensionNode->nodeStatus_ = NodeStatus::NORMAL_NODE;
    pattern->OnMountToParentDone();
    uiExtensionNode->nodeStatus_ = NodeStatus::BUILDER_NODE_ON_MAINTREE;;
    pattern->OnMountToParentDone();
    OHOS::AAFwk::Want want;
    pattern->sessionType_ = SessionType::EMBEDDED_UI_EXTENSION;
    EXPECT_EQ(pattern->GetUIExtensionUsage(want), UIExtensionUsage::EMBEDDED);

    pattern->sessionType_ = SessionType::UI_EXTENSION_ABILITY;
    pattern->isModal_ = true;
    EXPECT_EQ(pattern->GetUIExtensionUsage(want), UIExtensionUsage::MODAL);

    pattern->sessionType_ = SessionType::UI_EXTENSION_ABILITY;
    pattern->isModal_ = false;

    want.SetParam(ABILITY_KEY_IS_MODAL, true);
    want.SetElementName("123", ATOMIC_SERVICE_PREFIX, "123");
    EXPECT_EQ(pattern->GetUIExtensionUsage(want), UIExtensionUsage::MODAL);

    want.SetElementName("123", "123", "123");
    EXPECT_EQ(pattern->GetUIExtensionUsage(want), UIExtensionUsage::EMBEDDED);

    want.SetParam(ABILITY_KEY_IS_MODAL, false);
    EXPECT_EQ(pattern->GetUIExtensionUsage(want), UIExtensionUsage::EMBEDDED);

    want.SetElementName("123", "123", "123");
    EXPECT_EQ(pattern->GetUIExtensionUsage(want), UIExtensionUsage::EMBEDDED);

    want.SetElementName("", "", "");
    EXPECT_EQ(pattern->GetUIExtensionUsage(want), UIExtensionUsage::EMBEDDED);
#endif
}

/**
 * @tc.name: UIExtensionUsageTest
 * @tc.desc: Test pattern GetUIExtensionUsage
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, AccessibilityTest001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);

    /**
     * @tc.steps: step2. get pattern
     */
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtensionNode);
    pattern->OnModifyDone();

    /**
     * @tc.steps: step3. prepare focusHub and test func
     */
    auto focusHub = uiExtensionNode->GetFocusHub();
    pattern->InitKeyEvent(focusHub);
    focusHub->onFocusInternal_(focusHub->focusReason_);
    focusHub->onBlurInternal_();
    focusHub->onClearFocusStateCallback_();
    focusHub->onPaintFocusStateCallback_();
    KeyEvent keyEvent;
    focusHub->onKeyEventsInternal_[OnKeyEventType::DEFAULT].operator()(keyEvent);
    
    ASSERT_NE(pattern->mouseEvent_, nullptr);
    MouseInfo info;
    info.SetButton(MouseButton::RIGHT_BUTTON);
    info.SetAction(MouseAction::PRESS);
    pattern->mouseEvent_->GetOnMouseEventFunc()(info);

    ASSERT_NE(pattern->hoverEvent_, nullptr);
    pattern->hoverEvent_->GetOnHoverEventFunc()(false);

    pattern->OnModifyDone();

    pattern = nullptr;
    uiExtensionNode->pattern_ = nullptr;
    focusHub->onFocusInternal_(focusHub->focusReason_);
    focusHub->onBlurInternal_();
    focusHub->onClearFocusStateCallback_();
    focusHub->onPaintFocusStateCallback_();
    focusHub->onKeyEventsInternal_[OnKeyEventType::DEFAULT].operator()(keyEvent);
    uiExtensionNode->pattern_ = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(uiExtensionNode->pattern_, nullptr);
#endif
}

/**
 * @tc.name: UIExtensionFocusStateRepaintTest001
 * @tc.desc: Test clear focus state callback resets force flag so paint callback re-notifies focus active
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionFocusStateRepaintTest001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtensionNode);
    pattern->OnModifyDone();
    auto focusHub = uiExtensionNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);

    /**
     * @tc.steps: step2. replace sessionWrapper with a recording wrapper
     */
    auto recordingWrapper = AceType::MakeRefPtr<FocusRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = recordingWrapper;

    /**
     * @tc.steps: step3. simulate a force-processed non-tab key (e.g. Enter) before window focus move
     */
    pattern->SetForceProcessOnKeyEventInternal(true);
    EXPECT_TRUE(pattern->GetForceProcessOnKeyEventInternal());

    /**
     * @tc.steps: step4. simulate FocusManager::PaintFocusState sequence triggered by WindowFocusMoveEnd:
     *                ClearAllFocusState() then PaintAllFocusState()
     * @tc.expected: clear callback resets force flag, paint callback re-notifies focus active(true)
     */
    focusHub->onClearFocusStateCallback_();
    EXPECT_FALSE(pattern->GetForceProcessOnKeyEventInternal());
    focusHub->onPaintFocusStateCallback_();
    ASSERT_EQ(recordingWrapper->focusActiveEvents_.size(), 2);
    EXPECT_FALSE(recordingWrapper->focusActiveEvents_[0]);
    EXPECT_TRUE(recordingWrapper->focusActiveEvents_[1]);
#endif
}

/**
 * @tc.name: UIExtensionFocusStateRepaintTest002
 * @tc.desc: Test default repaint sequence without force flag notifies focus inactive then active
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionFocusStateRepaintTest002, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtensionNode);
    pattern->OnModifyDone();
    auto focusHub = uiExtensionNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);

    /**
     * @tc.steps: step2. replace sessionWrapper with a recording wrapper
     */
    auto recordingWrapper = AceType::MakeRefPtr<FocusRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = recordingWrapper;
    EXPECT_FALSE(pattern->GetForceProcessOnKeyEventInternal());

    /**
     * @tc.steps: step3. fire clear then paint callbacks with default force flag
     * @tc.expected: focus active(false) then focus active(true) notified to uiextension
     */
    focusHub->onClearFocusStateCallback_();
    focusHub->onPaintFocusStateCallback_();
    ASSERT_EQ(recordingWrapper->focusActiveEvents_.size(), 2);
    EXPECT_FALSE(recordingWrapper->focusActiveEvents_[0]);
    EXPECT_TRUE(recordingWrapper->focusActiveEvents_[1]);
#endif
}

/**
 * @tc.name: UIExtensionFocusStateRepaintTest003
 * @tc.desc: Test paint callback skips focus active notify when force flag is true
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionFocusStateRepaintTest003, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtensionNode);
    pattern->OnModifyDone();
    auto focusHub = uiExtensionNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);

    /**
     * @tc.steps: step2. replace sessionWrapper with a recording wrapper and set force flag
     */
    auto recordingWrapper = AceType::MakeRefPtr<FocusRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = recordingWrapper;
    pattern->SetForceProcessOnKeyEventInternal(true);

    /**
     * @tc.steps: step3. fire paint callback only, without clear callback in between
     * @tc.expected: focus active(true) is not notified while force flag is true
     */
    EXPECT_TRUE(focusHub->onPaintFocusStateCallback_());
    EXPECT_TRUE(recordingWrapper->focusActiveEvents_.empty());

    /**
     * @tc.steps: step4. clear callback resets force flag, paint callback then notifies focus active
     */
    focusHub->onClearFocusStateCallback_();
    EXPECT_FALSE(pattern->GetForceProcessOnKeyEventInternal());
    EXPECT_TRUE(focusHub->onPaintFocusStateCallback_());
    ASSERT_EQ(recordingWrapper->focusActiveEvents_.size(), 2);
    EXPECT_FALSE(recordingWrapper->focusActiveEvents_[0]);
    EXPECT_TRUE(recordingWrapper->focusActiveEvents_[1]);
#endif
}

/**
 * @tc.name: UIExtensionUsageTest
 * @tc.desc: Test pattern GetUIExtensionUsage
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, AccessibilityTest002, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtensionNode);
    pattern->OnModifyDone();
    auto property = uiExtensionNode->GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(property, nullptr);
    pattern->InitializeAccessibility();
    pattern->OnSetAccessibilityChildTree(1, 1);
    pattern->OnAccessibilityChildTreeRegister(1, 1, 1);
    pattern->OnAccessibilityChildTreeDeregister();
    EXPECT_EQ(property->GetChildWindowId(), 1);
    EXPECT_EQ(property->GetChildTreeId(), 1);

    uiExtensionNode->GetOrCreateAccessibilityProperty() = nullptr;
    InValidSessionWrapper(pattern);
    pattern->InitializeAccessibility();
    pattern->OnSetAccessibilityChildTree(1, 1);
    pattern->OnAccessibilityChildTreeRegister(1, 1, 1);
    pattern->OnAccessibilityChildTreeDeregister();
    std::vector<std::string> params;
    std::vector<std::string> info;
    pattern->OnAccessibilityDumpChildInfo(params, info);
    EXPECT_EQ(params.size(), 0);
    pattern->accessibilityChildTreeCallback_ = std::make_shared<UIExtensionAccessibilityChildTreeCallback>(pattern, 1);
    pattern->InitializeAccessibility();
#endif
}

/**
 * @tc.name: UIExtensionUsageTest
 * @tc.desc: Test pattern GetUIExtensionUsage
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, AccessibilityTest003, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);

    /**
     * @tc.steps: step2. prepare GeometryNode and EventManager
     */
    auto geometryNode = uiExtensionNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetFrameSize(SizeF(720.0f, 1280.0f));
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto eventManager = pipeline->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->lastMouseEvent_.x = 1000.0f;
    eventManager->lastMouseEvent_.y = 200.0f;

    /**
     * @tc.steps: step3. get pattern and PointerEvent
     */
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtensionNode);
    pattern->OnModifyDone();
    pattern->lastPointerEvent_ = std::make_shared<MMI::PointerEvent>(1);
    EXPECT_EQ(pattern->lastPointerEvent_->GetPointerAction(), MMI::PointerEvent::POINTER_ACTION_UNKNOWN);

    /**
     * @tc.steps: step4. Call callback func and verify PointerAction is changed.
     */
    eventManager->NotifyTouchpadInteraction();
    EXPECT_EQ(pattern->lastPointerEvent_->GetPointerAction(), MMI::PointerEvent::POINTER_ACTION_UNKNOWN);
    eventManager->lastMouseEvent_.x = 100.0f;
    eventManager->NotifyTouchpadInteraction();
    EXPECT_EQ(pattern->lastPointerEvent_->GetPointerAction(), MMI::PointerEvent::POINTER_ACTION_TOUCHPAD_ACTIVE);
#endif
}

/**
 * @tc.name: UIExtensionOnConnect
 * @tc.desc: Test pattern OnConnect
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionOnConnectTest, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtensionNode);
    ContainerScope scope(pattern->instanceId_);
    auto contentNode_ = FrameNode::CreateFrameNode(V2::UI_EXTENSION_SURFACE_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<UIExtensionPattern>());
    contentNode_->GetLayoutProperty()->UpdateMeasureType(MeasureType::MATCH_PARENT);
    contentNode_->SetHitTestMode(HitTestMode::HTMNONE);

    /**
     * @tc.steps: step2. test OnConnect
     */
    auto host = pattern->GetHost();
    EXPECT_NE(host, nullptr);
    auto&& opts = host->GetLayoutProperty()->GetSafeAreaExpandOpts();
    auto surfaceNode = pattern->sessionWrapper_->GetSurfaceNode();
    EXPECT_NE(surfaceNode, nullptr);
    auto layoutProperty = uiExtensionNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->safeAreaExpandOpts_ = nullptr;
    pattern->OnConnect();
    layoutProperty->safeAreaExpandOpts_ = std::make_unique<SafeAreaExpandOpts>();
    ASSERT_NE(opts, nullptr);
    EXPECT_EQ(opts->Expansive(), false);
    pattern->OnConnect();
    layoutProperty->safeAreaExpandOpts_->type = SAFE_AREA_TYPE_SYSTEM;
    layoutProperty->safeAreaExpandOpts_->edges = SAFE_AREA_EDGE_ALL;
    EXPECT_EQ(opts->Expansive(), true);
    pattern->OnConnect();
    ValidSession(pattern);
    pattern->OnConnect();

    pattern->usage_ = UIExtensionUsage::MODAL;
    auto focusHub = uiExtensionNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->currentFocus_ = true;
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    pattern->OnConnect();

    pattern->usage_ = UIExtensionUsage::CONSTRAINED_EMBEDDED;
    pattern->OnConnect();

    focusHub->currentFocus_ = false;
    pattern->OnConnect();

    focusHub = nullptr;
    pattern->OnConnect();

    pattern->sessionWrapper_  = nullptr;
    pattern->OnConnect();
#endif
}

/**
 * @tc.name: UIExtensionOnConnectAccessibilityRebuildTest
 * @tc.desc: Test the accessibility child tree callback left by a previous session or
 *           cross-window migration is always released for rebuild and not re-created while
 *           the manager is unresolvable: the rebuild sequence OnConnect performs on a stale
 *           callback. OnConnect itself cannot be driven end-to-end in host UT because its
 *           RosenRenderContext gate exits early (RenderContext::Create returns nullptr
 *           without ENABLE_ROSEN_BACKEND), so the sequence is invoked directly here
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionOnConnectAccessibilityRebuildTest, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node with a valid session
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtensionNode);
    ContainerScope scope(pattern->instanceId_);
    ValidSession(pattern);

    /**
     * @tc.steps: step2. inject a callback left by a previous session/migration
     */
    int64_t accessibilityId = uiExtensionNode->GetAccessibilityId();
    pattern->accessibilityChildTreeCallback_ =
        std::make_shared<UIExtensionAccessibilityChildTreeCallback>(pattern, accessibilityId);
    ASSERT_NE(pattern->accessibilityChildTreeCallback_, nullptr);
    auto* staleCallback = pattern->accessibilityChildTreeCallback_.get();

    /**
     * @tc.steps: step3. run the rebuild sequence OnConnect performs on a stale callback
     *           (reset releases unconditionally, then InitializeAccessibility re-creates it
     *           when the manager is resolvable); the full OnConnect entry is gated by the
     *           render context in host UT and returns before this sequence
     */
    pattern->ResetAccessibilityChildTreeCallback();
    pattern->InitializeAccessibility();

    /**
     * @tc.expected: the stale callback is always released for rebuild even when the accessibility
     * manager is unresolvable in the mock environment (reset releases first, deregisters
     * best-effort); the callback is re-created when the manager is resolvable, otherwise it stays
     * released until the next initialization
     */
    EXPECT_NE(pattern->accessibilityChildTreeCallback_.get(), staleCallback);
    EXPECT_EQ(pattern->accessibilityChildTreeCallback_, nullptr);
#endif
}

/**
 * @tc.name: UIExtensionHandleEventTest
 * @tc.desc: Test pattern KeyEvent
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionHandleKeyEventValidSession, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    ValidSession(pattern);
    KeyEvent event;
    pattern->HandleKeyEvent(event);
    pattern->DispatchKeyEvent(event);
    pattern->isKeyAsync_ = true;
    EXPECT_EQ(pattern->DispatchKeyEventSync(event), true);
    pattern->isKeyAsync_ = false;
    EXPECT_EQ(pattern->DispatchKeyEventSync(event), true);
    pattern->canFocusSendToUIExtension_ = false;
    pattern->HandleFocusEvent();
    pattern->DispatchFocusActiveEvent(true);
    pattern->DispatchFocusState(true);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
    pattern->canFocusSendToUIExtension_ = true;
    pattern->HandleFocusEvent();
    pattern->DispatchFocusActiveEvent(true);
    pattern->DispatchFocusState(true);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
    pattern->HandleBlurEvent();
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto focusManager = pipeline->GetOrCreateFocusManager();
    ASSERT_NE(focusManager, nullptr);
    focusManager->isFocusActive_ = true;
    ASSERT_TRUE(pipeline->GetIsFocusActive());
    pattern->HandleFocusEvent();
    pattern->isKeyAsync_ = true;
    event.code = { KeyCode::KEY_TAB };
    pattern->DispatchKeyEventSync(event);
    event.code = { KeyCode::KEY_SPACE };
    pattern->DispatchKeyEventSync(event);
#endif
}

HWTEST_F(UIExtensionComponentTestNg, UIExtensionHandleKeyEventInValidSession, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    InValidSession(pattern);
    KeyEvent event;
    pattern->HandleKeyEvent(event);
    pattern->DispatchKeyEvent(event);
    pattern->isKeyAsync_ = true;
    EXPECT_EQ(pattern->DispatchKeyEventSync(event), true);
    pattern->isKeyAsync_ = false;
    EXPECT_EQ(pattern->DispatchKeyEventSync(event), true);
    pattern->canFocusSendToUIExtension_ = false;
    pattern->HandleFocusEvent();
    pattern->DispatchFocusActiveEvent(true);
    pattern->DispatchFocusState(true);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
    pattern->canFocusSendToUIExtension_ = true;
    pattern->HandleFocusEvent();
    pattern->DispatchFocusActiveEvent(true);
    pattern->DispatchFocusState(true);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
    pattern->HandleBlurEvent();
#endif
}

/**
 * @tc.name: UIExtensionHandleEventTest
 * @tc.desc: Test pattern TouchEvent
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionHandleTouchEventValidSession, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    ValidSession(pattern);
    pattern->canFocusSendToUIExtension_ = true;
    pattern->needReSendFocusToUIExtension_ = false;

    /**
     * @tc.steps: step2. test HandleTouchEvent
     */
    TouchEventInfo touchEventInfo("onTouch");
    touchEventInfo.SetSourceDevice(SourceType::MOUSE);
    pattern->HandleTouchEvent(touchEventInfo);
    touchEventInfo.SetSourceDevice(SourceType::TOUCH);
    touchEventInfo.SetPointerEvent(nullptr);
    pattern->HandleTouchEvent(touchEventInfo);
    std::shared_ptr<MMI::PointerEvent> pointerEvent = std::make_shared<MMI::PointerEvent>(1);
    pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_UP);
    touchEventInfo.SetPointerEvent(pointerEvent);
    pattern->HandleTouchEvent(touchEventInfo);

    auto pipeline = PipelineBase::GetCurrentContext();
    pipeline->onFocus_ = false;
    ASSERT_NE(pipeline, nullptr);
    pipeline->window_ = nullptr;
    ASSERT_FALSE(pipeline->IsWindowFocused());
    pattern->HandleTouchEvent(touchEventInfo);

    pipeline->onFocus_ = true;
    ASSERT_TRUE(pipeline->IsWindowFocused());
    auto focusHub = uiExtNode->GetFocusHub();
    focusHub->currentFocus_ = true;
    pattern->HandleTouchEvent(touchEventInfo);
    focusHub->currentFocus_ = false;
    pattern->HandleTouchEvent(touchEventInfo);

    pattern->needReSendFocusToUIExtension_ = true;
    pattern->HandleTouchEvent(touchEventInfo);

    pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_AXIS_BEGIN);
    pattern->HandleTouchEvent(touchEventInfo);
    pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_LEAVE_WINDOW);
    pattern->HandleTouchEvent(touchEventInfo);
    pattern->DispatchPointerEvent(pointerEvent);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
#endif
}

HWTEST_F(UIExtensionComponentTestNg, UIExtensionHandleTouchEventInValidSession, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    InValidSession(pattern);
    pattern->canFocusSendToUIExtension_ = true;
    TouchEventInfo touchEventInfo("onTouch");
    touchEventInfo.SetSourceDevice(SourceType::MOUSE);
    pattern->HandleTouchEvent(touchEventInfo);
    touchEventInfo.SetSourceDevice(SourceType::TOUCH);
    touchEventInfo.SetPointerEvent(nullptr);
    pattern->HandleTouchEvent(touchEventInfo);
    std::shared_ptr<MMI::PointerEvent> pointerEvent = std::make_shared<MMI::PointerEvent>(1);
    pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_UP);
    touchEventInfo.SetPointerEvent(pointerEvent);
    pattern->HandleTouchEvent(touchEventInfo);
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    pipeline->window_ = nullptr;
    pattern->HandleTouchEvent(touchEventInfo);
    pipeline->onFocus_ = false;
    pattern->HandleTouchEvent(touchEventInfo);
    pipeline->onFocus_ = true;
    pattern->HandleTouchEvent(touchEventInfo);
    auto focusHub = uiExtNode->GetFocusHub();
    focusHub->currentFocus_ = false;
    pattern->HandleTouchEvent(touchEventInfo);
    focusHub->currentFocus_ = true;
    pattern->needReSendFocusToUIExtension_ = false;
    pattern->HandleTouchEvent(touchEventInfo);
    pattern->needReSendFocusToUIExtension_ = true;
    pattern->HandleTouchEvent(touchEventInfo);
    pointerEvent->SetPointerAction(MMI::PointerEvent::POINTER_ACTION_LEAVE_WINDOW);
    pattern->HandleTouchEvent(touchEventInfo);
    pattern->DispatchPointerEvent(pointerEvent);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
#endif
}

HWTEST_F(UIExtensionComponentTestNg, UIExtensionHandleMouseEventValidSession, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    ValidSession(pattern);

    /**
     * @tc.steps: step2. test HandleMouseEvent
     */
    MouseInfo mouseInfo;
    mouseInfo.SetSourceDevice(SourceType::TOUCH);
    pattern->HandleMouseEvent(mouseInfo);
    mouseInfo.SetSourceDevice(SourceType::MOUSE);
    pattern->HandleMouseEvent(mouseInfo);
    mouseInfo.SetPullAction(MouseAction::PULL_MOVE);
    pattern->HandleMouseEvent(mouseInfo);
    mouseInfo.SetPullAction(MouseAction::PULL_UP);
    pattern->HandleMouseEvent(mouseInfo);
    mouseInfo.SetPullAction(MouseAction::PRESS);
    pattern->HandleMouseEvent(mouseInfo);

    std::shared_ptr<MMI::PointerEvent> pointerEvent = std::make_shared<MMI::PointerEvent>(1);
    mouseInfo.SetPointerEvent(pointerEvent);
    pattern->HandleMouseEvent(mouseInfo);

    mouseInfo.SetAction(MouseAction::HOVER);
    pattern->HandleMouseEvent(mouseInfo);
    mouseInfo.SetAction(MouseAction::PRESS);
    pattern->HandleMouseEvent(mouseInfo);

    /**
     * @tc.steps: step3. test DispatchDisplayArea
     */
    pattern->HandleHoverEvent(true);
    pattern->HandleHoverEvent(false);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
    pattern->displayArea_ = RectF(0.0, 0.0, 0.0, 0.0);
    pattern->DispatchDisplayArea(true);
    pattern->DispatchDisplayArea(false);
    pattern->displayArea_ = RectF(100.0, 100.0, 100.0, 100.0);
    pattern->DispatchDisplayArea(true);
    pattern->DispatchDisplayArea(false);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
    auto sessionWrapper = AceType::DynamicCast<SessionWrapperImpl>(pattern->sessionWrapper_);
    EXPECT_NE(sessionWrapper, nullptr);
    pattern->isVisible_ = true;
    pattern->OnWindowHide();
    pattern->OnWindowShow();
    pattern->isVisible_ = false;
    pattern->OnWindowHide();
    pattern->OnWindowShow();
    DirtySwapConfig config;
    pattern->OnSyncGeometryNode(config);
#endif
}

HWTEST_F(UIExtensionComponentTestNg, UIExtensionHandleMouseEventInValidSession, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    InValidSession(pattern);
    MouseInfo mouseInfo;
    mouseInfo.SetSourceDevice(SourceType::MOUSE);
    pattern->HandleMouseEvent(mouseInfo);
    mouseInfo.SetSourceDevice(SourceType::TOUCH);
    pattern->HandleMouseEvent(mouseInfo);
    mouseInfo.SetPullAction(MouseAction::PULL_MOVE);
    pattern->HandleMouseEvent(mouseInfo);
    mouseInfo.SetPullAction(MouseAction::PULL_UP);
    pattern->HandleMouseEvent(mouseInfo);
    mouseInfo.SetPullAction(MouseAction::PRESS);
    pattern->HandleMouseEvent(mouseInfo);
    pattern->HandleHoverEvent(true);
    pattern->HandleHoverEvent(false);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
    pattern->displayArea_ = RectF(0.0, 0.0, 0.0, 0.0);
    pattern->DispatchDisplayArea(true);
    pattern->DispatchDisplayArea(false);
    pattern->displayArea_ = RectF(100.0, 100.0, 100.0, 100.0);
    pattern->DispatchDisplayArea(true);
    pattern->DispatchDisplayArea(false);
    EXPECT_EQ(pattern->canFocusSendToUIExtension_, true);
    auto sessionWrapper = AceType::DynamicCast<SessionWrapperImpl>(pattern->sessionWrapper_);
    EXPECT_NE(sessionWrapper, nullptr);
    pattern->isVisible_ = true;
    pattern->OnWindowHide();
    pattern->OnWindowShow();
    pattern->isVisible_ = false;
    pattern->OnWindowHide();
    pattern->OnWindowShow();
#endif
}

/**
 * @tc.name: UIExtensionPlaceholderTest
 * @tc.desc: Test pattern SetPlaceholder/MountPlaceholder/RemovePlaceholder
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPlaceholderTest, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->IsShowPlaceholder(), false);
    pattern->AttachToFrameNode(uiExtensionNode);
    pattern->OnModifyDone();
    EXPECT_EQ(pattern->IsShowPlaceholder(), false);
    pattern->MountPlaceholderNode(PlaceholderType::INITIAL);
    EXPECT_EQ(pattern->IsShowPlaceholder(), false);
    pattern->RemovePlaceholderNode();
    EXPECT_EQ(pattern->IsShowPlaceholder(), false);
    SetPlaceholder(pattern);
    pattern->MountPlaceholderNode(PlaceholderType::UNDEFINED);
    EXPECT_EQ(pattern->IsShowPlaceholder(), false);
    pattern->MountPlaceholderNode(PlaceholderType::INITIAL);
    EXPECT_EQ(pattern->IsShowPlaceholder(), true);
    EXPECT_EQ(pattern->curPlaceholderType_, PlaceholderType::INITIAL);
    pattern->MountPlaceholderNode(PlaceholderType::ROTATION);
    EXPECT_EQ(pattern->IsShowPlaceholder(), true);
    EXPECT_EQ(pattern->curPlaceholderType_, PlaceholderType::INITIAL);
    pattern->ReplacePlaceholderByContent();
    EXPECT_EQ(pattern->IsShowPlaceholder(), false);
    pattern->MountPlaceholderNode(PlaceholderType::ROTATION);
    EXPECT_EQ(pattern->IsShowPlaceholder(), true);
    EXPECT_EQ(pattern->curPlaceholderType_, PlaceholderType::ROTATION);
    pattern->RemovePlaceholderNode();
    EXPECT_EQ(pattern->IsShowPlaceholder(), false);
    pattern->RemovePlaceholderNode();
    EXPECT_EQ(pattern->IsShowPlaceholder(), false);
    pattern->curPlaceholderType_ = PlaceholderType::NONE;
    pattern->ReplacePlaceholderByContent();
#endif
}

/**
 * @tc.name: UIExtensionComponentTest002
 * @tc.desc: Test pattern SetDpiFollowStrategy function
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);

    /**
     * @tc.steps: step2. get pattern
     */
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    bool densityDpi = pattern->GetDpiFollowStrategy() == DpiFollowStrategy::FOLLOW_HOST_DPI;
    EXPECT_FALSE(densityDpi);

    /**
     * @tc.steps: step3. SetDpiFollowStrategy FOLLOW_UI_EXTENSION_ABILITY_DPI
     */
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI);
    densityDpi = pattern->GetDpiFollowStrategy() == DpiFollowStrategy::FOLLOW_HOST_DPI;
    EXPECT_FALSE(densityDpi);

    /**
     * @tc.steps: step4. SetDpiFollowStrategy FOLLOW_HOST_DPI
     */
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_HOST_DPI);
    densityDpi = pattern->GetDpiFollowStrategy() == DpiFollowStrategy::FOLLOW_HOST_DPI;
    EXPECT_TRUE(densityDpi);
}

/**
 * @tc.name: UIExtensionComponentTest003
 * @tc.desc: Test pattern OnTerminated
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest003, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);
    /**
     * @tc.steps: step2. Get pattern
     */
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    /**
     * @tc.steps: step3. Test not compatible oldVersion and OnTerminated
     */
    auto onTerminatedFuntion =
        [](int32_t code, const RefPtr<WantWrap>& wantWrap) { EXPECT_EQ(code, CODE); };
    pattern->SetOnTerminatedCallback(onTerminatedFuntion);
    pattern->FireOnTerminatedCallback(CODE, nullptr);
    EXPECT_FALSE(pattern->IsCompatibleOldVersion());
    /**
     * @tc.steps: step3. Test compatible oldVersion
     */
    pattern->SetOnTerminatedCallback(nullptr);
    pattern->FireOnTerminatedCallback(CODE, nullptr);
    EXPECT_TRUE(pattern->IsCompatibleOldVersion());
    /**
     * @tc.steps: step4. Test onError
     */
    auto onError =
        [](int32_t code, const std::string& name, const std::string& message) {
            EXPECT_EQ(code, CODE);
            EXPECT_EQ(name, NAME);
            EXPECT_EQ(message, MSG);
        };
    pattern->SetOnErrorCallback(std::move(onError));
    pattern->FireOnErrorCallback(CODE, NAME, MSG);
    auto onError2 =
        [](int32_t code, const std::string& name, const std::string& message) {
            EXPECT_EQ(code, 0);
            EXPECT_EQ(name, "extension_node_transparent");
            EXPECT_EQ(message, MSG);
        };
    pattern->SetOnErrorCallback(std::move(onError2));
    pattern->onReleaseCallback_ = nullptr;
    pattern->curPlaceholderType_ = PlaceholderType::UNDEFINED;
    pattern->lastError_.code = 0;
    pattern->FireOnErrorCallback(0, "extension_node_transparent", MSG);
#endif
}

/**
 * @tc.name: UIExtensionComponentTest004
 * @tc.desc: Test UIExtensionAccessibilityChildTreeCallback
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest004, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct an UIExtensionAccessibilityChildTreeCallback
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pattern->GetAccessibilitySessionAdapter(), nullptr);
    ASSERT_NE(pattern->CreateLayoutAlgorithm(), nullptr);
    ASSERT_FALSE(pattern->IsModalUec());
    pattern->usage_ = UIExtensionUsage::MODAL;
    ASSERT_TRUE(pattern->IsModalUec());
    ASSERT_FALSE(pattern->IsForeground());
    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::FOREGROUND;
    ASSERT_TRUE(pattern->IsForeground());
    UIExtensionAccessibilityChildTreeCallback callback = UIExtensionAccessibilityChildTreeCallback(pattern, 1);
    ASSERT_FALSE(callback.isReg_);

    /**
     * @tc.steps: step2. Test OnRegister
     */
    ASSERT_TRUE(callback.OnRegister(1, 1));
    ASSERT_TRUE(callback.isReg_);
    ASSERT_TRUE(callback.OnRegister(1, 1));
    auto weakPtr = WeakPtr<UIExtensionPattern>(nullptr);
    UIExtensionAccessibilityChildTreeCallback callbackNull = UIExtensionAccessibilityChildTreeCallback(weakPtr, 1);
    ASSERT_FALSE(callbackNull.OnRegister(1, 1));

    /**
     * @tc.steps: step3. Test OnDeregister
     */
    ASSERT_FALSE(callbackNull.OnDeregister());
    ASSERT_TRUE(callback.OnDeregister());
    ASSERT_FALSE(callbackNull.isReg_);
    ASSERT_TRUE(callback.OnDeregister());

    /**
     * @tc.steps: step4. Test OnSetChildTree
     */
    ASSERT_FALSE(callbackNull.OnSetChildTree(1, 1));
    ASSERT_TRUE(callback.OnSetChildTree(1, 1));

    /**
     * @tc.steps: step5. Test OnDumpChildInfo
     */
    std::vector<std::string> params;
    std::vector<std::string> info;
    ASSERT_FALSE(callbackNull.OnDumpChildInfo(params, info));
    ASSERT_TRUE(callback.OnDumpChildInfo(params, info));

    /**
     * @tc.steps: step6. Test OnClearRegisterFlag
     */
    callbackNull.OnClearRegisterFlag();
    callback.OnClearRegisterFlag();
    ASSERT_FALSE(callback.isReg_);
#endif
}

/**
 * @tc.name: UIExtensionComponentTest005
 * @tc.desc: Test pattern Test DumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest005, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->AttachToFrameNode(uiExtNode);
    auto sessionWrapper = AceType::DynamicCast<SessionWrapperImpl>(pattern->sessionWrapper_);
    ASSERT_NE(sessionWrapper, nullptr);

    /**
     * @tc.steps: step2. Test DumpInfo
     */
    pattern->platformEventProxy_ = nullptr;
    pattern->DumpInfo();

    pattern->platformEventProxy_ = AceType::MakeRefPtr<PlatformEventProxy>();
    ASSERT_NE(pattern->platformEventProxy_, nullptr);
    pattern->DumpInfo();

    std::string testJson = "";
    std::unique_ptr<JsonValue> testValue = JsonUtil::ParseJsonString(testJson);
    pattern->DumpInfo(testValue);

    /**
     * @tc.steps: step3. Test WrapExtensionAbilityId
     */
    ASSERT_EQ(pattern->WrapExtensionAbilityId(0, 0), 0);

    /**
     * @tc.steps: step4. Test SetWantWrap
     */
    RefPtr<WantWrap> wantOhos = AceType::MakeRefPtr<WantWrapOhos>("123", "123");
    pattern->SetWantWrap(wantOhos);
    ASSERT_NE(pattern->GetWantWrap(), nullptr);

    /**
     * @tc.steps: step5. Test DispatchOriginAvoidArea
     */
    Rosen::AvoidArea avoidArea;
    pattern->DispatchOriginAvoidArea(avoidArea, 1, WindowSizeChangeReason::UNDEFINED);
    pattern->OnColorConfigurationUpdate();
    pattern->OnLanguageConfigurationUpdate();
#endif
}

/**
 * @tc.name: UIExtensionComponentDumpInfoPersistentId001
 * @tc.desc: Test pattern DumpInfo and DumpInfo with json output the persistentId of the session
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentDumpInfoPersistentId001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    ASSERT_NE(pattern->sessionWrapper_, nullptr);
    const std::string sessionId = std::to_string(pattern->sessionWrapper_->GetSessionId());

    /**
     * @tc.steps: step2. test DumpInfo
     */
    DumpLog::GetInstance().description_.clear();
    pattern->DumpInfo();
    bool hasPersistentId = false;
    for (const auto& desc : DumpLog::GetInstance().description_) {
        if (desc == "persistentId: " + sessionId + "\n") {
            hasPersistentId = true;
        }
    }
    EXPECT_TRUE(hasPersistentId);

    /**
     * @tc.steps: step3. test DumpInfo with one param
     */
    std::unique_ptr<JsonValue> json = JsonUtil::Create();
    ASSERT_NE(json, nullptr);
    pattern->DumpInfo(json);
    EXPECT_EQ(json->GetString("persistentId: "), sessionId);
#endif
}

/**
 * @tc.name: EmbeddedComponentDumpInfoPersistentId001
 * @tc.desc: Test EmbeddedComponent pattern DumpInfo and DumpInfo with json output the persistentId of the session
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, EmbeddedComponentDumpInfoPersistentId001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct an EmbeddedComponent Node
     */
    UIExtensionModelNG model;
    auto wantWrap = AceType::MakeRefPtr<WantWrapOhos>("123", "123");
    NG::EmbeddedUIExtensionConfig config;
    config.wantWrap = wantWrap;
    config.sessionType = SessionType::EMBEDDED_UI_EXTENSION;
    model.Create(config);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::EMBEDDED_COMPONENT_ETS_TAG);
    auto pattern = frameNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_EQ(pattern->sessionType_, SessionType::EMBEDDED_UI_EXTENSION);
    pattern->Initialize();
    ASSERT_NE(pattern->sessionWrapper_, nullptr);
    const std::string sessionId = std::to_string(pattern->sessionWrapper_->GetSessionId());

    /**
     * @tc.steps: step2. test DumpInfo
     */
    DumpLog::GetInstance().description_.clear();
    pattern->DumpInfo();
    bool hasPersistentId = false;
    for (const auto& desc : DumpLog::GetInstance().description_) {
        if (desc == "persistentId: " + sessionId + "\n") {
            hasPersistentId = true;
        }
    }
    EXPECT_TRUE(hasPersistentId);

    /**
     * @tc.steps: step3. test DumpInfo with one param
     */
    std::unique_ptr<JsonValue> json = JsonUtil::Create();
    ASSERT_NE(json, nullptr);
    pattern->DumpInfo(json);
    EXPECT_EQ(json->GetString("persistentId: "), sessionId);
#endif
}

/**
 * @tc.name: UIExtensionComponentTest006
 * @tc.desc: Test pattern Test UpdateWant
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest006, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);

    /**
     * @tc.steps: step2. prepare the param
     */
    OHOS::AAFwk::Want want;
    want.SetElementName("123", "456", "");

    RefPtr<WantWrap> wantWrap = AceType::MakeRefPtr<WantWrapOhos>("123", "123");
    auto wantWrapOhos = AceType::DynamicCast<WantWrapOhos>(wantWrap);
    auto want2 = wantWrapOhos->GetWant();

    pattern->instanceId_ = 1;
    ASSERT_FALSE(pattern->CheckConstraint());
    ASSERT_NE(pattern->sessionWrapper_, nullptr);

    /**
     * @tc.steps: step3. test UpdateWant
     */
    pattern->UpdateWant(want);
    pattern->instanceId_ = 2;
    ASSERT_TRUE(pattern->CheckConstraint());

    ASSERT_TRUE(pattern->sessionWrapper_->IsSessionValid());
    ASSERT_TRUE(pattern->sessionWrapper_->GetWant()->IsEquals(want2));
    pattern->UpdateWant(want);
    ASSERT_FALSE(pattern->sessionWrapper_->GetWant()->IsEquals(want));
    pattern->UpdateWant(want2);

    InValidSession(pattern);
    ASSERT_FALSE(pattern->sessionWrapper_->IsSessionValid());

    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::BACKGROUND;
    pattern->UpdateWant(want);
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::BACKGROUND);

    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->UpdateWant(want);
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::FOREGROUND);

    pattern->instanceId_ = 6;
    pattern->UpdateWant(want);

    pattern->sessionType_ = SessionType::EMBEDDED_UI_EXTENSION;
    pattern->hasMountToParent_ = true;
    pattern->UpdateWant(want);

    pattern->sessionType_ = SessionType::EMBEDDED_UI_EXTENSION;
    pattern->hasMountToParent_ = false;
    pattern->UpdateWant(want);
#endif
}

/**
 * @tc.name: UIExtensionComponentTest007
 * @tc.desc: Test pattern Test AfterMountToParent
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest007, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->AttachToFrameNode(uiExtNode);
    ASSERT_NE(pattern->sessionWrapper_, nullptr);

    std::vector<std::string> params;
    std::vector<std::string> info;
    pattern->OnAccessibilityDumpChildInfo(params, info);

    ASSERT_FALSE(pattern->needReNotifyForeground_);
    pattern->AfterMountToParent();

    DirtySwapConfig config;
    pattern->OnSyncGeometryNode(config);
    pattern->needReDispatchDisplayArea_ = true;
    pattern->ReDispatchDisplayArea();
    ASSERT_FALSE(pattern->needReDispatchDisplayArea_);
    pattern->ReDispatchDisplayArea();

    pattern->needReNotifyForeground_= true;
    pattern->AfterMountToParent();

    pattern->needReNotifyForeground_= true;
    pattern->OnSyncGeometryNode(config);

    /**
     * @tc.steps: step2. test OnMountToParentDone
     */
    ASSERT_FALSE(pattern->needReNotifyForeground_);
    pattern->OnMountToParentDone();
    ASSERT_FALSE(pattern->needReNotifyForeground_);
    pattern->OnMountToParentDone();

    /**
     * @tc.steps: step3. test HandleVisibleAreaChange
     */
    pattern->curVisible_ = true;
    pattern->HandleVisibleAreaChange(true, SHOW_FULL);
    pattern->HandleVisibleAreaChange(true, SHOW_START);
    pattern->HandleVisibleAreaChange(false, SHOW_FULL);
    pattern->HandleVisibleAreaChange(false, SHOW_START);

    /**
     * @tc.steps: step4. test DispatchPointerEvent
     */
    std::shared_ptr<MMI::PointerEvent> pointerEvent = nullptr;
    pattern->DispatchPointerEvent(pointerEvent);

    pointerEvent = std::make_shared<MMI::PointerEvent>(1);
    ASSERT_NE(pattern->sessionWrapper_, nullptr);
    pattern->DispatchPointerEvent(pointerEvent);

    pattern->sessionWrapper_ = nullptr;
    pattern->DispatchPointerEvent(pointerEvent);
#endif
}

/**
 * @tc.name: UIExtensionComponentTest008
 * @tc.desc: Test pattern Test GetSizeChangeReason, DumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest008, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->AttachToFrameNode(uiExtNode);
    ASSERT_NE(pattern->sessionWrapper_, nullptr);

    /**
     * @tc.steps: step2. test GetSizeChangeReason
     */
    pattern->isFoldStatusChanged_ = false;
    pattern->isRotateStatusChanged_ = true;
    ASSERT_EQ(pattern->GetSizeChangeReason(), PlaceholderType::ROTATION);
    pattern->isRotateStatusChanged_ = false;
    ASSERT_EQ(pattern->GetSizeChangeReason(), PlaceholderType::UNDEFINED);
    pattern->isFoldStatusChanged_ = true;
    ASSERT_EQ(pattern->GetSizeChangeReason(), PlaceholderType::FOLD_TO_EXPAND);

    pattern->OnWindowSizeChanged(0, 0, OHOS::Ace::WindowSizeChangeReason::UNDEFINED);
    pattern->OnWindowSizeChanged(0, 0, WindowSizeChangeReason::ROTATION);

    /**
     * @tc.steps: step3. test DumpInfo
     */
    std::string testJson = "[0, 1, 2, 3, 4, 5, 6, 7, 8, 9]";
    std::unique_ptr<JsonValue> arrayValue = JsonUtil::ParseJsonString(testJson);
    pattern->instanceId_ = 2;
    pattern->DumpInfo();
    pattern->DumpInfo(arrayValue);
    pattern->instanceId_ = 1;
    pattern->DumpInfo();
    pattern->DumpInfo(arrayValue);
    pattern->instanceId_ = 4;
    pattern->DumpInfo();
    pattern->DumpInfo(arrayValue);
    pattern->instanceId_ = 3;
    pattern->DumpInfo();
    pattern->DumpInfo(arrayValue);
#endif
}

/**
 * @tc.name: UIExtensionComponentTest009
 * @tc.desc: Test pattern Test UpdateWant
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest009, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    ASSERT_NE(pattern->sessionWrapper_, nullptr);

    /**
     * @tc.steps: step2. prepare the param
     */
    OHOS::AAFwk::Want want;
    want.SetElementName("123", "456", "");

    /**
     * @tc.steps: step3. test UpdateWant
     */
    ASSERT_TRUE(pattern->CheckConstraint());
    InValidSession(pattern);
    ASSERT_FALSE(pattern->sessionWrapper_->IsSessionValid());

    pattern->state_ = OHOS::Ace::NG::UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->instanceId_ = 6;
    pattern->sessionType_ = SessionType::UI_EXTENSION_ABILITY;
    pattern->isModal_ = true;
    pattern->hasMountToParent_ = true;
    pattern->UpdateWant(want);

    pattern->sessionType_ = SessionType::UI_EXTENSION_ABILITY;
    pattern->isModal_ = false;
    pattern->hasMountToParent_ = true;
    pattern->UpdateWant(want);

    pattern->sessionType_ = SessionType::UI_EXTENSION_ABILITY;
    pattern->isModal_ = true;
    pattern->hasMountToParent_ = false;
    pattern->UpdateWant(want);

    pattern->instanceId_ = -2;
    pattern->UpdateWant(want);
#endif
}

/**
 * @tc.name: SecurityUIExtensionComponentNgTest001
 * @tc.desc: Test the method of GetUiExtensionType in UIExtensionModelNG and SecurityUIExtensionPattern
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, SecurityUIExtensionComponentNgTest001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a SecurityUIExtensionComponent Node
     */
    UIExtensionModelNG uecNG;
    UIExtensionConfig config;
    OHOS::AAFwk::Want want;
    want.SetElementName("com.example", "testuea");
    want.SetParam("ability.want.params.uiExtensionType", std::string("sys/CommonUI"));
    config.sessionType = NG::SessionType::SECURITY_UI_EXTENSION_ABILITY;
    auto placeholderId = ElementRegister::GetInstance()->MakeUniqueId();
    auto placeholderNode =
        FrameNode::GetOrCreateFrameNode("placeholder", placeholderId, []() { return AceType::MakeRefPtr<Pattern>(); });
    config.placeholderNode = placeholderNode;
    config.wantWrap = AceType::MakeRefPtr<WantWrapOhos>(want);
    config.sessionType = NG::SessionType::SECURITY_UI_EXTENSION_ABILITY;
    uecNG.Create(config);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    /**
     * @tc.steps: step2. Expected SecurityUIExtension Node create success
     */
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);
    /**
     * @tc.steps: step3. Expect UiExtensionType to get successfully under different SessionType
     */
    EXPECT_EQ(uecNG.GetUiExtensionType(SessionType::SECURITY_UI_EXTENSION_ABILITY), "sys/CommonUI");
    EXPECT_EQ(uecNG.GetUiExtensionType(SessionType::EMBEDDED_UI_EXTENSION), "");
#endif
}

/**
 * @tc.name: UIExtensionComponentNgTest
 * @tc.desc: Test the method of pattern CheckConstraint
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, SecurityUIExtensionComponentNgTest002, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a SecurityUIExtensionComponent Node
     */
    UIExtensionModelNG uecNG;
    UIExtensionConfig config;
    OHOS::AAFwk::Want want;
    want.SetElementName("com.example", "testuea");
    want.SetParam("ability.want.params.uiExtensionType", std::string("sysPicker/PhotoPicker"));
    config.sessionType = NG::SessionType::SECURITY_UI_EXTENSION_ABILITY;
    auto placeholderId = ElementRegister::GetInstance()->MakeUniqueId();
    auto placeholderNode =
        FrameNode::GetOrCreateFrameNode("placeholder", placeholderId, []() { return AceType::MakeRefPtr<Pattern>(); });
    config.placeholderNode = placeholderNode;
    config.wantWrap = AceType::MakeRefPtr<WantWrapOhos>(want);
    config.sessionType = NG::SessionType::SECURITY_UI_EXTENSION_ABILITY;
    uecNG.Create(config);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    /**
     * @tc.steps: step2. Expected CheckConstraint false under container type in SECURITY_UI_EXTENSION
     */
    auto pattern = frameNode->GetPattern<SecurityUIExtensionPattern>();
    pattern->instanceId_ = 1;
    EXPECT_EQ(pattern->CheckConstraint(), false);
    /**
     * @tc.steps: step3. Expected CheckConstraint true under container type not in SECURITY_UI_EXTENSION and
     * IsUIExtensionWindow is false
     */
    pattern->instanceId_ = 2;
    EXPECT_EQ(pattern->CheckConstraint(), true);
    /**
     * @tc.steps: step4. Expected CheckConstraint false under PREVIEW
     */
    #ifdef PREVIEW
    EXPECT_EQ(pattern->CheckConstraint(), false);
    #endif
    /**
     * @tc.steps: step5. Expected CheckConstraint false IsUIExtensionWindow is true
     */
    pattern->instanceId_ = 4;
    EXPECT_EQ(pattern->CheckConstraint(), false);
#endif
}

/**
 * @tc.name: UIExtensionComponentTest010
 * @tc.desc: Test pattern Test OnExtensionEvent, OnUeaAccessibilityEventAsync, OnExtensionDetachToDisplay
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest010, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    const int32_t IGNORE_POSITION_TRANSITION_SWITCH = -990;
    auto context = NG::PipelineContext::GetCurrentContext();
    context->instanceId_ = IGNORE_POSITION_TRANSITION_SWITCH;
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test OnExtensionEvent
     */
    UIExtCallbackEventId eventId = UIExtCallbackEventId::ON_AREA_CHANGED;
    pattern->OnExtensionEvent(eventId);
    eventId = UIExtCallbackEventId::ON_UEA_ACCESSIBILITY_READY;
    pattern->OnExtensionEvent(eventId);

    /**
     * @tc.steps: step3. test OnUeaAccessibilityEventAsync
     */
    pattern->AttachToFrameNode(uiExtensionNode);
    ASSERT_NE(pattern->sessionWrapper_, nullptr);
    ASSERT_EQ(pattern->accessibilityChildTreeCallback_, nullptr);
    pattern->OnUeaAccessibilityEventAsync();

    pattern->accessibilityChildTreeCallback_ =
        std::make_shared<UIExtensionAccessibilityChildTreeCallback>(pattern, 1);
    ASSERT_NE(pattern->accessibilityChildTreeCallback_, nullptr);

    auto frameNode = pattern->frameNode_.Upgrade();
    auto accessibilityProperty = frameNode->GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);
    ASSERT_EQ(accessibilityProperty->GetChildTreeId(), -1);
    pattern->OnUeaAccessibilityEventAsync();

    pattern->InitializeAccessibility();
    pattern->OnSetAccessibilityChildTree(1, 1);
    pattern->OnAccessibilityChildTreeRegister(1, 1, 1);
    pattern->OnAccessibilityChildTreeDeregister();
    EXPECT_EQ(accessibilityProperty->GetChildTreeId(), 1);
    pattern->OnUeaAccessibilityEventAsync();

    pattern->frameNode_ = nullptr;
    ASSERT_EQ(pattern->frameNode_.Upgrade(), nullptr);
    pattern->OnUeaAccessibilityEventAsync();

    /**
     * @tc.steps: step4. test OnExtensionDetachToDisplay
     */
    pattern->contentNode_ = FrameNode::CreateFrameNode(V2::UI_EXTENSION_SURFACE_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<UIExtensionPattern>());
    ASSERT_NE(pattern->contentNode_, nullptr);
    pattern->OnExtensionDetachToDisplay();

    pattern->contentNode_ = nullptr;
    pattern->OnExtensionDetachToDisplay();
    SUCCEED();
#endif
}

/**
 * @tc.name: UIExtensionComponentTest011
 * @tc.desc: Test pattern Test DumpOthers
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test DumpOthers
     */
    pattern->AttachToFrameNode(uiExtNode);
    auto sessionWrapper = AceType::DynamicCast<SessionWrapperImpl>(pattern->sessionWrapper_);
    ASSERT_NE(sessionWrapper, nullptr);
    pattern->DumpOthers();

    pattern->instanceId_ = 2;
    pattern->DumpOthers();
}

/**
 * @tc.name: UIExtensionComponentTest012
 * @tc.desc: Test pattern Test GetUiExtensionId/GetInstanceId
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AttachToFrameNode(uiExtNode);
    ValidSession(pattern);

    /**
     * @tc.steps: step2. test GetUiExtensionId
     */
    auto uiExtensionId = pattern->uiExtensionId_;
    ASSERT_EQ(pattern->GetUiExtensionId(), uiExtensionId);

     /**
     * @tc.steps: step2. test GetInstanceId
     */
    auto instanceId = pattern->instanceId_;
    ASSERT_EQ(pattern->GetInstanceId(), instanceId);
}

/**
 * @tc.name: UIExtensionComponentTest013
 * @tc.desc: Test pattern Test OnDisconnect/NotifySizeChangeReason/RegisterVisibleAreaChange
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test OnDisconnect
     */
    pattern->OnDisconnect(true);

    /**
     * @tc.steps: step3. test NotifySizeChangeReason
     */
    std::shared_ptr<Rosen::RSTransaction> rsTransaction;
    pattern->NotifySizeChangeReason(WindowSizeChangeReason::RESIZE, rsTransaction);

    /**
     * @tc.steps: step4. test RegisterVisibleAreaChange
     */
    pattern->RegisterVisibleAreaChange();
    SUCCEED();
}

/**
 * @tc.name: UIExtensionComponentTestNotifyWindowMode
 * @tc.desc: Test pattern SetIsWindowModeFollowHost/GetIsWindowModeFollowHost function
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTestNotifyWindowMode, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(
        UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId, []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);

    /**
     * @tc.steps: step2. default false
     */
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_FALSE(pattern->GetIsWindowModeFollowHost());

    /**
     * @tc.steps: step3. SetIsWindowModeFollowHost false
     */
    pattern->SetIsWindowModeFollowHost(false);
    EXPECT_FALSE(pattern->GetIsWindowModeFollowHost());

    /**
     * @tc.steps: step4. SetIsWindowModeFollowHost true
     */
    pattern->SetIsWindowModeFollowHost(true);
    EXPECT_TRUE(pattern->GetIsWindowModeFollowHost());
}


/**
 * @tc.name: UIExtensionComponentTest014
 * @tc.desc: Test pattern OnAttachToMainTree OnDetachFromMainTree
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest014, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. test OnAttachToMainTree
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnAttachToMainTree();

    /**
     * @tc.steps: step2. test OnDetachFromMainTree
     */
    pattern->OnDetachFromMainTree();
    SUCCEED();
#endif
}

/**
 * @tc.name: UIExtensionComponentTest015
 * @tc.desc: Test pattern OnAttachContext
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest015, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. Create UIExtensionPattern and set initial instanceId.
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    int oldInstanceId = 123;
    pattern->instanceId_ = oldInstanceId;

    /**
     * @tc.steps: step2. Call OnAttachContext with nullptr context.
     */
    pattern->OnAttachContext(nullptr);

    /**
     * @tc.expected: instanceId_ remains unchanged.
     */
    EXPECT_EQ(pattern->instanceId_, oldInstanceId);
#endif
}

/**
 * @tc.name: UIExtensionComponentTest016
 * @tc.desc: Test pattern RegisterPipelineEvent/UnRegisterPipelineEvent
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentTest016, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. get UIExtensionPattern.
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnAttachToMainTree();

    /**
     * @tc.steps: step2. test RegisterPipelineEvent.
     */
    int32_t instanceId = 1;
    pattern->RegisterPipelineEvent(instanceId);
    EXPECT_NE(pattern->surfacePositionCallBackId_, 0);

    /**
     * @tc.steps: step3. test UnRegisterPipelineEvent.
     */
    pattern->UnRegisterPipelineEvent(instanceId);
    SUCCEED();
#endif
}

/**
 * @tc.name: FireOnTerminatedCallbackTest
 * @tc.desc: Test FireOnTerminated Callback
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, FireOnTerminatedCallbackTestNg, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get UIExtensionPattern.
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnAttachToMainTree();
    ValidSessionWrapper(pattern);
    ValidSession(pattern);
    /**
     * @tc.steps: step2. set onTerminatedFuntionQE.
     */
    auto onTerminatedFuntionEQ =
        [](int32_t code, const RefPtr<WantWrap>& wantWrap) { EXPECT_EQ(code, CODE); };
    pattern->SetOnTerminatedCallback(onTerminatedFuntionEQ);

    pattern->sessionType_ = SessionType::INVALID_TYPE;
    pattern->FireOnTerminatedCallback(CODE, nullptr);
    pattern->sessionType_ = SessionType::UI_EXTENSION_ABILITY;
    pattern->FireOnTerminatedCallback(CODE, nullptr);
    pattern->usage_ = UIExtensionUsage::MODAL;
    pattern->FireOnTerminatedCallback(CODE, nullptr);
    pattern->usage_ = UIExtensionUsage::EMBEDDED;
    /**
     * @tc.steps: step3. fire onTerminatedFuntion.
     */
    pattern->FireOnTerminatedCallback(CODE, nullptr);
    auto onTerminatedFuntion =
        [](int32_t code, const RefPtr<WantWrap>& wantWrap) {};
    /**
     * @tc.steps: step4. set onTerminatedFuntion.
     */
    pattern->SetOnTerminatedCallback(onTerminatedFuntion);
    InValidSession(pattern);
    /**
     * @tc.steps: step5. fire onTerminatedFuntion when InValidSession.
     */
    pattern->FireOnTerminatedCallback(CODE, nullptr);
    InValidSessionWrapper(pattern);
    /**
     * @tc.steps: step6. fire onTerminatedFuntion when InValidSessionWrapper.
     */
    pattern->FireOnTerminatedCallback(CODE, nullptr);
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::DESTRUCTION);
}

/**
 * @tc.name: FireOnResultCallbackTestNg
 * @tc.desc: Test FireOnResult Callback
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, FireOnResultCallbackTestNg, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get UIExtensionPattern.
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnAttachToMainTree();
    ValidSessionWrapper(pattern);
    ValidSession(pattern);
    OHOS::AAFwk::Want myWant;
    /**
     * @tc.steps: step2. set onResultFuntionQE.
     */
    auto onResultFuntionEQ =
        [](int32_t code, const AAFwk::Want& want) { EXPECT_EQ(code, CODE); };
    pattern->SetOnResultCallback(onResultFuntionEQ);
    /**
     * @tc.steps: step3. fire onResultFuntion.
     */
    pattern->FireOnResultCallback(CODE, myWant);
    auto onResultFuntion =
        [](int32_t code, const AAFwk::Want& want) {};
    /**
     * @tc.steps: step4. set onResultFuntion.
     */
    pattern->SetOnResultCallback(onResultFuntion);
    InValidSession(pattern);
    /**
     * @tc.steps: step5. fire onResultFuntion when InValidSession.
     */
    pattern->FireOnResultCallback(CODE, myWant);
    InValidSessionWrapper(pattern);
    /**
     * @tc.steps: step6. fire onResultFuntion when InValidSessionWrapper.
     */
    pattern->FireOnResultCallback(CODE, myWant);
    EXPECT_EQ(pattern->state_, OHOS::Ace::NG::UIExtensionPattern::AbilityState::DESTRUCTION);
}

/**
 * @tc.name: UIExtensionComponentOnDrawReadyTestNg
 * @tc.desc: Test pattern OnDrawReady
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentOnDrawReadyTestNg, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. get UIExtensionPattern.
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnAttachToMainTree();
    ValidSessionWrapper(pattern);
    ValidSession(pattern);
    /**
     * @tc.steps: step2. set placeholder.
     */
    SetPlaceholder(pattern);
    /**
     * @tc.steps: step3. test UnRegisterPipelineEvent.
     */
    pattern->MountPlaceholderNode(PlaceholderType::INITIAL);
    EXPECT_TRUE(pattern->IsShowPlaceholder());
    EXPECT_EQ(pattern->curPlaceholderType_, PlaceholderType::INITIAL);
    /**
     * @tc.steps: step4. fire OnConnect.
     */
    pattern->OnConnect();
    EXPECT_TRUE(pattern->IsShowPlaceholder());
    EXPECT_EQ(pattern->curPlaceholderType_, PlaceholderType::INITIAL);
    /**
     * @tc.steps: step4. fire OnDrawReadyCallback.
     */
    pattern->FireOnDrawReadyCallback();
    EXPECT_FALSE(pattern->IsShowPlaceholder());
    EXPECT_EQ(pattern->curPlaceholderType_, PlaceholderType::NONE);
#endif
}

/**
 * @tc.name: UpdateViewportConfigFromContext Test
 * @tc.desc: Test UIExtension UpdateViewportConfigFromContext
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionUpdateViewportConfigFromContextTest, TestSize.Level1)
{
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    SessionViewportConfig sessionViewportConfig;
    pattern->SetSessionViewportConfig(sessionViewportConfig);
    pattern->UpdateSessionViewportConfigFromContext();
    pattern->UpdateSessionViewportConfigFromContext();
    EXPECT_EQ(pattern->sessionViewportConfig_.density_, sessionViewportConfig.density_);
}

class ViewportRecordingSessionWrapper : public SessionWrapperImpl {
public:
    ViewportRecordingSessionWrapper(const WeakPtr<UIExtensionPattern>& hostPattern, int32_t instanceId)
        : SessionWrapperImpl(hostPattern, instanceId, true, SessionType::UI_EXTENSION_ABILITY)
    {
    }
    ~ViewportRecordingSessionWrapper() override = default;

    bool IsSessionValid() override
    {
        return isSessionValid_;
    }

    void UpdateSessionViewportConfig() override
    {
        updateViewportConfigCount_++;
    }

    int32_t updateViewportConfigCount_ = 0;
    bool isSessionValid_ = true;
};

/**
 * @tc.name: UIExtensionManagerUpdateSessionViewportConfigTest001
 * @tc.desc: Test UpdateSessionViewportConfig skips dispatch when the viewport config is unchanged
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionManagerUpdateSessionViewportConfigTest001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto wrapper = AceType::MakeRefPtr<ViewportRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = wrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    auto manager = AceType::MakeRefPtr<UIExtensionManager>();
    WeakPtr<UIExtensionPattern> weakPattern = pattern;
    manager->AddAliveUIExtension(1, weakPattern);

    /**
     * @tc.steps: step1. viewport update with a changed density
     * @tc.expected: the config is stored and the session wrapper is notified once
     */
    ViewportConfig config;
    config.SetDensity(2.0f);
    manager->UpdateSessionViewportConfig(config);
    EXPECT_EQ(pattern->sessionViewportConfig_.density_, 2.0f);
    EXPECT_EQ(wrapper->updateViewportConfigCount_, 1);
    EXPECT_FALSE(pattern->viewportConfigChanged_);

    /**
     * @tc.steps: step2. viewport update with the same values again
     * @tc.expected: nothing is re-stored, the wrapper is not notified and the pending flag is untouched
     */
    ViewportConfig unchangedConfig;
    unchangedConfig.SetDensity(2.0f);
    manager->UpdateSessionViewportConfig(unchangedConfig);
    EXPECT_EQ(pattern->sessionViewportConfig_.density_, 2.0f);
    EXPECT_EQ(wrapper->updateViewportConfigCount_, 1);
    EXPECT_FALSE(pattern->viewportConfigChanged_);
}

/**
 * @tc.name: UIExtensionManagerUpdateSessionViewportConfigTest002
 * @tc.desc: Test UpdateSessionViewportConfig stores the current effective dpi follow strategy on dispatch
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionManagerUpdateSessionViewportConfigTest002, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto wrapper = AceType::MakeRefPtr<ViewportRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = wrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    auto manager = AceType::MakeRefPtr<UIExtensionManager>();
    WeakPtr<UIExtensionPattern> weakPattern = pattern;
    manager->AddAliveUIExtension(1, weakPattern);

    /**
     * @tc.steps: step1. developer strategy not set, host strategy FOLLOW_HOST_DPI_ALL (whitelist)
     * @tc.expected: the stored config carries the inherited host strategy
     */
    pipeline->SetUIExtensionDensityFollowHost(DpiFollowStrategy::FOLLOW_HOST_DPI_ALL);
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false);
    ViewportConfig config;
    config.SetDensity(2.0f);
    manager->UpdateSessionViewportConfig(config);
    EXPECT_EQ(pattern->sessionViewportConfig_.dpiFollowStrategy_, DpiFollowStrategy::FOLLOW_HOST_DPI_ALL);
    EXPECT_EQ(wrapper->updateViewportConfigCount_, 1);

    /**
     * @tc.steps: step2. density changes again while the developer overrides the strategy
     * @tc.expected: the stored strategy is re-resolved and follows the developer configuration
     */
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_HOST_DPI);
    ViewportConfig changedConfig;
    changedConfig.SetDensity(3.0f);
    manager->UpdateSessionViewportConfig(changedConfig);
    EXPECT_EQ(pattern->sessionViewportConfig_.dpiFollowStrategy_, DpiFollowStrategy::FOLLOW_HOST_DPI);
    EXPECT_EQ(wrapper->updateViewportConfigCount_, 2);
}

/**
 * @tc.name: UIExtensionManagerUpdateSessionViewportConfigTest003
 * @tc.desc: Test UpdateSessionViewportConfig defers dispatch for a background component
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionManagerUpdateSessionViewportConfigTest003, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto wrapper = AceType::MakeRefPtr<ViewportRecordingSessionWrapper>(pattern, pattern->instanceId_);
    pattern->sessionWrapper_ = wrapper;
    pattern->state_ = UIExtensionPattern::AbilityState::BACKGROUND;
    auto manager = AceType::MakeRefPtr<UIExtensionManager>();
    WeakPtr<UIExtensionPattern> weakPattern = pattern;
    manager->AddAliveUIExtension(1, weakPattern);

    /**
     * @tc.steps: step1. viewport update with a changed density while the component is background
     * @tc.expected: the config is stored, the wrapper is not notified and the pending flag is set
     */
    ViewportConfig config;
    config.SetDensity(2.0f);
    manager->UpdateSessionViewportConfig(config);
    EXPECT_EQ(pattern->sessionViewportConfig_.density_, 2.0f);
    EXPECT_EQ(wrapper->updateViewportConfigCount_, 0);
    EXPECT_TRUE(pattern->viewportConfigChanged_);
}

/**
 * @tc.name: ModalUIExtensionTestNg
 * @tc.desc: Test Modal UIExtension
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, ModalUIExtensionTestNgTestNg, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get UIExtensionPattern.
     */
    UIExtensionModelNG uecNG;
    /**
     * @tc.steps: step2. test Create with return FrameNode
     */
    OHOS::AAFwk::Want want;
    want.SetElementName("com.example", "testuea");
    want.SetParam("ability.want.params.uiExtensionType", std::string("sys/CommonUI"));
    ModalUIExtensionCallbacks callbacks;
    InnerModalUIExtensionConfig innerConfig;
    auto node1 = uecNG.Create(want, callbacks, innerConfig);
    ASSERT_NE(node1, nullptr);
    auto pattern1 = node1->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern1, nullptr);
    pattern1->OnAttachToMainTree();
    ValidSessionWrapper(pattern1);
    ValidSession(pattern1);
    ASSERT_NE(pattern1->sessionWrapper_, nullptr);
    pattern1->usage_ = UIExtensionUsage::MODAL;
    auto focusHub1 = node1->GetFocusHub();
    ASSERT_NE(focusHub1, nullptr);
    pattern1->OnConnect();
    innerConfig.isModalRequestFocus = false;
    auto node2 = uecNG.Create(want, callbacks, innerConfig);
    ASSERT_NE(node2, nullptr);
    auto pattern2 = node2->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern2, nullptr);
    pattern2->OnAttachToMainTree();
    ValidSessionWrapper(pattern2);
    ValidSession(pattern2);
    ASSERT_NE(pattern2->sessionWrapper_, nullptr);
    pattern1->usage_ = UIExtensionUsage::MODAL;
    pattern2->OnConnect();
    EXPECT_EQ(pattern2->isModalRequestFocus_, false);
}

/**
 * @tc.name: OnAttachToMainTree Test
 * @tc.desc: Test UIExtension OnAttachToMainTree
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, OnAttachToMainTreeTest, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get UIExtensionPattern.
     */
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    uiExtNode->isMoving_ = true;
    pattern->OnAttachToMainTree();
    uiExtNode->isMoving_ = false;
    pattern->OnAttachToMainTree();
    pattern->needReNotifyForeground_ = false;
    pattern->OnAttachToMainTree();
    EXPECT_EQ(pattern->needReNotifyForeground_, false);
    pattern->needReNotifyForeground_ = true;
    pattern->OnAttachToMainTree();
    EXPECT_EQ(pattern->needReNotifyForeground_, true);
}

/**
 * @tc.name: Visible Test
 * @tc.desc: Test UIExtension Visible
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternVisibleTest, TestSize.Level1)
{
    auto uiExtNode = CreateUecNode();
    ASSERT_NE(uiExtNode, nullptr);
    auto pattern = uiExtNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->isVisible_, true);
    pattern->OnVisibleChange(false);
    EXPECT_EQ(pattern->isVisible_, false);
    pattern->OnVisibleChange(true);
    EXPECT_EQ(pattern->isVisible_, true);
}

/**
 * @tc.name: UIExtensionComponentUpdateWMSUIExtPropertyTest
 * @tc.desc: Test the method of pattern UpdateWMSUIExtProperty
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentUpdateWMSUIExtPropertyTest, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    /**
     * @tc.steps: step1. construct a UIExtensionComponent Node
     */
    auto uiExtensionNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto uiExtensionNode = FrameNode::GetOrCreateFrameNode(V2::UI_EXTENSION_COMPONENT_ETS_TAG, uiExtensionNodeId,
        []() { return AceType::MakeRefPtr<UIExtensionPattern>(); });
    ASSERT_NE(uiExtensionNode, nullptr);
    EXPECT_EQ(uiExtensionNode->GetTag(), V2::UI_EXTENSION_COMPONENT_ETS_TAG);
    auto pattern = uiExtensionNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test UpdateWMSUIExtProperty
     */
    UIContentBusinessCode code = UIContentBusinessCode::UNDEFINED;
    AAFwk::Want data;
    RSSubsystemId id = RSSubsystemId::ARKUI_UIEXT;
    pattern->UpdateWMSUIExtProperty(code, data, id);
    auto options = UIExtOptions();
    options.isSendBackground = true;
    pattern->UpdateWMSUIExtProperty(code, data, id, options);
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->UpdateWMSUIExtProperty(code, data, id);
    SUCCEED();
#endif
}

/**
 * @tc.name: UIExtensionProxyTest001
 * @tc.desc: Test UIExtensionProxy SendData
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionProxyTest001, TestSize.Level1)
{
    int32_t instanceId = 1;
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    auto sessionWrapper = AceType::MakeRefPtr<SessionWrapperImpl>(pattern, instanceId,
        1, SessionType::UI_EXTENSION_ABILITY);
    auto proxy = AceType::MakeRefPtr<UIExtensionProxy>(sessionWrapper, pattern);
    
    AAFwk::WantParams wantParams;
    proxy->SendData(wantParams);
    
    AAFwk::WantParams reWantParams;
    EXPECT_EQ(proxy->SendDataSync(wantParams, reWantParams), 1);
    EXPECT_NE(proxy->GetPattern(), nullptr);
}

/**
 * @tc.name: UIExtensionComponentEmbeddedInitOptionsTest
 * @tc.desc: Test UIExtensionModelNG Create with densityDpi, isWindowModeFollowHost, placeholderMap, and SetOnDrawReady
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionComponentEmbeddedInitOptionsTest, TestSize.Level1)
{
    UIExtensionModelNG model;
    auto wantWrap = AceType::MakeRefPtr<WantWrapOhos>("123", "123");
    std::map<PlaceholderType, RefPtr<NG::FrameNode>> placeholderMap;
    auto placeholderNode = FrameNode::GetOrCreateFrameNode("placeholder", 1,
        []() { return AceType::MakeRefPtr<Pattern>(); });
    placeholderMap[PlaceholderType::UNDEFINED] = placeholderNode;

    NG::EmbeddedUIExtensionConfig config;
    config.wantWrap = wantWrap;
    config.sessionType = SessionType::EMBEDDED_UI_EXTENSION;
    config.placeholderMap = placeholderMap;
    config.dpiFollowStrategy = DpiFollowStrategy::FOLLOW_HOST_DPI;
    config.isWindowModeFollowHost = true;
    model.Create(config);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_TRUE(pattern->dpiFollowStrategy_ == DpiFollowStrategy::FOLLOW_HOST_DPI);
    EXPECT_TRUE(pattern->isWindowModeFollowHost_);
    EXPECT_FALSE(pattern->placeholderMap_.empty());

    bool onDrawReadyCalled = false;
    model.SetOnDrawReady([&onDrawReadyCalled]() { onDrawReadyCalled = true; });
    ASSERT_NE(pattern->onDrawReadyCallback_, nullptr);
    pattern->onDrawReadyCallback_();
    EXPECT_TRUE(onDrawReadyCalled);
}

/**
 * @tc.name: UIExtensionPatternDpiWhitelist001
 * @tc.desc: Test pattern GetEffectiveDpiFollowStrategy: developer-configured strategy takes
 *           precedence, otherwise the host saved strategy applies only when it is FOLLOW_HOST_DPI_ALL.
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternDpiWhitelist001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);

    /**
     * @tc.steps: step1. developer strategy not set (default), host strategy not set (default)
     * @tc.expected: effective value is default
     */
    pipeline->SetUIExtensionDensityFollowHost(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI);
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false);
    EXPECT_EQ(pattern->GetEffectiveDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI);

    /**
     * @tc.steps: step2. developer strategy not set, host strategy FOLLOW_HOST_DPI_ALL (whitelist)
     * @tc.expected: effective value follows the host saved strategy
     */
    pipeline->SetUIExtensionDensityFollowHost(DpiFollowStrategy::FOLLOW_HOST_DPI_ALL);
    EXPECT_EQ(pattern->GetEffectiveDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_HOST_DPI_ALL);

    /**
     * @tc.steps: step3. developer strategy FOLLOW_HOST_DPI, host strategy FOLLOW_HOST_DPI_ALL
     * @tc.expected: developer-configured strategy takes precedence over host strategy
     */
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_HOST_DPI);
    EXPECT_EQ(pattern->GetEffectiveDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_HOST_DPI);

    /**
     * @tc.steps: step4. developer strategy FOLLOW_HOST_DPI_ALL, host strategy default
     * @tc.expected: developer-configured strategy takes precedence over default
     */
    pipeline->SetUIExtensionDensityFollowHost(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI);
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_HOST_DPI_ALL);
    EXPECT_EQ(pattern->GetEffectiveDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_HOST_DPI_ALL);

    /**
     * @tc.steps: step5. developer strategy not set, host strategy replaced with FOLLOW_HOST_DPI
     * @tc.expected: non-FOLLOW_HOST_DPI_ALL host strategy is ignored and the default applies
     */
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false);
    pipeline->SetUIExtensionDensityFollowHost(DpiFollowStrategy::FOLLOW_HOST_DPI);
    EXPECT_EQ(pattern->GetEffectiveDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI);

    /**
     * @tc.steps: step6. developer explicitly configured the default strategy (opt-out), host FOLLOW_HOST_DPI_ALL
     * @tc.expected: developer explicit configuration takes precedence, effective value is the default strategy
     */
    pipeline->SetUIExtensionDensityFollowHost(DpiFollowStrategy::FOLLOW_HOST_DPI_ALL);
    pattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, true);
    EXPECT_EQ(pattern->GetEffectiveDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI);
}

/**
 * @tc.name: UIExtensionPatternDpiNestedWhitelist001
 * @tc.desc: Test nested UIExtensionComponents: when the inner component does not configure
 *           dpiFollowStrategy, only FOLLOW_HOST_DPI_ALL passed by the host side is inherited,
 *           FOLLOW_HOST_DPI and FOLLOW_UI_EXTENSION_ABILITY_DPI are not passed through and the
 *           inner component keeps FOLLOW_UI_EXTENSION_ABILITY_DPI.
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionPatternDpiNestedWhitelist001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    const auto savedHostStrategy = pipeline->GetUIExtensionDensityFollowHost();
    auto outerPattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(outerPattern, nullptr);
    auto innerPattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(innerPattern, nullptr);
    // The inner component does not configure dpiFollowStrategy.
    innerPattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false);

    // The outer component lives in the host process, whose pipeline holds the whitelist strategy.
    // The mock environment has a single pipeline, so it stands in for the pipeline of the provider
    // process as soon as the strategy passed by the outer session is saved in it.
    struct NestedCase {
        const char* desc;
        DpiFollowStrategy hostStrategy;
        DpiFollowStrategy outerStrategy;
        bool isOuterStrategySet;
        uint32_t expectedRosenStrategy;
        DpiFollowStrategy expectedInnerStrategy;
    };
    const NestedCase nestedCases[] = {
        { "outer not configured, host not whitelisted", DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false, ROSEN_NONE,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer not configured, host strategy is not FOLLOW_HOST_DPI_ALL", DpiFollowStrategy::FOLLOW_HOST_DPI,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false, ROSEN_NONE,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer not configured, host whitelisted", DpiFollowStrategy::FOLLOW_HOST_DPI_ALL,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, false, ROSEN_FOLLOW_HOST_DPI_ALL,
            DpiFollowStrategy::FOLLOW_HOST_DPI_ALL },
        { "outer configured with FOLLOW_HOST_DPI", DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI,
            DpiFollowStrategy::FOLLOW_HOST_DPI, true, ROSEN_FOLLOW_HOST_DPI_UEA,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer configured with FOLLOW_UI_EXTENSION_ABILITY_DPI", DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, true, ROSEN_NONE,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer configured with FOLLOW_HOST_DPI_ALL", DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI,
            DpiFollowStrategy::FOLLOW_HOST_DPI_ALL, true, ROSEN_FOLLOW_HOST_DPI_ALL,
            DpiFollowStrategy::FOLLOW_HOST_DPI_ALL },
        { "outer configured with FOLLOW_HOST_DPI, host whitelisted", DpiFollowStrategy::FOLLOW_HOST_DPI_ALL,
            DpiFollowStrategy::FOLLOW_HOST_DPI, true, ROSEN_FOLLOW_HOST_DPI_UEA,
            DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
        { "outer configured with FOLLOW_UI_EXTENSION_ABILITY_DPI, host whitelisted",
            DpiFollowStrategy::FOLLOW_HOST_DPI_ALL, DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, true,
            ROSEN_NONE, DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI },
    };

    for (const auto& nestedCase : nestedCases) {
        SCOPED_TRACE(nestedCase.desc);
        /**
         * @tc.steps: step1. the outer component resolves its strategy in the host process
         * @tc.expected: the outer session passes the expected Rosen strategy to the provider process
         */
        pipeline->SetUIExtensionDensityFollowHost(nestedCase.hostStrategy);
        outerPattern->SetDpiFollowStrategy(nestedCase.outerStrategy, nestedCase.isOuterStrategySet);
        auto rosenStrategy = ConvertToRosenDpiFollowStrategy(outerPattern->GetEffectiveDpiFollowStrategy());
        EXPECT_EQ(static_cast<uint32_t>(rosenStrategy), nestedCase.expectedRosenStrategy);

        /**
         * @tc.steps: step2. emulate the transport of the window manager and the ability manager: the
         *             provider process saves the strategy converted from the one passed by the outer session
         * @tc.steps: step3. the inner component does not configure dpiFollowStrategy
         * @tc.expected: only FOLLOW_HOST_DPI_ALL is inherited, the other strategies keep the default
         */
        pipeline->SetUIExtensionDensityFollowHost(ConvertFromRosenDpiFollowStrategy(rosenStrategy));
        EXPECT_EQ(innerPattern->GetEffectiveDpiFollowStrategy(), nestedCase.expectedInnerStrategy);
        EXPECT_EQ(innerPattern->GetDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI);
    }

    /**
     * @tc.steps: step4. the inner component configures dpiFollowStrategy in a provider process that
     *             received FOLLOW_HOST_DPI_ALL
     * @tc.expected: the option of the inner component takes precedence over the received strategy
     */
    pipeline->SetUIExtensionDensityFollowHost(DpiFollowStrategy::FOLLOW_HOST_DPI_ALL);
    innerPattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_HOST_DPI);
    EXPECT_EQ(innerPattern->GetEffectiveDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_HOST_DPI);
    innerPattern->SetDpiFollowStrategy(DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI, true);
    EXPECT_EQ(innerPattern->GetEffectiveDpiFollowStrategy(), DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI);

    pipeline->SetUIExtensionDensityFollowHost(savedHostStrategy);
}

/**
 * @tc.name: UIExtensionBrandColorTest001
 * @tc.desc: Test NotifyBrandColorChangeToUEA with null sessionWrapper
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->sessionWrapper_ = nullptr;
    pattern->NotifyBrandColorChangeToUEA(100, "");
    EXPECT_EQ(pattern->sessionWrapper_, nullptr);
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest002
 * @tc.desc: Test NotifyBrandColorChangeToUEA skipped when state is not FOREGROUND
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest002, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ValidSessionWrapper(pattern);
    Color testColor(0xFF0000FF);
    pattern->NotifyBrandColorChangeToUEA(100, testColor.ToString());
    EXPECT_EQ(pattern->lastSentBrandColorStr_, "");
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest003
 * @tc.desc: Test NotifyBrandColorChangeToUEA sends when state is FOREGROUND and isUeaConnecting_ is true
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest003, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ValidSessionWrapper(pattern);
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->isUeaConnecting_ = true;
    Color testColor(0xFF0000FF);
    pattern->NotifyBrandColorChangeToUEA(100, testColor.ToString());
    EXPECT_EQ(pattern->lastSentBrandColorStr_, testColor.ToString());
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest004
 * @tc.desc: Test NotifyBrandColorChangeToUEA skips transparent brand color
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest004, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ValidSessionWrapper(pattern);
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->isUeaConnecting_ = true;
    pattern->NotifyBrandColorChangeToUEA(100, "#00EEEEEE");
    EXPECT_TRUE(pattern->lastSentBrandColorStr_.empty());
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest005
 * @tc.desc: Test NotifyBrandColorChangeToUEA skips unchanged brand color
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest005, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ValidSessionWrapper(pattern);
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->isUeaConnecting_ = true;
    pattern->lastSentBrandColorStr_ = "#FF0000FF";
    pattern->NotifyBrandColorChangeToUEA(100, "#FF0000FF");
    EXPECT_EQ(pattern->lastSentBrandColorStr_, "#FF0000FF");
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest006
 * @tc.desc: Test NOTIFY_BRAND_COLOR_CHANGE business code value
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest006, TestSize.Level1)
{
    EXPECT_EQ(static_cast<uint32_t>(UIContentBusinessCode::NOTIFY_BRAND_COLOR_CHANGE), 4001u);
}

/**
 * @tc.name: UIExtensionBrandColorTest007
 * @tc.desc: Test brandColorStr_ defaults to DEFAULT_BRAND_COLOR_STR
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest007, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_TRUE(pattern->brandColorStr_.empty());
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest008
 * @tc.desc: Test isUeaConnecting_ defaults to false
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest008, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_FALSE(pattern->isUeaConnecting_);
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest009
 * @tc.desc: Test OnThemeScopeUpdate returns true and does not crash
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest009, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ValidSessionWrapper(pattern);
    auto result = pattern->OnThemeScopeUpdate(999);
    EXPECT_TRUE(result);
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest010
 * @tc.desc: Test OnThemeScopeUpdate with null sessionWrapper still returns true
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest010, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->sessionWrapper_ = nullptr;
    auto result = pattern->OnThemeScopeUpdate(999);
    EXPECT_TRUE(result);
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest011
 * @tc.desc: Test FireOnRemoteReadyCallback does not crash with default brandColorStr_
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest011, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ValidSessionWrapper(pattern);
    pattern->FireOnRemoteReadyCallback();
    EXPECT_TRUE(pattern->brandColorStr_.empty());
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest012
 * @tc.desc: Test FireOnRemoteReadyCallback with brandColorStr_ set does not clear it
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest012, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ValidSessionWrapper(pattern);
    pattern->brandColorStr_ = "#FF0000FF";
    pattern->FireOnRemoteReadyCallback();
    EXPECT_EQ(pattern->brandColorStr_, "#FF0000FF");
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest013
 * @tc.desc: Test NotifyForeground re-sends brandColorStr_ when entering foreground
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest013, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ValidSessionWrapper(pattern);
    pattern->isUeaConnecting_ = true;
    pattern->brandColorStr_ = "#FF0000FF";
    pattern->NotifyForeground();
    EXPECT_EQ(pattern->state_, UIExtensionPattern::AbilityState::FOREGROUND);
    EXPECT_EQ(pattern->lastSentBrandColorStr_, "#FF0000FF");
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest014
 * @tc.desc: Test NotifyForeground does not re-send when already FOREGROUND
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest014, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    ValidSessionWrapper(pattern);
    pattern->state_ = UIExtensionPattern::AbilityState::FOREGROUND;
    pattern->isUeaConnecting_ = true;
    pattern->brandColorStr_ = "#FF0000FF";
    pattern->lastSentBrandColorStr_ = "#FF0000FF";
    pattern->NotifyForeground();
    EXPECT_EQ(pattern->lastSentBrandColorStr_, "#FF0000FF");
#endif
}

/**
 * @tc.name: UIExtensionBrandColorTest015
 * @tc.desc: Test SetLastSentBrandColorStr updates both brandColorStr_ and lastSentBrandColorStr_
 * @tc.type: FUNC
 */
HWTEST_F(UIExtensionComponentTestNg, UIExtensionBrandColorTest015, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto pattern = AceType::MakeRefPtr<UIExtensionPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetLastSentBrandColorStr("#FF0000FF");
    EXPECT_EQ(pattern->brandColorStr_, "#FF0000FF");
    EXPECT_EQ(pattern->lastSentBrandColorStr_, "#FF0000FF");
#endif
}
} // namespace OHOS::Ace::NG
