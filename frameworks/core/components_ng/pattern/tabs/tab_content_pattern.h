/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_TABS_TAB_CONTENT_PATTERN_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_TABS_TAB_CONTENT_PATTERN_H

#include "base/log/dump_log.h"
#include "base/memory/referenced.h"
#include "base/utils/noncopyable.h"
#include "core/components_ng/manager/recoverable/recoverable_view.h"
#include "core/components_ng/pattern/tabs/tab_content_model.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/image/image_model.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_event_hub.h"
#include "core/components_ng/pattern/tabs/tab_content_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "ui/properties/ng/measure_property.h"
#include "core/components_ng/syntax/shallow_builder.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"

namespace OHOS::Ace::NG {
const char TABS_ETS_TAG_PATTERN[] = "Tabs";
const char TAB_BAR_ETS_TAG_PATTERN[] = "TabBar";
const char SWIPER_ETS_TAG_PATTERN[] = "Swiper";

class ACE_EXPORT TabContentPattern : public Pattern, public virtual RecoverableView {
    DECLARE_ACE_TYPE(TabContentPattern, Pattern, RecoverableView);

public:
    explicit TabContentPattern(const RefPtr<ShallowBuilder>& shallowBuilder)
        : shallowBuilder_(shallowBuilder), tabBarParam_(std::string(""), std::string(""), nullptr)
    {}
    ~TabContentPattern() override = default;

    void SetShallowBuilder(const RefPtr<ShallowBuilder>&& shallowBuilder) {
        shallowBuilder_ = std::move(shallowBuilder);
    }

    bool OnDirtyLayoutWrapperSwap(const RefPtr<LayoutWrapper>& dirty, const DirtySwapConfig& config) override
    {
        if (shallowBuilder_ && !shallowBuilder_->IsExecuteDeepRenderDone()) {
            auto host = GetHost();
            CHECK_NULL_RETURN(host, false);
            host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
            return true;
        }
        return false;
    }

    bool IsAtomicNode() const override
    {
        return false;
    }

    bool IsMeasureBoundary() const override
    {
        return false;
    }

    bool UsResRegion() override
    {
        return false;
    }

    void OnAttachToFrameNode() override
    {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        SetRecoverableViewHostNode(host);
        host->GetRenderContext()->UpdateClipEdge(true);
        FireWillShowEvent();
        auto parentNode = host->GetAncestorNodeOfFrame(false);
        CHECK_NULL_VOID(parentNode);
        auto grandParentNode = parentNode->GetAncestorNodeOfFrame(false);
        CHECK_NULL_VOID(grandParentNode);
        if (grandParentNode->GetTag() == TABS_ETS_TAG_PATTERN) {
            auto tabLayoutProperty = AceType::DynamicCast<TabsLayoutProperty>(
                grandParentNode->GetLayoutProperty());
            CHECK_NULL_VOID(tabLayoutProperty);
            if (tabLayoutProperty->HasSafeAreaPaddingSource()) {
                host->GetLayoutProperty()->UpdateSafeAreaExpandOpts({
                    .type = SAFE_AREA_TYPE_SYSTEM,
                    .edges = SAFE_AREA_EDGE_TOP + SAFE_AREA_EDGE_BOTTOM });
            }
        }

    }

