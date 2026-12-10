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

/**
 * @file image_memory_strategy_test.cpp
 * @brief ImageMemoryStrategy unit tests
 * Covers tier identification, default matrix, parameter injection, illegal values, priority chain, and dump output via
 * mock parameter injection.
 */

#include <memory>
#include <sstream>

#include "image_base.h"

#include "base/log/dump_log.h"
#include "core/components_ng/pattern/image/image_memory_strategy.h"

namespace OHOS::Ace::NG {
namespace {
constexpr char TIER_BOUNDARIES_KEY[] = "const.arkui.image.mem.strategy.tier.boundaries";
constexpr char RECYCLE_OVERRIDE_PREFIX[] = "const.arkui.image.mem.strategy.recycle.enabled.tier";
constexpr char NAV_RECYCLE_OVERRIDE_PREFIX[] = "const.arkui.image.mem.strategy.nav.recycle.enabled.tier";
constexpr char YUV_OVERRIDE_PREFIX[] = "const.arkui.image.mem.strategy.yuv.decode.enabled.tier";
constexpr char LEGACY_RECYCLE_KEY[] = "persist.ace.recycle.image.enabled";
constexpr char LEGACY_NAV_RECYCLE_KEY[] = "const.arkui.recycle.navigation.image.enable";
constexpr char LEGACY_YUV_KEY[] = "persist.ace.yuv.decode.enabled";
} // namespace

class ImageMemoryStrategyTest : public testing::Test {
public:
    void SetUp() override
    {
        originDdrSize_ = SystemProperties::bootVendorDdrSize_;
        MockSystemProperties::g_imageMemStrategyParams.clear();
        ImageMemoryStrategy::ResetForTest();
    }

    void TearDown() override
    {
        SystemProperties::bootVendorDdrSize_ = originDdrSize_;
        SystemProperties::SetDeviceType(DeviceType::PHONE);
        MockSystemProperties::g_imageMemStrategyParams.clear();
        ImageMemoryStrategy::ResetForTest();
    }

    static void SetDdr(int32_t ddrSizeGb)
    {
        SystemProperties::bootVendorDdrSize_ = ddrSizeGb;
        ImageMemoryStrategy::ResetForTest();
    }

    static void SetParam(const std::string& key, const std::string& value)
    {
        MockSystemProperties::g_imageMemStrategyParams[key] = value;
        ImageMemoryStrategy::ResetForTest();
    }

