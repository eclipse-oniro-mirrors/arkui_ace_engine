/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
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

#include "core/components_ng/pattern/tabs/tabs_pattern.h"

#include <algorithm>

#include "interfaces/native/ui_input_event.h"

#include "base/geometry/axis.h"
#include "base/geometry/dimension.h"
#include "base/log/ace_checker.h"
#include "base/log/log_wrapper.h"
#include "base/utils/system_properties.h"
#include "base/utils/utils.h"
#ifndef CROSS_PLATFORM
#include "core/common/recorder/event_recorder.h"
#endif
#ifndef CROSS_PLATFORM
#include "core/common/recorder/node_data_cache.h"
#endif
#include "core/common/visual_effect/transparency_utils.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/blur_style_option.h"
#include "core/components/tab_bar/tabs_event.h"
#include "core/components_ng/base/observer_handler.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/event/input_event.h"
#include "core/components_ng/event/input_event_hub.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/components_ng/event/pan_event.h"
#ifndef CROSS_PLATFORM
#include "core/components_ng/manager/content_change_manager/content_change_manager.h"
#endif
#include "core/components_ng/manager/navigation/navigation_manager.h"
#include "core/components_ng/pattern/divider/divider_layout_property.h"
#include "core/components_ng/pattern/divider/divider_pattern.h"
#include "core/components_ng/pattern/divider/divider_render_property.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/swiper/swiper_model.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"
#include "core/components_ng/pattern/tabs/tab_bar_layout_property.h"
#include "core/components_ng/pattern/tabs/tab_bar_paint_property.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_model_ng.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_layout_property.h"
#include "core/components_ng/pattern/tabs/tabs_declaration.h"
#include "core/components_ng/pattern/tabs/tabs_controller.h"
#include "core/components_ng/pattern/tabs/mini_bar_handler.h"
#include "core/components_ng/pattern/tabs/tabs_node.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_side_bar_tab_list_pattern.h"
#include "core/components_ng/pattern/window_scene/helper/window_scene_helper.h"
#include "core/components_ng/property/property.h"
#include "core/components_ng/render/animation_utils.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/animation/spring_curve.h"
#include "core/gestures/gesture_info.h"
#include "core/interfaces/native/node/divider_modifier.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/components_ng/pattern/stage/stage_manager.h"
namespace OHOS::Ace::NG {
namespace {
constexpr int32_t CHILDREN_MIN_SIZE = 2;
constexpr char APP_TABS_NO_ANIMATION_SWITCH[] = "APP_TABS_NO_ANIMATION_SWITCH";

// Sidebar divider drag constants
constexpr Dimension DEFAULT_MIN_SIDE_BAR_WIDTH = 240.0_vp;
// When SidebarResizable == true and minSidebarWidth is unset, this is the default min during drag.
constexpr Dimension DEFAULT_RESIZABLE_MIN_SIDEBAR_WIDTH = 96.0_vp;
// Dragging this much further toward collapse after reaching min triggers auto-hide (HIDDEN) when the control button is shown.
constexpr Dimension TAB_SIDEBAR_AUTO_COLLAPSE_THRESHOLD = 20.0_vp;
constexpr Dimension TABS_DEFAULT_DRAG_REGION = 12.0_vp;
constexpr float TABS_DEFAULT_HALF = 2.0f;
constexpr Dimension TABS_DIVIDER_HOT_ZONE_HORIZONTAL_PADDING = 2.0_vp;
constexpr int32_t TABS_DIVIDER_HOT_ZONE_HORIZONTAL_PADDING_NUM = 2;

constexpr int32_t BG_MASK_INDEX = 1;
constexpr uint32_t DEFAULT_GRADIENT_COLOR_NUM = 21;
constexpr double DEFAULT_GRADIENT_COLOR_RATIO[21] = { 1, 0.99764, 0.9901, 0.97627, 0.95574, 0.92808, 0.89108, 0.84375,
    0.78547, 0.71344, 0.63048, 0.53513, 0.4328, 0.33021, 0.23699, 0.15625, 0.09588, 0.05096, 0.02089, 0.00491, 0 };
constexpr double DEFAULT_GRADIENT_COLOR_DIMENSION[21] = { 0, 5.1, 10.0, 15.1, 20.0, 25.1, 30.0, 35.1, 40.0, 45.1, 50.0,
    55.1, 60.0, 65.1, 70.0, 74.9, 80.0, 85.1, 90.0, 95.1, 100.0 };
constexpr uint32_t RGB_MASK = 0x00FFFFFF;
constexpr uint32_t LEFT_SHIFT_24 = 24;

constexpr uint32_t MASK_COLOR_LIGHT = 0xCCF1F3F5;
constexpr uint32_t MASK_COLOR_DARK = 0x99000000;

const RefPtr<Curve> FOLLOW_HAND_ANIMATION_CURVE = AceType::MakeRefPtr<InterpolatingSpring>(0.0, 1.0, 224.0, 25.0);
constexpr int32_t FOLLOW_HAND_ANIMATION_PART2_DELAY = 150;

// Trail-optimized translate spring for the floating sidebar (configurable trail parameters,
// per HDS tabs reference: progressThreshold 0.98 / responseDecayFactor 0.8)
constexpr float TRAIL_PROGRESS_THRESHOLD = 0.98f;
constexpr float TRAIL_RESPONSE_DECAY_FACTOR = 0.8f;
// Display mode switch animation constants.
// Per spec: sidebar/divider translate uses spring stiffness 228 / damping 30;
// floatingTabbar scale+opacity uses spring stiffness 228 / damping 20;
// the bottom→sidebar floatingTabbar phase-1 (scale 100%→95%/105%) is a 200ms tween.
// Spring velocity/mass follow the existing InterpolatingSpring convention (0.0, 1.0).
const RefPtr<TrailOptimizedInterpolatingSpring> DISPLAY_MODE_TRANSLATE_CURVE =
    AceType::MakeRefPtr<TrailOptimizedInterpolatingSpring>(0.0f, 1.0f, 228.0f, 30.0f,
    TrailOptimization { TRAIL_PROGRESS_THRESHOLD, TRAIL_RESPONSE_DECAY_FACTOR });
const RefPtr<InterpolatingSpring> DISPLAY_MODE_FLOATING_CURVE =
    AceType::MakeRefPtr<InterpolatingSpring>(0.0f, 1.0f, 228.0f, 20.0f);
constexpr int32_t DISPLAY_MODE_FLOATING_PHASE2_DELAY = 200; // ms — phase2 starts after this delay, overlapping phase1
constexpr int32_t DISPLAY_MODE_ANIMATION_DURATION = 500; // ms
// floatingTabbar enter/exit scale bounds (per spec).
constexpr float FLOATING_BAR_ENTER_SCALE = 0.4f;
// Bottom tab bar show/hide duration on sidebar collapse/expand: matches the sidebar
// slide duration so both animations run over the same window on a collapse click.
constexpr int32_t SIDEBAR_COLLAPSE_SWITCH_ANIM_DURATION = 300; // ms
constexpr float FLOATING_BAR_PHASE1_SCALE_X = 0.95f;
constexpr float FLOATING_BAR_PHASE1_SCALE_Y = 1.05f;

// Color invert constants for auto-inversion
constexpr uint32_t LUMINANCE_SAMPLER_INTERVAL = 200;
constexpr uint32_t LUMINANCE_THRESHOLD_LOW = 150;
constexpr uint32_t LUMINANCE_THRESHOLD_HIGH = 200;
constexpr int32_t INVERT_COLOR_ANIMATION_DURATION = 133;
const char TAB_BAR_ETS_TAG[] = "TabBar";
const char TABS_BACKGROUND_MASK_ETS_TAG[] = "BackgroundMask";
const char NAVDESTINATION_VIEW_ETS_TAG[] = "NavDestination";
const char TABS_SIDE_BAR_TAG[] = "TabsSideBar";

constexpr Dimension DEFAULT_DIVIDER_STROKE_WIDTH = 1.0_vp;
} // namespace

TabsPattern::TabsPattern() = default;

TabsPattern::~TabsPattern() = default;

RefPtr<MiniBarHandler> TabsPattern::GetMiniBarHandler() const
{
    return miniBarHandler_;
}

void TabsPattern::OnAttachToFrameNode()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    SetRecoverableViewHostNode(host);
    auto tabTheme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(tabTheme);
    host->GetRenderContext()->SetClipToFrame(!tabTheme->GetIsChangeFocusTextStyle());
    // Expand to navigation bar by default (bottom-only, for bottom tab bar mode).
    // SetCurrentBarDisplayMode() upgrades this to TOP + BOTTOM
    // when the actual display mode resolves to SIDEBAR, and restores these
    // bottom-only defaults when it resolves back to BOTTOMTABBAR.
    host->GetLayoutProperty()->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_BOTTOM });
    auto pipeline = host->GetContext();
    if (pipeline && pipeline->IsImmersiveStrategySet(ImmersiveStrategy::TABS_EXPAND_SAFE_AREA)) {
        strategyEnabled_ = true;
    }
}

void TabsPattern::PerformanceCheckTabChange(
    RefPtr<OHOS::Ace::NG::TabsPattern> pattern, RefPtr<OHOS::Ace::NG::TabsNode> tabsNode, bool currentIndex)
{
    if (!AceChecker::IsPerformanceCheckEnabled()) {
        return;
    }
    int64_t startTime = GetSysTimestamp();
    auto pipeline = pattern->GetContext();
    CHECK_NULL_VOID(pipeline);
    auto stageManager_ = pipeline->GetStageManager();
    CHECK_NULL_VOID(stageManager_);
    auto swiperNode_ = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode_);
    pipeline->AddAfterLayoutTask([weakStage = WeakPtr<StageManager>(stageManager_),
                                     weakNode = WeakPtr<FrameNode>(swiperNode_), startTime, currentIndex]() {
        auto stageManager = weakStage.Upgrade();
        CHECK_NULL_VOID(stageManager);
        auto swiperNode = weakNode.Upgrade();
        CHECK_NULL_VOID(swiperNode);
        auto currentTabContentNode = AceType::DynamicCast<TabContentNode>(swiperNode->GetChildByIndex(currentIndex));
        CHECK_NULL_VOID(currentTabContentNode);
        RefPtr<UINode> current = currentTabContentNode;
        while (current) {
            if (current->GetTag() == V2::PAGE_ETS_TAG) {
                break;
            }
            current = current->GetParent();
        }
        CHECK_NULL_VOID(current);
        auto routerPage = AceType::DynamicCast<FrameNode>(current);
        CHECK_NULL_VOID(routerPage);
        auto pagePattern = routerPage->GetPattern<NG::PagePattern>();
        CHECK_NULL_VOID(pagePattern);
        auto pageInfo = pagePattern->GetPageInfo();
        CHECK_NULL_VOID(pageInfo);
        auto pagePath = pageInfo->GetFullPath();
        int64_t endTime = GetSysTimestamp();
        stageManager->PerformanceCheck(routerPage, endTime - startTime, pagePath);
    });
}

void TabsPattern::SetOnChangeEvent(std::function<void(const BaseEventInfo*)>&& event)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);

    ChangeEventWithPreIndex changeEvent([weak = WeakClaim(this), jsEvent = std::move(event)](
                                            int32_t preIndex, int32_t currentIndex) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        auto tabsNode = AceType::DynamicCast<TabsNode>(pattern->GetHost());
        CHECK_NULL_VOID(tabsNode);
        auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
        CHECK_NULL_VOID(tabBarNode);
        auto tabBarPattern = tabBarNode->GetPattern<TabBarPattern>();
        CHECK_NULL_VOID(tabBarPattern);
        if (tabBarPattern->IsMaskAnimationExecuted()) {
            return;
        }
        auto tabsLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
        CHECK_NULL_VOID(tabsLayoutProperty);
        tabsLayoutProperty->UpdateIndex(currentIndex);
        tabBarPattern->OnTabBarIndexChange(currentIndex);

        pattern->SyncSideBarTabListIndicator(currentIndex);

        pattern->FireTabContentStateCallback(preIndex, currentIndex);
        /* TabChange callback */
        pattern->FireTabChangeCallback(preIndex, currentIndex);
        /* TabChange performanceCheck */
        pattern->PerformanceCheckTabChange(pattern, tabsNode, currentIndex);

        /* js callback */
        if (jsEvent && tabsNode->IsOnMainTree()) {
            pattern->RecordChangeEvent(currentIndex);
            auto context = tabsNode->GetContext();
            CHECK_NULL_VOID(context);
            TAG_LOGI(
                AceLogTag::ACE_TABS, "onChange preIndex:%{public}d, currentIndex:%{public}d", preIndex, currentIndex);
            context->AddAfterLayoutTask(
                [currentIndex, jsEvent]() {
                    TabContentChangeEvent eventInfo(currentIndex);
                    jsEvent(&eventInfo);
                }, true);
        }
    });

    if (onChangeEvent_) {
        (*onChangeEvent_).swap(changeEvent);
    } else {
        onChangeEvent_ = std::make_shared<ChangeEventWithPreIndex>(changeEvent);
        auto eventHub = swiperNode->GetEventHub<SwiperEventHub>();
        CHECK_NULL_VOID(eventHub);
        auto tabsId = tabsNode->GetId();
        eventHub->SetTabsId(tabsId);
        eventHub->AddOnChangeEventWithPreIndex(onChangeEvent_);
    }
}

void TabsPattern::FireTabContentStateCallback(int32_t oldIndex, int32_t nextIndex) const
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    std::string id = tabsNode->GetInspectorId().value_or("");
    int32_t uniqueId = tabsNode->GetId();
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);

    auto oldTabContent = AceType::DynamicCast<TabContentNode>(swiperNode->GetChildByIndex(oldIndex));
    if (oldTabContent) {
        std::string oldTabContentId = oldTabContent->GetInspectorId().value_or("");
        int32_t oldTabContentUniqueId = oldTabContent->GetId();
        TabContentInfo oldTabContentInfo(oldTabContentId, oldTabContentUniqueId, TabContentState::ON_HIDE, oldIndex,
            id, uniqueId);
        UIObserverHandler::GetInstance().NotifyTabContentStateUpdate(oldTabContentInfo);
    }

    auto nextTabContent = AceType::DynamicCast<TabContentNode>(swiperNode->GetChildByIndex(nextIndex));
    if (nextTabContent) {
        std::string nextTabContentId = nextTabContent->GetInspectorId().value_or("");
        int32_t nextTabContentUniqueId = nextTabContent->GetId();
        TabContentInfo nextTabContentInfo(nextTabContentId, nextTabContentUniqueId, TabContentState::ON_SHOW, nextIndex,
            id, uniqueId);
        UIObserverHandler::GetInstance().NotifyTabContentStateUpdate(nextTabContentInfo);
    }
}

/**
 * @brief Fire TabChange event callback.
 *
 * This function is responsible for generating TabChange event data and sending it.
 * The first time must be to send the show state event, and the client will receive
 * the show state event. Then each subsequent transmission, the client will first
 * receive a hide state event, followed by a show state event.
 * It performs the following steps:
 * 1. Based on the TabContent information corresponding to pretIndex, create TabChange
 *    event data in hide state, send it out, and keep the sent information.
 * 2. Based on the TabContent information corresponding to nextIndex, create TabChange
 *    event data in show state, send it out, and keep the sent information.
 *
 * @param preIndex The previous index for TabContent. When sending the first TabChange event,
 *                 the parameter must be -1.
 * @param nextIndex The next index for TabContent.
 */
void TabsPattern::FireTabChangeCallback(int32_t preIndex, int32_t nextIndex)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    std::string id = tabsNode->GetInspectorId().value_or("");
    int32_t uniqueId = tabsNode->GetId();
    auto preTabContent = (preIndex < 0) ? nullptr :
        AceType::DynamicCast<TabContentNode>(swiperNode->GetChildByIndex(static_cast<uint32_t>(preIndex)));
    // The first event cannot be hide state.
    if (preTabContent && lastTabChangeInfo_.has_value() && IsValidFireTabChange(lastTabChangeInfo_, preIndex, false)) {
        std::string preTabContentId = preTabContent->GetInspectorId().value_or("");
        int32_t preTabContentUniqueId = preTabContent->GetId();
        TabContentInfo preTabContentInfo(preTabContentId, preTabContentUniqueId, TabContentState::ON_HIDE,
            preIndex, id, uniqueId);
        if (lastTabChangeInfo_->lastFocusIndex.has_value()) {
            preTabContentInfo.lastIndex = lastTabChangeInfo_->lastFocusIndex;
        }
        UIObserverHandler::GetInstance().NotifyTabChange(preTabContentInfo);
        lastTabChangeInfo_->index = preIndex;
        lastTabChangeInfo_->isShow = false;
    }
    auto nextTabContent = (nextIndex < 0) ? nullptr :
        AceType::DynamicCast<TabContentNode>(swiperNode->GetChildByIndex(static_cast<uint32_t>(nextIndex)));
    if (nextTabContent && IsValidFireTabChange(lastTabChangeInfo_, nextIndex, true)) {
        std::string nextTabContentId = nextTabContent->GetInspectorId().value_or("");
        int32_t nextTabContentUniqueId = nextTabContent->GetId();
        TabContentInfo nextTabContentInfo(nextTabContentId, nextTabContentUniqueId, TabContentState::ON_SHOW,
            nextIndex, id, uniqueId);
        // The first callback to observer, lastIndex has no value
        if (lastTabChangeInfo_.has_value() && lastTabChangeInfo_->lastFocusIndex.has_value()) {
            nextTabContentInfo.lastIndex = lastTabChangeInfo_->lastFocusIndex;
        }
        UIObserverHandler::GetInstance().NotifyTabChange(nextTabContentInfo);
        if (!lastTabChangeInfo_.has_value()) {
            lastTabChangeInfo_ = TabChangeInfo();
        }
        lastTabChangeInfo_->index = nextIndex;
        lastTabChangeInfo_->isShow = true;
        lastTabChangeInfo_->lastFocusIndex = nextIndex;
    }
}

bool TabsPattern::IsValidFireTabChange(const std::optional<TabChangeInfo>& lastTabChangeInfo,
    int32_t index, bool isShow)
{
    if (lastTabChangeInfo.has_value() && lastTabChangeInfo->index == index && lastTabChangeInfo->isShow == isShow) {
        // TabChange event will not be sent when this event is the same as the last one.
        return false;
    }
    return true;
}

/**
 * @brief Check the conditions for sending tabchange.
 *
 * This function depend on the logic of the swiper component.
 *
 * @param isInit The state representing whether the tabs component is in an initialized state.
 * @param targetIndex The index representing the desired index to be displayed.
 * @param currentIndex The index representing the currently displayed index of swiper component.
 * @param preIndex The index representing the previous displayed index of swiper component.
 */
bool TabsPattern::IsNeedFireTabChange(bool isInit,
    int32_t targetIndex, int32_t currentIndex, int32_t preIndex)
{
    if (isInit) {
        // TabChange event needs to be fired during initialization state.
        return true;
    }
    if (targetIndex != currentIndex || currentIndex != preIndex) {
        // TabChange event is fired by the swiper When these three variables are not equal.
        return false;
    }
    return true;
}

void TabsPattern::HandleTabChangeWhenChildrenUpdated(
    bool isInit, int32_t tabContentNum, int32_t targetIndex)
{
    if (tabContentNum <= 0) {
        // Reset when there is no TabContent.
        lastTabChangeInfo_.reset();
        return;
    }
    if (lastTabChangeInfo_.has_value()) {
        // TabChange event can not be fired when TabChange event have been fired.
        return;
    }
    // Only called when tabs initialize or children updated.
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    int32_t currentIndex = swiperPattern->GetCurrentIndex();
    int32_t preIndex = swiperPattern->GetPreIndex();
    if (!IsNeedFireTabChange(isInit, targetIndex, currentIndex, preIndex)) {
        return;
    }
    targetIndex = ((targetIndex >= 0) && (targetIndex < tabContentNum)) ? targetIndex : 0;
    FireTabChangeCallback(-1, targetIndex);
}

void TabsPattern::RecordChangeEvent(int32_t index)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
#ifndef CROSS_PLATFORM
    if (Recorder::EventRecorder::Get().IsComponentRecordEnable()) {
        auto inspectorId = tabsNode->GetInspectorId().value_or("");
        auto tabBarText = GetTabBarTextByIndex(index);
        Recorder::EventParamsBuilder builder;
        builder.SetId(inspectorId)
            .SetType(tabsNode->GetTag())
            .SetIndex(index)
            .SetText(tabBarText)
            .SetHost(tabsNode)
            .SetDescription(tabsNode->GetAutoEventParamValue(""));
        Recorder::EventRecorder::Get().OnChange(std::move(builder));
        if (!inspectorId.empty()) {
            Recorder::NodeDataCache::Get().PutMultiple(tabsNode, inspectorId, tabBarText, index);
        }
    }
#endif
}

std::string TabsPattern::GetTabBarTextByIndex(int32_t index) const
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(tabsNode, "");
    auto tabBar = tabsNode->GetTabBar();
    CHECK_NULL_RETURN(tabBar, "");
    auto tabBarItem = tabBar->GetChildAtIndex(index);
    CHECK_NULL_RETURN(tabBarItem, "");
    auto node = AceType::DynamicCast<FrameNode>(tabBarItem);
    CHECK_NULL_RETURN(node, "");
    auto accessibilityProperty = node->GetAccessibilityProperty<NG::AccessibilityProperty>();
    CHECK_NULL_RETURN(accessibilityProperty, "");
    return accessibilityProperty->GetGroupText(true);
}

void TabsPattern::SetOnTabBarClickEvent(std::function<void(const BaseEventInfo*)>&& event)
{
    ChangeEvent tabBarClickEvent([jsEvent = std::move(event)](int32_t index) {
        /* js callback */
        if (jsEvent) {
            TabContentChangeEvent eventInfo(index);
            jsEvent(&eventInfo);
        }
    });

    if (onTabBarClickEvent_) {
        (*onTabBarClickEvent_).swap(tabBarClickEvent);
    } else {
        onTabBarClickEvent_ = std::make_shared<ChangeEvent>(tabBarClickEvent);
    }
}

void TabsPattern::FireTabBarClickEvent(int32_t index)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto eventHub = swiperNode->GetEventHub<SwiperEventHub>();
    CHECK_NULL_VOID(eventHub);
    eventHub->SetTabsId(tabsNode->GetId());
    eventHub->ReportComponentChangeEvent("onTabBarClick", index);
    auto tabBarClickEvent = GetTabBarClickEvent();
    CHECK_NULL_VOID(tabBarClickEvent);
    auto event = *tabBarClickEvent;
    event(index);
}

void TabsPattern::SetAnimationStartEvent(AnimationStartEvent&& event)
{
    if (animationStartEvent_) {
        (*animationStartEvent_).swap(event);
    } else {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        auto tabsNode = AceType::DynamicCast<TabsNode>(host);
        CHECK_NULL_VOID(tabsNode);
        auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
        CHECK_NULL_VOID(swiperNode);
        auto eventHub = swiperNode->GetEventHub<SwiperEventHub>();
        CHECK_NULL_VOID(eventHub);
        animationStartEvent_ = std::make_shared<AnimationStartEvent>(std::move(event));
        eventHub->AddAnimationStartEvent(animationStartEvent_);
    }
}

void TabsPattern::SetAnimationEndEvent(AnimationEndEvent&& event)
{
    if (animationEndEvent_) {
        (*animationEndEvent_).swap(event);
    } else {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        auto tabsNode = AceType::DynamicCast<TabsNode>(host);
        CHECK_NULL_VOID(tabsNode);
        auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
        CHECK_NULL_VOID(swiperNode);
        auto eventHub = swiperNode->GetEventHub<SwiperEventHub>();
        CHECK_NULL_VOID(eventHub);
        auto tabsId = host->GetId();
        eventHub->SetTabsId(tabsId);
        animationEndEvent_ = std::make_shared<AnimationEndEvent>(std::move(event));
        eventHub->AddAnimationEndEvent(animationEndEvent_);
    }
}

void TabsPattern::SetOnSelectedEvent(std::function<void(const BaseEventInfo*)>&& event)
{
    ChangeEvent selectedEvent([jsEvent = std::move(event)](int32_t index) {
        /* js callback */
        if (jsEvent) {
            TabContentChangeEvent eventInfo(index);
            jsEvent(&eventInfo);
        }
    });
    if (selectedEvent_) {
        (*selectedEvent_).swap(selectedEvent);
    } else {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        auto tabsNode = AceType::DynamicCast<TabsNode>(host);
        CHECK_NULL_VOID(tabsNode);
        auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
        CHECK_NULL_VOID(swiperNode);
        auto eventHub = swiperNode->GetEventHub<SwiperEventHub>();
        CHECK_NULL_VOID(eventHub);
        selectedEvent_ = std::make_shared<ChangeEvent>(std::move(selectedEvent));
        eventHub->AddOnSlectedEvent(selectedEvent_);
    }
}

void TabsPattern::SetOnBarDisplayModeChangeEvent(std::function<void(TabBarDisplayMode)>&& event)
{
    onBarDisplayModeChangeEvent_ = std::move(event);
}

void TabsPattern::SetOnSidebarStatusChangeEvent(std::function<void(TabsSidebarStatus)>&& event)
{
    onSidebarStatusChangeEvent_ = std::move(event);
}

