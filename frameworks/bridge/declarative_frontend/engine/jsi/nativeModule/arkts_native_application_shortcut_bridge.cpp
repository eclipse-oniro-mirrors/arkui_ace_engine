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

#include "bridge/declarative_frontend/engine/jsi/nativeModule/arkts_native_application_shortcut_bridge.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "base/error/error_code.h"
#include "base/log/log_wrapper.h"
#include "bridge/declarative_frontend/engine/jsi/nativeModule/arkts_utils.h"
#include "core/common/application_shortcut.h"
#include "core/common/container.h"
#include "core/common/container_scope.h"
#include "core/components/common/layout/constants.h"
#include "core/event/function_key_name.h"
#include "core/event/key_code.h"

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t CALL_ARG_2 = 2;
constexpr uint32_t MAX_MODIFIER_KEYS = 3;

// Mirrors JSViewAbstract::JsKeyboardShortcut: a value is either a single
// character string or a FunctionKey enum numeric value (which is canonicalized
// to its name string, as stored by ApplicationShortcutManager).
bool ParseShortcutValue(EcmaVM* vm, const Local<JSValueRef>& arg, std::string& outValue)
{
    if (arg->IsString(vm)) {
        auto str = arg->ToString(vm);
        // Match the removed NAPI napi_get_value_string_utf8 (WriteUtf8/Utf8Length) so that
        // U+0000 is preserved as a byte instead of being dropped by the default C-string path.
        size_t utf8Length = str->Utf8Length(vm, true);
        if (utf8Length == 0) {
            return false; // empty string or special value, not a single-character shortcut
        }
        size_t length = utf8Length - 1;
        if (length == 0) {
            return false; // empty string
        }
        std::string value(length + 1, '\0');
        str->WriteUtf8(vm, value.data(), static_cast<uint32_t>(length), true);
        outValue.assign(value.data(), length);
        return outValue.size() == 1;
    }
    if (arg->IsNumber()) {
        double numValue = 0.0;
        if (!ArkTSUtils::ParseJsDouble(vm, arg, numValue) || !std::isfinite(numValue) ||
            std::trunc(numValue) != numValue) {
            return false;
        }
        outValue = GetFunctionKeyName(static_cast<FunctionKey>(static_cast<int32_t>(numValue)));
        return !outValue.empty();
    }
    return false;
}

// Collapses the Array<ModifierKey> into the same bits used by ApplicationShortcutManager
// and the component shortcut path (ModifierKeyName::ModifierKeyCtrl/Shift/Alt).
bool ParseModifierKeys(EcmaVM* vm, const Local<JSValueRef>& arg, uint8_t& outKeys)
{
    // Match the removed NAPI napi_is_array (IsJSArray || IsSharedArray): accept plain
    // arrays and SendableArray, but not array Proxies, and read elements generically.
    if (!arg->IsJSArray(vm) && !arg->IsSharedArray(vm)) {
        return false;
    }
    auto array = panda::Local<panda::ObjectRef>(arg);
    auto lengthValue = array->Get(vm, "length");
    uint32_t length = 0;
    if (lengthValue->IsNumber()) {
        length = static_cast<uint32_t>(lengthValue->ToNumber(vm)->Value());
    } else {
        return false;
    }
    if (length > MAX_MODIFIER_KEYS) {
        return false;
    }
    uint8_t keys = 0;
    for (uint32_t i = 0; i < length; ++i) {
        auto element = array->Get(vm, static_cast<int32_t>(i));
        if (!element->IsNumber()) {
            return false;
        }
        double value = 0.0;
        if (!ArkTSUtils::ParseJsDouble(vm, element, value) || !std::isfinite(value) ||
            std::trunc(value) != value || value < static_cast<int32_t>(ModifierKey::CTRL) ||
            value > static_cast<int32_t>(ModifierKey::ALT)) {
            return false;
        }
        uint8_t bit = 0;
        switch (static_cast<ModifierKey>(static_cast<int32_t>(value))) {
            case ModifierKey::CTRL:
                bit = static_cast<uint8_t>(ModifierKeyName::ModifierKeyCtrl);
                break;
            case ModifierKey::SHIFT:
                bit = static_cast<uint8_t>(ModifierKeyName::ModifierKeyShift);
                break;
            case ModifierKey::ALT:
                bit = static_cast<uint8_t>(ModifierKeyName::ModifierKeyAlt);
                break;
            default:
                return false;
        }
        if ((keys & bit) != 0) {
            return false;
        }
        keys |= bit;
    }
    outKeys = keys;
    return true;
}

// Holds the JS callback alive only for the lifetime of the owning engine instance,
// and never invokes it from a thread other than the one that registered it. This
// mirrors the removed NAPI implementation's ownerThread_ guard and env cleanup so
// that a callback is neither leaked nor invoked against a destroyed VM.
class ApplicationShortcutCallback final {
public:
    ApplicationShortcutCallback(EcmaVM* vm, panda::Local<panda::FunctionRef> callback)
        : vm_(vm), ownerThread_(std::this_thread::get_id()), callback_(vm, callback)
    {}

    void Execute(int32_t instanceId)
    {
        if (std::this_thread::get_id() != ownerThread_) {
            LOGE("Application shortcut callback invoked from a non-owning thread, skipped.");
            return;
        }
        ContainerScope scope(instanceId);
        panda::LocalScope localScope(vm_);
        panda::TryCatch tryCatch(vm_);
        panda::Local<panda::JSValueRef> args[1] = { panda::NumberRef::New(vm_, instanceId) };
        callback_->Call(vm_, panda::JSValueRef::Undefined(vm_), args, 1);
        if (tryCatch.HasCaught()) {
            LOGW("Application shortcut callback threw an exception.");
            tryCatch.ClearException();
        }
    }

private:
    EcmaVM* vm_ = nullptr;
    std::thread::id ownerThread_;
    panda::CopyableGlobal<panda::FunctionRef> callback_;
};

