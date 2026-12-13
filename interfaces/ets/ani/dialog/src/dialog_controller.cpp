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

#include "dialog_controller.h"

#include <ani.h>
#include <cstddef>
#include <string>

#include "core/common/container.h"
#include "core/interfaces/native/node/dialog_modifier.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "frameworks/core/components_ng/pattern/overlay/dialog_manager_static.h"
#include "prompt_action_params.h"

namespace OHOS::Ace::Ani {

void DialogBaseControllerImpl::SetDialogNode(const WeakPtr<NG::FrameNode> node)
{
    dialogNode_ = node;
    auto dialogNode = dialogNode_.Upgrade();
    CHECK_NULL_VOID(dialogNode);
    ACE_UINODE_TRACE(dialogNode);
    const auto* dialogInnerModifier = NG::NodeModifier::GetDialogInnerModifier();
    CHECK_NULL_VOID(dialogInnerModifier);
    dialogInnerModifier->setState(dialogNode);
    hasBind_ = true;
}

void DialogBaseControllerImpl::Close()
{
    if (dialogNode_.Invalid()) {
        return;
    }
    auto dialogNode = dialogNode_.Upgrade();
    CHECK_NULL_VOID(dialogNode);
    ACE_UINODE_TRACE(dialogNode);
    auto pipeline = dialogNode->GetContext();
    CHECK_NULL_VOID(pipeline);
    auto overlayManager = pipeline->GetOverlayManager();
    CHECK_NULL_VOID(overlayManager);
    overlayManager->CloseDialog(dialogNode);
}

PromptActionCommonState DialogBaseControllerImpl::GetState()
{
    PromptActionCommonState state = PromptActionCommonState::UNINITIALIZED;
    if (dialogNode_.Invalid()) {
        if (hasBind_) {
            return PromptActionCommonState::DISAPPEARED;
        }
        return state;
    }
    auto dialogNode = dialogNode_.Upgrade();
    CHECK_NULL_RETURN(dialogNode, state);
    ACE_UINODE_TRACE(dialogNode);
    const auto* dialogInnerModifier = NG::NodeModifier::GetDialogInnerModifier();
    CHECK_NULL_RETURN(dialogInnerModifier, state);
    state = dialogInnerModifier->getState(dialogNode, state);
    return state;
}

ani_long ANICreateDialogBaseController(ani_env* env, ani_object object)
{
    auto* dialogController = new DialogBaseControllerImpl();
    return reinterpret_cast<ani_long>(dialogController);
}

void ANIDialogBaseControllerClose(ani_env* env, ani_object object)
{
    ani_long nativePtr;
    ani_status status = env->Object_GetFieldByName_Long(object, "nativePtr", &nativePtr);
    if (status != ANI_OK) {
        return;
    }

    auto dialogController = reinterpret_cast<DialogBaseControllerImpl *>(nativePtr);
    CHECK_NULL_VOID(dialogController);
    dialogController->Close();
}

ani_enum_item ANIDialogBaseControllerGetState(ani_env* env, ani_object object)
{
    ani_enum_item enumItem = nullptr;
    ani_enum enumType;
    ani_status status = env->FindEnum("@ohos.arkui.dialog.DialogState", &enumType);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DialogState FindEnum fail. status: %{public}d", status);
        return enumItem;
    }
    ani_long nativePtr;
    status = env->Object_GetFieldByName_Long(object, "nativePtr", &nativePtr);
    if (status != ANI_OK) {
        return enumItem;
    }
    auto dialogController = reinterpret_cast<DialogBaseControllerImpl*>(nativePtr);
    CHECK_NULL_RETURN(dialogController, enumItem);
    auto state = dialogController->GetState();
    status = env->Enum_GetEnumItemByIndex(enumType, static_cast<ani_size>(state), &enumItem);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "Get EnumItem fail. status: %{public}d", status);
        return enumItem;
    }
    return enumItem;
}

void ANICleanDialogBaseController(ani_env* env, ani_object object)
{
    ani_long ptr;
    ani_status status = env->Object_GetFieldByName_Long(object, "ptr", &ptr);
    if (status != ANI_OK) {
        return;
    }
    delete reinterpret_cast<DialogBaseControllerImpl *>(ptr);
}