void TabsPattern::OnUpdateShowDivider()
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto layoutProperty = host->GetLayoutProperty<TabsLayoutProperty>();
    TabsItemDivider defaultDivider;
    auto divider = layoutProperty->GetDivider().value_or(defaultDivider);
    auto children = host->GetChildren();
    if (children.size() < CHILDREN_MIN_SIZE) {
        return;
    }

    auto dividerFrameNode = AceType::DynamicCast<FrameNode>(host->GetDivider());
    CHECK_NULL_VOID(dividerFrameNode);
    auto dividerRenderProperty = dividerFrameNode->GetPaintProperty<DividerRenderProperty>();
    CHECK_NULL_VOID(dividerRenderProperty);
    dividerRenderProperty->UpdateDividerColor(divider.color);

    auto dividerLayoutProperty = dividerFrameNode->GetLayoutProperty<DividerLayoutProperty>();
    CHECK_NULL_VOID(dividerLayoutProperty);
    dividerLayoutProperty->UpdateStrokeWidth(divider.strokeWidth);
    dividerFrameNode->MarkModifyDone();
}

void TabsPattern::UpdateSwiperDisableSwipe(bool disableSwipe)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    auto props = swiperNode->GetLayoutProperty<SwiperLayoutProperty>();
    CHECK_NULL_VOID(props);
    props->UpdateDisableSwipe(disableSwipe);
    swiperPattern->UpdateSwiperPanEvent(disableSwipe);
    swiperPattern->SetSwiperEventCallback(disableSwipe);
}

void TabsPattern::SetSwiperPaddingAndBorder()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    auto layoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(layoutProperty);
    swiperPattern->SetTabsPaddingAndBorder(layoutProperty->CreatePaddingAndBorder());
}

bool TabsPattern::GetIsRealDisableSwipe() const
{
    if (currentBarDisplayMode_.has_value() && currentBarDisplayMode_.value() == TabBarDisplayMode::SIDEBAR) {
        return true;
    }
    return isCustomAnimation_ ? true : isDisableSwipe_;
}

void TabsPattern::OnModifyDone()
{
    Pattern::OnModifyDone();

    UpdateSwiperDisableSwipe(GetIsRealDisableSwipe());
    SetSwiperPaddingAndBorder();
    InitFocusEvent();
    InitAccessibilityZIndex();

    ApplyStrategyBarOverlapBlurStyle();
    InitFloatingBar();
    OnUpdateShowDivider();

    // UpdateSideBarIfNeeded calls ApplyTabViewCustomizationIfNeeded internally,
    // which diffs tabViewCustomization_ against appliedTabViewCustomization_,
    // applies changes to the sidebar tab list, and marks dirty if needed.
    UpdateSideBarIfNeeded();
    // Register/remove ResObj callback for resource-backed customization section
    // titles. Done in OnModifyDone so the customization is already applied
    // (appliedTabViewCustomization_ is synced) and all tab content nodes exist.
    RegisterCustomizationSectionResObj();
    if (onChangeEvent_) {
        return;
    }
    SetOnChangeEvent(nullptr);
}

TabBarDisplayMode TabsPattern::CalculateTabBarDisplayMode(float width)
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, TabBarDisplayMode::BOTTOMTABBAR);
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, TabBarDisplayMode::BOTTOMTABBAR);
    auto barLayoutStyle = property->GetBarLayoutStyleValue(TabBarLayoutStyle::BOTTOM);
    if (barLayoutStyle == TabBarLayoutStyle::SIDEBAR) {
        return TabBarDisplayMode::SIDEBAR;
    }
    if (barLayoutStyle == TabBarLayoutStyle::BOTTOM) {
        return TabBarDisplayMode::BOTTOMTABBAR;
    }
    if (barLayoutStyle == TabBarLayoutStyle::TOP) {
        return TabBarDisplayMode::TOP_TABBAR;
    }
    // minSidebarWidth and minContentWidth constraints only apply when a visible
    // divider exists (i.e., the sidebar is draggable). Without a divider, these
    // range properties should have no effect on display mode determination.
    auto dividerWidthPx = GetEffectiveSidebarDividerWidthPx();
    if (dividerWidthPx > 0.0f) {
        auto minSidebarWidth = property->GetMinSidebarWidthValue(Dimension(0, DimensionUnit::VP));
        auto minContentWidth = property->GetMinContentWidthValue(Dimension(0, DimensionUnit::VP));
        auto minSidebarWidthPx = minSidebarWidth.ConvertToPxWithSize(width);
        auto minContentWidthPx = minContentWidth.ConvertToPxWithSize(width);
        if (width < minSidebarWidthPx + minContentWidthPx + dividerWidthPx) {
            TAG_LOGD(AceLogTag::ACE_TABS, "CalculateTabBarDisplayMode switch to BOTTOM: width:%{public}f < "
                "minSidebar:%{public}f + minContent:%{public}f + divider:%{public}f",
                width, minSidebarWidthPx, minContentWidthPx, dividerWidthPx);
            return TabBarDisplayMode::BOTTOMTABBAR;
        }
    }
    // adaptable
    auto context = host->GetContext();
    CHECK_NULL_RETURN(context, TabBarDisplayMode::BOTTOMTABBAR);
    auto density = context->GetDensity();
    auto currentBreakpoint = GetCommonWidthBreakpoint(width, density);
    if (property->HasBarDisplayModeBreakpoint()) {
        auto customBreakpoint = property->GetBarDisplayModeBreakpointValue();
        if (!customBreakpoint.isNull) {
            switch (currentBreakpoint) {
                case WidthBreakpoint::WIDTH_XS:
                case WidthBreakpoint::WIDTH_SM:
                    return customBreakpoint.sm;
                case WidthBreakpoint::WIDTH_MD:
                    return customBreakpoint.md;
                case WidthBreakpoint::WIDTH_LG:
                case WidthBreakpoint::WIDTH_XL:
                case WidthBreakpoint::WIDTH_XXL:
                    return customBreakpoint.lg;
                default:
                    return TabBarDisplayMode::BOTTOMTABBAR;
            }
        }
    }
    if (currentBreakpoint >= WidthBreakpoint::WIDTH_LG) {
        return TabBarDisplayMode::SIDEBAR;
    }
    return TabBarDisplayMode::BOTTOMTABBAR;
}

void TabsPattern::SetCurrentBarDisplayMode(TabBarDisplayMode mode)
{
    if (currentBarDisplayMode_.has_value() && currentBarDisplayMode_.value() == mode) {
        return;
    }
    currentBarDisplayMode_ = mode;
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    // Adjust safe-area expansion on the host based on the actual display mode.
    // Only SIDEBAR mode needs expansion into both top (status bar) and bottom
    // (navigation bar) safe areas so that sidebar children (divider, header/bottom
    // bar, mask nodes) can render into the safe areas — consistent with Navigation.
    // BOTTOMTABBAR restores the bottom-only defaults from OnAttachToFrameNode.
    // If the developer has explicitly set expandSafeArea, do NOT overwrite their
    // value — defer to the developer's setting.
    auto property = tabsNode->GetLayoutProperty();
    if (property && !isUserSetSafeAreaOpts_) {
        if (mode == TabBarDisplayMode::SIDEBAR) {
            property->UpdateSafeAreaExpandOpts(
                { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_TOP + SAFE_AREA_EDGE_BOTTOM });
        } else {
            property->UpdateSafeAreaExpandOpts(
                { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_BOTTOM });
        }
    }
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    // In sidebar mode the sidebar occupies the swiper's main axis (width). When sidebar width
    // >= container width, contentMainSize_ becomes 0 and itemPosition_ is empty, which would
    // cause SwipeTo/SwipeToWithoutAnimation to early-return and BeforeCreateLayoutWrapper to
    // discard a pending targetIndex_. This flag bypasses those checks so tab switch requests
    // are preserved. Only enabled for SIDEBAR mode to avoid affecting other swiper scenarios.
    swiperPattern->SetIsTabsSidebarDisplayMode(mode == TabBarDisplayMode::SIDEBAR);
    auto controller = AceType::DynamicCast<TabsControllerNG>(swiperPattern->GetSwiperController());
    if (controller) {
        controller->SetBarDisplayMode(mode);
    }

    auto context = tabsNode->GetContext();
    CHECK_NULL_VOID(context);
    auto weakThis = WeakClaim(this);
    context->AddAfterLayoutTask([weakThis, mode]() {
        auto pattern = weakThis.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->UpdateCollapseButtonForDisplayMode(mode);
        // onSidebarStatusChange is intentionally NOT fired here; it only fires in the SidebarResizable + divider-drag path on state transitions.
    });
    // SIDEBAR_ADAPTABLE switches the display mode during layout; sync the
    // sidebar immersive material after layout so the TabBar material follows
    // the resolved mode (apply on entering SIDEBAR, reset on leaving it).
    context->AddAfterLayoutTask([weakThis]() {
        auto pattern = weakThis.Upgrade();
        CHECK_NULL_VOID(pattern);
        auto sideBarNode = pattern->GetSideBarNode();
        CHECK_NULL_VOID(sideBarNode);
        auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
        CHECK_NULL_VOID(sideBarPattern);
        sideBarPattern->ApplySidebarSystemMaterial();
    });
}

void TabsPattern::FireBarDisplayModeChangeEvent(TabBarDisplayMode mode)
{
    if (onBarDisplayModeChangeEvent_) {
        onBarDisplayModeChangeEvent_(mode);
    }
}

void TabsPattern::FireSidebarStatusChangeEvent(TabsSidebarStatus status)
{
    if (onSidebarStatusChangeEvent_) {
        onSidebarStatusChangeEvent_(status);
    }
}

float TabsPattern::GetSideBarActualWidthPx() const
{
    // Priority 1: realSideBarWidthPx_ updated on drag before geometry catches up.
    if (realSideBarWidthPx_.has_value() && realSideBarWidthPx_.value() > 0.0f) {
        return realSideBarWidthPx_.value();
    }
    // Priority 2: sidebar geometry width (post-layout).
    if (sideBarNode_) {
        auto sideBarGeo = sideBarNode_->GetGeometryNode();
        if (sideBarGeo) {
            float w = sideBarGeo->GetFrameSize().Width();
            if (w > 0.0f) {
                return w;
            }
        }
    }
    return 0.0f;
}

TabsSidebarStatus TabsPattern::EvaluateSidebarStatus()
{
    // HIDDEN is bound solely to isCollapsed_ (button-click or 20vp auto-collapse), NOT width==0. Only the sidebarResizable path calls this.
    if (sideBarNode_) {
        auto sideBarPattern = sideBarNode_->GetPattern<TabsSideBarPattern>();
        if (sideBarPattern && sideBarPattern->IsCollapsed()) {
            return TabsSidebarStatus::HIDDEN;
        }
    }
    // COLLAPSED only at the 96vp breakpoint regardless of the user's minSidebarWidth (min=200 dragged to 200 is EXPANDED). minSideBarWidth_ > 0 guards the never-dragged initial state (-1.0f).
    if (realSideBarWidthPx_.has_value() && minSideBarWidth_ > 0.0f) {
        float collapseBreakpointPx = static_cast<float>(DEFAULT_RESIZABLE_MIN_SIDEBAR_WIDTH.ConvertToPx());
        if (NearEqual(realSideBarWidthPx_.value(), collapseBreakpointPx)) {
            return TabsSidebarStatus::COLLAPSED;
        }
    }
    // Priority 3: EXPANDED (never dragged, or width != 96vp).
    return TabsSidebarStatus::EXPANDED;
}

bool TabsPattern::ShouldFireSidebarStatusChange() const
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(host, false);
    auto property = host->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, false);
    if (!property->GetSidebarResizableValue(false)) {
        return false;
    }
    // Use the current display mode, not the static barLayoutStyle: SIDEBAR_ADAPTABLE is BOTTOMTABBAR in portrait (no sidebar), so the callback must not fire there.
    return GetActiveBarDisplayMode() == TabBarDisplayMode::SIDEBAR;
}

void TabsPattern::NotifySidebarStatusChange()
{
    auto status = EvaluateSidebarStatus();
    // Only fire on enum state change, not on every drag frame.
    if (lastSidebarStatus_.has_value() && lastSidebarStatus_.value() == status) {
        return;
    }
    lastSidebarStatus_ = status;
    FireSidebarStatusChangeDeferred(status);
}

void TabsPattern::FireSidebarStatusChangeDeferred(TabsSidebarStatus status)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContext();
    CHECK_NULL_VOID(context);
    // Defer the JS callback to after layout to avoid reentry during a layout pass.
    context->AddAfterLayoutTask([weakThis = WeakClaim(this), status]() {
        auto pattern = weakThis.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->FireSidebarStatusChangeEvent(status);
    });
}

void TabsPattern::OnAfterModifyDone()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto inspectorId = host->GetInspectorId().value_or("");
    if (inspectorId.empty()) {
        return;
    }
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    auto index = property->GetIndexValue(0);
    auto tabBarText = GetTabBarTextByIndex(index);
#ifndef CROSS_PLATFORM
    Recorder::NodeDataCache::Get().PutMultiple(host, inspectorId, tabBarText, index);
#endif
}

void TabsPattern::SetOnIndexChangeEvent(std::function<void(const BaseEventInfo*)>&& event)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);

    ChangeEvent changeEvent([weak = WeakClaim(this), jsEvent = std::move(event)](int32_t index) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        auto tabsNode = AceType::DynamicCast<TabsNode>(pattern->GetHost());
        CHECK_NULL_VOID(tabsNode);
        auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
        CHECK_NULL_VOID(tabBarNode);
        auto tabBarPattern = tabBarNode->GetPattern<TabBarPattern>();
        CHECK_NULL_VOID(tabBarPattern);
        if (tabBarPattern->IsMaskAnimationExecuted()) {
            return;
        }

        /* js callback */
        if (jsEvent) {
            TabContentChangeEvent eventInfo(index);
            jsEvent(&eventInfo);
        }
    });

    if (onIndexChangeEvent_) {
        (*onIndexChangeEvent_).swap(changeEvent);
    } else {
        onIndexChangeEvent_ = std::make_shared<ChangeEvent>(changeEvent);
        auto eventHub = swiperNode->GetEventHub<SwiperEventHub>();
        CHECK_NULL_VOID(eventHub);
        eventHub->AddOnChangeEvent(onIndexChangeEvent_);
    }
}

std::string TabsPattern::ProvideRestoreInfo()
{
    auto jsonObj = JsonUtil::Create(true);
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(tabsNode, "");
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_RETURN(tabBarNode, "");
    auto tabBarPattern = tabBarNode->GetPattern<TabBarPattern>();
    CHECK_NULL_RETURN(tabBarPattern, "");
    return tabBarPattern->ProvideRestoreInfo();
}

void TabsPattern::OnRestoreInfo(const std::string& restoreInfo)
{
    auto info = JsonUtil::ParseJsonString(restoreInfo);
    if (!info->IsValid() || !info->IsObject()) {
        return;
    }
    auto jsonIsOn = info->GetValue("Index");
    auto tabsLayoutProperty = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsLayoutProperty);
    CHECK_NULL_VOID(jsonIsOn);
    tabsLayoutProperty->UpdateIndexSetByUser(jsonIsOn->GetInt());
}

void TabsPattern::AddInnerOnGestureRecognizerJudgeBegin(GestureRecognizerJudgeFunc&& gestureRecognizerJudgeFunc)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto gestureHub = swiperNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);
    gestureHub->SetOnGestureRecognizerJudgeBegin(std::move(gestureRecognizerJudgeFunc));
    gestureHub->SetInnerNodeGestureRecognizerJudge(true);
}

void TabsPattern::RecoverInnerOnGestureRecognizerJudgeBegin()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto gestureHub = swiperNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);
    gestureHub->SetOnGestureRecognizerJudgeBegin(nullptr);
    gestureHub->SetInnerNodeGestureRecognizerJudge(false);
}

void TabsPattern::AddInnerShouldBuiltInRecognizerParallelWith(ShouldBuiltInRecognizerParallelWithFunc&& parallelFunc)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto gestureHub = swiperNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);
    gestureHub->SetShouldBuildinRecognizerParallelWithFunc(std::move(parallelFunc));
}

namespace {
RefPtr<FocusHub> GetSideBarFocusHub(const RefPtr<FrameNode>& sideBarNode)
{
    CHECK_NULL_RETURN(sideBarNode, nullptr);
    return sideBarNode->GetFocusHub();
}

// Whether the sidebar is placed on the physical left edge (LTR + START or RTL + END).
bool IsSidebarOnLeft(const RefPtr<TabsLayoutProperty>& property)
{
    CHECK_NULL_RETURN(property, true);
    auto sideBarPosition = property->GetSidebarPositionValue(BarPosition::START);
    bool isRTL = property->GetNonAutoLayoutDirection() == TextDirection::RTL;
    return (!isRTL && sideBarPosition == BarPosition::START) ||
        (isRTL && sideBarPosition == BarPosition::END);
}
} // namespace

ScopeFocusAlgorithm TabsPattern::GetScopeFocusAlgorithm()
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, {});
    bool isVertical = true;
    if (property->GetAxis().has_value()) {
        isVertical = property->GetAxis().value() == Axis::HORIZONTAL;
    }
    return ScopeFocusAlgorithm(isVertical, true, ScopeType::OTHERS,
        [wp = WeakClaim(this)](
            FocusStep step, const WeakPtr<FocusHub>& currFocusNode, WeakPtr<FocusHub>& nextFocusNode) -> bool {
            auto tabs = wp.Upgrade();
            if (tabs) {
                nextFocusNode = tabs->GetNextFocusNode(step, currFocusNode);
            }
            return nextFocusNode.Upgrade() != currFocusNode.Upgrade();
        });
}

WeakPtr<FocusHub> TabsPattern::GetNextFocusNodeInSideBarMode(FocusStep step, const RefPtr<FocusHub>& curFocusNode,
    const RefPtr<FocusHub>& swiperFocusNode, const RefPtr<TabsLayoutProperty>& property, bool& handled)
{
    auto sideBarFocusNode = GetSideBarFocusHub(GetSideBarNode());
    if (!sideBarFocusNode) {
        handled = false;
        return nullptr;
    }
    // The sidebar exists: this handler owns the transfer decision from here on, so the caller
    // must not fall back to the legacy (hidden) TabBar logic.
    handled = true;
    auto sideBarPosition = property->GetSidebarPositionValue(BarPosition::START);
    auto isRTL = property->GetNonAutoLayoutDirection() == TextDirection::RTL;
    auto curFrameName = curFocusNode->GetFrameName();
    if (curFrameName == TABS_SIDE_BAR_TAG) {
        // The sidebar is always a left/right panel, so only the horizontal direction matters.
        if (sideBarPosition == BarPosition::START) {
            if (step == FocusStep::TAB || (isRTL ? step == FocusStep::LEFT : step == FocusStep::RIGHT)) {
                return AceType::WeakClaim(AceType::RawPtr(swiperFocusNode));
            }
        } else {
            if (step == FocusStep::SHIFT_TAB || (isRTL ? step == FocusStep::RIGHT : step == FocusStep::LEFT)) {
                return AceType::WeakClaim(AceType::RawPtr(swiperFocusNode));
            }
        }
    } else if (curFrameName == V2::SWIPER_ETS_TAG) {
        // The sidebar is always a left/right panel, so only the horizontal direction matters.
        if (sideBarPosition == BarPosition::START) {
            if (step == FocusStep::SHIFT_TAB || (isRTL ? step == FocusStep::RIGHT : step == FocusStep::LEFT)) {
                return AceType::WeakClaim(AceType::RawPtr(sideBarFocusNode));
            }
        } else {
            if (step == FocusStep::TAB || (isRTL ? step == FocusStep::LEFT : step == FocusStep::RIGHT)) {
                return AceType::WeakClaim(AceType::RawPtr(sideBarFocusNode));
            }
        }
        if (step == FocusStep::LEFT_END || step == FocusStep::RIGHT_END || step == FocusStep::UP_END ||
            step == FocusStep::DOWN_END) {
            return AceType::WeakClaim(AceType::RawPtr(swiperFocusNode));
        }
    }
    // The TabBar is hidden in sidebar mode, so never transfer focus to it.
    return nullptr;
}

WeakPtr<FocusHub> TabsPattern::GetNextFocusNode(FocusStep step, const WeakPtr<FocusHub>& currentFocusNode)
{
    auto curFocusNode = currentFocusNode.Upgrade();
    CHECK_NULL_RETURN(curFocusNode, nullptr);

    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, nullptr);
    auto axis = property->GetAxis().value_or(Axis::HORIZONTAL);
    auto tabBarPosition = property->GetTabBarPosition().value_or(BarPosition::START);
    auto isRTL = property->GetNonAutoLayoutDirection() == TextDirection::RTL;

    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(tabsNode, nullptr);
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_RETURN(tabBarNode, nullptr);
    auto tabBarFocusNode = tabBarNode->GetFocusHub();
    CHECK_NULL_RETURN(tabBarFocusNode, nullptr);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, nullptr);
    auto swiperFocusNode = swiperNode->GetFocusHub();
    CHECK_NULL_RETURN(swiperFocusNode, nullptr);

    // In sidebar display mode the TabBar is hidden and the sidebar scope takes its place
    // in the Tabs focus chain, so transfer focus between the sidebar and the Swiper.
    if (GetActiveBarDisplayMode() == TabBarDisplayMode::SIDEBAR) {
        bool handled = false;
        auto sideBarNext = GetNextFocusNodeInSideBarMode(step, curFocusNode, swiperFocusNode, property, handled);
        if (handled) {
            return sideBarNext;
        }
    }

    if (curFocusNode->GetFrameName() == TAB_BAR_ETS_TAG) {
        if (tabBarPosition == BarPosition::START) {
            if (step == FocusStep::TAB || (axis == Axis::HORIZONTAL && step == FocusStep::DOWN) ||
                (axis == Axis::VERTICAL && (isRTL ? step == FocusStep::LEFT : step == FocusStep::RIGHT))) {
                return AceType::WeakClaim(AceType::RawPtr(swiperFocusNode));
            }
        } else {
            if (step == FocusStep::SHIFT_TAB || (axis == Axis::HORIZONTAL && step == FocusStep::UP) ||
                (axis == Axis::VERTICAL && (isRTL ? step == FocusStep::RIGHT : step == FocusStep::LEFT))) {
                return AceType::WeakClaim(AceType::RawPtr(swiperFocusNode));
            }
        }
    } else if (curFocusNode->GetFrameName() == V2::SWIPER_ETS_TAG) {
        if (tabBarPosition == BarPosition::START) {
            if (step == FocusStep::SHIFT_TAB || (axis == Axis::HORIZONTAL && step == FocusStep::UP) ||
                (axis == Axis::VERTICAL && (isRTL ? step == FocusStep::RIGHT : step == FocusStep::LEFT))) {
                return AceType::WeakClaim(AceType::RawPtr(tabBarFocusNode));
            }
        } else {
            if (step == FocusStep::TAB || (axis == Axis::HORIZONTAL && step == FocusStep::DOWN) ||
                (axis == Axis::VERTICAL && (isRTL ? step == FocusStep::LEFT : step == FocusStep::RIGHT))) {
                return AceType::WeakClaim(AceType::RawPtr(tabBarFocusNode));
            }
        }
        if (step == FocusStep::LEFT_END || step == FocusStep::RIGHT_END || step == FocusStep::UP_END ||
            step == FocusStep::DOWN_END) {
            return AceType::WeakClaim(AceType::RawPtr(swiperFocusNode));
        }
    }
    return nullptr;
}

void TabsPattern::InitFocusEvent()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto focusHub = host->GetFocusHub();
    CHECK_NULL_VOID(focusHub);

    auto getNextFocusNodeFunc = [weak = WeakClaim(this)](
                                    FocusReason reason, FocusIntension intension) -> RefPtr<FocusHub> {
        if (reason != FocusReason::FOCUS_TRAVEL) {
            return nullptr;
        }
        auto pattern = weak.Upgrade();
        CHECK_NULL_RETURN(pattern, nullptr);
        return pattern->GetCurrentFocusNode(intension);
    };
    focusHub->SetOnGetNextFocusNodeFunc(getNextFocusNodeFunc);
}

RefPtr<FocusHub> TabsPattern::GetCurrentFocusNodeInSideBarMode(FocusIntension intension,
    const RefPtr<FocusHub>& sideBarFocusHub, const RefPtr<FocusHub>& swiperFocusHub,
    const RefPtr<TabsLayoutProperty>& property)
{
    // The sidebar is always a left/right panel, so the axis is always vertical here.
    // first/last follow the logical order (sidebarPosition), independent of RTL.
    auto sideBarPosition = property->GetSidebarPositionValue(BarPosition::START);
    auto firstFocusHub = sideBarPosition == BarPosition::START ? sideBarFocusHub : swiperFocusHub;
    auto lastFocusHub = sideBarPosition == BarPosition::START ? swiperFocusHub : sideBarFocusHub;
    if (intension == FocusIntension::TAB || intension == FocusIntension::SELECT ||
        intension == FocusIntension::HOME) {
        return firstFocusHub;
    } else if (intension == FocusIntension::SHIFT_TAB || intension == FocusIntension::END) {
        return lastFocusHub;
    }
    if (intension == FocusIntension::DOWN || intension == FocusIntension::UP) {
        return firstFocusHub;
    }
    // LEFT/RIGHT are physical directions: land on the region the focus comes from.
    // IsSidebarOnLeft resolves sidebarPosition together with RTL to the physical left edge.
    bool sideBarOnLeft = IsSidebarOnLeft(property);
    if (intension == FocusIntension::LEFT) {
        return sideBarOnLeft ? swiperFocusHub : sideBarFocusHub;
    } else if (intension == FocusIntension::RIGHT) {
        return sideBarOnLeft ? sideBarFocusHub : swiperFocusHub;
    }
    return nullptr;
}

