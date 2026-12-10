/*
 * Copyright (c) 2023-2025 Huawei Device Co., Ltd.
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

#include "core/components_ng/pattern/grid/irregular/grid_irregular_layout_algorithm.h"

#include <cmath>

#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/grid/grid_layout_property.h"
#include "core/components_ng/pattern/grid/grid_pattern.h"
#include "core/components_ng/pattern/grid/grid_utils.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/components_ng/pattern/grid/irregular/grid_irregular_filler.h"
#include "core/components_ng/pattern/grid/irregular/grid_layout_range_solver.h"
#include "core/components_ng/pattern/grid/irregular/grid_layout_utils.h"
#include "core/components_ng/pattern/scrollable/scrollable_utils.h"
#include "core/components_ng/property/position_property.h"
#include "core/components_ng/property/templates_parser.h"

namespace OHOS::Ace::NG {
namespace {
GridIrregularFiller::FillParameters GetFillParameters(const RefPtr<FrameNode>& host, const GridLayoutInfo& info,
    double originalWidth)
{
    const auto& contentSize = host->GetGeometryNode()->GetContentSize();
    auto props = AceType::DynamicCast<GridLayoutProperty>(host->GetLayoutProperty());
    auto crossGap = GridUtils::GetCrossGap(props, contentSize, info.axis_);
    auto mainGap = GridUtils::GetMainGap(props, contentSize, info.axis_);
    std::string args = info.axis_ == Axis::VERTICAL
                           ? props->GetFinalColumnsTemplate(originalWidth).value_or("")
                           : props->GetRowsTemplate().value_or("");
    const float crossSize = contentSize.CrossSize(info.axis_);
    auto res = ParseTemplateArgs(GridUtils::ParseArgs(args), crossSize, crossGap, info.GetChildrenCount());
    auto crossLens = std::vector<float>(res.first.begin(), res.first.end());
    if (crossLens.empty()) {
        crossLens.push_back(crossSize);
    }
    crossGap = res.second;
    return { crossLens, crossGap, mainGap };
}
} // namespace

void GridIrregularLayoutAlgorithm::SetFastScrollTargetForLayout(const GridFastScrollTarget& target)
{
    const int32_t index = target.index == LAST_ITEM ? info_.GetChildrenCount() - 1 : target.index;
    if (!IsFastScrollEnabled(target.mode) || !std::isfinite(target.extraOffsetPx) ||
        index < 0 || index >= info_.GetChildrenCount()) {
        return;
    }
    info_.targetIndex_.reset();
    info_.jumpIndex_ = index;
    info_.scrollAlign_ = target.align;
    info_.extraOffset_ = -target.extraOffsetPx;
    fastScrollLayout_ = true;
    fastScrollAutoAlign_ = target.preserveAutoAlignment;
}

void GridIrregularLayoutAlgorithm::PrepareFastScroll(float mainSize)
{
    if (!info_.fastScrollTarget_ || !std::isfinite(mainSize) || NonPositive(mainSize) || info_.crossCount_ <= 0) {
        return;
    }
    const auto request = *info_.fastScrollTarget_;
    const int32_t index = request.index == LAST_ITEM ? info_.GetChildrenCount() - 1 : request.index;
    if (index < 0 || index >= info_.GetChildrenCount()) {
        return;
    }
    GridIrregularLayoutAlgorithm preparation(info_);
    preparation.info_.ResetFastScroll();
    preparation.SetFastScrollTargetForLayout(request);
    preparation.fastScrollPreparationOnly_ = true;
    preparation.contentClipMode_ = contentClipMode_;
    preparation.clipShapeRect_ = clipShapeRect_;
    preparation.safeAreaPad_ = safeAreaPad_;
    preparation.Measure(wrapper_);
    if (preparation.MeasureInNextFrame()) {
        return;
    }
    auto rect = preparation.GetFastScrollTargetRect(index);
    if (!rect || !std::isfinite(rect->Left()) || !std::isfinite(rect->Top()) ||
        !std::isfinite(rect->Width()) || !std::isfinite(rect->Height())) {
        return;
    }
    const float offset = preparation.info_.GetFastScrollOffset(mainGap_, info_.lineHeightMap_);
    if (!std::isfinite(offset)) {
        return;
    }
    const bool reverse = info_.axis_ == Axis::HORIZONTAL &&
        wrapper_->GetLayoutProperty()->GetNonAutoLayoutDirection() == TextDirection::RTL;
    rect->SetOffset(rect->GetOffset() + OffsetF(0.0f, reverse ? -offset : offset, info_.axis_));
    info_.fastScrollGeometry_ = GridFastScrollGeometry { *rect, offset,
        std::min({ info_.startIndex_, index, preparation.info_.startIndex_ }),
        std::max({ info_.endIndex_, index, preparation.info_.endIndex_ }), true };
}

void GridIrregularLayoutAlgorithm::Measure(LayoutWrapper* layoutWrapper)
{
    info_.fastScrollGeometry_.reset();
    if (info_.GetChildrenCount() <= 0) {
        // The early return bypasses CalculateContentClipFixOffset's reset;
        // clear the extension state explicitly (C-4).
        info_.ClearContentClipExtension();
        return;
    }
    wrapper_ = layoutWrapper;
    auto props = DynamicCast<GridLayoutProperty>(wrapper_->GetLayoutProperty());

    float mainSize = MeasureSelf(props);
    CalcContentOffset(wrapper_, mainSize);
    auto layoutPolicy = props->GetLayoutPolicyProperty();
    auto axisLayoutPolicy = CreateAxisLayoutPolicy(layoutPolicy, info_.axis_);
    if (layoutPolicy.has_value()) {
        if (axisLayoutPolicy.IsMainAxisFix()) {
            frameSize_.SetMainSize(LayoutInfinity<float>(), info_.axis_);
        }
    }
    bool matchChildren = ShouldMatchChildrenByLayoutPolicy(mainSize, layoutPolicy, info_.axis_);
    Init(props);
    CalculateContentClipFixOffset(wrapper_, mainSize);

    if (info_.targetIndex_) {
        MeasureToTarget();
        info_.targetIndex_.reset();
    }

    if (info_.jumpIndex_ != EMPTY_JUMP_INDEX) {
        MeasureOnJump(mainSize);
    } else {
        MeasureOnOffset(mainSize);
    }
    info_.SyncReportRange(mainSize, mainGap_);

    if (props->GetAlignItems().value_or(GridItemAlignment::DEFAULT) == GridItemAlignment::STRETCH) {
        GridLayoutBaseAlgorithm::AdjustChildrenHeight(layoutWrapper);
    }

    UpdateLayoutInfo();
    if (matchChildren) {
        AdaptToChildMainSize(props, mainSize, frameSize_);
    }
    if (fastScrollPreparationOnly_) {
        return;
    }
    if (!fastScrollLayout_) {
        PrepareFastScroll(mainSize);
    }
    const int32_t cacheCnt = props->GetCachedCountValue(info_.defCachedCount_) * info_.crossCount_;
    if (props->GetShowCachedItemsValue(false)) {
        SyncPreloadItems(cacheCnt);
    } else if (!IsSyncCacheLayoutEnabled(wrapper_)) {
        // Sync-cache-in-layout strategy: cache items are built, measured and deactivated
        // synchronously during Layout (SyncLayoutCacheItems); skip the delayed task.
        PreloadItems(cacheCnt);
    }
}

void GridIrregularLayoutAlgorithm::Layout(LayoutWrapper* layoutWrapper)
{
    const auto& info = info_;
    if (info.childrenCount_ <= 0) {
        return;
    }
    wrapper_ = layoutWrapper;
    auto props = DynamicCast<GridLayoutProperty>(wrapper_->GetLayoutProperty());
    CHECK_NULL_VOID(props);

    const int32_t cacheLines = props->GetCachedCountValue(info.defCachedCount_);
    if (!props->HasCachedCount()) {
        info_.UpdateDefaultCachedCount();
    }
    // Resolve the strategy once per Layout: LayoutChildren below used to re-check it per
    // item, walking host -> pattern -> flag every time. syncCacheLayout gates the
    // Layout-phase sync cache itself (mutually exclusive with shown caches);
    // syncCacheLayoutChild only tells LayoutChildren that the feature is attached, so its
    // index-window adjustments also cover shown caches and stay inert without the child.
    const bool syncCacheLayoutChild = IsSyncCacheLayoutEnabled(layoutWrapper);
    const bool syncCacheLayout = !props->GetShowCachedItemsValue(false) && syncCacheLayoutChild;
    if (syncCacheLayout) {
        SyncLayoutCacheItems(cacheLines * info_.crossCount_);
    }
    auto cachedItemCnt = LayoutChildren(info.currentOffset_, cacheLines, syncCacheLayout, syncCacheLayoutChild);

    if (!props->GetShowCachedItemsValue(false)) {
        // only use accurate counting method when cached items need to be shown
        cachedItemCnt.first = cachedItemCnt.second = cacheLines * info.crossCount_;
    }
    LostChildFocusToSelf(layoutWrapper, std::min(info.startIndex_, info.endIndex_) - cachedItemCnt.first,
        info.endIndex_ + cachedItemCnt.second);
    int32_t startIndex = std::min(info.startIndex_, info.endIndex_);
    int32_t endIndex = info.endIndex_;
    if (info.isOnMoveDragUpdate_ && !info.isOnMoveGridChange_) {
        if (info.fromDragIndex_ >= 0) {
            startIndex = std::min(startIndex, info.fromDragIndex_);
            endIndex = std::max(endIndex, info.fromDragIndex_);
        }
        if (info.toDragIndex_ >= 0) {
            startIndex = std::min(startIndex, info.toDragIndex_);
            endIndex = std::max(endIndex, info.toDragIndex_);
        }
    }
    wrapper_->SetActiveChildRange(startIndex, endIndex, cachedItemCnt.first,
        cachedItemCnt.second, props->GetShowCachedItemsValue(false));
    wrapper_->SetCacheCount(cachedItemCnt.first);
    UpdateGridDecodeCacheWindow(wrapper_, cacheLines);
    UpdateOverlay(wrapper_);
    fastScrollLayout_ = false;
}

float GridIrregularLayoutAlgorithm::MeasureSelf(const RefPtr<GridLayoutProperty>& props)
{
    // set self size
    frameSize_ = CreateIdealSize(props->GetLayoutConstraint().value(), info_.axis_, props->GetMeasureType(), true);
    originalWidth_ = frameSize_.Width();
    wrapper_->GetGeometryNode()->SetFrameSize(frameSize_);

    // set content size
    const auto& padding = props->CreatePaddingAndBorder();
    wrapper_->GetGeometryNode()->UpdatePaddingWithBorder(padding);
    MinusPaddingToSize(padding, frameSize_);
    info_.contentEndPadding_ = ScrollableUtils::CheckHeightExpansion(props, info_.axis_);
    frameSize_.AddHeight(info_.contentEndPadding_);
    wrapper_->GetGeometryNode()->SetContentSize(frameSize_);

    return frameSize_.MainSize(info_.axis_);
}

void GridIrregularLayoutAlgorithm::Init(const RefPtr<GridLayoutProperty>& props)
{
    const auto& contentSize = wrapper_->GetGeometryNode()->GetContentSize();
    crossGap_ = GridUtils::GetCrossGap(props, contentSize, info_.axis_);
    mainGap_ = GridUtils::GetMainGap(props, contentSize, info_.axis_);

    std::string args;
    if (props->GetRowsTemplate()) {
        info_.axis_ = Axis::HORIZONTAL;
        args = props->GetRowsTemplate().value_or("");
    } else {
        info_.axis_ = Axis::VERTICAL;
        args = props->GetFinalColumnsTemplate(originalWidth_).value_or("");
    }

    const float crossSize = contentSize.CrossSize(info_.axis_);
    auto res = ParseTemplateArgs(GridUtils::ParseArgs(args), crossSize, crossGap_, info_.GetChildrenCount());

    crossLens_ = std::vector<float>(res.first.begin(), res.first.end());
    if (crossLens_.empty()) {
        crossLens_.push_back(crossSize);
    }

    crossGap_ = res.second;

    info_.crossCount_ = static_cast<int32_t>(crossLens_.size());
    CheckForReset();

    auto host = wrapper_->GetHostNode();
    CHECK_NULL_VOID(host);
    auto pattern = host->GetPattern<GridPattern>();
    CHECK_NULL_VOID(pattern);
    if (!pattern->IsInitialized()) {
        info_.currentOffset_ += info_.contentStartOffset_;
    }
}

namespace {
inline void PrepareJumpOnReset(GridLayoutInfo& info, float* postJumpOffset)
{
    if (info.jumpIndex_ == EMPTY_JUMP_INDEX) {
        *postJumpOffset = info.currentOffset_;
        info.jumpIndex_ = std::min(info.startIndex_, info.childrenCount_ - 1);
        info.scrollAlign_ = ScrollAlign::START;
    }
}
inline void ResetMaps(GridLayoutInfo& info)
{
    info.gridMatrix_.clear();
    info.lineHeightMap_.clear();
}
inline void ResetLayoutRange(GridLayoutInfo& info)
{
    info.startIndex_ = 0;
    info.endIndex_ = -1;
    info.startMainLineIndex_ = 0;
    info.endMainLineIndex_ = -1;
    info.currentOffset_ = info.contentStartOffset_;
    info.prevOffset_ = info.contentStartOffset_;
}
} // namespace

void GridIrregularLayoutAlgorithm::CheckForReset()
{
    auto host = wrapper_->GetHostNode();
    CHECK_NULL_VOID(host);
    if (info_.IsResetted() ||
        (info_.gridMatrix_.empty() && info_.startIndex_ == 0 && !NearZero(info_.currentOffset_))) {
        // reset layout info_ and perform jump to current startIndex
        PrepareJumpOnReset(info_, &postJumpOffset_);
        ResetMaps(info_);
        ResetLayoutRange(info_);
        ResetFocusedIndex(wrapper_);
        host->ChildrenUpdatedFrom(-1);
        return;
    }

    int32_t updateIdx = host->GetChildrenUpdated();
    if (updateIdx != -1) {
        auto it = info_.FindInMatrix(updateIdx);
        if (it != info_.gridMatrix_.end()) {
            info_.ClearHeightsToEnd(it->first);
            info_.ClearMatrixToEnd(updateIdx, it->first);
        }
        if (updateIdx <= info_.endIndex_) {
            PrepareJumpOnReset(info_, &postJumpOffset_);
            ResetLayoutRange(info_);
            ResetFocusedIndex(wrapper_);
        }
        host->ChildrenUpdatedFrom(-1);
        return;
    }

    auto property = wrapper_->GetLayoutProperty();
    CHECK_NULL_VOID(property);
    if (property->GetPropertyChangeFlag() & PROPERTY_UPDATE_BY_CHILD_REQUEST) {
        auto mainSize = wrapper_->GetGeometryNode()->GetContentSize().MainSize(info_.axis_);
        overscrollOffsetBeforeJump_ =
            -info_.GetDistanceToBottom(mainSize, info_.GetTotalHeightOfItemsInView(mainGap_, true), mainGap_);
        info_.lineHeightMap_.clear();
        PrepareJumpOnReset(info_, &postJumpOffset_);
        ResetLayoutRange(info_);
        ResetFocusedIndex(wrapper_);
        return;
    }

    if (wrapper_->ConstraintChanged()) {
        // need to remeasure all items in current view
        info_.lineHeightMap_.clear();
        PrepareJumpOnReset(info_, &postJumpOffset_);
    }
}

void GridIrregularLayoutAlgorithm::MeasureOnOffset(float mainSize)
{
    if (TrySkipping(mainSize)) {
        return;
    }

    if (GreatNotEqual(info_.currentOffset_, info_.prevOffset_)) {
        MeasureBackward(mainSize);
    } else {
        MeasureForward(mainSize);
    }
}

namespace {
inline void UpdateStartInfo(GridLayoutInfo& info, const GridLayoutRangeSolver::StartingRowInfo& res)
{
    info.startMainLineIndex_ = res.row;
    info.currentOffset_ = res.pos;
    info.startIndex_ = res.idx;
}

inline float GetPrevHeight(const GridLayoutInfo& info, float mainGap)
{
    return info.GetHeightInRange(info.startMainLineIndex_, info.endMainLineIndex_, mainGap);
}
} // namespace

void GridIrregularLayoutAlgorithm::MeasureForward(float mainSize)
{
    float heightToFill = info_.GetViewEndBound(mainSize) - info_.currentOffset_ - GetPrevHeight(info_, mainGap_);
    if (Positive(heightToFill)) {
        GridIrregularFiller filler(&info_, wrapper_);
        filler.Fill({ crossLens_, crossGap_, mainGap_ }, heightToFill, info_.endMainLineIndex_);
    }

    GridLayoutRangeSolver solver(&info_, wrapper_);
    auto res = solver.FindStartingRow(mainGap_);
    UpdateStartInfo(info_, res);
    auto [endMainLineIdx, endIdx] =
        solver.SolveForwardForEndIdx(mainGap_, info_.GetViewEndBound(mainSize) - res.pos, res.row);
    info_.endMainLineIndex_ = endMainLineIdx;
    info_.endIndex_ = endIdx;

    if (info_.startIndex_ == 0 && GreatOrEqual(info_.currentOffset_, info_.contentStartOffset_)) {
        if (!canOverScrollStart_) {
            info_.currentOffset_ = info_.contentStartOffset_;
        }
        return;
    }
    // adjust offset
    if (!canOverScrollEnd_ && info_.endIndex_ == info_.GetChildrenCount() - 1) {
        float overDis =
            -info_.GetDistanceToBottom(mainSize, info_.GetTotalHeightOfItemsInView(mainGap_, true), mainGap_);
        if (Negative(overDis)) {
            return;
        }
        info_.currentOffset_ += overDis;
        if (Positive(info_.currentOffset_)) {
            MeasureBackward(mainSize, true);
        }
    }
}

void GridIrregularLayoutAlgorithm::MeasureBackward(float mainSize, bool toAdjust)
{
    // skip adding starting lines that are outside viewport in LayoutIrregular
    auto [it, offset] = info_.SkipLinesAboveView(mainGap_);
    GridIrregularFiller filler(&info_, wrapper_);
    // Start extension area: targetLen includes startFixOffset_ so rows inside
    // the start extension participate in measuring. Adding 0 when
    // startFixOffset_ == 0 (unset/CONTENT_ONLY) is an identity, matching the
    // original behavior.
    float targetLen = offset + it->second + mainGap_ + info_.startFixOffset_;
    filler.MeasureBackward({ crossLens_, crossGap_, mainGap_ }, targetLen, it->first);

    GridLayoutRangeSolver solver(&info_, wrapper_);
    auto res = solver.FindStartingRow(mainGap_);
    if ((toAdjust || !canOverScrollStart_) && res.row == 0) {
        res.pos = std::min(res.pos, info_.contentStartOffset_);
    }
    UpdateStartInfo(info_, res);

    auto [endLine, endIdx] = solver.SolveForwardForEndIdx(mainGap_, info_.GetViewEndBound(mainSize) - res.pos, res.row);
    info_.endMainLineIndex_ = endLine;
    info_.endIndex_ = endIdx;
}

namespace {
constexpr float SKIP_THRESHOLD = 2.0f;
}

bool GridIrregularLayoutAlgorithm::TrySkipping(float mainSize)
{
    float delta = std::abs(info_.currentOffset_ - info_.prevOffset_);
    if (enableSkip_ && GreatNotEqual(delta, mainSize)) {
        // a more costly check, therefore perform after comparing to [mainSize]
        if (LessOrEqual(delta, SKIP_THRESHOLD * info_.GetTotalHeightOfItemsInView(mainGap_))) {
            return false;
        }
        info_.jumpIndex_ = Negative(info_.currentOffset_) ? SkipLinesForward() : SkipLinesBackward();
        info_.scrollAlign_ = ScrollAlign::START;
        info_.currentOffset_ = 0.0f;
        Jump(mainSize);
        // TrySkipping calls Jump directly (not MeasureOnJump), leaving the start
        // extension without measured rows after the jump; when the extension is
        // active, redo the re-evaluation MeasureOnJump performs. No-op when
        // startFixOffset_/endFixOffset_ are 0.
        if (GreatNotEqual(info_.startFixOffset_, 0.0f) || GreatNotEqual(info_.endFixOffset_, 0.0f)) {
            MeasureBackwardForStartExtension();
            info_.prevOffset_ = info_.currentOffset_;
            enableSkip_ = false;
            MeasureOnOffset(mainSize);
            enableSkip_ = true;
        }
        return true;
    }
    return false;
}

std::optional<float> GridIrregularLayoutAlgorithm::GetFastScrollAlignmentCorrection(
    float mainSize, int32_t target, ScrollAlign requestedAlign)
{
    if (!fastScrollLayout_ || fastScrollAutoAlign_ ||
        (requestedAlign != ScrollAlign::CENTER && requestedAlign != ScrollAlign::END)) {
        return std::nullopt;
    }
    auto rect = GetFastScrollTargetRect(target);
    if (!rect) {
        return std::nullopt;
    }
    const auto padding = wrapper_->GetLayoutProperty()->CreatePaddingAndBorder();
    const bool vertical = info_.axis_ == Axis::VERTICAL;
    const float itemSize = vertical ? rect->Height() : rect->Width();
    float start = vertical ? rect->Top() - padding.top.value_or(0.0f) : rect->Left() - padding.left.value_or(0.0f);
    if (!vertical && wrapper_->GetLayoutProperty()->GetNonAutoLayoutDirection() == TextDirection::RTL) {
        start = mainSize - start - itemSize;
    }
    const float desired = requestedAlign == ScrollAlign::CENTER ? (mainSize - itemSize) / 2.0f :
        mainSize - itemSize - info_.contentEndOffset_;
    return desired - start;
}

void GridIrregularLayoutAlgorithm::MeasureOnJump(float mainSize)
{
    const auto requestedAlign = info_.scrollAlign_;
    const int32_t target = info_.jumpIndex_ == LAST_ITEM ? info_.GetChildrenCount() - 1 : info_.jumpIndex_;
    Jump(mainSize, true);

    // When first jumping into a never-measured area, FindRangeOnJump/
    // PrepareLineHeight only prepare forward from the jump line; missing
    // lineHeightMap_ entries above the start line defeat FindStartingRow's
    // existence guard (same defect class as F-1). Backfill the top before the
    // range re-evaluation once the jump line is in place; no-op with fix
    // offsets of 0, preserving the original behavior.
    MeasureBackwardForStartExtension();

    const auto frameCorrection = GetFastScrollAlignmentCorrection(mainSize, target, requestedAlign);
    const float alignmentCorrection = frameCorrection.value_or(0.0f);
    const bool alignFrame = frameCorrection.has_value();
    bool reevaluated = false;
    if (!NearZero(info_.extraOffset_.value_or(0.0f) + alignmentCorrection)) {
        info_.prevOffset_ = info_.currentOffset_;
        info_.currentOffset_ += info_.extraOffset_.value_or(0.0f) + alignmentCorrection;
        MeasureOnOffset(mainSize);
        reevaluated = true;
    }
    if (!NearZero(postJumpOffset_)) {
        if (Positive(info_.currentOffset_)) {
            info_.currentOffset_ = postJumpOffset_;
        } else {
            info_.currentOffset_ += postJumpOffset_;
        }
        enableSkip_ = false;
        MeasureOnOffset(mainSize);
        return;
    }

    if (!alignFrame && info_.scrollAlign_ == ScrollAlign::START && !NearZero(info_.contentStartOffset_)) {
        info_.prevOffset_ = info_.currentOffset_;
        info_.currentOffset_ += info_.contentStartOffset_;
        MeasureOnOffset(mainSize);
        reevaluated = true;
    }
    if (!alignFrame && info_.scrollAlign_ == ScrollAlign::END && !NearZero(info_.contentEndOffset_)) {
        info_.prevOffset_ = info_.currentOffset_;
        info_.currentOffset_ -= info_.contentEndOffset_;
        MeasureOnOffset(mainSize);
        reevaluated = true;
    }
    // When the extension is active and none of the branches above ran,
    // re-evaluate to fill the extension areas (FindRangeOnJump does not fill
    // them). No-op when startFixOffset_/endFixOffset_ are 0 (unset/
    // CONTENT_ONLY), preserving the original behavior.
    if (!reevaluated &&
        (GreatNotEqual(info_.startFixOffset_, 0.0f) || GreatNotEqual(info_.endFixOffset_, 0.0f))) {
        info_.prevOffset_ = info_.currentOffset_;
        MeasureOnOffset(mainSize);
    }
}

void GridIrregularLayoutAlgorithm::MeasureBackwardForStartExtension()
{
    if (GreatNotEqual(info_.startFixOffset_, 0.0f) && info_.startMainLineIndex_ > 0) {
        GridIrregularFiller filler(&info_, wrapper_);
        // filler.MeasureBackward starts by measuring startingLine itself, so add the
        // start line's height to ensure enough items above are measured for SolveBackward.
        float targetLen = info_.startFixOffset_;
        auto lineHeightIt = info_.lineHeightMap_.find(info_.startMainLineIndex_);
        if (lineHeightIt != info_.lineHeightMap_.end()) {
            targetLen += lineHeightIt->second + mainGap_;
        }
        filler.MeasureBackward(
            { crossLens_, crossGap_, mainGap_ }, targetLen, info_.startMainLineIndex_);
    }
}

void GridIrregularLayoutAlgorithm::Jump(float mainSize, bool considerContentOffset)
{
    if (info_.jumpIndex_ == JUMP_TO_BOTTOM_EDGE) {
        GridIrregularFiller filler(&info_, wrapper_);
        filler.FillMatrixOnly(info_.GetChildrenCount() - 1);
        info_.PrepareJumpToBottom();
    }

    if (info_.jumpIndex_ == LAST_ITEM) {
        info_.jumpIndex_ = info_.GetChildrenCount() - 1;
    }

    if (info_.scrollAlign_ == ScrollAlign::AUTO) {
        int32_t height = GridLayoutUtils::GetItemSize(&info_, wrapper_, info_.jumpIndex_).rows;
        info_.scrollAlign_ = info_.TransformAutoScrollAlign(info_.jumpIndex_, height, mainSize, mainGap_);
    }
    if (info_.scrollAlign_ == ScrollAlign::NONE) {
        info_.jumpIndex_ = EMPTY_JUMP_INDEX;
        return;
    }

    int32_t jumpLineIdx = FindJumpLineIdx(info_.jumpIndex_);

    PrepareLineHeight(mainSize, jumpLineIdx);

    GridLayoutRangeSolver solver(&info_, wrapper_);
    const auto res = solver.FindRangeOnJump(info_.jumpIndex_, jumpLineIdx, mainGap_);
    info_.currentOffset_ = res.pos;
    if (considerContentOffset) {
        info_.prevOffset_ = res.pos;
    }
    info_.startMainLineIndex_ = res.startRow;
    info_.startIndex_ = res.startIdx;
    info_.endMainLineIndex_ = res.endRow;
    info_.endIndex_ = res.endIdx;
    info_.jumpIndex_ = EMPTY_JUMP_INDEX;
}

void GridIrregularLayoutAlgorithm::UpdateLayoutInfo()
{
    info_.reachStart_ = info_.startIndex_ == 0 && GreatOrEqual(info_.currentOffset_, info_.contentStartOffset_);
    // GridLayoutInfo::reachEnd_ has a different meaning
    info_.reachEnd_ = info_.endIndex_ == info_.GetChildrenCount() - 1;

    float mainSize = wrapper_->GetGeometryNode()->GetContentSize().MainSize(info_.axis_);

    info_.lastMainSize_ = mainSize;
    info_.totalHeightOfItemsInView_ = info_.GetTotalHeightOfItemsInView(mainGap_, true);
    info_.avgLineHeight_ = info_.GetTotalLineHeight(0.0f) / static_cast<float>(info_.lineHeightMap_.size());

    if (info_.reachEnd_) {
        info_.offsetEnd_ = NonPositive(info_.GetDistanceToBottom(mainSize, info_.totalHeightOfItemsInView_, mainGap_));
    } else {
        info_.offsetEnd_ = false;
    }
    info_.prevOffset_ = info_.currentOffset_;

    // validity check
    for (int i = info_.startMainLineIndex_; i <= info_.endMainLineIndex_; ++i) {
        if (info_.lineHeightMap_.find(i) == info_.lineHeightMap_.end()) {
            TAG_LOGW(AceLogTag::ACE_GRID,
                "lineHeight at line %d not ready. Data is corrupted. StartLine = %d, EndLine = %d", i,
                info_.startMainLineIndex_, info_.endMainLineIndex_);
            info_.endMainLineIndex_ = i - 1;
            info_.endIndex_ = info_.startIndex_ - 1;
            return;
        }
    }
}

namespace {
Alignment GetAlignment(Axis axis, const RefPtr<GridLayoutProperty>& props)
{
    Alignment align = axis == Axis::VERTICAL ? Alignment::TOP_CENTER : Alignment::CENTER_LEFT;
    const auto& positionProp = props->GetPositionProperty();
    if (positionProp) {
        align = positionProp->GetAlignment().value_or(align);
    }
    return align;
}
/* adjust mainOffset to the first cache line */
void AdjustStartOffset(const std::map<int32_t, float>& lineHeights, int32_t startLine, int32_t cacheStartLine,
    float mainGap, float& mainOffset)
{
    auto startLineIt = lineHeights.lower_bound(startLine);
    for (auto it = lineHeights.lower_bound(cacheStartLine); it != startLineIt; ++it) {
        mainOffset -= mainGap + it->second;
    }
}
} // namespace