ani_status BindDialogBaseController(ani_env* env)
{
    static const char *className = "@ohos.arkui.dialog.DialogBaseController";
    ani_class cls;
    ani_status status = env->FindClass(className, &cls);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DialogBaseController FindClass fail. status: %{public}d", status);
        return ANI_ERROR;
    }

    std::array methods = {
        ani_native_function {"createPtr", nullptr, reinterpret_cast<void *>(ANICreateDialogBaseController)},
        ani_native_function {"close", nullptr, reinterpret_cast<void *>(ANIDialogBaseControllerClose)},
        ani_native_function {"getState", nullptr, reinterpret_cast<void *>(ANIDialogBaseControllerGetState)},
    };
    status = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DialogBaseController BindMethods fail. status: %{public}d", status);
        return ANI_ERROR;
    }

    static const char *cleanerName = "@ohos.arkui.dialog.Cleaner";
    ani_class cleanerCls;
    status = env->FindClass(cleanerName, &cleanerCls);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "Cleaner FindClass fail. status: %{public}d", status);
        return ANI_ERROR;
    }

    std::array cleanerMethods = {
        ani_native_function {"clean", nullptr, reinterpret_cast<void *>(ANICleanDialogBaseController)},
    };
    status = env->Class_BindNativeMethods(cleanerCls, cleanerMethods.data(), cleanerMethods.size());
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "Cleaner BindMethods fail. status: %{public}d", status);
        return ANI_ERROR;
    }
    return ANI_OK;
}

bool GetDialogBaseController(ani_env* env, ani_object object,
    std::function<void(RefPtr<NG::FrameNode> dialogNode)>& result)
{
    if (IsUndefinedObject(env, object)) {
        return false;
    }

    ani_long nativePtr;
    ani_status status = env->Object_GetFieldByName_Long(object, "nativePtr", &nativePtr);
    if (status != ANI_OK) {
        return false;
    }

    auto dialogController = reinterpret_cast<DialogBaseControllerImpl *>(nativePtr);
    CHECK_NULL_RETURN(dialogController, false);
    result = [dialogController](RefPtr<NG::FrameNode> dialogNode) {
        if (dialogController) {
            dialogController->SetDialogNode(dialogNode);
        }
    };
    return true;
}

void DialogDismissalAction::Dismiss()
{
    int32_t instanceId = Container::CurrentIdSafely();
    if (instanceId_ != INSTANCE_ID_UNDEFINED) {
        instanceId = instanceId_;
    }
    NG::DialogManagerStatic::RemoveCustomDialog(instanceId);
}

void ANIDismissDialogAction(ani_env* env, ani_object object)
{
    ani_long nativePtr;
    ani_status status = env->Object_GetFieldByName_Long(object, "nativePtr", &nativePtr);
    if (status != ANI_OK) {
        return;
    }

    auto dismissDialogAction = reinterpret_cast<DialogDismissalAction *>(nativePtr);
    CHECK_NULL_VOID(dismissDialogAction);
    dismissDialogAction->Dismiss();
}

ani_status BindDialogDismissalAction(ani_env* env)
{
    static const char *className = "@ohos.arkui.dialog.DialogDismissalInner";
    ani_class cls;
    ani_status status = env->FindClass(className, &cls);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DialogDismissalInner FindClass fail. status: %{public}d", status);
        return ANI_ERROR;
    }

    std::array methods = {
        ani_native_function {"dismissInternal", nullptr, reinterpret_cast<void *>(ANIDismissDialogAction)},
    };
    status = env->Class_BindNativeMethods(cls, methods.data(), methods.size());
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DialogDismissalInner BindMethods fail. status: %{public}d", status);
        return ANI_ERROR;
    }
    return ANI_OK;
}

ani_object ANICreateDialogDismissal(ani_env* env, const int32_t reason, const int32_t instanceId)
{
    ani_object result = {};
    static const char *className = "@ohos.arkui.dialog.DialogDismissalInner";
    ani_class cls;
    ani_status status = env->FindClass(className, &cls);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DialogDismissalInner FindClass fail. status: %{public}d", status);
        return result;
    }

    ani_method ctor;
    status = env->Class_FindMethod(cls, "<ctor>", "l:", &ctor);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DialogDismissalInner FindMethod fail. status: %{public}d", status);
        return result;
    }

    auto dismissDialogAction = new DialogDismissalAction();
    dismissDialogAction->SetInstanceId(instanceId);
    ani_long nativePtr = reinterpret_cast<ani_long>(dismissDialogAction);
    status = env->Object_New(cls, ctor, &result, nativePtr);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DialogDismissalInner NewObject fail. status: %{public}d", status);
        delete dismissDialogAction;
        return result;
    }

    ani_enum enumType;
    status = env->FindEnum("arkui.component.common.DismissReason", &enumType);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DismissReason FindEnum fail. status: %{public}d", status);
        return result;
    }

    ani_enum_item enumItem;
    status = env->Enum_GetEnumItemByIndex(enumType, ani_size(reason), &enumItem);
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DismissReason GetEnumItem fail. status: %{public}d", status);
        return result;
    }

    status = env->Object_SetPropertyByName_Ref(result, "reason", static_cast<ani_ref>(enumItem));
    if (status != ANI_OK) {
        TAG_LOGE(OHOS::Ace::AceLogTag::ACE_DIALOG, "DialogDismissalInner SetReason fail. status: %{public}d", status);
        return result;
    }
    return result;
}

} // namespace OHOS::Ace::Ani