RefPtr<FocusHub> TabsPattern::GetCurrentFocusNode(FocusIntension intension)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(tabsNode, nullptr);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_RETURN(swiperNode, nullptr);
    auto swiperFocusHub = swiperNode->GetFocusHub();
    CHECK_NULL_RETURN(swiperFocusHub, nullptr);

    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, nullptr);
    // In sidebar display mode the TabBar is hidden; the sidebar scope takes its place in the
    // Tabs focus chain. Its own algorithm decides which sidebar region gets the focus.
    if (GetActiveBarDisplayMode() == TabBarDisplayMode::SIDEBAR) {
        auto sideBarFocusHub = GetSideBarFocusHub(GetSideBarNode());
        if (sideBarFocusHub) {
            return GetCurrentFocusNodeInSideBarMode(intension, sideBarFocusHub, swiperFocusHub, property);
        }
    }
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_RETURN(tabBarNode, nullptr);
    auto tabBarFocusHub = tabBarNode->GetFocusHub();
    CHECK_NULL_RETURN(tabBarFocusHub, nullptr);
    if (!tabBarFocusHub->GetFocusable()) {
        return nullptr;
    }
    auto axis = property->GetAxis().value_or(Axis::HORIZONTAL);
    auto barPosition = property->GetTabBarPosition().value_or(BarPosition::START);
    auto isRTL = property->GetNonAutoLayoutDirection() == TextDirection::RTL;

    auto focusFirstNodeIntension = intension == FocusIntension::TAB || intension == FocusIntension::SELECT ||
                                   intension == FocusIntension::HOME;
    auto focusLastNodeIntension = intension == FocusIntension::SHIFT_TAB || intension == FocusIntension::END;
    auto firstFocusHub = barPosition == BarPosition::START ? tabBarFocusHub : swiperFocusHub;
    auto lastFocusHub = barPosition == BarPosition::START ? swiperFocusHub : tabBarFocusHub;
    if (focusFirstNodeIntension) {
        return firstFocusHub;
    } else if (focusLastNodeIntension) {
        return lastFocusHub;
    } else if (axis == Axis::HORIZONTAL) {
        if (intension == FocusIntension::DOWN || intension == FocusIntension::LEFT ||
            intension == FocusIntension::RIGHT) {
            return firstFocusHub;
        } else if (intension == FocusIntension::UP) {
            return lastFocusHub;
        }
    } else {
        if (intension == FocusIntension::DOWN || intension == FocusIntension::UP) {
            return firstFocusHub;
        } else if (intension == FocusIntension::LEFT) {
            return (isRTL ? barPosition == BarPosition::END : barPosition == BarPosition::START) ? swiperFocusHub
                                                                                                 : tabBarFocusHub;
        } else if (intension == FocusIntension::RIGHT) {
            return (isRTL ? barPosition == BarPosition::END : barPosition == BarPosition::START) ? tabBarFocusHub
                                                                                                 : swiperFocusHub;
        }
    }
    return nullptr;
}

void TabsPattern::InitAccessibilityZIndex()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabsLayoutProperty = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsLayoutProperty);
    BarPosition barPosition = tabsLayoutProperty->GetTabBarPositionValue(BarPosition::START);
    if (barPosition != barPosition_) {
        auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
        CHECK_NULL_VOID(swiperNode);
        auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
        CHECK_NULL_VOID(tabBarNode);
        auto swiperAccessibilityProperty = swiperNode->GetAccessibilityProperty<NG::AccessibilityProperty>();
        CHECK_NULL_VOID(swiperAccessibilityProperty);
        auto tabBarAccessibilityProperty = tabBarNode->GetAccessibilityProperty<NG::AccessibilityProperty>();
        CHECK_NULL_VOID(tabBarAccessibilityProperty);
        if (barPosition == BarPosition::START) {
            swiperAccessibilityProperty->SetAccessibilityZIndex(1);
            tabBarAccessibilityProperty->SetAccessibilityZIndex(0);
        } else {
            swiperAccessibilityProperty->SetAccessibilityZIndex(0);
            tabBarAccessibilityProperty->SetAccessibilityZIndex(1);
        }
        barPosition_ = barPosition;
    }
}

void TabsPattern::BeforeCreateLayoutWrapper()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBarNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto tabsLayoutProperty = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsLayoutProperty);
    if (isInit_) {
        std::string result;
        if (GetRestoreInfo(result)) {
            auto info = JsonUtil::ParseJsonString(result);
            auto index = info->GetInt64("index");
            auto layoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
            CHECK_NULL_VOID(layoutProperty);
            layoutProperty->UpdateIndexSetByUser(index);
        }
    }
    UpdateIndex(tabsNode, tabBarNode, swiperNode, tabsLayoutProperty);

    if (isInit_) {
        auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
        CHECK_NULL_VOID(swiperPattern);
        swiperPattern->SetOnHiddenChangeForParent();
        auto parent = tabsNode->GetAncestorNodeOfFrame(false);
        CHECK_NULL_VOID(parent);
        while (parent && parent->GetTag() != NAVDESTINATION_VIEW_ETS_TAG) {
            parent = parent->GetAncestorNodeOfFrame(false);
        }
        if (!parent) {
            auto willShowIndex = tabsLayoutProperty->GetIndex().value_or(0);
            swiperPattern->FireSelectedEvent(-1, willShowIndex);
            swiperPattern->FireWillShowEvent(willShowIndex);
            HandleTabChangeWhenChildrenUpdated(true, swiperNode->TotalChildCount(), willShowIndex);
        }
        isInit_ = false;
    }

    auto childrenUpdated = swiperNode->GetChildrenUpdated() != -1;
    if (childrenUpdated) {
        HandleChildrenUpdated(swiperNode, tabBarNode);

        auto tabBarPattern = tabBarNode->GetPattern<TabBarPattern>();
        CHECK_NULL_VOID(tabBarPattern);
        auto index = tabsLayoutProperty->GetIndexValue(0);
        auto tabContentNum = swiperNode->TotalChildCount();
        if (index >= tabContentNum) {
            index = 0;
        }
        UpdateSelectedState(swiperNode, tabBarPattern, tabsLayoutProperty, index);
        HandleTabChangeWhenChildrenUpdated(false, tabContentNum, index);
    }
}

bool TabsPattern::OnDirtyLayoutWrapperSwap(const RefPtr<LayoutWrapper>& dirty, const DirtySwapConfig& config)
{
    if (sideBarDividerNode_ && sideBarNode_) {
        AddDividerHotZoneRect();
    }
    return false;
}

void TabsPattern::UpdateIndex(const RefPtr<FrameNode>& tabsNode, const RefPtr<FrameNode>& tabBarNode,
    const RefPtr<FrameNode>& swiperNode, const RefPtr<TabsLayoutProperty>& tabsLayoutProperty)
{
    if (!tabsLayoutProperty->GetIndexSetByUser().has_value()) {
        return;
    }
    auto tabsPattern = tabsNode->GetPattern<TabsPattern>();
    CHECK_NULL_VOID(tabsPattern);
    auto tabBarPattern = tabBarNode->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    auto indexSetByUser = tabsLayoutProperty->GetIndexSetByUser().value();
    auto index = indexSetByUser;
    tabsLayoutProperty->ResetIndexSetByUser();
    auto tabContentNum = swiperNode->TotalChildCount();
    if (index >= tabContentNum) {
        index = 0;
    }
    if (!tabsLayoutProperty->GetIndex().has_value()) {
        UpdateSelectedState(swiperNode, tabBarPattern, tabsLayoutProperty, index);
        tabsLayoutProperty->UpdateIndex(indexSetByUser < 0 ? 0 : indexSetByUser);
    } else {
        auto preIndex = tabsLayoutProperty->GetIndex().value();
        if (preIndex == index || index < 0) {
            return;
        }
        if (tabsPattern->GetInterceptStatus()) {
            auto ret = tabsPattern->OnContentWillChange(preIndex, index);
            if (ret.has_value() && !ret.value()) {
                return;
            }
        }
#ifndef CROSS_PLATFORM
        auto pipeline = swiperNode->GetContext();
        auto manager = pipeline ? pipeline->GetContentChangeManager() : nullptr;
        if (manager) {
            manager->OnSwiperChangeStart(swiperNode, true);
        }
#endif
        AceAsyncTraceBeginCommercial(0, APP_TABS_NO_ANIMATION_SWITCH);
        tabBarPattern->SetMaskAnimationByCreate(true);
        UpdateSelectedState(swiperNode, tabBarPattern, tabsLayoutProperty, index);
    }
}

void TabsPattern::SetAnimateMode(TabAnimateMode mode)
{
    animateMode_ = mode;
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    swiperPattern->SetJumpAnimationMode(mode);
}

/**
 * @brief Handles the update of children in the TabsPattern component.
 *
 * This function is responsible for updating the children of the TabsPattern component,
 * specifically the swiperNode and tabBarNode. It performs the following steps:
 * 1. Creates a map of tabBarItems using the tabBarItemNodes from the tabBarNode.
 * 2. Traverses the tree of UINodes starting from the swiperNode using a stack.
 * 3. For each UINode, if it is an instance of TabContentNode, it retrieves the corresponding
 *    tabBarItem from the tabBarItems map and moves it to position 0.
 * 4. Continues traversing the tree by pushing the children of the current UINode onto the stack.
 *
 * @param swiperNode The FrameNode representing the swiper component.
 * @param tabBarNode The FrameNode representing the tab bar component.
 */
void TabsPattern::HandleChildrenUpdated(const RefPtr<FrameNode>& swiperNode, const RefPtr<FrameNode>& tabBarNode)
{
    std::map<int32_t, RefPtr<FrameNode>> tabBarItems;
    for (const auto& tabBarItemNode : tabBarNode->GetChildren()) {
        CHECK_NULL_VOID(tabBarItemNode);
        auto tabBarItemFrameNode = AceType::DynamicCast<FrameNode>(tabBarItemNode);
        CHECK_NULL_VOID(tabBarItemFrameNode);
        tabBarItems[tabBarItemFrameNode->GetId()] = tabBarItemFrameNode;
    }
    std::stack<RefPtr<UINode>> stack;
    stack.push(swiperNode);
    while (!stack.empty()) {
        auto parent = stack.top();
        stack.pop();
        if (AceType::InstanceOf<TabContentNode>(parent)) {
            auto tabContentNode = AceType::DynamicCast<TabContentNode>(parent);
            auto tabBarItem = tabBarItems[tabContentNode->GetTabBarItemId()];
            CHECK_NULL_VOID(tabBarItem);
            tabBarItem->MovePosition(0);
            continue;
        }
        for (const auto& child : parent->GetChildren()) {
            stack.push(child);
        }
    }

    auto tabBarPattern = tabBarNode->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    tabBarPattern->AdjustTabBarInfo();
}

/**
 * @brief Update selected state.
 *
 * This function is responsible for updating the indicator, text color, font weight, image color,
 * and index of the tab bar and swiper nodes when updating children or creating a tab.
 *
 * @param swiperNode The node representing the swiper.
 * @param tabBarPattern The pattern for the tab bar.
 * @param tabsLayoutProperty The layout property for the tabs.
 * @param index The index of the tab being created.
 */
void TabsPattern::UpdateSelectedState(const RefPtr<FrameNode>& swiperNode, const RefPtr<TabBarPattern>& tabBarPattern,
    const RefPtr<TabsLayoutProperty>& tabsLayoutProperty, int index)
{
    if (index < 0) {
        index = 0;
    }
    tabBarPattern->UpdateIndicator(index);
    tabBarPattern->ResetIndicatorAnimationState();
    tabBarPattern->UpdateSubTabBoard(index);
    tabBarPattern->UpdateTextColorAndFontWeight(index);
    tabBarPattern->AdjustSymbolStats(index);
    tabBarPattern->UpdateImageColor(index);
    tabBarPattern->UpdateVibrancyModeForIndex(index);
    CHECK_NULL_VOID(swiperNode);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    if (!swiperPattern->IsInFastAnimation()) {
        auto swiperLayoutProperty = swiperNode->GetLayoutProperty<SwiperLayoutProperty>();
        CHECK_NULL_VOID(swiperLayoutProperty);
        swiperLayoutProperty->UpdateIndex(index);
        auto prevIndex = tabsLayoutProperty->GetIndex().value_or(0);
        if (prevIndex != index && index >= 0) {
            swiperPattern->SetCustomAnimationPrevIndex(prevIndex);
        }
    }
    tabsLayoutProperty->UpdateIndex(index);
}

void TabsPattern::SetOnUnselectedEvent(std::function<void(const BaseEventInfo*)>&& event)
{
    ChangeEvent unselectedEvent([jsEvent = std::move(event)](int32_t index) {
        /* js callback */
        if (jsEvent) {
            TabContentChangeEvent eventInfo(index);
            jsEvent(&eventInfo);
        }
    });
    if (unselectedEvent_) {
        (*unselectedEvent_).swap(unselectedEvent);
    } else {
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        auto tabsNode = AceType::DynamicCast<TabsNode>(host);
        CHECK_NULL_VOID(tabsNode);
        auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
        CHECK_NULL_VOID(swiperNode);
        auto eventHub = swiperNode->GetEventHub<SwiperEventHub>();
        CHECK_NULL_VOID(eventHub);
        unselectedEvent_ = std::make_shared<ChangeEvent>(std::move(unselectedEvent));
        eventHub->AddOnUnselectedEvent(unselectedEvent_);
    }
}

void TabsPattern::SetOnContentDidScroll(ContentDidScrollEvent&& onContentDidScroll)
{
    onContentDidScroll_ = std::make_shared<ContentDidScrollEvent>(onContentDidScroll);

    auto toSwiperCallback = [weakThis = WeakPtr<TabsPattern>(AceType::Claim(this))](
                                int32_t selectedIndex, int32_t index, float position, float mainAxisLength) mutable {
        auto tabsPattern = weakThis.Upgrade();
        CHECK_NULL_VOID(tabsPattern);
        auto host = tabsPattern->GetHost();
        CHECK_NULL_VOID(host);
        auto tabsNode = AceType::DynamicCast<TabsNode>(host);
        CHECK_NULL_VOID(tabsNode);
        auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
        CHECK_NULL_VOID(swiperNode);
        auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
        CHECK_NULL_VOID(swiperPattern);
        auto swiperController = swiperPattern->GetSwiperController();
        CHECK_NULL_VOID(swiperController);
        const auto& turnPageRateCallback = swiperController->GetTurnPageRateCallback();
        if (swiperPattern->IsTranslateAnimationRunning() && turnPageRateCallback) {
            auto swipingIndexAndRate = swiperPattern->GetIndicatorProgress();
            if (!NearZero(swipingIndexAndRate.second)) {
                turnPageRateCallback(swipingIndexAndRate.first, swipingIndexAndRate.second);
            }
        }
        auto event = *tabsPattern->onContentDidScroll_;
        if (event) {
            event(selectedIndex, index, position, mainAxisLength);
        }
    };

    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto tabsNode = AceType::DynamicCast<TabsNode>(host);
    CHECK_NULL_VOID(tabsNode);
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    swiperPattern->SetOnContentDidScroll(std::move(toSwiperCallback));
}

void TabsPattern::OnColorConfigurationUpdate()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto tabsNode = AceType::DynamicCast<TabsNode>(host);
    CHECK_NULL_VOID(tabsNode);
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBarNode);
    auto theme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(theme);
    auto tabsLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsLayoutProperty);
    if (!tabsLayoutProperty->HasDividerColorSetByUser() || !tabsLayoutProperty->GetDividerColorSetByUserValue()) {
        auto currentDivider = tabsLayoutProperty->GetDivider().value_or(TabsItemDivider());
        currentDivider.color = theme->GetDividerColor();
        tabsLayoutProperty->UpdateDivider(currentDivider);
        auto dividerFrameNode = AceType::DynamicCast<FrameNode>(tabsNode->GetDivider());
        CHECK_NULL_VOID(dividerFrameNode);
        auto dividerRenderProperty = dividerFrameNode->GetPaintProperty<DividerRenderProperty>();
        CHECK_NULL_VOID(dividerRenderProperty);
        dividerRenderProperty->UpdateDividerColor(currentDivider.color);
    }
    // Sync divider/background to the sidebar on color configuration update.
    UpdateSideBarAttributes();
}

void TabsPattern::OnColorModeChange(uint32_t colorMode)
{
    CHECK_NULL_VOID(SystemProperties::ConfigChangePerform());
    Pattern::OnColorModeChange(colorMode);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto tabsNode = AceType::DynamicCast<TabsNode>(host);
    CHECK_NULL_VOID(tabsNode);
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBarNode);
    auto theme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_VOID(theme);
    auto tabsLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsLayoutProperty);

    if (!tabsLayoutProperty->HasDividerColorSetByUser() || !tabsLayoutProperty->GetDividerColorSetByUserValue()) {
        auto currentDivider = tabsLayoutProperty->GetDivider().value_or(TabsItemDivider());
        currentDivider.color = theme->GetDividerColor();
        auto dividerFrameNode = AceType::DynamicCast<FrameNode>(tabsNode->GetDivider());
        CHECK_NULL_VOID(dividerFrameNode);
        auto dividerRenderProperty = dividerFrameNode->GetPaintProperty<DividerRenderProperty>();
        CHECK_NULL_VOID(dividerRenderProperty);
        dividerRenderProperty->UpdateDividerColor(currentDivider.color);
    }
    UpdateBackBlurStyle(tabBarNode);
    // Re-apply the MiniBar substrate: it reads theme-dependent colors that
    // change with the color mode.
    if (miniBarHandler_) {
        miniBarHandler_->SetupMiniBarSubstrate();
    }
    UpdateBgMaskNode();
    if (isFloatingTopBar_) {
        UpdateTopBgMaskNode();
    }
    tabBarNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    // Sync divider color and background blur style to the sidebar on color mode change.
    UpdateSideBarAttributes();
}

bool TabsPattern::OnThemeScopeUpdate(int32_t themeScopeId)
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    if (!host->GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWENTY_SIX)) {
        return false;
    }

    auto tabsNode = AceType::DynamicCast<TabsNode>(host);
    CHECK_NULL_RETURN(tabsNode, false);
    auto theme = host->GetTheme<TabTheme>(true);
    CHECK_NULL_RETURN(theme, false);
    auto tabsLayoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(tabsLayoutProperty, false);
    if (!tabsLayoutProperty->HasDividerColorSetByUser() || !tabsLayoutProperty->GetDividerColorSetByUserValue()) {
        auto currentDivider = tabsLayoutProperty->GetDivider().value_or(TabsItemDivider());
        currentDivider.color = theme->GetDividerColor();
        auto dividerFrameNode = AceType::DynamicCast<FrameNode>(tabsNode->GetDivider());
        CHECK_NULL_RETURN(dividerFrameNode, false);
        auto dividerRenderProperty = dividerFrameNode->GetPaintProperty<DividerRenderProperty>();
        CHECK_NULL_RETURN(dividerRenderProperty, false);
        dividerRenderProperty->UpdateDividerColor(currentDivider.color);
    }
    UpdateBgMaskNode();
    if (isFloatingTopBar_) {
        UpdateTopBgMaskNode();
    }
    // Sync divider/background to the sidebar on theme scope update.
    UpdateSideBarAttributes();
    return false;
}

void TabsPattern::UpdateBackBlurStyle(const RefPtr<FrameNode>& tabBarNode)
{
    auto target = tabBarNode->GetRenderContext();
    CHECK_NULL_VOID(target);
    if (target->GetBackBlurStyle().has_value()) {
        BlurStyleOption styleOption = target->GetBackBlurStyle().value();
        target->UpdateBackBlurStyle(styleOption);
    }
}

bool TabsPattern::GetTargetIndex(const std::string& command, int32_t& targetIndex)
{
    auto json = JsonUtil::ParseJsonString(command);
    if (!json || !json->IsValid() || !json->IsObject()) {
        return false;
    }
    auto cmdValue = json->GetString("cmd");
    if (cmdValue != "changeIndex") {
        TAG_LOGW(AceLogTag::ACE_TABS, "Invalid command");
        return false;
    }

    auto paramJson = json->GetValue("params");
    if (!paramJson || !paramJson->IsObject()) {
        return false;
    }
    if (!paramJson->Contains("index") || !paramJson->GetValue("index")->IsString()) {
        TAG_LOGE(AceLogTag::ACE_TABS, "Invalid or missing index parameter");
        return false;
    }
    auto originIndex = paramJson->GetString("index");
    targetIndex = StringUtils::StringToInt(originIndex);
    return true;
}

CommandResult TabsPattern::OnInjectionEventWithResult(const std::string& command)
{
    return ConvertLegacyInjectionEventResult(command, { "changeIndex" }, CommandErrorType::EXECUTE_FAIL);
}

int32_t TabsPattern::OnInjectionEvent(const std::string& command)
{
    int32_t targetIndex = 0;
    if (!GetTargetIndex(command, targetIndex)) {
        return RET_FAILED;
    }
    auto host = GetHost();
    CHECK_NULL_RETURN(host, RET_FAILED);
    auto tabsNode = AceType::DynamicCast<TabsNode>(host);
    CHECK_NULL_RETURN(tabsNode, RET_FAILED);
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_RETURN(tabBarNode, RET_FAILED);
    auto tabBarPattern = tabBarNode->GetPattern<TabBarPattern>();
    CHECK_NULL_RETURN(tabBarPattern, RET_FAILED);
    tabBarPattern->ChangeIndex(targetIndex);
    return RET_SUCCESS;
}
 	 
void TabsPattern::DumpInfo()
{
    DumpLog::GetInstance().AddDesc(std::string("isBindonContentDidScroll: ")
            .append((onContentDidScroll_ && *onContentDidScroll_) ? "true" : "false"));
    // animationDuration: the user-set tab-switch animation duration (ms). Read-only — do NOT call
    // UpdateAnimationDuration() here (it mutates animationDuration_ + SwiperPaintProperty and triggers
    // dirty when unset; DumpInfo must be an observe-only path). value_or(0) shows 0 when not explicitly
    // set (the effective default 300 is resolved at runtime, not in the dump).
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBarNode);
    auto tabBarPattern = tabBarNode->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    DumpLog::GetInstance().AddDesc(
        std::string("animationDuration: ").append(
            std::to_string(tabBarPattern->GetAnimationDuration().value_or(0))));
    // animationMode reflects TabAnimateMode. NO_ANIMATION here means the animateMode disables the
    // tab-switch animation (distinct from the AnimationCurve.NO_ANIMATION enum, which does not apply
    // to TabsController::ChangeIndex). Matches the inspector JSON 'animationMode' field.
    static auto animateModeStr = [](TabAnimateMode mode) -> const char* {
        switch (mode) {
            case TabAnimateMode::CONTENT_FIRST: return "AnimationMode.CONTENT_FIRST";
            case TabAnimateMode::ACTION_FIRST: return "AnimationMode.ACTION_FIRST";
            case TabAnimateMode::NO_ANIMATION: return "AnimationMode.NO_ANIMATION";
            case TabAnimateMode::CONTENT_FIRST_WITH_JUMP: return "AnimationMode.CONTENT_FIRST_WITH_JUMP";
            case TabAnimateMode::ACTION_FIRST_WITH_JUMP: return "AnimationMode.ACTION_FIRST_WITH_JUMP";
            default: return "AnimationMode.UNKNOWN";
        }
    };
    DumpLog::GetInstance().AddDesc(
        std::string("animationMode: ").append(animateModeStr(GetAnimateMode())));
}

RefPtr<LayoutAlgorithm> TabsPattern::CreateLayoutAlgorithm()
{
    ACE_UINODE_TRACE(GetHost());
    auto algo = MakeRefPtr<TabsLayoutAlgorithm>();

    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(tabsNode, algo);
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_RETURN(tabBarNode, algo);
    auto tabBarPattern = tabBarNode->GetPattern<TabBarPattern>();
    CHECK_NULL_RETURN(tabBarPattern, algo);

    algo->SetBarItemSize(tabBarPattern->GetChildrenSize());
    algo->SetItemIndex(tabsNode->GetItemIndex());
    algo->SetIsFloatingBar(isFloatingBar_);
    algo->SetLastFloatingBar(lastFloatingBar_);
    algo->SetIsFloatingTopBar(isFloatingTopBar_);
    algo->SetLastFloatingTopBar(lastFloatingTopBar_);
    algo->SetBarDisplayMode(currentBarDisplayMode_);
    return algo;
}

void TabsPattern::ApplyStrategyBarOverlapBlurStyle()
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    auto effectiveMode = property->GetEffectiveBarOverlapMode();
    if (effectiveMode == BarOverlapMode::STANDARD &&
        !property->HasBarOverlapMode() && !property->HasBarOverlap() && strategyEnabled_) {
        effectiveMode = BarOverlapMode::SAFE_AREA_PADDING;
    }
    computedBarOverlapMode_ = effectiveMode;
    // Only inject blur when: mode is SAFE_AREA_PADDING AND developer has NOT explicitly set
    // barOverlap (neither mode nor boolean). Developer's explicit SAFE_AREA_PADDING goes
    // through SetBarOverlapMode which already sets blur. Strategy-injected SAFE_AREA_PADDING
    // bypasses Model layer, so blur must be set here.
    if (effectiveMode != BarOverlapMode::SAFE_AREA_PADDING ||
        property->HasBarOverlapMode() || property->HasBarOverlap()) {
        return;
    }
    auto host = GetHost();
    auto tabsNode = AceType::DynamicCast<TabsNode>(host);
    CHECK_NULL_VOID(tabsNode);
    auto tabBarNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBarNode);
    auto renderContext = tabBarNode->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    if (renderContext->GetBackBlurStyle().has_value() || renderContext->GetBackgroundEffect().has_value()) {
        return;
    }
    BlurStyleOption option;
    option.blurStyle = BlurStyle::COMPONENT_THICK;
    renderContext->UpdateBackBlurStyle(option);
}

