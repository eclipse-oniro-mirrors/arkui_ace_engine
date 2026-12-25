/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMMON_PIPELINE_NG_MEMORY_MANAGER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMMON_PIPELINE_NG_MEMORY_MANAGER_H

#include <cstdint>
#include <functional>
#include <map>
#include <list>
#include <unordered_map>

#include "base/memory/ace_type.h"

namespace OHOS::Ace::NG {
class FrameNode;
class UINode;

class MemoryManager : public AceType {
    DECLARE_ACE_TYPE(MemoryManager, AceType);
public:
    using RecycleImageByPageCallback = std::function<RefPtr<FrameNode>()>;
    using OnNavDestinationHiddenChangeCallback = std::function<void(bool)>;
    using OnTabContentHiddenChangeCallback = std::function<void(bool)>;
    MemoryManager();
    ~MemoryManager() = default;

    void AddRecyclePageNode(const RefPtr<FrameNode>& node);
    void RemoveRecyclePageNode(int32_t nodeId);
    void Reset();

    void RebuildImageByPage(const RefPtr<FrameNode>& node);
    void RebuildImageByPageForPurgable(const RefPtr<FrameNode>& node);
    void RecycleImageByPageForPurgable(const RefPtr<FrameNode>& node);
    void OnWindowPurgableChange(bool pin, const RefPtr<FrameNode>& node);
    void PostMemRecycleTask();

    bool RegisterNavDestinationHiddenChange(const RefPtr<FrameNode>& imageNode,
        OnNavDestinationHiddenChangeCallback&& callback);
    void UnregisterNavDestinationHiddenChange(int32_t imageNodeId);
    bool CheckNeedSkipRecycle(int32_t imageNodeId);

    bool RegisterTabContentHiddenChange(const RefPtr<FrameNode>& imageNode,
        OnTabContentHiddenChangeCallback&& callback);
    void UnregisterTabContentHiddenChange(int32_t imageNodeId);

private:
    void RebuildImage(const RefPtr<UINode>& node);
    void RecycleImage(const RefPtr<UINode>& node, int& recycleNum);
    void TraverseImageAndDynamicComponent(const RefPtr<UINode>& node, int& recycleNum);
    void HandleDynamicComponentNode(const RefPtr<FrameNode>& node, bool pin);

    void TrimMemRecycle();
    void RecycleImageByPage(const RefPtr<FrameNode>& node, bool isPurgable = false);

    std::list<WeakPtr<FrameNode>> pageNodes_;
    bool isTrimMemWork_ = false;

    // imageNodeId -> NavDestination WeakPtr, for O(1) unregister without traversal
    std::unordered_map<int32_t, WeakPtr<FrameNode>> imageNavDestMap_;
    // imageNodeId -> TabContent WeakPtr, for O(1) unregister without traversal
    std::unordered_map<int32_t, WeakPtr<FrameNode>> imageTabContentMap_;
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMMON_PIPELINE_NG_MEMORY_MANAGER_H
