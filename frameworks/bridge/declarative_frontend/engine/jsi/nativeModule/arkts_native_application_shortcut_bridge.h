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

#ifndef FRAMEWORKS_BRIDGE_DECLARATIVE_FRONTEND_ENGINE_JSI_NATIVEMODULE_ARKTS_NATIVE_APPLICATION_SHORTCUT_BRIDGE_H
#define FRAMEWORKS_BRIDGE_DECLARATIVE_FRONTEND_ENGINE_JSI_NATIVEMODULE_ARKTS_NATIVE_APPLICATION_SHORTCUT_BRIDGE_H

#include "bridge/declarative_frontend/engine/jsi/nativeModule/arkts_native_api_bridge.h"

namespace OHOS::Ace::NG {
class ApplicationShortcutBridge {
public:
    static ArkUINativeModuleValue Register(ArkUIRuntimeCallInfo* runtimeCallInfo);
    static ArkUINativeModuleValue Unregister(ArkUIRuntimeCallInfo* runtimeCallInfo);
    // Removes every shortcut registered on the given VM. Called from the engine teardown
    // path before the VM is destroyed, so JS callbacks are released and never invoked
    // against a destroyed VM, mirroring the removed NAPI implementation's env cleanup hook.
    static void CleanupForVM(const EcmaVM* vm);
};
} // namespace OHOS::Ace::NG

#endif // FRAMEWORKS_BRIDGE_DECLARATIVE_FRONTEND_ENGINE_JSI_NATIVEMODULE_ARKTS_NATIVE_APPLICATION_SHORTCUT_BRIDGE_H