    static void SetForm(DeviceType type)
    {
        SystemProperties::SetDeviceType(type);
        ImageMemoryStrategy::ResetForTest();
    }

private:
    static int32_t originDdrSize_;
};

int32_t ImageMemoryStrategyTest::originDdrSize_ = 12;

// tier identification by device DDR with default boundaries [6,8,12].
// Equal boundary values fall into the lower tier.
HWTEST_F(ImageMemoryStrategyTest, IdentifyTierByDdr001, TestSize.Level1)
{
    struct TierCase {
        int32_t ddrSizeGb;
        ImageMemTier expectedTier;
    };
    const TierCase cases[] = {
        { 0, ImageMemTier::TIER_1 },
        { 4, ImageMemTier::TIER_1 },
        { 6, ImageMemTier::TIER_1 }, // equal boundary: 6 <= 6 -> TIER_1
        { 7, ImageMemTier::TIER_2 },
        { 8, ImageMemTier::TIER_2 }, // equal boundary: 8 <= 8 -> TIER_2
        { 9, ImageMemTier::TIER_3 },
        { 12, ImageMemTier::TIER_3 }, // equal boundary: 12 <= 12 -> TIER_3
        { 13, ImageMemTier::TIER_4 },
        { 64, ImageMemTier::TIER_4 },
    };
    for (const auto& item : cases) {
        SetDdr(item.ddrSizeGb);
        EXPECT_EQ(ImageMemoryStrategy::GetInstance().GetTier(), item.expectedTier)
            << "ddr=" << item.ddrSizeGb << " expect tier=" << static_cast<int32_t>(item.expectedTier);
    }
}

// injected tier boundaries change tier identification.
HWTEST_F(ImageMemoryStrategyTest, IdentifyTierWithInjectedBoundaries002, TestSize.Level1)
{
    SetParam(TIER_BOUNDARIES_KEY, "4,6,8");
    struct TierCase {
        int32_t ddrSizeGb;
        ImageMemTier expectedTier;
    };
    const TierCase cases[] = {
        { 3, ImageMemTier::TIER_1 },
        { 4, ImageMemTier::TIER_1 }, // equal -> lower tier
        { 5, ImageMemTier::TIER_2 },
        { 8, ImageMemTier::TIER_3 },
        { 9, ImageMemTier::TIER_4 },
    };
    for (const auto& item : cases) {
        SetDdr(item.ddrSizeGb);
        EXPECT_EQ(ImageMemoryStrategy::GetInstance().GetTier(), item.expectedTier)
            << "boundaries=4,6,8 ddr=" << item.ddrSizeGb;
    }
}

// without any parameter injection, built-in default matrix applies
// per tier; navRecycleEnabled defaults to false for all tiers.
HWTEST_F(ImageMemoryStrategyTest, DefaultMatrixPerTier003, TestSize.Level1)
{
    struct MatrixCase {
        int32_t ddrSizeGb;
        ImageMemTier expectedTier;
        bool recycleEnabled;
        bool navRecycleEnabled;
        bool yuvDecodeEnabled;
    };
    const MatrixCase cases[] = {
        { 4, ImageMemTier::TIER_1, true, true, true },
        { 7, ImageMemTier::TIER_2, true, false, true },
        { 10, ImageMemTier::TIER_3, false, false, false },
        { 16, ImageMemTier::TIER_4, false, false, false }, // legacy equivalent
    };
    for (const auto& item : cases) {
        SetDdr(item.ddrSizeGb);
        auto& strategy = ImageMemoryStrategy::GetInstance();
        EXPECT_EQ(strategy.GetTier(), item.expectedTier) << "ddr=" << item.ddrSizeGb;
        EXPECT_EQ(strategy.IsInvisibleImageRecycleEnabled(), item.recycleEnabled) << "ddr=" << item.ddrSizeGb;
        EXPECT_EQ(strategy.IsNavigationImageRecycleEnabled(), item.navRecycleEnabled) << "ddr=" << item.ddrSizeGb;
        EXPECT_EQ(strategy.IsYUVDecodeEnabled(), item.yuvDecodeEnabled) << "ddr=" << item.ddrSizeGb;
    }
}

// illegal boundary or boolean values are ignored, built-in defaults apply.
HWTEST_F(ImageMemoryStrategyTest, IllegalValuesFallback004, TestSize.Level1)
{
    const std::string illegalBoundaries[] = {
        "8,6,12",   // not ascending
        "0,6,8",    // non-positive
        "-1,6,8",   // negative
        "a,6,8",    // non-numeric
        "6,8",      // wrong segment count
        "6,8,12,16" // wrong segment count
    };
    for (const auto& raw : illegalBoundaries) {
        SetParam(TIER_BOUNDARIES_KEY, raw);
        SetDdr(7); // default boundaries [6,8,12]: 7 -> TIER_2 (matrix true/false/true)
        auto& strategy = ImageMemoryStrategy::GetInstance();
        EXPECT_EQ(strategy.GetTier(), ImageMemTier::TIER_2) << "illegal boundaries=" << raw;
        EXPECT_TRUE(strategy.IsInvisibleImageRecycleEnabled()) << "illegal boundaries=" << raw;
        EXPECT_FALSE(strategy.IsNavigationImageRecycleEnabled()) << "illegal boundaries=" << raw;
    }
    // illegal boolean override ignored, matrix default (TIER_3: false/false/false) applies
    SetDdr(10);
    SetParam(std::string(RECYCLE_OVERRIDE_PREFIX) + "3", "yes");
    SetParam(std::string(NAV_RECYCLE_OVERRIDE_PREFIX) + "3", "1");
    auto& strategy = ImageMemoryStrategy::GetInstance();
    EXPECT_FALSE(strategy.IsInvisibleImageRecycleEnabled());
    EXPECT_FALSE(strategy.IsNavigationImageRecycleEnabled());
}

// per-tier override parameter beats tier matrix default.
HWTEST_F(ImageMemoryStrategyTest, TierOverrideParams005, TestSize.Level1)
{
    SetDdr(10); // TIER_3, matrix default false/false/false
    SetParam(std::string(RECYCLE_OVERRIDE_PREFIX) + "3", "true");
    SetParam(std::string(NAV_RECYCLE_OVERRIDE_PREFIX) + "3", "true");
    SetParam(std::string(YUV_OVERRIDE_PREFIX) + "3", "true");
    auto& strategy = ImageMemoryStrategy::GetInstance();
    EXPECT_TRUE(strategy.IsInvisibleImageRecycleEnabled());
    EXPECT_TRUE(strategy.IsNavigationImageRecycleEnabled());
    EXPECT_TRUE(strategy.IsYUVDecodeEnabled());
}

// YUV decode per-tier override: TIER_1 matrix default true, override to false.
HWTEST_F(ImageMemoryStrategyTest, YuvDecodeOverride010, TestSize.Level1)
{
    SetDdr(4); // TIER_1, matrix default true/true/true
    SetParam(std::string(YUV_OVERRIDE_PREFIX) + "1", "false");
    auto& strategy = ImageMemoryStrategy::GetInstance();
    EXPECT_TRUE(strategy.IsInvisibleImageRecycleEnabled());
    EXPECT_TRUE(strategy.IsNavigationImageRecycleEnabled());
    EXPECT_FALSE(strategy.IsYUVDecodeEnabled());
}

// YUV decode legacy priority: persist.ace.yuv.decode.enabled beats matrix default and per-tier override.
HWTEST_F(ImageMemoryStrategyTest, YuvDecodeLegacyPriority011, TestSize.Level1)
{
    SetDdr(4); // TIER_1, matrix default true
    SetParam(LEGACY_YUV_KEY, "false");
    EXPECT_FALSE(ImageMemoryStrategy::GetInstance().IsYUVDecodeEnabled());

    SetParam(std::string(YUV_OVERRIDE_PREFIX) + "1", "true");
    EXPECT_FALSE(ImageMemoryStrategy::GetInstance().IsYUVDecodeEnabled());

    SetDdr(16); // TIER_4, matrix default false
    SetParam(LEGACY_YUV_KEY, "true");
    EXPECT_TRUE(ImageMemoryStrategy::GetInstance().IsYUVDecodeEnabled());
}

// legacy explicit switch beats tier matrix default and per-tier override.
HWTEST_F(ImageMemoryStrategyTest, LegacyExplicitPriority006, TestSize.Level1)
{
    // legacy explicit false beats TIER_1 matrix default true
    SetDdr(4);
    SetParam(LEGACY_RECYCLE_KEY, "false");
    EXPECT_FALSE(ImageMemoryStrategy::GetInstance().IsInvisibleImageRecycleEnabled());

    // legacy explicit false also beats per-tier override true
    SetParam(std::string(RECYCLE_OVERRIDE_PREFIX) + "1", "true");
    EXPECT_FALSE(ImageMemoryStrategy::GetInstance().IsInvisibleImageRecycleEnabled());

    // legacy explicit true beats TIER_4 nav matrix default false
    SetDdr(16);
    SetParam(LEGACY_NAV_RECYCLE_KEY, "true");
    EXPECT_TRUE(ImageMemoryStrategy::GetInstance().IsNavigationImageRecycleEnabled());

    // legacy explicit false beats TIER_1 nav matrix true-override-true chain
    SetDdr(4);
    SetParam(LEGACY_NAV_RECYCLE_KEY, "false");
    SetParam(std::string(NAV_RECYCLE_OVERRIDE_PREFIX) + "1", "true");
    EXPECT_FALSE(ImageMemoryStrategy::GetInstance().IsNavigationImageRecycleEnabled());
}

// dump payload carries tier and both effective values.
HWTEST_F(ImageMemoryStrategyTest, DumpInfoContent007, TestSize.Level1)
{
    SetDdr(7); // TIER_2, true/false/true
    auto dumpInfo = ImageMemoryStrategy::GetInstance().GetDumpInfo();
    EXPECT_NE(dumpInfo.find("ImageMemStrategyTier:2"), std::string::npos) << dumpInfo;
    EXPECT_NE(dumpInfo.find("recycleEnabled:true"), std::string::npos) << dumpInfo;
    EXPECT_NE(dumpInfo.find("navRecycleEnabled:false"), std::string::npos) << dumpInfo;

    SetDdr(16); // TIER_4, false/false/false
    dumpInfo = ImageMemoryStrategy::GetInstance().GetDumpInfo();
    EXPECT_NE(dumpInfo.find("ImageMemStrategyTier:4"), std::string::npos) << dumpInfo;
    EXPECT_NE(dumpInfo.find("recycleEnabled:false"), std::string::npos) << dumpInfo;
    EXPECT_NE(dumpInfo.find("navRecycleEnabled:false"), std::string::npos) << dumpInfo;
}

// instance is stable within a run and re-resolves after ResetForTest.
HWTEST_F(ImageMemoryStrategyTest, InstanceStableAndResettable008, TestSize.Level1)
{
    auto& first = ImageMemoryStrategy::GetInstance();
    auto& second = ImageMemoryStrategy::GetInstance();
    EXPECT_EQ(&first, &second);
    EXPECT_EQ(first.GetTier(), second.GetTier());
    SetDdr(4); // ResetForTest inside SetDdr re-resolves to TIER_1
    EXPECT_EQ(ImageMemoryStrategy::GetInstance().GetTier(), ImageMemTier::TIER_1);
}

// PHONE/TABLET/TWO_IN_ONE use the DEFAULT matrix (tier-based).
// navRecycleEnabled defaults to true only for TIER_1 (<=6GB), false for other tiers.
HWTEST_F(ImageMemoryStrategyTest, FormMatrixTabletAndPc001, TestSize.Level1)
{
    const DeviceType forms[] = { DeviceType::TABLET, DeviceType::TWO_IN_ONE };
    const int32_t tierDdrs[] = { 4, 7, 10, 16 }; // one ddr per tier with boundaries [6,8,12]
    const ImageMemTier expectedTiers[] = { ImageMemTier::TIER_1, ImageMemTier::TIER_2,
        ImageMemTier::TIER_3, ImageMemTier::TIER_4 };
    const bool expectedRecycle[] = { true, true, false, false };
    const bool expectedNav[] = { true, false, false, false };
    const bool expectedYuv[] = { true, true, false, false };
    for (auto form : forms) {
        for (size_t i = 0; i < sizeof(tierDdrs) / sizeof(tierDdrs[0]); ++i) {
            SetForm(form);
            SetDdr(tierDdrs[i]);
            auto& strategy = ImageMemoryStrategy::GetInstance();
            EXPECT_EQ(strategy.GetTier(), expectedTiers[i]);
            EXPECT_EQ(strategy.IsInvisibleImageRecycleEnabled(), expectedRecycle[i]);
            EXPECT_EQ(strategy.IsNavigationImageRecycleEnabled(), expectedNav[i]);
            EXPECT_EQ(strategy.IsYUVDecodeEnabled(), expectedYuv[i]);
            const auto dumpInfo = strategy.GetDumpInfo();
            EXPECT_NE(dumpInfo.find(form == DeviceType::TABLET ? "form:tablet" : "form:2in1"),
                std::string::npos) << dumpInfo;
        }
    }
}

// Other forms (WATCH/TV/CAR/WEARABLE/UNKNOWN) use a fully conservative matrix (all false).
HWTEST_F(ImageMemoryStrategyTest, FormMatrixOtherForms004, TestSize.Level1)
{
    const DeviceType forms[] = { DeviceType::WATCH, DeviceType::TV, DeviceType::CAR,
        DeviceType::WEARABLE, DeviceType::UNKNOWN };
    const int32_t tierDdrs[] = { 4, 7, 10, 16 };
    const ImageMemTier expectedTiers[] = { ImageMemTier::TIER_1, ImageMemTier::TIER_2,
        ImageMemTier::TIER_3, ImageMemTier::TIER_4 };
    for (auto form : forms) {
        for (size_t i = 0; i < sizeof(tierDdrs) / sizeof(tierDdrs[0]); ++i) {
            SetForm(form);
            SetDdr(tierDdrs[i]);
            auto& strategy = ImageMemoryStrategy::GetInstance();
            EXPECT_EQ(strategy.GetTier(), expectedTiers[i]);
            EXPECT_FALSE(strategy.IsInvisibleImageRecycleEnabled());
            EXPECT_FALSE(strategy.IsNavigationImageRecycleEnabled());
            EXPECT_FALSE(strategy.IsYUVDecodeEnabled());
        }
    }
}

// PHONE keeps the exact upstream behavior (DEFAULT matrix + dump form field).
HWTEST_F(ImageMemoryStrategyTest, FormRegressionPhone002, TestSize.Level1)
{
    struct MatrixCase {
        int32_t ddrSizeGb;
        bool recycleEnabled;
        bool navRecycleEnabled;
        bool yuvDecodeEnabled;
    };
    const MatrixCase cases[] = {
        { 4, true, true, true },    // TIER_1
        { 7, true, false, true },   // TIER_2
        { 10, false, false, false }, // TIER_3
        { 16, false, false, false }, // TIER_4
    };
    SetForm(DeviceType::PHONE);
    for (const auto& item : cases) {
        SetDdr(item.ddrSizeGb);
        auto& strategy = ImageMemoryStrategy::GetInstance();
        EXPECT_EQ(strategy.IsInvisibleImageRecycleEnabled(), item.recycleEnabled);
        EXPECT_EQ(strategy.IsNavigationImageRecycleEnabled(), item.navRecycleEnabled);
        EXPECT_EQ(strategy.IsYUVDecodeEnabled(), item.yuvDecodeEnabled);
    }
    SetDdr(16);
    const auto dumpInfo = ImageMemoryStrategy::GetInstance().GetDumpInfo();
    EXPECT_NE(dumpInfo.find("form:phone"), std::string::npos) << dumpInfo;
    // upstream dump prefix contract preserved
    EXPECT_NE(dumpInfo.find("ImageMemStrategyTier:4"), std::string::npos) << dumpInfo;
    EXPECT_NE(dumpInfo.find("recycleEnabled:false"), std::string::npos) << dumpInfo;
    EXPECT_NE(dumpInfo.find("navRecycleEnabled:false"), std::string::npos) << dumpInfo;
    EXPECT_NE(dumpInfo.find("yuvDecodeEnabled:false"), std::string::npos) << dumpInfo;
}

// upstream tier keys and legacy switches keep working on PC/PAD forms.
HWTEST_F(ImageMemoryStrategyTest, FormInjectionOnTabletAndPc003, TestSize.Level1)
{
    // tier override beats TABLET conservative default (false)
    SetForm(DeviceType::TABLET);
    SetDdr(4);
    SetParam(std::string(RECYCLE_OVERRIDE_PREFIX) + "1", "true");
    EXPECT_TRUE(ImageMemoryStrategy::GetInstance().IsInvisibleImageRecycleEnabled());

    // legacy explicit switch beats TWO_IN_ONE conservative default (false)
    SetForm(DeviceType::TWO_IN_ONE);
    SetDdr(16);
    SetParam(LEGACY_NAV_RECYCLE_KEY, "true");
    EXPECT_TRUE(ImageMemoryStrategy::GetInstance().IsNavigationImageRecycleEnabled());

    // injected boundaries change tier identification on PC form as well
    SetForm(DeviceType::TWO_IN_ONE);
    SetParam(TIER_BOUNDARIES_KEY, "4,6,8");
    SetDdr(5);
    EXPECT_EQ(ImageMemoryStrategy::GetInstance().GetTier(), ImageMemTier::TIER_2);
}

// the "-imagememstrategy" dump parameter payload carries
// form, ddr, tier, injected/effective boundaries, per-tier matrix, tier overrides and
// all effective values in one command.
HWTEST_F(ImageMemoryStrategyTest, DumpStrategyInfo009, TestSize.Level1)
{
    SetForm(DeviceType::PHONE);
    SetDdr(10); // TIER_3: matrix default false/false/false
    SetParam(std::string(RECYCLE_OVERRIDE_PREFIX) + "3", "true");
    SetParam(std::string(NAV_RECYCLE_OVERRIDE_PREFIX) + "3", "true");
    auto& strategy = ImageMemoryStrategy::GetInstance();

    auto dumpFile = std::make_unique<std::ostringstream>();
    auto* dumpContent = dumpFile.get();
    DumpLog::GetInstance().SetDumpFile(std::move(dumpFile));
    strategy.DumpStrategyInfo();

    const std::string content = dumpContent->str();
    EXPECT_NE(content.find("------------ImageMemStrategy------------"), std::string::npos) << content;
    EXPECT_NE(content.find("form: phone"), std::string::npos) << content;
    EXPECT_NE(content.find("ddrSize(GB): 10"), std::string::npos) << content;
    EXPECT_NE(content.find("tier: 3"), std::string::npos) << content;
    EXPECT_NE(content.find("tierBoundaries(injected): -"), std::string::npos) << content;
    EXPECT_NE(content.find("tierBoundaries(effective): 6,8,12"), std::string::npos) << content;
    EXPECT_NE(content.find("matrix(phone): tier1{recycle:true,nav:true,yuv:true} "
                           "tier2{recycle:true,nav:false,yuv:true} "
                           "tier3{recycle:false,nav:false,yuv:false} "
                           "tier4{recycle:false,nav:false,yuv:false}"),
        std::string::npos) << content;
    EXPECT_NE(content.find("tierOverride[3]: recycle.enabled(true), nav.recycle.enabled(true), yuv.decode.enabled(-)"),
        std::string::npos) << content;
    EXPECT_NE(content.find("effective: recycleEnabled:true, navRecycleEnabled:true, yuvDecodeEnabled:false"),
        std::string::npos) << content;
    EXPECT_NE(content.find("ImageMemStrategyTier:3"), std::string::npos) << content;
}

} // namespace OHOS::Ace::NG