std::optional<RectF> GridIrregularLayoutAlgorithm::GetFastScrollTargetRect(int32_t targetIndex)
{
    const auto [cross, line] = info_.GetItemPos(targetIndex);
    if (cross < 0 || cross >= static_cast<int32_t>(crossLens_.size()) ||
        info_.lineHeightMap_.find(line) == info_.lineHeightMap_.end()) {
        return std::nullopt;
    }
    auto child = wrapper_->GetChildByIndex(targetIndex, true);
    CHECK_NULL_RETURN(child, std::nullopt);
    auto props = DynamicCast<GridLayoutProperty>(wrapper_->GetLayoutProperty());
    CHECK_NULL_RETURN(props, std::nullopt);
    const auto& padding = *wrapper_->GetGeometryNode()->GetPadding();
    const auto crossPos = CalculateCrossPositions(padding);
    const float mainPos = line >= info_.startMainLineIndex_
        ? info_.GetHeightInRange(info_.startMainLineIndex_, line, mainGap_)
        : -info_.GetHeightInRange(line, info_.startMainLineIndex_, mainGap_);
    float mainOffset = info_.currentOffset_ + mainPos;
    if (info_.axis_ == Axis::VERTICAL) {
        mainOffset += padding.top.value_or(0.0f);
    }
    const auto& geometry = child->GetGeometryNode();
    const auto childSize = geometry->GetMarginFrameSize();
    OffsetF offset(crossPos[cross], mainOffset, info_.axis_);
    auto frameSize = wrapper_->GetGeometryNode()->GetFrameSize();
    MinusPaddingToSize(padding, frameSize);
    if (props->GetNonAutoLayoutDirection() == TextDirection::RTL) {
        offset.SetX(frameSize.Width() - offset.GetX() - childSize.Width());
    }
    offset += OffsetF(padding.left.value_or(0.0f), 0.0f);
    const SizeF block(crossLens_[cross], info_.lineHeightMap_.at(line), info_.axis_);
    offset += Alignment::GetAlignPosition(block, childSize, GetAlignment(info_.axis_, props));
    offset += geometry->GetFrameOffset() - geometry->GetMarginFrameOffset();
    return RectF(offset, geometry->GetFrameSize());
}

