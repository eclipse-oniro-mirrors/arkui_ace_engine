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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_PICKER_UTILS_PICKER_FOCUS_COLOR_UTILS_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_PICKER_UTILS_PICKER_FOCUS_COLOR_UTILS_H

#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/pattern/date_picker/picker_theme.h"
#include "core/components_ng/token_theme/token_theme_storage.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {

class PickerFocusColorUtils {
public:
    static Color ResolvePickerFocusColor(PipelineContext* context, int32_t themeScopeId)
    {
        auto scopeTokenTheme = TokenThemeStorage::GetInstance()->GetTheme(themeScopeId);
        if (scopeTokenTheme && themeScopeId != 0) {
            bool isDark = TokenTheme::IsDarkMode();
            bool isSetByUser = TokenThemeStorage::GetInstance()->GetIsThemeColorSetByUser(
                scopeTokenTheme->GetId(), isDark, TokenColors::INTERACTIVE_FOCUS);
            if (isSetByUser) {
                auto scopedTheme = context->GetTheme<PickerTheme>(themeScopeId);
                return scopedTheme ? scopedTheme->GetFocusColor() : Color();
            }
            auto defaultTheme = context->GetTheme<PickerTheme>(0);
            return defaultTheme ? defaultTheme->GetFocusColor() : Color();
        }
        auto fallbackTheme = context->GetTheme<PickerTheme>(themeScopeId);
        return fallbackTheme ? fallbackTheme->GetFocusColor() : Color();
    }

    static void RefreshFocusColorIfNeeded(const RefPtr<FrameNode>& host)
    {
        CHECK_NULL_VOID(host);
        auto context = host->GetContext();
        CHECK_NULL_VOID(context);
        auto focusColor = ResolvePickerFocusColor(context, host->GetThemeScopeId());
        if (focusColor == Color()) {
            return;
        }
        auto focusHub = host->GetFocusHub();
        CHECK_NULL_VOID(focusHub);
        if (focusHub->GetPaintColor() == focusColor) {
            return;
        }
        focusHub->SetPaintColor(focusColor);
        if (focusHub->IsCurrentFocus()) {
            focusHub->PaintFocusState();
        }
    }
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_PICKER_UTILS_PICKER_FOCUS_COLOR_UTILS_H
