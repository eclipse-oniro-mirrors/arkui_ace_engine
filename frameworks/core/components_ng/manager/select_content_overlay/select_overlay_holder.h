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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_SELECT_CONTENT_OVERLAY_SELECT_OVERLAY_HOLDER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_SELECT_CONTENT_OVERLAY_SELECT_OVERLAY_HOLDER_H

#include <optional>

#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "base/utils/utils.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"

namespace OHOS::Ace::NG {

enum class SelectRectsType {
    ALL_LINES, LEFT_TOP_POINT, RIGHT_BOTTOM_POINT
};

class ACE_EXPORT SelectOverlayHolder : public virtual AceType {
    DECLARE_ACE_TYPE(SelectOverlayHolder, AceType);

public:
    SelectOverlayHolder() = default;
    ~SelectOverlayHolder() override = default;

    void OnBind(const WeakPtr<AceType>& manager)
    {
        bindManager_ = manager;
        if (manager.Invalid()) {
            auto callback = GetCallback();
            CHECK_NULL_VOID(callback);
            callback->OnUnbind();
        }
    }

    template<typename T>
    RefPtr<T> GetManager() const
    {
        return DynamicCast<T>(bindManager_.Upgrade());
    }

    virtual int32_t GetOwnerId()
    {
        auto owner = GetOwner();
        return owner ? owner->GetId() : -1;
    }

    virtual RefPtr<FrameNode> GetOwner()
    {
        return nullptr;
    }

    virtual std::optional<SelectHandleInfo> GetFirstHandleInfo()
    {
        return std::nullopt;
    }

    virtual std::optional<SelectHandleInfo> GetSecondHandleInfo()
    {
        return std::nullopt;
    }

    virtual void OnUpdateMenuInfo(SelectMenuInfo& menuInfo, SelectOverlayDirtyFlag dirtyFlag) {}

    virtual void OnUpdateSelectOverlayInfo(SelectOverlayInfo& overlayInfo, int32_t requestCode) {}

    virtual void OnHandleMarkInfoChange(std::shared_ptr<SelectOverlayInfo> info, SelectOverlayDirtyFlag flag) {}

    virtual void OnHandleExistOverlay(SelectOverlayInfo info, int32_t requestCode) {}

    virtual std::optional<RectF> GetAncestorNodeViewPort()
    {
        return std::nullopt;
    }

    virtual bool CheckRestartHiddenHandleTask(int32_t requestCode)
    {
        return true;
    }

    virtual RefPtr<SelectOverlayCallback> GetCallback()
    {
        return nullptr;
    }

    virtual RectF GetSelectArea()
    {
        return GetSelectAreaFromRects(SelectRectsType::ALL_LINES);
    }

    virtual EdgeF GetSelectAreaStartLeftTop()
    {
        auto rect = GetSelectAreaFromRects(SelectRectsType::LEFT_TOP_POINT);
        return { rect.Left(), rect.Top() };
    }

    virtual EdgeF GetSelectAreaEndRightBottom()
    {
        auto rect = GetSelectAreaFromRects(SelectRectsType::RIGHT_BOTTOM_POINT);
        return { rect.Right(), rect.Bottom() };
    }

    virtual std::string GetSelectedText()
    {
        return "";
    }

    virtual bool IsEnableContainerModal()
    {
        return false;
    }

    virtual bool IsStopBackPress() const
    {
        return true;
    }

    virtual bool GetIsHostNodeEnableSubWindowMenu() const
    {
        return true;
    }

    virtual void IsAIMenuOptionChanged(SelectMenuInfo& menuInfo) {}

protected:
    virtual RectF GetSelectAreaFromRects(SelectRectsType pos)
    {
        return {};
    }
private:
    WeakPtr<AceType> bindManager_;

    ACE_DISALLOW_COPY_AND_MOVE(SelectOverlayHolder);
};

// Tag of the text field node inside a Search component.
const char SEARCH_FIELD_TAG[] = "SearchField";

// Tag of the Web component node, which always clips its children and would
// trim selection handles drawn outside its bounds (for example the handle
// circle above the first line of text).
const char WEB_ETS_TAG[] = "Web";

// Only for web
inline bool IsChildClippingNode(const RefPtr<FrameNode>& node)
{
    auto renderContext = node->GetRenderContext();
    CHECK_NULL_RETURN(renderContext, false);
    return renderContext->GetClipEdge().value_or(false);
}

// Only for web
// Find the nearest ancestor that does not clip its children; fall back to the first
// ancestor if every ancestor clips.
inline RefPtr<FrameNode> FindNonClippingAncestor(const RefPtr<FrameNode>& owner)
{
    RefPtr<FrameNode> fallback;
    auto parent = owner->GetAncestorNodeOfFrame(false);
    while (parent) {
        fallback = fallback ? fallback : parent;
        if (!IsChildClippingNode(parent)) {
            return parent;
        }
        parent = parent->GetAncestorNodeOfFrame(false);
    }
    return fallback ? fallback : owner;
}

/**
 * @brief Get the frame node that the select overlay should be mounted on.
 *
 * In most cases the select overlay is mounted on the owner node itself.
 * However, some owner nodes clip their children (for example, the SearchField
 * inside a Search component, or the Web node which always enables clip edge).
 * If the overlay were mounted on such a node, the selection handles would be
 * clipped and could not be displayed completely. In that case, mount the
 * overlay on the nearest ancestor frame node that does not clip its children
 * (for the SearchField, the Search node itself). The ancestor is still
 * inside the page subtree, so the overlay stays below window-level overlays
 * such as popups.
 *
 * @param owner The owner node of the select overlay holder.
 * @return The frame node that the select overlay should be mounted on.
 */
inline RefPtr<FrameNode> GetSelectOverlayMountNode(const RefPtr<FrameNode>& owner)
{
    CHECK_NULL_RETURN(owner, nullptr);
    const auto& tag = owner->GetTag();
    if (tag != SEARCH_FIELD_TAG && tag != WEB_ETS_TAG) {
        return owner;
    }
    if (tag == WEB_ETS_TAG) {
        // The Web node clips its children; remount to keep handles unclipped.
        return IsChildClippingNode(owner) ? FindNonClippingAncestor(owner) : owner;
    }
    // only for search field
    auto parent = owner->GetAncestorNodeOfFrame(false);
    return parent ? parent : owner;
}
} // namespace OHOS::Ace::NG
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_SELECT_CONTENT_OVERLAY_SELECT_OVERLAY_HOLDER_H
