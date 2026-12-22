/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "jsi_class_base.h"

#include <memory>
#include <unordered_set>

namespace OHOS::Ace::Framework {

namespace {
std::unordered_set<JsiClassBase::UnDeclareFunc>& GetUnDeclareRegistry()
{
    static thread_local std::unordered_set<JsiClassBase::UnDeclareFunc> registry;
    return registry;
}
} // namespace

void JsiClassBase::RegisterUnDeclare(UnDeclareFunc func)
{
    if (func == nullptr) {
        return;
    }
    GetUnDeclareRegistry().insert(func);
}

void JsiClassBase::UnDeclareAll()
{
    for (const auto& func : GetUnDeclareRegistry()) {
        if (func != nullptr) {
            func();
        }
    }
    GetUnDeclareRegistry().clear();
}

void JsiClassBase::DeclareImpl(const char* name, std::string& className,
    JsiFunctionMap& staticFns, JsiFunctionMap& customFns,
    JsiFunctionMap& customGetFns, JsiFunctionMap& customSetFns,
    panda::Global<panda::FunctionRef>& classFn)
{
    className = name;
    for (auto& entry : staticFns) {
        entry.second.FreeGlobalHandleAddr();
    }
    staticFns.clear();
    for (auto& entry : customFns) {
        entry.second.FreeGlobalHandleAddr();
    }
    customFns.clear();
    for (auto& entry : customGetFns) {
        entry.second.FreeGlobalHandleAddr();
    }
    customGetFns.clear();
    for (auto& entry : customSetFns) {
        entry.second.FreeGlobalHandleAddr();
    }
    customSetFns.clear();
    classFn.FreeGlobalHandleAddr();
    classFn.Empty();
}

void JsiClassBase::UnDeclareImpl(std::string& className,
    JsiFunctionMap& staticFns, JsiFunctionMap& customFns,
    JsiFunctionMap& customGetFns, JsiFunctionMap& customSetFns,
    panda::Global<panda::FunctionRef>& classFn)
{
    for (auto& entry : staticFns) {
        entry.second.FreeGlobalHandleAddr();
    }
    staticFns.clear();
    for (auto& entry : customFns) {
        entry.second.FreeGlobalHandleAddr();
    }
    customFns.clear();
    for (auto& entry : customGetFns) {
        entry.second.FreeGlobalHandleAddr();
    }
    customGetFns.clear();
    for (auto& entry : customSetFns) {
        entry.second.FreeGlobalHandleAddr();
    }
    customSetFns.clear();
    classFn.FreeGlobalHandleAddr();
    classFn.Empty();
    className.clear();
}

void JsiClassBase::AddMethodImpl(const char* name, FunctionCallback callback, void* data, JsiFunctionMap& customFns)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    customFns.emplace(
        name, panda::Global<panda::FunctionRef>(vm, panda::FunctionRef::New(vm, callback, nullptr, data)));
}

void JsiClassBase::AddStaticMethodImpl(
    const char* name, FunctionCallback callback, void* data, JsiFunctionMap& staticFns)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    staticFns.emplace(
        name, panda::Global<panda::FunctionRef>(vm, panda::FunctionRef::New(vm, callback, nullptr, data)));
}

void JsiClassBase::AddGetterSetterImpl(const char* name, FunctionCallback getCb, void* getData,
    FunctionCallback setCb, void* setData, JsiFunctionMap& customGetFns, JsiFunctionMap& customSetFns)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    customGetFns.emplace(
        name, panda::Global<panda::FunctionRef>(vm, panda::FunctionRef::New(vm, getCb, nullptr, getData)));
    customSetFns.emplace(
        name, panda::Global<panda::FunctionRef>(vm, panda::FunctionRef::New(vm, setCb, nullptr, setData)));
}

void JsiClassBase::AddStaticMethodJSImpl(const char* name,
    StaticFunctionBinding<void, const JSCallbackInfo&>* binding,
    JsiFunctionMap& staticFns, FunctionCallback nativeCallback)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    staticFns.emplace(name,
        panda::Global<panda::FunctionRef>(
            vm, panda::FunctionRef::New(vm, nativeCallback, nullptr, (void*)binding)));
}

void JsiClassBase::AddCustomMethodImpl(const char* name,
    FunctionCallback callback, JsiFunctionMap& customFns)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    customFns.emplace(name, panda::Global<panda::FunctionRef>(vm, panda::FunctionRef::New(vm, callback)));
}

