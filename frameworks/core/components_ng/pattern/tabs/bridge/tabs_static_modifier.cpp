/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "core/components_ng/pattern/tabs/tabs_model_static.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/common/container.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"
#include "core/interfaces/native/implementation/gesture_recognizer_peer_impl.h"
#include "core/interfaces/native/implementation/tap_recognizer_peer.h"
#include "core/interfaces/native/implementation/long_press_recognizer_peer.h"
#include "core/interfaces/native/implementation/pan_recognizer_peer.h"
#include "core/interfaces/native/implementation/pinch_recognizer_peer.h"
#include "core/interfaces/native/implementation/swipe_recognizer_peer.h"
#include "core/interfaces/native/implementation/rotation_recognizer_peer.h"
#include "core/interfaces/native/implementation/frame_node_peer_impl.h"
#include "core/interfaces/native/implementation/i_curve_peer_impl.h"
#include "core/components_ng/pattern/tabs/bridge/tabs_controller_modifier_peer_impl.h"
#include "core/components_ng/pattern/tabs/bridge/tab_content_transition_proxy_peer_impl.h"
#include "core/components_ng/pattern/tabs/bridge/tab_content_transition_proxy_peer.h"
#include "core/interfaces/native/utility/callback_helper.h"
#include "core/interfaces/native/utility/converter.h"
#include "core/interfaces/native/utility/reverse_converter.h"
#include "core/interfaces/native/utility/validators.h"
#include "arkoala_api_generated.h"
#include "bridge/common/utils/utils.h"
#include "frameworks/base/utils/utils.h"

namespace OHOS::Ace::NG {
namespace Converter {
template<> void AssignCast(std::optional<TabsMiniBarStyle>& dst, const Ark_TabsMiniBarStyle& src);
template<> void AssignCast(std::optional<TabsMiniBarLayoutMode>& dst, const Ark_TabsMiniBarLayoutMode& src);
template<> void AssignCast(std::optional<TabsMiniBarChangeMode>& dst, const Ark_TabsMiniBarChangeMode& src);
} // namespace Converter
namespace {
int32_t GetThemeScopeId(FrameNode* frameNode)
{
    if (!frameNode || !frameNode->GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWENTY_SIX)) {
        return NG::TokenThemeStorage::INVALID_THEME_SCOPE_ID;
    }
    return frameNode->GetThemeScopeId();
}

RefPtr<TabTheme> GetTabTheme(FrameNode* frameNode)
{
    CHECK_NULL_RETURN(frameNode, nullptr);
    auto context = frameNode->GetContext();
    CHECK_NULL_RETURN(context, nullptr);
    auto themeManager = context->GetThemeManager();
    CHECK_NULL_RETURN(themeManager, nullptr);
    return themeManager->GetTheme<TabTheme>(GetThemeScopeId(frameNode));
}

RefPtr<ResourceObject> GetResourceObject(const Ark_Resource& resource)
{
    Converter::ResourceConverter converter(resource);
    auto symbolId = converter.ToSymbol();
    CHECK_NULL_RETURN((symbolId.has_value() && symbolId.value() <= INT32_MAX), nullptr);
    auto resourceId = static_cast<int32_t>(symbolId.value());
    std::vector<ResourceObjectParams> resObjParamsList;
    auto type = Converter::OptConvert<int32_t>(resource.type).value_or(0);
    auto bundleName = Converter::Convert<std::string>(resource.bundleName);
    auto moduleName = Converter::Convert<std::string>(resource.moduleName);
    return AceType::MakeRefPtr<ResourceObject>(
        resourceId, type, resObjParamsList, bundleName, moduleName, Container::CurrentIdSafely());
}

RefPtr<ResourceObject> GetResourceObjectFromOptLength(const Opt_Length& opt)
{
    if (opt.tag == InteropTag::INTEROP_TAG_UNDEFINED || opt.value.selector != SELECTOR_ID_2) {
        return nullptr;
    }
    return GetResourceObject(opt.value.value2);
}

// Ark_Dimension union: selector 0 = String, 1 = Number, 2 = Resource.
RefPtr<ResourceObject> GetResourceObjectFromOptDimension(const Opt_Dimension& opt)
{
    if (opt.tag == InteropTag::INTEROP_TAG_UNDEFINED || opt.value.selector != SELECTOR_ID_2) {
        return nullptr;
    }
    return GetResourceObject(opt.value.value2);
}

RefPtr<ResourceObject> GetResourceObjectFromOptResourceColor(const Opt_ResourceColor& opt)
{
    if (opt.tag == InteropTag::INTEROP_TAG_UNDEFINED || opt.value.selector != SELECTOR_ID_3) {
        return nullptr;
    }
    return GetResourceObject(opt.value.value3);
}

// Extract ResourceObject from Ark_ResourceStr (union of String + Resource).
// selector 0 = string literal, selector 1 = Ark_Resource.
RefPtr<ResourceObject> GetResourceObjectFromResourceStr(const Ark_ResourceStr& resStr)
{
    if (resStr.selector != SELECTOR_ID_1) {
        return nullptr;
    }
    return GetResourceObject(resStr.value1);
}

RefPtr<ResourceObject> GetResourceObjectFromOptResourceStr(const Opt_ResourceStr& opt)
{
    if (opt.tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        return nullptr;
    }
    return GetResourceObjectFromResourceStr(opt.value);
}

std::optional<int32_t> ProcessBindableIndex(FrameNode* frameNode, const Opt_Union_I32_Bindable_I32& value)
{
    std::optional<int32_t> result;
    Converter::VisitUnion(value,
        [&result](const Ark_Int32& src) {
            result = Converter::OptConvert<int32_t>(src);
        },
        [&result, frameNode](const Ark_Bindable_I32& src) {
            result = Converter::OptConvert<int32_t>(src.value);
            WeakPtr<FrameNode> weakNode = AceType::WeakClaim(frameNode);
            auto onEvent = [arkCallback = CallbackHelper(src.onChange), weakNode](const BaseEventInfo* info) {
                const auto* tabsInfo = TypeInfoHelper::DynamicCast<TabContentChangeEvent>(info);
                CHECK_NULL_VOID(tabsInfo);
                PipelineContext::SetCallBackNode(weakNode);
                arkCallback.InvokeSync(Converter::ArkValue<Ark_Int32>(tabsInfo->GetIndex()));
            };
            TabsModelStatic::SetOnChangeEvent(frameNode, std::move(onEvent));
        },
        [] {});
    return result;
}

void ParseVisibilityMap(const Ark_TabViewCustomization& arkCust, TabViewCustomization& customization)
{
    auto visMapOpt = Converter::GetOptPtr(&arkCust.visibilityMap);
    if (!visMapOpt) {
        return;
    }
    for (Ark_Int32 i = 0; i < visMapOpt->size; ++i) {
        if (visMapOpt->keys[i] < 0) {
            continue;
        }
        auto vis = visMapOpt->values[i];
        if (vis >= ARK_TAB_VISIBILITY_VISIBLE && vis <= ARK_TAB_VISIBILITY_HIDDEN) {
            customization.visibilityMap[visMapOpt->keys[i]] = static_cast<TabVisibility>(vis);
        }
    }
}

void ParseSectionMap(const Ark_TabViewCustomization& arkCust, TabViewCustomization& customization)
{
    auto secMapOpt = Converter::GetOptPtr(&arkCust.sectionMap);
    if (!secMapOpt) {
        return;
    }
    for (Ark_Int32 i = 0; i < secMapOpt->size; ++i) {
        if (secMapOpt->keys[i] < 0) {
            continue;
        }
        const auto& arkSec = secMapOpt->values[i];
        SidebarSection section;
        section.title = Converter::OptConvert<std::string>(arkSec.title).value_or("");
        section.resourceTitleObject = GetResourceObjectFromResourceStr(arkSec.title);
        auto orderOpt = Converter::GetOptPtr(&arkSec.order);
        if (orderOpt && orderOpt.value() >= 0) {
            section.order = orderOpt.value();
        }
        auto titleStyleOpt = Converter::GetOptPtr(&arkSec.titleStyle);
        if (titleStyleOpt) {
            auto styleVal = static_cast<Ark_SidebarSectionTitleStyle>(titleStyleOpt.value());
            if (styleVal >= ARK_SIDEBAR_SECTION_TITLE_STYLE_STANDARD &&
                styleVal <= ARK_SIDEBAR_SECTION_TITLE_STYLE_EMPHASIZED) {
                section.titleStyle = static_cast<SidebarSectionTitleStyle>(styleVal);
            }
        }
        customization.sectionMap[secMapOpt->keys[i]] = std::move(section);
    }
}

void ParseOrderMap(const Ark_TabViewCustomization& arkCust, TabViewCustomization& customization)
{
    auto orderMapOpt = Converter::GetOptPtr(&arkCust.orderMap);
    if (!orderMapOpt) {
        return;
    }
    for (Ark_Int32 i = 0; i < orderMapOpt->size; ++i) {
        if (orderMapOpt->keys[i] < 0 || orderMapOpt->values[i] < 0) {
            continue;
        }
        customization.orderMap[orderMapOpt->keys[i]] = orderMapOpt->values[i];
    }
}

std::optional<MiniBarParameters> ConvertMiniBar(const Opt_TabsMiniBar& src)
{
    if (src.tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        return std::nullopt;
    }
    const auto& miniBarSrc = src.value;
    MiniBarParameters params;

    if (miniBarSrc.miniBarWidth.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
        const auto& widths = miniBarSrc.miniBarWidth.value;
        params.smallWidth = Converter::OptConvert<Dimension>(widths.smallBarWidth);
        params.mediumWidth = Converter::OptConvert<Dimension>(widths.mediumBarWidth);
        params.largeWidth = Converter::OptConvert<Dimension>(widths.largeBarWidth);
        params.smallWidthObject = GetResourceObjectFromOptLength(widths.smallBarWidth);
        params.mediumWidthObject = GetResourceObjectFromOptLength(widths.mediumBarWidth);
        params.largeWidthObject = GetResourceObjectFromOptLength(widths.largeBarWidth);
    }

    if (miniBarSrc.miniBarStyle.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
        Converter::AssignCast(params.miniBarStyle, miniBarSrc.miniBarStyle.value);
    }
    if (miniBarSrc.barLayoutMode.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
        Converter::AssignCast(params.barLayoutMode, miniBarSrc.barLayoutMode.value);
    }

    if (miniBarSrc.builder.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
        auto contentPeer = reinterpret_cast<FrameNodePeer*>(miniBarSrc.builder.value);
        if (contentPeer) {
            if (auto contentFrameNode = FrameNodePeer::GetFrameNodeByPeer(contentPeer)) {
                params.contentNode = contentFrameNode;
            }
        }
    }

    auto onBarStyleChangeOpt = Converter::GetOptPtr(&miniBarSrc.onBarStyleChange);
    if (onBarStyleChangeOpt) {
        params.onBarStyleChange = [arkCallback = CallbackHelper(onBarStyleChangeOpt.value())](
            NG::TabsMiniBarStyle miniBarStyle, NG::TabsMiniBarStyle tabBarStyle,
            float miniBarWidth, float tabBarWidth, NG::TabsMiniBarChangeMode mode) {
            arkCallback.InvokeSync(
                static_cast<Ark_TabsMiniBarStyle>(miniBarStyle),
                static_cast<Ark_TabsMiniBarStyle>(tabBarStyle),
                static_cast<Ark_Float64>(miniBarWidth),
                static_cast<Ark_Float64>(tabBarWidth),
                static_cast<Ark_TabsMiniBarChangeMode>(mode));
        };
    }

    auto onMiniBarAnimationStartOpt = Converter::GetOptPtr(&miniBarSrc.onMiniBarAnimationStart);
    if (onMiniBarAnimationStartOpt) {
        params.onMiniBarAnimationStart = [arkCallback = CallbackHelper(onMiniBarAnimationStartOpt.value())](
            NG::TabsMiniBarStyle style, float width) {
            arkCallback.InvokeSync(
                static_cast<Ark_TabsMiniBarStyle>(style),
                static_cast<Ark_Float64>(width));
        };
    }

    auto onMiniBarAnimationEndOpt = Converter::GetOptPtr(&miniBarSrc.onMiniBarAnimationEnd);
    if (onMiniBarAnimationEndOpt) {
        params.onMiniBarAnimationEnd = [arkCallback = CallbackHelper(onMiniBarAnimationEndOpt.value())](
            NG::TabsMiniBarStyle style) {
            arkCallback.InvokeSync(static_cast<Ark_TabsMiniBarStyle>(style));
        };
    }

    auto onTabBarAnimationStartOpt = Converter::GetOptPtr(&miniBarSrc.onTabBarAnimationStart);
    if (onTabBarAnimationStartOpt) {
        params.onTabBarAnimationStart = [arkCallback = CallbackHelper(onTabBarAnimationStartOpt.value())](
            NG::TabsMiniBarStyle style, float width) {
            arkCallback.InvokeSync(
                static_cast<Ark_TabsMiniBarStyle>(style),
                static_cast<Ark_Float64>(width));
        };
    }

    return params;
}

Ark_GestureRecognizer CreateArkGestureRecognizer(const RefPtr<NGGestureRecognizer>& recognizer)
{
    Ark_GestureRecognizer peer = nullptr;
    auto tapRecognizer = AceType::DynamicCast<ClickRecognizer>(recognizer);
    if (tapRecognizer) {
        peer = PeerUtils::CreatePeer<TapRecognizerPeer>();
        if (peer) {
            peer->IncRefCount();
            peer->Update(tapRecognizer);
        }
        return peer;
    }
    auto longPressRecognizer = AceType::DynamicCast<LongPressRecognizer>(recognizer);
    if (longPressRecognizer) {
        peer = PeerUtils::CreatePeer<LongPressRecognizerPeer>();
        if (peer) {
            peer->IncRefCount();
            peer->Update(longPressRecognizer);
        }
        return peer;
    }
    auto panRecognizer = AceType::DynamicCast<PanRecognizer>(recognizer);
    if (panRecognizer) {
        peer = PeerUtils::CreatePeer<PanRecognizerPeer>();
        if (peer) {
            peer->IncRefCount();
            peer->Update(panRecognizer);
        }
        return peer;
    }
    auto pinchRecognizer = AceType::DynamicCast<PinchRecognizer>(recognizer);
    if (pinchRecognizer) {
        peer = PeerUtils::CreatePeer<PinchRecognizerPeer>();
        if (peer) {
            peer->IncRefCount();
            peer->Update(pinchRecognizer);
        }
        return peer;
    }
    auto swipeRecognizer = AceType::DynamicCast<SwipeRecognizer>(recognizer);
    if (swipeRecognizer) {
        peer = PeerUtils::CreatePeer<SwipeRecognizerPeer>();
        if (peer) {
            peer->IncRefCount();
            peer->Update(swipeRecognizer);
        }
        return peer;
    }
    auto rotationRecognizer = AceType::DynamicCast<RotationRecognizer>(recognizer);
    if (rotationRecognizer) {
        peer = PeerUtils::CreatePeer<RotationRecognizerPeer>();
        if (peer) {
            peer->IncRefCount();
            peer->Update(rotationRecognizer);
        }
        return peer;
    }
    peer = PeerUtils::CreatePeer<GestureRecognizerPeer>();
    if (peer) {
        peer->IncRefCount();
        peer->Update(recognizer);
    }
    return peer;
}
 
template<typename Container>
Array_GestureRecognizer CreateArkGestureRecognizerArray(const Container& recognizers)
{
    Array_GestureRecognizer result = {nullptr, 0};
    if (!Converter::FC) {
        return result;
    }
    result.length = static_cast<Ark_Int32>(recognizers.size());
    if (result.length <= 0) {
        return result;
    }
    result.array = static_cast<Ark_GestureRecognizer*>(
        Converter::FC->Allocate(result.length * sizeof(Ark_GestureRecognizer)));
    if (result.array == nullptr) {
        result.length = 0;
        return result;
    }
    size_t i = 0;
    for (const auto& recognizer : recognizers) {
        result.array[i++] = CreateArkGestureRecognizer(recognizer);
    }
    return result;
}
} // namespace
}

