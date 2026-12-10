/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

#include "core/components_ng/pattern/ui_extension/security_ui_extension_component/security_ui_extension_pattern.h"
#include "core/accessibility/accessibility_manager.h"

#include <optional>

#include "core/event/key_event.h"
#include "core/event/pointer_event.h"
#include "session/host/include/extension_session.h"
#include "session/host/include/session.h"
#include "ui/rs_surface_node.h"

#include "adapter/ohos/entrance/ace_container.h"
#include "adapter/ohos/entrance/rs_adapter.h"
#include "adapter/ohos/entrance/ace_extra_input_data.h"
#include "adapter/ohos/entrance/mmi_event_convertor.h"
#include "adapter/ohos/osal/want_wrap_ohos.h"
#include "base/error/error_code.h"
#include "base/geometry/offset.h"
#include "base/log/dump_log.h"
#include "base/utils/utils.h"
#include "core/common/container.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/common/text_field_manager_ng.h"
#include "core/components_ng/pattern/ui_extension/session_wrapper.h"
#include "core/components_ng/pattern/ui_extension/session_wrapper_factory.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/modal_ui_extension_proxy_impl.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/session_wrapper_impl.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_manager.h"
#include "core/components_ng/pattern/ui_extension/preview_ui_extension_component/preview_session_wrapper_impl.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_component/ui_extension_proxy.h"
#include "core/components_ng/token_theme/token_theme_storage.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_layout_algorithm.h"
#include "core/components_ng/pattern/window_scene/scene/window_pattern.h"
#include "core/components_ng/property/accessibility_property.h"
#include "core/components_ng/render/adapter/rosen_render_context.h"
#include "core/components_ng/render/adapter/rosen_window.h"
#include "core/event/ace_events.h"
#include "core/event/mouse_event.h"
#include "core/event/touch_event.h"
#include "core/pipeline/pipeline_context.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
namespace {
constexpr char BRAND_COLOR_KEY[] = "ohos.application.brandColor";
constexpr char PROHIBIT_NESTING_FAIL_NAME[] = "Prohibit_Nesting_SecurityUIExtensionComponent";
constexpr char PROHIBIT_NESTING_FAIL_MESSAGE[] =
    "Prohibit nesting securityUIExtensionComponent in securityUIExtensionAbility";
constexpr char PROHIBIT_NESTING_FAIL_IN_UEC_NAME[] = "Prohibit_Nesting_UIExtensionComponent";
constexpr char PROHIBIT_NESTING_FAIL_IN_UEC_MESSAGE[] =
    "Prohibit nesting securityUIExtensionComponent in uIExtensionAbility";
constexpr char UI_EXTENSION_TYPE_KEY[] = "ability.want.params.uiExtensionType";
}

SecurityUIExtensionPattern::SecurityUIExtensionPattern()
    : PlatformPattern::PlatformPattern(AceLogTag::ACE_SECURITYUIEXTENSION, 0)
{
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    auto uiExtensionManager = pipeline->GetUIExtensionManager();
    CHECK_NULL_VOID(uiExtensionManager);
    uiExtensionId_ = uiExtensionManager->ApplyExtensionId();
    platformId_ = uiExtensionId_;
    PLATFORM_LOGI("The Security UIExtension is created.");
}

SecurityUIExtensionPattern::~SecurityUIExtensionPattern()
{
    PLATFORM_LOGI("The Security UIExtension is destroyed.");
    NotifyDestroy();
    UnregisterResources();
}

void SecurityUIExtensionPattern::UnregisterResources()
{
    PLATFORM_LOGI("UnregisterResources.");
    ContainerScope scope(instanceId_);
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    auto uiExtensionManager = pipeline->GetUIExtensionManager();
    CHECK_NULL_VOID(uiExtensionManager);
    uiExtensionManager->RecycleExtensionId(uiExtensionId_);
    uiExtensionManager->RemoveDestroyedUIExtension(GetNodeId());

    CHECK_NULL_VOID(accessibilityChildTreeCallback_);
    auto frontend = pipeline->GetFrontend();
    CHECK_NULL_VOID(frontend);
    auto accessibilityManager = frontend->GetAccessibilityManager();
    CHECK_NULL_VOID(accessibilityManager);
    accessibilityManager->DeregisterAccessibilityChildTreeCallback(
        accessibilityChildTreeCallback_->GetAccessibilityId());
    accessibilityChildTreeCallback_ = nullptr;
}

void SecurityUIExtensionPattern::Initialize(const NG::UIExtensionConfig& config)
{
    if (sessionWrapper_ != nullptr) {
        return;
    }

    sessionType_ = config.sessionType;
    SessionCreateParam sessionCreateParam;
    sessionCreateParam.hostPattern = WeakClaim(this);
    sessionCreateParam.instanceId = instanceId_;
    sessionCreateParam.isTransferringCaller = config.transferringCaller;
    sessionWrapper_ = SessionWrapperFactory::CreateSessionWrapper(
        config.sessionType, sessionCreateParam);
    accessibilitySessionAdapter_ =
        AceType::MakeRefPtr<AccessibilitySessionAdapterUIExtension>(sessionWrapper_);
}

RefPtr<LayoutAlgorithm> SecurityUIExtensionPattern::CreateLayoutAlgorithm()
{
    return MakeRefPtr<UIExtensionLayoutAlgorithm>();
}

FocusPattern SecurityUIExtensionPattern::GetFocusPattern() const
{
    return { FocusType::NODE, true, FocusStyleType::FORCE_NONE };
}

RefPtr<AccessibilitySessionAdapter> SecurityUIExtensionPattern::GetAccessibilitySessionAdapter()
{
    return accessibilitySessionAdapter_;
}

void SecurityUIExtensionPattern::OnExtensionDetachToDisplay()
{
    if (contentNode_ == nullptr) {
        PLATFORM_LOGW("ContentNode is null when OnExtensionDetachToDisplay.");
        return;
    }

    PLATFORM_LOGI("OnExtensionDetachToDisplay");
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    host->RemoveChild(contentNode_);
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void SecurityUIExtensionPattern::UpdateWant(const RefPtr<OHOS::Ace::WantWrap>& wantWrap)
{
    if (!wantWrap) {
        PLATFORM_LOGW("wantWrap is nullptr");
        return;
    }
    auto wantWrapOhos = AceType::DynamicCast<WantWrapOhos>(wantWrap);
    if (!wantWrapOhos) {
        PLATFORM_LOGW("DynamicCast failed, wantWrapOhos is nullptr");
        return;
    }
    auto want = wantWrapOhos->GetWant();
    UpdateWant(want);
}

bool SecurityUIExtensionPattern::CheckConstraint()
{
#if defined(PREVIEW)
    PLATFORM_LOGE("No support preview.");
    return false;
#else
    auto container = Platform::AceContainer::GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, false);
    if (container->GetUIContentType() == UIContentType::SECURITY_UI_EXTENSION) {
        PLATFORM_LOGE("Not allowed nesting in SECURITY_UI_EXTENSION.");
        FireOnErrorCallback(ERROR_CODE_UIEXTENSION_FORBID_CASCADE,
            PROHIBIT_NESTING_FAIL_NAME, PROHIBIT_NESTING_FAIL_MESSAGE);
        return false;
    }

    if (container->IsUIExtensionWindow()) {
        PLATFORM_LOGE("Not allowed nesting in UI_EXTENSION.");
        FireOnErrorCallback(ERROR_CODE_UIEXTENSION_FORBID_CASCADE,
            PROHIBIT_NESTING_FAIL_IN_UEC_NAME, PROHIBIT_NESTING_FAIL_IN_UEC_MESSAGE);
        return false;
    }

    return true;
#endif
}

