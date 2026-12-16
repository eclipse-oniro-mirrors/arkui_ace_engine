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

#include <string>

#include "ecmascript/napi/include/jsnapi.h"
#include "jsi_bindings.h"

#include "base/log/ace_performance_monitor.h"
#include "base/log/ace_trace.h"

namespace OHOS::Ace::Framework {

template<typename C>
thread_local std::unordered_map<std::string, panda::Global<panda::FunctionRef>> JsiClass<C>::staticFunctions_;

template<typename C>
thread_local std::unordered_map<std::string, panda::Global<panda::FunctionRef>> JsiClass<C>::customFunctions_;

template<typename C>
thread_local std::unordered_map<std::string, panda::Global<panda::FunctionRef>> JsiClass<C>::customGetFunctions_;

template<typename C>
thread_local std::unordered_map<std::string, panda::Global<panda::FunctionRef>> JsiClass<C>::customSetFunctions_;

template<typename C>
thread_local FunctionCallback JsiClass<C>::constructor_ = nullptr;

template<typename C>
thread_local JsiClassConstructorBinding JsiClass<C>::jsConstructorBinding_;

template<typename C>
thread_local std::string JsiClass<C>::className_;

template<typename C>
thread_local panda::Global<panda::FunctionRef> JsiClass<C>::classFunction_;

template<typename C>
void JsiClass<C>::Declare(const char* name)
{
    JsiClassBase::RegisterUnDeclare(&JsiClass<C>::UnDeclare);
    JsiClassBase::DeclareImpl(name, className_, staticFunctions_, customFunctions_, customGetFunctions_,
        customSetFunctions_, classFunction_);
    constructor_ = nullptr;
}
template<typename C>
void JsiClass<C>::UnDeclare()
{
    JsiClassBase::UnDeclareImpl(className_, staticFunctions_, customFunctions_, customGetFunctions_,
        customSetFunctions_, classFunction_);
    constructor_ = nullptr;
    jsConstructorBinding_ = JsiClassConstructorBinding();
}

template<typename C>
template<typename Base, typename R, typename... Args>
void JsiClass<C>::Method(const char* name, FunctionBinding<Base, R, Args...>* binding)
{
    JsiClassBase::AddMethodImpl(name, MethodCallback<Base, R, Args...>, binding, customFunctions_);
}

template<typename C>
template<typename T>
void JsiClass<C>::CustomMethod(
    const char* name, FunctionBinding<T, panda::Local<panda::JSValueRef>, panda::JsiRuntimeCallInfo*>* binding)
{
    JsiClassBase::AddMethodImpl(name, InternalMemberFunctionCallback<T, panda::JsiRuntimeCallInfo*>, binding,
        customFunctions_);
}

template<typename C>
void JsiClass<C>::CustomMethod(const char* name, FunctionCallback callback)
{
    JsiClassBase::AddCustomMethodImpl(name, callback, customFunctions_);
}

template<typename C>
template<typename T>
void JsiClass<C>::CustomMethod(const char* name, FunctionBinding<T, void, const JSCallbackInfo&>* binding)
{
    JsiClassBase::AddMethodImpl(name, InternalJSMemberFunctionCallback<T>, binding, customFunctions_);
}

template<typename C>
template<typename T>
void JsiClass<C>::CustomProperty(const char* name,
    FunctionBinding<T, panda::Local<panda::JSValueRef>, panda::JsiRuntimeCallInfo*>* getter,
    FunctionBinding<T, panda::Local<panda::JSValueRef>, panda::JsiRuntimeCallInfo*>* setter)
{
    JsiClassBase::AddGetterSetterImpl(name, InternalMemberFunctionCallback<T, panda::JsiRuntimeCallInfo*>, getter,
        InternalMemberFunctionCallback<T, panda::JsiRuntimeCallInfo*>, setter, customGetFunctions_,
        customSetFunctions_);
}

template<typename C>
void JsiClass<C>::CustomProperty(const char* name, FunctionGetCallback getter, FunctionSetCallback setter)
{
    JsiClassBase::AddGetterSetterImpl(name, getter, nullptr, setter, nullptr, customGetFunctions_,
        customSetFunctions_);
}

template<typename C>
template<typename T>
void JsiClass<C>::CustomProperty(const char* name, FunctionBinding<T, void, const JSCallbackInfo&>* getter,
    FunctionBinding<T, void, const JSCallbackInfo&>* setter)
{
    JsiClassBase::AddGetterSetterImpl(name, InternalJSMemberFunctionCallback<T>, getter,
        InternalJSMemberFunctionCallback<T>, setter, customGetFunctions_, customSetFunctions_);
}

template<typename C>
template<typename R, typename... Args>
void JsiClass<C>::StaticMethod(const char* name, StaticFunctionBinding<R, Args...>* staticFunctionBinding)
{
    JsiClassBase::AddStaticMethodImpl(name, StaticMethodCallback<R, Args...>, staticFunctionBinding,
        staticFunctions_);
}

template<typename C>
void JsiClass<C>::StaticMethod(
    const char* name, StaticFunctionBinding<void, const JSCallbackInfo&>* staticFunctionBinding)
{
    JsiClassBase::AddStaticMethodJSImpl(
        name, staticFunctionBinding, staticFunctions_, JSStaticMethodCallback);
}

template<typename C>
void JsiClass<C>::CustomStaticMethod(const char* name, FunctionCallback callback)
{
    JsiClassBase::AddCustomStaticMethodImpl(name, callback, staticFunctions_);
}

template<typename C>
template<typename T>
void JsiClass<C>::StaticConstant(const char* name, T val)
{
    JsiClassBase::StaticConstantImpl(name, val, classFunction_);
}

template<typename C>
void JsiClass<C>::Bind(BindingTarget t, FunctionCallback ctor)
{
    constructor_ = ctor;
    JsiClassBase::BindImpl(t, ThisJSClass::ClassName(), className_, ConstructorInterceptor, staticFunctions_,
        customFunctions_, customGetFunctions_, customSetFunctions_, classFunction_);
}

template<typename C>
void JsiClass<C>::Bind(
    BindingTarget t, JSFunctionCallback ctor, JSDestructorCallback<C> dtor, JSGCMarkCallback<C> gcMark)
{
    jsConstructorBinding_.jsConstructor = ctor;
    jsConstructorBinding_.jsDestructorErased =
        dtor == nullptr ? nullptr : reinterpret_cast<JSDestructorCallbackErased>(dtor);
    jsConstructorBinding_.jsGcMarkErased =
        gcMark == nullptr ? nullptr : reinterpret_cast<JSGCMarkCallbackErased>(gcMark);
    JsiClassBase::BindWithCtorImpl(t, ThisJSClass::ClassName(), className_, JsiJSConstructorInterceptor,
        reinterpret_cast<void*>(&jsConstructorBinding_), staticFunctions_, customFunctions_,
        customGetFunctions_, customSetFunctions_, classFunction_);
}

template<typename C>
template<typename... Args>
void JsiClass<C>::Bind(BindingTarget t, JSDestructorCallback<C> dtor, JSGCMarkCallback<C> gcMark)
{
    jsConstructorBinding_.jsDestructorErased =
        dtor == nullptr ? nullptr : reinterpret_cast<JSDestructorCallbackErased>(dtor);
    jsConstructorBinding_.jsGcMarkErased =
        gcMark == nullptr ? nullptr : reinterpret_cast<JSGCMarkCallbackErased>(gcMark);
    JsiClassBase::BindImpl(t, ThisJSClass::ClassName(), className_, InternalConstructor<Args...>, staticFunctions_,
        customFunctions_, customGetFunctions_, customSetFunctions_, classFunction_);
}

template<typename C>
template<typename Base>
void JsiClass<C>::Inherit()
{
    JsiClassBase::InheritImpl(JsiClass<Base>::GetStaticFunctions(), JsiClass<Base>::GetCustomFunctions(),
        staticFunctions_, customFunctions_);
}

template<typename C>
template<typename Base>
void JsiClass<C>::InheritAndBind(
    BindingTarget t, JSFunctionCallback ctor, JSDestructorCallback<C> dtor, JSGCMarkCallback<C> gcMark)
{
    JsiClassBase::InheritAndBindImpl(t, ThisJSClass::ClassName(), className_,
        JSClassImpl<Base, JsiClass>::ClassName(), JsiJSConstructorInterceptor, jsConstructorBinding_, ctor,
        dtor == nullptr ? nullptr : reinterpret_cast<JSDestructorCallbackErased>(dtor),
        gcMark == nullptr ? nullptr : reinterpret_cast<JSGCMarkCallbackErased>(gcMark),
        staticFunctions_, customFunctions_, customGetFunctions_, customSetFunctions_, classFunction_);
}

template<typename C>
std::unordered_map<std::string, panda::Global<panda::FunctionRef>>& JsiClass<C>::GetStaticFunctions()
{
    return staticFunctions_;
}

template<typename C>
std::unordered_map<std::string, panda::Global<panda::FunctionRef>>& JsiClass<C>::GetCustomFunctions()
{
    return customFunctions_;
}

template<typename C>
template<typename T, typename... Args>
panda::Local<panda::JSValueRef> JsiClass<C>::InternalMemberFunctionCallback(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    EcmaVM* vm = runtimeCallInfo->GetVM();
    panda::JsiFastNativeScope scope(vm);
    panda::Local<panda::JSValueRef> thisObj = runtimeCallInfo->GetThisRef();
    C* ptr = static_cast<C*>(panda::Local<panda::ObjectRef>(thisObj)->GetNativePointerField(vm, 0));
    T* instance = static_cast<T*>(ptr);
    auto binding = static_cast<FunctionBinding<T, panda::Local<panda::JSValueRef>, panda::JsiRuntimeCallInfo*>*>(
        runtimeCallInfo->GetData());
    if (binding == nullptr) {
        return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    }
    STATIC_API_DURATION();
    ACE_BUILD_TRACE_BEGIN("[%s][%s]", ThisJSClass::ClassName(), binding->Name());
    auto fnPtr = binding->Get();
    panda::Local<panda::JSValueRef> retVal = (instance->*fnPtr)(runtimeCallInfo);
    ACE_BUILD_TRACE_END()
    return retVal;
}

template<typename C>
template<typename T>
panda::Local<panda::JSValueRef> JsiClass<C>::InternalJSMemberFunctionCallback(
    panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    EcmaVM* vm = runtimeCallInfo->GetVM();
    panda::JsiFastNativeScope scope(vm);
    panda::Local<panda::JSValueRef> thisObj = runtimeCallInfo->GetThisRef();
    C* ptr = static_cast<C*>(panda::Local<panda::ObjectRef>(thisObj)->GetNativePointerField(vm, 0));
    if (thisObj->IsProxy(vm)) {
        panda::Local<panda::ProxyRef> thisProxiedObj = static_cast<panda::Local<panda::ProxyRef>>(thisObj);
        ptr = static_cast<C*>(panda::Local<panda::ObjectRef>(thisProxiedObj->GetTarget(vm))->GetNativePointerField(
            vm, 0));
    }

    T* instance = static_cast<T*>(ptr);

    auto binding = static_cast<FunctionBinding<T, void, const JSCallbackInfo&>*>(runtimeCallInfo->GetData());
    if (binding == nullptr) {
        return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    }
    STATIC_API_DURATION();
    ACE_BUILD_TRACE_BEGIN("[%s][%s]", ThisJSClass::ClassName(), binding->Name());
    auto fnPtr = binding->Get();
    JsiCallbackInfo info(runtimeCallInfo);
    (instance->*fnPtr)(info);

    std::variant<void*, panda::CopyableGlobal<panda::JSValueRef>> retVal = info.GetReturnValue();
    auto jsVal = std::get_if<panda::CopyableGlobal<panda::JSValueRef>>(&retVal);
    ACE_BUILD_TRACE_END()
    if (jsVal) {
        return jsVal->ToLocal();
    }
    return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
}

template<typename C>
template<typename Class, typename R, typename... Args>
panda::Local<panda::JSValueRef> JsiClass<C>::MethodCallback(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    EcmaVM* vm = runtimeCallInfo->GetVM();
    panda::JsiFastNativeScope scope(vm);
    panda::Local<panda::JSValueRef> thisObj = runtimeCallInfo->GetThisRef();
    C* ptr = static_cast<C*>(panda::Local<panda::ObjectRef>(thisObj)->GetNativePointerField(vm, 0));
    Class* instance = static_cast<Class*>(ptr);
    auto binding = static_cast<FunctionBinding<Class, R, Args...>*>(runtimeCallInfo->GetData());
    if (binding == nullptr) {
        return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    }
    STATIC_API_DURATION();
    ACE_BUILD_TRACE_BEGIN("[%s][%s]", ThisJSClass::ClassName(), binding->Name());
    auto fnPtr = binding->Get();
    auto tuple = __detail__::ToTuple<std::decay_t<Args>...>(runtimeCallInfo);
    bool returnSelf = binding->Options() & MethodOptions::RETURN_SELF;
    constexpr bool isVoid = std::is_void_v<R>;
    constexpr bool hasArguments = sizeof...(Args) != 0;

    if constexpr (isVoid && hasArguments) {
        // C::MemberFunction(Args...)
        FunctionUtils::CallMemberFunction(instance, fnPtr, tuple);
        ACE_BUILD_TRACE_END()
        return returnSelf ? thisObj : panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    } else if constexpr (isVoid && !hasArguments) {
        // C::MemberFunction()
        (instance->*fnPtr)();
        ACE_BUILD_TRACE_END()
        return returnSelf ? thisObj : panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    } else if constexpr (!isVoid && hasArguments) {
        // R C::MemberFunction(Args...)
        auto result = FunctionUtils::CallMemberFunction(instance, fnPtr, tuple);
        ACE_BUILD_TRACE_END()
        return JsiValueConvertor::toJsiValueWithVM<R>(vm, result);
    } else if constexpr (!isVoid && !hasArguments) {
        // R C::MemberFunction()
        auto res = (instance->*fnPtr)();
        ACE_BUILD_TRACE_END()
        return JsiValueConvertor::toJsiValueWithVM<R>(vm, res);
    }
    ACE_BUILD_TRACE_END()
}

template<typename C>
template<typename R, typename... Args>
panda::Local<panda::JSValueRef> JsiClass<C>::StaticMethodCallback(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    EcmaVM* vm = runtimeCallInfo->GetVM();
    panda::JsiFastNativeScope scope(vm);
    auto binding = static_cast<StaticFunctionBinding<R, Args...>*>(runtimeCallInfo->GetData());
    if (binding == nullptr) {
        return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    }
    STATIC_API_DURATION();
    ACE_BUILD_TRACE_BEGIN("[%s][%s]", ThisJSClass::ClassName(), binding->Name());
    auto fnPtr = binding->Get();
    auto tuple = __detail__::ToTuple<std::decay_t<Args>...>(runtimeCallInfo);
    bool returnSelf = binding->Options() & MethodOptions::RETURN_SELF;
    constexpr bool isVoid = std::is_void_v<R>;
    constexpr bool hasArguments = sizeof...(Args) != 0;

    panda::Local<panda::JSValueRef> thisObj = runtimeCallInfo->GetThisRef();
    if constexpr (isVoid && hasArguments) {
        // void C::MemberFunction(Args...)
        FunctionUtils::CallStaticMemberFunction(fnPtr, tuple);
        ACE_BUILD_TRACE_END()
        return returnSelf ? thisObj : panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    } else if constexpr (isVoid && !hasArguments) {
        // void C::MemberFunction()
        fnPtr();
        ACE_BUILD_TRACE_END()
        return panda::JSValueRef::Undefined(vm);
    } else if constexpr (!isVoid && hasArguments) {
        // R C::MemberFunction(Args...)
        auto result = FunctionUtils::CallStaticMemberFunction(fnPtr, tuple);
        ACE_BUILD_TRACE_END()
        return JsiValueConvertor::toJsiValueWithVM(vm, result);
    } else if constexpr (!isVoid && !hasArguments) {
        // R C::MemberFunction()
        auto res = fnPtr();
        ACE_BUILD_TRACE_END()
        return JsiValueConvertor::toJsiValueWithVM(vm, res);
    }
    ACE_BUILD_TRACE_END()
}

template<typename C>
panda::Local<panda::JSValueRef> JsiClass<C>::JSStaticMethodCallback(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    EcmaVM* vm = runtimeCallInfo->GetVM();
    panda::JsiFastNativeScope scope(vm);
    auto binding = static_cast<StaticFunctionBinding<void, const JSCallbackInfo&>*>(runtimeCallInfo->GetData());
    if (binding == nullptr) {
        return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    }
    STATIC_API_DURATION();
    ACE_BUILD_TRACE_BEGIN("[%s][%s]", ThisJSClass::ClassName(), binding->Name());
    auto fnPtr = binding->Get();
    JsiCallbackInfo info(runtimeCallInfo);
    fnPtr(info);
    std::variant<void*, panda::CopyableGlobal<panda::JSValueRef>> retVal = info.GetReturnValue();
    auto jsVal = std::get_if<panda::CopyableGlobal<panda::JSValueRef>>(&retVal);
    ACE_BUILD_TRACE_END()
    if (jsVal) {
        return jsVal->ToLocal();
    }
    return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
}

template<typename C>
template<typename... Args>
panda::Local<panda::JSValueRef> JsiClass<C>::InternalConstructor(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    panda::Local<panda::JSValueRef> newTarget = runtimeCallInfo->GetNewTargetRef();
    EcmaVM* vm = runtimeCallInfo->GetVM();
    if (!newTarget->IsFunction(vm)) {
        return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(runtimeCallInfo->GetVM()));
    }
    panda::Local<panda::JSValueRef> thisObj = runtimeCallInfo->GetThisRef();
    auto tuple = __detail__::ToTuple<std::decay_t<Args>...>(runtimeCallInfo);
    C* instance = FunctionUtils::ConstructFromTuple<C>(tuple);
    Local<ObjectRef>(thisObj)->SetNativePointerFieldCount(vm, 1);
    panda::Local<panda::ObjectRef>(thisObj)->SetNativePointerField(vm, 0, static_cast<void*>(instance));
    return thisObj;
}

