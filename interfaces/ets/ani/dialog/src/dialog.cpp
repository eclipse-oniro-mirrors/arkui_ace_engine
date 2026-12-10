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

#include <ani.h>
#include <array>
#include <functional>
#include <string>

#include "dialog_controller.h"
#include "dialog_params.h"
#include "prompt_action_params.h"
#include "prompt_action_utils.h"

#include "base/subwindow/subwindow_manager.h"
#include "core/common/ace_engine.h"
#include "core/common/ace_application_info.h"
#include "core/common/container.h"
#include "core/common/container_scope.h"
#include "core/components_ng/pattern/overlay/dialog_manager.h"
#include "core/components_ng/pattern/overlay/dialog_manager_static.h"
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "core/interfaces/native/ani/frame_node_peer_impl.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "frameworks/base/error/error_code.h"
#include "frameworks/base/utils/utils.h"

using OHOS::Ace::FrameNodePeer;
using OHOS::Ace::Ani::GetErrorMsg;
using OHOS::Ace::Ani::GetErrorObject;

namespace OHOS::Ace::Ani {

namespace {

ani_object RejectNewPromise(ani_env* env, const std::string& message, int32_t errorCode)
{
    ani_resolver deferred = nullptr;
    ani_object result = {};
    ani_status status = env->Promise_New(&deferred, &result);
    if (status != ANI_OK) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "[ANI] Promise_New fail. status: %{public}d", status);
        return result;
    }
    std::string errorMsg = GetErrorMsg(errorCode) + message;
    ani_error error = GetErrorObject(env, errorMsg, errorCode);
    status = env->PromiseResolver_Reject(deferred, error);
    if (status != ANI_OK) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Reject fail. status: %{public}d", status);
    }
    return result;
}

void RejectContextPromise(ani_env* env, std::shared_ptr<DialogAsyncContext>& asyncContext,
    const std::string& message, int32_t errorCode)
{
    if (asyncContext == nullptr || !asyncContext->deferred) {
        return;
    }
    ani_env* promiseEnv = nullptr;
    ani_status status = asyncContext->vm->GetEnv(ANI_VERSION_1, &promiseEnv);
    if (status != ANI_OK || promiseEnv == nullptr) {
        TAG_LOGE(AceLogTag::ACE_DIALOG, "[ANI] GetEnv fail. status: %{public}d", status);
        return;
    }
    std::string errorMsg = GetErrorMsg(errorCode) + message;
    ani_error error = GetErrorObject(promiseEnv, errorMsg, errorCode);
    status = promiseEnv->PromiseResolver_Reject(asyncContext->deferred, error);
    if (status != ANI_OK) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "[ANI] PromiseResolver_Reject fail. status: %{public}d", status);
    }
    asyncContext->deferred = nullptr;
}

bool GetContentNode(ani_env* env, ani_long content, WeakPtr<NG::UINode>& contentNode)
{
    FrameNodePeer* peerNode = (FrameNodePeer*)content;
    auto frameNode = FrameNodePeer::GetFrameNodeByPeer(peerNode);
    CHECK_NULL_RETURN(frameNode, false);
    contentNode = OHOS::Ace::AceType::WeakClaim(OHOS::Ace::AceType::RawPtr(frameNode));
    return true;
}

} // namespace

static void PostDialogShowTask(ani_env* env, std::shared_ptr<DialogAsyncContext>& asyncContext,
    const OHOS::Ace::DialogProperties& dialogProps, std::function<void(int32_t, int32_t)>& finishCallback)
{
    auto instanceId = asyncContext->instanceId;
    ContainerScope scope(instanceId);
    auto pipelineContext = NG::PipelineContext::GetCurrentContext();
    if (pipelineContext == nullptr) {
        RejectContextPromise(env, asyncContext, "Internal error.", ERROR_CODE_INTERNAL_ERROR);
        return;
    }
    auto overlayManager = pipelineContext->GetOverlayManager();
    auto task = [dialogProps, instanceId, callback = std::move(finishCallback)](
                    const RefPtr<NG::OverlayManager>& overlayManager) mutable {
        CHECK_NULL_VOID(overlayManager);
        auto container = AceEngine::Get().GetContainer(instanceId);
        CHECK_NULL_VOID(container);
        if (container->IsSubContainer()) {
            auto parentContainerId = SubwindowManager::GetInstance()->GetParentContainerId(instanceId);
            container = AceEngine::Get().GetContainer(parentContainerId);
            CHECK_NULL_VOID(container);
        }
        if (!dialogProps.isShowInSubWindow) {
            overlayManager->ShowDialogWithErrorCallback(
                dialogProps, nullptr, AceApplicationInfo::GetInstance().IsRightToLeft(), std::move(callback));
            return;
        }
        auto dialog = SubwindowManager::GetInstance()->ShowDialogNG(dialogProps, nullptr, std::move(callback));
        CHECK_NULL_VOID(dialog);
        if (dialogProps.isModal && !container->IsUIExtensionWindow()) {
            auto mask = overlayManager->SetDialogMask(dialogProps);
            CHECK_NULL_VOID(mask);
            overlayManager->SetMaskNodeId(dialog->GetId(), mask->GetId());
        }
    };
    if (dialogProps.dialogLevelMode == LevelMode::EMBEDDED) {
        NG::DialogManager::ShowInEmbeddedOverlay(
            std::move(task), "ArkUIDialogShow", dialogProps.dialogLevelUniqueId);
    } else {
        pipelineContext->GetTaskExecutor()->PostTask(
            [task, weak = WeakPtr<NG::OverlayManager>(overlayManager)]() mutable {
                task(weak.Upgrade());
            },
            TaskExecutor::TaskType::UI, "ArkUIDialogShow");
    }
}

