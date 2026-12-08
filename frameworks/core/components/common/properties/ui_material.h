/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_COMMON_PROPERTIES_UI_MATERIAL_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_COMMON_PROPERTIES_UI_MATERIAL_H

#include <atomic>
#include <memory>
#include <optional>

#include "ui/properties/color.h"
#include "ui/properties/ui_material.h"
#include "ui/properties/ui_material_structs.h"

#include "core/common/ace_application_info.h"
#include "core/components/common/properties/shadow.h"
#include "core/components_ng/property/border_property.h"

struct ArkUIMaterialFuncRegistry;
struct ArkUIMaterialFilterFuncRegistry;

namespace OHOS::Rosen {
class Filter;
class RSNGFilterBase;
class RSNGShaderBase;
}

namespace OHOS::Ace {

namespace NG {
class PipelineContext;
class FrameNode;
} // namespace OHOS::Ace::NG

enum class DistortionMode: int32_t {
    DISTORTION_AUTO = 0,
    DISTORTION_ENABLED = 1,
    DISTORTION_DISABLED = 2,
};

enum class EdgeLightMode: int32_t {
    EDGELIGHT_AUTO = 0,
    EDGELIGHT_ENABLED = 1,
    EDGELIGHT_DISABLED = 2,
};

// Convert DistortionMode / EdgeLightMode values to inspector-friendly strings.
inline std::string DistortionModeToString(DistortionMode mode)
{
    static const std::string modes[] = { "DistortionMode.AUTO", "DistortionMode.ENABLED",
        "DistortionMode.DISABLED" };
    auto index = static_cast<int32_t>(mode);
    if (index >= static_cast<int32_t>(DistortionMode::DISTORTION_AUTO) &&
        index <= static_cast<int32_t>(DistortionMode::DISTORTION_DISABLED)) {
        return modes[index];
    }
    return modes[static_cast<int32_t>(DistortionMode::DISTORTION_AUTO)];
}

inline std::string EdgeLightModeToString(EdgeLightMode mode)
{
    static const std::string modes[] = { "EdgeLightMode.AUTO", "EdgeLightMode.ENABLED",
        "EdgeLightMode.DISABLED" };
    auto index = static_cast<int32_t>(mode);
    if (index >= static_cast<int32_t>(EdgeLightMode::EDGELIGHT_AUTO) &&
        index <= static_cast<int32_t>(EdgeLightMode::EDGELIGHT_DISABLED)) {
        return modes[index];
    }
    return modes[static_cast<int32_t>(EdgeLightMode::EDGELIGHT_AUTO)];
}

// Convert VibrancyMode values to inspector-friendly strings.
std::string VibrancyModeToString(VibrancyMode mode);

struct UiMaterialParam {
    Shadow shadow;
    Color backgroundColor;
    NG::BorderWidthProperty borderWidth;
    NG::BorderColorProperty borderColor;
};

struct ImmersiveMaterialConfig {
    UiMaterialMapKey key {};

    /** ------------------ enum params ------------------ */
    MaterialColorBlendMode colorBlendMode = MaterialColorBlendMode::LINEAR_MIX;

    /** ------------------ bool params ------------------ */
    bool colorInvert = false;
    bool applyShadow = true;
    // the result of interactive after the calculation of component.
    bool interactive = false;
    // when needSplitOverlayShader is true, split material shader into base and overlay layers
    bool needSplitOverlayShader = false;

    std::optional<Color> materialColor = std::nullopt;
    float dipScale = 1.0f;
    // Store the lightEffectOptions (color and colorResObj). nullptr means no lightEffect.
    std::shared_ptr<LightEffectOptions> lightEffectOptions;

    // return true if same, return false if different.
    bool CompareLightEffectOptions(const ImmersiveMaterialConfig& other) const
    {
        return (lightEffectOptions == nullptr && other.lightEffectOptions == nullptr) ||
               (lightEffectOptions && other.lightEffectOptions && *lightEffectOptions == *other.lightEffectOptions);
    }

    /**
     * @notice When adding a new field to ImmersiveMaterialConfig:
     *         1. [MUST] Add it to operator== below
     *         2. [Optional] Add a TDD test case verifying != when only that field differs
     */
    bool operator==(const ImmersiveMaterialConfig& other) const
    {
        return key == other.key && materialColor == other.materialColor && colorInvert == other.colorInvert &&
               applyShadow == other.applyShadow && interactive == other.interactive &&
               NearEqual(dipScale, other.dipScale) && CompareLightEffectOptions(other) &&
               needSplitOverlayShader == other.needSplitOverlayShader && colorBlendMode == other.colorBlendMode;
    }

