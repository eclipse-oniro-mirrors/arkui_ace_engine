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

#ifndef FOUNDATION_ACE_TEST_MOCK_FRAMEWORKS_BRIDGE_JS_FRONTEND_ENGINE_JSI_MOCK_ARK_JS_RUNTIME_H
#define FOUNDATION_ACE_TEST_MOCK_FRAMEWORKS_BRIDGE_JS_FRONTEND_ENGINE_JSI_MOCK_ARK_JS_RUNTIME_H

namespace panda::ecmascript {
class EcmaVM;
}

namespace OHOS::Ace::Framework {
// Injects or clears the EcmaVM returned by the mocked ArkJSRuntime::GetThreadVm() for tests.
void SetMockEcmaVm(panda::ecmascript::EcmaVM* vm);
}

#endif // FOUNDATION_ACE_TEST_MOCK_FRAMEWORKS_BRIDGE_JS_FRONTEND_ENGINE_JSI_MOCK_ARK_JS_RUNTIME_H
