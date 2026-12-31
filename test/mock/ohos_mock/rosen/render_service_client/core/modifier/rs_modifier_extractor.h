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

#ifndef FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_RS_MODIFIER_EXTRACTOR_H
#define FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_RS_MODIFIER_EXTRACTOR_H
#include "common/rs_mock_enums.h"
#include "common/rs_vector.h"
#include "render_service_client/core/ui/rs_render_context_types.h"
namespace OHOS::Rosen {
class RectF;
class RSPath;
class RSModifierExtractor {
public:
    std::shared_ptr<RSNGFilterBase> GetBackgroundNGFilter() const { return backgroundNGFilter_; }
    void SetBackgroundNGFilter(std::shared_ptr<RSNGFilterBase> value) { backgroundNGFilter_ = value; }
    std::shared_ptr<RSNGFilterBase> backgroundNGFilter_ {};
    std::shared_ptr<RSNGFilterBase> GetForegroundNGFilter() const { return foregroundNGFilter_; }
    void SetForegroundNGFilter(std::shared_ptr<RSNGFilterBase> value) { foregroundNGFilter_ = value; }
    std::shared_ptr<RSNGFilterBase> foregroundNGFilter_ {};
    std::shared_ptr<RSNGFilterBase> GetMaterialNGFilter() const { return materialNGFilter_; }
    void SetMaterialNGFilter(std::shared_ptr<RSNGFilterBase> value) { materialNGFilter_ = value; }
    std::shared_ptr<RSNGFilterBase> materialNGFilter_ {};
    std::shared_ptr<RSNGShaderBase> GetMaterialShader() const { return materialShader_; }
    void SetMaterialShader(std::shared_ptr<RSNGShaderBase> value) { materialShader_ = value; }
    std::shared_ptr<RSNGShaderBase> materialShader_ {};
    std::shared_ptr<RSNGShaderBase> GetOverlayNGShader() const { return overlayNGShader_; }
    void SetOverlayNGShader(std::shared_ptr<RSNGShaderBase> value) { overlayNGShader_ = value; }
    std::shared_ptr<RSNGShaderBase> overlayNGShader_ {};
    std::shared_ptr<RSShader> GetBackgroundShader() const { return backgroundShader_; }
    void SetBackgroundShader(std::shared_ptr<RSShader> value) { backgroundShader_ = value; }
    std::shared_ptr<RSShader> backgroundShader_ {};
    const Filter* GetUIBackgroundFilter() const { return uIBackgroundFilter_; }
    void SetUIBackgroundFilter(const Filter* value) { uIBackgroundFilter_ = value; }
    const Filter* uIBackgroundFilter_ {};
    const Filter* GetUIForegroundFilter() const { return uIForegroundFilter_; }
    void SetUIForegroundFilter(const Filter* value) { uIForegroundFilter_ = value; }
    const Filter* uIForegroundFilter_ {};
    const Filter* GetUICompositingFilter() const { return uICompositingFilter_; }
    void SetUICompositingFilter(const Filter* value) { uICompositingFilter_ = value; }
    const Filter* uICompositingFilter_ {};
    const Filter* GetUIMaterialFilter() const { return uIMaterialFilter_; }
    void SetUIMaterialFilter(const Filter* value) { uIMaterialFilter_ = value; }
    const Filter* uIMaterialFilter_ {};
    int GetShadowClipType() const { return shadowClipType_; }
    void SetShadowClipType(int value) { shadowClipType_ = value; }
    int shadowClipType_ {};
    bool GetUseEffect() const { return useEffect_; }
    void SetUseEffect(bool value) { useEffect_ = value; }
    bool useEffect_ {};
    UseEffectType GetUseEffectType() const { return useEffectType_; }
    void SetUseEffectType(UseEffectType value) { useEffectType_ = value; }
    UseEffectType useEffectType_ {};
    std::optional<Vector2f> GetSandBox() const { return sandBox_; }
    void SetSandBox(std::optional<Vector2f> value) { sandBox_ = value; }
    std::optional<Vector2f> sandBox_ {};

