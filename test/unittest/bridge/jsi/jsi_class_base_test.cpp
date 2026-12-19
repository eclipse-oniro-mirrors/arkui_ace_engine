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

#include "gtest/gtest.h"

#include <string>
#include <unordered_map>

#include "frameworks/bridge/declarative_frontend/engine/bindings_defines.h"
#include "frameworks/bridge/declarative_frontend/engine/jsi/jsi_bindings.h"
#include "frameworks/bridge/declarative_frontend/engine/jsi/jsi_class_base.h"
#include "test/mock/frameworks/bridge/js_frontend/engine/jsi/mock_ark_js_runtime.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace::Framework;

class JsiClassBaseTest : public testing::Test {
public:
    static void SetUpTestSuite() {}
    static void TearDownTestSuite() {}
    void SetUp() override {}
    void TearDown() override
    {
        // Clean up the global registry so a failed/skipped test cannot leak
        // registered callbacks into subsequent tests.
        JsiClassBase::UnDeclareAll();
    }
};

/**
 * @tc.name: JsiClassBaseRegisterUnDeclare001
 * @tc.desc: Test RegisterUnDeclare with valid function pointer
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseRegisterUnDeclare001, TestSize.Level1)
{
    // UnDeclareFunc is a plain function pointer, so the callback lambda must be
    // captureless and can only touch static storage; reset it here to keep the
    // test repeatable under --gtest_repeat.
    static bool called = false;
    called = false;
    JsiClassBase::UnDeclareFunc fn = []() { called = true; };
    JsiClassBase::RegisterUnDeclare(fn);
    // RegisterUnDeclare should succeed without crash
    // Clean up
    JsiClassBase::UnDeclareAll();
    EXPECT_TRUE(called);
}

/**
 * @tc.name: JsiClassBaseRegisterUnDeclare002
 * @tc.desc: Test RegisterUnDeclare with nullptr (safe no-op, registry unaffected)
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseRegisterUnDeclare002, TestSize.Level1)
{
    // nullptr is rejected without registering (JsiClassBase::RegisterUnDeclare).
    // The registry has no externally observable state, so the no-op is verified
    // by confirming that registration and dispatch still work afterwards.
    static bool called = false;
    called = false;
    JsiClassBase::RegisterUnDeclare(nullptr); // should be a safe no-op
    JsiClassBase::UnDeclareFunc fn = []() { called = true; };
    JsiClassBase::RegisterUnDeclare(fn);
    JsiClassBase::UnDeclareAll();
    EXPECT_TRUE(called);
}

/**
 * @tc.name: JsiClassBaseRegisterUnDeclare003
 * @tc.desc: Test RegisterUnDeclare with duplicate function (registry is a set)
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseRegisterUnDeclare003, TestSize.Level1)
{
    static int callCount = 0;
    callCount = 0;
    auto func = []() { callCount++; };
    JsiClassBase::RegisterUnDeclare(func);
    JsiClassBase::RegisterUnDeclare(func); // duplicate
    JsiClassBase::UnDeclareAll();
    // Set semantics: only called once even if registered twice
    EXPECT_EQ(callCount, 1);
}

/**
 * @tc.name: JsiClassBaseUnDeclareAll001
 * @tc.desc: Test UnDeclareAll invokes all registered functions and clears registry
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseUnDeclareAll001, TestSize.Level1)
{
    static int counter = 0;
    counter = 0;
    constexpr int expectedTotal = 111; // 1 + 10 + 100
    auto fn1 = []() { counter += 1; };
    auto fn2 = []() { counter += 10; };
    auto fn3 = []() { counter += 100; };
    JsiClassBase::RegisterUnDeclare(fn1);
    JsiClassBase::RegisterUnDeclare(fn2);
    JsiClassBase::RegisterUnDeclare(fn3);
    JsiClassBase::UnDeclareAll();
    EXPECT_EQ(counter, expectedTotal);
    // After UnDeclareAll, registry should be empty; calling again should not re-invoke
    JsiClassBase::UnDeclareAll();
    EXPECT_EQ(counter, expectedTotal);
}

/**
 * @tc.name: JsiClassBaseUnDeclareAll002
 * @tc.desc: Test UnDeclareAll with empty registry (should be safe no-op)
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseUnDeclareAll002, TestSize.Level1)
{
    JsiClassBase::UnDeclareAll();
    SUCCEED();
}

/**
 * @tc.name: JsiClassBaseDeclareImpl001
 * @tc.desc: Test DeclareImpl resets className and clears all function maps
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseDeclareImpl001, TestSize.Level1)
{
    JsiFunctionMap staticFns;
    JsiFunctionMap customFns;
    JsiFunctionMap customGetFns;
    JsiFunctionMap customSetFns;
    panda::Global<panda::FunctionRef> classFn;
    std::string className = "oldName";

    // Insert dummy entries (empty Global handles are safe to clear)
    staticFns.emplace("staticMethod", panda::Global<panda::FunctionRef>());
    customFns.emplace("customMethod", panda::Global<panda::FunctionRef>());
    customGetFns.emplace("getter", panda::Global<panda::FunctionRef>());
    customSetFns.emplace("setter", panda::Global<panda::FunctionRef>());

    JsiClassBase::DeclareImpl("testClass", className, staticFns, customFns, customGetFns, customSetFns, classFn);

    EXPECT_EQ(className, "testClass");
    EXPECT_TRUE(staticFns.empty());
    EXPECT_TRUE(customFns.empty());
    EXPECT_TRUE(customGetFns.empty());
    EXPECT_TRUE(customSetFns.empty());
}

/**
 * @tc.name: JsiClassBaseDeclareImpl002
 * @tc.desc: Test DeclareImpl with already-empty maps (should be safe)
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseDeclareImpl002, TestSize.Level1)
{
    JsiFunctionMap staticFns;
    JsiFunctionMap customFns;
    JsiFunctionMap customGetFns;
    JsiFunctionMap customSetFns;
    panda::Global<panda::FunctionRef> classFn;
    std::string className;

    JsiClassBase::DeclareImpl("freshClass", className, staticFns, customFns, customGetFns, customSetFns, classFn);

    EXPECT_EQ(className, "freshClass");
    EXPECT_TRUE(staticFns.empty());
}

/**
 * @tc.name: JsiClassBaseUnDeclareImpl001
 * @tc.desc: Test UnDeclareImpl clears className and all function maps
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseUnDeclareImpl001, TestSize.Level1)
{
    JsiFunctionMap staticFns;
    JsiFunctionMap customFns;
    JsiFunctionMap customGetFns;
    JsiFunctionMap customSetFns;
    panda::Global<panda::FunctionRef> classFn;
    std::string className = "someClass";

    // Insert dummy entries (empty Global handles are safe to clear)
    staticFns.emplace("staticMethod", panda::Global<panda::FunctionRef>());
    customFns.emplace("customMethod", panda::Global<panda::FunctionRef>());
    customGetFns.emplace("getter", panda::Global<panda::FunctionRef>());
    customSetFns.emplace("setter", panda::Global<panda::FunctionRef>());

    JsiClassBase::UnDeclareImpl(className, staticFns, customFns, customGetFns, customSetFns, classFn);

    EXPECT_TRUE(className.empty());
    EXPECT_TRUE(staticFns.empty());
    EXPECT_TRUE(customFns.empty());
    EXPECT_TRUE(customGetFns.empty());
    EXPECT_TRUE(customSetFns.empty());
}

/**
 * @tc.name: JsiClassBaseUnDeclareImpl002
 * @tc.desc: Test UnDeclareImpl with already-empty maps (should be safe)
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseUnDeclareImpl002, TestSize.Level1)
{
    JsiFunctionMap staticFns;
    JsiFunctionMap customFns;
    JsiFunctionMap customGetFns;
    JsiFunctionMap customSetFns;
    panda::Global<panda::FunctionRef> classFn;
    std::string className;

    JsiClassBase::UnDeclareImpl(className, staticFns, customFns, customGetFns, customSetFns, classFn);

    EXPECT_TRUE(className.empty());
    EXPECT_TRUE(staticFns.empty());
}

/**
 * @tc.name: JsiClassBaseInheritImpl001
 * @tc.desc: Test InheritImpl copies base functions without overriding existing ones
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseInheritImpl001, TestSize.Level1)
{
    JsiFunctionMap baseStaticFns;
    JsiFunctionMap baseCustomFns;
    JsiFunctionMap staticFns;
    JsiFunctionMap customFns;

    // Insert dummy entries (empty Global handles are safe to clear)
    staticFns.emplace("existingStatic", panda::Global<panda::FunctionRef>());
    customFns.emplace("existingCustom", panda::Global<panda::FunctionRef>());
    baseStaticFns.emplace("existingStatic", panda::Global<panda::FunctionRef>());
    baseStaticFns.emplace("newStatic", panda::Global<panda::FunctionRef>());
    baseCustomFns.emplace("existingCustom", panda::Global<panda::FunctionRef>());
    baseCustomFns.emplace("newCustom", panda::Global<panda::FunctionRef>());

    JsiClassBase::InheritImpl(baseStaticFns, baseCustomFns, staticFns, customFns);

    EXPECT_EQ(staticFns.size(), 2); // existingStatic kept, newStatic added
    EXPECT_EQ(customFns.size(), 2);
    EXPECT_NE(staticFns.find("newStatic"), staticFns.end());
    EXPECT_NE(customFns.find("newCustom"), customFns.end());
}

/**
 * @tc.name: JsiClassBaseInheritImpl002
 * @tc.desc: Test InheritImpl with empty base maps (should be safe no-op)
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseTest, JsiClassBaseInheritImpl002, TestSize.Level1)
{
    JsiFunctionMap baseStaticFns;
    JsiFunctionMap baseCustomFns;
    JsiFunctionMap staticFns;
    JsiFunctionMap customFns;

    JsiClassBase::InheritImpl(baseStaticFns, baseCustomFns, staticFns, customFns);

    EXPECT_TRUE(staticFns.empty());
    EXPECT_TRUE(customFns.empty());
}

namespace {
struct JSFunctionBindingDummy {
    void TestMethod() {}
};

void TestStaticFunction() {}
} // namespace

class IFunctionBindingTest : public testing::Test {
public:
    static void SetUpTestSuite() {}
    static void TearDownTestSuite() {}
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @tc.name: IFunctionBindingClassName001
 * @tc.desc: Test SetClassName and ClassName roundtrip on a member function binding
 * @tc.type: FUNC
 */