void TabsPattern::InitFloatingBar()
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    bool isBarOverlap = computedBarOverlapMode_ == BarOverlapMode::STACK ||
        computedBarOverlapMode_ == BarOverlapMode::SAFE_AREA_PADDING;
    bool isHorizontal = property->GetAxis().value_or(Axis::HORIZONTAL) == Axis::HORIZONTAL;
    bool isBarPositionEnd = property->GetTabBarPosition().value_or(BarPosition::START) == BarPosition::END;
    bool isFloatingStyle = property->HasBarFloatingStyle();
    auto barLayoutStyle = property->GetBarLayoutStyleValue(TabBarLayoutStyle::BOTTOM);

    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);

    lastFloatingBar_ = isFloatingBar_;
    lastFloatingTopBar_ = isFloatingTopBar_;

    bool shouldBottomFloating = isBarOverlap && isHorizontal && isBarPositionEnd && isFloatingStyle &&
        barLayoutStyle != TabBarLayoutStyle::TOP;
    bool shouldTopFloating = isHorizontal && barLayoutStyle == TabBarLayoutStyle::TOP;

    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    auto renderContext = tabBar ? tabBar->GetRenderContext() : nullptr;

    if (shouldBottomFloating) {
        isFloatingBar_ = true;
        isFloatingTopBar_ = false;
        SetTabBarIsFloating(true);
        SetTabBarIsFloatingTopBar(false);
        if (!tabsNode->HasBackgroundMaskNode()) {
            auto backgroundMaskNode = FrameNode::GetOrCreateFrameNode(TABS_BACKGROUND_MASK_ETS_TAG,
                tabsNode->GetBackgroundMaskId(), []() { return AceType::MakeRefPtr<StackPattern>(); });
            backgroundMaskNode->MountToParent(tabsNode, BG_MASK_INDEX);
            backgroundMaskNode->SetHitTestMode(HitTestMode::HTMNONE);
            ItemIndex itemIndex = { 0, 1, 2, 3, 4 };
            tabsNode->SetItemIndex(itemIndex);
        }
        UpdateBgMaskNode();
        InitTouchEvent();
        if (renderContext && lastFloatingTopBar_) {
            renderContext->UpdateBackgroundColor(Color::TRANSPARENT);
            renderContext->UpdateBackBlurStyle(std::nullopt);
            renderContext->ResetBorder();
        }
        ApplySystemMaterial();
        auto barFloatingStyle = property->GetBarFloatingStyleValue();
        if (barFloatingStyle.miniBar.has_value()) {
            if (!miniBarHandler_) {
                miniBarHandler_ = MakeRefPtr<MiniBarHandler>(WeakPtr<TabsPattern>(AceType::Claim(this)));
            }
            auto miniBarParams = miniBarHandler_->AdjustParamsForWideWidth(barFloatingStyle.miniBar.value());
            miniBarHandler_->Init(miniBarParams);
            miniBarHandler_->BindController();
            miniBarHandler_->InitClickEvent();
        } else if (miniBarHandler_) {
            miniBarHandler_->Teardown(baseFloatingScale_);
        }
    } else if (shouldTopFloating) {
        isFloatingBar_ = false;
        isFloatingTopBar_ = true;
        SetTabBarIsFloating(false);
        SetTabBarIsFloatingTopBar(true);
        auto topStyle = property->GetBarTopFloatingStyle();
        bool hasMask = topStyle.has_value() && topStyle->maskHeight.has_value() &&
            topStyle->maskHeight->IsNonNegative();
        if (hasMask) {
            if (!tabsNode->HasBackgroundMaskNode()) {
                auto backgroundMaskNode = FrameNode::GetOrCreateFrameNode(TABS_BACKGROUND_MASK_ETS_TAG,
                    tabsNode->GetBackgroundMaskId(), []() { return AceType::MakeRefPtr<StackPattern>(); });
                backgroundMaskNode->MountToParent(tabsNode, BG_MASK_INDEX);
                backgroundMaskNode->SetHitTestMode(HitTestMode::HTMNONE);
                ItemIndex itemIndex = { 0, 1, 2, 3, 4 };
                tabsNode->SetItemIndex(itemIndex);
            }
            UpdateTopBgMaskNode();
        } else if (tabsNode->HasBackgroundMaskNode() && lastFloatingBar_) {
            auto backgroundMaskNode = AceType::DynamicCast<FrameNode>(tabsNode->GetBackgroundMask());
            CHECK_NULL_VOID(backgroundMaskNode);
            backgroundMaskNode->SetActive(false);
        }
        if (renderContext) {
            auto tabTheme = tabBar->GetTheme<TabTheme>(true);
            if (tabTheme) {
                renderContext->UpdateBackgroundColor(tabTheme->GetTopTabBarBackgroundColor());
                BlurStyleOption blurOption;
                blurOption.blurStyle = BlurStyle::COMPONENT_THIN;
                renderContext->UpdateBackBlurStyle(blurOption);
                NG::BorderWidthProperty borderWidthProperty;
                borderWidthProperty.SetBorderWidth(Dimension(1, DimensionUnit::VP));
                renderContext->UpdateBorderWidth(borderWidthProperty);
                NG::BorderStyleProperty borderStyle;
                borderStyle.SetBorderStyle(BorderStyle::SOLID);
                renderContext->UpdateBorderStyle(borderStyle);
                NG::BorderColorProperty borderColor;
                borderColor.SetColor(tabTheme->GetTopTabBarBackgroundColor());
                renderContext->UpdateBorderColor(borderColor);
            }
        }
        if (miniBarHandler_) {
            miniBarHandler_->Reset();
            miniBarHandler_->ResetClickEvent();
            miniBarHandler_->ResetFoldProperties();
        }
    } else {
        isFloatingBar_ = false;
        isFloatingTopBar_ = false;
        SetTabBarIsFloating(false);
        SetTabBarIsFloatingTopBar(false);

        if (miniBarHandler_) {
            miniBarHandler_->Reset();
            miniBarHandler_->ResetClickEvent();
            miniBarHandler_->ResetFoldProperties();
        }
        if (tabsNode->HasBackgroundMaskNode()) {
            auto backgroundMaskNode = AceType::DynamicCast<FrameNode>(tabsNode->GetBackgroundMask());
            CHECK_NULL_VOID(backgroundMaskNode);
            backgroundMaskNode->SetActive(false);
        }
        if (floatingBarPosition_ != FloatingBarPosition::CENTER) {
            ResetTabBarFollowHandPosition();
        }
        if (lastFloatingBar_) {
            ResetSystemMaterial();
        }
        if (renderContext && (lastFloatingBar_ || lastFloatingTopBar_)) {
            renderContext->UpdateTransformTranslate({0.0f, 0.0f, 0.0f});
            renderContext->UpdateTransformScale({1.0f, 1.0f});
            if (lastFloatingTopBar_) {
                renderContext->UpdateBackBlurStyle(std::nullopt);
                renderContext->ResetBorder();
            }
        }
    }
    if (isFloatingBar_ != lastFloatingBar_ || isFloatingTopBar_ != lastFloatingTopBar_) {
        tabsNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
}

// MiniBar state machine moved to MiniBarHandler. Retained forwarding stubs
// are only those with external callers; the rest were removed together with
// their declarations in the header.

void TabsPattern::OnTabBarClicked()
{
    CHECK_NULL_VOID(miniBarHandler_);
    miniBarHandler_->OnTabBarClicked();
}

bool TabsPattern::IsTabBarFoldedToCircle() const
{
    CHECK_NULL_RETURN(miniBarHandler_, false);
    return miniBarHandler_->IsTabBarFoldedToCircle();
}

void TabsPattern::UpdateBgMaskNode()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    if (!tabsNode->HasBackgroundMaskNode()) {
        return;
    }
    auto backgroundMaskNode = AceType::DynamicCast<FrameNode>(tabsNode->GetBackgroundMask());
    CHECK_NULL_VOID(backgroundMaskNode);
    auto stackRenderContext = backgroundMaskNode->GetRenderContext();
    CHECK_NULL_VOID(stackRenderContext);
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    auto style = property->GetBarFloatingStyle();
    Color baseColor(MASK_COLOR_LIGHT);
    ColorMode maskColorMode = GetBarMaskColorMode();
    if (style.has_value() && style->maskColor.has_value()) {
        baseColor = style->maskColor.value();
    } else if (maskColorMode != ColorMode::COLOR_MODE_UNDEFINED) {
        if (maskColorMode == ColorMode::DARK) {
            baseColor = Color(MASK_COLOR_DARK);
        }
    } else {
        auto context = GetContext();
        if (context && context->GetColorMode() == ColorMode::DARK) {
            baseColor = Color(MASK_COLOR_DARK);
        } else if (tabsNode->GetLocalColorMode() == ColorMode::DARK) {
            baseColor = Color(MASK_COLOR_DARK);
        }
    }

    Gradient gradient;
    gradient.CreateGradientWithType(GradientType::LINEAR);
    gradient.SetDirection(GradientDirection::TOP);

    for (uint32_t index = 0; index < DEFAULT_GRADIENT_COLOR_NUM; ++index) {
        double ratio = DEFAULT_GRADIENT_COLOR_RATIO[index];
        Color stepColor = Color(
            static_cast<uint32_t>(baseColor.GetAlpha() * ratio) << LEFT_SHIFT_24 | (baseColor.GetValue() & RGB_MASK));
        gradient.AddColor(CreatePercentGradientColor(DEFAULT_GRADIENT_COLOR_DIMENSION[index], stepColor));
    }

    stackRenderContext->UpdateLinearGradient(gradient);
}

void TabsPattern::UpdateTopBgMaskNode()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    if (!tabsNode->HasBackgroundMaskNode()) {
        return;
    }
    auto backgroundMaskNode = AceType::DynamicCast<FrameNode>(tabsNode->GetBackgroundMask());
    CHECK_NULL_VOID(backgroundMaskNode);
    auto stackRenderContext = backgroundMaskNode->GetRenderContext();
    CHECK_NULL_VOID(stackRenderContext);
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    auto style = property->GetBarTopFloatingStyle();
    Color baseColor(MASK_COLOR_LIGHT);
    ColorMode colorInvertColorMode = GetColorInvertColorMode();
    if (style.has_value() && style->maskColor.has_value()) {
        baseColor = style->maskColor.value();
    } else if (colorInvertColorMode != ColorMode::COLOR_MODE_UNDEFINED) {
        if (colorInvertColorMode == ColorMode::DARK) {
            baseColor = Color(MASK_COLOR_DARK);
        }
    } else {
        auto context = GetContext();
        if (context && context->GetColorMode() == ColorMode::DARK) {
            baseColor = Color(MASK_COLOR_DARK);
        } else if (tabsNode->GetLocalColorMode() == ColorMode::DARK) {
            baseColor = Color(MASK_COLOR_DARK);
        }
    }

    Gradient gradient;
    gradient.CreateGradientWithType(GradientType::LINEAR);
    gradient.SetDirection(GradientDirection::BOTTOM);

    for (uint32_t index = 0; index < DEFAULT_GRADIENT_COLOR_NUM; ++index) {
        double ratio = DEFAULT_GRADIENT_COLOR_RATIO[index];
        Color stepColor = Color(
            static_cast<uint32_t>(baseColor.GetAlpha() * ratio) << LEFT_SHIFT_24 | (baseColor.GetValue() & RGB_MASK));
        gradient.AddColor(CreatePercentGradientColor(DEFAULT_GRADIENT_COLOR_DIMENSION[index], stepColor));
    }

    stackRenderContext->UpdateLinearGradient(gradient);
}

GradientColor TabsPattern::CreatePercentGradientColor(float percent, Color color)
{
    NG::GradientColor gredient = GradientColor(color);
    gredient.SetDimension(CalcDimension(percent, DimensionUnit::PERCENT));
    return gredient;
}

void TabsPattern::InitTouchEvent()
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    auto style = property->GetBarFloatingStyle();
    // Per spec adaptToHandedness has no effect while the MiniBar is displayed.
    bool enabled = style.has_value() && style->adaptToHandedness.value_or(false) && !IsMiniBarDisplayed();
    if (!enabled) {
        if (floatingBarPosition_ != FloatingBarPosition::CENTER) {
            ResetTabBarFollowHandPosition();
        }
        return;
    }
    if (touchListener_) {
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto gesture = host->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gesture);
    auto touchCallback = [weak = WeakClaim(this)](const TouchEventInfo info) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->OnTouchEvent(info);
    };
    touchListener_ = MakeRefPtr<TouchEventImpl>(std::move(touchCallback));
    gesture->AddTouchEvent(touchListener_);
}

bool TabsPattern::IsMiniBarDisplayed() const
{
    return miniBarHandler_ && miniBarHandler_->IsDisplayed();
}

void TabsPattern::OnAttachToMainTree()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContext();
    CHECK_NULL_VOID(context);
    auto id = host->GetId();
    context->AddWindowSizeChangeCallback(id);
    auto customId = host->GetInspectorId().value_or("");
    RegisterRecoverable(customId);
}

bool TabsPattern::OnSaveData(std::string& data)
{
    auto hostNode = GetHost();
    CHECK_NULL_RETURN(hostNode, false);
    auto layoutProperty = hostNode->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(layoutProperty, false);
    auto info = JsonUtil::Create();
    CHECK_NULL_RETURN(info, false);
    info->Put("index", layoutProperty->GetIndexValue(0));
    data = info->ToString();
    return true;
}

void TabsPattern::OnDetachFromMainTree()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    UnregisterRecoverable();
    auto gesture = host->GetOrCreateGestureEventHub();
    if (gesture && touchListener_) {
        gesture->RemoveTouchEvent(touchListener_);
    }
    auto context = host->GetContext();
    CHECK_NULL_VOID(context);
    auto id = host->GetId();
    context->RemoveWindowSizeChangeCallback(id);
}

void TabsPattern::OnTouchEvent(const TouchEventInfo& info)
{
    if (IsMiniBarDisplayed()) {
        return;
    }
    auto touchEvent = info.ConvertToTouchEvent();
    if (info.GetTouches().empty()) {
        return;
    }
    auto locationInfo = info.GetTouches().front();
    auto touchType = locationInfo.GetTouchType();
    if (touchType != TouchType::UP) {
        return;
    }
    FloatingBarPosition expectedPosition = FloatingBarPosition::CENTER;
    auto operatingHand = info.GetOperatingHand();
    if (operatingHand == ARKUI_EVENT_HAND_LEFT) {
        expectedPosition = FloatingBarPosition::LEFT;
    } else if (operatingHand == ARKUI_EVENT_HAND_RIGHT) {
        expectedPosition = FloatingBarPosition::RIGHT;
    } else if (operatingHand == ARKUI_EVENT_HAND_NONE) {
        return;
    }
    if (floatingBarPosition_ == expectedPosition) {
        return;
    }
    // Once it switches to the left-hand or right-hand posture, it will not return to the center position.
    if (floatingBarPosition_ != FloatingBarPosition::CENTER && expectedPosition == FloatingBarPosition::CENTER) {
        return;
    }
    floatingBarPosition_ = expectedPosition;
    FollowHandAnimation();
}

void TabsPattern::ResetTabBarFollowHandPosition()
{
    if (!isFloatingBar_ && !lastFloatingBar_) {
        return;
    }
    auto animations = std::move(floatTabBarFollowHandAnimations_);
    for (auto& animation : animations) {
        if (animation) {
            AnimationUtils::StopAnimation(animation);
        }
    }
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto renderContext = tabBar->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    floatingBarPosition_ = FloatingBarPosition::CENTER;
    // The sidebar collapse/expand switch animation owns the floating bar scale
    // during the switch (enter transform -> shown target); a direct write here
    // (e.g. from the pass-2 re-entrant layout via MeasureTabBar) would fight
    // with it and make the bar pop.
    if (isOnDisplayModeSwitchAnimation_ || IsSidebarCollapseSwitchBusy()) {
        return;
    }
    renderContext->UpdateTransformScale({ baseFloatingScale_, baseFloatingScale_ });
    float offsetX = 0.0f;
    float offsetY = 0.0f;
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    if (property) {
        auto style = property->GetBarFloatingStyle();
        if (style.has_value()) {
            if (style->offsetX.has_value()) {
                offsetX = style->offsetX.value().ConvertToPx();
            }
            if (style->offsetY.has_value()) {
                offsetY = style->offsetY.value().ConvertToPx();
            }
        }
    }
    renderContext->UpdateTransformTranslate({offsetX, offsetY, 0.0f});
}

void TabsPattern::OnWindowSizeChanged(int32_t /*width*/, int32_t /*height*/, WindowSizeChangeReason type)
{
    if (WindowSizeChangeReason::ROTATION != type) {
        return;
    }
    ResetTabBarFollowHandPosition();
    auto handler = miniBarHandler_;
    if (!handler || !handler->GetParameters().contentNode) {
        return;
    }
    auto host = GetHost();
    auto context = host ? host->GetContextRefPtr() : nullptr;
    if (!context) {
        return;
    }
    context->AddAfterLayoutTask([weak = WeakClaim(this)]() {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        auto handler = pattern->GetMiniBarHandler();
        CHECK_NULL_VOID(handler);
        handler->EnforceExpandedAtWideWidth();
    });
}

void TabsPattern::ScheduleMiniBarWidthEnforce(float widthPx)
{
    CHECK_NULL_VOID(miniBarHandler_);
    miniBarHandler_->ScheduleWidthEnforce(widthPx);
}

void TabsPattern::HandleOnTouchScaleAnimation()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabsGeometry = tabsNode->GetGeometryNode();
    CHECK_NULL_VOID(tabsGeometry);
    auto tabsWidth = tabsGeometry->GetFrameSize().Width();
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto tabBarGeometry = tabBar->GetGeometryNode();
    CHECK_NULL_VOID(tabBarGeometry);
    auto tabBarWidth = tabBarGeometry->GetFrameSize().Width();
    auto oriTranslateX =
        std::max(0.0f, ((tabsWidth / 2.0f) - (tabBarWidth / 2.0f) - floatingBarMargin_.value_or(0.0f)));
    auto GetTranslateX = [this, oriTranslateX]() {
        switch (floatingBarPosition_) {
            case FloatingBarPosition::CENTER:
                return 0.0f;
            case FloatingBarPosition::LEFT:
                return -oriTranslateX;
            case FloatingBarPosition::RIGHT:
                return oriTranslateX;
            default:
                return 0.0f;
        }
    };
    auto translateX = GetTranslateX();
    auto tabBarRenderContext = tabBar->GetRenderContext();
    CHECK_NULL_VOID(tabBarRenderContext);
    tabBarRenderContext->UpdateTransformScale({ baseFloatingScale_ * 1.15f, baseFloatingScale_ * 0.85f });
    tabBarRenderContext->UpdateTransformTranslate({ translateX, 0.0f, 0.0f });
}

void TabsPattern::HandleOnTouchDelayScaleAnimation()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto tabBarRenderContext = tabBar->GetRenderContext();
    CHECK_NULL_VOID(tabBarRenderContext);
    tabBarRenderContext->UpdateTransformScale({ baseFloatingScale_, baseFloatingScale_ });
}

void TabsPattern::OnFollowHandAnimationFinish()
{
    floatTabBarFollowHandAnimationCount_--;
    if (floatTabBarFollowHandAnimationCount_ > 0) {
        return;
    }
    floatTabBarFollowHandAnimationCount_ = 0;
    floatTabBarFollowHandAnimations_.clear();
}

void TabsPattern::InitTabBarTransformAttributeIfNeeded()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto renderContext = tabBar->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    if (!renderContext->HasTransformScale()) {
        renderContext->UpdateTransformScale({ baseFloatingScale_, baseFloatingScale_ });
    }
    if (!renderContext->HasTransformTranslate()) {
        renderContext->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
    }
}

void TabsPattern::FollowHandAnimation()
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    auto style = property->GetBarFloatingStyle();
    if (!style.has_value() || !style->adaptToHandedness.value_or(false) || IsMiniBarDisplayed()) {
        return;
    }
    // Tab width greater than 600vp is required to fllow hand.
    if (!floatingBarMargin_.has_value()) {
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContextRefPtr();
    CHECK_NULL_VOID(context);
    auto CreateTouchAnimation = [weak = AceType::WeakClaim(this)]() {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->HandleOnTouchScaleAnimation();
    };
    auto CreateTouchAnimationNext = [weak = AceType::WeakClaim(this)]() {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->HandleOnTouchDelayScaleAnimation();
    };
    auto finishCallback = [weak = AceType::WeakClaim(this)]() {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->OnFollowHandAnimationFinish();
    };
    AnimationOption options;
    options.SetCurve(FOLLOW_HAND_ANIMATION_CURVE);
    options.SetOnFinishEvent(finishCallback);
    AnimationOption optionsNext = options;
    optionsNext.SetDelay(FOLLOW_HAND_ANIMATION_PART2_DELAY);
    floatTabBarFollowHandAnimationCount_++;
    floatTabBarFollowHandAnimations_.clear();
    InitTabBarTransformAttributeIfNeeded();
    auto step1Animation =
        AnimationUtils::StartAnimation(options, CreateTouchAnimation, options.GetOnFinishEvent(), nullptr, context);
    floatTabBarFollowHandAnimations_.push_back(step1Animation);
    floatTabBarFollowHandAnimationCount_++;
    auto step2Animation = AnimationUtils::StartAnimation(
        optionsNext, CreateTouchAnimationNext, optionsNext.GetOnFinishEvent(), nullptr, context);
    floatTabBarFollowHandAnimations_.push_back(step2Animation);
}

void TabsPattern::ApplySystemMaterial()
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    auto style = property->GetBarFloatingStyle();
    if (!style.has_value()) {
        return;
    }
    bool isMaterialDisable =
        MaterialUtils::IsMaterialDisabled() || (MaterialUtils::GetConfiguredMaterialState() == MaterialState::DEFAULT &&
                                                   !SystemProperties::IsDeviceSystemMaterialSupported());
    if (isMaterialDisable) {
        UnregisterColorPicker();
        return;
    }
    if (MaterialUtils::IsMaterialEnabled() && !style->systemMaterial) {
        style->systemMaterial = AceType::MakeRefPtr<UiMaterial>();
        style->systemMaterial->SetType(static_cast<int32_t>(MaterialType::IMMERSIVE));
        ImmersiveOptions options;
        options.style = UiMaterialStyle::THIN;
        options.colorInvert = true;
        options.interactive = true;
        options.lightEffectOptions = LightEffectOptions();
        style->systemMaterial->SetImmersiveOptions(options);
        property->UpdateBarFloatingStyle(style.value());
    }
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto renderContext = tabBar->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    auto tabBarPattern = tabBar->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    auto uiMaterial = style->systemMaterial;
    if (uiMaterial) {
        tabBarPattern->SetUseNewMaterial(true);
        renderContext->UpdateBackgroundColor(Color::TRANSPARENT);
        renderContext->UpdateBackBlurStyle(std::nullopt);
        ViewAbstract::SetSystemMaterial(AceType::RawPtr(tabBar), uiMaterial.GetRawPtr());
        InitColorPickerIfNeeded();
    } else {
        tabBarPattern->SetUseNewMaterial(false);
        tabBarPattern->SetColorInvertColorMode(ColorMode::COLOR_MODE_UNDEFINED);
        ViewAbstract::SetSystemMaterial(AceType::RawPtr(tabBar), nullptr);
        UnregisterColorPicker();
    }
    tabBarPattern->UpdateVibrancyModeForIndex(property->GetIndex().value_or(0));
}

void TabsPattern::ResetSystemMaterial()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto tabBarPattern = tabBar->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    tabBarPattern->SetUseNewMaterial(false);
    ViewAbstract::SetSystemMaterial(AceType::RawPtr(tabBar), nullptr);
    tabBarPattern->ClearVibrancyMode();
    UnregisterColorPicker();
}

void TabsPattern::SetFloatingScaleEnabled(bool isFloatingScaleEnabled)
{
    baseFloatingScale_ = isFloatingScaleEnabled ? FLOATING_BAR_SCALE_ENLARGED : FLOATING_BAR_SCALE;

    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto renderContext = tabBar->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    if (!renderContext->HasTransformScale() && !isFloatingScaleEnabled) {
        return;
    }
    if (isOnDisplayModeSwitchAnimation_ || IsSidebarCollapseSwitchBusy()) {
        return;
    }
    renderContext->UpdateTransformScale({ baseFloatingScale_, baseFloatingScale_ });
}

bool TabsPattern::IsColorInvertEnabled()
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, false);
    auto style = property->GetBarFloatingStyle();
    if (!style.has_value() || !style->systemMaterial) {
        return false;
    }
    const auto& options = style->systemMaterial->GetImmersiveOptions();
    if (!options || !options->colorInvert) {
        return false;
    }
    if (options->userColorMode != ThemeColorMode::SYSTEM) {
        return false;
    }
    auto materialLevel = SystemProperties::GetUiMaterialLevel();
    if (materialLevel != UiMaterialLevel::EXQUISITE && materialLevel != UiMaterialLevel::GENTLE) {
        return false;
    }
    auto transparencyLevel = static_cast<UiMaterialTransparency>(
        TransparencyUtils::GetTransparencyLevel(static_cast<int32_t>(materialLevel)));
    if (materialLevel == UiMaterialLevel::EXQUISITE) {
        return transparencyLevel == UiMaterialTransparency::THIN || transparencyLevel == UiMaterialTransparency::NORMAL;
    }
    return transparencyLevel == UiMaterialTransparency::GENTLE_THIN;
}

ColorMode TabsPattern::GetColorInvertColorMode()
{
    if (IsColorInvertEnabled() && isColorPickerDark_.has_value()) {
        return isColorPickerDark_.value() ? ColorMode::DARK : ColorMode::LIGHT;
    }
    return ColorMode::COLOR_MODE_UNDEFINED;
}