void SecurityUIExtensionPattern::AfterMountToParent()
{
    hasMountToParent_ = true;
    if (needReNotifyForeground_ && hasAttachContext_) {
        needReNotifyForeground_ = false;
        NotifyForeground();
    }
}

void SecurityUIExtensionPattern::OnAttachContext(PipelineContext *context)
{
    CHECK_NULL_VOID(context);
    hasAttachContext_ = true;
    auto newInstanceId = context->GetInstanceId();
    bool instanceIdChanged = newInstanceId != instanceId_;
    bool hasAccessibilityCallback = (accessibilityChildTreeCallback_ != nullptr);
    TAG_LOGI(AceLogTag::ACE_ACCESSIBILITY, "OnAttachContext newInstanceId: %{public}d, oldInstanceId: %{public}d.",
        newInstanceId, instanceId_);
    if (instanceIdChanged) {
        if (hasAccessibilityCallback) {
            // Cross-instance window migration: the accessibility child tree callback was
            // registered on the old instance's accessibility manager, deregister it from the
            // old window before rebinding. Must run before instanceId_ is updated: the
            // instanceId overload resolves the old pipeline by container id.
            ResetAccessibilityChildTreeCallback(instanceId_);
        }
        instanceId_ = newInstanceId;
        UpdateSessionInstanceId(newInstanceId);
    }
    if (sessionWrapper_) {
        sessionWrapper_->UpdateWindowSceneId();
    }
    if (instanceIdChanged && hasAccessibilityCallback) {
        // Re-register the callback on the new instance's accessibility manager and notify
        // UEA to re-register the accessibility child tree bound to the new host window.
        // InitializeAccessibility re-reads the fresh host window id; an identical parent
        // triple is skipped idempotently on UEA side.
        InitializeAccessibility();
        if (sessionWrapper_) {
            // Refresh the UEA geometry info under the new host window.
            TransferAccessibilityRectInfo(true);
        }
    }
    if (needReNotifyForeground_ && hasMountToParent_) {
        needReNotifyForeground_ = false;
        NotifyForeground();
    }

    if (context->GetFrontendType() == FrontendType::ARK_TS) {
        auto wantWrap = GetWantWrap();
        CHECK_NULL_VOID(wantWrap);
        PLATFORM_LOGI("OnAttachContext updateWant, newInstanceId");
        Initialize();
        UpdateWant(wantWrap);
        SetWantWrap(nullptr);
    }
    RegisterBrandColorChangeListener();
}

void SecurityUIExtensionPattern::OnDetachContext(PipelineContext *context)
{
    hasAttachContext_ = false;
    CHECK_NULL_VOID(context);
    UnRegisterBrandColorChangeListener();
}

void SecurityUIExtensionPattern::UpdateSessionInstanceId(int32_t instanceId)
{
    if (sessionWrapper_ == nullptr) {
        PLATFORM_LOGW("securitySessionWrapperImpl is nullptr");
        return;
    }

    sessionWrapper_->UpdateInstanceId(instanceId);
    NotifyBrandColorChange(instanceId);
}

void SecurityUIExtensionPattern::UpdateWant(const AAFwk::Want& want)
{
    uiExtensionType_ = want.GetStringParam(UI_EXTENSION_TYPE_KEY);
    if (!CheckConstraint()) {
        PLATFORM_LOGE("Check constraint failed.");
        return;
    }
    PLATFORM_LOGI("The current state is '%{public}s' when UpdateWant.", ToString(state_));
    CHECK_NULL_VOID(sessionWrapper_);
    bool isBackground = state_ == AbilityState::BACKGROUND;
    // Prohibit rebuilding the session unless the Want is updated.
    if (sessionWrapper_->IsSessionValid()) {
        auto sessionWant = sessionWrapper_->GetWant();
        if (sessionWant == nullptr) {
            return;
        }
        if (sessionWant->IsEquals(want)) {
            return;
        }
        PLATFORM_LOGI("The old want bundle = %{public}s, ability = %{public}s",
            sessionWant->GetElement().GetBundleName().c_str(), sessionWant->GetElement().GetAbilityName().c_str());
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        host->RemoveChild(contentNode_);
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        NotifyDestroy();
        // reset callback, in order to register childtree call back again when onConnect to new ability
        ResetAccessibilityChildTreeCallback();
    }
    MountPlaceholderNode();
    SessionConfig config;
    if (sessionType_ == SessionType::PREVIEW_UI_EXTENSION_ABILITY) {
        config.uiExtensionUsage = UIExtensionUsage::PREVIEW_EMBEDDED;
    } else {
        config.uiExtensionUsage = UIExtensionUsage::CONSTRAINED_EMBEDDED;
    }
    sessionWrapper_->CreateSession(want, config);
    if (isBackground) {
        PLATFORM_LOGW("Unable to StartUiextensionAbility while in the background.");
        return;
    }
    if (sessionType_ == SessionType::PREVIEW_UI_EXTENSION_ABILITY && !(hasAttachContext_ && hasMountToParent_)) {
        needReNotifyForeground_ = true;
        return;
    }
    NotifyForeground();
}

void SecurityUIExtensionPattern::MountPlaceholderNode()
{
    if (!isShowPlaceholder_ && placeholderNode_) {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        host->AddChild(placeholderNode_, 0);
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        isShowPlaceholder_ = true;
    }
}

