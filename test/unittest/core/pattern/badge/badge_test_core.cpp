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

#include "gtest/gtest.h"

#define protected public
#define private public

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/badge/badge_theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/components_ng/pattern/badge/badge_layout_property.h"
#include "core/components_ng/pattern/badge/badge_model_ng.h"
#include "core/components_ng/pattern/badge/badge_pattern.h"
#include "core/components_ng/pattern/root/root_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {

class BadgeTestCore : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        auto badgeTheme = BadgeTheme::Builder().Build(nullptr);
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(badgeTheme));
        EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(badgeTheme));
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }

    static void TearDownTestCase()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

/**
 * @tc.name: CreateModelUsesThemeDefaults001
 * @tc.desc: An empty JS badge uses theme placement and sizing and has no numeric or text content.
 * @tc.type: FUNC
 */
HWTEST_F(BadgeTestCore, CreateModelUsesThemeDefaults001, TestSize.Level1)
{
    auto theme = MockPipelineContext::GetCurrent()->GetTheme<BadgeTheme>();
    ASSERT_NE(theme, nullptr);
    BadgeParameters parameters;
    const bool previousConfigChange = g_isConfigChangePerform;
    g_isConfigChangePerform = false;
    BadgeModelNG::CreateModel(parameters);
    auto node = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    g_isConfigChangePerform = previousConfigChange;

    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->GetTag(), V2::BADGE_ETS_TAG);
    auto layout = node->GetLayoutProperty<BadgeLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    EXPECT_FALSE(layout->HasBadgeCount());
    EXPECT_FALSE(layout->HasBadgeValue());
    EXPECT_EQ(layout->GetBadgeMaxCount(), theme->GetMaxCount());
    EXPECT_EQ(layout->GetBadgePosition(), theme->GetBadgePosition());
    EXPECT_EQ(layout->GetBadgePositionX(), theme->GetBadgePositionX());
    EXPECT_EQ(layout->GetBadgePositionY(), theme->GetBadgePositionY());
    EXPECT_EQ(layout->GetIsPositionXy(), theme->GetIsPositionXy());
    EXPECT_EQ(layout->GetBadgeFontSize(), theme->GetBadgeFontSize());
    EXPECT_EQ(layout->GetBadgeCircleSize(), theme->GetBadgeCircleSize());
    EXPECT_TRUE(layout->GetFontSizeIsDefault());
    EXPECT_TRUE(layout->GetBadgeSizeIsDefault());
}

/**
 * @tc.name: CreateModelPreservesCoordinatePlacement001
 * @tc.desc: A numeric JS badge preserves explicit coordinates, style, and user override flags.
 * @tc.type: FUNC
 */
HWTEST_F(BadgeTestCore, CreateModelPreservesCoordinatePlacement001, TestSize.Level1)
{
    constexpr int count = 24;
    constexpr int maxCount = 9;
    constexpr Dimension positionX = 6.0_vp;
    constexpr Dimension positionY = 12.0_vp;
    constexpr Dimension fontSize = 14.0_vp;
    constexpr Dimension badgeSize = 20.0_vp;
    BadgeParameters parameters;
    parameters.badgeCount = count;
    parameters.badgeMaxCount = maxCount;
    parameters.badgePositionX = positionX;
    parameters.badgePositionY = positionY;
    parameters.isPositionXy = true;
    parameters.badgeFontSize = fontSize;
    parameters.badgeCircleSize = badgeSize;
    parameters.badgeColor = Color::RED;
    parameters.badgePositionXByUser = true;
    parameters.badgePositionYByUser = true;
    const bool previousConfigChange = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    BadgeModelNG::CreateModel(parameters, false, false);
    auto node = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    g_isConfigChangePerform = previousConfigChange;

    ASSERT_NE(node, nullptr);
    auto layout = node->GetLayoutProperty<BadgeLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    EXPECT_FALSE(layout->HasBadgeValue());
    EXPECT_EQ(layout->GetBadgeCount(), count);
    EXPECT_EQ(layout->GetBadgeMaxCount(), maxCount);
    EXPECT_EQ(layout->GetBadgePositionX(), positionX);
    EXPECT_EQ(layout->GetBadgePositionY(), positionY);
    EXPECT_EQ(layout->GetIsPositionXy(), true);
    EXPECT_EQ(layout->GetBadgeFontSize(), fontSize);
    EXPECT_EQ(layout->GetBadgeCircleSize(), badgeSize);
    EXPECT_EQ(layout->GetBadgeColor(), Color::RED);
    EXPECT_FALSE(layout->GetFontSizeIsDefault());
    EXPECT_FALSE(layout->GetBadgeSizeIsDefault());
    EXPECT_EQ(layout->GetBadgePositionXByuser(), true);
    EXPECT_EQ(layout->GetBadgePositionYByuser(), true);
}

