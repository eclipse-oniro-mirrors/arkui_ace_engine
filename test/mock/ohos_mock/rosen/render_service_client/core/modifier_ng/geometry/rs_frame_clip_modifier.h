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

#ifndef FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_GEOMETRY_RS_FRAME_CLIP_MODIFIER_H
#define FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_GEOMETRY_RS_FRAME_CLIP_MODIFIER_H
#include "modifier_ng/rs_modifier_ng.h"
#include "ui/rs_render_context_types.h"
namespace OHOS::Rosen::ModifierNG {
class RSFrameClipModifier : public RSModifier {
public:
    RSModifierType GetType() const override
    {
        return RSModifierType::CLIP_TO_FRAME;
    }
    void SetClipToFrame(bool clipToFrame) {}
    void SetCustomClipToFrame(const Vector4f& value) { customClipToFrame_ = value; }
    Vector4f GetCustomClipToFrame() const { return customClipToFrame_; }
    Vector4f customClipToFrame_;
    void SetFrameGravity(const Gravity& gravity) {}
};
} // namespace OHOS::Rosen::ModifierNG

#endif // FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_GEOMETRY_RS_FRAME_CLIP_MODIFIER_H