static void PostCustomDialogShowTask(ani_env* env, std::shared_ptr<DialogAsyncContext>& asyncContext,
    const OHOS::Ace::DialogProperties& dialogProps, std::function<void(int32_t, int32_t)>& finishCallback)
{
    auto instanceId = asyncContext->instanceId;
    ContainerScope scope(instanceId);
    auto pipelineContext = NG::PipelineContext::GetCurrentContext();
    if (pipelineContext == nullptr) {
        RejectContextPromise(env, asyncContext, "Internal error.", ERROR_CODE_INTERNAL_ERROR);
        return;
    }
    auto overlayManager = pipelineContext->GetOverlayManager();
    auto task = [dialogProps, instanceId, callback = std::move(finishCallback)](
                    const RefPtr<NG::OverlayManager>& overlayManager) mutable {
        CHECK_NULL_VOID(overlayManager);
        auto container = AceEngine::Get().GetContainer(instanceId);
        CHECK_NULL_VOID(container);
        if (container->IsSubContainer()) {
            auto parentContainerId = SubwindowManager::GetInstance()->GetParentContainerId(instanceId);
            container = AceEngine::Get().GetContainer(parentContainerId);
            CHECK_NULL_VOID(container);
        }
        if (dialogProps.isShowInSubWindow) {
            auto dialog = SubwindowManager::GetInstance()->OpenCustomDialogNG(dialogProps, std::move(callback));
            CHECK_NULL_VOID(dialog);
            if (dialogProps.isModal && !container->IsUIExtensionWindow()) {
                auto mask = overlayManager->SetDialogMask(dialogProps);
                CHECK_NULL_VOID(mask);
                overlayManager->SetMaskNodeId(dialog->GetId(), mask->GetId());
            }
        } else {
            overlayManager->OpenCustomDialogWithErrorCallback(dialogProps, std::move(callback));
        }
    };
    if (dialogProps.dialogLevelMode == LevelMode::EMBEDDED) {
        NG::DialogManager::ShowInEmbeddedOverlay(
            std::move(task), "ArkUIDialogOpenCustom", dialogProps.dialogLevelUniqueId);
    } else {
        pipelineContext->GetTaskExecutor()->PostTask(
            [task = std::move(task), weak = WeakPtr<NG::OverlayManager>(overlayManager)]() mutable {
                task(weak.Upgrade());
            },
            TaskExecutor::TaskType::UI, "ArkUIDialogOpenCustom");
    }
}

static ani_object PresentDialog(ani_env* env, ani_object options, ani_object optionsInternal)
{
    TAG_LOGD(AceLogTag::ACE_DIALOG, "[ANI] presentDialog enter.");
    OHOS::Ace::DialogProperties dialogProps;
    dialogProps.isDialogNapiCall = true;

    auto asyncContext = std::make_shared<DialogAsyncContext>();
    ani_status status = env->GetVM(&asyncContext->vm);
    if (status != ANI_OK || asyncContext->vm == nullptr) {
        TAG_LOGE(AceLogTag::ACE_DIALOG, "[ANI] GetVM fail. status: %{public}d", status);
        return nullptr;
    }
    asyncContext->instanceId = OHOS::Ace::Container::CurrentIdSafely();
    ani_object result = {};
    status = env->Promise_New(&asyncContext->deferred, &result);
    if (status != ANI_OK) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "[ANI] Promise_New fail. status: %{public}d", status);
    }

    if (IsUndefinedObject(env, options) || !GetDialogStyleOptions(env, options, dialogProps)) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "Parse dialog style options fail.");
        RejectContextPromise(env, asyncContext, "The type of parameters is incorrect.", ERROR_CODE_PARAM_INVALID);
        return result;
    }
    GetDialogBaseOptionsInternal(env, optionsInternal, dialogProps);

    auto finishCallback = GetPresentDialogPromise(asyncContext);
    PostDialogShowTask(env, asyncContext, dialogProps, finishCallback);
    return result;
}

