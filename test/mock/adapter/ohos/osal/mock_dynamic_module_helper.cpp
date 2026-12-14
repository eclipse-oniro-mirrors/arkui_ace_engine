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

#include "core/common/dynamic_module_helper.h"
#include "test/mock/adapter/ohos/osal/mock_component_loader_registry.h"
#include "test/mock/frameworks/core/common/mock_canvas_dynamic_module.h"
#include "test/mock/frameworks/core/common/mock_swiper_dynamic_module.h"
#include "test/mock/frameworks/core/common/mock_tabs_dynamic_module.h"

#include <map>

namespace OHOS::Ace {

namespace {
// Test-only registry consulted by the mocked GetLoaderByName; empty by
// default, which keeps the legacy behavior (return nullptr) for every test
// that does not opt in via RegisterMockComponentLoaderForTest().
std::map<std::string, TestMock::MockComponentLoaderFactory>& LoaderRegistry()
{
    static std::map<std::string, TestMock::MockComponentLoaderFactory> registry;
    return registry;
}
} // namespace

DynamicModuleHelper& DynamicModuleHelper::GetInstance()
{
    static DynamicModuleHelper instance;
    return instance;
}

std::unique_ptr<ComponentLoader> DynamicModuleHelper::GetLoaderByName(const char* name)
{
    const auto& registry = LoaderRegistry();
    auto it = registry.find(std::string(name));
    if (it != registry.end() && it->second) {
        return it->second();
    }
    return nullptr;
}

DynamicModule* DynamicModuleHelper::GetDynamicModule(const std::string& name)
{
#ifdef MOCK_DYNAMIC_MODULE_COMPONENTS
    static MockSwiperDynamicModule swiperModule;
    static MockTabsDynamicModule tabsModule;
    static MockCanvasDynamicModule canvasModule;
    if (name == "Swiper") {
        return &swiperModule;
    }
    if (name == "TabContent") {
        return &tabsModule;
    }
    if (name == "Canvas") {
        return &canvasModule;
    }
#endif
    return nullptr;
}

bool DynamicModuleHelper::IsDynamicModuleLoaded(const std::string& name)
{
    return true;
}
} // namespace OHOS::Ace

namespace OHOS::Ace::TestMock {

void RegisterMockComponentLoaderForTest(const std::string& name, MockComponentLoaderFactory factory)
{
    LoaderRegistry()[name] = std::move(factory);
}

void ClearMockComponentLoadersForTest()
{
    LoaderRegistry().clear();
}

} // namespace OHOS::Ace::TestMock