    void CheckTabAnimateMode()
    {
        if (!shallowBuilder_ || !(firstTimeLayout_ || secondTimeLayout_)) {
            return;
        }

        // Check whether current tabcontent belongs to tab component.
        auto tabContentNode = GetHost();
        CHECK_NULL_VOID(tabContentNode);
        auto parentNode = tabContentNode->GetAncestorNodeOfFrame(false);
        CHECK_NULL_VOID(parentNode);
        if (parentNode->GetTag() != SWIPER_ETS_TAG_PATTERN) {
            return;
        }
        auto grandParentNode = parentNode->GetAncestorNodeOfFrame(false);
        CHECK_NULL_VOID(grandParentNode);
        if (grandParentNode->GetTag() != TABS_ETS_TAG_PATTERN) {
            return;
        }

        auto tabsPattern = grandParentNode->GetPattern<TabsPattern>();
        CHECK_NULL_VOID(tabsPattern);
        auto tabsLayoutProperty = grandParentNode->GetLayoutProperty<TabsLayoutProperty>();
        CHECK_NULL_VOID(tabsLayoutProperty);
        TabAnimateMode mode = tabsPattern->GetAnimateMode();
        if ((mode == TabAnimateMode::ACTION_FIRST || mode == TabAnimateMode::ACTION_FIRST_WITH_JUMP)
            && !tabsLayoutProperty->GetHeightAutoValue(false)
            && !tabsLayoutProperty->GetWidthAutoValue(false)) {
            ACE_SCOPED_TRACE("TabContentMarkRenderDone");
            /*
             * Set render done only when tab's height&weight is not set to 'auto' and its animateMode
             * is set to AnimateMode::ACTION_FIRST.
             * Set render done before first layout, so to measure tabcontent and its children
             * in two seperate frame.
             */
            shallowBuilder_->MarkIsExecuteDeepRenderDone(true);
        }
    }

    void CleanChildren()
    {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        if (host->GetChildren().empty()) {
            return;
        }
        host->Clean();
        secondTimeLayout_ = true;
        CHECK_NULL_VOID(shallowBuilder_);
        shallowBuilder_->MarkIsExecuteDeepRenderDone(false);
    }

    void BeforeCreateLayoutWrapper() override
    {
        if (firstTimeLayout_ || secondTimeLayout_) {
            CheckTabAnimateMode();
        }

        if (shallowBuilder_ && !shallowBuilder_->IsExecuteDeepRenderDone()) {
            shallowBuilder_->ExecuteDeepRender();

            if (secondTimeLayout_) {
                auto host = GetHost();
                CHECK_NULL_VOID(host);
                host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
            }
        } else if ((firstTimeLayout_ || secondTimeLayout_) && shallowBuilder_ &&
                   shallowBuilder_->IsExecuteDeepRenderDone()) {
            auto pipeline = PipelineContext::GetCurrentContextSafelyWithCheck();
            if (!pipeline) {
                shallowBuilder_->MarkIsExecuteDeepRenderDone(false);
                return;
            }

            pipeline->AddAfterRenderTask([weak = WeakClaim(this), shallowBuilder = shallowBuilder_]() {
                CHECK_NULL_VOID(shallowBuilder);
                shallowBuilder->MarkIsExecuteDeepRenderDone(false);
                auto pattern = weak.Upgrade();
                CHECK_NULL_VOID(pattern);
                auto host = pattern->GetHost();
                CHECK_NULL_VOID(host);
                host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
            });
        }
        firstTimeLayout_ = false;
        secondTimeLayout_ = false;
    }

    RefPtr<LayoutProperty> CreateLayoutProperty() override
    {
        ACE_UINODE_TRACE(GetHost());
        return MakeRefPtr<TabContentLayoutProperty>();
    }

    void SetTabBar(const std::string& text, const std::string& icon,
                   const std::optional<TabBarSymbol>& tabBarSymbol, TabBarBuilderFunc&& builder)
    {
        tabBarParam_.SetText(text);
        tabBarParam_.SetIcon(icon);
        tabBarParam_.SetSymbol(tabBarSymbol);
        if (tabBarSymbol.has_value()) {
            symbol_ = tabBarSymbol.value();
        }
        tabBarParam_.SetBuilder(move(builder));
    }

    void SetTabBarWithContent(const RefPtr<NG::UINode>& content)
    {
        tabBarParam_.SetContent(content);
    }

    const TabBarSymbol& GetSymbol()
    {
        return symbol_;
    }

    const TabBarParam& GetTabBarParam() const
    {
        return tabBarParam_;
    }

    void UpdateTabBarParamText(const std::string &text)
    {
        tabBarParam_.SetText(text);
    }

    void UpdateTabBarParamIcon(const std::string &icon)
    {
        tabBarParam_.SetIcon(icon);
    }

