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

#include "base/json/json_util.h"
#include "core/pipeline/base/element_register.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "interfaces/inner_api/ui_session/param_config.h"

namespace OHOS::Ace::NG {
class TabContentPatternTddTestNg : public TabsTestNg {};

/**
 * @tc.name: DumpAdvanceInfoSelectedMode001
 * @tc.desc: DumpAdvanceInfo writes SelectedMode for INDICATOR/BOARD, skips on public tree w/o visual.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentPatternTddTestNg, DumpAdvanceInfoSelectedMode001, TestSize.Level1)
{
    CreateTabContent();
    auto* node = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<TabContentPattern>();
    ASSERT_NE(pattern, nullptr);

    ParamConfig legacyConfig; // dumpMode = LEGACY -> IsPublicTree() false -> emits
    pattern->SetSelectedMode(SelectedMode::INDICATOR);
    auto json = JsonUtil::Create(true);
    pattern->DumpAdvanceInfo(json, legacyConfig);
    EXPECT_EQ(json->GetString("SelectedMode"), "INDICATOR");

    pattern->SetSelectedMode(SelectedMode::BOARD);
    json = JsonUtil::Create(true);
    pattern->DumpAdvanceInfo(json, legacyConfig);
    EXPECT_EQ(json->GetString("SelectedMode"), "BOARD");

    // Public tree without visualProperties -> the whole block is skipped.
    ParamConfig publicConfig;
    publicConfig.dumpMode = TreeDumpMode::PUBLIC_TREE;
    publicConfig.visualProperties = false;
    json = JsonUtil::Create(true);
    pattern->DumpAdvanceInfo(json, publicConfig);
    EXPECT_EQ(json->GetString("SelectedMode"), "");
}

/**
 * @tc.name: OnModifyDoneVisibilityChanged001
 * @tc.desc: A visibility change updates lastAppliedVisibility_ before the tabs lookup early-returns.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentPatternTddTestNg, OnModifyDoneVisibilityChanged001, TestSize.Level1)
{
    CreateTabContent();
    auto* node = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<TabContentPattern>();
    ASSERT_NE(pattern, nullptr);

    // Initially nothing changed -> OnModifyDone returns without touching lastApplied.
    pattern->OnModifyDone();
    EXPECT_TRUE(pattern->lastAppliedVisibility_.isNull);

    TabContentDefaultVisibility visibility;
    visibility.isNull = false;
    visibility.visibility = TabVisibility::HIDDEN;
    pattern->SetDefaultVisibility(visibility);
    pattern->OnModifyDone();
    EXPECT_FALSE(pattern->lastAppliedVisibility_.isNull);
    EXPECT_EQ(pattern->lastAppliedVisibility_.visibility, TabVisibility::HIDDEN);
}

/**
 * @tc.name: HandleBottomTopTabBarVisibility001
 * @tc.desc: Toggles the tab bar item column visibility; no-op when visibilityChanged is false.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentPatternTddTestNg, HandleBottomTopTabBarVisibility001, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    CreateTabContents(2);
    CreateTabsDone(model);
    ASSERT_NE(swiperNode_, nullptr);
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode_->GetChildAtIndex(0));
    ASSERT_NE(tabContentNode, nullptr);
    auto pattern = tabContentNode->GetPattern<TabContentPattern>();
    ASSERT_NE(pattern, nullptr);
    auto columnNode = AceType::DynamicCast<FrameNode>(
        ElementRegister::GetInstance()->GetUINodeById(tabContentNode->GetTabBarItemId()));
    ASSERT_NE(columnNode, nullptr);

    // The signature now also takes the owning TabsNode (used to notify the
    // tab bar that the set of visible items changed).
    pattern->HandleBottomTopTabBar(tabContentNode, frameNode_, true, true);
    EXPECT_EQ(columnNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::GONE);

    pattern->HandleBottomTopTabBar(tabContentNode, frameNode_, true, false);
    EXPECT_EQ(columnNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::VISIBLE);

    // visibilityChanged=false -> early return, visibility unchanged.
    pattern->HandleBottomTopTabBar(tabContentNode, frameNode_, false, true);
    EXPECT_EQ(columnNode->GetLayoutProperty()->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::VISIBLE);
}
} // namespace OHOS::Ace::NG