std::pair<int32_t, int32_t> GridIrregularLayoutAlgorithm::LayoutChildren(
    float mainOffset, int32_t cacheLine, bool syncCacheLayout, bool syncCacheLayoutChild)
{
    const auto& info = info_;
    const auto& props = DynamicCast<GridLayoutProperty>(wrapper_->GetLayoutProperty());
    const bool showCachedItems = props->GetShowCachedItemsValue(false);

    const auto& padding = *wrapper_->GetGeometryNode()->GetPadding();
    mainOffset += info.axis_ == Axis::HORIZONTAL ? 0.0f : padding.top.value_or(0.0f);
    auto crossPos = CalculateCrossPositions(padding);

    auto frameSize = wrapper_->GetGeometryNode()->GetFrameSize();
    MinusPaddingToSize(padding, frameSize);
    const int32_t cacheStartLine = info.startMainLineIndex_ - cacheLine;
    AdjustStartOffset(info.lineHeightMap_, info.startMainLineIndex_, cacheStartLine, mainGap_, mainOffset);

    const TileLayoutContext ctx { GetAlignment(info.axis_, props), std::move(crossPos), frameSize,
        props->GetNonAutoLayoutDirection() == TextDirection::RTL, padding.left.value_or(0.0f) };
    const ItemRange range = GetItemRange(cacheLine, syncCacheLayoutChild);

    std::pair<int32_t, int32_t> cacheCnt = { 0, 0 };
    auto endIt = info.gridMatrix_.upper_bound(std::max(info.endMainLineIndex_ + cacheLine, info.startMainLineIndex_));
    for (auto it = info.gridMatrix_.lower_bound(cacheStartLine); it != endIt; ++it) {
        auto lineHeightIt = info.lineHeightMap_.find(it->first);
        if (lineHeightIt == info.lineHeightMap_.end()) {
            continue;
        }
        // lines outside the viewport belong to the cache area; with shown caches those
        // items are laid out like visible ones (isCache == false)
        const bool isCache = !showCachedItems &&
                             (it->first < info.startMainLineIndex_ || it->first > info.endMainLineIndex_);
        LayoutMatrixLine(it->first, it->second, lineHeightIt->second, isCache, syncCacheLayout, syncCacheLayoutChild,
            range, ctx, mainOffset, cacheCnt);
        // add mainGap below the item
        mainOffset += lineHeightIt->second + mainGap_;
    }
    return cacheCnt;
}

