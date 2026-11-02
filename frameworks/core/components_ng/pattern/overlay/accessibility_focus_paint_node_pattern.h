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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_ROOT_ACCESSIBILITY_FOCUS_PAINT_NODE_PATTERN_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_ROOT_ACCESSIBILITY_FOCUS_PAINT_NODE_PATTERN_H

#include "core/components_ng/pattern/overlay/accessibility_focus_paint_node_layout_algorithm.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/render/render_context.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
class AccessibilityFocusPaintNodePattern : public Pattern {
    DECLARE_ACE_TYPE(AccessibilityFocusPaintNodePattern, Pattern);

public:
    AccessibilityFocusPaintNodePattern(const WeakPtr<FrameNode>& frameNode) : focusNode_(frameNode) {};
    ~AccessibilityFocusPaintNodePattern() override = default;
    RefPtr<LayoutAlgorithm> CreateLayoutAlgorithm() override
    {
        return MakeRefPtr<AccessibilityFocusPaintLayoutAlgorithm>();
    }

    void UpdateFocusNode(const WeakPtr<FrameNode>& frameNode)
    {
        RefPtr<NG::FrameNode> targetNode = frameNode.Upgrade();
        CHECK_NULL_VOID(targetNode);
        ACE_SCOPED_TRACE("AccessibilityFocusPainNode UpdateFocusNode[%s]", targetNode->GetTag().c_str());
        focusNode_ = targetNode;
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        targetNode->SetPaintNode(host);
    }

    void UpdateRootNode(const WeakPtr<UINode>& frameNode)
    {
        rootNode_ = frameNode;
    }

    void UpdateRenderWithFocusNode()
    {
        RefPtr<NG::FrameNode> focusNode = focusNode_.Upgrade();
        CHECK_NULL_VOID(focusNode);
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        ChangePaintNodeLayoutInner(focusNode, host);
    }

    void ChangePaintNodeLayoutInner(
        const RefPtr<NG::FrameNode>& focusNode, const RefPtr<NG::FrameNode>& paintNode);

    // Converts a rect measured in the focus node's unscaled local pixels — the unit returned by
    // AccessibilityProperty::GetAccessibilityResponseRegionRect — into the paint node's local
    // coordinates. GetPaintLayout bakes the intermediate ancestor scale into the frame size and
    // anchors the frame at the visible (clipped) sub-rect, so the raw focus-local rect has to
    // be scaled by the same factor and re-anchored before it is painted on the paint node.
    RectT<int32_t> MapFocusRectToPaintLocal(const RectT<int32_t>& focusRect) const;

    void OnDetachFromFocusNode()
    {
        RefPtr<NG::FrameNode> targetNode = focusNode_.Upgrade();
        CHECK_NULL_VOID(targetNode);
        focusNode_ = nullptr;
    }

    WeakPtr<FrameNode>& GetFocusNode()
    {
        return focusNode_;
    }

    WeakPtr<UINode>& GetRootNode()
    {
        return rootNode_;
    }

private:
    struct PaintLayout {
        RectF rect;
        Matrix4 transform = Matrix4::CreateIdentity();
        // Positive column norms of the focus-to-root transform; reflection and rotation stay
        // in `transform`, only the scale is baked into `rect`'s size.
        SizeF scale = SizeF(1.0f, 1.0f);
        // Top-left of the visible sub-rect in the focus node's unscaled local units.
        OffsetF visibleOrigin;
    };

    PaintLayout GetPaintLayout(const RefPtr<FrameNode>& focusNode);

    WeakPtr<FrameNode> focusNode_;
    WeakPtr<UINode> rootNode_;
    // Mapping parameters of the most recent ChangePaintNodeLayoutInner run; identity defaults
    // keep MapFocusRectToPaintLocal exact for ordinary windows before the first layout.
    SizeF paintScale_ = SizeF(1.0f, 1.0f);
    OffsetF visibleOrigin_;
};
} // namespace OHOS::Ace::NG
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_ROOT_ACCESSIBILITY_FOCUS_PAINT_NODE_PATTERN_H