ColorMode TabsPattern::GetBarMaskColorMode()
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, ColorMode::COLOR_MODE_UNDEFINED);
    auto style = property->GetBarFloatingStyle();
    if (style.has_value() && style->systemMaterial) {
        const auto& options = style->systemMaterial->GetImmersiveOptions();
        if (options && options->userColorMode != ThemeColorMode::SYSTEM) {
            return options->userColorMode == ThemeColorMode::DARK ? ColorMode::DARK : ColorMode::LIGHT;
        }
    }
    return GetColorInvertColorMode();
}

void TabsPattern::InitColorPickerIfNeeded()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    if (!tabsNode->HasBackgroundMaskNode()) {
        return;
    }
    auto backgroundMaskNode = AceType::DynamicCast<FrameNode>(tabsNode->GetBackgroundMask());
    CHECK_NULL_VOID(backgroundMaskNode);
    if (!IsColorInvertEnabled()) {
        UnregisterColorPicker();
        return;
    }
    if (hasRegisterColorPicker_) {
        return;
    }
    hasRegisterColorPicker_ = true;
    auto context = GetContext();
    CHECK_NULL_VOID(context);
    auto navMgr = context->GetNavigationManager();
    CHECK_NULL_VOID(navMgr);
    navMgr->RegisterColorPicker(backgroundMaskNode, LUMINANCE_SAMPLER_INTERVAL, LUMINANCE_THRESHOLD_HIGH,
        LUMINANCE_THRESHOLD_LOW, [weakPattern = WeakClaim(this)](uint32_t luminance) {
            auto pattern = weakPattern.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->OnLuminanceUpdate(luminance);
        });
}

void TabsPattern::UnregisterColorPicker()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    if (!tabsNode->HasBackgroundMaskNode()) {
        return;
    }
    auto backgroundMaskNode = AceType::DynamicCast<FrameNode>(tabsNode->GetBackgroundMask());
    CHECK_NULL_VOID(backgroundMaskNode);
    if (hasRegisterColorPicker_) {
        hasRegisterColorPicker_ = false;
        auto context = GetContext();
        CHECK_NULL_VOID(context);
        auto navMgr = context->GetNavigationManager();
        CHECK_NULL_VOID(navMgr);
        navMgr->UnregisterColorPicker(backgroundMaskNode);
        isColorPickerDark_ = std::nullopt;
    }
}

void TabsPattern::OnLuminanceUpdate(uint32_t luminance)
{
    if (luminance < LUMINANCE_THRESHOLD_LOW) {
        isColorPickerDark_ = true;
    } else if (luminance > LUMINANCE_THRESHOLD_HIGH) {
        isColorPickerDark_ = false;
    }
    if (!IsColorInvertEnabled()) {
        return;
    }

    StartColorInvertAnimation();
}

void TabsPattern::StartColorInvertAnimation()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContextRefPtr();
    AnimationOption option;
    option.SetDuration(INVERT_COLOR_ANIMATION_DURATION);
    option.SetCurve(Ace::Curves::LINEAR);
    AnimationUtils::StartAnimation(
        option,
        [weakPattern = WeakClaim(this)]() {
            auto pattern = weakPattern.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->HandleColorInvert();
        },
        nullptr, nullptr, context);
}

void TabsPattern::HandleColorInvert()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto tabBarPattern = tabBar->GetPattern<TabBarPattern>();
    CHECK_NULL_VOID(tabBarPattern);
    // Update the color invert color mode on TabBarPattern
    auto colorMode = GetColorInvertColorMode();
    tabBarPattern->SetColorInvertColorMode(colorMode);

    UpdateBgMaskNode();
    if (isFloatingTopBar_) {
        UpdateTopBgMaskNode();
    }
}

RefPtr<FrameNode> TabsPattern::CreateSideBarNode()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(tabsNode, nullptr);
    auto sideBarNode = FrameNode::GetOrCreateFrameNode(V2::TABS_SIDE_BAR_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TabsSideBarPattern>(); });
    CHECK_NULL_RETURN(sideBarNode, nullptr);
    auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_RETURN(sideBarPattern, nullptr);
    sideBarPattern->CreateChildNodeIfNeeded(tabsNode);
    auto renderContext = sideBarNode->GetRenderContext();
    CHECK_NULL_RETURN(renderContext, nullptr);
    renderContext->UpdateClipEdge(true);
    // Expand sidebar background/blur into status bar (top) and navigation bar (bottom).
    auto sideBarLayoutProperty = sideBarNode->GetLayoutProperty();
    if (sideBarLayoutProperty) {
        sideBarLayoutProperty->UpdateSafeAreaExpandOpts(
            { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_TOP + SAFE_AREA_EDGE_BOTTOM });
    }
    return sideBarNode;
}

RefPtr<FrameNode> TabsPattern::CreateSideBarDividerNode()
{
    auto nodeModifiers = NG::NodeModifier::GetDividerModifier();
    CHECK_NULL_RETURN(nodeModifiers && nodeModifiers->createFrameNode, nullptr);
    auto arkUINodeHandle = nodeModifiers->createFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    CHECK_NULL_RETURN(arkUINodeHandle, nullptr);
    CHECK_NULL_RETURN(nodeModifiers->setDividerStrokeWidth, nullptr);
    nodeModifiers->setDividerStrokeWidth(arkUINodeHandle,
        static_cast<float>(DEFAULT_DIVIDER_STROKE_WIDTH.Value()),
        static_cast<int32_t>(DEFAULT_DIVIDER_STROKE_WIDTH.Unit()));
    CHECK_NULL_RETURN(nodeModifiers->setDividerVertical, nullptr);
    nodeModifiers->setDividerVertical(arkUINodeHandle, true);
    auto dividerNode = Referenced::Claim<FrameNode>(reinterpret_cast<FrameNode*>(arkUINodeHandle));
    CHECK_NULL_RETURN(dividerNode, nullptr);
    auto dividerLayoutProperty = dividerNode->GetLayoutProperty();
    CHECK_NULL_RETURN(dividerLayoutProperty, nullptr);
    // Expand divider background/blur into status bar (top) and navigation bar (bottom).
    dividerLayoutProperty->UpdateSafeAreaExpandOpts(
        { .type = SAFE_AREA_TYPE_SYSTEM, .edges = SAFE_AREA_EDGE_TOP + SAFE_AREA_EDGE_BOTTOM });
    return dividerNode;
}

void TabsPattern::ApplyTabViewCustomizationIfNeeded(bool forceApply)
{
    // Diff tabViewCustomization_ (incoming from ModelNG) against
    // appliedTabViewCustomization_ (currently applied). If changed (or forceApply),
    // sync appliedTabViewCustomization_ and re-apply to the sidebar tab list.
    bool changed = false;
    if (tabViewCustomization_.has_value() != appliedTabViewCustomization_.has_value()) {
        changed = true;
    } else if (tabViewCustomization_.has_value() &&
               appliedTabViewCustomization_.has_value() &&
               !(tabViewCustomization_.value() == appliedTabViewCustomization_.value())) {
        changed = true;
    }
    if (!changed && !forceApply) {
        return;
    }
    // Sync appliedTabViewCustomization_ with incoming (always, so forceApply
    // on a no-change case still keeps the two in sync).
    appliedTabViewCustomization_ = tabViewCustomization_;
    if (!sideBarNode_) {
        return;
    }
    auto sidebarPattern = sideBarNode_->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_VOID(sidebarPattern);
    auto sidebarTabList = sidebarPattern->GetTabListNode();
    CHECK_NULL_VOID(sidebarTabList);
    auto tabListPattern = sidebarTabList->GetPattern<TabsSideBarTabListPattern>();
    CHECK_NULL_VOID(tabListPattern);
    // Sync the customization to the tab list pattern before refreshing, so that
    // RefreshSidebarTabVisibilityAndLayout() sees the latest value on first
    // application (its own cached tabViewCustomization_ would be nullopt until
    // ApplyTabViewCustomization runs). The three-way dispatcher then delegates:
    //   - Has tabViewCustomization → ApplyTabViewCustomization (Level 3)
    //   - No customization, has sections → RebuildSections (Level 1/2)
    //   - No customization, no sections → UpdateDirectVisibility (Level 1)
    tabListPattern->SetTabViewCustomization(appliedTabViewCustomization_);
    tabListPattern->RefreshSidebarTabVisibilityAndLayout();
    // Mark the host dirty so the layout pipeline picks up structural changes
    // (reordering, section headers, visibility) from the customization apply.
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsPattern::RegisterCustomizationSectionResObj()
{
    static const std::string resKey = "tabs.customizationSectionTitle";
    // Check if any section in the incoming customization has a valid resourceTitleObject.
    bool hasResObj = false;
    if (tabViewCustomization_.has_value()) {
        for (const auto& [tabIndex, section] : tabViewCustomization_.value().sectionMap) {
            if (section.resourceTitleObject) {
                hasResObj = true;
                break;
            }
        }
    }
    if (!hasResObj) {
        // No resource-backed section titles — remove any previously registered callback.
        RemoveResObj(resKey);
        return;
    }
    // Register a single ResObj callback with an empty ResourceObject.
    // We only leverage the resource reload mechanism as a notification trigger;
    // the callback re-parses all section titles from their individual resourceTitleObjects.
    WeakPtr<TabsPattern> weakThis = AceType::WeakClaim(this);
    auto updateFunc = [weakThis](const RefPtr<ResourceObject>&) {
        auto pattern = weakThis.Upgrade();
        CHECK_NULL_VOID(pattern);
        if (!pattern->tabViewCustomization_.has_value()) {
            return;
        }
        // Re-parse all section titles that carry a resourceTitleObject.
        auto& secMap = pattern->tabViewCustomization_.value().sectionMap;
        for (auto& [tabIndex, section] : secMap) {
            if (section.resourceTitleObject) {
                std::string result;
                ResourceParseUtils::ParseResString(section.resourceTitleObject, result);
                section.title = result;
            }
        }
        // Sync to applied so the next refresh sees updated titles.
        pattern->appliedTabViewCustomization_ = pattern->tabViewCustomization_;
        // Trigger refresh on the sidebar tab list pattern.
        auto host = AceType::DynamicCast<TabsNode>(pattern->GetHost());
        CHECK_NULL_VOID(host);
        auto sideBarNode = pattern->GetSideBarNode();
        CHECK_NULL_VOID(sideBarNode);
        auto sideBarPattern = sideBarNode->GetPattern<TabsSideBarPattern>();
        CHECK_NULL_VOID(sideBarPattern);
        auto sidebarTabList = sideBarPattern->GetTabListNode();
        CHECK_NULL_VOID(sidebarTabList);
        auto tabListPattern = sidebarTabList->GetPattern<TabsSideBarTabListPattern>();
        CHECK_NULL_VOID(tabListPattern);
        tabListPattern->SetTabViewCustomization(pattern->appliedTabViewCustomization_);
        tabListPattern->RefreshSidebarTabVisibilityAndLayout();
    };
    AddResObj(resKey, MakeRefPtr<ResourceObject>(), std::move(updateFunc));
}

void TabsPattern::UpdateSideBarIfNeeded()
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto property = host->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(property);
    auto preStyle = layoutStyle_.value_or(TabBarLayoutStyle::BOTTOM);
    layoutStyle_ = property->GetBarLayoutStyle();
    auto newStyle = layoutStyle_.value_or(TabBarLayoutStyle::BOTTOM);
    bool preIsNonSidebar = preStyle == TabBarLayoutStyle::BOTTOM || preStyle == TabBarLayoutStyle::TOP;
    bool newIsNonSidebar = newStyle == TabBarLayoutStyle::BOTTOM || newStyle == TabBarLayoutStyle::TOP;
    if (preIsNonSidebar && newIsNonSidebar) {
        return;
    }
    if ((preStyle == TabBarLayoutStyle::SIDEBAR_ADAPTABLE || preStyle == TabBarLayoutStyle::SIDEBAR) &&
        (newStyle == TabBarLayoutStyle::SIDEBAR_ADAPTABLE || newStyle == TabBarLayoutStyle::SIDEBAR)) {
        // barStyle unchanged, but sidebar properties (header/searchable) may have changed
        if (sideBarNode_) {
            SyncPropertiesToSideBar();
            // Re-apply tab view customization if it changed.
            // ApplyTabViewCustomizationIfNeeded diffs tabViewCustomization_ against
            // appliedTabViewCustomization_ and re-applies if changed (handles Level 3).
            // If customization didn't change, no refresh is needed — visibility/section
            // changes are handled by TabContentPattern::OnModifyDone → RefreshSideBarTabView.
            ApplyTabViewCustomizationIfNeeded();
        }
        return;
    }
    // adaptable/sidebar -> bottom/top
    if (newIsNonSidebar) {
        ClearDividerDragEvent();
        // Remove CollapseButton (direct child of tabsNode) when leaving sidebar mode.
        // sideBarNode_ and sideBarDividerNode_ are kept for reuse on the next switch;
        // their visibility is managed by the layout algorithm's Measure().
        if (collapseButtonNode_) {
            host->RemoveChild(collapseButtonNode_);
            host->MarkNeedSyncRenderTree();
            collapseButtonNode_ = nullptr;
            if (sideBarNode_) {
                auto sideBarPattern = sideBarNode_->GetPattern<TabsSideBarPattern>();
                if (sideBarPattern) {
                    sideBarPattern->ClearCollapseButtonState();
                }
            }
        }
        // Keep sideBarTabBarItemId on each TabContentNode so that GetOrCreateTabItemNode
        // can reuse existing tab item nodes on the next bottom->sidebar switch.
        // Resetting the ids here would cause fresh ids to be generated, leading to
        // duplicate tab items accumulating in the sidebar tab list across switches.
        // Re-apply per-item defaultVisibility filtering for bottom tab bar
        auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
        CHECK_NULL_VOID(tabBar);
        auto tabBarPattern = tabBar->GetPattern<TabBarPattern>();
        CHECK_NULL_VOID(tabBarPattern);
        tabBarPattern->ApplyDefaultVisibility();
        return;
    }
    // bottom -> adaptable/sidebar
    bool isFirstTime = false;
    if (!sideBarNode_ && !sideBarDividerNode_) {
        // First time: create and add sidebar nodes to the tree.
        isFirstTime = true;
        sideBarDividerNode_ = CreateSideBarDividerNode();
        host->AddChild(sideBarDividerNode_);
        sideBarNode_ = CreateSideBarNode();
        host->AddChild(sideBarNode_);
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    } else {
        // Nodes already exist (kept from a previous sidebar→bottom switch).
        // Don't set visibility here — the layout algorithm's Measure() will
        // call UpdateSideBarAndSideBarDividerVisibility based on the resolved
        // display mode (which depends on width for SIDEBAR_ADAPTABLE).
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
    // Sync properties to SideBarPattern, then trigger its OnModifyDone
    SyncPropertiesToSideBar();
    // Create or remove collapse button based on showSidebarControlButton_
    UpdateCollapseButtonIfNeeded();
    // Register all existing TabContent tab items.
    // First time: update=false to create items and bind click events.
    // Subsequent switches: update=true to update existing items in place
    // (avoids re-binding click events and relies on GetOrCreateTabItemNode
    // reusing nodes by their preserved sideBarTabBarItemId).
    RegisterSideBarTabItems(!isFirstTime);
    // Re-apply per-item defaultVisibility filtering for sidebar tab list.
    // Use newStyle (not currentBarDisplayMode_) because during a mode switch
    // currentBarDisplayMode_ may still hold the old value.
    CHECK_NULL_VOID(sideBarNode_);
    // [Level 1/2/3] Entering sidebar mode — force apply visibility + section
    // grouping + customization regardless of diff. ApplyTabViewCustomizationIfNeeded(true)
    // syncs appliedTabViewCustomization_ and calls ApplyTabViewCustomization on the
    // tab list pattern, which handles all three levels:
    //   Level 3 (has customization) → orderMap + sectionMap + visibilityMap
    //   Level 1/2 (no customization) → defaultVisibility + sidebarSection + search filter
    ApplyTabViewCustomizationIfNeeded(true);
}

void TabsPattern::RefreshSideBarTabView()
{
    // Force apply: a tab's visibility/section property changed, requiring full
    // rebuild of sidebar visibility + grouping regardless of customization diff.
    ApplyTabViewCustomizationIfNeeded(true);
}

void TabsPattern::AddTabContentNode(const RefPtr<TabContentNode>& tabContentNode)
{
    CHECK_NULL_VOID(tabContentNode);
    // Check if already recorded
    for (auto& weakNode : tabContentNodes_) {
        if (weakNode.Upgrade() == tabContentNode) {
            return;
        }
    }
    // Always append; ordering is determined in RegisterSideBarTabItems by Swiper index
    tabContentNodes_.emplace_back(tabContentNode);
}

void TabsPattern::RemoveTabContentNode(const RefPtr<TabContentNode>& tabContentNode)
{
    CHECK_NULL_VOID(tabContentNode);
    tabContentNodes_.erase(
        std::remove_if(tabContentNodes_.begin(), tabContentNodes_.end(),
            [&tabContentNode](const WeakPtr<TabContentNode>& weakNode) {
                auto node = weakNode.Upgrade();
                return !node || node == tabContentNode;
            }),
        tabContentNodes_.end());
}

void TabsPattern::UpdateSideBarAttributes()
{
    UpdateSideBarDivider();
    UpdateSidebarDividerColor();
    UpdateSideBarBackgroundColor();
    UpdateSideBarBackgroundBlurStyle();
}

TabsItemDivider TabsPattern::GetEffectiveSidebarDividerConfig() const
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, TabsItemDivider());
    if (property->HasSidebarDivider()) {
        auto divider = property->GetSidebarDividerValue();
        return divider;
    }
    if (property->HasDividerForSideBar()) {
        auto divider = property->GetDividerForSideBarValue();
        return divider;
    }
    return TabsItemDivider();
}

float TabsPattern::GetEffectiveSidebarDividerWidthPx() const
{
    auto divider = GetEffectiveSidebarDividerConfig();
    if (divider.isNull || divider.strokeWidth.Value() < 0.0f ||
        divider.strokeWidth.Unit() == DimensionUnit::PERCENT) {
        return 0.0f;
    }
    return divider.strokeWidth.ConvertToPx();
}

void TabsPattern::UpdateSidebarDividerColor()
{
    CHECK_NULL_VOID(sideBarDividerNode_);
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto tabsProperty = host->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsProperty);
    auto theme = host->GetTheme<TabTheme>(true);
    bool hasColor = false;
    Color color;
    if (theme) {
        color = theme->GetSideBarDividerColor();
        hasColor = true;
    }
    if (tabsProperty->HasSidebarDivider()) {
        if (tabsProperty->HasSidebarDividerColorSetByUser() && tabsProperty->GetSidebarDividerColorSetByUserValue()) {
            auto currentDivider = tabsProperty->GetSidebarDividerValue();
            color = currentDivider.color;
            hasColor = true;
        }
    } else if (tabsProperty->HasDividerForSideBar()) {
        if (tabsProperty->HasDividerColorSetByUser() && tabsProperty->GetDividerColorSetByUserValue()) {
            auto currentDivider = tabsProperty->GetDividerForSideBarValue();
            color = currentDivider.color;
            hasColor = true;
        }
    }
    if (hasColor) {
        // The sidebar divider expands into the status bar and navigation bar via
        // SafeAreaExpandOpts, which enlarges the RSNode Bounds but NOT the Line drawn
        // by DividerPaintMethod (dividerLength_ stays at FrameRect height).
        // To make the divider visually span the full expanded height, we follow the
        // same approach as Navigation (navigation_model_ng.cpp:457-459): set the
        // DividerColor (Line) to transparent and use BackgroundColor instead, since
        // BackgroundColor fills the entire RSNode Bounds including the safe area.
        auto renderProp = sideBarDividerNode_->GetPaintProperty<DividerRenderProperty>();
        CHECK_NULL_VOID(renderProp);
        renderProp->UpdateDividerColor(Color::TRANSPARENT);
        auto renderContext = sideBarDividerNode_->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        renderContext->UpdateBackgroundColor(color);
    }
}

void TabsPattern::UpdateSideBarDivider()
{
    CHECK_NULL_VOID(sideBarDividerNode_);
    auto divider = GetEffectiveSidebarDividerConfig();
    if (!divider.isNull) {
        // strokeWidth controls the divider width. When strokeWidth is 0 the default
        // DEFAULT_DIVIDER_STROKE_WIDTH set in CreateSideBarDividerNode is used.
        // Color is handled by UpdateSidebarDividerColor() via RenderContext BackgroundColor
        // (not DividerColor) so that it fills the entire safe-area-expanded Bounds.
        // Only use the developer's value when it is positive and non-percent.
        auto dividerLayoutProp = sideBarDividerNode_->GetLayoutProperty<DividerLayoutProperty>();
        if (dividerLayoutProp) {
            Dimension effectiveStrokeWidth(0.0f);
            if (divider.strokeWidth.Value() > 0.0f && divider.strokeWidth.Unit() != DimensionUnit::PERCENT) {
                effectiveStrokeWidth = divider.strokeWidth;
            }
            dividerLayoutProp->UpdateStrokeWidth(effectiveStrokeWidth);
        }
    }
    if (IsDividerDraggable()) {
        if (!dividerPanEvent_) {
            InitDividerDragEvent();
        }
    } else {
        ClearDividerDragEvent();
    }
    sideBarDividerNode_->MarkDirtyNode();
}

std::optional<Color> TabsPattern::GetEffectiveSidebarBackgroundColor() const
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, std::nullopt);
    if (property->HasSidebarBackgroundColor()) {
        return property->GetSidebarBackgroundColor();
    }
    if (property->HasBarBackgroundColorForSideBar()) {
        return property->GetBarBackgroundColorForSideBar();
    }
    return property->GetBarBackgroundColor();
}

void TabsPattern::UpdateSideBarBackgroundColor()
{
    CHECK_NULL_VOID(sideBarNode_);
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto tabsProperty = host->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_VOID(tabsProperty);
    auto theme = host->GetTheme<TabTheme>(true);
    auto renderContext = sideBarNode_->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    // Priority: explicit bar*/sidebar* API color > barModifier color > theme default
    bool hasExplicitColor = false;
    bool needSetDefaultColor = false;
    Color color;
    if (tabsProperty->HasSidebarBackgroundColor()) {
        needSetDefaultColor = true;
        if (tabsProperty->HasSidebarBackgroundColorSetByUser() &&
            tabsProperty->GetSidebarBackgroundColorSetByUserValue()) {
            color = tabsProperty->GetSidebarBackgroundColorValue();
            hasExplicitColor = true;
        }
    } else if (tabsProperty->HasBarBackgroundColorForSideBar()) {
        needSetDefaultColor = true;
        if (tabsProperty->HasBarBackgroundColorSetByUser() && tabsProperty->GetBarBackgroundColorSetByUserValue()) {
            color = tabsProperty->GetBarBackgroundColorForSideBarValue();
            hasExplicitColor = true;
        }
    } else if (tabsProperty->HasBarBackgroundColor()) {
        needSetDefaultColor = true;
        if (tabsProperty->HasBarBackgroundColorSetByUser() && tabsProperty->GetBarBackgroundColorSetByUserValue()) {
            color = tabsProperty->GetBarBackgroundColorValue();
            hasExplicitColor = true;
        }
    }
    if (hasExplicitColor) {
        renderContext->UpdateBackgroundColor(color);
        return;
    }
    // Check if barModifier set a background color on the sidebar node via
    // ViewAbstract::SetBackgroundColor (which sets IsUserSetBackgroundColor=true).
    // If so, keep the modifier's color instead of overwriting with theme default.
    auto sideBarLayoutProperty = sideBarNode_->GetLayoutProperty();
    if (sideBarLayoutProperty && sideBarLayoutProperty->GetIsUserSetBackgroundColor() && !needSetDefaultColor) {
        return;
    }
    CHECK_NULL_VOID(theme);
    renderContext->UpdateBackgroundColor(theme->GetSideBarBackgroundColor());
}

void TabsPattern::UpdateSideBarBackgroundBlurStyle()
{
    CHECK_NULL_VOID(sideBarNode_);
    auto renderContext = sideBarNode_->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    if (!hasBarBlurStyle_ && !hasSidebarBlurStyle_) {
        return;
    }
    const auto& styleOption = GetEffectiveSidebarBlurStyleOptions();
    auto pipeline = sideBarNode_->GetContext();
    if (pipeline) {
        if (styleOption.policy == BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE) {
            pipeline->AddWindowFocusChangedCallback(sideBarNode_->GetId());
        } else {
            pipeline->RemoveWindowFocusChangedCallback(sideBarNode_->GetId());
        }
    }
    if (renderContext->GetBackgroundEffect().has_value()) {
        renderContext->UpdateBackgroundEffect(std::nullopt);
    }
    renderContext->UpdateBackBlurStyle(styleOption);
    if (renderContext->GetBackBlurRadius().has_value()) {
        renderContext->UpdateBackBlurRadius(Dimension());
    }
}