// Sync-cache-layout isolation: the window only narrows when a sync-cache-layout child
// is attached (GridPattern::IsSyncCacheLayoutEnabled, the Repeat v2 animation scenario);
// every other configuration keeps the historical row-based behavior (bounds
// [0, childrenCount - 1] never skip, line-based counting). The active range is
// index-based — the range also reported through SetActiveChildRange
// ([startIndex_ - cacheCnt, startIndex_) / (endIndex_, endIndex_ + cacheCnt])) — and
// with irregular items the row-based walk in LayoutMatrixLine and that window diverge:
// when the starting line is backtracked to a straddling item's top row (CheckMultiRow),
// the line lies above the display top and items beside the straddler share it with
// smaller indices — with cachedCount = 0 they fall outside [startIndex_, endIndex_]
// even though their line is walked as a viewport line, and head cache lines likewise
// hold top-left items below startIndex_ - cacheCnt. Such an item lies outside the
// range reported to the lazy controller; skip it instead of building and laying it
// out — it is measured once it actually enters the window (viewport fill / sync
// pass / preload). An item attached outside the range by the solve
// (MeasureLineWithIrregulars measures whole backtracked lines to record their
// heights) is deactivated by the controller in the same frame (LazyForEachBuilder::
// SetActiveChildRange expires out-of-range nodes), so no stale node stays on the
// render tree. Lines that are really visible never hold out-of-bounds items (at most
// crossCount - 1 items precede startIndex_ on its line, and those belong to the
// window whenever cachedCount > 0).
GridIrregularLayoutAlgorithm::ItemRange GridIrregularLayoutAlgorithm::GetItemRange(
    int32_t cacheLine, bool syncCacheLayoutChild) const
{
    const auto& info = info_;
    ItemRange range = { 0, info.GetChildrenCount() - 1 };
    if (syncCacheLayoutChild) {
        const int32_t cacheItemCnt = cacheLine * info.crossCount_;
        range.head = std::max(info.startIndex_ - cacheItemCnt, 0);
        range.tail = std::min(info.endIndex_ + cacheItemCnt, range.tail);
    }
    return range;
}

