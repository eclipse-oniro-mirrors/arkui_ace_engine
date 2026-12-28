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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_GRID_GRID_SCROLL_GRID_SCROLL_LAYOUT_ALGORITHM_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_GRID_GRID_SCROLL_GRID_SCROLL_LAYOUT_ALGORITHM_H

#include "core/components_ng/pattern/grid/grid_item_layout_property.h"
#include "core/components_ng/pattern/grid/grid_layout_base_algorithm.h"
#include "core/components_ng/pattern/grid/grid_layout_info.h"
#include "core/components_ng/pattern/grid/grid_layout_property.h"

namespace OHOS::Ace::NG {

class ACE_EXPORT GridScrollLayoutAlgorithm : public GridLayoutBaseAlgorithm {
    DECLARE_ACE_TYPE(GridScrollLayoutAlgorithm, GridLayoutBaseAlgorithm);

public:
    GridScrollLayoutAlgorithm(GridLayoutInfo gridLayoutInfo)
        : GridLayoutBaseAlgorithm(std::move(gridLayoutInfo)) {};
    ~GridScrollLayoutAlgorithm() override = default;

    void Measure(LayoutWrapper* layoutWrapper) override;
    void Layout(LayoutWrapper* layoutWrapper) override;

    // Used only for an actual fast-scroll relocation batch; ordinary frames keep their normal layout path.
    void SetFastScrollTargetForLayout(const GridFastScrollTarget& target);


    void SetCanOverScrollStart(bool canOverScroll)
    {
        canOverScrollStart_ = canOverScroll;
    }

    void SetCanOverScrollEnd(bool canOverScroll)
    {
        canOverScrollEnd_ = canOverScroll;
    }

    void SetScrollSource(int32_t scrollSource)
    {
        scrollSource_ = scrollSource;
    }

    /**
     * @brief Set enableSkipping_ parameter. When skip is enabled, the algorithm would skip measuring intermediate items
     * when the offset change is large (larger than the whole viewport).
     *
     * @param skip
     */
    void SetLineSkipping(bool skip)
    {
        enableSkipping_ = skip;
    }

    std::unique_ptr<GridLayoutInfo>&& MoveInfoCopy()
    {
        return std::move(infoCopy_);
    }

    template<class T>
    void DeleteItemsOutOfScope(std::map<int32_t, T>& map, int32_t startLineIndex, int32_t endLineIndex)
    {
        auto iter = map.begin();
        while (iter != map.end()) {
            if (iter->first < startLineIndex || iter->first > endLineIndex) {
                iter = map.erase(iter);
            } else {
                ++iter;
            }
        }
    }

protected:
    virtual std::unique_ptr<GridScrollLayoutAlgorithm> CreateFastScrollPreparation(LayoutWrapper* layoutWrapper);
    virtual bool PrepareFastScrollAnchor(LayoutWrapper* layoutWrapper, int32_t targetIndex);

    void SkipForwardLines(float mainSize, LayoutWrapper* layoutWrapper);
    void SkipBackwardLines(float mainSize, LayoutWrapper* layoutWrapper);
    void SkipRegularLines(bool forward);
    virtual void SkipIrregularLines(LayoutWrapper* layoutWrapper, bool forward);

private:
    void FillGridViewportAndMeasureChildren(float mainSize, float crossSize, LayoutWrapper* layoutWrapper);
    void ReloadToStartIndex(float mainSize, float crossSize, LayoutWrapper* layoutWrapper);
    void ReloadFromUpdateIdxToStartIndex(
        float mainSize, float crossSize, int32_t updateLineIndex, LayoutWrapper* layoutWrapper);
    float MeasureRecordedItems(float mainSize, float crossSize, LayoutWrapper* layoutWrapper);
    bool UseCurrentLines(float mainSize, float crossSize, LayoutWrapper* layoutWrapper, float& mainLength);
    virtual void SkipLargeOffset(float mainSize, LayoutWrapper* layoutWrapper);