// EcmaVM* -> registrationIds, so that the engine teardown path can release the
// callbacks registered on a VM that is about to be destroyed. Keying by the VM (rather
// than the thread-local instance id) keeps the register and cleanup keys identical even
// when the register runs outside the engine's container scope.
std::mutex g_shortcutRegistryMutex;
std::map<const EcmaVM*, std::vector<int32_t>> g_vmShortcutIds;

void TrackRegistration(const EcmaVM* vm, int32_t registrationId)
{
    std::lock_guard<std::mutex> lock(g_shortcutRegistryMutex);
    g_vmShortcutIds[vm].emplace_back(registrationId);
}

void UntrackRegistration(int32_t registrationId)
{
    std::lock_guard<std::mutex> lock(g_shortcutRegistryMutex);
    for (auto& entry : g_vmShortcutIds) {
        auto& ids = entry.second;
        ids.erase(std::remove(ids.begin(), ids.end(), registrationId), ids.end());
    }
}
} // namespace

ArkUINativeModuleValue ApplicationShortcutBridge::Register(ArkUIRuntimeCallInfo* runtimeCallInfo)
{
    EcmaVM* vm = runtimeCallInfo->GetVM();
    if (vm == nullptr) {
        return panda::JSValueRef::Undefined(vm);
    }
    if (runtimeCallInfo->GetArgsNumber() != CALL_ARG_2 + 1) {
        LOGE("registerApplicationShortcut requires 3 parameters.");
        return panda::NumberRef::New(vm, 0);
    }

    Local<JSValueRef> valueArg = runtimeCallInfo->GetCallArgRef(0);
    Local<JSValueRef> keysArg = runtimeCallInfo->GetCallArgRef(1);
    Local<JSValueRef> callbackArg = runtimeCallInfo->GetCallArgRef(CALL_ARG_2);

    std::string value;
    if (!ParseShortcutValue(vm, valueArg, value)) {
        LOGE("The first parameter must be a string or FunctionKey.");
        return panda::NumberRef::New(vm, 0);
    }

    uint8_t keys = 0;
    if (!ParseModifierKeys(vm, keysArg, keys)) {
        LOGE("The second parameter must be an array of ModifierKey.");
        return panda::NumberRef::New(vm, 0);
    }

    if (!callbackArg->IsFunction(vm)) {
        LOGE("The third parameter must be a function.");
        return panda::NumberRef::New(vm, 0);
    }

    auto callback = std::make_shared<ApplicationShortcutCallback>(
        vm, panda::Local<panda::FunctionRef>(callbackArg));
    const auto registrationId = ApplicationShortcutManager::GetInstance().RegisterApplicationShortcut(value, keys,
        [callback](int32_t instanceId) { callback->Execute(instanceId); });
    if (registrationId == 0) {
        LOGE("Application shortcut registration failed.");
        return panda::NumberRef::New(vm, 0);
    }
    // Key by the VM (not the thread-local instance id) so the cleanup key matches exactly
    // even when the register runs outside the engine's container scope.
    TrackRegistration(vm, registrationId);
    return panda::NumberRef::New(vm, registrationId);
}

ArkUINativeModuleValue ApplicationShortcutBridge::Unregister(ArkUIRuntimeCallInfo* runtimeCallInfo)
{
    EcmaVM* vm = runtimeCallInfo->GetVM();
    if (vm == nullptr) {
        return panda::JSValueRef::Undefined(vm);
    }
    if (runtimeCallInfo->GetArgsNumber() != 1) {
        ArkTSUtils::ThrowBusinessError(vm, "unregisterApplicationShortcut requires 1 parameter.",
            ERROR_CODE_PARAM_INVALID);
        return panda::JSValueRef::Undefined(vm);
    }
    Local<JSValueRef> arg = runtimeCallInfo->GetCallArgRef(0);
    if (!arg->IsNumber()) {
        ArkTSUtils::ThrowBusinessError(vm, "The first parameter must be an integer registration ID.",
            ERROR_CODE_PARAM_INVALID);
        return panda::JSValueRef::Undefined(vm);
    }
    double registrationIdValue = 0.0;
    if (!ArkTSUtils::ParseJsDouble(vm, arg, registrationIdValue) || !std::isfinite(registrationIdValue) ||
        std::trunc(registrationIdValue) != registrationIdValue ||
        registrationIdValue < std::numeric_limits<int32_t>::min() ||
        registrationIdValue > std::numeric_limits<int32_t>::max()) {
        ArkTSUtils::ThrowBusinessError(vm, "The first parameter must be an integer registration ID.",
            ERROR_CODE_PARAM_INVALID);
        return panda::JSValueRef::Undefined(vm);
    }
    const auto registrationId = static_cast<int32_t>(registrationIdValue);
    ApplicationShortcutManager::GetInstance().UnregisterApplicationShortcut(registrationId);
    UntrackRegistration(registrationId);
    return panda::JSValueRef::Undefined(vm);
}

void ApplicationShortcutBridge::CleanupForVM(const EcmaVM* vm)
{
    std::vector<int32_t> registrationIds;
    {
        std::lock_guard<std::mutex> lock(g_shortcutRegistryMutex);
        auto iter = g_vmShortcutIds.find(vm);
        if (iter != g_vmShortcutIds.end()) {
            registrationIds = std::move(iter->second);
            g_vmShortcutIds.erase(iter);
        }
    }
    ApplicationShortcutManager::GetInstance().RemoveApplicationShortcutsForCleanup(registrationIds);
}
} // namespace OHOS::Ace::NG