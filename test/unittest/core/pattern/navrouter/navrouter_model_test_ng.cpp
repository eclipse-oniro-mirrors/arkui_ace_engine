/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include <cstddef>
#include <list>
#include <optional>
#include <string>

#include "gtest/gtest.h"
#define private public
#define protected public

#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/button/button_layout_property.h"
#include "core/components_ng/pattern/navigation/bar_item_layout_algorithm.h"
#include "core/components_ng/pattern/navigation/bar_item_pattern.h"
#include "core/components_ng/pattern/navigation/nav_bar_node.h"
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_content_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"
#include "core/components_ng/pattern/navrouter/navrouter_event_hub.h"
#include "core/components_ng/pattern/navrouter/navrouter_group_node.h"
#include "core/components_ng/pattern/navrouter/navrouter_model.h"
#include "core/components_ng/pattern/navrouter/navrouter_model_ng.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {

namespace {
// Title bar padding and icon dimension values shared by the branch tests below.
constexpr double TITLE_OPTION_PADDING_START = 24.0;
constexpr double TITLE_OPTION_PADDING_END = 16.0;
constexpr double TITLE_OPTION_PADDING_END_CUSTOM = 10.0;
constexpr double TITLE_BACK_BUTTON_WIDTH = 40.0;
constexpr double TITLE_BACK_ICON_WIDTH = 20.0;
constexpr double TITLE_BACK_ICON_HEIGHT = 24.0;
constexpr double TITLE_MENU_COMP_PADDING = 6.0;
constexpr double TITLE_MAX_PADDING_START = 16.0;

// Child indexes of the back button / title / subtitle / menu in the title bar children list.
constexpr int32_t TITLE_BAR_CHILD_INDEX_BACK_BUTTON = 0;
constexpr int32_t TITLE_BAR_CHILD_INDEX_TITLE = 1;
constexpr int32_t TITLE_BAR_CHILD_INDEX_SUBTITLE = 2;
constexpr int32_t TITLE_BAR_CHILD_INDEX_MENU = 3;

// Node ids of the two menu items added back to the menu after clearing its children.
constexpr int32_t MENU_ITEM_TWO_NODE_ID = 9566;
constexpr int32_t MENU_ITEM_THREE_NODE_ID = 9567;

// Menu item count expected by the MeasureMenu width assertions.
constexpr int32_t MENU_ITEM_COUNT = 2;

void CreateAndBindNavigationBarTheme()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto theme = AceType::MakeRefPtr<NavigationBarTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(theme));
}

// Node + pattern + layout wrapper combination used by the TitleBarLayoutAlgorithm branch tests below:
// the title bar layout property carries the given ideal size constraint shared with the wrapper.
struct TitleBarAlgorithmContext {
    RefPtr<TitleBarNode> titleBarNode;
    RefPtr<TitleBarPattern> titleBarPattern;
    RefPtr<LayoutWrapperNode> layoutWrapper;
    RefPtr<TitleBarLayoutProperty> titleBarLayoutProperty;
};

TitleBarAlgorithmContext CreateTitleBarAlgorithmContext(
    const std::string& tag, int32_t nodeId, float width, float height)
{
    TitleBarAlgorithmContext context;
    context.titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        tag, nodeId, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    context.titleBarPattern = context.titleBarNode->GetPattern<TitleBarPattern>();
    context.layoutWrapper = context.titleBarNode->CreateLayoutWrapper();
    context.titleBarLayoutProperty = context.titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    LayoutConstraintF layoutConstraint;
    layoutConstraint.selfIdealSize.width_ = width;
    layoutConstraint.selfIdealSize.height_ = height;
    context.titleBarLayoutProperty->layoutConstraint_ = layoutConstraint;
    context.titleBarLayoutProperty->contentConstraint_ = layoutConstraint;
    context.layoutWrapper->layoutProperty_ = context.titleBarLayoutProperty;
    return context;
}

// Creates a child layout wrapper bound to a standalone geometry node; the geometry is written to the
// output parameter so branch tests can assert sizes and offsets directly on it.
RefPtr<LayoutWrapperNode> CreateWrapperWithGeometry(const RefPtr<FrameNode>& node, RefPtr<GeometryNode>& geometry)
{
    auto wrapper = node->CreateLayoutWrapper(true);
    geometry = AceType::MakeRefPtr<GeometryNode>();
    wrapper->geometryNode_ = geometry;
    return wrapper;
}

// Creates a child wrapper with a standalone geometry node, registers it in the parent children map and
// returns the geometry node for direct assertions.
RefPtr<GeometryNode> BindChildWrapper(
    const RefPtr<LayoutWrapperNode>& layoutWrapper, int32_t index, const RefPtr<FrameNode>& node)
{
    auto wrapper = node->CreateLayoutWrapper(true);
    auto geometry = AceType::MakeRefPtr<GeometryNode>();
    wrapper->geometryNode_ = geometry;
    layoutWrapper->childrenMap_[index] = wrapper;
    layoutWrapper->currentChildCount_ = index + 1;
    return geometry;
}

// Writes the frame rect directly on the node geometry for union-rect computations.
void SetNodeFrameRect(const RefPtr<FrameNode>& node, float x, float y, float width, float height)
{
    node->geometryNode_->frame_.rect_ = RectF(x, y, width, height);
}

// Creates an effect component node used to wrap the menu of the title bar.
RefPtr<FrameNode> CreateEffectComponentNode(int32_t nodeId)
{
    return FrameNode::CreateFrameNode(V2::EFFECT_COMPONENT_ETS_TAG, nodeId, AceType::MakeRefPtr<Pattern>());
}

// Asserts the color picker geometry equals the expected frame size and margin offset.
void ExpectPickerGeometry(const RefPtr<GeometryNode>& pickerGeometry, const SizeF& size, const OffsetF& offset)
{
    EXPECT_EQ(pickerGeometry->GetFrameSize(), size);
    EXPECT_EQ(pickerGeometry->GetMarginFrameOffset(), offset);
}

// NavrouterTestNg0053 steps 2-3: InitializeTheme with option paddings and with theme margin fallback.
void CheckInitializeThemePaddings(const TitleBarAlgorithmContext& context,
    const RefPtr<TitleBarLayoutAlgorithm>& algorithm)
{
    context.titleBarPattern->options_.brOptions.paddingStart = CalcDimension(TITLE_OPTION_PADDING_START);
    context.titleBarPattern->options_.brOptions.paddingEnd = CalcDimension(TITLE_OPTION_PADDING_END);
    algorithm->InitializeTheme(context.titleBarNode, SizeF(400.0f, 56.0f));
    EXPECT_FLOAT_EQ(algorithm->paddingLeft_, 24.0f);
    EXPECT_FLOAT_EQ(algorithm->paddingLeftForBackButton_, 24.0f);
    EXPECT_FLOAT_EQ(algorithm->paddingRight_, 16.0f);
    EXPECT_FLOAT_EQ(algorithm->paddingRightForMenu_, 16.0f);
    context.titleBarPattern->options_.brOptions.paddingStart = std::nullopt;
    context.titleBarPattern->options_.brOptions.paddingEnd = std::nullopt;
    algorithm->InitializeTheme(context.titleBarNode, SizeF(400.0f, 56.0f));
    auto theme = NavigationGetTheme();
    ASSERT_NE(theme, nullptr);
    EXPECT_FLOAT_EQ(algorithm->paddingLeft_, static_cast<float>(theme->GetMarginLeft().ConvertToPx()));
    EXPECT_FLOAT_EQ(algorithm->paddingLeftForBackButton_,
        static_cast<float>(theme->GetMarginLeftForBackButton().ConvertToPx()));
    EXPECT_FLOAT_EQ(algorithm->paddingRight_, static_cast<float>(theme->GetMarginRight().ConvertToPx()));
    EXPECT_FLOAT_EQ(algorithm->paddingRightForMenu_,
        static_cast<float>(theme->GetMarginRightForMenu().ConvertToPx()));
}

// NavrouterTestNg0053 steps 4-5: MeasureSubtitle and MeasureBackButton on API twelve.
void CheckMeasureSubtitleAndBackButtonOnApiTwelve(const TitleBarAlgorithmContext& context,
    const RefPtr<TitleBarLayoutAlgorithm>& algorithm)
{
    auto backButton = FrameNode::CreateFrameNode("backButtonNode53", 9532, AceType::MakeRefPtr<ButtonPattern>());
    auto backButtonImage =
        FrameNode::CreateFrameNode("backButtonImageNode53", 9533, AceType::MakeRefPtr<ImagePattern>());
    auto subtitleNode = FrameNode::CreateFrameNode("subtitleNode53", 9534, AceType::MakeRefPtr<TextPattern>());
    context.titleBarNode->backButton_ = backButton;
    context.titleBarNode->subtitle_ = subtitleNode;
    backButton->children_.push_back(backButtonImage);
    context.titleBarNode->children_.push_back(backButton);
    context.titleBarNode->children_.push_back(subtitleNode);
    auto backButtonGeometry = BindChildWrapper(context.layoutWrapper, 0, backButton);
    auto subtitleGeometry = BindChildWrapper(context.layoutWrapper, 1, subtitleNode);

    algorithm->MeasureSubtitle(AceType::RawPtr(context.layoutWrapper), context.titleBarNode,
        context.titleBarLayoutProperty, SizeF(100.0f, 56.0f), 90.0f);
    ASSERT_TRUE(subtitleGeometry->GetParentLayoutConstraint().has_value());
    EXPECT_FLOAT_EQ(subtitleGeometry->GetParentLayoutConstraint()->maxSize.Height(), 0.35f * 56.0f);
    EXPECT_FLOAT_EQ(subtitleGeometry->GetParentLayoutConstraint()->maxSize.Width(), 90.0f);
    algorithm->backButtonWidth_ = Dimension(TITLE_BACK_BUTTON_WIDTH);
    algorithm->backIconWidth_ = Dimension(TITLE_BACK_ICON_WIDTH);
    algorithm->backIconHeight_ = Dimension(TITLE_BACK_ICON_HEIGHT);
    context.titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->showBackButton_ = true;
    algorithm->MeasureBackButton(
        AceType::RawPtr(context.layoutWrapper), context.titleBarNode, context.titleBarLayoutProperty);
    EXPECT_EQ(backButtonGeometry->GetFrameSize(), SizeF(40.0f, 40.0f));
    EXPECT_EQ(backButton->layoutProperty_->propVisibility_.value(), VisibleType::VISIBLE);
    EXPECT_NE(backButtonImage->GetLayoutProperty()->GetCalcLayoutConstraint(), nullptr);
}

// NavrouterTestNg0053 steps 6-7: GetTitleWidth for the nav destination title bar and the nav bar.
void CheckTitleWidthOnApiTwelve(const TitleBarAlgorithmContext& context,
    const RefPtr<NavDestinationGroupNode>& navDestination, const RefPtr<TitleBarLayoutAlgorithm>& algorithm)
{
    algorithm->paddingLeft_ = 10.0f;
    algorithm->paddingLeftForBackButton_ = 12.0f;
    algorithm->paddingRight_ = 14.0f;
    algorithm->paddingRightForMenu_ = 16.0f;
    algorithm->menuCompPadding_ = Dimension(TITLE_MENU_COMP_PADDING);
    algorithm->backButtonWidth_ = Dimension(TITLE_BACK_BUTTON_WIDTH);
    algorithm->showBackButton_ = true;
    algorithm->menuOccupiedWidth_ = 0.0f;
    navDestination->propPrevTitleIsCustom_ = false;
    EXPECT_FLOAT_EQ(algorithm->GetTitleWidth(context.titleBarNode, context.titleBarLayoutProperty,
        SizeF(400.0f, 56.0f)), 400.0f - (40.0f + 12.0f + 6.0f + 14.0f));
    auto navBar = NavBarNode::GetOrCreateNavBarNode(
        "navBarNode53", 9535, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    context.titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navBar));
    context.titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    context.titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    navBar->propPrevTitleIsCustom_ = false;
    navBar->propPrevMenuIsCustom_ = false;
    algorithm->menuOccupiedWidth_ = 30.0f;
    EXPECT_FLOAT_EQ(algorithm->GetTitleWidth(context.titleBarNode, context.titleBarLayoutProperty,
        SizeF(400.0f, 56.0f)), 400.0f - (10.0f + 40.0f + 6.0f + 30.0f + 14.0f + 6.0f));
}

// NavrouterTestNg0053 steps 8-9: GetFullTitleWidth with and without a centered full mode title.
void CheckFullTitleWidth(const RefPtr<TitleBarLayoutAlgorithm>& algorithm)
{
    algorithm->fullModeTitleCenter_ = true;
    algorithm->menuOccupiedWidth_ = 30.0f;
    algorithm->paddingRight_ = 14.0f;
    algorithm->menuCompPadding_ = Dimension(TITLE_MENU_COMP_PADDING);
    float occupiedWidth = 0.0f;
    algorithm->GetFullTitleWidth(false, occupiedWidth);
    EXPECT_FLOAT_EQ(occupiedWidth, 14.0f + 30.0f + 6.0f);
    occupiedWidth = 0.0f;
    algorithm->GetFullTitleWidth(true, occupiedWidth);
    EXPECT_FLOAT_EQ(occupiedWidth, 14.0f + 30.0f + 6.0f);
    algorithm->fullModeTitleCenter_ = false;
    occupiedWidth = 0.0f;
    algorithm->GetFullTitleWidth(true, occupiedWidth);
    EXPECT_FLOAT_EQ(occupiedWidth, 0.0f);
    occupiedWidth = 0.0f;
    algorithm->GetFullTitleWidth(false, occupiedWidth);
    EXPECT_FLOAT_EQ(occupiedWidth, 14.0f);
}

// NavrouterTestNg0055 child geometry nodes of back button, title, subtitle and menu.
struct TitleBarChildrenGeometry {
    RefPtr<GeometryNode> backButtonGeometry;
    RefPtr<GeometryNode> titleGeometry;
    RefPtr<GeometryNode> subtitleGeometry;
    RefPtr<GeometryNode> menuGeometry;
};

// NavrouterTestNg0055 / 0057 step1 children: back button, title, subtitle and menu bound to the title
// bar with preset frame sizes and wrappers registered in the title bar children map. Node ids start at
// baseId and the menu parent layout constraint uses the given max size.
TitleBarChildrenGeometry SetupTitleBarChildrenForTitleBarLayout(
    const TitleBarAlgorithmContext& context, int32_t baseId, const SizeF& menuMaxSize)
{
    TitleBarChildrenGeometry geometry;
    auto backButton =
        FrameNode::CreateFrameNode("backButtonNodeLayout", baseId, AceType::MakeRefPtr<ButtonPattern>());
    auto titleNode = FrameNode::CreateFrameNode(
        "titleNodeLayout", baseId + 1, AceType::MakeRefPtr<TextPattern>());
    auto subtitleNode = FrameNode::CreateFrameNode(
        "subtitleNodeLayout", baseId + 2, AceType::MakeRefPtr<TextPattern>());
    auto menuNode =
        FrameNode::CreateFrameNode("menuNodeLayout", baseId + 3, AceType::MakeRefPtr<ButtonPattern>());
    context.titleBarNode->backButton_ = backButton;
    context.titleBarNode->title_ = titleNode;
    context.titleBarNode->subtitle_ = subtitleNode;
    context.titleBarNode->menu_ = menuNode;
    context.titleBarNode->children_.push_back(backButton);
    context.titleBarNode->children_.push_back(titleNode);
    context.titleBarNode->children_.push_back(subtitleNode);
    context.titleBarNode->children_.push_back(menuNode);
    backButton->layoutProperty_ = AceType::MakeRefPtr<ButtonLayoutProperty>();
    backButton->layoutProperty_->propVisibility_ = VisibleType::VISIBLE;
    geometry.backButtonGeometry =
        BindChildWrapper(context.layoutWrapper, TITLE_BAR_CHILD_INDEX_BACK_BUTTON, backButton);
    geometry.titleGeometry = BindChildWrapper(context.layoutWrapper, TITLE_BAR_CHILD_INDEX_TITLE, titleNode);
    geometry.titleGeometry->SetFrameSize(SizeF(20.0f, 20.0f));
    geometry.subtitleGeometry = BindChildWrapper(context.layoutWrapper, TITLE_BAR_CHILD_INDEX_SUBTITLE, subtitleNode);
    geometry.subtitleGeometry->SetFrameSize(SizeF(20.0f, 20.0f));
    geometry.menuGeometry = BindChildWrapper(context.layoutWrapper, TITLE_BAR_CHILD_INDEX_MENU, menuNode);
    geometry.menuGeometry->SetFrameSize(SizeF(20.0f, 20.0f));
    LayoutConstraintF menuParentConstraint;
    menuParentConstraint.maxSize = menuMaxSize;
    geometry.menuGeometry->parentLayoutConstraint_ = menuParentConstraint;
    return geometry;
}