// count by index side, not by line: with shown caches the cache is the index
// window, so an in-window item beside the straddler on the starting line
// counts as head cache even though its line is a viewport line — the line-based
// count could report a range (start - cacheStart, ...) missing items laid out
// and shown here. For regular grids both counts are identical, and the
// !showCachedItems counts are overwritten in Layout(). Without the
// sync-cache-layout child keep the historical line-based counting.
void GridIrregularLayoutAlgorithm::CountCacheItem(int32_t itemIdx, int32_t lineIdx, bool syncCacheLayoutChild,
    std::pair<int32_t, int32_t>& cacheCnt) const
{
    if (syncCacheLayoutChild) {
        if (itemIdx < info_.startIndex_) {
            ++cacheCnt.first;
        } else if (itemIdx > info_.endIndex_) {
            ++cacheCnt.second;
        }
    } else if (lineIdx < info_.startMainLineIndex_) {
        ++cacheCnt.first;
    } else if (lineIdx > info_.endMainLineIndex_) {
        ++cacheCnt.second;
    }
}

void GridIrregularLayoutAlgorithm::LayoutMatrixLine(int32_t lineIdx, const std::map<int32_t, int32_t>& row,
    float lineHeight, bool isCache, bool syncCacheLayout, bool syncCacheLayoutChild, const ItemRange& range,
    const TileLayoutContext& ctx, float mainPos, std::pair<int32_t, int32_t>& cacheCnt)
{
    for (const auto& [c, itemIdx] : row) {
        if (syncCacheLayoutChild && (itemIdx < range.head || itemIdx > range.tail)) {
            continue;
        }
        auto child = GetTileChild(itemIdx, lineIdx, c, isCache);
        if (!child) {
            continue;
        }
        CountCacheItem(itemIdx, lineIdx, syncCacheLayoutChild, cacheCnt);

        SizeF blockSize = SizeF(crossLens_.at(c), lineHeight, info_.axis_);
        auto childSize = child->GetGeometryNode()->GetMarginFrameSize();
        auto alignPos = Alignment::GetAlignPosition(blockSize, childSize, ctx.align);
        LayoutChildAtTile(child, ctx.crossPos[c], mainPos, alignPos, childSize, ctx.frameSize, ctx.isRtl,
            ctx.paddingOffset, isCache, syncCacheLayout);
    }
}