void SecurityUIExtensionPattern::RemovePlaceholderNode()
{
    if (isShowPlaceholder_) {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        host->RemoveChildAtIndex(0);
        isShowPlaceholder_ = false;
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
}

void SecurityUIExtensionPattern::ReDispatchWantParams()
{
    CHECK_NULL_VOID(sessionWrapper_);
    sessionWrapper_->ReDispatchWantParams();
}

void SecurityUIExtensionPattern::OnConnect()
{
    CHECK_RUN_ON(UI);
    CHECK_NULL_VOID(sessionWrapper_);
    PLATFORM_LOGI("The session is connected and the current state is '%{public}s'.", ToString(state_));
    ContainerScope scope(instanceId_);
    contentNode_ = FrameNode::CreateFrameNode(V2::UI_EXTENSION_SURFACE_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    contentNode_->GetLayoutProperty()->UpdateMeasureType(MeasureType::MATCH_PARENT);
    contentNode_->SetHitTestMode(HitTestMode::HTMNONE);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto&& opts = host->GetLayoutProperty()->GetSafeAreaExpandOpts();
    if (opts && opts->Expansive()) {
        contentNode_->GetLayoutProperty()->UpdateSafeAreaExpandOpts(*opts);
        contentNode_->MarkModifyDone();
    }
    auto context = AceType::DynamicCast<NG::RosenRenderContext>(contentNode_->GetRenderContext());
    CHECK_NULL_VOID(context);
    auto surfaceNode = sessionWrapper_->GetSurfaceNode();
    if (!surfaceNode) {
        PLATFORM_LOGE("Get surfaceNode from session is null.");
        return;
    }
    context->SetRSNode(surfaceNode);
    if (SystemProperties::GetMultiInstanceEnabled()) {
        auto rsUIContext = RsAdapter::GetRSUIContext(host->GetContextRefPtr());
        surfaceNode->SetRSUIContext(rsUIContext);
    }
    RemovePlaceholderNode();
    host->AddChild(contentNode_, 0);
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    surfaceNode->CreateNodeInRenderThread();
    isUeaConnecting_ = true;
    FireOnRemoteReadyCallback();
    auto focusHub = host->GetFocusHub();
    bool isFocused = focusHub && focusHub->IsCurrentFocus();
    RegisterVisibleAreaChange();
    DispatchFocusState(isFocused);
    DispatchFollowHostDensity(GetEffectiveDpiFollowStrategy());
    auto pipeline = host->GetContextRefPtr();
    CHECK_NULL_VOID(pipeline);
    auto uiExtensionManager = pipeline->GetUIExtensionManager();
    uiExtensionManager->AddAliveUIExtension(host->GetId(), WeakClaim(this));
    if (isFocused) {
        uiExtensionManager->RegisterSecurityUIExtensionInFocus(
            WeakClaim(this), sessionWrapper_);
    }
    ReDispatchWantParams();
    if (accessibilityChildTreeCallback_ != nullptr) {
        // Session (re)connected while an accessibility child tree callback from a previous
        // session or cross-instance migration already exists: rebuild the callback so UEA is
        // notified to register again. The registration transfer is idempotent on UEA side
        // (identical parent triple is skipped), which deterministically recovers a transfer
        // lost when the previous session died, instead of relying only on the UEA ready event.
        ResetAccessibilityChildTreeCallback();
    }
    InitializeAccessibility();
    InitBusinessDataHandleCallback();
}

void SecurityUIExtensionPattern::InitBusinessDataHandleCallback()
{
    RegisterEventProxyFlagCallback();
}

void SecurityUIExtensionPattern::OnExtensionEvent(UIExtCallbackEventId eventId)
{
    CHECK_RUN_ON(UI);
    ACE_SCOPED_TRACE("OnExtensionEvent[%u]", eventId);
    ContainerScope scope(instanceId_);
    switch (eventId) {
        case UIExtCallbackEventId::ON_AREA_CHANGED:
            break;
        case UIExtCallbackEventId::ON_UEA_ACCESSIBILITY_READY:
            OnUeaAccessibilityEventAsync();
            break;
        default:
            break;
    }
}

void SecurityUIExtensionPattern::OnUeaAccessibilityEventAsync()
{
    auto frameNode = frameNode_.Upgrade();
    CHECK_NULL_VOID(frameNode);
    auto accessibilityProperty = frameNode->GetAccessibilityProperty<AccessibilityProperty>();
    CHECK_NULL_VOID(accessibilityProperty);
    TransferAccessibilityRectInfo(true); // first connect need info UEC rect info
    if ((accessibilityChildTreeCallback_ != nullptr) && (accessibilityProperty->GetChildTreeId() != -1)) {
        UIEXT_LOGI("security uec need notify register accessibility again %{public}d, %{public}d.",
            accessibilityProperty->GetChildWindowId(), accessibilityProperty->GetChildTreeId());
        ResetAccessibilityChildTreeCallback();
        InitializeAccessibility();
    }
}

void SecurityUIExtensionPattern::OnDisconnect(bool isAbnormal)
{
    CHECK_RUN_ON(UI);
    PLATFORM_LOGI("The session is disconnected and the current state is '%{public}s'.", ToString(state_));
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    host->RemoveChild(contentNode_);
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    isUeaConnecting_ = false;
}

void SecurityUIExtensionPattern::FireBindModalCallback()
{}

void SecurityUIExtensionPattern::OnSyncGeometryNode(const DirtySwapConfig& config)
{
    DispatchDisplayArea(true);
}

void SecurityUIExtensionPattern::OnWindowShow()
{
    PLATFORM_LOGI("The window is being shown and the component is %{public}s.",
        isVisible_ ? "visible" : "invisible");
    if (isVisible_) {
        NotifyForeground();
    }
}

void SecurityUIExtensionPattern::OnWindowHide()
{
    PLATFORM_LOGI("The window is being hidden and the component is %{public}s.",
        isVisible_ ? "visible" : "invisible");
    if (isVisible_) {
        NotifyBackground();
    }
}

void SecurityUIExtensionPattern::NotifySizeChangeReason(
    WindowSizeChangeReason type, const std::shared_ptr<Rosen::RSTransaction>& rsTransaction)
{
    CHECK_NULL_VOID(sessionWrapper_);
    sessionWrapper_->NotifySizeChangeReason(type, rsTransaction);
}

void SecurityUIExtensionPattern::NotifyForeground()
{
    if (sessionWrapper_ && sessionWrapper_->IsSessionValid() && state_ != AbilityState::FOREGROUND) {
        PLATFORM_LOGI("The state is changing from '%{public}s' to 'FOREGROUND'.", ToString(state_));
        state_ = AbilityState::FOREGROUND;
        sessionWrapper_->NotifyForeground();
        NotifyBrandColorChangeToUEA(instanceId_, brandColorStr_);
    }
}

void SecurityUIExtensionPattern::NotifyBackground()
{
    if (sessionWrapper_ && sessionWrapper_->IsSessionValid() && state_ == AbilityState::FOREGROUND) {
        PLATFORM_LOGI("The state is changing from '%{public}s' to 'BACKGROUND'.", ToString(state_));
        state_ = AbilityState::BACKGROUND;
        sessionWrapper_->NotifyBackground();
    }
}

void SecurityUIExtensionPattern::NotifyDestroy()
{
    if (sessionWrapper_ && sessionWrapper_->IsSessionValid() && state_ != AbilityState::DESTRUCTION &&
        state_ != AbilityState::NONE) {
        PLATFORM_LOGI("The state is changing from '%{public}s' to 'DESTRUCTION'.", ToString(state_));
        state_ = AbilityState::DESTRUCTION;
        isUeaConnecting_ = false;
        sessionWrapper_->NotifyDestroy();
        sessionWrapper_->DestroySession();
    }
}

class SecUECAccessibilitySAObserverCallback : public AccessibilitySAObserverCallback {
public:
    SecUECAccessibilitySAObserverCallback(
        const WeakPtr<SecurityUIExtensionPattern> &weakPattern, int64_t accessibilityId)
        : AccessibilitySAObserverCallback(accessibilityId), weakUECPattern_(weakPattern)
    {}

    ~SecUECAccessibilitySAObserverCallback() override = default;

    bool OnState(bool state) override
    {
        auto pattern = weakUECPattern_.Upgrade();
        CHECK_NULL_RETURN(pattern, false);
        if (state) {
            // first time turn on Accessibility, add TransferAccessibilityRectInfo
            pattern->TransferAccessibilityRectInfo(true);
        }
        return true;
    }
private:
    WeakPtr<SecurityUIExtensionPattern> weakUECPattern_;
};

void SecurityUIExtensionPattern::OnAttachToFrameNode()
{
    ContainerScope scope(instanceId_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto pipeline = host->GetContextRefPtr();
    CHECK_NULL_VOID(pipeline);
    auto eventHub = host->GetEventHub<EventHub>();
    CHECK_NULL_VOID(eventHub);
    OnAreaChangedFunc onAreaChangedFunc = [weak = WeakClaim(this)](
        const RectF& oldRect,
        const OffsetF& oldOrigin,
        const RectF& rect,
        const OffsetF& origin) {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->DispatchDisplayArea();
    };
    eventHub->AddInnerOnAreaChangedCallback(host->GetId(), std::move(onAreaChangedFunc));
    pipeline->AddOnAreaChangeNode(host->GetId());
    callbackId_ = pipeline->RegisterSurfacePositionChangedCallback(
        [weak = WeakClaim(this)](int32_t, int32_t) {
            auto pattern = weak.Upgrade();
            if (pattern) {
                pattern->TransferAccessibilityRectInfo();
                pattern->DispatchDisplayArea(true);
            }
        });
    host->RegisterNodeChangeListener();
    accessibilitySAObserverCallback_ = std::make_shared<SecUECAccessibilitySAObserverCallback>(
        WeakClaim(this), host->GetAccessibilityId());
#ifndef ACE_UNITTEST
    auto accessibilityManager = pipeline->GetAccessibilityManager();
    CHECK_NULL_VOID(accessibilityManager);
    accessibilityManager->RegisterAccessibilitySAObserverCallback(host->GetAccessibilityId(),
        accessibilitySAObserverCallback_);
#endif
    PLATFORM_LOGI("OnAttachToFrameNode");
}

void SecurityUIExtensionPattern::RegisterBrandColorChangeListener()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto* storage = NG::TokenThemeStorage::GetInstance();
    CHECK_NULL_VOID(storage);
    NG::BrandColorChangeCallback internalCallback =
        [weak = WeakClaim(this), instanceId = instanceId_](
            int32_t, const std::optional<Color>&,
            const std::optional<NG::BrandColorStrategy>&) {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            ContainerScope scope(instanceId);
            pattern->NotifyBrandColorChange(instanceId);
        };
    storage->RegisterBrandColorChangeListener(instanceId_, host->GetId(), internalCallback);
}

void SecurityUIExtensionPattern::UnRegisterBrandColorChangeListener()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto* storage = NG::TokenThemeStorage::GetInstance();
    CHECK_NULL_VOID(storage);
    storage->UnregisterBrandColorChangeListener(instanceId_, host->GetId());
}

void SecurityUIExtensionPattern::OnDetachFromFrameNode(FrameNode* frameNode)
{
    auto id = frameNode->GetId();
    ContainerScope scope(instanceId_);
    auto pipeline = frameNode->GetContextRefPtr();
    CHECK_NULL_VOID(pipeline);
    pipeline->RemoveWindowStateChangedCallback(id);
    pipeline->UnregisterSurfacePositionChangedCallback(callbackId_);
    frameNode->UnregisterNodeChangeListener();
#ifndef ACE_UNITTEST
    auto accessibilityManager = pipeline->GetAccessibilityManager();
    CHECK_NULL_VOID(accessibilityManager);
    accessibilityManager->DeregisterAccessibilitySAObserverCallback(frameNode->GetAccessibilityId());
#endif
}

void SecurityUIExtensionPattern::OnModifyDone()
{
    Pattern::OnModifyDone();
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto hub = host->GetEventHub<EventHub>();
    CHECK_NULL_VOID(hub);
    auto gestureHub = hub->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);
    InitTouchEvent(gestureHub);
    auto inputHub = hub->GetOrCreateInputEventHub();
    CHECK_NULL_VOID(inputHub);
    InitMouseEvent(inputHub);
    InitHoverEvent(inputHub);
    auto focusHub = host->GetFocusHub();
    CHECK_NULL_VOID(focusHub);
    InitKeyEvent(focusHub);
}

