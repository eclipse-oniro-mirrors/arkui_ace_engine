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
#include "core/pipeline/base/element_register.h"
#include "core/components_ng/syntax/lazy_for_each_node.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/interfaces/native/node/tabs_modifier.h"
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

/**
 * @tc.name: TabsVibrancyMode009
 * @tc.desc: Test UpdateVibrancyModeForIndexHDS returns false when pattern has no host
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a TabBarPattern without host node
     */
    auto tabBarPattern = AceType::MakeRefPtr<TabBarPattern>();
    ASSERT_NE(tabBarPattern, nullptr);

    /**
     * @tc.steps: step2. Call UpdateVibrancyModeForIndexHDS
     * @tc.expected: step2. returns false, no crash
     */
    EXPECT_FALSE(tabBarPattern->UpdateVibrancyModeForIndexHDS(0));
}

/**
 * @tc.name: TabsVibrancyMode010
 * @tc.desc: Test UpdateVibrancyModeForIndexHDS returns false when tab bar node has no parent
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a standalone tab bar node which is not attached to any parent
     */
    auto tabBarPattern = AceType::MakeRefPtr<TabBarPattern>();
    auto tabBarNode = AceType::MakeRefPtr<FrameNode>(V2::TAB_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), tabBarPattern);
    ASSERT_NE(tabBarNode, nullptr);

    /**
     * @tc.steps: step2. Call UpdateVibrancyModeForIndexHDS
     * @tc.expected: step2. returns false, no crash
     */
    EXPECT_FALSE(tabBarPattern->UpdateVibrancyModeForIndexHDS(0));
}

/**
 * @tc.name: TabsVibrancyMode011
 * @tc.desc: Test UpdateVibrancyModeForIndexHDS returns false when parent has no TabsLayoutProperty
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Attach tab bar node to a plain frame node whose layout property is not TabsLayoutProperty
     */
    auto tabBarPattern = AceType::MakeRefPtr<TabBarPattern>();
    auto tabBarNode = AceType::MakeRefPtr<FrameNode>(V2::TAB_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), tabBarPattern);
    ASSERT_NE(tabBarNode, nullptr);
    auto parent = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(parent, nullptr);
    parent->AddChild(tabBarNode);

    /**
     * @tc.steps: step2. Call UpdateVibrancyModeForIndexHDS
     * @tc.expected: step2. returns false, no crash
     */
    EXPECT_FALSE(tabBarPattern->UpdateVibrancyModeForIndexHDS(0));
}

/**
 * @tc.name: TabsVibrancyMode012
 * @tc.desc: Test UpdateVibrancyModeForIndexHDS returns false when ActivedVibrancyMode is not set
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode012, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);

    /**
     * @tc.steps: ActivedVibrancyMode is not set, call UpdateVibrancyModeForIndexHDS
     * @tc.expected: returns false and no child is touched
     */
    EXPECT_FALSE(tabBarPattern_->UpdateVibrancyModeForIndexHDS(0));
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    auto rc0 = child0->GetRenderContext();
    ASSERT_NE(rc0, nullptr);
    EXPECT_FALSE(rc0->HasVibrancyMode());
}