HWTEST_F(IFunctionBindingTest, IFunctionBindingClassName001, TestSize.Level1)
{
    // Bindings self-register into a thread-local registry that owns them; do not delete.
    auto* binding = new FunctionBinding<JSFunctionBindingDummy, void>(
        "TestMethod", MethodOptions::NONE, &JSFunctionBindingDummy::TestMethod);
    binding->SetClassName("DummyClass");
    EXPECT_STREQ(binding->ClassName(), "DummyClass");
    EXPECT_STREQ(binding->Name(), "TestMethod");
}

/**
 * @tc.name: IFunctionBindingClassName002
 * @tc.desc: Test ClassName returns empty string before SetClassName
 * @tc.type: FUNC
 */
HWTEST_F(IFunctionBindingTest, IFunctionBindingClassName002, TestSize.Level1)
{
    auto* binding = new FunctionBinding<JSFunctionBindingDummy, void>(
        "TestMethod", MethodOptions::NONE, &JSFunctionBindingDummy::TestMethod);
    EXPECT_STREQ(binding->ClassName(), "");
}

/**
 * @tc.name: IFunctionBindingClassName003
 * @tc.desc: Test SetClassName and ClassName on a static function binding
 * @tc.type: FUNC
 */
HWTEST_F(IFunctionBindingTest, IFunctionBindingClassName003, TestSize.Level1)
{
    auto* binding = new StaticFunctionBinding<void>("TestStatic", MethodOptions::NONE, &TestStaticFunction);
    binding->SetClassName("DummyClass");
    EXPECT_STREQ(binding->ClassName(), "DummyClass");
}