    // fill start of viewport
    bool FillBlankAtStart(float mainSize, float crossSize, LayoutWrapper* layoutWrapper);
    float FillNewLineForward(float crossSize, float mainSize, LayoutWrapper* layoutWrapper);
    void AddForwardLines(int32_t currentIndex, float crossSize, float mainSize, LayoutWrapper* layoutWrapper);
    void UpdateMatrixForAddedItems();
    // Fill forward one line, but do not update startMainLineIndex_ and startIndex_
    virtual void FillOneLineForwardWithoutUpdatingStartIndex(
        float crossSize, float mainSize, LayoutWrapper* layoutWrapper);

    // fill end of viewport
    void FillBlankAtEnd(float mainSize, float crossSize, LayoutWrapper* layoutWrapper, float& mainLength);
    float FillNewLineBackward(float crossSize, float mainSize, LayoutWrapper* layoutWrapper, bool reverse);
    void FillCurrentLine(float mainSize, float crossSize, LayoutWrapper* layoutWrapper);

    // Measure grid item which not exist in grid matrix already, need to place it and save to grid matrix.
    int32_t MeasureNewChild(const SizeF& frameSize, int32_t itemIndex, LayoutWrapper* layoutWrapper,
        const RefPtr<LayoutWrapper>& childLayoutWrapper, bool reverse);
    // Measure grid item which exist in grid matrix already, needn't to place it again.
    int32_t MeasureChildPlaced(const SizeF& frameSize, int32_t itemIndex, int32_t crossStart,
        LayoutWrapper* layoutWrapper, const RefPtr<LayoutWrapper>& childLayoutWrapper);
    bool CheckNeedMeasure(const RefPtr<LayoutWrapper>& layoutWrapper, const LayoutConstraintF& layoutConstraint) const;
    bool CheckNeedMeasureWhenStretch(
        const RefPtr<LayoutWrapper>& layoutWrapper, const LayoutConstraintF& layoutConstraint) const;
    void MeasureChild(LayoutWrapper* layoutWrapper, const SizeF& frameSize,
        const RefPtr<LayoutWrapper>& childLayoutWrapper, int32_t crossStart, int32_t crossSpan);

    // Compote position of grid item in cross axis.
    float ComputeItemCrossPosition(int32_t crossStart) const;
    virtual void LargeItemLineHeight(const RefPtr<LayoutWrapper>& itemWrapper);
    // Find next valid cell when current is not valid.
    bool GetNextGrid(int32_t& curMain, int32_t& curCross, bool reverse) const;
    // Find a valid cell to place grid item and save to grid matrix.
    bool CheckGridPlaced(int32_t index, int32_t main, int32_t cross, int32_t mainSpan, int32_t crossSpan);
    LayoutConstraintF CreateChildConstraint(float mainSize, float crossSize,
        const RefPtr<GridLayoutProperty>& gridLayoutProperty, int32_t crossStart, int32_t crossSpan) const;
    void ModifyCurrentOffsetWhenReachEnd(float mainSize, LayoutWrapper* layoutWrapper);
    void InitialItemsCrossSize(const RefPtr<GridLayoutProperty>& layoutProperty, const SizeF& frameSize,
        int32_t childrenCount, double originalWidth);
    bool IsIndexInMatrix(int32_t index, int32_t& startLine);
    void UpdateGridLayoutInfo(LayoutWrapper* layoutWrapper, float mainSize);
    virtual void GetTargetIndexInfoWithBenchMark(
        LayoutWrapper* layoutWrapper, bool isTargetBackward, int32_t targetIndex);

    void UpdateOffsetOnVirtualKeyboardHeightChange(LayoutWrapper* layoutWrapper, float mainSize);
    void AdaptToChildMainSize(LayoutWrapper* layoutWrapper, RefPtr<GridLayoutProperty>& gridLayoutProperty,
        float mainSize, SizeF idealSize, bool matchChildren);
    void UpdateOffsetOnHeightChangeDuringAnimation(LayoutWrapper* layoutWrapper, float mainSize);

    virtual int32_t GetStartingItem(LayoutWrapper* layoutWrapper, int32_t currentIndex);