void JsiClassBase::AddCustomStaticMethodImpl(const char* name,
    FunctionCallback callback, JsiFunctionMap& staticFns)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    staticFns.emplace(name, panda::Global<panda::FunctionRef>(vm, panda::FunctionRef::New(vm, callback)));
}

void JsiClassBase::BindImpl(BindingTarget t, const char* jsName, const std::string& classDisplayName,
    FunctionCallback classNativeCallback, JsiFunctionMap& staticFns, JsiFunctionMap& customFns,
    JsiFunctionMap& customGetFns, JsiFunctionMap& customSetFns,
    panda::Global<panda::FunctionRef>& classFn)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    panda::LocalScope scope(vm);
    classFn = panda::Global<panda::FunctionRef>(
        vm, panda::FunctionRef::NewClassFunction(vm, classNativeCallback, nullptr, nullptr));
    classFn->SetName(vm, panda::StringRef::NewFromUtf8(vm, classDisplayName.c_str()));
    auto prototype = panda::Local<panda::ObjectRef>(classFn->GetFunctionPrototype(vm));
    prototype->Set(vm, panda::StringRef::NewFromUtf8(vm, "constructor"),
        panda::Local<panda::JSValueRef>(classFn.ToLocal()));
    for (const auto& [fnName, val] : staticFns) {
        classFn->Set(vm, panda::StringRef::NewFromUtf8(vm, fnName.c_str()), val.ToLocal());
    }
    for (const auto& [fnName, val] : customFns) {
        prototype->Set(vm, panda::StringRef::NewFromUtf8(vm, fnName.c_str()), val.ToLocal());
    }

    for (const auto& [nameGet, valGet] : customGetFns) {
        for (const auto& [nameSet, valSet] : customSetFns) {
            if (nameGet == nameSet) {
                prototype->SetAccessorProperty(
                    vm, panda::StringRef::NewFromUtf8(vm, nameGet.c_str()), valGet.ToLocal(), valSet.ToLocal());
            }
        }
    }

    t->Set(vm, panda::StringRef::NewFromUtf8(vm, jsName),
        panda::Local<panda::JSValueRef>(classFn.ToLocal()));
}

void JsiClassBase::BindWithCtorImpl(BindingTarget t, const char* jsName, const std::string& classDisplayName,
    FunctionCallback classNativeCallback, void* ctorData, JsiFunctionMap& staticFns, JsiFunctionMap& customFns,
    JsiFunctionMap& customGetFns, JsiFunctionMap& customSetFns,
    panda::Global<panda::FunctionRef>& classFn)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    panda::LocalScope scope(vm);
    classFn = panda::Global<panda::FunctionRef>(
        vm, panda::FunctionRef::NewClassFunction(vm, classNativeCallback, nullptr, ctorData));
    classFn->SetName(vm, panda::StringRef::NewFromUtf8(vm, classDisplayName.c_str()));
    auto prototype = panda::Local<panda::ObjectRef>(classFn->GetFunctionPrototype(vm));
    prototype->Set(vm, panda::StringRef::NewFromUtf8(vm, "constructor"),
        panda::Local<panda::JSValueRef>(classFn.ToLocal()));
    for (const auto& [fnName, val] : staticFns) {
        classFn->Set(vm, panda::StringRef::NewFromUtf8(vm, fnName.c_str()), val.ToLocal());
    }
    for (const auto& [fnName, val] : customFns) {
        prototype->Set(vm, panda::StringRef::NewFromUtf8(vm, fnName.c_str()), val.ToLocal());
    }

    for (const auto& [nameGet, valGet] : customGetFns) {
        for (const auto& [nameSet, valSet] : customSetFns) {
            if (nameGet == nameSet) {
                prototype->SetAccessorProperty(
                    vm, panda::StringRef::NewFromUtf8(vm, nameGet.c_str()), valGet.ToLocal(), valSet.ToLocal());
            }
        }
    }

    t->Set(vm, panda::StringRef::NewFromUtf8(vm, jsName),
        panda::Local<panda::JSValueRef>(classFn.ToLocal()));
}

void JsiClassBase::StaticConstantImpl(const char* name, const std::string& val,
    panda::Global<panda::FunctionRef>& classFn)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    panda::Local<panda::JSValueRef> key = panda::StringRef::NewFromUtf8(vm, name);
    classFn->Set(vm, key, JsiValueConvertor::toJsiValueWithVM<std::string>(vm, val));
}

