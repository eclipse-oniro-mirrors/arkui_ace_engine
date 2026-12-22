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

#ifndef FOUNDATION_ACE_FRAMEWORKS_BASE_LOG_DUMP_PERF_H
#define FOUNDATION_ACE_FRAMEWORKS_BASE_LOG_DUMP_PERF_H

#include <array>
#include <cstddef>
#include <cstdint>

#include "base/utils/macros.h"

namespace OHOS::Ace {

struct DumpSlowNodeInfo {
    int32_t nodeId = -1;
    int64_t jsCostNs = 0;
    int32_t stateCount = 0;
};

struct DumpSimplifyPerf {
    static constexpr int32_t MAX_SLOW_NODE_COUNT = 8;

    uint64_t nodeCount = 0;
    int32_t maxDepth = 0;
    uint64_t customNodeCount = 0;
    uint64_t stateCount = 0;
    int64_t jsCostNs = 0;
    int64_t parseCostNs = 0;
    size_t rawBytes = 0;
    size_t zipBytes = 0;
    std::array<DumpSlowNodeInfo, MAX_SLOW_NODE_COUNT> slowNodes {};

    void Reset()
    {
        *this = DumpSimplifyPerf();
    }

    void RecordSlowNode(int32_t nodeId, int64_t costNs, int32_t states)
    {
        if (costNs <= slowNodes.back().jsCostNs) {
            return;
        }
        int32_t index = MAX_SLOW_NODE_COUNT - 1;
        while (index > 0 && slowNodes[index - 1].jsCostNs < costNs) {
            slowNodes[index] = slowNodes[index - 1];
            --index;
        }
        slowNodes[index] = { nodeId, costNs, states };
    }
};

ACE_FORCE_EXPORT DumpSimplifyPerf& GetDumpSimplifyPerf();

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_BASE_LOG_DUMP_PERF_H
