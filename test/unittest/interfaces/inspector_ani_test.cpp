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

#include "gtest/gtest.h"

// ComponentObserver is only defined in inspector.cpp, so the source file is included directly.
#include "interfaces/ets/ani/inspector/src/inspector.cpp"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace {
ani_ref g_deletedRef = nullptr;
int32_t g_deleteCount = 0;

ani_status MockReference_StrictEquals(ani_env*, ani_ref ref0, ani_ref ref1, ani_boolean* result)
{
    *result = (ref0 == ref1) ? ANI_TRUE : ANI_FALSE;
    return ANI_OK;
}

ani_status MockGlobalReference_Delete(ani_env*, ani_ref gref)
{
    g_deletedRef = gref;
    ++g_deleteCount;
    return ANI_OK;
}

ani_env CreateMockEnv()
{
    static struct __ani_interaction_api api = {};
    api.Reference_StrictEquals = MockReference_StrictEquals;
    api.GlobalReference_Delete = MockGlobalReference_Delete;
    ani_env env = {};
    env.c_api = &api;
    return env;
}
} // namespace

// The overloads below are defined in arkts_frontend.cpp, which depends on the ArkTS runtime and is not linked into
// unit tests. The empty definitions are used for linking only and are never called by this test.
void ArktsFrontend::RegisterLayoutInspectorCallback(const RefPtr<InspectorEvent>& layoutFunc, int32_t uniqueId) {}

void ArktsFrontend::RegisterDrawInspectorCallback(const RefPtr<InspectorEvent>& drawFunc, int32_t uniqueId) {}

void ArktsFrontend::RegisterDrawChildrenInspectorCallback(const RefPtr<InspectorEvent>& drawChildrenFunc,
    const int32_t uniqueId)
{}

void ArktsFrontend::RegisterLayoutChildrenInspectorCallback(const RefPtr<InspectorEvent>& layoutChildrenFunc,
    const std::string& componentId)
{}

void ArktsFrontend::RegisterLayoutChildrenInspectorCallback(const RefPtr<InspectorEvent>& layoutChildrenFunc,
    const int32_t uniqueId)
{}

void ArktsFrontend::UnregisterLayoutChildrenInspectorCallback(const std::string& componentId) {}

void ArktsFrontend::UnregisterLayoutInspectorCallback(int32_t uniqueId) {}

void ArktsFrontend::UnregisterDrawInspectorCallback(int32_t uniqueId) {}

void ArktsFrontend::UnregisterDrawChildrenInspectorCallback(const int32_t uniqueId) {}

void ArktsFrontend::UnregisterLayoutChildrenInspectorCallback(const int32_t uniqueId) {}

class InspectorAniTest : public testing::Test {
public:
    void SetUp() override
    {
        g_deletedRef = nullptr;
        g_deleteCount = 0;
    }
    void TearDown() override {}
};

/**
 * @tc.name: InspectorAniTest001
 * @tc.desc: Test ComponentObserver::RemoveCallbackToList removes the matched callback and deletes its global
 *           reference with the value stored in the list.
 * @tc.type: FUNC
 */
HWTEST_F(InspectorAniTest, InspectorAniTest001, TestSize.Level1)
{
    ani_env env = CreateMockEnv();
    ComponentObserver observer("InspectorAniTest");
    auto& callbackList = observer.GetCbListByType(LAYOUT_TYPE);
    ani_ref firstCallback = reinterpret_cast<ani_ref>(static_cast<intptr_t>(1));
    ani_ref secondCallback = reinterpret_cast<ani_ref>(static_cast<intptr_t>(2));
    observer.AddCallbackToList(callbackList, firstCallback, LAYOUT_TYPE, &env);
    observer.AddCallbackToList(callbackList, secondCallback, LAYOUT_TYPE, &env);

    /**
     * @tc.step1: Remove the first registered callback.
     * @tc.expected: Only the matched callback is removed, and its global reference is deleted exactly once.
     */
    observer.RemoveCallbackToList(callbackList, firstCallback, LAYOUT_TYPE, &env, false);
    ASSERT_EQ(callbackList.size(), 1);
    EXPECT_EQ(callbackList.front(), secondCallback);
    EXPECT_EQ(g_deleteCount, 1);
    EXPECT_EQ(g_deletedRef, firstCallback);
}
} // namespace OHOS::Ace