namespace OHOS::Ace::NG::Converter {
template<>
inline RefPtr<NG::NGGestureRecognizer> Convert(const Ark_GestureRecognizer& src)
{
    if (src) {
        return src->GetRecognizer().Upgrade();
    }
    return nullptr;
}

template<>
TabsItemDivider Convert(const Ark_DividerStyle& src)
{
    auto dst = TabsItemDivider{}; // this struct is initialized by default
    auto dividerStrokeWidth = OptConvert<Dimension>(src.strokeWidth);
    if (dividerStrokeWidth.has_value()) {
        dst.strokeWidth = dividerStrokeWidth.value();
    } else {
        dst.strokeWidth.Reset();
    }
    auto colorOpt = OptConvert<Color>(src.color);
    if (colorOpt.has_value()) {
        dst.color = colorOpt.value();
    } else {
        auto pipeline = PipelineBase::GetCurrentContextSafelyWithCheck();
        CHECK_NULL_RETURN(pipeline, dst);
        auto theme = pipeline->GetTheme<TabTheme>();
        CHECK_NULL_RETURN(theme, dst);
        dst.color = theme->GetDividerColor();
    }
    auto startMarginOpt = OptConvert<Dimension>(src.startMargin);
    if (startMarginOpt.has_value()) {
        dst.startMargin = startMarginOpt.value();
    } else {
        dst.startMargin.Reset();
    }
    auto endMarginOpt = OptConvert<Dimension>(src.endMargin);
    if (endMarginOpt.has_value()) {
        dst.endMargin = endMarginOpt.value();
    } else {
        dst.endMargin.Reset();
    }
    return dst;
}

constexpr int32_t SM_COLUMN_NUM = 4;
constexpr int32_t MD_COLUMN_NUM = 8;
constexpr int32_t LG_COLUMN_NUM = 12;
constexpr int32_t EVEN_NUM = 2;
template<>
BarGridColumnOptions Convert(const Ark_BarGridColumnOptions& src)
{
    auto dst = BarGridColumnOptions{}; // this struct is initialized by default
    auto smOpt = OptConvert<int32_t>(src.sm);
    if (smOpt.has_value() && (smOpt.value() >= 0) && (smOpt.value() <= SM_COLUMN_NUM) &&
        (smOpt.value() % EVEN_NUM == 0)) {
        dst.sm = smOpt.value();
    }
    auto mdOpt = OptConvert<int32_t>(src.md);
    if (mdOpt.has_value() && (mdOpt.value() >= 0) && (mdOpt.value() <= MD_COLUMN_NUM) &&
        (mdOpt.value() % EVEN_NUM == 0)) {
        dst.md = mdOpt.value();
    }
    auto lgOpt = OptConvert<int32_t>(src.lg);
    if (lgOpt.has_value() && (lgOpt.value() >= 0) && (lgOpt.value() <= LG_COLUMN_NUM) &&
        (lgOpt.value() % EVEN_NUM == 0)) {
        dst.lg = lgOpt.value();
    }
    auto marginOpt = OptConvert<Dimension>(src.margin);
    Validator::ValidateNonNegative(marginOpt);
    Validator::ValidateNonPercent(marginOpt);
    if (marginOpt.has_value()) {
        dst.margin = marginOpt.value();
    }
    auto gutterOpt = OptConvert<Dimension>(src.gutter);
    Validator::ValidateNonNegative(gutterOpt);
    Validator::ValidateNonPercent(gutterOpt);
    if (gutterOpt.has_value()) {
        dst.gutter = gutterOpt.value();
    }
    return dst;
}

template<>
GeneratedModifier::TabsControllerPeerImpl* Convert(const Ark_Materialized &src)
{
    return reinterpret_cast<GeneratedModifier::TabsControllerPeerImpl *>(src.ptr);
}

template<>
void AssignTo(std::optional<TabContentAnimatedTransition>& dst, const Opt_TabContentAnimatedTransition& from)
{
    TabContentAnimatedTransition ret;
    ret.timeout = Converter::OptConvert<int32_t>(from.value.timeout).value_or(0);
    ret.transition = [arkCallback = CallbackHelper(from.value.transition)](
        const RefPtr<TabContentTransitionProxy>& proxy) {
        Ark_TabContentTransitionProxy arkValue = new TabContentTransitionProxyPeer();
        arkValue->SetHandler(proxy);
        arkCallback.InvokeSync(arkValue);
    };
    dst = ret;
}

template<>
inline void AssignCast(std::optional<NestedScrollMode>& dst, const Ark_TabsNestedScrollMode& src)
{
    switch (src) {
        case ARK_TABS_NESTED_SCROLL_MODE_SELF_ONLY:
            dst = NestedScrollMode::SELF_ONLY;
            break;
        case ARK_TABS_NESTED_SCROLL_MODE_SELF_FIRST:
            dst = NestedScrollMode::SELF_FIRST;
            break;
        default: LOGW("Unexpected enum value in Ark_TabsNestedScrollMode: %{public}d", src);
    }
}

template<>
void AssignCast(std::optional<TabsCacheMode>& dst, const Ark_TabsCacheMode& src)
{
    switch (src) {
        case ARK_TABS_CACHE_MODE_CACHE_BOTH_SIDE: dst = TabsCacheMode::CACHE_BOTH_SIDE; break;
        case ARK_TABS_CACHE_MODE_CACHE_LATEST_SWITCHED: dst = TabsCacheMode::CACHE_LATEST_SWITCHED; break;
        default: LOGE("Unexpected enum value in Ark_TabsCacheMode: %{public}d", src);
    }
}

// Convert FloatingTabBarStyle/TopFloatingTabBarStyle offset (Position | Edges | LocalizedEdges
// union) into offsetX/offsetY parameters, mirroring TabsBridge::ParseBarFloatingOffset:
// - Position { x, y }: x -> offsetX, y -> offsetY;
// - LocalizedEdges { top, start, bottom, end }: start/end -> offsetX (localized), top/bottom -> offsetY;
// - Edges { top, bottom, left, right }: left/right -> offsetX, top/bottom -> offsetY.
// LocalizedEdges fields are LengthMetricsProxy (value + unit) and carry no ResourceObject.
template <typename ParametersType>
void ConvertBarFloatingOffset(ParametersType& dst, const Opt_Union_Position_Edges_LocalizedEdges& offset)
{
    if (offset.tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        return;
    }
    const auto& offsetValue = offset.value;
    if (offsetValue.selector == SELECTOR_ID_0) {
        dst.offsetX = Converter::OptConvert<Dimension>(offsetValue.value0.x);
        dst.offsetY = Converter::OptConvert<Dimension>(offsetValue.value0.y);
        dst.offsetXObject = GetResourceObjectFromOptLength(offsetValue.value0.x);
        dst.offsetYObject = GetResourceObjectFromOptLength(offsetValue.value0.y);
    } else if (offsetValue.selector == SELECTOR_ID_1) {
        const auto& edges = offsetValue.value1;
        if (edges.left.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
            dst.offsetX = Converter::OptConvert<Dimension>(edges.left);
            dst.offsetXObject = GetResourceObjectFromOptDimension(edges.left);
        } else if (edges.right.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
            dst.offsetX = Converter::OptConvert<Dimension>(edges.right);
            dst.offsetXObject = GetResourceObjectFromOptDimension(edges.right);
        }
        if (edges.top.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
            dst.offsetY = Converter::OptConvert<Dimension>(edges.top);
            dst.offsetYObject = GetResourceObjectFromOptDimension(edges.top);
        } else if (edges.bottom.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
            dst.offsetY = Converter::OptConvert<Dimension>(edges.bottom);
            dst.offsetYObject = GetResourceObjectFromOptDimension(edges.bottom);
        }
    } else if (offsetValue.selector == SELECTOR_ID_2) {
        const auto& localizedEdges = offsetValue.value2;
        dst.isLocalizedOffsetX = true;
        if (localizedEdges.start.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
            dst.offsetX = Converter::OptConvert<Dimension>(localizedEdges.start);
        } else if (localizedEdges.end.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
            dst.offsetX = Converter::OptConvert<Dimension>(localizedEdges.end);
        }
        if (localizedEdges.top.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
            dst.offsetY = Converter::OptConvert<Dimension>(localizedEdges.top);
        } else if (localizedEdges.bottom.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
            dst.offsetY = Converter::OptConvert<Dimension>(localizedEdges.bottom);
        }
    }
}

template<>
void AssignCast(std::optional<TabsMiniBarStyle>& dst, const Ark_TabsMiniBarStyle& src)
{
    switch (src) {
        case ARK_TABS_MINI_BAR_STYLE_COLLAPSE: dst = TabsMiniBarStyle::COLLAPSE; break;
        case ARK_TABS_MINI_BAR_STYLE_EXPAND: dst = TabsMiniBarStyle::EXPAND; break;
        default: LOGE("Unexpected enum value in Ark_TabsMiniBarStyle: %{public}d", src);
    }
}

template<>
void AssignCast(std::optional<TabsMiniBarLayoutMode>& dst, const Ark_TabsMiniBarLayoutMode& src)
{
    switch (src) {
        case ARK_TABS_MINI_BAR_LAYOUT_MODE_HORIZONTAL: dst = TabsMiniBarLayoutMode::HORIZONTAL; break;
        case ARK_TABS_MINI_BAR_LAYOUT_MODE_VERTICAL: dst = TabsMiniBarLayoutMode::VERTICAL; break;
        default: LOGE("Unexpected enum value in Ark_TabsMiniBarLayoutMode: %{public}d", src);
    }
}

template<>
void AssignCast(std::optional<TabsMiniBarChangeMode>& dst, const Ark_TabsMiniBarChangeMode& src)
{
    switch (src) {
        case ARK_TABS_MINI_BAR_CHANGE_MODE_NORMAL: dst = TabsMiniBarChangeMode::NORMAL; break;
        case ARK_TABS_MINI_BAR_CHANGE_MODE_USER_CLICK: dst = TabsMiniBarChangeMode::USER_CLICK; break;
        case ARK_TABS_MINI_BAR_CHANGE_MODE_APP_TRIGGER: dst = TabsMiniBarChangeMode::APP_TRIGGER; break;
        default: LOGE("Unexpected enum value in Ark_TabsMiniBarChangeMode: %{public}d", src);
    }
}

template<>
BarFloatingStyleParameters Convert(const Ark_FloatingTabBarStyle& src)
{
    BarFloatingStyleParameters dst;
    if (src.barWidth.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
        dst.smallBarWidth = Converter::OptConvert<Dimension>(src.barWidth.value.smallBarWidth);
        dst.mediumBarWidth = Converter::OptConvert<Dimension>(src.barWidth.value.mediumBarWidth);
        dst.largeBarWidth = Converter::OptConvert<Dimension>(src.barWidth.value.largeBarWidth);
        dst.smallBarWidthObject = GetResourceObjectFromOptLength(src.barWidth.value.smallBarWidth);
        dst.mediumBarWidthObject = GetResourceObjectFromOptLength(src.barWidth.value.mediumBarWidth);
        dst.largeBarWidthObject = GetResourceObjectFromOptLength(src.barWidth.value.largeBarWidth);
    }
    dst.barSideMargin = Converter::OptConvert<Dimension>(src.barSideMargin);
    dst.barBottomMargin = Converter::OptConvert<Dimension>(src.barBottomMargin);
    dst.maskColor = Converter::OptConvert<Color>(src.maskColor);
    dst.maskHeight = Converter::OptConvert<Dimension>(src.maskHeight);
    dst.adaptToHandedness = Converter::OptConvert<bool>(src.adaptToHandedness);
    dst.systemMaterial = Converter::OptConvert<UiMaterial*>(src.systemMaterial).value_or(nullptr);
    dst.vibrancyMode = Converter::OptConvert<VibrancyMode>(src.vibrancyMode);
    dst.adaptiveTabItemLayout = Converter::OptConvert<bool>(src.adaptiveTabItemLayout);
    dst.barSideMarginObject = GetResourceObjectFromOptLength(src.barSideMargin);
    dst.barBottomMarginObject = GetResourceObjectFromOptLength(src.barBottomMargin);
    dst.maskColorObject = GetResourceObjectFromOptResourceColor(src.maskColor);
    dst.maskHeightObject = GetResourceObjectFromOptLength(src.maskHeight);
    dst.maxWidth = Converter::OptConvert<Dimension>(src.maxWidth);
    dst.maxWidthObject = GetResourceObjectFromOptLength(src.maxWidth);
    ConvertBarFloatingOffset(dst, src.offset);
    if (src.miniBar.tag != InteropTag::INTEROP_TAG_UNDEFINED) {
        dst.miniBar = ConvertMiniBar(src.miniBar);
    }
    return dst;
}

template<>
BarTopFloatingStyleParameters Convert(const Ark_TopFloatingTabBarStyle& src)
{
    BarTopFloatingStyleParameters dst;
    dst.barWidth = Converter::OptConvert<Dimension>(src.barWidth);
    dst.barSideMargin = Converter::OptConvert<Dimension>(src.barSideMargin);
    dst.barTopMargin = Converter::OptConvert<Dimension>(src.barTopMargin);
    dst.maskColor = Converter::OptConvert<Color>(src.maskColor);
    dst.maskHeight = Converter::OptConvert<Dimension>(src.maskHeight);
    dst.maxWidth = Converter::OptConvert<Dimension>(src.maxWidth);
    dst.barWidthObject = GetResourceObjectFromOptLength(src.barWidth);
    dst.barSideMarginObject = GetResourceObjectFromOptLength(src.barSideMargin);
    dst.barTopMarginObject = GetResourceObjectFromOptLength(src.barTopMargin);
    dst.maskColorObject = GetResourceObjectFromOptResourceColor(src.maskColor);
    dst.maskHeightObject = GetResourceObjectFromOptLength(src.maskHeight);
    dst.maxWidthObject = GetResourceObjectFromOptLength(src.maxWidth);
    ConvertBarFloatingOffset(dst, src.offset);
    return dst;
}

template<>
void AssignCast(std::optional<TabBarLayoutStyle>& dst, const Ark_TabBarStyle& src)
{
    switch (src) {
        case ARK_TAB_BAR_STYLE_BOTTOM: dst = TabBarLayoutStyle::BOTTOM; break;
        case ARK_TAB_BAR_STYLE_SIDEBAR: dst = TabBarLayoutStyle::SIDEBAR; break;
        case ARK_TAB_BAR_STYLE_SIDEBAR_ADAPTABLE: dst = TabBarLayoutStyle::SIDEBAR_ADAPTABLE; break;
        case ARK_TAB_BAR_STYLE_TOP: dst = TabBarLayoutStyle::TOP; break;
        default: LOGE("Unexpected enum value in Ark_TabBarStyle: %{public}d", src);
    }
}
}

