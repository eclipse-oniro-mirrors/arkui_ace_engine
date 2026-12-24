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

#ifndef FOUNDATION_ACE_FRAMEWORKS_COMPATIBLE_COMPONENTS_CLIP_CLIP_MODIFIER_COMPATIBLE_H
#define FOUNDATION_ACE_FRAMEWORKS_COMPATIBLE_COMPONENTS_CLIP_CLIP_MODIFIER_COMPATIBLE_H

namespace OHOS::Ace {
class Component;
class RenderNode;
class Dimension;
class Radius;
class Offset;
class Rect;

template<typename T>
class RefPtr;

// Boundary contract between the main engine (libace_compatible.z.so) and the
// split-out legacy clip component (libace_compatible_components.z.so).
// Signatures only use core public types; concrete ClipComponent / ClipElement /
// RenderClip never cross the boundary.
//
// Accessor objects returned by the modifier are ephemeral: they are backed by a
// thread-local instance and are only valid until the next call on the same
// thread. The main engine must therefore only hold RefPtr<Component> /
// RefPtr<RenderNode> and re-fetch the accessor at each use site; it must never
// store the accessor pointer across calls or asynchronously.

// Clip component layer accessor (concrete ClipComponent lives in the component lib).
class ClipComponentAccessor {
public:
    virtual ~ClipComponentAccessor() = default;
    virtual void SetWidth(const Dimension& width) = 0;
    virtual void SetHeight(const Dimension& height) = 0;
    virtual void SetOffsetX(const Dimension& offsetX) = 0;
    virtual void SetOffsetY(const Dimension& offsetY) = 0;
    virtual void SetClipRadius(const Radius& radius) = 0;
    virtual void SetTopLeftRadius(const Radius& radius) = 0;
    virtual void SetTopRightRadius(const Radius& radius) = 0;
    virtual void SetBottomLeftRadius(const Radius& radius) = 0;
    virtual void SetBottomRightRadius(const Radius& radius) = 0;
    virtual void SetFollowChild(bool followChild) = 0;
    virtual void SetClipWithShadow(bool clipWithShadow) = 0;
};

// Clip render layer accessor (methods specific to RenderClip; RenderNode base
// methods such as GetGlobalOffset/GetPaintRect/GetLayoutSize/MarkNeedRender
// remain callable on RefPtr<RenderNode> and are not part of this contract).
class RenderClipAccessor {
public:
    virtual ~RenderClipAccessor() = default;
    virtual void SetWidth(double width) = 0;
    virtual void SetHeight(double height) = 0;
    virtual void SetOffsetX(double offsetX) = 0;
    virtual void SetOffsetY(double offsetY) = 0;
    virtual void SetClipRadius(const Radius& radius) = 0;
    virtual void SetShadowBoxOffset(const Offset& offset) = 0;
    virtual double GetHeight() const = 0;
    virtual Rect GetClipRect(const Offset& offset) const = 0;
};

struct ArkUIClipModifierCompatible {
    // archetype 1: factory, replaces all main-lib MakeRefPtr<ClipComponent>(child).
    RefPtr<Component> (*createClipComponent)(const RefPtr<Component>& child);
    // capability discovery + concrete cast: DynamicCast<ClipComponent> inside the
    // component lib, then return the ephemeral accessor (nullptr if not a clip).
    ClipComponentAccessor* (*getClipComponentAccessor)(const RefPtr<Component>& component);
    // capability discovery + concrete cast: input is core RenderNode base;
    // DynamicCast<RenderClip> inside the component lib, return accessor or nullptr.
    RenderClipAccessor* (*getRenderClipAccessor)(const RefPtr<RenderNode>& renderNode);
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_COMPATIBLE_COMPONENTS_CLIP_CLIP_MODIFIER_COMPATIBLE_H
