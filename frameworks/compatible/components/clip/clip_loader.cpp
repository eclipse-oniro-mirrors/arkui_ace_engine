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

#include "compatible/components/clip/clip_loader.h"

#include "compatible/components/clip/clip_modifier_compatible.h"

namespace OHOS::Ace {

namespace ClipModifier {
const ArkUIClipModifierCompatible* GetClipModifier();
}

RefPtr<Framework::DOMNode> ClipLoader::CreateDomNode(int32_t nodeId, const std::string& nodeName)
{
    return nullptr;
}

void* ClipLoader::CreateModel()
{
    return nullptr;
}

RefPtr<V2::InspectorComposedElement> ClipLoader::CreateInspectorElement(const std::string& id)
{
    return nullptr;
}

const void* ClipLoader::GetCustomModifier(const std::string& name)
{
    return ClipModifier::GetClipModifier();
}

} // namespace OHOS::Ace
