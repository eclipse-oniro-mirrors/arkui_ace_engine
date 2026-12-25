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
#include "core/components_ng/pattern/container_picker/container_picker_pattern.h"
#include "core/components_ng/base/modifier.h"

#include <string_view>

#include <sys/time.h>
#include "container_picker_pattern.h"

#include "core/components_ng/render/drawing.h"
#include "adapter/ohos/entrance/picker/picker_haptic_factory.h"
#include "base/log/dump_log.h"
#include "core/animation/spring_curve.h"
#include "core/animation/evaluator.h"
#include "core/common/resource/resource_object.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components_ng/pattern/container_picker/container_picker_paint_method.h"
#include "core/components_ng/pattern/container_picker/container_picker_text_style.h"
#include "core/components_ng/pattern/container_picker/container_picker_theme.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/property/position_property.h"
#include "core/components_ng/syntax/arkoala_lazy_node.h"
#include "core/components_ng/syntax/lazy_for_each_node.h"
#include "core/components_ng/syntax/repeat_virtual_scroll_2_node.h"
#include "core/components_ng/syntax/repeat_virtual_scroll_node.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/components/common/properties/text_style.h"

namespace OHOS::Ace::NG {
namespace {
constexpr std::string_view CONTAINER_PICKER_DRAG_SCENE = "container_picker_drag_scene";
constexpr double MOVE_THRESHOLD = 2.0;
constexpr float SPRING_DURATION = 600.0f;
constexpr float SPRING_CURVE_VELOCITY = 0.0f;
constexpr float SPRING_CURVE_MASS = 1.0f;
constexpr float SPRING_CURVE_STIFFNESS = 20.0f;
constexpr float SPRING_CURVE_DAMPING = 10.0f;
constexpr float DEFAULT_SPRING_RESPONSE = 0.416f;
constexpr float DEFAULT_SPRING_DAMP = 0.99f;
constexpr float MIN_TIME = 1.0f;
constexpr float POSITIVE = 1.0f;
constexpr float NEGATIVE = -1.0f;
constexpr float PICKER_SPEED_TH = 0.25f;
constexpr int32_t VELOCITY_TRANS = 1000;
constexpr int32_t DEFAULT_FONT_SIZE = 20;
constexpr int32_t CLICK_ANIMATION_DURATION = 300;
constexpr int32_t DELTA_INDEX_1 = 1;
constexpr int32_t DELTA_INDEX_2 = 2;
constexpr int32_t DELTA_INDEX_3 = 3;
constexpr uint32_t CUSTOM_SPRING_ANIMATION_DURATION = 1000;
constexpr double FONT_SIZE_PERCENT = 1.0;
constexpr double FONT_WEIGHT_THRESHOLD = 0.5;
} // namespace

ContainerPickerPattern::~ContainerPickerPattern() = default;
void ContainerPickerPattern::SyncPickerParamsFromLayout()
{
    constexpr float DEFAULT_DISPLAY_COUNT =
        static_cast<float>(ContainerPickerUtils::DEFAULT_DISPLAYED_ITEM_COUNT);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto props = host->GetLayoutProperty<ContainerPickerLayoutProperty>();
    CHECK_NULL_VOID(props);
    if (props->HasDisplayedItemCount()) {
        displayCount_ = ContainerPickerUtils::NormalizeDisplayedItemCount(props->GetDisplayedItemCount().value());
    } else {
        displayCount_ = ContainerPickerUtils::DEFAULT_DISPLAYED_ITEM_COUNT;
    }
    Dimension itemDim = PICKER_ITEM_HEIGHT;
    if (props->HasItemHeight()) {
        itemDim = ContainerPickerUtils::ValidatePickerItemHeight(props->GetItemHeight().value());
    } else {
        itemDim = ContainerPickerUtils::ValidatePickerItemHeight(PICKER_ITEM_HEIGHT);
    }
    pickerItemHeight_ = static_cast<float>(itemDim.ConvertToPx());
    const float totalHeight = static_cast<float>(displayCount_) * pickerItemHeight_;
    pickerHeightBeforeRotate_ = totalHeight;
    const float defaultPickerHeight = static_cast<float>(PICKER_DEFAULT_HEIGHT.ConvertToPx());
    const float defaultItemHeight = static_cast<float>(PICKER_ITEM_HEIGHT.ConvertToPx());
    const float fixedHeightScale =
        NearZero(defaultItemHeight) ? 1.0f : defaultPickerHeight / (DEFAULT_DISPLAY_COUNT * defaultItemHeight);
    // Default host height tracks totalHeight with fixed wheel scaling to avoid clipping when displayCount changes.
    pickerDefaultHeight_ = totalHeight * fixedHeightScale;
    const float baseItemPx = static_cast<float>(Dimension(40, DimensionUnit::VP).ConvertToPx());
    const float scale = NearZero(baseItemPx) ? 1.0f : pickerItemHeight_ / baseItemPx;
    firstAdjacentItemHeight_ = static_cast<float>(FIRST_ADJACENT_ITEM_HEIGHT.ConvertToPx()) * scale;
    secondAdjacentItemHeight_ = static_cast<float>(SECOND_ADJACENT_ITEM_HEIGHT.ConvertToPx()) * scale;
    thirdAdjacentItemHeight_ = static_cast<float>(THIRD_ADJACENT_ITEM_HEIGHT.ConvertToPx()) * scale;
}

RefPtr<LayoutAlgorithm> ContainerPickerPattern::CreateLayoutAlgorithm()
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, nullptr);
    ACE_UINODE_TRACE(host);
    
    // Sync selectedIndex from LayoutProperty when item count changes
    auto props = host->GetLayoutProperty<ContainerPickerLayoutProperty>();
    int32_t prevTotalCount = totalItemCount_;
    totalItemCount_ = GetRealTotalItemCount();
    if (props && props->HasSelectedIndex() && prevTotalCount > 0 && prevTotalCount != totalItemCount_) {
        selectedIndex_ = props->GetSelectedIndex().value();
    }
    
    SyncPickerParamsFromLayout();
    auto layoutAlgorithm = MakeRefPtr<ContainerPickerLayoutAlgorithm>();
    CHECK_NULL_RETURN(layoutAlgorithm, nullptr);
    isLoop_ = IsLoop();

    layoutAlgorithm->SetTotalItemCount(totalItemCount_);
    layoutAlgorithm->SetPrevTotalItemCount(prevTotalItemCount_);
    layoutAlgorithm->SetCurrentDelta(currentDelta_);

    layoutAlgorithm->SetSelectedIndex(selectedIndex_);
    layoutAlgorithm->SetItemPosition(itemPosition_);
    layoutAlgorithm->SetContentMainSize(contentMainSize_);
    layoutAlgorithm->SetHeight(height_);
    layoutAlgorithm->SetPickerHeight(pickerDefaultHeight_);
    layoutAlgorithm->SetItemHeight(pickerItemHeight_);
    layoutAlgorithm->SetPickerHeightBeforeRotate(pickerHeightBeforeRotate_);
    layoutAlgorithm->SetDisplayedItemCount(displayCount_);
    layoutAlgorithm->SetIsLoop(isLoop_);
    return layoutAlgorithm;
}

RefPtr<NodePaintMethod> ContainerPickerPattern::CreateNodePaintMethod()
{
    const auto props = GetLayoutProperty<ContainerPickerLayoutProperty>();
    CHECK_NULL_RETURN(props, nullptr);
    auto safeAreaPaddingProperty = props->GetOrCreateSafeAreaPadding();
    auto host = GetHost();
    ACE_UINODE_TRACE(host);
    auto paint = MakeRefPtr<ContainerPickerPaintMethod>();
    paint->SetSafeAreaPadding(safeAreaPaddingProperty);
    return paint;
}

PaddingPropertyF ContainerPickerPattern::CustomizeSafeAreaPadding(PaddingPropertyF safeAreaPadding, bool needRotate)
{
    if (!needRotate) {
        safeAreaPadding.top = std::nullopt;
        safeAreaPadding.bottom = std::nullopt;
    } else {
        safeAreaPadding.left = std::nullopt;
        safeAreaPadding.right = std::nullopt;
    }
    return safeAreaPadding;
}

bool ContainerPickerPattern::AccumulatingTerminateHelper(
    RectF& adjustingRect, ExpandEdges& totalExpand, bool fromSelf, LayoutSafeAreaType ignoreType)
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    if (host->IsScrollableAxisInsensitive()) {
        return false;
    }
    auto expandFromPicker =
        host->GetAccumulatedSafeAreaExpand(false, { .type = ignoreType, .edges = LAYOUT_SAFE_AREA_EDGE_HORIZONTAL });
    auto geometryNode = host->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, false);
    auto frameRect = geometryNode->GetFrameRect();
    totalExpand = totalExpand.Plus(AdjacentExpandToRect(adjustingRect, expandFromPicker, frameRect));
    return true;
}

bool ContainerPickerPattern::OnDirtyLayoutWrapperSwap(const RefPtr<LayoutWrapper>& dirty, const DirtySwapConfig& config)
{
    if (config.skipMeasure && config.skipLayout && !isNeedPlayInertialAnimation_) {
        return false;
    }

    currentDelta_ = 0.0f;
    auto layoutAlgorithmWrapper = dirty->GetLayoutAlgorithm();
    CHECK_NULL_RETURN(layoutAlgorithmWrapper, false);
    auto pickerAlgorithm = DynamicCast<ContainerPickerLayoutAlgorithm>(layoutAlgorithmWrapper->GetLayoutAlgorithm());
    CHECK_NULL_RETURN(pickerAlgorithm, false);
    GetLayoutProperties(pickerAlgorithm);
    if (!isDragging_ && !isAnimationRunning_) {
        SetDefaultTextStyle(false);
    }
    FireChangeEvent();
    PostIdleTask(GetHost());
    if (!isDragging_ && !isAnimationRunning_) {
        SetSelectedTextStyle(false);
    }
    HandleTargetIndex();

    if (isNeedPlayInertialAnimation_) {
        PlayInertialAnimation();
    }

    if (isModified_) {
        isModified_ = false;
        return true;
    } else {
        return false;
    }
}

float ContainerPickerPattern::ShortestDistanceBetweenCurrentAndTarget(int32_t targetIndex)
{
    if (totalItemCount_ <= 0) {
        return 0.0;
    }
    if (!isLoop_) {
        auto deltaIndex = targetIndex - selectedIndex_;
        return pickerItemHeight_ * deltaIndex;
    }
    float currentOffsetFromMiddle = CalculateMiddleLineOffset();
    auto downDelta = (targetIndex - selectedIndex_ + totalItemCount_) % totalItemCount_;
    auto upDelta = (selectedIndex_ - targetIndex + totalItemCount_) % totalItemCount_;
    return downDelta <= upDelta ? downDelta * pickerItemHeight_ + currentOffsetFromMiddle
                                : upDelta * pickerItemHeight_ * NEGATIVE - currentOffsetFromMiddle;
}

void ContainerPickerPattern::HandleTargetIndex()
{
    if (!targetIndex_.has_value()) {
        return;
    }
    if (targetIndex_.value() == selectedIndex_) {
        targetIndex_.reset();
        return;
    }
    if (isAnimationRunning_) {
        return;
    }
    PlayTargetAnimation();
}

void ContainerPickerPattern::PostIdleTask(const RefPtr<FrameNode>& frameNode)
{
    if (offScreenItemsIndex_.empty()) {
        return;
    }
    auto pipelineContext = GetContext();
    CHECK_NULL_VOID(pipelineContext);
    pipelineContext->AddPredictTask(
        [weak = WeakClaim(RawPtr(frameNode))](int64_t deadline, bool canUseLongPredictTask) {
            auto frameNode = weak.Upgrade();
            CHECK_NULL_VOID(frameNode);
            auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
            CHECK_NULL_VOID(pattern);
            if (!canUseLongPredictTask || !pattern->GetRequestLongPredict()) {
                pattern->PostIdleTask(frameNode);
                return;
            }
            auto offScreenItemsIndex = pattern->GetOffScreenItems();
            for (auto it = offScreenItemsIndex.begin(); it != offScreenItemsIndex.end();) {
                if (GetSysTimestamp() > deadline) {
                    break;
                }
                ACE_SCOPED_TRACE("Picker cached self index: %d", *it);
                auto wrapper = frameNode->GetOrCreateChildByIndex(*it, false, true);
                if (!wrapper) {
                    it = offScreenItemsIndex.erase(it);
                    continue;
                }
                auto childNode = wrapper->GetHostNode();
                if (childNode && childNode->GetGeometryNode()) {
                    childNode->GetGeometryNode()->SetParentLayoutConstraint(pattern->GetLayoutConstraint());
                    FrameNode::ProcessOffscreenNode(childNode);
                }
                it = offScreenItemsIndex.erase(it);
            }
            pattern->SetOffScreenItems(offScreenItemsIndex);
            if (!offScreenItemsIndex.empty()) {
                pattern->PostIdleTask(frameNode);
            }
        });
}

