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
#include <cstdint>
#include <cstring>
#include <functional>
#include <list>
#include <map>
#include <mutex>
#include <set>
#include <thread>
#include <vector>

#include "gtest/gtest.h"

// MediaQueryListener is only defined in mediaquery.cpp, so the source file is included directly.
#include "interfaces/ets/ani/mediaquery/src/mediaquery.cpp"

using namespace testing;
using namespace testing::ext;

// Defined in the global namespace to match the friend declaration in mediaquery.cpp.
class MediaQueryAniTestPeer {
public:
    static void PushCallback(MediaQueryListener* listener, ani_ref ref)
    {
        std::lock_guard<std::mutex> lock(MediaQueryListener::mutex_);
        listener->cbList_.emplace_back(ref);
    }

    static void RegisterListener(MediaQueryListener* listener)
    {
        std::lock_guard<std::mutex> lock(MediaQueryListener::mutex_);
        MediaQueryListener::listenerSets_[OHOS::Ace::WeakPtr<OHOS::Ace::ArktsFrontend>()]
            .emplace(listener);
    }

    static void DestroyListener(MediaQueryListener* listener)
    {
        delete listener;
    }

    static size_t ListenerSetCount()
    {
        std::lock_guard<std::mutex> lock(MediaQueryListener::mutex_);
        return MediaQueryListener::listenerSets_.size();
    }

    static uint32_t DispatchDepth()
    {
        std::lock_guard<std::mutex> lock(MediaQueryListener::mutex_);
        return MediaQueryListener::dispatchDepth_;
    }
};