/**
 * @tc.name: CreateModelPreservesPresetPlacement001
 * @tc.desc: A text JS badge preserves its value and preset placement.
 * @tc.type: FUNC
 */
HWTEST_F(BadgeTestCore, CreateModelPreservesPresetPlacement001, TestSize.Level1)
{
    const std::string value = "New";
    BadgeParameters parameters;
    parameters.badgeValue = value;
    parameters.badgePosition = static_cast<int>(BadgePosition::LEFT);
    parameters.isPositionXy = false;
    BadgeModelNG::CreateModel(parameters);
    auto node = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());

    ASSERT_NE(node, nullptr);
    auto layout = node->GetLayoutProperty<BadgeLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    EXPECT_EQ(layout->GetBadgeValue(), value);
    EXPECT_FALSE(layout->HasBadgeCount());
    EXPECT_EQ(layout->GetBadgePosition(), BadgePosition::LEFT);
    EXPECT_EQ(layout->GetIsPositionXy(), false);
}

/**
 * @tc.name: CreateRegistersLpxPositionAndStyle001
 * @tc.desc: Badge creation preserves logical-pixel coordinates, font size, circle size, and inner border width.
 * @tc.type: FUNC
 */
HWTEST_F(BadgeTestCore, CreateRegistersLpxPositionAndStyle001, TestSize.Level1)
{
    ScopedViewStackProcessor stack;
    const Dimension x(12.0, DimensionUnit::LPX);
    const Dimension y(16.0, DimensionUnit::LPX);
    const Dimension fontSize(18.0, DimensionUnit::LPX);
    const Dimension circleSize(24.0, DimensionUnit::LPX);
    const Dimension borderWidth(2.0, DimensionUnit::LPX);
    BadgeParameters parameters;
    parameters.isPositionXy = true;
    parameters.badgePositionX = x;
    parameters.badgePositionY = y;
    parameters.badgeFontSize = fontSize;
    parameters.badgeCircleSize = circleSize;
    parameters.badgeBorderWidth = borderWidth;
    BadgeModelNG model;
    model.Create(parameters);
    auto node = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());

    ASSERT_NE(node, nullptr);
    auto layout = node->GetLayoutProperty<BadgeLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    EXPECT_EQ(layout->GetBadgePositionX(), x);
    EXPECT_EQ(layout->GetBadgePositionY(), y);
    EXPECT_EQ(layout->GetBadgeFontSize(), fontSize);
    EXPECT_EQ(layout->GetBadgeCircleSize(), circleSize);
    EXPECT_EQ(layout->GetBadgeBorderWidth(), borderWidth);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_POSITION_X), 1u);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_POSITION_Y), 1u);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_FONT_SIZE), 1u);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_CIRCLE_SIZE), 1u);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_BORDER_WIDTH), 1u);
}

/**
 * @tc.name: SetBadgeParamChangesLpxCoordinateTracking001
 * @tc.desc: JS badge creation tracks LPX coordinates and node updates remove or restore tracking as units change.
 * @tc.type: FUNC
 */
HWTEST_F(BadgeTestCore, SetBadgeParamChangesLpxCoordinateTracking001, TestSize.Level1)
{
    ScopedViewStackProcessor stack;
    const Dimension x(12.0, DimensionUnit::LPX);
    const Dimension y(16.0, DimensionUnit::LPX);
    BadgeParameters parameters;
    parameters.isPositionXy = true;
    parameters.badgePositionX = x;
    parameters.badgePositionY = y;
    BadgeModelNG::CreateModel(parameters);
    auto node = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());

    ASSERT_NE(node, nullptr);
    auto layout = node->GetLayoutProperty<BadgeLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    EXPECT_EQ(layout->GetBadgePositionX(), x);
    EXPECT_EQ(layout->GetBadgePositionY(), y);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_POSITION_X), 1u);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_POSITION_Y), 1u);

    parameters.badgePositionX = 8.0_vp;
    parameters.badgePositionY = 9.0_vp;
    BadgeModelNG::SetBadgeParam(AceType::RawPtr(node), parameters, true, true);
    EXPECT_EQ(layout->GetBadgePositionX(), 8.0_vp);
    EXPECT_EQ(layout->GetBadgePositionY(), 9.0_vp);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_POSITION_X), 0u);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_POSITION_Y), 0u);

    parameters.badgePositionX = x;
    parameters.badgePositionY = y;
    BadgeModelNG::SetBadgeParam(AceType::RawPtr(node), parameters, true, true);
    EXPECT_EQ(layout->GetBadgePositionX(), x);
    EXPECT_EQ(layout->GetBadgePositionY(), y);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_POSITION_X), 1u);
    EXPECT_EQ(node->lpxAttributes_.count(LpxAttribute::LPX_BADGE_POSITION_Y), 1u);
}

} // namespace
} // namespace OHOS::Ace::NG
