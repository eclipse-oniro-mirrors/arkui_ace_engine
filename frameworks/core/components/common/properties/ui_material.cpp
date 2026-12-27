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

#include "core/components/common/properties/ui_material.h"

#include "interfaces/inner_api/ace/utils.h"

#include "base/utils/resource_configuration.h"
#include "core/common/color_inverter.h"
#include "core/common/container.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/common/visual_effect/transparency_utils.h"
#include "core/components/common/properties/blur_style_option.h"
#include "core/components/theme/resource_adapter.h"
#include "core/components/theme/theme_constants.h"
#include "core/components_ng/render/ui_material_filter_creator.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/interfaces/arkoala/arkoala_api.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace {
std::atomic<const ArkUIMaterialFuncRegistry*> MaterialUtils::materialFuncRegistry_ { nullptr };
std::atomic<const ArkUIMaterialFilterFuncRegistry*> MaterialUtils::materialFilterFuncRegistry_ { nullptr };

namespace {
std::string ColorModeToString(ColorMode colorMode)
{
    switch (colorMode) {
        case ColorMode::LIGHT:
            return "LIGHT";
        case ColorMode::DARK:
            return "DARK";
        default:
            return "UNDEFINED";
    }
}

std::string MaterialTypeToString(int32_t type)
{
    static const std::string MaterialTypeStyles[] = { "MaterialType.NONE", "MaterialType.SEMI_TRANSPARENT",
        "MaterialType.IMMERSIVE" };
    if (type >= static_cast<int32_t>(MaterialType::NONE) &&
        type <= static_cast<int32_t>(MaterialType::IMMERSIVE)) {
        return MaterialTypeStyles[type];
    }
    return MaterialTypeStyles[0];
}

std::string ImmersiveStyleToString(UiMaterialStyle style)
{
    static const std::string ImmersiveStyleStrs[] = { "ULTRA_THIN", "THIN", "REGULAR", "THICK", "ULTRA_THICK",
        "ULTRA_THIN_EC", "THIN_EC", "REGULAR_EC", "THICK_EC", "ULTRA_THICK_EC",
        "ULTRA_THIN_EC_SUB", "THIN_EC_SUB", "REGULAR_EC_SUB", "THICK_EC_SUB", "ULTRA_THICK_EC_SUB" };
    auto index = static_cast<int32_t>(style);
    if (index >= 0 && index < static_cast<int32_t>(sizeof(ImmersiveStyleStrs) / sizeof(ImmersiveStyleStrs[0]))) {
        return ImmersiveStyleStrs[index];
    }
    return "UNKNOWN";
}

void AppendLightEffectInfo(std::string& result, const std::optional<LightEffectOptions>& lightEffectOptions)
{
    if (lightEffectOptions.has_value() && lightEffectOptions->color.has_value()) {
        result.append(", lightEffect: { color: ").append(lightEffectOptions->color->ColorToString()).append(" }");
    }
}

constexpr float IMMERSIVE_SHADOW_RADIUS = 26.0f;  // in vp
constexpr float IMMERSIVE_SHADOW_OFFSET_Y = 8.0f; // in vp
const Color IMMERSIVE_SHADOW_COLOR(0x14050505);

struct MaterialFilterStruct {
    std::shared_ptr<Rosen::RSNGFilterBase> filter;
};
struct MaterialFilterECStruct {
    std::shared_ptr<Rosen::RSNGFilterBase> filter;
};
struct MaterialShaderECSubStruct {
    std::shared_ptr<Rosen::RSNGShaderBase> shader;
};

ArkUIMaterialKeyParams ConvertToArkUIMaterialKeyParams(const ImmersiveMaterialConfig& config)
{
    const auto& key = config.key;
    return ArkUIMaterialKeyParams {
        .level = static_cast<int32_t>(key.level),
        .style = static_cast<int32_t>(key.style),
        .transparency = static_cast<int32_t>(key.transparency),
        .colorMode = static_cast<int32_t>(key.colorMode),
        .dipScale = config.dipScale,
    };
}

bool IsTransparencyThin(UiMaterialTransparency transparency)
{
    return transparency == UiMaterialTransparency::THIN || transparency == UiMaterialTransparency::GENTLE_THIN;
}

bool IsTintedGlassSupported(const RefPtr<NG::FrameNode>& node)
{
    if (!node) {
        return false;
    }
    const auto& tag = node->GetTag();
    return tag == V2::BUTTON_ETS_TAG || tag == V2::TOGGLE_ETS_TAG;
}
} // namespace

