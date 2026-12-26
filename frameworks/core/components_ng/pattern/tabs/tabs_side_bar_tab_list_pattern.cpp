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

#include "core/components_ng/pattern/tabs/tabs_side_bar_tab_list_pattern.h"

#include <algorithm>
#include <climits>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "base/utils/utils.h"
#include "base/utils/utf_helper.h"
#include "core/animation/spring_curve.h"
#include "core/animation/curves.h"
#include "core/components/common/properties/animation_option.h"
#include "core/components/tab_bar/tab_theme.h"
#include "core/components/theme/theme_constants.h"
#include "core/components/theme/theme_manager.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/image/image_layout_property.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_property.h"
#include "core/components_ng/pattern/shape/polygon_model_ng.h"
#include "core/components_ng/pattern/shape/polygon_pattern.h"
#include "core/components_ng/pattern/shape/shape_abstract_model_ng.h"
#include "core/components_ng/pattern/shape/shape_paint_property.h"
#include "core/components_ng/pattern/tabs/tab_content_model_ng.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "core/components_ng/render/animation_utils.h"
#include "core/pipeline/pipeline_context.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/interfaces/native/node/node_button_modifier.h"

namespace OHOS::Ace::NG {
namespace {
const Dimension SIDEBAR_TAB_ITEM_MARGIN = 8.0_vp;
constexpr float SIDEBAR_TAB_MAX_FONT_SCALE = 2.0f;
constexpr float SIDEBAR_TAB_FONT_SCALE_THRESHOLD_LEVEL8 = 1.75f;
constexpr float SIDEBAR_TAB_FONT_SCALE_THRESHOLD_LEVEL10 = 2.0f;
const Dimension SIDEBAR_TAB_ITEM_FOCUS_WIDTH = 2.0_vp;
constexpr char TABS_SIDE_BAR_SECTION_HEADER_TAG[] = "TabsSidebarSectionHeader";
// Thin divider replacing a section header in the narrow (<=96vp) collapsed layout; matches the header-tablist divider style.
constexpr char TABS_SIDE_BAR_SECTION_DIVIDER_TAG[] = "TabsSidebarSectionDivider";
const Dimension TAB_SIDEBAR_SECTION_DIVIDER_WIDTH = 30.0_vp;
const Dimension TAB_SIDEBAR_SECTION_DIVIDER_HEIGHT = 1.0_vp;
const Dimension TAB_SIDEBAR_SECTION_DIVIDER_TOP_MARGIN = 16.0_vp;
const Dimension TAB_SIDEBAR_SECTION_DIVIDER_BOTTOM_MARGIN = 24.0_vp;
const Color TAB_SIDEBAR_SECTION_DIVIDER_COLOR = Color(0x19182431); // fallback: sys.color.interactive_pressed

// --- Tab item layout switch (ROW <-> COLUMN) breakpoint constants ---
// 96vp collapse breakpoint must match TAB_SIDEBAR_COLLAPSE_BREAKPOINT (tabs_side_bar_pattern.cpp)
// and DEFAULT_RESIZABLE_MIN_SIDEBAR_WIDTH (tabs_pattern.cpp).
const Dimension TAB_SIDEBAR_COLLAPSE_BREAKPOINT_LOCAL = 96.0_vp;
const Dimension TAB_SIDEBAR_COLLAPSE_ICON_TEXT_SPACE = 4.0_vp;   // icon-text gap (rowNode.space)
const Dimension TAB_SIDEBAR_COLLAPSE_TAB_SPACING = 16.0_vp;      // gap between tab items (columnNode.space)
const Dimension TAB_SIDEBAR_COLLAPSE_TAB_ITEM_SIZE = 56.0_vp;    // fixed tab item width & height
const Dimension TAB_SIDEBAR_COLLAPSE_TEXT_MAX_WIDTH = 48.0_vp;   // text max width (tab width - 2*4vp padding)
const Dimension TAB_SIDEBAR_COLLAPSE_TEXT_INNER_PADDING = 4.0_vp; // text left/right padding inside tab item
const Dimension TAB_SIDEBAR_COLLAPSE_TEXT_FONT_SIZE = 10.0_fp;  // caption_M token
// Spring curve for layout-switch position/scale transition: InterpolatingSpring(0, 1, stiffness=228, damping=24).
constexpr float TAB_SIDEBAR_LAYOUT_SWITCH_SPRING_VELOCITY = 0.0f;
constexpr float TAB_SIDEBAR_LAYOUT_SWITCH_SPRING_MASS = 1.0f;
constexpr float TAB_SIDEBAR_LAYOUT_SWITCH_SPRING_STIFFNESS = 228.0f;
constexpr float TAB_SIDEBAR_LAYOUT_SWITCH_SPRING_DAMPING = 24.0f;
// Text scale to bridge the ROW 16fp <-> COLUMN 10fp font change: ROW->COLUMN start 1.6, COLUMN->ROW start 0.625.
constexpr float TAB_SIDEBAR_ROW_TEXT_FONT_SCALE = 1.6f;
constexpr float TAB_SIDEBAR_COLUMN_TEXT_FONT_SCALE = 0.625f;

// Get vertical margin for text node based on font scale.
// Default: padding_level4, >=1.75: padding_level8, >=2.0: padding_level10
Dimension GetVerticalMarginForFontScale(float fontScale, const RefPtr<TabTheme>& tabTheme)
{
    if (GreatOrEqual(fontScale, SIDEBAR_TAB_FONT_SCALE_THRESHOLD_LEVEL10)) {
        return tabTheme->GetSideBarPaddingLevel10();
    } else if (GreatOrEqual(fontScale, SIDEBAR_TAB_FONT_SCALE_THRESHOLD_LEVEL8)) {
        return tabTheme->GetSideBarPaddingLevel8();
    }
    return tabTheme->GetSideBarPaddingLevel4();
}

std::u16string ToLowerU16Str(std::u16string str)
{
    for (auto& ch : str) {
        if (ch >= u'A' && ch <= u'Z') {
            ch += (u'a' - u'A');
        }
    }
    return str;
}
}

void TabsSideBarTabListPattern::OnModifyDone()
{
    Pattern::OnModifyDone();
}

void TabsSideBarTabListPattern::OnFontScaleConfigurationUpdate()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContext();
    CHECK_NULL_VOID(context);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(columnNode);
    auto fontScale = context->GetFontScaleFromEnv(host);
    auto verticalMargin = GetVerticalMarginForFontScale(fontScale, tabTheme);
    for (const auto& child : columnNode->GetChildren()) {
        auto tabItemNode = AceType::DynamicCast<FrameNode>(child);
        CHECK_NULL_CONTINUE(tabItemNode);
        // Only update icon+text type tab items (Button > Row > Image + Text).
        // Skip custom builder/content tab items — their layout is user-defined.
        const auto& itemChild = tabItemNode->GetChildren();
        if (itemChild.empty() || itemChild.front()->GetTag() != V2::ROW_ETS_TAG) {
            continue;
        }
        // Update text node top/bottom margin based on current font scale
        auto rowNode = AceType::DynamicCast<FrameNode>(itemChild.front());
        CHECK_NULL_CONTINUE(rowNode);
        constexpr size_t ICON_AND_TEXT_SIZE = 2;
        if (rowNode->GetChildren().size() < ICON_AND_TEXT_SIZE) {
            continue;
        }
        auto textNode = AceType::DynamicCast<FrameNode>(rowNode->GetChildren().back());
        CHECK_NULL_CONTINUE(textNode);
        auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
        CHECK_NULL_CONTINUE(textLayoutProperty);
        MarginProperty textMargin;
        textMargin.left = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
        textMargin.right = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
        textMargin.top = CalcLength(verticalMargin);
        textMargin.bottom = CalcLength(verticalMargin);
        textLayoutProperty->UpdateMargin(textMargin);
        tabItemNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
}

void TabsSideBarTabListPattern::SetCurrentIndex(int32_t index)
{
    // Page switching only. Tab item visual state is synchronized separately by
    // SyncTabItemStyle, which is driven by the swiper change-event chain. Issuing
    // SwipeTo from that chain would re-enter page switching while a custom
    // transition is in flight, overwrite its target (customAnimationToIndex_) and
    // drop the pending switch. Page-level dedup is owned by SwiperPattern, so this
    // function deliberately does not use currentIndex_ (the display index) to gate
    // the switch.
    if (!swiperController_) {
        return;
    }
    // In sidebar display mode the system default is to switch pages without animation.
    // Only when the developer has configured a custom content transition
    // (customContentTransition, reflected as TabsPattern::isCustomAnimation_,
    // kept in sync with SwiperLayoutProperty::IsCustomAnimation by TabsModelNG::
    // SetIsCustomAnimation) do we honor the animated path — updating the TabBar
    // cubic curve and calling SwipeTo so that the developer's custom animation is
    // invoked. Otherwise we jump directly via SwipeToWithoutAnimation to avoid the
    // default sliding animation.
    bool useCustomAnimation = false;
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    if (tabsNode) {
        auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
        if (tabsPattern) {
            useCustomAnimation = tabsPattern->GetIsCustomAnimation();
        }
    }
    if (useCustomAnimation) {
        const auto& updateCubicCurveCallback = swiperController_->GetUpdateCubicCurveCallback();
        if (updateCubicCurveCallback) {
            updateCubicCurveCallback();
        }
        swiperController_->SwipeTo(index);
    } else {
        swiperController_->SwipeToWithoutAnimation(index);
    }
}

void TabsSideBarTabListPattern::SyncTabItemStyle(int32_t index)
{
    if (currentIndex_ == index) {
        return;
    }
    int32_t prevIndex = currentIndex_;
    currentIndex_ = index;
    // Cancel old selected item highlight
    UpdateTabItemStyle(prevIndex, false);
    // Set new selected item highlight
    UpdateTabItemStyle(index, true);
    UpdateTabItemTextAndIconColor(index);
}

void TabsSideBarTabListPattern::UpdateTabItemTextAndIconColor(int32_t selectedIndex)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    int32_t tabContentNum = swiperNode->TotalChildCount();

    for (int32_t index = 0; index < tabContentNum; index++) {
        auto tabItemNode = FindTabItemNodeBySwiperIndex(index);
        CHECK_NULL_CONTINUE(tabItemNode);
        auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(index));
        CHECK_NULL_CONTINUE(tabContentNode);
        auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
        CHECK_NULL_CONTINUE(tabContentPattern);
        const auto& tabBarParam = tabContentPattern->GetTabBarParam();

        if (tabBarParam.HasContent() || tabBarParam.HasBuilder()) {
            continue;
        }

        bool isSelected = (index == selectedIndex);
        Color textColor = isSelected ? tabTheme->GetSideBarSelectedTextColor() :
            tabTheme->GetSideBarUnselectedTextColor();
        Color iconColor = isSelected ? tabTheme->GetSideBarSelectedIconColor() :
            tabTheme->GetSideBarUnselectedIconColor();
        auto rowNode = AceType::DynamicCast<FrameNode>(tabItemNode->GetChildren().front());
        CHECK_NULL_CONTINUE(rowNode);
        UpdateTextColorAndIconColor(rowNode, textColor, iconColor, isSelected, tabContentPattern);
    }
}

void TabsSideBarTabListPattern::UpdateTextColorAndIconColor(const RefPtr<FrameNode>& rowNode,
    Color textColor, Color iconColor, bool isSelected, const RefPtr<TabContentPattern>& tabContentPattern)
{
    CHECK_NULL_VOID(rowNode);
    CHECK_NULL_VOID(tabContentPattern);
    auto iconNode = AceType::DynamicCast<FrameNode>(rowNode->GetChildren().front());
    CHECK_NULL_VOID(iconNode);
    auto textNode = AceType::DynamicCast<FrameNode>(rowNode->GetChildren().back());
    CHECK_NULL_VOID(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    CHECK_NULL_VOID(textLayoutProperty);
    auto imagePaintProperty = iconNode->GetPaintProperty<ImageRenderProperty>();
    CHECK_NULL_VOID(imagePaintProperty);

    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto tabLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    auto contentProperty = tabContentPattern->GetLayoutProperty<TabContentLayoutProperty>();
    const auto& labelStyle = tabContentPattern->GetLabelStyle();
    const auto& iconStyle = tabContentPattern->GetIconStyle();
    if (isSelected) {
        if (contentProperty && contentProperty->GetLabelSelectedColorSetByUserValue(false) &&
            labelStyle.selectedColor.has_value()) {
            textColor = labelStyle.selectedColor.value();
        } else if (tabLayoutProperty && tabLayoutProperty->GetSidebarSelectedTextColor().has_value()) {
            textColor = tabLayoutProperty->GetSidebarSelectedTextColor().value();
        }
        if (contentProperty && contentProperty->GetIconSelectedColorSetByUserValue(false) &&
            iconStyle.selectedColor.has_value()) {
            iconColor = iconStyle.selectedColor.value();
        } else if (tabLayoutProperty && tabLayoutProperty->GetSidebarSelectedIconColor().has_value()) {
            iconColor = tabLayoutProperty->GetSidebarSelectedIconColor().value();
        }
    } else {
        if (contentProperty && contentProperty->GetLabelUnselectedColorSetByUserValue(false) &&
            labelStyle.unselectedColor.has_value()) {
            textColor = labelStyle.unselectedColor.value();
        } else if (tabLayoutProperty && tabLayoutProperty->GetSidebarUnselectedTextColor().has_value()) {
            textColor = tabLayoutProperty->GetSidebarUnselectedTextColor().value();
        }
        if (contentProperty && contentProperty->GetIconUnselectedColorSetByUserValue(false) &&
            iconStyle.unselectedColor.has_value()) {
            iconColor = iconStyle.unselectedColor.value();
        } else if (tabLayoutProperty && tabLayoutProperty->GetSidebarUnselectedIconColor().has_value()) {
            iconColor = tabLayoutProperty->GetSidebarUnselectedIconColor().value();
        }
    }

    textLayoutProperty->UpdateTextColor(textColor);
    imagePaintProperty->UpdateSvgFillColor(iconColor);
    textNode->MarkModifyDone();
    textNode->MarkDirtyNode();
    iconNode->MarkModifyDone();
    iconNode->MarkDirtyNode();
}

void TabsSideBarTabListPattern::RefreshAllTabItemColors()
{
    // Re-apply text/icon colors for all tab items based on current selected index
    UpdateTabItemTextAndIconColor(currentIndex_);
    // Re-apply selected board color for the currently selected item
    if (currentIndex_ >= 0) {
        UpdateTabItemStyle(currentIndex_, true);
    }
}

void TabsSideBarTabListPattern::RefreshSectionHeaderColors()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto tabTheme = tabsNode->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(columnNode);
    for (const auto& child : columnNode->GetChildren()) {
        if (!child || child->GetTag() != TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            continue;
        }
        auto headerNode = AceType::DynamicCast<FrameNode>(child);
        CHECK_NULL_CONTINUE(headerNode);
        // Header children: [0] = title text, [1] = arrow polyline
        const auto& headerChildren = headerNode->GetChildren();
        if (!headerChildren.empty()) {
            auto textNode = AceType::DynamicCast<FrameNode>(headerChildren.front());
            if (textNode) {
                auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
                if (textLayoutProperty) {
                    // Keep in sync with CreateOrUpdateSectionHeader:
                    // emphasized title follows the selected color, standard follows unselected.
                    FontWeight weight = textLayoutProperty->GetFontWeightValue(FontWeight::MEDIUM);
                    bool isEmphasized = weight == FontWeight::BOLD;
                    textLayoutProperty->UpdateTextColor(isEmphasized
                        ? tabTheme->GetSideBarSelectedTextColor()
                        : tabTheme->GetSideBarUnselectedTextColor());
                    textNode->MarkModifyDone();
                    // Dirty flags propagate up the node tree, no need to dirty the host.
                    textNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
                }
            }
        }
        if (headerChildren.size() > 1) {
            auto arrowNode = AceType::DynamicCast<FrameNode>(headerChildren.back());
            if (arrowNode) {
                // Stroke-only arrow — re-apply stroke color from the latest theme.
                ShapeAbstractModelNG::SetStroke(AceType::RawPtr(arrowNode), tabTheme->GetBottomTabSymbolOff());
                // Dirty flags propagate up the node tree, no need to dirty the host.
                arrowNode->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
            }
        }
    }
}

void TabsSideBarTabListPattern::OnColorConfigurationUpdate()
{
    RefreshSectionHeaderColors();
}

bool TabsSideBarTabListPattern::HasSectionHeaders() const
{
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_RETURN(columnNode, false);
    for (const auto& child : columnNode->GetChildren()) {
        if (child && child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            return true;
        }
    }
    return false;
}

void TabsSideBarTabListPattern::InitCurrentIndex(int32_t index)
{
    // Initialize current index without triggering Swiper animation
    // Used when SideBar is first created or after mode switch
    if (currentIndex_ == index) {
        return;
    }
    int32_t prevIndex = currentIndex_;
    currentIndex_ = index;
    UpdateTabItemStyle(prevIndex, false);
    UpdateTabItemStyle(index, true);
}

RefPtr<FrameNode> TabsSideBarTabListPattern::FindTabItemNodeBySwiperIndex(int32_t swiperIndex) const
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, nullptr);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, nullptr);
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode->GetChildByIndex(swiperIndex));
    CHECK_NULL_RETURN(tabContentNode, nullptr);
    auto tabItemId = tabContentNode->GetSideBarTabBarItemId();
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_RETURN(columnNode, nullptr);
    for (const auto& child : columnNode->GetChildren()) {
        if (!child || child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            continue;
        }
        auto frameNode = AceType::DynamicCast<FrameNode>(child);
        if (frameNode && frameNode->GetId() == tabItemId) {
            return frameNode;
        }
    }
    return nullptr;
}

std::string TabsSideBarTabListPattern::GetSectionHeaderTitle(const RefPtr<FrameNode>& headerNode) const
{
    CHECK_NULL_RETURN(headerNode, "");
    if (headerNode->GetChildren().empty()) {
        return "";
    }
    auto textChild = AceType::DynamicCast<FrameNode>(headerNode->GetChildren().front());
    CHECK_NULL_RETURN(textChild, "");
    auto textProp = textChild->GetLayoutProperty<TextLayoutProperty>();
    if (!textProp || !textProp->HasContent()) {
        return "";
    }
    return UtfUtils::Str16ToStr8(textProp->GetContentValue(u""));
}

RefPtr<FrameNode> TabsSideBarTabListPattern::FindSectionHeaderByTitle(const std::string& title) const
{
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_RETURN(columnNode, nullptr);
    for (const auto& child : columnNode->GetChildren()) {
        if (!child || child->GetTag() != TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            continue;
        }
        auto headerFrame = AceType::DynamicCast<FrameNode>(child);
        if (!headerFrame) {
            continue;
        }
        if (GetSectionHeaderTitle(headerFrame) == title) {
            return headerFrame;
        }
    }
    return nullptr;
}

