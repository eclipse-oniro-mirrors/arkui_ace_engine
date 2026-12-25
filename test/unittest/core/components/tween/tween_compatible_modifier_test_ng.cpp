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

#include "compatible/components/tween/tween_modifier_compatible.h"
#include "core/components/tween/tween_compatible_modifier_helper.h"
#include "core/pipeline/base/component.h"
#include "core/pipeline/base/element.h"
#include "test/mock/adapter/ohos/osal/mock_component_loader_registry.h"

#include "gtest/gtest.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace {

std::atomic<int32_t> g_getCustomModifierCalls(0);
std::atomic<int32_t> g_createTweenCalls(0);
std::atomic<int32_t> g_createTweenWithChildCalls(0);
std::atomic<int32_t> g_allocTweenIdCalls(0);
std::atomic<int32_t> g_getComponentAccessorCalls(0);
std::atomic<int32_t> g_getElementAccessorCalls(0);

void ResetCounters()
{
    g_getCustomModifierCalls = 0;
    g_createTweenCalls = 0;
    g_createTweenWithChildCalls = 0;
    g_allocTweenIdCalls = 0;
    g_getComponentAccessorCalls = 0;
    g_getElementAccessorCalls = 0;
}

// The modifier table injected from the test; the real table is provided by
// libace_compatible_components.z.so. Contract functions are observable via
// counters so the helper path can be asserted without the real library.
ArkUITweenModifierCompatible g_mockTweenModifier = {
    .createTweenComponent =
        [](const std::string& id, const std::string& name) {
            g_createTweenCalls++;
            return RefPtr<Component>();
        },
    .createTweenComponentWithChild =
        [](const std::string& id, const std::string& name, const RefPtr<Component>& child) {
            g_createTweenWithChildCalls++;
            return RefPtr<Component>();
        },
    .allocTweenComponentId = []() {
        g_allocTweenIdCalls++;
        return ComposeId();
    },
    .getTweenComponentAccessor = [](const RefPtr<Component>& component) {
        g_getComponentAccessorCalls++;
        return static_cast<TweenComponentAccessor*>(nullptr);
    },
    .getTweenElementAccessor = [](const RefPtr<Element>& element) {
        g_getElementAccessorCalls++;
        return static_cast<TweenElementAccessor*>(nullptr);
    },
};

// Loader handed out by the DynamicModuleHelper mock for the "tween" name.
class MockTweenLoader final : public ComponentLoader {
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
        return &g_mockTweenModifier;
    }
};

} // namespace

class TweenCompatibleModifierHelperTest : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        TestMock::RegisterMockComponentLoaderForTest(
            "tween", []() -> std::unique_ptr<ComponentLoader> { return std::make_unique<MockTweenLoader>(); });
    }

    static void TearDownTestSuite()
    {
        TestMock::ClearMockComponentLoadersForTest();
    }

protected:
    void SetUp() override
    {
        ResetCounters();
        TweenCompatibleModifierHelper::ResetForTest();
    }
};

// Query paths must never trigger the dynamic load: peeking before any
// create path ran returns null instead of pulling in the library.
HWTEST_F(TweenCompatibleModifierHelperTest, PeekNeverLoadsLibrary, TestSize.Level1)
{
    EXPECT_EQ(g_getCustomModifierCalls, 0);
    EXPECT_EQ(TweenCompatibleModifierHelper::PeekTweenCompatibleModifier(), nullptr);
    EXPECT_EQ(TweenCompatibleModifierHelper::PeekTweenCompatibleModifier(), nullptr);
    EXPECT_EQ(g_getCustomModifierCalls, 0);
}

