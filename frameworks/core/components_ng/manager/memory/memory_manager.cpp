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
#include "core/components_ng/manager/memory/memory_manager.h"

#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_event_hub.h"
#include "core/components_ng/pattern/navrouter/navdestination_group_node.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_event_hub.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "frameworks/core/common/container.h"

namespace {
constexpr int32_t BACKGROUND_RECYCLE_WAIT_TIME_MS = 500;
constexpr int32_t RECYCLE_PAGE_IMAGE_NUM = 20;
}
namespace OHOS::Ace::NG {
MemoryManager::MemoryManager()
{
    isTrimMemWork_ = false;
}

void MemoryManager::AddRecyclePageNode(const RefPtr<FrameNode>& node)
{
    if (!isTrimMemWork_) {
        return;
    }
    CHECK_NULL_VOID(node);
    auto weak = WeakClaim(RawPtr(node));
    if (std::find(pageNodes_.begin(), pageNodes_.end(), weak) == pageNodes_.end()) {
        pageNodes_.emplace_back(weak);
    }
}

void MemoryManager::RemoveRecyclePageNode(int32_t nodeId)
{
    if (!isTrimMemWork_ || pageNodes_.empty()) {
        return;
    }
    pageNodes_.remove_if([nodeId](const WeakPtr<FrameNode>& node) {
        return !node.Upgrade() || nodeId == node.Upgrade()->GetId();
    });
}

void MemoryManager::RecycleImage(const RefPtr<UINode>& node, int& recycleNum)
{
    CHECK_NULL_VOID(node);
    const auto& children = node->GetChildren(true);
    if (children.empty() || (recycleNum <= 0)) {
        return;
    }
    for (const auto& child : children) {
        auto childNode = AceType::DynamicCast<FrameNode>(child);
        if (childNode && (childNode->GetTag() == V2::IMAGE_ETS_TAG)) {
            auto imagePattern = childNode->GetPattern<ImagePattern>();
            if ((!imagePattern) || (!imagePattern->DoRecycleImageData("recycleImageData", "OnRecycleImageData"))) {
                continue;
            }
            recycleNum--;
            if (recycleNum <= 0) {
                return;
            }
        } else {
            RecycleImage(child, recycleNum);
        }
    }
}

void MemoryManager::TraverseImageAndDynamicComponent(const RefPtr<UINode>& node, int& recycleNum)
{
    CHECK_NULL_VOID(node);
    const auto& children = node->GetChildren(true);
    if (children.empty()) {
        return;
    }
    for (const auto& child : children) {
        auto childNode = AceType::DynamicCast<FrameNode>(child);
        // Keep traversing after the image count limit is reached, so that dynamic components placed
        // after the limit are still notified.
        if (childNode && (childNode->GetTag() == V2::IMAGE_ETS_TAG)) {
            if (recycleNum <= 0) {
                continue;
            }
            auto imagePattern = childNode->GetPattern<ImagePattern>();
            if ((!imagePattern) || (!imagePattern->DoRecycleImageData("recycleImageData", "OnRecycleImageData"))) {
                continue;
            }
            recycleNum--;
        } else if (childNode && (childNode->GetTag() == V2::DYNAMIC_COMPONENT_ETS_TAG)) {
            HandleDynamicComponentNode(childNode, false);
        } else {
            TraverseImageAndDynamicComponent(child, recycleNum);
        }
    }
}

void MemoryManager::RecycleImageByPage(const RefPtr<FrameNode>& node, bool isPurgable)
{
    CHECK_NULL_VOID(node);
    node->SetTrimMemRecycle(true);
    int32_t recycleNum = RECYCLE_PAGE_IMAGE_NUM;
    if (isPurgable) {
        TraverseImageAndDynamicComponent(node, recycleNum);
        return;
    }
    RecycleImage(node, recycleNum);
}

void MemoryManager::RecycleImageByPageForPurgable(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_VOID(node);
    if (node->IsTrimMemRecycle()) {
        TAG_LOGI(AceLogTag::ACE_IMAGE, "images already recycled, skip recycle for purgable, nodeId: %{public}d",
            node->GetId());
        return;
    }
    ACE_SCOPED_TRACE("memory manager recycle image by page for purgable");
    RecycleImageByPage(node, true);
}

void MemoryManager::RebuildImageByPage(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_VOID(node);
    if (!isTrimMemWork_ || !node->IsTrimMemRecycle()) {
        return;
    }
    ACE_SCOPED_TRACE("memory manager rebuild image by page");
    node->SetTrimMemRecycle(false);
    RebuildImage(node);
}

void MemoryManager::RebuildImageByPageForPurgable(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_VOID(node);
    if (!node->IsTrimMemRecycle()) {
        TAG_LOGI(AceLogTag::ACE_IMAGE, "images not recycled, skip rebuild for purgable, nodeId: %{public}d",
            node->GetId());
        return;
    }
    ACE_SCOPED_TRACE("memory manager rebuild image by page for purgable");
    node->SetTrimMemRecycle(false);
    RebuildImage(node);
}

void MemoryManager::RebuildImage(const RefPtr<UINode>& node)
{
    CHECK_NULL_VOID(node);
    const auto& children = node->GetChildren(true);
    if (children.empty()) {
        return;
    }
    for (const auto& child : children) {
        auto childNode = AceType::DynamicCast<FrameNode>(child);
        if (childNode && childNode->GetTag() == V2::IMAGE_ETS_TAG) {
            auto imagePattern = childNode->GetPattern<ImagePattern>();
            if ((!imagePattern) || (!childNode->IsTrimMemRecycle())) {
                continue;
            }
            TAG_LOGI(AceLogTag::ACE_IMAGE, "start rebuild image: %{public}d", childNode->GetId());
            imagePattern->LoadImageDataIfNeed();
            childNode->SetTrimMemRecycle(false);
        } else if (childNode && (childNode->GetTag() == V2::DYNAMIC_COMPONENT_ETS_TAG)) {
            HandleDynamicComponentNode(childNode, true);
        } else {
            RebuildImage(child);
        }
    }
}

void MemoryManager::HandleDynamicComponentNode(const RefPtr<FrameNode>& node, bool pin)
{
    CHECK_NULL_VOID(node);
    // The ui tree of dynamic component is not reachable from the host tree, notify it through the pattern.
    auto pattern = node->GetPattern();
    CHECK_NULL_VOID(pattern);
    TAG_LOGI(AceLogTag::ACE_IMAGE, "find dynamic component, notify window purgable change, pin: %{public}d, "
        "nodeId: %{public}d", pin, node->GetId());
    pattern->OnWindowPurgableChange(pin);
}

void MemoryManager::OnWindowPurgableChange(bool pin, const RefPtr<FrameNode>& node)
{
    CHECK_NULL_VOID(node);
    auto pipelineContext = node->GetContext();
    CHECK_NULL_VOID(pipelineContext);
    int32_t instanceId = pipelineContext->GetInstanceId();
    TAG_LOGI(AceLogTag::ACE_IMAGE, "OnWindowPurgableChange, pin: %{public}d, instanceId: %{public}d, "
        "nodeId: %{public}d", pin, instanceId, node->GetId());
    auto task =
        [weak = WeakClaim(this), weakNode = WeakClaim(RawPtr(node)), pin, instanceId]() {
            auto manager = weak.Upgrade();
            CHECK_NULL_VOID(manager);
            auto frameNode = weakNode.Upgrade();
            CHECK_NULL_VOID(frameNode);
            ContainerScope scope(instanceId);
            if (pin) {
                manager->RebuildImageByPageForPurgable(frameNode);
            } else {
                manager->RecycleImageByPageForPurgable(frameNode);
            }
        };
    
#ifndef ACE_UNITTEST
    auto taskExecutor = pipelineContext->GetTaskExecutor();
    CHECK_NULL_VOID(taskExecutor);
    if (pipelineContext->IsCurrentThreadSafe()) {
        task();
        return;
    }
    taskExecutor->PostTask(std::move(task), TaskExecutor::TaskType::UI, "ArkUIWindowPurgableChange");
#endif // ACE_UNITTEST
}

void MemoryManager::PostMemRecycleTask()
{
    auto container = Container::Current();
    if (!isTrimMemWork_ || (container && container->IsSceneBoardWindow())) {
        return;
    }
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    auto taskExecutor = pipeline->GetTaskExecutor();
    CHECK_NULL_VOID(taskExecutor);
    taskExecutor->PostDelayedTask([weak = WeakClaim(this)] {
            auto memMgr = weak.Upgrade();
            CHECK_NULL_VOID(memMgr);
            memMgr->TrimMemRecycle();
        },
        TaskExecutor::TaskType::UI,
        BACKGROUND_RECYCLE_WAIT_TIME_MS,
        "TrimMemManagerToRecycleImage");
}

void MemoryManager::TrimMemRecycle()
{
    if (pageNodes_.empty()) {
        return;
    }
    TAG_LOGI(AceLogTag::ACE_IMAGE, "start recycle image from page");
    for (auto iter = pageNodes_.begin(); iter != pageNodes_.end();) {
        auto frameNode = iter->Upgrade();
        if (!frameNode) {
            iter = pageNodes_.erase(iter);
            continue;
        }
        if (frameNode->IsVisible() || frameNode->IsTrimMemRecycle()) {
            ++iter;
            continue;
        }
        RecycleImageByPage(frameNode);
        ++iter;
    }
}

void MemoryManager::Reset()
{
    if (!isTrimMemWork_) {
        return;
    }
    pageNodes_.clear();
}

bool MemoryManager::RegisterNavDestinationHiddenChange(
    const RefPtr<FrameNode>& imageNode, OnNavDestinationHiddenChangeCallback&& callback)
{
    CHECK_NULL_RETURN(imageNode, false);
    int32_t imageNodeId = imageNode->GetId();
    if (imageNode->GetTag() != V2::IMAGE_ETS_TAG) {
        return false;
    }
    auto iter = imageNavDestMap_.find(imageNodeId);
    if (iter != imageNavDestMap_.end() && iter->second.Upgrade()) {
        return true;
    }
    auto parent = imageNode->GetAncestorNodeOfFrame(false);
    while (parent) {
        if (parent->GetTag() == V2::NAVDESTINATION_VIEW_ETS_TAG) {
            auto navDestPattern = parent->GetPattern<NavDestinationPattern>();
            CHECK_NULL_RETURN(navDestPattern, false);
            if (!navDestPattern->GetNavigationNode()) {
                TAG_LOGD(AceLogTag::ACE_IMAGE, "not transition navDestination imageNodeId:%{public}d navId:%{public}d",
                    imageNodeId, parent->GetId());
                parent = parent->GetAncestorNodeOfFrame(false);
                continue;
            }
            auto eventHub = navDestPattern->GetEventHub<NavDestinationEventHub>();
            CHECK_NULL_RETURN(eventHub, false);
            auto navDestWeak = WeakPtr<FrameNode>(parent);
            auto wrappedCallback = [navDestWeak, callback = std::move(callback)](bool isShown) {
                auto navDestNode = navDestWeak.Upgrade();
                CHECK_NULL_VOID(navDestNode);
                if (isShown) {
                    callback(isShown);
                    return;
                }
                auto navDestPattern = navDestNode->GetPattern<NavDestinationPattern>();
                CHECK_NULL_VOID(navDestPattern);
                auto navigationNode = AceType::DynamicCast<NavigationGroupNode>(navDestPattern->GetNavigationNode());
                CHECK_NULL_VOID(navigationNode);
                auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
                CHECK_NULL_VOID(navigationPattern);
                if (navigationPattern->IsTopNavDestination(navDestNode)) {
                    TAG_LOGD(AceLogTag::ACE_IMAGE,
                        "Skip recycle for top NavDestination. navDestId:%{public}d", navDestNode->GetId());
                    return;
                }
                auto navDestGroupNode = AceType::DynamicCast<NavDestinationGroupNode>(navDestNode);
                if (navDestGroupNode && navDestGroupNode->IsHomeDestination()) {
                    TAG_LOGD(AceLogTag::ACE_IMAGE,
                        "Skip recycle for home destination. navDestId:%{public}d", navDestNode->GetId());
                    return;
                }
                callback(isShown);
            };
            eventHub->AddOnHiddenChange(imageNodeId, std::move(wrappedCallback));
            imageNavDestMap_[imageNodeId] = WeakPtr<FrameNode>(parent);
            TAG_LOGD(AceLogTag::ACE_IMAGE, "RegisterNavDestinationHiddenChange imageNodeId:%{public}d navId:%{public}d",
                imageNodeId, parent->GetId());
            return true;
        }
        parent = parent->GetAncestorNodeOfFrame(false);
    }
    return false;
}

void MemoryManager::UnregisterNavDestinationHiddenChange(int32_t imageNodeId)
{
    auto iter = imageNavDestMap_.find(imageNodeId);
    if (iter == imageNavDestMap_.end()) {
        TAG_LOGD(AceLogTag::ACE_IMAGE,
            "UnregisterNavDestinationHiddenChange not registered, imageNodeId:%{public}d", imageNodeId);
        return;
    }
    auto navDestNode = iter->second.Upgrade();
    if (navDestNode) {
        auto navDestPattern = navDestNode->GetPattern<NavDestinationPattern>();
        if (navDestPattern) {
            auto eventHub = navDestPattern->GetEventHub<NavDestinationEventHub>();
            if (eventHub) {
                eventHub->RemoveOnHiddenChange(imageNodeId);
            }
        }
    }
    TAG_LOGD(AceLogTag::ACE_IMAGE, "UnregisterNavDestinationHiddenChange imageNodeId:%{public}d", imageNodeId);
    imageNavDestMap_.erase(iter);
}

bool MemoryManager::RegisterTabContentHiddenChange(
    const RefPtr<FrameNode>& imageNode, OnTabContentHiddenChangeCallback&& callback)
{
    CHECK_NULL_RETURN(imageNode, false);
    int32_t imageNodeId = imageNode->GetId();
    if (imageNode->GetTag() != V2::IMAGE_ETS_TAG) {
        return false;
    }
    auto iter = imageTabContentMap_.find(imageNodeId);
    if (iter != imageTabContentMap_.end() && iter->second.Upgrade()) {
        return true;
    }
    auto parent = imageNode->GetAncestorNodeOfFrame(false);
    while (parent) {
        if (parent->GetTag() == V2::TAB_CONTENT_ITEM_ETS_TAG) {
            auto eventHub = parent->GetEventHub<TabContentEventHub>();
            CHECK_NULL_RETURN(eventHub, false);
            auto tabContentWeak = WeakPtr<FrameNode>(parent);
            auto wrappedCallback = [tabContentWeak, callback = std::move(callback)](bool isShown) {
                auto tabContentNode = tabContentWeak.Upgrade();
                CHECK_NULL_VOID(tabContentNode);
                callback(isShown);
            };
            eventHub->AddOnHiddenChange(imageNodeId, std::move(wrappedCallback));
            imageTabContentMap_[imageNodeId] = WeakPtr<FrameNode>(parent);
            TAG_LOGD(AceLogTag::ACE_IMAGE, "RegisterTabContentHiddenChange imageId:%{public}d tabContentId:%{public}d",
                imageNodeId, parent->GetId());
            return true;
        }
        parent = parent->GetAncestorNodeOfFrame(false);
    }
    return false;
}

void MemoryManager::UnregisterTabContentHiddenChange(int32_t imageNodeId)
{
    auto iter = imageTabContentMap_.find(imageNodeId);
    if (iter == imageTabContentMap_.end()) {
        TAG_LOGD(AceLogTag::ACE_IMAGE,
            "UnregisterTabContentHiddenChange not registered, imageNodeId:%{public}d", imageNodeId);
        return;
    }
    auto tabContentNode = iter->second.Upgrade();
    if (tabContentNode) {
        auto eventHub = tabContentNode->GetEventHub<TabContentEventHub>();
        if (eventHub) {
            eventHub->RemoveOnHiddenChange(imageNodeId);
        }
    }
    TAG_LOGD(AceLogTag::ACE_IMAGE, "UnregisterTabContentHiddenChange imageNodeId:%{public}d", imageNodeId);
    imageTabContentMap_.erase(iter);
}

bool MemoryManager::CheckNeedSkipRecycle(int32_t imageNodeId)
{
    auto iter = imageNavDestMap_.find(imageNodeId);
    if (iter == imageNavDestMap_.end()) {
        return true;
    }
    auto navDestNode = AceType::DynamicCast<NavDestinationGroupNode>(iter->second.Upgrade());
    CHECK_NULL_RETURN(navDestNode, true);
    auto navDestPattern = navDestNode->GetPattern<NavDestinationPattern>();
    CHECK_NULL_RETURN(navDestPattern, true);
    auto navigationNode = AceType::DynamicCast<NavigationGroupNode>(navDestPattern->GetNavigationNode());
    CHECK_NULL_RETURN(navigationNode, true);
    auto navigationPattern = navigationNode->GetPattern<NavigationPattern>();
    CHECK_NULL_RETURN(navigationPattern, true);
    auto transitionProxy = navigationPattern->GetTopNavigationProxy();
    if (transitionProxy && transitionProxy->GetInteractive()) {
        TAG_LOGD(AceLogTag::ACE_IMAGE, "navDestination is in interactive transition. navDestId:%{public}d",
            navDestNode->GetId());
        return true;
    }
    return false;
}
} // namespace OHOS::Ace::NG