static ani_object PresentCustomDialogContent(ani_env* env, ani_long content, ani_object options,
    ani_object optionsInternal)
{
    TAG_LOGD(AceLogTag::ACE_DIALOG, "[ANI] presentCustomDialog1 enter.");
    WeakPtr<NG::UINode> nodeWk;
    if (!GetContentNode(env, content, nodeWk)) {
        return RejectNewPromise(env, "The ComponentContent is incorrect.", ERROR_CODE_DIALOG_CONTENT_ERROR);
    }

    OHOS::Ace::DialogProperties dialogProps;
    dialogProps.isUserCreatedDialog = true;
    dialogProps.isDialogNapiCall = true;
    dialogProps.customStyle = false;
    dialogProps.contentNode = nodeWk;

    auto asyncContext = std::make_shared<DialogAsyncContext>();
    ani_status status = env->GetVM(&asyncContext->vm);
    if (status != ANI_OK || asyncContext->vm == nullptr) {
        TAG_LOGE(AceLogTag::ACE_DIALOG, "[ANI] GetVM fail. status: %{public}d", status);
        return nullptr;
    }
    asyncContext->instanceId = OHOS::Ace::Container::CurrentIdSafely();
    ani_object result = {};
    status = env->Promise_New(&asyncContext->deferred, &result);
    if (status != ANI_OK) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "[ANI] Promise_New fail. status: %{public}d", status);
    }

    if (IsUndefinedObject(env, options) || !GetDialogCustomOptions(env, options, dialogProps)) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "Parse dialog custom options fail.");
        RejectContextPromise(env, asyncContext, "The type of parameters is incorrect.", ERROR_CODE_PARAM_INVALID);
        return result;
    }
    GetDialogBaseOptionsInternal(env, optionsInternal, dialogProps);

    auto finishCallback = GetPresentCustomDialogPromise(asyncContext);
    PostCustomDialogShowTask(env, asyncContext, dialogProps, finishCallback);
    return result;
}

static ani_object PresentCustomDialog(ani_env* env, ani_object builderOptions, ani_object options,
    ani_object optionsInternal)
{
    TAG_LOGD(AceLogTag::ACE_DIALOG, "[ANI] presentCustomDialog enter.");
    auto asyncContext = std::make_shared<DialogAsyncContext>();
    ani_status status = env->GetVM(&asyncContext->vm);
    if (status != ANI_OK || asyncContext->vm == nullptr) {
        TAG_LOGE(AceLogTag::ACE_DIALOG, "[ANI] GetVM fail. status: %{public}d", status);
        return nullptr;
    }
    asyncContext->instanceId = OHOS::Ace::Container::CurrentIdSafely();
    ani_object result = {};
    status = env->Promise_New(&asyncContext->deferred, &result);
    if (status != ANI_OK) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "[ANI] Promise_New fail. status: %{public}d", status);
    }

    OHOS::Ace::DialogProperties dialogProps;
    dialogProps.isUserCreatedDialog = true;
    dialogProps.isDialogNapiCall = true;
    dialogProps.customStyle = false;
    bool builderResult = GetCustomBuilder(env, builderOptions, dialogProps.customBuilder);
    bool builderWithIdResult = GetCustomBuilderWithId(env, builderOptions, dialogProps.customBuilderWithId);
    if (!builderResult && !builderWithIdResult) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "Parse dialog builder options fail.");
        RejectContextPromise(env, asyncContext, "The type of parameters is incorrect.", ERROR_CODE_PARAM_INVALID);
        return result;
    }
    GetDestroyCallback(env, builderOptions, dialogProps.destroyCallback);

    if (IsUndefinedObject(env, options) || !GetDialogCustomOptions(env, options, dialogProps)) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "Parse dialog custom options fail.");
        RejectContextPromise(env, asyncContext, "The type of parameters is incorrect.", ERROR_CODE_PARAM_INVALID);
        return result;
    }
    GetDialogBaseOptionsInternal(env, optionsInternal, dialogProps);

    auto finishCallback = GetPresentCustomDialogPromise(asyncContext);
    PostCustomDialogShowTask(env, asyncContext, dialogProps, finishCallback);
    return result;
}

