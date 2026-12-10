/**
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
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
#include <utility>
#include <vector>

#include "core/components_ng/render/adapter/component_snapshot.h"


namespace OHOS::Ace::NG {
namespace {
// Test hooks state: canned results returned by GetSoloNode in order, and the
// stopNodeId argument recorded for each call.
std::vector<ComponentSnapshot::SoloNodeSnapshotResult> g_cannedSoloResults;
std::vector<uint64_t> g_receivedStopNodeIds;
} // namespace

void SetSoloNodeMockResults(std::vector<ComponentSnapshot::SoloNodeSnapshotResult> results)
{
    g_cannedSoloResults = std::move(results);
    g_receivedStopNodeIds.clear();
}

const std::vector<uint64_t>& GetSoloNodeMockReceivedStopNodeIds()
{
    return g_receivedStopNodeIds;
}

ComponentSnapshot::SoloNodeSnapshotResult ComponentSnapshot::GetSoloNode(
    const RefPtr<FrameNode>& node, uint64_t stopNodeId)
{
    g_receivedStopNodeIds.push_back(stopNodeId);
    if (g_cannedSoloResults.empty()) {
        return {};
    }
    auto result = std::move(g_cannedSoloResults.front());
    g_cannedSoloResults.erase(g_cannedSoloResults.begin());
    return result;
}
} // namespace OHOS::Ace::NG