void TabsSideBarTabListPattern::HandleSectionHeaderClick(const std::string& title)
{
    // Ignore clicks while a section animation is still running.
    if (sectionAnimationRunning_) {
        return;
    }
    auto it = sectionCollapsedState_.find(title);
    bool currentlyCollapsed = (it != sectionCollapsedState_.end()) ? it->second : false;
    // Record which section is being toggled and the animation direction.
    pendingAnimationSection_ = title;
    pendingAnimationIsCollapse_ = !currentlyCollapsed;
    sectionAnimationRunning_ = true;
    if (it != sectionCollapsedState_.end()) {
        it->second = !currentlyCollapsed;
    } else {
        sectionCollapsedState_[title] = true;
    }
    // RebuildSections() destroys and recreates section headers (new node IDs),
    // so we must find the arrow node AFTER the rebuild to animate the correct node, need 2 children.
    RebuildSections();
    auto headerNode = FindSectionHeaderByTitle(title);
    CHECK_NULL_VOID(headerNode);
    if (headerNode->GetChildren().size() < 2) {
        return;
    }
    auto arrowNode = AceType::DynamicCast<FrameNode>(headerNode->GetChildren().back());
    if (arrowNode && arrowNode->GetTag() == POLYLINE_ETS_TAG) {
        PlayArrowAnimation(arrowNode, !currentlyCollapsed);
    }
}

bool TabsSideBarTabListPattern::IsNodeBelowAnimatedSection(
    float nodeY, const std::set<int32_t>& animatedTabIndices) const
{
    for (int32_t animIdx : animatedTabIndices) {
        auto animNode = FindTabItemNodeBySwiperIndex(animIdx);
        if (animNode && animNode->GetGeometryNode()) {
            float animY = animNode->GetGeometryNode()->GetMarginFrameOffset().GetY();
            if (nodeY > animY) {
                return true;
            }
        }
    }
    return false;
}

int32_t TabsSideBarTabListPattern::FindSwiperIndexForTabItem(const RefPtr<FrameNode>& tabItemNode) const
{
    CHECK_NULL_RETURN(tabItemNode, -1);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, -1);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, -1);
    for (int32_t i = 0; i < swiperNode->TotalChildCount(); ++i) {
        auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode->GetChildByIndex(i));
        if (tabContentNode && tabContentNode->GetSideBarTabBarItemId() == tabItemNode->GetId()) {
            return i;
        }
    }
    return -1;
}

void TabsSideBarTabListPattern::UpdateTabItemStyle(int32_t index, bool selected)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    auto itemNode = FindTabItemNodeBySwiperIndex(index);
    CHECK_NULL_VOID(itemNode);
    auto renderContext = itemNode->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    auto color = selected ? tabTheme->GetSideBarListItemActivedColor() : Color::TRANSPARENT;
    if (selected) {
        auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
        if (tabsNode) {
            auto tabLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
            if (tabLayoutProperty && tabLayoutProperty->GetSidebarSelectedBoardColor().has_value()) {
                color = tabLayoutProperty->GetSidebarSelectedBoardColor().value();
            }
        }
    }
    renderContext->UpdateBackgroundColor(color);
    itemNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF_AND_PARENT);
}

void TabsSideBarTabListPattern::ApplySearchFilter(
    std::function<bool(int32_t, const std::string& text)> searchFilter, const std::u16string& searchText)
{
    // Store active search state for cross-concern visibility coordination
    activeSearchFilter_ = searchFilter;
    activeSearchText_ = searchText;

    // Re-apply visibility + section grouping via the unified dispatcher:
    // - Level 3 (customization): ApplyTabViewCustomization handles search mode —
    //   when searchText is non-empty, clears section grouping and uses original
    //   swiper order, while visibility (tabBarVisibility + visibilityMap + search
    //   filter) is applied via ComputeVisibilityMap.
    // - Level 1/2: UpdateDirectVisibility / RebuildSections re-evaluate search
    //   filter via IsHiddenBySearchFilter.
    RefreshSidebarTabVisibilityAndLayout();
}

void TabsSideBarTabListPattern::AddOrUpdateTabItemWithContent(
    const TabBarParam& tabBarParam, const RefPtr<FrameNode>& tabItemNode, int32_t tabContentId, int32_t myIndex)
{
    CHECK_NULL_VOID(tabItemNode);
    auto tabItemContainerNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(tabItemContainerNode);
    ScopedViewStackProcessor builderViewStackProcessor;
    auto builderNode = tabBarParam.GetContent().Upgrade();
    CHECK_NULL_VOID(builderNode);
    if (!tabItemNode->GetChildren().empty()) {
        tabItemNode->Clean();
    }
    if (builderNode) {
        builderNode->MountToParent(tabItemNode);
    }
    auto oldTabItemNode = GetBuilderByContentId(tabContentId, tabItemNode);
    if (!oldTabItemNode) {
        auto index =
            std::clamp(myIndex, 0, static_cast<int32_t>(tabItemContainerNode->GetChildren().size()));
        tabItemNode->MountToParent(tabItemContainerNode, index);
    } else if (oldTabItemNode != tabItemNode) {
        tabItemContainerNode->ReplaceChild(oldTabItemNode, tabItemNode);
    }
    auto tabBarItemPadding = Dimension(0);
    auto layoutProperty = tabItemNode->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);
    layoutProperty->UpdatePadding({ CalcLength(tabBarItemPadding), CalcLength(tabBarItemPadding),
        CalcLength(tabBarItemPadding), CalcLength(tabBarItemPadding), {}, {} });
    tabItemNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF_AND_CHILD);
    tabItemContainerNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF_AND_PARENT);
}

void TabsSideBarTabListPattern::AddOrUpdateTabItemWithBuilder(
    const TabBarParam& tabBarParam, const RefPtr<FrameNode>& tabItemNode, int32_t tabContentId, int32_t myIndex)
{
    CHECK_NULL_VOID(tabItemNode);
    auto tabItemContainerNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(tabItemContainerNode);
    ScopedViewStackProcessor builderViewStackProcessor;
    tabBarParam.ExecuteBuilder();
    auto builderNode = ViewStackProcessor::GetInstance()->Finish();
    if (!tabItemNode->GetChildren().empty()) {
        tabItemNode->Clean();
    }
    if (builderNode) {
        builderNode->MountToParent(tabItemNode);
    }
    auto oldTabItemNode = GetBuilderByContentId(tabContentId, tabItemNode);
    if (!oldTabItemNode) {
        auto index = std::clamp(myIndex, 0, static_cast<int32_t>(tabItemContainerNode->GetChildren().size()));
        tabItemNode->MountToParent(tabItemContainerNode, index);
    } else if (oldTabItemNode != tabItemNode) {
        tabItemContainerNode->ReplaceChild(oldTabItemNode, tabItemNode);
    }
    tabItemNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF_AND_CHILD);
    tabItemContainerNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF_AND_PARENT);
}

void TabsSideBarTabListPattern::CreateOrUpdateTabItemTextAndIcon(
    const TabBarParam& tabBarParam, const RefPtr<FrameNode>& tabItemNode,
    const RefPtr<TabContentPattern>& tabContentPattern, int32_t position,
    RefPtr<FrameNode>& iconNode, RefPtr<FrameNode>& textNode)
{
    CHECK_NULL_VOID(tabItemNode);
    CHECK_NULL_VOID(tabContentPattern);
    auto tabItemContainerNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(tabItemContainerNode);
    auto tabTheme = tabItemNode->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    auto context = tabItemNode->GetContext();
    CHECK_NULL_VOID(context);
    RefPtr<FrameNode> rowNode = nullptr;
    if (tabItemNode->GetChildren().size() != 1 || !tabItemNode->GetChildren().front() ||
        tabItemNode->GetChildren().front()->GetTag() != V2::ROW_ETS_TAG) {
        tabItemNode->Clean();
        rowNode = FrameNode::GetOrCreateFrameNode(V2::ROW_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
        auto linearLayoutProperty = rowNode->GetLayoutProperty<LinearLayoutProperty>();
        CHECK_NULL_VOID(linearLayoutProperty);
        linearLayoutProperty->UpdateMainAxisAlign(FlexAlign::FLEX_START);
        linearLayoutProperty->UpdateCrossAxisAlign(FlexAlign::CENTER);
        linearLayoutProperty->UpdateFlexDirection(FlexDirection::ROW);
        linearLayoutProperty->SetIsVertical(false);
        // Row fills TabItem width (100%) so icon+text content area covers the full item width.
        // Height is WRAP content — do NOT use MATCH_PARENT for height because TabItem
        // itself has WRAP height with minHeight=56vp; MATCH_PARENT on Row would cause
        // circular expansion in an unconstrained Scroll container.
        linearLayoutProperty->UpdateUserDefinedIdealSize(
            CalcSize(CalcLength(1.0, DimensionUnit::PERCENT), std::nullopt));
        rowNode->MountToParent(tabItemNode);
    } else {
        rowNode = AceType::DynamicCast<FrameNode>(tabItemNode->GetChildren().front());
    }
    CHECK_NULL_VOID(rowNode);
    auto tabBarStyle = tabContentPattern->GetTabBarStyle();
    bool isFrameNode = tabBarStyle == TabBarStyle::SUBTABBATSTYLE && tabContentPattern->HasSubTabBarStyleNode();
    if (rowNode->GetChildren().empty()) {
        if (tabBarParam.GetSymbol().has_value()) {
            iconNode = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG,
                ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
        } else {
            iconNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
                ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
        }
        if (isFrameNode) {
            textNode = tabContentPattern->FireCustomStyleNode();
        } else {
            textNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
                ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
        }
        CHECK_NULL_VOID(textNode);
        CHECK_NULL_VOID(iconNode);
        iconNode->MountToParent(rowNode);
        textNode->MountToParent(rowNode);
        // Row mounts to ColumnNode (not directly to tabListNode)
        auto index = std::clamp(position, 0, static_cast<int32_t>(tabItemContainerNode->GetChildren().size()));
        tabItemNode->MountToParent(tabItemContainerNode, index);
    } else {
        if (isFrameNode) {
            auto builderNode = tabContentPattern->FireCustomStyleNode();
            rowNode->ReplaceChild(AceType::DynamicCast<FrameNode>(rowNode->GetChildren().back()), builderNode);
        }
        // Resolve target composition from tabBarParam; existing row children may
        // reflect a different prior composition, so reconcile by tag.
        bool wantIcon = tabBarParam.GetSymbol().has_value() || !tabBarParam.GetIcon().empty();
        bool wantText = !tabBarParam.GetText().empty();
        auto& rowChildren = rowNode->GetChildren();
        RefPtr<FrameNode> curIcon;
        RefPtr<FrameNode> curText;
        for (const auto& child : rowChildren) {
            auto fn = AceType::DynamicCast<FrameNode>(child);
            if (!fn) {
                continue;
            }
            const auto& tag = fn->GetTag();
            if (tag == V2::IMAGE_ETS_TAG || tag == V2::SYMBOL_ETS_TAG) {
                curIcon = fn;
            } else if (tag == V2::TEXT_ETS_TAG) {
                curText = fn;
            }
        }
        if (wantIcon) {
            bool wantSymbol = tabBarParam.GetSymbol().has_value();
            if (curIcon) {
                if (wantSymbol && curIcon->GetTag() != V2::SYMBOL_ETS_TAG) {
                    auto icon = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG,
                        ElementRegister::GetInstance()->MakeUniqueId(),
                        []() { return AceType::MakeRefPtr<TextPattern>(); });
                    rowNode->ReplaceChild(curIcon, icon);
                    curIcon = icon;
                } else if (!wantSymbol && curIcon->GetTag() != V2::IMAGE_ETS_TAG) {
                    auto icon = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
                        ElementRegister::GetInstance()->MakeUniqueId(),
                        []() { return AceType::MakeRefPtr<ImagePattern>(); });
                    rowNode->ReplaceChild(curIcon, icon);
                    curIcon = icon;
                }
            } else {
                if (wantSymbol) {
                    curIcon = FrameNode::GetOrCreateFrameNode(V2::SYMBOL_ETS_TAG,
                        ElementRegister::GetInstance()->MakeUniqueId(),
                        []() { return AceType::MakeRefPtr<TextPattern>(); });
                } else {
                    curIcon = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
                        ElementRegister::GetInstance()->MakeUniqueId(),
                        []() { return AceType::MakeRefPtr<ImagePattern>(); });
                }
                // Mount icon before text so the row reads [icon, text].
                if (curText) {
                    curIcon->MountToParent(rowNode, 0);
                } else {
                    curIcon->MountToParent(rowNode);
                }
            }
            iconNode = curIcon;
        } else if (curIcon) {
            rowNode->RemoveChild(curIcon);
            curIcon = nullptr;
        }
        if (wantText) {
            if (!curText) {
                if (isFrameNode) {
                    curText = tabContentPattern->FireCustomStyleNode();
                } else {
                    curText = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
                        ElementRegister::GetInstance()->MakeUniqueId(),
                        []() { return AceType::MakeRefPtr<TextPattern>(); });
                }
                curText->MountToParent(rowNode);
            }
            textNode = curText;
        } else if (curText) {
            rowNode->RemoveChild(curText);
            curText = nullptr;
        }
    }
    // Set left/right margin on icon for edge spacing and half of the icon-text gap
    if (iconNode) {
        auto iconLayoutProperty = iconNode->GetLayoutProperty();
        if (iconLayoutProperty) {
            MarginProperty iconMargin;
            iconMargin.left = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
            iconMargin.right = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
            iconLayoutProperty->UpdateMargin(iconMargin);
        }
    }
    // Set left/right + top/bottom margin on text for edge spacing, icon-text gap, and vertical spacing
    if (textNode) {
        auto textLayoutProperty = textNode->GetLayoutProperty();
        if (textLayoutProperty) {
            // Text uses layoutWeight(1) to fill remaining Row width after icon+margin
            textLayoutProperty->UpdateLayoutWeight(1);
            // Text margin: left/right for edge spacing + icon-text gap,
            // top/bottom for vertical spacing (default padding_level4)
            MarginProperty textMargin;
            textMargin.left = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
            textMargin.right = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
            auto fontScale = context->GetFontScaleFromEnv(textNode);
            auto verticalMargin = GetVerticalMarginForFontScale(fontScale, tabTheme);
            textMargin.top = CalcLength(verticalMargin);
            textMargin.bottom = CalcLength(verticalMargin);
            textLayoutProperty->UpdateMargin(textMargin);
        }
    }
    // Re-measure: children may have been added/removed so the remaining child re-fills the row.
    rowNode->MarkModifyDone();
    rowNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsSideBarTabListPattern::UpdateTabBarItemTextProperties(
    const TabBarParam& tabBarParam, const RefPtr<FrameNode>& textNode,
    const RefPtr<SwiperPattern>& swiperPattern, const RefPtr<TabContentPattern>& tabContentPattern,
    int32_t myIndex, int32_t indicator)
{
    CHECK_NULL_VOID(textNode);
    CHECK_NULL_VOID(tabContentPattern);
    CHECK_NULL_VOID(swiperPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto tabTheme = tabsNode->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    CHECK_NULL_VOID(textLayoutProperty);
    TabContentModelNG::InitTabText(textLayoutProperty);
    auto tabBarStyle = tabContentPattern->GetTabBarStyle();
    bool isFrameNode = tabBarStyle == TabBarStyle::SUBTABBATSTYLE && tabContentPattern->HasSubTabBarStyleNode();
    auto labelStyle = tabContentPattern->GetLabelStyle();

    auto textRenderContext = textNode->GetRenderContext();
    CHECK_NULL_VOID(textRenderContext);
    textRenderContext->UpdateClipEdge(true);
    if (!isFrameNode) {
        textLayoutProperty->UpdateContent(tabBarParam.GetText());
        textLayoutProperty->UpdateFontSize(tabTheme->GetSideBarTextFontSize());
        textLayoutProperty->UpdateTextAlign(TextAlign::START); // Left-aligned (Row layout)
        textLayoutProperty->UpdateMaxFontScale(SIDEBAR_TAB_MAX_FONT_SCALE);
        textLayoutProperty->UpdateFontWeight(FontWeight::MEDIUM);
        // Default to single-line with ellipsis for long tab labels.
        // UpdateLabelStyle below can override these if the user set them.
        textLayoutProperty->UpdateMaxLines(1);
        textLayoutProperty->UpdateTextOverflow(TextOverflow::ELLIPSIS);
    }
    if (!isFrameNode) {
        TabContentModelNG::UpdateLabelStyle(labelStyle, textLayoutProperty);
    }
    auto tabLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabLayoutProperty);
    bool isSelected = (myIndex == indicator);
    Color textColor;
    auto contentProperty = tabContentPattern->GetLayoutProperty<TabContentLayoutProperty>();
    if (isSelected) {
        if (contentProperty && contentProperty->GetLabelSelectedColorSetByUserValue(false) &&
            labelStyle.selectedColor.has_value()) {
            textColor = labelStyle.selectedColor.value();
        } else if (tabLayoutProperty->GetSidebarSelectedTextColor().has_value()) {
            textColor = tabLayoutProperty->GetSidebarSelectedTextColor().value();
        } else {
            textColor = tabTheme->GetSideBarSelectedTextColor();
        }
        textLayoutProperty->UpdateTextColor(textColor);
        return;
    }
    if (contentProperty && contentProperty->GetLabelUnselectedColorSetByUserValue(false) &&
        labelStyle.unselectedColor.has_value()) {
        textColor = labelStyle.unselectedColor.value();
    } else if (tabLayoutProperty->GetSidebarUnselectedTextColor().has_value()) {
        textColor = tabLayoutProperty->GetSidebarUnselectedTextColor().value();
    } else {
        textColor = tabTheme->GetSideBarUnselectedTextColor();
    }
    textLayoutProperty->UpdateTextColor(textColor);
}