RefPtr<LayoutWrapper> GridIrregularLayoutAlgorithm::GetTileChild(
    int32_t itemIdx, int32_t mainLine, int32_t col, bool isCache)
{
    if (itemIdx < 0 || (itemIdx == 0 && (mainLine > 0 || col > 0))) {
        // not top-left tile
        return nullptr;
    }
    return wrapper_->GetChildByIndex(itemIdx, isCache);
}

// Positions one child tile (offset + alignment, RTL flip) and lays it out — or only syncs
// its geometry for clean cache items — mirroring the per-item steps of the loop above.
void GridIrregularLayoutAlgorithm::LayoutChildAtTile(const RefPtr<LayoutWrapper>& child, float crossOffset,
    float mainPos, const OffsetF& alignPos, const SizeF& childSize, const SizeF& frameSize, bool isRtl,
    float paddingOffset, bool isCache, bool syncCacheLayout)
{
    OffsetF offset = OffsetF(crossOffset, mainPos, info_.axis_);

    if (isRtl) {
        offset.SetX(frameSize.Width() - offset.GetX() - childSize.Width());
    }
    offset += OffsetF { paddingOffset, 0.0f };
    child->GetGeometryNode()->SetMarginFrameOffset(offset + alignPos);
    DeactivateSyncCacheItem(child, isCache, syncCacheLayout);
    if (!isCache && child->CheckNeedForceMeasureAndLayout()) {
        child->Layout();
    } else {
        auto host = child->GetHostNode();
        CHECK_NULL_VOID(host);
        host->ForceSyncGeometryNode();
    }
    auto frameNode = DynamicCast<FrameNode>(child);
    if (frameNode) {
        frameNode->MarkAndCheckNewOpIncNode(info_.axis_);
    }
}

std::vector<float> GridIrregularLayoutAlgorithm::CalculateCrossPositions(const PaddingPropertyF& padding)
{
    std::vector<float> res(info_.crossCount_, 0.0f);
    res[0] = info_.axis_ == Axis::HORIZONTAL ? padding.top.value_or(0.0f) : 0.0f;
    for (int32_t i = 1; i < info_.crossCount_; ++i) {
        res[i] = res[i - 1] + crossLens_[i - 1] + crossGap_;
    }
    return res;
}

int32_t GridIrregularLayoutAlgorithm::FindJumpLineIdx(int32_t jumpIdx)
{
    GridIrregularFiller filler(&info_, wrapper_);
    int32_t jumpLine = -1;
    auto it = info_.FindInMatrix(jumpIdx);
    if (it == info_.gridMatrix_.end()) {
        // fill matrix up to jumpIndex_
        jumpLine = filler.FillMatrixOnly(jumpIdx);
    } else {
        jumpLine = it->first;
    }

    if (info_.scrollAlign_ == ScrollAlign::END) {
        // jump to the last line the item occupies
        auto lastLine = jumpLine + GridLayoutUtils::GetItemSize(&info_, wrapper_, jumpIdx).rows - 1;
        filler.FillMatrixByLine(jumpLine, lastLine + 1);
        jumpLine = lastLine;
    }
    return jumpLine;
}