void ContainerPickerPattern::GetLayoutProperties(const RefPtr<ContainerPickerLayoutAlgorithm>& algo)
{
    CHECK_NULL_VOID(algo);
    layoutConstraint_ = algo->GetLayoutConstraint();
    itemPosition_ = std::move(algo->GetItemPosition());
    // Layout has applied the scroll offset into itemPosition_, so reset the accumulated delta
    // to avoid double-counting in proximity calculation.
    mainDeltaSum_ = 0.0f;
    currentOffset_ -= algo->GetCurrentOffset();
    offScreenItemsIndex_ = algo->GetOffScreenItems();
    contentMainSize_ = algo->GetContentMainSize();
    height_ = algo->GetHeight();
    topPadding_ = algo->GetTopPadding();
    crossMatchChild_ = algo->IsCrossMatchChild();
    prevTotalItemCount_ = algo->GetTotalItemCount();
    auto contentCrossSize = algo->GetContentCrossSize();
    if (!NearEqual(contentCrossSize, contentCrossSize_)) {
        contentCrossSize_ = contentCrossSize;
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        host->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
    }
}

void ContainerPickerPattern::OnAttachToFrameNode()
{
    CreateScrollProperty();
    UpdatePanEvent();
    UpdateClipEdge();
    InitDefaultParams();
    InitAreaChangeEvent();
}

void ContainerPickerPattern::OnModifyDone()
{
    Pattern::OnModifyDone();
    InitMouseAndPressEvent();
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    SyncPickerParamsFromLayout();
    containerPickerId_ = host->GetId();
    totalItemCount_ = GetRealTotalItemCount();
    isLoop_ = IsLoop();
    SetLazyLoadIsLoop();
    SetLazyForEachLongPredict(requestLongPredict_);
    InitOrRefreshHapticController();
    SetAccessibilityAction();
    InitDisabled();

    auto focusHub = host->GetOrCreateFocusHub();
    CHECK_NULL_VOID(focusHub);
    InitOnKeyEvent(focusHub);

    host->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
    PickerMarkDirty();
}

int32_t ContainerPickerPattern::GetRealTotalItemCount() const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, 0);
    auto targetNode = FindLazyForEachNode(host);
    if (targetNode.has_value() && targetNode.value()) {
        return targetNode.value()->FrameCount();
    }
    return host->TotalChildCount();
}

void ContainerPickerPattern::SetLazyForEachLongPredict(bool useLazyLoad) const
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto targetNode = FindLazyForEachNode(host);
    if (targetNode.has_value()) {
        auto lazyForEachNode = AceType::DynamicCast<LazyForEachNode>(targetNode.value());
        CHECK_NULL_VOID(lazyForEachNode);
        lazyForEachNode->SetRequestLongPredict(useLazyLoad);
    }
}

void ContainerPickerPattern::SetLazyLoadIsLoop() const
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto targetNode = FindLazyForEachNode(host);
    if (targetNode.has_value()) {
        auto isLoop = IsLoop();
        auto lazyForEachNode = AceType::DynamicCast<LazyForEachNode>(targetNode.value());
        if (lazyForEachNode) {
            lazyForEachNode->SetIsLoop(isLoop);
        }
        auto repeatVirtualNode = AceType::DynamicCast<RepeatVirtualScrollNode>(targetNode.value());
        if (repeatVirtualNode) {
            repeatVirtualNode->SetIsLoop(isLoop);
        }
        auto repeatVirtualNode2 = AceType::DynamicCast<RepeatVirtualScroll2Node>(targetNode.value());
        if (repeatVirtualNode2) {
            repeatVirtualNode2->SetIsLoop(isLoop);
        }
        auto arkoalaLazyNode = AceType::DynamicCast<ArkoalaLazyNode>(targetNode.value());
        if (arkoalaLazyNode) {
            arkoalaLazyNode->SetIsLoop(isLoop);
        }
    }
}

std::optional<RefPtr<UINode>> ContainerPickerPattern::FindLazyForEachNode(
    RefPtr<UINode> baseNode, bool isSelfNode) const
{
    CHECK_NULL_RETURN(baseNode, std::nullopt);
    if (AceType::DynamicCast<LazyForEachNode>(baseNode)) {
        return baseNode;
    }
    if (AceType::DynamicCast<RepeatVirtualScrollNode>(baseNode)) {
        return baseNode;
    }
    if (AceType::DynamicCast<RepeatVirtualScroll2Node>(baseNode)) {
        return baseNode;
    }
    if (AceType::DynamicCast<ArkoalaLazyNode>(baseNode)) {
        return baseNode;
    }
    if (!isSelfNode && AceType::DynamicCast<FrameNode>(baseNode)) {
        return std::nullopt;
    }
    auto children = baseNode->GetChildren();
    for (const auto& child : children) {
        auto targetNode = FindLazyForEachNode(child, false);
        if (targetNode.has_value()) {
            return targetNode;
        }
    }
    return std::nullopt;
}

void ContainerPickerPattern::InitDisabled()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto eventHub = host->GetEventHub<EventHub>();
    CHECK_NULL_VOID(eventHub);
    auto renderContext = host->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    if (!eventHub->IsEnabled()) {
        renderContext->UpdateOpacity(DISABLE_ALPHA);
    } else {
        renderContext->UpdateOpacity(1.0);
    }
    host->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
}

void ContainerPickerPattern::FireChangeEvent()
{
    auto currentMiddleItem =
        ContainerPickerUtils::CalcCurrentMiddleItem(itemPosition_, height_, totalItemCount_, isLoop_);
    auto newSelectedIndex = currentMiddleItem.first;
    if (newSelectedIndex != selectedIndex_) {
        selectedIndex_ = newSelectedIndex;
        auto pickerEventHub = GetEventHub<ContainerPickerEventHub>();
        CHECK_NULL_VOID(pickerEventHub);
        pickerEventHub->FireChangeEvent(selectedIndex_);
        distancePercent_ = 0.0;
        if (!isDragging_ && !isAnimationRunning_) {
            SetSelectedTextStyle(false);
        }
    }
}

void ContainerPickerPattern::FireScrollStopEvent()
{
    auto pickerEventHub = GetEventHub<ContainerPickerEventHub>();
    CHECK_NULL_VOID(pickerEventHub);
    if (animationBreak_) {
        return;
    }
    pickerEventHub->FireScrollStopEvent(selectedIndex_);
}

void ContainerPickerPattern::FireAnimationEndEvent()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto accessibilityProperty = host->GetAccessibilityProperty<AccessibilityProperty>();
    CHECK_NULL_VOID(accessibilityProperty);
    accessibilityProperty->SetUserTextValue(GetTextOfCurrentChild());
    accessibilityProperty->SetAccessibilityText(GetTextOfCurrentChild());
    host->OnAccessibilityEvent(AccessibilityEventType::TEXT_CHANGE);
    FireScrollStopEvent();
    ForceResetWithoutAnimation();
    // Items scrolled into the visible window while the animation was running never got the picker
    // default text style (OnDirtyLayoutWrapperSwap skips SetDefaultTextStyle during that time).
    // Re-apply the default font size/color so those items match the other options.
    // Must run BEFORE SetSelectedTextStyle: its restore-default-color branch overwrites any
    // non-theme color with the default one, undoing the just-applied selected color for a frame.
    SetDefaultTextStyle(false);
    SetSelectedTextStyle(false);
}

void ContainerPickerPattern::UpdateClipEdge()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto renderContext = host->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    renderContext->UpdateClipEdge(true);
}

bool ContainerPickerPattern::IsLoop() const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    if (displayCount_ >= totalItemCount_) {
        return false;
    }
    auto props = GetLayoutProperty<ContainerPickerLayoutProperty>();
    CHECK_NULL_RETURN(props, true);
    return props->GetCanLoopValue(true);
}

void ContainerPickerPattern::SetDefaultTextStyle(bool isUpdateTextStyle)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto theme = host->GetTheme<ContainerPickerTheme>(true);
    CHECK_NULL_VOID(theme);
    Color defaultColor = theme->GetFontColor();
    for (const auto& item : itemPosition_) {
        auto index = ContainerPickerUtils::GetLoopIndex(item.first, totalItemCount_);
        auto child = DynamicCast<FrameNode>(host->GetOrCreateChildByIndex(index));
        if (isUpdateTextStyle) {
            UpdateDefaultTextStyle(child, defaultColor);
        } else {
            // Order contract: callers must run SetSelectedTextStyle after this so the center item
            // regains the selected style in the same pass. SetSelectedTextStyle re-styles the
            // center item; styling it here as well would flip the color every pass and cause
            // an endless layout<->dirty loop.
            if (index == selectedIndex_ && HasSelectedTextStyle()) {
                continue;
            }
            SetDefaultTextStyle(child, defaultColor);
        }
    }
}

void ContainerPickerPattern::SetDefaultTextStyle(RefPtr<FrameNode> node, Color defaultColor)
{
    CHECK_NULL_VOID(node);
    if (node->GetTag() == V2::TEXT_ETS_TAG) {
        auto textLayoutProperty = node->GetLayoutProperty<TextLayoutProperty>();
        CHECK_NULL_VOID(textLayoutProperty);
        // Do not force the default font size when the user configured adaptive font sizes
        // (min/max font size without an explicit font size): an explicit value diables
        // the adaptive layout and clips the text (e.g. single truncated line).
        if (!textLayoutProperty->GetFontSize().has_value() &&
            !textLayoutProperty->GetAdaptMinFontSize().has_value() &&
            !textLayoutProperty->GetAdaptMaxFontSize().has_value()) {
            textLayoutProperty->UpdateFontSize(Dimension(DEFAULT_FONT_SIZE, DimensionUnit::FP));
            isModified_ = true;
        }
        if (!textLayoutProperty->GetTextColor().has_value()) {
            textLayoutProperty->UpdateTextColor(defaultColor);
            isModified_ = true;
            isUseDefaultFontColor_ = true;
        } else if (textLayoutProperty->GetTextColor().value() != defaultColor && isUseDefaultFontColor_) {
            if (node->GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWENTY_SIX)) {
                textLayoutProperty->UpdateTextColor(defaultColor);
                isModified_ = true;
            }
        }

        if (isModified_) {
            node->MarkModifyDone();
            node->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        }
    } else {
        auto& children = node->GetChildren();
        for (const auto& child : children) {
            if (!child) {
                continue;
            }
            auto childNode = DynamicCast<FrameNode>(child);
            SetDefaultTextStyle(childNode, defaultColor);
        }
    }
}

void ContainerPickerPattern::UpdateDefaultTextStyle(RefPtr<FrameNode> node, Color defaultColor)
{
    CHECK_NULL_VOID(node);
    if (node->GetTag() == V2::TEXT_ETS_TAG) {
        auto textLayoutProperty = node->GetLayoutProperty<TextLayoutProperty>();
        CHECK_NULL_VOID(textLayoutProperty);
        bool colorUpdated = false;
        if (isUseDefaultFontColor_) {
            if (!textLayoutProperty->HasTextColor() ||
                textLayoutProperty->GetTextColor().value() != defaultColor) {
                    textLayoutProperty->UpdateTextColor(defaultColor);
                    colorUpdated = true;
                }
        } else if (textLayoutProperty->HasTextColor() &&
                   textLayoutProperty->GetTextColor().value() == cachedThemeFontColor_ &&
                   cachedThemeFontColor_ != defaultColor) {
            textLayoutProperty->UpdateTextColor(defaultColor);
            colorUpdated = true;
        }
        if (colorUpdated) {
            // The theme-scope update path (OnThemeScopeUpdate) only marks the picker node with
            // PROPERTY_UPDATE_RENDER, which never rebuilds the text render style (TextStyle).
            // Re-sync the text node explicity, otherwise it keeps rendering the previous
            // color-mode font color (e.g. light text on a light background, invisibe).
            node->MarkModifyDone();
            node->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        }
    } else {
        auto& children = node->GetChildren();
        for (const auto& child : children) {
            if (!child) {
                continue;
            }
            auto childNode = DynamicCast<FrameNode>(child);
            UpdateDefaultTextStyle(childNode, defaultColor);
        }
    }
}

RefPtr<FrameNode> ContainerPickerPattern::FindTextNode(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_RETURN(node, nullptr);
    if (node->GetTag() == V2::TEXT_ETS_TAG) {
        return node;
    }
    for (const auto& child : node->GetChildren()) {
        if (!child) {
            continue;
        }
        auto found = FindTextNode(DynamicCast<FrameNode>(child));
        if (found) {
            return found;
        }
    }
    return nullptr;
}

Dimension ContainerPickerPattern::LinearFontSize(
    const Dimension& startFontSize, const Dimension& endFontSize, double percent)
{
    Dimension start = startFontSize;
    Dimension end = endFontSize;
    if (start.Unit() == DimensionUnit::LPX) {
        start = Dimension(start.ConvertToPx());
    }
    if (end.Unit() == DimensionUnit::LPX) {
        end = Dimension(end.ConvertToPx());
    }
    if (percent > FONT_SIZE_PERCENT) {
        return start + (end - start);
    }
    return start + (end - start) * percent;
}

FontWeight ContainerPickerPattern::LinearFontWeight(FontWeight start, FontWeight end, double percent)
{
    int startNum = static_cast<int>(ConvertFontWeight(start));
    int endNum = static_cast<int>(ConvertFontWeight(end));
    double result = static_cast<double>(startNum) +
        (static_cast<double>(endNum) - static_cast<double>(startNum)) * percent;
    return static_cast<FontWeight>(static_cast<int>(std::round(result)));
}