    float GetBrightness() const { return brightness_; }
    void SetBrightness(const float& value) { brightness_ = value; }
    float brightness_ {};
    float GetGrayScale() const { return grayScale_; }
    void SetGrayScale(const float& value) { grayScale_ = value; }
    float grayScale_ {};
    float GetContrast() const { return contrast_; }
    void SetContrast(const float& value) { contrast_ = value; }
    float contrast_ {};
    float GetSaturate() const { return saturate_; }
    void SetSaturate(const float& value) { saturate_ = value; }
    float saturate_ {};
    float GetSepia() const { return sepia_; }
    void SetSepia(const float& value) { sepia_ = value; }
    float sepia_ {};
    float GetInvert() const { return invert_; }
    void SetInvert(const float& value) { invert_ = value; }
    float invert_ {};
    float GetHueRotate() const { return hueRotate_; }
    void SetHueRotate(const float& value) { hueRotate_ = value; }
    float hueRotate_ {};
    float GetDynamicDimDegree() const { return dynamicDimDegree_; }
    void SetDynamicDimDegree(const float& value) { dynamicDimDegree_ = value; }
    float dynamicDimDegree_ {};
    float GetDynamicLightUpRate() const { return dynamicLightUpRate_; }
    void SetDynamicLightUpRate(const float& value) { dynamicLightUpRate_ = value; }
    float dynamicLightUpRate_ {};
    float GetDynamicLightUpDegree() const { return dynamicLightUpDegree_; }
    void SetDynamicLightUpDegree(const float& value) { dynamicLightUpDegree_ = value; }
    float dynamicLightUpDegree_ {};
    uint32_t GetColorBlend() const { return colorBlend_; }
    void SetColorBlend(const uint32_t& value) { colorBlend_ = value; }
    uint32_t colorBlend_ {};
    uint32_t GetEnvForegroundColor() const { return envForegroundColor_; }
    void SetEnvForegroundColor(const uint32_t& value) { envForegroundColor_ = value; }
    uint32_t envForegroundColor_ {};
    ForegroundColorStrategyType GetEnvForegroundColorStrategy() const { return envForegroundColorStrategy_; }
    void SetEnvForegroundColorStrategy(const ForegroundColorStrategyType& value) { envForegroundColorStrategy_ = value; }
    ForegroundColorStrategyType envForegroundColorStrategy_ {};
    Vector4f GetBorderDashGap() const { return borderDashGap_; }
    void SetBorderDashGap(const Vector4f& value) { borderDashGap_ = value; }
    Vector4f borderDashGap_ {};
    Vector4f GetOuterBorderRadius() const { return outerBorderRadius_; }
    void SetOuterBorderRadius(const Vector4f& value) { outerBorderRadius_ = value; }
    Vector4f outerBorderRadius_ {};
    Vector4f GetOuterBorderWidth() const { return outerBorderWidth_; }
    void SetOuterBorderWidth(const Vector4f& value) { outerBorderWidth_ = value; }
    Vector4f outerBorderWidth_ {};
    Vector4<RSColor> GetOuterBorderColor() const { return outerBorderColor_; }
    void SetOuterBorderColor(const Vector4<RSColor>& value) { outerBorderColor_ = value; }
    Vector4<RSColor> outerBorderColor_ {};
    Vector4<BorderStyle> GetOuterBorderStyle() const { return outerBorderStyle_; }
    void SetOuterBorderStyle(const Vector4<BorderStyle>& value) { outerBorderStyle_ = value; }
    Vector4<BorderStyle> outerBorderStyle_ {};
    Vector4f GetPixelStretch() const { return pixelStretch_; }
    void SetPixelStretch(const Vector4f& value) { pixelStretch_ = value; }
    Vector4f pixelStretch_ {};
    Vector4f GetPixelStretchPercent() const { return pixelStretchPercent_; }
    void SetPixelStretchPercent(const Vector4f& value) { pixelStretchPercent_ = value; }
    Vector4f pixelStretchPercent_ {};
    Vector4f GetAiInvert() const { return aiInvert_; }
    void SetAiInvert(const Vector4f& value) { aiInvert_ = value; }
    Vector4f aiInvert_ {};
    std::shared_ptr<RSPath> GetClipBounds() const { return clipBounds_; }
    void SetClipBounds(const std::shared_ptr<RSPath>& value) { clipBounds_ = value; }
    std::shared_ptr<RSPath> clipBounds_ {};