/**
 * @tc.name: TabsVibrancyMode013
 * @tc.desc: Test UpdateVibrancyModeForIndexHDS returns true and applies ActivedVibrancyMode
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create tabs and set ActivedVibrancyMode on tabs layout property
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(3);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateActivedVibrancyMode(VibrancyMode::BRIGHTEN);

    /**
     * @tc.steps: step2. Call UpdateVibrancyModeForIndexHDS with index 1
     * @tc.expected: step2. returns true; index 1 has BRIGHTEN, index 0 and 2 have DISABLED
     */
    EXPECT_TRUE(tabBarPattern_->UpdateVibrancyModeForIndexHDS(1));
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    auto child1 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    auto child2 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(2));
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    ASSERT_NE(child2, nullptr);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_TRUE(child1->GetRenderContext()->HasVibrancyMode());
    EXPECT_EQ(child1->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
    EXPECT_EQ(child2->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode014
 * @tc.desc: Test UpdateVibrancyModeForIndexHDS skips non-FrameNode children without crash
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create tabs, set ActivedVibrancyMode and append a non-FrameNode child
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateActivedVibrancyMode(VibrancyMode::BRIGHTEN);
    auto lazyNode = AceType::MakeRefPtr<LazyForEachNode>(
        ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    ASSERT_NE(lazyNode, nullptr);
    tabBarNode_->AddChild(lazyNode);

    /**
     * @tc.steps: step2. Call UpdateVibrancyModeForIndexHDS
     * @tc.expected: step2. returns true, non-FrameNode child is skipped, others applied
     */
    EXPECT_TRUE(tabBarPattern_->UpdateVibrancyModeForIndexHDS(0));
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    auto child1 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
    EXPECT_EQ(child1->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode015
 * @tc.desc: Test UpdateVibrancyModeForIndex returns early when HDS path is applied
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set both ActivedVibrancyMode and BarFloatingStyle vibrancyMode
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateActivedVibrancyMode(VibrancyMode::DARKEN);
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::BRIGHTEN;
    layoutProperty->UpdateBarFloatingStyle(style);
    tabBarPattern_->SetIsFloatingBar(true);

    /**
     * @tc.steps: step2. Call UpdateVibrancyModeForIndex
     * @tc.expected: step2. HDS mode DARKEN wins, barStyle mode is not applied,
     * hasSetVibrancyMode_ stays false
     */
    tabBarPattern_->UpdateVibrancyModeForIndex(0);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    auto child1 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DARKEN);
    EXPECT_EQ(child1->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_FALSE(tabBarPattern_->hasSetVibrancyMode_);
}

/**
 * @tc.name: TabsVibrancyMode016
 * @tc.desc: Test UpdateVibrancyModeForIndex clears vibrancy when not floating bar
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode016, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Apply barStyle vibrancy on floating bar first
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::BRIGHTEN;
    layoutProperty->UpdateBarFloatingStyle(style);
    tabBarPattern_->SetIsFloatingBar(true);
    auto lazyNode = AceType::MakeRefPtr<LazyForEachNode>(
        ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    ASSERT_NE(lazyNode, nullptr);
    tabBarNode_->AddChild(lazyNode);
    tabBarPattern_->UpdateVibrancyModeForIndex(0);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    EXPECT_TRUE(child0->GetRenderContext()->HasVibrancyMode());
    EXPECT_TRUE(tabBarPattern_->hasSetVibrancyMode_);

    /**
     * @tc.steps: step2. Set floating to false and call UpdateVibrancyModeForIndex
     * @tc.expected: step2. ClearVibrancyMode is called, all children cleared,
     * non-FrameNode child is skipped in the clear loop
     */
    tabBarPattern_->SetIsFloatingBar(false);
    tabBarPattern_->UpdateVibrancyModeForIndex(0);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_FALSE(tabBarPattern_->hasSetVibrancyMode_);
}

/**
 * @tc.name: TabsVibrancyMode017
 * @tc.desc: Test UpdateVibrancyModeForIndex with floating bar but no host node
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode017, TestSize.Level1)
{
    /**
     * @tc.steps: Hostless pattern with floating bar, call UpdateVibrancyModeForIndex
     * @tc.expected: no crash
     */
    auto tabBarPattern = AceType::MakeRefPtr<TabBarPattern>();
    tabBarPattern->SetIsFloatingBar(true);
    tabBarPattern->UpdateVibrancyModeForIndex(0);
}

/**
 * @tc.name: TabsVibrancyMode018
 * @tc.desc: Test UpdateVibrancyModeForIndex with floating bar but parentless tab bar node
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode018, TestSize.Level1)
{
    /**
     * @tc.steps: Tab bar node without parent, call UpdateVibrancyModeForIndex
     * @tc.expected: no crash
     */
    auto tabBarPattern = AceType::MakeRefPtr<TabBarPattern>();
    auto tabBarNode = AceType::MakeRefPtr<FrameNode>(V2::TAB_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), tabBarPattern);
    ASSERT_NE(tabBarNode, nullptr);
    tabBarPattern->SetIsFloatingBar(true);
    tabBarPattern->UpdateVibrancyModeForIndex(0);
}