    OffsetF CalculateLargeItemOffset(
        OffsetF currOffset, int32_t itemIndex, int32_t currLineIndex, int32_t currentCrossIndex);
    bool NeedAdjust(const RefPtr<GridItemLayoutProperty>& itemLayoutWrapper);
    virtual void AdjustRowColSpan(
        const RefPtr<LayoutWrapper>& itemLayoutWrapper, LayoutWrapper* layoutWrapper, int32_t itemIndex);
    void LargeItemNextLineHeight(int32_t currentLineIndex, LayoutWrapper* layoutWrapper);
    void LargeItemForwardLineHeight(int32_t currentLineIndex, LayoutWrapper* LayoutWrapper);
    int32_t CalculateLineIndexForLargeItem(std::map<int32_t, std::map<int32_t, int32_t>>::iterator gridMatrixIter,
        int32_t currentIndex, int32_t lineIndex, LayoutWrapper* layoutWrapper);
    void CalculateLineHeightForLargeItem(int32_t lineIndex, int32_t currentLineIndex, LayoutWrapper* layoutWrapper);
    void ScrollToIndexStart(LayoutWrapper* layoutWrapper, int32_t targetIndex);
    void ScrollToIndexAuto(LayoutWrapper* layoutWrapper, float mainSize, int32_t targetIndex);
    bool IsScrollToEndLine() const;
    bool IsEndLineInScreenWithGap(int32_t targetLine, float totalViewHeight, float mainSize) const;
    void CalcScrollToIndexAutoWithContentOffset(int32_t startLine, float mainSize);
    void UpdateCurrentOffsetForJumpTo(float mainSize);
    void SupplyAllData2ZeroIndex(float mainSize, float crossSize, LayoutWrapper* layoutWrapper);

    void FillCacheLineAtEnd(float mainSize, float crossSize, LayoutWrapper* layoutWrapper);
    float FillNewCacheLineBackward(float crossSize, float mainSize, LayoutWrapper* layoutWrapper, int32_t currentLine);
    // Sync-cache-in-layout rework of Step 1 in FillNewCacheLineBackward: resolves the
    // wrapper of the cache item, building and measuring it in the current frame when
    // syncCacheBuild_ is set; when the item cannot be built now, defers the remaining
    // cells of the line to predictBuildList_ and returns null (the caller fails the fill
    // with -1.0f).
    RefPtr<LayoutWrapper> GetSyncCacheItemOrDeferRest(
        LayoutWrapper* layoutWrapper, int32_t currentIndex, int32_t startCross, int32_t currentLine);
    /**
     * @brief Step 1 of the cache-line fills: resolve the wrapper of the cache item at
     *        currentIndex, building and measuring it in the current frame when syncCacheBuild_
     *        is set. Returns null when the item cannot be resolved now (the caller defers the
     *        remaining cells of the line to predictBuildList_).
     *
     *        It only resolves what already exists or what sync mode builds in-frame; in async
     *        mode an unbuilt cell stays unresolved (null) and the caller defers it, so the item
     *        builder keeps running in the idle predict task.
     */
    RefPtr<LayoutWrapper> ResolveCacheItemWrapper(LayoutWrapper* layoutWrapper, int32_t currentIndex);
    // In sync-build mode, checks every item of a fully recorded line and rebuilds the
    // missing nodes in the current frame.
    void RebuildRecordedLineItems(LayoutWrapper* layoutWrapper, const std::map<int32_t, int32_t>& lineItems);
    int32_t MeasureCachedChild(const SizeF& frameSize, int32_t itemIndex, LayoutWrapper* layoutWrapper,
        const RefPtr<LayoutWrapper>& childLayoutWrapper);

    void CreateCachedChildConstraint(LayoutWrapper* layoutWrapper, float mainSize, float crossSize);

    /**
     * @brief Sync-cache-in-layout strategy: build, measure and deactivate cache-range items
     *        synchronously inside the current-frame Layout when showCache is false.
     *
     *        The tail re-runs FillCacheLineAtEnd in sync-build mode so unbuilt cache items are
     *        built, measured and placed into gridMatrix_ in the same frame — including lines
     *        already fully recorded in gridMatrix_ whose nodes were recycled by a jump or a
     *        fast swipe (FillNewCacheLineBackward now checks and rebuilds each item of a
     *        fully recorded line instead of trusting the records);
     *        the front fills and records the cache lines above the start line (the head fill
     *        in SyncPreload, guarded by TempLayoutRange), because after a data change reset
     *        those lines have no matrix records and the main positioning loop would
     *        skip them. The main positioning loop then layouts and syncs them like any
     *        other item in the cache range.
     */
    void SyncLayoutCacheItems(LayoutWrapper* layoutWrapper);

