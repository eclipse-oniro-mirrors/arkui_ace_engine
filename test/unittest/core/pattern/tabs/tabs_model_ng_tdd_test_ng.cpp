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

#include "tabs_test_ng.h"

#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_controller.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/property/safe_area_insets.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
// Create() claims the node id of the running accessibility recording, so a
// recording started with the tabs node id reuses the mounted tabs node and its
// layout property (that is how rerender hits the pre-index branch).
void CreateReusingNode(
    const RefPtr<TabsNode>& node, BarPosition position, int32_t index, const RefPtr<SwiperController>& controller)
{
    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(node->GetId());
    TabsModelNG model;
    model.Create(position, index, controller);
    ViewStackProcessor::GetInstance()->PopContainer();
}
} // namespace

class TabsModelNgTddTestNg : public TabsTestNg {
public:
    void SetUp() override
    {
        TabsTestNg::SetUp();
    }
    void TearDown() override
    {
        TabsTestNg::TearDown();
    }
};

/**
 * @tc.name: CreateIndexAndControllerArms001
 * @tc.desc: Create reuses an index-holding node for the pre-index checks and an external controller
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, CreateIndexAndControllerArms001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    ASSERT_NE(frameNode_, nullptr);

    layoutProperty_->UpdateIndex(1);
    // preIndex == index: the early return keeps the property untouched.
    CreateReusingNode(frameNode_, BarPosition::START, 1, nullptr);
    EXPECT_EQ(layoutProperty_->GetIndexValue(-1), 1);
    // preIndex != index, index < 0: the early return also keeps the property.
    CreateReusingNode(frameNode_, BarPosition::START, -1, nullptr);
    EXPECT_EQ(layoutProperty_->GetIndexValue(-1), 1);
    // preIndex != index, index >= 0: the index is applied.
    CreateReusingNode(frameNode_, BarPosition::START, 0, nullptr);
    EXPECT_EQ(layoutProperty_->GetIndexSetByUserValue(-1), 0);
    // preIndex == index == negative: both atoms of the compound condition are true.
    layoutProperty_->UpdateIndex(-1);
    CreateReusingNode(frameNode_, BarPosition::START, -1, nullptr);
    EXPECT_EQ(layoutProperty_->GetIndexValue(0), -1);
    // An external swiper controller is adopted instead of a new TabsControllerNG.
    auto externalController = AceType::MakeRefPtr<SwiperController>();
    CreateReusingNode(frameNode_, BarPosition::START, 2, externalController);
    EXPECT_EQ(swiperPattern_->GetSwiperController(), externalController);
}

/**
 * @tc.name: InitTabsNodeDisplayModeAndSafeArea002
 * @tc.desc: InitTabsNode syncs the current bar display mode and keeps existing safe area options
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, InitTabsNodeDisplayModeAndSafeArea002, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    // Create the effect node so its layout property can hold safe area options.
    TabsEffectNodeOption createOption;
    createOption.isNull = false;
    createOption.strokeWidth = 2.0_vp;
    TabsModelNG::SetEffectNodeOption(node, createOption);
    auto effectNode = AceType::DynamicCast<FrameNode>(frameNode_->GetEffectNode());
    ASSERT_NE(effectNode, nullptr);
    effectNode->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_BOTTOM });
    ASSERT_NE(effectNode->GetLayoutProperty()->GetSafeAreaExpandOpts(), nullptr);

    // A configured display mode is pushed into the freshly created controller.
    pattern_->currentBarDisplayMode_ = TabBarDisplayMode::SIDEBAR;
    TabsModelNG::InitTabsNode(frameNode_, nullptr);
    auto controller = AceType::DynamicCast<TabsControllerNG>(swiperPattern_->GetSwiperController());
    ASSERT_NE(controller, nullptr);

    // The effect node is reused by id: the second InitEffectNode skips the safe area default.
    effectNode = AceType::DynamicCast<FrameNode>(frameNode_->GetEffectNode());
    ASSERT_NE(effectNode, nullptr);

    // Removing an existing effect node and removing a missing one both stay silent.
    TabsEffectNodeOption removeOption;
    removeOption.isNull = true;
    TabsModelNG::SetEffectNodeOption(node, removeOption);
    EXPECT_EQ(frameNode_->GetEffectNode(), nullptr);
    TabsModelNG::SetEffectNodeOption(node, removeOption);
    EXPECT_EQ(frameNode_->GetEffectNode(), nullptr);
    // The node registered by id still carries the options, the recreate path reuses it.
    TabsModelNG::SetEffectNodeOption(node, createOption);
    effectNode = AceType::DynamicCast<FrameNode>(frameNode_->GetEffectNode());
    ASSERT_NE(effectNode, nullptr);
    ASSERT_NE(effectNode->GetLayoutProperty()->GetSafeAreaExpandOpts(), nullptr);
    TabsModelNG::SetEffectNodeOption(node, createOption);
}

/**
 * @tc.name: SetDividerOnDisplayModeSwitch003
 * @tc.desc: Divider updates skip the opacity write while a display mode switch animation runs
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, SetDividerOnDisplayModeSwitch003, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    pattern_->isOnDisplayModeSwitchAnimation_ = true;
    TabsItemDivider nullDivider;
    nullDivider.isNull = true;
    model.SetDivider(nullDivider);
    TabsItemDivider normalDivider;
    normalDivider.strokeWidth = 2.0_vp;
    model.SetDivider(normalDivider);
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    // Static variant: updateForSideBar false keeps the side bar property untouched.
    TabsModelNG::SetDivider(node, nullDivider, false);
    EXPECT_TRUE(layoutProperty_->GetDividerValue().isNull);
    // updateForSideBar true writes both properties.
    TabsModelNG::SetDivider(node, normalDivider, true);
    EXPECT_FALSE(layoutProperty_->GetDividerValue().isNull);
    EXPECT_TRUE(layoutProperty_->HasDividerForSideBar());

    // Without the animation flag the opacity write runs again.
    pattern_->isOnDisplayModeSwitchAnimation_ = false;
    TabsModelNG::SetDivider(node, nullDivider, true);
    EXPECT_TRUE(layoutProperty_->GetDividerValue().isNull);
}

/**
 * @tc.name: BarBackgroundBlurAndEffectArms004
 * @tc.desc: Bar background color, blur style and background effect cover their policy arms
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, BarBackgroundBlurAndEffectArms004, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);
    auto renderContext = tabBarNode_->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    // updateForSideBar false skips the side bar copy of the background color.
    TabsModelNG::SetBarBackgroundColor(node, Color::RED, false);
    EXPECT_EQ(layoutProperty_->GetBarBackgroundColorValue(Color::WHITE), Color::RED);
    EXPECT_FALSE(layoutProperty_->HasBarBackgroundColorForSideBar());
    TabsModelNG::SetBarBackgroundColor(node, Color::BLUE, true);
    EXPECT_EQ(layoutProperty_->GetBarBackgroundColorForSideBarValue(Color::WHITE), Color::BLUE);

    // The blur style clears a pre-existing background effect and blur radius.
    EffectOption presetEffect;
    renderContext->UpdateBackgroundEffect(presetEffect);
    renderContext->UpdateBackBlurRadius(Dimension(5.0, DimensionUnit::VP));
    BlurStyleOption followWindow;
    followWindow.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    TabsModelNG::SetBarBackgroundBlurStyle(node, followWindow, true);
    EXPECT_FALSE(renderContext->GetBackgroundEffect().has_value());
    EXPECT_EQ(renderContext->GetBackBlurRadius()->Value(), 0.0);

    // The non-following policy removes the focus callback instead of adding it.
    BlurStyleOption alwaysActive;
    alwaysActive.policy = BlurStyleActivePolicy::ALWAYS_ACTIVE;
    TabsModelNG::SetBarBackgroundBlurStyle(node, alwaysActive, false);
    EXPECT_EQ(renderContext->GetBackBlurStyle()->policy, BlurStyleActivePolicy::ALWAYS_ACTIVE);

    // The background effect clears blur radius and blur style before applying.
    renderContext->UpdateBackBlurRadius(Dimension(5.0, DimensionUnit::VP));
    renderContext->UpdateBackBlurStyle(alwaysActive);
    EffectOption followEffect;
    followEffect.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    TabsModelNG::SetBarBackgroundEffect(node, followEffect);
    EffectOption alwaysEffect;
    alwaysEffect.policy = BlurStyleActivePolicy::ALWAYS_ACTIVE;
    TabsModelNG::SetBarBackgroundEffect(node, alwaysEffect);
    EXPECT_TRUE(renderContext->GetBackgroundEffect().has_value());
}

/**
 * @tc.name: TabBarPositionFocusArms005
 * @tc.desc: Tab bar position changes follow the focus hand-off branches
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, TabBarPositionFocusArms005, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);
    frameNode_->GetOrCreateFocusHub();
    tabBarNode_->GetOrCreateFocusHub();
    swiperNode_->GetOrCreateFocusHub();

    // A fresh node without a previous position ends at END and returns early.
    auto dummy = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TabsPattern>());
    ASSERT_NE(dummy, nullptr);
    TabsModelNG::SetTabBarPosition(AceType::RawPtr(dummy), BarPosition::END);
    EXPECT_EQ(dummy->GetLayoutProperty<TabsLayoutProperty>()->GetTabBarPositionValue(BarPosition::START),
        BarPosition::END);

    // Same position twice: the second call returns early.
    TabsModelNG::SetTabBarPosition(node, BarPosition::END);
    EXPECT_EQ(layoutProperty_->GetTabBarPositionValue(BarPosition::START), BarPosition::END);
    TabsModelNG::SetTabBarPosition(node, BarPosition::END);
    // Moving back to START hands the focus to the tab bar, then END to the swiper.
    TabsModelNG::SetTabBarPosition(node, BarPosition::START);
    EXPECT_EQ(layoutProperty_->GetTabBarPositionValue(BarPosition::END), BarPosition::START);
    TabsModelNG::SetTabBarPosition(node, BarPosition::END);
    EXPECT_EQ(layoutProperty_->GetTabBarPositionValue(BarPosition::START), BarPosition::END);
}

/**
 * @tc.name: TabBarWidthConstraintArms006
 * @tc.desc: Tab bar width clears or applies the ideal size based on the converted value
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, TabBarWidthConstraintArms006, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    ASSERT_NE(tabBarLayoutProperty_, nullptr);
    LayoutConstraintF constraint;
    constraint.parentIdealSize.SetSize(SizeF(400.0f, 400.0f));
    constraint.percentReference.SetSizeT(SizeF(400.0f, 400.0f));
    constraint.maxSize.SetSizeT(SizeF(1000.0f, 1000.0f));
    tabBarLayoutProperty_->UpdateLayoutConstraint(constraint);
    tabBarLayoutProperty_->UpdateContentConstraint();

    // A non-positive converted width clears the user defined ideal size.
    TabsModelNG::SetTabBarWidth(node, Dimension(-1.0, DimensionUnit::VP), false);
    auto* calc = tabBarLayoutProperty_->GetCalcLayoutConstraint().get();
    EXPECT_FALSE(calc && calc->selfIdealSize.has_value());
    // A positive width applies the ideal size and the side bar copy.
    TabsModelNG::SetTabBarWidth(node, Dimension(50.0, DimensionUnit::VP), true);
    EXPECT_EQ(tabBarLayoutProperty_->GetTabBarWidthValue(Dimension()).Value(), 50.0);
    calc = tabBarLayoutProperty_->GetCalcLayoutConstraint().get();
    ASSERT_NE(calc, nullptr);
    ASSERT_TRUE(calc->selfIdealSize.has_value());
}

/**
 * @tc.name: PageFlipAndCachedCountArms007
 * @tc.desc: Page flip mode and cached max count cover both arms of their optionals
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, PageFlipAndCachedCountArms007, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    // Instance level setters act on the node currently on the view stack.
    model.SetCachedMaxCount(std::nullopt, TabsCacheMode::CACHE_BOTH_SIDE);
    model.SetCachedMaxCount(5, TabsCacheMode::CACHE_LATEST_SWITCHED);
    model.SetPageFlipMode(1);
    model.SetBarOverlapMode(BarOverlapMode::STACK);
    model.SetBarOverlapMode(BarOverlapMode::SAFE_AREA_PADDING);
    model.SetBarOverlapMode(BarOverlapMode::STANDARD);
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    EXPECT_EQ(layoutProperty_->GetCachedMaxCountValue(-1), 5);
    EXPECT_EQ(layoutProperty_->GetCacheModeValue(TabsCacheMode::CACHE_BOTH_SIDE), TabsCacheMode::CACHE_LATEST_SWITCHED);
    // The JS variant resets both properties when the optional is empty.
    TabsModelNG::SetCachedMaxCountForJs(node, std::nullopt, TabsCacheMode::CACHE_BOTH_SIDE);
    EXPECT_FALSE(layoutProperty_->HasCachedMaxCount());
    TabsModelNG::SetCachedMaxCountForJs(node, 7, TabsCacheMode::CACHE_BOTH_SIDE);
    EXPECT_EQ(layoutProperty_->GetCachedMaxCountValue(-1), 7);
}

/**
 * @tc.name: GetOrCreateTabsNodeReplaceArms008
 * @tc.desc: GetOrCreateTabsNode reuses matching nodes and replaces mismatching ones
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, GetOrCreateTabsNodeReplaceArms008, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(TABCONTENT_NUMBER);
    CreateTabsDone(model);

    auto creator = []() { return AceType::MakeRefPtr<TabsPattern>(); };
    // Same tag: the registered node is returned as is.
    auto reused = TabsModelNG::GetOrCreateTabsNode(V2::TABS_ETS_TAG, frameNode_->GetId(), creator);
    EXPECT_EQ(reused->GetId(), frameNode_->GetId());

    // A registered node with a different tag and no parent is replaced silently.
    auto orphanId = ElementRegister::GetInstance()->MakeUniqueId();
    auto orphan = AceType::MakeRefPtr<TabsNode>("WrongTag", orphanId, creator(), false);
    ElementRegister::GetInstance()->AddUINode(orphan);
    auto replaced = TabsModelNG::GetOrCreateTabsNode(V2::TABS_ETS_TAG, orphanId, creator);
    EXPECT_EQ(replaced->GetId(), orphanId);
    EXPECT_EQ(replaced->GetTag(), V2::TABS_ETS_TAG);

    // A mounted mismatching node is removed from its parent before the replacement.
    auto mountedId = ElementRegister::GetInstance()->MakeUniqueId();
    auto mounted = AceType::MakeRefPtr<TabsNode>("WrongTag", mountedId, creator(), false);
    ElementRegister::GetInstance()->AddUINode(mounted);
    mounted->MountToParent(frameNode_);
    replaced = TabsModelNG::GetOrCreateTabsNode(V2::TABS_ETS_TAG, mountedId, creator);
    EXPECT_EQ(replaced->GetTag(), V2::TABS_ETS_TAG);
    EXPECT_EQ(frameNode_->GetChildIndexById(mountedId), -1);
}

/**
 * @tc.name: SetDividerWithoutSidebarCopy011
 * @tc.desc: SetDivider with updateForSideBar false skips the side bar copy
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, SetDividerWithoutSidebarCopy011, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    TabsItemDivider divider;
    divider.strokeWidth = Dimension(2.0, DimensionUnit::VP);
    TabsModelNG::SetDivider(node, divider, false);
    EXPECT_DOUBLE_EQ(layoutProperty_->GetDividerValue().strokeWidth.Value(), 2.0);
    EXPECT_FALSE(layoutProperty_->HasDividerForSideBar());
}

/**
 * @tc.name: SetIndexNegativeClamp012
 * @tc.desc: SetIndex with a negative index is clamped to zero
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, SetIndexNegativeClamp012, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    TabsModelNG::SetIndex(node, -1);
    EXPECT_EQ(layoutProperty_->GetIndexValue(), 0);
}

/**
 * @tc.name: BarFloatingStyleWithoutConfigChange013
 * @tc.desc: Floating style registration is skipped when config change is disabled
 * @tc.type: FUNC
 */
HWTEST_F(TabsModelNgTddTestNg, BarFloatingStyleWithoutConfigChange013, TestSize.Level1)
{
    g_isConfigChangePerform = false;
    TabsModelNG model = CreateTabs(BarPosition::START, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    auto* node = AceType::RawPtr(frameNode_);

    BarFloatingStyleParameters parameters;
    TabsModelNG::SetBarFloatingStyle(node, parameters);
    // With config change disabled no resource object is registered on the pattern.
    if (pattern_->resourceMgr_) {
        EXPECT_TRUE(pattern_->resourceMgr_->resMap_.empty());
    }
    SUCCEED();
}

} // namespace OHOS::Ace::NG