    void SetCustomTabBar(FrameNode* node)
    {
        tabBarParam_.SetCustomNode(node);
    }

    void SetTabBarStyle(TabBarStyle tabBarStyle)
    {
        tabBarParam_.SetTabBarStyle(tabBarStyle);
    }

    TabBarStyle GetTabBarStyle() const
    {
        return tabBarParam_.GetTabBarStyle();
    }

    void SetIndicatorStyle(const IndicatorStyle& indicatorStyle)
    {
        indicatorStyle_ = indicatorStyle;
    }

    const IndicatorStyle& GetIndicatorStyle() const
    {
        return indicatorStyle_;
    }

    void SetDrawableIndicatorConfig(const ImageInfoConfig& config)
    {
        drawableIndicatorConfig_ = config;
    }

    const ImageInfoConfig& GetDrawableIndicatorConfig() const
    {
        return drawableIndicatorConfig_;
    }

    void SetDrawableIndicatorFlag(bool isDrawableIndicator)
    {
        isDrawableIndicator_ = isDrawableIndicator;
    }

    bool IsDrawableIndicator() const
    {
        return isDrawableIndicator_;
    }

    void SetSelectedMode(SelectedMode selectedMode)
    {
        selectedMode_ = selectedMode;
    }

    SelectedMode GetSelectedMode() const
    {
        return selectedMode_;
    }

    void SetBoardStyle(const BoardStyle& boardStyle)
    {
        boardStyle_ = boardStyle;
    }

    const BoardStyle& GetBoardStyle() const
    {
        return boardStyle_;
    }

    void SetLabelStyle(const LabelStyle& labelStyle)
    {
        labelStyle_ = labelStyle;
    }

    const LabelStyle& GetLabelStyle() const
    {
        return labelStyle_;
    }

    void SetIconStyle(const IconStyle& iconStyle)
    {
        iconStyle_ = iconStyle;
    }

    const IconStyle& GetIconStyle() const
    {
        return iconStyle_;
    }

    void SetPadding(const PaddingProperty& padding)
    {
        padding_ = padding;
    }

    const PaddingProperty& GetPadding() const
    {
        return padding_;
    }

    void SetUseLocalizedPadding(bool useLocalizedPadding)
    {
        useLocalizedPadding_ = useLocalizedPadding;
    }

    bool GetUseLocalizedPadding()
    {
        return useLocalizedPadding_;
    }

    void SetSymmetricExtensible(bool isExtensible)
    {
        bottomTabBarStyle_.symmetricExtensible = isExtensible;
    }

    void SetLayoutMode(LayoutMode layoutMode)
    {
        bottomTabBarStyle_.layoutMode = layoutMode;
    }

    void SetVerticalAlign(FlexAlign verticalAlign)
    {
        bottomTabBarStyle_.verticalAlign = verticalAlign;
    }

    void SetId(const std::string& id)
    {
        tabBarInspectorId_ = id;
    }

    const std::string& GetId() const
    {
        return tabBarInspectorId_;
    }

    void SetDefaultVisibility(const TabContentDefaultVisibility& defaultVisibility)
    {
        defaultVisibility_ = defaultVisibility;
    }

    const TabContentDefaultVisibility& GetDefaultVisibility() const
    {
        return defaultVisibility_;
    }

    void SetSidebarSection(const OHOS::Ace::SidebarSection& section)
    {
        sidebarSection_ = section;
    }

    const std::optional<OHOS::Ace::SidebarSection>& GetSidebarSection() const
    {
        return sidebarSection_;
    }

    void SetKeepAlive(bool keepAlive)
    {
        keepAlive_ = keepAlive;
    }

    bool GetKeepAlive() const
    {
        return keepAlive_;
    }

    const BottomTabBarStyle& GetBottomTabBarStyle() const
    {
        return bottomTabBarStyle_;
    }

    using TabBarBadgeParam = OHOS::Ace::TabBarBadgeParam;

    void SetTabBarBadge(const std::optional<TabBarBadgeParam>& param)
    {
        tabBarBadgeParam_ = param;
    }