void TabsSideBarTabListPattern::UpdateTabBarItemIconProperties(
    const TabBarParam& tabBarParam, const RefPtr<FrameNode>& iconNode,
    const RefPtr<TabContentPattern>& tabContentPattern, int32_t myIndex, int32_t indicator)
{
    CHECK_NULL_VOID(iconNode);
    CHECK_NULL_VOID(tabContentPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto tabTheme = tabsNode->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    if (tabBarParam.GetSymbol().has_value()) {
        auto symbolProperty = iconNode->GetLayoutProperty<TextLayoutProperty>();
        CHECK_NULL_VOID(symbolProperty);
        TabContentModelNG::UpdateDefaultSymbol(tabTheme, symbolProperty);
        auto modifierOnApply = tabBarParam.GetSymbol().value().onApply;
        if (modifierOnApply != nullptr) {
            modifierOnApply(AceType::WeakClaim(AceType::RawPtr(iconNode)), "normal");
            TabContentModelNG::UpdateDefaultSymbol(tabTheme, symbolProperty);
        }
        if (modifierOnApply != nullptr && tabBarParam.GetSymbol().value().selectedFlag && myIndex == indicator) {
            modifierOnApply(AceType::WeakClaim(AceType::RawPtr(iconNode)), "selected");
            TabContentModelNG::UpdateSymbolEffect(symbolProperty, false);
        }
        return;
    }
    auto imageProperty = iconNode->GetLayoutProperty<ImageLayoutProperty>();
    CHECK_NULL_VOID(imageProperty);
    if (!tabBarParam.GetIcon().empty()) {
        imageProperty->UpdateUserDefinedIdealSize(CalcSize(
            CalcLength(tabTheme->GetBottomTabImageSize()), CalcLength(tabTheme->GetBottomTabImageSize())));
    } else {
        imageProperty->UpdateUserDefinedIdealSize(CalcSize());
    }
    ImageSourceInfo imageSourceInfo(tabBarParam.GetIcon());
    imageProperty->UpdateImageSourceInfo(imageSourceInfo);

    auto tabLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabLayoutProperty);
    auto imagePaintProperty = iconNode->GetPaintProperty<ImageRenderProperty>();
    CHECK_NULL_VOID(imagePaintProperty);
    auto contentProperty = tabContentPattern->GetLayoutProperty<TabContentLayoutProperty>();
    const auto& iconStyle = tabContentPattern->GetIconStyle();
    bool isSelected = (myIndex == indicator);
    Color iconColor;
    if (isSelected) {
        if (contentProperty && contentProperty->GetIconSelectedColorSetByUserValue(false) &&
            iconStyle.selectedColor.has_value()) {
            iconColor = iconStyle.selectedColor.value();
        } else if (tabLayoutProperty->GetSidebarSelectedIconColor().has_value()) {
            iconColor = tabLayoutProperty->GetSidebarSelectedIconColor().value();
        } else {
            iconColor = tabTheme->GetSideBarSelectedIconColor();
        }
        imagePaintProperty->UpdateSvgFillColor(iconColor);
        return;
    }
    if (contentProperty && contentProperty->GetIconUnselectedColorSetByUserValue(false) &&
        iconStyle.unselectedColor.has_value()) {
        iconColor = iconStyle.unselectedColor.value();
    } else if (tabLayoutProperty->GetSidebarUnselectedIconColor().has_value()) {
        iconColor = tabLayoutProperty->GetSidebarUnselectedIconColor().value();
    } else {
        iconColor = tabTheme->GetSideBarUnselectedIconColor();
    }
    imagePaintProperty->UpdateSvgFillColor(iconColor);
}

void TabsSideBarTabListPattern::ApplyCurrentLayoutModeToTabItem(
    const RefPtr<FrameNode>& tabItemNode, const RefPtr<FrameNode>& rowNode,
    const RefPtr<FrameNode>& iconNode, const RefPtr<FrameNode>& textNode,
    bool hasIcon, bool hasText)
{
    CHECK_NULL_VOID(tabItemNode);
    CHECK_NULL_VOID(rowNode);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto sideBarNode = tabsPattern->GetSideBarNode();
    CHECK_NULL_VOID(sideBarNode);
    auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_VOID(sideBarPattern);
    // Guard: tab-item layout switching is a sidebarResizable feature. Without it,
    // tab items stay at their creation-default (expanded) layout.
    auto tabsLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsLayoutProperty);
    if (!tabsLayoutProperty->GetSidebarResizableValue(false)) {
        return;
    }
    // Read live sidebar width vs the breakpoint (cached state is deferred via AddAfterLayoutTask during drag).
    float widthPx = tabsPattern->GetSideBarActualWidthPx();
    if (widthPx <= 0.0f) {
        // Sidebar not laid out yet — fall back to cached state; UpdateLayoutModeByWidth will correct it later.
        if (!sideBarPattern->IsCollapsedLayoutMode()) {
            return;
        }
    }
    float collapseBreakpointPx = static_cast<float>(TAB_SIDEBAR_COLLAPSE_BREAKPOINT_LOCAL.ConvertToPx());
    bool isCollapsed = (widthPx > 0.0f) ? LessOrEqual(widthPx, collapseBreakpointPx)
                                        : sideBarPattern->IsCollapsedLayoutMode();
    // Expanded mode is the creation default, so only apply properties in collapsed mode.
    if (!isCollapsed) {
        return;
    }
    TabItemType type;
    if (hasIcon && hasText) {
        type = TabItemType::ICON_AND_TEXT;
    } else if (hasText) {
        type = TabItemType::TEXT_ONLY;
    } else if (hasIcon) {
        type = TabItemType::ICON_ONLY;
    } else {
        return;
    }
    auto tabTheme = tabsNode->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    ApplyTabItemLayoutProperties(rowNode, iconNode, textNode, tabItemNode,
        isCollapsed, tabTheme, type);
}

void TabsSideBarTabListPattern::AddOrUpdateTabItemWithIconAndText(
    const TabBarParam& tabBarParam, const RefPtr<FrameNode>& tabItemNode, const RefPtr<FrameNode>& swiperNode,
    const RefPtr<TabContentPattern>& tabContentPattern, int32_t position, int32_t myIndex)
{
    CHECK_NULL_VOID(tabItemNode);
    CHECK_NULL_VOID(swiperNode);
    CHECK_NULL_VOID(tabContentPattern);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);

    auto tabLayoutProperty = AceType::DynamicCast<TabsLayoutProperty>(tabsNode->GetLayoutProperty());
    CHECK_NULL_VOID(tabLayoutProperty);
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;
    CreateOrUpdateTabItemTextAndIcon(tabBarParam, tabItemNode, tabContentPattern, position, iconNode, textNode);
    CHECK_NULL_VOID(textNode);
    CHECK_NULL_VOID(iconNode);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    auto swiperLayoutProperty = swiperNode->GetLayoutProperty<SwiperLayoutProperty>();
    CHECK_NULL_VOID(swiperLayoutProperty);
    int32_t indicator = 0;
    if (tabLayoutProperty->GetIndexSetByUser().has_value()) {
        indicator = tabLayoutProperty->GetIndexSetByUser().value();
    } else if (swiperLayoutProperty->GetIndex().has_value()) {
        indicator = swiperLayoutProperty->GetIndex().value();
    }
    int32_t totalCount = swiperPattern->TotalCount();
    if (indicator > totalCount - 1 || indicator < 0) {
        indicator = 0;
    }
    // Update text properties
    UpdateTabBarItemTextProperties(tabBarParam, textNode, swiperPattern, tabContentPattern, myIndex, indicator);
    // Update property of image/symbol.
    UpdateTabBarItemIconProperties(tabBarParam, iconNode, tabContentPattern, myIndex, indicator);

    // Apply current breakpoint layout so dynamically added/reconfigured tab items match (no-op in expanded mode).
    bool hasIcon = tabBarParam.GetSymbol().has_value() || !tabBarParam.GetIcon().empty();
    bool hasText = !tabBarParam.GetText().empty();
    RefPtr<FrameNode> rowNode;
    if (!tabItemNode->GetChildren().empty()) {
        rowNode = AceType::DynamicCast<FrameNode>(tabItemNode->GetChildren().front());
    }
    if (rowNode && rowNode->GetTag() == V2::ROW_ETS_TAG) {
        ApplyCurrentLayoutModeToTabItem(tabItemNode, rowNode, iconNode, textNode, hasIcon, hasText);
    }

    tabItemNode->MarkModifyDone();
    textNode->MarkModifyDone();
    textNode->MarkDirtyNode();
    iconNode->MarkModifyDone();
    iconNode->MarkDirtyNode();
}

RefPtr<FrameNode> TabsSideBarTabListPattern::GetOrCreateTabItemNode(int32_t id)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, nullptr);
    auto tabTheme = tabsNode->GetTheme<TabTheme>(true);
    CHECK_NULL_RETURN(tabTheme, nullptr);
    auto* buttonModifier = NodeModifier::GetButtonCustomModifier();
    CHECK_NULL_RETURN(buttonModifier, nullptr);
    auto tabItemNode = FrameNode::GetOrCreateFrameNode("TabsSideBarTabItem", id,
        []() -> RefPtr<Pattern> {
            RefPtr<Pattern> buttonPattern = nullptr;
            auto* buttonModifier = NodeModifier::GetButtonCustomModifier();
            CHECK_NULL_RETURN(buttonModifier, buttonPattern);
            return buttonModifier->createButtonPattern();
        });
    CHECK_NULL_RETURN(tabItemNode, nullptr);
    auto nodeHandle = reinterpret_cast<ArkUINodeHandle>(AceType::RawPtr(tabItemNode));
    buttonModifier->updateBackgroundColorFlagByUserToLayoutProp(nodeHandle, true);
    buttonModifier->setBlendColor(
        nodeHandle, tabTheme->GetSideBarListItemPressedColor(), tabTheme->GetSideBarListItemHoverColor());
    // Mirror legacy TabBarItemPattern::OnAttachToMainTree (tab_bar_item_pattern.h): the tab item is
    // a label-less Button whose hub is turned into SCOPE by ButtonPattern::InitButtonLabel, while its
    // inner Row/Image/Text children are not focusable. Make the item itself a focus stop so the
    // IsChildFocusable() chain up to sideBar is not broken.
    auto itemFocusHub = tabItemNode->GetOrCreateFocusHub();
    if (itemFocusHub) {
        itemFocusHub->SetFocusable(true, false);
        itemFocusHub->SetFocusDependence(FocusDependence::SELF);
        // ButtonPattern::GetFocusPattern() returns OUTER_BORDER for normal buttons, which draws the
        // ring outside the item with a gap. Sidebar tab items should paint the ring inside.
        itemFocusHub->SetFocusStyleType(FocusStyleType::INNER_BORDER);
        itemFocusHub->SetPaintColor(tabTheme->GetSideBarListItemFocusColor());
        itemFocusHub->SetPaintWidth(SIDEBAR_TAB_ITEM_FOCUS_WIDTH);
    }
    buttonModifier->updateTypeToLayoutProp(nodeHandle, ButtonType::NORMAL);
    auto radius = tabTheme->GetSideBarListItemCornerRadius();
    buttonModifier->setButtonBorderRadius(nodeHandle, radius, radius, radius, radius);
    auto property = tabItemNode->GetLayoutProperty();
    CHECK_NULL_RETURN(property, nullptr);
    // Width: 100% of parent; Height: match-content with minimum height
    property->UpdateUserDefinedIdealSize(CalcSize(CalcLength(1.0, DimensionUnit::PERCENT), std::nullopt));
    auto itemHeight = tabTheme->GetSideBarListItemHeight();
    property->UpdateCalcMinSize(CalcSize(std::nullopt, CalcLength(itemHeight)));
    property->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, false);
    return tabItemNode;
}

bool TabsSideBarTabListPattern::IsHiddenByDefaultVisibility(int32_t tabIndex) const
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, false);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, false);
    if (tabIndex >= swiperNode->TotalChildCount()) {
        return false;
    }
    auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(tabIndex));
    CHECK_NULL_RETURN(tabContentNode, false);
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    CHECK_NULL_RETURN(tabContentPattern, false);
    return tabContentPattern->GetDefaultVisibility().ShouldHide(TabBarDisplayMode::SIDEBAR);
}

bool TabsSideBarTabListPattern::IsHiddenBySearchFilter(int32_t tabIndex) const
{
    if (activeSearchText_.empty()) {
        return false;
    }
    auto searchText8 = UtfUtils::Str16ToStr8(activeSearchText_);
    if (activeSearchFilter_) {
        return !activeSearchFilter_(tabIndex, searchText8);
    }
    // Default: fuzzy match by tab text (Unicode-aware case-insensitive)
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, false);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, false);
    if (tabIndex >= swiperNode->TotalChildCount()) {
        return false;
    }
    auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(tabIndex));
    CHECK_NULL_RETURN(tabContentNode, false);
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    CHECK_NULL_RETURN(tabContentPattern, false);
    auto searchTextLower = ToLowerU16Str(activeSearchText_);
    auto tabTextLower = ToLowerU16Str(UtfUtils::Str8ToStr16(tabContentPattern->GetTabBarParam().GetText()));
    return tabTextLower.find(searchTextLower) == std::u16string::npos;
}

void TabsSideBarTabListPattern::AddOrUpdateTabListItem(
    const RefPtr<FrameNode>& tabContent, int32_t position, bool update)
{
    auto tabContentNode = AceType::DynamicCast<TabContentNode>(tabContent);
    CHECK_NULL_VOID(tabContentNode);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto tabsProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsProperty);
    auto tabContentId = tabContentNode->GetId();
    // Get tabBarParam
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    CHECK_NULL_VOID(tabContentPattern);
    const auto& tabBarParam = tabContentPattern->GetTabBarParam();

    // Get ColumnNode (mounting target for Row tab items)
    auto tabItemContainerNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(tabItemContainerNode);
    // Use independent sideBarTabBarItemId (avoid ID collision with bottom TabBar)
    int32_t sideBarTabBarItemId = tabContentNode->GetSideBarTabBarItemId();
    auto tabItemNode = GetOrCreateTabItemNode(sideBarTabBarItemId);
    CHECK_NULL_VOID(tabItemNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto myIndex = swiperNode->GetChildFlatIndex(tabContentId).second;
    if (tabBarParam.HasContent()) {
        // Create tab bar with content.
        AddOrUpdateTabItemWithContent(tabBarParam, tabItemNode, tabContentId, myIndex);
    } else if (tabBarParam.HasBuilder()) {
        // Create tab bar with builder.
        AddOrUpdateTabItemWithBuilder(tabBarParam, tabItemNode, tabContentId, myIndex);
    } else {
        // Create icon and text child nodes
        AddOrUpdateTabItemWithIconAndText(tabBarParam, tabItemNode, swiperNode, tabContentPattern, position, myIndex);
    }

    // Bind click event: only on first creation to avoid duplicate handlers on update.
    // Capture tabContentId instead of index to handle Tab insertion/deletion/reordering dynamically.
    if (!update) {
        auto clickEvent = [weakTabsNode = WeakPtr(tabsNode), weakPattern = WeakClaim(this),
                          capturedTabContentId = tabContentId](const GestureEvent& info) {
            auto tabsNode = weakTabsNode.Upgrade();
            auto pattern = weakPattern.Upgrade();
            CHECK_NULL_VOID(tabsNode);
            CHECK_NULL_VOID(pattern);
            auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
            CHECK_NULL_VOID(swiperNode);
            auto currentIndex = swiperNode->GetChildFlatIndex(capturedTabContentId).second;
            pattern->SetCurrentIndex(currentIndex);
        };
        auto gestureHub = tabItemNode->GetOrCreateGestureEventHub();
        if (gestureHub) {
            gestureHub->AddClickEvent(AceType::MakeRefPtr<ClickEvent>(std::move(clickEvent)));
        }
    }

    // Set initial selected/unselected background color inline (same as bottom TabBar)
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    auto swiperLayoutProperty = swiperNode->GetLayoutProperty<SwiperLayoutProperty>();
    CHECK_NULL_VOID(swiperLayoutProperty);
    int32_t indicator = 0;
    if (tabsProperty->GetIndexSetByUser().has_value()) {
        indicator = tabsProperty->GetIndexSetByUser().value();
    } else if (swiperLayoutProperty->GetIndex().has_value()) {
        indicator = swiperLayoutProperty->GetIndex().value();
    }
    int32_t totalCount = swiperPattern->TotalCount();
    if (indicator > totalCount - 1 || indicator < 0) {
        indicator = 0;
    }
    auto tabTheme = tabsNode->GetTheme<TabTheme>(true);
    auto itemRenderContext = tabItemNode->GetRenderContext();
    if (tabTheme && itemRenderContext) {
        auto color = (myIndex == indicator)
            ? tabTheme->GetSideBarListItemActivedColor()
            : Color::TRANSPARENT;
        if (myIndex == indicator) {
            auto tabLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
            if (tabLayoutProperty && tabLayoutProperty->GetSidebarSelectedBoardColor().has_value()) {
                color = tabLayoutProperty->GetSidebarSelectedBoardColor().value();
            }
        }
        itemRenderContext->UpdateBackgroundColor(color);
    }
    if (currentIndex_ == -1) {
        currentIndex_ = indicator;
    }

    tabItemContainerNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF_AND_PARENT);
}

bool TabsSideBarTabListPattern::IsTabVisible(int32_t tabIndex) const
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, false);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, false);
    if (tabIndex >= swiperNode->TotalChildCount() || tabIndex < 0) {
        return false;
    }
    auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(tabIndex));
    CHECK_NULL_RETURN(tabContentNode, false);
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    CHECK_NULL_RETURN(tabContentPattern, false);
    // Check defaultVisibility
    if (tabContentPattern->GetDefaultVisibility().ShouldHide(TabBarDisplayMode::SIDEBAR)) {
        return false;
    }
    // Check search filter
    if (!activeSearchText_.empty()) {
        auto searchTextLower = ToLowerU16Str(activeSearchText_);
        auto searchText8 = UtfUtils::Str16ToStr8(activeSearchText_);
        if (activeSearchFilter_) {
            return activeSearchFilter_(tabIndex, searchText8);
        }
        auto tabTextLower = ToLowerU16Str(UtfUtils::Str8ToStr16(tabContentPattern->GetTabBarParam().GetText()));
        return tabTextLower.find(searchTextLower) != std::u16string::npos;
    }
    return true;
}

void TabsSideBarTabListPattern::BuildSectionGroups(
    std::vector<SectionInfo>& sections, std::vector<int32_t>& unsectionedIndices)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto tabContentNum = swiperNode->TotalChildCount();
    // Map: section title -> section index in sections vector
    std::map<std::string, size_t> sectionTitleMap;
    for (int32_t i = 0; i < tabContentNum; ++i) {
        auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(i));
        CHECK_NULL_CONTINUE(tabContentNode);
        auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
        CHECK_NULL_CONTINUE(tabContentPattern);
        const auto& sidebarSection = tabContentPattern->GetSidebarSection();
        if (!sidebarSection.has_value() || sidebarSection.value().title.empty()) {
            unsectionedIndices.push_back(i);
            continue;
        }
        const auto& sec = sidebarSection.value();
        auto it = sectionTitleMap.find(sec.title);
        if (it == sectionTitleMap.end()) {
            SectionInfo info;
            info.title = sec.title;
            info.order = sec.order;
            info.titleStyle = sec.titleStyle;
            info.tabIndices.push_back(i);
            if (IsTabVisible(i)) {
                info.firstVisibleTabIndex = i;
            }
            sections.push_back(std::move(info));
            sectionTitleMap[sec.title] = sections.size() - 1;
        } else {
            sections[it->second].tabIndices.push_back(i);
            if (sections[it->second].firstVisibleTabIndex < 0 && IsTabVisible(i)) {
                sections[it->second].firstVisibleTabIndex = i;
            }
        }
    }
}

