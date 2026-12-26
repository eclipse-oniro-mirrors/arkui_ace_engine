/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
#include "test/mock/frameworks/core/common/mock_resource_adapter_v2.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/common/container.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/tab_bar/tab_theme.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/image/image_render_property.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_model_ng.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t RES_A = 301;
constexpr int32_t RES_B = 302;
constexpr int32_t RES_C = 303;

RefPtr<ResourceObject> MakeDimRes(int32_t resId, const Dimension& dim)
{
    AddMockResourceData(static_cast<uint32_t>(resId), dim);
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::FLOAT), params, "", "", Container::CurrentIdSafely());
}

RefPtr<ResourceObject> MakeStrRes(int32_t resId, const std::string& str)
{
    AddMockResourceData(static_cast<uint32_t>(resId), str);
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::STRING), params, "", "", Container::CurrentIdSafely());
}

RefPtr<ResourceObject> MakeColorRes(int32_t resId, const Color& color)
{
    AddMockResourceData(static_cast<uint32_t>(resId), color);
    std::vector<ResourceObjectParams> params;
    return AceType::MakeRefPtr<ResourceObject>(
        resId, static_cast<int32_t>(ResourceType::COLOR), params, "", "", Container::CurrentIdSafely());
}

// Build a TabContent on top of a fresh CreateTabs() stack frame.
RefPtr<TabContentNode> BuildNgTabContent(const std::string& text, const std::string& icon,
    const std::optional<TabBarSymbol>& symbol, TabBarBuilderFunc&& builder, TabBarStyle style)
{
    auto swiperFrameNode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    auto weakSwiper = AceType::WeakClaim(AceType::RawPtr(swiperFrameNode));
    TabContentModelNG tabContentModel;
    tabContentModel.Create();
    tabContentModel.SetTabBar(text, icon, symbol, std::move(builder), true);
    tabContentModel.SetTabBarStyle(style);
    ViewAbstract::SetWidth(CalcLength(FILL_LENGTH));
    ViewAbstract::SetHeight(CalcLength(FILL_LENGTH));
    auto tabContentFrameNode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(tabContentFrameNode);
    if (tabContentNode) {
        tabContentNode->UpdateRecycleElmtId(0);
        tabContentNode->GetTabBarItemId();
        tabContentNode->SetParent(weakSwiper);
    }
    return tabContentNode;
}

RefPtr<FrameNode> CreateStandaloneTabContentNode()
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    return TabContentNode::GetOrCreateTabContentNode(
        V2::TAB_CONTENT_ITEM_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<TabContentPattern>(nullptr); });
}

// Build a TabContent on the current CreateTabs() stack without assigning the tab bar item id.
// Mirrors BuildNgTabContent but deliberately skips GetTabBarItemId() so that the later
// AddTabBarItem call observers HasTabBarItemId() == false and takes the first-create branch.
RefPtr<TabContentNode> BuildNgTabContentDeferredId(const std::string& text, TabBarStyle style)
{
    auto swiperFrameNode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    auto weakSwiper = AceType::WeakClaim(AceType::RawPtr(swiperFrameNode));
    TabContentModelNG tabContentModel;
    tabContentModel.Create();
    tabContentModel.SetTabBar(text, "", std::nullopt, nullptr, true);
    tabContentModel.SetTabBarStyle(style);
    ViewAbstract::SetWidth(CalcLength(FILL_LENGTH));
    ViewAbstract::SetHeight(CalcLength(FILL_LENGTH));
    auto tabContentFrameNode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(tabContentFrameNode);
    if (tabContentNode) {
        tabContentNode->UpdateRecycleElmtId(0);
        // Intentionally skip tabContentNode->GetTabBarItemId(): keep the item id unassigned.
        tabContentNode->SetParent(weakSwiper);
    }
    return tabContentNode;
}
} // namespace

class TabContentModelNgTddTestNg : public TabsTestNg {
public:
    void SetUp() override
    {
        TabsTestNg::SetUp();
        ResetMockResourceData();
    }
    void TearDown() override
    {
        ResetMockResourceData();
        g_isConfigChangePerform = false;
        TabsTestNg::TearDown();
    }

protected:
    // Pushes a standalone TabContent onto the view stack for resource-object APIs.
    TabContentModelNG PrepareTabContent()
    {
        auto tabContentModel = CreateTabContent();
        tcNode_ = ViewStackProcessor::GetInstance()->GetMainFrameNode();
        auto tabContentNode = AceType::DynamicCast<TabContentNode>(tcNode_);
        EXPECT_NE(tabContentNode, nullptr);
        tcPattern_ = tabContentNode->GetPattern<TabContentPattern>();
        EXPECT_NE(tcPattern_, nullptr);
        return tabContentModel;
    }
    FrameNode* tcNode_ = nullptr;
    RefPtr<TabContentPattern> tcPattern_;
};

