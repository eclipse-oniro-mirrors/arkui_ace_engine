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

#include "compatible/components/tween/tween_modifier_compatible.h"

#include "base/memory/ace_type.h"
#include "base/utils/utils.h"
#include "compatible/components/tween/tween_component.h"
#include "compatible/components/tween/tween_element.h"
#include "core/pipeline/base/component.h"
#include "core/pipeline/base/element.h"

namespace OHOS::Ace {
namespace TweenModifier {
namespace {

class TweenComponentAccessorImpl : public TweenComponentAccessor {
public:
    explicit TweenComponentAccessorImpl(TweenComponent* component) : component_(component) {}

    void SetTweenOption(const TweenOption& option) override
    {
        component_->SetTweenOption(option);
    }
    const TweenOption& GetTweenOption() const override
    {
        return component_->GetTweenOption();
    }
    void SetCustomTweenOption(const TweenOption& option) override
    {
        component_->SetCustomTweenOption(option);
    }
    const TweenOption& GetCustomTweenOption() const override
    {
        return component_->GetCustomTweenOption();
    }
    void SetAnimationOperation(AnimationOperation operation) override
    {
        component_->SetAnimationOperation(operation);
    }
    AnimationOperation GetAnimationOperation() const override
    {
        return component_->GetAnimationOperation();
    }
    void SetCustomAnimationOperation(AnimationOperation operation) override
    {
        component_->SetCustomAnimationOperation(operation);
    }
    void SetIsFirstFrameShow(bool show) override
    {
        component_->SetIsFirstFrameShow(show);
    }
    bool GetIsFirstFrameShow() const override
    {
        return component_->GetIsFirstFrameShow();
    }
    void SetAnimator(const RefPtr<Animator>& animator) override
    {
        component_->SetAnimator(animator);
    }
    RefPtr<Animator> GetAnimator() const override
    {
        return component_->GetAnimator();
    }
    void SetShadow(const Shadow& shadow) override
    {
        component_->SetShadow(shadow);
    }
    void UpdateAnimationName(const std::string& name) override
    {
        component_->UpdateAnimationName(name);
    }
    bool IsAnimationNameUpdated() const override
    {
        return component_->IsAnimationNameUpdated();
    }
    void DisableAnimationNameUpdated() override
    {
        component_->DisableAnimationNameUpdated();
    }
    void SetHasLeft(bool hasLeft) override
    {
        component_->SetHasLeft(hasLeft);
    }
    void SetHasTop(bool hasTop) override
    {
        component_->SetHasTop(hasTop);
    }
    void SetHasRight(bool hasRight) override
    {
        component_->SetHasRight(hasRight);
    }
    void SetHasBottom(bool hasBottom) override
    {
        component_->SetHasBottom(hasBottom);
    }
    void SetLeft(const Dimension& left) override
    {
        component_->SetLeft(left);
    }
    void SetTop(const Dimension& top) override
    {
        component_->SetTop(top);
    }
    void SetRight(const Dimension& right) override
    {
        component_->SetRight(right);
    }
    void SetBottom(const Dimension& bottom) override
    {
        component_->SetBottom(bottom);
    }
    void SetPositionType(PositionType type) override
    {
        component_->SetPositionType(type);
    }
    const PositionParam& GetPositionParam() const override
    {
        return component_->GetPositionParam();
    }
    void SetLeafNode(bool isLeaf) override
    {
        component_->SetLeafNode(isLeaf);
    }
    bool IsLeafNode() const override
    {
        return component_->IsLeafNode();
    }

    void SetComponent(TweenComponent* component)
    {
        component_ = component;
    }

private:
    TweenComponent* component_ = nullptr;
};

class TweenElementAccessorImpl : public TweenElementAccessor {
public:
    explicit TweenElementAccessorImpl(TweenElement* element) : element_(element) {}

    void SetOption(const TweenOption& option) override
    {
        element_->SetOption(option);
    }
    const TweenOption& GetOption() const override
    {
        return element_->GetOption();
    }
    void ApplyOptions() override
    {
        element_->ApplyOptions();
    }
    bool ApplyKeyframes() override
    {
        return element_->ApplyKeyframes();
    }
    RefPtr<Animator> GetController() const override
    {
        return element_->GetController();
    }
    void SetController(const RefPtr<Animator>& controller) override
    {
        element_->SetController(controller);
    }
    void SetTouchable(bool enable) override
    {
        element_->SetTouchable(enable);
    }
    void AddPreFlush() override
    {
        element_->AddPreFlush();
    }
    void SkipPostFlush() override
    {
        element_->SkipPostFlush();
    }
    void SetWrapHidden(bool hidden) override
    {
        element_->SetWrapHidden(hidden);
    }
    void SetOpacity(uint8_t opacity) override
    {
        element_->SetOpacity(opacity);
    }
    RefPtr<RenderNode> GetContentRender() const override
    {
        return element_->GetContentRender();
    }
    RefPtr<Element> GetContentElement() const override
    {
        return element_->GetContentElement();
    }
    RefPtr<Element> GetContentParent() const override
    {
        return element_->GetContentParent();
    }

    void SetElement(TweenElement* element)
    {
        element_ = element;
    }

private:
    TweenElement* element_ = nullptr;
};

RefPtr<Component> CreateTweenComponent(const std::string& id, const std::string& name)
{
    return AceType::MakeRefPtr<TweenComponent>(id, name);
}

RefPtr<Component> CreateTweenComponentWithChild(
    const std::string& id, const std::string& name, const RefPtr<Component>& child)
{
    return AceType::MakeRefPtr<TweenComponent>(id, name, child);
}

ComposeId AllocTweenComponentId()
{
    return TweenComponent::AllocTweenComponentId();
}

TweenComponentAccessor* GetTweenComponentAccessor(const RefPtr<Component>& component)
{
    auto tweenComponent = AceType::DynamicCast<TweenComponent>(component);
    if (!tweenComponent) {
        return nullptr;
    }
    static thread_local TweenComponentAccessorImpl accessor(nullptr);
    accessor.SetComponent(AceType::RawPtr(tweenComponent));
    return &accessor;
}

TweenElementAccessor* GetTweenElementAccessor(const RefPtr<Element>& element)
{
    auto tweenElement = AceType::DynamicCast<TweenElement>(element);
    if (!tweenElement) {
        return nullptr;
    }
    static thread_local TweenElementAccessorImpl accessor(nullptr);
    accessor.SetElement(AceType::RawPtr(tweenElement));
    return &accessor;
}

} // namespace

const ArkUITweenModifierCompatible* GetTweenModifier()
{
    static const ArkUITweenModifierCompatible instance = {
        .createTweenComponent = CreateTweenComponent,
        .createTweenComponentWithChild = CreateTweenComponentWithChild,
        .allocTweenComponentId = AllocTweenComponentId,
        .getTweenComponentAccessor = GetTweenComponentAccessor,
        .getTweenElementAccessor = GetTweenElementAccessor,
    };
    return &instance;
}

} // namespace TweenModifier
} // namespace OHOS::Ace
