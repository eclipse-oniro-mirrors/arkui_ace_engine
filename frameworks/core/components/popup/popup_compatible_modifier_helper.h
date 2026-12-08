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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_POPUP_POPUP_COMPATIBLE_MODIFIER_HELPER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_POPUP_POPUP_COMPATIBLE_MODIFIER_HELPER_H

#include "compatible/components/popup/popup_modifier_compatible.h"

namespace OHOS::Ace {

// Fetches (and caches) the ArkUIPopupModifierCompatible boundary contract from
// the split-out legacy component library (libace_compatible_components.z.so).
class PopupCompatibleModifierHelper {
public:
    // Loads the compatible component library on first use. Call only from popup
    // creation/bind paths, which are expected to pull the library in anyway.
    static const ArkUIPopupModifierCompatible* GetPopupCompatibleModifier();

    // Returns the cached modifier only; never loads the compatible component
    // library. Call from destructors and inspector query paths so teardown of
    // ordinary nodes does not pull in libace_compatible_components.z.so.
    // A null result means no popup create/bind path has run, in which case
    // there is no popup state to cancel or query.
    static const ArkUIPopupModifierCompatible* PeekPopupCompatibleModifier();

    // Drops the cached modifier table; use ResetForTest() in unit tests only.
    static void ResetForTest();
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_POPUP_POPUP_COMPATIBLE_MODIFIER_HELPER_H