void TabsSideBarTabListPattern::SortSections(std::vector<SectionInfo>& sections)
{
    // Sections with order set are sorted first by order ascending.
    // Sections without order follow, sorted by firstVisibleTabIndex ascending.
    // Sections with same order are sorted by firstVisibleTabIndex.
    std::stable_sort(sections.begin(), sections.end(),
        [](const SectionInfo& a, const SectionInfo& b) {
            if (a.order.has_value() && b.order.has_value()) {
                if (a.order.value() != b.order.value()) {
                    return a.order.value() < b.order.value();
                }
                // Same order: sort by first visible tab index
                return a.firstVisibleTabIndex < b.firstVisibleTabIndex;
            }
            if (a.order.has_value() && !b.order.has_value()) {
                return true; // a (has order) comes first
            }
            if (!a.order.has_value() && b.order.has_value()) {
                return false; // b (has order) comes first
            }
            // Neither has order: sort by first visible tab index
            return a.firstVisibleTabIndex < b.firstVisibleTabIndex;
        });
}

RefPtr<FrameNode> TabsSideBarTabListPattern::CreateOrUpdateSectionHeader(
    const std::string& title, int32_t sectionId, SidebarSectionTitleStyle titleStyle)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, nullptr);
    auto tabTheme = tabsNode->GetTheme<TabTheme>(true);
    CHECK_NULL_RETURN(tabTheme, nullptr);
    // Use a fixed tag for section header nodes
    auto headerNode = FrameNode::GetOrCreateFrameNode(TABS_SIDE_BAR_SECTION_HEADER_TAG, sectionId,
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(false); });
    CHECK_NULL_RETURN(headerNode, nullptr);
    auto layoutProperty = headerNode->GetLayoutProperty<LinearLayoutProperty>();
    if (layoutProperty) {
        layoutProperty->UpdateFlexDirection(FlexDirection::ROW);
        layoutProperty->UpdateMainAxisAlign(FlexAlign::FLEX_START);
        layoutProperty->UpdateCrossAxisAlign(FlexAlign::FLEX_END);
        // Section header height is fixed at 56vp
        constexpr float SECTION_HEADER_HEIGHT_VP = 56.0f;
        layoutProperty->UpdateUserDefinedIdealSize(
            CalcSize(CalcLength(1.0, DimensionUnit::PERCENT),
                     CalcLength(SECTION_HEADER_HEIGHT_VP, DimensionUnit::VP)));
    }
    // Create or update the text child (first child)
    RefPtr<FrameNode> textNode;
    bool needCreateArrow = headerNode->GetChildren().empty();
    if (needCreateArrow) {
        textNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
        CHECK_NULL_RETURN(textNode, nullptr);
        textNode->MountToParent(headerNode);
    } else {
        textNode = AceType::DynamicCast<FrameNode>(headerNode->GetChildren().front());
    }
    CHECK_NULL_RETURN(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    CHECK_NULL_RETURN(textLayoutProperty, nullptr);
    if (textLayoutProperty) {
        textLayoutProperty->UpdateContent(title);
        // Font size and weight depend on titleStyle:
        // STANDARD (0): 14fp, MEDIUM; EMPHASIZED (1): 18fp, BOLD
        constexpr Dimension STANDARD_FONT_SIZE = 14.0_fp;
        constexpr Dimension EMPHASIZED_FONT_SIZE = 18.0_fp;
        if (titleStyle == SidebarSectionTitleStyle::EMPHASIZED) {
            textLayoutProperty->UpdateFontSize(EMPHASIZED_FONT_SIZE);
            textLayoutProperty->UpdateFontWeight(FontWeight::BOLD);
        } else {
            textLayoutProperty->UpdateFontSize(STANDARD_FONT_SIZE);
            textLayoutProperty->UpdateFontWeight(FontWeight::MEDIUM);
        }
        // EMPHASIZED uses font_primary, STANDARD uses font_secondary
        if (titleStyle == SidebarSectionTitleStyle::EMPHASIZED) {
            textLayoutProperty->UpdateTextColor(tabTheme->GetSideBarSelectedTextColor());
        } else {
            textLayoutProperty->UpdateTextColor(tabTheme->GetSideBarUnselectedTextColor());
        }
        textLayoutProperty->UpdateLayoutWeight(1); // text fills remaining width, pushes arrow to the right
        // Text overflow: wrap to 2 line then ellipsis
        textLayoutProperty->UpdateMaxLines(2);
        textLayoutProperty->UpdateTextOverflow(TextOverflow::ELLIPSIS);
        // Margins: left 8vp (from section left), bottom 8vp (from section bottom)
        MarginProperty margin;
        margin.left = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
        margin.bottom = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
        textLayoutProperty->UpdateMargin(margin);
    }
    // Create or update the arrow child (second child) — a Polyline drawing two line segments (^ shape)
    if (needCreateArrow) {
        // Arrow component: 24x24vp (matching the design icon size).
        // Arrow shape (from design): base points at (5, 8) and (18, 8), vertex at (12, 15).
        // Two line segments: left-base → vertex → right-base.
        // During animation, the base points stay fixed and only the vertex Y moves.
        constexpr float ARROW_COMPONENT_SIZE_VP = 24.0f;
        auto arrowNode = FrameNode::GetOrCreateFrameNode(POLYLINE_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<PolygonPattern>(false); });
        CHECK_NULL_RETURN(arrowNode, nullptr);
        auto arrowLayoutProperty = arrowNode->GetLayoutProperty();
        if (arrowLayoutProperty) {
            arrowLayoutProperty->UpdateUserDefinedIdealSize(
                CalcSize(CalcLength(ARROW_COMPONENT_SIZE_VP, DimensionUnit::VP),
                         CalcLength(ARROW_COMPONENT_SIZE_VP, DimensionUnit::VP)));
            MarginProperty arrowMargin;
            arrowMargin.right = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
            arrowMargin.left = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
            arrowMargin.bottom = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
            arrowLayoutProperty->UpdateMargin(arrowMargin);
        }
        // Only stroke (no fill) — two line segments forming ^ shape
        ShapeAbstractModelNG::SetStroke(AceType::RawPtr(arrowNode), tabTheme->GetBottomTabSymbolOff());
        ShapeAbstractModelNG::SetStrokeWidth(AceType::RawPtr(arrowNode), Dimension(1.5_vp));
        ShapeAbstractModelNG::SetFill(AceType::RawPtr(arrowNode), Color::TRANSPARENT);
        // Round the arrow's three vertices: lineJoin rounds the middle vertex (tip),
        // lineCap rounds the two end points (base corners).
        // Note: RSPen::CapStyle values are FLAT_CAP=0, ROUND_CAP=1, SQUARE_CAP=2.
        // RSPen::JoinStyle values are MITER_JOIN=0, BEVEL_JOIN=1, ROUND_JOIN=2.
        auto arrowPaintProperty = arrowNode->GetPaintProperty<ShapePaintProperty>();
        if (arrowPaintProperty) {
            arrowPaintProperty->UpdateStrokeLineJoin(2); // ROUND_JOIN=2
            arrowPaintProperty->UpdateStrokeLineCap(1);  // ROUND_CAP=1
        }
        // Initial arrow state: set to the pre-toggle position so the animation starts
        // from the correct origin. Without this, the arrow renders at the post-toggle
        // (animation end) state for one frame before the animation begins.
        auto collapsedIt = sectionCollapsedState_.find(title);
        bool collapsed = (collapsedIt != sectionCollapsedState_.end()) ? collapsedIt->second : false;
        bool hasPendingAnim = !pendingAnimationSection_.empty() && pendingAnimationSection_ == title;
        if (hasPendingAnim) {
            // Use the pre-toggle state as the animation start point.
            UpdateArrowPoints(arrowNode, collapsed ? 0.0f : 1.0f);
        } else {
            UpdateArrowPoints(arrowNode, collapsed ? 1.0f : 0.0f);
        }
        arrowNode->MountToParent(headerNode);
    }
    headerNode->MarkModifyDone();
    headerNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
    return headerNode;
}

