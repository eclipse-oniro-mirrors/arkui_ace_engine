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

#include "test/mock/frameworks/bridge/js_frontend/engine/jsi/mock_ark_js_runtime.h"

#include <functional>
#include <memory>
#include <string>

#include "frameworks/bridge/declarative_frontend/engine/jsi/jsi_declarative_engine.h"
#include "frameworks/bridge/js_frontend/engine/jsi/ark_js_runtime.h"

namespace OHOS::Ace::Framework {
namespace {
EcmaVM* g_mockEcmaVm = nullptr;
}

void SetMockEcmaVm(EcmaVM* vm)
{
    g_mockEcmaVm = vm;
}

// Link-seam test doubles: the definitions below exist only in test binaries;
// production binaries link the real implementations from jsi_declarative_engine.cpp /
// ark_js_runtime.cpp. All out-of-line virtual members of ArkJSRuntime are mocked here so
// its vtable is emitted in this TU and a real ArkJSRuntime instance can be constructed.
shared_ptr<JsRuntime> JsiDeclarativeEngineInstance::GetCurrentRuntime()
{
    static shared_ptr<ArkJSRuntime> runtime = std::make_shared<ArkJSRuntime>();
    return runtime;
}

const EcmaVM* ArkJSRuntime::GetThreadVm() const
{
    return g_mockEcmaVm;
}

bool ArkJSRuntime::Initialize(const std::string& libraryPath, bool isDebugMode, int32_t instanceId)
{
    return false;
}

void ArkJSRuntime::Reset() {}

void ArkJSRuntime::SetLogPrint(LOG_PRINT out) {}

bool ArkJSRuntime::StartDebugger()
{
    return false;
}

shared_ptr<JsValue> ArkJSRuntime::EvaluateJsCode(const std::string& src)
{
    return nullptr;
}

bool ArkJSRuntime::EvaluateJsCode(
    const uint8_t* buffer, int32_t size, const std::string& filePath, bool needUpdate)
{
    return false;
}

bool ArkJSRuntime::ExecuteJsBin(const std::string& fileName,
    const std::function<void(const std::string&, int32_t)>& errorCallback)
{
    return false;
}

bool ArkJSRuntime::ExecuteJsBinForAOT(const std::string& fileName,
    const std::function<void(const std::string&, int32_t)>& errorCallback)
{
    return false;
}

shared_ptr<JsValue> ArkJSRuntime::GetGlobal()
{
    return nullptr;
}

void ArkJSRuntime::RunGC() {}

void ArkJSRuntime::RunFullGC() {}

shared_ptr<JsValue> ArkJSRuntime::NewNumber(double d)
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::NewInt32(int32_t value)
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::NewBoolean(bool value)
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::NewNull()
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::NewUndefined()
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::NewString(const std::string& str)
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::ParseJson(const std::string& str)
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::NewObject()
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::NewArray()
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::NewFunction(RegisterFunctionType func)
{
    return nullptr;
}

shared_ptr<JsValue> ArkJSRuntime::NewNativePointer(void* ptr)
{
    return nullptr;
}

void ArkJSRuntime::ThrowError(const std::string& msg, int32_t code) {}

void ArkJSRuntime::RegisterUncaughtExceptionHandler(UncaughtExceptionCallback callback) {}

void ArkJSRuntime::HandleUncaughtException(panda::TryCatch& tryCatch,
    const std::function<void(const std::string&, int32_t)>& errorCallback) {}

void ArkJSRuntime::HandleUncaughtExceptionWithoutNativeEngine(panda::TryCatch& trycatch,
    const std::function<void(const std::string&, int32_t)>& errorCallback) {}

bool ArkJSRuntime::HasPendingException()
{
    return false;
}

void ArkJSRuntime::ExecutePendingJob() {}

void ArkJSRuntime::DumpHeapSnapshot(bool isPrivate) {}

void ArkJSRuntime::NotifyUIIdle() {}

void ArkJSRuntime::DestroyHeapProfiler() {}
} // namespace OHOS::Ace::Framework
