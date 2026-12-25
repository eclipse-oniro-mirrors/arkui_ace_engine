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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_TWEEN_TWEEN_COMPATIBLE_MODIFIER_HELPER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_TWEEN_TWEEN_COMPATIBLE_MODIFIER_HELPER_H

#include "compatible/components/tween/tween_modifier_compatible.h"

namespace OHOS::Ace {

// Fetches (and caches) the ArkUITweenModifierCompatible boundary contract from
// the split-out legacy component library (libace_compatible_components.z.so).
class TweenCompatibleModifierHelper {
public:
    // Loads the compatible component library on first use. Call only from tween
    // creation/animation paths, which are expected to pull the library in anyway.
    static const ArkUITweenModifierCompatible* GetTweenCompatibleModifier();

    // Convenience wrapper for the AllocTweenComponentId contract function.
    static ComposeId AllocTweenComponentId();

    // Returns the cached modifier only; never loads the compatible component
    // library. A null result means no tween path has run yet.
    static const ArkUITweenModifierCompatible* PeekTweenCompatibleModifier();

    // Drops the cached modifier table; use ResetForTest() in unit tests only.
    static void ResetForTest();
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_TWEEN_TWEEN_COMPATIBLE_MODIFIER_HELPER_H