RefPtr<FrameNode> TabsSideBarTabListPattern::CreateSectionDivider()
{
    auto dividerNode = FrameNode::CreateFrameNode(TABS_SIDE_BAR_SECTION_DIVIDER_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    CHECK_NULL_RETURN(dividerNode, nullptr);
    // Divider color: sys.color.interactive_pressed (per spec).
    Color dividerColor = TAB_SIDEBAR_SECTION_DIVIDER_COLOR;
    auto host = GetHost();
    if (host) {
        auto pipeline = host->GetContextRefPtr();
        if (pipeline) {
            auto themeManager = pipeline->GetThemeManager();
            if (themeManager) {
                auto themeConstants = themeManager->GetThemeConstants();
                if (themeConstants) {
                    dividerColor = themeConstants->GetColorByName("sys.color.interactive_pressed");
                }
            }
        }
    }
    auto renderContext = dividerNode->GetRenderContext();
    if (renderContext) {
        renderContext->UpdateBackgroundColor(dividerColor);
    }
    auto layoutProperty = dividerNode->GetLayoutProperty();
    if (layoutProperty) {
        layoutProperty->UpdateUserDefinedIdealSize(CalcSize(
            CalcLength(TAB_SIDEBAR_SECTION_DIVIDER_WIDTH), CalcLength(TAB_SIDEBAR_SECTION_DIVIDER_HEIGHT)));
        // Center horizontally within the sidebar.
        layoutProperty->UpdateAlignment(Alignment::TOP_CENTER);
        MarginProperty margin;
        margin.top = CalcLength(TAB_SIDEBAR_SECTION_DIVIDER_TOP_MARGIN);
        margin.bottom = CalcLength(TAB_SIDEBAR_SECTION_DIVIDER_BOTTOM_MARGIN);
        layoutProperty->UpdateMargin(margin);
    }
    return dividerNode;
}

void TabsSideBarTabListPattern::UpdateSectionHeadersForLayoutMode(bool isCollapsedLayout)
{
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(columnNode);

    std::vector<RefPtr<UINode>> dividersToRemove;
    for (const auto& child : columnNode->GetChildren()) {
        if (child && child->GetTag() == TABS_SIDE_BAR_SECTION_DIVIDER_TAG) {
            dividersToRemove.push_back(child);
        }
    }
    for (const auto& divider : dividersToRemove) {
        columnNode->RemoveChild(divider);
    }

    std::vector<int32_t> headerIndices;
    int32_t childIdx = 0;
    for (const auto& child : columnNode->GetChildren()) {
        if (child && child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            auto frameNode = AceType::DynamicCast<FrameNode>(child);
            if (frameNode) {
                auto prop = frameNode->GetLayoutProperty();
                if (prop) {
                    prop->UpdateVisibility(isCollapsedLayout ? VisibleType::GONE : VisibleType::VISIBLE);
                }
            }
            headerIndices.push_back(childIdx);
        }
        childIdx++;
    }

    if (!isCollapsedLayout || headerIndices.empty()) {
        columnNode->MarkNeedSyncRenderTree();
        columnNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        return;
    }

    // 3. A section's tabs are the children between its header and the next header; check if any is VISIBLE.
    const auto& childrenList = columnNode->GetChildren();
    std::vector<RefPtr<UINode>> children(childrenList.begin(), childrenList.end());
    int32_t totalChildren = static_cast<int32_t>(children.size());
    auto isVisibleTabItem = [](const RefPtr<UINode>& child) -> bool {
        if (!child ||
            child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG ||
            child->GetTag() == TABS_SIDE_BAR_SECTION_DIVIDER_TAG) {
            return false;
        }
        auto frameNode = AceType::DynamicCast<FrameNode>(child);
        if (!frameNode) {
            return false;
        }
        auto prop = frameNode->GetLayoutProperty();
        return prop &&
            prop->GetVisibility().value_or(VisibleType::VISIBLE) == VisibleType::VISIBLE;
    };
    std::vector<bool> sectionHasVisibleTabs(headerIndices.size(), false);
    for (size_t i = 0; i < headerIndices.size(); ++i) {
        int32_t start = headerIndices[i] + 1;
        int32_t end = (i + 1 < headerIndices.size()) ? headerIndices[i + 1] : totalChildren;
        for (int32_t j = start; j < end; ++j) {
            if (isVisibleTabItem(children[j])) {
                sectionHasVisibleTabs[i] = true;
                break;
            }
        }
    }

    bool hasVisibleContentBeforeFirst = false;
    for (int32_t j = 0; j < headerIndices.front(); ++j) {
        if (isVisibleTabItem(children[j])) {
            hasVisibleContentBeforeFirst = true;
            break;
        }
    }

    // 5. Insert a divider before each section that has visible tabs and visible
    //    content above it (skips a redundant top divider, never appends a trailing
    //    one, and yields one divider per visible section). Insert in reverse order
    //    so earlier indices stay valid.
    for (int32_t i = static_cast<int32_t>(headerIndices.size()) - 1; i >= 0; --i) {
        if (!sectionHasVisibleTabs[i]) {
            continue;
        }
        // Skip if no visible content precedes this section (first visible block needs no divider).
        bool visibleBefore = hasVisibleContentBeforeFirst;
        for (int32_t k = 0; k < i; ++k) {
            if (sectionHasVisibleTabs[k]) {
                visibleBefore = true;
                break;
            }
        }
        if (!visibleBefore) {
            continue;
        }
        auto dividerNode = CreateSectionDivider();
        if (dividerNode) {
            dividerNode->MountToParent(columnNode, headerIndices[i]);
        }
    }
    columnNode->MarkNeedSyncRenderTree();
    columnNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsSideBarTabListPattern::ApplySectionLayout(
    const std::vector<SectionInfo>& sections, const std::vector<int32_t>& unsectionedIndices)
{
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(columnNode);

    // Read the live collapsed-layout state — the cached member isn't refreshed
    // when width transitions through HIDDEN (0), so a stale cache would render
    // full headers instead of thin dividers.
    bool collapsedLayout = ResolveCollapsedLayoutMode();

    // --- Capture old positions (Y offset relative to column) for animation ---
    // Only capture if a section toggle triggered this rebuild.
    bool hasPendingAnimation = !pendingAnimationSection_.empty();
    std::map<int32_t, float> oldTabOffsets;
    std::map<std::string, float> oldHeaderOffsets;
    if (hasPendingAnimation) {
        for (const auto& child : columnNode->GetChildren()) {
            auto frameNode = AceType::DynamicCast<FrameNode>(child);
            if (!frameNode) {
                continue;
            }
            auto geometry = frameNode->GetGeometryNode();
            if (!geometry) {
                continue;
            }
            if (child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG) {
                auto title = GetSectionHeaderTitle(frameNode);
                if (!title.empty()) {
                    oldHeaderOffsets[title] = geometry->GetMarginFrameOffset().GetY();
                }
                continue;
            }
            int32_t idx = FindSwiperIndexForTabItem(frameNode);
            if (idx >= 0) {
                oldTabOffsets[idx] = geometry->GetMarginFrameOffset().GetY();
            }
        }
    }

    // Remove all existing section header nodes
    auto children = columnNode->GetChildren();
    for (const auto& child : children) {
        if (child && child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            columnNode->RemoveChild(child);
        }
    }

    // Map: swiper index -> tab item node
    std::map<int32_t, RefPtr<UINode>> tabItemNodes;
    for (const auto& child : columnNode->GetChildren()) {
        if (!child || child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            continue;
        }
        auto frameNode = AceType::DynamicCast<FrameNode>(child);
        if (!frameNode) {
            continue;
        }
        int32_t idx = FindSwiperIndexForTabItem(frameNode);
        if (idx >= 0) {
            tabItemNodes[idx] = child;
        }
    }
    // Remove all children from column
    columnNode->Clean();
    // Re-add: unsectioned tabs first (no title area at top), then sectioned tabs
    int32_t insertIndex = 0;
    // Add unsectioned tabs first
    for (int32_t tabIndex : unsectionedIndices) {
        auto it = tabItemNodes.find(tabIndex);
        if (it == tabItemNodes.end()) {
            continue;
        }
        it->second->MountToParent(columnNode, insertIndex);
        insertIndex++;
        // Update visibility based on search filter / defaultVisibility.
        // Without this, tabs that were GONE (e.g. from a previous collapse) would stay hidden.
        auto frameNode = AceType::DynamicCast<FrameNode>(it->second);
        if (frameNode) {
            auto prop = frameNode->GetLayoutProperty();
            if (prop) {
                prop->UpdateVisibility(IsTabVisible(tabIndex) ? VisibleType::VISIBLE : VisibleType::GONE);
            }
            // Clear any residual transform/opacity from previous collapse/expand animations.
            // Without this, tabs that were translated/faded during a collapse animation
            // would retain those visual offsets in the new flat layout, causing blank gaps.
            auto renderContext = frameNode->GetRenderContext();
            if (renderContext) {
                renderContext->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
                renderContext->UpdateOpacity(1.0f);
            }
        }
    }
    // Then add sectioned tabs with section headers
    int32_t mountedSectionCount = 0;
    for (const auto& sec : sections) {
        // Always create the section header so collapsed sections can still be clicked to expand.
        // Create section header
        int32_t sectionId = ElementRegister::GetInstance()->MakeUniqueId();
        auto headerNode = CreateOrUpdateSectionHeader(sec.title, sectionId, sec.titleStyle);
        if (headerNode) {
            // Narrow layout: hide the header and show a divider; skip the first section's divider (no unsectioned tabs precede it).
            if (collapsedLayout) {
                auto headerProp = headerNode->GetLayoutProperty();
                if (headerProp) {
                    headerProp->UpdateVisibility(VisibleType::GONE);
                }
                bool skipDivider = (unsectionedIndices.empty() && mountedSectionCount == 0);
                if (!skipDivider) {
                    auto dividerNode = CreateSectionDivider();
                    if (dividerNode) {
                        dividerNode->MountToParent(columnNode, insertIndex);
                        insertIndex++;
                    }
                }
            } else {
                auto headerProp = headerNode->GetLayoutProperty();
                if (headerProp) {
                    headerProp->UpdateVisibility(VisibleType::VISIBLE);
                }
            }
            headerNode->MountToParent(columnNode, insertIndex);
            insertIndex++;
            // Bind click event for collapse/expand
            auto gestureHub = headerNode->GetOrCreateGestureEventHub();
            if (gestureHub) {
                auto clickEvent = [weakPattern = WeakClaim(this), title = sec.title](
                                      const GestureEvent& info) {
                    auto pattern = weakPattern.Upgrade();
                    CHECK_NULL_VOID(pattern);
                    pattern->HandleSectionHeaderClick(title);
                };
                gestureHub->AddClickEvent(AceType::MakeRefPtr<ClickEvent>(std::move(clickEvent)));
            }
        }
        mountedSectionCount++;
        // Add tab items for this section
        auto collapsedIt = sectionCollapsedState_.find(sec.title);
        bool collapsed = (collapsedIt != sectionCollapsedState_.end()) ? collapsedIt->second : false;
        // When a collapse animation is pending for this section, keep the tabs VISIBLE
        // during layout so no GONE→VISIBLE re-layout is triggered later. The animation
        // will move them visually; the finish callback will set them to GONE.
        bool keepVisibleForCollapseAnim = hasPendingAnimation && pendingAnimationIsCollapse_ &&
            pendingAnimationSection_ == sec.title;
        for (int32_t tabIndex : sec.tabIndices) {
            auto it = tabItemNodes.find(tabIndex);
            if (it == tabItemNodes.end()) {
                continue;
            }
            it->second->MountToParent(columnNode, insertIndex);
            insertIndex++;
            // If section is collapsed, hide the tab item; otherwise restore visibility.
            auto frameNode = AceType::DynamicCast<FrameNode>(it->second);
            if (frameNode) {
                auto prop = frameNode->GetLayoutProperty();
                if (prop) {
                    if (collapsed && !keepVisibleForCollapseAnim) {
                        prop->UpdateVisibility(VisibleType::GONE);
                    } else {
                        prop->UpdateVisibility(
                            IsTabVisible(tabIndex) ? VisibleType::VISIBLE : VisibleType::GONE);
                    }
                }
                // Clear residual transform/opacity from previous animations when not
                // in a pending animation context (e.g. search filter rebuild).
                if (!hasPendingAnimation) {
                    auto renderContext = frameNode->GetRenderContext();
                    if (renderContext) {
                        renderContext->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
                        renderContext->UpdateOpacity(1.0f);
                    }
                }
            }
        }
    }
    columnNode->MarkNeedSyncRenderTree();
    columnNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);

    // Clean() above removed the header-tablist divider too; EnsureHeaderTabListDivider
    // only runs on a 96vp breakpoint transition, so re-attach it here (visible when narrow).
    {
        auto tabsNodeForDivider = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
        if (tabsNodeForDivider) {
            auto tabsPatternForDivider = tabsNodeForDivider->GetPattern<TabsPattern>();
            if (tabsPatternForDivider) {
                auto sideBarNodeForDivider = tabsPatternForDivider->GetSideBarNode();
                if (sideBarNodeForDivider) {
                    auto sideBarPatternForDivider = sideBarNodeForDivider->GetPattern<TabsSideBarPattern>();
                    if (sideBarPatternForDivider) {
                        sideBarPatternForDivider->ReattachHeaderTabListDivider(collapsedLayout);
                    }
                }
            }
        }
    }

    // --- Schedule expand/collapse animation after layout pass ---
    if (hasPendingAnimation) {
        std::string triggeredSection = pendingAnimationSection_;
        bool isCollapse = pendingAnimationIsCollapse_;
        pendingAnimationSection_.clear();
        // Collect the tab indices belonging to the triggered section for animation.
        std::set<int32_t> animatedTabIndices;
        for (const auto& sec : sections) {
            if (sec.title == triggeredSection) {
                for (int32_t idx : sec.tabIndices) {
                    animatedTabIndices.insert(idx);
                }
                break;
            }
        }
        auto pipeline = PipelineContext::GetCurrentContext();
        if (pipeline) {
            pipeline->AddAfterLayoutTask(
                [weak = WeakClaim(this), oldTabOffsets = std::move(oldTabOffsets),
                 animatedTabIndices = std::move(animatedTabIndices),
                 triggeredSection = std::move(triggeredSection), isCollapse,
                 oldHeaderOffsets = std::move(oldHeaderOffsets)]() {
                    auto pattern = weak.Upgrade();
                    CHECK_NULL_VOID(pattern);
                    pattern->PlaySectionExpandCollapseAnimation(
                        oldTabOffsets, animatedTabIndices, triggeredSection, isCollapse, oldHeaderOffsets);
                });
        }
    }
}

void TabsSideBarTabListPattern::UpdateArrowPoints(const RefPtr<FrameNode>& arrowNode, float progress)
{
    CHECK_NULL_VOID(arrowNode);
    // Arrow shape in a 24x24vp component (from design icons):
    //   chevron_up  (^):  left(6,14)  vertex(12,8)  right(18,14)
    //   chevron_down (v): left(6,9)   vertex(12,15) right(18,9)
    // All three points move linearly between the two states.
    // progress 0.0 = ^ (up), 1.0 = v (down)
    constexpr float ARROW_LEFT_X = 6.0f;
    constexpr float ARROW_RIGHT_X = 18.0f;
    constexpr float ARROW_CENTER_X = 12.0f;
    constexpr float ARROW_BASE_Y_UP = 14.0f;   // base Y when ^
    constexpr float ARROW_BASE_Y_DOWN = 9.0f;   // base Y when v
    constexpr float ARROW_VERTEX_Y_UP = 8.0f;    // vertex Y when ^
    constexpr float ARROW_VERTEX_Y_DOWN = 15.0f; // vertex Y when v
    float baseY = ARROW_BASE_Y_UP + (ARROW_BASE_Y_DOWN - ARROW_BASE_Y_UP) * progress;
    float vertexY = ARROW_VERTEX_Y_UP + (ARROW_VERTEX_Y_DOWN - ARROW_VERTEX_Y_UP) * progress;
    ShapePoints points = {
        { Dimension(ARROW_LEFT_X, DimensionUnit::VP), Dimension(baseY, DimensionUnit::VP) },
        { Dimension(ARROW_CENTER_X, DimensionUnit::VP), Dimension(vertexY, DimensionUnit::VP) },
        { Dimension(ARROW_RIGHT_X, DimensionUnit::VP), Dimension(baseY, DimensionUnit::VP) },
    };
    PolygonModelNG::SetPoints(AceType::RawPtr(arrowNode), points);
    arrowNode->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
}

void TabsSideBarTabListPattern::PlayArrowAnimation(const RefPtr<FrameNode>& arrowNode, bool isCollapse)
{
    CHECK_NULL_VOID(arrowNode);
    // Use AnimatablePropertyFloat for frame-by-frame callback animation.
    // This binds the animation to the arrow node's lifecycle (auto-stops on node destruction)
    // and integrates with the framework's animation scheduling.
    // progress: 0.0 = ^ (up), 1.0 = v (down)
    // Collapse: ^ → v (0.0 → 1.0)
    // Expand: v → ^ (1.0 → 0.0)
    const std::string arrowPropertyName = "sidebar_arrow_progress";
    float begin = isCollapse ? 0.0f : 1.0f;
    float end = isCollapse ? 1.0f : 0.0f;
    auto weakPattern = AceType::WeakClaim(this);
    // Create the property only once (CreateAnimatablePropertyFloat is a no-op if it
    // already exists — it won't update the value or callback on subsequent calls).
    arrowNode->CreateAnimatablePropertyFloat(
        arrowPropertyName, begin,
        [weakArrow = AceType::WeakClaim(AceType::RawPtr(arrowNode)), weakPattern](float value) {
            auto arrow = weakArrow.Upgrade();
            CHECK_NULL_VOID(arrow);
            auto pattern = weakPattern.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->UpdateArrowPoints(arrow, value);
        });
    // Reset to begin value before starting the animation. Without this, the property
    // retains the end value from the previous animation and the new animation has
    // zero distance to animate, causing an instant one-frame change.
    arrowNode->UpdateAnimatablePropertyFloat(arrowPropertyName, begin);
    AnimationOption option;
    option.SetDuration(250); // 250ms linear
    option.SetCurve(Curves::LINEAR);
    option.SetFillMode(FillMode::FORWARDS);
    AnimationUtils::StartAnimation(
        option,
        [weakArrow = AceType::WeakClaim(AceType::RawPtr(arrowNode)), end, arrowPropertyName]() {
            auto arrow = weakArrow.Upgrade();
            CHECK_NULL_VOID(arrow);
            arrow->UpdateAnimatablePropertyFloat(arrowPropertyName, end);
        },
        nullptr, nullptr, arrowNode->GetContextRefPtr());
}

void TabsSideBarTabListPattern::PlaySectionExpandCollapseAnimation(
    const std::map<int32_t, float>& oldTabOffsets, const std::set<int32_t>& animatedTabIndices,
    const std::string& triggeredSection, bool isCollapse, const std::map<std::string, float>& oldHeaderOffsets)
{
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(columnNode);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);

    // Find the section header node's vertical center (relative to column) — this is the
    // animation origin (for expand) or target (for collapse) of the animated tab items.
    float headerY = 0.0f;
    bool headerFound = false;
    auto headerNode = FindSectionHeaderByTitle(triggeredSection);
    if (headerNode) {
        auto geometry = headerNode->GetGeometryNode();
        if (geometry) {
            float headerTop = geometry->GetMarginFrameOffset().GetY();
            float headerHeight = geometry->GetMarginFrameSize().Height();
            headerY = headerTop + headerHeight / 2.0f;
            headerFound = true;
        }
    }

    // Build the animation option with spring curve: stiffness 328, damping 34.
    constexpr float SPRING_VELOCITY = 0.0f;
    constexpr float SPRING_MASS = 1.0f;
    constexpr float SPRING_STIFFNESS = 328.0f;
    constexpr float SPRING_DAMPING = 34.0f;
    auto springCurve = AceType::MakeRefPtr<SpringCurve>(
        SPRING_VELOCITY, SPRING_MASS, SPRING_STIFFNESS, SPRING_DAMPING);
    AnimationOption option;
    option.SetCurve(springCurve);
    // Spring curves ignore duration, but set a sane default 400 for the framework.
    option.SetDuration(400);
    option.SetFillMode(FillMode::FORWARDS);

    // Capture new offsets and compute per-tab animation parameters.
    struct TabAnimInfo {
        RefPtr<FrameNode> node;
        float deltaY = 0.0f;        // initial translate offset
        float targetDeltaY = 0.0f;  // final translate offset (always 0 for pushed items)
        bool fade = false;          // opacity animation needed
        float startOpacity = 1.0f;
        float endOpacity = 1.0f;
        bool needHideAfterAnim = false; // set to GONE after animation (collapse case)
    };
    std::vector<TabAnimInfo> animInfos;

    // For collapse: collapsing tabs are kept VISIBLE during layout (not GONE) to avoid
    // GONE→VISIBLE re-layout triggering a visual jump. This means pushed items are still
    // at their old positions (oldY == newY). We need to calculate the push distance
    // (total height of collapsing tabs) to animate pushed items upward.
    float collapsePushDistance = 0.0f;
    if (isCollapse) {
        for (int32_t tabIndex : animatedTabIndices) {
            auto tabItemNode = FindTabItemNodeBySwiperIndex(tabIndex);
            if (!tabItemNode) {
                continue;
            }
            auto geometry = tabItemNode->GetGeometryNode();
            if (!geometry) {
                continue;
            }
            collapsePushDistance += geometry->GetMarginFrameSize().Height();
        }
    }

    // Compute a uniform shift distance for the animated tab group so that tabs
    // maintain their relative vertical spacing during the animation (instead of
    // all converging to the header position).
    // Collapse: first animated tab moves to headerY; all others shift by the same delta.
    // Expand:   first animated tab starts at headerY; all others offset by the same delta.
    float groupShift = 0.0f; // uniform translate applied to all animated tabs
    if (headerFound) {
        // Find the first (topmost) animated tab's Y position.
        float firstTabY = std::numeric_limits<float>::max();
        for (int32_t tabIndex : animatedTabIndices) {
            auto tabItemNode = FindTabItemNodeBySwiperIndex(tabIndex);
            if (tabItemNode && tabItemNode->GetGeometryNode()) {
                float y = tabItemNode->GetGeometryNode()->GetMarginFrameOffset().GetY();
                if (y < firstTabY) {
                    firstTabY = y;
                }
            }
        }
        if (firstTabY != std::numeric_limits<float>::max()) {
            groupShift = headerY - firstTabY; // distance from first tab to header
        }
    }

    for (int32_t tabIndex : animatedTabIndices) {
        auto tabItemNode = FindTabItemNodeBySwiperIndex(tabIndex);
        if (!tabItemNode) {
            continue;
        }
        auto geometry = tabItemNode->GetGeometryNode();
        if (!geometry) {
            continue;
        }
        TabAnimInfo info;
        info.node = tabItemNode;

        if (isCollapse) {
            // Collapse: tabs are VISIBLE (kept for animation). oldY == newY.
            // Animate from current position (translate=0) → shifted by groupShift, fade out.
            // All tabs move by the same distance so relative spacing is preserved.
            info.deltaY = 0.0f;
            info.targetDeltaY = groupShift;
            info.fade = true;
            info.startOpacity = 1.0f;
            info.endOpacity = 0.0f;
            info.needHideAfterAnim = true;
        } else {
            // Expand: tab item is now VISIBLE. Animate from shifted position → final position.
            // All tabs start at the same uniform offset so relative spacing is preserved.
            info.deltaY = groupShift;
            info.targetDeltaY = 0.0f;
            info.fade = true;
            info.startOpacity = 0.0f;
            info.endOpacity = 1.0f;
        }
        animInfos.push_back(std::move(info));
    }

    // Also animate pushed (still-visible, non-animated) tab items from old → new position.
    for (const auto& child : columnNode->GetChildren()) {
        if (!child || child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            continue;
        }
        auto frameNode = AceType::DynamicCast<FrameNode>(child);
        if (!frameNode) {
            continue;
        }
        int32_t swiperIndex = FindSwiperIndexForTabItem(frameNode);
        if (swiperIndex < 0 || animatedTabIndices.count(swiperIndex) > 0) {
            continue;
        }
        auto oldIt = oldTabOffsets.find(swiperIndex);
        if (oldIt == oldTabOffsets.end()) {
            continue;
        }
        auto geometry = frameNode->GetGeometryNode();
        if (!geometry) {
            continue;
        }
        float newY = geometry->GetMarginFrameOffset().GetY();
        float oldY = oldIt->second;
        float delta = oldY - newY;
        if (isCollapse) {
            // Collapse: tabs are VISIBLE, so layout didn't change (oldY == newY, delta ≈ 0).
            // Pushed items need to move up by collapsePushDistance. Only animate items
            // that are below the collapsing section (Y > first collapsing tab's Y).
            if (NearZero(collapsePushDistance) ||
                !IsNodeBelowAnimatedSection(newY, animatedTabIndices)) {
                continue;
            }
            TabAnimInfo info;
            info.node = frameNode;
            info.deltaY = 0.0f; // start at current position
            info.targetDeltaY = -collapsePushDistance; // move up
            info.fade = false;
            animInfos.push_back(std::move(info));
        } else {
            if (NearZero(delta)) {
                continue;
            }
            TabAnimInfo info;
            info.node = frameNode;
            info.deltaY = delta;
            info.targetDeltaY = 0.0f;
            info.fade = false;
            animInfos.push_back(std::move(info));
        }
    }

    // Animate section headers that were pushed (moved) by the expand/collapse.
    // The triggered section's own header stays in place — only headers below it move.
    for (const auto& child : columnNode->GetChildren()) {
        if (!child || child->GetTag() != TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            continue;
        }
        auto headerFrame = AceType::DynamicCast<FrameNode>(child);
        if (!headerFrame) {
            continue;
        }
        auto title = GetSectionHeaderTitle(headerFrame);
        if (title.empty()) {
            continue;
        }
        auto oldIt = oldHeaderOffsets.find(title);
        if (oldIt == oldHeaderOffsets.end()) {
            continue;
        }
        auto geometry = headerFrame->GetGeometryNode();
        if (!geometry) {
            continue;
        }
        float newY = geometry->GetMarginFrameOffset().GetY();
        float oldY = oldIt->second;
        float delta = oldY - newY;
        if (isCollapse) {
            // Collapse: layout didn't change (tabs are VISIBLE), so delta ≈ 0.
            // Headers below the collapsing section need to move up by collapsePushDistance.
            // Skip the triggered section's own header (it stays in place).
            if (title == triggeredSection) {
                continue;
            }
            if (NearZero(collapsePushDistance) ||
                !IsNodeBelowAnimatedSection(newY, animatedTabIndices)) {
                continue;
            }
            TabAnimInfo info;
            info.node = headerFrame;
            info.deltaY = 0.0f;
            info.targetDeltaY = -collapsePushDistance;
            info.fade = false;
            animInfos.push_back(std::move(info));
        } else {
            if (NearZero(delta)) {
                continue;
            }
            TabAnimInfo info;
            info.node = headerFrame;
            info.deltaY = delta;
            info.targetDeltaY = 0.0f;
            info.fade = false;
            animInfos.push_back(std::move(info));
        }
    }

    // Animate the footer container (sibling of columnNode inside contentContainer).
    // The footer sits below all tabs, so it is always "pushed" when tabs collapse/expand.
    // Collapse: footer moves up by collapsePushDistance (tabs kept VISIBLE, so layout
    //           hasn't changed yet; footer is at its old position).
    // Expand:   footer moves from old position (delta) to new position (0).
    if (!NearZero(collapsePushDistance) || !isCollapse) {
        auto contentContainer = AceType::DynamicCast<FrameNode>(columnNode->GetParent());
        if (contentContainer) {
            for (const auto& sibling : contentContainer->GetChildren()) {
                if (!sibling || sibling == columnNode) {
                    continue;
                }
                auto footerFrame = AceType::DynamicCast<FrameNode>(sibling);
                if (!footerFrame) {
                    continue;
                }
                TabAnimInfo info;
                info.node = footerFrame;
                if (isCollapse) {
                    info.deltaY = 0.0f;
                    info.targetDeltaY = -collapsePushDistance;
                } else {
                    // Expand: tabs are now VISIBLE, layout has updated, footer is at its
                    // new (lower) position. The old position was higher by expandDistance.
                    // So start with a negative translate (up) to visually place footer at
                    // its old position, then animate to 0 (new position).
                    float expandDistance = 0.0f;
                    for (int32_t tabIndex : animatedTabIndices) {
                        auto tabItemNode = FindTabItemNodeBySwiperIndex(tabIndex);
                        if (tabItemNode && tabItemNode->GetGeometryNode()) {
                            expandDistance += tabItemNode->GetGeometryNode()->GetMarginFrameSize().Height();
                        }
                    }
                    if (NearZero(expandDistance)) {
                        continue;
                    }
                    info.deltaY = -expandDistance; // start at old position (up)
                    info.targetDeltaY = 0.0f;      // animate to new position
                }
                info.fade = false;
                animInfos.push_back(std::move(info));
                break; // Only one footer sibling
            }
        }
    }

    if (animInfos.empty()) {
        return;
    }

    // Set initial transform/opacity (before animation start).
    for (const auto& info : animInfos) {
        // Disable hit test on fading tabs during animation to prevent misclicks
        // (e.g. user tapping a collapsing tab while it slides toward the header).
        if (info.fade) {
            info.node->SetHitTestMode(HitTestMode::HTMNONE);
        }
        auto renderContext = info.node->GetRenderContext();
        if (!renderContext) {
            continue;
        }
        renderContext->UpdateTransformTranslate(TranslateOptions(0.0f, info.deltaY, 0.0f));
        if (info.fade) {
            renderContext->UpdateOpacity(info.startOpacity);
        }
    }

    // Animate to final state (translate to targetDeltaY, target opacity).
    auto pipeline = columnNode->GetContextRefPtr();
    // Copy animInfos for the finish callback (the animate lambda moves the original).
    auto animInfosForFinish = animInfos;
    AnimationUtils::Animate(option, [animInfos = std::move(animInfos)]() {
        for (const auto& info : animInfos) {
            auto renderContext = info.node->GetRenderContext();
            if (!renderContext) {
                continue;
            }
            renderContext->UpdateTransformTranslate(TranslateOptions(0.0f, info.targetDeltaY, 0.0f));
            if (info.fade) {
                renderContext->UpdateOpacity(info.endOpacity);
            }
        }
    },
        // Finish callback: set collapsed tabs to GONE (triggers re-layout) and schedule
        // transform reset after the re-layout completes to avoid visual jumps.
        [animInfosForFinish = std::move(animInfosForFinish),
            weakPattern = AceType::WeakClaim(this)]() {
            bool contentShrunk = false;
            for (const auto& info : animInfosForFinish) {
                if (info.needHideAfterAnim) {
                    auto prop = info.node->GetLayoutProperty();
                    if (prop) {
                        prop->UpdateVisibility(VisibleType::GONE);
                    }
                    info.node->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
                    contentShrunk = true;
                }
            }
            // Hiding items shrinks the list content: refresh the scroll-driven
            // masks after the re-layout (see NotifySideBarScrollEffectRefresh).
            auto hidePattern = weakPattern.Upgrade();
            if (hidePattern && contentShrunk) {
                hidePattern->NotifySideBarScrollEffectRefresh();
            }
            // Reset transforms after the re-layout so pushed items don't jump.
            auto pipeline = PipelineContext::GetCurrentContext();
            if (pipeline) {
                pipeline->AddAfterLayoutTask(
                    [animInfosForFinish, weakPattern]() {
                        for (const auto& info : animInfosForFinish) {
                            // Restore hit test mode after animation completes.
                            info.node->SetHitTestMode(HitTestMode::HTMDEFAULT);
                            auto renderContext = info.node->GetRenderContext();
                            if (renderContext) {
                                renderContext->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
                            }
                        }
                        auto pattern = weakPattern.Upgrade();
                        if (pattern) {
                            pattern->sectionAnimationRunning_ = false;
                            pattern->pendingAnimationSection_.clear();
                        }
                    });
            }
        },
        nullptr, pipeline);
}

