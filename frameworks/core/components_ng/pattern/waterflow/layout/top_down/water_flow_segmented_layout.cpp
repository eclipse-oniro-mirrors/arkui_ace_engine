/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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

#include "core/components_ng/pattern/waterflow/layout/top_down/water_flow_segmented_layout.h"

#include <limits>

#include "base/geometry/dimension.h"
#include "base/geometry/ng/offset_t.h"
#include "base/log/event_report.h"
#include "base/utils/feature_param.h"
#include "base/utils/utils.h"
#include "core/components/scroll/scroll_controller_base.h"
#include "core/components_ng/base/distributed_ui.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/layout/layout_wrapper.h"
#include "core/components_ng/pattern/lazy_layout/lazy_layout_utils.h"
#include "core/components_ng/pattern/waterflow/layout/top_down/water_flow_layout_info.h"
#include "core/components_ng/pattern/waterflow/layout/water_flow_layout_utils.h"
#include "core/components_ng/pattern/waterflow/water_flow_item_model_ng.h"
#include "core/components_ng/pattern/waterflow/water_flow_layout_property.h"
#include "core/components_ng/pattern/waterflow/water_flow_pattern.h"
#include "core/components_ng/property/measure_utils.h"
#include "core/components_ng/property/templates_parser.h"

namespace OHOS::Ace::NG {
// Sync-cache-in-layout runs inside the current frame's Layout pass: a non-expiring
// deadline keeps every cache build on the cache path (not attached to the render tree)
// and lets MeasureToTarget finish the whole cache range in one go.
constexpr int64_t SYNC_CACHE_LAYOUT_DEADLINE = std::numeric_limits<int64_t>::max();

bool WaterFlowSegmentLayoutBase::IsSectionValid(const RefPtr<WaterFlowLayoutInfoBase>& info, int32_t childrenCnt)
{
    if (info->segmentTails_.empty()) {
        TAG_LOGW(AceLogTag::ACE_WATERFLOW, "Section is empty.");
        return false;
    }
    if (childrenCnt - 1 != info->segmentTails_.back()) {
        TAG_LOGW(AceLogTag::ACE_WATERFLOW,
            "Children count = %{public}d and doesn't match the number provided in Sections, which is %{public}d.",
            childrenCnt, info->segmentTails_.back() + 1);

        auto host = wrapper_->GetHostNode();
        CHECK_NULL_RETURN(host, false);
        int32_t hostId = host->GetAccessibilityId();
        if (hostId == info->GetReportedHostId()) {
            return false;
        }
        std::string subErrorType = "Id = " + std::to_string(host->GetAccessibilityId()) +
                                    ", Sections number = " + std::to_string(childrenCnt) +
                                    ", LazyForEach/Repeat number =" + std::to_string(info->segmentTails_.back() + 1);
        EventReport::ReportScrollableErrorEvent("WaterFlow", ScrollableErrorType::CHILDREN_COUNT_DISMATCH,
            subErrorType);
        info->SetReportedHostId(hostId);
        return false;
    }
    return true;
}

void WaterFlowSegmentedLayout::Measure(LayoutWrapper* wrapper)
{
    InitEnv(wrapper);
    auto host = wrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto pattern = host->GetPattern<WaterFlowPattern>();
    CHECK_NULL_VOID(pattern);
    info_->repeatDifference_ = 0;
    info_->firstRepeatCount_ = 0;
    info_->childrenCount_ = 0;
    pattern->GetRepeatCountInfo(host, info_->repeatDifference_, info_->firstRepeatCount_, info_->childrenCount_);
    info_->axis_ = axis_ = props_->GetAxis();
    auto [idealSize, matchChildren, originalWidth] = WaterFlowLayoutUtils::PreMeasureSelf(wrapper_, axis_);
    MeasureEdges(wrapper, info_, idealSize);
    sections_ = pattern->GetSections();
    const bool emptyEdges = info_->edgeSlots_ && info_->SegmentedItemCount() == 0 &&
        sections_ && sections_->GetSectionInfo().empty();
    const int32_t dataCount = info_->edgeSlots_ ? info_->ItemCnt(info_->childrenCount_) : info_->childrenCount_;
    if (sections_ && !emptyEdges && !IsSectionValid(info_, dataCount)) {
        info_->isDataValid_ = false;
        return;
    }

    InitUnlayoutedItems();

    const float prevOffset = pattern->GetPrevOffset();
    syncLoad_ = props_->GetSyncLoad().value_or(true) || matchChildren ||
                info_->targetIndex_.has_value() || !NearEqual(info_->currentOffset_, prevOffset);
    GetExpandArea(props_, info_);
    // set mainSize_ before Init(), whose dirty scan may measure items
    mainSize_ = GetMainAxisSize(idealSize, axis_);
    Init(idealSize, originalWidth);

    CalcContentOffset(wrapper, info_, mainSize_);
    CalculateContentClipFixOffset(wrapper, info_);
    if (!pattern->IsInitialized()) {
        info_->currentOffset_ += info_->contentStartOffset_;
    }

    PerformMeasurement();

    if (matchChildren) {
        PostMeasureSelf(idealSize);
    }
    info_->lastMainSize_ = mainSize_;

    const int32_t cacheCnt = props_->GetCachedCountValue(info_->defCachedCount_);
    wrapper_->SetCacheCount(cacheCnt);
    if (info_->measureInNextFrame_) {
        return;
    }
    if (props_->GetShowCachedItemsValue(false)) {
        SyncPreloadItems(wrapper_, info_, cacheCnt);
    } else if (!IsSyncCacheLayoutEnabled(wrapper_)) {
        // Sync-cache-in-layout strategy handles cache items inside Layout; skip async preload.
        PreloadItems(wrapper_, info_, cacheCnt);
    }

    measuredStartIndex_ = info_->StartIndex();
    measuredEndIndex_ = info_->EndIndex();
    isLayouted_ = false;
}

void WaterFlowSegmentedLayout::Layout(LayoutWrapper* wrapper)
{
    if (info_->targetPreparation_ && info_->measureInNextFrame_) {
        return;
    }
    if (!info_->isDataValid_) {
        LayoutEdges(wrapper, info_, info_->headerHeight_);
        return;
    }

    InitEnv(wrapper);

    auto padding = props_->CreatePaddingAndBorder();
    auto initialOffset = OffsetF(padding.left.value_or(0.0f), padding.top.value_or(0.0f));

    size_t segmentCnt = itemsCrossSize_.size();
    std::vector<std::vector<float>> crossPos(segmentCnt);
    auto crossSize = wrapper_->GetGeometryNode()->GetPaddingSize().CrossSize(axis_);
    auto layoutDirection = props_->GetNonAutoLayoutDirection();
    auto isRtl = layoutDirection == TextDirection::RTL && axis_ == Axis::VERTICAL;
    // prepare crossPos
    for (size_t i = 0; i < segmentCnt; ++i) {
        float pos = ((axis_ == Axis::VERTICAL) ? info_->margins_[i].left : info_->margins_[i].top).value_or(0.0f);
        for (const auto& len : itemsCrossSize_[i]) {
            crossPos[i].push_back(!isRtl ? pos : crossSize - pos - len);
            pos += len + crossGaps_[i];
        }
    }

    const bool isReverse = props_->IsReverse();
    const int32_t cacheCount = props_->GetCachedCountValue(info_->defCachedCount_);
    if (!props_->HasCachedCount()) {
        info_->UpdateDefaultCachedCount();
    }
    // Sync-cache-in-layout strategy: fill the cache range before the positioning loop so
    // cache items are placed in the same frame (List-style synchronous cache layout),
    // replacing the delayed preload task skipped by Measure.
    const bool syncCacheLayout =
        !props_->GetShowCachedItemsValue(false) && IsSyncCacheLayoutEnabled(wrapper_);
    if (syncCacheLayout) {
        SyncLayoutCacheItems(cacheCount);
    }
    const int32_t maxIdx = std::min(info_->endIndex_ + cacheCount, static_cast<int32_t>(info_->itemInfos_.size() - 1));
    for (int32_t i = std::max(0, info_->startIndex_ - cacheCount); i <= maxIdx; ++i) {
        auto seg = info_->GetSegment(i);
        auto crossIdx = info_->itemInfos_[i].crossIdx;
        if (seg < 0 || seg >= static_cast<int32_t>(crossPos.size()) ||
            crossIdx < 0 || crossIdx >= static_cast<int32_t>(crossPos[seg].size())) {
            continue;
        }
        LayoutItem(i, crossPos[seg][crossIdx], initialOffset, isReverse, syncCacheLayout);
    }
    wrapper_->SetActiveChildRange(info_->NodeIdx(info_->startIndex_), info_->NodeIdx(info_->endIndex_), cacheCount,
        cacheCount, props_->GetShowCachedItemsValue(false));

    LayoutEdges(wrapper_, info_, info_->GetMaxMainHeight());
    UpdateWaterFlowDecodeCacheWindow(wrapper_, cacheCount);
    UpdateOverlay(wrapper_);

    ClearUnlayoutedItems(wrapper_);

    // for compatibility
    info_->firstIndex_ = info_->startIndex_;
}

namespace {
inline float GetMeasuredHeight(const RefPtr<LayoutWrapper>& item, Axis axis)
{
    float height = GetMainAxisSize(item->GetGeometryNode()->GetMarginFrameSize(), axis);
    if (std::isnan(height)) {
        TAG_LOGW(AceLogTag::ACE_WATERFLOW, "Item's height is NaN,reset to 0.0f");
        return 0.0f;
    }

    return height;
}
/**
 * @brief Prepares a jump to the current StartItem.
 *
 * @param info WaterFlowLayoutInfo
 * @param  postJumpOffset set to current StartItem's offset relative to the viewport.
 */
void PrepareJump(const RefPtr<WaterFlowLayoutInfo>& info, std::optional<float>& postJumpOffset)
{
    if (info->endIndex_ == -1 || info->jumpIndex_ != WaterFlowLayoutInfoBase::EMPTY_JUMP_INDEX) {
        // implies that LayoutInfo has already been reset, no need to jump
        return;
    }
    info->jumpIndex_ = std::min(info->startIndex_, info->SegmentedItemCount() - 1);
    info->align_ = ScrollAlign::START;
    float itemOffset = (info->itemInfos_.size() <= static_cast<size_t>(info->startIndex_))
                           ? info->storedOffset_
                           : info->currentOffset_ + info->itemInfos_[info->startIndex_].mainOffset;

    postJumpOffset = itemOffset;
}
} // namespace

int32_t WaterFlowSegmentedLayout::CheckDirtyItem(bool forceMeasure) const
{
    for (int32_t i = info_->startIndex_; i <= info_->endIndex_; ++i) {
        if (static_cast<int32_t>(info_->itemInfos_.size()) <= i) {
            break;
        }
        auto child = wrapper_->GetChildByIndex(info_->edgeSlots_ ? info_->NodeIdx(i) : i);
        const bool itemDirty = IsChildMeasureDirty(child);
        if (!forceMeasure) {
            if (!itemDirty) {
                continue;
            }
            // dirty lazy-layout items are re-measured by MeasureRemainingLazyChild or a refill
            if (child->GetLayoutProperty()->GetNeedLazyLayout()) {
                continue;
            }
        }
        float userDefHeight = WaterFlowLayoutUtils::GetUserDefHeight(sections_, info_->GetSegment(i), i);
        if (NonNegative(userDefHeight) && !itemDirty) {
            continue;
        }
        child = MeasureItem(i,
            { info_->itemInfos_[i].crossIdx, info_->itemInfos_[i].mainOffset }, userDefHeight, std::nullopt);
        if (!child) {
            break;
        }
        if (!NearEqual(GetMeasuredHeight(child, axis_), info_->itemInfos_[i].mainSize)) {
            TAG_LOGI(AceLogTag::ACE_WATERFLOW,
                "item size change. currentIdx:%{public}d,cacheHeight:%{public}f,itemHeight:%{public}f",
                i, info_->itemInfos_[i].mainSize, GetMeasuredHeight(child, axis_));
            return i;
        }
    }
    return -1;
}

void WaterFlowSegmentedLayout::Init(const SizeF& frameSize, double originalWidth)
{
    const bool childDirty = props_->GetPropertyChangeFlag() & PROPERTY_UPDATE_BY_CHILD_REQUEST;
    if (GetUpdateIdx(wrapper_, info_->footerIndex_) >= 0 || wrapper_->ConstraintChanged() || childDirty) {
        info_->targetPreparation_.reset();
    }
    if (sections_) {
        const auto& sections = sections_->GetSectionInfo();
        if (info_->margins_.empty()) {
            // empty margins_ implies a segment change
            auto constraint = props_->GetLayoutConstraint();
            PrepareJump(info_, postJumpOffset_);
            info_->InitMargins(sections, constraint->scaleProperty, constraint->percentReference.Width());
            info_->PrepareSegmentStartPos();
        }
        SegmentedInit(sections, info_->margins_, frameSize);
    } else {
        RegularInit(frameSize, originalWidth);
        if (info_->footerIndex_ >= 0 && !info_->edgeSlots_) {
            InitFooter(frameSize.CrossSize(axis_));
        }
    }

    int32_t updateIdx = info_->edgeSlots_ ? GetUpdateIdx(wrapper_, info_->footerIndex_)
                                        : wrapper_->GetHostNode()->GetChildrenUpdated();
    if (updateIdx != -1) {
        if (updateIdx <= info_->endIndex_) {
            PrepareJump(info_, postJumpOffset_);
        }
        info_->ClearCacheAfterIndex(updateIdx - 1);
    }

    const int32_t dirtyItem = CheckDirtyItem(childDirty);
    if (dirtyItem != -1) {
        PrepareJump(info_, postJumpOffset_);
        info_->ClearCacheAfterIndex(dirtyItem - 1);
        return;
    }

    if (wrapper_->ConstraintChanged()) {
        PrepareJump(info_, postJumpOffset_);
    }
}

void WaterFlowSegmentLayoutBase::SegmentedInit(const std::vector<WaterFlowSections::Section>& options,
    const std::vector<PaddingPropertyF>& margins, const SizeF& frameSize)
{
    auto scale = props_->GetLayoutConstraint()->scaleProperty;
    size_t n = options.size();
    crossGaps_.resize(n);
    mainGaps_.resize(n);
    itemsCrossSize_.resize(n);
    for (size_t i = 0; i < n; ++i) {
        auto rowGap = options[i].rowsGap.value_or(props_->GetRowsGap().value_or(0.0_vp));
        auto columnGap = options[i].columnsGap.value_or(props_->GetColumnsGap().value_or(0.0_vp));
        mainGaps_[i] = ConvertToPx(rowGap, scale, frameSize.Height()).value_or(0.0f);
        crossGaps_[i] = ConvertToPx(columnGap, scale, frameSize.Width()).value_or(0.0f);
        if (axis_ == Axis::HORIZONTAL) {
            std::swap(crossGaps_[i], mainGaps_[i]);
        }

        const auto& margin = margins[i];
        float crossSize = frameSize.CrossSize(axis_) - (axis_ == Axis::VERTICAL ? margin.Width() : margin.Height());
        int32_t crossCnt = std::max(options[i].crossCount.value_or(1), 1);
        itemsCrossSize_[i].resize(crossCnt);
        // crossCnt is guaranteed >= 1 by std::max above, kept for code check
        if (crossCnt == 0) {
            continue;
        }
        float itemSize = (crossSize + crossGaps_[i]) / crossCnt - crossGaps_[i];
        for (int32_t cross = 0; cross < crossCnt; ++cross) {
            itemsCrossSize_[i][cross] = itemSize;
        }
    }
}

void WaterFlowSegmentedLayout::RegularInit(const SizeF& frameSize, double originalWidth)
{
    auto rowsTemplate = props_->GetRowsTemplate().value_or("1fr");
    auto columnsTemplate = props_->GetFinalColumnsTemplate(originalWidth).value_or("");
    auto scale = props_->GetLayoutConstraint()->scaleProperty;
    auto rowsGap = ConvertToPx(props_->GetRowsGap().value_or(0.0_vp), scale, frameSize.Height()).value_or(0);
    auto columnsGap = ConvertToPx(props_->GetColumnsGap().value_or(0.0_vp), scale, frameSize.Width()).value_or(0);
    mainGaps_ = { axis_ == Axis::HORIZONTAL ? columnsGap : rowsGap };
    crossGaps_ = { axis_ == Axis::VERTICAL ? columnsGap : rowsGap };

    auto crossSize = frameSize.CrossSize(axis_);
    std::vector<double> crossLens;
    std::pair<std::vector<double>, double> cross;
    auto childrenCount = info_->SegmentedItemCount();
    if (axis_ == Axis::VERTICAL) {
        cross = ParseTemplateArgs(
            WaterFlowLayoutUtils::PreParseArgs(columnsTemplate), crossSize, crossGaps_[0], childrenCount);
    } else {
        cross = ParseTemplateArgs(
            WaterFlowLayoutUtils::PreParseArgs(rowsTemplate), crossSize, crossGaps_[0], childrenCount);
    }
    crossLens = cross.first;
    if (crossLens.empty()) {
        crossLens.push_back(crossSize);
    }
    crossGaps_ = { cross.second };

    itemsCrossSize_ = { {} };

    if (crossLens.size() < info_->items_[0].size()) {
        auto it = info_->items_[0].find(crossLens.size());
        info_->items_[0].erase(it, info_->items_[0].end());
    }
    int32_t index = 0;
    for (const auto& len : crossLens) {
        itemsCrossSize_[0].push_back(len);
        info_->items_[0].try_emplace(index, std::map<int32_t, std::pair<float, float>>());
        ++index;
    }
    info_->margins_.resize(1);
    if (info_->edgeSlots_ && info_->itemInfos_.empty()) {
        info_->ResetSegmentStartPos();
    }
    info_->segmentTails_ = { (info_->footerIndex_ >= 0 && !info_->edgeSlots_) ? childrenCount - 2 : childrenCount - 1 };
}

void WaterFlowSegmentedLayout::InitFooter(float crossSize)
{
    mainGaps_.emplace_back(0.0f);
    itemsCrossSize_.emplace_back(std::vector<float> { crossSize });

    if (info_->items_.size() == 1) {
        info_->items_.emplace_back();
        info_->items_.back().try_emplace(0);
    }
    info_->margins_.emplace_back();
    auto childrenCount = info_->SegmentedItemCount();
    info_->segmentTails_.emplace_back(childrenCount - 1);

    if (info_->footerIndex_ != childrenCount - 1) {
        info_->footerIndex_ = std::min(info_->footerIndex_, childrenCount - 1);
        info_->ClearCacheAfterIndex(info_->footerIndex_ - 1);
        // re-insert at the end
        auto footer = wrapper_->GetOrCreateChildByIndex(info_->footerIndex_);
        CHECK_NULL_VOID(footer);

        auto waterFlow = wrapper_->GetHostNode();
        waterFlow->RemoveChildAtIndex(info_->footerIndex_);
        footer->GetHostNode()->MountToParent(waterFlow);
        footer->SetActive(false);
        info_->segmentCache_.erase(info_->footerIndex_);
        info_->footerIndex_ = childrenCount - 1;
    }
}

void WaterFlowSegmentedLayout::MeasureOnOffset()
{
    const bool forward = IsForWard();
    if (IsForWard()) {
        MeasureRemainingLazyChild(info_->startIndex_, info_->endIndex_);
        Fill(info_->endIndex_ + 1);
    }

    const int32_t oldStart = info_->startIndex_;
    info_->Sync(mainSize_, canOverScrollStart_, canOverScrollEnd_);

    if (!forward) {
        // measure appearing items when scrolling upwards
        const int32_t bound = std::min(oldStart, info_->endIndex_);
        bool heightChange = false;
        for (int32_t i = info_->startIndex_; i <= bound; ++i) {
            auto item = MeasureItem(i, { info_->itemInfos_[i].crossIdx, info_->itemInfos_[i].mainOffset },
                WaterFlowLayoutUtils::GetUserDefHeight(sections_, info_->GetSegment(i), i), std::nullopt);
            if (!item) {
                break;
            }
            if (!NearEqual(GetMeasuredHeight(item, axis_), info_->itemInfos_[i].mainSize)) {
                TAG_LOGI(AceLogTag::ACE_WATERFLOW,
                    "item size change. currentIdx:%{public}d,cacheHeight:%{public}f,itemHeight:%{public}f",
                    i, info_->itemInfos_[i].mainSize, GetMeasuredHeight(item, axis_));
                // refill from [i] if height doesn't match record
                info_->ClearCacheAfterIndex(i - 1);
                Fill(i);
                info_->Sync(mainSize_, canOverScrollStart_, canOverScrollEnd_);
                heightChange = true;
                break;
            }
        }
        if (!heightChange) {
            MeasureRemainingLazyChild(bound + 1, info_->endIndex_);
        }
    }
}

void WaterFlowSegmentedLayout::MeasureOnJump(int32_t jumpIdx)
{
    if (postJumpOffset_) { // preemptively reset layout range
        info_->startIndex_ = 0;
        info_->endIndex_ = -1;
    }
    if (info_->extraOffset_) {
        postJumpOffset_ = postJumpOffset_.value_or(0.0f) + *info_->extraOffset_;
    }
    auto childrenCount = info_->SegmentedItemCount();
    if (jumpIdx >= childrenCount) {
        return;
    }
    if (jumpIdx == LAST_ITEM) {
        jumpIdx = childrenCount - 1;
    }
    if (jumpIdx >= static_cast<int32_t>(info_->itemInfos_.size())) {
        // prepare items
        MeasureToTarget(jumpIdx, std::nullopt);
    }
    info_->duringPositionCalc_ = false;

    if (jumpIdx < 0 || jumpIdx >= static_cast<int32_t>(info_->itemInfos_.size())) {
        TAG_LOGW(AceLogTag::ACE_WATERFLOW, "jumpIdx %{public}d is out of range, itemInfos_.size() = %{public}zu",
            jumpIdx, info_->itemInfos_.size());
        return;
    }
    // solve offset
    const auto& item = info_->itemInfos_[jumpIdx];
    if (info_->align_ == ScrollAlign::AUTO) {
        info_->align_ = TransformAutoScroll(item);
    }
    if (info_->jumpIndex_ == LAST_ITEM) {
        auto maxHeight = info_->GetMaxMainHeight() - info_->BotMargin();
        if (info_->edgeSlots_) {
            maxHeight += info_->BotMargin() + info_->edgeFooterHeight_;
        }
        info_->currentOffset_ = SolveJumpOffset({ 0, maxHeight, 0 }) + postJumpOffset_.value_or(0.0f);
    } else {
        info_->currentOffset_ = SolveJumpOffset(item) + postJumpOffset_.value_or(0.0f);
    }
    postJumpOffset_.reset();

    Fill(jumpIdx);
    info_->Sync(mainSize_, false, false);

    // after fix the currentOffset_, measure LazyVGrid again.
    MeasureRemainingLazyChild(info_->startIndex_, info_->endIndex_);

    // only if range [startIndex, jumpIdx) isn't measured (used user-defined size)
    if (!sections_) {
        return;
    }
    for (int32_t i = info_->startIndex_; i < jumpIdx; ++i) {
        auto seg = info_->GetSegment(i);
        MeasureItem(i, { info_->itemInfos_[i].crossIdx, info_->itemInfos_[i].mainOffset },
            WaterFlowLayoutUtils::GetUserDefHeight(sections_, seg, i), std::nullopt);
    }
}

ScrollAlign WaterFlowSegmentedLayout::TransformAutoScroll(const WaterFlowLayoutInfo::ItemInfo& item) const
{
    const bool isAbove = LessNotEqual(info_->currentOffset_ + item.mainOffset, info_->contentStartOffset_);
    const bool isBelow =
        GreatNotEqual(info_->currentOffset_ + item.mainOffset + item.mainSize, mainSize_ - info_->contentEndOffset_);
    if (isAbove && isBelow) {
        // possible when the item is larger than viewport
        return ScrollAlign::NONE;
    }
    if (isAbove) {
        return ScrollAlign::START;
    }
    if (isBelow) {
        return ScrollAlign::END;
    }
    return ScrollAlign::NONE;
}

float WaterFlowSegmentedLayout::SolveJumpOffset(const WaterFlowLayoutInfo::ItemInfo& item) const
{
    float offset = info_->currentOffset_;
    switch (info_->align_) {
        case ScrollAlign::START:
            offset = -item.mainOffset + info_->contentStartOffset_;
            break;

        case ScrollAlign::CENTER:
            offset = -(item.mainOffset + item.mainSize / 2.0f) + mainSize_ / 2.0f;
            break;

        case ScrollAlign::END:
            offset = -(item.mainOffset + item.mainSize) + mainSize_ - info_->contentEndOffset_;
            break;
        default:
            break;
    }
    offset = std::min(info_->contentStartOffset_, offset);
    return offset;
}

void WaterFlowSegmentedLayout::MeasureToTarget(int32_t targetIdx, std::optional<int64_t> cacheDeadline, bool force)
{
    targetIdx = std::min(targetIdx, info_->SegmentedItemCount() - 1);
    for (int32_t i = static_cast<int32_t>(info_->itemInfos_.size()); i <= targetIdx; ++i) {
        int32_t seg = info_->GetSegment(i);
        auto position = WaterFlowLayoutUtils::GetItemPosition(info_, i, mainGaps_[seg]);
        float itemHeight = WaterFlowLayoutUtils::GetUserDefHeight(sections_, seg, i);
        if (force || Negative(itemHeight)) {
            auto item =
                MeasureItem(i, { position.crossIndex, position.startMainPos }, itemHeight, cacheDeadline);
            if (item) {
                itemHeight = GetMeasuredHeight(item, axis_);
            }
        }
        info_->RecordItem(i, position, itemHeight);
        if (!cacheDeadline && info_->targetPreparation_ && i < targetIdx &&
            YieldTargetPreparation(wrapper_)) {
            break;
        }
        if (cacheDeadline && GetSysTimestamp() > *cacheDeadline) {
            break;
        }
    }
}

void WaterFlowSegmentedLayout::Fill(int32_t startIdx)
{
    const float viewEndBound = info_->GetViewEndBound(mainSize_);
    for (int32_t i = startIdx; i < info_->SegmentedItemCount(); ++i) {
        auto position = WaterFlowLayoutUtils::GetItemPosition(info_, i, mainGaps_[info_->GetSegment(i)]);
        if (GreatOrEqual(position.startMainPos + info_->currentOffset_, viewEndBound)) {
            break;
        }
        float itemHeight = WaterFlowLayoutUtils::GetUserDefHeight(sections_, info_->GetSegment(i), i);
        auto item = MeasureItem(i, { position.crossIndex, position.startMainPos }, itemHeight, std::nullopt);
        if (!item) {
            continue;
        }
        if (info_->itemInfos_.size() == static_cast<size_t>(i)) {
            info_->RecordItem(i, position, GetMeasuredHeight(item, axis_));
        }
        if (info_->itemInfos_.size() < static_cast<size_t>(i)) {
            TAG_LOGW(AceLogTag::ACE_WATERFLOW, "Fill index %{public}d is out of range, itemInfos_.size() = %{public}zu",
                i, info_->itemInfos_.size());
            break;
        }
        if (!NearEqual(GetMeasuredHeight(item, axis_), info_->itemInfos_[i].mainSize)) {
            TAG_LOGI(AceLogTag::ACE_WATERFLOW,
                "item size change. currentIdx:%{public}d,cacheHeight:%{public}f,itemHeight:%{public}f",
                i, info_->itemInfos_[i].mainSize, GetMeasuredHeight(item, axis_));
            // refill from [i] if height doesn't match record
            info_->ClearCacheAfterIndex(i - 1);
            Fill(i);
            break;
        }
        if (!syncLoad_ && wrapper_->ReachResponseDeadline() &&
            !WaterFlowLayoutUtils::IsScrollPlaceholderEnabled(wrapper_)) {
            info_->measureInNextFrame_ = true;
            break;
        }
    }
}

void WaterFlowSegmentedLayout::MeasureLazyLayoutItem(const RefPtr<LayoutWrapper>& item, int32_t segment,
    int32_t crossIndex, float startMainPos, float userDefMainSize, std::optional<int64_t> deadline) const
{
    auto ref = CreateLazyChildViewPosReference(info_, mainSize_, startMainPos + info_->currentOffset_,
        ReferenceEdge::START, axis_, deadline, true);
    auto itemConstraint = WaterFlowLayoutUtils::CreateChildConstraint(
        { itemsCrossSize_[segment][crossIndex], mainSize_, axis_, NonNegative(userDefMainSize) }, ref, props_, item);
    LazyLayoutUtils::SetStickyInsets(itemConstraint, info_->contentStartOffset_, info_->contentEndOffset_);
    item->Measure(itemConstraint);
}

RefPtr<LayoutWrapper> WaterFlowSegmentedLayout::MeasureItem(
    int32_t idx, std::pair<int32_t, float> position, float userDefMainSize, std::optional<int64_t> deadline) const
{
    // Scroll placeholder funnel entry (same as the other two algorithms): the
    // budget pre-check, shell mounting and the acquisition substitution all
    // live in WaterFlowLayoutUtils::GetWaterFlowItem — its build scope replaces
    // the local one this function used to carry.
    auto item = WaterFlowLayoutUtils::GetWaterFlowItem(
        wrapper_, info_->edgeSlots_ ? info_->NodeIdx(idx) : idx, !deadline.has_value(), deadline.has_value());
    CHECK_NULL_RETURN(item, nullptr);
    // override user-defined main size
    if (NonNegative(userDefMainSize)) {
        WaterFlowLayoutUtils::UpdateItemIdealSize(item, axis_, userDefMainSize);
    }
    auto seg = info_->GetSegment(idx);
    if (itemsCrossSize_[seg].size() == 1 && item->GetLayoutProperty()->GetNeedLazyLayout()) {
        MeasureLazyLayoutItem(item, seg, position.first, position.second, userDefMainSize, deadline);
        auto adjustOffset = WaterFlowLayoutUtils::GetAdjustOffset(item);
        const bool includeEndOffset = idx < info_->endIndex_ || !IsForWard();
        const bool needReanchor =
            AdjustLazyChildOffset(info_->currentOffset_, info_->contentStartOffset_, adjustOffset.start,
                adjustOffset.end, includeEndOffset, deadline.has_value());
        if (needReanchor) {
            // Remeasure to rebuild the active window at the start boundary.
            MeasureLazyLayoutItem(item, seg, position.first, position.second, userDefMainSize, deadline);
            ConsumeLazyChildReanchorOffset(item, idx);
        }
        if (postJumpOffset_ && needReanchor) {
            // Re-anchoring discards the previous jump anchor.
            *postJumpOffset_ = 0.0f;
        } else if (postJumpOffset_) {
            *postJumpOffset_ -= adjustOffset.start;
        }
    } else {
        item->Measure(WaterFlowLayoutUtils::CreateChildConstraint(
            { itemsCrossSize_[seg][position.first], mainSize_, axis_, NonNegative(userDefMainSize) }, props_, item));
    }
    if (deadline.has_value()) {
        item->Layout();
        item->SetActive(false);
    }
    return item;
}

void WaterFlowSegmentedLayout::PostMeasureSelf(SizeF size)
{
    mainSize_ = info_->maxHeight_;
    size.SetMainSize(mainSize_, axis_);
    AddPaddingToSize(props_->CreatePaddingAndBorder(), size);
    wrapper_->GetGeometryNode()->SetFrameSize(size);
}

void WaterFlowSegmentedLayout::LayoutItem(
    int32_t idx, float crossPos, const OffsetF& padding, bool isReverse, bool syncCacheLayout)
{
    const bool isCache = IsCache(info_, idx);
    const auto& item = info_->itemInfos_[idx];
    auto mainOffset = item.mainOffset + info_->currentOffset_;
    if (isReverse) {
        mainOffset = mainSize_ - item.mainSize - mainOffset;
    }

    OffsetF offset = (axis_ == Axis::VERTICAL) ? OffsetF(crossPos, mainOffset) : OffsetF(mainOffset, crossPos);
    // Shell-aware lookup: a live placeholder shell of this index is invisible
    // to the plain lazy index walk, and skipping it here would leave the
    // measured shell at the stale origin offset (blank reserved slot).
    auto wrapper = WaterFlowLayoutUtils::GetWaterFlowItemForLayout(
        wrapper_, info_->edgeSlots_ ? info_->NodeIdx(idx) : idx, isCache);
    CHECK_NULL_VOID(wrapper);
    wrapper->GetGeometryNode()->SetMarginFrameOffset(offset + padding);
    if (isCache && syncCacheLayout) {
        // Sync-cache-in-layout: deactivate cache items explicitly in the same frame,
        // mirroring List's per-item SetActive(show) during cached item layout.
        wrapper->SetActive(false);
    }
    if (CheckNeedLayout(wrapper, isCache)) {
        wrapper->Layout();
    } else {
        wrapper->GetHostNode()->ForceSyncGeometryNode();
    }
    auto frameNode = AceType::DynamicCast<FrameNode>(wrapper);
    if (frameNode) {
        frameNode->MarkAndCheckNewOpIncNode(axis_);
    }

    // recode restore info
    if (idx == info_->startIndex_) {
        info_->storedOffset_ = mainOffset;
    }
}

bool WaterFlowSegmentedLayout::PreloadItem(LayoutWrapper* host, int32_t itemIdx, int64_t deadline)
{
    InitEnv(host);
    if (itemIdx < static_cast<int32_t>(info_->itemInfos_.size())) {
        // Same raw-index contract as MeasureItem. Legacy segmented footer stays at the tail.
        const int32_t childIdx = info_->edgeSlots_ ? info_->NodeIdx(itemIdx) : itemIdx;
        return WaterFlowLayoutUtils::GetWaterFlowItem(host, childIdx, false, true);
    }
    MeasureToTarget(itemIdx, deadline, true);
    return true;
}

void WaterFlowSegmentedLayout::SyncPreloadItem(LayoutWrapper* host, int32_t itemIdx)
{
    if (itemIdx >= static_cast<int32_t>(info_->itemInfos_.size())) {
        MeasureToTarget(itemIdx, std::nullopt, true);
    } else {
        int32_t seg = info_->GetSegment(itemIdx);
        MeasureItem(itemIdx, { info_->itemInfos_[itemIdx].crossIdx, info_->itemInfos_[itemIdx].mainOffset },
            WaterFlowLayoutUtils::GetUserDefHeight(sections_, seg, itemIdx), std::nullopt);
    }
}

void WaterFlowSegmentedLayout::SyncLayoutCacheItems(int32_t cachedCount)
{
    if (cachedCount <= 0 || info_->measureInNextFrame_ || info_->startIndex_ > info_->endIndex_) {
        return;
    }
    // The footer shares the FlowItem numbering as the last segment's tail; the cache range
    // covers regular FlowItems only. Edge slots also drop the header from that count.
    const int32_t itemCnt = info_->edgeSlots_ ? info_->ItemCnt(info_->GetChildrenCount())
                                              : info_->GetChildrenCount() - (info_->footerIndex_ >= 0 ? 1 : 0);
    // Tail: MeasureToTarget starts from the first unrecorded item on its own (records grow
    // contiguously from index 0) and never re-measures recorded items, so unlike TOP_DOWN no
    // anchor re-activation is needed here. With a non-expiring deadline it builds each new
    // item on the cache path (not attached to the render tree), measures, records and
    // deactivates it — the same steps the delayed preload task performs through PreloadItem.
    const int32_t endBound = std::min(itemCnt - 1, info_->endIndex_ + cachedCount);
    if (endBound >= static_cast<int32_t>(info_->itemInfos_.size())) {
        MeasureToTarget(endBound, SYNC_CACHE_LAYOUT_DEADLINE, true);
    }
    // Recorded tail items: an existing node still needs the in-frame subtree layout. After
    // an insert above the preload area a fast scroll away and back re-measures the tail
    // items on the main fill path (jump / MeasureToTarget with no deadline), which never
    // lays items out, and the positioning loop only syncs geometry for clean-flag cache
    // items (CheckNeedLayout gates on !isCache) — without this Layout the tail preload
    // items keep stale subtree layouts. The measure is not repeated here: re-running
    // MeasureItem's cache branch would re-apply the lazy-child offset adjustment to
    // info_->currentOffset_ (AdjustLazyChildOffset). A node evicted from the lazy
    // builder's caches (cache-built nodes can be reclaimed off-frame) is rebuilt through
    // the cache path and measured with the recorded position / user-defined size, so it
    // enters the cache fully laid out instead of mirroring the async build-only branch.
    for (int32_t idx = info_->endIndex_ + 1; idx <= endBound; ++idx) {
        if (idx >= static_cast<int32_t>(info_->itemInfos_.size())) {
            continue;
        }
        const auto& existing =
            wrapper_->GetChildByIndex(info_->edgeSlots_ ? info_->NodeIdx(idx) : idx, true);
        if (existing) {
            existing->Layout();
            existing->SetActive(false);
            continue;
        }
        MeasureItem(idx, { info_->itemInfos_[idx].crossIdx, info_->itemInfos_[idx].mainOffset },
            WaterFlowLayoutUtils::GetUserDefHeight(sections_, info_->GetSegment(idx), idx),
            SYNC_CACHE_LAYOUT_DEADLINE);
    }
    // Head: records above the viewport always exist (positions are recorded sequentially
    // from index 0), so only nodes can be missing. Missing nodes are rebuilt through the
    // cache path and measured with the recorded position / user-defined size; MeasureItem's
    // cache branch lays out and deactivates each rebuilt item. Existing nodes still need the
    // in-frame subtree layout: after an insert above the preload area the jump / MeasureToTarget
    // re-measures the head items on the main fill path, which never lays items out, and the
    // positioning loop only syncs geometry for clean-flag cache items (CheckNeedLayout gates
    // on !isCache) — without this Layout the head preload items keep stale subtree layouts.
    // The measure is not repeated here: re-running MeasureItem's cache branch would re-apply
    // the lazy-child offset adjustment to info_->currentOffset_ (AdjustLazyChildOffset), so
    // only the missing layout step mirrors it.
    const int32_t startBound = std::max(0, info_->startIndex_ - cachedCount);
    for (int32_t idx = info_->startIndex_ - 1; idx >= startBound; --idx) {
        if (idx >= static_cast<int32_t>(info_->itemInfos_.size())) {
            continue;
        }
        const auto& existing =
            wrapper_->GetChildByIndex(info_->edgeSlots_ ? info_->NodeIdx(idx) : idx, true);
        if (existing) {
            existing->Layout();
            existing->SetActive(false);
            continue;
        }
        MeasureItem(idx, { info_->itemInfos_[idx].crossIdx, info_->itemInfos_[idx].mainOffset },
            WaterFlowLayoutUtils::GetUserDefHeight(sections_, info_->GetSegment(idx), idx),
            SYNC_CACHE_LAYOUT_DEADLINE);
    }
}

void WaterFlowSegmentedLayout::MeasureRemainingLazyChild(int32_t startIdx, int32_t endIdx, bool forward)
{
    for (int32_t idx = startIdx; idx <= endIdx; idx++) {
        auto item = wrapper_->GetChildByIndex(info_->edgeSlots_ ? info_->NodeIdx(idx) : idx);
        CHECK_NULL_VOID(item);
        auto itemLayoutProperty = item->GetLayoutProperty();
        if (itemLayoutProperty->GetNeedLazyLayout()) {
            int32_t seg = info_->GetSegment(idx);
            MeasureItem(idx, { info_->itemInfos_[idx].crossIdx, info_->itemInfos_[idx].mainOffset },
                WaterFlowLayoutUtils::GetUserDefHeight(sections_, seg, idx), std::nullopt);
            if (!NearEqual(GetMeasuredHeight(item, axis_), info_->itemInfos_[idx].mainSize)) {
                TAG_LOGI(AceLogTag::ACE_WATERFLOW,
                    "item size change. currentIdx:%{public}d,cacheHeight:%{public}f,itemHeight:%{public}f",
                    idx, info_->itemInfos_[idx].mainSize, GetMeasuredHeight(item, axis_));
                // refill from [idx] if height doesn't match record
                info_->ClearCacheAfterIndex(idx - 1);
                Fill(idx);
                info_->Sync(mainSize_, canOverScrollStart_, canOverScrollEnd_);
                break;
            }
        }
    }
}

bool WaterFlowSegmentedLayout::IsForWard() const
{
    auto wrapper = wrapper_->GetHostNode();
    CHECK_NULL_RETURN(wrapper, false);
    const float prevOffset = wrapper->GetPattern<WaterFlowPattern>()->GetPrevOffset();
    return LessOrEqual(info_->currentOffset_, prevOffset) || info_->endIndex_ == -1;
}

void WaterFlowSegmentedLayout::PerformMeasurement()
{
    if (info_->jumpIndex_ != WaterFlowLayoutInfoBase::EMPTY_JUMP_INDEX) {
        MeasureOnJump(info_->jumpIndex_);
        info_->jumpIndex_ = WaterFlowLayoutInfoBase::EMPTY_JUMP_INDEX;
    } else if (info_->targetIndex_) {
        BeginTargetPreparation();
        MeasureToTarget(*info_->targetIndex_, std::nullopt);
        ReleaseTargetPreparationItems(wrapper_);
        if (!info_->measureInNextFrame_) {
            info_->targetIndex_.reset();
            info_->duringPositionCalc_ = false;
        }
    } else {
        MeasureOnOffset();
    }
}
} // namespace OHOS::Ace::NG