std::string VibrancyModeToString(VibrancyMode mode)
{
    static const std::string modes[] = { "VibrancyMode.DISABLED", "VibrancyMode.AUTO",
        "VibrancyMode.BRIGHTEN", "VibrancyMode.DARKEN" };
    auto index = static_cast<int32_t>(mode);
    if (index >= static_cast<int32_t>(VibrancyMode::DISABLED) &&
        index <= static_cast<int32_t>(VibrancyMode::DARKEN)) {
        return modes[index];
    }
    return modes[static_cast<int32_t>(VibrancyMode::DISABLED)];
}

std::optional<MaterialType> MaterialUtils::GetTypeFromMaterial(const UiMaterial* material)
{
    CHECK_NULL_RETURN(material, std::nullopt);
    auto type = material->GetType();
    if (MaterialUtils::CheckMaterialValid(type)) {
        return static_cast<MaterialType>(type);
    }
    return MaterialType::NONE;
}

bool MaterialUtils::IsImmersiveMaterialSupported(const UiMaterial* material)
{
    auto materialTypeOpt = GetTypeFromMaterial(material);
    auto materialType = materialTypeOpt.value_or(MaterialType::NONE);
    if (!SystemProperties::IsDeviceSystemMaterialSupported() && materialType == MaterialType::IMMERSIVE) {
        return false;
    }
    return true;
}

ColorMode MaterialUtils::GetResourceColorMode(NG::PipelineContext* pipeline)
{
    CHECK_NULL_RETURN(pipeline, ColorMode::LIGHT);
    auto themeManager = pipeline->GetThemeManager();
    CHECK_NULL_RETURN(themeManager, ColorMode::LIGHT);
    auto themeConstants = themeManager->GetThemeConstants();
    CHECK_NULL_RETURN(themeConstants, ColorMode::LIGHT);
    auto resourceAdapter = themeConstants->GetResourceAdapter();
    CHECK_NULL_RETURN(resourceAdapter, ColorMode::LIGHT);
    return resourceAdapter->GetResourceColorMode();
}
bool MaterialUtils::CallSetMaterial(NG::FrameNode* node, const UiMaterial* material)
{
    // Do NOT cache materialFuncRegistry_ in a static local variable. The backing so is not
    // preloaded, so registration may happen after the first call. materialFilterFuncRegistry_
    // is preloaded, so its functions can be safely cached via std::call_once.
    auto* registry = materialFuncRegistry_.load(std::memory_order_acquire);
    if (!registry || !registry->setMaterial) {
        return false;
    }
    return registry->setMaterial(node, material);
}
int32_t MaterialUtils::CallGetMaterialId(const UiMaterial* material)
{
    CHECK_NULL_RETURN(material, -1);
    auto* registry = materialFuncRegistry_.load(std::memory_order_acquire);
    if (!registry || !registry->getMaterialId) {
        return -1;
    }
    return registry->getMaterialId(material);
}

bool MaterialUtils::CheckMaterialValid(int32_t type)
{
    return type == static_cast<int32_t>(MaterialType::NONE) ||
           type == static_cast<int32_t>(MaterialType::SEMI_TRANSPARENT) ||
           type == static_cast<int32_t>(MaterialType::IMMERSIVE);
}

RefPtr<UiMaterial> UiMaterial::Copy() const
{
    auto result = AceType::MakeRefPtr<UiMaterial>();
    CopyTo(result);
    return result;
}

void UiMaterial::CopyTo(RefPtr<UiMaterial>& other) const
{
    other->SetType(type_);
    other->SetEmpty(isEmpty_);
    if (immersiveOptions_) {
        other->SetImmersiveOptions(*immersiveOptions_);
    }
}

