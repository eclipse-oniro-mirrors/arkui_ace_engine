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

#include <atomic>
#include <thread>

#include "compatible/components/popup/popup_modifier_compatible.h"
#include "core/components/popup/popup_compatible_modifier_helper.h"
#include "core/pipeline/base/component.h"
#include "test/mock/adapter/ohos/osal/mock_component_loader_registry.h"

#include "gtest/gtest.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace {

std::atomic<int32_t> g_getCustomModifierCalls(0);
std::atomic<int32_t> g_cancelPopupCalls(0);
std::atomic<int32_t> g_getBindPopupCalls(0);
std::atomic<int32_t> g_createPopupCalls(0);

const char* const BIND_POPUP_RESULT = "popup-bound";

void ResetCounters()
{
    g_getCustomModifierCalls = 0;
    g_cancelPopupCalls = 0;
    g_getBindPopupCalls = 0;
    g_createPopupCalls = 0;
}

// The modifier table injected from the test; the real table is provided by
// libace_compatible_components.z.so. Contract functions are observable via
// counters so the helper path can be asserted without the real library.
ArkUIPopupModifierCompatible g_mockPopupModifier = {
    .createPopupComponentV2 =
        [](const std::string& id, const std::string& name) {
            g_createPopupCalls++;
            return RefPtr<Component>();
        },
    .bindPopup =
        [](const RefPtr<Component>& popup, const RefPtr<PopupParam>& param, const RefPtr<Component>& custom) {},
    .bindTips = [](const RefPtr<Component>& popup, const RefPtr<PopupParam>& param) {},
    .cancelPopup = [](V2::InspectorComposedElement* inspector) { g_cancelPopupCalls++; },
    .getBindPopup =
        [](const V2::InspectorComposedElement* inspector) {
            g_getBindPopupCalls++;
            return std::string(BIND_POPUP_RESULT);
        },
    .bindIdNode = [](const RefPtr<Framework::DOMNode>& targetNode, const RefPtr<Framework::DOMNode>& idNode) {},
};

// Loader handed out by the DynamicModuleHelper mock for the "popup" name.
class MockPopupLoader final : public ComponentLoader {
public:
    RefPtr<Framework::DOMNode> CreateDomNode(int32_t nodeId, const std::string& nodeName) override
    {
        return nullptr;
    }

    void* CreateModel() override
    {
        return nullptr;
    }

    RefPtr<V2::InspectorComposedElement> CreateInspectorElement(const std::string& id) override
    {
        return nullptr;
    }

    const void* GetCustomModifier(const std::string& tag) override
    {
        g_getCustomModifierCalls++;
        return &g_mockPopupModifier;
    }
};

} // namespace

class PopupCompatibleModifierHelperTest : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        TestMock::RegisterMockComponentLoaderForTest(
            "popup", []() -> std::unique_ptr<ComponentLoader> { return std::make_unique<MockPopupLoader>(); });
    }

    static void TearDownTestSuite()
    {
        TestMock::ClearMockComponentLoadersForTest();
    }

protected:
    void SetUp() override
    {
        ResetCounters();
        PopupCompatibleModifierHelper::ResetForTest();
    }
};

// Query paths must never trigger the dynamic load: peeking before any
// create/bind path ran returns null instead of pulling in the library.
HWTEST_F(PopupCompatibleModifierHelperTest, PeekNeverLoadsLibrary, TestSize.Level1)
{
    EXPECT_EQ(g_getCustomModifierCalls, 0);
    EXPECT_EQ(PopupCompatibleModifierHelper::PeekPopupCompatibleModifier(), nullptr);
    EXPECT_EQ(PopupCompatibleModifierHelper::PeekPopupCompatibleModifier(), nullptr);
    EXPECT_EQ(g_getCustomModifierCalls, 0);
}

