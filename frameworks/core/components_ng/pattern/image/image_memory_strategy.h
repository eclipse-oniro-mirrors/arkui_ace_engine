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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_IMAGE_IMAGE_MEMORY_STRATEGY_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_IMAGE_IMAGE_MEMORY_STRATEGY_H

#include <array>
#include <cstdint>
#include <string>

#include "base/utils/device_type.h"

namespace OHOS::Ace::NG {

// Image memory tier resolved from device DDR size, device type and configurable
// tier boundaries (const.arkui.image.mem.strategy.tier.boundaries, default "6,8,12").
// TIER_1 targets lowest-DDR devices with the most aggressive image recycling.
enum class ImageMemTier : int32_t {
    TIER_1 = 1,
    TIER_2 = 2,
    TIER_3 = 3,
    TIER_4 = 4,
};

// tier and boundary constants
constexpr size_t BOUNDARY_COUNT = 3;
constexpr size_t TIER_COUNT = 4;

// Per-tier resolved strategy of image recycling features.
// Resolution order for each feature:
//   legacy explicit switch > per-tier const override > tier matrix default > built-in default.
// All inputs are read once on first access and never change afterwards;
// use ResetForTest() in unit tests only.
class ImageMemoryStrategy {
public:
    static ImageMemoryStrategy& GetInstance();
    static void ResetForTest();

    ImageMemTier GetTier() const
    {
        return tier_;
    }

    bool IsInvisibleImageRecycleEnabled() const
    {
        return invisibleRecycleEnabled_;
    }

    bool IsNavigationImageRecycleEnabled() const
    {
        return navRecycleEnabled_;
    }

    bool IsYUVDecodeEnabled() const
    {
        return yuvDecodeEnabled_;
    }

    std::string GetDumpInfo() const;

    // Multi-line full-configuration dump for the pipeline dump parameter
    // "-imagememstrategy": form, ddr, tier, injected/effective boundaries,
    // per-tier matrix, per-tier const overrides, legacy switches and effective values.
    void DumpStrategyInfo() const;

private:
    ImageMemoryStrategy();
    static void CreateInstance();

    ImageMemTier tier_ = ImageMemTier::TIER_4;
    DeviceType deviceType_ = DeviceType::UNKNOWN;
    int32_t ddrSizeGb_ = 0;
    std::array<int32_t, BOUNDARY_COUNT> boundaries_ = {};
    bool invisibleRecycleEnabled_ = false;
    bool navRecycleEnabled_ = false;
    bool yuvDecodeEnabled_ = false;
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_IMAGE_IMAGE_MEMORY_STRATEGY_H