// NavrouterTestNg0055 steps 2-4: MeasureBackButton and LayoutBackButton below API ten.
void CheckBackButtonBranchesBelowApiTen(const TitleBarAlgorithmContext& context,
    const TitleBarChildrenGeometry& geometry, const RefPtr<TitleBarLayoutAlgorithm>& algorithm)
{
    algorithm->showBackButton_ = true;
    algorithm->MeasureBackButton(
        AceType::RawPtr(context.layoutWrapper), context.titleBarNode, context.titleBarLayoutProperty);
    EXPECT_EQ(
        geometry.backButtonGeometry->GetFrameSize().Width(), static_cast<float>(BACK_BUTTON_ICON_SIZE.ConvertToPx()));
    auto backButton = AceType::DynamicCast<FrameNode>(context.titleBarNode->backButton_);
    ASSERT_NE(backButton, nullptr);
    EXPECT_EQ(backButton->layoutProperty_->propVisibility_.value(), VisibleType::VISIBLE);
    algorithm->menuOccupiedHeight_ = 60.0f;
    algorithm->maxPaddingStart_ = Dimension(TITLE_MAX_PADDING_START);
    context.titleBarNode->SetUseContainerModalTitleHeight(false);
    algorithm->LayoutBackButton(
        AceType::RawPtr(context.layoutWrapper), context.titleBarNode, context.titleBarLayoutProperty);
    EXPECT_FLOAT_EQ(geometry.backButtonGeometry->GetMarginFrameOffset().GetX(), 16.0f);
    EXPECT_FLOAT_EQ(geometry.backButtonGeometry->GetMarginFrameOffset().GetY(),
        (60.0f - static_cast<float>(BACK_BUTTON_ICON_SIZE.ConvertToPx())) / 2.0f);
    context.titleBarNode->SetUseContainerModalTitleHeight(true);
    algorithm->LayoutBackButton(
        AceType::RawPtr(context.layoutWrapper), context.titleBarNode, context.titleBarLayoutProperty);
    EXPECT_FLOAT_EQ(geometry.backButtonGeometry->GetMarginFrameOffset().GetX(), 16.0f);
    EXPECT_FLOAT_EQ(geometry.backButtonGeometry->GetMarginFrameOffset().GetY(),
        (100.0f - static_cast<float>(BACK_BUTTON_ICON_SIZE.ConvertToPx())) / 2.0f);
    context.titleBarNode->SetUseContainerModalTitleHeight(false);
}

// NavrouterTestNg0055 steps 5-6: LayoutTitle and LayoutSubtitle with and without the back button.
void CheckTitleAndSubtitleBranchesBelowApiTen(const TitleBarAlgorithmContext& context,
    const TitleBarChildrenGeometry& geometry, const RefPtr<TitleBarLayoutAlgorithm>& algorithm)
{
    algorithm->showBackButton_ = true;
    algorithm->LayoutTitle(
        AceType::RawPtr(context.layoutWrapper), context.titleBarNode, context.titleBarLayoutProperty, 0.0f);
    EXPECT_FLOAT_EQ(geometry.titleGeometry->GetMarginFrameOffset().GetX(),
        static_cast<float>(
            (algorithm->maxPaddingStart_ + BACK_BUTTON_ICON_SIZE + NAV_HORIZONTAL_MARGIN_M).ConvertToPx()));
    algorithm->showBackButton_ = false;
    algorithm->LayoutTitle(
        AceType::RawPtr(context.layoutWrapper), context.titleBarNode, context.titleBarLayoutProperty, 0.0f);
    EXPECT_FLOAT_EQ(geometry.titleGeometry->GetMarginFrameOffset().GetX(), 16.0f);
    algorithm->showBackButton_ = true;
    algorithm->LayoutSubtitle(
        AceType::RawPtr(context.layoutWrapper), context.titleBarNode, context.titleBarLayoutProperty, 0.0f);
    EXPECT_FLOAT_EQ(geometry.subtitleGeometry->GetMarginFrameOffset().GetX(),
        static_cast<float>(
            (algorithm->maxPaddingStart_ + BACK_BUTTON_ICON_SIZE + NAV_HORIZONTAL_MARGIN_M).ConvertToPx()));
    algorithm->showBackButton_ = false;
    algorithm->LayoutSubtitle(
        AceType::RawPtr(context.layoutWrapper), context.titleBarNode, context.titleBarLayoutProperty, 0.0f);
    EXPECT_FLOAT_EQ(geometry.subtitleGeometry->GetMarginFrameOffset().GetX(), algorithm->paddingLeft_);
}

// NavrouterTestNg0055 step 7: LayoutMenu below API ten with an empty subtitle.
void CheckMenuBranchBelowApiTen(const TitleBarAlgorithmContext& context,
    const TitleBarChildrenGeometry& geometry, const RefPtr<TitleBarLayoutAlgorithm>& algorithm)
{
    algorithm->menuOccupiedHeight_ = 60.0f;
    algorithm->LayoutMenu(
        AceType::RawPtr(context.layoutWrapper), context.titleBarNode, context.titleBarLayoutProperty, 0.0f);
    EXPECT_FLOAT_EQ(geometry.menuGeometry->GetMarginFrameOffset().GetX(), 180.0f);
    EXPECT_FLOAT_EQ(geometry.menuGeometry->GetMarginFrameOffset().GetY(),
        (static_cast<float>(SINGLE_LINE_TITLEBAR_HEIGHT.ConvertToPx()) - 60.0f) / 2.0f);
}

// NavrouterTestNg0056 steps 2-4: MeasureMenu with more items than the max menu number, fewer items
// and a custom menu in mini mode on API twelve.
void CheckMeasureMenuBranchesOnApiTwelve(const TitleBarAlgorithmContext& context, const RefPtr<NavBarNode>& navBar,
    const RefPtr<FrameNode>& menuNode, const RefPtr<GeometryNode>& menuGeometry,
    const RefPtr<TitleBarLayoutAlgorithm>& algorithm)
{
    algorithm->MeasureMenu(AceType::RawPtr(context.layoutWrapper), context.titleBarNode,
        context.titleBarLayoutProperty);
    EXPECT_FLOAT_EQ(algorithm->menuOccupiedWidth_, 10.0f * MENU_ITEM_COUNT + 4.0f * 1);
    EXPECT_EQ(menuGeometry->GetFrameSize(), SizeF(24.0f, 20.0f));
    menuNode->children_.pop_back();
    menuNode->children_.pop_back();
    algorithm->MeasureMenu(AceType::RawPtr(context.layoutWrapper), context.titleBarNode,
        context.titleBarLayoutProperty);
    EXPECT_FLOAT_EQ(algorithm->menuOccupiedWidth_, 10.0f * 1 + 4.0f * 0);
    menuNode->children_.push_back(
        FrameNode::CreateFrameNode("menuItemTwo56b", MENU_ITEM_TWO_NODE_ID, AceType::MakeRefPtr<ButtonPattern>()));
    menuNode->children_.push_back(
        FrameNode::CreateFrameNode("menuItemThree56b", MENU_ITEM_THREE_NODE_ID, AceType::MakeRefPtr<ButtonPattern>()));
    navBar->propPrevMenuIsCustom_ = true;
    algorithm->menuOccupiedWidth_ = 0.0f;
    algorithm->MeasureMenu(AceType::RawPtr(context.layoutWrapper), context.titleBarNode,
        context.titleBarLayoutProperty);
    ASSERT_TRUE(menuGeometry->GetParentLayoutConstraint().has_value());
    EXPECT_FLOAT_EQ(menuGeometry->GetParentLayoutConstraint()->parentIdealSize.Height().value(),
        static_cast<float>(SINGLE_LINE_TITLEBAR_HEIGHT.ConvertToPx()));
    EXPECT_FLOAT_EQ(menuGeometry->GetParentLayoutConstraint()->parentIdealSize.Width().value(),
        static_cast<float>(MENU_ITEM_SIZE.ConvertToPx()) * MENU_ITEM_COUNT +
            static_cast<float>(algorithm->defaultPaddingStart_.ConvertToPx()));
    EXPECT_FLOAT_EQ(algorithm->menuOccupiedWidth_, menuGeometry->GetMarginFrameSize().Width());
    navBar->propPrevMenuIsCustom_ = false;
}

// NavrouterTestNg0056 steps 5-8: LayoutMenu for custom / non custom / free mode and right to left menus.
void CheckLayoutMenuBranchesOnApiTwelve(const TitleBarAlgorithmContext& context, const RefPtr<NavBarNode>& navBar,
    const RefPtr<GeometryNode>& menuGeometry, const RefPtr<TitleBarLayoutAlgorithm>& algorithm)
{
    menuGeometry->SetFrameSize(SizeF(20.0f, 20.0f));
    LayoutConstraintF menuParentConstraint;
    menuParentConstraint.maxSize.width_ = 200.0f;
    menuParentConstraint.maxSize.height_ = 100.0f;
    menuGeometry->parentLayoutConstraint_ = menuParentConstraint;
    algorithm->menuOccupiedHeight_ = 20.0f;
    navBar->propPrevMenuIsCustom_ = true;
    algorithm->LayoutMenu(AceType::RawPtr(context.layoutWrapper), context.titleBarNode,
        context.titleBarLayoutProperty, 0.0f);
    EXPECT_EQ(menuGeometry->GetMarginFrameOffset(), OffsetF(180.0f, 0.0f));
    navBar->propPrevMenuIsCustom_ = false;
    algorithm->paddingRight_ = 10.0f;
    algorithm->LayoutMenu(AceType::RawPtr(context.layoutWrapper), context.titleBarNode,
        context.titleBarLayoutProperty, 0.0f);
    EXPECT_EQ(menuGeometry->GetMarginFrameOffset(), OffsetF(170.0f, 18.0f));
    context.titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->paddingRightForMenu_ = 8.0f;
    algorithm->LayoutMenu(AceType::RawPtr(context.layoutWrapper), context.titleBarNode,
        context.titleBarLayoutProperty, 0.0f);
    EXPECT_EQ(menuGeometry->GetMarginFrameOffset(), OffsetF(172.0f, 18.0f));
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    MarginPropertyF menuMargin;
    menuMargin.left = 2.0f;
    menuMargin.right = 3.0f;
    menuGeometry->UpdateMargin(menuMargin);
    algorithm->LayoutMenu(AceType::RawPtr(context.layoutWrapper), context.titleBarNode,
        context.titleBarLayoutProperty, 0.0f);
    // menuWidth is the margin frame size 20 + 2 + 3, offsetX is 200 - 25 - 8 = 167,
    // mirrored by 300 - 167 - 20 = 113 and reduced by the margins 2 + 3.
    EXPECT_EQ(menuGeometry->GetMarginFrameOffset(), OffsetF(108.0f, 18.0f));
}

// PrasePaddingEnd branches: null parent / nav bar parent / nav destination parent without padding end /
// custom menu / padding covering the avoid width / avoid width reduced by the menu padding.
void CheckPrasePaddingEndBranches(const RefPtr<TitleBarLayoutAlgorithm>& algorithm,
    const RefPtr<TitleBarNode>& titleBarNode, const RefPtr<TitleBarPattern>& titleBarPattern)
{
    float avoidWidth = 50.0f;
    titleBarNode->parent_ = nullptr;
    EXPECT_TRUE(algorithm->PrasePaddingEnd(titleBarNode, avoidWidth));
    auto navBar = NavBarNode::GetOrCreateNavBarNode(
        "navBarNode52", 9521, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navBar));
    EXPECT_TRUE(algorithm->PrasePaddingEnd(titleBarNode, avoidWidth));
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "navDestinationNode52", 9522, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navDestination));
    EXPECT_TRUE(algorithm->PrasePaddingEnd(titleBarNode, avoidWidth));
    titleBarPattern->options_.brOptions.paddingEnd = CalcDimension(TITLE_OPTION_PADDING_END_CUSTOM);
    navDestination->propPrevMenuIsCustom_ = true;
    EXPECT_TRUE(algorithm->PrasePaddingEnd(titleBarNode, avoidWidth));
    navDestination->propPrevMenuIsCustom_ = false;
    algorithm->paddingRightForMenu_ = 100.0f;
    avoidWidth = 50.0f;
    EXPECT_FALSE(algorithm->PrasePaddingEnd(titleBarNode, avoidWidth));
    algorithm->paddingRightForMenu_ = 10.0f;
    avoidWidth = 50.0f;
    EXPECT_TRUE(algorithm->PrasePaddingEnd(titleBarNode, avoidWidth));
    EXPECT_FLOAT_EQ(avoidWidth, 40.0f);
}
} // namespace

class NavrouterModelTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void NavrouterModelTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
}
void NavrouterModelTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
}

void NavrouterModelTestNg::SetUp() {}
void NavrouterModelTestNg::TearDown() {}

/**
 * @tc.name: NavrouterTestNg0017
 * @tc.desc: Test NavRouterGroupNode::SetBackButtonEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0017, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navRouterGroupNode.
     */
    NavRouterModelNG model;
    model.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navRouterGroupNode = AceType::DynamicCast<NavRouterGroupNode>(frameNode);
    ASSERT_NE(navRouterGroupNode, nullptr);
    navRouterGroupNode->OnAttachToMainTree(false);
    ASSERT_EQ(navRouterGroupNode->GetParent(), nullptr);
    auto parent = NavigationGroupNode::GetOrCreateGroupNode(
        "parentNode", 11, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    navRouterGroupNode->parent_ = AceType::WeakClaim(AceType::RawPtr(parent));
    auto navDestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "navDestinationNode", 22, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navRouterGroupNode->navDestinationNode_ = navDestinationNode;
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 33, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    navDestinationNode->titleBarNode_ = titleBarNode;
    auto buttonNode = FrameNode::CreateFrameNode("buttonNode", 44, AceType::MakeRefPtr<ButtonPattern>());
    titleBarNode->backButton_ = buttonNode;
    ASSERT_NE(buttonNode->GetEventHub<EventHub>(), nullptr);
    auto eventHub = navDestinationNode->GetEventHub<NavDestinationEventHub>();
    auto onBack = []() { return true; };
    eventHub->onBackPressedEvent_ = onBack;
    auto layoutProperty = AceType::MakeRefPtr<NavigationLayoutProperty>();
    parent->layoutProperty_ = layoutProperty;

    auto stack = AceType::MakeRefPtr<NavigationStack>();
    auto preNavDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 55, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    std::pair<std::string, RefPtr<UINode>> p("test", preNavDestination);
    stack->navPathList_.push_back(p);
    parent->GetPattern<NavigationPattern>()->navigationStack_ = stack;
    navRouterGroupNode->OnAttachToMainTree(false);
}

/**
 * @tc.name: NavrouterTestNg0021
 * @tc.desc: Test NavigationPattern::TransitionWithAnimation with pop.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0021, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navRouterGroupNode.
     */
    NavRouterModelNG model;
    model.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navRouterGroupNode = AceType::DynamicCast<NavRouterGroupNode>(frameNode);
    ASSERT_NE(navRouterGroupNode, nullptr);
    auto parent = NavigationGroupNode::GetOrCreateGroupNode(
        "parentNode", 11, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navContentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "navContentNode", 12, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    parent->contentNode_ = navContentNode;
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "NavDestination", 22, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto contentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "contentNode", 23, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestination->contentNode_ = contentNode;
    auto preNavDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 33, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto preContentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "preContentNode", 34, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestination->contentNode_ = preContentNode;
    auto preDestinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 44, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto destinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 55, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto backButton = FrameNode::CreateFrameNode("BackButton", 66, AceType::MakeRefPtr<ButtonPattern>());

    preNavDestination->titleBarNode_ = preDestinationTitleBarNode;
    navDestination->titleBarNode_ = destinationTitleBarNode;

    auto pattern = parent->GetPattern<NavigationPattern>();
    auto stack = AceType::MakeRefPtr<NavigationStack>();
    pattern->navigationStack_ = stack;
    std::pair<std::string, RefPtr<UINode>> p1("23", preNavDestination);
    stack->navPathList_.push_back(p1);
    std::pair<std::string, RefPtr<UINode>> p2("22", navDestination);
    stack->navPathList_.push_back(p2);

    parent->isOnAnimation_ = true;
    auto onBackButtonEvent = [](GestureEvent&) -> bool {return true;};
    navDestination->backButtonEvent_ = onBackButtonEvent;
    bool isEntry = false;
    parent->CheckCanHandleBack(isEntry);
    bool isPop = true;
    EXPECT_TRUE(parent->isOnAnimation_);
    pattern->TransitionWithAnimation(preNavDestination, navDestination, isPop);
}

/**
 * @tc.name: NavrouterTestNg0022
 * @tc.desc: Test NavigationPattern::TransitionWithAnimation with push.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0022, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navRouterGroupNode.
     */
    NavRouterModelNG model;
    model.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navRouterGroupNode = AceType::DynamicCast<NavRouterGroupNode>(frameNode);
    ASSERT_NE(navRouterGroupNode, nullptr);
    auto parent = NavigationGroupNode::GetOrCreateGroupNode(
        "parentNode", 11, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto preNavDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "NavDestination", 22, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto preContentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "preContentNode", 23, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preNavDestination->contentNode_ = preContentNode;
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 33, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto contentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "contentNode", 34, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestination->contentNode_ = contentNode;
    auto preDestinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 44, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto destinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 55, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto backButton = FrameNode::CreateFrameNode("BackButton", 66, AceType::MakeRefPtr<ButtonPattern>());

    preNavDestination->titleBarNode_ = preDestinationTitleBarNode;
    navDestination->titleBarNode_ = destinationTitleBarNode;

    auto pattern = parent->GetPattern<NavigationPattern>();
    auto stack = AceType::MakeRefPtr<NavigationStack>();
    pattern->navigationStack_ = stack;
    std::pair<std::string, RefPtr<UINode>> p1("23", preNavDestination);
    stack->navPathList_.push_back(p1);
    parent->isOnAnimation_ = true;
    std::pair<std::string, RefPtr<UINode>> p2("22", navDestination);
    stack->navPathList_.push_back(p2);
    bool isPop = false;
    EXPECT_TRUE(parent->isOnAnimation_);
    pattern->TransitionWithAnimation(preNavDestination, navDestination, isPop);
}