namespace OHOS::Ace::NG::GeneratedModifier {
const GENERATED_ArkUITabContentTransitionProxyAccessor* GetTabContentTransitionProxyAccessor();
}

namespace OHOS::Ace::NG::GeneratedModifier {
namespace TabsModifier {
Ark_NativePointer ConstructImpl(Ark_Int32 id,
                                Ark_Int32 flags)
{
    auto frameNode = TabsModelStatic::CreateFrameNode(id);
    CHECK_NULL_RETURN(frameNode, nullptr);
    frameNode->IncRefCount();
    return AceType::RawPtr(frameNode);
}
} // TabsModifier
namespace TabsInterfaceModifier {
void SetTabsOptionsImpl(Ark_NativePointer node,
                        const Opt_TabsOptions* options)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optOptions = Converter::GetOptPtr(options);
    auto barPosOpt = OPT_CONVERT_FIELD(BarPosition, optOptions, barPosition);
    auto indexOpt = optOptions ? ProcessBindableIndex(frameNode, optOptions->index) : std::nullopt;
    auto controllerOpt = GET_OPT_FIELD(optOptions, controller);
    TabsModelStatic::SetTabBarPosition(frameNode, barPosOpt);
    TabsModelStatic::InitIndex(frameNode, indexOpt);

    if (controllerOpt) {
        // obtain the external TabController peer
        if (auto peerImplPtr = *controllerOpt; peerImplPtr) {
            // obtain the internal SwiperController
            auto internalSwiperController = TabsModelStatic::GetSwiperController(frameNode);
            // pass the internal controller to external management
            peerImplPtr->SetTargetController(internalSwiperController);
        }
    }
}
} // TabsInterfaceModifier
namespace TabsAttributeModifier {
void SetVerticalImpl(Ark_NativePointer node,
                     const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<bool>(value);
    if (!convValue) {
        TabsModelStatic::SetIsVertical(frameNode, false);
        return;
    }
    TabsModelStatic::SetIsVertical(frameNode, *convValue);
}
void SetBarPositionImpl(Ark_NativePointer node,
                        const Opt_BarPosition* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<BarPosition>(value);
    if (!convValue) {
        TabsModelStatic::SetTabBarPosition(frameNode, BarPosition::START);
        return;
    }
    TabsModelStatic::SetTabBarPosition(frameNode, convValue);
}
void SetScrollableImpl(Ark_NativePointer node,
                       const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<bool>(value);
    if (!convValue) {
        TabsModelStatic::SetScrollable(frameNode, true);
        return;
    }
    TabsModelStatic::SetScrollable(frameNode, *convValue);
}
void SetBarWidthImpl(Ark_NativePointer node,
                     const Opt_Length* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto valueOpt = Converter::OptConvertPtr<Dimension>(value);
    if (!valueOpt) {
        CalcDimension width = Dimension(-1.0, DimensionUnit::VP);
        TabsModelStatic::SetTabBarWidth(frameNode, width);
        return;
    }
    Validator::ValidateNonNegative(valueOpt);
    TabsModelStatic::SetTabBarWidth(frameNode, valueOpt);
}
void SetBarHeight0Impl(Ark_NativePointer node, const Opt_Length* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    bool adaptiveHeight = false;
    if (value && value->tag != InteropTag::INTEROP_TAG_UNDEFINED) {
        auto selector = value->value.selector;
        if (selector == 0) {
            std::string valueString = Converter::Convert<std::string>(value->value.value0);
            adaptiveHeight = (valueString == "auto");
        }
    }
    auto valueOpt = Converter::OptConvertPtr<Dimension>(value);
    Validator::ValidateNonNegative(valueOpt);
    TabsModelStatic::SetBarAdaptiveHeight(frameNode, adaptiveHeight);
    TabsModelStatic::SetTabBarHeight(frameNode, valueOpt);
}
void SetAnimationCurveImpl(Ark_NativePointer node,
                           const Opt_Union_curves_Curve_curves_ICurve* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto curve = Converter::OptConvertPtr<RefPtr<Curve>>(value).value_or(nullptr);
    if (!curve) {
        curve = Framework::CreateCurve(std::string(), true);
    }
    TabsModelStatic::SetAnimationCurve(frameNode, curve);
}
void SetAnimationDurationImpl(Ark_NativePointer node,
                              const Opt_Int32* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<int32_t>(value);
    if (!convValue) {
        TabsModelStatic::SetAnimationDuration(frameNode, -1);
        return;
    }
    TabsModelStatic::SetAnimationDuration(frameNode, *convValue);
}
void SetAnimationModeImpl(Ark_NativePointer node,
                          const Opt_AnimationMode* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    TabsModelStatic::SetAnimateMode(frameNode, Converter::OptConvertPtr<TabAnimateMode>(value));
}
void SetEdgeEffectImpl(Ark_NativePointer node,
                       const Opt_EdgeEffect* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto edgeEffectOpt = Converter::OptConvertPtr<EdgeEffect>(value);
    TabsModelStatic::SetEdgeEffect(frameNode, OHOS::Ace::NG::EnumToInt(edgeEffectOpt));
}
void SetOnChangeImpl(Ark_NativePointer node,
                     const Opt_arkui_component_common_Callback_I32_Void* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnChange(frameNode, nullptr);
        return;
    }
    auto onChange = [arkCallback = CallbackHelper(*optValue)](const BaseEventInfo* info) {
        const auto* tabsInfo = TypeInfoHelper::DynamicCast<TabContentChangeEvent>(info);
        int32_t indexInt = -1;
        if (tabsInfo) {
            indexInt = tabsInfo->GetIndex();
        }
        auto index = Converter::ArkValue<Ark_Int32>(indexInt);
        arkCallback.InvokeSync(index);
    };
    TabsModelStatic::SetOnChange(frameNode, std::move(onChange));
}
void SetOnSelectedImpl(Ark_NativePointer node,
                       const Opt_arkui_component_common_Callback_I32_Void* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnSelected(frameNode, nullptr);
        return;
    }
    auto onSelected = [arkCallback = CallbackHelper(*optValue), node = AceType::WeakClaim(frameNode)](
        const BaseEventInfo* info) {
        const auto* tabsInfo = TypeInfoHelper::DynamicCast<TabContentChangeEvent>(info);
        if (!tabsInfo) {
            LOGE("Tabs onSelected callback execute failed.");
            return;
        }
        PipelineContext::SetCallBackNode(node);
        auto index = Converter::ArkValue<Ark_Int32>(tabsInfo->GetIndex());
        arkCallback.InvokeSync(index);
    };
    TabsModelStatic::SetOnSelected(frameNode, std::move(onSelected));
}
void SetOnTabBarClickImpl(Ark_NativePointer node,
                          const Opt_arkui_component_common_Callback_I32_Void* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnTabBarClick(frameNode, nullptr);
        return;
    }
    auto onTabBarClick = [arkCallback = CallbackHelper(*optValue)](const BaseEventInfo* info) {
        const auto* tabsInfo = TypeInfoHelper::DynamicCast<TabContentChangeEvent>(info);
        int32_t indexInt = -1;
        if (tabsInfo) {
            indexInt = tabsInfo->GetIndex();
        }
        auto index = Converter::ArkValue<Ark_Int32>(indexInt);
        arkCallback.InvokeSync(index);
    };
    TabsModelStatic::SetOnTabBarClick(frameNode, std::move(onTabBarClick));
}
void SetOnUnselectedImpl(Ark_NativePointer node,
                         const Opt_arkui_component_common_Callback_I32_Void* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnUnselected(frameNode, nullptr);
        return;
    }
    auto onUnselected = [arkCallback = CallbackHelper(*optValue), node = AceType::WeakClaim(frameNode)](
        const BaseEventInfo* info) {
        const auto* tabsInfo = TypeInfoHelper::DynamicCast<TabContentChangeEvent>(info);
        if (!tabsInfo) {
            LOGE("Tabs onUnselected callback execute failed.");
            return;
        }
        PipelineContext::SetCallBackNode(node);
        auto index = Converter::ArkValue<Ark_Int32>(tabsInfo->GetIndex());
        arkCallback.InvokeSync(index);
    };
    TabsModelStatic::SetOnUnselected(frameNode, std::move(onUnselected));
}
void SetOnAnimationStartImpl(Ark_NativePointer node,
                             const Opt_OnTabsAnimationStartCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnAnimationStart(frameNode, nullptr);
        return;
    }
    auto onAnimationStart = [arkCallback = CallbackHelper(*optValue)](
        int32_t index, int32_t targetIndex, const AnimationCallbackInfo& info) {
        auto arkIndex = Converter::ArkValue<Ark_Int32>(index);
        auto arkTargetIndex = Converter::ArkValue<Ark_Int32>(targetIndex);
        Ark_TabsAnimationEvent tabsAnimationEvent;
        tabsAnimationEvent.currentOffset = Converter::ArkValue<Ark_Float64>(info.currentOffset.value_or(0.00f));
        tabsAnimationEvent.targetOffset = Converter::ArkValue<Ark_Float64>(info.targetOffset.value_or(0.00f));
        tabsAnimationEvent.velocity = Converter::ArkValue<Ark_Float64>(info.velocity.value_or(0.00f));
        arkCallback.InvokeSync(arkIndex, arkTargetIndex, tabsAnimationEvent);
    };
    TabsModelStatic::SetOnAnimationStart(frameNode, std::move(onAnimationStart));
}
void SetOnAnimationEndImpl(Ark_NativePointer node,
                           const Opt_OnTabsAnimationEndCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnAnimationEnd(frameNode, nullptr);
        return;
    }
    auto onAnimationEnd = [arkCallback = CallbackHelper(*optValue)](int32_t index, const AnimationCallbackInfo& info) {
        auto arkIndex = Converter::ArkValue<Ark_Int32>(index);
        Ark_TabsAnimationEvent tabsAnimationEvent;
        tabsAnimationEvent.currentOffset = Converter::ArkValue<Ark_Float64>(info.currentOffset.value_or(0.00f));
        tabsAnimationEvent.targetOffset = Converter::ArkValue<Ark_Float64>(info.targetOffset.value_or(0.00f));
        tabsAnimationEvent.velocity = Converter::ArkValue<Ark_Float64>(info.velocity.value_or(0.00f));
        arkCallback.InvokeSync(arkIndex, tabsAnimationEvent);
    };
    TabsModelStatic::SetOnAnimationEnd(frameNode, std::move(onAnimationEnd));
}
void SetOnGestureSwipeImpl(Ark_NativePointer node,
                           const Opt_OnTabsGestureSwipeCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnGestureSwipe(frameNode, nullptr);
        return;
    }
    auto onGestureSwipe = [arkCallback = CallbackHelper(*optValue)](int32_t index, const AnimationCallbackInfo& info) {
        auto arkIndex = Converter::ArkValue<Ark_Int32>(index);
        Ark_TabsAnimationEvent tabsAnimationEvent;
        tabsAnimationEvent.currentOffset = Converter::ArkValue<Ark_Float64>(info.currentOffset.value_or(0.00f));
        tabsAnimationEvent.targetOffset = Converter::ArkValue<Ark_Float64>(info.targetOffset.value_or(0.00f));
        tabsAnimationEvent.velocity = Converter::ArkValue<Ark_Float64>(info.velocity.value_or(0.00f));
        arkCallback.InvokeSync(arkIndex, tabsAnimationEvent);
    };
    TabsModelStatic::SetOnGestureSwipe(frameNode, std::move(onGestureSwipe));
}
void SetOnShouldBuiltInRecognizerParallelWithImpl(Ark_NativePointer node,
                                                  const Opt_ShouldBuiltInRecognizerParallelWithCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnShouldBuiltInRecognizerParallelWith(frameNode, nullptr);
        return;
    }
    auto weakNode = AceType::WeakClaim(frameNode);
    auto shouldBuiltInRecognizerParallelWithFunc = [callback = CallbackHelper(*optValue), node = weakNode](
        const RefPtr<NGGestureRecognizer>& current, const std::vector<RefPtr<NGGestureRecognizer>>& others
    ) -> RefPtr<NGGestureRecognizer> {
        PipelineContext::SetCallBackNode(node);
        auto arkValCurrent = CreateArkGestureRecognizer(current);
        auto arkValOthers = CreateArkGestureRecognizerArray(others);
        auto resultOpt = callback.InvokeWithOptConvertResult<RefPtr<NGGestureRecognizer>, Ark_GestureRecognizer,
            Callback_GestureRecognizer_Void>(arkValCurrent, arkValOthers);
        return resultOpt.value_or(nullptr);
    };
    TabsModelStatic::SetOnShouldBuiltInRecognizerParallelWith(frameNode,
        std::move(shouldBuiltInRecognizerParallelWithFunc));
}
void SetFadingEdgeImpl(Ark_NativePointer node,
                       const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<bool>(value);
    if (!convValue) {
        TabsModelStatic::SetFadingEdge(frameNode, true);
        return;
    }
    TabsModelStatic::SetFadingEdge(frameNode, *convValue);
}
void SetDividerImpl(Ark_NativePointer node,
                    const Opt_DividerStyle* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    CHECK_NULL_VOID(value);
    TabsItemDivider divider;
    if (value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        divider.isNull = true;
    } else {
        divider = Converter::Convert<TabsItemDivider>(value->value);
        auto colorOpt = Converter::OptConvert<Color>(value->value.color);
        if (colorOpt.has_value()) {
            TabsModelStatic::SetDividerColorByUser(frameNode, true);
        } else {
            TabsModelStatic::SetDividerColorByUser(frameNode, false);
        }
    }
    TabsModelStatic::SetDivider(frameNode, divider);
    TabsModelStatic::InitDivider(frameNode);
}
void SetNestedScrollImpl(Ark_NativePointer node,
                         const Opt_TabsNestedScrollMode* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto nestedModeOpt = Converter::OptConvertPtr<NestedScrollMode>(value);
    if (!nestedModeOpt) {
        TabsModelStatic::SetNestedScroll(frameNode, static_cast<int>(NestedScrollMode::SELF_ONLY));
        return;
    }
    TabsModelStatic::SetNestedScroll(frameNode, static_cast<int>(*nestedModeOpt));
}
void SetBarOverlapImpl(Ark_NativePointer node,
                       const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<bool>(value);
    if (!convValue) {
        TabsModelStatic::SetBarOverlap(frameNode, false);
        return;
    }
    TabsModelStatic::SetBarOverlap(frameNode, *convValue);
}
void SetBarOverlap1Impl(Ark_NativePointer node,
                        const Opt_BarOverlapMode* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    if (!value || value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        TabsModelStatic::SetBarOverlapMode(frameNode, BarOverlapMode::STANDARD);
        return;
    }
    TabsModelStatic::SetBarOverlapMode(frameNode, static_cast<BarOverlapMode>(value->value));
}
void SetBarBackgroundColorImpl(Ark_NativePointer node,
                               const Opt_ResourceColor* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<Color>(value);
    if (!convValue) {
        TabsModelStatic::SetBarBackgroundColor(frameNode, Color::TRANSPARENT);
        TabsModelStatic::SetBarBackgroundColorByUser(frameNode, false);
        return;
    }
    TabsModelStatic::SetBarBackgroundColor(frameNode, convValue);
    TabsModelStatic::SetBarBackgroundColorByUser(frameNode, true);
}
void SetBarGridAlignImpl(Ark_NativePointer node,
                         const Opt_BarGridColumnOptions* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    BarGridColumnOptions columnOption;
    auto convValue = Converter::OptConvertPtr<BarGridColumnOptions>(value);
    if (convValue) {
        columnOption = convValue.value();
    }
    TabsModelStatic::SetBarGridAlign(frameNode, columnOption);
}
void SetCustomContentTransitionImpl(Ark_NativePointer node,
                                    const Opt_TabsCustomContentTransitionCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetIsCustomAnimation(frameNode, false);
        TabsModelStatic::SetOnCustomAnimation(frameNode, nullptr);
        return;
    }
    auto accessor = GetTabContentTransitionProxyAccessor();
    CHECK_NULL_VOID(accessor && accessor->construct);
    auto peer = (*accessor->construct)();
    CHECK_NULL_VOID(peer);
    auto peerImplPtr = reinterpret_cast<GeneratedModifier::TabContentTransitionProxyPeerImpl *>(peer);
    CHECK_NULL_VOID(peerImplPtr);

    RefPtr<TabContentTransitionProxy> internalController;
    internalController = new TabContentTransitionProxy();
    CHECK_NULL_VOID(internalController);
    peerImplPtr->AddTargetController(internalController);

    auto onCustomAnimation = [callback = CallbackHelper(*optValue), peerImplPtr](
        int32_t from, int32_t to) -> TabContentAnimatedTransition {
        peerImplPtr->SetFrom(from);
        peerImplPtr->SetTo(to);
        Ark_Int32 arkFrom = Converter::ArkValue<Ark_Int32>(from);
        Ark_Int32 arkTo = Converter::ArkValue<Ark_Int32>(to);
        TabContentAnimatedTransition transitionInfo;
        transitionInfo =
            callback.InvokeWithOptConvertResult<TabContentAnimatedTransition, Opt_TabContentAnimatedTransition,
            Callback_Opt_TabContentAnimatedTransition_Void>(arkFrom, arkTo).value_or(transitionInfo);
        std::optional<Ark_TabContentAnimatedTransition> arkTransitionInfo;
        arkTransitionInfo = callback.InvokeWithOptConvertResult<Ark_TabContentAnimatedTransition,
            Opt_TabContentAnimatedTransition,
            Callback_Opt_TabContentAnimatedTransition_Void>(arkFrom, arkTo);
        auto optTimeout = Converter::OptConvert<int32_t>(arkTransitionInfo->timeout);
        auto onTransition = [arkCallback = CallbackHelper(arkTransitionInfo->transition)]
            (const RefPtr<TabContentTransitionProxy>& proxy) {
            auto peer = new TabContentTransitionProxyPeer();
            CHECK_NULL_VOID(peer);
            peer->SetHandler(AceType::WeakClaim(proxy.GetRawPtr()));
            arkCallback.InvokeSync(peer);
        };
        transitionInfo.timeout = optTimeout.value_or(0);
        transitionInfo.transition = std::move(onTransition);
        return transitionInfo;
    };
    TabsModelStatic::SetIsCustomAnimation(frameNode, true); //Set 'true' to any cases. It is wrong behavior.
    TabsModelStatic::SetOnCustomAnimation(frameNode, std::move(onCustomAnimation));
}
void SetBarBackgroundBlurStyle0Impl(Ark_NativePointer node,
                                    const Opt_BlurStyle* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    BlurStyleOption option;
    auto blurStyle = Converter::OptConvertPtr<BlurStyle>(value);
    if (blurStyle) {
        option.blurStyle = blurStyle.value();
    }
    TabsModelStatic::SetBarBackgroundBlurStyle(frameNode, option);
}
void SetPageFlipModeImpl(Ark_NativePointer node,
                         const Opt_PageFlipMode* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<int32_t>(value);
    int32_t defaultValue = static_cast<int32_t>(PageFlipMode::CONTINUOUS);
    TabsModelStatic::SetPageFlipMode(frameNode, convValue.value_or(defaultValue));
}
void SetBarBackgroundEffectImpl(Ark_NativePointer node,
                                const Opt_BackgroundEffectOptions* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    EffectOption option;
    auto convValue = Converter::OptConvertPtr<EffectOption>(value);
    if (convValue) {
        option = convValue.value();
    }
    TabsModelStatic::SetBarBackgroundEffect(frameNode, option);
}
void SetOnContentWillChangeImpl(Ark_NativePointer node,
                                const Opt_OnTabsContentWillChangeCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnContentWillChange(frameNode, nullptr);
        return;
    }
    auto callback = [callback = CallbackHelper(*optValue)](
        int32_t currentIndex, int32_t comingIndex) -> bool {
        Ark_Int32 arkCurrentIndex = Converter::ArkValue<Ark_Int32>(currentIndex);
        Ark_Int32 arkComingIndex = Converter::ArkValue<Ark_Int32>(comingIndex);
        return callback.InvokeWithOptConvertResult<
            bool, Ark_Boolean, synthetic_Callback_Boolean_Void>(arkCurrentIndex, arkComingIndex)
            .value_or(false);
    };
    TabsModelStatic::SetOnContentWillChange(frameNode, std::move(callback));
}
void SetOnContentDidScrollImpl(Ark_NativePointer node,
                               const Opt_OnTabsContentDidScrollCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnContentDidScroll(frameNode, nullptr);
        return;
    }
    auto onEvent = [arkCallback = CallbackHelper(*optValue)](
        int32_t selectedIndex, int32_t index, float position, float mainAxisLength) {
        auto arkSelectedIndex = Converter::ArkValue<Ark_Int32>(selectedIndex);
        auto arkIndex = Converter::ArkValue<Ark_Int32>(index);
        auto arkPosition = Converter::ArkValue<Ark_Float32>(position);
        auto arkMainAxisLength = Converter::ArkValue<Ark_Float32>(mainAxisLength);
        arkCallback.InvokeSync(arkSelectedIndex, arkIndex, arkPosition, arkMainAxisLength);
    };
    TabsModelStatic::SetOnContentDidScroll(frameNode, std::move(onEvent));
}