namespace OHOS::Ace::Framework {
namespace {
struct CtorCallRecord {
    bool called = false;
    void* data = nullptr;
};

CtorCallRecord g_ctorCall;

panda::Local<panda::JSValueRef> NoopCallback(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    EcmaVM* vm = runtimeCallInfo->GetVM();
    return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
}

panda::Local<panda::JSValueRef> CtorFlagCallback(panda::JsiRuntimeCallInfo* runtimeCallInfo)
{
    g_ctorCall.called = true;
    g_ctorCall.data = runtimeCallInfo->GetData();
    EcmaVM* vm = runtimeCallInfo->GetVM();
    return panda::Local<panda::JSValueRef>(panda::JSValueRef::Undefined(vm));
}

panda::Local<panda::JSValueRef> GetProperty(EcmaVM* vm, const panda::Local<panda::JSValueRef>& owner,
    const char* key)
{
    return panda::Local<panda::ObjectRef>(owner)->Get(vm, panda::StringRef::NewFromUtf8(vm, key));
}
} // namespace
} // namespace OHOS::Ace::Framework

class JsiClassBaseImplTest : public testing::Test {
public:
    void SetUp() override
    {
        panda::RuntimeOption option;
        option.SetLogLevel(panda::RuntimeOption::LOG_LEVEL::ERROR);
        vm_ = panda::JSNApi::CreateJSVM(option);
        ASSERT_NE(vm_, nullptr);
        SetMockEcmaVm(vm_);
        g_ctorCall = CtorCallRecord();
    }

