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

#ifndef FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_APPEARANCE_RS_ALPHA_MODIFIER_H
#define FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_APPEARANCE_RS_ALPHA_MODIFIER_H
#include "modifier_ng/rs_modifier_ng.h"
#include "ui/rs_render_context_types.h"
namespace OHOS::Rosen::ModifierNG {
class RSAlphaModifier : public RSModifier {
public:
    RSModifierType GetType() const override
    {
        return RSModifierType::ALPHA;
    }
    void SetAlpha(float alpha)
    {
        alpha_ = alpha;
        properties_[RSPropertyType::ALPHA] = std::make_shared<RSAnimatableProperty<float>>(alpha);
    }
    float GetAlpha() const
    {
        return alpha_;
    }
    void SetAlphaOffscreen(bool alphaOffscreen)
    {
        alphaOffscreen_ = alphaOffscreen;
        properties_[RSPropertyType::ALPHA_OFFSCREEN] = std::make_shared<RSAnimatableProperty<bool>>(alphaOffscreen);
    }
    bool GetAlphaOffscreen() const
    {
        return alphaOffscreen_;
    }
    float alpha_ { 1 };
    bool alphaOffscreen_ {};
};
} // namespace OHOS::Rosen::ModifierNG

#endif // FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_APPEARANCE_RS_ALPHA_MODIFIER_H