void SetBarFloatingStyleImpl(Ark_NativePointer node,
                             const Opt_FloatingTabBarStyle* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    CHECK_NULL_VOID(value);
    if (value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        TabsModelNG::ResetBarFloatingStyle(frameNode);
        return;
    }
    auto parameters = Converter::Convert<BarFloatingStyleParameters>(value->value);
    TabsModelNG::SetBarFloatingStyle(frameNode, parameters);
}

void SetTopBarFloatingStyleImpl(Ark_NativePointer node, const Opt_TopFloatingTabBarStyle* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    CHECK_NULL_VOID(value);
    if (value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        TabsModelNG::ResetBarTopFloatingStyle(frameNode);
        return;
    }
    auto parameters = Converter::Convert<BarTopFloatingStyleParameters>(value->value);
    TabsModelNG::SetBarTopFloatingStyle(frameNode, parameters);
}

void SetBarModeImpl(Ark_NativePointer node,
                    const Opt_BarMode* value,
                    const Opt_ScrollableBarModeOptions* options)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto mode = Converter::OptConvertPtr<TabBarMode>(value);
    if (mode && *mode == TabBarMode::SCROLLABLE) {
        auto optionsOpt = Converter::OptConvertPtr<Ark_ScrollableBarModeOptions>(options);
        if (optionsOpt) {
            ScrollableBarModeOptions barModeOptions;
            auto defaultMargin = barModeOptions.margin;
            auto marginOpt = Converter::OptConvert<Dimension>(optionsOpt.value().margin);
            Validator::ValidateNonNegative(marginOpt);
            Validator::ValidateNonPercent(marginOpt);
            auto styleOpt = Converter::OptConvert<LayoutStyle>(optionsOpt.value().nonScrollableLayoutStyle);
            barModeOptions.margin = marginOpt.value_or(defaultMargin);
            barModeOptions.nonScrollableLayoutStyle = styleOpt;
            TabsModelStatic::SetScrollableBarModeOptions(frameNode, barModeOptions);
        } else {
            TabsModelStatic::ResetScrollableBarModeOptions(frameNode);
        }
    }
    TabsModelStatic::SetTabBarMode(frameNode, mode.value_or(TabBarMode::FIXED));
}
void SetBarHeight1Impl(Ark_NativePointer node,
                       const Opt_Length* value,
                       const Opt_Boolean* noMinHeightLimit)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    bool adaptiveHeight = false;
    Converter::VisitUnionPtr(value,
        [&adaptiveHeight](const Ark_String& src) {
            std::string valueString = Converter::Convert<std::string>(src);
            adaptiveHeight = (valueString == "auto");
        },
        [](const auto&) {},
        []() {});
    TabsModelStatic::SetBarAdaptiveHeight(frameNode, adaptiveHeight);
    auto valueOpt = Converter::OptConvertPtr<Dimension>(value);
    Validator::ValidateNonNegative(valueOpt);
    TabsModelStatic::SetTabBarHeight(frameNode, valueOpt);
    auto noMinHeightLimitOpt = Converter::OptConvertPtr<bool>(noMinHeightLimit);
    if (noMinHeightLimitOpt.has_value()) {
        TabsModelStatic::SetNoMinHeightLimit(frameNode, *noMinHeightLimitOpt);
    }
}
void SetBarBackgroundBlurStyle1Impl(Ark_NativePointer node,
                                    const Opt_BlurStyle* style,
                                    const Opt_BackgroundBlurStyleOptions* options)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    BlurStyleOption option;
    auto blurStyle = Converter::OptConvertPtr<BlurStyle>(style);
    auto bluroption = Converter::OptConvertPtr<BlurStyleOption>(options);
    if (bluroption) {
        option = bluroption.value();
    }
    if (blurStyle) {
        option.blurStyle = blurStyle.value();
    }
    TabsModelStatic::SetBarBackgroundBlurStyle(frameNode, option);
}
void SetCachedMaxCountImpl(Ark_NativePointer node,
                           const Opt_Int32* count,
                           const Opt_TabsCacheMode* mode)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto countValue = Converter::OptConvertPtr<int32_t>(count);
    auto modeValue = Converter::OptConvertPtr<TabsCacheMode>(mode);
    TabsModelStatic::SetCachedMaxCount(frameNode, countValue, modeValue);
}
void SetBarStyleImpl(Ark_NativePointer node,
                     const Opt_TabBarStyle* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    TabBarLayoutStyle barStyle = TabBarLayoutStyle::BOTTOM;
    auto convValue = Converter::OptConvertPtr<TabBarLayoutStyle>(value);
    if (convValue.has_value()) {
        barStyle = convValue.value();
    }
    TabsModelNG::SetBarLayoutStyle(frameNode, barStyle);
}
void SetSidebarPositionImpl(Ark_NativePointer node,
                            const Opt_BarPosition* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    BarPosition position = BarPosition::START;
    auto convValue = Converter::OptConvertPtr<BarPosition>(value);
    if (convValue.has_value()) {
        position = convValue.value();
    }
    TabsModelNG::SetSidebarPosition(frameNode, position);
}
void SetSidebarHeaderImpl(Ark_NativePointer node,
                          const Opt_ComponentContentBase* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    if (!value || value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        TabsModelNG::SetSidebarHeader(frameNode, nullptr);
        return;
    }
    auto contentPeer = reinterpret_cast<FrameNodePeer*>(value->value);
    if (!contentPeer) {
        TabsModelNG::SetSidebarHeader(frameNode, nullptr);
        return;
    }
    if (auto headerNode = FrameNodePeer::GetFrameNodeByPeer(contentPeer)) {
        TabsModelNG::SetSidebarHeader(frameNode, headerNode);
    } else {
        TabsModelNG::SetSidebarHeader(frameNode, nullptr);
    }
}
void SetSidebarSearchableImpl(Ark_NativePointer node,
                              const Opt_TabsSidebarSearchableOptions* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    TabsSidebarSearchableOptions options;
    if (!value || value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        TabsModelNG::SetSidebarSearchableOptions(frameNode, options);
        return;
    }
    options.isNull = false;
    options.searchText = Converter::OptConvertPtr<std::string>(&value->value.searchText);
    options.placeholder = Converter::OptConvertPtr<std::string>(&value->value.placeholder);
    auto searchCallback = Converter::GetOptPtr(&value->value.searchCallback);
    if (searchCallback) {
        options.searchCallback = [arkCallback = CallbackHelper(searchCallback.value())](const std::string& searchText) {
            Converter::ConvContext ctx;
            arkCallback.InvokeSync(Converter::ArkValue<Ark_String>(searchText, &ctx));
        };
    }
    auto searchFilter = Converter::GetOptPtr(&value->value.searchFilter);
    if (searchFilter) {
        options.searchFilter = [arkCallback = CallbackHelper(searchFilter.value())](
            int32_t tabIndex, const std::string& text) -> bool {
            Ark_Int32 arkTabIndex = Converter::ArkValue<Ark_Int32>(tabIndex);
            Converter::ConvContext ctx;
            Ark_String arkText = Converter::ArkValue<Ark_String>(text, &ctx);
            return arkCallback.InvokeWithOptConvertResult<
                bool, Ark_Boolean, synthetic_Callback_Boolean_Void>(arkTabIndex, arkText)
                .value_or(true);
        };
    }
    TabsModelNG::SetSidebarSearchableOptions(frameNode, options);
}
void SetBarDisplayModeBreakpointImpl(Ark_NativePointer node,
                                     const Opt_TabsBreakpointType_TabBarDisplayMode* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    TabBarDisplayModeBreakpoint breakpoint;
    if (!value || value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        TabsModelNG::SetBarDisplayModeBreakpoint(frameNode, breakpoint);
        return;
    }
    breakpoint.isNull = false;
    auto smConvValue = Converter::OptConvertPtr<TabBarDisplayMode>(&value->value.sm);
    if (smConvValue.has_value()) {
        breakpoint.sm = smConvValue.value();
    }
    auto mdConvValue = Converter::OptConvertPtr<TabBarDisplayMode>(&value->value.md);
    if (mdConvValue.has_value()) {
        breakpoint.md = mdConvValue.value();
    }
    auto lgConvValue = Converter::OptConvertPtr<TabBarDisplayMode>(&value->value.lg);
    if (lgConvValue.has_value()) {
        breakpoint.lg = lgConvValue.value();
    }
    TabsModelNG::SetBarDisplayModeBreakpoint(frameNode, breakpoint);
}
void SetOnBarDisplayModeChangeImpl(Ark_NativePointer node,
                                   const Opt_Callback_TabBarDisplayMode_Void* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelStatic::SetOnBarDisplayModeChange(frameNode, nullptr);
        return;
    }
    auto onBarDisplayModeChange = [arkCallback = CallbackHelper(*optValue)](TabBarDisplayMode mode) {
        auto modeArk = Converter::ArkValue<Ark_TabBarDisplayMode>(mode);
        arkCallback.InvokeSync(modeArk);
    };
    TabsModelStatic::SetOnBarDisplayModeChange(frameNode, std::move(onBarDisplayModeChange));
}
void SetSidebarSelectedIconColorImpl(Ark_NativePointer node,
                                     const Opt_ResourceColor* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto tabTheme = GetTabTheme(frameNode);
    CHECK_NULL_VOID(tabTheme);
    Color color = tabTheme->GetSideBarSelectedIconColor();
    auto convColor = Converter::OptConvertPtr<Color>(value);
    if (convColor.has_value()) {
        color = convColor.value();
    }
    TabsModelNG::SetSidebarSelectedIconColor(frameNode, color);
    auto resObj = value ? GetResourceObjectFromOptResourceColor(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_SELECTED_ICONCOLOR, resObj);
}
void SetSidebarSelectedTextColorImpl(Ark_NativePointer node,
                                     const Opt_ResourceColor* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto tabTheme = GetTabTheme(frameNode);
    CHECK_NULL_VOID(tabTheme);
    Color color = tabTheme->GetSideBarSelectedTextColor();
    auto convColor = Converter::OptConvertPtr<Color>(value);
    if (convColor.has_value()) {
        color = convColor.value();
    }
    TabsModelNG::SetSidebarSelectedTextColor(frameNode, color);
    auto resObj = value ? GetResourceObjectFromOptResourceColor(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_SELECTED_TEXTCOLOR, resObj);
}
void SetSidebarUnselectedIconColorImpl(Ark_NativePointer node,
                                       const Opt_ResourceColor* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto tabTheme = GetTabTheme(frameNode);
    CHECK_NULL_VOID(tabTheme);
    Color color = tabTheme->GetSideBarUnselectedIconColor();
    auto convColor = Converter::OptConvertPtr<Color>(value);
    if (convColor.has_value()) {
        color = convColor.value();
    }
    TabsModelNG::SetSidebarUnselectedIconColor(frameNode, color);
    auto resObj = value ? GetResourceObjectFromOptResourceColor(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_UNSELECTED_ICONCOLOR, resObj);
}
void SetSidebarUnselectedTextColorImpl(Ark_NativePointer node,
                                       const Opt_ResourceColor* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto tabTheme = GetTabTheme(frameNode);
    CHECK_NULL_VOID(tabTheme);
    Color color = tabTheme->GetSideBarUnselectedTextColor();
    auto convColor = Converter::OptConvertPtr<Color>(value);
    if (convColor.has_value()) {
        color = convColor.value();
    }
    TabsModelNG::SetSidebarUnselectedTextColor(frameNode, color);
    auto resObj = value ? GetResourceObjectFromOptResourceColor(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_UNSELECTED_TEXTCOLOR, resObj);
}
void SetSidebarSelectedBoardColorImpl(Ark_NativePointer node,
                                      const Opt_ResourceColor* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto tabTheme = GetTabTheme(frameNode);
    CHECK_NULL_VOID(tabTheme);
    Color color = tabTheme->GetSideBarListItemActivedColor();
    auto convColor = Converter::OptConvertPtr<Color>(value);
    if (convColor.has_value()) {
        color = convColor.value();
    }
    TabsModelNG::SetSidebarSelectedBoardColor(frameNode, color);
    auto resObj = value ? GetResourceObjectFromOptResourceColor(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_SELECTED_BOARDCOLOR, resObj);
}
void SetSidebarWidthImpl(Ark_NativePointer node,
                         const Opt_Length* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto valueOpt = Converter::OptConvertPtr<Dimension>(value);
    TabsModelNG::SetSidebarWidth(frameNode, valueOpt);
    auto resObj = value ? GetResourceObjectFromOptLength(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_WIDTH, resObj);
}
void SetMinSidebarWidthImpl(Ark_NativePointer node,
                            const Opt_Length* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto valueOpt = Converter::OptConvertPtr<Dimension>(value);
    TabsModelNG::SetMinSidebarWidth(frameNode, valueOpt);
    auto resObj = value ? GetResourceObjectFromOptLength(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_MIN_SIDEBAR_WIDTH, resObj);
}
void SetMaxSidebarWidthImpl(Ark_NativePointer node,
                            const Opt_Length* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto valueOpt = Converter::OptConvertPtr<Dimension>(value);
    TabsModelNG::SetMaxSidebarWidth(frameNode, valueOpt);
    auto resObj = value ? GetResourceObjectFromOptLength(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_MAX_SIDEBAR_WIDTH, resObj);
}
void SetMinContentWidthImpl(Ark_NativePointer node,
                            const Opt_Length* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto valueOpt = Converter::OptConvertPtr<Dimension>(value);
    TabsModelNG::SetMinContentWidth(frameNode, valueOpt);
    auto resObj = value ? GetResourceObjectFromOptLength(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_MIN_CONTENT_WIDTH, resObj);
}
void SetSidebarBackgroundColorImpl(Ark_NativePointer node,
                                   const Opt_ResourceColor* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto tabTheme = GetTabTheme(frameNode);
    CHECK_NULL_VOID(tabTheme);
    Color color = tabTheme->GetSideBarBackgroundColor();
    auto convColor = Converter::OptConvertPtr<Color>(value);
    if (convColor.has_value()) {
        color = convColor.value();
        TabsModelNG::SetSidebarBackgroundColorByUser(frameNode, true);
    } else {
        TabsModelNG::SetSidebarBackgroundColorByUser(frameNode, false);
    }
    TabsModelNG::SetSidebarBackgroundColor(frameNode, color);
    auto resObj = value ? GetResourceObjectFromOptResourceColor(*value) : nullptr;
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_BACKGROUND_COLOR, resObj);
}
void SetSidebarBackgroundBlurStyleImpl(Ark_NativePointer node,
                                       const Opt_BlurStyle* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    std::optional<BlurStyle> blurStyleValue;
    auto blurStyle = Converter::OptConvertPtr<BlurStyle>(value);
    if (blurStyle) {
        blurStyleValue = blurStyle.value();
    }
    TabsModelNG::SetSidebarBackgroundBlurStyle(frameNode, blurStyleValue);
}
void SetEnableSidebarImmersiveMaterialImpl(Ark_NativePointer node,
                                           const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<bool>(value);
    if (!convValue) {
        TabsModelNG::SetEnableSidebarImmersiveMaterial(frameNode, false);
        return;
    }
    TabsModelNG::SetEnableSidebarImmersiveMaterial(frameNode, *convValue);
}
void SetSidebarDividerImpl(Ark_NativePointer node,
                           const Opt_DividerStyle* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    CHECK_NULL_VOID(value);
    TabsItemDivider divider;
    if (value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        divider.isNull = true;
        TabsModelNG::SetSidebarDivider(frameNode, divider);
        TabsModelNG::SetSidebarDividerColorByUser(frameNode, false);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_DIVIDER_STROKE_WIDTH, nullptr);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_DIVIDER_COLOR, nullptr);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_DIVIDER_START_MARGIN, nullptr);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_DIVIDER_END_MARGIN, nullptr);
    } else {
        divider = Converter::Convert<TabsItemDivider>(value->value);
        auto colorOpt = Converter::OptConvert<Color>(value->value.color);
        TabsModelNG::SetSidebarDivider(frameNode, divider);
        if (colorOpt.has_value()) {
            TabsModelNG::SetSidebarDividerColorByUser(frameNode, true);
        } else {
            TabsModelNG::SetSidebarDividerColorByUser(frameNode, false);
        }
        auto strokeWidthObj = GetResourceObjectFromOptLength(value->value.strokeWidth);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode,
            TabJsResType::SIDEBAR_DIVIDER_STROKE_WIDTH, strokeWidthObj);
        auto colorObj = GetResourceObjectFromOptResourceColor(value->value.color);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode,
            TabJsResType::SIDEBAR_DIVIDER_COLOR, colorObj);
        auto startMarginObj = GetResourceObjectFromOptLength(value->value.startMargin);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode,
            TabJsResType::SIDEBAR_DIVIDER_START_MARGIN, startMarginObj);
        auto endMarginObj = GetResourceObjectFromOptLength(value->value.endMargin);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode,
            TabJsResType::SIDEBAR_DIVIDER_END_MARGIN, endMarginObj);
    }
}
void SetSidebarDisplayStyleImpl(Ark_NativePointer node,
                     const Opt_TabsSidebarDisplayStyle* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    SidebarDisplayStyle sidebarDisplayStyle = SidebarDisplayStyle::EMBED;
    auto convValue = Converter::OptConvertPtr<SidebarDisplayStyle>(value);
    if (convValue.has_value()) {
        sidebarDisplayStyle = convValue.value();
    }
    TabsModelNG::SetSidebarDisplayStyle(frameNode, sidebarDisplayStyle);
}
void SetSidebarFooterImpl(Ark_NativePointer node,
                          const Opt_ComponentContentBase* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    if (!value || value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        TabsModelNG::SetSidebarFooter(frameNode, nullptr);
        return;
    }
    auto contentPeer = reinterpret_cast<FrameNodePeer*>(value->value);
    if (!contentPeer) {
        TabsModelNG::SetSidebarFooter(frameNode, nullptr);
        return;
    }
    if (auto footerNode = FrameNodePeer::GetFrameNodeByPeer(contentPeer)) {
        TabsModelNG::SetSidebarFooter(frameNode, footerNode);
    } else {
        TabsModelNG::SetSidebarFooter(frameNode, nullptr);
    }
}
void SetSidebarBottomBarImpl(Ark_NativePointer node,
                             const Opt_ComponentContentBase* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    if (!value || value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        TabsModelNG::SetSidebarBottomBar(frameNode, nullptr);
        return;
    }
    auto contentPeer = reinterpret_cast<FrameNodePeer*>(value->value);
    if (!contentPeer) {
        TabsModelNG::SetSidebarBottomBar(frameNode, nullptr);
        return;
    }
    if (auto bottomBarNode = FrameNodePeer::GetFrameNodeByPeer(contentPeer)) {
        TabsModelNG::SetSidebarBottomBar(frameNode, bottomBarNode);
    } else {
        TabsModelNG::SetSidebarBottomBar(frameNode, nullptr);
    }
}
void SetShowSideBarControlButtonImpl(Ark_NativePointer node,
                                     const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<bool>(value);
    if (!convValue) {
        TabsModelNG::SetShowSidebarControlButton(frameNode, false);
        return;
    }
    TabsModelNG::SetShowSidebarControlButton(frameNode, *convValue);
}