void JsiClassBase::InheritImpl(JsiFunctionMap& baseStaticFns, JsiFunctionMap& baseCustomFns,
    JsiFunctionMap& staticFns, JsiFunctionMap& customFns)
{
    for (auto& [name, function] : baseStaticFns) {
        if (staticFns.find(name) != staticFns.end()) {
            continue;
        }
        staticFns.emplace(name, function);
    }
    for (auto& [name, function] : baseCustomFns) {
        if (customFns.find(name) != customFns.end()) {
            continue;
        }
        customFns.emplace(name, function);
    }
}

void JsiClassBase::InheritAndBindImpl(BindingTarget t, const char* jsName, const std::string& classDisplayName,
    const char* baseJsName, FunctionCallback ctorInterceptor, JsiClassConstructorBinding& jsCtorBinding,
    JSFunctionCallback ctor, JSDestructorCallbackErased dtor, JSGCMarkCallbackErased gcMark,
    JsiFunctionMap& staticFns, JsiFunctionMap& customFns, JsiFunctionMap& customGetFns,
    JsiFunctionMap& customSetFns, panda::Global<panda::FunctionRef>& classFn)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    panda::LocalScope scope(vm);
    panda::Local<panda::JSValueRef> hasExistRef = t->Get(vm,
        panda::Local<panda::JSValueRef>(panda::StringRef::NewFromUtf8(vm, jsName)));
    if (hasExistRef.IsEmpty()) {
        return;
    }

    jsCtorBinding.jsConstructor = ctor;
    jsCtorBinding.jsDestructorErased = dtor;
    jsCtorBinding.jsGcMarkErased = gcMark;
    classFn = panda::Global<panda::FunctionRef>(
        vm, panda::FunctionRef::NewClassFunction(vm, ctorInterceptor, nullptr, &jsCtorBinding));
    classFn->SetName(vm, panda::StringRef::NewFromUtf8(vm, classDisplayName.c_str()));

    panda::Local<panda::JSValueRef> getResult = t->Get(vm,
        panda::Local<panda::JSValueRef>(panda::StringRef::NewFromUtf8(vm, baseJsName)));
    if (getResult.IsEmpty()) {
        return;
    }

    panda::Local<panda::FunctionRef> baseClassFunction(getResult);
    classFn->SetPrototype(vm, baseClassFunction);
    auto prototype = panda::Local<panda::ObjectRef>(classFn->GetFunctionPrototype(vm));
    auto baseClassPrototype = panda::Local<panda::ObjectRef>(baseClassFunction->GetFunctionPrototype(vm));
    prototype->SetPrototype(vm, baseClassPrototype);
    prototype->Set(vm, panda::StringRef::NewFromUtf8(vm, "constructor"),
        panda::Local<panda::JSValueRef>(classFn.ToLocal()));

    for (const auto& [name, val] : staticFns) {
        classFn->Set(vm, panda::StringRef::NewFromUtf8(vm, name.c_str()), val.ToLocal());
    }

    for (const auto& [name, val] : customFns) {
        prototype->Set(vm, panda::StringRef::NewFromUtf8(vm, name.c_str()), val.ToLocal());
    }

    for (const auto& [nameGet, valGet] : customGetFns) {
        for (const auto& [nameSet, valSet] : customSetFns) {
            if (nameGet == nameSet) {
                prototype->SetAccessorProperty(
                    vm, panda::StringRef::NewFromUtf8(vm, nameGet.c_str()), valGet.ToLocal(), valSet.ToLocal());
            }
        }
    }

    t->Set(vm, panda::StringRef::NewFromUtf8(vm, jsName),
        panda::Local<panda::JSValueRef>(classFn.ToLocal()));
}

panda::Local<panda::JSValueRef> JsiClassBase::NewInstanceImpl(panda::Global<panda::FunctionRef>& classFn)
{
    auto runtime = std::static_pointer_cast<ArkJSRuntime>(JsiDeclarativeEngineInstance::GetCurrentRuntime());
    auto vm = const_cast<EcmaVM*>(runtime->GetEcmaVm());
    return classFn->Constructor(vm, nullptr, 0);
}
} // namespace OHOS::Ace::Framework