    bool HasLightEffect() const
    {
        return lightEffectOptions != nullptr;
    }
};

// store UiMaterial all information
struct UiMaterialInfo {
    RefPtr<UiMaterial> material;
    std::optional<ImmersiveMaterialConfig> immersiveConfig;
    std::optional<int32_t> transparencyCallbackId;
    std::function<void()> materialColorModeChangeCallback;
};

class ACE_FORCE_EXPORT MaterialUtils {
public:
    // get type of material to MaterialType enum, return MaterialType::NONE if invalid number,
    // return std::nullopt if material is nullptr.
    static bool IsImmersiveMaterialSupported(const UiMaterial* material);
    static std::optional<MaterialType> GetTypeFromMaterial(const UiMaterial* material);
    static ColorMode GetResourceColorMode(NG::PipelineContext* pipeline);
    static bool CallSetMaterial(NG::FrameNode* node, const UiMaterial* material);
    static int32_t CallGetMaterialId(const UiMaterial* material);
    static bool CheckMaterialValid(int32_t type);
    static std::optional<ImmersiveMaterialConfig> GetImmersiveMaterialConfig(
        const std::shared_ptr<ImmersiveOptions>& options, const RefPtr<NG::FrameNode>& node);
    static std::optional<ImmersiveMaterialConfig> GetImmersiveMaterialConfig(
        const std::shared_ptr<ImmersiveOptions>& options, float dipScale, ColorMode colorMode,
        const RefPtr<NG::FrameNode>& node = nullptr);
    static void LowerGearLevel(UiMaterialLevel& materialLevel, const RefPtr<NG::FrameNode>& node);
    // Get material config with component scale adjustment (for drag scenario)
    static std::optional<ImmersiveMaterialConfig> GetImmersiveMaterialConfigWithScale(
        const std::shared_ptr<ImmersiveOptions>& options, const RefPtr<NG::FrameNode>& node, float componentScale);
    static bool GetUiMaterialFilter(const ImmersiveMaterialConfig& params,
        std::shared_ptr<Rosen::RSNGFilterBase>& filter, const ExtraGlassParam* extraParam);
    static bool GetUiMaterialFilterEC(
        const ImmersiveMaterialConfig& params, std::shared_ptr<Rosen::RSNGFilterBase>& filter);
    static bool GetUiMaterialShaderECSub(const ImmersiveMaterialConfig& params,
        std::shared_ptr<Rosen::RSNGShaderBase>& shader, const ExtraGlassParam* extraParam);
    static bool GetUiMaterialECSubShaderOverlay(const ImmersiveMaterialConfig& params,
        std::shared_ptr<Rosen::RSNGShaderBase>& shader, const ExtraGlassParam* extraParam);
    static Shadow GetImmersiveShadow(float dipScale);
    static Shadow GetImmersiveEmptyShadow();
    static MaterialState GetConfiguredMaterialState();
    static MaterialType GetConfiguredMaterialType();
    static bool IsMaterialDisabled();
    static bool IsMaterialEnabled();
    static bool IsSystemApp();
    // Components whose SystemMaterial is unrestricted: not gated by the scope
    // (titleBar / bottom TabBar) or self-drawing-overlap rules, regardless of
    // system-app status. Identified by tag.
    static bool IsMaterialUnrestrictedComponent(const std::string& tag);
    static bool IsEmptyMaterial(const RefPtr<UiMaterial>& material);
    static RefPtr<UiMaterial> GetInitMaterial(const UiMaterialStyle style,
        const std::optional<bool>& interactive = std::nullopt,
        const std::optional<LightEffectOptions>& lightEffectOptions = std::nullopt);
    static bool IsEnableMaterialParam(const RefPtr<UiMaterial>& material);
    static const UiMaterial* PreProcessMaterial(const UiMaterial* material);
    static std::shared_ptr<Rosen::Filter> CreateRosenFilter(const ImmersiveMaterialConfig& params);
    static ColorMode GetNodeColorMode(const RefPtr<NG::FrameNode>& node);
    static std::optional<Color> GetColorByMode(
        const RefPtr<NG::FrameNode>& node, ColorMode colorMode, uint32_t resId);
    static void RegisterMaterialFunc(const ArkUIMaterialFuncRegistry* registry);
    static void RegisterMaterialFilterFunc(const ArkUIMaterialFilterFuncRegistry* registry);

private:
    static ColorMode GetFinalColorMode(
        const std::shared_ptr<ImmersiveOptions>& options, ColorMode nodeColorMode, bool finalInvertColor);
    static bool ValidColorInvert(const std::shared_ptr<ImmersiveOptions>& options, UiMaterialLevel systemLevel,
        UiMaterialTransparency systemTransparency);
    static MaterialState ParseMaterialState(const std::string& value);
    static MaterialType ParseMaterialType(const std::string& value);
    static std::atomic<const ArkUIMaterialFuncRegistry*> materialFuncRegistry_;
    static std::atomic<const ArkUIMaterialFilterFuncRegistry*> materialFilterFuncRegistry_;
};
} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_COMMON_PROPERTIES_UI_MATERIAL_H