using FillParams = GridIrregularFiller::FillParameters;
void GridIrregularLayoutAlgorithm::PrepareLineHeight(float mainSize, int32_t& jumpLineIdx)
{
    /* When mainSize can't be filled, adjust parameters and call function again. The maximum length of
     * the recursion is 3 iterations ([Start && len not filled] -> [End && len not filled] -> [Start with jumpIdx 0]).
     */
    GridIrregularFiller filler(&info_, wrapper_);
    const FillParams params { crossLens_, crossGap_, mainGap_ };
    switch (info_.scrollAlign_) {
        case ScrollAlign::START: {
            mainSize = mainSize - info_.contentStartOffset_;
            // call this to ensure irregular items on the first line are measured, not skipped
            filler.MeasureLineWithIrregulars(params, jumpLineIdx);

            float len = filler.Fill(params, mainSize, jumpLineIdx).length;
            // condition [jumpLineIdx > 0] guarantees a finite call stack
            // Over scroll at bottom dose not need ScrollAlign::END
            if (LessNotEqual(len, mainSize) && jumpLineIdx > 0 && NonPositive(overscrollOffsetBeforeJump_) &&
                !canOverScrollEnd_) {
                mainSize = mainSize + info_.contentStartOffset_;
                jumpLineIdx = info_.lineHeightMap_.rbegin()->first;
                info_.scrollAlign_ = ScrollAlign::END;
                PrepareLineHeight(mainSize, jumpLineIdx);
            }
            break;
        }
        case ScrollAlign::CENTER: {
            // because the current line's height is unknown, we can't determine the exact target length to fill.
            // Using the full [mainSize]
            const auto pos = info_.GetItemPos(info_.jumpIndex_);
            const float itemLen = filler.MeasureItem(params, info_.jumpIndex_, pos.first, pos.second, false).first;
            const float targetLen = mainSize / 2.0f;
            float backwardLen = filler.MeasureBackward(params, mainSize, jumpLineIdx);

            auto jumpLine = info_.lineHeightMap_.find(jumpLineIdx);
            if (jumpLine == info_.lineHeightMap_.end()) {
                return;
            }
            backwardLen -= jumpLine->second / 2.0f;
            if (LessNotEqual(backwardLen, targetLen)) {
                jumpLineIdx = 0;
                info_.scrollAlign_ = ScrollAlign::START;
                PrepareLineHeight(mainSize, jumpLineIdx);
                return;
            }
            float forwardLen = filler.Fill(params, std::max(mainSize, itemLen), jumpLineIdx).length;
            forwardLen -= jumpLine->second / 2.0f;
            if (LessNotEqual(forwardLen, targetLen)) {
                jumpLineIdx = info_.lineHeightMap_.rbegin()->first;
                info_.scrollAlign_ = ScrollAlign::END;
                PrepareLineHeight(mainSize, jumpLineIdx);
            }
            break;
        }
        case ScrollAlign::END: {
            mainSize = mainSize - info_.contentEndOffset_;
            float len = filler.MeasureBackward(params, mainSize, jumpLineIdx);
            if (LessNotEqual(len, mainSize)) {
                mainSize += info_.contentEndOffset_;
                jumpLineIdx = 0;
                info_.scrollAlign_ = ScrollAlign::START;
                PrepareLineHeight(mainSize, jumpLineIdx);
            }
            break;
        }
        default:
            break;
    }
}

namespace {
void AddLineHeight(float& height, int32_t curLine, int32_t startLine, const std::map<int32_t, float>& lineHeights)
{
    auto iter = lineHeights.find(curLine);
    if (iter != lineHeights.end()) {
        height += iter->second;
    } else {
        // estimation
        height += height / std::abs(curLine - startLine);
    }
}
} // namespace

int32_t GridIrregularLayoutAlgorithm::SkipLinesForward()
{
    int32_t line = info_.startMainLineIndex_;
    float height = 0.0f;
    while (LessNotEqual(height, -info_.currentOffset_)) {
        AddLineHeight(height, line++, info_.startMainLineIndex_, info_.lineHeightMap_);
    }
    GridIrregularFiller filler(&info_, wrapper_);
    return filler.FillMatrixByLine(info_.startMainLineIndex_, line);
}

int32_t GridIrregularLayoutAlgorithm::SkipLinesBackward() const
{
    const auto& info = info_;
    float height = info.GetHeightInRange(info.startMainLineIndex_, info.endMainLineIndex_ + 1, 0.0f);

    float target = info.currentOffset_ + height;
    int32_t line = info.startMainLineIndex_;
    while (LessNotEqual(height, target) && line > 0) {
        AddLineHeight(height, --line, info.endMainLineIndex_, info.lineHeightMap_);
    }
    return std::max(0, info.FindEndIdx(line).itemIdx);
}

void GridIrregularLayoutAlgorithm::MeasureToTarget()
{
    GridIrregularFiller filler(&info_, wrapper_);
    FillParams param { crossLens_, crossGap_, mainGap_ };
    if (info_.targetIndex_ < info_.startIndex_) {
        if (info_.lineHeightMap_.find(0) != info_.lineHeightMap_.end()) {
            auto it = info_.FindInMatrix(*info_.targetIndex_);
            filler.MeasureBackwardToTarget(param, it->first, info_.startMainLineIndex_);
        } else {
            filler.MeasureBackwardToTarget(param, 0, info_.startMainLineIndex_);
        }
    } else {
        filler.FillToTarget(param, *info_.targetIndex_, info_.startMainLineIndex_);
    }
}

bool GridIrregularLayoutAlgorithm::IsIrregularLine(int32_t lineIndex) const
{
    const auto& line = info_.gridMatrix_.find(lineIndex);
    if (line == info_.gridMatrix_.end()) {
        return true;
    }
    auto props = DynamicCast<GridLayoutProperty>(wrapper_->GetLayoutProperty());
    const auto& opts = *props->GetLayoutOptions();
    return std::any_of(line->second.begin(), line->second.end(),
        [opts](const auto& item) { return opts.irregularIndexes.count(std::abs(item.second)); });
}

void GridIrregularLayoutAlgorithm::SyncPreloadItems(int32_t cacheCnt)
{
    const int32_t start = std::max(info_.startIndex_ - cacheCnt, 0);
    const int32_t end = std::min(info_.endIndex_ + cacheCnt, info_.GetChildrenCount() - 1);
    GridIrregularFiller filler(&info_, wrapper_);
    FillParams param { crossLens_, crossGap_, mainGap_ };
    if (IsSyncCacheLayoutEnabled(wrapper_)) {
        // The preload window is index-based, so collect the head side by index as well —
        // the same collection as SyncLayoutCacheItems and the tail FillToTarget below. The
        // previous row-based MeasureBackwardToTarget measured every item sharing a head
        // cache row with a window item: when the starting row is backtracked to a
        // straddling item's top row (CheckMultiRow), a head cache row holds row-mates
        // below startIndex_ - cacheCnt, and those were built and attached here
        // (isCache = false) only to be laid out and shown although the range reported by
        // SetActiveChildRange never includes them. Measuring exactly the window keeps the
        // shown cache equal to it; a skipped row-mate keeps its historical line heights
        // and is measured once it enters the window, which happens before its line can
        // reach the viewport (the window precedes it by cacheCnt items).
        for (int32_t idx = info_.startIndex_ - 1; idx >= start; --idx) {
            const auto pos = info_.GetItemPos(idx);
            if (pos.first < 0 || pos.second < 0) {
                // never placed (e.g. head rows above the range solved after a reload); it
                // is measured once it enters the viewport
                continue;
            }
            filler.MeasureItem(param, idx, pos.first, pos.second, false);
        }
    } else {
        // without a sync-cache-layout child keep the historical row-based collection
        auto it = info_.FindInMatrix(start);
        filler.MeasureBackwardToTarget(param, it->first, info_.startMainLineIndex_ - 1);
    }
    filler.FillToTarget(param, end, info_.endMainLineIndex_);
}