template<typename C>
bool JsiClass<C>::CheckIfConstructCall(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    return true;
}

template<typename C>
panda::Local<panda::JSValueRef> JsiClass<C>::ConstructorInterceptor(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    panda::Local<panda::JSValueRef> newTarget = runtimeCallInfo->GetNewTargetRef();
    EcmaVM* vm = runtimeCallInfo->GetVM();
    if (!newTarget->IsFunction(vm)) {
        return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    }
    return constructor_(runtimeCallInfo);
}

panda::Local<panda::JSValueRef> JsiJSConstructorInterceptor(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    EcmaVM* vm = runtimeCallInfo->GetVM();
    panda::Local<panda::JSValueRef> newTarget = runtimeCallInfo->GetNewTargetRef();
    auto* binding = reinterpret_cast<JsiClassConstructorBinding*>(runtimeCallInfo->GetData());
    if (binding == nullptr) {
        panda::JSNApi::ThrowException(
            vm, panda::Exception::TypeError(vm, panda::StringRef::NewFromUtf8(vm, "Constructor binding is null")));
        return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
    }
    if (newTarget->IsFunction(vm) && binding->jsConstructor != nullptr) {
        JsiCallbackInfo info(runtimeCallInfo);
        binding->jsConstructor(info);
        auto retVal = info.GetReturnValue();
        if (retVal.valueless_by_exception()) {
            return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
        }
        auto instance = std::get_if<void*>(&retVal);
        if (instance != nullptr) {
            panda::Local<panda::JSValueRef> thisObj = runtimeCallInfo->GetThisRef();
            Local<ObjectRef>(thisObj)->SetNativePointerFieldCount(vm, 1);
            size_t nativeSize = info.GetSize();
            Local<ObjectRef>(thisObj)->SetNativePointerField(vm, 0, *instance,
                JsiJSNativePointerDestructorInterceptor,
                binding, nativeSize);
            return thisObj;
        }
    }
    return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
}

inline void JsiJSNativePointerDestructorInterceptor(void* env, void* nativePtr, void* data)
{
    auto* binding = static_cast<JsiClassConstructorBinding*>(data);
    if (binding != nullptr && binding->jsDestructorErased != nullptr) {
        binding->jsDestructorErased(nativePtr);
    }
}

template<typename C>
panda::Local<panda::JSValueRef> JsiClass<C>::NewInstance()
{
    return JsiClassBase::NewInstanceImpl(classFunction_);
}
} // namespace OHOS::Ace::Framework