void ContainerPickerPattern::ApplyTextStyleToItem(const RefPtr<FrameNode>& node, bool isSelected)
{
    CHECK_NULL_VOID(node);
    auto textNode = FindTextNode(node);
    CHECK_NULL_VOID(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    CHECK_NULL_VOID(textLayoutProperty);
    if (isSelected && HasSelectedTextStyle()) {
        if (selectedTextStyle_.fontSize.has_value() && selectedTextStyle_.fontSize->IsValid()) {
            textLayoutProperty->UpdateFontSize(selectedTextStyle_.fontSize.value());
            isModified_ = true;
        }
        if (selectedTextStyle_.textColor.has_value()) {
            textLayoutProperty->UpdateTextColor(selectedTextStyle_.textColor.value());
            isModified_ = true;
        }
        if (selectedTextStyle_.fontWeight.has_value()) {
            textLayoutProperty->UpdateFontWeight(selectedTextStyle_.fontWeight.value());
            isModified_ = true;
        }
    }
    if (isModified_) {
        textNode->MarkModifyDone();
        textNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
}

void ContainerPickerPattern::AddAnimationTextProperties(
    int32_t currentIndex, const RefPtr<TextLayoutProperty>& textLayoutProperty)
{
    CHECK_NULL_VOID(textLayoutProperty);
    ContainerPickerTextProperties properties;
    if (textLayoutProperty->HasFontSize()) {
        properties.fontSize = textLayoutProperty->GetFontSize().value();
    } else {
        properties.fontSize = Dimension(DEFAULT_FONT_SIZE, DimensionUnit::FP);
    }
    if (textLayoutProperty->HasTextColor()) {
        properties.currentColor = textLayoutProperty->GetTextColor().value();
    }
    if (textLayoutProperty->HasFontWeight()) {
        properties.fontWeight = textLayoutProperty->GetFontWeight().value();
    }
    if (currentIndex > 0 && static_cast<size_t>(currentIndex) <= animationProperties_.size()) {
        properties.upFontSize = animationProperties_[currentIndex - 1].fontSize;
        properties.upColor = animationProperties_[currentIndex - 1].currentColor;
        properties.upFontWeight = animationProperties_[currentIndex - 1].fontWeight;
        animationProperties_[currentIndex - 1].downFontSize = properties.fontSize;
        animationProperties_[currentIndex - 1].downColor = properties.currentColor;
        animationProperties_[currentIndex - 1].downFontWeight = properties.fontWeight;
    }
    animationProperties_.emplace_back(properties);
}

void ContainerPickerPattern::UpdateSingleItemTextLinear(
    const ContainerPickerUtils::PositionMap::value_type& item,
    const RefPtr<FrameNode>& host, const Color& defaultColor, const Dimension& defaultSize,
    const Dimension& selectedSize, const Color& selectedColor,
    float containerCenter, float threshold, const RefPtr<LinearEvaluator<Color>>& evaluator)
{
    auto index = ContainerPickerUtils::GetLoopIndex(item.first, totalItemCount_);
    auto child = DynamicCast<FrameNode>(host->GetOrCreateChildByIndex(index));
    auto textNode = FindTextNode(child);
    if (!textNode) {
        return;
    }
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    if (!textLayoutProperty) {
        return;
    }
    float itemCenter = (item.second.startPos + item.second.endPos) / 2.0f
        - static_cast<float>(mainDeltaSum_);
    float distance = std::abs(itemCenter - containerCenter);
    // Identity + tent curve: the would-be selection (selectedIndex_, kept in sync with the
    // geometric middle item by FireChangeEvent) is held ar the full selected style, matching
    // TextPicker whose center option is always full selected; all other options use a linear
    // tent over one item height so a light in-place swipe only grades the neighbours slightly
    // (max ~0.4) instead of flashing them to (nearly) full selected style.
    // The step at the selection flip (leaving 1 -> ~0.5, entering ~0.5 -> 1) happens once at
    // the middle-item change - the same instant TextPicker swaps its center content.
    double t = 1.0;
    if (index != selectedIndex_) {
        t = 1.0 - static_cast<double>(distance) / static_cast<double>(threshold);
        if (t < 0.0) {
            t = 0.0;
        } else if (t > 1.0) {
            t = 1.0;
        }
    }
    auto prevFontSize = textLayoutProperty->GetFontSize();
    auto prevTextColor = textLayoutProperty->GetTextColor();
    auto prevFontWeight = textLayoutProperty->GetFontWeight();
    Dimension itemSize = defaultSize;
    Color itemColor = defaultColor;
    auto it = originalItemStyle_.find(index);
    if (it != originalItemStyle_.end()) {
        itemSize = it->second.fontSize;
        itemColor = it->second.currentColor;
    }
    // When selectedTextStyle sets to no fontSize, the selected item keeps its own original size
    // (ApplyCenterItemSelectedStyle only applies fields the user configured). Interpolating
    // toward the picker default (20fp) instead would grow a smaller item during the snap
    // animation and shrink it back when the end pass restores the original size.
    Dimension itemSelectedSize = selectedTextStyle_.fontSize.has_value() ? selectedSize : itemSize;
    Dimension updateSize = LinearFontSize(itemSize, itemSelectedSize, t);
    textLayoutProperty->UpdateFontSize(updateSize);
    Color updateColor = evaluator->Evaluate(itemColor, selectedColor, static_cast<float>(t));
    textLayoutProperty->UpdateTextColor(updateColor);
    if (selectedTextStyle_.fontWeight.has_value()) {
        FontWeight defaultWeight = (it != originalItemStyle_.end()) ? it->second.fontWeight : FontWeight::REGULAR;
        FontWeight updateWeight = LinearFontWeight(defaultWeight, selectedTextStyle_.fontWeight.value(), t);
        textLayoutProperty->UpdateFontWeight(updateWeight);
    }
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    UpdateTextNodeFontColor(textNode, updateColor);
    // Same as SetSelectedTextStyle: layout property writes must be re-synced to the
    // text render style, otherwise the interpolated size/color/weight of this frame
    // keeps rendering with the style built before the update (visual flicker).
    if (textLayoutProperty->GetFontSize() != prevFontSize ||
        textLayoutProperty->GetTextColor() != prevTextColor ||
        textLayoutProperty->GetFontWeight() != prevFontWeight) {
        textNode->MarkModifyDone();
        textNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
}

void ContainerPickerPattern::UpdateTextPropertiesLinear(bool isDown, double scale)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (!HasSelectedTextStyle() || itemPosition_.empty()) {
        return;
    }
    auto theme = host->GetTheme<ContainerPickerTheme>(true);
    Color defaultColor = theme ? theme->GetFontColor() : Color::BLACK;
    Dimension defaultSize(DEFAULT_FONT_SIZE, DimensionUnit::FP);
    Dimension selectedSize = selectedTextStyle_.fontSize.value_or(defaultSize);
    Color selectedColor = selectedTextStyle_.textColor.value_or(defaultColor);
    float containerCenter = height_ / 2.0f + topPadding_;
    float threshold = pickerItemHeight_ > 0 ? pickerItemHeight_ : 1.0f;
    auto colorEvaluator = AceType::MakeRefPtr<LinearEvaluator<Color>>();
    for (const auto& item : itemPosition_) {
        UpdateSingleItemTextLinear(item, host, defaultColor, defaultSize,
            selectedSize, selectedColor, containerCenter, threshold, colorEvaluator);
    }
}

void ContainerPickerPattern::TextPropertiesLinearAnimation(
    const RefPtr<TextLayoutProperty>& textLayoutProperty, int32_t index, int32_t showCount,
    bool isDown, double scale)
{
    CHECK_NULL_VOID(textLayoutProperty);
    if (index < 0 || static_cast<uint32_t>(index) >= animationProperties_.size()) {
        return;
    }
    Dimension startFontSize = animationProperties_[index].fontSize;
    Color startColor = animationProperties_[index].currentColor;
    if ((!index && isDown) || ((index == showCount - 1) && !isDown)) {
        textLayoutProperty->UpdateFontSize(startFontSize);
        textLayoutProperty->UpdateTextColor(startColor);
        return;
    }
    Dimension endFontSize;
    Color endColor;
    if (!isDown) {
        endFontSize = animationProperties_[index].downFontSize;
        endColor = animationProperties_[index].downColor;
        if (scale >= FONT_WEIGHT_THRESHOLD) {
            textLayoutProperty->UpdateFontWeight(animationProperties_[index].downFontWeight);
        }
    } else {
        endFontSize = animationProperties_[index].upFontSize;
        endColor = animationProperties_[index].upColor;
        if (scale >= FONT_WEIGHT_THRESHOLD) {
            textLayoutProperty->UpdateFontWeight(animationProperties_[index].upFontWeight);
        }
    }
    Dimension updateSize = LinearFontSize(startFontSize, endFontSize, distancePercent_);
    textLayoutProperty->UpdateFontSize(updateSize);
    auto colorEvaluator = AceType::MakeRefPtr<LinearEvaluator<Color>>();
    Color updateColor = colorEvaluator->Evaluate(startColor, endColor, static_cast<float>(distancePercent_));
    textLayoutProperty->UpdateTextColor(updateColor);
    if (scale < FONT_WEIGHT_THRESHOLD) {
        textLayoutProperty->UpdateFontWeight(animationProperties_[index].fontWeight);
    }
}

void ContainerPickerPattern::FlushAnimationTextProperties(bool isDown)
{
    if (animationProperties_.empty()) {
        return;
    }
    if (isDown) {
        if (animationProperties_.size() > 1) {
            animationProperties_.erase(animationProperties_.begin());
        }
    } else {
        ContainerPickerTextProperties properties;
        if (!animationProperties_.empty()) {
            properties.fontSize = animationProperties_.front().fontSize;
            properties.currentColor = animationProperties_.front().currentColor;
        }
        animationProperties_.insert(animationProperties_.begin(), properties);
    }
}

void ContainerPickerPattern::UpdateScrollTextAnimation(double delta)
{
    if (!HasSelectedTextStyle() || pickerItemHeight_ <= 0) {
        return;
    }
    double shift = static_cast<double>(pickerItemHeight_);
    // Use accumulated drag delta so the interpolation covers a full item span (0 -> 1 -> 0).
    double remainder = std::fmod(std::abs(static_cast<double>(mainDeltaSum_)), shift);
    distancePercent_ = remainder / shift;
    bool isDown = LessNotEqual(delta, 0.0);
    UpdateTextPropertiesLinear(isDown, distancePercent_);
}

void ContainerPickerPattern::CacheOriginalItemStyle(int32_t index,
    const RefPtr<TextLayoutProperty>& textLayoutProperty, const Dimension& defaultSize, const Color& defaultColor,
    int32_t nodeId)
{
    auto cachedIt = originalItemStyle_.find(index);
    if (cachedIt != originalItemStyle_.end()) {
        if (textLayoutProperty && nodeId >= 0 && cachedIt->second.nodeId >= 0 &&
            cachedIt->second.nodeId != nodeId) {
            // The item under this loop index was rebuit (content switch): the cached style
            // belongs to a previous node and must not be restored onto the new one.
            originalItemStyle_.erase(cachedIt);
        } else {
            return;
        }
    }
    cachedThemeFontColor_ = defaultColor;
    ContainerPickerTextProperties orig;
    orig.nodeId = nodeId;
    orig.hasExplicitFontSize = textLayoutProperty->HasFontSize();
    orig.fontSize = textLayoutProperty->HasFontSize()
        ? textLayoutProperty->GetFontSize().value() : defaultSize;
    if (textLayoutProperty->HasAdaptMinFontSize()) {
        orig.adaptMinFontSize = textLayoutProperty->GetAdaptMinFontSize().value();
    }
    if (textLayoutProperty->HasAdaptMaxFontSize()) {
        orig.adaptMaxFontSize = textLayoutProperty->GetAdaptMaxFontSize().value();
    }
    orig.currentColor = textLayoutProperty->HasTextColor()
        ? textLayoutProperty->GetTextColor().value() : defaultColor;
    if (textLayoutProperty->HasFontWeight()) {
        orig.fontWeight = textLayoutProperty->GetFontWeight().value();
    }
    if (textLayoutProperty->HasMaxLines()) {
        orig.maxLines = textLayoutProperty->GetMaxLines().value();
    }
    if (textLayoutProperty->HasTextOverflow()) {
        orig.textOverflow = textLayoutProperty->GetTextOverflow().value();
    }
    originalItemStyle_[index] = orig;
}

void ContainerPickerPattern::ApplyCenterItemSelectedStyle(
    const RefPtr<TextLayoutProperty>& textLayoutProperty, Color& applyColor)
{
    if (selectedTextStyle_.fontSize.has_value() && selectedTextStyle_.fontSize->IsValid()) {
        textLayoutProperty->UpdateFontSize(selectedTextStyle_.fontSize.value());
    }
    if (selectedTextStyle_.textColor.has_value()) {
        textLayoutProperty->UpdateTextColor(selectedTextStyle_.textColor.value());
        applyColor = selectedTextStyle_.textColor.value();
    }
    if (selectedTextStyle_.fontWeight.has_value()) {
        textLayoutProperty->UpdateFontWeight(selectedTextStyle_.fontWeight.value());
    }
    if (selectedTextStyle_.minFontSize.has_value()) {
        textLayoutProperty->UpdateAdaptMinFontSize(selectedTextStyle_.minFontSize.value());
    }
    if (selectedTextStyle_.maxFontSize.has_value()) {
        textLayoutProperty->UpdateAdaptMaxFontSize(selectedTextStyle_.maxFontSize.value());
    }
    if (selectedTextStyle_.textOverflow.has_value()) {
        if (selectedTextStyle_.textOverflow.value() != TextOverflow::MARQUEE) {
            textLayoutProperty->UpdateTextOverflow(selectedTextStyle_.textOverflow.value());
            textLayoutProperty->UpdateMaxLines(1);
        } else {
            textLayoutProperty->UpdateTextOverflow(TextOverflow::MARQUEE);
            textLayoutProperty->UpdateMaxLines(1);
        }
    }
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
}

void ContainerPickerPattern::RestoreItemOriginalStyle(int32_t index,
    const RefPtr<TextLayoutProperty>& textLayoutProperty, Color& applyColor)
{
    auto it = originalItemStyle_.find(index);
    if (it == originalItemStyle_.end()) {
        return;
    }
    bool itemUsedAdaptiveSize = !it->second.hasExplicitFontSize &&
        (it->second.adaptMinFontSize.has_value() || it->second.adaptMaxFontSize.has_value());
    if (itemUsedAdaptiveSize) {
        // Adaptive sizing configured without an explicit font size: keep the item on its
        // original adaptive config instead of forcing the picker default font size.
        textLayoutProperty->ResetFontSize();
    } else {
        textLayoutProperty->UpdateFontSize(it->second.fontSize);
    }
    textLayoutProperty->UpdateTextColor(it->second.currentColor);
    textLayoutProperty->UpdateFontWeight(it->second.fontWeight);
    if (it->second.adaptMinFontSize.has_value()) {
        textLayoutProperty->UpdateAdaptMinFontSize(it->second.adaptMinFontSize.value());
    } else {
        textLayoutProperty->ResetAdaptMinFontSize();
    }
    if (it->second.adaptMaxFontSize.has_value()) {
        textLayoutProperty->UpdateAdaptMaxFontSize(it->second.adaptMaxFontSize.value());
    } else {
        textLayoutProperty->ResetAdaptMaxFontSize();
    }
    if (it->second.textOverflow.has_value()) {
        textLayoutProperty->UpdateTextOverflow(it->second.textOverflow.value());
    } else {
        textLayoutProperty->ResetTextOverflow();
    }
    if (it->second.maxLines.has_value()) {
        textLayoutProperty->UpdateMaxLines(it->second.maxLines.value());
    } else {
        textLayoutProperty->ResetMaxLines();
    }
    applyColor = it->second.currentColor;
}

bool ContainerPickerPattern::IsAdaptFontSizeStyled(
    const RefPtr<TextLayoutProperty>& textLayoutProperty,
    const ContainerPickerTextProperties& orig)
{
    if (selectedTextStyle_.minFontSize.has_value()) {
        if (!textLayoutProperty->HasAdaptMinFontSize() ||
            textLayoutProperty->GetAdaptMinFontSize().value() != selectedTextStyle_.minFontSize.value()) {
            return false;
        }
    } else if (orig.adaptMinFontSize.has_value()) {
        if (!textLayoutProperty->HasAdaptMinFontSize() ||
            textLayoutProperty->GetAdaptMinFontSize().value() != orig.adaptMinFontSize.value()) {
            return false;
        }
    } else if (textLayoutProperty->HasAdaptMinFontSize()) {
        return false;
    }
    if (selectedTextStyle_.maxFontSize.has_value()) {
        if (!textLayoutProperty->HasAdaptMaxFontSize() ||
            textLayoutProperty->GetAdaptMaxFontSize().value() != selectedTextStyle_.maxFontSize.value()) {
            return false;
        }
    } else if (orig.adaptMaxFontSize.has_value()) {
        if (!textLayoutProperty->HasAdaptMaxFontSize() ||
            textLayoutProperty->GetAdaptMaxFontSize().value() != orig.adaptMaxFontSize.value()) {
            return false;
        }
    } else if (textLayoutProperty->HasAdaptMaxFontSize()) {
        return false;
    }
    return true;
}

bool ContainerPickerPattern::IsOverflowAndMaxLinesStyled(
    const RefPtr<TextLayoutProperty>& textLayoutProperty,
    const ContainerPickerTextProperties& orig)
{
    if (selectedTextStyle_.textOverflow.has_value()) {
        if (!textLayoutProperty->HasTextOverflow() ||
            textLayoutProperty->GetTextOverflow().value() != selectedTextStyle_.textOverflow.value()) {
            return false;
        }
        if (!textLayoutProperty->HasMaxLines() || textLayoutProperty->GetMaxLines().value() != 1) {
            return false;
        }
    } else if (orig.textOverflow.has_value()) {
        if (!textLayoutProperty->HasTextOverflow() ||
            textLayoutProperty->GetTextOverflow().value() != orig.textOverflow.value()) {
            return false;
        }
        if (orig.maxLines.has_value()) {
            if (!textLayoutProperty->HasMaxLines() ||
                textLayoutProperty->GetMaxLines().value() != orig.maxLines.value()) {
                return false;
            }
        } else if (textLayoutProperty->HasMaxLines()) {
            return false;
        }
    } else {
        if (textLayoutProperty->HasTextOverflow()) {
            return false;
        }
        if (orig.maxLines.has_value()) {
            if (!textLayoutProperty->HasMaxLines() ||
                textLayoutProperty->GetMaxLines().value() != orig.maxLines.value()) {
                return false;
            }
        } else if (textLayoutProperty->HasMaxLines()) {
            return false;
        }
    }
    return true;
}

bool ContainerPickerPattern::IsFontSizeStyled(
    const RefPtr<TextLayoutProperty>& textLayoutProperty,
    const ContainerPickerTextProperties& orig)
{
    bool itemUsedAdaptiveSize = !orig.hasExplicitFontSize &&
        (orig.adaptMinFontSize.has_value() || orig.adaptMaxFontSize.has_value());
    if (selectedTextStyle_.fontSize.has_value() && selectedTextStyle_.fontSize->IsValid()) {
        if (!textLayoutProperty->HasFontSize() ||
            textLayoutProperty->GetFontSize().value() != selectedTextStyle_.fontSize.value()) {
            return false;
        }
    } else if (itemUsedAdaptiveSize) {
        if (textLayoutProperty->HasFontSize()) {
            return false;
        }
    } else if (!textLayoutProperty->HasFontSize() ||
               textLayoutProperty->GetFontSize().value() != orig.fontSize) {
        return false;
    }
    return true;
}

bool ContainerPickerPattern::IsFontWeightStyled(
    const RefPtr<TextLayoutProperty>& textLayoutProperty,
    const ContainerPickerTextProperties& orig)
{
    if (selectedTextStyle_.fontWeight.has_value()) {
        if (!textLayoutProperty->HasFontWeight() ||
            textLayoutProperty->GetFontWeight().value() != selectedTextStyle_.fontWeight.value()) {
            return false;
        }
    } else if (!textLayoutProperty->HasFontWeight() ||
               textLayoutProperty->GetFontWeight().value() != orig.fontWeight) {
        return false;
    }
    return true;
}

bool ContainerPickerPattern::IsCenterItemAlreadySelectedStyled(
    const RefPtr<TextLayoutProperty>& textLayoutProperty, int32_t index)
{
    auto it = originalItemStyle_.find(index);
    if (it == originalItemStyle_.end()) {
        return false;
    }
    const auto& orig = it->second;
    if (!IsFontSizeStyled(textLayoutProperty, orig)) {
        return false;
    }
    Color expectedColor = selectedTextStyle_.textColor.has_value()
        ? selectedTextStyle_.textColor.value() : orig.currentColor;
    if (!textLayoutProperty->HasTextColor() || textLayoutProperty->GetTextColor().value() != expectedColor) {
        return false;
    }
    if (!IsFontWeightStyled(textLayoutProperty, orig)) {
        return false;
    }
    if (!IsAdaptFontSizeStyled(textLayoutProperty, orig)) {
        return false;
    }
    if (!IsOverflowAndMaxLinesStyled(textLayoutProperty, orig)) {
        return false;
    }
    const auto& posProp = textLayoutProperty->GetPositionProperty();
    if (!posProp || !posProp->HasAlignment() ||
        posProp->GetAlignment().value() != Alignment::CENTER) {
        return false;
    }
    return true;
}

void ContainerPickerPattern::SyncCenterItemStyleBeforeMeasure()
{
    // A frontend FlushReload can overwrite the center item's property with its base style right
    // before a layout frame; OnDirtylayoutWrapperSwap only re-applies the selected style after
    // that frame, so one frame is measured at the base width (visible horizontal jump). Re-apply
    // the selected style here, before the items are measured, to remove that transient frame.
    if (isDragging_ || isAnimationRunning_ || IsAxisAnimationRunning() || !HasSelectedTextStyle()) {
        return;
    }
    if (selectedIndex_ < 0 || originalItemStyle_.find(selectedIndex_) == originalItemStyle_.end()) {
        return;
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto child = DynamicCast<FrameNode>(host->GetOrCreateChildByIndex(selectedIndex_));
    CHECK_NULL_VOID(child);
    auto textNode = FindTextNode(child);
    CHECK_NULL_VOID(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    CHECK_NULL_VOID(textLayoutProperty);
    if (IsCenterItemAlreadySelectedStyled(textLayoutProperty, selectedIndex_)) {
        return;
    }
    // RestoreItemOriginalStyle overwrites applyColor with the item's cached original color
    // (theme-migrated), and ApplyCenterItemSelectedStyle replaced it with the user-selected
    // color when configured - the initial value here is never applied directly.
    Color applyColor = originalItemStyle_[selectedIndex_].currentColor;
    RestoreItemOriginalStyle(selectedIndex_, textLayoutProperty, applyColor);
    ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);
    // Force-forward the selected color to the text render layer (same rationale as the
    // SetSelectedTextStyle center-apply path): the skip guard compares TextPattern
    // bookkeeping, which may already match while the render value is stale.
    UpdateTextNodeFontColor(textNode, applyColor, true);
    textNode->MarkModifyDone();
    textNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE | PROPERTY_UPDATE_RENDER);
}

void ContainerPickerPattern::ApplySelectedItemTextStyle(const RefPtr<FrameNode>& textNode,
    const RefPtr<TextLayoutProperty>& textLayoutProperty, int32_t index, bool isCenter,
    const Color& defaultColor)
{
    auto prevFontSize = textLayoutProperty->GetFontSize();
    auto prevTextColor = textLayoutProperty->GetTextColor();
    auto prevAdaptMin = textLayoutProperty->GetAdaptMinFontSize();
    auto prevAdaptMax = textLayoutProperty->GetAdaptMaxFontSize();
    Color applyColor = textLayoutProperty->HasTextColor()
        ? textLayoutProperty->GetTextColor().value() : defaultColor;
    if (isCenter && HasSelectedTextStyle()) {
        if (!IsCenterItemAlreadySelectedStyled(textLayoutProperty, index)) {
            RestoreItemOriginalStyle(index, textLayoutProperty, applyColor);
            ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);
            // Forward the color to the text render layer unconditionally: the guarder skip in
            // UpdateTextNodeFontColor compares TextPattern bookkeeping, which can already
            // report the target color while the actual render value still holds what a
            // frontend reset wrote.
            UpdateTextNodeFontColor(textNode, applyColor, true);
        }
    } else {
        RestoreItemOriginalStyle(index, textLayoutProperty, applyColor);
    }
    // Restore/apply write the layout property directly; without re-syncing the text
    // pattern's render style (MarkModifyDone) the property says one size while the
    // text keeps rendering with the style built before the update.
    if (textLayoutProperty->GetFontSize() != prevFontSize ||
        textLayoutProperty->GetTextColor() != prevTextColor ||
        textLayoutProperty->GetAdaptMinFontSize() != prevAdaptMin ||
        textLayoutProperty->GetAdaptMaxFontSize() != prevAdaptMax) {
        textNode->MarkModifyDone();
        textNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
    }
    if (HasSelectedTextStyle()) {
        UpdateTextNodeFontColor(textNode, applyColor);
    }
}

void ContainerPickerPattern::SetSelectedTextStyle(bool isUpdateTextStyle)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto theme = host->GetTheme<ContainerPickerTheme>(true);
    Color defaultColor = theme ? theme->GetFontColor() : Color::BLACK;
    Dimension defaultSize(DEFAULT_FONT_SIZE, DimensionUnit::FP);
    animationProperties_.clear();
    // During dragging / scroll animation the per-frame linear interpolation
    // (UpdateSingleItemTextLinear, distance-based) is the only style writer.
    // Snapping the selectedIndex_ item to the full selected style here would fight
    // with the interpolated values frame by frame and make the text flicker/jump
    // while on option crosses the selected/non-selected boundary. Only cache the
    // original styles and rebuild the animation properties in that case.
    bool isInterpolating = isDragging_ || isAnimationRunning_ || IsAxisAnimationRunning();
    int32_t idx = 0;
    for (const auto& item : itemPosition_) {
        auto index = ContainerPickerUtils::GetLoopIndex(item.first, totalItemCount_);
        auto child = DynamicCast<FrameNode>(host->GetOrCreateChildByIndex(index));
        auto textNode = FindTextNode(child);
        auto textLayoutProperty = textNode ? textNode->GetLayoutProperty<TextLayoutProperty>() : nullptr;
        if (!textLayoutProperty) {
            idx++;
            continue;
        }
        CacheOriginalItemStyle(index, textLayoutProperty, defaultSize, defaultColor,
            static_cast<int32_t>(textNode->GetId()));
        // Keep the text-level modifier animation off: inside an ambient Animate scope (e.g.
        // the FlushReload transition on a color-mode switch) it turns the writes into an
        // underdamped spring that overshots the selected font size. Picker animates its
        // items itself via per-frame interpolation.
        if (textLayoutProperty->GetIsAnimationNeededValue(true)) {
            textLayoutProperty->UpdateIsAnimationNeeded(false);
        }
        if (!isInterpolating) {
            ApplySelectedItemTextStyle(textNode, textLayoutProperty, index,
                index == selectedIndex_, defaultColor);
        }
        AddAnimationTextProperties(idx, textLayoutProperty);
        idx++;
    }
}