/**
 * @tc.name: NavrouterTestNg0023
 * @tc.desc: Test NavigationGroupNode::AddChildToGroup.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0023, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navRouterGroupNode.
     */
    NavRouterModelNG model;
    model.Create();
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto navRouterGroupNode = AceType::DynamicCast<NavRouterGroupNode>(frameNode);
    ASSERT_NE(navRouterGroupNode, nullptr);
    auto parent = NavigationGroupNode::GetOrCreateGroupNode(
        "parentNode", 11, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    parent->GetPattern<NavigationPattern>()->SetNavigationStack(std::move(navigationStack));
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "NavDestination", 22, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto contentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "contentNode", 23, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestination->contentNode_ = contentNode;
    auto preNavDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 33, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto preContentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "preContentNode", 34, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preNavDestination->contentNode_ = preContentNode;
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 33, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto navContentNode = FrameNode::CreateFrameNode("BackButton", 44, AceType::MakeRefPtr<ButtonPattern>());
    parent->contentNode_ = navContentNode;
    parent->navBarNode_ = navBar;
    navRouterGroupNode->navDestinationNode_ = navDestination;

    auto preDestinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 55, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto destinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 66, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto backButton = FrameNode::CreateFrameNode("BackButton", 77, AceType::MakeRefPtr<ButtonPattern>());

    ASSERT_EQ(navBar->contentNode_, nullptr);
    parent->AddChildToGroup(backButton);
    ASSERT_NE(navBar->contentNode_, nullptr);
    parent->AddChildToGroup(backButton);
    ASSERT_NE(navBar->contentNode_, nullptr);
}

/**
 * @tc.name: NavrouterTestNg0024
 * @tc.desc: Test NavigationGroupNode::UpdateNavDestinationNodeWithoutMarkDirty.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0024, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navRouterGroupNode.
     */
    auto navigation = NavigationGroupNode::GetOrCreateGroupNode(
        "parentNode", 11, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "NavDestination", 22, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto contentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "contentNode", 23, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestination->contentNode_ = contentNode;
    auto preNavDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 33, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto preContentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "preContentNode", 34, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preNavDestination->contentNode_ = preContentNode;
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 33, []() { return AceType::MakeRefPtr<NavBarPattern>(); });

    auto preDestinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 55, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto destinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 66, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto backButton = FrameNode::CreateFrameNode("BackButton", 77, AceType::MakeRefPtr<ButtonPattern>());

    auto pattern = navigation->GetPattern<NavigationPattern>();

    auto stack = AceType::MakeRefPtr<NavigationStack>();
    pattern->navigationStack_ = stack;
    navigation->navBarNode_ = nullptr;
    navigation->UpdateNavDestinationNodeWithoutMarkDirty(nullptr);
    EXPECT_TRUE(stack->navPathList_.empty());
    ASSERT_EQ(navigation->navBarNode_, nullptr);

    std::pair<std::string, RefPtr<UINode>> p("test", preNavDestination);
    stack->navPathList_.push_back(p);

    auto preTopNavPath = pattern->navigationStack_->GetPreTopNavPath();
    EXPECT_EQ(preTopNavPath->second, nullptr);
    navigation->UpdateNavDestinationNodeWithoutMarkDirty(nullptr);
    EXPECT_EQ(stack->navPathList_.size(), 1);
    ASSERT_EQ(navigation->navBarNode_, nullptr);
}

/**
 * @tc.name: NavrouterTestNg0025
 * @tc.desc: Test NavigationGroupNode::SetBackButtonEvent.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0025, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigation.
     */
    auto navigation = NavigationGroupNode::GetOrCreateGroupNode(
        "parentNode", 11, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto navigationContentNode = FrameNode::GetOrCreateFrameNode(V2::NAVIGATION_CONTENT_ETS_TAG, 12,
        []() { return AceType::MakeRefPtr<NavigationContentPattern>(); });
    navigation->SetContentNode(navigationContentNode);
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "NavDestination", 22, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto contentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "contentNode", 23, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    navDestination->contentNode_ = contentNode;
    auto preNavDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "preNavDestination", 33, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto preContentNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "preContentNode", 34, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    preNavDestination->contentNode_ = preContentNode;
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 33, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto preDestinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 55, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto destinationTitleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 66, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto backButton = FrameNode::CreateFrameNode("BackButton", 77, AceType::MakeRefPtr<ButtonPattern>());
    auto eventHub = backButton->GetEventHub<EventHub>();
    auto pattern = navigation->GetPattern<NavigationPattern>();
    /**
     * @tc.steps: step2. call navigation->SetBackButtonEvent.
     */
    navigation->navBarNode_ = nullptr;
    navDestination->titleBarNode_ = destinationTitleBarNode;
    destinationTitleBarNode->backButton_ = backButton;
    backButton->eventHub_ = eventHub;
    navDestination->GetEventHub<NavDestinationEventHub>();
    navDestination->contentNode_ = nullptr;
    navigation->SetBackButtonEvent(navDestination);
    pattern->navigationMode_ = NavigationMode::STACK;
    auto stack = AceType::MakeRefPtr<NavigationStack>();
    std::pair<std::string, RefPtr<UINode>> p("test0", preNavDestination);
    std::pair<std::string, RefPtr<UINode>> p2("test", preNavDestination);
    stack->navPathList_.push_back(p);
    stack->navPathList_.push_back(p2);
    pattern->navigationStack_ = stack;
    ASSERT_EQ(pattern->navigationStack_->navPathList_.size(), 2);
    ASSERT_NE(AceType::DynamicCast<NavDestinationGroupNode>(pattern->GetPreNavDestination("test", preNavDestination)),
        nullptr);
    navDestination->GetPattern<NavDestinationPattern>()->customNode_ = preNavDestination;
    GestureEvent event;
    navDestination->backButtonEvent_(event);
    auto onBack = []() { return true; };
    navDestination->GetEventHub<NavDestinationEventHub>()->onBackPressedEvent_ = onBack;
    navDestination->contentNode_ = contentNode;
    eventHub->gestureEventHub_ = AceType::MakeRefPtr<GestureEventHub>(AceType::WeakClaim(AceType::RawPtr(eventHub)));
    navDestination->GetPattern<NavDestinationPattern>()->shallowBuilder_ = AceType::MakeRefPtr<ShallowBuilder>(
        []() { return FrameNode::CreateFrameNode("BackButton", 123, AceType::MakeRefPtr<ButtonPattern>()); });
    navDestination->GetPattern<NavDestinationPattern>()->customNode_ = preNavDestination;
    navigation->SetBackButtonEvent(navDestination);
    navDestination->backButtonEvent_(event);
    EXPECT_TRUE(navDestination->GetEventHub<NavDestinationEventHub>()->onBackPressedEvent_());
}

/**
 * @tc.name: NavrouterTestNg0027
 * @tc.desc: Test BarItemLayoutAlgorithm::Layout.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0027, TestSize.Level1)
{
    auto algorithm = AceType::MakeRefPtr<BarItemLayoutAlgorithm>();
    auto barItem = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, 11, []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProperty = AceType::MakeRefPtr<LayoutProperty>();
    auto textNode = FrameNode::CreateFrameNode("textNode", 22, AceType::MakeRefPtr<TextPattern>());

    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(barItem)), geometryNode, layoutProperty);

    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(barItem->text_, nullptr);
    barItem->text_ = textNode;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_NE(barItem->text_, nullptr);
}

/**
 * @tc.name: NavrouterTestNg0028
 * @tc.desc: Test TitleBarNode::FastPreviewUpdateChild.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0028, TestSize.Level1)
{
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 55, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto menu = FrameNode::CreateFrameNode("menu", 22, AceType::MakeRefPtr<TextPattern>());
    auto newChild = FrameNode::CreateFrameNode("newChild", 33, AceType::MakeRefPtr<TextPattern>());

    ASSERT_TRUE(titleBarNode->children_.empty());
    titleBarNode->FastPreviewUpdateChild(0, newChild);
    ASSERT_FALSE(titleBarNode->children_.empty());
    titleBarNode->FastPreviewUpdateChild(1, menu);
    ASSERT_EQ(titleBarNode->children_.size(), 2);
    titleBarNode->FastPreviewUpdateChild(2, newChild);
    ASSERT_EQ(titleBarNode->children_.size(), 2);
}

/**
 * @tc.name: NavrouterTestNg0029
 * @tc.desc: Test NavBarNode::AddChildToGroup && GetBarItemsString.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0029, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navBar newChild then call AddChildToGroup.
     */
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 11, []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    auto newChild = FrameNode::CreateFrameNode("newChild", 22, AceType::MakeRefPtr<TextPattern>());

    ASSERT_EQ(navBar->contentNode_, nullptr);
    navBar->AddChildToGroup(newChild);
    ASSERT_NE(navBar->contentNode_, nullptr);
    navBar->AddChildToGroup(newChild);
    ASSERT_EQ(navBar->contentNode_->children_.size(), 1);

    /**
     * @tc.steps: step2. create menu then construct navBar->menu_->children_.
     */
    auto menu = FrameNode::CreateFrameNode("menu", 33, AceType::MakeRefPtr<TextPattern>());
    auto child1 = FrameNode::CreateFrameNode("child1", 44, AceType::MakeRefPtr<TextPattern>());
    auto barItem = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, 55, []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    auto barItem2 = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, 66, []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    auto barItem3 = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, 67, []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    auto barItem4 = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, 68, []() { return AceType::MakeRefPtr<BarItemPattern>(); });

    auto icon = FrameNode::CreateFrameNode("icon", 77, AceType::MakeRefPtr<ImagePattern>());
    auto text = FrameNode::CreateFrameNode("text", 88, AceType::MakeRefPtr<TextPattern>());

    auto icon3 = FrameNode::CreateFrameNode("icon", 78, AceType::MakeRefPtr<ImagePattern>());
    auto text3 = FrameNode::CreateFrameNode("text", 89, AceType::MakeRefPtr<TextPattern>());

    auto icon4 = FrameNode::CreateFrameNode("icon", 80, AceType::MakeRefPtr<ImagePattern>());
    auto text4 = FrameNode::CreateFrameNode("text", 81, AceType::MakeRefPtr<TextPattern>());

    auto imageLayoutProperty = AceType::MakeRefPtr<ImageLayoutProperty>();
    auto textLayoutProperty = AceType::MakeRefPtr<TextLayoutProperty>();

    imageLayoutProperty->propImageSourceInfo_ = ImageSourceInfo();

    barItem2->icon_ = icon;
    barItem2->text_ = text;

    barItem3->icon_ = icon3;
    barItem3->text_ = text3;

    barItem4->icon_ = icon4;
    barItem4->text_ = text4;

    icon3->layoutProperty_ = imageLayoutProperty;
    text3->layoutProperty_ = textLayoutProperty;
    text->layoutProperty_ = nullptr;
    icon4->layoutProperty_ = nullptr;

    /**
     * @tc.steps: step3. call navBar->GetBarItemsString.
     */
    navBar->menu_ = menu;
    navBar->GetBarItemsString(true);
    ASSERT_TRUE(navBar->menu_->children_.empty());

    navBar->menu_->children_.push_back(child1);
    navBar->menu_->children_.push_back(barItem);
    navBar->menu_->children_.push_back(barItem2);
    navBar->menu_->children_.push_back(barItem3);
    navBar->menu_->children_.push_back(barItem4);
    navBar->GetBarItemsString(true);
    ASSERT_EQ(navBar->menu_->children_.size(), 5);
}

/**
 * @tc.name: NavrouterTestNg0030
 * @tc.desc: Test NavBarLayoutAlgorithm MeasureTitleBar.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0030, TestSize.Level1)
{
    auto algorithm = AceType::MakeRefPtr<NavBarLayoutAlgorithm>();
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 11, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProperty = AceType::MakeRefPtr<NavBarLayoutProperty>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(navBar)), geometryNode, layoutProperty);

    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto text4 = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto titleGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto titleLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    auto titleBarNode2 = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 23, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto childWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(titleBarNode2)), titleGeometryNode, titleLayoutProperty);
    auto subTitle =
        TitleBarNode::GetOrCreateTitleBarNode("subTitle", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto toolBarNode = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto navBarContentNode = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto toolBarChild = FrameNode::CreateFrameNode("text", 99, AceType::MakeRefPtr<TextPattern>());
    navBar->UpdatePrevMenuIsCustom(true);
    navBar->UpdatePrevToolBarIsCustom(true);

    LayoutConstraintF constraint;
    LayoutConstraintF constraint2;
    constraint.selfIdealSize.width_ = 20.0f;
    constraint.selfIdealSize.height_ = 30.0f;
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->propHideTitleBar_ = true;
    layoutProperty->contentConstraint_ = constraint2;
    // toolBarNode_ contentNode_

    navBar->contentNode_ = navBarContentNode;
    navBar->toolBarNode_ = toolBarNode;
    navBar->titleBarNode_ = titleBarNode;
    navBar->children_.push_back(text4);
    layoutWrapper->childrenMap_[0] = childWrapper;
    layoutWrapper->currentChildCount_ = 1;
    layoutProperty->propHideToolBar_ = false;

    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(layoutProperty->propHideTitleBar_.value());

    layoutProperty->propHideToolBar_ = true;
    layoutProperty->propHideTitleBar_ = false;
    titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->propTitleHeight_ = Dimension();
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(layoutProperty->propHideTitleBar_.value());
    ASSERT_TRUE(titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->HasTitleHeight());

    layoutProperty->propHideToolBar_ = false;
    toolBarNode->children_.push_back(toolBarChild);
    layoutProperty->propHideTitleBar_ = false;
    titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->propTitleHeight_ = std::nullopt;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(layoutProperty->propHideTitleBar_.value());
    ASSERT_FALSE(titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->HasTitleHeight());

    // subtitle_
    layoutProperty->propHideTitleBar_ = false;
    titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->propTitleHeight_ = std::nullopt;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(layoutProperty->propHideTitleBar_.value());
    ASSERT_FALSE(titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->HasTitleHeight());

    layoutProperty->propHideTitleBar_ = false;
    titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->propTitleHeight_ = std::nullopt;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FULL;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(layoutProperty->propHideTitleBar_.value());
    ASSERT_FALSE(titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->HasTitleHeight());

    titleBarNode->GetPattern<TitleBarPattern>()->SetTempTitleBarHeightVp(5.0f);
    layoutProperty->propHideTitleBar_ = false;
    titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->propTitleHeight_ = std::nullopt;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(layoutProperty->propHideTitleBar_.value());
    ASSERT_FALSE(titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->HasTitleHeight());

    titleBarNode->GetPattern<TitleBarPattern>()->SetTempTitleBarHeightVp(5.0f);
    layoutProperty->propHideTitleBar_ = false;
    titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->propTitleHeight_ = std::nullopt;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(layoutProperty->propHideTitleBar_.value());
    ASSERT_FALSE(titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->HasTitleHeight());

    titleBarNode->GetPattern<TitleBarPattern>()->SetTempTitleBarHeightVp(5.0f);
    layoutProperty->propHideTitleBar_ = false;
    titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->propTitleHeight_ = std::nullopt;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(layoutProperty->propHideTitleBar_.value());
    ASSERT_FALSE(titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>()->HasTitleHeight());
}

/**
 * @tc.name: NavrouterTestNg0034
 * @tc.desc: Test TitleBarLayoutAlgorithm::Measure.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0034, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navBar titleBarNode etc, construct layoutWrapper.
     */
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 11, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto backButton = FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<ImagePattern>());
    auto backButton2 = FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<ImagePattern>());
    auto menu = FrameNode::CreateFrameNode("BackButton", 34, AceType::MakeRefPtr<ButtonPattern>());
    auto menu2 = FrameNode::CreateFrameNode("BackButton", 34, AceType::MakeRefPtr<ButtonPattern>());
    auto subtitle = FrameNode::CreateFrameNode("BackButton", 35, AceType::MakeRefPtr<ButtonPattern>());
    auto title = FrameNode::CreateFrameNode("BackButton", 36, AceType::MakeRefPtr<TextPattern>());
    auto toolBarNode = FrameNode::CreateFrameNode("BackButton", 44, AceType::MakeRefPtr<ButtonPattern>());
    auto buttonNode = FrameNode::CreateFrameNode("BackButton", 55, AceType::MakeRefPtr<ImagePattern>());
    auto backButtonImageNode = FrameNode::CreateFrameNode("BackButton", 66, AceType::MakeRefPtr<ImagePattern>());

    titleBarNode->backButton_ = backButton;
    ASSERT_TRUE(titleBarNode->children_.empty());
    titleBarNode->children_.push_back(backButton);

    auto layoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto geometryNode = titleBarNode->geometryNode_;
    ASSERT_NE(geometryNode, nullptr);
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(titleBarNode)), geometryNode, layoutProperty);

    auto backLayoutProperty = backButton2->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(backLayoutProperty, nullptr);
    auto backGeometryNode = backButton2->geometryNode_;
    ASSERT_NE(backGeometryNode, nullptr);
    auto backButtonWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(backButton2)), backGeometryNode, backLayoutProperty);
    ASSERT_NE(backButtonWrapper, nullptr);
    layoutWrapper->childrenMap_[0] = backButtonWrapper;
    layoutWrapper->currentChildCount_ = 1;
    ASSERT_EQ(titleBarNode->GetChildIndexById(titleBarNode->GetBackButton()->GetId()), 0);
    ASSERT_NE(layoutWrapper->GetOrCreateChildByIndex(0), nullptr);

    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();

    LayoutConstraintF constraint;
    constraint.selfIdealSize.width_ = 20.0f;
    constraint.selfIdealSize.height_ = 30.0f;
    layoutProperty->layoutConstraint_ = constraint;
    EXPECT_FALSE(layoutProperty->contentConstraint_);
    layoutProperty->contentConstraint_ = constraint;
    /**
     * @tc.steps: step2. set menu and change properties, test TitleBarLayoutAlgorithm::MeasureBackButton.
     * @tc.expected: check whether the properties is correct.
     */
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(layoutProperty->propTitleMode_);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = true;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_TRUE(layoutProperty->propHideBackButton_.value());

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = false;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_FALSE(layoutProperty->propHideBackButton_.value());
    /**
     * @tc.steps: step3. set titleBarNode->backButton_ and change properties, test TitleBarLayoutAlgorithm::MeasureMenu.
     * @tc.expected: check whether the properties is correct.
     */
    titleBarNode->menu_ = menu;
    ASSERT_EQ(titleBarNode->children_.size(), 1);
    titleBarNode->children_.push_back(menu);

    auto menuLayoutProperty = menu2->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(menuLayoutProperty, nullptr);
    auto menuGeometryNode = menu2->geometryNode_;
    ASSERT_NE(menuGeometryNode, nullptr);
    auto menuWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(menu2)), menuGeometryNode, menuLayoutProperty);
    ASSERT_NE(menuWrapper, nullptr);
    layoutWrapper->childrenMap_[1] = menuWrapper;
    layoutWrapper->currentChildCount_ = 2;
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navBar));
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(navBar->propPrevMenuIsCustom_);

    navBar->propPrevMenuIsCustom_ = true;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(navBar->propPrevMenuIsCustom_.value());

    menu->children_.push_back(FrameNode::CreateFrameNode("BackButton", 30, AceType::MakeRefPtr<ButtonPattern>()));
    menu->children_.push_back(FrameNode::CreateFrameNode("BackButton", 31, AceType::MakeRefPtr<ButtonPattern>()));
    menu->children_.push_back(FrameNode::CreateFrameNode("BackButton", 32, AceType::MakeRefPtr<ButtonPattern>()));
    navBar->propPrevMenuIsCustom_ = false;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(navBar->propPrevMenuIsCustom_.value());
    /**
     * @tc.steps: step4. set title and change properties, test TitleBarLayoutAlgorithm::MeasureTitle.
     * @tc.expected: check whether the properties is correct.
     */
    titleBarNode->title_ = title;
    ASSERT_EQ(titleBarNode->children_.size(), 2);
    titleBarNode->children_.push_back(title);

    auto titleLayoutProperty = title->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(titleLayoutProperty, nullptr);
    auto titleGeometryNode = title->geometryNode_;
    ASSERT_NE(titleGeometryNode, nullptr);
    auto titleWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(title)), titleGeometryNode, titleLayoutProperty);
    ASSERT_NE(titleWrapper, nullptr);
    layoutWrapper->childrenMap_[2] = titleWrapper;
    layoutWrapper->currentChildCount_ = 3;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);
    ASSERT_NE(titleBarNode->backButton_, nullptr);

    titleBarNode->backButton_ = nullptr;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);
    ASSERT_EQ(titleBarNode->backButton_, nullptr);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    navBar->propPrevTitleIsCustom_ = true;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = false;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(navBar->propPrevTitleIsCustom_.value());

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    navBar->propPrevTitleIsCustom_ = true;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = true;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(navBar->propPrevTitleIsCustom_.value());

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    navBar->propPrevTitleIsCustom_ = true;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    layoutProperty->propHideBackButton_ = true;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(navBar->propPrevTitleIsCustom_.value());

    navBar->propPrevTitleIsCustom_ = false;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(navBar->propPrevTitleIsCustom_.value());

    navBar->propPrevTitleIsCustom_ = false;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = true;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(navBar->propPrevTitleIsCustom_.value());
    ASSERT_TRUE(layoutProperty->propHideBackButton_.value());
    /**
     * @tc.steps: step5. set subtitle and change properties ,test TitleBarLayoutAlgorithm::MeasureSubtitle.
     * @tc.expected: check whether the properties is correct.
     */
    titleBarNode->subtitle_ = subtitle;
    ASSERT_EQ(titleBarNode->children_.size(), 3);
    titleBarNode->children_.push_back(subtitle);

    auto subtitleLayoutProperty = subtitle->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(subtitleLayoutProperty, nullptr);
    auto subtitleGeometryNode = subtitle->geometryNode_;
    ASSERT_NE(subtitleGeometryNode, nullptr);
    auto subtitleWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(subtitle)), subtitleGeometryNode, subtitleLayoutProperty);
    ASSERT_NE(subtitleWrapper, nullptr);
    layoutWrapper->childrenMap_[3] = subtitleWrapper;
    layoutWrapper->currentChildCount_ = 4;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(layoutProperty->propHideBackButton_.value());

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);
    ASSERT_EQ(titleBarNode->backButton_, nullptr);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    titleBarNode->backButton_ = backButton;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);
    ASSERT_NE(titleBarNode->backButton_, nullptr);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAVBAR);
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::FREE);

    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = false;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAVBAR);
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::MINI);
    ASSERT_FALSE(layoutProperty->propHideBackButton_.value());
}