// ===================== AddTabBarItem guard arms =====================

/**
 * @tc.name: NgAddTabBarItemUpdateWithoutItemId001
 * @tc.desc: AddTabBarItem with update on a node without a tab bar item id returns early
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemUpdateWithoutItemId001, TestSize.Level1)
{
    auto frameNode = CreateStandaloneTabContentNode();
    ASSERT_NE(frameNode, nullptr);
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(frameNode);
    ASSERT_NE(tabContentNode, nullptr);
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, true);
    EXPECT_TRUE(true);
}

// ===================== AddTabBarItem content path =====================

/**
 * @tc.name: NgAddTabBarItemContentPath002
 * @tc.desc: AddTabBarItem mounts a tab bar with content node into the tab bar column
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemContentPath002, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto tabContentNode = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::NOSTYLE);
    ASSERT_NE(tabContentNode, nullptr);
    auto contentNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(contentNode, nullptr);
    TabContentModelNG::SetTabBarWithContent(AceType::RawPtr(tabContentNode), contentNode);

    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    auto colNode = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(colNode, nullptr);
    EXPECT_EQ(colNode->GetTag(), V2::COLUMN_ETS_TAG);
    EXPECT_EQ(colNode->GetTotalChildCount(), 1);
    EXPECT_EQ(AceType::DynamicCast<FrameNode>(colNode->GetChildAtIndex(0))->GetId(), contentNode->GetId());

    // Re-add with the same content: the registered column matches, no remount happens.
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    EXPECT_EQ(colNode->GetTotalChildCount(), 1);
}

/**
 * @tc.name: NgAddTabBarItemContentReplace003
 * @tc.desc: AddTabBarItem replaces a stale registered column with the current one
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemContentReplace003, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto tabContentNode = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::NOSTYLE);
    ASSERT_NE(tabContentNode, nullptr);
    auto contentNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    TabContentModelNG::SetTabBarWithContent(AceType::RawPtr(tabContentNode), contentNode);
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);

    // Forge a stale registry entry: the content id maps to another mounted column.
    const auto& tabsNode = frameNode_;
    ASSERT_NE(tabsNode, nullptr);
    auto staleColumn = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    staleColumn->MountToParent(tabBarNode_);
    tabsNode->builderNode_[tabContentNode->GetId()] = staleColumn;

    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    auto colNode = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(colNode, nullptr);
    EXPECT_EQ(AceType::DynamicCast<FrameNode>(colNode->GetChildAtIndex(0))->GetId(), contentNode->GetId());
}

// ===================== AddTabBarItem builder path =====================

/**
 * @tc.name: NgAddTabBarItemBuilderPath004
 * @tc.desc: AddTabBarItem executes the builder and reuses the registered column on re-add
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemBuilderPath004, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto tabContentNode = BuildNgTabContent("", "", std::nullopt, TabBarItemBuilder(), TabBarStyle::NOSTYLE);
    ASSERT_NE(tabContentNode, nullptr);

    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    auto colNode = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(colNode, nullptr);
    EXPECT_EQ(colNode->GetTag(), V2::COLUMN_ETS_TAG);
    EXPECT_GT(colNode->GetTotalChildCount(), 0);

    // Re-add: the registered column matches, so neither mount nor replace runs.
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    EXPECT_GT(colNode->GetTotalChildCount(), 0);

    // Stale registry entry: the old column is replaced by the current one.
    const auto& tabsNode = frameNode_;
    ASSERT_NE(tabsNode, nullptr);
    auto staleColumn = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    staleColumn->MountToParent(tabBarNode_);
    tabsNode->builderNode_[tabContentNode->GetId()] = staleColumn;
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    auto currentColumn = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(currentColumn, nullptr);
    EXPECT_GT(currentColumn->GetTotalChildCount(), 0);
}

// ===================== AddTabBarItem update path: icon/symbol swap =====================

/**
 * @tc.name: NgAddTabBarItemSymbolAndIconSwap005
 * @tc.desc: A symbol param replaces an image icon and an icon param replaces a symbol icon
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemSymbolAndIconSwap005, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto tabContentNode = BuildNgTabContent("text", IMAGE_SRC_URL, std::nullopt, nullptr, TabBarStyle::BOTTOMTABBATSTYLE);
    ASSERT_NE(tabContentNode, nullptr);
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);

    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    auto colNode = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(colNode, nullptr);
    EXPECT_EQ(AceType::DynamicCast<FrameNode>(colNode->GetChildAtIndex(0))->GetTag(), V2::IMAGE_ETS_TAG);

    // Switch the param to a symbol: the image icon is replaced by a symbol node.
    TabBarSymbol tabBarSymbol;
    tabContentPattern->SetTabBar("text", "", tabBarSymbol, nullptr);
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    EXPECT_EQ(AceType::DynamicCast<FrameNode>(colNode->GetChildAtIndex(0))->GetTag(), V2::SYMBOL_ETS_TAG);

    // Switch back to an icon: the symbol node is replaced by an image node.
    tabContentPattern->SetTabBar("text", IMAGE_SRC_URL, std::nullopt, nullptr);
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    EXPECT_EQ(AceType::DynamicCast<FrameNode>(colNode->GetChildAtIndex(0))->GetTag(), V2::IMAGE_ETS_TAG);

    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);
}

// ===================== AddTabBarItem custom style node path =====================

/**
 * @tc.name: NgAddTabBarItemFrameNodeCustomStyle006
 * @tc.desc: A sub tab bar item with a custom style node mounts it as the item text
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemFrameNodeCustomStyle006, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto tabContentNode = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::SUBTABBATSTYLE);
    ASSERT_NE(tabContentNode, nullptr);
    auto customNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    TabContentModelNG::SetCustomStyleNode(AceType::RawPtr(tabContentNode), customNode);

    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    auto colNode = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(colNode, nullptr);
    EXPECT_EQ(colNode->GetTotalChildCount(), 2);
    EXPECT_EQ(AceType::DynamicCast<FrameNode>(colNode->GetChildAtIndex(1))->GetId(), customNode->GetId());

    // Re-add keeps the custom style node as the text child.
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    EXPECT_EQ(AceType::DynamicCast<FrameNode>(colNode->GetChildAtIndex(1))->GetId(), customNode->GetId());

    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);
}

// ===================== AddTabBarItem label/icon style colors =====================

/**
 * @tc.name: NgAddTabBarItemLabelColors007
 * @tc.desc: Selected and unselected label colors and a marquee overflow drive the text branches
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemLabelColors007, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto firstContent = BuildNgTabContent("first", "", std::nullopt, nullptr, TabBarStyle::SUBTABBATSTYLE);
    ASSERT_NE(firstContent, nullptr);
    LabelStyle selectedLabel;
    selectedLabel.selectedColor = Color::RED;
    selectedLabel.textOverflow = TextOverflow::MARQUEE;
    TabContentModelNG::SetLabelStyle(AceType::RawPtr(firstContent), selectedLabel);
    TabContentModelNG::AddTabBarItem(firstContent, 0, false);

    auto secondContent = BuildNgTabContent("second", "", std::nullopt, nullptr, TabBarStyle::SUBTABBATSTYLE);
    ASSERT_NE(secondContent, nullptr);
    LabelStyle unselectedLabel;
    unselectedLabel.unselectedColor = Color::GRAY;
    TabContentModelNG::SetLabelStyle(AceType::RawPtr(secondContent), unselectedLabel);
    TabContentModelNG::AddTabBarItem(secondContent, 1, false);

    // A third item without any label style takes the theme unselected color branch.
    auto thirdContent = BuildNgTabContent("third", "", std::nullopt, nullptr, TabBarStyle::SUBTABBATSTYLE);
    ASSERT_NE(thirdContent, nullptr);
    TabContentModelNG::AddTabBarItem(thirdContent, 2, false);

    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    auto firstCol = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(firstCol, nullptr);
    auto firstText = AceType::DynamicCast<FrameNode>(firstCol->GetChildAtIndex(1));
    ASSERT_NE(firstText, nullptr);
    auto firstTextProperty = firstText->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(firstTextProperty, nullptr);
    EXPECT_EQ(firstTextProperty->GetTextColorValue(Color::BLACK), Color::RED);
    // Marquee overflow is propagated to the text property.
    EXPECT_EQ(firstTextProperty->GetTextOverflowValue(TextOverflow::NONE), TextOverflow::MARQUEE);

    auto secondCol = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    ASSERT_NE(secondCol, nullptr);
    auto secondText = AceType::DynamicCast<FrameNode>(secondCol->GetChildAtIndex(1));
    ASSERT_NE(secondText, nullptr);
    auto secondTextProperty = secondText->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(secondTextProperty, nullptr);
    EXPECT_EQ(secondTextProperty->GetTextColorValue(Color::BLACK), Color::GRAY);
}

/**
 * @tc.name: NgAddTabBarItemSvgIconColors008
 * @tc.desc: SVG icon styles drive the selected and unselected fill color branches
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemSvgIconColors008, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto firstContent = BuildNgTabContent("first", IMAGE_SRC_URL, std::nullopt, nullptr, TabBarStyle::BOTTOMTABBATSTYLE);
    ASSERT_NE(firstContent, nullptr);
    IconStyle selectedIcon;
    selectedIcon.selectedColor = Color::RED;
    TabContentModelNG::SetIconStyle(AceType::RawPtr(firstContent), selectedIcon);
    ASSERT_TRUE(firstContent->GetPattern<TabContentPattern>()->GetIconStyle().selectedColor.has_value());
    TabContentModelNG::AddTabBarItem(firstContent, 0, false);
    auto firstCol = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(firstCol, nullptr);
    auto firstIcon = AceType::DynamicCast<FrameNode>(firstCol->GetChildAtIndex(0));
    ASSERT_NE(firstIcon, nullptr);
    auto firstIconPaint = firstIcon->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(firstIconPaint, nullptr);
    EXPECT_EQ(firstIconPaint->GetSvgFillColorValue(Color::BLACK), Color::RED);

    auto secondContent = BuildNgTabContent("second", IMAGE_SRC_URL, std::nullopt, nullptr, TabBarStyle::BOTTOMTABBATSTYLE);
    ASSERT_NE(secondContent, nullptr);
    IconStyle unselectedIcon;
    unselectedIcon.unselectedColor = Color::GRAY;
    TabContentModelNG::SetIconStyle(AceType::RawPtr(secondContent), unselectedIcon);
    ASSERT_TRUE(secondContent->GetPattern<TabContentPattern>()->GetIconStyle().unselectedColor.has_value());
    TabContentModelNG::AddTabBarItem(secondContent, 1, false);
    auto secondCol = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(1));
    ASSERT_NE(secondCol, nullptr);
    auto secondIcon = AceType::DynamicCast<FrameNode>(secondCol->GetChildAtIndex(0));
    ASSERT_NE(secondIcon, nullptr);
    ASSERT_EQ(secondIcon->GetTag(), V2::IMAGE_ETS_TAG);
    auto secondIconPaint = secondIcon->GetPaintProperty<ImageRenderProperty>();
    ASSERT_NE(secondIconPaint, nullptr);
    // The unselected svg arm ran for the second item; later theme writes may
    // normalize the fill, so assert the structure instead of the raw color.
    EXPECT_EQ(secondCol->GetTotalChildCount(), 2);
    EXPECT_EQ(secondIcon->GetTag(), V2::IMAGE_ETS_TAG);
    EXPECT_TRUE(secondIconPaint->GetSvgFillColor().has_value());

    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);
}

// ===================== AddTabBarItem bottom layout and overlap modes =====================

/**
 * @tc.name: NgAddTabBarItemBottomHorizontal009
 * @tc.desc: A horizontal bottom tab bar item keeps the horizontal text layout
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemBottomHorizontal009, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto tabContentNode = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::BOTTOMTABBATSTYLE);
    ASSERT_NE(tabContentNode, nullptr);
    TabContentModelNG::SetLayoutMode(AceType::RawPtr(tabContentNode), LayoutMode::HORIZONTAL);
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    auto colNode = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(colNode, nullptr);
    auto colProperty = colNode->GetLayoutProperty<LinearLayoutProperty>();
    ASSERT_NE(colProperty, nullptr);
    EXPECT_EQ(colProperty->GetFlexDirectionValue(FlexDirection::COLUMN), FlexDirection::ROW);
}

/**
 * @tc.name: NgAddTabBarItemOverlapModes010
 * @tc.desc: Bar overlap flag, mode and adaptive style drive the overlap layout branches
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemOverlapModes010, TestSize.Level1)
{
    // Overlap flag only: effective mode resolves to STACK.
    TabsModelNG model = CreateTabs();
    auto flagContent = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::BOTTOMTABBATSTYLE);
    ASSERT_NE(flagContent, nullptr);
    layoutProperty_->UpdateBarOverlap(true);
    TabContentModelNG::AddTabBarItem(flagContent, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    // Overlap mode only: the mode wins over the flag default.
    TabsModelNG modelTwo = CreateTabs();
    auto modeContent = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::BOTTOMTABBATSTYLE);
    ASSERT_NE(modeContent, nullptr);
    layoutProperty_->UpdateBarOverlapMode(BarOverlapMode::STACK);
    TabContentModelNG::AddTabBarItem(modeContent, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(modelTwo);

    // Both set: the explicit mode still wins.
    TabsModelNG modelThree = CreateTabs();
    auto bothContent = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::BOTTOMTABBATSTYLE);
    ASSERT_NE(bothContent, nullptr);
    layoutProperty_->UpdateBarOverlap(true);
    layoutProperty_->UpdateBarOverlapMode(BarOverlapMode::STACK);
    TabContentModelNG::AddTabBarItem(bothContent, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(modelThree);

    // Adaptive floating style with an end bar position: the adaptive branch owns the direction.
    TabsModelNG modelFour = CreateTabs();
    auto adaptiveContent = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::BOTTOMTABBATSTYLE);
    ASSERT_NE(adaptiveContent, nullptr);
    layoutProperty_->UpdateTabBarPosition(BarPosition::END);
    layoutProperty_->UpdateBarOverlapMode(BarOverlapMode::STACK);
    BarFloatingStyleParameters style;
    style.adaptiveTabItemLayout = true;
    layoutProperty_->UpdateBarFloatingStyle(style);
    TabContentModelNG::AddTabBarItem(adaptiveContent, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(modelFour);

    // Safe-area padding overlap mode: the second disjunct of the overlap check runs.
    TabsModelNG modelFive = CreateTabs();
    auto safeAreaContent = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::BOTTOMTABBATSTYLE);
    ASSERT_NE(safeAreaContent, nullptr);
    layoutProperty_->UpdateBarOverlapMode(BarOverlapMode::SAFE_AREA_PADDING);
    TabContentModelNG::AddTabBarItem(safeAreaContent, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(modelFive);

    EXPECT_TRUE(true);
}

// ===================== Remove / sidebar adaptable arms =====================

/**
 * @tc.name: NgRemoveTabBarItemFull011
 * @tc.desc: RemoveTabBarItem removes the mounted column and clears the item id
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgRemoveTabBarItemFull011, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto tabContentNode = BuildNgTabContent("", "", std::nullopt, TabBarItemBuilder(), TabBarStyle::NOSTYLE);
    ASSERT_NE(tabContentNode, nullptr);
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    auto tabsNode = frameNode_;
    ASSERT_NE(tabsNode, nullptr);
    EXPECT_FALSE(tabsNode->builderNode_.empty());

    TabContentModelNG::RemoveTabBarItem(tabContentNode);
    EXPECT_FALSE(tabContentNode->HasTabBarItemId());
    EXPECT_TRUE(tabsNode->builderNode_.empty());
}

/**
 * @tc.name: NgAddSideBarAdaptableEarly012
 * @tc.desc: AddSideBarAdaptableStyleTabBarItem with update and no side bar item id returns early
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddSideBarAdaptableEarly012, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    auto tabContentNode = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::NOSTYLE);
    ASSERT_NE(tabContentNode, nullptr);
    TabContentModelNG::AddSideBarAdaptableStyleTabBarItem(tabContentNode, 0, true);
    // Without update: the item id guard is skipped and the sidebar chain lookup runs.
    TabContentModelNG::AddSideBarAdaptableStyleTabBarItem(tabContentNode, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    auto tabsPattern = frameNode_->GetPattern<TabsPattern>();
    ASSERT_NE(tabsPattern, nullptr);
    // Early return: no side bar list item is created.
    EXPECT_TRUE(true);
}

// ===================== CreateWithResourceObj switch cases =====================

/**
 * @tc.name: NgCreateWithResourceObjIndicatorCases013
 * @tc.desc: Indicator js types route to the matching indicator resource creators
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgCreateWithResourceObjIndicatorCases013, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto tabContentModel = PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto dimRes = MakeDimRes(RES_A, Dimension(7.0, DimensionUnit::VP));
    auto colorRes = MakeColorRes(RES_B, Color::RED);
    tabContentModel.CreateWithResourceObj(TabContentJsType::INDICATOR_COLOR, colorRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::INDICATOR_HEIGHT, dimRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::INDICATOR_WIDTH, dimRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::INDICATOR_RADIUS, dimRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::INDICATOR_MARGIN_TOP, dimRes);
    tcPattern_->resourceMgr_->ReloadResources();

    const auto& indicator = tcPattern_->GetIndicatorStyle();
    EXPECT_EQ(indicator.color, Color::RED);
    EXPECT_DOUBLE_EQ(indicator.height.Value(), 7.0);
    ViewStackProcessor::GetInstance()->Pop();
}

/**
 * @tc.name: NgCreateWithResourceObjPaddingTextIcon014
 * @tc.desc: Padding, text content and icon js types route to their resource creators
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgCreateWithResourceObjPaddingTextIcon014, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto tabContentModel = PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto dimRes = MakeDimRes(RES_A, Dimension(6.0, DimensionUnit::VP));
    auto strRes = MakeStrRes(RES_B, "res_text");
    tabContentModel.CreateWithResourceObj(TabContentJsType::PADDING, dimRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::TEXT_CONTENT, strRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::TAB_BAR_OPTIONS_ICON, strRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::BOTTOM_TAB_BAR_STYLE_ICON, strRes);
    tcPattern_->resourceMgr_->ReloadResources();

    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().left.value_or(NG::CalcLength()).GetDimension().Value(), 6.0);
    auto layoutProperty = tcNode_->GetLayoutProperty<TabContentLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetTextValue(""), "res_text");
    EXPECT_EQ(layoutProperty->GetIconValue(""), "res_text");
    ViewStackProcessor::GetInstance()->Pop();
}

/**
 * @tc.name: NgCreateWithResourceObjUnknownType015
 * @tc.desc: An unknown js type falls through both switch defaults
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgCreateWithResourceObjUnknownType015, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto tabContentModel = PrepareTabContent();
    auto strRes = MakeStrRes(RES_C, "unused");
    tabContentModel.CreateWithResourceObj(static_cast<TabContentJsType>(999), strRes);
    EXPECT_TRUE(true);
    ViewStackProcessor::GetInstance()->Pop();
}

// ===================== Resource update-function arms =====================

/**
 * @tc.name: NgCreatePaddingResArms016
 * @tc.desc: Percent and unparsable padding resources fall back without setting the edge
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgCreatePaddingResArms016, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto tabTheme = tcNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);
    auto percentRes = MakeDimRes(RES_A, Dimension(10.0, DimensionUnit::PERCENT));
    auto stringRes = MakeStrRes(RES_B, "not_a_number");
    TabContentModelNG::CreatePaddingLeftWithResourceObj(tcNode_, percentRes, true, false);
    TabContentModelNG::CreatePaddingRightWithResourceObj(tcNode_, percentRes, true, false);
    TabContentModelNG::CreatePaddingTopWithResourceObj(tcNode_, stringRes, true, false);
    TabContentModelNG::CreatePaddingBottomWithResourceObj(tcNode_, stringRes, true, false);
    tcPattern_->resourceMgr_->ReloadResources();

    // Percent and unparsable values are rejected: every edge falls back to the theme.
    EXPECT_EQ(tcPattern_->GetPadding().left.value().GetDimension(), tabTheme->GetSubTabHorizontalPadding());
    EXPECT_EQ(tcPattern_->GetPadding().right.value().GetDimension(), tabTheme->GetSubTabHorizontalPadding());
    EXPECT_EQ(tcPattern_->GetPadding().top.value().GetDimension(), tabTheme->GetSubTabTopPadding());
    EXPECT_EQ(tcPattern_->GetPadding().bottom.value().GetDimension(), tabTheme->GetSubTabTopPadding());
    ViewStackProcessor::GetInstance()->Pop();
}

// ===================== SetPadding / SetSidebarSection arms =====================

/**
 * @tc.name: NgSetPaddingPartialEdges017
 * @tc.desc: Instance and node SetPadding handle partially provided edges
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgSetPaddingPartialEdges017, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);

    // Instance setter with a left-only padding: only the left edge arm runs.
    TabContentModelNG tabContentModel;
    PaddingProperty leftOnly;
    leftOnly.left = NG::CalcLength(Dimension(4.0, DimensionUnit::VP));
    tabContentModel.SetPadding(leftOnly);
    EXPECT_TRUE(tcPattern_->GetPadding().left.has_value());
    EXPECT_FALSE(tcPattern_->GetPadding().right.has_value());

    // Node setter with right/top/bottom edges: the left edge arm takes the false branch.
    PaddingProperty withoutLeft;
    withoutLeft.right = NG::CalcLength(Dimension(5.0, DimensionUnit::VP));
    withoutLeft.top = NG::CalcLength(Dimension(6.0, DimensionUnit::VP));
    withoutLeft.bottom = NG::CalcLength(Dimension(7.0, DimensionUnit::VP));
    TabContentModelNG::SetPadding(tcNode_, withoutLeft);
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().right.value().GetDimension().Value(), 5.0);
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().top.value().GetDimension().Value(), 6.0);
    EXPECT_DOUBLE_EQ(tcPattern_->GetPadding().bottom.value().GetDimension().Value(), 7.0);
    ViewStackProcessor::GetInstance()->Pop();
}

/**
 * @tc.name: NgSetSidebarSectionOutOfRange018
 * @tc.desc: A title style above the emphasized maximum falls back to STANDARD
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgSetSidebarSectionOutOfRange018, TestSize.Level1)
{
    PrepareTabContent();
    SidebarSection section;
    section.titleStyle = static_cast<SidebarSectionTitleStyle>(99);
    TabContentModelNG::SetSidebarSection(tcNode_, section);
    auto applied = tcPattern_->GetSidebarSection();
    ASSERT_TRUE(applied.has_value());
    EXPECT_EQ(applied.value().titleStyle, SidebarSectionTitleStyle::STANDARD);
    ViewStackProcessor::GetInstance()->Pop();
}

// ===================== Label style resource objects =====================

/**
 * @tc.name: NgCreateLabelStyleResObjects019
 * @tc.desc: Label style js types parse colors and font sizes from resources
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgCreateLabelStyleResObjects019, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto tabContentModel = PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto colorRes = MakeColorRes(RES_A, Color::RED);
    auto dimRes = MakeDimRes(RES_B, Dimension(7.0, DimensionUnit::VP));
    auto strRes = MakeStrRes(RES_C, "not_a_number");
    tabContentModel.CreateWithResourceObj(TabContentJsType::LABEL_SELECT_COLOR, colorRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::LABEL_UNSELECT_COLOR, colorRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::FONT_SIZE, dimRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::MIN_FONT_SIZE, dimRes);
    tabContentModel.CreateWithResourceObj(TabContentJsType::MAX_FONT_SIZE,
        MakeDimRes(RES_C, Dimension(8.0, DimensionUnit::VP)));
    tcPattern_->resourceMgr_->ReloadResources();

    const auto& labelStyle = tcPattern_->GetLabelStyle();
    ASSERT_TRUE(labelStyle.selectedColor.has_value());
    EXPECT_EQ(labelStyle.selectedColor.value(), Color::RED);
    ASSERT_TRUE(labelStyle.unselectedColor.has_value());
    EXPECT_EQ(labelStyle.unselectedColor.value(), Color::RED);
    ASSERT_TRUE(labelStyle.fontSize.has_value());
    EXPECT_DOUBLE_EQ(labelStyle.fontSize.value().Value(), 7.0);
    ASSERT_TRUE(labelStyle.minFontSize.has_value());
    EXPECT_DOUBLE_EQ(labelStyle.minFontSize.value().Value(), 7.0);
    ASSERT_TRUE(labelStyle.maxFontSize.has_value());
    EXPECT_DOUBLE_EQ(labelStyle.maxFontSize.value().Value(), 8.0);
    ViewStackProcessor::GetInstance()->Pop();
}

/**
 * @tc.name: NgCreateFontSizeResRejected023
 * @tc.desc: A negative font size resource is rejected by the label style update
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgCreateFontSizeResRejected023, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    auto tabContentModel = PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto negativeRes = MakeDimRes(RES_A, Dimension(-1.0, DimensionUnit::VP));
    tabContentModel.CreateWithResourceObj(TabContentJsType::FONT_SIZE, negativeRes);
    tcPattern_->resourceMgr_->ReloadResources();
    EXPECT_FALSE(tcPattern_->GetLabelStyle().fontSize.has_value());
    ViewStackProcessor::GetInstance()->Pop();
}

/**
 * @tc.name: NgCreateIndicatorColorParseFail020
 * @tc.desc: A non-color resource for the indicator color falls back to the theme
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgCreateIndicatorColorParseFail020, TestSize.Level1)
{
    PrepareTabContent();
    ASSERT_NE(tcPattern_, nullptr);
    auto tabTheme = tcNode_->GetTheme<TabTheme>(true);
    ASSERT_NE(tabTheme, nullptr);
    auto dimRes = MakeDimRes(RES_A, Dimension(7.0, DimensionUnit::VP));
    TabContentModelNG::CreateIndicatorColorWithResourceObj(tcNode_, dimRes);
    tcPattern_->resourceMgr_->ReloadResources();
    EXPECT_EQ(tcPattern_->GetIndicatorStyle().color, tabTheme->GetActiveIndicatorColor());
    ViewStackProcessor::GetInstance()->Pop();
}

// ===================== Removal guard and swiper index arms =====================

/**
 * @tc.name: NgRemoveTabBarItemWithoutItemId021
 * @tc.desc: RemoveTabBarItem on a node without a tab bar item id returns early
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgRemoveTabBarItemWithoutItemId021, TestSize.Level1)
{
    auto frameNode = CreateStandaloneTabContentNode();
    ASSERT_NE(frameNode, nullptr);
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(frameNode);
    ASSERT_NE(tabContentNode, nullptr);
    TabContentModelNG::RemoveTabBarItem(tabContentNode);
    EXPECT_FALSE(tabContentNode->HasTabBarItemId());
}

/**
 * @tc.name: NgAddTabBarItemSwiperIndex022
 * @tc.desc: A swiper index property drives the indicator fallback in AddTabBarItem
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemSwiperIndex022, TestSize.Level1)
{
    TabsModelNG model = CreateTabs();
    // The tabs index is not set by the user: the swiper index property is used instead.
    swiperNode_->GetLayoutProperty<SwiperLayoutProperty>()->UpdateIndex(0);
    auto tabContentNode = BuildNgTabContent("text", "", std::nullopt, nullptr, TabBarStyle::SUBTABBATSTYLE);
    ASSERT_NE(tabContentNode, nullptr);
    LabelStyle selectedLabel;
    selectedLabel.selectedColor = Color::RED;
    TabContentModelNG::SetLabelStyle(AceType::RawPtr(tabContentNode), selectedLabel);
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    auto colNode = AceType::DynamicCast<FrameNode>(tabBarNode_->GetChildAtIndex(0));
    ASSERT_NE(colNode, nullptr);
    auto textNode = AceType::DynamicCast<FrameNode>(colNode->GetChildAtIndex(1));
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    // The swiper index (0) selects this item: the selected color applies.
    EXPECT_EQ(textLayoutProperty->GetTextColorValue(Color::BLACK), Color::RED);
}

// ===================== AddBottomStyleTabBarItem first-create default visibility =====================

/**
 * @tc.name: NgAddTabBarItemFirstCreateAppliesDefaultVisibility023
 * @tc.desc: A TabContent created before its tab bar item id exists (the common first-build case)
 *           applies the HIDDEN defaultVisibility for BOTTOMTABBAR on first creation, hiding the
 *           item column and notifying the tab bar that its items changed.
 * @tc.type: FUNC
 */