void TabsPattern::SyncPropertiesToSideBar()
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    CHECK_NULL_VOID(sideBarNode_);
    auto sideBarPattern = sideBarNode_->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_VOID(sideBarPattern);

    // 1. Sync SwiperController
    auto swiperNode = AceType::DynamicCast<FrameNode>(tabsNode->GetTabs());
    if (swiperNode) {
        auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
        if (swiperPattern) {
            sideBarPattern->SetSwiperController(swiperPattern->GetSwiperController());
        }
    }

    // 2. Sync header
    sideBarPattern->SetHeaderNode(sidebarHeaderNode_);

    // 3. Sync footer
    sideBarPattern->SetFooterNode(sidebarFooterNode_);

    // 4. Sync bottomBar
    sideBarPattern->SetBottomBarNode(sidebarBottomBarNode_);

    // 5. Sync searchable
    sideBarPattern->SetSideBarSearchableOptions(searchableOptions_);

    // 4. Sync showSidebarControlButton
    sideBarPattern->SetShowSidebarControlButton(showSidebarControlButton_);

    // 4.1 Sync sidebarTitleBar
    sideBarPattern->SetSidebarTitleBarOptions(sidebarTitleBarOptions_);

    // 5. Replay bar modifier on the sidebar node first (matches tabBar execution order
    // where barModifier is applied before bar* properties, so bar* can override modifier)
    if (barModifierApply_) {
        auto apply = barModifierApply_;
        apply(sideBarNode_);
    }

    // 6. Sync bar* attributes (divider, background color, background blur style) to the sidebar.
    // Applied after modifier so that bar* properties take precedence, consistent with tabBar.
    UpdateSideBarAttributes();

    // 6. Refresh sidebar tab item colors (selectedIconColor, selectedTextColor,
    // unselectedIconColor, unselectedTextColor, selectedBoardColor) so that
    // state variable updates to these properties take effect immediately.
    auto tabListNode = sideBarPattern->GetTabListNode();
    if (tabListNode) {
        auto tabListPattern = tabListNode->GetPattern<TabsSideBarTabListPattern>();
        if (tabListPattern) {
            tabListPattern->RefreshAllTabItemColors();
        }
    }

    // 7. Re-clamp realSideBarWidthPx_ to current drag range so that dynamic
    // changes to minSidebarWidth/maxSidebarWidth/minContentWidth immediately
    // constrain the sidebar width even if it was previously dragged.
    ClampSideBarWidthToRange();

    // After all properties are synced, explicitly trigger SideBar Pattern's OnModifyDone
    sideBarNode_->MarkModifyDone();
    sideBarNode_->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsPattern::UpdateCollapseButtonIfNeeded()
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    CHECK_NULL_VOID(sideBarNode_);
    auto sideBarPattern = sideBarNode_->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_VOID(sideBarPattern);

    if (showSidebarControlButton_ && !collapseButtonNode_) {
        collapseButtonNode_ = sideBarPattern->CreateCollapseButton(host);
        if (collapseButtonNode_) {
            sideBarPattern->UpdateCollapseButtonIcon();
            collapseButtonNode_->MarkModifyDone();
            host->MarkNeedSyncRenderTree();
            host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        }
    } else if (!showSidebarControlButton_ && collapseButtonNode_) {
        host->RemoveChild(collapseButtonNode_);
        host->MarkNeedSyncRenderTree();
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        collapseButtonNode_ = nullptr;
        sideBarPattern->ClearCollapseButtonState();
    }
}

void TabsPattern::UpdateCollapseButtonForDisplayMode(TabBarDisplayMode mode)
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    // The collapsed-with-bottom-bar state also reports a non-SIDEBAR display
    // mode (the pass-2 switch layout flips currentBarDisplayMode_), but the
    // collapse button must SURVIVE there — it is the expand entry. Keep it
    // while the collapse switch is in flight (busy) and in the collapsed
    // steady state; only a real display-mode switch away from SIDEBAR
    // (breakpoint-driven) removes the button.
    if (mode != TabBarDisplayMode::SIDEBAR && !IsSidebarCollapseSwitchBusy() &&
        !IsBottomBarShownAfterCollapse()) {
        if (collapseButtonNode_) {
            host->RemoveChild(collapseButtonNode_);
            host->MarkNeedSyncRenderTree();
            host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
            collapseButtonNode_ = nullptr;
            if (sideBarNode_) {
                auto sideBarPattern = sideBarNode_->GetPattern<TabsSideBarPattern>();
                if (sideBarPattern) {
                    sideBarPattern->ClearCollapseButtonState();
                }
            }
        }
    } else {
        if (showSidebarControlButton_ && !collapseButtonNode_) {
            UpdateCollapseButtonIfNeeded();
            if (sideBarNode_) {
                auto sideBarPattern = sideBarNode_->GetPattern<TabsSideBarPattern>();
                if (sideBarPattern) {
                    sideBarPattern->UpdateTitleBarContent();
                }
            }
        }
    }
}

int32_t TabsPattern::ResolveInitialIndex(
    const RefPtr<TabsNode>& tabsNode, const RefPtr<FrameNode>& swiperNode, int32_t defaultIndex)
{
    auto resolvedIndex = defaultIndex;
    auto tabsLayoutProperty = tabsNode ? tabsNode->GetLayoutProperty<TabsLayoutProperty>() : nullptr;
    if (tabsLayoutProperty && tabsLayoutProperty->GetIndexSetByUser().has_value()) {
        resolvedIndex = tabsLayoutProperty->GetIndexSetByUser().value();
    } else if (tabsLayoutProperty && tabsLayoutProperty->GetIndex().has_value()) {
        resolvedIndex = tabsLayoutProperty->GetIndex().value();
    } else {
        auto swiperLayoutProperty = swiperNode ? swiperNode->GetLayoutProperty<SwiperLayoutProperty>() : nullptr;
        if (swiperLayoutProperty && swiperLayoutProperty->GetIndex().has_value()) {
            resolvedIndex = swiperLayoutProperty->GetIndex().value();
        }
    }
    // Keep the resolved index while the swiper has no children yet (e.g. before the
    // first TabContent is recorded), so the pending index survives until tab items
    // are registered and styled with it.
    auto tabContentNum = swiperNode ? swiperNode->TotalChildCount() : 0;
    if (resolvedIndex < 0 || (tabContentNum > 0 && resolvedIndex >= tabContentNum)) {
        resolvedIndex = 0;
    }
    return resolvedIndex;
}

void TabsPattern::RegisterSideBarTabItems(bool update)
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto swiperNode = AceType::DynamicCast<FrameNode>(host->GetTabs());
    CHECK_NULL_VOID(swiperNode);
    // Clean up expired entries first
    tabContentNodes_.erase(
        std::remove_if(tabContentNodes_.begin(), tabContentNodes_.end(),
            [](const WeakPtr<TabContentNode>& weakNode) { return weakNode.Upgrade() == nullptr; }),
        tabContentNodes_.end());
    // Sort by Swiper index to ensure correct display order,
    // since tabContentNodes_ is append-only and may not reflect actual Swiper order after dynamic add/remove
    auto swiperRef = RawPtr(swiperNode);
    std::sort(tabContentNodes_.begin(), tabContentNodes_.end(),
        [swiperRef](const WeakPtr<TabContentNode>& a, const WeakPtr<TabContentNode>& b) {
            auto nodeA = a.Upgrade();
            auto nodeB = b.Upgrade();
            if (!nodeA || !nodeB) {
                return false;
            }
            auto indexA = swiperRef->GetChildFlatIndex(nodeA->GetId()).second;
            auto indexB = swiperRef->GetChildFlatIndex(nodeB->GetId()).second;
            return indexA < indexB;
        });
    // Iterate recorded TabContentNodes in Swiper order
    int32_t position = 0;
    for (auto& weakNode : tabContentNodes_) {
        auto tabContentNode = weakNode.Upgrade();
        if (!tabContentNode) {
            continue;
        }
        TabContentModelNG::AddSideBarTabListItem(host, tabContentNode, position, update);
        position++;
    }

    // Set initial selected index on SideBar TabBar (without triggering Swiper animation)
    CHECK_NULL_VOID(sideBarNode_);
    auto sideBarPattern = sideBarNode_->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_VOID(sideBarPattern);
    auto tabListNode = sideBarPattern->GetTabListNode();
    CHECK_NULL_VOID(tabListNode);
    auto tabListPattern = tabListNode->GetPattern<TabsSideBarTabListPattern>();
    CHECK_NULL_VOID(tabListPattern);
    auto swiperPattern = swiperNode->GetPattern<SwiperPattern>();
    CHECK_NULL_VOID(swiperPattern);
    auto currentIndex = ResolveInitialIndex(host, swiperNode, swiperPattern->GetCurrentIndex());
    tabListPattern->InitCurrentIndex(currentIndex);
}

void TabsPattern::SyncSideBarTabListIndicator(int32_t currentIndex)
{
    CHECK_NULL_VOID(sideBarNode_);
    auto sideBarPattern = sideBarNode_->GetPattern<TabsSideBarPattern>();
    CHECK_NULL_VOID(sideBarPattern);
    auto tabListNode = sideBarPattern->GetTabListNode();
    CHECK_NULL_VOID(tabListNode);
    // Sync the sidebar tab item visual state only. Do not call SetCurrentIndex here:
    // it issues SwipeTo, which would re-enter the swiper change-event chain that
    // invoked this function and corrupt an in-flight custom transition.
    auto tabListPattern = tabListNode->GetPattern<TabsSideBarTabListPattern>();
    CHECK_NULL_VOID(tabListPattern);
    tabListPattern->SyncTabItemStyle(currentIndex);
}

TabBarDisplayMode TabsPattern::GetActiveBarDisplayMode() const
{
    if (currentBarDisplayMode_.has_value()) {
        return currentBarDisplayMode_.value();
    }
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, TabBarDisplayMode::BOTTOMTABBAR);
    auto barStyle = property->GetBarLayoutStyleValue(TabBarLayoutStyle::BOTTOM);
    if (barStyle == TabBarLayoutStyle::SIDEBAR) {
        return TabBarDisplayMode::SIDEBAR;
    }
    if (barStyle == TabBarLayoutStyle::TOP) {
        return TabBarDisplayMode::TOP_TABBAR;
    }
    return TabBarDisplayMode::BOTTOMTABBAR;
}

void TabsPattern::InitDividerDragEvent()
{
    if (dividerPanEvent_) {
        return;
    }
    auto dividerNode = GetSideBarDividerNode();
    CHECK_NULL_VOID(dividerNode);
    auto dividerGestureHub = dividerNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(dividerGestureHub);
    InitDividerPanEvent(dividerGestureHub);
    auto dividerInputHub = dividerNode->GetOrCreateInputEventHub();
    CHECK_NULL_VOID(dividerInputHub);
    InitDividerMouseEvent(dividerInputHub);
}

void TabsPattern::ClearDividerDragEvent()
{
    if (dividerPanEvent_) {
        auto dividerNode = GetSideBarDividerNode();
        if (dividerNode) {
            auto dividerGestureHub = dividerNode->GetOrCreateGestureEventHub();
            if (dividerGestureHub) {
                dividerGestureHub->RemovePanEvent(dividerPanEvent_);
            }
        }
        dividerPanEvent_ = nullptr;
    }
    if (hoverEvent_) {
        auto dividerNode = GetSideBarDividerNode();
        if (dividerNode) {
            auto dividerInputHub = dividerNode->GetOrCreateInputEventHub();
            if (dividerInputHub) {
                dividerInputHub->RemoveOnHoverEvent(hoverEvent_);
            }
        }
        hoverEvent_ = nullptr;
    }
    if (dividerMouseEvent_) {
        auto dividerNode = GetSideBarDividerNode();
        if (dividerNode) {
            auto dividerInputHub = dividerNode->GetOrCreateInputEventHub();
            if (dividerInputHub) {
                dividerInputHub->RemoveOnMouseEvent(dividerMouseEvent_);
            }
        }
        dividerMouseEvent_ = nullptr;
    }
    isInDividerDrag_ = false;
}

void TabsPattern::InitDividerPanEvent(const RefPtr<GestureEventHub>& gestureHub)
{
    if (!gestureHub || dividerPanEvent_) {
        return;
    }

    auto actionStartTask = [weak = WeakClaim(this)](const GestureEvent& info) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->HandleDividerDragStart();
    };

    auto actionUpdateTask = [weak = WeakClaim(this)](const GestureEvent& info) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->HandleDividerDragUpdate(static_cast<float>(info.GetOffsetX()));
    };

    auto actionEndTask = [weak = WeakClaim(this)](const GestureEvent& info) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->HandleDividerDragEnd();
    };

    auto actionCancelTask = [weak = WeakClaim(this)]() {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->HandleDividerDragCancel();
    };

    dividerPanEvent_ = MakeRefPtr<PanEvent>(
        std::move(actionStartTask), std::move(actionUpdateTask),
        std::move(actionEndTask), std::move(actionCancelTask));
    PanDirection panDirection = { .type = PanDirection::HORIZONTAL };

    PanDistanceMap distanceMap = { { SourceTool::UNKNOWN, DEFAULT_PAN_DISTANCE.ConvertToPx() },
        { SourceTool::PEN, DEFAULT_PEN_PAN_DISTANCE.ConvertToPx() } };
    gestureHub->AddPanEvent(dividerPanEvent_, panDirection, DEFAULT_PAN_FINGER, distanceMap);
}

std::optional<Dimension> TabsPattern::GetEffectiveSidebarWidth() const
{
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, std::nullopt);
    // sidebarWidth overrides barWidth: if the sidebarWidth API was called (even with
    // undefined), use sidebarWidth's value exclusively. Only when sidebarWidth was
    // never called do we fall back to barWidth.
    if (hasSidebarWidth_) {
        if (!property->HasSidebarWidth()) {
            return std::nullopt;
        }
        auto width = property->GetSidebarWidthValue();
        if (width.IsNonNegative()) {
            return width;
        }
        return std::nullopt;
    }
    // sidebarWidth API was never called: fall back to barWidth.
    // If barWidth was called (even with undefined), use it exclusively —
    // don't fall through to barModifier. undefined means "use default".
    if (property->HasBarWidthForSideBar()) {
        auto width = property->GetBarWidthForSideBarValue();
        if (width.IsNonNegative()) {
            return width;
        }
        return std::nullopt;
    }
    // Fall back to barModifier-set width on the sidebar node's own layout property.
    // The barModifier (CommonModifier) sets width via UpdateUserDefinedIdealSize
    // during SyncPropertiesToSideBar(), which runs before layout.
    do {
        CHECK_NULL_BREAK(sideBarNode_);
        auto sideBarLayoutProperty = sideBarNode_->GetLayoutProperty();
        CHECK_NULL_BREAK(sideBarLayoutProperty);
        const auto& calcLayout = sideBarLayoutProperty->GetCalcLayoutConstraint();
        CHECK_NULL_BREAK(calcLayout);
        if (!calcLayout->selfIdealSize.has_value()) {
            break;
        }
        const auto& idealWidth = calcLayout->selfIdealSize->Width();
        if (!idealWidth.has_value()) {
            break;
        }
        auto dim = idealWidth->GetDimension();
        if (dim.IsNonNegative() && dim.Unit() != DimensionUnit::AUTO) {
            return dim;
        }
    } while (false);
    TAG_LOGD(AceLogTag::ACE_TABS, "No valid sidebarWidth/barWidth, use default width");
    return std::nullopt;
}

TabsPattern::SideBarDragRange TabsPattern::CalcSideBarDragRange(float tabsWidth)
{
    SideBarDragRange range;
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, range);

    // Range properties (minSidebarWidth, maxSidebarWidth, minContentWidth) only take
    // effect when a visible divider exists. Without a divider, the sidebar is not
    // draggable, so these constraints should not apply.
    float dividerWidth = GetEffectiveSidebarDividerWidthPx();
    if (dividerWidth <= 0.0f) {
        range.draggable = false;
        return range;
    }
    auto minSidebarOpt = property->GetMinSidebarWidth();
    auto maxSidebarOpt = property->GetMaxSidebarWidth();
    auto minContentOpt = property->GetMinContentWidth();
    bool hasMin = minSidebarOpt.has_value() && minSidebarOpt->IsNonNegative();
    bool hasMax = maxSidebarOpt.has_value() && maxSidebarOpt->IsNonNegative();
    bool hasContent = minContentOpt.has_value() && minContentOpt->IsNonNegative();
    bool sidebarResizable = property->GetSidebarResizableValue(false);
    bool legacyDraggable = hasMin || hasMax || hasContent;
    if (!sidebarResizable && !legacyDraggable) {
        range.draggable = false;
        return range;
    }
    // Not draggable: min >= max (when both set)
    if (hasMin && hasMax) {
        float minPx = minSidebarOpt->ConvertToPxWithSize(tabsWidth);
        float maxPx = maxSidebarOpt->ConvertToPxWithSize(tabsWidth);
        if (GreatOrEqual(minPx, maxPx)) {
            range.draggable = false;
            return range;
        }
    }
    range.draggable = true;
    // minRange: explicit minSidebarWidth wins; SidebarResizable raises floor to 96vp default; legacy keeps 0.0f.
    if (hasMin) {
        range.minPx = minSidebarOpt->ConvertToPxWithSize(tabsWidth);
    } else {
        range.minPx = 0.0f;
    }
    if (sidebarResizable) {
        float defaultMinPx = static_cast<float>(DEFAULT_RESIZABLE_MIN_SIDEBAR_WIDTH.ConvertToPx());
        range.minPx = std::max(range.minPx, defaultMinPx);
    }
    // Calculate maxRange
    float maxFromContent = tabsWidth - dividerWidth;
    if (hasContent) {
        maxFromContent = tabsWidth - minContentOpt->ConvertToPxWithSize(tabsWidth) - dividerWidth;
    }
    float maxFromMax = tabsWidth - dividerWidth;
    if (hasMax) {
        maxFromMax = maxSidebarOpt->ConvertToPxWithSize(tabsWidth);
    }
    range.maxPx = std::min(maxFromMax, maxFromContent);
    // Ensure max >= min
    range.maxPx = std::max(range.maxPx, range.minPx);
    // Calculate initial position
    auto effectiveWidth = GetEffectiveSidebarWidth();
    float initialPx = DEFAULT_MIN_SIDE_BAR_WIDTH.ConvertToPx();
    if (effectiveWidth.has_value()) {
        initialPx = effectiveWidth->ConvertToPxWithSize(tabsWidth);
    } else if (realSideBarWidthPx_.has_value()) {
        initialPx = realSideBarWidthPx_.value();
    }
    range.initialWidthPx = std::clamp(initialPx, range.minPx, range.maxPx);
    return range;
}

bool TabsPattern::IsDividerDraggable() const
{
    // Divider must be visible (non-null, strokeWidth > 0, not percent).
    auto divider = GetEffectiveSidebarDividerConfig();
    if (divider.isNull || divider.strokeWidth.Value() <= 0.0f ||
        divider.strokeWidth.Unit() == DimensionUnit::PERCENT) {
        return false;
    }
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(host, false);
    auto property = host->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, false);
    // Only draggable while the sidebar is actually displayed: SIDEBAR_ADAPTABLE portrait is BOTTOMTABBAR with the divider GONE, so reject explicitly.
    // Guard: the display-mode check is a sidebarResizable feature; legacy min/max/content draggability is preserved regardless of display mode.
    bool sidebarResizable = property->GetSidebarResizableValue(false);
    if (sidebarResizable && GetActiveBarDisplayMode() != TabBarDisplayMode::SIDEBAR) {
        return false;
    }
    // SidebarResizable is the explicit drag switch: draggable with a 96vp default min and 20vp auto-collapse threshold (the latter only with showSidebarControlButton).
    if (sidebarResizable) {
        return true;
    }
    // Legacy: draggable when any of min/max/content range properties is set (extension, not replacement of the legacy path).
    auto minSidebarWidth = property->GetMinSidebarWidth();
    auto maxSidebarWidth = property->GetMaxSidebarWidth();
    auto minContentWidth = property->GetMinContentWidth();
    bool hasMin = minSidebarWidth.has_value() && minSidebarWidth->IsNonNegative();
    bool hasMax = maxSidebarWidth.has_value() && maxSidebarWidth->IsNonNegative();
    bool hasContent = minContentWidth.has_value() && minContentWidth->IsNonNegative();
    return hasMin || hasMax || hasContent;
}