    const std::optional<TabBarBadgeParam>& GetTabBarBadge() const
    {
        return tabBarBadgeParam_;
    }

    void DumpAdvanceInfo(std::unique_ptr<JsonValue>& json, const ParamConfig& config) override;
    void DumpAdvanceInfo() override
    {
        switch (selectedMode_) {
            case SelectedMode::INDICATOR: {
                DumpLog::GetInstance().AddDesc("SelectedMode:INDICATOR");
                break;
            }
            case SelectedMode::BOARD: {
                DumpLog::GetInstance().AddDesc("SelectedMode:BOARD");
                break;
            }
            default: {
                break;
            }
        }
    }

    RefPtr<EventHub> CreateEventHub() override
    {
        ACE_UINODE_TRACE(GetHost());
        return MakeRefPtr<TabContentEventHub>();
    }

    void FireWillShowEvent()
    {
        auto tabContentEventHub = GetEventHub<TabContentEventHub>();
        CHECK_NULL_VOID(tabContentEventHub);
        tabContentEventHub->FireWillShowEvent();
    }

    void FireWillHideEvent()
    {
        auto tabContentEventHub = GetEventHub<TabContentEventHub>();
        CHECK_NULL_VOID(tabContentEventHub);
        tabContentEventHub->FireWillHideEvent();
    }

    bool HasSubTabBarStyleNode() const
    {
        return customStyleNode_ != nullptr;
    }

    void SetCustomStyleNode(const RefPtr<FrameNode>& customStyleNode)
    {
        customStyleNode_ = customStyleNode;
    }

    const RefPtr<FrameNode>& FireCustomStyleNode() const
    {
        return customStyleNode_;
    }

    void DumpAdvanceInfo(std::unique_ptr<JsonValue>& json) override;

    void OnColorConfigurationUpdate() override
    {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        auto theme = host->GetTheme<TabTheme>(true);
        CHECK_NULL_VOID(theme);
        auto layout = GetLayoutProperty<TabContentLayoutProperty>();
        CHECK_NULL_VOID(layout);
        if (!layout->HasIndicatorColorSetByUser() || !layout->GetIndicatorColorSetByUserValue()) {
            auto currentIndicator = GetIndicatorStyle();
            currentIndicator.color = theme->GetActiveIndicatorColor();
            SetIndicatorStyle(currentIndicator);
        }
    }

    RefPtr<TabBarPattern> GetTabBarPattern() const
    {
        auto host = GetHost();
        CHECK_NULL_RETURN(host, nullptr);
        auto parentNode = host->GetAncestorNodeOfFrame(false);
        CHECK_NULL_RETURN(parentNode, nullptr);
        auto grandParentNode = parentNode->GetAncestorNodeOfFrame(false);
        CHECK_NULL_RETURN(grandParentNode, nullptr);
        if (grandParentNode->GetTag() != TABS_ETS_TAG_PATTERN) {
            return nullptr;
        }
        auto tabsNode = AceType::DynamicCast<TabsNode>(grandParentNode);
        CHECK_NULL_RETURN(tabsNode, nullptr);
        auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
        CHECK_NULL_RETURN(tabBar, nullptr);
        return tabBar->GetPattern<TabBarPattern>();
    }