void UiMaterial::SetImmersiveOptions(const ImmersiveOptions& options)
{
    if (!immersiveOptions_) {
        immersiveOptions_ = std::make_shared<ImmersiveOptions>(options);
        return;
    }
    *immersiveOptions_ = options;
}

const std::shared_ptr<ImmersiveOptions>& UiMaterial::GetImmersiveOptions() const
{
    return immersiveOptions_;
}

std::shared_ptr<ImmersiveOptions> UiMaterial::CopyImmersiveOptions() const
{
    CHECK_NULL_RETURN(immersiveOptions_, nullptr);
    return std::make_shared<ImmersiveOptions>(*immersiveOptions_);
}

bool UiMaterial::IsForceShadow() const
{
    if (immersiveOptions_) {
        return immersiveOptions_->applyShadow;
    }
    return false;
}

std::optional<bool> UiMaterial::IsInteractived() const
{
    if (immersiveOptions_) {
        return immersiveOptions_->interactive;
    }
    return false;
}

std::string UiMaterial::ToString() const
{
    std::string result;
    if (AceType::TypeId(this) != UiMaterial::TypeId()) {
        result.append("isUiMaterial: false");
    } else {
        result.append("systemMaterial type: ").append(MaterialTypeToString(type_));
        if (immersiveOptions_) {
            result.append(", immersive style: ")
                .append(ImmersiveStyleToString(immersiveOptions_->style))
                .append("(")
                .append(std::to_string(static_cast<int32_t>(immersiveOptions_->style)))
                .append(")");
            result.append(", materialColor: ")
                .append(immersiveOptions_->materialColor.has_value() ? immersiveOptions_->materialColor->ColorToString()
                                                                     : "#00000000");
            result.append(", colorInvert: ").append(immersiveOptions_->colorInvert ? "true" : "false");
            result.append(", applyShadow: ").append(immersiveOptions_->applyShadow ? "true" : "false");
            if (immersiveOptions_->interactive.has_value()) {
                result.append(", interactive: ").append(immersiveOptions_->interactive.value() ? "true" : "false");
            }
            if (immersiveOptions_->colorMode != ColorMode::COLOR_MODE_UNDEFINED) {
                result.append(", colorMode: ").append(ColorModeToString(immersiveOptions_->colorMode));
            }
            if (immersiveOptions_->userColorMode != ThemeColorMode::SYSTEM) {
                result.append(", userColorMode: ")
                    .append(immersiveOptions_->userColorMode == ThemeColorMode::DARK ? "DARK" : "LIGHT");
            }
            AppendLightEffectInfo(result, immersiveOptions_->lightEffectOptions);
        }
    }
    return result;
}

std::size_t UiMaterialMapKeyHasher::operator()(const UiMaterialMapKey& key) const
{
    static constexpr int levelDigit = 8;
    static constexpr int levelShiftDigit = 0;
    static constexpr int styleDigit = 16;
    static constexpr int styleShiftDigit = levelShiftDigit + levelDigit; // 8
    static constexpr int colorModeDigit = 4;
    static constexpr int colorModeShiftDigit = styleShiftDigit + styleDigit; // 24
    return (GetOpValue(static_cast<size_t>(key.level), levelDigit, levelShiftDigit) |
            GetOpValue(static_cast<size_t>(key.style), styleDigit, styleShiftDigit) |
            GetOpValue(static_cast<size_t>(key.colorMode), colorModeDigit, colorModeShiftDigit));
}

std::optional<ImmersiveMaterialConfig> MaterialUtils::GetImmersiveMaterialConfig(
    const std::shared_ptr<ImmersiveOptions>& options, const RefPtr<NG::FrameNode>& node)
{
    if (!options || !node) {
        return std::nullopt;
    }
    auto pipeline = node->GetContextWithCheck();
    CHECK_NULL_RETURN(pipeline, std::nullopt);
    auto colorMode = GetNodeColorMode(node);
    return GetImmersiveMaterialConfig(options, pipeline->GetDipScale(), colorMode, node);
}