void ContainerPickerPattern::UpdateOriginalItemStyleThemeColors()
{
    // Theme updates only change the theme-derived default font color. Refresh the cached
    // colors in place instead of clearing the map: a clear forces the center item (which
    // carries the selected style) through a restore/re-apply cycle that can land in
    // different frames and flash the non-selected color/size. Only entries cached from the
    // theme default follow the new color; user-set per-item colors stay as-is.
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto theme = host->GetTheme<ContainerPickerTheme>(true);
    CHECK_NULL_VOID(theme);
    Color defaultColor = theme->GetFontColor();
    if (defaultColor == cachedThemeFontColor_) {
        return;
    }
    for (auto& entry: originalItemStyle_) {
        if (entry.second.currentColor == cachedThemeFontColor_) {
            entry.second.currentColor = defaultColor;
        }
    }
    cachedThemeFontColor_ = defaultColor;
}

void ContainerPickerPattern::SyncSelectedTextStyleWithTheme()
{
    SetSelectedTextStyle(false);
}

void ContainerPickerPattern::SwipeTo(int32_t targetIndex)
{
    // If animation is still running, stop it before play new animation.
    if (selectedIndex_ == targetIndex || isAnimationRunning_) {
        return;
    }

    targetIndex_ = targetIndex;
    PickerMarkDirty();
}

