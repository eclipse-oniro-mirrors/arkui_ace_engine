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
#include "tabs_test_ng.h"

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"

#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/pattern/divider/divider_render_property.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "ui/base/versions.h"

namespace OHOS::Ace::NG {
class TabsPatternTdd2TestNg : public TabsTestNg {};

/**
 * @tc.name: ApplyStrategyBarOverlapBlurStyleBranches001
 * @tc.desc: Strategy injects SAFE_AREA_PADDING + blur; explicit mode is preserved without injection.
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, ApplyStrategyBarOverlapBlurStyleBranches001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);

    // No explicit overlap + strategy on -> computed becomes SAFE_AREA_PADDING and blur is injected.
    pattern_->strategyEnabled_ = true;
    pattern_->ApplyStrategyBarOverlapBlurStyle();
    EXPECT_EQ(pattern_->GetComputedBarOverlapMode(), BarOverlapMode::SAFE_AREA_PADDING);
    ASSERT_NE(tabBarNode_, nullptr);
    EXPECT_TRUE(tabBarNode_->GetRenderContext()->GetBackBlurStyle().has_value());

    // Explicit STACK mode -> computed follows the property, strategy injection skipped.
    TabsModelNG::SetBarOverlapMode(AceType::RawPtr(frameNode_), BarOverlapMode::STACK);
    pattern_->ApplyStrategyBarOverlapBlurStyle();
    EXPECT_EQ(pattern_->GetComputedBarOverlapMode(), BarOverlapMode::STACK);
}

/**
 * @tc.name: ApplyNonFloatingTabBarTargets001
 * @tc.desc: Hidden targets translate the bar down by tabHeight; shown targets reset translate to 0.
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, ApplyNonFloatingTabBarTargets001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarNode_, nullptr);
    auto rc = tabBarNode_->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    pattern_->isFloatingBar_ = false;

    pattern_->ApplyNonFloatingTabBarHiddenTargets(50.0f);
    ASSERT_TRUE(rc->GetTransformTranslate().has_value());
    EXPECT_DOUBLE_EQ(rc->GetTransformTranslate()->y.Value(), 50.0);

    pattern_->ApplyNonFloatingTabBarShownTargets();
    EXPECT_DOUBLE_EQ(rc->GetTransformTranslate()->y.Value(), 0.0);
}

/**
 * @tc.name: ApplyBottomBarTargetsDelegation001
 * @tc.desc: Non-floating bottom bar delegates to translate targets; keepTabBarInSideBar short-circuits.
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, ApplyBottomBarTargetsDelegation001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto rc = tabBarNode_->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    pattern_->isFloatingBar_ = false;

    pattern_->ApplyBottomBarHiddenTargets(60.0f);
    ASSERT_TRUE(rc->GetTransformTranslate().has_value());
    EXPECT_DOUBLE_EQ(rc->GetTransformTranslate()->y.Value(), 60.0);

    // keepTabBarInSideBar -> ApplyBottomBarShownTargets returns early, translate unchanged.
    layoutProperty_->UpdateKeepTabBarInSideBar(true);
    pattern_->ApplyBottomBarShownTargets();
    EXPECT_DOUBLE_EQ(rc->GetTransformTranslate()->y.Value(), 60.0);
}

/**
 * @tc.name: RunSidebarCollapseSwitchFloatingBarFrame001
 * @tc.desc: toCollapsed shows the bar (translate 0); expand hides it (translate tabHeight).
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, RunSidebarCollapseSwitchFloatingBarFrame001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto rc = tabBarNode_->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    pattern_->isFloatingBar_ = false;

    pattern_->RunSidebarCollapseSwitchFloatingBarFrame(false, 70.0f);
    ASSERT_TRUE(rc->GetTransformTranslate().has_value());
    EXPECT_DOUBLE_EQ(rc->GetTransformTranslate()->y.Value(), 70.0);

    pattern_->RunSidebarCollapseSwitchFloatingBarFrame(true, 70.0f);
    EXPECT_DOUBLE_EQ(rc->GetTransformTranslate()->y.Value(), 0.0);
}

/**
 * @tc.name: StartFloatingTabBarExitAnimCounts001
 * @tc.desc: StartFloatingTabBarExitAnim increments the display-mode animation counter.
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, StartFloatingTabBarExitAnimCounts001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    int32_t before = pattern_->displayModeAnimCount_;
    pattern_->StartFloatingTabBarExitAnim(1.0f, nullptr);
    EXPECT_EQ(pattern_->displayModeAnimCount_, before + 1);
}

/**
 * @tc.name: GetBarMaskColorModeUndefined001
 * @tc.desc: Without a floating style/system material, the bar mask color mode is undefined.
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, GetBarMaskColorModeUndefined001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    EXPECT_FALSE(layoutProperty_->GetBarFloatingStyle().has_value());
    EXPECT_EQ(pattern_->GetBarMaskColorMode(), ColorMode::COLOR_MODE_UNDEFINED);
}

/**
 * @tc.name: HandleColorInvertResetsMode001
 * @tc.desc: HandleColorInvert pushes the (undefined) invert mode onto the tab bar pattern.
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, HandleColorInvertResetsMode001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    tabBarPattern_->SetColorInvertColorMode(ColorMode::DARK);
    pattern_->HandleColorInvert();
    EXPECT_EQ(tabBarPattern_->GetColorInvertColorMode(), ColorMode::COLOR_MODE_UNDEFINED);
}

/**
 * @tc.name: OnThemeScopeUpdateVersionGate001
 * @tc.desc: Below API 26 it returns early; at API 26 it refreshes the divider color from theme.
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, OnThemeScopeUpdateVersionGate001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(dividerRenderProperty_, nullptr);
    auto tabTheme = frameNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);
    dividerRenderProperty_->UpdateDividerColor(Color::RED);

    // Default apiVersion (0) -> version gate returns false, divider color untouched.
    frameNode_->apiVersion_ = 0;
    EXPECT_FALSE(pattern_->OnThemeScopeUpdate(0));
    EXPECT_EQ(dividerRenderProperty_->GetDividerColorValue(), Color::RED);

    // API 26 -> divider color refreshed from theme.
    frameNode_->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX);
    EXPECT_FALSE(pattern_->OnThemeScopeUpdate(0));
    EXPECT_EQ(dividerRenderProperty_->GetDividerColorValue(), tabTheme->GetDividerColor());
}

/**
 * @tc.name: UpdateSideBarIfNeededNonSidebar001
 * @tc.desc: Non-sidebar to non-sidebar transition returns early without creating a sidebar node.
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, UpdateSideBarIfNeededNonSidebar001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    EXPECT_EQ(pattern_->sideBarNode_, nullptr);
    pattern_->UpdateSideBarIfNeeded();
    EXPECT_EQ(pattern_->sideBarNode_, nullptr);
}

/**
 * @tc.name: InitDividerMouseEventCreatesBoth001
 * @tc.desc: With a valid hub and no prior events, both mouse and hover events are created.
 * @tc.type: FUNC
 */
HWTEST_F(TabsPatternTdd2TestNg, InitDividerMouseEventCreatesBoth001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);
    pattern_->hoverEvent_ = nullptr;
    pattern_->dividerMouseEvent_ = nullptr;
    auto inputHub = frameNode_->GetOrCreateInputEventHub();
    ASSERT_NE(inputHub, nullptr);
    pattern_->InitDividerMouseEvent(inputHub);
    EXPECT_TRUE(pattern_->dividerMouseEvent_);
    EXPECT_TRUE(pattern_->hoverEvent_);
}
} // namespace OHOS::Ace::NG