// The first Get resolves the loader through DynamicModuleHelper and caches
// the modifier; subsequent Gets are served from the cache without loading.
HWTEST_F(PopupCompatibleModifierHelperTest, GetLoadsOnceThenCaches, TestSize.Level1)
{
    const auto* first = PopupCompatibleModifierHelper::GetPopupCompatibleModifier();
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first, &g_mockPopupModifier);
    EXPECT_EQ(g_getCustomModifierCalls, 1);

    const auto* second = PopupCompatibleModifierHelper::GetPopupCompatibleModifier();
    EXPECT_EQ(second, first);
    EXPECT_EQ(g_getCustomModifierCalls, 1);

    // Peek observes exactly what the create/bind path cached.
    EXPECT_EQ(PopupCompatibleModifierHelper::PeekPopupCompatibleModifier(), first);
}

// The cached table stays callable: inspector query/cancel callbacks and the
// popup factory flow through the same pointers the helper handed out.
HWTEST_F(PopupCompatibleModifierHelperTest, CachedModifierTableIsCallable, TestSize.Level1)
{
    const auto* modifier = PopupCompatibleModifierHelper::GetPopupCompatibleModifier();
    ASSERT_NE(modifier, nullptr);
    ASSERT_NE(modifier->cancelPopup, nullptr);
    ASSERT_NE(modifier->getBindPopup, nullptr);
    ASSERT_NE(modifier->createPopupComponentV2, nullptr);

    modifier->cancelPopup(nullptr);
    EXPECT_EQ(g_cancelPopupCalls, 1);

    EXPECT_EQ(modifier->getBindPopup(nullptr), std::string(BIND_POPUP_RESULT));
    EXPECT_EQ(g_getBindPopupCalls, 1);

    modifier->createPopupComponentV2("popup_0", "popup");
    EXPECT_EQ(g_createPopupCalls, 1);
}

// A loader that fails to provide a modifier must not poison the cache:
// later calls still re-enter the loader and can succeed.
HWTEST_F(PopupCompatibleModifierHelperTest, FailedLoadKeepsRetrying, TestSize.Level1)
{
    TestMock::RegisterMockComponentLoaderForTest("popup", []() -> std::unique_ptr<ComponentLoader> {
        class NullModifierLoader final : public ComponentLoader {
        public:
            RefPtr<Framework::DOMNode> CreateDomNode(int32_t nodeId, const std::string& nodeName) override
            {
                return nullptr;
            }

            void* CreateModel() override
            {
                return nullptr;
            }

            RefPtr<V2::InspectorComposedElement> CreateInspectorElement(const std::string& id) override
            {
                return nullptr;
            }

            const void* GetCustomModifier(const std::string& tag) override
            {
                g_getCustomModifierCalls++;
                return nullptr;
            }
        };
        return std::make_unique<NullModifierLoader>();
    });

    EXPECT_EQ(PopupCompatibleModifierHelper::GetPopupCompatibleModifier(), nullptr);
    EXPECT_EQ(g_getCustomModifierCalls, 1);
    EXPECT_EQ(PopupCompatibleModifierHelper::PeekPopupCompatibleModifier(), nullptr);

    // Restore the working loader; the next create/bind path recovers.
    TestMock::RegisterMockComponentLoaderForTest(
        "popup", []() -> std::unique_ptr<ComponentLoader> { return std::make_unique<MockPopupLoader>(); });
    EXPECT_NE(PopupCompatibleModifierHelper::GetPopupCompatibleModifier(), nullptr);
    EXPECT_EQ(g_getCustomModifierCalls, 2);
}

// Concurrent first binds converge on one modifier table: the helper cache
// may be written by multiple racers but every caller observes a valid table.
HWTEST_F(PopupCompatibleModifierHelperTest, ConcurrentFirstGetIsSafe, TestSize.Level1)
{
    constexpr int32_t threadCount = 8;
    std::vector<const ArkUIPopupModifierCompatible*> results(threadCount, nullptr);
    std::vector<std::thread> workers;
    for (int32_t i = 0; i < threadCount; i++) {
        workers.emplace_back([&results, i]() {
            results[i] = PopupCompatibleModifierHelper::GetPopupCompatibleModifier();
        });
    }
    for (auto& worker : workers) {
        worker.join();
    }
    for (const auto* result : results) {
        ASSERT_NE(result, nullptr);
        EXPECT_EQ(result, &g_mockPopupModifier);
    }
    EXPECT_EQ(g_getCustomModifierCalls, 1);
}

} // namespace OHOS::Ace