namespace OHOS::Ace {
namespace {
std::atomic<int32_t> g_createCount = 0;
std::atomic<int32_t> g_deleteCount = 0;
std::atomic<int32_t> g_funcCallCount = 0;
std::mutex g_liveMutex;
std::set<uintptr_t> g_liveRefs;
std::function<void(ani_ref)> g_onFunctionCall;
std::map<uintptr_t, MediaQueryListener*> g_listenerRegistry;
uintptr_t g_nextHandle = 0x10000;
ani_env g_mockEnv = {};
ani_vm g_mockVm = {};

ani_status MockGlobalReference_Create(ani_env*, ani_ref ref, ani_ref* result)
{
    *result = ref;
    {
        std::lock_guard<std::mutex> lock(g_liveMutex);
        g_liveRefs.insert(reinterpret_cast<uintptr_t>(ref));
    }
    ++g_createCount;
    return ANI_OK;
}

ani_status MockGlobalReference_Delete(ani_env*, ani_ref gref)
{
    {
        std::lock_guard<std::mutex> lock(g_liveMutex);
        EXPECT_TRUE(g_liveRefs.erase(reinterpret_cast<uintptr_t>(gref)) != 0);
    }
    ++g_deleteCount;
    return ANI_OK;
}

ani_status MockWeakReference_Create(ani_env*, ani_ref ref, ani_wref* result)
{
    *result = reinterpret_cast<ani_wref>(ref);
    return ANI_OK;
}

ani_status MockWeakReference_GetReference(ani_env*, ani_wref wref, ani_boolean* wasReleased, ani_ref* result)
{
    *wasReleased = ANI_FALSE;
    *result = reinterpret_cast<ani_ref>(wref);
    return ANI_OK;
}

ani_status MockReference_StrictEquals(ani_env*, ani_ref ref0, ani_ref ref1, ani_boolean* result)
{
    *result = (ref0 == ref1) ? ANI_TRUE : ANI_FALSE;
    return ANI_OK;
}

ani_status MockFunctionalObject_Call(ani_env*, ani_fn_object fn, ani_size, ani_ref*, ani_ref* result)
{
    *result = nullptr;
    ++g_funcCallCount;
    if (g_onFunctionCall) {
        auto hook = g_onFunctionCall;
        if (hook) {
            hook(reinterpret_cast<ani_ref>(fn));
        }
    }
    return ANI_OK;
}

ani_status MockReference_IsUndefined(ani_env*, ani_ref ref, ani_boolean* result)
{
    *result = (ref == nullptr) ? ANI_TRUE : ANI_FALSE;
    return ANI_OK;
}

ani_status MockObject_GetFieldByName_Long(ani_env*, ani_object object, const char* name, ani_long* result)
{
    *result = 0;
    if (std::strcmp(name, "nativeSerializerResult") == 0) {
        auto iter = g_listenerRegistry.find(reinterpret_cast<uintptr_t>(object));
        if (iter != g_listenerRegistry.end()) {
            *result = reinterpret_cast<ani_long>(iter->second);
        }
    }
    return ANI_OK;
}

ani_status MockCreateLocalScope(ani_env*, ani_size)
{
    return ANI_OK;
}

ani_status MockDestroyLocalScope(ani_env*)
{
    return ANI_OK;
}

ani_status MockGetVM(ani_env*, ani_vm** result)
{
    *result = &g_mockVm;
    return ANI_OK;
}

ani_status MockVMGetEnv(ani_vm*, uint32_t, ani_env** result)
{
    *result = &g_mockEnv;
    return ANI_OK;
}

ani_status MockFindClass(ani_env*, const char*, ani_class* result)
{
    *result = reinterpret_cast<ani_class>(static_cast<uintptr_t>(0x1234));
    return ANI_OK;
}

ani_status MockClass_FindMethod(ani_env*, ani_class, const char*, const char*, ani_method* result)
{
    *result = reinterpret_cast<ani_method>(static_cast<uintptr_t>(0x5678));
    return ANI_OK;
}

ani_status MockString_NewUTF8(ani_env*, const char*, ani_size, ani_string* result)
{
    *result = reinterpret_cast<ani_string>(static_cast<uintptr_t>(0x9999));
    return ANI_OK;
}

ani_status MockObject_New_V(ani_env*, ani_class, ani_method, ani_object* result, va_list)
{
    *result = reinterpret_cast<ani_object>(static_cast<uintptr_t>(0xABCD));
    return ANI_OK;
}

ani_status MockObject_SetFieldByName_Boolean(ani_env*, ani_object, const char*, ani_boolean)
{
    return ANI_OK;
}

ani_status MockObject_SetFieldByName_Ref(ani_env*, ani_object, const char*, ani_ref)
{
    return ANI_OK;
}

void InitAniMocks()
{
    static struct __ani_interaction_api envApi = {};
    envApi.GetVM = MockGetVM;
    envApi.GlobalReference_Create = MockGlobalReference_Create;
    envApi.GlobalReference_Delete = MockGlobalReference_Delete;
    envApi.WeakReference_Create = MockWeakReference_Create;
    envApi.WeakReference_GetReference = MockWeakReference_GetReference;
    envApi.Reference_StrictEquals = MockReference_StrictEquals;
    envApi.FunctionalObject_Call = MockFunctionalObject_Call;
    envApi.Reference_IsUndefined = MockReference_IsUndefined;
    envApi.Object_GetFieldByName_Long = MockObject_GetFieldByName_Long;
    envApi.CreateLocalScope = MockCreateLocalScope;
    envApi.DestroyLocalScope = MockDestroyLocalScope;
    envApi.FindClass = MockFindClass;
    envApi.Class_FindMethod = MockClass_FindMethod;
    envApi.String_NewUTF8 = MockString_NewUTF8;
    envApi.Object_New_V = MockObject_New_V;
    envApi.Object_SetFieldByName_Boolean = MockObject_SetFieldByName_Boolean;
    envApi.Object_SetFieldByName_Ref = MockObject_SetFieldByName_Ref;
    g_mockEnv.c_api = &envApi;

    static struct __ani_vm_api vmApi = {};
    vmApi.GetEnv = MockVMGetEnv;
    g_mockVm.c_api = &vmApi;
}
} // namespace

// Test peer that reaches private state of the file-local MediaQueryListener for registration
// and verification. OnIdlCallback(nullptr) keys listenerSets_ with an empty WeakPtr, so
// listeners registered under the same empty key are dispatched without any ArkTS frontend.
// (Class body defined above in the global namespace, before the OHOS::Ace mocks.)

class MediaQueryAniTest : public testing::Test {
public:
    void SetUp() override
    {
        InitAniMocks();
        g_createCount = 0;
        g_deleteCount = 0;
        g_funcCallCount = 0;
        g_onFunctionCall = nullptr;
        g_listenerRegistry.clear();
        g_nextHandle = 0x10000;
        {
            std::lock_guard<std::mutex> lock(g_liveMutex);
            g_liveRefs.clear();
        }
    }
    void TearDown() override {}