void ContainerPickerPattern::OnAroundButtonClick(float offsetY)
{
    if (clickBreak_) {
        return;
    }

    auto host = GetHost();
    CHECK_NULL_VOID(host);

    auto middlePos = height_ / HALF + topPadding_;
    auto delta = offsetY - middlePos;
    auto halfOfMiddleItem = pickerItemHeight_ / HALF;
    auto direction = Positive(delta) ? POSITIVE : NEGATIVE;
    int32_t deltaIndex = 0;
    if (GreatNotEqual(std::abs(delta), height_ / HALF)) {
        // click out of visiable area
        return;
    } else if (LessOrEqual(std::abs(delta), halfOfMiddleItem)) {
        // click at middle item
        return;
    } else if (LessOrEqual(std::abs(delta), halfOfMiddleItem + firstAdjacentItemHeight_)) {
        deltaIndex = DELTA_INDEX_1 * direction;
    } else if (LessOrEqual(std::abs(delta), halfOfMiddleItem + firstAdjacentItemHeight_ + secondAdjacentItemHeight_)) {
        deltaIndex = DELTA_INDEX_2 * direction;
    } else if (LessOrEqual(std::abs(delta), halfOfMiddleItem + firstAdjacentItemHeight_ + secondAdjacentItemHeight_ +
                                                thirdAdjacentItemHeight_)) {
        deltaIndex = DELTA_INDEX_3 * direction;
    } else {
        // click within visiable area but there is no item
        return;
    }
    auto targetIndex = selectedIndex_ + deltaIndex;
    if (!isLoop_ && (targetIndex < 0 || targetIndex >= totalItemCount_)) {
        return;
    }
    SwipeTo(ContainerPickerUtils::GetLoopIndex(targetIndex, totalItemCount_));
}

RefPtr<ClickEvent> ContainerPickerPattern::CreateItemClickEventListener()
{
    auto clickEventHandler = [weak = WeakClaim(this)](const GestureEvent& info) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->OnAroundButtonClick(info.GetLocalLocation().GetY());
    };

    auto host = GetHost();
    ACE_UINODE_TRACE(host);
    auto listener = AceType::MakeRefPtr<NG::ClickEvent>(clickEventHandler);
    return listener;
}

void ContainerPickerPattern::CreateChildrenClickEvent()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto eventHub = host->GetEventHub<EventHub>();
    CHECK_NULL_VOID(eventHub);
    RefPtr<ClickEvent> clickListener = CreateItemClickEventListener();
    CHECK_NULL_VOID(clickListener);
    auto gesture = eventHub->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gesture);
    gesture->AddClickEvent(clickListener);
}

RefPtr<TouchEventImpl> ContainerPickerPattern::CreateItemTouchEventListener()
{
    auto touchCallback = [weak = WeakClaim(this)](const TouchEventInfo& info) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        if (info.GetTouches().empty()) {
            return;
        }

        pattern->isAllowPlayHaptic_ = (info.GetSourceTool() == SourceTool::MOUSE) ? false : true;

        if (info.GetTouches().front().GetTouchType() == TouchType::DOWN) {
            if (pattern->isAnimationRunning_) {
                pattern->touchBreak_ = true;
                pattern->clickBreak_ = true;
                pattern->StopAnimation();
            } else {
                pattern->animationBreak_ = false;
                pattern->clickBreak_ = false;
            }
            pattern->mainDeltaSum_ = 0.0f;
            pattern->currentDelta_ = 0.0f;
            pattern->springOffset_ = 0.0f;
            pattern->lastAnimationScroll_ = 0.0f;
        }

        if (info.GetTouches().front().GetTouchType() == TouchType::UP) {
            pattern->touchBreak_ = false;
            if (pattern->animationBreak_) {
                pattern->PlayResetAnimation();
                pattern->yOffset_ = 0.0;
            }
        }
    };
    auto host = GetHost();
    ACE_UINODE_TRACE(host);
    auto listener = MakeRefPtr<TouchEventImpl>(std::move(touchCallback));
    return listener;
}

void ContainerPickerPattern::InitMouseAndPressEvent()
{
    if (isItemClickEventCreated_) {
        return;
    }

    auto host = GetHost();
    CHECK_NULL_VOID(host);

    auto pickerEventHub = host->GetEventHub<EventHub>();
    CHECK_NULL_VOID(pickerEventHub);
    RefPtr<TouchEventImpl> touchListener = CreateItemTouchEventListener();
    CHECK_NULL_VOID(touchListener);
    auto pickerGesture = pickerEventHub->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(pickerGesture);
    pickerGesture->AddTouchEvent(touchListener);

    CreateChildrenClickEvent();
    isItemClickEventCreated_ = true;
}

std::string ContainerPickerPattern::GetTextOfCurrentChild()
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, "");
    auto currentChild = host->GetOrCreateChildByIndex(selectedIndex_, false, true);
    CHECK_NULL_RETURN(currentChild, "");
    auto childNode = currentChild->GetHostNode();
    CHECK_NULL_RETURN(childNode, "");
    auto childAccessibilityProperty = childNode->GetAccessibilityProperty<AccessibilityProperty>();
    CHECK_NULL_RETURN(childAccessibilityProperty, "");
    auto childText = childAccessibilityProperty->GetGroupPreferAccessibilityText(true);
    return childText;
}

void ContainerPickerPattern::SetAccessibilityAction()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto accessibilityProperty = host->GetAccessibilityProperty<AccessibilityProperty>();
    CHECK_NULL_VOID(accessibilityProperty);
    accessibilityProperty->SetAccessibilityGroup(true);
    accessibilityProperty->SetUserTextValue(GetTextOfCurrentChild());
    accessibilityProperty->SetAccessibilityText(GetTextOfCurrentChild());
    accessibilityProperty->SetAccessibilityCustomRole("TextPicker");
    accessibilityProperty->SetSpecificSupportActionCallback(
        [weakPtr = WeakClaim(this), accessibilityPtr = WeakClaim(RawPtr(accessibilityProperty))]() {
            const auto& pattern = weakPtr.Upgrade();
            CHECK_NULL_VOID(pattern);
            const auto& accessibilityProperty = accessibilityPtr.Upgrade();
            CHECK_NULL_VOID(accessibilityProperty);
            if (pattern->IsLoop()) {
                accessibilityProperty->AddSupportAction(AceAction::ACTION_SCROLL_FORWARD);
                accessibilityProperty->AddSupportAction(AceAction::ACTION_SCROLL_BACKWARD);
            } else {
                if (pattern->GetSelectedIndex() > 0) {
                    accessibilityProperty->AddSupportAction(AceAction::ACTION_SCROLL_BACKWARD);
                }

                if (pattern->GetSelectedIndex() < pattern->GetTotalCount() - 1) {
                    accessibilityProperty->AddSupportAction(AceAction::ACTION_SCROLL_FORWARD);
                }
            }
        });

    accessibilityProperty->SetActionScrollForward(
        [weakPtr = WeakClaim(this), accessibility = WeakClaim(RawPtr(accessibilityProperty))]() {
            const auto& pattern = weakPtr.Upgrade();
            CHECK_NULL_VOID(pattern);
            const auto& accessibilityProperty = accessibility.Upgrade();
            CHECK_NULL_VOID(accessibilityProperty);
            if (!accessibilityProperty->IsScrollable()) {
                return;
            }
            pattern->ShowNext();
        });

    accessibilityProperty->SetActionScrollBackward(
        [weakPtr = WeakClaim(this), accessibility = WeakClaim(RawPtr(accessibilityProperty))]() {
            const auto& pattern = weakPtr.Upgrade();
            CHECK_NULL_VOID(pattern);
            const auto& accessibilityProperty = accessibility.Upgrade();
            CHECK_NULL_VOID(accessibilityProperty);
            if (!accessibilityProperty->IsScrollable()) {
                return;
            }
            pattern->ShowPrevious();
        });
}

void ContainerPickerPattern::ShowNext()
{
    auto targetIndex = selectedIndex_ + 1;
    if (!isLoop_ && (targetIndex < 0 || targetIndex >= totalItemCount_)) {
        return;
    }
    SwipeTo(ContainerPickerUtils::GetLoopIndex(targetIndex, totalItemCount_));
}

void ContainerPickerPattern::ShowPrevious()
{
    auto targetIndex = selectedIndex_ - 1;
    if (!isLoop_ && (targetIndex < 0 || targetIndex >= totalItemCount_)) {
        return;
    }
    SwipeTo(ContainerPickerUtils::GetLoopIndex(targetIndex, totalItemCount_));
}

void ContainerPickerPattern::UpdatePanEvent()
{
    CHECK_NULL_VOID(!panEvent_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto hub = host->GetEventHub<EventHub>();
    CHECK_NULL_VOID(hub);
    auto gestureHub = hub->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);

    AddPanEvent(gestureHub, ActionStartTask(), ActionUpdateTask(), ActionEndTask(), ActionCancelTask());
}

void ContainerPickerPattern::AddPanEvent(const RefPtr<GestureEventHub>& gestureHub, GestureEventFunc&& actionStart,
    GestureEventFunc&& actionUpdate, GestureEventFunc&& actionEnd, GestureEventNoParameter&& actionCancel)
{
    if (panEvent_) {
        gestureHub->RemovePanEvent(panEvent_);
    }

    auto host = GetHost();
    ACE_UINODE_TRACE(host);
    panEvent_ = MakeRefPtr<PanEvent>(
        std::move(actionStart), std::move(actionUpdate), std::move(actionEnd), std::move(actionCancel));

    PanDistanceMap distanceMap = { { SourceTool::UNKNOWN, DEFAULT_PAN_DISTANCE.ConvertToPx() },
        { SourceTool::PEN, DEFAULT_PEN_PAN_DISTANCE.ConvertToPx() } };
    panDirection_.type = PanDirection::VERTICAL;
    gestureHub->AddPanEvent(panEvent_, panDirection_, 1, distanceMap);
}

GestureEventFunc ContainerPickerPattern::ActionStartTask()
{
    return [weak = WeakClaim(this)](const GestureEvent& info) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        TAG_LOGI(AceLogTag::ACE_CONTAINER_PICKER, "containerPicker drag start. SourceTool: %{public}d, id:%{public}d",
            info.GetSourceTool(), pattern->containerPickerId_);
        if (info.GetInputEventType() == InputEventType::AXIS && info.GetSourceTool() == SourceTool::MOUSE) {
            pattern->isFirstAxisAction_ = true;
            return;
        }
        pattern->FireAndCleanScrollingListener();
        pattern->HandleDragStart(info);
    };
}

GestureEventFunc ContainerPickerPattern::ActionUpdateTask()
{
    return [weak = WeakClaim(this)](const GestureEvent& info) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->HandleDragUpdate(info);
        pattern->dragVelocity_ = info.GetMainVelocity();
    };
}

GestureEventFunc ContainerPickerPattern::ActionEndTask()
{
    return [weak = WeakClaim(this)](const GestureEvent& info) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        TAG_LOGI(AceLogTag::ACE_CONTAINER_PICKER,
            "containerPicker drag end. Velocity: %{public}f px/s, SourceTool: %{public}d id:%{public}d",
            info.GetMainVelocity(), info.GetSourceTool(), pattern->containerPickerId_);
        if (info.GetInputEventType() == InputEventType::AXIS && info.GetSourceTool() == SourceTool::MOUSE) {
            return;
        }

        auto velocity = info.GetMainVelocity();
        pattern->HandleDragEnd(velocity, info.GetMainDelta());
    };
}