/**
 * @tc.name: TabsVibrancyMode019
 * @tc.desc: Test UpdateVibrancyModeForIndex when parent has no TabsLayoutProperty
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode019, TestSize.Level1)
{
    /**
     * @tc.steps: Tab bar node attached to a plain frame node, call UpdateVibrancyModeForIndex
     * @tc.expected: no crash
     */
    auto tabBarPattern = AceType::MakeRefPtr<TabBarPattern>();
    auto tabBarNode = AceType::MakeRefPtr<FrameNode>(V2::TAB_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), tabBarPattern);
    ASSERT_NE(tabBarNode, nullptr);
    auto parent = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(parent, nullptr);
    parent->AddChild(tabBarNode);
    tabBarPattern->SetIsFloatingBar(true);
    tabBarPattern->UpdateVibrancyModeForIndex(0);
}

/**
 * @tc.name: TabsVibrancyMode020
 * @tc.desc: Test UpdateVibrancyModeForIndex is a no-op when no vibrancy source is set
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode020, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    tabBarPattern_->SetIsFloatingBar(true);

    /**
     * @tc.steps: Neither ActivedVibrancyMode nor barStyle vibrancyMode is set,
     * hasSetVibrancyMode_ is false, call UpdateVibrancyModeForIndex
     * @tc.expected: no vibrancy is applied
     */
    tabBarPattern_->UpdateVibrancyModeForIndex(0);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    auto rc0 = child0->GetRenderContext();
    ASSERT_NE(rc0, nullptr);
    EXPECT_FALSE(rc0->HasVibrancyMode());
    EXPECT_FALSE(tabBarPattern_->hasSetVibrancyMode_);
}

/**
 * @tc.name: TabsVibrancyMode021
 * @tc.desc: Test UpdateVibrancyModeForIndex resets vibrancy when barStyle mode removed
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode021, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Apply barStyle vibrancy first so hasSetVibrancyMode_ is true
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::BRIGHTEN;
    layoutProperty->UpdateBarFloatingStyle(style);
    tabBarPattern_->SetIsFloatingBar(true);
    tabBarPattern_->UpdateVibrancyModeForIndex(0);
    EXPECT_TRUE(tabBarPattern_->hasSetVibrancyMode_);

    /**
     * @tc.steps: step2. Update barStyle without vibrancyMode and call UpdateVibrancyModeForIndex
     * @tc.expected: step2. all children are set to DISABLED and hasSetVibrancyMode_ is false
     */
    BarFloatingStyleParameters styleWithoutMode;
    layoutProperty->UpdateBarFloatingStyle(styleWithoutMode);
    tabBarPattern_->UpdateVibrancyModeForIndex(0);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    auto child1 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_EQ(child1->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_FALSE(tabBarPattern_->hasSetVibrancyMode_);
}

