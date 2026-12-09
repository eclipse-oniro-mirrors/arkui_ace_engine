/*
 * Copyright (c) 2024-2026 Huawei Device Co., Ltd.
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

#include <cmath>
#include <limits>

#include "base/geometry/dimension.h"
#include "core/common/container_scope.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/scrollable/header_footer_utils.h"
#include "core/components_ng/pattern/scrollable/scroll_snap_strategy.h"
#include "core/components_ng/pattern/scrollable/scrollable_model_static.h"
#include "core/components_ng/pattern/waterflow/bridge/waterflow/water_flow_sections_accessor_peer_impl.h"
#include "core/components_ng/pattern/waterflow/water_flow_model_ng.h"
#include "core/components_ng/pattern/waterflow/water_flow_model_static.h"
#include "core/components_ng/pattern/waterflow/water_flow_pattern.h"
#include "core/interfaces/native/ani/frame_node_peer_impl.h"
#include "core/interfaces/native/implementation/water_flow_scroller_peer_impl.h"
#include "core/interfaces/native/utility/callback_helper.h"
#include "core/interfaces/native/utility/converter.h"
#include "core/interfaces/native/utility/reverse_converter.h"
#include "core/interfaces/native/utility/validators.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
namespace Converter {
// The provider size follows the ArkTS Length convention; the unit must survive
// the conversion into the layout-side option (same contract as List's
// SetScrollPlaceholderImpl).
template<>
inline ScrollPlaceholderOptions Convert(const Ark_PlaceholderOptions& src)
{
    ScrollPlaceholderOptions options;
    options.id = Converter::OptConvert<std::string>(src.id).value_or("");
    if (src.size.tag != INTEROP_TAG_UNDEFINED) {
        ScrollPlaceholderSizeOption sizeOption;
        // Keep the converted Dimension with its unit: "100%" maps to
        // Dimension(1.0, PERCENT), and Value() would collapse it to 1.0.
        sizeOption.width = Converter::OptConvert<Dimension>(src.size.value.width);
        sizeOption.height = Converter::OptConvert<Dimension>(src.size.value.height);
        options.size = sizeOption;
    }
    return options;
}

template<>
inline std::optional<ScrollPlaceholderOptions> OptConvert(const Opt_PlaceholderOptions& src)
{
    if (src.tag == INTEROP_TAG_UNDEFINED) {
        return std::nullopt;
    }
    return Convert<ScrollPlaceholderOptions>(src.value);
}

template<>
void AssignCast(std::optional<WaterFlowLayoutMode>& dst, const Ark_WaterFlowLayoutMode& src)
{
    switch (src) {
        case ARK_WATER_FLOW_LAYOUT_MODE_ALWAYS_TOP_DOWN: dst = WaterFlowLayoutMode::TOP_DOWN; break;
        case ARK_WATER_FLOW_LAYOUT_MODE_SLIDING_WINDOW: dst = WaterFlowLayoutMode::SLIDING_WINDOW; break;
        default: LOGE("Unexpected enum value in Ark_WaterFlowLayoutMode: %{public}d", src);
    }
}

template<>
inline void AssignTo(std::optional<ScrollFrameResult>& dst, const Ark_OnScrollFrameBeginHandlerResult& from)
{
    auto offset = Converter::OptConvert<Dimension>(from.offsetRemain);
    if (offset) {
        ScrollFrameResult ret;
        ret.offset = offset.value();
        dst = ret;
    }
}
} // Converter
} // OHOS::Ace::NG
namespace OHOS::Ace::NG::GeneratedModifier {
namespace WaterFlowModifier {
Ark_NativePointer ConstructImpl(Ark_Int32 id,
                                Ark_Int32 flags)
{
    auto frameNode = WaterFlowModelStatic::CreateFrameNode(id);
    CHECK_NULL_RETURN(frameNode, nullptr);
    frameNode->IncRefCount();
    return AceType::RawPtr(frameNode);
}
} // WaterFlowModifier
namespace WaterFlowInterfaceModifier {
void SetWaterFlowOptionsImpl(Ark_NativePointer node,
                             const Opt_WaterFlowOptions* options)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<Ark_WaterFlowOptions>(options);
    if (convValue) {
        auto optFooter = Converter::OptConvert<CustomNodeBuilder>(convValue.value().footer);
        if (optFooter) {
            CallbackHelper(optFooter.value()).BuildAsync([frameNode](const RefPtr<UINode>& uiNode) {
                WaterFlowModelStatic::SetFooter(frameNode, uiNode);
                }, node);
        }
        auto optScroller = Converter::OptConvert<Ark_Scroller>(convValue.value().scroller);
        if (optScroller) {
            RefPtr<ScrollControllerBase> positionController = WaterFlowModelStatic::GetOrCreateController(frameNode);
            RefPtr<ScrollProxy> scrollBarProxy = WaterFlowModelStatic::GetOrCreateScrollBarProxy(frameNode);
            auto peerImplPtr = optScroller.value();
            CHECK_NULL_VOID(peerImplPtr);
            peerImplPtr->SetController(positionController);
            peerImplPtr->SetScrollBarProxy(scrollBarProxy);
        }
#ifdef WRONG_GEN_140
        auto optArkSections = Converter::OptConvert<Ark_WaterFlowSections>(convValue.value().sections);
        if (optArkSections) {
            auto peerImplPtr = optArkSections.value();
            CHECK_NULL_VOID(peerImplPtr);
            RefPtr<WaterFlowSections> sections = WaterFlowModelStatic::GetOrCreateWaterFlowSections(frameNode);
            peerImplPtr->SetController(sections);
        }
#endif // WRONG_GEN_140
        auto optArkLayoutMode = Converter::OptConvert<Ark_WaterFlowLayoutMode>(convValue.value().layoutMode);
        if (optArkLayoutMode) {
            auto optlayoutMode = Converter::OptConvert<WaterFlowLayoutMode>(optArkLayoutMode.value());
            if (optlayoutMode) {
                WaterFlowModelStatic::SetLayoutMode(frameNode, optlayoutMode.value());
            }
        }
    }
}
} // WaterFlowInterfaceModifier
namespace WaterFlowAttributeModifier {
template<typename Callback, typename... Args>
double InvokeSnapProvider(const CallbackHelper<Callback>& callback, const WeakPtr<FrameNode>& weakNode,
    int32_t instanceId, Args... args)
{
    constexpr auto invalid = std::numeric_limits<double>::quiet_NaN();
    CHECK_NULL_RETURN(weakNode.Upgrade(), invalid);
    ContainerScope scope(instanceId);
    PipelineContext::SetCallBackNode(weakNode);
    // Public callbacks use vp and vp/s; the shared scroll runtime uses px and px/s.
    auto result = callback.template InvokeWithOptConvertResult<double, Ark_Float64, synthetic_Callback_F64_Void>(
        Converter::ArkValue<Ark_Float64>(Dimension(args).ConvertToVp())...);
    if (!result || !std::isfinite(result.value()) || !weakNode.Upgrade()) {
        return invalid;
    }
    const double resultPx = Dimension(result.value(), DimensionUnit::VP).ConvertToPx();
    // Preserve a finite overflowing target so the shared resolver can clamp it to the scroll range.
    return std::isfinite(resultPx) ? resultPx : std::copysign(std::numeric_limits<double>::max(), resultPx);
}

void SetScrollSnapStrategyImpl(Ark_NativePointer node,
    const Opt_Union_ScrollSnapAlign_ScrollSnapOffsetProviderProxy* value)
{
    auto frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    Converter::VisitUnionPtr(value,
        [frameNode](const Ark_ScrollSnapAlign& align) {
            ScrollSnapStrategy strategy;
            switch (align) {
                case ARK_SCROLL_SNAP_ALIGN_START: strategy.align = ScrollSnapAlign::START; break;
                case ARK_SCROLL_SNAP_ALIGN_CENTER: strategy.align = ScrollSnapAlign::CENTER; break;
                case ARK_SCROLL_SNAP_ALIGN_END: strategy.align = ScrollSnapAlign::END; break;
                default:
                    WaterFlowModelStatic::SetScrollSnapStrategy(frameNode, std::nullopt);
                    return;
            }
            WaterFlowModelStatic::SetScrollSnapStrategy(frameNode, strategy);
        },
        [frameNode](const Ark_ScrollSnapOffsetProviderProxy& provider) {
            if (!provider.calculateApproachOffset.callSync || !provider.calculateSnapOffset.callSync) {
                WaterFlowModelStatic::SetScrollSnapStrategy(frameNode, std::nullopt);
                return;
            }
            const auto weakNode = AceType::WeakClaim(frameNode);
            const auto instanceId = frameNode->GetInstanceId();
            ScrollSnapStrategy strategy;
            strategy.hasProvider = true;
            strategy.calculateApproachOffset =
                [callback = CallbackHelper(provider.calculateApproachOffset), weakNode, instanceId](
                    double velocity, double decayOffset) {
                    return InvokeSnapProvider(callback, weakNode, instanceId, velocity, decayOffset);
                };
            strategy.calculateSnapOffset =
                [callback = CallbackHelper(provider.calculateSnapOffset), weakNode, instanceId](double velocity) {
                    return InvokeSnapProvider(callback, weakNode, instanceId, velocity);
                };
            WaterFlowModelStatic::SetScrollSnapStrategy(frameNode, strategy);
        },
        [frameNode]() { WaterFlowModelStatic::SetScrollSnapStrategy(frameNode, std::nullopt); });
}

void SetColumnsTemplateImpl(Ark_NativePointer node,
                            const Opt_Union_String_ItemFillPolicy* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    Converter::VisitUnionPtr(
        value,
        [frameNode](const Ark_String& value0) {
            auto convValue = Converter::OptConvert<std::string>(value0);
            WaterFlowModelStatic::SetColumnsTemplate(frameNode, convValue);
        },
        [frameNode](const Ark_ItemFillPolicy& value1) {
            auto result = Converter::OptConvert<PresetFillType>(value1).value_or(PresetFillType::BREAKPOINT_DEFAULT);
            if (static_cast<int32_t>(result) < static_cast<int32_t>(PresetFillType::BREAKPOINT_DEFAULT) ||
                static_cast<int32_t>(result) > static_cast<int32_t>(PresetFillType::BREAKPOINT_SM2MD3LG5)) {
                result = PresetFillType::BREAKPOINT_DEFAULT;
            }
            WaterFlowModelStatic::SetItemFillPolicy(frameNode, result);
        },
        [frameNode]() { WaterFlowModelStatic::SetColumnsTemplate(frameNode, std::nullopt); });
}
void SetItemConstraintSizeImpl(Ark_NativePointer node,
                               const Opt_ConstraintSizeOptions* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        WaterFlowModelStatic::ResetItemLayoutConstraint(frameNode);
        return;
    }
    auto minWidth = Converter::OptConvert<CalcLength>(optValue->minWidth);
    WaterFlowModelStatic::SetItemMinWidth(frameNode, minWidth);

    auto minHeight = Converter::OptConvert<CalcLength>(optValue->minHeight);
    WaterFlowModelStatic::SetItemMinHeight(frameNode, minHeight);

    auto maxWidth = Converter::OptConvert<CalcLength>(optValue->maxWidth);
    WaterFlowModelStatic::SetItemMaxWidth(frameNode, maxWidth);

    auto maxHeight = Converter::OptConvert<CalcLength>(optValue->maxHeight);
    WaterFlowModelStatic::SetItemMaxHeight(frameNode, maxHeight);
}
void SetRowsTemplateImpl(Ark_NativePointer node,
                         const Opt_String* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<std::string>(value);
    WaterFlowModelStatic::SetRowsTemplate(frameNode, convValue);
}
void SetColumnsGapImpl(Ark_NativePointer node,
                       const Opt_Length* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<Dimension>(value);
    if (convValue && convValue->Value() < 0.0f) {
        convValue = Dimension(0.0f, convValue->Unit());
    }
    WaterFlowModelStatic::SetColumnsGap(frameNode, convValue);
}
void SetRowsGapImpl(Ark_NativePointer node,
                    const Opt_Length* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<Dimension>(value);
    if (convValue && convValue->Value() < 0.0f) {
        convValue = Dimension(0.0f, convValue->Unit());
    }
    WaterFlowModelStatic::SetRowsGap(frameNode, convValue);
}
void SetLayoutDirectionImpl(Ark_NativePointer node,
                            const Opt_FlexDirection* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<FlexDirection>(value);
    WaterFlowModelStatic::SetLayoutDirection(frameNode, convValue);
}
void SetCachedCount0Impl(Ark_NativePointer node,
                         const Opt_Int32* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<int32_t>(value);
    Validator::ValidateNonNegative(convValue);
    WaterFlowModelStatic::SetCachedCount(frameNode, convValue);
}
void SetSyncLoadImpl(Ark_NativePointer node,
                     const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto convValue = Converter::OptConvertPtr<bool>(value);
    WaterFlowModelStatic::SetSyncLoad(frameNode, convValue.value_or(true));
}
void SetOnScrollFrameBeginImpl(Ark_NativePointer node,
                               const Opt_OnScrollFrameBeginCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        WaterFlowModelStatic::SetOnScrollFrameBegin(frameNode, nullptr);
        return;
    }
    auto onScrollFrameEvent = [callback = CallbackHelper(*optValue)](
        Dimension offset, ScrollState state) -> ScrollFrameResult {
        ScrollFrameResult result;
        Ark_Float64 arkOffset = Converter::ArkValue<Ark_Float64>(offset);
        Ark_ScrollState arkState = Converter::ArkValue<Ark_ScrollState>(state);
        return callback.InvokeWithOptConvertResult<
            ScrollFrameResult, Ark_OnScrollFrameBeginHandlerResult,
            Callback_OnScrollFrameBeginHandlerResult_Void>(arkOffset, arkState)
            .value_or(result);
    };

    WaterFlowModelStatic::SetOnScrollFrameBegin(frameNode, std::move(onScrollFrameEvent));
}
void SetOnScrollIndexImpl(Ark_NativePointer node,
                          const Opt_Callback_I32_I32_Void* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        WaterFlowModelStatic::SetOnScrollIndex(frameNode, nullptr);
        return;
    }
    auto onScrollIndex = [arkCallback = CallbackHelper(*optValue)](const int32_t first, const int32_t last) {
        arkCallback.Invoke(Converter::ArkValue<Ark_Int32>(first), Converter::ArkValue<Ark_Int32>(last));
    };

    WaterFlowModelStatic::SetOnScrollIndex(frameNode, std::move(onScrollIndex));
}
void SetOnWillScrollImpl(Ark_NativePointer node,
                         const Opt_OnWillScrollCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    std::optional<OnWillScrollCallback> arkCallback;
    if (value) {
        arkCallback = Converter::OptConvert<OnWillScrollCallback>(*value);
    }
    if (arkCallback) {
        auto modelCallback = [callback = CallbackHelper(arkCallback.value())]
            (const Dimension& scrollOffset, const ScrollState& scrollState, const ScrollSource& scrollSource) ->
                ScrollFrameResult {
            auto arkScrollOffset = Converter::ArkValue<Ark_Float64>(scrollOffset);
            auto arkScrollState = Converter::ArkValue<Ark_ScrollState>(scrollState);
            auto arkScrollSource = Converter::ArkValue<Ark_ScrollSource>(scrollSource);
            auto resultOpt = callback.InvokeWithOptConvertResult<ScrollFrameResult, Opt_ScrollResult,
                Callback_Opt_ScrollResult_Void>(arkScrollOffset, arkScrollState, arkScrollSource);
            ScrollFrameResult defaultResult { .offset = scrollOffset };
            return resultOpt.value_or(defaultResult);
        };
        ScrollableModelStatic::SetOnWillScroll(frameNode, std::move(modelCallback));
    } else {
        ScrollableModelStatic::SetOnWillScroll(frameNode, nullptr);
    }
}
void SetOnDidScrollImpl(Ark_NativePointer node,
                        const Opt_OnScrollCallback* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto callValue = Converter::GetOptPtr(value);
    if (!callValue.has_value()) {
        ScrollableModelStatic::SetOnDidScroll(frameNode, nullptr);
        return;
    }
    auto onDidScroll = [arkCallback = CallbackHelper(callValue.value())](
        Dimension oIn, ScrollState stateIn) {
            auto state = Converter::ArkValue<Ark_ScrollState>(stateIn);
            auto scrollOffset = Converter::ArkValue<Ark_Float64>(oIn);
            arkCallback.Invoke(scrollOffset, state);
    };
    ScrollableModelStatic::SetOnDidScroll(frameNode, std::move(onDidScroll));
}
void SetScrollPlaceholderImpl(Ark_NativePointer node,
                              const Opt_PlaceholderProvider* value)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto optValue = Converter::GetOptPtr(value);
    if (!optValue) {
        TAG_LOGI(AceLogTag::ACE_SCROLL,
            "WaterFlow scrollPlaceholder: provider cleared, node=%{public}s, id=%{public}d",
            frameNode->GetTag().c_str(), frameNode->GetId());
        WaterFlowModelNG::SetScrollPlaceholder(frameNode, nullptr);
        return;
    }
    TAG_LOGI(AceLogTag::ACE_SCROLL,
        "WaterFlow scrollPlaceholder: provider set, node=%{public}s, id=%{public}d "
        "(placeholders appear only while this WaterFlow scrolls under load)",
        frameNode->GetTag().c_str(), frameNode->GetId());
    // The provider is a synchronous northbound callback: the continuation is
    // invoked on the spot, so the invoke converts into a plain optional result.
    auto provider = [arkCallback = CallbackHelper(*optValue)](
        int32_t index) -> std::optional<ScrollPlaceholderOptions> {
        Ark_Int32 arkIndex = Converter::ArkValue<Ark_Int32>(index);
        auto result = arkCallback.InvokeWithOptConvertResult<ScrollPlaceholderOptions, Opt_PlaceholderOptions,
            Callback_Opt_PlaceholderOptions_Void>(arkIndex);
        return result;
    };
    WaterFlowModelNG::SetScrollPlaceholder(frameNode, std::move(provider));
}
void SetCachedCount1Impl(Ark_NativePointer node,
                         const Opt_Int32* count,
                         const Opt_Boolean* show)
{
    auto frameNode = reinterpret_cast<FrameNode *>(node);
    CHECK_NULL_VOID(frameNode);
    auto countValue = Converter::OptConvertPtr<int32_t>(count);
    auto showValue = Converter::OptConvertPtr<bool>(show);
    WaterFlowModelStatic::SetCachedCount(frameNode, countValue, showValue);
}

void SetSupportEmptyBranchInLazyLoadingImpl(Ark_NativePointer node, const Opt_Boolean* value)
{
    auto frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto enabled = Converter::OptConvertPtr<bool>(value).value_or(false);
    WaterFlowModelStatic::SetSupportEmptyBranchInLazyLoading(frameNode, enabled);
}
void SetEdgeBuilder(Ark_NativePointer node, const Opt_CustomNodeBuilder* builder, bool header)
{
    auto frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    const auto generation = WaterFlowModelStatic::BeginEdgeUpdate(frameNode, header);
    CHECK_NULL_VOID(generation);
    auto optBuilder = Converter::GetOptPtr(builder);
    if (!optBuilder) {
        WaterFlowModelStatic::SetEdge(frameNode, header, nullptr, generation);
        return;
    }
    CallbackHelper(*optBuilder).BuildAsync(
        [weak = AceType::WeakClaim(frameNode), header, generation](const RefPtr<UINode>& content) {
            auto host = weak.Upgrade();
            CHECK_NULL_VOID(host);
            WaterFlowModelStatic::SetEdge(AceType::RawPtr(host), header, content, generation);
        }, node);
}

void SetHeaderImpl(Ark_NativePointer node, const Opt_CustomNodeBuilder* builder)
{
    SetEdgeBuilder(node, builder, true);
}

void SetFooterImpl(Ark_NativePointer node, const Opt_CustomNodeBuilder* builder)
{
    SetEdgeBuilder(node, builder, false);
}

void SetEdgeContent(Ark_NativePointer node,
    const Opt_Union_CustomNodeBuilder_ComponentContentBase* value, bool header)
{
    auto frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto content = Converter::GetOptPtr(value);
    if (!content) {
        SetEdgeBuilder(node, nullptr, header);
        return;
    }
    if (content->selector == 0) {
        auto builder = Converter::ArkValue<Opt_CustomNodeBuilder>(content->value0);
        SetEdgeBuilder(node, &builder, header);
    } else if (content->selector == 1) {
        auto peer = reinterpret_cast<FrameNodePeer*>(content->value1);
        CHECK_NULL_VOID(peer);
        auto pattern = frameNode->GetPattern<WaterFlowPattern>();
        CHECK_NULL_VOID(pattern);
        pattern->SetEdgeContent(header, FrameNodePeer::GetFrameNodeByPeer(peer));
    }
}

void SetHeaderContentImpl(Ark_NativePointer node, const Opt_Union_CustomNodeBuilder_ComponentContentBase* value)
{
    SetEdgeContent(node, value, true);
}

void SetFooterContentImpl(Ark_NativePointer node, const Opt_Union_CustomNodeBuilder_ComponentContentBase* value)
{
    SetEdgeContent(node, value, false);
}

void SetStickyImpl(Ark_NativePointer node, const Opt_StickyStyle* value)
{
    auto frameNode = reinterpret_cast<FrameNode*>(node);
    CHECK_NULL_VOID(frameNode);
    auto opt = Converter::GetOptPtr(value);
    auto style = StickyStyle::NONE;
    if (opt) {
        switch (*opt) {
            case ARK_STICKY_STYLE_HEADER: style = StickyStyle::HEADER; break;
            case ARK_STICKY_STYLE_FOOTER: style = StickyStyle::FOOTER; break;
            case ARK_STICKY_STYLE_BOTH: style = StickyStyle::BOTH; break;
            default: break;
        }
    }
    WaterFlowModelStatic::SetSticky(frameNode, style);
}

} // WaterFlowAttributeModifier
namespace {
// SDK preview builds can still use the table generated before the edge attributes.
template<typename Modifier>
constexpr auto SetEdgeModifiersIfSupported(Modifier& modifier, int)
    -> decltype(modifier.setHeader = WaterFlowAttributeModifier::SetHeaderContentImpl, void())
{
    modifier.setHeader = WaterFlowAttributeModifier::SetHeaderContentImpl;
    modifier.setFooter = WaterFlowAttributeModifier::SetFooterContentImpl;
    modifier.setSticky = WaterFlowAttributeModifier::SetStickyImpl;
}

template<typename Modifier>
constexpr auto SetEdgeModifiersIfSupported(Modifier& modifier, long)
    -> decltype(modifier.setHeader = WaterFlowAttributeModifier::SetHeaderImpl, void())
{
    modifier.setHeader = WaterFlowAttributeModifier::SetHeaderImpl;
    modifier.setFooter = WaterFlowAttributeModifier::SetFooterImpl;
    modifier.setSticky = WaterFlowAttributeModifier::SetStickyImpl;
}

template<typename Modifier>
constexpr void SetEdgeModifiersIfSupported(Modifier&, ...)
{}
} // namespace

const GENERATED_ArkUIWaterFlowModifier* GetWaterFlowStaticModifier()
{
    static constexpr GENERATED_ArkUIWaterFlowModifier ArkUIWaterFlowModifierImpl = [] {
        GENERATED_ArkUIWaterFlowModifier modifier {};
        modifier.construct = WaterFlowModifier::ConstructImpl;
        modifier.setWaterFlowOptions = WaterFlowInterfaceModifier::SetWaterFlowOptionsImpl;
        modifier.setColumnsTemplate = WaterFlowAttributeModifier::SetColumnsTemplateImpl;
        modifier.setItemConstraintSize = WaterFlowAttributeModifier::SetItemConstraintSizeImpl;
        modifier.setRowsTemplate = WaterFlowAttributeModifier::SetRowsTemplateImpl;
        modifier.setColumnsGap = WaterFlowAttributeModifier::SetColumnsGapImpl;
        modifier.setRowsGap = WaterFlowAttributeModifier::SetRowsGapImpl;
        modifier.setLayoutDirection = WaterFlowAttributeModifier::SetLayoutDirectionImpl;
        modifier.setScrollSnapStrategy = WaterFlowAttributeModifier::SetScrollSnapStrategyImpl;
        modifier.setCachedCount0 = WaterFlowAttributeModifier::SetCachedCount0Impl;
        modifier.setSyncLoad = WaterFlowAttributeModifier::SetSyncLoadImpl;
        modifier.setSupportEmptyBranchInLazyLoading =
            WaterFlowAttributeModifier::SetSupportEmptyBranchInLazyLoadingImpl;
        modifier.setOnScrollFrameBegin = WaterFlowAttributeModifier::SetOnScrollFrameBeginImpl;
        modifier.setOnScrollIndex = WaterFlowAttributeModifier::SetOnScrollIndexImpl;
        modifier.setOnWillScroll = WaterFlowAttributeModifier::SetOnWillScrollImpl;
        modifier.setOnDidScroll = WaterFlowAttributeModifier::SetOnDidScrollImpl;
        modifier.setScrollPlaceholder = WaterFlowAttributeModifier::SetScrollPlaceholderImpl;
        modifier.setCachedCount1 = WaterFlowAttributeModifier::SetCachedCount1Impl;
        // The int literal 0 prefers the current union signature. An older CustomNodeBuilder*
        // table selects the long overload, and a table without these fields selects the no-op.
        SetEdgeModifiersIfSupported(modifier, 0);
        return modifier;
    }();
    return &ArkUIWaterFlowModifierImpl;
}

}