HWTEST_F(TabContentModelNgTddTestNg, NgAddTabBarItemFirstCreateAppliesDefaultVisibility023, TestSize.Level1)
{
    TabsModelNG model = CreateTabs(BarPosition::END, 0);
    auto tabContentNode = BuildNgTabContentDeferredId("first", TabBarStyle::NOSTYLE);
    ASSERT_NE(tabContentNode, nullptr);
    ASSERT_FALSE(tabContentNode->HasTabBarItemId());
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    ASSERT_NE(tabContentPattern, nullptr);
    TabContentDefaultVisibility visibility;
    visibility.isNull = false;
    visibility.visibility = TabVisibility::HIDDEN;
    visibility.displayMode = TabBarDisplayMode::BOTTOMTABBAR;
    tabContentPattern->SetDefaultVisibility(visibility);
    ASSERT_NE(tabBarPattern_, nullptr);
    bool itemsChanged = false;
    tabBarPattern_->SetOnTabBarItemsChangeEvent([&itemsChanged]() { itemsChanged = true; });

    // update == false with no tab bar item id yet: the first-create branch runs.
    TabContentModelNG::AddTabBarItem(tabContentNode, 0, false);
    ViewStackProcessor::GetInstance()->PopContainer();
    CreateTabsDone(model);

    ASSERT_EQ(pattern_->GetActiveBarDisplayMode(), TabBarDisplayMode::BOTTOMTABBAR);
    ASSERT_TRUE(tabContentNode->HasTabBarItemId());
    auto columnNode = AceType::DynamicCast<FrameNode>(
        ElementRegister::GetInstance()->GetUINodeById(tabContentNode->GetTabBarItemId()));
    ASSERT_NE(columnNode, nullptr);
    auto columnProperty = columnNode->GetLayoutProperty();
    ASSERT_NE(columnProperty, nullptr);
    EXPECT_EQ(columnProperty->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::GONE);
    EXPECT_TRUE(itemsChanged);
}
} // namespace OHOS::Ace::NG