    void OnColorModeChange(uint32_t colorMode) override
    {
        CHECK_NULL_VOID(SystemProperties::ConfigChangePerform());
        Pattern::OnColorModeChange(colorMode);
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        auto theme = host->GetTheme<TabTheme>(true);
        CHECK_NULL_VOID(theme);
        auto layout = GetLayoutProperty<TabContentLayoutProperty>();
        CHECK_NULL_VOID(layout);
        if (!layout->HasIndicatorColorSetByUser() || !layout->GetIndicatorColorSetByUserValue()) {
            auto currentIndicator = GetIndicatorStyle();
            currentIndicator.color = theme->GetActiveIndicatorColor();
            SetIndicatorStyle(currentIndicator);
        }
        if (!layout->HasLabelSelectedColorSetByUser() || !layout->GetLabelSelectedColorSetByUserValue()) {
            auto currentLabelStyle = GetLabelStyle();
            currentLabelStyle.selectedColor = theme->GetSubTabTextOnColor();
            SetLabelStyle(currentLabelStyle);
        }
        if (!layout->HasLabelUnselectedColorSetByUser() || !layout->GetLabelUnselectedColorSetByUserValue()) {
            auto currentLabelStyle = GetLabelStyle();
            currentLabelStyle.unselectedColor = theme->GetSubTabTextOffColor();
            SetLabelStyle(currentLabelStyle);
        }
        if (!layout->HasIconSelectedColorSetByUser() || !layout->GetIconSelectedColorSetByUserValue()) {
            auto currentIconStyle = GetIconStyle();
            currentIconStyle.selectedColor = theme->GetBottomTabIconOn();
            SetIconStyle(currentIconStyle);
        }
        if (!layout->HasIconUnselectedColorSetByUser() || !layout->GetIconUnselectedColorSetByUserValue()) {
            auto currentIconStyle = GetIconStyle();
            currentIconStyle.unselectedColor = theme->GetBottomTabIconOff();
            SetIconStyle(currentIconStyle);
        }
        auto tabContentNode = AceType::DynamicCast<TabContentNode>(host);
        CHECK_NULL_VOID(tabContentNode);
        tabContentNode->UpdataTabBarItem();
    }

    bool OnThemeScopeUpdate(int32_t themeScopeId) override
    {
        auto host = GetHost();
        CHECK_NULL_RETURN(host, false);
        if (!host->GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWENTY_SIX)) {
            return false;
        }

        auto theme = host->GetTheme<TabTheme>(true);
        CHECK_NULL_RETURN(theme, false);
        auto layout = GetLayoutProperty<TabContentLayoutProperty>();
        CHECK_NULL_RETURN(layout, false);
        if (!layout->HasLabelSelectedColorSetByUser() || !layout->GetLabelSelectedColorSetByUserValue()) {
            auto currentLabelStyle = GetLabelStyle();
            currentLabelStyle.selectedColor = theme->GetSubTabTextOnColor();
            SetLabelStyle(currentLabelStyle);
        }
        if (!layout->HasLabelUnselectedColorSetByUser() || !layout->GetLabelUnselectedColorSetByUserValue()) {
            auto currentLabelStyle = GetLabelStyle();
            currentLabelStyle.unselectedColor = theme->GetSubTabTextOffColor();
            SetLabelStyle(currentLabelStyle);
        }
        if (!layout->HasIconSelectedColorSetByUser() || !layout->GetIconSelectedColorSetByUserValue()) {
            auto currentIconStyle = GetIconStyle();
            currentIconStyle.selectedColor = theme->GetBottomTabIconOn();
            SetIconStyle(currentIconStyle);
        }
        if (!layout->HasIconUnselectedColorSetByUser() || !layout->GetIconUnselectedColorSetByUserValue()) {
            auto currentIconStyle = GetIconStyle();
            currentIconStyle.unselectedColor = theme->GetBottomTabIconOff();
            SetIconStyle(currentIconStyle);
        }
        auto tabContentNode = AceType::DynamicCast<TabContentNode>(host);
        CHECK_NULL_RETURN(tabContentNode, false);
        tabContentNode->UpdataTabBarItem();
        return false;
    }

    Axis GetAxis() const
    {
        auto host = GetHost();
        CHECK_NULL_RETURN(host, Axis::HORIZONTAL);
        auto swiperNode = host->GetAncestorNodeOfFrame(false);
        CHECK_NULL_RETURN(swiperNode, Axis::HORIZONTAL);
        auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
        CHECK_NULL_RETURN(swiperPattern, Axis::HORIZONTAL);
        return swiperPattern->GetDirection();
    }

    bool ChildPreMeasureHelperEnabled() override
    {
        return true;
    }
    bool PostponedTaskForIgnoreEnabled() override
    {
        return true;
    }

    bool NeedCustomizeSafeAreaPadding() override
    {
        return true;
    }