    void TearDown() override
    {
        SetMockEcmaVm(nullptr);
        if (vm_ != nullptr) {
            panda::JSNApi::DestroyJSVM(vm_);
            vm_ = nullptr;
        }
    }

protected:
    EcmaVM* vm_ = nullptr;
};

/**
 * @tc.name: JsiClassBaseAddMethodImpl001
 * @tc.desc: Test AddMethodImpl stores native function bindings in the custom function map
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseImplTest, JsiClassBaseAddMethodImpl001, TestSize.Level1)
{
    panda::LocalScope scope(vm_);
    JsiFunctionMap customFns;
    JsiClassBase::AddMethodImpl("memberMethod", NoopCallback, nullptr, customFns);
    static int dummyData = 0;
    JsiClassBase::AddMethodImpl("memberMethodWithData", NoopCallback, &dummyData, customFns);
    ASSERT_EQ(customFns.size(), 2);
    EXPECT_TRUE(customFns.find("memberMethod")->second.ToLocal()->IsFunction(vm_));
    EXPECT_TRUE(customFns.find("memberMethodWithData")->second.ToLocal()->IsFunction(vm_));
}

/**
 * @tc.name: JsiClassBaseAddStaticMethodImpl001
 * @tc.desc: Test AddStaticMethodImpl stores native function bindings in the static function map
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseImplTest, JsiClassBaseAddStaticMethodImpl001, TestSize.Level1)
{
    panda::LocalScope scope(vm_);
    JsiFunctionMap staticFns;
    JsiClassBase::AddStaticMethodImpl("staticMethod", NoopCallback, nullptr, staticFns);
    ASSERT_EQ(staticFns.size(), 1);
    EXPECT_TRUE(staticFns.find("staticMethod")->second.ToLocal()->IsFunction(vm_));
}

/**
 * @tc.name: JsiClassBaseAddGetterSetterImpl001
 * @tc.desc: Test AddGetterSetterImpl stores getter and setter bindings in both maps
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseImplTest, JsiClassBaseAddGetterSetterImpl001, TestSize.Level1)
{
    panda::LocalScope scope(vm_);
    JsiFunctionMap customGetFns;
    JsiFunctionMap customSetFns;
    JsiClassBase::AddGetterSetterImpl("prop", NoopCallback, nullptr, NoopCallback, nullptr,
        customGetFns, customSetFns);
    ASSERT_EQ(customGetFns.size(), 1);
    ASSERT_EQ(customSetFns.size(), 1);
    EXPECT_TRUE(customGetFns.find("prop")->second.ToLocal()->IsFunction(vm_));
    EXPECT_TRUE(customSetFns.find("prop")->second.ToLocal()->IsFunction(vm_));
}

/**
 * @tc.name: JsiClassBaseBindWithCtorImpl001
 * @tc.desc: Test BindWithCtorImpl installs class function with methods and forwards ctor data
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseImplTest, JsiClassBaseBindWithCtorImpl001, TestSize.Level1)
{
    panda::LocalScope scope(vm_);
    JsiFunctionMap staticFns;
    JsiFunctionMap customFns;
    JsiFunctionMap customGetFns;
    JsiFunctionMap customSetFns;
    staticFns.emplace("staticMethod",
        panda::Global<panda::FunctionRef>(vm_, panda::FunctionRef::New(vm_, NoopCallback)));
    customFns.emplace("memberMethod",
        panda::Global<panda::FunctionRef>(vm_, panda::FunctionRef::New(vm_, NoopCallback)));
    customGetFns.emplace("prop",
        panda::Global<panda::FunctionRef>(vm_, panda::FunctionRef::New(vm_, NoopCallback)));
    customSetFns.emplace("prop",
        panda::Global<panda::FunctionRef>(vm_, panda::FunctionRef::New(vm_, NoopCallback)));

    JsiClassConstructorBinding ctorBinding;
    panda::Global<panda::FunctionRef> classFn;
    auto target = panda::ObjectRef::New(vm_);
    JsiClassBase::BindWithCtorImpl(target, "TestClass", "TestClass", CtorFlagCallback,
        static_cast<void*>(&ctorBinding), staticFns, customFns, customGetFns, customSetFns, classFn);

    auto bound = target->Get(vm_, panda::StringRef::NewFromUtf8(vm_, "TestClass"));
    ASSERT_TRUE(bound->IsFunction(vm_));
    EXPECT_TRUE(GetProperty(vm_, bound, "staticMethod")->IsFunction(vm_));
    auto prototype = panda::Local<panda::ObjectRef>(
        panda::Local<panda::FunctionRef>(bound)->GetFunctionPrototype(vm_));
    EXPECT_TRUE(prototype->Get(vm_, panda::StringRef::NewFromUtf8(vm_, "memberMethod"))->IsFunction(vm_));
    EXPECT_TRUE(prototype->Get(vm_, panda::StringRef::NewFromUtf8(vm_, "constructor"))->IsFunction(vm_));

    auto instance = JsiClassBase::NewInstanceImpl(classFn);
    EXPECT_FALSE(instance.IsEmpty());
    EXPECT_TRUE(g_ctorCall.called);
    EXPECT_EQ(g_ctorCall.data, static_cast<void*>(&ctorBinding));
}

/**
 * @tc.name: JsiClassBaseStaticConstantImpl001
 * @tc.desc: Test StaticConstantImpl sets a string constant property on the class function
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseImplTest, JsiClassBaseStaticConstantImpl001, TestSize.Level1)
{
    panda::LocalScope scope(vm_);
    panda::Global<panda::FunctionRef> classFn(vm_,
        panda::FunctionRef::NewClassFunction(vm_, NoopCallback, nullptr, nullptr));
    JsiClassBase::StaticConstantImpl("CONST_NAME", "constValue", classFn);
    auto value = GetProperty(vm_, classFn.ToLocal(), "CONST_NAME");
    ASSERT_TRUE(value->IsString(vm_));
    EXPECT_EQ(value->ToString(vm_)->ToString(vm_), "constValue");
}

/**
 * @tc.name: JsiClassBaseInheritAndBindImpl001
 * @tc.desc: Test InheritAndBindImpl binds fully when only the base class exists on the target
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseImplTest, JsiClassBaseInheritAndBindImpl001, TestSize.Level1)
{
    panda::LocalScope scope(vm_);
    auto target = panda::ObjectRef::New(vm_);
    auto baseFn = panda::FunctionRef::New(vm_, NoopCallback);
    target->Set(vm_, panda::StringRef::NewFromUtf8(vm_, "BaseClass"),
        panda::Local<panda::JSValueRef>(baseFn));

    JsiFunctionMap customFns;
    customFns.emplace("memberMethod",
        panda::Global<panda::FunctionRef>(vm_, panda::FunctionRef::New(vm_, NoopCallback)));

    JsiFunctionMap staticFns;
    JsiFunctionMap customGetFns;
    JsiFunctionMap customSetFns;
    JsiClassConstructorBinding ctorBinding;
    panda::Global<panda::FunctionRef> classFn;
    JsiClassBase::InheritAndBindImpl(target, "TestClass", "TestClass", "BaseClass", CtorFlagCallback,
        ctorBinding, nullptr, nullptr, nullptr, staticFns, customFns, customGetFns, customSetFns, classFn);

    auto bound = target->Get(vm_, panda::StringRef::NewFromUtf8(vm_, "TestClass"));
    ASSERT_TRUE(bound->IsFunction(vm_));
    auto prototype = panda::Local<panda::ObjectRef>(
        panda::Local<panda::FunctionRef>(bound)->GetFunctionPrototype(vm_));
    EXPECT_TRUE(prototype->Get(vm_, panda::StringRef::NewFromUtf8(vm_, "memberMethod"))->IsFunction(vm_));

    auto instance = JsiClassBase::NewInstanceImpl(classFn);
    EXPECT_FALSE(instance.IsEmpty());
    EXPECT_TRUE(g_ctorCall.called);
    EXPECT_EQ(g_ctorCall.data, static_cast<void*>(&ctorBinding));
}

/**
 * @tc.name: JsiClassBaseInheritAndBindImpl002
 * @tc.desc: Test InheritAndBindImpl full path binds class function with prototype chain
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseImplTest, JsiClassBaseInheritAndBindImpl002, TestSize.Level1)
{
    panda::LocalScope scope(vm_);
    auto target = panda::ObjectRef::New(vm_);
    auto derived = panda::FunctionRef::New(vm_, NoopCallback);
    target->Set(vm_, panda::StringRef::NewFromUtf8(vm_, "TestClass"),
        panda::Local<panda::JSValueRef>(derived));
    auto baseFn = panda::FunctionRef::New(vm_, NoopCallback);
    target->Set(vm_, panda::StringRef::NewFromUtf8(vm_, "BaseClass"),
        panda::Local<panda::JSValueRef>(baseFn));

    JsiFunctionMap staticFns;
    JsiFunctionMap customFns;
    JsiFunctionMap customGetFns;
    JsiFunctionMap customSetFns;
    staticFns.emplace("staticMethod",
        panda::Global<panda::FunctionRef>(vm_, panda::FunctionRef::New(vm_, NoopCallback)));
    customFns.emplace("memberMethod",
        panda::Global<panda::FunctionRef>(vm_, panda::FunctionRef::New(vm_, NoopCallback)));
    customGetFns.emplace("prop",
        panda::Global<panda::FunctionRef>(vm_, panda::FunctionRef::New(vm_, NoopCallback)));
    customSetFns.emplace("prop",
        panda::Global<panda::FunctionRef>(vm_, panda::FunctionRef::New(vm_, NoopCallback)));

    JsiClassConstructorBinding ctorBinding;
    panda::Global<panda::FunctionRef> classFn;
    JsiClassBase::InheritAndBindImpl(target, "TestClass", "TestClass", "BaseClass", CtorFlagCallback,
        ctorBinding, nullptr, nullptr, nullptr, staticFns, customFns, customGetFns, customSetFns, classFn);

    auto bound = target->Get(vm_, panda::StringRef::NewFromUtf8(vm_, "TestClass"));
    ASSERT_TRUE(bound->IsFunction(vm_));
    EXPECT_TRUE(GetProperty(vm_, bound, "staticMethod")->IsFunction(vm_));
    auto prototype = panda::Local<panda::ObjectRef>(
        panda::Local<panda::FunctionRef>(bound)->GetFunctionPrototype(vm_));
    EXPECT_TRUE(prototype->Get(vm_, panda::StringRef::NewFromUtf8(vm_, "memberMethod"))->IsFunction(vm_));
    EXPECT_TRUE(prototype->Get(vm_, panda::StringRef::NewFromUtf8(vm_, "constructor"))->IsFunction(vm_));

    auto instance = JsiClassBase::NewInstanceImpl(classFn);
    EXPECT_FALSE(instance.IsEmpty());
    EXPECT_TRUE(g_ctorCall.called);
    EXPECT_EQ(g_ctorCall.data, static_cast<void*>(&ctorBinding));
}

/**
 * @tc.name: JsiClassBaseNewInstanceImpl001
 * @tc.desc: Test NewInstanceImpl invokes the class constructor with ctor data
 * @tc.type: FUNC
 */
HWTEST_F(JsiClassBaseImplTest, JsiClassBaseNewInstanceImpl001, TestSize.Level1)
{
    panda::LocalScope scope(vm_);
    static int ctorData = 0;
    panda::Global<panda::FunctionRef> classFn(vm_,
        panda::FunctionRef::NewClassFunction(vm_, CtorFlagCallback, nullptr, &ctorData));
    auto instance = JsiClassBase::NewInstanceImpl(classFn);
    EXPECT_TRUE(g_ctorCall.called);
    EXPECT_EQ(g_ctorCall.data, static_cast<void*>(&ctorData));
    EXPECT_FALSE(instance.IsEmpty());
}

