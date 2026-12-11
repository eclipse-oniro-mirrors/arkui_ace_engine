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

#ifndef INTERFACES_ETS_ANI_DIALOG_SRC_DIALOG_CONTROLLER_H
#define INTERFACES_ETS_ANI_DIALOG_SRC_DIALOG_CONTROLLER_H

#include <ani.h>
#include <cstddef>
#include <functional>
#include <string>

#include "core/components/dialog/dialog_properties.h"
#include "core/components_ng/base/frame_node.h"
#include "frameworks/core/common/container_consts.h"

namespace OHOS::Ace::Ani {

class DialogBaseControllerImpl {
public:
    DialogBaseControllerImpl() = default;
    ~DialogBaseControllerImpl() = default;

    void SetDialogNode(const WeakPtr<NG::FrameNode> node);
    void Close();
    PromptActionCommonState GetState();
private:
    WeakPtr<NG::FrameNode> dialogNode_;
    bool hasBind_ = false;
};

ani_long ANICreateDialogBaseController(ani_env* env, ani_object object);
void ANIDialogBaseControllerClose(ani_env* env, ani_object object);
ani_enum_item ANIDialogBaseControllerGetState(ani_env* env, ani_object object);
void ANICleanDialogBaseController(ani_env* env, ani_object object);
ani_status BindDialogBaseController(ani_env* env);
bool GetDialogBaseController(ani_env* env, ani_object object,
    std::function<void(RefPtr<NG::FrameNode> dialogNode)>& result);

class DialogDismissalAction {
public:
    DialogDismissalAction() = default;
    ~DialogDismissalAction() = default;

    void SetInstanceId(const int32_t instanceId)
    {
        instanceId_ = instanceId;
    }

    void Dismiss();

private:
    int32_t instanceId_ = INSTANCE_ID_UNDEFINED;
};

void ANIDismissDialogAction(ani_env* env, ani_object object);
ani_status BindDialogDismissalAction(ani_env* env);
ani_object ANICreateDialogDismissal(ani_env* env, const int32_t reason, const int32_t instanceId);

} // namespace OHOS::Ace::Ani

#endif // INTERFACES_ETS_ANI_DIALOG_SRC_DIALOG_CONTROLLER_H
