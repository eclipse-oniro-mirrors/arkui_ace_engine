/*
 * Copyright (c) 2022-2025 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_GRID_GRID_LAYOUT_BASE_ALGORITHM_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_GRID_GRID_LAYOUT_BASE_ALGORITHM_H

#include <utility>

#include "base/geometry/shape.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/layout/layout_algorithm.h"
#include "core/components_ng/pattern/grid/grid_layout_info.h"
#include "core/components_ng/pattern/scrollable/scrollable_paint_property.h"

namespace OHOS::Ace::NG {

class ACE_EXPORT GridLayoutBaseAlgorithm : public LayoutAlgorithm {
    DECLARE_ACE_TYPE(GridLayoutBaseAlgorithm, LayoutAlgorithm);

public:
    explicit GridLayoutBaseAlgorithm(GridLayoutInfo gridLayoutInfo) : info_(std::move(gridLayoutInfo)) {};
    ~GridLayoutBaseAlgorithm() override = default;

    const GridLayoutInfo& GetGridLayoutInfo()
    {
        return std::move(info_);
    }

    virtual void UpdateRealGridItemPositionInfo(
        const RefPtr<LayoutWrapper>& itemLayoutWrapper, int32_t mainIndex, int32_t crossIndex);

    static void LostChildFocusToSelf(LayoutWrapper* layoutWrapper, int32_t start, int32_t end);
    bool MeasureInNextFrame() const override
    {
        return measureInNextFrame_;
    }

    static RefPtr<LayoutWrapper> GetGridItem(LayoutWrapper* layoutWrapper, int32_t index, bool addToRenderTree = true,
        bool isCache = false);

    /**
     * @brief GetGridItem that reports whether the index resolved to an empty branch.
     *
     * With supportEmptyBranchInLazyLoading, a LazyForEach/Repeat item builder may produce no node
     * for an index. GetGridItem then returns a placeholder that only exists to give the layout
     * math an item to measure. isEmptyBranch is set to true exactly in that case and to false
     * otherwise, so callers that must not treat the placeholder as a real item do not have to
     * infer it from the node itself (a pooled placeholder may still carry a stale parent).
     *
     * Such a placeholder must stay out of the cache-range preload / offscreen processing: that
     * path activates it, lays it out offscreen and reports "built" to PreloadGridItemsHelper,
     * which then marks the Grid dirty. The empty result is never cached, so the same index is
     * re-acquired and re-preloaded on every frame and the Grid keeps re-measuring itself.
     */
    static RefPtr<LayoutWrapper> GetGridItem(LayoutWrapper* layoutWrapper, int32_t index, bool addToRenderTree,
        bool isCache, bool& isEmptyBranch);

    // contentClip mode dispatch (FP2/ADR-1): injected by GridPattern; only
    // non-CONTENT_ONLY when an explicit extension mode is active.
    void SetContentClipMode(ContentClipMode mode)
    {
        contentClipMode_ = mode;
    }

    void SetContentClipShape(const RefPtr<ShapeRect>& shape)
    {
        clipShapeRect_ = shape;
    }

    void SetContentClipSafeAreaPad(const std::optional<ExpandEdges>& safeAreaPad)
    {
        safeAreaPad_ = safeAreaPad;
    }

    /**
     * @brief Whether this Grid instance runs the sync-cache-in-layout strategy
     * (List-style cache layout).
     *
     * Per-instance switch: enabled while the host GridPattern holds at least one
     * reference from an attached Repeat-family node (RepeatNode /
     * RepeatVirtualScroll2Node / ArkoalaLazyNode in Repeat mode) whose
     * isAllowReuseInAnimation_ is explicitly false — see
     * GridPattern::AddSyncCacheLayoutChild /
     * LazyForEachUtils::ToggleParentSyncCacheLayout. When enabled, cache-range items
     * of scrollable Grids are built, measured, positioned and deactivated
     * synchronously inside the current-frame Layout task when showCache is false,
     * instead of being preloaded asynchronously in the predict phase.
     *
     * @param layoutWrapper layout wrapper of the Grid being laid out.
     */
    bool IsSyncCacheLayoutEnabled(LayoutWrapper* layoutWrapper) const;

    bool IsContentClipSafeArea() const
    {
        return contentClipMode_ == ContentClipMode::SAFE_AREA;
    }

    // Intermediate-pass detection for the SAFE_AREA two-pass layout (ADR-5): the
    // algorithm has no safe-area snapshot yet (first pass / re-activation), or its
    // snapshot differs from the system's current accumulated value (stale pass
    // after a safe-area change). That layout pass is internal: the pattern
    // suppresses developer-visible events and only syncs internal layout state.
    bool IsSafeAreaIntermediatePass(const ExpandEdges& currentSafeAreaPad) const
    {
        return IsContentClipSafeArea() &&
               (!safeAreaPad_.has_value() || !(safeAreaPad_.value() == currentSafeAreaPad));
    }

protected:
    void AdjustChildrenHeight(LayoutWrapper* layoutWrapper);

    // The default value is set to true to skip the second measure in other layout algorithms.
    virtual bool IsIrregularLine(int32_t lineIndex) const
    {
        return true;
    }

    void ResetFocusedIndex(LayoutWrapper* layoutWrapper);

    void UpdateOverlay(LayoutWrapper* layoutWrapper);

    void CalcContentOffset(LayoutWrapper* layoutWrapper, float mainSize);

    // Compute the contentClip extension amounts (FP3/ADR-3): forcibly reset at
    // the start of every Measure; for non-CONTENT_ONLY modes resolves the clip
    // rect and derives startFixOffset_/endFixOffset_.
    void CalculateContentClipFixOffset(LayoutWrapper* layoutWrapper, float mainSize);

    void UpdateGridDecodeCacheWindow(LayoutWrapper* layoutWrapper, int32_t cacheCount);
    void UpdateGridDecodeCacheWindowInternal(LayoutWrapper* layoutWrapper, int32_t cacheCount);

    GridLayoutInfo info_;
    bool measureInNextFrame_ = false;
    bool syncLoad_ = false;
    ContentClipMode contentClipMode_ = ContentClipMode::CONTENT_ONLY;
    RefPtr<ShapeRect> clipShapeRect_;
    std::optional<ExpandEdges> safeAreaPad_;

private:
    void PostClipContentSafeAreaBundle(LayoutWrapper* layoutWrapper) const;
    std::set<int32_t> CollectDecodeItems(int32_t decodeStartLine, int32_t decodeEndLine) const;
    void ApplyItemDecodeState(
        const RefPtr<FrameNode>& host, const std::set<int32_t>& decodeItems);

    ACE_DISALLOW_COPY_AND_MOVE(GridLayoutBaseAlgorithm);
};

} // namespace OHOS::Ace::NG
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_GRID_GRID_LAYOUT_BASE_ALGORITHM_H