void TabsPattern::ClampSideBarWidthToRange()
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto geometryNode = host->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    // Only clamp when in SIDEBAR display mode. When the display mode is BOTTOMTABBAR
    // (e.g., portrait after rotation), the geometry width reflects the portrait
    // dimensions, not the sidebar mode dimensions. Clamping here would incorrectly
    // shrink realSideBarWidthPx_ based on the wrong container width, and the
    // shrunk value would persist when rotating back to landscape (sidebar mode).
    if (currentBarDisplayMode_.value_or(TabBarDisplayMode::BOTTOMTABBAR) != TabBarDisplayMode::SIDEBAR) {
        return;
    }
    float tabsWidth = geometryNode->GetFrameSize().Width();

    auto range = CalcSideBarDragRange(tabsWidth);
    if (!range.draggable) {
        // Not draggable: reset realSideBarWidthPx_ so MeasureSideBar falls back
        // to property-based width (sidebarWidth → barWidth → 240vp default).
        if (realSideBarWidthPx_.has_value()) {
            realSideBarWidthPx_ = std::nullopt;
            preSideBarWidthPx_ = 0.0f;
            host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
            ScheduleSideBarBreakpointUpdate();
        }
        return;
    }

    // Draggable: determine the current sidebar width to clamp.
    // If realSideBarWidthPx_ has a value, use it (post-drag or previously clamped).
    // Otherwise, compute from effective sidebarWidth/barWidth, or fall back to 240vp default.
    float currentWidthPx = 0.0f;
    if (realSideBarWidthPx_.has_value()) {
        currentWidthPx = realSideBarWidthPx_.value();
    } else {
        auto effectiveWidth = GetEffectiveSidebarWidth();
        if (effectiveWidth.has_value()) {
            currentWidthPx = effectiveWidth->ConvertToPxWithSize(tabsWidth);
        } else {
            currentWidthPx = DEFAULT_MIN_SIDE_BAR_WIDTH.ConvertToPx();
        }
    }

    float clamped = std::clamp(currentWidthPx, range.minPx, range.maxPx);
    if (realSideBarWidthPx_.has_value() && NearEqual(clamped, realSideBarWidthPx_.value())) {
        return;
    }
    TAG_LOGD(AceLogTag::ACE_TABS, "ClampSideBarWidthToRange %{public}f -> %{public}f (min:%{public}f, max:%{public}f)",
        currentWidthPx, clamped, range.minPx, range.maxPx);
    realSideBarWidthPx_ = clamped;
    preSideBarWidthPx_ = clamped;
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsPattern::HandleDividerDragStart()
{
    if (!IsDividerDraggable()) {
        return;
    }
    // Block divider dragging while the sidebar collapse/expand switch animation runs — it conflicts with the animated width changes.
    if (IsSidebarCollapseSwitchBusy()) {
        isInDividerDrag_ = false;
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto geometryNode = host->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    float tabsWidth = geometryNode->GetFrameSize().Width();

    auto range = CalcSideBarDragRange(tabsWidth);
    if (!range.draggable) {
        isInDividerDrag_ = false;
        return;
    }
    // Use the actual sidebar geometry width as the drag starting point,
    // not the computed initialWidthPx (which may differ from what's rendered,
    // causing a jump and a persistent finger-to-divider offset).
    float currentWidthPx = range.initialWidthPx;
    if (sideBarNode_) {
        auto sideBarGeo = sideBarNode_->GetGeometryNode();
        if (sideBarGeo) {
            currentWidthPx = sideBarGeo->GetFrameSize().Width();
        }
    }
    currentWidthPx = std::clamp(currentWidthPx, range.minPx, range.maxPx);
    TAG_LOGI(AceLogTag::ACE_TABS, "Divider dragStart min:%{public}f max:%{public}f current:%{public}f",
        range.minPx, range.maxPx, currentWidthPx);
    isInDividerDrag_ = true;
    SetMouseStyle(MouseFormat::RESIZE_LEFT_RIGHT);
    minSideBarWidth_ = range.minPx;
    maxSideBarWidth_ = range.maxPx;
    realSideBarWidthPx_ = currentWidthPx;
    preSideBarWidthPx_ = currentWidthPx;
}

void TabsPattern::HandleDividerDragUpdate(float xOffset)
{
    if (!isInDividerDrag_) {
        return;
    }
    // If the collapse/expand switch animation started mid-drag (auto-collapse threshold crossed), end the drag and let the animation own the width transition — do NOT restore the width.
    if (IsSidebarCollapseSwitchBusy()) {
        isInDividerDrag_ = false;
        SetMouseStyle(MouseFormat::DEFAULT);
        autoCollapseAccumDelta_ = 0.0f;
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto layoutProperty = host->GetLayoutProperty<TabsLayoutProperty>();
    bool fireCallback = ShouldFireSidebarStatusChange();
    // Record pre-update status to fire onSidebarStatusChange exactly on EXPANDED↔COLLAPSED transitions (HIDDEN fired at the CollapseSideBar call site).
    std::optional<TabsSidebarStatus> prevStatus =
        fireCallback ? std::make_optional(EvaluateSidebarStatus()) : std::nullopt;
    // When the sidebar is on the right (sidebarPosition == END, adjusted for RTL),
    // dragging the divider leftwards (xOffset < 0) should widen the sidebar, and
    // dragging rightwards should narrow it — the opposite of the left-sidebar case.
    // Negate xOffset so the same width-update formula works for both sides.
    if (layoutProperty) {
        bool isRTL = layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL;
        auto sideBarPos = layoutProperty->GetSidebarPositionValue(BarPosition::START);
        bool sideBarOnLeft = (!isRTL && sideBarPos == BarPosition::START) ||
                             (isRTL && sideBarPos == BarPosition::END);
        if (!sideBarOnLeft) {
            xOffset = -xOffset;
        }
    }
    auto newWidth = preSideBarWidthPx_ + xOffset;
    if (GreatOrEqual(newWidth, minSideBarWidth_)) {
        // Normal range: clamp to [min, max], clear any accumulated collapse delta.
        autoCollapseAccumDelta_ = 0.0f;
        newWidth = std::min(newWidth, maxSideBarWidth_);
    } else {
        // Dragged below min: with sidebarResizable + control button, pin at min and accumulate the collapse delta (auto-collapse past threshold); otherwise min is a hard floor.
        bool sidebarResizable = layoutProperty && layoutProperty->GetSidebarResizableValue(false);
        if (sidebarResizable && showSidebarControlButton_) {
            // xOffset is the TOTAL displacement from dragStart, not a per-frame delta, so use the absolute distance dragged below min (summing += would trip the threshold instantly).
            float belowMin = minSideBarWidth_ - newWidth;
            newWidth = minSideBarWidth_;
            autoCollapseAccumDelta_ = belowMin;
            float thresholdPx = static_cast<float>(TAB_SIDEBAR_AUTO_COLLAPSE_THRESHOLD.ConvertToPx());
            if (GreatOrEqual(autoCollapseAccumDelta_, thresholdPx)) {
                auto sideBarPattern =
                    sideBarNode_ ? sideBarNode_->GetPattern<TabsSideBarPattern>() : nullptr;
                if (sideBarPattern) {
                    // Fire HIDDEN before CollapseSideBar takes over the slide-out animation.
                    if (prevStatus.has_value() && prevStatus.value() != TabsSidebarStatus::HIDDEN) {
                        lastSidebarStatus_ = TabsSidebarStatus::HIDDEN;
                        FireSidebarStatusChangeDeferred(TabsSidebarStatus::HIDDEN);
                    }
                    sideBarPattern->CollapseSideBar();
                    autoCollapseAccumDelta_ = 0.0f;
                    return; // CollapseSideBar takes over; do not update width here.
                }
            }
        } else {
            newWidth = minSideBarWidth_;
        }
    }
    if (realSideBarWidthPx_.has_value() && NearEqual(realSideBarWidthPx_.value(), newWidth)) {
        return;
    }
    realSideBarWidthPx_ = newWidth;
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    ScheduleSideBarBreakpointUpdate();
    // Fire onSidebarStatusChange on EXPANDED↔COLLAPSED transitions during drag; HIDDEN is fired at the CollapseSideBar() call site above.
    if (prevStatus.has_value()) {
        auto curStatus = EvaluateSidebarStatus();
        if (curStatus != prevStatus.value() && curStatus != TabsSidebarStatus::HIDDEN) {
            lastSidebarStatus_ = curStatus;
            FireSidebarStatusChangeDeferred(curStatus);
        }
    }
}

void TabsPattern::ScheduleSideBarBreakpointUpdate()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    // OnModifyDone is not called during drag-triggered layout, so defer the breakpoint check to AddAfterLayoutTask (after the sidebar width is applied).
    auto sideBarPattern = sideBarNode_ ? sideBarNode_->GetPattern<TabsSideBarPattern>() : nullptr;
    if (!sideBarPattern) {
        return;
    }
    auto context = host->GetContext();
    if (!context) {
        return;
    }
    context->AddAfterLayoutTask(
        [weakSideBar = WeakPtr<TabsSideBarPattern>(sideBarPattern)]() {
            auto sbPattern = weakSideBar.Upgrade();
            CHECK_NULL_VOID(sbPattern);
            sbPattern->NotifySideBarWidthChangedForBreakpoint();
        });
}

void TabsPattern::HandleDividerDragEnd()
{
    if (!isInDividerDrag_) {
        return;
    }
    TAG_LOGI(AceLogTag::ACE_TABS, "Divider dragEnd width:%{public}f", realSideBarWidthPx_.value_or(-1.0f));
    isInDividerDrag_ = false;
    SetMouseStyle(MouseFormat::DEFAULT);
    preSideBarWidthPx_ = realSideBarWidthPx_.value_or(preSideBarWidthPx_);
    autoCollapseAccumDelta_ = 0.0f;
    // Transitions are fired during drag in HandleDividerDragUpdate; dragEnd emits no extra callback.
}

void TabsPattern::HandleDividerDragCancel()
{
    if (!isInDividerDrag_) {
        return;
    }
    TAG_LOGI(AceLogTag::ACE_TABS, "Divider dragCancel restore width:%{public}f", preSideBarWidthPx_);
    isInDividerDrag_ = false;
    SetMouseStyle(MouseFormat::DEFAULT);
    // Restore to the width before drag started.
    realSideBarWidthPx_ = preSideBarWidthPx_;
    autoCollapseAccumDelta_ = 0.0f;
    // If the width was restored across a breakpoint, emit the transition.
    auto host = GetHost();
    if (host) {
        if (ShouldFireSidebarStatusChange()) {
            auto status = EvaluateSidebarStatus();
            if (!lastSidebarStatus_.has_value() || lastSidebarStatus_.value() != status) {
                lastSidebarStatus_ = status;
                FireSidebarStatusChangeDeferred(status);
            }
        }
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
    ScheduleSideBarBreakpointUpdate();
}

void TabsPattern::InitDividerMouseEvent(const RefPtr<InputEventHub>& inputHub)
{
    if (!inputHub || hoverEvent_ || dividerMouseEvent_) {
        return;
    }

    auto mouseTask = [weak = WeakClaim(this)](MouseInfo& info) {
        auto pattern = weak.Upgrade();
        if (pattern) {
            pattern->OnDividerMouseEvent(info);
        }
    };
    dividerMouseEvent_ = MakeRefPtr<InputEvent>(std::move(mouseTask));
    inputHub->AddOnMouseEvent(dividerMouseEvent_);

    auto hoverTask = [weak = WeakClaim(this)](bool isHover) {
        auto pattern = weak.Upgrade();
        if (pattern) {
            pattern->OnDividerHover(isHover);
        }
    };
    hoverEvent_ = MakeRefPtr<InputEvent>(std::move(hoverTask));
    inputHub->AddOnHoverEvent(hoverEvent_);
}

void TabsPattern::OnDividerHover(bool isHover)
{
    if (isInDividerDrag_) {
        return;
    }
    if (!IsDividerDraggable()) {
        SetMouseStyle(MouseFormat::DEFAULT);
        return;
    }
    if (isHover) {
        SetMouseStyle(MouseFormat::RESIZE_LEFT_RIGHT);
    } else {
        SetMouseStyle(MouseFormat::DEFAULT);
    }
}

void TabsPattern::OnDividerMouseEvent(MouseInfo& info)
{
    if (info.GetAction() != MouseAction::RELEASE) {
        return;
    }
    auto dividerFrameNode = GetSideBarDividerNode();
    CHECK_NULL_VOID(dividerFrameNode);
    auto defaultRect = RectF();
    auto responseMouseRegionList = dividerFrameNode->GetResponseRegionList(defaultRect,
        static_cast<int32_t>(SourceType::MOUSE), static_cast<int32_t>(SourceTool::MOUSE));
    auto localParentPoint = PointF(static_cast<float>(info.GetLocalLocation().GetX()),
        static_cast<float>(info.GetLocalLocation().GetY()));
    if (dividerFrameNode->InResponseRegionList(localParentPoint, responseMouseRegionList)) {
        return;
    }
    SetMouseStyle(MouseFormat::DEFAULT);
}

void TabsPattern::SetMouseStyle(MouseFormat format)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContext();
    CHECK_NULL_VOID(context);
    auto frameNodeId = host->GetId();
    int32_t windowId = static_cast<int32_t>(context->GetFocusWindowId());
#ifdef WINDOW_SCENE_SUPPORTED
    windowId = static_cast<int32_t>(WindowSceneHelper::GetFocusSystemWindowId(host));
#endif
    context->SetMouseStyleHoldNode(frameNodeId);
    context->ChangeMouseStyle(frameNodeId, format, windowId);
    context->FreeMouseStyleHoldNode(frameNodeId);
}

void TabsPattern::AddDividerHotZoneRect()
{
    auto dividerNode = GetSideBarDividerNode();
    CHECK_NULL_VOID(dividerNode);
    auto geometryNode = dividerNode->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto dividerHeight = geometryNode->GetFrameSize().Height();
    auto dividerWidth = geometryNode->GetFrameSize().Width();

    OffsetF hotZoneOffset;
    hotZoneOffset.SetX(-TABS_DIVIDER_HOT_ZONE_HORIZONTAL_PADDING.ConvertToPx());
    SizeF hotZoneSize;
    hotZoneSize.SetWidth(dividerWidth + TABS_DIVIDER_HOT_ZONE_HORIZONTAL_PADDING_NUM *
        TABS_DIVIDER_HOT_ZONE_HORIZONTAL_PADDING.ConvertToPx());
    hotZoneSize.SetHeight(dividerHeight);
    DimensionRect hotZoneRegion;
    hotZoneRegion.SetSize(DimensionSize(Dimension(hotZoneSize.Width()), Dimension(hotZoneSize.Height())));
    hotZoneRegion.SetOffset(DimensionOffset(Dimension(hotZoneOffset.GetX()), Dimension(hotZoneOffset.GetY())));
    std::vector<DimensionRect> mouseRegion;
    mouseRegion.emplace_back(hotZoneRegion);

    auto dividerGestureHub = dividerNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(dividerGestureHub);
    dividerGestureHub->SetMouseResponseRegion(mouseRegion);
    dividerNode->SetHitTestMode(HitTestMode::HTMTRANSPARENT);

    OffsetF dragRectOffset(-TABS_DEFAULT_DRAG_REGION.ConvertToPx(), 0.0f);
    RectF dragRect;
    dragRect.SetOffset(dragRectOffset);
    dragRect.SetSize(SizeF(TABS_DEFAULT_DRAG_REGION.ConvertToPx() * TABS_DEFAULT_HALF + dividerWidth, dividerHeight));

    std::vector<DimensionRect> responseRegion;
    DimensionOffset responseOffset(dragRectOffset);
    DimensionRect responseRect(Dimension(dragRect.Width(), DimensionUnit::PX),
        Dimension(dragRect.Height(), DimensionUnit::PX), responseOffset);
    responseRegion.emplace_back(responseRect);
    dividerGestureHub->SetResponseRegion(responseRegion);
}

float TabsPattern::CalcSidebarOutsideTranslateX() const
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(host, 0.0f);
    auto sideBar = GetSideBarNode();
    auto sideBarDivider = GetSideBarDividerNode();
    CHECK_NULL_RETURN(sideBar && sideBarDivider, 0.0f);
    auto sideBarGeo = sideBar->GetGeometryNode();
    float sideBarWidth = sideBarGeo ? sideBarGeo->GetFrameSize().Width() : 0.0f;
    auto dividerGeo = sideBarDivider->GetGeometryNode();
    float dividerWidth = dividerGeo ? dividerGeo->GetFrameSize().Width() : 0.0f;
    auto layoutProperty = host->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(layoutProperty, 0.0f);
    auto sideBarPos = layoutProperty->GetSidebarPositionValue(BarPosition::START);
    bool isRTL = layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL;
    bool sideBarOnLeft = (!isRTL && sideBarPos == BarPosition::START) ||
                         (isRTL && sideBarPos == BarPosition::END);
    float outsideOffset = sideBarWidth + dividerWidth;
    return sideBarOnLeft ? -outsideOffset : outsideOffset;
}

void TabsPattern::ApplyEnteringElementInitialTransform(TabBarDisplayMode toMode)
{
    if (toMode == TabBarDisplayMode::SIDEBAR) {
        float outsideX = CalcSidebarOutsideTranslateX();
        ApplyEnteringSidebarInitialTransform(outsideX);
        return;
    }
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    auto tabBarDivider = AceType::DynamicCast<FrameNode>(host->GetDivider());
    auto layoutProperty = host->GetLayoutProperty<TabsLayoutProperty>();
    bool keepNode = layoutProperty && layoutProperty->GetKeepTabBarInSideBarValue(false);
    if (!keepNode) {
        ApplyEnteringBottomTabBarInitialTransform(tabBar, tabBarDivider);
    }
}

void TabsPattern::ApplyEnteringSidebarInitialTransform(float outsideX)
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto sideBar = GetSideBarNode();
    CHECK_NULL_VOID(sideBar);
    auto sideBarDivider = GetSideBarDividerNode();
    CHECK_NULL_VOID(sideBarDivider);
    auto sideBarRC = sideBar->GetRenderContext();
    CHECK_NULL_VOID(sideBarRC);
    auto dividerRC = sideBarDivider->GetRenderContext();
    CHECK_NULL_VOID(dividerRC);
    // Sidebar + divider enter from outside; tabBar is the exiting element — its current
    // state IS the animation start state, no initialization needed.
    sideBarRC->UpdateTransformTranslate({ outsideX, 0.0f, 0.0f });
    dividerRC->UpdateTransformTranslate({ outsideX, 0.0f, 0.0f });
}

void TabsPattern::ApplyEnteringBottomTabBarInitialTransform(const RefPtr<FrameNode>& tabBar,
    const RefPtr<FrameNode>& tabBarDivider)
{
    CHECK_NULL_VOID(tabBar);
    auto tabBarRC = tabBar->GetRenderContext();
    CHECK_NULL_VOID(tabBarRC);
    if (isFloatingBar_) {
        float scaleX = FLOATING_BAR_ENTER_SCALE * baseFloatingScale_;
        tabBarRC->UpdateTransformScale({ scaleX, scaleX });
    } else {
        // Non-floating bottom tabbar: enter from below by its own height + divider height.
        float tabHeight = 0.0f;
        auto geo = tabBar->GetGeometryNode();
        CHECK_NULL_VOID(geo);
        tabHeight += geo->GetFrameSize().Height();
        if (tabBarDivider) {
            auto divGeo = tabBarDivider->GetGeometryNode();
            CHECK_NULL_VOID(divGeo);
            tabHeight += divGeo->GetFrameSize().Height();
        }
        tabBarRC->UpdateTransformTranslate({ 0.0f, tabHeight, 0.0f });
        if (tabBarDivider) {
            auto divRC = tabBarDivider->GetRenderContext();
            CHECK_NULL_VOID(divRC);
            divRC->UpdateTransformTranslate({ 0.0f, tabHeight, 0.0f });
        }
    }
    tabBarRC->UpdateOpacity(0.0);
    if (tabBarDivider) {
        auto divRC = tabBarDivider->GetRenderContext();
        CHECK_NULL_VOID(divRC);
        divRC->UpdateOpacity(0.0);
    }
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto bgMaskNode = host->HasBackgroundMaskNode() ?
        AceType::DynamicCast<FrameNode>(host->GetBackgroundMask()) : nullptr;
    CHECK_NULL_VOID(bgMaskNode);
    auto bgMaskRC = bgMaskNode->GetRenderContext();
    bgMaskRC->UpdateOpacity(0.0);
}

void TabsPattern::ResetDisplayModeSwitchTransforms()
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    auto sideBar = GetSideBarNode();
    auto sideBarDivider = GetSideBarDividerNode();
    auto tabBarDivider = AceType::DynamicCast<FrameNode>(host->GetDivider());
    auto bgMaskNode = host->HasBackgroundMaskNode() ?
        AceType::DynamicCast<FrameNode>(host->GetBackgroundMask()) : nullptr;
    auto layoutProperty = host->GetLayoutProperty<TabsLayoutProperty>();
    bool keepMode = layoutProperty && layoutProperty->GetKeepTabBarInSideBarValue(false);

    if (tabBar && !keepMode) {
        auto renderContext = tabBar->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        renderContext->UpdateTransformScale({ baseFloatingScale_, baseFloatingScale_ });
        if (!isFloatingTopBar_) {
            renderContext->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
        }
        renderContext->UpdateOpacity(1.0);
    }
    if (sideBar) {
        auto renderContext = sideBar->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        renderContext->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
    }
    if (sideBarDivider && !keepMode) {
        auto renderContext = sideBarDivider->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        renderContext->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
    }
    if (tabBarDivider) {
        auto renderContext = tabBarDivider->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        renderContext->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
        auto property = host->GetLayoutProperty<TabsLayoutProperty>();
        CHECK_NULL_VOID(property);
        float opacity = 1.0f;
        if (property->HasDivider() && property->GetDividerValue().isNull) {
            opacity = 0.0f;
        }
        renderContext->UpdateOpacity(opacity);
    }
    if (bgMaskNode) {
        auto renderContext = bgMaskNode->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        renderContext->UpdateOpacity(1.0);
    }
}

void TabsPattern::StartDisplayModeSwitchAnimation(TabBarDisplayMode fromMode, TabBarDisplayMode toMode)
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    bool isInterrupting = isOnDisplayModeSwitchAnimation_;
    isOnDisplayModeSwitchAnimation_ = true;
    displayModeAnimTarget_ = toMode;
    if (!isInterrupting) {
        displayModeAnimCount_ = 0;
        ApplyEnteringElementInitialTransform(toMode);
    }
    auto finishCb = [weakPattern = WeakClaim(this)]() {
        auto pattern = weakPattern.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->OnDisplayModeSwitchAnimationsFinished();
    };
    bool toSidebar = (toMode == TabBarDisplayMode::SIDEBAR);
    float outsideX = CalcSidebarOutsideTranslateX();
    if (isFloatingBar_) {
        StartFloatingTabBarAnimation(toSidebar, outsideX, baseFloatingScale_, finishCb);
        return;
    }
    auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    CHECK_NULL_VOID(tabBar);
    auto geometry = tabBar->GetGeometryNode();
    CHECK_NULL_VOID(geometry);
    float tabHeight = geometry->GetFrameSize().Height();
    auto tabBarDividerForHeight = AceType::DynamicCast<FrameNode>(host->GetDivider());
    if (tabBarDividerForHeight) {
        auto geometry = tabBarDividerForHeight->GetGeometryNode();
        CHECK_NULL_VOID(geometry);
        tabHeight += geometry->GetFrameSize().Height();
    }
    StartNonFloatingTabBarAnimation(toSidebar, outsideX, tabHeight, finishCb);
}

void TabsPattern::StartNonFloatingTabBarAnimation(
    bool toSidebar, float outsideX, float tabHeight, const std::function<void()>& finishCb)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContextRefPtr();
    CHECK_NULL_VOID(context);

    AnimationOption opt;
    opt.SetCurve(DISPLAY_MODE_TRANSLATE_CURVE);
    opt.SetDuration(DISPLAY_MODE_ANIMATION_DURATION);
    opt.SetOnFinishEvent(finishCb);
    displayModeAnimCount_++;
    tabBarEnterExitAnim_ = AnimationUtils::StartAnimation(opt,
        [weakPattern = WeakClaim(this), toSidebar, outsideX, tabHeight]() {
        auto pattern = weakPattern.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->ApplyNonFloatingTabBarAnimClosure(toSidebar, outsideX, tabHeight);
    }, opt.GetOnFinishEvent(), nullptr, context);
}

void TabsPattern::ApplyNonFloatingTabBarAnimClosure(bool toSidebar, float outsideX, float tabHeight)
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(tabsNode);
    auto context = tabsNode->GetContext();
    CHECK_NULL_VOID(context);

    tabsNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    context->FlushUITasks();

    auto sideBar = GetSideBarNode();
    auto sideBarDivider = GetSideBarDividerNode();
    auto tabBar = AceType::DynamicCast<FrameNode>(tabsNode->GetTabBar());
    auto tabBarDivider = AceType::DynamicCast<FrameNode>(tabsNode->GetDivider());
    auto bgMaskNode = tabsNode->HasBackgroundMaskNode() ?
        AceType::DynamicCast<FrameNode>(tabsNode->GetBackgroundMask()) : nullptr;
    auto layoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    bool keepMode = layoutProperty && layoutProperty->GetKeepTabBarInSideBarValue(false);

    float sideTranslateX = toSidebar ? 0.0f : outsideX;
    if (sideBar) {
        auto renderContext = sideBar->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        renderContext->UpdateTransformTranslate({ sideTranslateX, 0.0f, 0.0f });
    }
    if (sideBarDivider) {
        auto renderContext = sideBarDivider->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        renderContext->UpdateTransformTranslate({ sideTranslateX, 0.0f, 0.0f });
    }
    if (tabBar && !keepMode) {
        auto renderContext = tabBar->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        if (toSidebar) {
            renderContext->UpdateTransformTranslate({ 0.0f, tabHeight, 0.0f });
            renderContext->UpdateOpacity(0.0);
        } else if (!isFloatingTopBar_) {
            renderContext->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
            renderContext->UpdateOpacity(1.0);
        }
    }
    if (tabBarDivider && !keepMode) {
        auto renderContext = tabBarDivider->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        if (toSidebar) {
            renderContext->UpdateTransformTranslate({ 0.0f, tabHeight, 0.0f });
            renderContext->UpdateOpacity(0.0);
        } else {
            renderContext->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
            renderContext->UpdateOpacity(1.0);
        }
    }
    float exitOpacity = toSidebar ? 0.0f : 1.0f;
    if (bgMaskNode) {
        auto renderContext = bgMaskNode->GetRenderContext();
        CHECK_NULL_VOID(renderContext);
        renderContext->UpdateOpacity(exitOpacity);
    }
}

void TabsPattern::StartFloatingTabBarAnimation(
    bool toSidebar, float outsideX, float baseScale, const std::function<void()>& finishCb)
{
    StartFloatingSidebarTranslateAnim(toSidebar, outsideX, finishCb);
    if (toSidebar) {
        StartFloatingTabBarExitAnim(baseScale, finishCb);
    } else {
        StartFloatingTabBarEnterAnim(baseScale, finishCb);
    }
}

void TabsPattern::StartFloatingSidebarTranslateAnim(
    bool toSidebar, float outsideX, const std::function<void()>& finishCb)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContextRefPtr();
    CHECK_NULL_VOID(context);

    AnimationOption sidebarOpt;
    sidebarOpt.SetCurve(DISPLAY_MODE_TRANSLATE_CURVE);
    sidebarOpt.SetOnFinishEvent(finishCb);
    sidebarOpt.SetDuration(DISPLAY_MODE_ANIMATION_DURATION);
    displayModeAnimCount_++;
    sidebarTranslateAnim_ = AnimationUtils::StartAnimation(sidebarOpt,
        [weakPattern = WeakClaim(this), toSidebar, outsideX]() {
        auto pattern = weakPattern.Upgrade();
        CHECK_NULL_VOID(pattern);
        auto host = pattern->GetHost();
        CHECK_NULL_VOID(host);
        auto context = host->GetContext();
        CHECK_NULL_VOID(context);
        auto sideBar = pattern->GetSideBarNode();
        auto sideBarDivider = pattern->GetSideBarDividerNode();
        CHECK_NULL_VOID(sideBar && sideBarDivider);
        auto sideBarRC = sideBar->GetRenderContext();
        auto dividerRC = sideBarDivider->GetRenderContext();
        CHECK_NULL_VOID(sideBarRC && dividerRC);

        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        context->FlushUITasks();

        if (toSidebar) {
            sideBarRC->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
            dividerRC->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
        } else {
            sideBarRC->UpdateTransformTranslate({ outsideX, 0.0f, 0.0f });
            dividerRC->UpdateTransformTranslate({ outsideX, 0.0f, 0.0f });
        }
    }, sidebarOpt.GetOnFinishEvent(), nullptr, context);
}

void TabsPattern::StartFloatingTabBarExitAnim(float baseScale, const std::function<void()>& finishCb)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContextRefPtr();
    CHECK_NULL_VOID(context);

    AnimationOption phase1Opt;
    phase1Opt.SetCurve(DISPLAY_MODE_FLOATING_CURVE);
    phase1Opt.SetDuration(DISPLAY_MODE_ANIMATION_DURATION);
    tabBarEnterExitAnim_ = AnimationUtils::StartAnimation(phase1Opt, [weakPattern = WeakClaim(this), baseScale]() {
        auto pattern = weakPattern.Upgrade();
        CHECK_NULL_VOID(pattern);
        auto host = AceType::DynamicCast<TabsNode>(pattern->GetHost());
        CHECK_NULL_VOID(host);
        auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
        CHECK_NULL_VOID(tabBar);
        auto tabBarRC = tabBar->GetRenderContext();
        CHECK_NULL_VOID(tabBarRC);
        float sx = FLOATING_BAR_PHASE1_SCALE_X * baseScale;
        float sy = FLOATING_BAR_PHASE1_SCALE_Y * baseScale;
        tabBarRC->UpdateTransformScale({ sx, sy });
    }, nullptr, nullptr, context);

    AnimationOption phase2Opt;
    phase2Opt.SetCurve(DISPLAY_MODE_FLOATING_CURVE);
    phase2Opt.SetDelay(DISPLAY_MODE_FLOATING_PHASE2_DELAY);
    phase2Opt.SetDuration(DISPLAY_MODE_ANIMATION_DURATION);
    phase2Opt.SetOnFinishEvent(finishCb);
    displayModeAnimCount_++;
    AnimationUtils::StartAnimation(phase2Opt, [weakPattern = WeakClaim(this), baseScale]() {
        auto pattern = weakPattern.Upgrade();
        CHECK_NULL_VOID(pattern);
        auto host = AceType::DynamicCast<TabsNode>(pattern->GetHost());
        CHECK_NULL_VOID(host);
        auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
        auto tabBarDivider = AceType::DynamicCast<FrameNode>(host->GetDivider());
        auto bgMaskNode = host->HasBackgroundMaskNode() ?
            AceType::DynamicCast<FrameNode>(host->GetBackgroundMask()) : nullptr;
        CHECK_NULL_VOID(tabBar);
        auto tabBarRC = tabBar->GetRenderContext();
        CHECK_NULL_VOID(tabBarRC);
        float s = FLOATING_BAR_ENTER_SCALE * baseScale;
        tabBarRC->UpdateTransformScale({ s, s });
        tabBarRC->UpdateOpacity(0.0);
        if (tabBarDivider) {
            tabBarDivider->GetRenderContext()->UpdateOpacity(0.0);
        }
        if (bgMaskNode) {
            bgMaskNode->GetRenderContext()->UpdateOpacity(0.0);
        }
    }, phase2Opt.GetOnFinishEvent(), nullptr, context);
}