void MaterialUtils::LowerGearLevel(UiMaterialLevel& materialLevel, const RefPtr<NG::FrameNode>& node)
{
    CHECK_NULL_VOID(node);
    if (materialLevel == UiMaterialLevel::GENTLE && node->GetTag() == V2::SHEET_PAGE_TAG) {
        materialLevel = UiMaterialLevel::SMOOTH;
    }
}

std::optional<ImmersiveMaterialConfig> MaterialUtils::GetImmersiveMaterialConfig(
    const std::shared_ptr<ImmersiveOptions>& options, float dipScale, ColorMode colorMode,
    const RefPtr<NG::FrameNode>& node)
{
    if (!options) {
        return std::nullopt;
    }
    if (colorMode == ColorMode::COLOR_MODE_UNDEFINED) {
        colorMode = ColorMode::LIGHT;
    }
    auto materialLevel = SystemProperties::GetUiMaterialLevel();
    LowerGearLevel(materialLevel, node);
    ImmersiveMaterialConfig result {
        .applyShadow = options->applyShadow,
        .interactive = options->interactive.value_or(false),
        .needSplitOverlayShader = options->needSplitOverlayShader,
        .dipScale = dipScale,
    };
    if (materialLevel == UiMaterialLevel::SMOOTH) {
        result.key = UiMaterialMapKey {
            .level = UiMaterialLevel::SMOOTH,
            .colorMode = GetFinalColorMode(options, colorMode, false),
        };
        result.materialColor = options->materialColor;
        Color materialColor;
        if (ResourceParseUtilsBase::ParseResColorWithColorMode(
                options->colorResObj, materialColor, result.key.colorMode)) {
            result.materialColor = materialColor;
        }
        return result;
    }
    if (options->HasLightEffect()) {
        result.lightEffectOptions = std::make_shared<LightEffectOptions>(options->lightEffectOptions.value());
    }
    int32_t transparency = TransparencyUtils::GetTransparencyLevel(static_cast<int32_t>(materialLevel));
    bool finalInvertColor = ValidColorInvert(options, materialLevel, static_cast<UiMaterialTransparency>(transparency));
    result.colorInvert = finalInvertColor;
    result.materialColor = options->materialColor;
    result.key = UiMaterialMapKey {
        .level = materialLevel,
        .style = options->style,
        .transparency = static_cast<UiMaterialTransparency>(transparency),
        .colorMode = GetFinalColorMode(options, colorMode, finalInvertColor),
    };
    Color materialColor;
    if (ResourceParseUtilsBase::ParseResColorWithColorMode(options->colorResObj, materialColor, result.key.colorMode)) {
        result.materialColor = materialColor;
    }
    result.colorBlendMode =
        (options->colorBlendMode == MaterialColorBlendMode::TINTED_GLASS && IsTintedGlassSupported(node) &&
            result.materialColor.has_value() && result.materialColor->GetAlpha() > 0)
            ? MaterialColorBlendMode::TINTED_GLASS
            : MaterialColorBlendMode::LINEAR_MIX;
    return result;
}

ColorMode MaterialUtils::GetNodeColorMode(const RefPtr<NG::FrameNode>& node)
{
    ColorMode colorMode = node->GetLocalColorMode();
    if (colorMode == ColorMode::COLOR_MODE_UNDEFINED) {
        auto pipeline = node->GetContextWithCheck();
        CHECK_NULL_RETURN(pipeline, ColorMode::LIGHT);
        colorMode = MaterialUtils::GetResourceColorMode(pipeline);
    }
    return colorMode;
}