GestureEventNoParameter ContainerPickerPattern::ActionCancelTask()
{
    return [weak = WeakClaim(this)]() {
        auto pattern = weak.Upgrade();
        if (pattern) {
            TAG_LOGI(AceLogTag::ACE_CONTAINER_PICKER, "containerPicker drag cancel id:%{public}d",
                pattern->containerPickerId_);
            pattern->HandleDragEnd(pattern->dragVelocity_);
        }
    };
}

void ContainerPickerPattern::HandleDragStart(const GestureEvent& info)
{
    UpdateDragFRCSceneInfo(info.GetMainVelocity(), SceneStatus::START);
    isDragging_ = true;
    mainDeltaSum_ = 0.0f;
    currentDelta_ = 0.0f;
    springOffset_ = 0.0f;
    StopAnimation();
    if (IsAxisAnimationRunning()) {
        StopAxisAnimation();
    }

    yLast_ = info.GetLocalLocation().GetY();
    dragStartTime_ = GetCurrentTime();
}

void ContainerPickerPattern::HandleDragUpdate(const GestureEvent& info)
{
    isAllowPlayHaptic_ = (info.GetSourceTool() == SourceTool::MOUSE) ? false : true;
    float mainDelta = static_cast<float>(info.GetMainDelta());
    if (info.GetInputEventType() == InputEventType::AXIS && info.GetSourceTool() == SourceTool::MOUSE) {
        auto dir = Positive(mainDelta) ? POSITIVE : NEGATIVE;
        mainDelta = GreatNotEqual(std::abs(mainDelta), pickerItemHeight_) ? pickerItemHeight_ * dir : mainDelta;
        if (totalItemCount_ == 0) {
            return;
        }
        if (!axisAnimator_) {
            InitAxisAnimator();
        }
        axisAnimator_->OnAxis(mainDelta, currentPos_);
        return;
    }

    auto velocity = info.GetMainVelocity();
    UpdateDragFRCSceneInfo(velocity, SceneStatus::RUNNING);
    animationBreak_ = false;

    auto offsetY =
        info.GetLocalLocation().GetY() + (info.GetInputEventType() == InputEventType::AXIS ? info.GetOffsetY() : 0.0);
    if (NearEqual(offsetY, yLast_, MOVE_THRESHOLD)) {
        StopHapticController();
        return;
    }

    HandleScroll(mainDelta, SCROLL_FROM_UPDATE, NestedState::GESTURE, velocity);
    UpdateColumnChildPosition(offsetY);
    UpdateScrollTextAnimation(static_cast<double>(mainDelta));
    dragEndTime_ = GetCurrentTime();
}

void ContainerPickerPattern::HandleDragEnd(double dragVelocity, float mainDelta)
{
    StopHapticController();
    UpdateDragFRCSceneInfo(dragVelocity, SceneStatus::END);
    isDragging_ = false;

    if (CheckDragOutOfBoundary()) {
        // spring back
        return;
    }

    if (IsAxisAnimationRunning()) {
        return;
    }

    // Throw and slide
    if (Play(dragVelocity_)) {
        return;
    }

    yOffset_ = 0.0;
    yLast_ = 0.0;

    // Drag and slide
    if (!animationCreated_) {
        PickerMarkDirty();
        return;
    }

    // Adjust the position to ensure it is centered.
    float currentOffsetFromMiddle = CalculateMiddleLineOffset();
    float resetOffset = CalculateResetOffset(currentOffsetFromMiddle);
    CreateTargetAnimation(resetOffset);
}

void ContainerPickerPattern::UpdateCurrentOffset(float offset)
{
    if (itemPosition_.empty()) {
        PickerMarkDirty();
        return;
    }
    if (!isLoop_ && (isDragging_ || IsAxisAnimationRunning())) {
        // handle over scroll
        if (SpringOverScroll(offset)) {
            return;
        }
    }
    mainDeltaSum_ += offset;
    currentDelta_ -= offset;
    PickerMarkDirty();
}

bool ContainerPickerPattern::IsOutOfBoundary(float mainOffset) const
{
    return IsOutOfStart(mainOffset) || IsOutOfEnd(mainOffset);
}

bool ContainerPickerPattern::IsOutOfStart(float mainOffset) const
{
    if (isLoop_ || itemPosition_.empty()) {
        return false;
    }

    auto startPos = itemPosition_.begin()->second.startPos;
    auto middlePos = height_ / HALF;
    return itemPosition_.begin()->first == 0 && GreatNotEqual(startPos + mainOffset, middlePos);
}

bool ContainerPickerPattern::IsOutOfEnd(float mainOffset) const
{
    if (isLoop_ || itemPosition_.empty()) {
        return false;
    }

    auto endPos = itemPosition_.rbegin()->second.endPos;
    auto middlePos = height_ / HALF;
    return itemPosition_.rbegin()->first == totalItemCount_ - 1 && LessNotEqual(endPos + mainOffset, middlePos);
}

bool ContainerPickerPattern::SpringOverScroll(float offset)
{
    bool outOfBounds = IsOutOfBoundary(offset);
    if (!outOfBounds) {
        springOffset_ = 0.0f;
        return false;
    }

    auto visibleSize = pickerHeightBeforeRotate_;
    auto currentRealOffset =
        springOffset_ * ContainerPickerUtils::CalculateFriction(std::abs(springOffset_ / visibleSize));
    auto delta = 0.0f;
    auto middlePos = height_ / HALF;
    if (IsOutOfBoundary()) {
        springOffset_ += offset;
    } else {
        if (offset > 0) {
            springOffset_ = itemPosition_.begin()->second.startPos - middlePos + offset;
        } else {
            springOffset_ = itemPosition_.rbegin()->second.endPos - middlePos + offset;
        }
        delta = offset - springOffset_;
    }
    if (std::abs(springOffset_) > visibleSize) {
        springOffset_ = springOffset_ > 0 ? visibleSize : -visibleSize;
    }
    auto realOffset = springOffset_ * ContainerPickerUtils::CalculateFriction(std::abs(springOffset_ / visibleSize));
    delta += (realOffset - currentRealOffset);
    currentDelta_ -= delta;
    mainDeltaSum_ += delta;
    PickerMarkDirty();
    return true;
}

bool ContainerPickerPattern::CheckDragOutOfBoundary()
{
    if (isLoop_) {
        return false;
    }
    if (IsOutOfBoundary()) {
        isDragging_ = false;
        PlaySpringAnimation();
        return true;
    }

    return false;
}

void ContainerPickerPattern::PlaySpringAnimation()
{
    if (!scrollProperty_) {
        CreateScrollProperty();
    }
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto mainSize = std::min(pickerDefaultHeight_, height_);
    if (LessOrEqual(mainSize, 0) || itemPosition_.empty()) {
        return;
    }

    auto currentOffsetFromMiddle = CalculateMiddleLineOffset();
    CreateSpringAnimation(currentOffsetFromMiddle);
}

void ContainerPickerPattern::PlayTargetAnimation()
{
    if (!scrollProperty_) {
        CreateScrollProperty();
    }
    int32_t targetIndex = targetIndex_.value_or(0);
    if (targetIndex < 0 || targetIndex >= totalItemCount_) {
        targetIndex = 0;
    }
    float targetPos = ShortestDistanceBetweenCurrentAndTarget(targetIndex);
    CreateTargetAnimation(targetPos);
    targetIndex_.reset();
}

void ContainerPickerPattern::CalcEndOffset(float& endOffset, double velocity)
{
    float defaultY = 0.75f;
    endOffset = REAL_K / (4.2f * defaultY) * velocity * (1 - exp(-defaultY * CUSTOM_SPRING_ANIMATION_DURATION));

    // Adjust the position to ensure it is centered.
    float currentOffsetFromMiddle = CalculateMiddleLineOffset();
    float totalOffset = endOffset + currentOffsetFromMiddle;
    float resetOffset = CalculateResetOffset(totalOffset);
    endOffset -= resetOffset;

    // handle over scroll
    if (!isLoop_) {
        auto maxOverScrollOffset = maxOverscrollOffset_;
        auto middlePos = height_ / HALF;
        auto currentMiddleItem =
            ContainerPickerUtils::CalcCurrentMiddleItem(itemPosition_, height_, totalItemCount_, isLoop_);
        if (GreatNotEqual(endOffset, 0.0f)) {
            auto distanceToTop =
                pickerItemHeight_ * currentMiddleItem.first + middlePos - currentMiddleItem.second.startPos;
            if (GreatNotEqual(endOffset, distanceToTop + maxOverScrollOffset)) {
                endOffset = distanceToTop + maxOverScrollOffset;
            }
            if (GreatNotEqual(endOffset, distanceToTop)) {
                mainDeltaSum_ = endOffset - distanceToTop;
            } else {
                mainDeltaSum_ = 0.0f;
            }
        }
        if (LessNotEqual(endOffset, 0.0f)) {
            auto distanceToBottom = pickerItemHeight_ * (totalItemCount_ - currentMiddleItem.first - 1) +
                                    currentMiddleItem.second.endPos - middlePos;
            if (GreatNotEqual(std::abs(endOffset), distanceToBottom + maxOverScrollOffset)) {
                endOffset = -distanceToBottom - maxOverScrollOffset;
            }
            if (GreatNotEqual(std::abs(endOffset), distanceToBottom)) {
                mainDeltaSum_ = endOffset + distanceToBottom;
            } else {
                mainDeltaSum_ = 0.0f;
            }
        }
    } else {
        mainDeltaSum_ = 0.0f;
    }
}

bool ContainerPickerPattern::Play(double dragVelocity)
{
    auto timeDiff = dragEndTime_ - dragStartTime_;
    if (timeDiff < MIN_TIME) {
        return false;
    }

    if (std::abs(dragVelocity / VELOCITY_TRANS) < PICKER_SPEED_TH) {
        return false;
    }

    isNeedPlayInertialAnimation_ = true;
    PickerMarkDirty();
    return true;
}

void ContainerPickerPattern::PlayInertialAnimation()
{
    if (!scrollProperty_) {
        CreateScrollProperty();
    }
    AnimationOption option;
    option.SetDuration(CUSTOM_SPRING_ANIMATION_DURATION);
    auto curve = AceType::MakeRefPtr<ResponsiveSpringMotion>(DEFAULT_SPRING_RESPONSE, DEFAULT_SPRING_DAMP, 0.0f);
    option.SetCurve(curve);

    float endOffset = 0.0f;
    CalcEndOffset(endOffset, dragVelocity_);
    scrollProperty_->Set(0.0f);
    scrollProperty_->SetPropertyUnit(PropertyUnit::PIXEL_POSITION);
    isAnimationRunning_ = true;
    animationBreak_ = false;
    auto host = GetHost();
    auto context = host ? host->GetContextRefPtr() : nullptr;
    scrollAnimation_ = AnimationUtils::StartAnimation(
        option,
        [weak = AceType::WeakClaim(this), endOffset]() {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->scrollProperty_->Set(-endOffset);
        },
        [weak = AceType::WeakClaim(this)]() {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            if (!pattern->animationBreak_) {
                pattern->lastAnimationScroll_ = 0.0f;
            }
            pattern->isAnimationRunning_ = false;
            // Non-loop fling may end out of boundary; mainDeltaSum_ set by CalcEndOffset is
            // cleared by GetLayoutProperties on every layout pass during the animation, so
            // detect the out-of-boundary end state directly and spring back (same as the
            // drag out-of-boundary path in CheckDragOutOfBoundary).
            if (!NearZero(pattern->mainDeltaSum_) ||
                (!pattern->isLoop_ && pattern->IsOutOfBoundary())) {
                pattern->PlaySpringAnimation();
            } else {
                pattern->FireAnimationEndEvent();
            }
            pattern->StopHapticController();
        },
        nullptr, context);
    isNeedPlayInertialAnimation_ = false;
}

void ContainerPickerPattern::UpdateDragFRCSceneInfo(float speed, SceneStatus sceneStatus)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    host->AddFRCSceneInfo(std::string(CONTAINER_PICKER_DRAG_SCENE), speed, sceneStatus);
}

ScrollResult ContainerPickerPattern::HandleScroll(float offset, int32_t source, NestedState state, float velocity)
{
    UpdateCurrentOffset(offset);
    return { 0.0f, false };
}

bool ContainerPickerPattern::HandleScrollVelocity(float velocity, const RefPtr<NestableScrollContainer>& child)
{
    // To do
    return false;
}

void ContainerPickerPattern::OnScrollStartRecursive(
    WeakPtr<NestableScrollContainer> child, float position, float velocity)
{
    // To do
}

void ContainerPickerPattern::OnScrollEndRecursive(const std::optional<float>& velocity)
{
    // To do
}

bool ContainerPickerPattern::SpringCurveTailMoveProcess(bool useRebound, double& dragDelta)
{
    if (useRebound) {
        return false;
    }
    return false;
}

void ContainerPickerPattern::SpringCurveTailEndProcess(bool useRebound, bool stopMove)
{
    if (useRebound || !stopMove) {
        return;
    }
}