    std::shared_ptr<RectF> GetDrawRegion() const { return drawRegion_; }
    void SetDrawRegion(const std::shared_ptr<RectF>& value) { drawRegion_ = value; }
    std::shared_ptr<RectF> drawRegion_;
    const std::shared_ptr<RSFilter>& GetForegroundFilter() const { return foregroundFilter_; }
    void SetForegroundFilter(const std::shared_ptr<RSFilter>& value) { foregroundFilter_ = value; }
    const std::shared_ptr<RSFilter>& GetBackgroundFilter() const { return backgroundFilter_; }
    void SetBackgroundFilter(const std::shared_ptr<RSFilter>& value) { backgroundFilter_ = value; }
    const std::optional<Vector2f>& GetGreyCoef() const { return greyCoef_; }
    void SetGreyCoef(const Vector2f& value) { greyCoef_ = value; }
    std::shared_ptr<RSFilter> foregroundFilter_;
    std::shared_ptr<RSFilter> backgroundFilter_;
    std::optional<Vector2f> greyCoef_;
    float GetPositionZ() const { return allTransformPropertyValues_.positionZ; }
    void SetPositionZ(float value) { allTransformPropertyValues_.positionZ = value; }
    bool GetAlphaOffscreen() const { return alphaOffscreen_; }
    void SetAlphaOffscreen(const bool& value) { alphaOffscreen_ = value; }
    bool alphaOffscreen_ {};
    Vector4f GetBorderWidth() const { return borderWidth_; }
    void SetBorderWidth(const Vector4f& value) { borderWidth_ = value; }
    Vector4f borderWidth_ {};
    Vector4<unsigned int> GetBorderStyle() const { return borderStyle_; }
    void SetBorderStyle(const Vector4<unsigned int>& value) { borderStyle_ = value; }
    Vector4<unsigned int> borderStyle_ {};
    Vector4f GetBorderDashWidth() const { return borderDashWidth_; }
    void SetBorderDashWidth(const Vector4f& value) { borderDashWidth_ = value; }
    Vector4f borderDashWidth_ {};
    bool GetClipToFrame() const { return clipToFrame_; }
    void SetClipToFrame(const bool& value) { clipToFrame_ = value; }
    bool clipToFrame_ {};