/**
 * @tc.name: NavrouterTestNg0035
 * @tc.desc: Test TitleBarLayoutAlgorithm::Layout.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0035, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navBar titleBarNode etc, construct layoutWrapper.
     */
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 11, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto backButton = FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<ImagePattern>());
    auto backButton2 = FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<ImagePattern>());
    auto menu = FrameNode::CreateFrameNode("BackButton", 34, AceType::MakeRefPtr<ButtonPattern>());
    auto menu2 = FrameNode::CreateFrameNode("BackButton", 34, AceType::MakeRefPtr<ButtonPattern>());
    auto subtitle = FrameNode::CreateFrameNode("BackButton", 35, AceType::MakeRefPtr<ButtonPattern>());
    auto title = FrameNode::CreateFrameNode("BackButton", 36, AceType::MakeRefPtr<TextPattern>());
    auto toolBarNode = FrameNode::CreateFrameNode("BackButton", 44, AceType::MakeRefPtr<ButtonPattern>());
    auto buttonNode = FrameNode::CreateFrameNode("BackButton", 55, AceType::MakeRefPtr<ImagePattern>());
    auto backButtonImageNode = FrameNode::CreateFrameNode("BackButton", 66, AceType::MakeRefPtr<ImagePattern>());

    auto layoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto geometryNode = titleBarNode->geometryNode_;
    ASSERT_NE(geometryNode, nullptr);
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(titleBarNode)), geometryNode, layoutProperty);

    LayoutConstraintF constraint;
    constraint.selfIdealSize.width_ = 20.0f;
    constraint.selfIdealSize.height_ = 30.0f;
    layoutProperty->layoutConstraint_ = constraint;
    EXPECT_FALSE(layoutProperty->contentConstraint_);
    layoutProperty->contentConstraint_ = constraint;

    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    /**
     * @tc.steps: step2. set backButton and change properties, test TitleBarLayoutAlgorithm::LayoutBackButton.
     * @tc.expected: check whether the properties is correct.
     */
    titleBarNode->backButton_ = backButton;
    ASSERT_TRUE(titleBarNode->children_.empty());
    titleBarNode->children_.push_back(backButton);

    auto backLayoutProperty = backButton->GetLayoutProperty<ImageLayoutProperty>();
    ASSERT_NE(backLayoutProperty, nullptr);
    auto backGeometryNode = backButton->geometryNode_;
    ASSERT_NE(backGeometryNode, nullptr);
    auto backButtonWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(backButton)), backGeometryNode, backLayoutProperty);
    ASSERT_NE(backButtonWrapper, nullptr);
    layoutWrapper->childrenMap_[0] = backButtonWrapper;
    layoutWrapper->currentChildCount_ = 1;
    ASSERT_EQ(titleBarNode->GetChildIndexById(titleBarNode->GetBackButton()->GetId()), 0);
    ASSERT_NE(layoutWrapper->GetOrCreateChildByIndex(0), nullptr);

    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(layoutProperty->propTitleMode_);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = true;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    EXPECT_TRUE(layoutProperty->propHideBackButton_.value());

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = false;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    EXPECT_FALSE(layoutProperty->propHideBackButton_.value());
    /**
     * @tc.steps: step3. set titleBarNode->title_ and change properties, test TitleBarLayoutAlgorithm::LayoutTitle.
     * @tc.expected: check whether the properties is correct.
     */
    titleBarNode->title_ = title;
    ASSERT_EQ(titleBarNode->children_.size(), 1);
    titleBarNode->children_.push_back(title);

    auto titleLayoutProperty = title->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(titleLayoutProperty, nullptr);
    auto titleGeometryNode = title->geometryNode_;
    ASSERT_NE(titleGeometryNode, nullptr);
    auto titleWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(title)), titleGeometryNode, titleLayoutProperty);
    ASSERT_NE(titleWrapper, nullptr);
    layoutWrapper->childrenMap_[1] = titleWrapper;
    layoutWrapper->currentChildCount_ = 2;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);
    ASSERT_NE(titleBarNode->backButton_, nullptr);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    backLayoutProperty->propVisibility_ = VisibleType::GONE;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);
    ASSERT_EQ(backLayoutProperty->propVisibility_.value(), VisibleType::GONE);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = true;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAVBAR);
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::MINI);
    EXPECT_TRUE(layoutProperty->propHideBackButton_.value());

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FULL;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAVBAR);
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::FULL);
    EXPECT_TRUE(layoutProperty->propHideBackButton_.value());

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    titleLayoutProperty->propContent_ = u"content";
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAVBAR);
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::FREE);
    EXPECT_TRUE(algorithm->isInitialTitle_);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->isInitialTitle_ = true;
    title->layoutProperty_ = AceType::MakeRefPtr<ButtonLayoutProperty>();
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAVBAR);
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::FREE);
    EXPECT_TRUE(algorithm->isInitialTitle_);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->isInitialTitle_ = false;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAVBAR);
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::FREE);
    EXPECT_FALSE(algorithm->isInitialTitle_);
    ASSERT_EQ(titleBarNode->GetPattern<TitleBarPattern>()->tempTitleOffsetY_, 0.0f);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->isInitialTitle_ = false;
    titleBarNode->GetPattern<TitleBarPattern>()->tempTitleOffsetY_ = 5.0f;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAVBAR);
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::FREE);
    EXPECT_FALSE(algorithm->isInitialTitle_);
    ASSERT_EQ(titleBarNode->GetPattern<TitleBarPattern>()->tempTitleOffsetY_, 5.0f);
    /**
     * @tc.steps: step4. set titleBarNode->subtitle_ and change properties, test
     * TitleBarLayoutAlgorithm::LayoutSubtitle.
     * @tc.expected: check whether the properties is correct.
     */
    titleBarNode->subtitle_ = subtitle;
    ASSERT_EQ(titleBarNode->children_.size(), 2);
    titleBarNode->children_.push_back(subtitle);

    auto subtitleLayoutProperty = subtitle->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(subtitleLayoutProperty, nullptr);
    auto subtitleGeometryNode = subtitle->geometryNode_;
    ASSERT_NE(subtitleGeometryNode, nullptr);
    auto subtitleWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(subtitle)), subtitleGeometryNode, subtitleLayoutProperty);
    ASSERT_NE(subtitleWrapper, nullptr);
    layoutWrapper->childrenMap_[2] = subtitleWrapper;
    layoutWrapper->currentChildCount_ = 3;
    subtitleGeometryNode->frame_.rect_.height_ = 20.0f;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(layoutProperty->propHideBackButton_.value());
    ASSERT_FALSE(algorithm->isInitialTitle_);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);
    ASSERT_NE(titleBarNode->GetBackButton(), nullptr);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    titleBarNode->backButton_ = nullptr;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);
    ASSERT_EQ(titleBarNode->GetBackButton(), nullptr);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->isInitialTitle_ = false;
    titleBarNode->GetPattern<TitleBarPattern>()->tempTitleOffsetY_ = 0.0f;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(algorithm->isInitialTitle_);
    ASSERT_EQ(titleBarNode->GetPattern<TitleBarPattern>()->tempTitleOffsetY_, 0.0f);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->isInitialTitle_ = false;
    titleBarNode->GetPattern<TitleBarPattern>()->tempTitleOffsetY_ = 20.0f;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(algorithm->isInitialTitle_);
    ASSERT_EQ(titleBarNode->GetPattern<TitleBarPattern>()->tempTitleOffsetY_, 20.0f);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::FULL;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::FULL);

    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = true;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::MINI);
    ASSERT_TRUE(layoutProperty->propHideBackButton_.value());

    titleGeometryNode->frame_.rect_.height_ = 20.0f;
    layoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    layoutProperty->propHideBackButton_ = false;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::MINI);
    ASSERT_FALSE(layoutProperty->propHideBackButton_.value());

    /**
     * @tc.steps: step5. set titleBarNode->menu_ and change properties, test TitleBarLayoutAlgorithm::LayoutMenu.
     * @tc.expected: check whether the properties is correct.
     */
    titleBarNode->menu_ = menu;
    ASSERT_EQ(titleBarNode->children_.size(), 3);
    titleBarNode->children_.push_back(menu);

    auto menuLayoutProperty = menu2->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(menuLayoutProperty, nullptr);
    auto menuGeometryNode = menu2->geometryNode_;
    ASSERT_NE(menuGeometryNode, nullptr);
    auto menuWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(menu2)), menuGeometryNode, menuLayoutProperty);
    ASSERT_NE(menuWrapper, nullptr);
    layoutWrapper->childrenMap_[3] = menuWrapper;
    layoutWrapper->currentChildCount_ = 4;
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navBar));
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_NE(layoutProperty->propTitleMode_.value(), NavigationTitleMode::FREE);

    layoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::FREE);

    layoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    subtitleGeometryNode->frame_.rect_.height_ = 0.0f;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_EQ(layoutProperty->propTitleMode_.value(), NavigationTitleMode::MINI);
    ASSERT_EQ(subtitleGeometryNode->frame_.rect_.height_, 0.0f);
}

/**
 * @tc.name: NavrouterTestNg0036
 * @tc.desc: Test NavigationStack.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0036, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigationStack.
     */
    auto backButton = FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<ImagePattern>());
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    RefPtr<UINode> navDestinationNode;
    int32_t lastIndex;
    /**
     * @tc.steps: step2. call get function.
     * @tc.expected: navigationStack->navPathList_.empty() is true.
     */
    ASSERT_TRUE(navigationStack->navPathList_.empty());
    navigationStack->GetAllPathName();
    ASSERT_TRUE(navigationStack->navPathList_.empty());
    navigationStack->Get();
    ASSERT_TRUE(navigationStack->navPathList_.empty());
    navigationStack->Get("test", navDestinationNode, lastIndex);
    ASSERT_TRUE(navigationStack->navPathList_.empty());
    navigationStack->GetPre("test", backButton);
    ASSERT_TRUE(navigationStack->navPathList_.empty());
    /**
     * @tc.steps: step3. add element to navigationStack->navPathList_.
     */
    navigationStack->navPathList_.push_back({ "test", backButton });
    navigationStack->GetPre("test", backButton);
    navigationStack->navPathList_.push_back({ "test1", backButton });
    navigationStack->GetPre("test", backButton);
    navigationStack->GetPre("test2", backButton);
    navigationStack->Get("test3", navDestinationNode, lastIndex);
    navigationStack->GetAllPathName();
    navigationStack->navPathList_.clear();
    /**
     * @tc.steps: step4. call Remove function.
     * @tc.expected: navigationStack->navPathList_.empty() is true.
     */
    navigationStack->Remove();
    navigationStack->Remove("test");
    ASSERT_TRUE(navigationStack->navPathList_.empty());
    for (int i = 0; i < 3; i++) {
        std::pair<std::string, RefPtr<UINode>> p("test" + std::to_string(i), backButton);
        navigationStack->navPathList_.push_back(p);
    }
    navigationStack->Remove();
    ASSERT_FALSE(navigationStack->navPathList_.empty());
    ASSERT_EQ(navigationStack->navPathList_.size(), 2);
    for (int i = 0; i < 3; i++) {
        navigationStack->Remove("test" + std::to_string(i));
    }
    ASSERT_TRUE(navigationStack->navPathList_.empty());

    for (int i = 1; i <= 3; i++) {
        std::pair<std::string, RefPtr<UINode>> p("test" + std::to_string(i), backButton);
        navigationStack->navPathList_.push_back(p);
    }
    for (int i = 0; i <= 4; i++) {
        navigationStack->Remove("test" + std::to_string(i), backButton);
    }
    ASSERT_TRUE(navigationStack->navPathList_.empty());
}

