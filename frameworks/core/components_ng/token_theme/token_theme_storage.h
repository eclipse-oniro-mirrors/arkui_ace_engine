/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef FRAMEWORKS_CORE_COMPONENTS_NG_TOKEN_THEME_TOKEN_THEME_STORAGE_H
#define FRAMEWORKS_CORE_COMPONENTS_NG_TOKEN_THEME_TOKEN_THEME_STORAGE_H

#include <map>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>

#include "base/memory/referenced.h"
#include "core/components_ng/token_theme/brand_color_info.h"
#include "core/components_ng/token_theme/token_theme.h"

namespace OHOS::Ace::NG {

class ACE_EXPORT TokenThemeStorage final {
public:
    static constexpr int32_t INVALID_THEME_SCOPE_ID = -3;
    static constexpr int32_t INSTANCE_LEVEL_NODE_ID = -1;

    ACE_FORCE_EXPORT static TokenThemeStorage* GetInstance();
    ~TokenThemeStorage() = default;

    // theme map (key: themeScopeId - value: ark theme instance)
    void StoreThemeScope(TokenThemeScopeId themeScopeId, int32_t themeId);
    void RemoveThemeScope(TokenThemeScopeId themeScopeId, bool removeToken = false);
    ACE_FORCE_EXPORT const RefPtr<TokenTheme>& GetTheme(TokenThemeScopeId themeScopeId);

    // default theme
    void SetDefaultTheme(const RefPtr<TokenTheme>& theme, ColorMode colorMode);
    ACE_FORCE_EXPORT const RefPtr<TokenTheme>& GetDefaultTheme();
    ACE_FORCE_EXPORT const RefPtr<TokenTheme>& GetDefaultThemeWithInstance(int32_t instanceId);
    void UpdateDefaultThemeBySystemTheme(ColorMode colorMode);

    // cache (key: theme id - value: ark theme instance)
    void CacheClear();
    void CacheResetColor();
    void CacheResetColorForSkin();
    void CacheSet(const RefPtr<TokenTheme>& theme);
    const RefPtr<TokenTheme>& CacheGet(int32_t themeId);
    void CacheRemove(int32_t themeId);

    ACE_FORCE_EXPORT RefPtr<TokenTheme> ObtainSystemTheme(ColorMode themeColorMode = ColorMode::COLOR_MODE_UNDEFINED);
    
    void SetIsThemeColorAvailable(bool isDark, int32_t index, bool isColorAvailable);

    void SetIsThemeColorSetByUser(int32_t themeId, bool isDark, int32_t index, bool isColorSetByUser);
    ACE_FORCE_EXPORT bool GetIsThemeColorSetByUser(int32_t themeId, bool isDark, int32_t index) const;
    void InitDarkThemeMapWithoutUserSet(int32_t themeId, bool isDark);
    RefPtr<TokenTheme> CreateSystemTokenTheme(
        ColorMode colorMode, const std::optional<int32_t>& specifiedThemeId = std::nullopt);

    // Instance brand color storage (key: instanceId, value: brandColor + colorStrategy)
    void StoreInstanceBrandColor(int32_t instanceId, const BrandColorInfo& info);
    void UpdateInstanceDefaultTheme(int32_t instanceId);
    BrandColorInfo GetInstanceBrandColor(int32_t instanceId);
    void RemoveInstanceBrandColor(int32_t instanceId);
    void ClearAllInstanceBrandColors();

    // UEC brand color change listener registration (key: instanceId + nodeId, one callback per pair)
    void RegisterBrandColorChangeListener(int32_t instanceId, int32_t nodeId,
        const BrandColorChangeCallback& callback);
    void UnregisterBrandColorChangeListener(int32_t instanceId, int32_t nodeId);
    void NotifyBrandColorChange(int32_t instanceId, const std::optional<Color>& brandColor,
        const std::optional<BrandColorStrategy>& colorStrategy);
    std::optional<Color> GetThemeScopeBrandColor(int32_t themeScopeId);
    std::optional<Color> ResolveBrandColor(TokenThemeScopeId themeScopeId);

private:
    static constexpr int32_t SYSTEM_THEME_LIGHT_ID = -1;
    static constexpr int32_t SYSTEM_THEME_DARK_ID = -2;
    bool systemTokenThemeCreated_[3] = {false, false, false}; // 3 means color modes: light, dark, undefined

    TokenThemeStorage();
    ColorMode CheckLocalAndSystemColorMode();
    void ResetThemeColor(int32_t themeId, RefPtr<TokenTheme>& theme, RefPtr<TokenTheme>& defaultTheme,
        ColorMode& colorMode);

    // key: scope id, value: theme id
    std::unordered_map<TokenThemeScopeId, int32_t> themeScopeMap_;
    std::mutex themeScopeMutex_;

    // key: theme id, value: theme instance
    std::map<int32_t, RefPtr<TokenTheme>> themeCache_;
    std::mutex themeCacheMutex_;

    std::vector<bool> darkThemeColorsAvailable_ = std::vector<bool> (TokenColors::TOTAL_NUMBER, false);
    std::vector<bool> lightThemeColorsAvailable_ = std::vector<bool> (TokenColors::TOTAL_NUMBER, false);

    std::unordered_map<int32_t, std::map<bool, std::vector<bool>>> themeColorSetByUser_;

    static RefPtr<TokenTheme> defaultLightTheme_;
    static RefPtr<TokenTheme> defaultDarkTheme_;

    std::unordered_map<int32_t, BrandColorInfo> instanceBrandColorMap_;
    std::unordered_map<int32_t, RefPtr<TokenTheme>> instanceDefaultThemerMap_;
    std::mutex instanceBrandColorMutex_;

    // key: instanceId, value: (nodeId -> callback)
    std::unordered_map<int32_t, std::unordered_map<int32_t, BrandColorChangeCallback>> brandColorChangeListeners_;
    std::mutex brandColorListenerMutex_;
};

} // namespace
#endif
