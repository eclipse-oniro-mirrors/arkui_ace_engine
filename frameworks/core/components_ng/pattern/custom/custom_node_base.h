/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_CUSTOM_NODE_BASE_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_CUSTOM_NODE_BASE_H

#include <functional>
#include <list>
#include <memory>
#include <string>

#include "base/memory/ace_type.h"
#include "base/utils/macros.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/custom/custom_node_pattern.h"
#include "core/components_ng/pattern/recycle_view/recycle_manager.h"
#include "core/pipeline/base/element_register.h"

namespace OHOS::Ace {
struct AsyncLoadConfig;
namespace NG {
class CustomNodeBase;
}

// A custom-node capability shares its owning node's lifetime.
// RefPtr and WeakPtr retain their original storage and public interfaces.
template<>
struct RefPtrTraits<NG::CustomNodeBase> {
    static NG::UINode* GetOwner(const NG::CustomNodeBase* view);

    template<class T>
    class CustomAccess final {
    public:
        explicit CustomAccess(T* view) : guard_(GetOwner(view)), view_(view) {}
        T* operator->() const
        {
            return view_;
        }
        CustomAccess(const CustomAccess&) = delete;
        CustomAccess& operator=(const CustomAccess&) = delete;

    private:
        LifeCycleCheckable::PtrHolder<NG::UINode> guard_;
        T* view_;
    };

    static CustomAccess<NG::CustomNodeBase> Access(NG::CustomNodeBase* view)
    {
        return CustomAccess<NG::CustomNodeBase>(view);
    }

    template<class T>
    static T* DynamicCast(NG::CustomNodeBase* view)
    {
        return TypeInfoHelper::DynamicCast<std::remove_const_t<T>>(view);
    }

    template<class T>
    static const T* DynamicCast(const NG::CustomNodeBase* view)
    {
        return TypeInfoHelper::DynamicCast<std::remove_const_t<T>>(view);
    }
};

template<>
struct RefPtrTraits<const NG::CustomNodeBase> : RefPtrTraits<NG::CustomNodeBase> {
    static CustomAccess<const NG::CustomNodeBase> Access(const NG::CustomNodeBase* view)
    {
        return CustomAccess<const NG::CustomNodeBase>(view);
    }
};
} // namespace OHOS::Ace

namespace OHOS::Ace::NG {

enum class ReusableMemOptStrategy {
    UNDEFINED = -1,
    DEFAULT = 0,
    ENABLE_AUTO_CACHE_OPTIMIZATION = 1
};

enum class StaReusableMemOptStrategy {
    DEFAULT = 0,
    ENABLE_AUTO_CACHE_OPTIMIZATION = 1
};

// Asynchronous-loading state machine: NONE -> PENDING ->
// LOADING -> DONE (PENDING/FORCED -> DONE); value semantics in custom_node_base.cpp.
enum class AsyncLoadState { NONE, PENDING, LOADING, FORCED, DONE };

class ACE_FORCE_EXPORT CustomNodeBase : public virtual TypeInfoBase {
    DECLARE_ACE_TYPE(CustomNodeBase, TypeInfoBase);

public:
    CustomNodeBase() = default;
    ACE_DISALLOW_COPY_AND_MOVE(CustomNodeBase);
    ~CustomNodeBase() override;

    virtual void SetRenderFunction(const RenderFunction& renderFunction) {};
    virtual void SetCompleteReloadFunc(RenderFunction&& func) = 0;

    // called for Component Info
    void SetJSViewName(std::string&& name);
    std::string& GetJSViewName();

    void SetIsV2(bool isV2);
    bool GetIsV2();

    void SetReusableMemOptStrategy(int32_t reusableMemOptStrategy);
    ReusableMemOptStrategy GetReusableMemOptStrategy();
    void TryEnableParentCustomNodeMemOpt();
    void SetReleaseRecyclePoolFunction(std::function<bool(int32_t, bool, bool)>&& callback);
    void SetEnableReleaseExpiringNodesFunction(std::function<void(bool, const std::vector<std::string>&)>&& callback);

    void SetThisFunc(std::function<void*()>&& getThisFunc);
    void* FireThisFunc();

    // called for Component life Cycle
    void Reset();
    void SetAppearFunction(std::function<void()>&& appearFunc);
    void FireOnAppear();
    bool CheckFireOnAppear();

    void SetDidBuildFunction(std::function<void()>&& didBuildFunc);
    void FireDidBuild();