/**
 * @tc.name: NavrouterTestNg0037
 * @tc.desc: Test NavigationStack.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0037, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create navigationStack.
     * @tc.expected: check whether the properties is correct.
     */
    auto backButton = FrameNode::CreateFrameNode("BackButton", 33, AceType::MakeRefPtr<ImagePattern>());
    auto navigationStack = AceType::MakeRefPtr<NavigationStack>();
    auto routeInfo = AceType::MakeRefPtr<RouteInfo>();
    for (int i = 0; i <= 3; i++) {
        for (int j = 0; j <= 2 + i; j++) {
            navigationStack->Add(
                "test" + std::to_string(j == 1 ? 0 : j), backButton, static_cast<NavRouteMode>(i), routeInfo);
        }
        navigationStack->navPathList_.clear();
    }
    ASSERT_TRUE(navigationStack->navPathList_.empty());
}

/**
 * @tc.name: NavrouterTestNg0038
 * @tc.desc: Test BarItemPattern.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0038, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create BarItemNode.
     * @tc.expected: check whether the properties is correct.
     */
    CreateAndBindNavigationBarTheme();
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, 1, []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    ASSERT_NE(barItemNode, nullptr);
    auto barItemPattern = barItemNode->GetPattern<BarItemPattern>();
    ASSERT_NE(barItemPattern, nullptr);
    barItemPattern->AttachToFrameNode(AceType::WeakClaim(AceType::RawPtr(barItemNode)));
    ASSERT_NE(barItemPattern->GetHost(), nullptr);

    barItemNode->icon_ = FrameNode::CreateFrameNode("icon", 2, AceType::MakeRefPtr<ImagePattern>());
    barItemNode->text_ = FrameNode::CreateFrameNode("text", 3, AceType::MakeRefPtr<TextPattern>());

    barItemPattern->UpdateBarItemActiveStatusResource();
    ASSERT_EQ(barItemPattern->status_, NavToolbarItemStatus::NORMAL);
    ASSERT_EQ(barItemPattern->iconStatus_, ToolbarIconStatus::INITIAL);
    /**
     * @tc.steps: step2. change status_ and iconStatus_.
     * @tc.expected: check whether the properties is correct.
     */
    std::cout<<"trigger change status"<< std::endl;
    barItemPattern->status_ = NavToolbarItemStatus::ACTIVE;
    barItemPattern->iconStatus_ = ToolbarIconStatus::INITIAL;
    barItemPattern->UpdateBarItemActiveStatusResource();
    ASSERT_EQ(barItemPattern->status_, NavToolbarItemStatus::ACTIVE);
    ASSERT_EQ(barItemPattern->iconStatus_, ToolbarIconStatus::ACTIVE);

    barItemPattern->UpdateBarItemActiveStatusResource();
    ASSERT_EQ(barItemPattern->status_, NavToolbarItemStatus::ACTIVE);
    ASSERT_EQ(barItemPattern->iconStatus_, ToolbarIconStatus::INITIAL);

    barItemPattern->status_ = NavToolbarItemStatus::NORMAL;
    barItemPattern->iconStatus_ = ToolbarIconStatus::ACTIVE;
    barItemPattern->UpdateBarItemActiveStatusResource();
    ASSERT_EQ(barItemPattern->status_, NavToolbarItemStatus::NORMAL);
    ASSERT_EQ(barItemPattern->iconStatus_, ToolbarIconStatus::ACTIVE);
}

/**
 * @tc.name: NavrouterTestNg0039
 * @tc.desc: Test BarItemPattern.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0039, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create BarItemNode.
     */
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, 1, []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    ASSERT_NE(barItemNode, nullptr);
    auto barItemPattern = barItemNode->GetPattern<BarItemPattern>();
    ASSERT_NE(barItemPattern, nullptr);
    barItemPattern->AttachToFrameNode(AceType::WeakClaim(AceType::RawPtr(barItemNode)));
    ASSERT_NE(barItemPattern->GetHost(), nullptr);

    auto textNode = FrameNode::CreateFrameNode("text", 3, AceType::MakeRefPtr<TextPattern>());
    auto iconNode = FrameNode::CreateFrameNode("icon", 2, AceType::MakeRefPtr<ImagePattern>());

    barItemNode->icon_ = iconNode;
    barItemNode->text_ = textNode;

    auto layoutWrapper = barItemNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto algorithm = AceType::MakeRefPtr<BarItemLayoutAlgorithm>();
    ASSERT_NE(algorithm, nullptr);

    barItemNode->children_.push_back(textNode);

    auto textLayoutWrapper = textNode->CreateLayoutWrapper();
    textLayoutWrapper->GetLayoutProperty()->contentConstraint_ = LayoutConstraintF();
    layoutWrapper->GetLayoutProperty()->layoutConstraint_ = LayoutConstraintF();

    auto barItemLayoutProperty = layoutWrapper->GetLayoutProperty();
    barItemLayoutProperty->layoutConstraint_ = LayoutConstraintF();
    barItemLayoutProperty->contentConstraint_ = LayoutConstraintF();
    ASSERT_EQ(barItemLayoutProperty, layoutWrapper->GetLayoutProperty());

    layoutWrapper->childrenMap_[0] = textLayoutWrapper;
    layoutWrapper->currentChildCount_ = 1;
    /**
     * @tc.steps: step2. create mock theme manager.
     */
    CreateAndBindNavigationBarTheme();
    /**
     * @tc.steps: step3. call algorithm->Measure then change isInToolbar_.
     */
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(barItemNode->isInToolbar_);

    barItemNode->isInToolbar_ = true;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(barItemNode->isInToolbar_);

    auto temp = LayoutConstraintF();
    temp.maxSize = SizeF(300, 300);
    barItemLayoutProperty->contentConstraint_ = temp;
    barItemLayoutProperty->layoutConstraint_ = temp;
    textLayoutWrapper->GetGeometryNode()->SetContentSize(SizeF(500, 500));
    ASSERT_EQ(barItemLayoutProperty->CreateChildConstraint().maxSize.Width(), 300);

    barItemNode->isInToolbar_ = true;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(barItemNode->isInToolbar_);

    temp.maxSize = SizeF(300, 300);
    barItemLayoutProperty->contentConstraint_ = temp;
    barItemLayoutProperty->layoutConstraint_ = temp;
    textLayoutWrapper->GetGeometryNode()->SetContentSize(SizeF(500, 500));
    ASSERT_EQ(barItemLayoutProperty->CreateChildConstraint().maxSize.Width(), 300);

    barItemNode->isInToolbar_ = true;
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(barItemNode->isInToolbar_);
}

/**
 * @tc.name: NavrouterTestNg0040
 * @tc.desc: Test BarItemLayoutAlgorithm::Layout.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0040, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create BarItemNode.
     */
    auto barItemNode = BarItemNode::GetOrCreateBarItemNode(
        V2::BAR_ITEM_ETS_TAG, 1, []() { return AceType::MakeRefPtr<BarItemPattern>(); });
    ASSERT_NE(barItemNode, nullptr);
    auto barItemPattern = barItemNode->GetPattern<BarItemPattern>();
    ASSERT_NE(barItemPattern, nullptr);
    barItemPattern->AttachToFrameNode(AceType::WeakClaim(AceType::RawPtr(barItemNode)));
    ASSERT_NE(barItemPattern->GetHost(), nullptr);

    auto textNode = FrameNode::CreateFrameNode("text", 3, AceType::MakeRefPtr<TextPattern>());
    auto iconNode = FrameNode::CreateFrameNode("icon", 2, AceType::MakeRefPtr<ImagePattern>());

    barItemNode->icon_ = iconNode;
    barItemNode->text_ = textNode;

    auto layoutWrapper = barItemNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto algorithm = AceType::MakeRefPtr<BarItemLayoutAlgorithm>();
    ASSERT_NE(algorithm, nullptr);

    barItemNode->children_.push_back(textNode);
    barItemNode->children_.push_back(iconNode);

    auto textLayoutWrapper = textNode->CreateLayoutWrapper();
    textLayoutWrapper->GetLayoutProperty()->contentConstraint_ = LayoutConstraintF();
    layoutWrapper->GetLayoutProperty()->layoutConstraint_ = LayoutConstraintF();

    auto iconLayoutWrapper = iconNode->CreateLayoutWrapper();
    iconLayoutWrapper->GetLayoutProperty()->contentConstraint_ = LayoutConstraintF();

    auto barItemLayoutProperty = layoutWrapper->GetLayoutProperty();
    barItemLayoutProperty->layoutConstraint_ = LayoutConstraintF();
    barItemLayoutProperty->contentConstraint_ = LayoutConstraintF();
    ASSERT_EQ(barItemLayoutProperty, layoutWrapper->GetLayoutProperty());

    layoutWrapper->childrenMap_[0] = textLayoutWrapper;
    layoutWrapper->childrenMap_[1] = iconLayoutWrapper;
    layoutWrapper->currentChildCount_ = 2;
    /**
     * @tc.steps: step2. create mock theme manager.
     */
    CreateAndBindNavigationBarTheme();
    /**
     * @tc.steps: step3. call algorithm->Layout then change isInToolbar_.
     */
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_FALSE(barItemNode->isInToolbar_);

    barItemNode->isInToolbar_ = true;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    ASSERT_TRUE(barItemNode->isInToolbar_);
}

