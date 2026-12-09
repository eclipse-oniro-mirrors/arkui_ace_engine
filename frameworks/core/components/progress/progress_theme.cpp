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

#include "progress_theme.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace OHOS::Ace {
namespace ProgressColorHSL {
namespace {

// HSL conversion constants. The RGB hue wheel is divided into six hexants;
// each hexant spans HSL_DEGREES_PER_HEXANT degrees (HSL_HUE_CIRCLE_DEGREES / HSL_HEXANT_COUNT).
constexpr double RGB_CHANNEL_MAX = 255.0;          // 8-bit per-channel upper bound, normalizes RGB to [0, 1]
constexpr double HSL_DEGREES_PER_HEXANT = 60.0;    // degrees spanned by one hue hexant (360 / 6)
constexpr int32_t HSL_HEXANT_COUNT = 6;            // hexants on the RGB hue wheel; also sizes the lookup tables
constexpr double HSL_HUE_CIRCLE_DEGREES = 360.0;   // full hue circle, in degrees
constexpr double HSL_GREEN_HEXANT_OFFSET = 2.0;    // base hexant offset when green is the max channel
constexpr double HSL_BLUE_HEXANT_OFFSET = 4.0;     // base hexant offset when blue is the max channel
constexpr double HSL_HEXANTS_PER_PAIR = 2.0;       // hexants grouped per hue pair; locates position within the pair
constexpr double HSL_ROUNDING_SCALE = 100.0;       // scale used to round S/L to two-decimal precision
constexpr double HSL_NORMALIZED_FULL = 1.0;        // full value of a normalized [0, 1] component
constexpr double HSL_LIGHTNESS_SPAN_SCALE = 2.0;   // doubles L to [0,2] for chroma centering
constexpr int32_t RGB_EXTREME_VALUE_COUNT = 2;     // max and min values averaged for lightness

// RGB channel indices used by the hexant lookup tables.
constexpr int32_t RGB_CHANNEL_COUNT = 3;           // R, G, B
constexpr int32_t RGB_CHANNEL_R = 0;
constexpr int32_t RGB_CHANNEL_G = 1;
constexpr int32_t RGB_CHANNEL_B = 2;

// Per-hexant mapping of which output channel receives the chroma value c.
constexpr int32_t HSL_HEXANT_CHROMA_CHANNEL[HSL_HEXANT_COUNT] = {
    RGB_CHANNEL_R, RGB_CHANNEL_G, RGB_CHANNEL_G, RGB_CHANNEL_B, RGB_CHANNEL_B, RGB_CHANNEL_R
};
// Per-hexant mapping of which output channel receives the intermediate value x.
constexpr int32_t HSL_HEXANT_MID_CHANNEL[HSL_HEXANT_COUNT] = {
    RGB_CHANNEL_G, RGB_CHANNEL_R, RGB_CHANNEL_B, RGB_CHANNEL_G, RGB_CHANNEL_R, RGB_CHANNEL_B
};

// Normalized RGB channels together with the min/max/delta needed by HSL conversion.
struct RGBComponents {
    double r = 0.0;
    double g = 0.0;
    double b = 0.0;
    double maxc = 0.0;
    double minc = 0.0;
    double delta = 0.0;
};

// HSL values pre-decomposed into the chroma/intermediate terms used by HSLToRGB.
struct HSLRGBParams {
    double s = 0.0;
    double l = 0.0;
    double c = 0.0;
    double hp = 0.0;
    double x = 0.0;
};

// Normalize an 8-bit RGB triple to [0, 1] and derive min/max/delta.
RGBComponents PrepareRGB(uint8_t r8, uint8_t g8, uint8_t b8)
{
    RGBComponents c;
    c.r = r8 / RGB_CHANNEL_MAX;
    c.g = g8 / RGB_CHANNEL_MAX;
    c.b = b8 / RGB_CHANNEL_MAX;
    c.maxc = std::max({ c.r, c.g, c.b });
    c.minc = std::min({ c.r, c.g, c.b });
    c.delta = c.maxc - c.minc;
    return c;
}

// Wrap a hue value into [0, HSL_HUE_CIRCLE_DEGREES).
double WrapHueToCircle(double hue)
{
    double h = std::fmod(hue, HSL_HUE_CIRCLE_DEGREES);
    if (h < 0.0) {
        h += HSL_HUE_CIRCLE_DEGREES;
    }
    return h;
}

// Derive the hue (degrees, wrapped to [0, 360)) from the max channel.
// Guards against divide-by-zero when delta <= 0.
double ComputeHueFromMaxChannel(double r, double g, double b, double maxc, double delta)
{
    if (delta <= 0.0) {
        return 0.0;
    }
    double hue = HSL_DEGREES_PER_HEXANT * ((maxc == r)
        ? std::fmod((g - b) / delta, HSL_HEXANT_COUNT)
        : (maxc == g) ? ((b - r) / delta + HSL_GREEN_HEXANT_OFFSET)
        : ((r - g) / delta + HSL_BLUE_HEXANT_OFFSET));
    return WrapHueToCircle(hue);
}

// Round H to integer degrees and S/L to two decimals.
void NormalizeHSLPrecision(HSLValue& hsl)
{
    hsl.h = std::round(hsl.h);
    hsl.s = std::round(hsl.s * HSL_ROUNDING_SCALE) / HSL_ROUNDING_SCALE;
    hsl.l = std::round(hsl.l * HSL_ROUNDING_SCALE) / HSL_ROUNDING_SCALE;
}

// Chroma contribution from lightness: 0 at L=0 or L=1 (achromatic), peaks at L=0.5.
double ChromaFactorFromLightness(double l)
{
    return HSL_NORMALIZED_FULL - std::fabs(HSL_LIGHTNESS_SPAN_SCALE * l - HSL_NORMALIZED_FULL);
}

// Wrap hue, clamp S/L, and derive chroma (c), hexant position (hp), and intermediate value (x).
HSLRGBParams PrepareHSLParams(const HSLValue& hsl)
{
    double h = WrapHueToCircle(hsl.h);
    HSLRGBParams p;
    p.s = std::clamp(hsl.s, 0.0, HSL_NORMALIZED_FULL);
    p.l = std::clamp(hsl.l, 0.0, HSL_NORMALIZED_FULL);
    p.c = ChromaFactorFromLightness(p.l) * p.s;
    p.hp = h / HSL_DEGREES_PER_HEXANT;
    p.x = p.c * (1.0 - std::fabs(std::fmod(p.hp, HSL_HEXANTS_PER_PAIR) - 1.0));
    return p;
}

// Quantize one channel from its normalized value plus the match offset.
uint8_t QuantizeChannel(double channelValue, double matchValue)
{
    return static_cast<uint8_t>(std::lround((channelValue + matchValue) * RGB_CHANNEL_MAX));
}
} // namespace

HSLValue RGBToHSL(uint8_t r8, uint8_t g8, uint8_t b8)
{
    auto rgb = PrepareRGB(r8, g8, b8);
    HSLValue hsl;
    hsl.l = (rgb.maxc + rgb.minc) / RGB_EXTREME_VALUE_COUNT;
    if (rgb.delta > 0.0) {
        double satDenom = ChromaFactorFromLightness(hsl.l);
        hsl.s = (satDenom > 0.0) ? rgb.delta / satDenom : 0.0;
        hsl.h = ComputeHueFromMaxChannel(rgb.r, rgb.g, rgb.b, rgb.maxc, rgb.delta);
    }
    NormalizeHSLPrecision(hsl);
    return hsl;
}

Color HSLToRGB(const HSLValue& hsl, uint8_t alpha)
{
    auto p = PrepareHSLParams(hsl);
    // Distribute chroma (c) and intermediate value (x) to channels by hexant sector
    // (lookup table replaces a 6-branch if/else and its magic boundary literals).
    int32_t sector = static_cast<int32_t>(std::clamp(p.hp, 0.0, HSL_HEXANT_COUNT - 1.0));
    double channels[RGB_CHANNEL_COUNT] = { 0.0, 0.0, 0.0 };
    channels[HSL_HEXANT_CHROMA_CHANNEL[sector]] = p.c;
    channels[HSL_HEXANT_MID_CHANNEL[sector]] = p.x;
    double m = p.l - p.c / 2.0;
    return Color::FromARGB(alpha,
        QuantizeChannel(channels[RGB_CHANNEL_R], m),
        QuantizeChannel(channels[RGB_CHANNEL_G], m),
        QuantizeChannel(channels[RGB_CHANNEL_B], m));
}

Color TransformHSL(const Color& src, double deltaH, double deltaS, double deltaL)
{
    HSLValue hsl = RGBToHSL(src.GetRed(), src.GetGreen(), src.GetBlue());
    hsl.h += deltaH;
    hsl.s += deltaS;
    hsl.l += deltaL;
    return HSLToRGB(hsl, src.GetAlpha());
}

} // namespace ProgressColorHSL
} // namespace OHOS::Ace