    MediaQueryListener* CreateListener(const std::string& media = "screen and (min-width: 100px)")
    {
        auto* listener = new MediaQueryListener(true, media);
        ani_object object = reinterpret_cast<ani_object>(g_nextHandle++);
        g_listenerRegistry[reinterpret_cast<uintptr_t>(object)] = listener;
        // On() returns early without a frontend, but GetListener -> Initialize still sets vm_,
        // which Off()/TriggerAllCallbacks()/~MediaQueryListener() require.
        MediaQueryListener::On(&g_mockEnv, object, reinterpret_cast<ani_object>(static_cast<uintptr_t>(1)));
        return listener;
    }

    ani_object ObjectOf(MediaQueryListener* listener)
    {
        for (auto& item : g_listenerRegistry) {
            if (item.second == listener) {
                return reinterpret_cast<ani_object>(item.first);
            }
        }
        return nullptr;
    }

    ani_ref MakeRef(uintptr_t value)
    {
        ani_ref ref = reinterpret_cast<ani_ref>(value);
        {
            std::lock_guard<std::mutex> lock(g_liveMutex);
            g_liveRefs.insert(value);
        }
        ++g_createCount;
        return ref;
    }

    size_t LiveRefCount()
    {
        std::lock_guard<std::mutex> lock(g_liveMutex);
        return g_liveRefs.size();
    }
};

/**
 * @tc.name: MediaQueryAniTest001
 * @tc.desc: Test offChange without arguments deletes every callback reference exactly once
 *           while no dispatch round is in flight.
 * @tc.type: FUNC
 */
HWTEST_F(MediaQueryAniTest, MediaQueryAniTest001, TestSize.Level1)
{
    /**
     * @tc.step1: Register two callback references and call offChange() without a callback.
     * @tc.expected: Both references are deleted exactly once and the callback list is empty.
     */
    MediaQueryListener* listener = CreateListener();
    ani_object object = ObjectOf(listener);
    MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x11));
    MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x22));
    MediaQueryListener::Off(&g_mockEnv, object, nullptr);
    EXPECT_EQ(g_createCount, 2);
    EXPECT_EQ(g_deleteCount, 2);
    EXPECT_EQ(LiveRefCount(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::DispatchDepth(), 0);
    MediaQueryAniTestPeer::DestroyListener(listener);
}

/**
 * @tc.name: MediaQueryAniTest002
 * @tc.desc: Test offChange with a callback argument removes only the matched callback
 *           reference and deletes it exactly once.
 * @tc.type: FUNC
 */
HWTEST_F(MediaQueryAniTest, MediaQueryAniTest002, TestSize.Level1)
{
    /**
     * @tc.step1: Register two callback references and call offChange(cb) for the second one.
     * @tc.expected: Only the matched reference is removed and deleted once, the other survives.
     */
    MediaQueryListener* listener = CreateListener();
    ani_object object = ObjectOf(listener);
    MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x11));
    MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x22));
    MediaQueryListener::Off(&g_mockEnv, object, reinterpret_cast<ani_object>(static_cast<uintptr_t>(0x22)));
    EXPECT_EQ(g_createCount, 2);
    EXPECT_EQ(g_deleteCount, 1);
    EXPECT_EQ(LiveRefCount(), 1);
    EXPECT_EQ(MediaQueryAniTestPeer::DispatchDepth(), 0);
    MediaQueryAniTestPeer::DestroyListener(listener);
}

/**
 * @tc.name: MediaQueryAniTest003
 * @tc.desc: Test offChange called through reentry while a dispatch round is in flight defers
 *           the reference deletion to the drain phase and the reference is deleted exactly once.
 * @tc.type: FUNC
 */