/**
 * @tc.name: TabsVibrancyMode022
 * @tc.desc: Test UpdateVibrancyModeForIndex skips non-FrameNode children in barStyle path
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode022, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create tabs with barStyle vibrancyMode and a non-FrameNode child
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    BarFloatingStyleParameters style;
    style.vibrancyMode = VibrancyMode::DARKEN;
    layoutProperty->UpdateBarFloatingStyle(style);
    tabBarPattern_->SetIsFloatingBar(true);
    auto lazyNode = AceType::MakeRefPtr<LazyForEachNode>(
        ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    ASSERT_NE(lazyNode, nullptr);
    tabBarNode_->AddChild(lazyNode);

    /**
     * @tc.steps: step2. Call UpdateVibrancyModeForIndex
     * @tc.expected: step2. non-FrameNode child is skipped, others applied, no crash
     */
    tabBarPattern_->UpdateVibrancyModeForIndex(1);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    auto child1 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_EQ(child1->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DARKEN);
    EXPECT_TRUE(tabBarPattern_->hasSetVibrancyMode_);
}

/**
 * @tc.name: TabsVibrancyMode023
 * @tc.desc: Test ClearVibrancyModeHDS with no host node
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode023, TestSize.Level1)
{
    /**
     * @tc.steps: Hostless pattern, call ClearVibrancyModeHDS
     * @tc.expected: no crash
     */
    auto tabBarPattern = AceType::MakeRefPtr<TabBarPattern>();
    tabBarPattern->ClearVibrancyModeHDS();
}

/**
 * @tc.name: TabsVibrancyMode024
 * @tc.desc: Test ClearVibrancyModeHDS with parentless tab bar node
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode024, TestSize.Level1)
{
    /**
     * @tc.steps: Tab bar node without parent, call ClearVibrancyModeHDS
     * @tc.expected: no crash
     */
    auto tabBarPattern = AceType::MakeRefPtr<TabBarPattern>();
    auto tabBarNode = AceType::MakeRefPtr<FrameNode>(V2::TAB_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), tabBarPattern);
    ASSERT_NE(tabBarNode, nullptr);
    tabBarPattern->ClearVibrancyModeHDS();
}

/**
 * @tc.name: TabsVibrancyMode025
 * @tc.desc: Test ClearVibrancyModeHDS when parent has no TabsLayoutProperty
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode025, TestSize.Level1)
{
    /**
     * @tc.steps: Tab bar node attached to a plain frame node, call ClearVibrancyModeHDS
     * @tc.expected: no crash
     */
    auto tabBarPattern = AceType::MakeRefPtr<TabBarPattern>();
    auto tabBarNode = AceType::MakeRefPtr<FrameNode>(V2::TAB_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), tabBarPattern);
    ASSERT_NE(tabBarNode, nullptr);
    auto parent = AceType::MakeRefPtr<FrameNode>(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(parent, nullptr);
    parent->AddChild(tabBarNode);
    tabBarPattern->ClearVibrancyModeHDS();
}

/**
 * @tc.name: TabsVibrancyMode026
 * @tc.desc: Test ClearVibrancyModeHDS is a no-op when ActivedVibrancyMode is not set
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode026, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(1);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);

    /**
     * @tc.steps: Set vibrancy on child manually, then call ClearVibrancyModeHDS
     * with ActivedVibrancyMode unset
     * @tc.expected: child vibrancy is kept, early return
     */
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    ViewAbstract::SetVibrancyMode(AceType::RawPtr(child0), VibrancyMode::BRIGHTEN);
    tabBarPattern_->ClearVibrancyModeHDS();
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: TabsVibrancyMode027
 * @tc.desc: Test ClearVibrancyModeHDS clears all children when ActivedVibrancyMode is set
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode027, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Apply HDS vibrancy first
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateActivedVibrancyMode(VibrancyMode::BRIGHTEN);
    auto lazyNode = AceType::MakeRefPtr<LazyForEachNode>(
        ElementRegister::GetInstance()->MakeUniqueId(), nullptr);
    ASSERT_NE(lazyNode, nullptr);
    tabBarNode_->AddChild(lazyNode);
    EXPECT_TRUE(tabBarPattern_->UpdateVibrancyModeForIndexHDS(0));
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    auto child1 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    EXPECT_TRUE(child0->GetRenderContext()->HasVibrancyMode());

    /**
     * @tc.steps: step2. Call ClearVibrancyModeHDS
     * @tc.expected: step2. all children are set to DISABLED, non-FrameNode child skipped
     */
    tabBarPattern_->ClearVibrancyModeHDS();
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_EQ(child1->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode028
 * @tc.desc: Test ClearVibrancyMode clears HDS vibrancy and returns early when
 * hasSetVibrancyMode_ is false
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode028, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Apply HDS vibrancy so children hold vibrancy from HDS path
     */
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarPattern_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateActivedVibrancyMode(VibrancyMode::DARKEN);
    EXPECT_TRUE(tabBarPattern_->UpdateVibrancyModeForIndexHDS(0));
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    EXPECT_TRUE(child0->GetRenderContext()->HasVibrancyMode());
    EXPECT_FALSE(tabBarPattern_->hasSetVibrancyMode_);

    /**
     * @tc.steps: step2. Call ClearVibrancyMode
     * @tc.expected: step2. HDS part clears children, then early return because
     * hasSetVibrancyMode_ is false
     */
    tabBarPattern_->ClearVibrancyMode();
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_FALSE(tabBarPattern_->hasSetVibrancyMode_);
}