void TabsSideBarTabListPattern::NotifySideBarScrollEffectRefresh()
{
    // The tab list's parent is the sidebar host node.
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto sideBarNode = AceType::DynamicCast<FrameNode>(host->GetParent());
    CHECK_NULL_VOID(sideBarNode);
    auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_VOID(sideBarPattern);
    sideBarPattern->RefreshScrollEffect();
}

void NotifyTabsSideBarTabListScrollEffect(const RefPtr<FrameNode>& hostNode)
{
    // Declared on the tab list layout algorithm header (see
    // tabs_side_bar_tab_list_layout_algorithm.h): the layout algorithm must
    // not include this pattern header directly (HDF include-closure gate), so
    // it dispatches through this free function.
    CHECK_NULL_VOID(hostNode);
    auto tabListPattern = hostNode->GetPattern<TabsSideBarTabListPattern>();
    CHECK_NULL_VOID(tabListPattern);
    tabListPattern->NotifySideBarScrollEffectRefresh();
}

void TabsSideBarTabListPattern::RefreshSidebarTabVisibilityAndLayout()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto tabsProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsProperty);
    auto barLayoutStyle = tabsProperty->GetBarLayoutStyleValue(TabBarLayoutStyle::BOTTOM);
    if (barLayoutStyle == TabBarLayoutStyle::BOTTOM || barLayoutStyle == TabBarLayoutStyle::TOP) {
        return;
    }
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    if (swiperNode->TotalChildCount() == 0) {
        return;
    }
    // Level 3: customization active → unified path handles visibility + order + sections
    if (tabViewCustomization_.has_value()) {
        ApplyTabViewCustomization(tabViewCustomization_);
        return;
    }
    // Level 1/2: no customization → check if any section is configured
    bool hasAnySection = false;
    for (int32_t i = 0; i < swiperNode->TotalChildCount(); ++i) {
        auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(i));
        CHECK_NULL_CONTINUE(tabContentNode);
        auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
        CHECK_NULL_CONTINUE(tabContentPattern);
        if (tabContentPattern->GetSidebarSection().has_value() &&
            !tabContentPattern->GetSidebarSection().value().title.empty()) {
            hasAnySection = true;
            break;
        }
    }
    if (hasAnySection) {
        // Level 2: rebuild section groups + per-tab visibility
        RebuildSections();
        return;
    }
    // Level 1: no sections. If section headers still linger from a previous
    // configuration (e.g. the last sectioned TabContent switched to undefined),
    // rebuild a flat layout to remove them; otherwise only update visibility.
    if (HasSectionHeaders()) {
        std::vector<int32_t> unsectionedIndices;
        for (int32_t i = 0; i < swiperNode->TotalChildCount(); ++i) {
            unsectionedIndices.push_back(i);
        }
        ApplySectionLayout({}, unsectionedIndices);
        return;
    }
    UpdateDirectVisibility(swiperNode);
}

void TabsSideBarTabListPattern::UpdateDirectVisibility(const RefPtr<FrameNode>& swiperNode)
{
    CHECK_NULL_VOID(swiperNode);
    auto tabContentNum = swiperNode->TotalChildCount();
    for (int32_t tabIndex = 0; tabIndex < tabContentNum; ++tabIndex) {
        auto itemNode = FindTabItemNodeBySwiperIndex(tabIndex);
        CHECK_NULL_CONTINUE(itemNode);
        auto property = itemNode->GetLayoutProperty();
        CHECK_NULL_CONTINUE(property);
        if (IsHiddenByDefaultVisibility(tabIndex)) {
            property->UpdateVisibility(VisibleType::GONE);
            continue;
        }
        bool isVisible = !IsHiddenBySearchFilter(tabIndex);
        property->UpdateVisibility(isVisible ? VisibleType::VISIBLE : VisibleType::GONE);
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    host->MarkNeedSyncRenderTree();
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsSideBarTabListPattern::RebuildSections()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto tabsProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsProperty);
    // Only apply sections in sidebar mode
    auto barLayoutStyle = tabsProperty->GetBarLayoutStyleValue(TabBarLayoutStyle::BOTTOM);
    if (barLayoutStyle != TabBarLayoutStyle::SIDEBAR && barLayoutStyle != TabBarLayoutStyle::SIDEBAR_ADAPTABLE) {
        return;
    }
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    if (swiperNode->TotalChildCount() == 0) {
        return;
    }
    // If tabViewCustomization is active, delegate to the merged sort path
    // so collapse/expand toggles respect the customized order and sections.
    if (tabViewCustomization_.has_value()) {
        ApplyTabViewCustomization(tabViewCustomization_);
        return;
    }
    // Check if any tab has a sidebar section configured
    bool hasAnySection = false;
    for (int32_t i = 0; i < swiperNode->TotalChildCount(); ++i) {
        auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(i));
        CHECK_NULL_CONTINUE(tabContentNode);
        auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
        CHECK_NULL_CONTINUE(tabContentPattern);
        if (tabContentPattern->GetSidebarSection().has_value() &&
            !tabContentPattern->GetSidebarSection().value().title.empty()) {
            hasAnySection = true;
            break;
        }
    }
    if (!hasAnySection) {
        // No tab declares a section anymore. If headers linger from a previous
        // configuration (e.g. the last sectioned TabContent switched to undefined),
        // rebuild a flat layout to drop them; otherwise there is nothing to do.
        if (HasSectionHeaders()) {
            std::vector<int32_t> unsectionedIndices;
            for (int32_t i = 0; i < swiperNode->TotalChildCount(); ++i) {
                unsectionedIndices.push_back(i);
            }
            ApplySectionLayout({}, unsectionedIndices);
        }
        return;
    }
    std::vector<SectionInfo> sections;
    std::vector<int32_t> unsectionedIndices;
    // When search is active, treat all tabs as unsectioned (flat list, no headers,
    // no collapse state) so the filtered view behaves like no sections were set.
    if (!activeSearchText_.empty()) {
        auto swiperNodeForSearch = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
        CHECK_NULL_VOID(swiperNodeForSearch);
        for (int32_t i = 0; i < swiperNodeForSearch->TotalChildCount(); ++i) {
            unsectionedIndices.push_back(i);
        }
    } else {
        BuildSectionGroups(sections, unsectionedIndices);
        SortSections(sections);
    }
    ApplySectionLayout(sections, unsectionedIndices);
}

// Merged sort implementation
std::vector<int32_t> TabsSideBarTabListPattern::BuildSortedOrder(
    int32_t tabCount, const std::optional<TabViewCustomization>& customization) const
{
    // No customization → no orderMap, original swiper order is the result
    if (!customization.has_value()) {
        std::vector<int32_t> sortedOrder;
        sortedOrder.reserve(static_cast<size_t>(tabCount));
        for (int32_t i = 0; i < tabCount; ++i) {
            sortedOrder.push_back(i);
        }
        return sortedOrder;
    }

    // Parse orderMap with normalization rules, then sort
    //  - key and value truncated to integer (already int32_t from C++ map)
    //  - key < 0 or value < 0: ignore that entry
    //  - duplicate keys: last one wins (std::map insertion handles this)
    //  - configured (has priority) sorted first ascending by value
    //  - unconfigured follow in original order
    //  - ties (same priority or both unconfigured) keep original swiper order

    // Build a normalized priority map: swiperIndex -> priority
    std::map<int32_t, int32_t> priorityMap;
    for (const auto& [key, rawVal] : customization.value().orderMap) {
        if (key < 0 || rawVal < 0) {
            continue;
        }
        // Truncation already done (int32_t), just store (last wins via map assignment)
        priorityMap[key] = rawVal;
    }

    // Build list of (index, hasPriority, priority) for stable sort
    struct OrderEntry {
        int32_t index = 0;
        bool hasPriority = false;
        int32_t priority = 0;
    };
    std::vector<OrderEntry> entries;
    entries.reserve(static_cast<size_t>(tabCount));
    for (int32_t i = 0; i < tabCount; ++i) {
        OrderEntry entry;
        entry.index = i;
        auto it = priorityMap.find(i);
        if (it != priorityMap.end()) {
            entry.hasPriority = true;
            entry.priority = it->second;
        }
        entries.push_back(entry);
    }

    // Stable sort: configured first (ascending priority), unconfigured after,
    // ties broken by index (stable_sort preserves relative order for equal elements)
    std::stable_sort(entries.begin(), entries.end(),
        [](const OrderEntry& a, const OrderEntry& b) {
            if (a.hasPriority && b.hasPriority) {
                if (a.priority != b.priority) {
                    return a.priority < b.priority;
                }
                return a.index < b.index;
            }
            if (a.hasPriority && !b.hasPriority) {
                return true;
            }
            if (!a.hasPriority && b.hasPriority) {
                return false;
            }
            // Both unconfigured: preserve original order
            return a.index < b.index;
        });

    std::vector<int32_t> sortedOrder;
    sortedOrder.reserve(entries.size());
    for (const auto& e : entries) {
        sortedOrder.push_back(e.index);
    }
    return sortedOrder;
}

bool TabsSideBarTabListPattern::IsTabVisibleWithCustomization(
    int32_t tabIndex, const std::optional<TabViewCustomization>& customization) const
{
    // visibilityMap override takes precedence
    if (customization.has_value()) {
        const auto& visMap = customization.value().visibilityMap;
        auto it = visMap.find(tabIndex);
        if (it != visMap.end()) {
            if (it->second == TabVisibility::HIDDEN) {
                return false;
            }
            // VISIBLE — but still check search filter
            return !IsHiddenBySearchFilter(tabIndex);
        }
    }
    // Fall back to original defaultVisibility + search filter
    if (IsHiddenByDefaultVisibility(tabIndex)) {
        return false;
    }
    return !IsHiddenBySearchFilter(tabIndex);
}

std::map<int32_t, bool> TabsSideBarTabListPattern::ComputeVisibilityMap(
    int32_t tabCount, const std::optional<TabViewCustomization>& customization) const
{
    // Precompute visibility for all tabs. Sort/group logic does NOT use this.
    std::map<int32_t, bool> visibility;
    for (int32_t i = 0; i < tabCount; ++i) {
        visibility[i] = IsTabVisibleWithCustomization(i, customization);
    }
    return visibility;
}

std::optional<std::string> TabsSideBarTabListPattern::GetEffectiveSectionTitle(
    int32_t tabIndex, const std::optional<TabViewCustomization>& customization) const
{
    // sectionMap override takes precedence
    if (customization.has_value()) {
        const auto& secMap = customization.value().sectionMap;
        auto it = secMap.find(tabIndex);
        if (it != secMap.end()) {
            // Empty title => unsectioned (not in any group)
            if (it->second.title.empty()) {
                return std::nullopt;
            }
            return it->second.title;
        }
    }
    // Fall back to original TabContent sidebarSection
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, std::nullopt);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, std::nullopt);
    auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(tabIndex));
    CHECK_NULL_RETURN(tabContentNode, std::nullopt);
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    CHECK_NULL_RETURN(tabContentPattern, std::nullopt);
    const auto& section = tabContentPattern->GetSidebarSection();
    if (!section.has_value() || section.value().title.empty()) {
        return std::nullopt;
    }
    return section.value().title;
}

std::optional<int32_t> TabsSideBarTabListPattern::GetEffectiveSectionOrder(
    int32_t tabIndex, const std::optional<TabViewCustomization>& customization) const
{
    // sectionMap override takes precedence.
    // When sectionMap configures an empty title for this index, the tab is explicitly
    // unsectioned — its order is irrelevant and must not be returned as a section order.
    if (customization.has_value()) {
        const auto& secMap = customization.value().sectionMap;
        auto it = secMap.find(tabIndex);
        if (it != secMap.end()) {
            if (it->second.title.empty()) {
                return std::nullopt;
            }
            return it->second.order;
        }
    }
    // Fall back to original TabContent sidebarSection order
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, std::nullopt);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, std::nullopt);
    auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(tabIndex));
    CHECK_NULL_RETURN(tabContentNode, std::nullopt);
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    CHECK_NULL_RETURN(tabContentPattern, std::nullopt);
    const auto& section = tabContentPattern->GetSidebarSection();
    if (!section.has_value() || section.value().title.empty()) {
        return std::nullopt;
    }
    return section.value().order;
}

SidebarSectionTitleStyle TabsSideBarTabListPattern::GetEffectiveSectionTitleStyle(
    int32_t tabIndex, const std::optional<TabViewCustomization>& customization) const
{
    // sectionMap override takes precedence.
    if (customization.has_value()) {
        const auto& secMap = customization.value().sectionMap;
        auto it = secMap.find(tabIndex);
        if (it != secMap.end()) {
            return it->second.titleStyle;
        }
    }
    // Fall back to original TabContent sidebarSection titleStyle
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, SidebarSectionTitleStyle::STANDARD);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, SidebarSectionTitleStyle::STANDARD);
    auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(tabIndex));
    CHECK_NULL_RETURN(tabContentNode, SidebarSectionTitleStyle::STANDARD);
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    CHECK_NULL_RETURN(tabContentPattern, SidebarSectionTitleStyle::STANDARD);
    const auto& section = tabContentPattern->GetSidebarSection();
    if (section.has_value()) {
        return section.value().titleStyle;
    }
    return SidebarSectionTitleStyle::STANDARD;
}

std::vector<int32_t> TabsSideBarTabListPattern::GroupAndSortSections(
    const std::vector<int32_t>& sortedOrder, const std::optional<TabViewCustomization>& customization,
    bool& hasSection) const
{
    hasSection = false;
    // Build a position map: swiperIndex -> position in sortedOrder (for stable ordering)
    std::map<int32_t, int32_t> sortedPos;
    for (int32_t i = 0; i < static_cast<int32_t>(sortedOrder.size()); ++i) {
        sortedPos[sortedOrder[i]] = i;
    }

    // Step 3: Group by effective section title
    // unsectionedIndices: tabs with no section (in sortedOrder order)
    // sectionGroups: map<title, {order, tabIndices}> (tabIndices in sortedOrder order)
    std::vector<int32_t> unsectioned;
    struct GroupInfo {
        std::string title;
        std::optional<int32_t> order;
        std::vector<int32_t> tabIndices; // in sortedOrder order
        int32_t firstSortedPos = INT32_MAX; // position in sortedOrder of first tab
    };
    std::map<std::string, GroupInfo> groupMap;
    std::vector<std::string> groupOrder; // preserve first-seen order for stable iteration

    for (int32_t swiperIdx : sortedOrder) {
        auto titleOpt = GetEffectiveSectionTitle(swiperIdx, customization);
        if (!titleOpt.has_value()) {
            unsectioned.push_back(swiperIdx);
            continue;
        }
        const std::string& title = titleOpt.value();
        hasSection = true;
        auto it = groupMap.find(title);
        if (it == groupMap.end()) {
            GroupInfo info;
            info.title = title;
            // Section order comes from the first tab that defines it
            info.order = GetEffectiveSectionOrder(swiperIdx, customization);
            info.tabIndices.push_back(swiperIdx);
            info.firstSortedPos = sortedPos[swiperIdx];
            groupMap[title] = std::move(info);
            groupOrder.push_back(title);
        } else {
            it->second.tabIndices.push_back(swiperIdx);
            // firstSortedPos already set from first tab
        }
    }

    // unsectioned is already in sortedOrder order (we iterated sortedOrder)
    // tabIndices within each group are also in sortedOrder order

    // Step 4: unsectioned first (already in sortedOrder order), sectioned after
    // Step 5: Inter-section sort
    //   - sections with order come first (ascending by order)
    //   - sections without order follow
    //   - ties (same order or both no order) broken by first tab's sortedOrder position
    std::vector<GroupInfo> groups;
    groups.reserve(groupOrder.size());
    for (const auto& title : groupOrder) {
        groups.push_back(groupMap[title]);
    }
    std::stable_sort(groups.begin(), groups.end(),
        [](const GroupInfo& a, const GroupInfo& b) {
            if (a.order.has_value() && b.order.has_value()) {
                if (a.order.value() != b.order.value()) {
                    return a.order.value() < b.order.value();
                }
                return a.firstSortedPos < b.firstSortedPos;
            }
            if (a.order.has_value() && !b.order.has_value()) {
                return true;
            }
            if (!a.order.has_value() && b.order.has_value()) {
                return false;
            }
            return a.firstSortedPos < b.firstSortedPos;
        });

    // Build final ordered list
    std::vector<int32_t> result;
    result.reserve(sortedOrder.size());
    // Unsectioned first
    for (int32_t idx : unsectioned) {
        result.push_back(idx);
    }
    // Then each section group
    for (const auto& group : groups) {
        for (int32_t idx : group.tabIndices) {
            result.push_back(idx);
        }
    }
    return result;
}

std::map<int32_t, RefPtr<UINode>> TabsSideBarTabListPattern::BuildTabItemNodeMap(
    const RefPtr<FrameNode>& swiperNode, int32_t tabCount) const
{
    std::map<int32_t, RefPtr<UINode>> tabItemNodes;
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_RETURN(columnNode, tabItemNodes);
    for (const auto& child : columnNode->GetChildren()) {
        if (!child || child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            continue;
        }
        auto frameNode = AceType::DynamicCast<FrameNode>(child);
        if (!frameNode) {
            continue;
        }
        for (int32_t i = 0; i < tabCount; ++i) {
            auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode->GetChildByIndex(i));
            if (tabContentNode && tabContentNode->GetSideBarTabBarItemId() == frameNode->GetId()) {
                tabItemNodes[i] = child;
                break;
            }
        }
    }
    return tabItemNodes;
}