HWTEST_F(MediaQueryAniTest, MediaQueryAniTest003, TestSize.Level1)
{
    /**
     * @tc.step1: Dispatch a round whose callback reenters offChange() without arguments.
     * @tc.expected: The callback list is cleared during the round and the reference is deleted
     *               exactly once by the drain phase after the round finishes.
     */
    MediaQueryListener* listener = CreateListener();
    ani_object object = ObjectOf(listener);
    MediaQueryAniTestPeer::RegisterListener(listener);
    MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x33));
    bool reentered = false;
    g_onFunctionCall = [&reentered, object](ani_ref) {
        if (!reentered) {
            reentered = true;
            MediaQueryListener::Off(&g_mockEnv, object, nullptr);
        }
    };
    MediaQueryListener::OnIdlCallback(nullptr);
    EXPECT_TRUE(reentered);
    EXPECT_EQ(g_createCount, 1);
    EXPECT_EQ(g_deleteCount, 1);
    EXPECT_EQ(LiveRefCount(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::DispatchDepth(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::ListenerSetCount(), 1);
    MediaQueryAniTestPeer::DestroyListener(listener);
}

/**
 * @tc.name: MediaQueryAniTest004
 * @tc.desc: Test offChange with a callback argument called through reentry while a
 *           dispatch round is in flight defers the matched reference deletion to the
 *           drain phase and the reference is deleted exactly once.
 * @tc.type: FUNC
 */
HWTEST_F(MediaQueryAniTest, MediaQueryAniTest004, TestSize.Level1)
{
    /**
     * @tc.step1: Dispatch a round whose callback reenters offChange(cb) for the
     *            registered callback.
     * @tc.expected: The matched reference is deferred during the round and deleted
     *               exactly once by the drain phase after the round finishes.
     */
    MediaQueryListener* listener = CreateListener();
    ani_object object = ObjectOf(listener);
    MediaQueryAniTestPeer::RegisterListener(listener);
    MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x44));
    bool reentered = false;
    g_onFunctionCall = [&reentered, object](ani_ref) {
        if (!reentered) {
            reentered = true;
            MediaQueryListener::Off(&g_mockEnv, object,
                reinterpret_cast<ani_object>(static_cast<uintptr_t>(0x44)));
        }
    };
    MediaQueryListener::OnIdlCallback(nullptr);
    EXPECT_TRUE(reentered);
    EXPECT_EQ(g_createCount, 1);
    EXPECT_EQ(g_deleteCount, 1);
    EXPECT_EQ(LiveRefCount(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::DispatchDepth(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::ListenerSetCount(), 1);
    MediaQueryAniTestPeer::DestroyListener(listener);
}

/**
 * @tc.name: MediaQueryAniTest005
 * @tc.desc: Test nativeDestroy called through reentry while a dispatch round is in flight
 *           defers the listener deletion to the drain phase, which runs its destructor
 *           outside the mutex and deletes its references exactly once.
 * @tc.type: FUNC
 */
HWTEST_F(MediaQueryAniTest, MediaQueryAniTest005, TestSize.Level1)
{
    /**
     * @tc.step1: Dispatch a round whose callback reenters nativeDestroy for the listener.
     * @tc.expected: The listener is deferred and deleted by the drain phase after the round
     *               finishes, its callback reference is deleted exactly once, and the
     *               listener set no longer contains the frontend entry.
     */
    MediaQueryListener* listener = CreateListener();
    MediaQueryAniTestPeer::RegisterListener(listener);
    MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x45));
    bool reentered = false;
    g_onFunctionCall = [&reentered, listener](ani_ref) {
        if (!reentered) {
            reentered = true;
            MediaQueryListener::NativeDestroy(&g_mockEnv, nullptr, reinterpret_cast<ani_long>(listener));
        }
    };
    MediaQueryListener::OnIdlCallback(nullptr);
    EXPECT_TRUE(reentered);
    EXPECT_EQ(g_createCount, 1);
    EXPECT_EQ(g_deleteCount, 1);
    EXPECT_EQ(LiveRefCount(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::DispatchDepth(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::ListenerSetCount(), 0);
}

/**
 * @tc.name: MediaQueryAniTest006
 * @tc.desc: Test nativeDestroy without a dispatch round in flight deletes the listener
 *           immediately and deletes its callback references exactly once.
 * @tc.type: FUNC
 */
HWTEST_F(MediaQueryAniTest, MediaQueryAniTest006, TestSize.Level1)
{
    /**
     * @tc.step1: Register a listener with one callback reference and call nativeDestroy.
     * @tc.expected: The listener is deleted immediately, its reference is deleted exactly
     *               once, and no deferred state is left behind.
     */
    MediaQueryListener* listener = CreateListener();
    MediaQueryAniTestPeer::RegisterListener(listener);
    MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x56));
    MediaQueryListener::NativeDestroy(&g_mockEnv, nullptr, reinterpret_cast<ani_long>(listener));
    EXPECT_EQ(g_createCount, 1);
    EXPECT_EQ(g_deleteCount, 1);
    EXPECT_EQ(LiveRefCount(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::DispatchDepth(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::ListenerSetCount(), 0);
}

/**
 * @tc.name: MediaQueryAniTest007
 * @tc.desc: Test nested dispatch rounds keep deferred deletion until the outermost round
 *           drains, so a reference deferred during the inner round is deleted exactly once
 *           after both rounds finish.
 * @tc.type: FUNC
 */
HWTEST_F(MediaQueryAniTest, MediaQueryAniTest007, TestSize.Level1)
{
    /**
     * @tc.step1: Dispatch a round whose callback reenters a nested round, and the nested
     *            round defers a reference through offChange.
     * @tc.expected: The deferred reference is deleted only once by the drain of the
     *               outermost round, after the nested round finished without draining.
     */
    MediaQueryListener* listener = CreateListener();
    ani_object object = ObjectOf(listener);
    MediaQueryAniTestPeer::RegisterListener(listener);
    MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x66));
    bool reentered = false;
    g_onFunctionCall = [&reentered, object](ani_ref) {
        if (!reentered) {
            reentered = true;
            MediaQueryListener::OnIdlCallback(nullptr);
            MediaQueryListener::Off(&g_mockEnv, object, nullptr);
        }
    };
    MediaQueryListener::OnIdlCallback(nullptr);
    EXPECT_TRUE(reentered);
    EXPECT_EQ(g_createCount, 1);
    EXPECT_EQ(g_deleteCount, 1);
    EXPECT_EQ(LiveRefCount(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::DispatchDepth(), 0);
    MediaQueryAniTestPeer::DestroyListener(listener);
}