std::optional<Color> MaterialUtils::GetColorByMode(
    const RefPtr<NG::FrameNode>& node, ColorMode colorMode, uint32_t resId)
{
    CHECK_NULL_RETURN(node, std::nullopt);
    auto instanceId = node->GetInstanceId();
    if (instanceId == INSTANCE_ID_UNDEFINED) {
        instanceId = Container::CurrentIdSafelyWithCheck();
    }
    auto container = Container::GetContainer(instanceId);
    CHECK_NULL_RETURN(container, std::nullopt);
    auto resourceObject = AceType::MakeRefPtr<ResourceObject>(
        container->GetBundleName(), container->GetModuleName(), instanceId);
    auto adapterInCache = ResourceManager::GetInstance().GetOrCreateResourceAdapter(resourceObject);
    CHECK_NULL_RETURN(adapterInCache, std::nullopt);
    ResourceConfiguration resConfig;
    resConfig.SetColorMode(colorMode);
    ConfigurationChange configChange { .colorModeUpdate = true };
    auto resourceAdapter = adapterInCache->GetOverrideResourceAdapter(resConfig, configChange);
    CHECK_NULL_RETURN(resourceAdapter, std::nullopt);
    auto color = resourceAdapter->GetColor(resId);
    return color;
}

std::optional<ImmersiveMaterialConfig> MaterialUtils::GetImmersiveMaterialConfigWithScale(
    const std::shared_ptr<ImmersiveOptions>& options, const RefPtr<NG::FrameNode>& node, float componentScale)
{
    if (!options || !node) {
        return std::nullopt;
    }
    auto pipeline = node->GetContextWithCheck();
    CHECK_NULL_RETURN(pipeline, std::nullopt);
    auto colorMode = GetNodeColorMode(node);

    // Get base dipScale and adjust by component scale
    float baseDipScale = pipeline->GetDipScale();
    // Ensure componentScale is valid
    if (componentScale <= 0.0f || NearZero(componentScale)) {
        componentScale = 1.0f;
    }
    // When component is scaled (componentScale != 1.0), the graphic side applies transform matrix
    // to material effects, causing blur radius to be compressed/stretched.
    // To compensate: we divide dipScale by componentScale (inverse scaling).
    // Example: scale=0.5 means 2x larger dipScale to compensate for 0.5x compression.
    float adjustedDipScale = baseDipScale / componentScale;

    return GetImmersiveMaterialConfig(options, adjustedDipScale, colorMode, node);
}

ColorMode MaterialUtils::GetFinalColorMode(
    const std::shared_ptr<ImmersiveOptions>& options, ColorMode nodeColorMode, bool finalInvertColor)
{
    if (!options) {
        return nodeColorMode;
    }
    if (options->userColorMode != ThemeColorMode::SYSTEM) {
        return options->userColorMode == ThemeColorMode::DARK ? ColorMode::DARK : ColorMode::LIGHT;
    }
    if (finalInvertColor) {
        return ColorMode::LIGHT;
    }
    if (options->colorMode != ColorMode::COLOR_MODE_UNDEFINED) {
        return options->colorMode;
    }
    return nodeColorMode;
}

bool MaterialUtils::ValidColorInvert(const std::shared_ptr<ImmersiveOptions>& options, UiMaterialLevel systemLevel,
    UiMaterialTransparency systemTransparency)
{
    if (!options || !options->colorInvert) {
        return false;
    }
    if (options->userColorMode != ThemeColorMode::SYSTEM) {
        return false;
    }
    if (systemLevel == UiMaterialLevel::SMOOTH) {
        return false;
    }
    static ArkUIGetEnableColorInvertFunc enableFunc = nullptr;
    static std::once_flag onceFlag;
    std::call_once(onceFlag, []() {
        auto* registry = materialFilterFuncRegistry_.load(std::memory_order_acquire);
        if (registry && registry->getEnableColorInvert) {
            enableFunc = registry->getEnableColorInvert;
        }
    });
    if (enableFunc) {
        return enableFunc(static_cast<int32_t>(options->style), static_cast<int32_t>(systemTransparency)) != 0;
    }
    bool status =
        (options->style == UiMaterialStyle::ULTRA_THIN || options->style == UiMaterialStyle::THIN ||
            options->style == UiMaterialStyle::ULTRA_THIN_EC || options->style == UiMaterialStyle::THIN_EC ||
            options->style == UiMaterialStyle::ULTRA_THIN_EC_SUB || options->style == UiMaterialStyle::THIN_EC_SUB);
    if (status && IsTransparencyThin(systemTransparency)) {
        return true;
    }
    return false;
}