double ContainerPickerPattern::GetDragDeltaLessThanJumpInterval(
    double offsetY, float originalDragDelta, bool useRebound, float shiftDistance)
{
    double dragDelta = originalDragDelta + yOffset_;
    auto isOverScroll = useRebound && IsOutOfBoundary(offsetY);
    if (NearEqual(std::abs(dragDelta), std::abs(shiftDistance)) && !NearZero(dragDelta)) {
        dragDelta = std::abs(dragDelta) / dragDelta * std::abs(shiftDistance);
    }
    if ((std::abs(dragDelta) >= std::abs(shiftDistance)) && !isOverScroll) {
        int32_t shiftDistanceCount = static_cast<int32_t>(std::abs(dragDelta) / std::abs(shiftDistance));
        double additionalShift = dragDelta - shiftDistanceCount * shiftDistance;
        if (GreatNotEqual(std::abs(additionalShift), std::abs(dragDelta))) {
            additionalShift = dragDelta + shiftDistanceCount * shiftDistance;
        }
        for (int32_t i = 0; i < shiftDistanceCount; i++) {
            PickerMarkDirty();
            InnerHandleScroll(LessNotEqual(dragDelta, 0.0));
        }
        dragDelta = additionalShift;
    }
    return dragDelta;
}

void ContainerPickerPattern::UpdateColumnChildPosition(double offsetY)
{
    double dragDelta = offsetY - yLast_;
    ContainerPickerDirection dir =
        GreatNotEqual(dragDelta, 0.0) ? ContainerPickerDirection::DOWN : ContainerPickerDirection::UP;
    auto shiftDistance = (dir == ContainerPickerDirection::UP) ? -pickerItemHeight_ : pickerItemHeight_;
    auto useRebound = !isLoop_;
    auto stopMove = SpringCurveTailMoveProcess(useRebound, dragDelta);

    dragDelta = GetDragDeltaLessThanJumpInterval(offsetY, dragDelta, useRebound, shiftDistance);
    yOffset_ = dragDelta;
    yLast_ = offsetY;
    PickerMarkDirty();
    SpringCurveTailEndProcess(useRebound, stopMove);
}

void ContainerPickerPattern::CreateScrollProperty()
{
    CHECK_NULL_VOID(!animationCreated_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    ACE_UINODE_TRACE(host);
    auto renderContext = host->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    auto propertyCallback = [weak = AceType::WeakClaim(this)](float value) {
        auto pattern = weak.Upgrade();
        CHECK_NULL_VOID(pattern);
        if (pattern->IsAxisAnimationRunning()) {
            return;
        }
        pattern->currentDelta_ = value - pattern->lastAnimationScroll_;
        pattern->lastAnimationScroll_ = value;
        pattern->mainDeltaSum_ += pattern->currentDelta_;
        pattern->PickerMarkDirty();
        pattern->UpdateColumnChildPosition(value);
        pattern->UpdateScrollTextAnimation(static_cast<double>(pattern->currentDelta_));
    };
    scrollProperty_ = AceType::MakeRefPtr<NodeAnimatablePropertyFloat>(0.0, std::move(propertyCallback));
    renderContext->AttachNodeAnimatableProperty(scrollProperty_);
    animationCreated_ = true;
}

void ContainerPickerPattern::AttachNodeAnimatableProperty(const RefPtr<NodeAnimatablePropertyFloat>& property)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto renderContext = host->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    renderContext->AttachNodeAnimatableProperty(property);
}

void ContainerPickerPattern::CreateTargetAnimation(float delta)
{
    if (IsAxisAnimationRunning()) {
        return;
    }
    animationBreak_ = false;
    lastAnimationScroll_ = 0.0f;
    AnimationOption option;
    option.SetCurve(Curves::FAST_OUT_SLOW_IN);
    option.SetDuration(CLICK_ANIMATION_DURATION);
    scrollProperty_->Set(0.0f);
    auto host = GetHost();
    auto context = host ? host->GetContextRefPtr() : nullptr;
    isAnimationRunning_ = true;
    scrollAnimation_ = AnimationUtils::StartAnimation(
        option,
        [weak = AceType::WeakClaim(this), delta]() {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->scrollProperty_->Set(delta);
        },
        [weak = AceType::WeakClaim(this)]() {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->isAnimationRunning_ = false;
            pattern->lastAnimationScroll_ = 0.0f;
            pattern->yOffset_ = 0.0;
            pattern->yLast_ = 0.0;
            pattern->FireAnimationEndEvent();
            pattern->StopHapticController();
        },
        nullptr, context);
}

void ContainerPickerPattern::CreateSpringAnimation(float delta)
{
    animationBreak_ = false;
    auto host = GetHost();
    ACE_UINODE_TRACE(host);
    auto context = host ? host->GetContextRefPtr() : nullptr;
    auto springCurve =
        MakeRefPtr<SpringCurve>(SPRING_CURVE_VELOCITY, SPRING_CURVE_MASS, SPRING_CURVE_STIFFNESS, SPRING_CURVE_DAMPING);
    AnimationOption option;
    option.SetCurve(springCurve);
    option.SetDuration(SPRING_DURATION);
    isAnimationRunning_ = true;
    scrollProperty_->Set(0.0f);
    scrollAnimation_ = AnimationUtils::StartAnimation(
        option,
        [weak = AceType::WeakClaim(this), delta]() {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->scrollProperty_->Set(delta);
        },
        [weak = AceType::WeakClaim(this)]() {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->isAnimationRunning_ = false;
            pattern->lastAnimationScroll_ = 0.0f;
            pattern->yOffset_ = 0.0;
            pattern->yLast_ = 0.0;
            pattern->FireAnimationEndEvent();
        },
        nullptr, context);
}

void ContainerPickerPattern::PickerMarkDirty()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    if (!crossMatchChild_) {
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
    } else {
        host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF_AND_PARENT);
    }
}

void ContainerPickerPattern::StopAnimation()
{
    CHECK_NULL_VOID(isAnimationRunning_);
    CHECK_NULL_VOID(scrollProperty_);
    CHECK_NULL_VOID(scrollAnimation_);

    animationBreak_ = true;
    AnimationUtils::StopAnimation(scrollAnimation_);
    isAnimationRunning_ = false;
    lastAnimationScroll_ = 0.0f;
    yOffset_ = 0.0;
    yLast_ = 0.0;
}

void ContainerPickerPattern::PlayResetAnimation()
{
    float currentOffsetFromMiddle = CalculateMiddleLineOffset();
    // An interrupted boundary bounce-back leaves the wheel out of boundary; the fraction-only
    // reset cannot restore whole-row displacement, so rebound with the full-offset spring.
    if (!isLoop_ && IsOutOfBoundary()) {
        PlaySpringAnimation();
        return;
    }
    float resetOffset = CalculateResetOffset(currentOffsetFromMiddle);
    if (std::abs(resetOffset) >= (pickerItemHeight_ * 0.5f)) {
        InnerHandleScroll(LessNotEqual(resetOffset, 0.0));
    }
    CreateTargetAnimation(resetOffset);
}

void ContainerPickerPattern::ForceResetWithoutAnimation()
{
    float currentOffsetFromMiddle = CalculateMiddleLineOffset();
    currentDelta_ = CalculateResetOffset(currentOffsetFromMiddle);
    PickerMarkDirty();
}

double ContainerPickerPattern::GetCurrentTime() const
{
    struct timeval tv {};
    int32_t result = gettimeofday(&tv, nullptr);
    if (result != 0) {
        return 0.0;
    }

    double sec = static_cast<double>(tv.tv_sec);
    double msec = static_cast<double>(tv.tv_usec / 1000.0); // usec / 1000 is msec
    return (sec * 1000 + msec);                             // sec * 1000 is msec
}

float ContainerPickerPattern::CalculateResetOffset(float totalOffset)
{
    ContainerPickerDirection dir =
        LessOrEqual(totalOffset, 0.0f) ? ContainerPickerDirection::UP : ContainerPickerDirection::DOWN;
    int32_t n = std::trunc(totalOffset) / pickerItemHeight_;
    float distance = std::abs(totalOffset - pickerItemHeight_ * n);
    float resetOffset = 0.0f;
    if (GreatNotEqual(distance, pickerItemHeight_ * 0.5f)) {
        resetOffset = (pickerItemHeight_ - distance) * (dir == ContainerPickerDirection::UP ? POSITIVE : NEGATIVE);
    } else if (LessNotEqual(distance, pickerItemHeight_ * 0.5f)) {
        resetOffset = distance * (dir == ContainerPickerDirection::UP ? NEGATIVE : POSITIVE);
    }
    return resetOffset;
}

float ContainerPickerPattern::CalculateMiddleLineOffset()
{
    auto currentMiddleItem =
        ContainerPickerUtils::CalcCurrentMiddleItem(itemPosition_, height_, totalItemCount_, isLoop_);
    return (currentMiddleItem.second.startPos + currentMiddleItem.second.endPos - height_) / HALF;
}

bool ContainerPickerPattern::IsEnableHaptic() const
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, true);
    auto props = GetLayoutProperty<ContainerPickerLayoutProperty>();
    CHECK_NULL_RETURN(props, true);
    return props->GetEnableHapticFeedbackValue(true);
}

void ContainerPickerPattern::InitOrRefreshHapticController()
{
    if (IsEnableHaptic() && !hapticController_) {
        TAG_LOGI(AceLogTag::ACE_CONTAINER_PICKER, "init haptic controller");
        auto host = GetHost();
        CHECK_NULL_VOID(host);
        auto context = host->GetContext();
        CHECK_NULL_VOID(context);
        context->AddAfterLayoutTask([weak = WeakClaim(this)]() {
            auto pattern = weak.Upgrade();
            CHECK_NULL_VOID(pattern);
            pattern->hapticController_ = PickerAudioHapticFactory::GetInstance();
        });
    } else if (!IsEnableHaptic() && hapticController_) {
        TAG_LOGI(AceLogTag::ACE_CONTAINER_PICKER, "stop haptic controller");
        hapticController_->Stop();
        hapticController_ = nullptr;
    }
    isEnableHaptic_ = IsEnableHaptic();
}

void ContainerPickerPattern::StopHapticController()
{
    if (hapticController_) {
        hapticController_->Stop();
    }
}

void ContainerPickerPattern::PlayHaptic(float offset)
{
    if (isEnableHaptic_ && hapticController_ && isAllowPlayHaptic_) {
        hapticController_->HandleDelta(offset);
    }
}

bool ContainerPickerPattern::InnerHandleScroll(bool isDown)
{
    if (totalItemCount_ == 0) {
        return false;
    }

    if (isEnableHaptic_ && hapticController_ && isAllowPlayHaptic_) {
        hapticController_->PlayOnce();
    }

    if (!IsLoop() && ((isDown && targetIndex_ == totalItemCount_ - 1) || (!isDown && targetIndex_ == 0))) {
        return false;
    }
    return true;
}

void ContainerPickerPattern::OnColorConfigurationUpdate()
{
    SetDefaultTextStyle(true);
    UpdateOriginalItemStyleThemeColors();
    SetSelectedTextStyle(true);

    // Theme-derived indicator colors are snapshotted into the layout property and the paint
    // pass prefers that snapshot. Without this refresh the indicator keeps the previous
    // mode's color (e.g. a white plate invisible on a light picker) until the next scroll.
    auto frameNode = GetHost();
    CHECK_NULL_VOID(frameNode);
    auto layoutProperty = frameNode->GetLayoutPropertyPtr<ContainerPickerLayoutProperty>();
    CHECK_NULL_VOID(layoutProperty);
    auto prevDividerColor = layoutProperty->GetIndicatorDividerColor();
    auto prevBackgroundColor = layoutProperty->GetIndicatorBackgroundColor();
    SyncSelectionIndicatorWithTheme();
    bool themeIndicatorColorChanged =
        layoutProperty->GetIndicatorDividerColor() != prevDividerColor ||
        layoutProperty->GetIndicatorBackgroundColor() != prevBackgroundColor;
    // Always repaint: ReloadResource may rewrite user-set indicator colors later in this
    // pass without dirtying the node. Add MEASURE only when the theme snapshot changed,
    // since content-draw repaint re-executes on a layout pass.
    frameNode->MarkDirtyNode(themeIndicatorColorChanged
        ? (PROPERTY_UPDATE_MEASURE | PROPERTY_UPDATE_RENDER)
    : PROPERTY_UPDATE_RENDER);
}

void ContainerPickerPattern::SyncSelectionIndicatorWithTheme()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto layoutProperty = host->GetLayoutPropertyPtr<ContainerPickerLayoutProperty>();
    CHECK_NULL_VOID(layoutProperty);
    auto theme = host->GetTheme<ContainerPickerTheme>(true);
    CHECK_NULL_VOID(theme);

    const auto& style = indicatorStyle_;
    const auto indicatorType = layoutProperty->GetIndicatorType().value_or(
        static_cast<int32_t>(PickerIndicatorType::BACKGROUND));

    if (indicatorType == static_cast<int32_t>(PickerIndicatorType::DIVIDER)) {
        if (style.isDefaultDividerColor) {
            layoutProperty->UpdateIndicatorDividerColor(theme->GetIndicatorDividerColor());
        }
    } else {
        if (style.isDefaultBackgroundColor) {
            layoutProperty->UpdateIndicatorBackgroundColor(theme->GetIndicatorBackgroundColor());
        }
    }
}