/**
 * @tc.name: NavrouterTestNg0041
 * @tc.desc: Test TitleBarLayoutAlgorithm::LayoutMenu
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0041, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create titleBarNode.
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 1, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto menuNode = FrameNode::CreateFrameNode("menuNode", 2, AceType::MakeRefPtr<ButtonPattern>());
    auto parent = NavBarNode::GetOrCreateNavBarNode("parent", 3, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(parent));
    auto layoutWrapper = titleBarNode->CreateLayoutWrapper();
    auto titleBarLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    layoutWrapper->layoutProperty_ = titleBarLayoutProperty;

    auto menuWrapper = menuNode->CreateLayoutWrapper();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    GeometryProperty geo;
    geo.rect_ = RectF(0, 0, 20, 20);
    geometryNode->frame_ = geo;
    geometryNode->parentLayoutConstraint_ = LayoutConstraintF();
    menuWrapper->geometryNode_ = geometryNode;
    titleBarNode->menu_ = menuNode;
    titleBarNode->children_.push_back(menuNode);
    layoutWrapper->AppendChild(menuWrapper);
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();

    auto pipeline = PipelineContext::GetCurrentContext();
    pipeline->minPlatformVersion_ = 10;
    algorithm->LayoutMenu(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::FULL;
    algorithm->LayoutMenu(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);
    ASSERT_EQ(titleBarLayoutProperty->propTitleMode_.value(), NavigationTitleMode::FULL);
}

/**
 * @tc.name: NavrouterTestNg0042
 * @tc.desc: Test TitleBarLayoutAlgorithm::LayoutSubtitle
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0042, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create titleBarNode.
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 1, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto subtitle = FrameNode::CreateFrameNode("menuNode", 2, AceType::MakeRefPtr<ButtonPattern>());
    auto parent = NavBarNode::GetOrCreateNavBarNode("parent", 3, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(parent));
    auto layoutWrapper = titleBarNode->CreateLayoutWrapper();
    auto titleBarLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    layoutWrapper->layoutProperty_ = titleBarLayoutProperty;
    auto backButton = FrameNode::CreateFrameNode("menuNode", 2, AceType::MakeRefPtr<ButtonPattern>());
    backButton->layoutProperty_ = AceType::MakeRefPtr<LayoutProperty>();
    backButton->layoutProperty_->propVisibility_ = VisibleType::VISIBLE;
    titleBarNode->backButton_ = backButton;

    auto subtitleWrapper = subtitle->CreateLayoutWrapper();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    GeometryProperty geo;
    geo.rect_ = RectF(0, 0, 20, 20);
    geometryNode->frame_ = geo;
    geometryNode->parentLayoutConstraint_ = LayoutConstraintF();
    subtitleWrapper->geometryNode_ = geometryNode;
    titleBarNode->subtitle_ = subtitle;
    titleBarNode->children_.push_back(subtitle);
    layoutWrapper->AppendChild(subtitleWrapper);
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();

    auto pipeline = PipelineContext::GetCurrentContext();
    pipeline->minPlatformVersion_ = 10;
    titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    algorithm->LayoutSubtitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->LayoutSubtitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);
    pipeline->minPlatformVersion_ = 9;
    algorithm->LayoutSubtitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);
    ASSERT_EQ(titleBarLayoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAV_DESTINATION);
}

/**
 * @tc.name: NavrouterTestNg0043
 * @tc.desc: Test TitleBarLayoutAlgorithm::LayoutTitle
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0043, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create titleBarNode.
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 1, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto titlePattern = titleBarNode->GetPattern<TitleBarPattern>();
    auto title = FrameNode::CreateFrameNode("menuNode", 2, AceType::MakeRefPtr<TextPattern>());
    auto parent = NavDestinationGroupNode::GetOrCreateGroupNode(
        "parent", 3, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(parent));
    auto layoutWrapper = titleBarNode->CreateLayoutWrapper();
    auto titleBarLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    layoutWrapper->layoutProperty_ = titleBarLayoutProperty;
    auto backButton = FrameNode::CreateFrameNode("menuNode", 4, AceType::MakeRefPtr<ButtonPattern>());
    backButton->layoutProperty_ = AceType::MakeRefPtr<LayoutProperty>();
    backButton->layoutProperty_->propVisibility_ = VisibleType::VISIBLE;
    titleBarNode->backButton_ = backButton;

    auto titleWrapper = title->CreateLayoutWrapper();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    GeometryProperty geo;
    geo.rect_ = RectF(0, 0, 20, 20);
    geometryNode->frame_ = geo;
    geometryNode->parentLayoutConstraint_ = LayoutConstraintF();
    titleWrapper->geometryNode_ = geometryNode;
    titleBarNode->title_ = title;
    titleBarNode->children_.push_back(title);
    layoutWrapper->AppendChild(titleWrapper);
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();

    auto pipeline = PipelineContext::GetCurrentContext();
    titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    backButton->layoutProperty_->propVisibility_ = VisibleType::INVISIBLE;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    pipeline->minPlatformVersion_ = 10;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    backButton->layoutProperty_->propVisibility_ = VisibleType::VISIBLE;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    auto parent2 =
        NavBarNode::GetOrCreateNavBarNode("parent2", 5, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(parent2));
    parent2->propPrevTitleIsCustom_ = true;
    titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    titleBarLayoutProperty->propHideBackButton_ = true;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);
    pipeline->minPlatformVersion_ = 9;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::FULL;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    pipeline->minPlatformVersion_ = 10;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    parent2->propPrevTitleIsCustom_ = false;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);
    ASSERT_TRUE(parent2->propPrevTitleIsCustom_);

    titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->isInitialTitle_ = true;
    auto temp = title->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(temp, nullptr);
    temp->propContent_ = u"content";
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);
    ASSERT_FALSE(algorithm->isInitialTitle_);

    algorithm->isInitialTitle_ = true;
    title->layoutProperty_ = nullptr;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    algorithm->isInitialTitle_ = true;
    parent2->propPrevTitleIsCustom_ = true;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);

    algorithm->isInitialTitle_ = false;
    titlePattern->tempTitleOffsetY_ = 0.0f;
    algorithm->LayoutTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, 40);
    ASSERT_FALSE(algorithm->isInitialTitle_);
}

/**
 * @tc.name: NavrouterTestNg0044
 * @tc.desc: Test TitleBarLayoutAlgorithm::LayoutBackButton
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0044, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create titleBarNode.
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 1, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto titlePattern = titleBarNode->GetPattern<TitleBarPattern>();
    auto backButtonNode = FrameNode::CreateFrameNode("menuNode", 2, AceType::MakeRefPtr<TextPattern>());
    auto parent = NavDestinationGroupNode::GetOrCreateGroupNode(
        "parent", 3, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(parent));
    auto layoutWrapper = titleBarNode->CreateLayoutWrapper();
    auto titleBarLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    layoutWrapper->layoutProperty_ = titleBarLayoutProperty;
    auto backButton = FrameNode::CreateFrameNode("menuNode", 4, AceType::MakeRefPtr<ButtonPattern>());
    backButton->layoutProperty_ = AceType::MakeRefPtr<LayoutProperty>();
    backButton->layoutProperty_->propVisibility_ = VisibleType::VISIBLE;
    titleBarNode->backButton_ = backButton;

    auto backButtonWrapper = backButtonNode->CreateLayoutWrapper();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    GeometryProperty geo;
    geo.rect_ = RectF(0, 0, 20, 20);
    geometryNode->frame_ = geo;
    geometryNode->parentLayoutConstraint_ = LayoutConstraintF();
    backButtonWrapper->geometryNode_ = geometryNode;
    titleBarNode->backButton_ = backButtonNode;
    titleBarNode->children_.push_back(backButtonNode);
    layoutWrapper->AppendChild(backButtonWrapper);
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();

    auto pipeline = PipelineContext::GetCurrentContext();
    titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->LayoutBackButton(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty);
    ASSERT_EQ(pipeline->minPlatformVersion_, 10);
}

/**
 * @tc.name: NavrouterTestNg0045
 * @tc.desc: Test TitleBarLayoutAlgorithm::MeasureTitle
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0045, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create titleBarNode.
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 1, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto titlePattern = titleBarNode->GetPattern<TitleBarPattern>();
    auto title = FrameNode::CreateFrameNode("menuNode", 2, AceType::MakeRefPtr<TextPattern>());
    auto parent = NavDestinationGroupNode::GetOrCreateGroupNode(
        "parent", 3, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(parent));
    auto layoutWrapper = titleBarNode->CreateLayoutWrapper();
    auto titleBarLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    layoutWrapper->layoutProperty_ = titleBarLayoutProperty;
    auto backButton = FrameNode::CreateFrameNode("menuNode", 4, AceType::MakeRefPtr<ButtonPattern>());
    backButton->layoutProperty_ = AceType::MakeRefPtr<LayoutProperty>();
    backButton->layoutProperty_->propVisibility_ = VisibleType::VISIBLE;
    titleBarNode->backButton_ = backButton;

    auto titleWrapper = title->CreateLayoutWrapper();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    GeometryProperty geo;
    geo.rect_ = RectF(0, 0, 20, 20);
    geometryNode->frame_ = geo;
    geometryNode->parentLayoutConstraint_ = LayoutConstraintF();
    titleWrapper->geometryNode_ = geometryNode;
    titleBarNode->title_ = title;
    titleBarNode->children_.push_back(title);
    layoutWrapper->AppendChild(titleWrapper);
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();

    auto pipeline = PipelineContext::GetCurrentContext();
    titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->MeasureTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, SizeF(40, 40), 40);

    titleBarNode->subtitle_ = FrameNode::CreateFrameNode("subTitle", 6, AceType::MakeRefPtr<TextPattern>());
    algorithm->MeasureTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, SizeF(40, 40), 40);

    parent->propPrevTitleIsCustom_ = true;
    algorithm->MeasureTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, SizeF(40, 40), 40);

    auto parent2 =
        NavBarNode::GetOrCreateNavBarNode("parent2", 5, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(parent2));
    titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    titleBarLayoutProperty->propTitleHeight_ = Dimension();
    algorithm->MeasureTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, SizeF(40, 40), 40);
    ASSERT_EQ(titleBarLayoutProperty->propTitleBarParentType_.value(), TitleBarParentType::NAVBAR);

    parent2->propPrevTitleIsCustom_ = true;
    titleBarLayoutProperty->propTitleHeight_ = std::nullopt;
    titleBarNode->subtitle_ = nullptr;
    titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    algorithm->MeasureTitle(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty, SizeF(40, 40), 40);
    ASSERT_EQ(pipeline->minPlatformVersion_, 10);
}

/**
 * @tc.name: NavrouterTestNg0046
 * @tc.desc: Test TitleBarLayoutAlgorithm::LayoutTitle
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0046, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create titleBarNode.
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 1, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto titlePattern = titleBarNode->GetPattern<TitleBarPattern>();
    auto title = FrameNode::CreateFrameNode("menuNode", 2, AceType::MakeRefPtr<TextPattern>());
    auto parent = NavDestinationGroupNode::GetOrCreateGroupNode(
        "parent", 3, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(parent));
    auto layoutWrapper = titleBarNode->CreateLayoutWrapper();
    auto titleBarLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    layoutWrapper->layoutProperty_ = titleBarLayoutProperty;
    auto backButton = FrameNode::CreateFrameNode("menuNode", 4, AceType::MakeRefPtr<ButtonPattern>());
    backButton->layoutProperty_ = AceType::MakeRefPtr<LayoutProperty>();
    backButton->layoutProperty_->propVisibility_ = VisibleType::VISIBLE;
    titleBarNode->backButton_ = backButton;

    auto titleWrapper = title->CreateLayoutWrapper();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    GeometryProperty geo;
    geo.rect_ = RectF(0, 0, 20, 20);
    geometryNode->frame_ = geo;
    geometryNode->parentLayoutConstraint_ = LayoutConstraintF();
    titleWrapper->geometryNode_ = geometryNode;
    titleBarNode->title_ = title;
    titleBarNode->children_.push_back(title);
    layoutWrapper->AppendChild(titleWrapper);
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();

    auto pipeline = PipelineContext::GetCurrentContext();
    pipeline->minPlatformVersion_ = 10;
    titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    algorithm->GetTitleWidth(titleBarNode, titleBarLayoutProperty, SizeF());
    ASSERT_EQ(backButton->layoutProperty_->propVisibility_.value(), VisibleType::VISIBLE);

    backButton->layoutProperty_->propVisibility_ = VisibleType::INVISIBLE;
    algorithm->GetTitleWidth(titleBarNode, titleBarLayoutProperty, SizeF());
    ASSERT_EQ(backButton->layoutProperty_->propVisibility_.value(), VisibleType::INVISIBLE);

    titleBarNode->children_.push_back(backButton);
    auto backButtonWrapper = backButton->CreateLayoutWrapper();
    layoutWrapper->AppendChild(backButtonWrapper);
    algorithm->MeasureBackButton(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarLayoutProperty);
    ASSERT_EQ(pipeline->minPlatformVersion_, 10);
}

/**
 * @tc.name: AccessibilityTest001
 * @tc.desc: Test navdestination "backbutton" and "more" button.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, AccessibilityTest001, TestSize.Level1)
{
    auto navdestinationNode = NavDestinationGroupNode::GetOrCreateGroupNode(
        "navDestinationNode", 3, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto titleBarNode = AceType::MakeRefPtr<TitleBarNode>("TitleBarNode", 66, AceType::MakeRefPtr<TitleBarPattern>());
    auto backButtonNode = FrameNode::CreateFrameNode(
        V2::BACK_BUTTON_ETS_TAG, 7, AceType::MakeRefPtr<ButtonPattern>());
    titleBarNode->backButton_ = backButtonNode;
    navdestinationNode->titleBarNode_ = titleBarNode;
    auto titleNode = AceType::DynamicCast<TitleBarNode>(navdestinationNode->GetTitleBarNode());
    ASSERT_NE(titleNode, nullptr);
    EXPECT_NE(titleNode->GetBackButton(), nullptr);

    auto AccessibilityProperty1 = backButtonNode->GetAccessibilityProperty<AccessibilityProperty>();
    AccessibilityProperty1->SetAccessibilityGroup(true);
    AccessibilityProperty1->SetAccessibilityText("NavdestinationBackbutton");
    auto text1 = AccessibilityProperty1->GetAccessibilityText();
    EXPECT_EQ(text1, "NavdestinationBackbutton");

    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto menuNode = AceType::MakeRefPtr<FrameNode>(V2::BAR_ITEM_ETS_TAG, nodeId, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuNode, nullptr);
    titleBarNode->SetMenu(menuNode);
    auto AccessibilityProperty2 = menuNode->GetAccessibilityProperty<AccessibilityProperty>();
    AccessibilityProperty2->SetAccessibilityGroup(true);
    AccessibilityProperty2->SetAccessibilityText("NavdestinationMenu");
    auto text2 = AccessibilityProperty2->GetAccessibilityText();
    EXPECT_EQ(text2, "NavdestinationMenu");
}

/**
 * @tc.name: MeasureIgnoreLayoutSafeArea001
 * @tc.desc: Test Measure func when set IgnoreLayoutSafeArea.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, MeasureIgnoreLayoutSafeArea001, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create NavBar and property
     */
    auto algorithm = AceType::MakeRefPtr<NavBarLayoutAlgorithm>();
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 11, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProperty = AceType::MakeRefPtr<NavBarLayoutProperty>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(navBar)), geometryNode, layoutProperty);
    /**
     * @tc.steps: step2.set titleBar and toolBar to NavBar
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto text4 = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto titleGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto titleLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    auto titleBarNode2 = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 23, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto childWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(titleBarNode2)), titleGeometryNode, titleLayoutProperty);
    auto subTitle =
        TitleBarNode::GetOrCreateTitleBarNode("subTitle", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto toolBarNode = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto navBarContentNode = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto toolBarChild = FrameNode::CreateFrameNode("text", 99, AceType::MakeRefPtr<TextPattern>());
    navBar->UpdatePrevMenuIsCustom(true);
    navBar->UpdatePrevToolBarIsCustom(true);
    navBar->GetGeometryNode()->SetFrameSize(SizeF(2000, 2000));
    /**
     * @tc.steps: step3.create layout constaint for measure task
     */
    LayoutConstraintF constraint;
    LayoutConstraintF constraint2;
    constraint.selfIdealSize.width_ = 20.0f;
    constraint.selfIdealSize.height_ = 30.0f;
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->propHideTitleBar_ = true;
    layoutProperty->contentConstraint_ = constraint2;
    navBar->contentNode_ = navBarContentNode;
    navBar->toolBarNode_ = toolBarNode;
    navBar->titleBarNode_ = titleBarNode;
    navBar->children_.push_back(text4);
    layoutWrapper->childrenMap_[0] = childWrapper;
    layoutWrapper->currentChildCount_ = 1;
    layoutProperty->propHideToolBar_ = false;
    /**
     * @tc.steps: step4.run measure task
     * @tc.expected: since padding, ignoreLayoutSafeArea failed and keep the same height
     */
    layoutProperty->UpdateIgnoreLayoutSafeArea({ .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_ALL });
    PaddingProperty padding;
    padding.left = CalcLength(100.0f);
    padding.top = CalcLength(100.0f);
    layoutProperty->UpdatePadding(padding);
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_EQ(navBar->GetGeometryNode()->GetFrameSize().Width(), 2000);
}

/**
 * @tc.name: MeasureIgnoreLayoutSafeArea002
 * @tc.desc: Test Measure func when set IgnoreLayoutSafeArea.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, MeasureIgnoreLayoutSafeArea002, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create NavBar and property
     */
    auto algorithm = AceType::MakeRefPtr<NavBarLayoutAlgorithm>();
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 11, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProperty = AceType::MakeRefPtr<NavBarLayoutProperty>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(navBar)), geometryNode, layoutProperty);
    /**
     * @tc.steps: step2.set titleBar and toolBar to NavBar
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto text4 = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto titleGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto titleLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    auto titleBarNode2 = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 23, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto childWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(titleBarNode2)), titleGeometryNode, titleLayoutProperty);
    auto subTitle =
        TitleBarNode::GetOrCreateTitleBarNode("subTitle", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto toolBarNode = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto navBarContentNode = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto toolBarChild = FrameNode::CreateFrameNode("text", 99, AceType::MakeRefPtr<TextPattern>());
    navBar->UpdatePrevMenuIsCustom(true);
    navBar->UpdatePrevToolBarIsCustom(true);
    navBar->GetGeometryNode()->SetFrameSize(SizeF(2000, 2000));
    /**
     * @tc.steps: step3.create layout constaint for measure task
     */
    LayoutConstraintF constraint;
    LayoutConstraintF constraint2;
    constraint.selfIdealSize.width_ = 20.0f;
    constraint.selfIdealSize.height_ = 30.0f;
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->propHideTitleBar_ = true;
    layoutProperty->contentConstraint_ = constraint2;
    navBar->contentNode_ = navBarContentNode;
    navBar->toolBarNode_ = toolBarNode;
    navBar->titleBarNode_ = titleBarNode;
    navBar->children_.push_back(text4);
    layoutWrapper->childrenMap_[0] = childWrapper;
    layoutWrapper->currentChildCount_ = 1;
    layoutProperty->propHideToolBar_ = false;
    /**
     * @tc.steps: step4.run measure task
     * @tc.expected: set invalid ignoreLayoutSafeArea type and keep the same height
     */
    layoutProperty->UpdateIgnoreLayoutSafeArea({ .type = SAFE_AREA_TYPE_NONE, .edges = SAFE_AREA_EDGE_NONE });
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_EQ(navBar->GetGeometryNode()->GetFrameSize().Width(), 2000);
    layoutProperty->UpdateIgnoreLayoutSafeArea({ .type = SAFE_AREA_TYPE_NONE, .edges = SAFE_AREA_EDGE_ALL });
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_EQ(navBar->GetGeometryNode()->GetFrameSize().Width(), 2000);
    layoutProperty->UpdateIgnoreLayoutSafeArea({ .type = SAFE_AREA_EDGE_ALL, .edges = SAFE_AREA_EDGE_NONE });
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_EQ(navBar->GetGeometryNode()->GetFrameSize().Width(), 2000);
}

/**
 * @tc.name: MeasureIgnoreLayoutSafeArea003
 * @tc.desc: Test Measure func when set IgnoreLayoutSafeArea.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, MeasureIgnoreLayoutSafeArea003, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create NavBar and property
     */
    auto algorithm = AceType::MakeRefPtr<NavBarLayoutAlgorithm>();
    auto navBar =
        NavBarNode::GetOrCreateNavBarNode("navBarNode", 11, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProperty = AceType::MakeRefPtr<NavBarLayoutProperty>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(navBar)), geometryNode, layoutProperty);
    /**
     * @tc.steps: step2.set titleBar and toolBar to NavBar
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto text4 = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto titleGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto titleLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    auto titleBarNode2 = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode", 23, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto childWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        AceType::WeakClaim(AceType::RawPtr(titleBarNode2)), titleGeometryNode, titleLayoutProperty);
    auto subTitle =
        TitleBarNode::GetOrCreateTitleBarNode("subTitle", 22, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    auto toolBarNode = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto navBarContentNode = FrameNode::CreateFrameNode("text", 22, AceType::MakeRefPtr<TextPattern>());
    auto toolBarChild = FrameNode::CreateFrameNode("text", 99, AceType::MakeRefPtr<TextPattern>());
    navBar->UpdatePrevMenuIsCustom(true);
    navBar->UpdatePrevToolBarIsCustom(true);
    navBar->GetGeometryNode()->SetFrameSize(SizeF(2000, 2000));
    /**
     * @tc.steps: step3.create layout constaint for measure task
     */
    LayoutConstraintF constraint;
    LayoutConstraintF constraint2;
    constraint.selfIdealSize.width_ = 20.0f;
    constraint.selfIdealSize.height_ = 30.0f;
    layoutProperty->layoutConstraint_ = constraint;
    layoutProperty->propHideTitleBar_ = true;
    layoutProperty->contentConstraint_ = constraint2;
    navBar->contentNode_ = navBarContentNode;
    navBar->toolBarNode_ = toolBarNode;
    navBar->titleBarNode_ = titleBarNode;
    navBar->children_.push_back(text4);
    layoutWrapper->childrenMap_[0] = childWrapper;
    layoutWrapper->currentChildCount_ = 1;
    layoutProperty->propHideToolBar_ = false;
    /**
     * @tc.steps: step4.run measure task
     * @tc.expected: set invalid ignoreLayoutSafeArea type and keep the same height
     */
    layoutProperty->UpdateIgnoreLayoutSafeArea({ .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_NONE });
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_EQ(navBar->GetGeometryNode()->GetFrameSize().Width(), 2000);
    layoutProperty->UpdateIgnoreLayoutSafeArea({ .type = SAFE_AREA_TYPE_NONE, .edges = SAFE_AREA_EDGE_TOP });
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_EQ(navBar->GetGeometryNode()->GetFrameSize().Width(), 2000);
    layoutProperty->UpdateIgnoreLayoutSafeArea({ .type = SAFE_AREA_TYPE_ALL, .edges = SAFE_AREA_EDGE_BOTTOM });
    algorithm->Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_EQ(navBar->GetGeometryNode()->GetFrameSize().Width(), 2000);
}

/**
 * @tc.name: NavrouterTestNg0047
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::MeasureMenuColorPickerIfNeeded and
 *           LayoutMenuColorPickerIfNeeded with custom menu / invalid child index / normal branches.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0047, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create titleBarNode with a menu color picker child and menu items.
     */
    auto navBar = NavBarNode::GetOrCreateNavBarNode(
        "navBarNode47", 9470, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto context = CreateTitleBarAlgorithmContext("titleBarNode47", 9471, 400.0f, 56.0f);
    auto& titleBarNode = context.titleBarNode;
    auto& layoutWrapper = context.layoutWrapper;
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navBar));
    auto menuNode = FrameNode::CreateFrameNode("menuNode47", 9472, AceType::MakeRefPtr<ButtonPattern>());
    titleBarNode->menu_ = menuNode;
    menuNode->geometryNode_->SetMarginFrameOffset(OffsetF(4.0f, 6.0f));
    auto menuItemOne = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9473, AceType::MakeRefPtr<ButtonPattern>());
    auto menuItemTwo = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9474, AceType::MakeRefPtr<ButtonPattern>());
    SetNodeFrameRect(menuItemOne, 0.0f, 0.0f, 10.0f, 10.0f);
    SetNodeFrameRect(menuItemTwo, 5.0f, 5.0f, 8.0f, 8.0f);
    menuNode->children_.push_back(menuItemOne);
    menuNode->children_.push_back(menuItemTwo);
    auto colorPickerNode = context.titleBarPattern->GetOrCreateMenuColorPickerNode();
    RefPtr<GeometryNode> pickerGeometry;
    auto colorPickerWrapper = CreateWrapperWithGeometry(colorPickerNode, pickerGeometry);

    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    /**
     * @tc.steps: step2. custom menu, measure returns before measuring the color picker.
     * @tc.expected: the color picker wrapper is not measured.
     */
    navBar->propPrevMenuIsCustom_ = true;
    algorithm->MeasureMenuColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_FALSE(pickerGeometry->GetParentLayoutConstraint().has_value());
    /**
     * @tc.steps: step3. color picker is not a child of the title bar, index < 0.
     * @tc.expected: the color picker wrapper is not measured.
     */
    navBar->propPrevMenuIsCustom_ = false;
    algorithm->MeasureMenuColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_FALSE(pickerGeometry->GetParentLayoutConstraint().has_value());
    /**
     * @tc.steps: step4. normal branch, the color picker is a child of the title bar.
     * @tc.expected: the color picker wrapper is measured with the parent constraint.
     */
    titleBarNode->children_.push_back(colorPickerNode);
    layoutWrapper->childrenMap_[0] = colorPickerWrapper;
    layoutWrapper->currentChildCount_ = 1;
    algorithm->MeasureMenuColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_TRUE(pickerGeometry->GetParentLayoutConstraint().has_value());
    /**
     * @tc.steps: step5. normal branch, layout collects the union rect of the menu items.
     * @tc.expected: the color picker size is the union rect size and offset follows the menu.
     */
    algorithm->LayoutMenuColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    ExpectPickerGeometry(pickerGeometry, SizeF(13.0f, 13.0f), OffsetF(4.0f, 6.0f));
    /**
     * @tc.steps: step6. custom menu, layout returns before updating size and offset.
     * @tc.expected: the color picker geometry keeps unchanged.
     */
    navBar->propPrevMenuIsCustom_ = true;
    algorithm->LayoutMenuColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    ExpectPickerGeometry(pickerGeometry, SizeF(13.0f, 13.0f), OffsetF(4.0f, 6.0f));
    /**
     * @tc.steps: step7. invalid child index, layout returns before updating size and offset.
     * @tc.expected: the color picker geometry keeps unchanged.
     */
    navBar->propPrevMenuIsCustom_ = false;
    titleBarNode->children_.clear();
    algorithm->LayoutMenuColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    ExpectPickerGeometry(pickerGeometry, SizeF(13.0f, 13.0f), OffsetF(4.0f, 6.0f));
    /**
     * @tc.steps: step8. menu is parented by the effect component, offset accumulates the effect offset.
     * @tc.expected: the color picker offset contains the effect component offset.
     */
    titleBarNode->children_.push_back(colorPickerNode);
    auto effectNode = CreateEffectComponentNode(9475);
    context.titleBarPattern->SetTitleBarEffectNode(effectNode);
    menuNode->parent_ = AceType::WeakClaim(AceType::RawPtr(effectNode));
    effectNode->geometryNode_->SetMarginFrameOffset(OffsetF(10.0f, 20.0f));
    algorithm->LayoutMenuColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    ExpectPickerGeometry(pickerGeometry, SizeF(13.0f, 13.0f), OffsetF(14.0f, 26.0f));
    context.titleBarPattern->SetTitleBarEffectNode(nullptr);
}