bool MaterialUtils::GetUiMaterialFilter(const ImmersiveMaterialConfig& params,
    std::shared_ptr<Rosen::RSNGFilterBase>& filter, const ExtraGlassParam* extraParam)
{
#ifndef ACE_ENGINE_IMMERSIVE_MATERIAL_CUSTOMIZED
    // do not need judge level when customized
    if (params.key.level != UiMaterialLevel::EXQUISITE) {
        return false;
    }
#endif
    static ArkUICreateMaterialFilterFunc createFunc = nullptr;
    static ArkUIReleaseMaterialFilterFunc releaseFunc = nullptr;
    static std::once_flag onceFlag;
    std::call_once(onceFlag, []() {
        auto* registry = materialFilterFuncRegistry_.load(std::memory_order_acquire);
        if (registry) {
            createFunc = registry->createUiMaterialFilter;
            releaseFunc = registry->releaseUiMaterialFilter;
        } else {
            TAG_LOGW(AceLogTag::ACE_VISUAL_EFFECT, "no external CreateUiMaterialFilter func");
        }
    });
    if (createFunc && releaseFunc) {
        auto arkParam = ConvertToArkUIMaterialKeyParams(params);
        auto filterStructVoid = createFunc(&arkParam, extraParam);
        auto filterStruct = reinterpret_cast<MaterialFilterStruct*>(filterStructVoid);
        if (!filterStruct) {
            TAG_LOGW(AceLogTag::ACE_VISUAL_EFFECT, "not find param, (%{public}d, %{public}d, %{public}d)",
                arkParam.style, arkParam.transparency, arkParam.colorMode);
            return true;
        }
        filter = filterStruct->filter;
        releaseFunc(filterStructVoid);
        return true;
    }
    return false;
}

bool MaterialUtils::GetUiMaterialFilterEC(
    const ImmersiveMaterialConfig& params, std::shared_ptr<Rosen::RSNGFilterBase>& filter)
{
#ifndef ACE_ENGINE_IMMERSIVE_MATERIAL_CUSTOMIZED
    // do not need judge level when customized
    if (params.key.level != UiMaterialLevel::EXQUISITE) {
        return false;
    }
#endif
    static ArkUICreateMaterialFilterECFunc createFunc = nullptr;
    static ArkUIReleaseMaterialFilterFunc releaseFunc = nullptr;
    static std::once_flag onceFlag;
    std::call_once(onceFlag, []() {
        auto* registry = materialFilterFuncRegistry_.load(std::memory_order_acquire);
        if (registry) {
            createFunc = registry->createUiMaterialFilterEC;
            releaseFunc = registry->releaseUiMaterialFilterEC;
        }
    });
    if (createFunc && releaseFunc) {
        auto arkParam = ConvertToArkUIMaterialKeyParams(params);
        auto filterStructVoid = createFunc(&arkParam);
        auto filterStruct = reinterpret_cast<MaterialFilterECStruct*>(filterStructVoid);
        if (!filterStruct) {
            TAG_LOGW(AceLogTag::ACE_VISUAL_EFFECT, "not find param, (%{public}d, %{public}d, %{public}d)",
                arkParam.style, arkParam.transparency, arkParam.colorMode);
            return true;
        }
        filter = filterStruct->filter;
        releaseFunc(filterStructVoid);
        return true;
    }
    return false;
}