void TabsSideBarTabListPattern::RemoveSectionHeaders(const RefPtr<UINode>& columnNode) const
{
    CHECK_NULL_VOID(columnNode);
    auto children = columnNode->GetChildren();
    for (const auto& child : children) {
        if (child && (child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG ||
                      child->GetTag() == TABS_SIDE_BAR_SECTION_DIVIDER_TAG)) {
            columnNode->RemoveChild(child);
        }
    }
}

void TabsSideBarTabListPattern::MoveOrMountTabItem(const RefPtr<UINode>& columnNode,
    const RefPtr<UINode>& node, int32_t slot, int32_t tabIndex, bool visible)
{
    CHECK_NULL_VOID(columnNode);
    CHECK_NULL_VOID(node);
    if (node->GetParent() == columnNode) {
        node->MovePosition(slot);
    } else {
        node->MountToParent(columnNode, slot);
    }
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    if (frameNode) {
        auto prop = frameNode->GetLayoutProperty();
        if (prop) {
            prop->UpdateVisibility(visible ? VisibleType::VISIBLE : VisibleType::GONE);
        }
    }
}

void TabsSideBarTabListPattern::ReorderWithoutSections(const RefPtr<UINode>& columnNode,
    const std::vector<int32_t>& finalOrder,
    const std::map<int32_t, RefPtr<UINode>>& tabItemNodes,
    const std::map<int32_t, bool>& visibilityMap)
{
    CHECK_NULL_VOID(columnNode);
    RemoveSectionHeaders(columnNode);
    for (int32_t slot = 0; slot < static_cast<int32_t>(finalOrder.size()); ++slot) {
        int32_t idx = finalOrder[slot];
        auto it = tabItemNodes.find(idx);
        if (it == tabItemNodes.end()) {
            continue;
        }
        bool visible = true;
        auto visIt = visibilityMap.find(idx);
        if (visIt != visibilityMap.end()) {
            visible = visIt->second;
        }
        MoveOrMountTabItem(columnNode, it->second, slot, idx, visible);
        // Clear residual transform/opacity from previous collapse/expand animations.
        // Without this, tabs that were translated/faded during a collapse animation
        // would retain those visual offsets in the new layout, causing blank gaps.
        ClearResidualTransform(it->second);
    }
    columnNode->MarkNeedSyncRenderTree();
    columnNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);

    // MovePosition on tab items (slot 0,1,2,...) pushes the header-tablist
    // divider toward the end; re-attach it at index 0 with current layout state.
    auto tabsNodeForDivider = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    if (tabsNodeForDivider) {
        auto tabsPatternForDivider = tabsNodeForDivider->GetPattern<TabsPattern>();
        if (tabsPatternForDivider) {
            auto sideBarNodeForDivider = tabsPatternForDivider->GetSideBarNode();
            if (sideBarNodeForDivider) {
                auto sideBarPatternForDivider = sideBarNodeForDivider->GetPattern<TabsSideBarPattern>();
                if (sideBarPatternForDivider) {
                    sideBarPatternForDivider->ReattachHeaderTabListDivider(ResolveCollapsedLayoutMode());
                }
            }
        }
    }
}

int32_t TabsSideBarTabListPattern::InsertSectionHeader(
    const RefPtr<UINode>& columnNode, const std::string& title, int32_t slot,
    SidebarSectionTitleStyle titleStyle)
{
    CHECK_NULL_RETURN(columnNode, slot);
    bool collapsedLayout = ResolveCollapsedLayoutMode();
    auto headerNode = CreateOrUpdateSectionHeader(title, ElementRegister::GetInstance()->MakeUniqueId(), titleStyle);
    CHECK_NULL_RETURN(headerNode, slot);
    if (collapsedLayout) {
        auto headerProp = headerNode->GetLayoutProperty();
        if (headerProp) {
            headerProp->UpdateVisibility(VisibleType::GONE);
        }
    }
    headerNode->MountToParent(columnNode, slot);
    auto gestureHub = headerNode->GetOrCreateGestureEventHub();
    CHECK_NULL_RETURN(gestureHub, slot + 1);
    auto clickEvent = [weakPattern = WeakClaim(this), sectionTitle = title](const GestureEvent& info) {
        auto pattern = weakPattern.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->HandleSectionHeaderClick(sectionTitle);
    };
    gestureHub->AddClickEvent(AceType::MakeRefPtr<ClickEvent>(std::move(clickEvent)));
    return slot + 1;
}

bool TabsSideBarTabListPattern::ComputeEffectiveVisibility(
    int32_t tabIndex, bool baseVisible, const std::string& currentSection, bool inSection) const
{
    if (!inSection) {
        return baseVisible;
    }
    auto collapsedIt = sectionCollapsedState_.find(currentSection);
    bool collapsed = (collapsedIt != sectionCollapsedState_.end()) ? collapsedIt->second : false;
    return collapsed ? false : baseVisible;
}

void TabsSideBarTabListPattern::CaptureOldOffsetsForAnimation(const RefPtr<UINode>& columnNode,
    std::map<int32_t, float>& oldTabOffsets,
    std::map<std::string, float>& oldHeaderOffsets) const
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    for (const auto& child : columnNode->GetChildren()) {
        auto frameNode = AceType::DynamicCast<FrameNode>(child);
        CHECK_NULL_CONTINUE(frameNode);
        auto geometry = frameNode->GetGeometryNode();
        CHECK_NULL_CONTINUE(geometry);
        float offsetY = geometry->GetMarginFrameOffset().GetY();
        if (child->GetTag() == TABS_SIDE_BAR_SECTION_HEADER_TAG) {
            auto textChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
            CHECK_NULL_CONTINUE(textChild);
            auto textProp = textChild->GetLayoutProperty<TextLayoutProperty>();
            if (textProp && textProp->HasContent()) {
                auto hdrTitle = UtfUtils::Str16ToStr8(textProp->GetContentValue(u""));
                oldHeaderOffsets[hdrTitle] = offsetY;
            }
            continue;
        }
        for (int32_t i = 0; i < swiperNode->TotalChildCount(); ++i) {
            auto tabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode->GetChildByIndex(i));
            CHECK_NULL_CONTINUE(tabContentNode);
            if (tabContentNode->GetSideBarTabBarItemId() == frameNode->GetId()) {
                oldTabOffsets[i] = offsetY;
                break;
            }
        }
    }
}

std::set<std::string> TabsSideBarTabListPattern::ComputeSectionsWithVisibleTab(
    const std::vector<int32_t>& finalOrder,
    const std::map<int32_t, bool>& visibilityMap,
    const std::optional<TabViewCustomization>& customization) const
{
    std::set<std::string> result;
    for (int32_t idx : finalOrder) {
        auto titleOpt = GetEffectiveSectionTitle(idx, customization);
        if (!titleOpt.has_value()) {
            continue;
        }
        bool baseVisible = true;
        auto visIt = visibilityMap.find(idx);
        if (visIt != visibilityMap.end()) {
            baseVisible = visIt->second;
        }
        // A collapsed section still counts — the tabs exist, just hidden by collapse.
        // Only tabs hidden by visibility rules (defaultVisibility/visibilityMap/search)
        // make the section empty.
        if (baseVisible) {
            result.insert(titleOpt.value());
        }
    }
    return result;
}

void TabsSideBarTabListPattern::ClearResidualTransform(const RefPtr<UINode>& node)
{
    auto frameNode = AceType::DynamicCast<FrameNode>(node);
    CHECK_NULL_VOID(frameNode);
    auto renderContext = frameNode->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    renderContext->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
    renderContext->UpdateOpacity(1.0f);
}

void TabsSideBarTabListPattern::ScheduleSectionAnimation(const std::vector<int32_t>& finalOrder,
    const std::optional<TabViewCustomization>& customization,
    std::map<int32_t, float>& oldTabOffsets,
    std::map<std::string, float>& oldHeaderOffsets)
{
    std::string triggeredSection = pendingAnimationSection_;
    bool isCollapse = pendingAnimationIsCollapse_;
    pendingAnimationSection_.clear();
    // Collect the tab indices belonging to the triggered section for animation.
    std::set<int32_t> animatedTabIndices;
    for (int32_t idx : finalOrder) {
        auto titleOpt = GetEffectiveSectionTitle(idx, customization);
        if (titleOpt.has_value() && titleOpt.value() == triggeredSection) {
            animatedTabIndices.insert(idx);
        }
    }
    auto pipeline = PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    pipeline->AddAfterLayoutTask(
        [weak = WeakClaim(this), oldTabOffsets = std::move(oldTabOffsets),
         animatedTabIndices = std::move(animatedTabIndices),
         triggeredSection = std::move(triggeredSection), isCollapse,
         oldHeaderOffsets = std::move(oldHeaderOffsets)]() {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->PlaySectionExpandCollapseAnimation(
                oldTabOffsets, animatedTabIndices, triggeredSection, isCollapse, oldHeaderOffsets);
        });
}

void TabsSideBarTabListPattern::ReorderWithSections(const RefPtr<UINode>& columnNode,
    const std::vector<int32_t>& finalOrder,
    const std::map<int32_t, RefPtr<UINode>>& tabItemNodes,
    const std::map<int32_t, bool>& visibilityMap,
    const std::optional<TabViewCustomization>& customization)
{
    CHECK_NULL_VOID(columnNode);
    bool hasPendingAnimation = !pendingAnimationSection_.empty();
    std::map<int32_t, float> oldTabOffsets;
    std::map<std::string, float> oldHeaderOffsets;
    if (hasPendingAnimation) {
        CaptureOldOffsetsForAnimation(columnNode, oldTabOffsets, oldHeaderOffsets);
    }

    RemoveSectionHeaders(columnNode);

    auto sectionsWithVisibleTab = ComputeSectionsWithVisibleTab(finalOrder, visibilityMap, customization);

    int32_t insertSlot = 0;
    std::string currentSection;
    bool inSection = false;
    bool collapsedLayout = ResolveCollapsedLayoutMode();
    // In collapsed layout, a section divider goes before a section's first
    // visible tab, not the header. Skip when no visible content (unsectioned
    // tab or a section with non-collapsed visible tabs) precedes it, so the
    // first visible block has no top divider and a trailing collapsed section
    // (no visible tab follows) contributes no divider at all.
    bool hasVisibleContentAbove = false;
    // Whether the divider for the current section has already been inserted.
    bool dividerInsertedForCurrentSection = false;
    for (int32_t idx : finalOrder) {
        auto titleOpt = GetEffectiveSectionTitle(idx, customization);
        if (!titleOpt.has_value()) {
            inSection = false;
            currentSection.clear();
        } else if (!inSection || currentSection != titleOpt.value()) {
            currentSection = titleOpt.value();
            inSection = true;
            dividerInsertedForCurrentSection = false;
            if (sectionsWithVisibleTab.count(currentSection) > 0) {
                auto titleStyle = GetEffectiveSectionTitleStyle(idx, customization);
                insertSlot = InsertSectionHeader(columnNode, currentSection, insertSlot, titleStyle);
            }
        }
        auto it = tabItemNodes.find(idx);
        if (it == tabItemNodes.end()) {
            continue;
        }
        bool baseVisible = true;
        auto visIt = visibilityMap.find(idx);
        if (visIt != visibilityMap.end()) {
            baseVisible = visIt->second;
        }
        bool tabVisible = ComputeEffectiveVisibility(idx, baseVisible, currentSection, inSection);
        bool keepVisibleForCollapseAnim = hasPendingAnimation && pendingAnimationIsCollapse_ &&
            inSection && pendingAnimationSection_ == currentSection;
        if (keepVisibleForCollapseAnim && baseVisible) {
            tabVisible = true;
        }
        // Insert the section divider just before the first actually-visible
        // tab of the section. A section whose tabs are all collapsed (no
        // visible tab follows) never reaches this branch, so it contributes no
        // divider. The first visible block (no content above) also gets none.
        if (collapsedLayout && tabVisible && inSection && !dividerInsertedForCurrentSection) {
            if (hasVisibleContentAbove) {
                auto dividerNode = CreateSectionDivider();
                if (dividerNode) {
                    dividerNode->MountToParent(columnNode, insertSlot);
                    insertSlot++;
                }
            }
            dividerInsertedForCurrentSection = true;
        }
        MoveOrMountTabItem(columnNode, it->second, insertSlot, idx, tabVisible);
        if (!hasPendingAnimation) {
            ClearResidualTransform(it->second);
        }
        if (tabVisible) {
            hasVisibleContentAbove = true;
        }
        insertSlot++;
    }
    columnNode->MarkNeedSyncRenderTree();
    columnNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);

    // MovePosition on tab items (slot 0,1,2,...) pushes the header-tablist
    // divider toward the end; re-attach it at index 0 with current layout state.
    auto tabsNodeForDivider = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    if (tabsNodeForDivider) {
        auto tabsPatternForDivider = tabsNodeForDivider->GetPattern<TabsPattern>();
        if (tabsPatternForDivider) {
            auto sideBarNodeForDivider = tabsPatternForDivider->GetSideBarNode();
            if (sideBarNodeForDivider) {
                auto sideBarPatternForDivider = sideBarNodeForDivider->GetPattern<TabsSideBarPattern>();
                if (sideBarPatternForDivider) {
                    sideBarPatternForDivider->ReattachHeaderTabListDivider(ResolveCollapsedLayoutMode());
                }
            }
        }
    }

    if (hasPendingAnimation) {
        ScheduleSectionAnimation(finalOrder, customization, oldTabOffsets, oldHeaderOffsets);
    }
}

void TabsSideBarTabListPattern::ApplyTabViewCustomization(
    const std::optional<TabViewCustomization>& customization)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto tabsProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsProperty);
    // Only apply in sidebar mode
    auto barLayoutStyle = tabsProperty->GetBarLayoutStyleValue(TabBarLayoutStyle::BOTTOM);
    if (barLayoutStyle == TabBarLayoutStyle::BOTTOM || barLayoutStyle == TabBarLayoutStyle::TOP) {
        return;
    }
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    int32_t tabCount = swiperNode->TotalChildCount();
    if (tabCount == 0) {
        return;
    }

    // Cache customization for incremental rebuilds (e.g. section collapse toggle)
    tabViewCustomization_ = customization;

    // Compute visibility, sort order, and section grouping
    auto visibilityMap = ComputeVisibilityMap(tabCount, customization);

    // Search mode: when search keyword is non-empty, clear grouping and use original
    // swiper order. Visibility (tabBarVisibility + visibilityMap + search filter) is
    // still respected via visibilityMap computed above.
    bool hasAnySection = false;
    std::vector<int32_t> finalOrder;
    if (!activeSearchText_.empty()) {
        finalOrder.reserve(static_cast<size_t>(tabCount));
        for (int32_t i = 0; i < tabCount; ++i) {
            finalOrder.push_back(i);
        }
    } else {
        auto sortedOrder = BuildSortedOrder(tabCount, customization);
        finalOrder = GroupAndSortSections(sortedOrder, customization, hasAnySection);
    }

    // Build swiper-index -> tab item node map
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(columnNode);
    auto tabItemNodes = BuildTabItemNodeMap(swiperNode, tabCount);

    if (!hasAnySection) {
        ReorderWithoutSections(columnNode, finalOrder, tabItemNodes, visibilityMap);
        return;
    }
    ReorderWithSections(columnNode, finalOrder, tabItemNodes, visibilityMap, customization);
}

bool TabsSideBarTabListPattern::ResolveCollapsedLayoutMode() const
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_RETURN(tabsNode, isCollapsedLayout_);
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_RETURN(tabsPattern, isCollapsedLayout_);
    auto sideBarNode = tabsPattern->GetSideBarNode();
    CHECK_NULL_RETURN(sideBarNode, isCollapsedLayout_);
    auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_RETURN(sideBarPattern, isCollapsedLayout_);
    return sideBarPattern->IsCollapsedLayoutMode();
}

void TabsSideBarTabListPattern::UpdateTabItemLayoutMode(bool isCollapsedLayout)
{
    // Cache the collapsed-layout state for ApplySectionLayout (section header/divider handling).
    bool layoutModeChanged = (isCollapsedLayout_ != isCollapsedLayout);
    isCollapsedLayout_ = isCollapsedLayout;
    auto tabsNode = AceType::DynamicCast<TabsNode>(tabsNode_.Upgrade());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto columnNode = GetTabItemContainerNode();
    CHECK_NULL_VOID(columnNode);
    // Toggle section header/divider visibility without a full rebuild (a rebuild would clear layout-switch animation state).
    if (layoutModeChanged) {
        UpdateSectionHeadersForLayoutMode(isCollapsedLayout);
    }
    auto tabTheme = tabsNode->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    int32_t tabContentNum = swiperNode->TotalChildCount();
    if (tabContentNum <= 0) {
        return;
    }
    auto targetDirection = isCollapsedLayout ? FlexDirection::COLUMN : FlexDirection::ROW;
    // Collect items needing a switch; the spring transition is coordinated across all of them.
    std::vector<TabItemLayoutSwitchInfo> switchItems;
    for (int32_t i = 0; i < tabContentNum; ++i) {
        auto info = CollectTabItemSwitchInfo(swiperNode, i, targetDirection);
        if (info.has_value()) {
            switchItems.push_back(std::move(info.value()));
        }
    }
    if (switchItems.empty()) {
        return;
    }
    UpdateTabItemColumnContainer(columnNode, isCollapsedLayout);
    // Coordinated spring transition: capture old positions, apply new layout, animate on next pass.
    PlayTabItemLayoutSwitchAnimation(std::move(switchItems), isCollapsedLayout, tabTheme);
}