static ani_object UpdateCustomDialog(ani_env* env, ani_long content, ani_object options)
{
    TAG_LOGD(AceLogTag::ACE_DIALOG, "[ANI] updateCustomDialog enter.");
    WeakPtr<NG::UINode> nodeWk;
    if (!GetContentNode(env, content, nodeWk)) {
        return RejectNewPromise(env, "The ComponentContent is incorrect.", ERROR_CODE_DIALOG_CONTENT_ERROR);
    }

    OHOS::Ace::DialogProperties dialogProps;
    auto asyncContext = std::make_shared<DialogAsyncContext>();
    ani_status status = env->GetVM(&asyncContext->vm);
    if (status != ANI_OK || asyncContext->vm == nullptr) {
        TAG_LOGE(AceLogTag::ACE_DIALOG, "[ANI] GetVM fail. status: %{public}d", status);
        return nullptr;
    }
    asyncContext->instanceId = OHOS::Ace::Container::CurrentIdSafely();
    ani_object result = {};
    status = env->Promise_New(&asyncContext->deferred, &result);
    if (status != ANI_OK) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "[ANI] Promise_New fail. status: %{public}d", status);
    }

    if (IsUndefinedObject(env, options) || !GetDialogBaseOptions(env, options, dialogProps)) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "Parse dialog base options fail.");
        RejectContextPromise(env, asyncContext, "The type of parameters is incorrect.", ERROR_CODE_PARAM_INVALID);
        return result;
    }
    dialogProps.isSysBlurStyle = false;

    auto finishCallback = GetUpdateDialogPromise(asyncContext);
    auto nodePtr = nodeWk.Upgrade();
    if (nodePtr == nullptr) {
        return RejectNewPromise(env, "The ComponentContent cannot be found.", ERROR_CODE_DIALOG_CONTENT_NOT_FOUND);
    }
    auto pipelineContext = nodePtr->GetContextWithCheck();
    if (pipelineContext == nullptr) {
        RejectContextPromise(env, asyncContext, "Internal error.", ERROR_CODE_INTERNAL_ERROR);
        return result;
    }
    auto overlayManager = pipelineContext->GetOverlayManager();
    auto task = [nodeWk, dialogProps, callback = std::move(finishCallback),
                 weak = WeakPtr<NG::OverlayManager>(overlayManager)]() mutable {
        auto overlayManager = weak.Upgrade();
        CHECK_NULL_VOID(overlayManager);
        overlayManager->UpdateCustomDialog(nodeWk, dialogProps, std::move(callback));
    };
    pipelineContext->GetTaskExecutor()->PostTask(std::move(task), TaskExecutor::TaskType::UI, "ArkUIDialogUpdate");
    return result;
}

static ani_object DismissCustomDialogContent(ani_env* env, ani_long content)
{
    TAG_LOGD(AceLogTag::ACE_DIALOG, "[ANI] dismissDialog1 enter.");
    WeakPtr<NG::UINode> nodeWk;
    if (!GetContentNode(env, content, nodeWk)) {
        return RejectNewPromise(env, "The ComponentContent is incorrect.", ERROR_CODE_DIALOG_CONTENT_ERROR);
    }

    auto asyncContext = std::make_shared<DialogAsyncContext>();
    ani_status status = env->GetVM(&asyncContext->vm);
    if (status != ANI_OK || asyncContext->vm == nullptr) {
        TAG_LOGE(AceLogTag::ACE_DIALOG, "[ANI] GetVM fail. status: %{public}d", status);
        return nullptr;
    }
    asyncContext->instanceId = OHOS::Ace::Container::CurrentIdSafely();
    ani_object result = {};
    status = env->Promise_New(&asyncContext->deferred, &result);
    if (status != ANI_OK) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "[ANI] Promise_New fail. status: %{public}d", status);
    }

    auto finishCallback = GetDismissDialogPromise(asyncContext);
    auto nodePtr = nodeWk.Upgrade();
    if (nodePtr == nullptr) {
        return RejectNewPromise(env, "The ComponentContent cannot be found.", ERROR_CODE_DIALOG_CONTENT_NOT_FOUND);
    }
    auto pipelineContext = nodePtr->GetContextWithCheck();
    if (pipelineContext == nullptr) {
        RejectContextPromise(env, asyncContext, "Internal error.", ERROR_CODE_INTERNAL_ERROR);
        return result;
    }
    NG::DialogManagerStatic::CloseCustomDialogStatic(nodeWk, std::move(finishCallback));
    return result;
}