/**
 * @tc.name: NavrouterTestNg0048
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::MeasureBackBtnAndTextColorPickerIfNeeded and
 *           LayoutBackBtnAndTextColorPickerIfNeeded with invalid index / normal / custom title branches.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0048, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a navDestination title bar with title, subtitle and back button.
     */
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "navDestinationNode48", 9480, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto context = CreateTitleBarAlgorithmContext("titleBarNode48", 9481, 400.0f, 56.0f);
    auto& titleBarNode = context.titleBarNode;
    auto& layoutWrapper = context.layoutWrapper;
    auto& titleBarLayoutProperty = context.titleBarLayoutProperty;
    titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navDestination));
    auto titleNode = FrameNode::CreateFrameNode("titleNode48", 9482, AceType::MakeRefPtr<TextPattern>());
    auto subtitleNode = FrameNode::CreateFrameNode("subtitleNode48", 9483, AceType::MakeRefPtr<TextPattern>());
    auto backButton = FrameNode::CreateFrameNode("backButtonNode48", 9484, AceType::MakeRefPtr<ButtonPattern>());
    titleBarNode->title_ = titleNode;
    titleBarNode->subtitle_ = subtitleNode;
    titleBarNode->backButton_ = backButton;
    SetNodeFrameRect(titleNode, 2.0f, 3.0f, 10.0f, 20.0f);
    SetNodeFrameRect(subtitleNode, 0.0f, 0.0f, 5.0f, 5.0f);
    SetNodeFrameRect(backButton, 1.0f, 1.0f, 4.0f, 4.0f);
    backButton->layoutProperty_ = AceType::MakeRefPtr<LayoutProperty>();
    backButton->layoutProperty_->propVisibility_ = VisibleType::VISIBLE;
    auto colorPickerNode = context.titleBarPattern->GetOrCreateBackBtnAndTextColorPickerNode();
    RefPtr<GeometryNode> pickerGeometry;
    auto colorPickerWrapper = CreateWrapperWithGeometry(colorPickerNode, pickerGeometry);

    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    /**
     * @tc.steps: step2. color picker is not a child of the title bar, index < 0.
     * @tc.expected: the color picker wrapper is not measured.
     */
    algorithm->MeasureBackBtnAndTextColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_FALSE(pickerGeometry->GetParentLayoutConstraint().has_value());
    /**
     * @tc.steps: step3. normal branch, the color picker is a child of the title bar.
     * @tc.expected: the color picker wrapper is measured with the parent constraint.
     */
    titleBarNode->children_.push_back(colorPickerNode);
    layoutWrapper->childrenMap_[0] = colorPickerWrapper;
    layoutWrapper->currentChildCount_ = 1;
    algorithm->MeasureBackBtnAndTextColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_TRUE(pickerGeometry->GetParentLayoutConstraint().has_value());
    /**
     * @tc.steps: step4. normal branch, union of title, subtitle and back button rects.
     * @tc.expected: the color picker covers the union bounding box.
     */
    algorithm->LayoutBackBtnAndTextColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    ExpectPickerGeometry(pickerGeometry, SizeF(12.0f, 23.0f), OffsetF(0.0f, 0.0f));
    /**
     * @tc.steps: step5. custom title and hidden back button, no rect is collected.
     * @tc.expected: the color picker geometry keeps unchanged.
     */
    navDestination->propPrevTitleIsCustom_ = true;
    backButton->layoutProperty_->propVisibility_ = VisibleType::GONE;
    algorithm->LayoutBackBtnAndTextColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_EQ(pickerGeometry->GetFrameSize(), SizeF(12.0f, 23.0f));
    /**
     * @tc.steps: step6. custom title with visible back button, only the back button rect is collected.
     * @tc.expected: the color picker covers the back button rect.
     */
    backButton->layoutProperty_->propVisibility_ = VisibleType::VISIBLE;
    algorithm->LayoutBackBtnAndTextColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    ExpectPickerGeometry(pickerGeometry, SizeF(4.0f, 4.0f), OffsetF(1.0f, 1.0f));
    /**
     * @tc.steps: step7. subtitle is skipped when its opacity is zero in free mode.
     * @tc.expected: the color picker covers the title and back button rects.
     */
    navDestination->propPrevTitleIsCustom_ = false;
    titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::FREE;
    context.titleBarPattern->opacity_ = 0.0f;
    algorithm->LayoutBackBtnAndTextColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    ExpectPickerGeometry(pickerGeometry, SizeF(11.0f, 22.0f), OffsetF(1.0f, 1.0f));
    /**
     * @tc.steps: step8. parent is not a NavDestinationNodeBase, return before layout.
     * @tc.expected: the color picker geometry keeps unchanged.
     */
    titleBarNode->parent_ = nullptr;
    algorithm->LayoutBackBtnAndTextColorPickerIfNeeded(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_EQ(pickerGeometry->GetFrameSize(), SizeF(11.0f, 22.0f));
}

/**
 * @tc.name: NavrouterTestNg0049
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::MeasureMask and LayoutMask with scroll effect
 *           disabled / common blur / gradual blur branches.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0049, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a title bar with mask nodes attached to the pattern.
     */
    auto context = CreateTitleBarAlgorithmContext("titleBarNode49", 9490, 400.0f, 500.0f);
    auto& titleBarNode = context.titleBarNode;
    auto& titleBarPattern = context.titleBarPattern;
    auto& layoutWrapper = context.layoutWrapper;
    auto maskNode = FrameNode::CreateFrameNode("TitleBarMask", 9491, AceType::MakeRefPtr<Pattern>());
    auto maskBlurNode = FrameNode::CreateFrameNode("TitleBarMaskBlur", 9492, AceType::MakeRefPtr<Pattern>());
    titleBarPattern->titleBarMaskNode_ = maskNode;
    titleBarPattern->titleBarMaskBlurNode_ = maskBlurNode;
    titleBarNode->children_.push_back(maskNode);
    titleBarNode->children_.push_back(maskBlurNode);
    // a large parent constraint keeps the mask height away from being clamped by max size
    auto maskGeometry = BindChildWrapper(layoutWrapper, 0, maskNode);
    auto maskBlurGeometry = BindChildWrapper(layoutWrapper, 1, maskBlurNode);

    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    SizeF titleBarSize(100.0f, 50.0f);
    /**
     * @tc.steps: step2. scroll effect is disabled.
     * @tc.expected: no mask wrapper is measured.
     */
    algorithm->MeasureMask(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarSize);
    EXPECT_FALSE(maskGeometry->GetParentLayoutConstraint().has_value());
    /**
     * @tc.steps: step3. common blur scroll effect.
     * @tc.expected: mask size equals the title bar size.
     */
    titleBarPattern->isScrollEffectEnabled_ = true;
    titleBarPattern->options_.bgOptions.scrollEffectOptions = ScrollEffectOptions();
    titleBarPattern->options_.bgOptions.scrollEffectOptions->scrollEffectType = ScrollEffectType::COMMON_BLUR;
    algorithm->MeasureMask(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarSize);
    EXPECT_EQ(maskGeometry->GetFrameSize(), SizeF(100.0f, 50.0f));
    EXPECT_EQ(maskBlurGeometry->GetFrameSize(), SizeF(100.0f, 50.0f));
    /**
     * @tc.steps: step4. gradual blur scroll effect.
     * @tc.expected: mask height grows by the gradual blur extra height.
     */
    titleBarPattern->options_.bgOptions.scrollEffectOptions->scrollEffectType = ScrollEffectType::GRADUAL_BLUR;
    algorithm->MeasureMask(AceType::RawPtr(layoutWrapper), titleBarNode, titleBarSize);
    auto extraHeight =
        static_cast<float>(Dimension(GRADUAL_BLUR_MASK_EXTRA_HEIGHT_VP, DimensionUnit::VP).ConvertToPx());
    EXPECT_EQ(maskGeometry->GetFrameSize(), SizeF(100.0f, 50.0f + extraHeight));
    EXPECT_EQ(maskBlurGeometry->GetFrameSize(), SizeF(100.0f, 50.0f + extraHeight));
    /**
     * @tc.steps: step5. layout the mask nodes.
     * @tc.expected: the measured mask size is kept after layout.
     */
    algorithm->LayoutMask(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_EQ(maskGeometry->GetFrameSize(), SizeF(100.0f, 50.0f + extraHeight));
    EXPECT_EQ(maskBlurGeometry->GetFrameSize(), SizeF(100.0f, 50.0f + extraHeight));
    /**
     * @tc.steps: step6. scroll effect is disabled, layout returns before touching wrappers.
     * @tc.expected: the mask geometry keeps unchanged.
     */
    titleBarPattern->isScrollEffectEnabled_ = false;
    algorithm->LayoutMask(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_EQ(maskGeometry->GetFrameSize(), SizeF(100.0f, 50.0f + extraHeight));
}

/**
 * @tc.name: NavrouterTestNg0050
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::MeasureEffectComponent, LayoutEffectComponent and
 *           ResizeEffectComponentToMenu with the effect node wrapping the menu.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0050, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create the effect component which wraps the menu of the title bar.
     */
    auto context = CreateTitleBarAlgorithmContext("titleBarNode50", 9500, 400.0f, 56.0f);
    auto& titleBarNode = context.titleBarNode;
    auto& layoutWrapper = context.layoutWrapper;
    auto effectNode = CreateEffectComponentNode(9501);
    auto menuNode = FrameNode::CreateFrameNode("menuNode50", 9502, AceType::MakeRefPtr<ButtonPattern>());
    context.titleBarPattern->SetTitleBarEffectNode(effectNode);
    titleBarNode->menu_ = menuNode;
    titleBarNode->children_.push_back(effectNode);
    effectNode->children_.push_back(menuNode);
    RefPtr<GeometryNode> effectGeometry;
    auto effectWrapper = CreateWrapperWithGeometry(effectNode, effectGeometry);
    RefPtr<GeometryNode> menuGeometry;
    auto menuWrapper = CreateWrapperWithGeometry(menuNode, menuGeometry);
    layoutWrapper->childrenMap_[0] = effectWrapper;
    layoutWrapper->currentChildCount_ = 1;
    effectWrapper->childrenMap_[0] = menuWrapper;
    effectWrapper->currentChildCount_ = 1;
    ASSERT_EQ(titleBarNode->GetChildIndexById(effectNode->GetId()), 0);
    ASSERT_EQ(effectNode->GetChildIndexById(menuNode->GetId()), 0);

    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    /**
     * @tc.steps: step2. measure the effect component with the title bar ideal size.
     * @tc.expected: the effect component frame size equals the title bar size.
     */
    algorithm->MeasureEffectComponent(AceType::RawPtr(layoutWrapper), titleBarNode, SizeF(80.0f, 40.0f));
    EXPECT_EQ(effectGeometry->GetFrameSize(), SizeF(80.0f, 40.0f));
    /**
     * @tc.steps: step3. effect node is not a child of the title bar.
     * @tc.expected: measure returns before updating the frame size.
     */
    titleBarNode->children_.clear();
    algorithm->MeasureEffectComponent(AceType::RawPtr(layoutWrapper), titleBarNode, SizeF(60.0f, 30.0f));
    EXPECT_EQ(effectGeometry->GetFrameSize(), SizeF(80.0f, 40.0f));
    titleBarNode->children_.push_back(effectNode);
    /**
     * @tc.steps: step4. resize the effect component to the measured menu size.
     * @tc.expected: the effect component frame size equals the menu frame size.
     */
    menuGeometry->SetFrameSize(SizeF(30.0f, 20.0f));
    algorithm->ResizeEffectComponentToMenu(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_EQ(effectGeometry->GetFrameSize(), SizeF(30.0f, 20.0f));
    /**
     * @tc.steps: step5. the menu is not resolvable through the effect component.
     * @tc.expected: resize returns before updating the frame size.
     */
    effectNode->children_.clear();
    algorithm->ResizeEffectComponentToMenu(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_EQ(effectGeometry->GetFrameSize(), SizeF(30.0f, 20.0f));
    effectNode->children_.push_back(menuNode);
    /**
     * @tc.steps: step6. layout the effect component at the menu offset.
     * @tc.expected: the effect component takes the menu offset and the menu moves to the local origin.
     */
    menuGeometry->SetMarginFrameOffset(OffsetF(5.0f, 6.0f));
    algorithm->LayoutEffectComponent(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_EQ(effectGeometry->GetMarginFrameOffset(), OffsetF(5.0f, 6.0f));
    EXPECT_EQ(menuGeometry->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
    /**
     * @tc.steps: step7. the menu is not resolvable, the effect component is placed at the origin.
     * @tc.expected: the effect component offset is zero.
     */
    effectNode->children_.clear();
    algorithm->LayoutEffectComponent(AceType::RawPtr(layoutWrapper), titleBarNode);
    EXPECT_EQ(effectGeometry->GetMarginFrameOffset(), OffsetF(0.0f, 0.0f));
    effectNode->children_.push_back(menuNode);
}

/**
 * @tc.name: NavrouterTestNg0051
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::GetTitleBarChildWrapper resolves the child wrapper
 *           through the effect component or as a direct child.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0051, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create the title bar with an effect component wrapping the menu.
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode51", 9510, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);
    auto layoutWrapper = titleBarNode->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto titleBarLayoutProperty = AceType::MakeRefPtr<TitleBarLayoutProperty>();
    layoutWrapper->layoutProperty_ = titleBarLayoutProperty;

    auto effectNode =
        FrameNode::CreateFrameNode(V2::EFFECT_COMPONENT_ETS_TAG, 9511, AceType::MakeRefPtr<Pattern>());
    auto menuNode = FrameNode::CreateFrameNode("menuNode51", 9512, AceType::MakeRefPtr<ButtonPattern>());
    auto titleNode = FrameNode::CreateFrameNode("titleNode51", 9513, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(effectNode, nullptr);
    ASSERT_NE(menuNode, nullptr);
    ASSERT_NE(titleNode, nullptr);
    titleBarNode->children_.push_back(effectNode);
    titleBarNode->children_.push_back(titleNode);
    effectNode->children_.push_back(menuNode);
    auto effectWrapper = effectNode->CreateLayoutWrapper(true);
    auto titleWrapper = titleNode->CreateLayoutWrapper(true);
    auto menuWrapper = menuNode->CreateLayoutWrapper(true);
    layoutWrapper->childrenMap_[0] = effectWrapper;
    layoutWrapper->childrenMap_[1] = titleWrapper;
    layoutWrapper->currentChildCount_ = 2;
    effectWrapper->childrenMap_[0] = menuWrapper;
    effectWrapper->currentChildCount_ = 1;

    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    ASSERT_NE(algorithm, nullptr);
    /**
     * @tc.steps: step2. effect node is absent, resolve the title as a direct child.
     * @tc.expected: the title wrapper is returned.
     */
    titleBarPattern->SetTitleBarEffectNode(nullptr);
    auto wrapper = algorithm->GetTitleBarChildWrapper(AceType::RawPtr(layoutWrapper), titleBarNode, titleNode);
    EXPECT_EQ(wrapper, titleWrapper);
    /**
     * @tc.steps: step3. effect node is present, resolve the menu through the effect component.
     * @tc.expected: the menu wrapper is returned.
     */
    titleBarPattern->SetTitleBarEffectNode(effectNode);
    wrapper = algorithm->GetTitleBarChildWrapper(AceType::RawPtr(layoutWrapper), titleBarNode, menuNode);
    EXPECT_EQ(wrapper, menuWrapper);
    /**
     * @tc.steps: step4. effect node is present but the child is not inside it, fall back to the direct child.
     * @tc.expected: the title wrapper is returned.
     */
    wrapper = algorithm->GetTitleBarChildWrapper(AceType::RawPtr(layoutWrapper), titleBarNode, titleNode);
    EXPECT_EQ(wrapper, titleWrapper);
    /**
     * @tc.steps: step5. the effect node is not a child of the title bar, the menu can not be resolved.
     * @tc.expected: a null wrapper is returned.
     */
    titleBarNode->children_.clear();
    wrapper = algorithm->GetTitleBarChildWrapper(AceType::RawPtr(layoutWrapper), titleBarNode, menuNode);
    EXPECT_EQ(wrapper, nullptr);
    titleBarNode->children_.push_back(effectNode);
    titleBarNode->children_.push_back(titleNode);
    /**
     * @tc.steps: step6. the child node is null.
     * @tc.expected: a null wrapper is returned.
     */
    wrapper = algorithm->GetTitleBarChildWrapper(AceType::RawPtr(layoutWrapper), titleBarNode, nullptr);
    EXPECT_EQ(wrapper, nullptr);
}

/**
 * @tc.name: NavrouterTestNg0052
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::WidthAfterAvoidMenuBarAndContainerModal avoid branches,
 *           PrasePaddingEnd branches and the layout re-measure branch for installation free apps.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0052, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create the title bar and bind the navigation theme.
     */
    CreateAndBindNavigationBarTheme();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    bool backupInstallationFree = pipeline->installationFree_;
    int32_t backupMinPlatformVersion = pipeline->minPlatformVersion_;
    auto context = CreateTitleBarAlgorithmContext("titleBarNode52", 9520, 20.0f, 30.0f);
    auto& titleBarNode = context.titleBarNode;
    auto& titleBarPattern = context.titleBarPattern;
    auto& layoutWrapper = context.layoutWrapper;
    layoutWrapper->geometryNode_ = titleBarNode->geometryNode_;

    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    /**
     * @tc.steps: step2. no avoid area exists.
     * @tc.expected: the width keeps unchanged.
     */
    pipeline->installationFree_ = false;
    EXPECT_FLOAT_EQ(algorithm->WidthAfterAvoidMenuBarAndContainerModal(titleBarNode, 200.0f), 200.0f);
    /**
     * @tc.steps: step3. installation free app without a container.
     * @tc.expected: the width keeps unchanged because no app bar rect exists.
     */
    pipeline->installationFree_ = true;
    titleBarNode->isParentModalOrSheet_ = false;
    EXPECT_FLOAT_EQ(algorithm->WidthAfterAvoidMenuBarAndContainerModal(titleBarNode, 200.0f), 200.0f);
    /**
     * @tc.steps: step4. the parent is modal or sheet, the menu bar is not avoided.
     * @tc.expected: the width keeps unchanged.
     */
    titleBarNode->isParentModalOrSheet_ = true;
    EXPECT_FLOAT_EQ(algorithm->WidthAfterAvoidMenuBarAndContainerModal(titleBarNode, 200.0f), 200.0f);
    titleBarNode->isParentModalOrSheet_ = false;
    /**
     * @tc.steps: step5. the avoid info manager is null, the container modal is not avoided.
     * @tc.expected: the width keeps unchanged.
     */
    auto avoidInfoMgr = pipeline->GetAvoidInfoManager();
    ASSERT_NE(avoidInfoMgr, nullptr);
    pipeline->avoidInfoMgr_ = nullptr;
    EXPECT_FLOAT_EQ(algorithm->WidthAfterAvoidMenuBarAndContainerModal(titleBarNode, 200.0f), 200.0f);
    pipeline->avoidInfoMgr_ = avoidInfoMgr;
    /**
     * @tc.steps: step6. the title bar node is null.
     * @tc.expected: the width keeps unchanged.
     */
    EXPECT_FLOAT_EQ(algorithm->WidthAfterAvoidMenuBarAndContainerModal(nullptr, 200.0f), 200.0f);
    /**
     * @tc.steps: step7. layout runs measure again when the menu bar must be avoided.
     * @tc.expected: the title bar is re-measured with the ideal constraint.
     */
    pipeline->installationFree_ = true;
    titleBarNode->geometryNode_->SetFrameSize(SizeF(0.0f, 0.0f));
    titleBarPattern->currentTitleBarHeight_ = 0.0f;
    algorithm->Layout(AceType::RawPtr(layoutWrapper));
    EXPECT_EQ(titleBarNode->geometryNode_->GetFrameSize(), SizeF(20.0f, 30.0f));
    EXPECT_FLOAT_EQ(titleBarPattern->currentTitleBarHeight_, 30.0f);
    pipeline->installationFree_ = backupInstallationFree;
    /**
     * @tc.steps: step8-13. PrasePaddingEnd branches: null parent / nav bar parent / nav destination
     * parent without padding end / custom menu / padding covering the avoid width / reduced width.
     * @tc.expected: PrasePaddingEnd returns true except when the padding already covers the avoid width.
     */
    CheckPrasePaddingEndBranches(algorithm, titleBarNode, titleBarPattern);

    pipeline->minPlatformVersion_ = backupMinPlatformVersion;
}

/**
 * @tc.name: NavrouterTestNg0053
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::InitializeTheme padding branches, MeasureSubtitle and
 *           MeasureBackButton on API twelve, GetTitleWidth and GetFullTitleWidth on API twelve.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0053, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create the title bar and switch to API twelve.
     */
    CreateAndBindNavigationBarTheme();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    int32_t backupMinPlatformVersion = pipeline->minPlatformVersion_;
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    pipeline->minPlatformVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWELVE);
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "navDestinationNode53", 9530, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto context = CreateTitleBarAlgorithmContext("titleBarNode53", 9531, 400.0f, 56.0f);
    context.titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navDestination));
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    /**
     * @tc.steps: step2-9. InitializeTheme paddings, MeasureSubtitle / MeasureBackButton on API twelve,
     *           GetTitleWidth and GetFullTitleWidth on API twelve.
     * @tc.expected: paddings fall back to theme margins, subtitle height is clamped, back button uses
     *               the theme width and the title widths subtract buttons, menu and paddings.
     */
    CheckInitializeThemePaddings(context, algorithm);
    CheckMeasureSubtitleAndBackButtonOnApiTwelve(context, algorithm);
    CheckTitleWidthOnApiTwelve(context, navDestination, algorithm);
    CheckFullTitleWidth(algorithm);

    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
    pipeline->minPlatformVersion_ = backupMinPlatformVersion;
}