std::optional<TabsSideBarTabListPattern::TabItemLayoutSwitchInfo>
TabsSideBarTabListPattern::CollectTabItemSwitchInfo(
    const RefPtr<FrameNode>& swiperNode, int32_t index, FlexDirection targetDirection)
{
    auto tabContentNode = AceType::DynamicCast<FrameNode>(swiperNode->GetChildByIndex(index));
    CHECK_NULL_RETURN(tabContentNode, std::nullopt);
    auto tabContentPattern = tabContentNode->GetPattern<TabContentPattern>();
    CHECK_NULL_RETURN(tabContentPattern, std::nullopt);
    // SUBTABBATSTYLE (text-only) and custom content/builder items manage their own layout; skip them.
    if (tabContentPattern->GetTabBarStyle() == TabBarStyle::SUBTABBATSTYLE) {
        return std::nullopt;
    }
    const auto& tabBarParam = tabContentPattern->GetTabBarParam();
    if (tabBarParam.HasContent() || tabBarParam.HasBuilder()) {
        return std::nullopt;
    }
    bool hasIcon = tabBarParam.GetSymbol().has_value() || !tabBarParam.GetIcon().empty();
    bool hasText = !tabBarParam.GetText().empty();
    // All three types get narrow-layout properties; only ICON_AND_TEXT switches flexDirection + animates.
    TabItemType type;
    if (hasIcon && hasText) {
        type = TabItemType::ICON_AND_TEXT;
    } else if (hasText) {
        type = TabItemType::TEXT_ONLY;
    } else if (hasIcon) {
        type = TabItemType::ICON_ONLY;
    } else {
        return std::nullopt;
    }
    auto tabItemNode = FindTabItemNodeBySwiperIndex(index);
    CHECK_NULL_RETURN(tabItemNode, std::nullopt);
    if (tabItemNode->GetChildren().empty()) {
        return std::nullopt;
    }
    auto rowNode = AceType::DynamicCast<FrameNode>(tabItemNode->GetChildren().front());
    CHECK_NULL_RETURN(rowNode, std::nullopt);
    if (rowNode->GetTag() != V2::ROW_ETS_TAG) {
        return std::nullopt;
    }
    auto linearLayoutProperty = rowNode->GetLayoutProperty<LinearLayoutProperty>();
    if (!linearLayoutProperty) {
        return std::nullopt;
    }
    // Skip ICON_AND_TEXT already at target direction; TEXT_ONLY/ICON_ONLY are always collected (need narrow props).
    if (type == TabItemType::ICON_AND_TEXT &&
        linearLayoutProperty->GetFlexDirection().value_or(FlexDirection::ROW) == targetDirection) {
        return std::nullopt;
    }
    const auto& rowChildren = rowNode->GetChildren();
    if (rowChildren.empty()) {
        return std::nullopt;
    }
    // Resolve icon/text by tag, not position — child order isn't guaranteed [icon, text] after type transitions.
    RefPtr<FrameNode> iconNode;
    RefPtr<FrameNode> textNode;
    for (const auto& child : rowChildren) {
        auto fn = AceType::DynamicCast<FrameNode>(child);
        if (!fn) {
            continue;
        }
        const auto& tag = fn->GetTag();
        if (tag == V2::IMAGE_ETS_TAG || tag == V2::SYMBOL_ETS_TAG) {
            if (!iconNode) {
                iconNode = fn;
            }
        } else if (tag == V2::TEXT_ETS_TAG) {
            if (!textNode) {
                textNode = fn;
            }
        }
    }
    if (type == TabItemType::ICON_AND_TEXT) {
        if (!iconNode || !textNode) {
            return std::nullopt;
        }
    } else if (type == TabItemType::TEXT_ONLY) {
        if (!textNode) {
            return std::nullopt;
        }
    } else { // ICON_ONLY
        if (!iconNode) {
            return std::nullopt;
        }
    }
    return TabItemLayoutSwitchInfo{ tabItemNode, rowNode, iconNode, textNode, type };
}

void TabsSideBarTabListPattern::UpdateTabItemColumnContainer(
    const RefPtr<FrameNode>& columnNode, bool isCollapsedLayout)
{
    auto columnLayoutProperty = columnNode->GetLayoutProperty<LinearLayoutProperty>();
    if (!columnLayoutProperty) {
        return;
    }
    // COLUMN: 16vp space + cross-axis centered so 56vp tab items center in the narrow sidebar.
    columnLayoutProperty->UpdateSpace(
        isCollapsedLayout ? TAB_SIDEBAR_COLLAPSE_TAB_SPACING : Dimension(0.0_vp));
    columnLayoutProperty->UpdateCrossAxisAlign(
        isCollapsedLayout ? FlexAlign::CENTER : FlexAlign::FLEX_START);
    columnLayoutProperty->UpdatePadding(PaddingProperty());
    columnNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsSideBarTabListPattern::ApplyTabItemLayoutProperties(
    const RefPtr<FrameNode>& rowNode, const RefPtr<FrameNode>& iconNode,
    const RefPtr<FrameNode>& textNode, const RefPtr<FrameNode>& tabItemNode,
    bool isCollapsedLayout, const RefPtr<TabTheme>& tabTheme, TabItemType type)
{
    CHECK_NULL_VOID(rowNode);
    CHECK_NULL_VOID(tabItemNode);
    CHECK_NULL_VOID(tabTheme);
    ApplyRowNodeLayoutProperties(rowNode, isCollapsedLayout, type);
    ApplyTabItemNodeLayoutProperties(tabItemNode, isCollapsedLayout, tabTheme);
    if (iconNode) {
        ApplyIconNodeLayoutProperties(iconNode, isCollapsedLayout, type);
    }
    if (textNode) {
        ApplyTextNodeLayoutProperties(textNode, isCollapsedLayout, tabTheme, type);
    }
    rowNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    tabItemNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsSideBarTabListPattern::ApplyRowNodeLayoutProperties(
    const RefPtr<FrameNode>& rowNode, bool isCollapsedLayout, TabItemType type)
{
    auto rowLayoutProperty = rowNode->GetLayoutProperty<LinearLayoutProperty>();
    CHECK_NULL_VOID(rowLayoutProperty);
    // Only ICON_AND_TEXT switches flexDirection; TEXT_ONLY/ICON_ONLY stay ROW.
    if (type == TabItemType::ICON_AND_TEXT) {
        auto targetDirection = isCollapsedLayout ? FlexDirection::COLUMN : FlexDirection::ROW;
        rowLayoutProperty->UpdateFlexDirection(targetDirection);
        rowLayoutProperty->SetIsVertical(isCollapsedLayout);
    }
    if (isCollapsedLayout) {
        // Narrow mode: centered, fixed 56vp width so the tab item is a square.
        if (type == TabItemType::ICON_AND_TEXT) {
            rowLayoutProperty->UpdateSpace(TAB_SIDEBAR_COLLAPSE_ICON_TEXT_SPACE);
        } else {
            rowLayoutProperty->UpdateSpace(Dimension(0.0_vp));
        }
        rowLayoutProperty->UpdateMainAxisAlign(FlexAlign::CENTER);
        rowLayoutProperty->UpdateCrossAxisAlign(FlexAlign::CENTER);
        rowLayoutProperty->UpdateUserDefinedIdealSize(
            CalcSize(CalcLength(TAB_SIDEBAR_COLLAPSE_TAB_ITEM_SIZE), std::nullopt));
    } else {
        // Expanded ROW: start-aligned, full width.
        rowLayoutProperty->UpdateSpace(Dimension(0.0_vp));
        rowLayoutProperty->UpdateMainAxisAlign(FlexAlign::FLEX_START);
        rowLayoutProperty->UpdateCrossAxisAlign(FlexAlign::CENTER);
        rowLayoutProperty->UpdateUserDefinedIdealSize(
            CalcSize(CalcLength(1.0, DimensionUnit::PERCENT), std::nullopt));
    }
}

void TabsSideBarTabListPattern::ApplyTabItemNodeLayoutProperties(
    const RefPtr<FrameNode>& tabItemNode, bool isCollapsedLayout, const RefPtr<TabTheme>& tabTheme)
{
    auto itemProperty = tabItemNode->GetLayoutProperty();
    CHECK_NULL_VOID(itemProperty);
    auto itemHeight = tabTheme->GetSideBarListItemHeight();
    if (isCollapsedLayout) {
        // COLUMN: fixed 56vp × 56vp to prevent content from stretching.
        itemProperty->UpdateUserDefinedIdealSize(CalcSize(
            CalcLength(TAB_SIDEBAR_COLLAPSE_TAB_ITEM_SIZE),
            CalcLength(TAB_SIDEBAR_COLLAPSE_TAB_ITEM_SIZE)));
        itemProperty->UpdateCalcMinSize(CalcSize(std::nullopt, CalcLength(itemHeight)));
        itemProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, false);
    } else {
        // ROW: WRAP content with minHeight 56vp (original configuration).
        itemProperty->UpdateUserDefinedIdealSize(CalcSize(
            CalcLength(1.0, DimensionUnit::PERCENT), std::nullopt));
        itemProperty->UpdateCalcMinSize(CalcSize(std::nullopt, CalcLength(itemHeight)));
        itemProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, false);
    }
}

void TabsSideBarTabListPattern::ApplyIconNodeLayoutProperties(
    const RefPtr<FrameNode>& iconNode, bool isCollapsedLayout, TabItemType type)
{
    auto iconLayoutProperty = iconNode->GetLayoutProperty();
    CHECK_NULL_VOID(iconLayoutProperty);
    MarginProperty iconMargin;
    if (isCollapsedLayout) {
        // Narrow mode: no edge margin (row CENTER centers the icon).
        iconMargin.left = CalcLength(0.0_vp);
        iconMargin.right = CalcLength(0.0_vp);
    } else {
        // Expanded mode: edge margin on both sides.
        iconMargin.left = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
        iconMargin.right = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
    }
    iconLayoutProperty->UpdateMargin(iconMargin);
}

void TabsSideBarTabListPattern::ApplyTextNodeLayoutProperties(
    const RefPtr<FrameNode>& textNode, bool isCollapsedLayout, const RefPtr<TabTheme>& tabTheme,
    TabItemType type)
{
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    if (textLayoutProperty) {
        if (isCollapsedLayout) {
            // ICON_AND_TEXT: 10fp (caption_M). TEXT_ONLY: font unchanged (user spec). Both centered, 48vp max, weight 0.
            if (type == TabItemType::ICON_AND_TEXT) {
                textLayoutProperty->UpdateFontSize(TAB_SIDEBAR_COLLAPSE_TEXT_FONT_SIZE);
            }
            textLayoutProperty->UpdateLayoutWeight(0); // don't stretch in narrow mode
            textLayoutProperty->UpdateTextAlign(TextAlign::CENTER);
            // 48vp max width (tab 56vp - 2*4vp padding) so long labels ellipsis.
            textLayoutProperty->UpdateCalcMaxSize(
                CalcSize(CalcLength(TAB_SIDEBAR_COLLAPSE_TEXT_MAX_WIDTH), std::nullopt));
            textLayoutProperty->UpdateMaxLines(1);
            textLayoutProperty->UpdateTextOverflow(TextOverflow::ELLIPSIS);
        } else {
            textLayoutProperty->UpdateFontSize(tabTheme->GetSideBarTextFontSize());
            textLayoutProperty->UpdateLayoutWeight(1); // fill remaining Row width
            textLayoutProperty->UpdateTextAlign(TextAlign::START);
            // Clear narrow-mode max width. UpdateCalcMaxSize(nullopt) won't clear it (skips empty), so ResetCalcMaxSize is required.
            textLayoutProperty->ResetCalcMaxSize();
        }
    }
    auto textLayoutProp = textNode->GetLayoutProperty();
    if (!textLayoutProp) {
        return;
    }
    MarginProperty textMargin;
    if (isCollapsedLayout) {
        // Narrow mode: 4vp left/right padding, no vertical margin.
        textMargin.left = CalcLength(TAB_SIDEBAR_COLLAPSE_TEXT_INNER_PADDING);
        textMargin.right = CalcLength(TAB_SIDEBAR_COLLAPSE_TEXT_INNER_PADDING);
        textMargin.top = CalcLength(0.0_vp);
        textMargin.bottom = CalcLength(0.0_vp);
    } else {
        textMargin.left = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
        textMargin.right = CalcLength(SIDEBAR_TAB_ITEM_MARGIN);
        auto context = textNode->GetContextRefPtr();
        auto fontScale = context ? context->GetFontScaleFromEnv(textNode) : 1.0f;
        auto verticalMargin = GetVerticalMarginForFontScale(fontScale, tabTheme);
        textMargin.top = CalcLength(verticalMargin);
        textMargin.bottom = CalcLength(verticalMargin);
    }
    textLayoutProp->UpdateMargin(textMargin);
}

void TabsSideBarTabListPattern::PlayTabItemLayoutSwitchAnimation(
    std::vector<TabItemLayoutSwitchInfo>&& items, bool isCollapsedLayout,
    const RefPtr<TabTheme>& tabTheme)
{
    if (items.empty()) {
        return;
    }
    // Only ICON_AND_TEXT needs the spring animation; TEXT_ONLY/ICON_ONLY just get narrow-layout properties.
    std::vector<TabItemLayoutSwitchInfo> animItems;
    for (const auto& it : items) {
        if (it.type == TabItemType::ICON_AND_TEXT) {
            animItems.push_back(it);
        }
    }
    // Allow overlapping animations: a new layout-switch can start while a
    // previous one is still running (e.g. rapid drag across the 96vp breakpoint).
    bool hasSpringAnimation = !animItems.empty();
    if (hasSpringAnimation) {
        tabItemLayoutSwitchAnimationRunning_ = true;
    }
    // 1. Clear residual transforms and capture old positions (ICON_AND_TEXT only).
    auto capturedAnimItems = CaptureOldAnimPositions(animItems);
    // 2. Apply new layout to ALL items (MarkDirty computes new positions next pass).
    for (const auto& it : items) {
        ApplyTabItemLayoutProperties(it.rowNode, it.iconNode, it.textNode, it.tabItemNode,
            isCollapsedLayout, tabTheme, it.type);
    }
    auto columnNode = GetTabItemContainerNode();
    if (columnNode) {
        columnNode->MarkNeedSyncRenderTree();
        columnNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
    // 3. Launch the spring; text scale bridges the 16fp<->10fp change (1.6 / 0.625).
    if (hasSpringAnimation) {
        float textStartScale = isCollapsedLayout ? TAB_SIDEBAR_ROW_TEXT_FONT_SCALE
                                                 : TAB_SIDEBAR_COLUMN_TEXT_FONT_SCALE;
        LaunchTabItemSpringAnimation(std::move(capturedAnimItems), textStartScale);
    }
}

std::vector<TabsSideBarTabListPattern::TabItemAnimItem>
TabsSideBarTabListPattern::CaptureOldAnimPositions(const std::vector<TabItemLayoutSwitchInfo>& items)
{
    std::vector<TabItemAnimItem> animItems;
    animItems.reserve(items.size());
    for (const auto& it : items) {
        TabItemAnimItem ai;
        ai.iconNode = it.iconNode;
        ai.textNode = it.textNode;
        // Clear residual transform/scale before capturing so oldOffset reflects the settled position.
        if (it.iconNode) {
            auto rc = it.iconNode->GetRenderContext();
            if (rc) {
                rc->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
                rc->UpdateTransformScale({ 1.0f, 1.0f });
            }
        }
        if (it.textNode) {
            auto rc = it.textNode->GetRenderContext();
            if (rc) {
                rc->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
                rc->UpdateTransformScale({ 1.0f, 1.0f });
            }
        }
        if (it.iconNode && it.iconNode->GetGeometryNode()) {
            ai.oldIconOffset = it.iconNode->GetGeometryNode()->GetMarginFrameOffset();
        }
        if (it.textNode && it.textNode->GetGeometryNode()) {
            ai.oldTextOffset = it.textNode->GetGeometryNode()->GetMarginFrameOffset();
        }
        animItems.push_back(std::move(ai));
    }
    return animItems;
}

void TabsSideBarTabListPattern::LaunchTabItemSpringAnimation(
    std::vector<TabItemAnimItem> animItems, float textStartScale)
{
    auto columnNode = GetTabItemContainerNode();
    auto pipeline = columnNode ? columnNode->GetContextRefPtr() : PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    auto weakPattern = AceType::WeakClaim(this);
    pipeline->AddAfterLayoutTask(
        [animItems = std::move(animItems), weakPattern, textStartScale]() {
            auto pattern = weakPattern.Upgrade();
            CHECK_NULL_VOID(pattern);
            // Initial transforms: translate back to old positions, scale text to the old font size.
            for (const auto& ai : animItems) {
                if (ai.iconNode) {
                    auto rc = ai.iconNode->GetRenderContext();
                    auto geom = ai.iconNode->GetGeometryNode();
                    if (rc && geom) {
                        OffsetF delta = ai.oldIconOffset - geom->GetMarginFrameOffset();
                        rc->UpdateTransformTranslate(TranslateOptions(delta.GetX(), delta.GetY(), 0.0f));
                    }
                }
                if (ai.textNode) {
                    auto rc = ai.textNode->GetRenderContext();
                    auto geom = ai.textNode->GetGeometryNode();
                    if (rc && geom) {
                        OffsetF delta = ai.oldTextOffset - geom->GetMarginFrameOffset();
                        rc->UpdateTransformTranslate(TranslateOptions(delta.GetX(), delta.GetY(), 0.0f));
                        rc->UpdateTransformScale({ textStartScale, textStartScale });
                    }
                }
            }
            // Launch spring to settle transforms to 0 / scale to 1.0.
            auto springCurve = AceType::MakeRefPtr<InterpolatingSpring>(
                TAB_SIDEBAR_LAYOUT_SWITCH_SPRING_VELOCITY,
                TAB_SIDEBAR_LAYOUT_SWITCH_SPRING_MASS,
                TAB_SIDEBAR_LAYOUT_SWITCH_SPRING_STIFFNESS,
                TAB_SIDEBAR_LAYOUT_SWITCH_SPRING_DAMPING);
            AnimationOption option;
            option.SetCurve(springCurve);
            option.SetDuration(400); // Spring curves ignore duration; framework requires a value.
            option.SetFillMode(FillMode::FORWARDS);
            auto animItemsForAnim = animItems;
            auto animItemsForFinish = animItems;
            auto currentPipeline = PipelineContext::GetCurrentContext();
            CHECK_NULL_VOID(currentPipeline);
            AnimationUtils::Animate(option,
                [animItemsForAnim]() {
                    for (const auto& ai : animItemsForAnim) {
                        if (ai.iconNode) {
                            if (auto rc = ai.iconNode->GetRenderContext()) {
                                rc->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
                            }
                        }
                        if (ai.textNode) {
                            if (auto rc = ai.textNode->GetRenderContext()) {
                                rc->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
                                rc->UpdateTransformScale({ 1.0f, 1.0f });
                            }
                        }
                    }
                },
                [animItemsForFinish = std::move(animItemsForFinish), weakPattern]() {
                    auto pipeline = PipelineContext::GetCurrentContext();
                    auto resetTransforms = [animItemsForFinish, weakPattern]() {
                        for (const auto& ai : animItemsForFinish) {
                            if (ai.iconNode) {
                                if (auto rc = ai.iconNode->GetRenderContext()) {
                                    rc->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
                                }
                            }
                            if (ai.textNode) {
                                if (auto rc = ai.textNode->GetRenderContext()) {
                                    rc->UpdateTransformTranslate(TranslateOptions(0.0f, 0.0f, 0.0f));
                                    rc->UpdateTransformScale({ 1.0f, 1.0f });
                                }
                            }
                        }
                        if (auto pattern = weakPattern.Upgrade()) {
                            pattern->tabItemLayoutSwitchAnimationRunning_ = false;
                        }
                    };
                    if (pipeline) {
                        pipeline->AddAfterLayoutTask(resetTransforms);
                    } else {
                        resetTransforms();
                    }
                },
                nullptr, currentPipeline);
        });
}
} // namespace OHOS::Ace::NG
