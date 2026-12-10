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

#include "core/components_ng/pattern/image/image_memory_strategy.h"

#include <array>
#include <memory>
#include <mutex>
#include <vector>

#include "base/log/dump_log.h"
#include "base/log/log_wrapper.h"
#include "base/utils/string_utils.h"
#include "base/utils/system_properties.h"

namespace OHOS::Ace::NG {
namespace {
// const.arkui.image.mem.strategy.* keys
constexpr char TIER_BOUNDARIES_KEY[] = "const.arkui.image.mem.strategy.tier.boundaries";
constexpr char RECYCLE_OVERRIDE_KEY_PREFIX[] = "const.arkui.image.mem.strategy.recycle.enabled.tier";
constexpr char NAV_RECYCLE_OVERRIDE_KEY_PREFIX[] = "const.arkui.image.mem.strategy.nav.recycle.enabled.tier";
constexpr char YUV_OVERRIDE_KEY_PREFIX[] = "const.arkui.image.mem.strategy.yuv.decode.enabled.tier";
// legacy switches whose explicit values keep priority over tier matrix
constexpr char LEGACY_RECYCLE_KEY[] = "persist.ace.recycle.image.enabled";
constexpr char LEGACY_NAV_RECYCLE_KEY[] = "const.arkui.recycle.navigation.image.enable";
constexpr char LEGACY_YUV_KEY[] = "persist.ace.yuv.decode.enabled";

// built-in default tier boundaries in GB: ddr <= 6 -> TIER_1, <= 8 -> TIER_2, <= 12 -> TIER_3, else TIER_4
constexpr std::array<int32_t, BOUNDARY_COUNT> DEFAULT_TIER_BOUNDARIES = { 6, 8, 12 };
constexpr size_t MAX_BOUNDARY_DIGITS = 9; // keeps std::stoi away from out_of_range

// tier index constants
constexpr int32_t TIER_INDEX_MIN = 1;
constexpr int32_t TIER_INDEX_MAX = 4;

// boundary index constants
constexpr size_t BOUNDARY_INDEX_FIRST = 0;
constexpr size_t BOUNDARY_INDEX_SECOND = 1;
constexpr size_t BOUNDARY_INDEX_THIRD = 2;

struct TierMatrix {
    bool invisibleRecycleEnabled = false;
    bool navRecycleEnabled = false;
    bool yuvDecodeEnabled = false;
};

// built-in default matrix:
// lower DDR tiers recycle more aggressively; TIER_4 equals legacy behavior (false/false).
// navRecycleEnabled defaults to true only for TIER_1 (<=6GB), false for other tiers.
constexpr std::array<TierMatrix, TIER_COUNT> DEFAULT_TIER_MATRIX = {
    TierMatrix { true, true, true },   // TIER_1 (ddr <= 6GB)
    TierMatrix { true, false, true },  // TIER_2 (6GB < ddr <= 8GB)
    TierMatrix { false, false, false }, // TIER_3 (8GB < ddr <= 12GB)
    TierMatrix { false, false, false }, // TIER_4 (ddr > 12GB, legacy-equivalent)
};

constexpr std::array<TierMatrix, TIER_COUNT> WATCH_TIER_MATRIX = {
    TierMatrix { false, false, false }, // TIER_1
    TierMatrix { false, false, false }, // TIER_2
    TierMatrix { false, false, false }, // TIER_3
    TierMatrix { false, false, false }, // TIER_4
};

enum class TriState {
    UNSET,
    FALSE,
    TRUE,
};

TriState ParseBoolTriState(const std::string& key, const std::string& raw)
{
    if (raw.empty()) {
        return TriState::UNSET;
    }
    if (raw == "true") {
        return TriState::TRUE;
    }
    if (raw == "false") {
        return TriState::FALSE;
    }
    TAG_LOGW(AceLogTag::ACE_IMAGE, "Invalid boolean value '%{public}s' for '%{public}s', ignored.",
        raw.c_str(), key.c_str());
    return TriState::UNSET;
}

bool TriStateValue(TriState state, bool fallback)
{
    switch (state) {
        case TriState::TRUE:
            return true;
        case TriState::FALSE:
            return false;
        case TriState::UNSET:
        default:
            return fallback;
    }
}

std::array<int32_t, BOUNDARY_COUNT> ParseTierBoundaries(const std::string& raw)
{
    std::array<int32_t, BOUNDARY_COUNT> boundaries = DEFAULT_TIER_BOUNDARIES;
    if (raw.empty()) {
        return boundaries;
    }
    std::vector<std::string> parts;
    StringUtils::StringSplitter(raw, ',', parts);
    if (parts.size() != BOUNDARY_COUNT) {
        TAG_LOGW(AceLogTag::ACE_IMAGE,
            "Invalid tier boundaries '%{public}s' (expect 3 ascending positive GB values), use default.",
            raw.c_str());
        return boundaries;
    }
    std::array<int32_t, BOUNDARY_COUNT> parsed = { 0, 0, 0 };
    for (size_t i = 0; i < BOUNDARY_COUNT; ++i) {
        const std::string& part = parts[i];
        bool valid = part.size() > 0 && part.size() <= MAX_BOUNDARY_DIGITS &&
                     part.find_first_not_of("0123456789") == std::string::npos;
        if (!valid) {
            TAG_LOGW(AceLogTag::ACE_IMAGE, "Invalid tier boundary segment '%{public}s', use default.",
                raw.c_str());
            return boundaries;
        }
        parsed[i] = std::stoi(part);
        if (parsed[i] <= 0 || (i > 0 && parsed[i] <= parsed[i - 1])) {
            TAG_LOGW(AceLogTag::ACE_IMAGE, "Tier boundaries '%{public}s' not ascending positive, use default.",
                raw.c_str());
            return boundaries;
        }
    }
    return parsed;
}

ImageMemTier IdentifyTier(int32_t ddrSizeGb, const std::array<int32_t, BOUNDARY_COUNT>& boundaries)
{
    // equal boundary value falls into the lower tier
    if (ddrSizeGb <= boundaries[BOUNDARY_INDEX_FIRST]) {
        return ImageMemTier::TIER_1;
    }
    if (ddrSizeGb <= boundaries[BOUNDARY_INDEX_SECOND]) {
        return ImageMemTier::TIER_2;
    }
    if (ddrSizeGb <= boundaries[BOUNDARY_INDEX_THIRD]) {
        return ImageMemTier::TIER_3;
    }
    return ImageMemTier::TIER_4;
}

const TierMatrix& GetBuiltInMatrix(ImageMemTier tier, DeviceType deviceType)
{
    // PHONE/TABLET/TWO_IN_ONE use the DEFAULT matrix (tier-based).
    // Other forms (TV/CAR/WATCH/WEARABLE/UNKNOWN) use a fully conservative matrix (all false).
    const size_t index = static_cast<size_t>(tier) - TIER_INDEX_MIN;
    switch (deviceType) {
        case DeviceType::PHONE:
        case DeviceType::TABLET:
        case DeviceType::TWO_IN_ONE:
            return DEFAULT_TIER_MATRIX[index];
        default:
            return WATCH_TIER_MATRIX[index];
    }
}

const char* DeviceTypeToFormString(DeviceType type)
{
    switch (type) {
        case DeviceType::PHONE:
            return "phone";
        case DeviceType::TABLET:
            return "tablet";
        case DeviceType::TWO_IN_ONE:
            return "2in1";
        case DeviceType::TV:
            return "tv";
        case DeviceType::WATCH:
            return "watch";
        case DeviceType::CAR:
            return "car";
        case DeviceType::WEARABLE:
            return "wearable";
        default:
            return "unknown";
    }
}

std::once_flag g_imageMemStrategyOnceFlag;
std::unique_ptr<ImageMemoryStrategy> g_imageMemStrategyInstance;

std::string RawParamOrDash(const std::string& key)
{
    const auto raw = SystemProperties::GetImageMemStrategyParam(key);
    return raw.empty() ? "-" : raw;
}
} // namespace

void ImageMemoryStrategy::CreateInstance()
{
    g_imageMemStrategyInstance.reset(new ImageMemoryStrategy());
}

ImageMemoryStrategy& ImageMemoryStrategy::GetInstance()
{
    std::call_once(g_imageMemStrategyOnceFlag, []() { ImageMemoryStrategy::CreateInstance(); });
    return *g_imageMemStrategyInstance;
}

void ImageMemoryStrategy::ResetForTest()
{
    // test-only: direct replacement; unit tests run single-threaded
    CreateInstance();
}

ImageMemoryStrategy::ImageMemoryStrategy()
{
    boundaries_ = ParseTierBoundaries(SystemProperties::GetImageMemStrategyParam(TIER_BOUNDARIES_KEY));
    ddrSizeGb_ = SystemProperties::GetBootVendorDdrSize();
    tier_ = IdentifyTier(ddrSizeGb_, boundaries_);
    deviceType_ = SystemProperties::GetDeviceType();

    const auto& matrix = GetBuiltInMatrix(tier_, deviceType_);
    const auto tierIndex = std::to_string(static_cast<int32_t>(tier_));

    const auto recycleOverrideRaw = SystemProperties::GetImageMemStrategyParam(
        std::string(RECYCLE_OVERRIDE_KEY_PREFIX) + tierIndex);
    const auto navOverrideRaw = SystemProperties::GetImageMemStrategyParam(
        std::string(NAV_RECYCLE_OVERRIDE_KEY_PREFIX) + tierIndex);
    const auto yuvOverrideRaw = SystemProperties::GetImageMemStrategyParam(
        std::string(YUV_OVERRIDE_KEY_PREFIX) + tierIndex);
    const auto legacyRecycle = ParseBoolTriState(
        LEGACY_RECYCLE_KEY, SystemProperties::GetImageMemStrategyParam(LEGACY_RECYCLE_KEY));
    const auto legacyNavRecycle = ParseBoolTriState(
        LEGACY_NAV_RECYCLE_KEY, SystemProperties::GetImageMemStrategyParam(LEGACY_NAV_RECYCLE_KEY));
    const auto legacyYuv = ParseBoolTriState(
        LEGACY_YUV_KEY, SystemProperties::GetImageMemStrategyParam(LEGACY_YUV_KEY));

    // legacy explicit > per-tier override > tier matrix default
    invisibleRecycleEnabled_ = TriStateValue(legacyRecycle,
        TriStateValue(ParseBoolTriState(RECYCLE_OVERRIDE_KEY_PREFIX, recycleOverrideRaw),
            matrix.invisibleRecycleEnabled));
    navRecycleEnabled_ = TriStateValue(legacyNavRecycle,
        TriStateValue(ParseBoolTriState(NAV_RECYCLE_OVERRIDE_KEY_PREFIX, navOverrideRaw),
            matrix.navRecycleEnabled));
    yuvDecodeEnabled_ = TriStateValue(legacyYuv,
        TriStateValue(ParseBoolTriState(YUV_OVERRIDE_KEY_PREFIX, yuvOverrideRaw),
            matrix.yuvDecodeEnabled));
    TAG_LOGI(AceLogTag::ACE_IMAGE, "ImageMemStrategy initialized, %{public}s", GetDumpInfo().c_str());
}

std::string ImageMemoryStrategy::GetDumpInfo() const
{
    return std::string("ImageMemStrategyTier:").append(std::to_string(static_cast<int32_t>(tier_)))
        .append(", recycleEnabled:")
        .append(invisibleRecycleEnabled_ ? "true" : "false")
        .append(", navRecycleEnabled:")
        .append(navRecycleEnabled_ ? "true" : "false")
        .append(", yuvDecodeEnabled:")
        .append(yuvDecodeEnabled_ ? "true" : "false")
        .append(", form:")
        .append(DeviceTypeToFormString(deviceType_));
}

void ImageMemoryStrategy::DumpStrategyInfo() const
{
    auto& dumpLog = DumpLog::GetInstance();
    const std::string form(DeviceTypeToFormString(deviceType_));
    dumpLog.Print("------------ImageMemStrategy------------");
    dumpLog.Print("form: " + form);
    dumpLog.Print("ddrSize(GB): " + std::to_string(ddrSizeGb_));
    dumpLog.Print("tier: " + std::to_string(static_cast<int32_t>(tier_)));
    dumpLog.Print("tierBoundaries(injected): " + RawParamOrDash(TIER_BOUNDARIES_KEY));
    dumpLog.Print("tierBoundaries(effective): " + std::to_string(boundaries_[BOUNDARY_INDEX_FIRST]) + "," +
                  std::to_string(boundaries_[BOUNDARY_INDEX_SECOND]) + "," +
                  std::to_string(boundaries_[BOUNDARY_INDEX_THIRD]));

    std::string matrixLine = "matrix(" + form + "):";
    for (int32_t tierIndex = TIER_INDEX_MIN; tierIndex <= TIER_INDEX_MAX; ++tierIndex) {
        const auto& matrix = GetBuiltInMatrix(static_cast<ImageMemTier>(tierIndex), deviceType_);
        matrixLine.append(" tier")
            .append(std::to_string(tierIndex))
            .append("{recycle:")
            .append(matrix.invisibleRecycleEnabled ? "true" : "false")
            .append(",nav:")
            .append(matrix.navRecycleEnabled ? "true" : "false")
            .append(",yuv:")
            .append(matrix.yuvDecodeEnabled ? "true" : "false")
            .append("}");
    }
    dumpLog.Print(matrixLine);

    for (int32_t tierIndex = TIER_INDEX_MIN; tierIndex <= TIER_INDEX_MAX; ++tierIndex) {
        const auto index = std::to_string(tierIndex);
        dumpLog.Print("tierOverride[" + index + "]: recycle.enabled(" +
                      RawParamOrDash(std::string(RECYCLE_OVERRIDE_KEY_PREFIX) + index) + "), nav.recycle.enabled(" +
                      RawParamOrDash(std::string(NAV_RECYCLE_OVERRIDE_KEY_PREFIX) + index) + "), yuv.decode.enabled(" +
                      RawParamOrDash(std::string(YUV_OVERRIDE_KEY_PREFIX) + index) + ")");
    }
    dumpLog.Print("legacySwitch: " + std::string(LEGACY_RECYCLE_KEY) + "(" + RawParamOrDash(LEGACY_RECYCLE_KEY) +
                  "), " + std::string(LEGACY_NAV_RECYCLE_KEY) + "(" + RawParamOrDash(LEGACY_NAV_RECYCLE_KEY) +
                  "), " + std::string(LEGACY_YUV_KEY) + "(" + RawParamOrDash(LEGACY_YUV_KEY) + ")");
    dumpLog.Print("effective: recycleEnabled:" + std::string(invisibleRecycleEnabled_ ? "true" : "false") +
                  ", navRecycleEnabled:" + std::string(navRecycleEnabled_ ? "true" : "false") +
                  ", yuvDecodeEnabled:" + std::string(yuvDecodeEnabled_ ? "true" : "false"));
    dumpLog.Print("dumpPayload: " + GetDumpInfo());
}
} // namespace OHOS::Ace::NG
