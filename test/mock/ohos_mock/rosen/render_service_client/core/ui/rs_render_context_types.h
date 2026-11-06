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
#ifndef FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_UI_RS_RENDER_CONTEXT_TYPES_H
#define FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_UI_RS_RENDER_CONTEXT_TYPES_H
#include <array>
#include <memory>
#include <variant>
#include <vector>
#include "common/rs_mock_enums.h"
#include "common/rs_vector.h"
#include "modifier/rs_property.h"

namespace OHOS {
enum class GraphicColorGamut { GRAPHIC_COLOR_GAMUT_SRGB, GRAPHIC_COLOR_GAMUT_DISPLAY_P3, GRAPHIC_COLOR_GAMUT_BT2020 };
}

namespace OHOS::Rosen {
class RSColor {
public:
    RSColor() = default;
    template<typename... Args>
    RSColor(float, float, float, float, Args&&...)
    {}
    void SetColorSpace(GraphicColorGamut value) { gamut_ = value; }
    GraphicColorGamut GetColorSpace() const { return gamut_; }
    void ConvertToP3ColorSpace() { gamut_ = GraphicColorGamut::GRAPHIC_COLOR_GAMUT_DISPLAY_P3; }
    uint32_t GetRed() const { return (value_ >> 16) & 255; }
    uint32_t GetGreen() const { return (value_ >> 8) & 255; }
    uint32_t GetBlue() const { return value_ & 255; }
    uint32_t GetAlpha() const { return value_ >> 24; }
    RSColor(uint32_t value) : value_(value) {}
    static RSColor FromArgbInt(uint32_t value)
    {
        return RSColor(value);
    }
    uint32_t AsArgbInt() const
    {
        return value_;
    }
    bool operator==(const RSColor& o) const
    {
        return value_ == o.value_;
    }

private:
    GraphicColorGamut gamut_ = GraphicColorGamut::GRAPHIC_COLOR_GAMUT_SRGB;
    uint32_t value_ = 0;
};
using Color = RSColor;
struct TransformPropertyValues {
    float positionZ = 0;
    Vector2f pivot { 0.5f, 0.5f };
    float pivotZ = 0;
    Quaternion quaternion;
    float rotation = 0;
    float rotationX = 0;
    float rotationY = 0;
    float cameraDistance = 0;
    Vector2f translate;
    float translateZ = 0;
    Vector2f scale { 1, 1 };
    float scaleZ = 1;
    Vector3f skew;
    Vector4f persp { 0, 0, 0, 1 };
};
class RSFilter {
public:
    template<typename... Args>
    static std::shared_ptr<RSFilter> CreateMaterialFilter(Args&&...)
    {
        return std::make_shared<RSFilter>();
    }
    template<typename... Args>
    static std::shared_ptr<RSFilter> CreateBlurFilter(Args&&...)
    {
        return std::make_shared<RSFilter>();
    }
};
class RSPath {
public:
    template<typename T>
    static std::shared_ptr<RSPath> CreateRSPath(const T&)
    {
        return std::make_shared<RSPath>();
    }
};
class RSMask {
public:
    const Ace::RSPen& GetMaskPen() const { return pen_; }
    template<typename P, typename B>
    static std::shared_ptr<RSMask> CreatePathMask(const P&, const Ace::RSPen& pen, const B&)
    {
        auto mask = std::make_shared<RSMask>(); mask->pen_ = pen; return mask;
    }
    template<typename... Args>
    static std::shared_ptr<RSMask> CreatePathMask(Args&&...)
    {
        return std::make_shared<RSMask>();
    }
private:
    Ace::RSPen pen_;
};
class RSShader {};
class RSImage {
public:
    template<typename... Args>
    void SetSrcRect(Args&&...)
    {}
    std::shared_ptr<void> compressData_;
    int compressWidth_ = 0;
    int compressHeight_ = 0;
    template<class T>
    void SetCompressData(const std::shared_ptr<T>& data, uint32_t, int width, int height)
    {
        compressData_ = data;
        compressWidth_ = width;
        compressHeight_ = height;
    }
    std::shared_ptr<void> pixelMap_;
    template<class T>
    void SetPixelMap(const std::shared_ptr<T>& value) { pixelMap_ = value; }
    std::shared_ptr<void> image_;
    template<class T>
    void SetImage(const std::shared_ptr<T>& value) { image_ = value; }
    template<typename... Args>
    void SetImageFit(Args&&...)
    {}
    template<typename... Args>
    void SetImageRepeat(Args&&...)
    {}
    template<typename... Args>
    void SetImageRotateDegree(Args&&...)
    {}
    template<typename... Args>
    void SetImageDynamicRangeMode(Args&&...)
    {}
    template<typename... Args>
    void SetImageSourceInfo(Args&&...)
    {}
    template<typename... Args>
    void SetScale(Args&&...)
    {}
    template<typename... Args>
    void SetBlurRadius(Args&&...)
    {}
    template<typename... Args>
    void SetRadius(Args&&...)
    {}
    template<typename... Args>
    void SetDstRect(Args&&...)
    {}
};
class RSNGFilterBase {
public:
    virtual ~RSNGFilterBase() = default;
    RSNGEffectType GetType() const
    {
        return RSNGEffectType::NONE;
    }
    template<typename Tag>
    std::shared_ptr<RSProperty<typename Tag::Type>> Getter()
    {
        return std::make_shared<RSProperty<typename Tag::Type>>();
    }
    template<typename Tag, typename T>
    void Setter(T&&)
    {}
};
class RSNGMaskBase : public RSNGFilterBase {};
class RSNGShaderBase : public RSNGFilterBase {
public:
    std::shared_ptr<RSNGShaderBase> CopyAsSingleEffect()
    {
        return std::make_shared<RSNGShaderBase>();
    }
    template<typename T>
    void Append(T&&)
    {}
};
class RSNGShapeBase : public RSNGFilterBase {};
class RSNGSDFEdgeLightEffect : public RSNGShaderBase {};
class RSNGFrostedGlassFilter : public RSNGFilterBase {};
class RSNGFrostedGlassBlurFilter : public RSNGFilterBase {};
class RSNGMagnifierFilter : public RSNGFilterBase {};
class RSNGFrameGradientMask : public RSNGMaskBase {};
class RSNGDistortionCollapseFilter : public RSNGFilterBase {};
class RSLinearGradientBlurPara {
public:
    template<typename... Args>
    explicit RSLinearGradientBlurPara(Args&&...)
    {}
};
enum class RotationMode { ROTATE_AUTO, ROTATE_NONE };
class RSMotionPathOption {
public:
    RSMotionPathOption() = default;
    explicit RSMotionPathOption(const std::string&) {}
    void SetBeginFraction(float) {}
    void SetEndFraction(float) {}
    void SetRotationMode(RotationMode) {}
    void SetPathNeedAddOrigin(bool) {}
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct AceLogTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct DistortionCollapseBarrelDistortionTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct DistortionCollapseLBCornerTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct DistortionCollapseLUCornerTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct DistortionCollapseRBCornerTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct DistortionCollapseRUCornerTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskAxialCenterTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskAxialCoreWidthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskAxialDirectionTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskAxialFeatherStrengthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskBoxAngleDegTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskCornerRadiusTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskInnerBezierTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskInnerFrameWidthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskOuterBezierTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskOuterFrameWidthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskRectPosTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrameGradientMaskRectWHTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrostedGlassBlurParamsTag {
    using Type = Vector2f;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrostedGlassBlurRadiusTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrostedGlassBlurRefractOutPxTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrostedGlassEnvLightParamsTag {
    using Type = Vector2f;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrostedGlassSamplingScaleTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct FrostedGlassWeightsEmbossTag {
    using Type = Vector2f;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct GetFrameNodeTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct GetTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierBorderWidthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierCornerRadiusTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierFactorTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierGradientMaskColor1Tag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierGradientMaskColor2Tag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierHeightTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierOffsetXTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierOffsetYTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierOuterContourColor1Tag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierOuterContourColor2Tag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierShadowOffsetXTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierShadowOffsetYTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierShadowSizeTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierShadowStrengthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierWidthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierZoomOffsetXTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct MagnifierZoomOffsetYTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFDistortOpShapeBarrelDistortionTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFDistortOpShapeLBCornerTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFDistortOpShapeLUCornerTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFDistortOpShapeRBCornerTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFDistortOpShapeRUCornerTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFDistortOpShapeShapeTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectBloomFalloffPowTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectBloomIntensityCutoffTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectColorTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectInnerBorderBloomWidthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectLightMaskTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectLightMaxIntensityTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectMaxBloomIntensityTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectMaxBorderWidthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectMinBorderWidthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectOuterBorderBloomWidthTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFEdgeLightEffectSpreadFactorTag {
    using Type = float;
};
} // namespace OHOS::Rosen
namespace OHOS::Rosen {
struct SDFRRectShapeRRectTag {
    using Type = float;
};
} // namespace OHOS::Rosen

namespace OHOS::Rosen {
struct RRect {
    RRect() = default;
    RRect(const Vector4f&, float, float) {}
    template<typename... Args>
    explicit RRect(Args&&...)
    {}
};
enum class SpatialEffectMode { NDC_XY_WORLD_Z_MODE, WORLD_XYZ_MODE };
struct SpatialEffectPara {
    using CornerPositions = std::array<Vector3f, 4>;
    enum { LEFT_TOP_INDEX, RIGHT_TOP_INDEX, LEFT_BOTTOM_INDEX, RIGHT_BOTTOM_INDEX };
};
struct SpatialEffectVariantPara {
    std::variant<float, SpatialEffectPara::CornerPositions> position;
    SpatialEffectMode spatialEffectMode {};
    float occlusionWeight = 0;
};
class RSNGSDFRRectShape : public RSNGShapeBase {};
class RSNGSDFDistortOpShape : public RSNGShapeBase {};
enum class SelfDrawingNodeType { DEFAULT, VIDEO, XCOMPONENT, XCOM, SURFACE };
class RadiusGradientBlurPara {
public:
    template<typename... Args>
    void SetBlurRadius(Args&&...)
    {}
    template<typename... Args>
    void SetRadius(Args&&...)
    {}
    template<typename... Args>
    void SetFractionStops(Args&&...)
    {}
    template<typename... Args>
    void SetDirection(Args&&...)
    {}
};
class Filter {
public:
    template<typename... Args>
    void AddPara(Args&&...)
    {}
    template<typename... Args>
    void SetRadiusGradientBlur(Args&&...)
    {}
};
} // namespace OHOS::Rosen

namespace OHOS::Rosen {
enum class UseEffectType { EFFECT_COMPONENT, WINDOW_EFFECT };
class VisualEffect {};
class Blender {};
class BrightnessBlender : public Blender {};
struct BrightnessParams {
    float rate, lightUpDegree, cubicCoeff, quadCoeff, saturation;
    Vector3f posRGB, negRGB;
};
class RSTransitionEffect {
public:
    static std::shared_ptr<RSTransitionEffect> Create()
    {
        return std::make_shared<RSTransitionEffect>();
    }
    std::shared_ptr<RSTransitionEffect> Scale(const Vector3f&)
    {
        return Create();
    }
    std::shared_ptr<RSTransitionEffect> Translate(const Vector3f&)
    {
        return Create();
    }
    std::shared_ptr<RSTransitionEffect> Rotate(const Vector4f&)
    {
        return Create();
    }
    std::shared_ptr<RSTransitionEffect> Opacity(const float&)
    {
        return Create();
    }
};
class RSTextureExport {
public:
    template<typename... Args>
    explicit RSTextureExport(Args&&...)
    {}
    template<typename... Args>
    bool DoTextureExport(Args&&...)
    {
        return true;
    }
    template<typename... Args>
    void StopTextureExport(Args&&...)
    {}
    template<typename... Args>
    void UpdateBufferInfo(Args&&...)
    {}
};
class AnnulusRegion {
public:
    template<typename... Args>
    explicit AnnulusRegion(Args&&...)
    {}
};
enum class ShapeType { RECTANGLE, CIRCLE, ELLIPSE, ANNULUS };
} // namespace OHOS::Rosen

#endif // FOUNDATION_ACE_TEST_MOCK_OHOS_MOCK_RENDER_SERVICE_CLIENT_CORE_UI_RS_RENDER_CONTEXT_TYPES_H