void TabsPattern::StartFloatingTabBarEnterAnim(float baseScale, const std::function<void()>& finishCb)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto context = host->GetContextRefPtr();
    CHECK_NULL_VOID(context);

    AnimationOption opt;
    opt.SetCurve(DISPLAY_MODE_FLOATING_CURVE);
    opt.SetDuration(DISPLAY_MODE_ANIMATION_DURATION);
    opt.SetOnFinishEvent(finishCb);
    displayModeAnimCount_++;
    tabBarEnterExitAnim_ = AnimationUtils::StartAnimation(opt, [weakPattern = WeakClaim(this), baseScale]() {
        auto pattern = weakPattern.Upgrade();
        CHECK_NULL_VOID(pattern);
        auto host = AceType::DynamicCast<TabsNode>(pattern->GetHost());
        CHECK_NULL_VOID(host);
        auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
        auto tabBarDivider = AceType::DynamicCast<FrameNode>(host->GetDivider());
        auto bgMaskNode = host->HasBackgroundMaskNode() ?
            AceType::DynamicCast<FrameNode>(host->GetBackgroundMask()) : nullptr;
        CHECK_NULL_VOID(tabBar);
        auto tabBarRC = tabBar->GetRenderContext();
        CHECK_NULL_VOID(tabBarRC);
        tabBarRC->UpdateTransformScale({ baseScale, baseScale });
        tabBarRC->UpdateOpacity(1.0);
        if (tabBarDivider && !pattern->IsTabBarDividerNull()) {
            tabBarDivider->GetRenderContext()->UpdateOpacity(1.0);
        }
        if (bgMaskNode) {
            bgMaskNode->GetRenderContext()->UpdateOpacity(1.0);
        }
    }, opt.GetOnFinishEvent(), nullptr, context);
}

bool TabsPattern::IsShowBottomBarOnSidebarCollapseEnabled() const
{
    auto tabsNode = AceType::DynamicCast<TabsNode>(GetHost());
    if (!tabsNode) {
        return false;
    }
    auto layoutProperty = tabsNode->GetLayoutProperty<TabsLayoutProperty>();
    if (!layoutProperty) {
        return false;
    }
    return layoutProperty->GetShowBottomBarOnSidebarCollapseValue(false);
}

bool TabsPattern::IsTabBarBottomStyle() const
{
    // Floating bars always count as bottom bars (they float at the bottom).
    if (isFloatingBar_) {
        return true;
    }
    // Normal bars only when actually placed at the bottom: the tabs content is
    // horizontal (not vertical) and the bar position is END (bottom).
    auto property = GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(property, false);
    bool isVertical = property->GetAxis().value_or(Axis::HORIZONTAL) == Axis::VERTICAL;
    bool isBarPositionEnd = property->GetTabBarPosition().value_or(BarPosition::START) == BarPosition::END;
    bool isTopLayoutStyle = property->GetBarLayoutStyleValue(TabBarLayoutStyle::BOTTOM) == TabBarLayoutStyle::TOP;
    bool bottomStyle = !isVertical && isBarPositionEnd && !isTopLayoutStyle;
    return bottomStyle;
}

bool TabsPattern::IsTabBarNodeVisible() const
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(host, false);
    auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    CHECK_NULL_RETURN(tabBar, false);
    auto tabBarLayoutProperty = tabBar->GetLayoutProperty();
    CHECK_NULL_RETURN(tabBarLayoutProperty, false);
    return tabBarLayoutProperty->GetVisibilityValue(VisibleType::VISIBLE) != VisibleType::GONE;
}

bool TabsPattern::IsTabBarDividerNull() const
{
    // A divider explicitly set to null is hidden by the model layer purely via
    // divider-node opacity 0 (the layout property keeps strokeWidth 1.0). The
    // display-mode switch animations must not un-hide it: opacity restores
    // only apply to a real (non-null) divider. A never-set divider keeps the
    // default TabsItemDivider (isNull == false), so it is unaffected.
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_RETURN(host, false);
    auto layoutProperty = host->GetLayoutProperty<TabsLayoutProperty>();
    CHECK_NULL_RETURN(layoutProperty, false);
    return layoutProperty->GetDivider().value_or(TabsItemDivider()).isNull;
}

TabsPattern::TabBarTransitionNodes TabsPattern::GetTabBarTransitionNodes() const
{
    TabBarTransitionNodes nodes;
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    if (!host) {
        return nodes;
    }
    nodes.tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    nodes.tabBarDivider = AceType::DynamicCast<FrameNode>(host->GetDivider());
    nodes.bgMaskNode = host->HasBackgroundMaskNode() ?
        AceType::DynamicCast<FrameNode>(host->GetBackgroundMask()) : nullptr;
    return nodes;
}

bool TabsPattern::IsKeepTabBarInSideBarMode() const
{
    auto layoutProperty = GetLayoutProperty<TabsLayoutProperty>();
    return layoutProperty && layoutProperty->GetKeepTabBarInSideBarValue(false);
}

void TabsPattern::UpdateTabBarTransitionOpacity(
    const TabBarTransitionNodes& nodes, float opacity, bool withBackgroundMask)
{
    if (nodes.tabBar) {
        auto tabBarRC = nodes.tabBar->GetRenderContext();
        if (tabBarRC) {
            tabBarRC->UpdateOpacity(opacity);
        }
    }
    if (nodes.tabBarDivider && (opacity == 0.0f || !IsTabBarDividerNull())) {
        auto dividerRC = nodes.tabBarDivider->GetRenderContext();
        if (dividerRC) {
            dividerRC->UpdateOpacity(opacity);
        }
    }
    if (withBackgroundMask && nodes.bgMaskNode) {
        auto bgMaskRC = nodes.bgMaskNode->GetRenderContext();
        if (bgMaskRC) {
            bgMaskRC->UpdateOpacity(opacity);
        }
    }
}

bool TabsPattern::WillBottomBarJoinCollapseSwitch(bool toCollapsed) const
{
    // Whether the bottom tab bar actually participates in (this phase of) the
    // sidebar collapse/expand switch: it must be a bottom-style bar, and
    // - collapse: showBottomBarOnSidebarCollapse is enabled (read at use time);
    // - expand: hiding the bar with the sidebar restore is an invariant — a
    //   currently visible bar joins the switch so its exit is animated
    //   (whether the collapse switch is the one that showed it no longer
    //   matters). A GONE bar has nothing to animate.
    // keepTabBarInSideBar keeps the tab bar visible in the sidebar
    // arrangement, so on expand the bar never joins the switch in that mode.
    if (!IsTabBarBottomStyle()) {
        return false;
    }
    if (toCollapsed) {
        return IsShowBottomBarOnSidebarCollapseEnabled();
    }
    if (IsKeepTabBarInSideBarMode()) {
        return false;
    }
    return IsTabBarNodeVisible();
}

void TabsPattern::RequestSidebarCollapseSwitchAnimation(bool toCollapsed)
{
    // One switch at a time: reject while another request is pending or a
    // switch animation is still running.
    if (IsSidebarCollapseSwitchBusy()) {
        TAG_LOGI(AceLogTag::ACE_TABS,
            "Sidebar collapse switch request rejected while busy, toCollapsed=%{public}d", toCollapsed);
        return;
    }
    sidebarCollapseSwitchState_ = toCollapsed ? SidebarCollapseSwitchState::COLLAPSE_REQUESTED
                                              : SidebarCollapseSwitchState::EXPAND_REQUESTED;
    TAG_LOGI(AceLogTag::ACE_TABS,
        "Sidebar collapse switch requested, toCollapsed=%{public}d", toCollapsed);
}

void TabsPattern::StartSidebarCollapseSwitchAnimation()
{
    // Invoked from the after-layout task of the pass-1 layout: the entering
    // components now have valid geometry, apply their initial transforms and
    // start the single two-phase switch animation.
    if (sidebarCollapseSwitchState_ != SidebarCollapseSwitchState::COLLAPSE_REQUESTED &&
        sidebarCollapseSwitchState_ != SidebarCollapseSwitchState::EXPAND_REQUESTED) {
        return;
    }
    bool toCollapsed = IsSidebarCollapseSwitchToCollapsed();
    sidebarCollapseSwitchState_ = toCollapsed ? SidebarCollapseSwitchState::COLLAPSE_ANIMATING
                                              : SidebarCollapseSwitchState::EXPAND_ANIMATING;
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    auto tabBarDivider = AceType::DynamicCast<FrameNode>(host->GetDivider());
    auto context = host->GetContextRefPtr();
    CHECK_NULL_VOID(context);
    CHECK_NULL_VOID(tabBar);
    TAG_LOGI(AceLogTag::ACE_TABS,
        "Start sidebar collapse switch animation, toCollapsed=%{public}d", toCollapsed);

    // The collapse button icon morph belongs to the concrete animation path: it
    // starts together with the two-pass switch animation (not at registration
    // time in TabsSideBarPattern::OnCollapseButtonClick).
    auto sideBar = GetSideBarNode();
    auto sideBarPattern = sideBar ? sideBar->GetPattern<TabsSideBarPattern>() : nullptr;
    if (sideBarPattern) {
        sideBarPattern->AnimateCollapseButtonIconRotation(toCollapsed);
    }

    // showBottomBarOnSidebarCollapse only decides whether the bottom tab bar
    // additionally joins the collapse-direction switch; the two-pass sidebar
    // slide itself always runs (merged with the former legacy slide path). The
    // bar joins only when it is a bottom-style bar (floating bar, or a normal
    // bar actually at the bottom: not vertical + barPosition END) — other
    // placements never animate; on expand direction they are hidden instantly
    // at animation start instead (HideTabBarForSidebarRestore below).
    bool withBottomBar = WillBottomBarJoinCollapseSwitch(toCollapsed);
    // Freeze the participation decision for the whole switch: the animation-
    // phase masking in the layout algorithm reads this flag (not the live
    // property), so flipping showBottomBarOnSidebarCollapse mid-animation
    // cannot diverge pass-2/finish from the started animation (a mid-flight
    // property flip then takes effect on the NEXT switch).
    sidebarCollapseSwitchWithBottomBar_ = withBottomBar;

    // Wrap the entering element's start-position transforms in ExecuteWithoutAnimation so RSNode applies them instantly instead of interpolating from a stale value (previous FORWARDS fill or unset first-collapse property), which would produce a visible jump at animation start.
    AnimationUtils::ExecuteWithoutAnimation(
        [&]() {
            if (toCollapsed) {
                ApplySideBarTranslate(0.0f);
                if (withBottomBar) {
                    ApplyEnteringBottomTabBarInitialTransform(tabBar, tabBarDivider);
                }
            } else {
                ApplyEnteringSidebarInitialTransform(CalcSidebarOutsideTranslateX());
            }
        },
        context);
    if (!toCollapsed && !withBottomBar) {
        // Expand without the bar joining the switch animation: hide any still-visible bar instantly BEFORE StartAnimation (non-bottom placements never animate; hiding the bar with the sidebar restore is an invariant). This is a visibility flip, so it stays outside the transform-only ExecuteWithoutAnimation scope above.
        HideTabBarForSidebarRestore();
    }

    // The bottom bar exit target (expand direction) needs the bar height,
    // captured from the pass-1 geometry before the animation starts.
    float tabHeight = 0.0f;
    auto tabBarGeo = tabBar->GetGeometryNode();
    if (tabBarGeo) {
        tabHeight += tabBarGeo->GetFrameSize().Height();
    }
    if (tabBarDivider) {
        auto dividerGeo = tabBarDivider->GetGeometryNode();
        if (dividerGeo) {
            tabHeight += dividerGeo->GetFrameSize().Height();
        }
    }

    // Animation split by bottom bar type (spec):
    //  - normal bar: tab bar and sidebar both translate on the same 228/30
    //    spring, so they are folded into ONE animation and move in sync;
    //  - floating bar: the tab bar does scale+opacity on the floating 228/20
    //    spring while the sidebar translates on 228/30 — the curves differ,
    //    so a SECOND animation is started for the bar alongside the first.
    // The pass-2 re-entrant layout and the sidebar slide always live in the
    // first (228/30) animation; its finish event drives the state machine.
    bool floatingBar = isFloatingBar_;
    AnimationOption option;
    option.SetDuration(SIDEBAR_COLLAPSE_SWITCH_ANIM_DURATION);
    option.SetCurve(DISPLAY_MODE_TRANSLATE_CURVE);
    option.SetOnFinishEvent([weakPattern = WeakClaim(this), toCollapsed, withBottomBar]() {
        auto pattern = weakPattern.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->OnSidebarCollapseSwitchAnimationFinished(toCollapsed, withBottomBar);
    });
    AnimationUtils::StartAnimation(option,
        [weakPattern = WeakClaim(this), toCollapsed, tabHeight, withBottomBar]() {
            auto pattern = weakPattern.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->RunSidebarCollapseSwitchMainFrame(toCollapsed, tabHeight, withBottomBar);
        }, option.GetOnFinishEvent(), nullptr, context);

    if (!withBottomBar || !floatingBar) {
        return;
    }
    // Floating bar: scale+opacity on its own 228/20 spring. Started right
    // after the first animation (whose closure already ran the pass-2
    // relayout above), so both animations begin on the same frame with the
    // final geometry known.
    AnimationOption barOption;
    barOption.SetDuration(SIDEBAR_COLLAPSE_SWITCH_ANIM_DURATION);
    barOption.SetCurve(DISPLAY_MODE_FLOATING_CURVE);
    AnimationUtils::StartAnimation(barOption,
        [weakPattern = WeakClaim(this), toCollapsed, tabHeight]() {
            auto pattern = weakPattern.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->RunSidebarCollapseSwitchFloatingBarFrame(toCollapsed, tabHeight);
        }, nullptr, nullptr, context);
}

void TabsPattern::RunSidebarCollapseSwitchMainFrame(bool toCollapsed, float tabHeight, bool withBottomBar)
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto context = host->GetContext();
    CHECK_NULL_VOID(context);
    // Pass 2: re-entrant layout in the "to" arrangement. The content
    // reflows (full width once the sidebar leaves / height minus the
    // bar once it appears) and the exiting component keeps geometry
    // via the animation-side extra layout.
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    context->FlushUITasks();

    ApplySideBarTranslate(toCollapsed ? CalcSidebarOutsideTranslateX() : 0.0f);
    bool floatingBar = isFloatingBar_;
    if (!floatingBar && withBottomBar) {
        // Normal bar: same 228/30 translate curve -> same animation.
        if (toCollapsed) {
            ApplyBottomBarShownTargets();
        } else {
            ApplyBottomBarHiddenTargets(tabHeight);
        }
    }
}

void TabsPattern::RunSidebarCollapseSwitchFloatingBarFrame(bool toCollapsed, float tabHeight)
{
    if (toCollapsed) {
        ApplyBottomBarShownTargets();
    } else {
        ApplyBottomBarHiddenTargets(tabHeight);
    }
}

void TabsPattern::ApplySideBarTranslate(float translateX)
{
    auto sideBar = GetSideBarNode();
    auto sideBarDivider = GetSideBarDividerNode();
    if (sideBar) {
        auto renderContext = sideBar->GetRenderContext();
        if (renderContext) {
            renderContext->UpdateTransformTranslate({ translateX, 0.0f, 0.0f });
        }
    }
    if (sideBarDivider) {
        auto renderContext = sideBarDivider->GetRenderContext();
        if (renderContext) {
            renderContext->UpdateTransformTranslate({ translateX, 0.0f, 0.0f });
        }
    }
}

void TabsPattern::ApplyBottomBarShownTargets()
{
    if (IsKeepTabBarInSideBarMode()) {
        return;
    }
    if (isFloatingBar_) {
        ApplyFloatingTabBarShownTargets();
    } else {
        ApplyNonFloatingTabBarShownTargets();
    }
}

void TabsPattern::ApplyBottomBarHiddenTargets(float tabHeight)
{
    if (IsKeepTabBarInSideBarMode()) {
        return;
    }
    if (isFloatingBar_) {
        ApplyFloatingTabBarHiddenTargets();
    } else {
        ApplyNonFloatingTabBarHiddenTargets(tabHeight);
    }
}

void TabsPattern::HideTabBarForSidebarRestore()
{
    // Instant (non-animated) hide of a still-visible tab bar at sidebar-expand
    // animation start: invoked from StartSidebarCollapseSwitchAnimation BEFORE
    // StartAnimation, i.e. outside any animation scope, so the visibility flip
    // and transform resets take effect on the next layout pass without
    // interpolation. Only reached when the bar does not join the switch
    // animation (non-bottom placement — those never animate). keepMode
    // (keepTabBarInSideBar) keeps the bar visible in the sidebar arrangement
    // and is skipped; a GONE bar needs nothing.
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    bool keepMode = IsKeepTabBarInSideBarMode();
    if (keepMode || !IsTabBarNodeVisible()) {
        return;
    }
    // tabBar-family only by design: unlike the end-of-animation cleanup pair
    // (ResetDisplayModeSwitchTransforms + SetElementVisibilityForMode), this
    // runs at expand animation START, right after
    // ApplyEnteringSidebarInitialTransform set the sidebar's offscreen entry
    // translate — a full Reset would zero that translate and destroy the
    // slide-in start point. Only the tab bar family (bar / divider / mask) is
    // hidden and reset here.
    auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    auto tabBarDivider = AceType::DynamicCast<FrameNode>(host->GetDivider());
    auto bgMaskNode = host->HasBackgroundMaskNode() ?
        AceType::DynamicCast<FrameNode>(host->GetBackgroundMask()) : nullptr;
    if (tabBar) {
        tabBar->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        auto tabBarRC = tabBar->GetRenderContext();
        if (tabBarRC) {
            tabBarRC->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
            if (isFloatingBar_) {
                tabBarRC->UpdateTransformScale({ baseFloatingScale_, baseFloatingScale_ });
            }
            tabBarRC->UpdateOpacity(1.0);
        }
        tabBar->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
    if (tabBarDivider) {
        tabBarDivider->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        auto dividerRC = tabBarDivider->GetRenderContext();
        if (dividerRC) {
            dividerRC->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
            if (!IsTabBarDividerNull()) {
                dividerRC->UpdateOpacity(1.0);
            }
        }
    }
    if (bgMaskNode) {
        bgMaskNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        auto bgMaskRC = bgMaskNode->GetRenderContext();
        if (bgMaskRC) {
            bgMaskRC->UpdateOpacity(1.0);
        }
    }
}

void TabsPattern::ApplyFloatingTabBarShownTargets()
{
    auto nodes = GetTabBarTransitionNodes();
    CHECK_NULL_VOID(nodes.tabBar);
    auto tabBarRC = nodes.tabBar->GetRenderContext();
    CHECK_NULL_VOID(tabBarRC);
    tabBarRC->UpdateTransformScale({ baseFloatingScale_, baseFloatingScale_ });
    UpdateTabBarTransitionOpacity(nodes, 1.0f, true);
}

void TabsPattern::ApplyFloatingTabBarHiddenTargets()
{
    auto nodes = GetTabBarTransitionNodes();
    CHECK_NULL_VOID(nodes.tabBar);
    auto tabBarRC = nodes.tabBar->GetRenderContext();
    CHECK_NULL_VOID(tabBarRC);
    float targetScale = FLOATING_BAR_ENTER_SCALE * baseFloatingScale_;
    tabBarRC->UpdateTransformScale({ targetScale, targetScale });
    UpdateTabBarTransitionOpacity(nodes, 0.0f, true);
}

void TabsPattern::ApplyNonFloatingTabBarShownTargets()
{
    auto nodes = GetTabBarTransitionNodes();
    CHECK_NULL_VOID(nodes.tabBar);
    auto tabBarRC = nodes.tabBar->GetRenderContext();
    CHECK_NULL_VOID(tabBarRC);
    tabBarRC->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
    if (nodes.tabBarDivider) {
        auto dividerRC = nodes.tabBarDivider->GetRenderContext();
        if (dividerRC) {
            dividerRC->UpdateTransformTranslate({ 0.0f, 0.0f, 0.0f });
        }
    }
    UpdateTabBarTransitionOpacity(nodes, 1.0f, false);
}

void TabsPattern::ApplyNonFloatingTabBarHiddenTargets(float tabHeight)
{
    auto nodes = GetTabBarTransitionNodes();
    CHECK_NULL_VOID(nodes.tabBar);
    auto tabBarRC = nodes.tabBar->GetRenderContext();
    CHECK_NULL_VOID(tabBarRC);
    tabBarRC->UpdateTransformTranslate({ 0.0f, tabHeight, 0.0f });
    if (nodes.tabBarDivider) {
        auto dividerRC = nodes.tabBarDivider->GetRenderContext();
        if (dividerRC) {
            dividerRC->UpdateTransformTranslate({ 0.0f, tabHeight, 0.0f });
        }
    }
    UpdateTabBarTransitionOpacity(nodes, 0.0f, false);
}

void TabsPattern::OnSidebarCollapseSwitchAnimationFinished(bool toCollapsed, bool withBottomBar)
{
    TAG_LOGI(AceLogTag::ACE_TABS,
        "Sidebar collapse switch animation finished, toCollapsed=%{public}d, withBottomBar=%{public}d",
        toCollapsed, withBottomBar);
    // Back to the steady state: the switch state machine is complete.
    sidebarCollapseSwitchState_ = SidebarCollapseSwitchState::NONE;
    sidebarCollapseSwitchWithBottomBar_ = false;
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    if (toCollapsed) {
        // Steady collapsed arrangement: the slide-out finished, the sidebar can
        // leave the render tree. The arrangement becomes
        // collapsed-with-bottom-bar only when the bar actually participated in
        // this switch (showBottomBarOnSidebarCollapse). The real display-mode
        // switch (currentBarDisplayMode_ => BOTTOMTABBAR) and the developer
        // notification already happened in the pass-2 re-entrant layout via
        // the standard displayModeChanged machinery — the finish only records
        // the steady flag used by the breakpoint-change masking in Measure.
        if (withBottomBar) {
            bottomBarShownAfterCollapse_ = true;
        }
        auto sideBar = GetSideBarNode();
        auto sideBarDivider = GetSideBarDividerNode();
        if (sideBar) {
            sideBar->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        }
        if (sideBarDivider) {
            sideBarDivider->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        }
        ApplySideBarTranslate(0.0f);
        // lastSidebarStatus_ was already updated and the callback fired at collapse-button-click time, before the animation started.
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        return;
    }
    // Back to the sidebar arrangement. Hide the bottom tab bar (and its
    // divider / background mask) and reset the transient animation
    // transforms so the next show starts from a clean state — only needed
    // when the bar actually participated (it was shown by the collapse
    // switch). The display-mode switch back to SIDEBAR and the developer
    // notification already happened in the pass-2 re-entrant layout via
    // the standard displayModeChanged machinery; a sidebar-only expand
    // (collapse ran without the bar) never switched the mode at all.
    bottomBarShownAfterCollapse_ = false;
    // lastSidebarStatus_ was already updated and the callback fired at collapse-button-click time, before the animation started.
    if (!withBottomBar) {
        // Final steady-state layout pass in the resolved arrangement.
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        return;
    }
    // Reuse the standard end-of-animation cleanup pair (same as
    // OnDisplayModeSwitchAnimationsFinished): transform/opacity resets —
    // including the null-divider opacity invariant — live in
    // ResetDisplayModeSwitchTransforms, the tabBar/divider/bgMask visibility
    // flip back to the sidebar arrangement lives in
    // SetElementVisibilityForMode(SIDEBAR).
    ResetDisplayModeSwitchTransforms();
    SetElementVisibilityForMode(TabBarDisplayMode::SIDEBAR);
    // Final steady-state layout pass in the resolved arrangement.
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsPattern::OnDisplayModeSwitchAnimationsFinished()
{
    if (!isOnDisplayModeSwitchAnimation_) {
        return;
    }
    if (displayModeAnimCount_ > 0) {
        displayModeAnimCount_--;
    }
    if (displayModeAnimCount_ > 0) {
        return;
    }
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto targetMode = displayModeAnimTarget_.value_or(
        GetCurrentBarDisplayMode().value_or(TabBarDisplayMode::BOTTOMTABBAR));

    ResetDisplayModeSwitchTransforms();
    SetElementVisibilityForMode(targetMode);

    isOnDisplayModeSwitchAnimation_ = false;
    displayModeAnimTarget_.reset();
    displayModeAnimCount_ = 0;
    sidebarTranslateAnim_.reset();
    tabBarEnterExitAnim_.reset();
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void TabsPattern::SetElementVisibilityForMode(TabBarDisplayMode targetMode)
{
    auto host = AceType::DynamicCast<TabsNode>(GetHost());
    CHECK_NULL_VOID(host);
    auto tabBar = AceType::DynamicCast<FrameNode>(host->GetTabBar());
    auto sideBar = GetSideBarNode();
    auto sideBarDivider = GetSideBarDividerNode();
    auto tabBarDivider = AceType::DynamicCast<FrameNode>(host->GetDivider());
    auto bgMaskNode = host->HasBackgroundMaskNode() ?
        AceType::DynamicCast<FrameNode>(host->GetBackgroundMask()) : nullptr;

    if (targetMode == TabBarDisplayMode::SIDEBAR) {
        auto layoutProperty = host->GetLayoutProperty<TabsLayoutProperty>();
        bool keepMode = layoutProperty && layoutProperty->GetKeepTabBarInSideBarValue(false);
        if (tabBar && !keepMode) {
            tabBar->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        }
        if (tabBarDivider && !keepMode) {
            tabBarDivider->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        }
        if (bgMaskNode) {
            bgMaskNode->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
        }
        return;
    }
    if (sideBar) {
        sideBar->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    }
    if (sideBarDivider) {
        sideBarDivider->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    }
}
} // namespace OHOS::Ace::NG