bool SecurityUIExtensionPattern::HandleKeyEvent(const KeyEvent& event)
{
    CHECK_NULL_RETURN(sessionWrapper_, false);
    if (!(event.IsDirectionalKey() || event.IsKey({ KeyCode::KEY_TAB }) || event.IsShiftWith(KeyCode::KEY_TAB) ||
        event.IsKey({ KeyCode::KEY_MOVE_HOME }) || event.IsKey({ KeyCode::KEY_MOVE_END }) || event.IsEscapeKey())) {
        return false;
    }
    return sessionWrapper_->NotifyKeyEventSync(event.rawKeyEvent, event.isPreIme);
}

void SecurityUIExtensionPattern::HandleFocusEvent()
{
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    if (pipeline->GetIsFocusActive()) {
        DispatchFocusActiveEvent(true);
    }
    DispatchFocusState(true);
    auto uiExtensionManager = pipeline->GetUIExtensionManager();
    CHECK_NULL_VOID(uiExtensionManager);
    uiExtensionManager->RegisterSecurityUIExtensionInFocus(
        WeakClaim(this), sessionWrapper_);
}

void SecurityUIExtensionPattern::SetEventProxyFlag(int32_t flag)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (flag != static_cast<int32_t>(EventProxyFlag::EVENT_NONE)
        && platformEventProxy_ == nullptr) {
        platformEventProxy_ = MakeRefPtr<PlatformEventProxy>();
        platformEventProxy_->SetHostNode(host);
    }

    if (platformEventProxy_ != nullptr) {
        platformEventProxy_->SetEventProxyFlag(flag);
    }
}

void SecurityUIExtensionPattern::HandleBlurEvent()
{
    DispatchFocusActiveEvent(false);
    DispatchFocusState(false);
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    auto uiExtensionManager = pipeline->GetUIExtensionManager();
    CHECK_NULL_VOID(uiExtensionManager);
    uiExtensionManager->RegisterSecurityUIExtensionInFocus(nullptr, nullptr);
}

void SecurityUIExtensionPattern::DispatchFocusActiveEvent(bool isFocusActive)
{
    CHECK_NULL_VOID(sessionWrapper_);
    sessionWrapper_->NotifyFocusEventAsync(isFocusActive);
}

void SecurityUIExtensionPattern::DispatchFocusState(bool focusState)
{
    CHECK_NULL_VOID(sessionWrapper_);
    sessionWrapper_->NotifyFocusStateAsync(focusState);
}