/**
 * @tc.name: TabsVibrancyMode029
 * @tc.desc: Test SetTabBarActiveItemVibrancy with null frame node
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode029, TestSize.Level1)
{
    /**
     * @tc.steps: Call SetTabBarActiveItemVibrancy with nullptr
     * @tc.expected: no crash
     */
    TabsModelNG::SetTabBarActiveItemVibrancy(nullptr, VibrancyMode::BRIGHTEN);
    TabsModelNG::SetDividerVibrancy(nullptr, VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: TabsVibrancyMode030
 * @tc.desc: Test SetTabBarActiveItemVibrancy with a non-TabsNode frame node
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode030, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(tabBarNode_, nullptr);

    /**
     * @tc.steps: Call SetTabBarActiveItemVibrancy with the tab bar node (not a TabsNode)
     * @tc.expected: no crash and children keep untouched
     */
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    TabsModelNG::SetTabBarActiveItemVibrancy(AceType::RawPtr(tabBarNode_), VibrancyMode::BRIGHTEN);
    TabsModelNG::SetDividerVibrancy(AceType::RawPtr(tabBarNode_), VibrancyMode::BRIGHTEN);
    EXPECT_FALSE(child0->GetRenderContext()->HasVibrancyMode());
}

/**
 * @tc.name: TabsVibrancyMode031
 * @tc.desc: Test SetTabBarActiveItemVibrancy with a TabsNode without tab bar child
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode031, TestSize.Level1)
{
    /**
     * @tc.steps: Create a bare TabsNode without children, call vibrancy setters
     * @tc.expected: no crash because tab bar and divider are null
     */
    auto tabsNode = AceType::MakeRefPtr<TabsNode>(V2::TABS_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsPattern>());
    ASSERT_NE(tabsNode, nullptr);
    TabsModelNG::SetTabBarActiveItemVibrancy(AceType::RawPtr(tabsNode), VibrancyMode::BRIGHTEN);
    TabsModelNG::SetDividerVibrancy(AceType::RawPtr(tabsNode), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: TabsVibrancyMode032
 * @tc.desc: Test SetTabBarActiveItemVibrancy with DISABLED mode
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode032, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);

    /**
     * @tc.steps: Call SetTabBarActiveItemVibrancy with DISABLED
     * @tc.expected: property is DISABLED and no update is applied to children
     */
    TabsModelNG::SetTabBarActiveItemVibrancy(AceType::RawPtr(frameNode_), VibrancyMode::DISABLED);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    ASSERT_TRUE(layoutProperty->GetActivedVibrancyMode().has_value());
    EXPECT_EQ(layoutProperty->GetActivedVibrancyMode().value(), VibrancyMode::DISABLED);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode033
 * @tc.desc: Test SetTabBarActiveItemVibrancy applies mode to the current index child
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode033, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create tabs and set the index property to 1
     */
    auto model = CreateTabs(BarPosition::END, 1);
    CreateTabContents(3);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateIndex(1);

    /**
     * @tc.steps: step2. Call SetTabBarActiveItemVibrancy with BRIGHTEN
     * @tc.expected: step2. property is BRIGHTEN and the child at index 1 gets BRIGHTEN
     */
    TabsModelNG::SetTabBarActiveItemVibrancy(AceType::RawPtr(frameNode_), VibrancyMode::BRIGHTEN);
    ASSERT_TRUE(layoutProperty->GetActivedVibrancyMode().has_value());
    EXPECT_EQ(layoutProperty->GetActivedVibrancyMode().value(), VibrancyMode::BRIGHTEN);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    auto child1 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    auto child2 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(2));
    ASSERT_NE(child0, nullptr);
    ASSERT_NE(child1, nullptr);
    ASSERT_NE(child2, nullptr);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    EXPECT_EQ(child1->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
    EXPECT_EQ(child2->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode034
 * @tc.desc: Test SetTabBarActiveItemVibrancy with AUTO mode
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode034, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);

    /**
     * @tc.steps: Call SetTabBarActiveItemVibrancy with AUTO
     * @tc.expected: property is AUTO and the child at index 0 gets AUTO
     */
    TabsModelNG::SetTabBarActiveItemVibrancy(AceType::RawPtr(frameNode_), VibrancyMode::AUTO);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetActivedVibrancyMode().value(), VibrancyMode::AUTO);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::AUTO);
}

