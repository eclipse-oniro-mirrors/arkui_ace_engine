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

#ifndef FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_GEOMETRY_RS_BOUNDS_CLIP_MODIFIER_H
#define FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_GEOMETRY_RS_BOUNDS_CLIP_MODIFIER_H
#include "modifier_ng/rs_modifier_ng.h"
#include "ui/rs_render_context_types.h"
namespace OHOS::Rosen::ModifierNG {
class RSBoundsClipModifier : public RSModifier {
public:
    RSModifierType GetType() const override
    {
        return RSModifierType::CLIP_TO_BOUNDS;
    }
    void SetClipRRect(const std::shared_ptr<RRect>& rrect) {}
    void SetClipBounds(const std::shared_ptr<RSPath>& value) { clipBounds_ = value; }
    std::shared_ptr<RSPath> GetClipBounds() const { return clipBounds_; }
    std::shared_ptr<RSPath> clipBounds_;
    void SetClipToBounds(bool clipToBounds) {}
    void SetCornerRadius(const Vector4f& cornerRadius)
    {
        cornerRadius_ = cornerRadius;
    }
    Vector4f GetCornerRadius() const
    {
        return cornerRadius_;
    }
    void SetCornerApplyType(RSCornerApplyType type)
    {
        cornerApplyType_ = type;
    }
    RSCornerApplyType GetCornerApplyType() const
    {
        return cornerApplyType_;
    }
    void SetSDFShape(const std::shared_ptr<RSNGShapeBase>& shape)
    {
        sDFShape_ = shape;
    }
    std::shared_ptr<RSNGShapeBase> GetSDFShape() const
    {
        return sDFShape_;
    }
    Vector4f cornerRadius_ {};
    RSCornerApplyType cornerApplyType_ {};
    std::shared_ptr<RSNGShapeBase> sDFShape_ {};
};
} // namespace OHOS::Rosen::ModifierNG

#endif // FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_GEOMETRY_RS_BOUNDS_CLIP_MODIFIER_H