bool MaterialUtils::GetUiMaterialShaderECSub(const ImmersiveMaterialConfig& params,
    std::shared_ptr<Rosen::RSNGShaderBase>& shader, const ExtraGlassParam* extraParam)
{
#ifndef ACE_ENGINE_IMMERSIVE_MATERIAL_CUSTOMIZED
    // do not need judge level when customized
    if (params.key.level != UiMaterialLevel::EXQUISITE) {
        return false;
    }
#endif
    static ArkUICreateMaterialFilterWithSplitFunc createFunc = nullptr;
    static ArkUIReleaseMaterialFilterFunc releaseFunc = nullptr;
    static std::once_flag onceFlag;
    std::call_once(onceFlag, []() {
        auto* registry = materialFilterFuncRegistry_.load(std::memory_order_acquire);
        if (registry) {
            createFunc = registry->createUiMaterialShaderECSub;
            releaseFunc = registry->releaseUiMaterialShaderECSub;
        }
    });
    if (createFunc && releaseFunc) {
        auto arkParam = ConvertToArkUIMaterialKeyParams(params);
        auto shaderStructVoid = createFunc(&arkParam, params.needSplitOverlayShader, extraParam);
        auto shaderStruct = reinterpret_cast<MaterialShaderECSubStruct*>(shaderStructVoid);
        if (!shaderStruct) {
            TAG_LOGW(AceLogTag::ACE_VISUAL_EFFECT, "not find param, (%{public}d, %{public}d, %{public}d)",
                arkParam.style, arkParam.transparency, arkParam.colorMode);
            return true;
        }
        shader = shaderStruct->shader;
        releaseFunc(shaderStructVoid);
        return true;
    }
    return false;
}

bool MaterialUtils::GetUiMaterialECSubShaderOverlay(const ImmersiveMaterialConfig& params,
    std::shared_ptr<Rosen::RSNGShaderBase>& shader, const ExtraGlassParam* extraParam)
{
#ifndef ACE_ENGINE_IMMERSIVE_MATERIAL_CUSTOMIZED
    // do not need judge level when customized
    if (params.key.level != UiMaterialLevel::EXQUISITE) {
        return false;
    }
#endif
    static ArkUICreateMaterialFilterFunc createFunc = nullptr;
    static ArkUIReleaseMaterialFilterFunc releaseFunc = nullptr;
    static std::once_flag onceFlag;
    std::call_once(onceFlag, []() {
        auto* registry = materialFilterFuncRegistry_.load(std::memory_order_acquire);
        if (registry) {
            createFunc = registry->createUiMaterialShaderECSubOverlay;
            releaseFunc = registry->releaseUiMaterialShaderECSubOverlay;
        }
    });
    if (createFunc && releaseFunc) {
        auto arkParam = ConvertToArkUIMaterialKeyParams(params);
        auto overlayShaderStructVoid = createFunc(&arkParam, extraParam);
        auto overlayShaderStruct = reinterpret_cast<MaterialShaderECSubStruct*>(overlayShaderStructVoid);
        if (!overlayShaderStruct) {
            TAG_LOGW(AceLogTag::ACE_VISUAL_EFFECT, "not find param, (%{public}d, %{public}d, %{public}d)",
                arkParam.style, arkParam.transparency, arkParam.colorMode);
            return true;
        }
        shader = overlayShaderStruct->shader;
        releaseFunc(overlayShaderStructVoid);
        return true;
    }
    return false;
}

Shadow MaterialUtils::GetImmersiveShadow(float dipScale)
{
    Shadow shadow;
    shadow.SetBlurRadius(IMMERSIVE_SHADOW_RADIUS * dipScale);
    shadow.SetColor(IMMERSIVE_SHADOW_COLOR);
    shadow.SetOffsetY(IMMERSIVE_SHADOW_OFFSET_Y * dipScale);
    return shadow;
}

Shadow MaterialUtils::GetImmersiveEmptyShadow()
{
    Shadow shadow;
    shadow.SetBlurRadius(-1.0f);
    shadow.SetColor(Color::TRANSPARENT);
    return shadow;
}

MaterialState MaterialUtils::ParseMaterialState(const std::string& value)
{
    if (value == "enable") {
        return MaterialState::ENABLE;
    } else if (value == "disable") {
        return MaterialState::DISABLE;
    }
    return MaterialState::DEFAULT;
}

MaterialType MaterialUtils::ParseMaterialType(const std::string& value)
{
    return MaterialType::IMMERSIVE; // IMMERSIVE
}

MaterialState MaterialUtils::GetConfiguredMaterialState()
{
    const auto& rawState = AceApplicationInfo::GetInstance().GetUIMaterialState();
    return ParseMaterialState(rawState);
}