    PaddingPropertyF CustomizeSafeAreaPadding(PaddingPropertyF safeAreaPadding, bool needRotate) override
    {
        bool isVertical = GetAxis() == Axis::VERTICAL;
        if (needRotate) {
            isVertical = !isVertical;
        }
        if (isVertical) {
            safeAreaPadding.top = std::nullopt;
            safeAreaPadding.bottom = std::nullopt;
        } else {
            safeAreaPadding.left = std::nullopt;
            safeAreaPadding.right = std::nullopt;
        }
        return safeAreaPadding;
    }

    bool ChildTentativelyLayouted() override
    {
        return true;
    }

    bool AccumulatingTerminateHelper(RectF& adjustingRect, ExpandEdges& totalExpand, bool fromSelf = false,
        LayoutSafeAreaType ignoreType = NG::LAYOUT_SAFE_AREA_TYPE_SYSTEM) override
    {
        auto host = GetHost();
        CHECK_NULL_RETURN(host, false);
        if (host->IsScrollableAxisInsensitive()) {
            return false;
        }
        auto expandFromSwiper = host->GetAccumulatedSafeAreaExpand(
            false, { .type = ignoreType, .edges = GetAxis() == Axis::VERTICAL ? LAYOUT_SAFE_AREA_EDGE_HORIZONTAL
                                                          : LAYOUT_SAFE_AREA_EDGE_VERTICAL });
        auto geometryNode = host->GetGeometryNode();
        CHECK_NULL_RETURN(geometryNode, false);
        auto frameRect = geometryNode->GetFrameRect();
        totalExpand = totalExpand.Plus(AdjacentExpandToRect(adjustingRect, expandFromSwiper, frameRect));
        return true;
    }

    void OnAttachToMainTree() override;

    void OnModifyDone() override;

    void SaveOriginalSafeAreaPadding(const PaddingProperty& padding)
    {
        if (!safeAreaPaddingAppliedByTabs_) {
            savedSafeAreaPadding_ = padding;
        }
    }
    void SaveOriginalSafeAreaExpandOpts(const SafeAreaExpandOpts& opts)
    {
        if (!safeAreaPaddingAppliedByTabs_) {
            savedSafeAreaExpandOpts_ = opts;
        }
    }
    void MarkSafeAreaPaddingAppliedByTabs() { safeAreaPaddingAppliedByTabs_ = true; }
    void ResetSafeAreaPaddingAppliedByTabs()
    {
        safeAreaPaddingAppliedByTabs_ = false;
        appliedSafeAreaEdgesByTabs_ = SAFE_AREA_EDGE_NONE;
        appliedSafeAreaValueByTabs_.reset();
    }
    bool IsSafeAreaPaddingAppliedByTabs() const { return safeAreaPaddingAppliedByTabs_; }
    void SaveAppliedSafeAreaEdgesByTabs(uint32_t edges) { appliedSafeAreaEdgesByTabs_ = edges; }
    uint32_t GetAppliedSafeAreaEdgesByTabs() const { return appliedSafeAreaEdgesByTabs_; }
    void SaveAppliedSafeAreaValueByTabs(const CalcLength& value) { appliedSafeAreaValueByTabs_ = value; }
    const std::optional<CalcLength>& GetAppliedSafeAreaValueByTabs() const { return appliedSafeAreaValueByTabs_; }
    // Refresh the saved user value of one edge when the user dynamically updated
    // that edge while Tabs owned it, so a later direction switch / reset restores
    // the user's LATEST value instead of the stale first-application snapshot.
    // Bitwise tests keep this correct even for combined edge flags.
    void RefreshSavedSafeAreaEdgeValue(uint32_t edge, const CalcLength& value)
    {
        if (!savedSafeAreaPadding_.has_value()) {
            savedSafeAreaPadding_ = PaddingProperty();
        }
        if (edge & SAFE_AREA_EDGE_TOP) {
            savedSafeAreaPadding_->top = value;
        }
        if (edge & SAFE_AREA_EDGE_BOTTOM) {
            savedSafeAreaPadding_->bottom = value;
        }
        if (edge & SAFE_AREA_EDGE_START) {
            savedSafeAreaPadding_->left = value;
        }
        if (edge & SAFE_AREA_EDGE_END) {
            savedSafeAreaPadding_->right = value;
        }
    }
    const std::optional<PaddingProperty>& GetSavedSafeAreaPadding() const { return savedSafeAreaPadding_; }
    const std::optional<SafeAreaExpandOpts>& GetSavedSafeAreaExpandOpts() const { return savedSafeAreaExpandOpts_; }

private:
    // Updates a FrameNode's layout visibility and marks it dirty for re-measure.
    void UpdateNodeVisibility(const RefPtr<FrameNode>& node, bool shouldHide);