void SecurityUIExtensionPattern::DispatchDisplayArea(bool isForce)
{
    CHECK_NULL_VOID(sessionWrapper_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto [displayOffset, err] = host->GetPaintRectGlobalOffsetWithTranslate();
    auto geometryNode = host->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto renderContext = host->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    auto displaySize = renderContext->GetPaintRectWithoutTransform().GetSize();
    auto displayArea = RectF(displayOffset, displaySize);
    if (displayArea_ != displayArea || isForce) {
        displayArea_ = displayArea;
        sessionWrapper_->NotifyDisplayArea(displayArea_);
    }
}

void SecurityUIExtensionPattern::FireOnRemoteReadyCallback()
{
    PLATFORM_LOGI("The current state is '%{public}s'.", ToString(state_));
    ContainerScope scope(instanceId_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto eventHub = host->GetEventHub<UIExtensionHub>();
    CHECK_NULL_VOID(eventHub);
    eventHub->FireOnRemoteReadyCallback(
        MakeRefPtr<NG::SecurityUIExtensionProxy>(sessionWrapper_, Claim(this)));
    NotifyBrandColorChangeToUEA(instanceId_, brandColorStr_);
}

void SecurityUIExtensionPattern::FireOnTerminatedCallback(
    int32_t code, const RefPtr<WantWrap>& wantWrap)
{
    PLATFORM_LOGI("The state is changing from '%{public}s' to 'DESTRUCTION'.", ToString(state_));
    if (state_ == AbilityState::DESTRUCTION) {
        PLATFORM_LOGW("The state has DESTRUCTION when OnTerminated %{public}d.", code);
        return;
    }

    state_ = AbilityState::DESTRUCTION;
    SetEventProxyFlag(static_cast<int32_t>(EventProxyFlag::EVENT_NONE));
    if (sessionWrapper_ && sessionWrapper_->IsSessionValid()) {
        PLATFORM_LOGI("DestroySession.");
        sessionWrapper_->DestroySession();
    }

    ContainerScope scope(instanceId_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto eventHub = host->GetEventHub<UIExtensionHub>();
    CHECK_NULL_VOID(eventHub);
    eventHub->FireOnTerminatedCallback(code, wantWrap);
}

void SecurityUIExtensionPattern::FireOnErrorCallback(
    int32_t code, const std::string& name, const std::string& message)
{
    state_ = AbilityState::NONE;
    PlatformPattern::FireOnErrorCallback(code, name, message);
    SetEventProxyFlag(static_cast<int32_t>(EventProxyFlag::EVENT_NONE));
    if (sessionWrapper_ && sessionWrapper_->IsSessionValid()) {
        auto host = GetHost();
        if (host && contentNode_) {
            host->RemoveChild(contentNode_);
            host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        }
        if (name.compare("extension_node_transparent") != 0) {
            sessionWrapper_->NotifyDestroy(false);
            sessionWrapper_->DestroySession();
        }
    }
}

void SecurityUIExtensionPattern::FireOnReceiveCallback(const AAFwk::WantParams& params)
{
    PLATFORM_LOGI("The current state is '%{public}s'.", ToString(state_));
    ContainerScope scope(instanceId_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto eventHub = host->GetEventHub<UIExtensionHub>();
    CHECK_NULL_VOID(eventHub);
    eventHub->FireOnReceiveCallback(params);
}

void SecurityUIExtensionPattern::SetSyncCallbacks(
    const std::list<std::function<void(const RefPtr<SecurityUIExtensionProxy>&)>>&& callbackList)
{
    onSyncOnCallbackList_ = std::move(callbackList);
}

void SecurityUIExtensionPattern::FireSyncCallbacks()
{
    PLATFORM_LOGI("The size of sync callbacks = %{public}zu.", onSyncOnCallbackList_.size());
    ContainerScope scope(instanceId_);
    for (const auto& callback : onSyncOnCallbackList_) {
        if (callback) {
            callback(MakeRefPtr<SecurityUIExtensionProxy>(sessionWrapper_, Claim(this)));
        }
    }
}

void SecurityUIExtensionPattern::SetAsyncCallbacks(
    const std::list<std::function<void(const RefPtr<SecurityUIExtensionProxy>&)>>&& callbackList)
{
    onAsyncOnCallbackList_ = std::move(callbackList);
}

void SecurityUIExtensionPattern::FireAsyncCallbacks()
{
    PLATFORM_LOGI("The size of async callbacks = %{public}zu.", onSyncOnCallbackList_.size());
    ContainerScope scope(instanceId_);
    for (const auto& callback : onAsyncOnCallbackList_) {
        if (callback) {
            callback(MakeRefPtr<SecurityUIExtensionProxy>(sessionWrapper_, Claim(this)));
        }
    }
}

void SecurityUIExtensionPattern::DispatchFollowHostDensity(DpiFollowStrategy dpiFollowStrategy)
{
    CHECK_NULL_VOID(sessionWrapper_);
    sessionWrapper_->SetDensityDpiImpl(dpiFollowStrategy);
}

void SecurityUIExtensionPattern::OnDpiConfigurationUpdate()
{
    DispatchFollowHostDensity(GetEffectiveDpiFollowStrategy());
}

void SecurityUIExtensionPattern::SetDpiFollowStrategy(DpiFollowStrategy dpiFollowStrategy, bool isDpiFollowStrategySet)
{
    dpiFollowStrategy_ = dpiFollowStrategy;
    isDpiFollowStrategySet_ = isDpiFollowStrategySet;
}

DpiFollowStrategy SecurityUIExtensionPattern::GetDpiFollowStrategy()
{
    return dpiFollowStrategy_;
}

DpiFollowStrategy SecurityUIExtensionPattern::GetEffectiveDpiFollowStrategy()
{
    ContainerScope scope(instanceId_);
    auto context = PipelineBase::GetCurrentContext();
    DpiFollowStrategy fallbackDpiFollowStrategy =
        (context && context->GetUIExtensionDensityFollowHost() == DpiFollowStrategy::FOLLOW_HOST_DPI_ALL)
            ? DpiFollowStrategy::FOLLOW_HOST_DPI_ALL
            : DpiFollowStrategy::FOLLOW_UI_EXTENSION_ABILITY_DPI;
    // Developer-configured strategy takes precedence (even when it is the default value,
    // i.e. an explicit opt-out); when not configured at all, honor the host strategy only
    // when it is FOLLOW_HOST_DPI_ALL, otherwise FOLLOW_UI_EXTENSION_ABILITY_DPI.
    DpiFollowStrategy effectiveStrategy = isDpiFollowStrategySet_ ? dpiFollowStrategy_ : fallbackDpiFollowStrategy;
    UIEXT_LOGI("GetEffectiveDpiFollowStrategy: dpiFollowStrategy=%{public}d, isDpiFollowStrategySet=%{public}d, "
               "fallbackDpiFollowStrategy=%{public}d, effective=%{public}d, instanceId=%{public}d.",
        static_cast<int32_t>(dpiFollowStrategy_), isDpiFollowStrategySet_,
        static_cast<int32_t>(fallbackDpiFollowStrategy), static_cast<int32_t>(effectiveStrategy), instanceId_);
    return effectiveStrategy;
}

void SecurityUIExtensionPattern::OnVisibleChange(bool visible)
{
    PLATFORM_LOGI("The component is changing from '%{public}s' to '%{public}s'.",
        isVisible_ ? "visible" : "invisible", visible ? "visible" : "invisible");
    isVisible_ = visible;
    if (visible) {
        if (needReNotifyForeground_) {
            return;
        }
        NotifyForeground();
    } else {
        NotifyBackground();
    }
}

void SecurityUIExtensionPattern::OnMountToParentDone()
{
    auto frameNode = frameNode_.Upgrade();
    CHECK_NULL_VOID(frameNode);
    if (frameNode->GetNodeStatus() == NodeStatus::NORMAL_NODE) {
        PLATFORM_LOGI("Frame node status is normal.");
        return;
    }

    PLATFORM_LOGI("OnMountToParentDone.");
    auto wantWrap = GetWantWrap();
    CHECK_NULL_VOID(wantWrap);
    UpdateWant(wantWrap);
    SetWantWrap(nullptr);
}

void SecurityUIExtensionPattern::RegisterVisibleAreaChange()
{
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    auto callback = [weak = WeakClaim(this)](bool visible, double ratio) {
        auto uiExtension = weak.Upgrade();
        CHECK_NULL_VOID(uiExtension);
        uiExtension->OnVisibleChange(visible);
    };
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    std::vector<double> ratioList = { 0.0 };
    pipeline->AddVisibleAreaChangeNode(host, ratioList, callback, false);
}

void SecurityUIExtensionPattern::HandleTouchEvent(const TouchEventInfo& info)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto focusHub = host->GetFocusHub();
    CHECK_NULL_VOID(focusHub);
    focusHub->RequestFocusImmediately();
}

void SecurityUIExtensionPattern::OnLanguageConfigurationUpdate()
{
    CHECK_NULL_VOID(sessionWrapper_);
    sessionWrapper_->NotifyConfigurationUpdate();
}

void SecurityUIExtensionPattern::OnColorConfigurationUpdate()
{
    CHECK_NULL_VOID(sessionWrapper_);
    sessionWrapper_->NotifyConfigurationUpdate();
}

int32_t SecurityUIExtensionPattern::GetSessionId()
{
    return sessionWrapper_ ? sessionWrapper_->GetSessionId() : 0;
}

int32_t SecurityUIExtensionPattern::GetUiExtensionId()
{
    return uiExtensionId_;
}

int32_t SecurityUIExtensionPattern::GetNodeId()
{
    auto host = GetHost();
    return host ? host->GetId() : -1;
}

int32_t SecurityUIExtensionPattern::GetInstanceId()
{
    return instanceId_;
}

void SecurityUIExtensionPattern::DispatchOriginAvoidArea(
    const Rosen::AvoidArea& avoidArea, uint32_t type, WindowSizeChangeReason reason)
{
    CHECK_NULL_VOID(sessionWrapper_);
    sessionWrapper_->NotifyOriginAvoidArea(avoidArea, type, reason);
}

void SecurityUIExtensionPattern::SetWantWrap(
    const RefPtr<OHOS::Ace::WantWrap>& wantWrap)
{
    if (hasAttachContext_) {
        UpdateWant(wantWrap);
    } else {
        curWant_ = wantWrap;
    }
}

RefPtr<OHOS::Ace::WantWrap> SecurityUIExtensionPattern::GetWantWrap()
{
    return curWant_;
}

int64_t SecurityUIExtensionPattern::WrapExtensionAbilityId(
    int64_t extensionOffset, int64_t abilityId)
{
    return uiExtensionId_ * extensionOffset + abilityId;
}

void SecurityUIExtensionPattern::DumpInfo()
{
    UIEXT_LOGI("Dump SecurityUEC Info In String Format");
    DumpLog::GetInstance().AddDesc(std::string("UecType: ").append("SecurityUIExtensionComponent"));
    DumpLog::GetInstance().AddDesc(std::string("persistentId: ").append(std::to_string(GetSessionId())));
    std::string eventProxyStr = "[]";
    if (platformEventProxy_) {
        eventProxyStr = platformEventProxy_->GetCurEventProxyToString();
    }
    DumpLog::GetInstance().AddDesc(std::string("eventProxy: ").append(eventProxyStr));
    ContainerScope dpiScope(instanceId_);
    auto dpiContext = PipelineBase::GetCurrentContext();
    DumpLog::GetInstance().AddDesc(std::string("dpiFollowStrategy: ")
        .append(std::to_string(static_cast<int32_t>(dpiFollowStrategy_))));
    DumpLog::GetInstance().AddDesc(std::string("isDpiFollowStrategySet: ")
        .append(std::to_string(isDpiFollowStrategySet_)));
    DumpLog::GetInstance().AddDesc(std::string("uiExtensionDpiFollowHost: ")
        .append(std::to_string(dpiContext ? static_cast<int32_t>(dpiContext->GetUIExtensionDensityFollowHost()) : -1)));
    DumpLog::GetInstance().AddDesc(std::string("dpiFollowStrategyEffective: ")
        .append(std::to_string(static_cast<int32_t>(GetEffectiveDpiFollowStrategy()))));
    DumpLog::GetInstance().AddDesc(std::string("brandColorStr: ").append(brandColorStr_)
        .append(", lastSentBrandColorStr: ").append(lastSentBrandColorStr_).append(", isUeaConnecting: ")
        .append(std::to_string(isUeaConnecting_)));
}

void SecurityUIExtensionPattern::DumpInfo(std::unique_ptr<JsonValue>& json)
{
    CHECK_NULL_VOID(json);
    UIEXT_LOGI("Dump SecurityUEC Info In Json Format");
    json->Put("UecType: ", "SecurityUIExtensionComponent");
    json->Put("persistentId: ", std::to_string(GetSessionId()).c_str());
    std::string eventProxyStr = "[]";
    if (platformEventProxy_) {
        eventProxyStr = platformEventProxy_->GetCurEventProxyToString();
    }
    json->Put("eventProxy: ", eventProxyStr.c_str());
    ContainerScope dpiScope(instanceId_);
    auto dpiContext = PipelineBase::GetCurrentContext();
    json->Put("dpiFollowStrategy: ", std::to_string(static_cast<int32_t>(dpiFollowStrategy_)).c_str());
    json->Put("isDpiFollowStrategySet: ", std::to_string(isDpiFollowStrategySet_).c_str());
    json->Put("uiExtensionDpiFollowHost: ",
        std::to_string(dpiContext ? static_cast<int32_t>(dpiContext->GetUIExtensionDensityFollowHost()) : -1).c_str());
    json->Put("dpiFollowStrategyEffective: ",
        std::to_string(static_cast<int32_t>(GetEffectiveDpiFollowStrategy())).c_str());
    json->Put("brandColorStr: ", brandColorStr_.c_str());
    json->Put("lastSentBrandColorStr: ", lastSentBrandColorStr_.c_str());
    json->Put("isUeaConnecting: ", std::to_string(isUeaConnecting_).c_str());
}

const char* SecurityUIExtensionPattern::ToString(AbilityState state)
{
    switch (state) {
        case AbilityState::FOREGROUND:
            return "FOREGROUND";
        case AbilityState::BACKGROUND:
            return "BACKGROUND";
        case AbilityState::DESTRUCTION:
            return "DESTRUCTION";
        case AbilityState::NONE:
        default:
            return "NONE";
    }
}

void SecurityUIExtensionPattern::Initialize()
{
    if (hasInitialized_) {
        return;
    }
    SessionCreateParam sessionCreateParam;
    sessionCreateParam.hostPattern = WeakClaim(this);
    sessionCreateParam.instanceId = instanceId_;
    sessionCreateParam.isTransferringCaller = isTransferringCaller_;
    sessionWrapper_ =
        SessionWrapperFactory::CreateSessionWrapper(SessionType::SECURITY_UI_EXTENSION_ABILITY, sessionCreateParam);
    accessibilitySessionAdapter_ = AceType::MakeRefPtr<AccessibilitySessionAdapterUIExtension>(sessionWrapper_);
    hasInitialized_ = true;
}

void SecurityUIExtensionPattern::InitializeAccessibility()
{
    if (accessibilityChildTreeCallback_ != nullptr) {
        return;
    }
    ContainerScope scope(instanceId_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto ngPipeline = host->GetContextRefPtr();
    CHECK_NULL_VOID(ngPipeline);
    auto frontend = ngPipeline->GetFrontend();
    CHECK_NULL_VOID(frontend);
    auto accessibilityManager = frontend->GetAccessibilityManager();
    CHECK_NULL_VOID(accessibilityManager);
    auto frameNode = frameNode_.Upgrade();
    CHECK_NULL_VOID(frameNode);
    int64_t accessibilityId = frameNode->GetAccessibilityId();
    accessibilityChildTreeCallback_ = std::make_shared<PlatformAccessibilityChildTreeCallback>(
        WeakClaim(this), accessibilityId);
    CHECK_NULL_VOID(accessibilityChildTreeCallback_);
    auto realHostWindowId = ngPipeline->GetRealHostWindowId();
    if (accessibilityManager->IsRegister()) {
        accessibilityChildTreeCallback_->OnRegister(
            realHostWindowId, accessibilityManager->GetTreeId());
    }
    UIEXT_LOGI("SecurityUIExtension: %{public}" PRId64 " register child tree, realHostWindowId: %{public}u",
        accessibilityId, realHostWindowId);
    accessibilityManager->RegisterAccessibilityChildTreeCallback(accessibilityId, accessibilityChildTreeCallback_);
}

void SecurityUIExtensionPattern::OnAccessibilityChildTreeRegister(
    uint32_t windowId, int32_t treeId, int64_t accessibilityId) const
{
    UIEXT_LOGI("treeId: %{public}d, id: %{public}" PRId64, treeId, accessibilityId);
    if (sessionWrapper_ == nullptr) {
        UIEXT_LOGI("sessionWrapper_ is null");
        return;
    }
    sessionWrapper_->TransferAccessibilityChildTreeRegister(windowId, treeId, accessibilityId);
}

void SecurityUIExtensionPattern::OnAccessibilityChildTreeDeregister() const
{
    UIEXT_LOGI("deregister accessibility child tree");
    if (sessionWrapper_ == nullptr) {
        UIEXT_LOGI("sessionWrapper_ is null");
        return;
    }
    sessionWrapper_->TransferAccessibilityChildTreeDeregister();
}

void SecurityUIExtensionPattern::OnSetAccessibilityChildTree(int32_t childWindowId, int32_t childTreeId)
{
    auto frameNode = frameNode_.Upgrade();
    CHECK_NULL_VOID(frameNode);
    auto accessibilityProperty = frameNode->GetAccessibilityProperty<AccessibilityProperty>();
    CHECK_NULL_VOID(accessibilityProperty);
    accessibilityProperty->SetChildWindowId(childWindowId);
    accessibilityProperty->SetChildTreeId(childTreeId);
}

void SecurityUIExtensionPattern::OnAccessibilityDumpChildInfo(
    const std::vector<std::string>& params, std::vector<std::string>& info) const
{
    UIEXT_LOGI("dump accessibility child info");
    if (sessionWrapper_ == nullptr) {
        UIEXT_LOGI("sessionWrapper_ is null");
        return;
    }
    sessionWrapper_->TransferAccessibilityDumpChildInfo(params, info);
}

void SecurityUIExtensionPattern::ResetAccessibilityChildTreeCallback()
{
    CHECK_NULL_VOID(accessibilityChildTreeCallback_);
    auto accessibilityId = accessibilityChildTreeCallback_->GetAccessibilityId();
    auto host = GetHost();
    auto instanceId = host ? host->GetInstanceId() : instanceId_;
    ContainerScope scope(instanceId);
    auto ngPipeline = NG::PipelineContext::GetCurrentContext();
    if (ngPipeline) {
        auto frontend = ngPipeline->GetFrontend();
        auto mainAccessibilityManager = frontend ? frontend->GetAccessibilityManager() : nullptr;
        // Resolve the manager by node so a callback registered on a componentized sub
        // accessibility manager is deregistered from the same manager (the registry lookup
        // falls back to this main manager when no binding is found).
        auto accessibilityManager = (host && mainAccessibilityManager)
            ? mainAccessibilityManager->GetAccessibilityManagerForNode(host)
            : mainAccessibilityManager;
        if (accessibilityManager) {
            accessibilityManager->DeregisterAccessibilityChildTreeCallback(accessibilityId);
        } else {
            TAG_LOGW(AceLogTag::ACE_ACCESSIBILITY, "accessibilityManager is nullptr, instanceId: %{public}d",
                instanceId);
        }
    } else {
        TAG_LOGW(AceLogTag::ACE_ACCESSIBILITY, "pipeline of instanceId: %{public}d is nullptr, "
            "skip deregister child tree callback",
            instanceId);
    }
    // Always release the callback so the following InitializeAccessibility can rebuild it and
    // re-notify UEA even when the owning manager is temporarily unresolvable.
    accessibilityChildTreeCallback_.reset();
}

void SecurityUIExtensionPattern::ResetAccessibilityChildTreeCallback(int32_t instanceId)
{
    CHECK_NULL_VOID(accessibilityChildTreeCallback_);
    auto accessibilityId = accessibilityChildTreeCallback_->GetAccessibilityId();
    auto host = GetHost();
    ContainerScope scope(instanceId);
    auto pipeline = PipelineContext::GetContextByContainerId(instanceId);
    if (pipeline) {
        auto frontend = pipeline->GetFrontend();
        auto mainAccessibilityManager = frontend ? frontend->GetAccessibilityManager() : nullptr;
        // Align with the no-arg overload: resolve the owning manager by node so a callback
        // registered on a componentized sub accessibility manager (possible for a component
        // inside an exported subtree of the old window) is deregistered from the same manager.
        // The registry lookup falls back to this old main manager when no binding is found.
        auto accessibilityManager = (host && mainAccessibilityManager)
            ? mainAccessibilityManager->GetAccessibilityManagerForNode(host)
            : mainAccessibilityManager;
        if (accessibilityManager) {
            accessibilityManager->DeregisterAccessibilityChildTreeCallback(accessibilityId);
        } else {
            TAG_LOGW(AceLogTag::ACE_ACCESSIBILITY, "mainAccessibilityManager is nullptr, instanceId: %{public}d",
                instanceId);
        }
    } else {
        TAG_LOGW(AceLogTag::ACE_ACCESSIBILITY, "pipeline of instanceId: %{public}d is nullptr, "
            "skip deregister child tree callback",
            instanceId);
    }
    accessibilityChildTreeCallback_.reset();
}

void SecurityUIExtensionPattern::RegisterEventProxyFlagCallback()
{
    RegisterUIExtBusinessConsumeCallback(UIContentBusinessCode::EVENT_PROXY,
        [weak = WeakClaim(this)](const AAFwk::Want& data) -> int32_t {
            auto pattern = weak.Upgrade();
            CHECK_NULL_RETURN(pattern, -1);
            std::string type = "";
            int32_t eventFlags = 0;
            if (data.HasParameter("type")) {
                type = data.GetStringParam("type");
            }
            if (type == "OccupyEvents") {
                if (data.HasParameter("eventFlags")) {
                    eventFlags = data.GetIntParam("eventFlags", 0);
                }
                pattern->SetEventProxyFlag(eventFlags);
                return 0;
            } else {
                return -1;
            }
        });
}

int32_t SecurityUIExtensionPattern::GetInstanceIdFromHost() const
{
    auto instanceId = GetHostInstanceId();
    if (instanceId != instanceId_) {
        UIEXT_LOGW("SecurityUIExtension pattern instanceId %{public}d not equal frame node instanceId %{public}d",
            instanceId_, instanceId);
    }
    return instanceId;
}

bool SecurityUIExtensionPattern::SendBusinessDataSyncReply(
    UIContentBusinessCode code, const AAFwk::Want& data, AAFwk::Want& reply, RSSubsystemId subSystemId)
{
    CHECK_NULL_RETURN(sessionWrapper_, false);
    UIEXT_LOGI("SecurityUIExtension SendBusinessDataSyncReply businessCode=%{public}u.", code);
    return sessionWrapper_->SendBusinessDataSyncReply(code, data, reply, subSystemId);
}

bool SecurityUIExtensionPattern::SendBusinessData(
    UIContentBusinessCode code, const AAFwk::Want& data, BusinessDataSendType type, RSSubsystemId subSystemId)
{
    CHECK_NULL_RETURN(sessionWrapper_, false);
    UIEXT_LOGD("SecurityUIExtension SendBusinessData businessCode=%{public}u.", code);
    return sessionWrapper_->SendBusinessData(code, data, type, subSystemId);
}

void SecurityUIExtensionPattern::OnUIExtBusinessReceiveReply(
    UIContentBusinessCode code, const AAFwk::Want& data, std::optional<AAFwk::Want>& reply)
{
    UIEXT_LOGI("SecurityUIExtension OnUIExtBusinessReceiveReply businessCode=%{public}u.", code);
    auto it = businessDataUECConsumeReplyCallbacks_.find(code);
    if (it == businessDataUECConsumeReplyCallbacks_.end()) {
        return;
    }
    auto callback = it->second;
    CHECK_NULL_VOID(callback);
    callback(data, reply);
}

void SecurityUIExtensionPattern::OnUIExtBusinessReceive(
    UIContentBusinessCode code, const AAFwk::Want& data)
{
    UIEXT_LOGI("SecurityUIExtension OnUIExtBusinessReceive businessCode=%{public}u.", code);
    auto it = businessDataUECConsumeCallbacks_.find(code);
    if (it == businessDataUECConsumeCallbacks_.end()) {
        return;
    }
    auto callback = it->second;
    CHECK_NULL_VOID(callback);
    callback(data);
}

void SecurityUIExtensionPattern::RegisterUIExtBusinessConsumeReplyCallback(
    UIContentBusinessCode code, BusinessDataUECConsumeReplyCallback callback)
{
    UIEXT_LOGI("SecurityUIExtension RegisterUIExtBusinessConsumeReplyCallback businessCode=%{public}u.", code);
    businessDataUECConsumeReplyCallbacks_.try_emplace(code, callback);
}

void SecurityUIExtensionPattern::RegisterUIExtBusinessConsumeCallback(
    UIContentBusinessCode code, BusinessDataUECConsumeCallback callback)
{
    UIEXT_LOGI("SecurityUIExtension RegisterUIExtBusinessConsumeCallback businessCode=%{public}u.", code);
    businessDataUECConsumeCallbacks_.try_emplace(code, callback);
}

bool SecurityUIExtensionPattern::IsAncestorNodeGeometryChange(FrameNodeChangeInfoFlag flag)
{
    return ((flag & FRAME_NODE_CHANGE_GEOMETRY_CHANGE) == FRAME_NODE_CHANGE_GEOMETRY_CHANGE);
}

bool SecurityUIExtensionPattern::IsAncestorNodeTransformChange(FrameNodeChangeInfoFlag flag)
{
    return ((flag & FRAME_NODE_CHANGE_TRANSFORM_CHANGE) == FRAME_NODE_CHANGE_TRANSFORM_CHANGE);
}

void SecurityUIExtensionPattern::OnFrameNodeChanged(FrameNodeChangeInfoFlag flag)
{
    if (!(IsAncestorNodeTransformChange(flag) || IsAncestorNodeGeometryChange(flag))) {
        return;
    }
    TransferAccessibilityRectInfo();
}

AccessibilityParentRectInfo SecurityUIExtensionPattern::GetAccessibilityRectInfo() const
{
    ACE_SCOPED_TRACE("GetAccessibilityRectInfo");
    AccessibilityParentRectInfo rectInfo;
    auto host = GetHost();
    CHECK_NULL_RETURN(host, rectInfo);
    auto pipeline = host->GetContextRefPtr();
    if (pipeline) {
        auto accessibilityManager = pipeline->GetAccessibilityManager();
        if (accessibilityManager) {
            return accessibilityManager->GetTransformRectInfoRelativeToWindow(host, pipeline);
        }
    }
    auto rect = host->GetTransformRectRelativeToWindow(true);
    VectorF finalScale = host->GetTransformScaleRelativeToWindow();
    rectInfo.left = static_cast<int32_t>(rect.Left());
    rectInfo.top = static_cast<int32_t>(rect.Top());
    rectInfo.scaleX = finalScale.x;
    rectInfo.scaleY = finalScale.y;
    return rectInfo;
}

// Once enter this function, must calculate and transfer data to provider
void SecurityUIExtensionPattern::TransferAccessibilityRectInfo(bool isForce)
{
    if (!(isForce || AceApplicationInfo::GetInstance().IsAccessibilityEnabled())) {
        return;
    }
    auto parentRectInfo = GetAccessibilityRectInfo();
    AAFwk::Want data;
    data.SetParam("left", parentRectInfo.left);
    data.SetParam("top", parentRectInfo.top);
    data.SetParam("scaleX", parentRectInfo.scaleX);
    data.SetParam("scaleY", parentRectInfo.scaleY);
    data.SetParam("centerX", parentRectInfo.rotateTransform.centerX);
    data.SetParam("centerY", parentRectInfo.rotateTransform.centerY);
    data.SetParam("innerCenterX", parentRectInfo.rotateTransform.innerCenterX);
    data.SetParam("innerCenterY", parentRectInfo.rotateTransform.innerCenterY);
    data.SetParam("rotateDegree", parentRectInfo.rotateTransform.rotateDegree);
    UIEXT_LOGI("SecUEC Transform rect param[scaleX:%{public}f, scaleY:%{public}f],"
        "rotateDegree: %{public}d.", parentRectInfo.scaleX, parentRectInfo.scaleY,
        parentRectInfo.rotateTransform.rotateDegree);
    SendBusinessData(UIContentBusinessCode::TRANSFORM_PARAM, data, BusinessDataSendType::ASYNC);
}

void SecurityUIExtensionPattern::UpdateWMSUIExtProperty(UIContentBusinessCode code, const AAFwk::Want& data,
    RSSubsystemId subSystemId, const UIExtOptions& options)
{
    if (state_ != AbilityState::FOREGROUND && !options.isSendBackground) {
        UIEXT_LOGI("SecUEC UpdateWMSUIExtProperty state=%{public}s.", ToString(state_));
        return;
    }
    SendBusinessData(code, data, BusinessDataSendType::ASYNC, subSystemId);
}

void SecurityUIExtensionPattern::NotifyBrandColorChangeToUEA(
    int32_t instanceId, const std::string& brandColorStr)
{
    CHECK_NULL_VOID(sessionWrapper_);
    if (state_ != AbilityState::FOREGROUND || !isUeaConnecting_) {
        PLATFORM_LOGW("NotifyBrandColorChangeToUEA: skip, "
            "state=%{public}d, isUeaConnecting=%{public}d",
            static_cast<int32_t>(state_), isUeaConnecting_);
        return;
    }
    if (!brandColorStr.empty()) {
        auto brandColor = Color::FromString(brandColorStr);
        if (brandColor.GetAlpha() == 0) {
            PLATFORM_LOGW("NotifyBrandColorChangeToUEA: brandColor is transparent, skip, "
                "instanceId=%{public}d, brandColorStr=%{public}s",
                instanceId, brandColorStr.c_str());
            return;
        }
    }
    if (brandColorStr == lastSentBrandColorStr_) {
        PLATFORM_LOGI("NotifyBrandColorChangeToUEA: brandColorStr not changed, skip, "
            "instanceId=%{public}d, brandColorStr=%{public}s",
            instanceId, brandColorStr.c_str());
        return;
    }
    AAFwk::Want want;
    want.SetParam(BRAND_COLOR_KEY, brandColorStr);
    PLATFORM_LOGI("NotifyBrandColorChangeToUEA: instanceId=%{public}d, "
        "brandColorStr=%{public}s, sessionId=%{public}d",
        instanceId, brandColorStr.c_str(), GetSessionId());
    sessionWrapper_->SendBusinessData(
        UIContentBusinessCode::NOTIFY_BRAND_COLOR_CHANGE, want,
        BusinessDataSendType::ASYNC, RSSubsystemId::ABILITY_UIEXT);
    lastSentBrandColorStr_ = brandColorStr;
}

void SecurityUIExtensionPattern::NotifyBrandColorChange(int32_t instanceId)
{
    auto brandColorStr = GetBrandColorStr();
    NotifyBrandColorChangeToUEA(instanceId, brandColorStr);
    brandColorStr_ = brandColorStr;
}

std::string SecurityUIExtensionPattern::ResolveBrandColor(int32_t themeScopeId) const
{
    auto brandColor = TokenThemeStorage::GetInstance()->ResolveBrandColor(themeScopeId);
    if (!brandColor.has_value()) {
        PLATFORM_LOGW("ResolveBrandColor: themeColors is null, "
                "themeScopeId=%{public}d, instanceId=%{public}d",
            themeScopeId, instanceId_);
        return DEFAULT_BRAND_COLOR_STR;
    }
    if (brandColor.value().GetAlpha() == 0) {
        PLATFORM_LOGW("ResolveBrandColor: brandColor is transparent, "
            "instanceId=%{public}d, brandColorStr=%{public}s, fromTheme=1",
            instanceId_, brandColor.value().ToString().c_str());
        return DEFAULT_BRAND_COLOR_STR;
    }
    PLATFORM_LOGI("ResolveBrandColor: instanceId=%{public}d, brandColorStr=%{public}s, fromTheme=1",
        instanceId_, brandColor.value().ToString().c_str());
    return brandColor.value().ToString();
}

std::string SecurityUIExtensionPattern::GetBrandColorStr() const
{
    auto hostNode = GetHost();
    int32_t themeScopeId = hostNode ? hostNode->GetThemeScopeId() : 0;
    return ResolveBrandColor(themeScopeId);
}

bool SecurityUIExtensionPattern::OnThemeScopeUpdate(int32_t themeScopeId)
{
    PLATFORM_LOGI("OnThemeScopeUpdate: themeScopeId=%{public}d, instanceId=%{public}d, sessionId=%{public}d",
        themeScopeId, instanceId_, GetSessionId());
    brandColorStr_ = ResolveBrandColor(themeScopeId);
    NotifyBrandColorChangeToUEA(instanceId_, brandColorStr_);
    return true;
}
} // namespace OHOS::Ace::NG