/**
 * @tc.name: TabsVibrancyMode035
 * @tc.desc: Test SetDividerVibrancy applies mode to the divider node
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode035, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(dividerNode_, nullptr);

    /**
     * @tc.steps: Call SetDividerVibrancy with BRIGHTEN
     * @tc.expected: divider node gets BRIGHTEN
     */
    TabsModelNG::SetDividerVibrancy(AceType::RawPtr(frameNode_), VibrancyMode::BRIGHTEN);
    auto rc = dividerNode_->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: TabsVibrancyMode036
 * @tc.desc: Test SetDividerVibrancy with DISABLED mode
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode036, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(dividerNode_, nullptr);

    /**
     * @tc.steps: Apply BRIGHTEN first, then call SetDividerVibrancy with DISABLED
     * @tc.expected: divider node is reset to DISABLED
     */
    TabsModelNG::SetDividerVibrancy(AceType::RawPtr(frameNode_), VibrancyMode::BRIGHTEN);
    auto rc = dividerNode_->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
    TabsModelNG::SetDividerVibrancy(AceType::RawPtr(frameNode_), VibrancyMode::DISABLED);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode037
 * @tc.desc: Test tabs custom modifier setTabBarActiveItemVibrancy with invalid mode values
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode037, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);
    auto modifier = NodeModifier::GetTabsCustomModifier();
    ASSERT_NE(modifier, nullptr);
    ASSERT_NE(modifier->setTabBarActiveItemVibrancy, nullptr);

    /**
     * @tc.steps: Call setTabBarActiveItemVibrancy with values out of enum range
     * @tc.expected: out-of-range values fall back to DISABLED
     */
    modifier->setTabBarActiveItemVibrancy(reinterpret_cast<ArkUINodeHandle>(AceType::RawPtr(frameNode_)), -1);
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetActivedVibrancyMode().value(), VibrancyMode::DISABLED);
    modifier->setTabBarActiveItemVibrancy(reinterpret_cast<ArkUINodeHandle>(AceType::RawPtr(frameNode_)), 4);
    EXPECT_EQ(layoutProperty->GetActivedVibrancyMode().value(), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode038
 * @tc.desc: Test tabs custom modifier setTabBarActiveItemVibrancy with valid mode value
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode038, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);
    auto modifier = NodeModifier::GetTabsCustomModifier();
    ASSERT_NE(modifier, nullptr);
    ASSERT_NE(modifier->setTabBarActiveItemVibrancy, nullptr);

    /**
     * @tc.steps: Call setTabBarActiveItemVibrancy with AUTO (valid)
     * @tc.expected: property is AUTO and applied to child 0
     */
    modifier->setTabBarActiveItemVibrancy(
        reinterpret_cast<ArkUINodeHandle>(AceType::RawPtr(frameNode_)),
        static_cast<ArkUI_Int32>(VibrancyMode::AUTO));
    auto layoutProperty = frameNode_->GetLayoutProperty<TabsLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetActivedVibrancyMode().value(), VibrancyMode::AUTO);
    auto child0 = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(child0, nullptr);
    EXPECT_EQ(child0->GetRenderContext()->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::AUTO);
}