MaterialType MaterialUtils::GetConfiguredMaterialType()
{
    const auto& rawType = AceApplicationInfo::GetInstance().GetUIMaterialType();
    return ParseMaterialType(rawType);
}

bool MaterialUtils::IsMaterialDisabled()
{
    return GetConfiguredMaterialState() == MaterialState::DISABLE;
}

bool MaterialUtils::IsMaterialEnabled()
{
    return GetConfiguredMaterialState() == MaterialState::ENABLE;
}

bool MaterialUtils::IsSystemApp()
{
    return AceApplicationInfo::GetInstance().IsSystemApp();
}

bool MaterialUtils::IsMaterialUnrestrictedComponent(const std::string& tag)
{
    // Slider / Toggle keep material effective everywhere: not gated by scope
    // (titleBar / bottom TabBar) or self-drawing overlap, regardless of system-app.
    return tag == V2::SLIDER_ETS_TAG || tag == V2::TOGGLE_ETS_TAG || tag == V2::SELECT_ETS_TAG;
}

bool MaterialUtils::IsEmptyMaterial(const RefPtr<UiMaterial>& material)
{
    CHECK_NULL_RETURN(material, false);
    return material->IsEmpty();
}

RefPtr<UiMaterial> MaterialUtils::GetInitMaterial(const UiMaterialStyle style, const std::optional<bool>& interactive,
    const std::optional<LightEffectOptions>& lightEffectOptions)
{
    auto material = AceType::MakeRefPtr<UiMaterial>();
    material->SetType(static_cast<int32_t>(MaterialType::IMMERSIVE));
    ImmersiveOptions options {};
    options.style = style;
    options.interactive = interactive;
    options.lightEffectOptions = lightEffectOptions;
    material->SetImmersiveOptions(options);
    return material;
}

bool MaterialUtils::IsEnableMaterialParam(const RefPtr<UiMaterial>& material)
{
    if (MaterialUtils::IsMaterialDisabled()) {
        return false;
    }
    auto nativeMaterial = MaterialUtils::PreProcessMaterial(AceType::RawPtr(material));
    CHECK_NULL_RETURN(nativeMaterial, false);
    return true;
}

const UiMaterial* MaterialUtils::PreProcessMaterial(const UiMaterial* material)
{
    CHECK_NULL_RETURN(material, nullptr);
    if (material->IsEmpty() || !MaterialUtils::CheckMaterialValid(material->GetType())) {
        return nullptr;
    }
    return material;
}

MaterialState UiMaterial::GetConfiguredMaterialState()
{
    return MaterialUtils::GetConfiguredMaterialState();
}

bool UiMaterial::IsMaterialDisabled()
{
    return MaterialUtils::IsMaterialDisabled();
}

bool UiMaterial::IsMaterialEnabled()
{
    return MaterialUtils::IsMaterialEnabled();
}

RefPtr<UiMaterial> UiMaterial::CreateEmpty()
{
    auto material = AceType::MakeRefPtr<UiMaterial>();
    material->SetEmpty(true);
    return material;
}

std::shared_ptr<Rosen::Filter> MaterialUtils::CreateRosenFilter(const ImmersiveMaterialConfig& params)
{
    return NG::UiMaterialFilterCreator::CreateRosenFilter(params);
}

void MaterialUtils::RegisterMaterialFunc(const ArkUIMaterialFuncRegistry* registry)
{
    if (registry == nullptr) {
        return;
    }
    const ArkUIMaterialFuncRegistry* expected = nullptr;
    if (materialFuncRegistry_.compare_exchange_strong(expected, registry, std::memory_order_release)) {
        TAG_LOGI(AceLogTag::ACE_VISUAL_EFFECT, "RegisterMaterialFunc success");
    }
}

void MaterialUtils::RegisterMaterialFilterFunc(const ArkUIMaterialFilterFuncRegistry* registry)
{
    if (registry == nullptr) {
        return;
    }
    const ArkUIMaterialFilterFuncRegistry* expected = nullptr;
    materialFilterFuncRegistry_.compare_exchange_strong(expected, registry, std::memory_order_release);
}
} // namespace OHOS::Ace
