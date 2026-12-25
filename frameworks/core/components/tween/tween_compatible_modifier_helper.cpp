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

#include "core/components/tween/tween_compatible_modifier_helper.h"

#include <atomic>

#include "base/utils/utils.h"
#include "core/common/dynamic_module_helper.h"

namespace OHOS::Ace {

namespace {
// Points to the singleton modifier owned by the compatible component library.
// GetCustomModifier always returns the same singleton, so concurrent stores
// of the identical value from racing Get calls are benign.
std::atomic<const ArkUITweenModifierCompatible*> g_cachedModifier { nullptr };
} // namespace

const ArkUITweenModifierCompatible* TweenCompatibleModifierHelper::GetTweenCompatibleModifier()
{
    if (auto* cached = g_cachedModifier.load(std::memory_order_acquire)) {
        return cached;
    }
    auto loader = DynamicModuleHelper::GetInstance().GetLoaderByName("tween");
    CHECK_NULL_RETURN(loader, nullptr);
    auto* modifier = reinterpret_cast<const ArkUITweenModifierCompatible*>(loader->GetCustomModifier());
    CHECK_NULL_RETURN(modifier, nullptr);
    g_cachedModifier.store(modifier, std::memory_order_release);
    return modifier;
}

ComposeId TweenCompatibleModifierHelper::AllocTweenComponentId()
{
    auto modifier = GetTweenCompatibleModifier();
    return modifier ? modifier->allocTweenComponentId() : ComposeId();
}

const ArkUITweenModifierCompatible* TweenCompatibleModifierHelper::PeekTweenCompatibleModifier()
{
    return g_cachedModifier.load(std::memory_order_acquire);
}

void TweenCompatibleModifierHelper::ResetForTest()
{
    g_cachedModifier.store(nullptr, std::memory_order_release);
}

} // namespace OHOS::Ace
