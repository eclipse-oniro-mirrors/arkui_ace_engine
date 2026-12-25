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

#include "compatible/components/clip/clip_modifier_compatible.h"
#include "core/components/clip/clip_compatible_modifier_helper.h"
#include "core/pipeline/base/component.h"
#include "core/pipeline/base/render_node.h"
#include "test/mock/adapter/ohos/osal/mock_component_loader_registry.h"

#include "gtest/gtest.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace {

std::atomic<int32_t> g_getCustomModifierCalls(0);
std::atomic<int32_t> g_createClipCalls(0);
std::atomic<int32_t> g_getComponentAccessorCalls(0);
std::atomic<int32_t> g_getRenderAccessorCalls(0);

void ResetCounters()
{
    g_getCustomModifierCalls = 0;
    g_createClipCalls = 0;
    g_getComponentAccessorCalls = 0;
    g_getRenderAccessorCalls = 0;
}

// The modifier table injected from the test; the real table is provided by
// libace_compatible_components.z.so. Contract functions are observable via
// counters so the helper path can be asserted without the real library.
ArkUIClipModifierCompatible g_mockClipModifier = {
    .createClipComponent =
        [](const RefPtr<Component>& child) {
            g_createClipCalls++;
            return RefPtr<Component>();
        },
    .getClipComponentAccessor = [](const RefPtr<Component>& component) {
        g_getComponentAccessorCalls++;
        return static_cast<ClipComponentAccessor*>(nullptr);
    },
    .getRenderClipAccessor = [](const RefPtr<RenderNode>& renderNode) {
        g_getRenderAccessorCalls++;
        return static_cast<RenderClipAccessor*>(nullptr);
    },
};

// Loader handed out by the DynamicModuleHelper mock for the "clip" name.
class MockClipLoader final : public ComponentLoader {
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
        return &g_mockClipModifier;
    }
};

} // namespace

class ClipCompatibleModifierHelperTest : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        TestMock::RegisterMockComponentLoaderForTest(
            "clip", []() -> std::unique_ptr<ComponentLoader> { return std::make_unique<MockClipLoader>(); });
    }

    static void TearDownTestSuite()
    {
        TestMock::ClearMockComponentLoadersForTest();
    }

protected:
    void SetUp() override
    {
        ResetCounters();
        ClipCompatibleModifierHelper::ResetForTest();
    }
};

// Query paths must never trigger the dynamic load: peeking before any
// create path ran returns null instead of pulling in the library.
HWTEST_F(ClipCompatibleModifierHelperTest, PeekNeverLoadsLibrary, TestSize.Level1)
{
    EXPECT_EQ(g_getCustomModifierCalls, 0);
    EXPECT_EQ(ClipCompatibleModifierHelper::PeekClipCompatibleModifier(), nullptr);
    EXPECT_EQ(ClipCompatibleModifierHelper::PeekClipCompatibleModifier(), nullptr);
    EXPECT_EQ(g_getCustomModifierCalls, 0);
}

// The first Get resolves the loader through DynamicModuleHelper and caches
// the modifier; subsequent Gets are served from the cache without loading.
HWTEST_F(ClipCompatibleModifierHelperTest, GetLoadsOnceThenCaches, TestSize.Level1)
{
    const auto* first = ClipCompatibleModifierHelper::GetClipCompatibleModifier();
    ASSERT_NE(first, nullptr);
    EXPECT_EQ(first, &g_mockClipModifier);
    EXPECT_EQ(g_getCustomModifierCalls, 1);

    const auto* second = ClipCompatibleModifierHelper::GetClipCompatibleModifier();
    EXPECT_EQ(second, first);
    EXPECT_EQ(g_getCustomModifierCalls, 1);

    // Peek observes exactly what the create path cached.
    EXPECT_EQ(ClipCompatibleModifierHelper::PeekClipCompatibleModifier(), first);
}

// The cached table stays callable: the factory and accessor discovery flow
// through the same pointers the helper handed out.
HWTEST_F(ClipCompatibleModifierHelperTest, CachedModifierTableIsCallable, TestSize.Level1)
{
    const auto* modifier = ClipCompatibleModifierHelper::GetClipCompatibleModifier();
    ASSERT_NE(modifier, nullptr);
    ASSERT_NE(modifier->createClipComponent, nullptr);
    ASSERT_NE(modifier->getClipComponentAccessor, nullptr);
    ASSERT_NE(modifier->getRenderClipAccessor, nullptr);

    modifier->createClipComponent(nullptr);
    EXPECT_EQ(g_createClipCalls, 1);

    modifier->getClipComponentAccessor(nullptr);
    EXPECT_EQ(g_getComponentAccessorCalls, 1);

    modifier->getRenderClipAccessor(nullptr);
    EXPECT_EQ(g_getRenderAccessorCalls, 1);
}

// A loader that fails to provide a modifier must not poison the cache:
// later calls still re-enter the loader and can succeed.
HWTEST_F(ClipCompatibleModifierHelperTest, FailedLoadKeepsRetrying, TestSize.Level1)
{
    TestMock::RegisterMockComponentLoaderForTest("clip", []() -> std::unique_ptr<ComponentLoader> {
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

    EXPECT_EQ(ClipCompatibleModifierHelper::GetClipCompatibleModifier(), nullptr);
    EXPECT_EQ(g_getCustomModifierCalls, 1);
    EXPECT_EQ(ClipCompatibleModifierHelper::PeekClipCompatibleModifier(), nullptr);

    // Restore the working loader; the next create path recovers.
    TestMock::RegisterMockComponentLoaderForTest(
        "clip", []() -> std::unique_ptr<ComponentLoader> { return std::make_unique<MockClipLoader>(); });
    EXPECT_NE(ClipCompatibleModifierHelper::GetClipCompatibleModifier(), nullptr);
    EXPECT_EQ(g_getCustomModifierCalls, 2);
}

// Concurrent first Gets converge on one modifier table: the helper cache
// may be written by multiple racers but every caller observes a valid table.
HWTEST_F(ClipCompatibleModifierHelperTest, ConcurrentFirstGetIsSafe, TestSize.Level1)
{
    constexpr int32_t threadCount = 8;
    std::vector<const ArkUIClipModifierCompatible*> results(threadCount, nullptr);
    std::vector<std::thread> workers;
    for (int32_t i = 0; i < threadCount; i++) {
        workers.emplace_back([&results, i]() {
            results[i] = ClipCompatibleModifierHelper::GetClipCompatibleModifier();
        });
    }
    for (auto& worker : workers) {
        worker.join();
    }
    for (const auto* result : results) {
        ASSERT_NE(result, nullptr);
        EXPECT_EQ(result, &g_mockClipModifier);
    }
    EXPECT_EQ(g_getCustomModifierCalls, 1);
}

} // namespace OHOS::Ace