    // Asynchronous-loading configuration (definition in async_load_config.h; kept out
    // of this widely-included header) and shared state machine, see custom_node_base.cpp.
    void SetAsyncLoadConfig(std::shared_ptr<AsyncLoadConfig>&& config);
    bool HasAsyncLoadConfig() const;
    const AsyncLoadConfig* GetAsyncLoadConfig() const;
    // --- State machine, shared by both host node kinds ---
    bool IsAsyncLoadPending() const;
    bool IsAsyncLoadDeferred() const;
    // First-build gate, evaluated solely inside TryStartAsyncLoad (single source
    // of truth): defers only when enabled, untouched and on the main tree. The
    // flag is supplied by the host (CustomNodeBase is not a UINode), and the
    // host's "content not built yet" marker comes from HasUnbuiltContent below.
    // Descendants created while an ancestor's asynchronous build is executing are
    // suppressed (the ancestor's budget/timeout machinery already covers them).
    bool ShouldStartAsyncLoad(bool onMainTree) const;
    // Host-free half of the gate: fresh state, not a suppressed descendant and
    // configured. TryStartAsyncLoad evaluates it first so the synchronous
    // majority returns before the virtual GetAsyncLoadHost() round trip.
    bool CanStartAsyncLoad() const;
    // The "ancestor asynchronous build executing" nesting scope lives in
    // AsyncLoadScheduler (the driver side); suppression is checked there.

    // --- Lifecycle shared by both hosts (single implementation) ---
    // Returns true when the caller must defer its synchronous build pass: the
    // deferral engaged just now, or an earlier call already engaged it (a
    // hammering synchronous caller can never build a deferred node). Returns
    // false when the node keeps synchronous semantics this pass.
    bool TryStartAsyncLoad();
    void RunAsyncLoadOnIdle(int64_t deadline);
    void ForceLoad();
    void SettleAsyncLoadDone(bool wasForced);
    void MountAsyncLoadPlaceholder();
    void DetachAsyncLoadPlaceholder();
    int64_t GetAsyncLoadResolvedTimeoutMs() const;
    static RefPtr<UINode> AcquireAsyncLoadPlaceholder(const RefPtr<UINode>& host, const AsyncLoadConfig& config);
    // Shared JSON bridge parser (dynamic setAsyncLoadConfig and the static ani
    // delivery use one payload format, one converter). Returns nullptr when the
    // payload is malformed or not a JSON object.
    static std::shared_ptr<AsyncLoadConfig> ParseAsyncLoadConfigJson(const std::string& payload);
    static void DetachAsyncLoadPlaceholder(RefPtr<UINode> placeholder);

    void SetDestroyFunction(std::function<void()>&& destroyFunc);
    void FireOnDisappear();

    // called for Component update
    void SetUpdateFunction(std::function<void()>&& updateFunc);
    void SetForceUpdateNodeFunc(std::function<void(int32_t)>&& forceNodeUpdateFunc);
    void FireNodeUpdateFunc(ElementIdType id);

    void SetHasNodeUpdateFunc(std::function<bool(int32_t)>&& hasNodeUpdateFunc);
    bool FireHasNodeUpdateFunc(ElementIdType id);

    void SetReloadFunction(std::function<void(bool)>&& reloadFunc);
    void FireReloadFunction(bool deep);

    void Update();  // called by pipeline in js thread of update.
    void MarkNeedUpdate();   // called by view in js thread

    // called for Component reuse
    void ResetRecycle();
    void SetOnRecycleFunc(std::function<void()>&& func);
    void FireRecycleSelf();

    void SetRecycleFunction(std::function<void(RefPtr<CustomNodeBase>)>&& recycleCustomNode);
    void FireOnRecycleFunc();

    void SetRecycleRenderFunc(std::function<void()>&& func);
    virtual void FireRecycleRenderFunc();
    bool HasRecycleRenderFunc();

    void FireClearAllRecycleFunc();

    void SetOnReuseFunc(std::function<void(void*)>&& func);
    void FireOnReuseFunc(void* params);

    // called for Component freezing
    void SetSetActiveFunc(std::function<void(bool, bool, bool)>&& func);
    void FireSetActiveFunc(bool active, bool isReuse = false, bool suppressActiveLifecycle = false);

    // called for DFX
    void SetExtraInfo(const ExtraInfo extraInfo);
    const ExtraInfo& GetExtraInfo() const;
    bool HasExtraInfo();

    void SetOnDumpInfoFunc(std::function<void(const std::vector<std::string>&)>&& func);
    void FireOnDumpInfoFunc(const std::vector<std::string>& params);

    void SetOnDumpInspectorFunc(std::function<std::string()>&& func);
    std::string FireOnDumpInspectorFunc();
    void SetClearParentReusePoolFunc(std::function<void()>&& func);
    void FireClearParentReusePoolFunc();
    void SetMemOptGetter(std::function<int32_t()>&& func);
    int32_t GetMemOpt() const;
    void SetStaMemopt(int32_t opt);

    // called for PageTransition animation
    void SetPageTransitionFunction(std::function<void()>&& pageTransitionFunc);
    void CallPageTransitionFunction() const;