bool ContainerPickerPattern::OnThemeScopeUpdate(int32_t themeScopeId)
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    host->SetNeedCallChildrenUpdate(false);
    if (!host->GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWENTY_SIX)) {
        return false;
    }
    bool result = false;
    auto layoutProperty = host->GetLayoutProperty<ContainerPickerLayoutProperty>();
    CHECK_NULL_RETURN(layoutProperty, result);

    const auto& style = indicatorStyle_;
    const auto indicatorType = layoutProperty->GetIndicatorType().value_or(
        static_cast<int32_t>(PickerIndicatorType::BACKGROUND));
    // Re-sync when a color property is unset, or divider/background color still follows theme (isDefault*) but layout
    // holds a stale snapshot—WithTheme default colors must refresh. Non-color indicator attrs are not considered here.
    bool needThemeResync = !layoutProperty->HasIndicatorDividerColor() ||
                           !layoutProperty->HasIndicatorBackgroundColor();
    if (indicatorType == static_cast<int32_t>(PickerIndicatorType::DIVIDER)) {
        if (style.isDefaultDividerColor && layoutProperty->HasIndicatorDividerColor()) {
            needThemeResync = true;
        }
    } else {
        if (style.isDefaultBackgroundColor && layoutProperty->HasIndicatorBackgroundColor()) {
            needThemeResync = true;
        }
    }

    if (needThemeResync) {
        SyncSelectionIndicatorWithTheme();
    }
    // Item text colors that follow the theme must be refreshed on every theme-scope
    // update. The previous gating (needThemeResync || isUseDefaultFontColor_) left
    // pickers whose indicator colors are all user-set keep stale item colors when
    // only the WithTheme coloeMode flipped (e.g. dark-mode rext left on a light
    // background, invisible).
    SetDefaultTextStyle(true);
    UpdateOriginalItemStyleThemeColors();
    SetSelectedTextStyle(true);
    result = true;
    host->SetNeedCallChildrenUpdate(true);
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE | PROPERTY_UPDATE_RENDER);
    return result;
}

void ContainerPickerPattern::UpdateDividerWidthWithResObj(const RefPtr<ResourceObject>& resObj)
{
    auto pickerNode = GetHost();
    CHECK_NULL_VOID(pickerNode);
    auto property = pickerNode->GetLayoutPropertyPtr<ContainerPickerLayoutProperty>();
    CHECK_NULL_VOID(property);

    CalcDimension strokeWidth;
    if (resObj && ResourceParseUtils::ParseResDimensionVp(resObj, strokeWidth)) {
        property->UpdateIndicatorDividerWidth(strokeWidth);
    } else {
        auto theme = pickerNode->GetTheme<ContainerPickerTheme>(true);
        CHECK_NULL_VOID(theme);
        property->UpdateIndicatorDividerWidth(theme->GetStrokeWidth());
    }
}

void ContainerPickerPattern::UpdateDividerColorWithResObj(const RefPtr<ResourceObject>& resObj)
{
    auto pickerNode = GetHost();
    CHECK_NULL_VOID(pickerNode);
    auto property = pickerNode->GetLayoutPropertyPtr<ContainerPickerLayoutProperty>();
    CHECK_NULL_VOID(property);

    Color color;
    if (resObj && ResourceParseUtils::ParseResColor(resObj, color)) {
        property->UpdateIndicatorDividerColor(color);
    } else {
        auto theme = pickerNode->GetTheme<ContainerPickerTheme>(true);
        CHECK_NULL_VOID(theme);
        property->UpdateIndicatorDividerColor(theme->GetIndicatorDividerColor());
    }
}

void ContainerPickerPattern::UpdateStartMarginWithResObj(const RefPtr<ResourceObject>& resObj)
{
    auto pickerNode = GetHost();
    CHECK_NULL_VOID(pickerNode);
    auto property = pickerNode->GetLayoutPropertyPtr<ContainerPickerLayoutProperty>();
    CHECK_NULL_VOID(property);

    CalcDimension startMargin;
    if (resObj && ResourceParseUtils::ParseResDimensionVp(resObj, startMargin)) {
        property->UpdateIndicatorStartMargin(startMargin);
    } else {
        property->UpdateIndicatorStartMargin(Dimension());
    }
}

void ContainerPickerPattern::UpdateEndMarginWithResObj(const RefPtr<ResourceObject>& resObj)
{
    auto pickerNode = GetHost();
    CHECK_NULL_VOID(pickerNode);
    auto property = pickerNode->GetLayoutPropertyPtr<ContainerPickerLayoutProperty>();
    CHECK_NULL_VOID(property);

    CalcDimension endMargin;
    if (resObj && ResourceParseUtils::ParseResDimensionVp(resObj, endMargin)) {
        property->UpdateIndicatorEndMargin(endMargin);
    } else {
        property->UpdateIndicatorEndMargin(Dimension());
    }
}

void ContainerPickerPattern::UpdateBackgroundColorWithResObj(const RefPtr<ResourceObject>& resObj)
{
    auto pickerNode = GetHost();
    CHECK_NULL_VOID(pickerNode);
    auto property = pickerNode->GetLayoutPropertyPtr<ContainerPickerLayoutProperty>();
    CHECK_NULL_VOID(property);

    Color color;
    if (resObj && ResourceParseUtils::ParseResColor(resObj, color)) {
        property->UpdateIndicatorBackgroundColor(color);
    } else {
        auto theme = pickerNode->GetTheme<ContainerPickerTheme>(true);
        CHECK_NULL_VOID(theme);
        property->UpdateIndicatorBackgroundColor(theme->GetIndicatorBackgroundColor());
    }
}

void ContainerPickerPattern::UpdateBorderRadiusWithResObj(const RefPtr<ResourceObject>& resObj)
{
    auto pickerNode = GetHost();
    CHECK_NULL_VOID(pickerNode);
    auto property = pickerNode->GetLayoutPropertyPtr<ContainerPickerLayoutProperty>();
    CHECK_NULL_VOID(property);

    PickerIndicatorStyle style = GetIndicatorStyleVal();
    if (style.borderRadius->HasResources()) {
        style.borderRadius->ReloadResources();
        NG::BorderRadiusProperty& borderRadiusValue = style.borderRadius.value();
        property->UpdateIndicatorBorderRadius(borderRadiusValue);
    } else if (style.borderRadiusResObj) {
        CalcDimension calcDimension;
        ResourceParseUtils::ParseResDimensionVpNG(style.borderRadiusResObj, calcDimension);
        if (GreatOrEqual(calcDimension.Value(), 0.0f)) {
            NG::BorderRadiusProperty borderRadiusValue = NG::BorderRadiusProperty(calcDimension);
            property->UpdateIndicatorBorderRadius(borderRadiusValue);
        }
    } else {
        property->UpdateIndicatorBorderRadius(BorderRadiusProperty(DEFAULT_RADIUS));
    }
}

void ContainerPickerPattern::InitOnKeyEvent(const RefPtr<FocusHub>& focusHub)
{
    CHECK_NULL_VOID(focusHub);
    focusHub->SetFocusType(FocusType::NODE);
    focusHub->SetFocusable(true);
    focusHub->SetFocusStyleType(FocusStyleType::CUSTOM_REGION);

    auto getInnerPaintRectCallback = [wp = WeakClaim(this)](RoundRect& paintRect) {
        auto pattern = wp.Upgrade();
        if (pattern) {
            pattern->GetInnerFocusPaintRect(paintRect);
        }
    };
    focusHub->SetInnerFocusPaintRectCallback(getInnerPaintRectCallback);

    auto onKeyEvent = [wp = WeakClaim(this)](const KeyEvent& event) -> bool {
        auto pattern = wp.Upgrade();
        if (pattern) {
            return pattern->OnKeyEvent(event);
        }
        return false;
    };
    focusHub->SetOnKeyEventInternal(std::move(onKeyEvent));
}

bool ContainerPickerPattern::OnKeyEvent(const KeyEvent& event)
{
    if (event.action != KeyAction::DOWN) {
        return false;
    }

    if (event.code == KeyCode::KEY_DPAD_UP || event.code == KeyCode::KEY_DPAD_DOWN) {
        return HandleDirectionKey(event.code);
    }
    return false;
}

bool ContainerPickerPattern::HandleDirectionKey(KeyCode code)
{
    bool result = true;
    if (totalItemCount_ == 0) {
        return false;
    }
    switch (code) {
        case KeyCode::KEY_DPAD_UP: {
            int32_t totalCountAndIndex = totalItemCount_ + selectedIndex_ - 1;
            int32_t upIndex = (totalCountAndIndex ? totalCountAndIndex : 0) % totalItemCount_;
            SwipeTo(upIndex);
            selectedIndex_ = upIndex;
            break;
        }

        case KeyCode::KEY_DPAD_DOWN: {
            int32_t downIndex = (totalItemCount_ + selectedIndex_ + 1) % totalItemCount_;
            SwipeTo(downIndex);
            selectedIndex_ = downIndex;
            break;
        }

        default:
            result = false;
            break;
    }
    return result;
}

void ContainerPickerPattern::GetInnerFocusPaintRect(RoundRect& paintRect)
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto geometryNode = host->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto frameRect = geometryNode->GetFrameRect();

    float paintRectWidth = frameRect.Width() - FOCUS_DEFAULT_STROCK_WIDTH.ConvertToPx();
    float paintRectHeight = pickerItemHeight_ - FOCUS_DEFAULT_STROCK_WIDTH.ConvertToPx();
    float offsetX = FOCUS_DEFAULT_STROCK_WIDTH.ConvertToPx() / 2;
    float offsetY = frameRect.Height() / 2 - paintRectHeight / 2;
    paintRect.SetRect(RectF(offsetX, offsetY, paintRectWidth, paintRectHeight));

    paintRect.SetCornerRadius(RoundRect::CornerPos::TOP_LEFT_POS, static_cast<RSScalar>(DEFAULT_RADIUS.ConvertToPx()),
        static_cast<RSScalar>(DEFAULT_RADIUS.ConvertToPx()));
    paintRect.SetCornerRadius(RoundRect::CornerPos::TOP_RIGHT_POS, static_cast<RSScalar>(DEFAULT_RADIUS.ConvertToPx()),
        static_cast<RSScalar>(DEFAULT_RADIUS.ConvertToPx()));
    paintRect.SetCornerRadius(RoundRect::CornerPos::BOTTOM_LEFT_POS,
        static_cast<RSScalar>(DEFAULT_RADIUS.ConvertToPx()), static_cast<RSScalar>(DEFAULT_RADIUS.ConvertToPx()));
    paintRect.SetCornerRadius(RoundRect::CornerPos::BOTTOM_RIGHT_POS,
        static_cast<RSScalar>(DEFAULT_RADIUS.ConvertToPx()), static_cast<RSScalar>(DEFAULT_RADIUS.ConvertToPx()));
}

void ContainerPickerPattern::InitAreaChangeEvent()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto eventHub = host->GetEventHub<EventHub>();
    CHECK_NULL_VOID(eventHub);
    OnAreaChangedFunc onAreaChangedFunc = [pickerNodeWk = WeakPtr<FrameNode>(host)](const RectF& /* oldRect */,
                                              const OffsetF& /* oldOrigin */, const RectF& /* rect */,
                                              const OffsetF& /* origin */) {
        auto pickerNode = pickerNodeWk.Upgrade();
        CHECK_NULL_VOID(pickerNode);
        pickerNode->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
        pickerNode->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
    };
    eventHub->AddInnerOnAreaChangedCallback(host->GetId(), std::move(onAreaChangedFunc));
}

void ContainerPickerPattern::InitAxisAnimator()
{
    CHECK_NULL_VOID(!axisAnimator_);
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    ACE_UINODE_TRACE(host);
    auto pipeline = host->GetContextRefPtr();
    auto axisAnimationCallback = [weak = WeakClaim(this)](float offset) {
        auto scrollable = weak.Upgrade();
        CHECK_NULL_VOID(scrollable);
        scrollable->UpdateDragFRCSceneInfo(0.0f, SceneStatus::RUNNING);
        scrollable->ProcessScrollMotion(offset);
    };
    auto axisAnimationStartCallback = [weak = WeakClaim(this)](float position) {
        auto scrollable = weak.Upgrade();
        CHECK_NULL_VOID(scrollable);
        scrollable->UpdateDragFRCSceneInfo(0.0f, SceneStatus::START);
        scrollable->ProcessScrollMotionStart();
    };
    auto axisAnimationFinishCallback = [weak = WeakClaim(this)]() {
        auto scrollable = weak.Upgrade();
        CHECK_NULL_VOID(scrollable);
        scrollable->UpdateDragFRCSceneInfo(0.0f, SceneStatus::END);
        scrollable->HandleDragEnd(0, 0);
    };
    axisAnimator_ = AceType::MakeRefPtr<AxisAnimator>(std::move(axisAnimationCallback),
        std::move(axisAnimationStartCallback), std::move(axisAnimationFinishCallback));
    axisAnimator_->Initialize(pipeline);
}

void ContainerPickerPattern::StopAxisAnimation()
{
    CHECK_NULL_VOID(axisAnimator_);
    axisAnimator_->StopAxisAnimation();
}

void ContainerPickerPattern::ProcessScrollMotionStart()
{
    mainDeltaSum_ = 0.0f;
    currentDelta_ = 0.0f;
    springOffset_ = 0.0f;
    StopAnimation();
}

void ContainerPickerPattern::ProcessScrollMotion(double position)
{
    dragVelocity_ = 0.0f;
    auto mainDelta = position - currentPos_;
    HandleScroll(mainDelta, SCROLL_FROM_AXIS, NestedState::GESTURE, 0.0f);
    currentPos_ = position;
    PickerMarkDirty();
    // Keep the selected-style gradient driven during mouse-wheel (axis) scrolling as well,
    // matching the touch-drag path (HandleDragUpdate).
    UpdateScrollTextAnimation(static_cast<double>(mainDelta));
}

} // namespace OHOS::Ace::NG
