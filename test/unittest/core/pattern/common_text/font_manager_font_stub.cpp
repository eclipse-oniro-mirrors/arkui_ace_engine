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

#include "core/common/font_loader.h"

namespace OHOS::Ace {
namespace {
class StubFontLoader : public FontLoader {
public:
    StubFontLoader(const std::string& familyName, const std::string& familySrc)
        : FontLoader(familyName, familySrc)
    {}
    StubFontLoader(const std::string& familyName, const std::vector<std::string>& familySrc)
        : FontLoader(familyName, familySrc)
    {}
    ~StubFontLoader() override = default;

    void AddFont(const RefPtr<PipelineBase>& context, const std::string& bundleName,
        const std::string& moduleName) override
    {}
};
} // namespace

RefPtr<FontLoader> FontLoader::Create(const std::string& familyName, const std::string& familySrc)
{
    return MakeRefPtr<StubFontLoader>(familyName, familySrc);
}

RefPtr<FontLoader> FontLoader::CreateFontLoader(const char* familyName,
    const std::vector<std::string>& familySrc)
{
    return MakeRefPtr<StubFontLoader>(std::string(familyName), familySrc);
}
} // namespace OHOS::Ace