    TransformPropertyValues GetAllTransformPropertyValues() const
    {
        return allTransformPropertyValues_;
    }
    float GetAlpha() const
    {
        return alpha_;
    }
    void SetAlpha(const float& value)
    {
        alpha_ = value;
    }
    bool GetAlwaysSnapshot() const
    {
        return alwaysSnapshot_;
    }
    void SetAlwaysSnapshot(const bool& value)
    {
        alwaysSnapshot_ = value;
    }
    Vector2f GetAttractionDstPointValue() const
    {
        return attractionDstPointValue_;
    }
    void SetAttractionDstPointValue(const Vector2f& value)
    {
        attractionDstPointValue_ = value;
    }
    float GetAttractionFractionValue() const
    {
        return attractionFractionValue_;
    }
    void SetAttractionFractionValue(const float& value)
    {
        attractionFractionValue_ = value;
    }
    Color GetBackgroundColor() const
    {
        return backgroundColor_;
    }
    void SetBackgroundColor(const Color& value)
    {
        backgroundColor_ = value;
    }
    float GetBgImageHeight() const
    {
        return bgImageHeight_;
    }
    void SetBgImageHeight(const float& value)
    {
        bgImageHeight_ = value;
    }
    float GetBgImagePositionX() const
    {
        return bgImagePositionX_;
    }
    void SetBgImagePositionX(const float& value)
    {
        bgImagePositionX_ = value;
    }
    float GetBgImagePositionY() const
    {
        return bgImagePositionY_;
    }
    void SetBgImagePositionY(const float& value)
    {
        bgImagePositionY_ = value;
    }
    float GetBgImageWidth() const
    {
        return bgImageWidth_;
    }
    void SetBgImageWidth(const float& value)
    {
        bgImageWidth_ = value;
    }
    float GetBloom() const
    {
        return bloom_;
    }
    void SetBloom(const float& value)
    {
        bloom_ = value;
    }
    Vector4<Color> GetBorderColor() const
    {
        return borderColor_;
    }
    void SetBorderColor(const Vector4<Color>& value)
    {
        borderColor_ = value;
    }
    Vector4f GetBounds() const
    {
        return bounds_;
    }
    void SetBounds(const Vector4f& value)
    {
        bounds_ = value;
    }
    float GetCameraDistance() const
    {
        return cameraDistance_;
    }
    void SetCameraDistance(const float& value)
    {
        cameraDistance_ = value;
        allTransformPropertyValues_.cameraDistance = value;
    }
    bool GetClipToBounds() const
    {
        return clipToBounds_;
    }
    void SetClipToBounds(const bool& value)
    {
        clipToBounds_ = value;
    }
    int GetColorBlendApplyType() const
    {
        return colorBlendApplyType_;
    }
    void SetColorBlendApplyType(const int& value)
    {
        colorBlendApplyType_ = value;
    }
    int GetColorBlendMode() const
    {
        return colorBlendMode_;
    }
    void SetColorBlendMode(const int& value)
    {
        colorBlendMode_ = value;
    }
    Vector4f GetCornerRadius() const
    {
        return cornerRadius_;
    }
    void SetCornerRadius(const Vector4f& value)
    {
        cornerRadius_ = value;
    }
    Color GetForegroundColor() const
    {
        return foregroundColor_;
    }
    void SetForegroundColor(const Color& value)
    {
        foregroundColor_ = value;
    }
    float GetForegroundEffectRadius() const
    {
        return foregroundEffectRadius_;
    }
    void SetForegroundEffectRadius(const float& value)
    {
        foregroundEffectRadius_ = value;
    }
    Vector4f GetFrame() const
    {
        return frame_;
    }
    void SetFrame(const Vector4f& value)
    {
        frame_ = value;
    }
    Gravity GetFrameGravity() const
    {
        return frameGravity_;
    }
    void SetFrameGravity(const Gravity& value)
    {
        frameGravity_ = value;
    }
    float GetIlluminatedBorderWidth() const
    {
        return illuminatedBorderWidth_;
    }
    void SetIlluminatedBorderWidth(const float& value)
    {
        illuminatedBorderWidth_ = value;
    }
    int GetIlluminatedType() const
    {
        return illuminatedType_;
    }
    void SetIlluminatedType(const int& value)
    {
        illuminatedType_ = value;
    }
    Color GetLightColor() const
    {
        return lightColor_;
    }
    void SetLightColor(const Color& value)
    {
        lightColor_ = value;
    }
    float GetLightIntensity() const
    {
        return lightIntensity_;
    }
    void SetLightIntensity(const float& value)
    {
        lightIntensity_ = value;
    }
    Vector4f GetLightPosition() const
    {
        return lightPosition_;
    }
    void SetLightPosition(const Vector4f& value)
    {
        lightPosition_ = value;
    }
    float GetLightUpEffectDegree() const
    {
        return lightUpEffectDegree_;
    }
    void SetLightUpEffectDegree(const float& value)
    {
        lightUpEffectDegree_ = value;
    }
    std::shared_ptr<RSMask> GetMask() const
    {
        return mask_;
    }
    void SetMask(const std::shared_ptr<RSMask>& value)
    {
        mask_ = value;
    }
    Vector4f GetPersp() const
    {
        return persp_;
    }
    void SetPersp(const Vector4f& value)
    {
        persp_ = value;
        allTransformPropertyValues_.persp = value;
    }
    Vector2f GetPivot() const
    {
        return pivot_;
    }
    void SetPivot(const Vector2f& value)
    {
        pivot_ = value;
        allTransformPropertyValues_.pivot = value;
    }
    float GetPivotZ() const
    {
        return pivotZ_;
    }
    void SetPivotZ(const float& value)
    {
        pivotZ_ = value;
        allTransformPropertyValues_.pivotZ = value;
    }
    float GetRotation() const
    {
        return rotation_;
    }
    void SetRotation(const float& value)
    {
        rotation_ = value;
        allTransformPropertyValues_.rotation = value;
    }
    float GetRotationX() const
    {
        return rotationX_;
    }
    void SetRotationX(const float& value)
    {
        rotationX_ = value;
        allTransformPropertyValues_.rotationX = value;
    }
    float GetRotationY() const
    {
        return rotationY_;
    }
    void SetRotationY(const float& value)
    {
        rotationY_ = value;
        allTransformPropertyValues_.rotationY = value;
    }
    Vector2f GetScale() const
    {
        return scale_;
    }
    void SetScale(const Vector2f& value)
    {
        scale_ = value;
        allTransformPropertyValues_.scale = value;
    }
    float GetShadowAlpha() const
    {
        return shadowAlpha_;
    }
    void SetShadowAlpha(const float& value)
    {
        shadowAlpha_ = value;
    }
    Color GetShadowColor() const
    {
        return shadowColor_;
    }
    void SetShadowColor(const Color& value)
    {
        shadowColor_ = value;
    }
    int GetShadowColorStrategy() const
    {
        return shadowColorStrategy_;
    }
    void SetShadowColorStrategy(const int& value)
    {
        shadowColorStrategy_ = value;
    }
    float GetShadowElevation() const
    {
        return shadowElevation_;
    }
    void SetShadowElevation(const float& value)
    {
        shadowElevation_ = value;
    }
    bool GetShadowIsFilled() const
    {
        return shadowIsFilled_;
    }
    void SetShadowIsFilled(const bool& value)
    {
        shadowIsFilled_ = value;
    }
    int GetShadowMask() const
    {
        return shadowMask_;
    }
    void SetShadowMask(const int& value)
    {
        shadowMask_ = value;
    }
    float GetShadowOffsetX() const
    {
        return shadowOffsetX_;
    }
    void SetShadowOffsetX(const float& value)
    {
        shadowOffsetX_ = value;
    }
    float GetShadowOffsetY() const
    {
        return shadowOffsetY_;
    }
    void SetShadowOffsetY(const float& value)
    {
        shadowOffsetY_ = value;
    }
    std::shared_ptr<RSPath> GetShadowPath() const
    {
        return shadowPath_;
    }
    void SetShadowPath(const std::shared_ptr<RSPath>& value)
    {
        shadowPath_ = value;
    }
    float GetShadowRadius() const
    {
        return shadowRadius_;
    }
    void SetShadowRadius(const float& value)
    {
        shadowRadius_ = value;
    }
    Vector3f GetSkew() const
    {
        return skew_;
    }
    void SetSkew(const Vector3f& value)
    {
        skew_ = value;
        allTransformPropertyValues_.skew = value;
    }
    float GetSpherizeDegree() const
    {
        return spherizeDegree_;
    }
    void SetSpherizeDegree(const float& value)
    {
        spherizeDegree_ = value;
    }
    Vector2f GetTranslate() const
    {
        return translate_;
    }
    void SetTranslate(const Vector2f& value)
    {
        translate_ = value;
        allTransformPropertyValues_.translate = value;
    }
    float GetTranslateZ() const
    {
        return translateZ_;
    }
    void SetTranslateZ(const float& value)
    {
        translateZ_ = value;
        allTransformPropertyValues_.translateZ = value;
    }
    TransformPropertyValues allTransformPropertyValues_ {};
    float alpha_ { 1 };
    bool alwaysSnapshot_ {};
    Vector2f attractionDstPointValue_ {};
    float attractionFractionValue_ {};
    Color backgroundColor_ {};
    float bgImageHeight_ {};
    float bgImagePositionX_ {};
    float bgImagePositionY_ {};
    float bgImageWidth_ {};
    float bloom_ {};
    Vector4<Color> borderColor_ {};
    Vector4f bounds_ {};
    float cameraDistance_ {};
    bool clipToBounds_ {};
    int colorBlendApplyType_ {};
    int colorBlendMode_ {};
    Vector4f cornerRadius_ {};
    Color foregroundColor_ {};
    float foregroundEffectRadius_ {};
    Vector4f frame_ {};
    Gravity frameGravity_ {};
    float illuminatedBorderWidth_ {};
    int illuminatedType_ {};
    Color lightColor_ {};
    float lightIntensity_ {};
    Vector4f lightPosition_ {};
    float lightUpEffectDegree_ {};
    std::shared_ptr<RSMask> mask_ {};
    Vector4f persp_ {};
    Vector2f pivot_ { 0.5f, 0.5f };
    float pivotZ_ {};
    float rotation_ {};
    float rotationX_ {};
    float rotationY_ {};
    Vector2f scale_ { 1.0f, 1.0f };
    float shadowAlpha_ {};
    Color shadowColor_ {};
    int shadowColorStrategy_ {};
    float shadowElevation_ {};
    bool shadowIsFilled_ {};
    int shadowMask_ {};
    float shadowOffsetX_ {};
    float shadowOffsetY_ {};
    std::shared_ptr<RSPath> shadowPath_ {};
    float shadowRadius_ {};
    Vector3f skew_ {};
    float spherizeDegree_ {};
    Vector2f translate_ {};
    float translateZ_ {};
};
} // namespace OHOS::Rosen

#endif // FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_MODIFIER_RS_MODIFIER_EXTRACTOR_H