void GridIrregularLayoutAlgorithm::PreloadItems(int32_t cacheCnt)
{
    std::list<GridPreloadItem> itemsToPreload;
    for (int32_t i = 1; i <= cacheCnt; ++i) {
        const int32_t l = info_.startIndex_ - i;
        auto itemWrapper = wrapper_->GetChildByIndex(l, true);
        if (l >= 0 && GridUtils::CheckNeedCacheLayout(itemWrapper)) {
            itemsToPreload.emplace_back(l);
        }
        const int32_t r = info_.endIndex_ + i;
        itemWrapper = wrapper_->GetChildByIndex(r, true);
        if (r < info_.GetChildrenCount() && GridUtils::CheckNeedCacheLayout(itemWrapper)) {
            itemsToPreload.emplace_back(r);
        }
    }

    GridIrregularFiller filler(&info_, wrapper_);
    filler.FillMatrixOnly(std::min(info_.GetChildrenCount(), info_.endIndex_ + cacheCnt));

    auto wrapper = wrapper_->GetHostNode();
    CHECK_NULL_VOID(wrapper);
    double originalWidth = originalWidth_;
    GridLayoutUtils::PreloadGridItems(wrapper->GetPattern<GridPattern>(), std::move(itemsToPreload),
        [originalWidth](const RefPtr<FrameNode>& host, int32_t itemIdx) {
            CHECK_NULL_RETURN(host, false);
            auto pattern = host->GetPattern<GridPattern>();
            CHECK_NULL_RETURN(pattern, false);

            ScopedLayout scope(host->GetContext());
            auto& info = pattern->GetMutableLayoutInfo();
            GridIrregularFiller filler(&info, RawPtr(host));
            const auto pos = info.GetItemPos(itemIdx);
            if (pos.first < 0 || pos.second < 0) {
                return false;
            }
            auto constraint = filler.MeasureItem(GetFillParameters(host, info, originalWidth),
                itemIdx, pos.first, pos.second, true).second;

            auto item = DynamicCast<FrameNode>(host->GetChildByIndex(itemIdx, true));
            CHECK_NULL_RETURN(item, false);
            item->GetGeometryNode()->SetParentLayoutConstraint(constraint);
            item->Layout();
            auto pipeline = pattern->GetContext();
            if (pipeline) {
                pipeline->FlushSyncGeometryNodeTasks();
            }
            item->SetActive(false);
            return true;
        });
}

void GridIrregularLayoutAlgorithm::SyncLayoutCacheItems(int32_t cacheCnt)
{
    // Extend the matrix records up to the tail cache bound without measuring (head records
    // exist by the class invariant that the matrix is filled from the first row), so
    // GetItemPos resolves a position for every collected item.
    GridIrregularFiller filler(&info_, wrapper_);
    filler.FillMatrixOnly(std::min(info_.GetChildrenCount(), info_.endIndex_ + cacheCnt));
    // Collection: both cache windows are collected unconditionally, mirroring the regular
    // grid's SyncLayoutCacheItems (FillNewLineForward / FillCacheLineAtEnd re-run their
    // fill every sync frame). The lazy probe cannot serve as the filter here: it resolves
    // through the frontend caches and returns an already existing node (prebuilt for the
    // cache range, or reused with stale geometry after a data change / an insertion above
    // the preload area) with clean dirty flags, which the flag-based CheckNeedCacheLayout
    // would skip — yet nothing else would record the line heights those lines need to be
    // positioned by LayoutChildren, so such an item is never re-laid-out.
    // Re-collecting on later frames stays cheap: MeasureItem activates the node before
    // measuring and FrameNode::Measure skips on an unchanged constraint.
    std::list<int32_t> itemsToBuild;
    for (int32_t i = 1; i <= cacheCnt; ++i) {
        const int32_t l = info_.startIndex_ - i;
        if (l >= 0) {
            itemsToBuild.emplace_back(l);
        }
        const int32_t r = info_.endIndex_ + i;
        if (r < info_.GetChildrenCount()) {
            itemsToBuild.emplace_back(r);
        }
    }

    const FillParams param { crossLens_, crossGap_, mainGap_ };
    for (const int32_t itemIdx : itemsToBuild) {
        const auto pos = info_.GetItemPos(itemIdx);
        if (pos.first < 0 || pos.second < 0) {
            continue;
        }
        // MeasureItem builds the item on the cache path (not attached to the render tree),
        // measures it with the span-adjusted constraint and records matrix / line heights —
        // the same steps the preload callback performs outside the layout pass.
        if (filler.MeasureItem(param, itemIdx, pos.first, pos.second, true).first < 0) {
            continue;
        }
        auto item = GetGridItem(wrapper_, itemIdx, false, true);
        CHECK_NULL_CONTINUE(item);
        // Re-lay the subtree so a changed size repositions the item's children before
        // LayoutChildren syncs geometry for cache items.
        item->Layout();
        item->SetActive(false);
    }
}

void GridIrregularLayoutAlgorithm::DeactivateSyncCacheItem(
    const RefPtr<LayoutWrapper>& child, bool isCache, bool syncCacheLayout)
{
    if (!isCache || !syncCacheLayout) {
        return;
    }
    // Sync-cache-in-layout: deactivate cache items explicitly in the same frame,
    // mirroring List's per-item SetActive(show) during cached item layout.
    // A straddling item is only visited at its top-left tile, so the row its
    // tile starts in decides, matching the fetch in LayoutChildren.
    child->SetActive(false);
}

void GridIrregularLayoutAlgorithm::AdaptToChildMainSize(
    RefPtr<GridLayoutProperty>& gridLayoutProperty, float mainSize, SizeF idealSize)
{
    float lengthOfItemsInViewport = info_.GetTotalHeightOfItemsInView(mainGap_);
    float totalHeight = lengthOfItemsInViewport + info_.contentStartOffset_ + info_.contentEndOffset_;
    float gridMainSize = std::min(totalHeight, mainSize);
    gridMainSize =
        std::max(gridMainSize, GetMainAxisSize(gridLayoutProperty->GetLayoutConstraint()->minSize, info_.axis_));
    idealSize.SetMainSize(gridMainSize, info_.axis_);
    AddPaddingToSize(gridLayoutProperty->CreatePaddingAndBorder(), idealSize);
    wrapper_->GetGeometryNode()->SetFrameSize(idealSize);
    if (!NearEqual(gridMainSize, info_.lastMainSize_)) {
        info_.lastMainSize_ = gridMainSize;
        TAG_LOGI(AceLogTag::ACE_GRID, "gridMainSize:%{public}f", gridMainSize);
    }
}
} // namespace OHOS::Ace::NG