void SetTabViewCustomizationImpl(Ark_NativePointer node,
                                 const Opt_TabViewCustomization* value)
{
    auto frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelNG::ResetTabViewCustomization(frameNode);
        return;
    }
    const auto& arkCust = optValue.value();
    TabViewCustomization customization;
    ParseVisibilityMap(arkCust, customization);
    ParseSectionMap(arkCust, customization);
    ParseOrderMap(arkCust, customization);
    TabsModelNG::SetTabViewCustomization(frameNode, customization);
}
void SetShowBottomBarOnSidebarCollapseImpl(Ark_NativePointer node,
                                           const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    // Undefined falls back to false, matching the dynamic-paradigm modifier
    // where ResetShowBottomBarOnSidebarCollapse passes false.
    auto convValue = Converter::OptConvertPtr<bool>(value);
    if (!convValue) {
        TabsModelNG::SetShowBottomBarOnSidebarCollapse(frameNode, false);
        return;
    }
    TabsModelNG::SetShowBottomBarOnSidebarCollapse(frameNode, *convValue);
}

void SetSidebarTitleBarImpl(Ark_NativePointer node,
                            const Opt_TabsSidebarTitleBarOptions* value)
{
    auto frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    TabsSidebarTitleBarOptions options;
    if (!value || value->tag == InteropTag::INTEROP_TAG_UNDEFINED) {
        TabsModelNG::SetSidebarTitleBar(frameNode, options);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_TITLE_BAR_ICON, nullptr);
        TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_TITLE_BAR_TEXT, nullptr);
        return;
    }
    options.isNull = false;
    options.text = Converter::OptConvertPtr<std::string>(&value->value.text);
    options.icon = Converter::OptConvertPtr<std::string>(&value->value.icon);
    TabsModelNG::SetSidebarTitleBar(frameNode, options);
    auto iconResObj = GetResourceObjectFromOptResourceStr(value->value.icon);
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_TITLE_BAR_ICON, iconResObj);
    auto textResObj = GetResourceObjectFromOptResourceStr(value->value.text);
    TabsModelNG::CreateWithSidebarResourceObj(frameNode, TabJsResType::SIDEBAR_TITLE_BAR_TEXT, textResObj);
}