    /**
     * @brief Builds one cache item for the sync-cache-in-layout strategy: cache build (not
     *        attached to the render tree), deactivate, then measure with the span-adjusted
     *        cache constraint. Returns null when the build fails; the caller falls back to
     *        the predict defer.
     */
    RefPtr<LayoutWrapper> BuildSyncCacheItem(LayoutWrapper* layoutWrapper, int32_t itemIndex);

    /**
     * @brief Constraint used by BuildSyncCacheItem to measure one sync-built cache item.
     *        Virtual because the cross span source differs per algorithm: the base reads it
     *        from GridItemLayoutProperty (the same source as the base PredictBuildItem on
     *        the async predict path), while GridScrollWithOptionsLayoutAlgorithm resolves it
     *        from GridLayoutOptions (irregularIndexes / onGetIrregularSizeByIndex), mirroring
     *        its PreloadItems override. Without the override an irregular cache item is
     *        measured with the regular single-cell constraint.
     */
    virtual LayoutConstraintF GenerateSyncCacheItemConstraint(
        const GridItemLayoutProperty& itemProperty, LayoutWrapper* layoutWrapper, int32_t itemIndex);

    static bool PredictBuildItem(FrameNode& host, int32_t itemIdx, const GridPredictLayoutParam& param);
    static void SyncGeometry(RefPtr<LayoutWrapper>& wrapper);
    void CompleteItemCrossPosition(LayoutWrapper* layoutWrapper, const std::map<int32_t, int32_t>& items);
    /**
     * @brief Updates the main line during ReloadToStartIndex based on the new crossCount_.
     *
     * @param startIdx index of the first GridItem in viewport
     */
    virtual void UpdateMainLineOnReload(int32_t startIdx);

    // get [resetFromStart,resetFromUpdate]
    std::pair<bool, bool> GetResetMode(LayoutWrapper* layoutWrapper, int32_t updateIdx);

    // True when CheckReset will discard gridMatrix_ in this measure.
    // An unset lastCrossCount_ is not a reset: FillGridViewportAndMeasureChildren
    // assigns it from crossCount_ before CheckReset.
    bool WillResetMatrixFromStart(LayoutWrapper* layoutWrapper);

    void CheckReset(float mainSize, float crossSize, LayoutWrapper* layoutWrapper);

    bool CheckLastLineItemFullyShowed(LayoutWrapper* layoutWrapper);

    void ResetOffsetWhenHeightChanged();

    bool IsIrregularLine(int32_t lineIndex) const override;

    void MergeRemainingLines(std::map<int32_t, std::map<int32_t, int32_t>> matrix, int32_t forwardLines);

    bool SkipLargeLineHeightLines(float mainSize);

    /**
     * @brief immediately create & measure items in cache range.
     *
     * @param cacheLineCnt number of lines to preload above and below viewport.
     */
    void SyncPreload(LayoutWrapper* wrapper, int32_t cacheLineCnt, float crossSize, float mainSize);

    virtual std::pair<int32_t, int32_t> CalculateCachedCount(LayoutWrapper* layoutWrapper, int32_t cachedCount)
    {
        return std::make_pair(cachedCount * info_.crossCount_, cachedCount * info_.crossCount_);
    }

    std::string GetReloadReasonStr(GridReloadReason reason)
    {
        switch (reason) {
            case GridReloadReason::INIT:
                return "init";
            case GridReloadReason::CROSS_COUNT_CHANGE:
                return "cross count change";
            case GridReloadReason::DATA_RELOAD:
                return "data reload";
            case GridReloadReason::SCROLL_TO_INDEX:
                return "scroll to index";
            case GridReloadReason::SKIP_LARGE_OFFSET:
                return "skip large offset";
            default:
                return "";
        }
    }

    bool HasLayoutOptions(LayoutWrapper* layoutWrapper);

    virtual void PreloadItems(LayoutWrapper* layoutWrapper);

    void ClearUnlayoutedItems(LayoutWrapper* layoutWrapper);