/**
 * @tc.name: NavrouterTestNg0054
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::GetFullModeTitleOffsetY with centered title,
 *           empty subtitle, fitting title and overflowing title branches.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0054, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create the title bar geometry and the algorithm.
     */
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(
        "titleBarNode54", 9540, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto geometryNode = titleBarNode->geometryNode_;
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetFrameSize(SizeF(200.0f, 100.0f));
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    ASSERT_NE(algorithm, nullptr);
    algorithm->menuOccupiedHeight_ = 20.0f;
    algorithm->paddingTopTwolines_ = Dimension(0.0);
    algorithm->navTitleSpaceVertical_ = 0.0f;
    /**
     * @tc.steps: step2. full mode title is centered.
     * @tc.expected: offset is half of the free space.
     */
    algorithm->fullModeTitleCenter_ = true;
    EXPECT_FLOAT_EQ(algorithm->GetFullModeTitleOffsetY(30.0f, 20.0f, geometryNode), 25.0f);
    /**
     * @tc.steps: step3. subtitle is empty and the title fits above the menu.
     * @tc.expected: offset is half of the space above the menu.
     */
    algorithm->fullModeTitleCenter_ = false;
    EXPECT_FLOAT_EQ(algorithm->GetFullModeTitleOffsetY(30.0f, 0.0f, geometryNode), 25.0f);
    /**
     * @tc.steps: step4. the real title height fits into the title space.
     * @tc.expected: offset is half of the remaining title space.
     */
    EXPECT_FLOAT_EQ(algorithm->GetFullModeTitleOffsetY(30.0f, 20.0f, geometryNode), 15.0f);
    /**
     * @tc.steps: step5. the real title height overflows the title space.
     * @tc.expected: offset equals the title space minus the real title height.
     */
    algorithm->paddingTopTwolines_ = Dimension(60.0);
    EXPECT_FLOAT_EQ(algorithm->GetFullModeTitleOffsetY(30.0f, 20.0f, geometryNode), -30.0f);
}

/**
 * @tc.name: NavrouterTestNg0055
 * @tc.desc: Branch: TitleBarLayoutAlgorithm measure and layout branches below API ten for the
 *           back button, title, subtitle and menu of the nav destination title bar.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0055, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create the nav destination title bar and switch below API ten.
     */
    CreateAndBindNavigationBarTheme();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    int32_t backupMinPlatformVersion = pipeline->minPlatformVersion_;
    pipeline->minPlatformVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_NINE);
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        "navDestinationNode55", 9550, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    auto context = CreateTitleBarAlgorithmContext("titleBarNode55", 9551, 400.0f, 56.0f);
    context.titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navDestination));
    context.titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAV_DESTINATION;
    context.titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    context.titleBarNode->geometryNode_->SetFrameSize(SizeF(300.0f, 100.0f));
    auto geometry = SetupTitleBarChildrenForTitleBarLayout(context, 9552, SizeF(200.0f, 100.0f));
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    /**
     * @tc.steps: step2-7. measure and layout the back button, title, subtitle and menu below API ten.
     * @tc.expected: the back button uses the icon size, offsets follow the back button and margins and
     *               the menu is centered in the single line title bar height.
     */
    CheckBackButtonBranchesBelowApiTen(context, geometry, algorithm);
    CheckTitleAndSubtitleBranchesBelowApiTen(context, geometry, algorithm);
    CheckMenuBranchBelowApiTen(context, geometry, algorithm);

    pipeline->minPlatformVersion_ = backupMinPlatformVersion;
}

/**
 * @tc.name: NavrouterTestNg0056
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::MeasureMenu and LayoutMenu with custom menu,
 *           API twelve occupied width formulas and the right to left margin branch.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0056, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create the nav bar title bar and switch to API twelve.
     */
    CreateAndBindNavigationBarTheme();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    bool backupRightToLeft = AceApplicationInfo::GetInstance().isRightToLeft_;
    int32_t backupMinPlatformVersion = pipeline->minPlatformVersion_;
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    pipeline->minPlatformVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWELVE);
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;
    auto navBar = NavBarNode::GetOrCreateNavBarNode(
        "navBarNode56", 9560, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    navBar->GetPattern<NavBarPattern>()->SetMaxMenuNum(2);
    auto context = CreateTitleBarAlgorithmContext("titleBarNode56", 9561, 400.0f, 56.0f);
    context.titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navBar));
    context.layoutWrapper->geometryNode_ = context.titleBarNode->geometryNode_;
    context.titleBarNode->geometryNode_->SetFrameSize(SizeF(300.0f, 100.0f));
    context.titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    context.titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    context.titleBarNode->SetUseContainerModalTitleHeight(false);
    auto menuNode = FrameNode::CreateFrameNode("menuNode56", 9562, AceType::MakeRefPtr<ButtonPattern>());
    context.titleBarNode->menu_ = menuNode;
    context.titleBarNode->children_.push_back(menuNode);
    menuNode->children_.push_back(
        FrameNode::CreateFrameNode("menuItemOne56", 9563, AceType::MakeRefPtr<ButtonPattern>()));
    menuNode->children_.push_back(
        FrameNode::CreateFrameNode("menuItemTwo56", 9564, AceType::MakeRefPtr<ButtonPattern>()));
    menuNode->children_.push_back(
        FrameNode::CreateFrameNode("menuItemThree56", 9565, AceType::MakeRefPtr<ButtonPattern>()));
    auto menuGeometry = BindChildWrapper(context.layoutWrapper, 0, menuNode);
    menuGeometry->SetFrameSize(SizeF(20.0f, 20.0f));
    LayoutConstraintF menuParentConstraint;
    menuParentConstraint.maxSize.width_ = 200.0f;
    menuParentConstraint.maxSize.height_ = 100.0f;
    menuGeometry->parentLayoutConstraint_ = menuParentConstraint;
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    algorithm->iconBackgroundWidth_ = Dimension(10.0);
    algorithm->menuCompPadding_ = Dimension(4.0);
    algorithm->menuOccupiedHeight_ = 20.0f;
    algorithm->defaultPaddingStart_ = Dimension(0.0);
    /**
     * @tc.steps: step2-8. MeasureMenu and LayoutMenu with custom menu, API twelve occupied width
     *           formulas and the right to left margin branch.
     * @tc.expected: the occupied width follows the item count and the menu is placed at the right
     *               edge, centered vertically or mirrored in right to left mode.
     */
    CheckMeasureMenuBranchesOnApiTwelve(context, navBar, menuNode, menuGeometry, algorithm);
    CheckLayoutMenuBranchesOnApiTwelve(context, navBar, menuGeometry, algorithm);

    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
    AceApplicationInfo::GetInstance().isRightToLeft_ = backupRightToLeft;
    pipeline->minPlatformVersion_ = backupMinPlatformVersion;
}

/**
 * @tc.name: NavrouterTestNg0057
 * @tc.desc: Branch: TitleBarLayoutAlgorithm::Layout with and without the title and subtitle
 *           children of the title bar.
 * @tc.type: FUNC
 */
HWTEST_F(NavrouterModelTestNg, NavrouterTestNg0057, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create the nav bar title bar with back button, title, subtitle and menu.
     */
    CreateAndBindNavigationBarTheme();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    int32_t backupMinPlatformVersion = pipeline->minPlatformVersion_;
    pipeline->minPlatformVersion_ = 0;
    auto navBar = NavBarNode::GetOrCreateNavBarNode(
        "navBarNode57", 9570, []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    auto context = CreateTitleBarAlgorithmContext("titleBarNode57", 9571, 400.0f, 56.0f);
    context.titleBarNode->parent_ = AceType::WeakClaim(AceType::RawPtr(navBar));
    context.layoutWrapper->geometryNode_ = context.titleBarNode->geometryNode_;
    context.titleBarNode->geometryNode_->SetFrameSize(SizeF(400.0f, 56.0f));
    context.titleBarLayoutProperty->propTitleBarParentType_ = TitleBarParentType::NAVBAR;
    context.titleBarLayoutProperty->propTitleMode_ = NavigationTitleMode::MINI;
    auto geometry = SetupTitleBarChildrenForTitleBarLayout(context, 9572, SizeF(400.0f, 56.0f));
    auto algorithm = AceType::MakeRefPtr<TitleBarLayoutAlgorithm>();
    /**
     * @tc.steps: step2. layout the title bar with title and subtitle.
     * @tc.expected: back button, title, subtitle and menu offsets are all placed.
     */
    algorithm->Layout(AceType::RawPtr(context.layoutWrapper));
    EXPECT_EQ(geometry.backButtonGeometry->GetMarginFrameOffset(),
        OffsetF(static_cast<float>((algorithm->maxPaddingStart_ - BUTTON_PADDING).ConvertToPx()),
            (static_cast<float>(SINGLE_LINE_TITLEBAR_HEIGHT.ConvertToPx()) -
                static_cast<float>(BACK_BUTTON_SIZE.ConvertToPx())) / 2.0f));
    EXPECT_FLOAT_EQ(geometry.titleGeometry->GetMarginFrameOffset().GetX(),
        static_cast<float>((algorithm->defaultPaddingStart_ + BACK_BUTTON_ICON_SIZE + NAV_HORIZONTAL_MARGIN_L)
                               .ConvertToPx()));
    EXPECT_FLOAT_EQ(geometry.subtitleGeometry->GetMarginFrameOffset().GetX(),
        static_cast<float>(
            (algorithm->maxPaddingStart_ + BACK_BUTTON_ICON_SIZE + NAV_HORIZONTAL_MARGIN_M).ConvertToPx()));
    EXPECT_EQ(geometry.menuGeometry->GetMarginFrameOffset(),
        OffsetF(380.0f, (static_cast<float>(DOUBLE_LINE_TITLEBAR_HEIGHT.ConvertToPx()) - 0.0f) / 2.0f));
    /**
     * @tc.steps: step3. layout the title bar without title and subtitle.
     * @tc.expected: the layout completes and the menu is centered in the single line height.
     */
    context.titleBarNode->title_ = nullptr;
    context.titleBarNode->subtitle_ = nullptr;
    algorithm->Layout(AceType::RawPtr(context.layoutWrapper));
    EXPECT_EQ(geometry.menuGeometry->GetMarginFrameOffset(),
        OffsetF(380.0f, static_cast<float>(SINGLE_LINE_TITLEBAR_HEIGHT.ConvertToPx()) / 2.0f));
    EXPECT_EQ(geometry.titleGeometry->GetFrameSize(), SizeF(20.0f, 20.0f));

    pipeline->minPlatformVersion_ = backupMinPlatformVersion;
}
} // namespace OHOS::Ace::NG