static ani_object DismissDialog(ani_env* env, ani_int dialogId)
{
    TAG_LOGD(AceLogTag::ACE_DIALOG, "[ANI] dismissDialog enter.");
    int32_t dismissDialogId = static_cast<int32_t>(dialogId);

    auto asyncContext = std::make_shared<DialogAsyncContext>();
    ani_status status = env->GetVM(&asyncContext->vm);
    if (status != ANI_OK || asyncContext->vm == nullptr) {
        TAG_LOGE(AceLogTag::ACE_DIALOG, "[ANI] GetVM fail. status: %{public}d", status);
        return nullptr;
    }
    asyncContext->instanceId = OHOS::Ace::Container::CurrentIdSafely();
    ani_object result = {};
    status = env->Promise_New(&asyncContext->deferred, &result);
    if (status != ANI_OK) {
        TAG_LOGW(AceLogTag::ACE_DIALOG, "[ANI] Promise_New fail. status: %{public}d", status);
    }

    auto finishCallback = GetDismissDialogPromise(asyncContext);
    {
        auto instanceId = asyncContext->instanceId;
        ContainerScope scope(instanceId);
        auto pipelineContext = NG::PipelineContext::GetCurrentContext();
        if (pipelineContext == nullptr) {
            RejectContextPromise(env, asyncContext, "Internal error.", ERROR_CODE_INTERNAL_ERROR);
            return result;
        }
        auto overlayManager = pipelineContext->GetOverlayManager();
        auto task = [dismissDialogId, callback = std::move(finishCallback),
                     weak = WeakPtr<NG::OverlayManager>(overlayManager)]() mutable {
            auto overlayManager = weak.Upgrade();
            CHECK_NULL_VOID(overlayManager);
            overlayManager->CloseCustomDialog(dismissDialogId, std::move(callback));
            SubwindowManager::GetInstance()->CloseCustomDialogNG(dismissDialogId);
        };
        pipelineContext->GetTaskExecutor()->PostTask(
            std::move(task), TaskExecutor::TaskType::UI, "ArkUIDialogDismiss");
    }
    return result;
}

} // namespace OHOS::Ace::Ani

ANI_EXPORT ani_status ANI_Constructor(ani_vm *vm, uint32_t *result)
{
    TAG_LOGD(OHOS::Ace::AceLogTag::ACE_DIALOG, "Dialog ANI_Constructor start.");
    ani_env *env;
    ani_status status = vm->GetEnv(ANI_VERSION_1, &env);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "Dialog GetEnv fail. status: %{public}d", status);
        return ANI_ERROR;
    }

    ani_namespace ns;
    status = env->FindNamespace("@ohos.arkui.dialog.dialog", &ns);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "Dialog FindNamespace fail. status: %{public}d", status);
        return ANI_ERROR;
    }

    std::array methods = {
        ani_native_function {"presentDialog", nullptr, reinterpret_cast<void *>(OHOS::Ace::Ani::PresentDialog)},
        ani_native_function {"presentCustomDialog1", nullptr,
            reinterpret_cast<void *>(OHOS::Ace::Ani::PresentCustomDialogContent)},
        ani_native_function {"presentCustomDialog", nullptr,
            reinterpret_cast<void *>(OHOS::Ace::Ani::PresentCustomDialog)},
        ani_native_function {"updateCustomDialog", nullptr,
            reinterpret_cast<void *>(OHOS::Ace::Ani::UpdateCustomDialog)},
        ani_native_function {"dismissDialog1", nullptr,
            reinterpret_cast<void *>(OHOS::Ace::Ani::DismissCustomDialogContent)},
        ani_native_function {"dismissDialog", nullptr, reinterpret_cast<void *>(OHOS::Ace::Ani::DismissDialog)},
    };
    status = env->Namespace_BindNativeFunctions(ns, methods.data(), methods.size());
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "Dialog BindFunctions fail. status: %{public}d", status);
        return ANI_ERROR;
    }

    status = OHOS::Ace::Ani::BindDialogBaseController(env);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "Dialog BindDialogBaseController fail. status: %{public}d", status);
        return ANI_ERROR;
    }

    status = OHOS::Ace::Ani::BindDialogDismissalAction(env);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "Dialog BindDialogDismissalAction fail. status: %{public}d", status);
        return ANI_ERROR;
    }

    *result = ANI_VERSION_1;
    TAG_LOGD(OHOS::Ace::AceLogTag::ACE_DIALOG, "Dialog ANI_Constructor end.");
    return ANI_OK;
}