    void UpdateUnlayoutedItems();

protected:
    uint32_t mainCount_ = Infinity<int32_t>();
    int32_t currentItemRowSpan_ = 0;
    int32_t currentItemColSpan_ = 0;
    int32_t currentItemRowStart_ = -1;
    int32_t currentItemColStart_ = -1;
    int32_t currentItemRowEnd_ = -1;
    int32_t currentItemColEnd_ = -1;
    float cellAveLength_ = -1.0f;
    float mainGap_ = 0;
    float crossGap_ = 0;
    std::map<int32_t, float> itemsCrossSize_; // grid item's size in cross axis.
    std::list<GridPreloadItem> predictBuildList_;
    // Sync-cache-in-layout mode: FillNewCacheLineBackward builds and measures unbuilt cache
    // items in-frame instead of deferring them to predictBuildList_. Only set during
    // SyncLayoutCacheItems.
    bool syncCacheBuild_ = false;
    LayoutConstraintF cachedChildConstraint_;
    std::map<int32_t, float> unLayoutedItems_;

private:
    /**
     * @brief Measure items on a line previously recorded
     *
     * @param line index of line to measure
     * updates @param mainLength by adding this line's measured height
     * updates @param endIdx with max item index in this line
     * updates @param isScrollableSpringMotionRunning spring effect is runnning
     * @return false if line isn't recorded.
     */
    bool MeasureExistingLine(
        int32_t line, float& mainLength, int32_t& endIdx, bool isScrollableSpringMotionRunning = false);

    bool HaveToMeasureInNextFrame(bool reverse, LayoutWrapper* layoutWrapper) const;
    
    /**
     * @brief Check next line(previously recorded) height is zero
     *
     * @param currentLine index of current line, next line is (currentLine + 1)
     * @return true if next line is recorded and line height is zero, false if next line isn't recorded
     */
    bool IsNextExistLineHeightZero(const int32_t currentLine) const;

    float GetContentHeight(LayoutWrapper* layoutWrapper);

    LayoutWrapper* wrapper_ = nullptr;
    SizeF frameSize_;
    int32_t currentMainLineIndex_ = 0;        // it equals to row index in vertical grid
    int32_t moveToEndLineIndex_ = -1;         // place index in the last line when scroll to index after matrix

    float crossPaddingOffset_ = 0;
    int32_t lastCross_ = 0;
    int32_t cacheEnd_ = 0;
    bool isChildrenUpdated_ = false;

    bool expandSafeArea_ = false;
    bool canOverScrollStart_ = false;
    bool canOverScrollEnd_ = false;
    bool enableSkipping_ = true;               // enables skipping lines on a large offset change.
    bool BuildFastScrollSpanMatrix(LayoutWrapper* layoutWrapper, int32_t targetIndex, int32_t& firstLine);
    void FindFastScrollAnchor(int32_t& firstLine, int32_t& firstIndex);
    bool UpdateFrameSizeForMeasure(const RefPtr<GridLayoutProperty>& gridLayoutProperty, bool& matchChildren);
    bool ShouldSyncLoad(const RefPtr<GridLayoutProperty>& gridLayoutProperty, bool matchChildren) const;
    float ClampOffsetOnReachStart();
    bool PrepareFastScrollViewport(float mainSize, float crossSize, LayoutWrapper* layoutWrapper);
    void PrepareFastScroll(LayoutWrapper* layoutWrapper);
    std::optional<RectF> GetFastScrollTargetRect(LayoutWrapper* layoutWrapper, int32_t targetIndex);

    std::optional<GridFastScrollTarget> fastScrollPreparation_;
    bool fastScrollAnchorPrepared_ = false;
    bool fastScrollKeepViewport_ = false;
    bool fastScrollPreparationOnly_ = false;
    bool fastScrollPreparationFailed_ = false;
    bool isLayouted_ = true;
    std::unique_ptr<GridLayoutInfo> infoCopy_; // legacy impl to save independent data for animation.

    // Map structure: [index, crossPosition], store cross position of each item.
    std::map<int32_t, float> itemsCrossPosition_;
    int32_t scrollSource_ = SCROLL_FROM_NONE;
    OffsetF childFrameOffset_;
    GridReloadReason reason_ = GridReloadReason::INIT;

    ACE_DISALLOW_COPY_AND_MOVE(GridScrollLayoutAlgorithm);
};

} // namespace OHOS::Ace::NG
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_GRID_GRID_SCROLL_GRID_SCROLL_LAYOUT_ALGORITHM_H
