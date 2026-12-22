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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_RENDER_SNAPSHOT_PARAM_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_RENDER_SNAPSHOT_PARAM_H

#include <string>
#include <utility>

namespace OHOS::Ace::NG {

constexpr float DEFAULT_SNAPSHOT_SCALE = 1.f;
constexpr int32_t DEFAULT_DELAY_TIME = 300;
constexpr uint32_t DEFAULT_COLORSPACE_VALUE_SRGB = 4;
constexpr uint32_t DEFAULT_DYNAMICRANGE_VALUE_STANDARD = 2;
using NodeIdentity = std::pair<std::string, int32_t>;
using ColorSpaceMode = uint32_t;
using DynamicRange = uint32_t;

enum SnapshotRegionMode {
    COMMON,
    LOCALIZED,
    NO_REGION
};
struct LocalizedSnapshotRegion {
    double start = -1.f;
    double top = -1.f;
    double end = -1.f;
    double bottom = -1.f;
};
struct ColorSpaceModeOptions {
    ColorSpaceMode colorSpaceMode = DEFAULT_COLORSPACE_VALUE_SRGB;
    bool isAuto = false;
};
struct DynamicRangeModeOptions {
    DynamicRange dynamicRangeMode = DEFAULT_DYNAMICRANGE_VALUE_STANDARD;
    bool isAuto = false;
};

struct SnapshotOptions {
    float scale;
    bool waitUntilRenderFinished;
    LocalizedSnapshotRegion snapshotRegion;
    SnapshotRegionMode regionMode;
    ColorSpaceModeOptions colorSpaceModeOptions;
    DynamicRangeModeOptions dynamicRangeModeOptions;
    explicit SnapshotOptions(float scale = DEFAULT_SNAPSHOT_SCALE, bool waitUntilRenderFinished = false,
        SnapshotRegionMode regionMode = SnapshotRegionMode::NO_REGION)
        : scale(scale), waitUntilRenderFinished(waitUntilRenderFinished), regionMode(regionMode) {}
    std::string ToString() const
    {
        // Log arguments are evaluated even when the log level filters the line out, so fill
        // one reserved buffer instead of chaining operator+, which builds a temporary
        // string for every literal and every number.
        std::string result;
        result.reserve(TO_STRING_CAPACITY);
        result.append("{");
        AppendFixed(result, scale);
        result.append(waitUntilRenderFinished ? ", true, " : ", false, ");
        result.append(regionMode == SnapshotRegionMode::COMMON ? "{Common, " : "{Localized, ");
        AppendFixed(result, snapshotRegion.start);
        result.append(", ");
        AppendFixed(result, snapshotRegion.top);
        result.append(", ");
        AppendFixed(result, snapshotRegion.end);
        result.append(", ");
        AppendFixed(result, snapshotRegion.bottom);
        result.append("}, {ColorSpace: ");
        if (colorSpaceModeOptions.isAuto) {
            result.append("AUTO");
        } else {
            result.append(std::to_string(static_cast<int>(colorSpaceModeOptions.colorSpaceMode)));
        }
        result.append("}, {DynamicRangeMode: ");
        if (dynamicRangeModeOptions.isAuto) {
            result.append("AUTO");
        } else {
            result.append(std::to_string(static_cast<int>(dynamicRangeModeOptions.dynamicRangeMode)));
        }
        result.append("}}");
        return result;
    }

private:
    static constexpr size_t TO_STRING_CAPACITY = 128;
    static constexpr double INTEGRAL_LIMIT = 9.2e18;

    // Appends the same text as std::to_string(double) ("%f").
    static void AppendFixed(std::string& out, double value)
    {
        // An integral value within long long range prints as "<digits>.000000", so the default
        // region (-1) and scale (1) take this path and skip the floating point formatting. The
        // range check also rejects nan and infinities, so the cast below is always defined.
        // Zero is left to std::to_string to keep "-0.000000" intact.
        if (value > -INTEGRAL_LIMIT && value < INTEGRAL_LIMIT && value != 0.0) {
            const long long integral = static_cast<long long>(value);
            if (static_cast<double>(integral) == value) {
                out.append(std::to_string(integral));
                out.append(".000000");
                return;
            }
        }
        out.append(std::to_string(value));
    }
};

struct SnapshotSizeLimitation {
    int32_t maxWidth = -1;
    int32_t maxHeight = -1;
};

struct SnapshotParam {
    int32_t delay;
    bool checkImageStatus;
    SnapshotOptions options;
    explicit SnapshotParam(int32_t delay = DEFAULT_DELAY_TIME, bool checkImageStatus = false,
        SnapshotOptions options = SnapshotOptions()) : delay(delay), checkImageStatus(checkImageStatus),
        options(options) {}
    std::string ToString() const
    {
        return "{" + std::to_string(delay) + ", " + (checkImageStatus ? "true" : "false") + ", " +
            std::to_string(options.scale) + ", " + (options.waitUntilRenderFinished ? "true}" : "false}");
    }
};

struct SnapshotDFXInfo {
    int32_t imageCount = 0;
    int32_t nodeCount = 0;
    int32_t invisibleCount = 0;
    int32_t deletedCount = 0;

    std::string ToString() const
    {
        return "{" + std::to_string(imageCount) + ", " + std::to_string(nodeCount) + ", " +
            std::to_string(invisibleCount) + ", " + std::to_string(deletedCount) + "}";
    }
};
} // namespace OHOS::Ace::NG
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_RENDER_LINE_PAINTER_H