void SetSidebarResizableImpl(Ark_NativePointer node,
                             const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<bool>(value);
    if (!convValue) {
        TabsModelNG::SetSidebarResizable(frameNode, false);
        return;
    }
    TabsModelNG::SetSidebarResizable(frameNode, *convValue);
}

void SetOnSidebarStatusChangeImpl(Ark_NativePointer node,
                                 const Opt_Callback_TabsSidebarStatus_Void* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TabsModelNG::SetOnSidebarStatusChange(frameNode, nullptr);
        return;
    }
    auto onSidebarStatusChange = [arkCallback = CallbackHelper(*optValue)](TabsSidebarStatus status) {
        auto statusArk = Converter::ArkValue<Ark_TabsSidebarStatus>(status);
        arkCallback.InvokeSync(statusArk);
    };
    TabsModelNG::SetOnSidebarStatusChange(frameNode, std::move(onSidebarStatusChange));
}
} // TabsAttributeModifier
const GENERATED_ArkUITabsModifier* GetTabsModifier()
{
    static const GENERATED_ArkUITabsModifier ArkUITabsModifierImpl {
        TabsModifier::ConstructImpl,
        TabsInterfaceModifier::SetTabsOptionsImpl,
        TabsAttributeModifier::SetVerticalImpl,
        TabsAttributeModifier::SetBarPositionImpl,
        TabsAttributeModifier::SetScrollableImpl,
        TabsAttributeModifier::SetBarWidthImpl,
        TabsAttributeModifier::SetBarHeight0Impl,
        TabsAttributeModifier::SetAnimationCurveImpl,
        TabsAttributeModifier::SetAnimationDurationImpl,
        TabsAttributeModifier::SetAnimationModeImpl,
        TabsAttributeModifier::SetEdgeEffectImpl,
        TabsAttributeModifier::SetOnChangeImpl,
        TabsAttributeModifier::SetOnSelectedImpl,
        TabsAttributeModifier::SetOnTabBarClickImpl,
        TabsAttributeModifier::SetOnUnselectedImpl,
        TabsAttributeModifier::SetOnAnimationStartImpl,
        TabsAttributeModifier::SetOnAnimationEndImpl,
        TabsAttributeModifier::SetOnGestureSwipeImpl,
        TabsAttributeModifier::SetFadingEdgeImpl,
        TabsAttributeModifier::SetDividerImpl,
        TabsAttributeModifier::SetNestedScrollImpl,
        TabsAttributeModifier::SetBarOverlapImpl,
        TabsAttributeModifier::SetBarOverlap1Impl,
        TabsAttributeModifier::SetBarBackgroundColorImpl,
        TabsAttributeModifier::SetBarGridAlignImpl,
        TabsAttributeModifier::SetCustomContentTransitionImpl,
        TabsAttributeModifier::SetBarBackgroundBlurStyle0Impl,
        TabsAttributeModifier::SetPageFlipModeImpl,
        TabsAttributeModifier::SetBarBackgroundEffectImpl,
        TabsAttributeModifier::SetOnContentWillChangeImpl,
        TabsAttributeModifier::SetOnContentDidScrollImpl,
        TabsAttributeModifier::SetBarFloatingStyleImpl,
        TabsAttributeModifier::SetTopBarFloatingStyleImpl,
        TabsAttributeModifier::SetBarStyleImpl,
        TabsAttributeModifier::SetSidebarPositionImpl,
        TabsAttributeModifier::SetSidebarHeaderImpl,
        TabsAttributeModifier::SetSidebarSearchableImpl,
        TabsAttributeModifier::SetBarDisplayModeBreakpointImpl,
        TabsAttributeModifier::SetOnBarDisplayModeChangeImpl,
        TabsAttributeModifier::SetSidebarSelectedIconColorImpl,
        TabsAttributeModifier::SetSidebarSelectedTextColorImpl,
        TabsAttributeModifier::SetSidebarUnselectedIconColorImpl,
        TabsAttributeModifier::SetSidebarUnselectedTextColorImpl,
        TabsAttributeModifier::SetSidebarSelectedBoardColorImpl,
        TabsAttributeModifier::SetSidebarWidthImpl,
        TabsAttributeModifier::SetMinSidebarWidthImpl,
        TabsAttributeModifier::SetMaxSidebarWidthImpl,
        TabsAttributeModifier::SetMinContentWidthImpl,
        TabsAttributeModifier::SetSidebarBackgroundColorImpl,
        TabsAttributeModifier::SetSidebarBackgroundBlurStyleImpl,
        TabsAttributeModifier::SetEnableSidebarImmersiveMaterialImpl,
        TabsAttributeModifier::SetSidebarDividerImpl,
        TabsAttributeModifier::SetSidebarDisplayStyleImpl,
        TabsAttributeModifier::SetSidebarFooterImpl,
        TabsAttributeModifier::SetSidebarBottomBarImpl,
        TabsAttributeModifier::SetShowSideBarControlButtonImpl,
        TabsAttributeModifier::SetTabViewCustomizationImpl,
        TabsAttributeModifier::SetOnShouldBuiltInRecognizerParallelWithImpl,
        TabsAttributeModifier::SetShowBottomBarOnSidebarCollapseImpl,
        TabsAttributeModifier::SetSidebarTitleBarImpl,
        TabsAttributeModifier::SetSidebarResizableImpl,
        TabsAttributeModifier::SetOnSidebarStatusChangeImpl,
        TabsAttributeModifier::SetBarModeImpl,
        TabsAttributeModifier::SetBarHeight1Impl,
        TabsAttributeModifier::SetBarBackgroundBlurStyle1Impl,
        TabsAttributeModifier::SetCachedMaxCountImpl,
    };
    return &ArkUITabsModifierImpl;
}

}