    // Bottom/top tab bar path — only visibility matters, sections are irrelevant.
    void HandleBottomTopTabBar(const RefPtr<TabContentNode>& tabContentNode,
        const RefPtr<TabsNode>& tabsNode, bool visibilityChanged, bool shouldHide);

    // Sidebar path — applies TabViewCustomization overrides and refreshes the
    // sidebar on section change or section-emptied visibility change.
    // Returns true if handled (caller should return); false to fall through to
    // a direct tab item visibility update.
    bool HandleSideBarCustomization(const RefPtr<TabsPattern>& tabsPattern, const RefPtr<TabContentNode>& tabContentNode,
        const RefPtr<TabsNode>& tabsNode, bool visibilityChanged, bool sectionChanged);

    // Directly updates this tab's sidebar tabItemNode visibility, consulting the
    // active search filter when the default visibility says "visible".
    void UpdateSideBarTabItem(const RefPtr<TabsPattern>& tabsPattern, const RefPtr<TabContentNode>& tabContentNode,
        const RefPtr<TabsNode>& tabsNode, bool shouldHide);

    RefPtr<ShallowBuilder> shallowBuilder_;
    TabBarParam tabBarParam_;
    IndicatorStyle indicatorStyle_;
    SelectedMode selectedMode_ = SelectedMode::INDICATOR;
    BoardStyle boardStyle_;
    LabelStyle labelStyle_;
    IconStyle iconStyle_;
    PaddingProperty padding_;
    std::string tabBarInspectorId_;
    BottomTabBarStyle bottomTabBarStyle_;
    std::optional<TabBarBadgeParam> tabBarBadgeParam_;
    RefPtr<FrameNode> customStyleNode_ = nullptr;
    TabBarSymbol symbol_;
    ImageInfoConfig drawableIndicatorConfig_;
    bool isDrawableIndicator_ = false;
    TabContentDefaultVisibility defaultVisibility_;
    TabContentDefaultVisibility lastAppliedVisibility_;
    std::optional<OHOS::Ace::SidebarSection> sidebarSection_;
    std::optional<OHOS::Ace::SidebarSection> lastAppliedSidebarSection_;
    bool keepAlive_ = false;

    bool firstTimeLayout_ = true;
    bool secondTimeLayout_ = false;
    bool useLocalizedPadding_ = false;

    std::optional<PaddingProperty> savedSafeAreaPadding_;
    std::optional<SafeAreaExpandOpts> savedSafeAreaExpandOpts_;
    bool safeAreaPaddingAppliedByTabs_ = false;
    // Edge(s) whose safeAreaPadding Tabs currently owns, so a direction change
    // (barPosition/axis switch) can restore exactly those edges to the user's
    // original values instead of leaking stale padding from the old direction.
    uint32_t appliedSafeAreaEdgesByTabs_ = SAFE_AREA_EDGE_NONE;
    // The exact value Tabs last wrote on the edge(s) above, used to tell whether
    // the user has dynamically updated a Tabs-owned edge in between (the current
    // property differs from it) — such updates refresh the saved snapshot.
    std::optional<CalcLength> appliedSafeAreaValueByTabs_;

    ACE_DISALLOW_COPY_AND_MOVE(TabContentPattern);
};

} // namespace OHOS::Ace::NG
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_TABS_TAB_CONTENT_PATTERN_H
