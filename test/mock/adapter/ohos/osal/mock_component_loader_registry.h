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

#ifndef FOUNDATION_ACE_TEST_MOCK_ADAPTER_OHOS_OSAL_MOCK_COMPONENT_LOADER_REGISTRY_H
#define FOUNDATION_ACE_TEST_MOCK_ADAPTER_OHOS_OSAL_MOCK_COMPONENT_LOADER_REGISTRY_H

#include <functional>
#include <memory>
#include <string>

#include "compatible/components/component_loader.h"

namespace OHOS::Ace::TestMock {

// Test-only extension for the shared DynamicModuleHelper mock: lets a unit
// test substitute ComponentLoader instances for specific component names so
// split-library call paths can be exercised on the host without the real
// libace_compatible_components shared library. Unregistered names keep the
// legacy mock behavior (GetLoaderByName returns nullptr).
using MockComponentLoaderFactory = std::function<std::unique_ptr<ComponentLoader>()>;

void RegisterMockComponentLoaderForTest(const std::string& name, MockComponentLoaderFactory factory);

void ClearMockComponentLoadersForTest();

} // namespace OHOS::Ace::TestMock

#endif // FOUNDATION_ACE_TEST_MOCK_ADAPTER_OHOS_OSAL_MOCK_COMPONENT_LOADER_REGISTRY_H
