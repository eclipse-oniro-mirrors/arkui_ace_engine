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

#include "compatible/components/clip/clip_modifier_compatible.h"

#include "base/geometry/offset.h"
#include "base/geometry/rect.h"
#include "base/memory/ace_type.h"
#include "base/utils/utils.h"
#include "compatible/components/clip/clip_component.h"
#include "compatible/components/clip/render_clip.h"
#include "core/components/common/properties/radius.h"
#include "core/pipeline/base/component.h"
#include "core/pipeline/base/render_node.h"

namespace OHOS::Ace {
namespace ClipModifier {
namespace {

class ClipComponentAccessorImpl : public ClipComponentAccessor {
public:
    explicit ClipComponentAccessorImpl(ClipComponent* clip) : clip_(clip) {}

    void SetWidth(const Dimension& width) override
    {
        clip_->SetWidth(width);
    }
    void SetHeight(const Dimension& height) override
    {
        clip_->SetHeight(height);
    }
    void SetOffsetX(const Dimension& offsetX) override
    {
        clip_->SetOffsetX(offsetX);
    }
    void SetOffsetY(const Dimension& offsetY) override
    {
        clip_->SetOffsetY(offsetY);
    }
    void SetClipRadius(const Radius& radius) override
    {
        clip_->SetClipRadius(radius);
    }
    void SetTopLeftRadius(const Radius& radius) override
    {
        clip_->SetTopLeftRadius(radius);
    }
    void SetTopRightRadius(const Radius& radius) override
    {
        clip_->SetTopRightRadius(radius);
    }
    void SetBottomLeftRadius(const Radius& radius) override
    {
        clip_->SetBottomLeftRadius(radius);
    }
    void SetBottomRightRadius(const Radius& radius) override
    {
        clip_->SetBottomRightRadius(radius);
    }
    void SetFollowChild(bool followChild) override
    {
        clip_->SetFollowChild(followChild);
    }
    void SetClipWithShadow(bool clipWithShadow) override
    {
        clip_->SetClipWithShadow(clipWithShadow);
    }

    void SetClip(ClipComponent* clip)
    {
        clip_ = clip;
    }

private:
    ClipComponent* clip_ = nullptr;
};

class RenderClipAccessorImpl : public RenderClipAccessor {
public:
    explicit RenderClipAccessorImpl(RenderClip* clip) : clip_(clip) {}

    void SetWidth(double width) override
    {
        clip_->SetWidth(width);
    }
    void SetHeight(double height) override
    {
        clip_->SetHeight(height);
    }
    void SetOffsetX(double offsetX) override
    {
        clip_->SetOffsetX(offsetX);
    }
    void SetOffsetY(double offsetY) override
    {
        clip_->SetOffsetY(offsetY);
    }
    void SetClipRadius(const Radius& radius) override
    {
        clip_->SetClipRadius(radius);
    }
    void SetShadowBoxOffset(const Offset& offset) override
    {
        clip_->SetShadowBoxOffset(offset);
    }
    double GetHeight() const override
    {
        return clip_->GetHeight();
    }
    Rect GetClipRect(const Offset& offset) const override
    {
        return clip_->GetClipRect(offset);
    }

    void SetClip(RenderClip* clip)
    {
        clip_ = clip;
    }

private:
    RenderClip* clip_ = nullptr;
};

RefPtr<Component> CreateClipComponent(const RefPtr<Component>& child)
{
    return AceType::MakeRefPtr<ClipComponent>(child);
}

ClipComponentAccessor* GetClipComponentAccessor(const RefPtr<Component>& component)
{
    auto clip = AceType::DynamicCast<ClipComponent>(component);
    if (!clip) {
        return nullptr;
    }
    static thread_local ClipComponentAccessorImpl accessor(nullptr);
    accessor.SetClip(AceType::RawPtr(clip));
    return &accessor;
}

RenderClipAccessor* GetRenderClipAccessor(const RefPtr<RenderNode>& renderNode)
{
    auto clip = AceType::DynamicCast<RenderClip>(renderNode);
    if (!clip) {
        return nullptr;
    }
    static thread_local RenderClipAccessorImpl accessor(nullptr);
    accessor.SetClip(AceType::RawPtr(clip));
    return &accessor;
}

} // namespace

const ArkUIClipModifierCompatible* GetClipModifier()
{
    static const ArkUIClipModifierCompatible instance = {
        .createClipComponent = CreateClipComponent,
        .getClipComponentAccessor = GetClipComponentAccessor,
        .getRenderClipAccessor = GetRenderClipAccessor,
    };
    return &instance;
}

} // namespace ClipModifier
} // namespace OHOS::Ace
