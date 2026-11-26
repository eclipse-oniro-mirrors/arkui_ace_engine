/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "bridge/declarative_frontend/jsview/js_persistent.h"

#include <cstdint>
#include <mutex>

#include "base/log/log_wrapper.h"
#include "base/memory/referenced.h"
#include "base/utils/time_util.h"
#include "core/common/ace_engine.h"
#include "core/common/container.h"
#include "core/common/storage/storage_proxy.h"
#include "frameworks/bridge/declarative_frontend/engine/js_ref_ptr.h"

namespace OHOS::Ace::Framework {
constexpr int32_t DATA_REQUIRED_ARGS = 2;
constexpr int32_t ARGS_AREAMODE = 2;

namespace {
constexpr int64_t STORAGE_WARNING_INTERVAL_NS = 20LL * 1000 * 1000 * 1000;

void LogStorageUnavailable(const char* operation)
{
    static std::mutex logMutex;
    static int64_t lastWarningTime = 0;
    static uint64_t totalFailures = 0;
    static uint64_t debugCountSinceLastWarn = 0;
    bool shouldWarn = false;
    uint64_t total = 0;
    uint64_t debugCount = 0;
    {
        std::lock_guard<std::mutex> lock(logMutex);
        const auto now = GetSysTimestamp();
        total = ++totalFailures;
        shouldWarn = total == 1 || now - lastWarningTime >= STORAGE_WARNING_INTERVAL_NS;
        if (shouldWarn) {
            lastWarningTime = now;
            debugCount = debugCountSinceLastWarn;
            debugCountSinceLastWarn = 0;
        } else {
            // Count failures even when DEBUG output is filtered or stripped.
            ++debugCountSinceLastWarn;
        }
    }
    if (shouldWarn) {
        TAG_LOGW(AceLogTag::ACE_STATE_MGMT,
            "PersistentStorage %{public}s: no storage available, "
            "totalFailures=%{public}llu, debugSinceLastWarn=%{public}llu",
            operation, static_cast<unsigned long long>(total), static_cast<unsigned long long>(debugCount));
    } else {
        TAG_LOGD(AceLogTag::ACE_STATE_MGMT, "PersistentStorage %{public}s: no storage available", operation);
    }
}
} // namespace

void JSPersistent::JSBind(BindingTarget globalObj)
{
    JSClass<JSPersistent>::Declare("Storage");
    JSClass<JSPersistent>::CustomMethod("set", &JSPersistent::Set);
    JSClass<JSPersistent>::CustomMethod("get", &JSPersistent::Get);
    JSClass<JSPersistent>::CustomMethod("has", &JSPersistent::Has);
    JSClass<JSPersistent>::CustomMethod("clear", &JSPersistent::Clear);
    JSClass<JSPersistent>::CustomMethod("delete", &JSPersistent::Delete);
    JSClass<JSPersistent>::Bind(globalObj, JSPersistent::ConstructorCallback, JSPersistent::DestructorCallback);
}

void JSPersistent::ConstructorCallback(const JSCallbackInfo& args)
{
    bool needCrossThread = false;
    if (args.Length() > 0 && args[0]->IsBoolean()) {
        needCrossThread = args[0]->ToBoolean();
    }
    std::string fileName;
    auto persistent = Referenced::MakeRefPtr<JSPersistent>(needCrossThread, fileName);
    persistent->IncRefCount();
    args.SetReturnValue(Referenced::RawPtr(persistent));
}

void JSPersistent::DestructorCallback(JSPersistent* persistent)
{
    if (persistent != nullptr) {
        persistent->DecRefCount();
    }
}

void JSPersistent::Set(const JSCallbackInfo& args)
{
#if defined(PREVIEW)
    LOGW("[Engine Log] Unable to use the PersistentStorage in the Previewer. Perform this operation on the "
        "emulator or a real device instead.");
    return;
#endif
    if (args.Length() < DATA_REQUIRED_ARGS || !args[0]->IsString()) {
        LOGW("JSPersistent: Fail to set persistent data, args too few or key type is not a string");
        return;
    }
    std::string key = args[0]->ToString();
    auto serializedValue = JSON::Stringify(args.GetVm(), args[1].Get().GetLocalHandle());
    int32_t areaMode = -1;
    if (args.Length() > DATA_REQUIRED_ARGS && args[ARGS_AREAMODE]->IsNumber()) {
        areaMode = args[ARGS_AREAMODE]->ToNumber<int32_t>();
    }
    std::string value = serializedValue->ToString(args.GetVm())->ToString(args.GetVm());
    if (!StorageProxy::GetInstance()->GetStorage(areaMode)) {
        LogStorageUnavailable("Set");
        return;
    }
    StorageProxy::GetInstance()->GetStorage(areaMode)->SetString(key, value);
}

void JSPersistent::Get(const JSCallbackInfo& args)
{
#if defined(PREVIEW)
    LOGW("[Engine Log] Unable to use the PersistentStorage in the Previewer. Perform this operation on the "
        "emulator or a real device instead.");
    return;
#endif
    if (args.Length() < 1 || !args[0]->IsString()) {
        return;
    }
    int32_t areaMode = -1;
    if (args.Length() > 1 && args[1]->IsNumber()) {
        areaMode = args[1]->ToNumber<int32_t>();
    }
    auto storage = StorageProxy::GetInstance()->GetStorage(areaMode);
    if (!storage) {
        LogStorageUnavailable("Get");
        return;
    }
    std::string key = args[0]->ToString();
    std::string value = storage->GetString(key);
    if (value.empty() || value == "undefined") {
        args.SetReturnValue(JSVal::Undefined());
        return;
    }
    JSRef<JSObject> obj = JSRef<JSObject>::New();
    JSRef<JSVal> ret = obj->ToJsonObject(value.c_str());
    args.SetReturnValue(ret);
}

void JSPersistent::Has(const JSCallbackInfo& args)
{
#if defined(PREVIEW)
    LOGW("[Engine Log] Unable to use the PersistentStorage in the Previewer. Perform this operation on the "
        "emulator or a real device instead.");
    return;
#endif
    if (args.Length() < 1 || !args[0]->IsString()) {
        LOGW("JSPersistent: Failed to Get persistent data, args too few");
        return;
    }
    int32_t areaMode = -1;
    if (args.Length() > 1 && args[1]->IsNumber()) {
        areaMode = args[1]->ToNumber<int32_t>();
    }
    std::string key = args[0]->ToString();
    if (!StorageProxy::GetInstance()->GetStorage(areaMode)) {
        LogStorageUnavailable("Has");
        return;
    }
    std::string value = StorageProxy::GetInstance()->GetStorage(areaMode)->GetString(key);
    args.SetReturnValue(value.empty()? JSVal::False() : JSVal::True());
}

void JSPersistent::Delete(const JSCallbackInfo& args)
{
#if defined(PREVIEW)
    LOGW("[Engine Log] Unable to use the PersistentStorage in the Previewer. Perform this operation on the "
        "emulator or a real device instead.");
    return;
#endif
    if (args.Length() < 1 || !args[0]->IsString()) {
        return;
    }
    std::string key = args[0]->ToString();
    int32_t areaMode = -1;
    if (args.Length() > 1 && args[1]->IsNumber()) {
        areaMode = args[1]->ToNumber<int32_t>();
    }

    if (!StorageProxy::GetInstance()->GetStorage(areaMode)) {
        LogStorageUnavailable("Delete");
        return;
    }
    StorageProxy::GetInstance()->GetStorage(areaMode)->Delete(key);
}

void JSPersistent::Clear(const JSCallbackInfo& args)
{
#if defined(PREVIEW)
    LOGW("[Engine Log] Unable to use the PersistentStorage in the Previewer. Perform this operation on the "
        "emulator or a real device instead.");
    return;
#endif
    if (!StorageProxy::GetInstance()->GetStorage()) {
        LogStorageUnavailable("Clear");
        return;
    }
    StorageProxy::GetInstance()->GetStorage()->Clear();
}

} // namespace OHOS::Ace::Framework