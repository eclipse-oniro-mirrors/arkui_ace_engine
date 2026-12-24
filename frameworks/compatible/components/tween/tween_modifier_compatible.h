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

#ifndef FOUNDATION_ACE_FRAMEWORKS_COMPATIBLE_COMPONENTS_TWEEN_TWEEN_MODIFIER_COMPATIBLE_H
#define FOUNDATION_ACE_FRAMEWORKS_COMPATIBLE_COMPONENTS_TWEEN_TWEEN_MODIFIER_COMPATIBLE_H

#include <string>

#include "core/animation/animation_pub.h"
#include "core/animation/animator.h"
#include "core/components/common/layout/position_param.h"
#include "core/components/common/properties/shadow.h"
#include "core/components/common/properties/tween_option.h"
#include "core/pipeline/base/composed_component.h"

namespace OHOS::Ace {
class Component;
class Element;
class RenderNode;

template<typename T>
class RefPtr;

// Boundary contract between the main engine (libace_compatible.z.so) and the
// split-out legacy tween component (libace_compatible_components.z.so).
// Signatures only use core public types; concrete TweenComponent / TweenElement
// never cross the boundary.
//
// Accessor objects are ephemeral (backed by a thread-local instance, valid only
// until the next call on the same thread). The main engine must therefore hold
// only RefPtr<Component> / RefPtr<Element> and re-fetch the accessor at each use
// site; it must never store the accessor pointer across calls.

class TweenComponentAccessor {
public:
    virtual ~TweenComponentAccessor() = default;
    virtual void SetTweenOption(const TweenOption& option) = 0;
    virtual const TweenOption& GetTweenOption() const = 0;
    virtual void SetCustomTweenOption(const TweenOption& option) = 0;
    virtual const TweenOption& GetCustomTweenOption() const = 0;
    virtual void SetAnimationOperation(AnimationOperation operation) = 0;
    virtual AnimationOperation GetAnimationOperation() const = 0;
    virtual void SetCustomAnimationOperation(AnimationOperation operation) = 0;
    virtual void SetIsFirstFrameShow(bool show) = 0;
    virtual bool GetIsFirstFrameShow() const = 0;
    virtual void SetAnimator(const RefPtr<Animator>& animator) = 0;
    virtual RefPtr<Animator> GetAnimator() const = 0;
    virtual void SetShadow(const Shadow& shadow) = 0;
    virtual void UpdateAnimationName(const std::string& name) = 0;
    virtual bool IsAnimationNameUpdated() const = 0;
    virtual void DisableAnimationNameUpdated() = 0;
    virtual void SetHasLeft(bool hasLeft) = 0;
    virtual void SetHasTop(bool hasTop) = 0;
    virtual void SetHasRight(bool hasRight) = 0;
    virtual void SetHasBottom(bool hasBottom) = 0;
    virtual void SetLeft(const Dimension& left) = 0;
    virtual void SetTop(const Dimension& top) = 0;
    virtual void SetRight(const Dimension& right) = 0;
    virtual void SetBottom(const Dimension& bottom) = 0;
    virtual void SetPositionType(PositionType type) = 0;
    virtual const PositionParam& GetPositionParam() const = 0;
    virtual void SetLeafNode(bool isLeaf) = 0;
    virtual bool IsLeafNode() const = 0;
};

class TweenElementAccessor {
public:
    virtual ~TweenElementAccessor() = default;
    virtual void SetOption(const TweenOption& option) = 0;
    virtual const TweenOption& GetOption() const = 0;
    virtual void ApplyOptions() = 0;
    virtual bool ApplyKeyframes() = 0;
    virtual RefPtr<Animator> GetController() const = 0;
    virtual void SetController(const RefPtr<Animator>& controller) = 0;
    virtual void SetTouchable(bool enable) = 0;
    virtual void AddPreFlush() = 0;
    virtual void SkipPostFlush() = 0;
    virtual void SetWrapHidden(bool hidden) = 0;
    virtual void SetOpacity(uint8_t opacity) = 0;
    virtual RefPtr<RenderNode> GetContentRender() const = 0;
    virtual RefPtr<Element> GetContentElement() const = 0;
    virtual RefPtr<Element> GetContentParent() const = 0;
};

struct ArkUITweenModifierCompatible {
    // archetype 1: factories (cover the multi-arg constructor overloads).
    RefPtr<Component> (*createTweenComponent)(const std::string& id, const std::string& name);
    RefPtr<Component> (*createTweenComponentWithChild)(
        const std::string& id, const std::string& name, const RefPtr<Component>& child);
    // static TweenComponent::AllocTweenComponentId().
    ComposeId (*allocTweenComponentId)();
    // capability discovery + concrete cast: DynamicCast<TweenComponent> then accessor.
    TweenComponentAccessor* (*getTweenComponentAccessor)(const RefPtr<Component>& component);
    // capability discovery + concrete cast: input is core Element base;
    // DynamicCast<TweenElement> inside the component lib, return accessor or nullptr.
    TweenElementAccessor* (*getTweenElementAccessor)(const RefPtr<Element>& element);
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_COMPATIBLE_COMPONENTS_TWEEN_TWEEN_MODIFIER_COMPATIBLE_H
