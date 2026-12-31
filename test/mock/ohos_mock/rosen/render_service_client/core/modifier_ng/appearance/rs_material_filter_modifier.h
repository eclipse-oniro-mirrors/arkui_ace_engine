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

#ifndef FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_APPEARANCE_RS_MATERIAL_FILTER_MODIFIER_H
#define FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_APPEARANCE_RS_MATERIAL_FILTER_MODIFIER_H
#include "modifier_ng/rs_modifier_ng.h"
#include "ui/rs_render_context_types.h"
namespace OHOS::Rosen::ModifierNG {
class RSMaterialFilterModifier : public RSModifier {
public:
    RSModifierType GetType() const override
    {
        return RSModifierType::MATERIAL_FILTER;
    }
    void SetMaterialNGFilter(std::shared_ptr<RSNGFilterBase> filter)
    {
        materialNGFilter_ = filter;
    }
    std::shared_ptr<RSNGFilterBase> GetMaterialNGFilter() const
    {
        return materialNGFilter_;
    }
    std::shared_ptr<RSNGFilterBase> materialNGFilter_ {};
};
} // namespace OHOS::Rosen::ModifierNG

#endif // FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_NG_APPEARANCE_RS_MATERIAL_FILTER_MODIFIER_H