// The first Get resolves the loader through DynamicModuleHelper and caches
// the modifier; subsequent Gets are served from the cache without loading.
HWTEST_F(TweenCompatibleModifierHelperTest, GetLoadsOnceThenCaches, TestSize.Level1)
{
    const auto* first = TweenCompatibleModifierHelper::GetTweenCompatibleModifier();
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first, &g_mockTweenModifier);
    EXPECT_EQ(g_getCustomModifierCalls, 1);

    const auto* second = TweenCompatibleModifierHelper::GetTweenCompatibleModifier();
    EXPECT_EQ(second, first);
    EXPECT_EQ(g_getCustomModifierCalls, 1);

    // Peek observes exactly what the create path cached.
    EXPECT_EQ(TweenCompatibleModifierHelper::PeekTweenCompatibleModifier(), first);
}

// The cached table stays callable: factories, the id allocator and accessor
// discovery flow through the same pointers the helper handed out.
HWTEST_F(TweenCompatibleModifierHelperTest, CachedModifierTableIsCallable, TestSize.Level1)
{
    const auto* modifier = TweenCompatibleModifierHelper::GetTweenCompatibleModifier();
    ASSERT_NE(modifier, nullptr);
    ASSERT_NE(modifier->createTweenComponent, nullptr);
    ASSERT_NE(modifier->createTweenComponentWithChild, nullptr);
    ASSERT_NE(modifier->allocTweenComponentId, nullptr);
    ASSERT_NE(modifier->getTweenComponentAccessor, nullptr);
    ASSERT_NE(modifier->getTweenElementAccessor, nullptr);

    modifier->createTweenComponent("tween_0", "tween");
    EXPECT_EQ(g_createTweenCalls, 1);

    modifier->createTweenComponentWithChild("tween_0", "tween", nullptr);
    EXPECT_EQ(g_createTweenWithChildCalls, 1);

    modifier->allocTweenComponentId();
    EXPECT_EQ(g_allocTweenIdCalls, 1);

    modifier->getTweenComponentAccessor(nullptr);
    EXPECT_EQ(g_getComponentAccessorCalls, 1);

    modifier->getTweenElementAccessor(nullptr);
    EXPECT_EQ(g_getElementAccessorCalls, 1);
}

// A loader that fails to provide a modifier must not poison the cache:
// later calls still re-enter the loader and can succeed.
HWTEST_F(TweenCompatibleModifierHelperTest, FailedLoadKeepsRetrying, TestSize.Level1)
{
    TestMock::RegisterMockComponentLoaderForTest("tween", []() -> std::unique_ptr<ComponentLoader> {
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

    EXPECT_EQ(TweenCompatibleModifierHelper::GetTweenCompatibleModifier(), nullptr);
    EXPECT_EQ(g_getCustomModifierCalls, 1);
    EXPECT_EQ(TweenCompatibleModifierHelper::PeekTweenCompatibleModifier(), nullptr);

    // Restore the working loader; the next create path recovers.
    TestMock::RegisterMockComponentLoaderForTest(
        "tween", []() -> std::unique_ptr<ComponentLoader> { return std::make_unique<MockTweenLoader>(); });
    EXPECT_NE(TweenCompatibleModifierHelper::GetTweenCompatibleModifier(), nullptr);
    EXPECT_EQ(g_getCustomModifierCalls, 2);
}

// Concurrent first Gets converge on one modifier table: the helper cache
// may be written by multiple racers but every caller observes a valid table.
HWTEST_F(TweenCompatibleModifierHelperTest, ConcurrentFirstGetIsSafe, TestSize.Level1)
{
    constexpr int32_t threadCount = 8;
    std::vector<const ArkUITweenModifierCompatible*> results(threadCount, nullptr);
    std::vector<std::thread> workers;
    for (int32_t i = 0; i < threadCount; i++) {
        workers.emplace_back([&results, i]() {
            results[i] = TweenCompatibleModifierHelper::GetTweenCompatibleModifier();
        });
    }
    for (auto& worker : workers) {
        worker.join();
    }
    for (const auto* result : results) {
        ASSERT_NE(result, nullptr);
        EXPECT_EQ(result, &g_mockTweenModifier);
    }
    EXPECT_EQ(g_getCustomModifierCalls, 1);
}

} // namespace OHOS::Ace