/**
 * @tc.name: MediaQueryAniTest008
 * @tc.desc: Test onChange without an ArkTS frontend registers nothing and creates no
 *           global reference.
 * @tc.type: FUNC
 */
HWTEST_F(MediaQueryAniTest, MediaQueryAniTest008, TestSize.Level1)
{
    /**
     * @tc.step1: Call onChange on a listener while no pipeline frontend is available.
     * @tc.expected: No global reference is created and the callback list stays empty.
     */
    MediaQueryListener* listener = CreateListener();
    ani_object object = ObjectOf(listener);
    MediaQueryListener::On(&g_mockEnv, object, reinterpret_cast<ani_object>(static_cast<uintptr_t>(0x77)));
    EXPECT_EQ(g_createCount, 0);
    EXPECT_EQ(LiveRefCount(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::DispatchDepth(), 0);
    MediaQueryAniTestPeer::DestroyListener(listener);
}

/**
 * @tc.name: MediaQueryAniTest009
 * @tc.desc: Stress test running dispatch rounds on one thread against offChange and
 *           nativeDestroy churn on another thread, verifying every created reference
 *           is deleted exactly once and no state is left behind.
 * @tc.type: FUNC
 */
HWTEST_F(MediaQueryAniTest, MediaQueryAniTest009, TestSize.Level1)
{
    /**
     * @tc.step1: Thread UI loops dispatch rounds; thread JS repeatedly registers a
     *            reference, calls offChange, and destroys a fresh listener.
     * @tc.expected: No crash, all created references are deleted exactly once, no live
     *               reference leaks, and dispatch depth returns to zero.
     */
    constexpr int32_t loopCount = 2000;
    MediaQueryListener* listener = CreateListener();
    ani_object object = ObjectOf(listener);
    MediaQueryAniTestPeer::RegisterListener(listener);
    std::atomic<bool> stop = false;
    std::atomic<int32_t> refSeq = 0;
    std::thread uiThread([&stop]() {
        while (!stop) {
            MediaQueryListener::OnIdlCallback(nullptr);
        }
    });
    std::thread jsThread([this, &listener, &object, &refSeq, &loopCount]() {
        for (int32_t i = 0; i < loopCount; ++i) {
            MediaQueryAniTestPeer::PushCallback(listener, MakeRef(0x100000 + refSeq++));
            MediaQueryListener::Off(&g_mockEnv, object, nullptr);
            if (i % 8 == 0) {
                auto* temp = CreateListener("screen and (max-width: 200px)");
                MediaQueryAniTestPeer::RegisterListener(temp);
                MediaQueryListener::NativeDestroy(&g_mockEnv, nullptr,
                    reinterpret_cast<ani_long>(temp));
            }
        }
    });
    jsThread.join();
    stop = true;
    uiThread.join();
    MediaQueryListener::Off(&g_mockEnv, object, nullptr);
    MediaQueryListener::OnIdlCallback(nullptr);
    EXPECT_EQ(g_createCount, g_deleteCount.load());
    EXPECT_GT(g_createCount, 0);
    EXPECT_EQ(LiveRefCount(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::DispatchDepth(), 0);
    EXPECT_EQ(MediaQueryAniTestPeer::ListenerSetCount(), 1);
    MediaQueryAniTestPeer::DestroyListener(listener);
}
} // namespace OHOS::Ace