    void SetTriggerLifecycleFunction(std::function<bool(int32_t)>&& triggerLifecycleFunc);
    bool FireTriggerLifecycleFunc(int32_t eventId);

    bool NeedRebuild() const
    {
        return needRebuild_;
    }

    void ResetNeedRebuild()
    {
        needRebuild_ = false;
    }

    enum LifeCycleEvent {
        ON_APPEAR = 0,
        ON_BUILD = 1,
        ON_RECYCLE = 2,
        ON_REUSE = 3,
        ON_DISAPPEAR = 4
    };

    void SetClearAllRecycleFunc(std::function<void()>&& func);

    void SetReuseId(const std::string& reuseId);
    const std::string& GetReuseId() const;

    void SetCreatorId(const std::string& creatorId);
    const std::string& GetCreatorId() const;

protected:
    std::string jsViewName_;
    ExtraInfo extraInfo_;
    bool isV2_ = false;
    ReusableMemOptStrategy reusableMemOptStrategy_ = ReusableMemOptStrategy::UNDEFINED;
    StaReusableMemOptStrategy staReusableMemOptStrategy_ = StaReusableMemOptStrategy::DEFAULT;
    // int32_t remainingTimeMs, bool isProgressive, bool shouldCollect
    std::function<bool(int32_t, bool, bool)> releaseRecyclePoolFunc_;
    // bool enable, const std::vector<std::string>& reuseIds
    std::function<void(bool, const std::vector<std::string>&)> enableReleaseExpiringNodesFunc_;
    bool executeFireOnAppear_ = false;
    std::string reuseId_;
    std::string creatorId_;
    // Async-load timeout field: the resolved integer
    // (>0 expire / =0 next frame / <0 never). The countdown start timestamp is
    // stamped on the scheduler's idle entry at (re)registration — nothing on the
    // node needs to remember it.
    AsyncLoadState asyncLoadState_ = AsyncLoadState::NONE;
    int64_t resolvedTimeoutMs_ = 0;
    bool asyncLoadSuppressed_ = false;
    RefPtr<UINode> asyncLoadPlaceholder_;

    // Host-specific mechanics for the shared lifecycle above.
    virtual RefPtr<UINode> GetAsyncLoadHost() = 0;          // the owning UINode
    virtual bool HasUnbuiltContent() const = 0;             // "content not built yet" marker
    virtual bool ExecuteAsyncBuild(int64_t deadline) = 0;   // budgeted content build
    virtual void FlushAsyncLoadCompletion(bool wasForced) = 0; // structural refresh
    // Terminal cleanup: hosts holding slice-retained build state release it when
    // the machine settles DONE (a natural completion has already cleared it; a
    // degenerate settle must not keep a parked subtree alive on a finished node).
    // Recycle-pool entry keeps the state by design (resume on reuse).
    virtual void ReleaseAsyncBuildState() {}

private:
    friend UINode* RefPtrTraits<CustomNodeBase>::GetOwner(const CustomNodeBase* view);

    // Stable owner for the entire capability lifetime.
    virtual UINode* GetCustomNodeOwner() const = 0;

    std::function<void()> updateFunc_;
    std::function<void()> appearFunc_;
    std::function<void()> didBuildFunc_;
    std::function<void()> destroyFunc_;
    std::shared_ptr<AsyncLoadConfig> asyncLoadConfig_;
    std::function<void()> pageTransitionFunc_;
    std::function<void(bool)> reloadFunc_;
    std::function<void()> completeReloadFunc_;
    std::function<void(int32_t)> forceNodeUpdateFunc_;
    std::function<bool(int32_t)> hasNodeUpdateFunc_;
    std::function<void(RefPtr<CustomNodeBase>)> recycleCustomNodeFunc_;
    std::function<void()> recycleRenderFunc_;
    std::function<void(bool, bool, bool)> setActiveFunc_;
    std::function<void(const std::vector<std::string>&)> onDumpInfoFunc_;
    std::function<std::string()> onDumpInspectorFunc_;
    std::function<void()> clearAllRecycleFunc_;
    std::function<void()> clearParentReusePoolFunc_;
    std::function<void*()> getThisFunc_;
    std::function<void()> onRecycleFunc_;
    std::function<void(void*)> onReuseFunc_;
    std::function<bool(int32_t)> triggerLifecycleFunc_;
    std::function<int32_t()> getMemOptFunc_;
    bool needRebuild_ = false;
    RecycleNodeInfo recycleInfo_;
};
} // namespace OHOS::Ace::NG

namespace OHOS::Ace {
inline NG::UINode* RefPtrTraits<NG::CustomNodeBase>::GetOwner(const NG::CustomNodeBase* view)
{
    return view ? view->GetCustomNodeOwner() : nullptr;
}
} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_CUSTOM_NODE_BASE_H