/**
 * @tc.name: TabsVibrancyMode039
 * @tc.desc: Test tabs custom modifier setDividerVibrancy with invalid mode values
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode039, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(dividerNode_, nullptr);
    auto modifier = NodeModifier::GetTabsCustomModifier();
    ASSERT_NE(modifier, nullptr);
    ASSERT_NE(modifier->setDividerVibrancy, nullptr);

    /**
     * @tc.steps: Call setDividerVibrancy with values out of enum range
     * @tc.expected: out-of-range values fall back to DISABLED
     */
    auto rc = dividerNode_->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    modifier->setDividerVibrancy(reinterpret_cast<ArkUINodeHandle>(AceType::RawPtr(frameNode_)), -1);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
    modifier->setDividerVibrancy(reinterpret_cast<ArkUINodeHandle>(AceType::RawPtr(frameNode_)), 4);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::DISABLED);
}

/**
 * @tc.name: TabsVibrancyMode040
 * @tc.desc: Test tabs custom modifier setDividerVibrancy with valid mode value
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode040, TestSize.Level1)
{
    auto model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(dividerNode_, nullptr);
    auto modifier = NodeModifier::GetTabsCustomModifier();
    ASSERT_NE(modifier, nullptr);
    ASSERT_NE(modifier->setDividerVibrancy, nullptr);

    /**
     * @tc.steps: Call setDividerVibrancy with BRIGHTEN (valid)
     * @tc.expected: divider node gets BRIGHTEN
     */
    modifier->setDividerVibrancy(reinterpret_cast<ArkUINodeHandle>(AceType::RawPtr(frameNode_)),
        static_cast<ArkUI_Int32>(VibrancyMode::BRIGHTEN));
    auto rc = dividerNode_->GetRenderContext();
    ASSERT_NE(rc, nullptr);
    EXPECT_EQ(rc->GetVibrancyModeValue(VibrancyMode::DISABLED), VibrancyMode::BRIGHTEN);
}

/**
 * @tc.name: TabsVibrancyMode041
 * @tc.desc: Test tabs custom modifier vibrancy setters with null node
 * @tc.type: FUNC
 */
HWTEST_F(TabsVibrancyTddTestNg, TabsVibrancyMode041, TestSize.Level1)
{
    /**
     * @tc.steps: Call vibrancy setters with null node
     * @tc.expected: no crash
     */
    auto modifier = NodeModifier::GetTabsCustomModifier();
    ASSERT_NE(modifier, nullptr);
    ASSERT_NE(modifier->setTabBarActiveItemVibrancy, nullptr);
    ASSERT_NE(modifier->setDividerVibrancy, nullptr);
    modifier->setTabBarActiveItemVibrancy(nullptr, static_cast<ArkUI_Int32>(VibrancyMode::BRIGHTEN));
    modifier->setDividerVibrancy(nullptr, static_cast<ArkUI_Int32>(VibrancyMode::BRIGHTEN));
}
} // namespace OHOS::Ace::NG
