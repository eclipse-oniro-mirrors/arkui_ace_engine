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

#include "compatible/components/rich_text/rich_text_loader.h"

#include "base/memory/ace_type.h"
#include "compatible/components/rich_text/rich_text_declaration.h"

namespace OHOS::Ace {

RefPtr<Framework::DOMNode> RichTextLoader::CreateDomNode(int32_t nodeId, const std::string& nodeName)
{
    return nullptr;
}

void* RichTextLoader::CreateModel()
{
    return nullptr;
}

RefPtr<V2::InspectorComposedElement> RichTextLoader::CreateInspectorElement(const std::string& id)
{
    return nullptr;
}

RefPtr<Declaration> RichTextLoader::CreateDeclaration()
{
    return AceType::MakeRefPtr<RichTextDeclaration>();
}

const void* RichTextLoader::GetCustomModifier(const std::string& name)
{
    return nullptr;
}

} // namespace OHOS::Ace
