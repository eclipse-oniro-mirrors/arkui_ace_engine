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
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/dialog/dialog_theme.h"
#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/base/view_abstract.h"
#include "ui/properties/ui_material_enums.h"

namespace OHOS::Ace::NG {
namespace {
RefPtr<Theme> GetVibrancyTheme(ThemeType type)
{
    if (type == TabTheme::TypeId()) {
        auto themeConstants = TestNG::CreateThemeConstants(THEME_PATTERN_TAB);
        return TabTheme::Builder().Build(themeConstants);
    }
    return AceType::MakeRefPtr<DialogTheme>();
}
} // namespace

class TabsVibrancyTddTestNg : public TabsTestNg {
public:
    static void SetUpTestSuite()
    {
        TestNG::SetUpTestSuite();
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            return GetVibrancyTheme(type);
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
                return GetVibrancyTheme(type);
            });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        g_uiMaterialLevel = UiMaterialLevel::EXQUISITE;
    }
    static void TearDownTestSuite()
    {
        g_uiMaterialLevel = UiMaterialLevel::DEFAULT;
        TestNG::TearDownTestSuite();
    }
};

/**
 * @tc.name: TabsVibrancyMode001
 * @tc.desc: Test vibrancyMode is stored in BarFloatingStyleParameters
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create tabs and set BarFloatingStyle with vibrancyMode
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(3);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);

    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::BRIGHTEN;
    layoutProperty->UpdateBarFloatingStyle(style);

    /**
     * @tc.steps: step2. Verify vibrancyMode stored in property
     * @tc.expected: step2. vibrancyMode is BRIGHTEN
     */
    auto barStyle = layoutProperty->GetBarFloatingStyle();
    ASSERT_TRUE(barStyle.has_value());
    ASSERT_TRUE(barStyle->vibrancyMode.has_value());
    EXPECT_EQ(barStyle->vibrancyMode.value(), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: TabsVibrancyMode002
 * @tc.desc: Test vibrancyMode DARKEN stored in BarFloatingStyleParameters
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode002, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);

    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::DARKEN;
    layoutProperty->UpdateBarFloatingStyle(style);

    auto barStyle = layoutProperty->GetBarFloatingStyle();
    ASSERT_TRUE(barStyle.has_value());
    ASSERT_TRUE(barStyle->vibrancyMode.has_value());
    EXPECT_EQ(barStyle->vibrancyMode.value(), VibrancyMode::DARKEN);
}

/**
 * @tc.name: TabsVibrancyMode003
 * @tc.desc: Test UpdateVibrancyModeForIndex applies mode to selected tab
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create tabs with floating bar style and vibrancyMode
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(3);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(tabBarNode_, nullptr);
    ASSERT_NE(tabBarPattern_, nullptr);

    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::BRIGHTEN;
    layoutProperty->UpdateBarFloatingStyle(style);
    tabBarPattern_->SetIsFloatingBar(true);

    /**
     * @tc.steps: step2. Call UpdateVibrancyModeForIndex with index 1
     */
    tabBarPattern_->UpdateVibrancyModeForIndex(1);

    /**
     * @tc.steps: step3. Verify selected tab has vibrancy, others disabled
     * @tc.expected: step3. index 1 has BRIGHTEN, index 0 and 2 have DISABLED
     */
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    auto child1 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    auto child2 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(2));
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    ASSERT_NE(child2, nullptr);

    auto rc0 = child0->GetRenderContext();
    auto rc1 = child1->GetRenderContext();
    auto rc2 = child2->GetRenderContext();
    ASSERT_NE(rc0, nullptr);
    ASSERT_NE(rc1, nullptr);
    ASSERT_NE(rc2, nullptr);

    EXPECT_EQ(rc0->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_TRUE(rc1->HasVibrancyMode());
    EXPECT_EQ(rc1->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
    EXPECT_EQ(rc2->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode004
 * @tc.desc: Test UpdateVibrancyModeForIndex skips when not floating bar
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode004, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);

    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::BRIGHTEN;
    layoutProperty->UpdateBarFloatingStyle(style);
    tabBarPattern_->SetIsFloatingBar(false);

    tabBarPattern_->UpdateVibrancyModeForIndex(0);

    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    auto rc0 = child0->GetRenderContext();
    ASSERT_NE(rc0, nullptr);
    EXPECT_FALSE(rc0->HasVibrancyMode());
}

/**
 * @tc.name: TabsVibrancyMode005
 * @tc.desc: Test ClearVibrancyMode resets all tabs
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode005, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(3);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);

    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::BRIGHTEN;
    layoutProperty->UpdateBarFloatingStyle(style);
    tabBarPattern_->SetIsFloatingBar(true);

    tabBarPattern_->UpdateVibrancyModeForIndex(0);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    auto rc0 = child0->GetRenderContext();
    ASSERT_NE(rc0, nullptr);
    EXPECT_TRUE(rc0->HasVibrancyMode());

    /**
     * @tc.steps: Call ClearVibrancyMode and verify all cleared
     */
    tabBarPattern_->ClearVibrancyMode();
    EXPECT_EQ(rc0->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode006
 * @tc.desc: Test UpdateVibrancyModeForIndex with no vibrancyMode set (no-op)
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode006, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);

    tabBarPattern_->SetIsFloatingBar(true);

    /**
     * @tc.steps: No BarFloatingStyle set, call UpdateVibrancyModeForIndex
     * @tc.expected: No crash, no vibrancy set
     */
    tabBarPattern_->UpdateVibrancyModeForIndex(0);

    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    auto rc0 = child0->GetRenderContext();
    ASSERT_NE(rc0, nullptr);
    EXPECT_FALSE(rc0->HasVibrancyMode());
}

/**
 * @tc.name: TabsVibrancyMode007
 * @tc.desc: Test switching selected index updates vibrancy on new tab and clears old
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode007, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(3);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);

    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::DARKEN;
    layoutProperty->UpdateBarFloatingStyle(style);
    tabBarPattern_->SetIsFloatingBar(true);

    /**
     * @tc.steps: step1. Set vibrancy on index 0
     */
    tabBarPattern_->UpdateVibrancyModeForIndex(0);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    auto child1 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    auto rc0 = child0->GetRenderContext();
    auto rc1 = child1->GetRenderContext();
    ASSERT_NE(rc0, nullptr);
    ASSERT_NE(rc1, nullptr);
    EXPECT_EQ(rc0->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DARKEN);
    EXPECT_EQ(rc1->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);

    /**
     * @tc.steps: step2. Switch to index 1
     * @tc.expected: step2. index 0 cleared, index 1 has DARKEN
     */
    tabBarPattern_->UpdateVibrancyModeForIndex(1);
    EXPECT_EQ(rc0->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_EQ(rc1->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DARKEN);
}

/**
 * @tc.name: TabsVibrancyMode008
 * @tc.desc: Test ResetSystemMaterial clears vibrancy
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode008, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(pattern_, nullptr);

    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::BRIGHTEN;
    layoutProperty->UpdateBarFloatingStyle(style);
    tabBarPattern_->SetIsFloatingBar(true);

    tabBarPattern_->UpdateVibrancyModeForIndex(0);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    auto rc0 = child0->GetRenderContext();
    ASSERT_NE(rc0, nullptr);
    EXPECT_TRUE(rc0->HasVibrancyMode());

    /**
     * @tc.steps: Call ResetSystemMaterial
     * @tc.expected: vibrancy cleared on all tabs
     */
    pattern_->ResetSystemMaterial();
    EXPECT_EQ(rc0->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}
} // namespace OHOS::Ace::NG
