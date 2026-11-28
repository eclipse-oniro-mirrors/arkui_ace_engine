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

#include "adapter/ohos/entrance/event_compatible/compatible_interface.h"
#include "test/mock/adapter/ohos/entrance/event_compatible/mock_compatible_interface.h"

namespace OHOS::Ace::NG {
// Stub for host/ohos unit tests: avoid querying the bundle manager so the real
// EventInfoConvertor translation unit can link without a live system ability.
// The whitelist fallback methods were removed from CompatibleInterface; the
// switches below are kept as inert knobs (file-local, controlled only through
// the MockCompatibleInterface setters): tests still enable them to prove that
// an INIT_FAILED FeatureManager result never consults any whitelist state
// (the removed fallback used to read them).
namespace {
bool g_matchCompatibleCondition = false;
bool g_matchMouseTransform = false;
bool g_isAppDevelopedForPC = false;
} // namespace

void MockCompatibleInterface::SetMatchCompatibleCondition(bool match)
{
    g_matchCompatibleCondition = match;
}

void MockCompatibleInterface::SetMatchMouseTransform(bool match)
{
    g_matchMouseTransform = match;
}

void MockCompatibleInterface::SetIsAppDevelopedForPC(bool developedForPC)
{
    g_isAppDevelopedForPC = developedForPC;
}

void CompatibleInterface::LoadBundleInfo() {}

bool CompatibleInterface::IsAppDevelopedForPC()
{
    return g_isAppDevelopedForPC;
}

bool CompatibleInterface::QueryBundleInfo()
{
    return false;
}

void CompatibleInterface::PrepareSupportPCInfo(const AppExecFwk::BundleInfo& bundleInfo) {}
} // namespace OHOS::Ace::NG
