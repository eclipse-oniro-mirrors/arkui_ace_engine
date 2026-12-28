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

#include "core/components_ng/pattern/grid/grid_layout_base_algorithm.h"

#include "base/log/log_wrapper.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/scroll_placeholder/scroll_placeholder_observer.h"
#include "core/components_ng/pattern/grid/grid_item_model_ng.h"
#include "core/components_ng/pattern/grid/grid_item_layout_property.h"
#include "core/components_ng/pattern/grid/grid_item_pattern.h"
#include "core/components_ng/pattern/grid/grid_layout_property.h"
#include "core/components_ng/pattern/grid/grid_pattern.h"
#include "core/components_ng/pattern/scrollable/scrollable_paint_property.h"
#include "core/components_ng/pattern/scrollable/scrollable_utils.h"
#include "core/components_ng/pattern/grid/grid_layout_base_algorithm.h"
#include "core/components_ng/property/measure_utils.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace OHOS::Ace::NG {
namespace {
RefPtr<LayoutWrapper> CreateDummyGridItemChild()
{
    auto wrapper = GridItemModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    wrapper->GetLayoutProperty()->UpdateUserDefinedIdealSize(CalcSize(CalcLength(0), CalcLength(0)));
    return wrapper;
}

std::pair<float, float> GetMainStartEnd(const RectF& rect, Axis axis, bool isReverse, float frameMainSize)
{
    const float start = axis == Axis::VERTICAL ? rect.Top() : rect.Left();
    const float size = rect.GetSize().MainSize(axis);
    if (isReverse) {
        const float end = frameMainSize - start;
        return { end - size, end };
    }
    return { start, start + size };
}

RectF GetPaddingRectInFrame(const RefPtr<GeometryNode>& geo)
{
    CHECK_NULL_RETURN(geo, RectF());
    auto size = geo->GetFrameSize();
    OffsetF offset;
    const auto& padding = geo->GetPadding();
    if (padding) {
        MinusPaddingToSize(*padding, size);
        offset = OffsetF(padding->left.value_or(0.0f), padding->top.value_or(0.0f));
    }
    return RectF { offset, size };
}

std::optional<RectF> ResolveCustomClipRect(
    const RefPtr<ShapeRect>& shape, const ScaleProperty& scale, const SizeF& frameSize, Axis axis)
{
    CHECK_NULL_RETURN(shape, std::nullopt);
    const float mainSize = frameSize.MainSize(axis);
    if (GreaterOrEqualToInfinity(mainSize)) {
        return std::nullopt;
    }
    float x = ConvertToPx(shape->GetOffset().GetX(), scale, frameSize.Width()).value_or(0.0f);
    float y = ConvertToPx(shape->GetOffset().GetY(), scale, frameSize.Height()).value_or(0.0f);
    float width = ConvertToPx(shape->GetWidth(), scale, frameSize.Width()).value_or(0.0f);
    float height = ConvertToPx(shape->GetHeight(), scale, frameSize.Height()).value_or(0.0f);
    return RectF { x, y, width, height };
}

std::optional<RectF> ResolveContentClipRect(
    ContentClipMode mode, const RefPtr<GeometryNode>& geo, const std::optional<ExpandEdges>& safeAreaPad)
{
    CHECK_NULL_RETURN(geo, std::nullopt);
    switch (mode) {
        case ContentClipMode::CONTENT_ONLY:
            return GetPaddingRectInFrame(geo);
        case ContentClipMode::SAFE_AREA: {
            if (!safeAreaPad.has_value()) {
                return std::nullopt;
            }
            auto rect = GetPaddingRectInFrame(geo);
            auto size = rect.GetSize();
            AddPaddingToSize(safeAreaPad.value(), size);
            auto offset = rect.GetOffset();
            offset -= OffsetF(safeAreaPad->left.value_or(0.0f), safeAreaPad->top.value_or(0.0f));
            return RectF { offset, size };
        }
        case ContentClipMode::BOUNDARY:
            return RectF { OffsetF(), geo->GetFrameSize() };
        default:
            return std::nullopt;
    }
}
} // namespace

bool GridLayoutBaseAlgorithm::IsSyncCacheLayoutEnabled(LayoutWrapper* layoutWrapper) const
{
    CHECK_NULL_RETURN(layoutWrapper, false);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_RETURN(host, false);
    auto pattern = host->GetPattern<GridPattern>();
    CHECK_NULL_RETURN(pattern, false);
    return pattern->IsSyncCacheLayoutEnabled();
}

void GridLayoutBaseAlgorithm::UpdateRealGridItemPositionInfo(
    const RefPtr<LayoutWrapper>& itemLayoutWrapper, int32_t mainIndex, int32_t crossIndex)
{
    auto gridItemLayoutProperty = AceType::DynamicCast<GridItemLayoutProperty>(itemLayoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(gridItemLayoutProperty);
    bool isItemAtExpectedPosition = gridItemLayoutProperty->CheckWhetherCurrentItemAtExpectedPosition(info_.axis_);
    auto gridItemNode = itemLayoutWrapper->GetHostNode();
    CHECK_NULL_VOID(gridItemNode);
    auto gridItemPattern = gridItemNode->GetPattern<GridItemPattern>();
    CHECK_NULL_VOID(gridItemPattern);
    if (isItemAtExpectedPosition) {
        gridItemPattern->ResetGridItemInfo();
    }
    if (!isItemAtExpectedPosition && info_.hasBigItem_) {
        GridItemIndexInfo itemInfo;
        itemInfo.mainIndex = mainIndex;
        itemInfo.crossIndex = crossIndex;
        itemInfo.mainSpan = gridItemLayoutProperty->GetRealMainSpan(info_.axis_);
        itemInfo.crossSpan = gridItemLayoutProperty->GetRealCrossSpan(info_.axis_);
        itemInfo.mainStart = mainIndex - itemInfo.mainSpan + 1;
        itemInfo.mainEnd = mainIndex;
        itemInfo.crossStart = crossIndex;
        itemInfo.crossEnd = crossIndex + itemInfo.crossSpan - 1;
        gridItemPattern->ResetGridItemInfo();
        gridItemPattern->SetIrregularItemInfo(itemInfo);
    }
}

void GridLayoutBaseAlgorithm::ResetFocusedIndex(LayoutWrapper* layoutWrapper)
{
    auto grid = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(grid);
    auto pattern = grid->GetPattern<GridPattern>();
    CHECK_NULL_VOID(pattern);
    pattern->ResetFocusedIndex();
}

void GridLayoutBaseAlgorithm::AdjustChildrenHeight(LayoutWrapper* layoutWrapper)
{
    info_.clearStretch_ = false;
    auto gridLayoutProperty = AceType::DynamicCast<GridLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(gridLayoutProperty);
    const int32_t cacheCount = gridLayoutProperty->GetCachedCountValue(info_.defCachedCount_);
    const int32_t startLine = std::max(info_.startMainLineIndex_ - cacheCount, 0);
    const int32_t endLine = info_.endMainLineIndex_ + cacheCount;
    for (int i = startLine; i <= endLine; i++) {
        if (IsIrregularLine(i)) {
            continue;
        }
        const auto& line = info_.gridMatrix_.find(i);
        if (line == info_.gridMatrix_.end() || line->second.empty()) {
            continue;
        }

        auto lineHeightIter = info_.lineHeightMap_.find(i);
        if (lineHeightIter == info_.lineHeightMap_.end()) {
            continue;
        }
        const float lineHeight = lineHeightIter->second;

        for (auto iter = line->second.begin(); iter != line->second.end(); iter++) {
            const int32_t itemIndex = iter->second;
            auto child = layoutWrapper->GetChildByIndex(itemIndex);
            if (!child) {
                break;
            }
            auto childLayoutProperty = AceType::DynamicCast<GridItemLayoutProperty>(child->GetLayoutProperty());
            if (!childLayoutProperty) {
                break;
            }
            auto childConstraint = childLayoutProperty->GetLayoutConstraint();
            if (!childLayoutProperty->GetNeedStretch() &&
                childConstraint->selfIdealSize.MainSize(info_.axis_).has_value()) {
                continue;
            }

            auto childFrameSize = child->GetGeometryNode()->GetFrameSize();
            if (GreatOrEqual(childFrameSize.MainSize(info_.axis_), lineHeight)) {
                continue;
            }
            childConstraint->selfIdealSize.SetMainSize(lineHeight, info_.axis_);
            childLayoutProperty->SetNeedStretch(true);
            childLayoutProperty->SetAxis(info_.axis_);
            child->Measure(childConstraint);
        }
    }
}

void GridLayoutBaseAlgorithm::UpdateOverlay(LayoutWrapper* layoutWrapper)
{
    auto frameNode = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(frameNode);
    auto paintProperty = frameNode->GetPaintProperty<ScrollablePaintProperty>();
    CHECK_NULL_VOID(paintProperty);
    if (!paintProperty->GetFadingEdge().value_or(false)) {
        return;
    }
    auto overlayNode = frameNode->GetOverlayNode();
    CHECK_NULL_VOID(overlayNode);
    auto geometryNode = frameNode->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);
    auto overlayGeometryNode = overlayNode->GetGeometryNode();
    CHECK_NULL_VOID(overlayGeometryNode);
    overlayGeometryNode->SetFrameSize(geometryNode->GetFrameSize(true));
}

void GridLayoutBaseAlgorithm::LostChildFocusToSelf(LayoutWrapper* layoutWrapper, int32_t start, int32_t end)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto focusHub = host->GetFocusHub();
    CHECK_NULL_VOID(focusHub);
    CHECK_NULL_VOID(focusHub->IsCurrentFocus());
    auto focusIndex = host->GetPattern<GridPattern>()->GetFocusedIndex();
    CHECK_NULL_VOID(focusIndex.has_value());
    if (focusIndex.value() >= start && focusIndex.value() <= end) {
        return;
    }
    auto childFocusHub = focusHub->GetLastWeakFocusNode().Upgrade();
    CHECK_NULL_VOID(childFocusHub);
    if (childFocusHub->IsCurrentFocus()) {
        focusHub->LostChildFocusToSelf();
    }
}

void GridLayoutBaseAlgorithm::CalcContentOffset(LayoutWrapper* layoutWrapper, float mainSize)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto property = AceType::DynamicCast<GridLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(property);
    auto startOffset = property->GetContentStartOffset();
    if (!startOffset.has_value()) {
        info_.contentStartOffset_ = 0;
    }
    auto endOffset = property->GetContentEndOffset();
    if (!endOffset.has_value()) {
        info_.contentEndOffset_ = 0;
    }
    if (!endOffset && !startOffset) {
        return;
    }
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto pipeline = host->GetContext();
    CHECK_NULL_VOID(pipeline);
    if (startOffset) {
        info_.contentStartOffset_ =
            std::max(pipeline->NormalizeToPx(Dimension(startOffset.value(), DimensionUnit::VP)), 0.0);
    }
    if (endOffset) {
        info_.contentEndOffset_ =
            std::max(pipeline->NormalizeToPx(Dimension(endOffset.value(), DimensionUnit::VP)), 0.0);
    }
    if (GreatOrEqual(info_.contentStartOffset_ + info_.contentEndOffset_, mainSize)) {
        info_.contentStartOffset_ = 0.0f;
        info_.contentEndOffset_ = 0.0f;
    }
}

void GridLayoutBaseAlgorithm::PostClipContentSafeAreaBundle(LayoutWrapper* layoutWrapper) const
{
    if (contentClipMode_ != ContentClipMode::SAFE_AREA) {
        return;
    }
    CHECK_NULL_VOID(layoutWrapper);
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    host->PostBundle({}, false, LayoutSafeAreaBundleType::CONTENT_CLIP_SAFE_AREA);
}

void GridLayoutBaseAlgorithm::CalculateContentClipFixOffset(LayoutWrapper* layoutWrapper, float mainSize)
{
    CHECK_NULL_VOID(layoutWrapper);
    // Force-reset at the start of every Measure (ADR-3) so the fix offsets stay 0
    // when the extension is inactive (zero-change).
    info_.startFixOffset_ = 0.0f;
    info_.endFixOffset_ = 0.0f;
    if (contentClipMode_ == ContentClipMode::CONTENT_ONLY) {
        return;
    }

    PostClipContentSafeAreaBundle(layoutWrapper);
    if (contentClipMode_ == ContentClipMode::SAFE_AREA && !safeAreaPad_.has_value()) {
        return;
    }

    auto layoutProperty = AceType::DynamicCast<GridLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(layoutProperty);
    auto geometryNode = layoutWrapper->GetGeometryNode();
    CHECK_NULL_VOID(geometryNode);

    Axis axis = layoutProperty->IsVertical() ? Axis::VERTICAL : Axis::HORIZONTAL;
    std::optional<RectF> clipRect;
    if (contentClipMode_ == ContentClipMode::CUSTOM) {
        const auto& constraint = layoutProperty->GetLayoutConstraint();
        CHECK_NULL_VOID(constraint);
        clipRect = ResolveCustomClipRect(
            clipShapeRect_, constraint->scaleProperty, geometryNode->GetFrameSize(), axis);
    } else {
        clipRect = ResolveContentClipRect(contentClipMode_, geometryNode, safeAreaPad_);
    }
    if (!clipRect.has_value()) {
        return;
    }

    const bool isReverse = layoutProperty->IsReverse();
    const float frameMainSize = geometryNode->GetFrameSize().MainSize(axis);
    auto contentRect = GetPaddingRectInFrame(geometryNode);
    auto [contentStart, contentEnd] = GetMainStartEnd(contentRect, axis, isReverse, frameMainSize);
    auto [clipStart, clipEnd] = GetMainStartEnd(clipRect.value(), axis, isReverse, frameMainSize);

    if (GreatNotEqual(contentStart, clipStart)) {
        info_.startFixOffset_ = contentStart - clipStart;
    }
    if (GreatNotEqual(clipEnd, contentEnd)) {
        info_.endFixOffset_ = clipEnd - contentEnd;
    }
}

RefPtr<LayoutWrapper> GridLayoutBaseAlgorithm::GetGridItem(
    LayoutWrapper* layoutWrapper, int32_t index, bool addToRenderTree, bool isCache)
{
    bool isEmptyBranch = false;
    return GetGridItem(layoutWrapper, index, addToRenderTree, isCache, isEmptyBranch);
}

RefPtr<LayoutWrapper> GridLayoutBaseAlgorithm::GetGridItem(
    LayoutWrapper* layoutWrapper, int32_t index, bool addToRenderTree, bool isCache, bool& isEmptyBranch)
{
    isEmptyBranch = false;
    const auto& layoutProperty = DynamicCast<GridLayoutProperty>(layoutWrapper->GetLayoutProperty());
    // Scroll placeholder acquisition pre-check (ADR-2/ADR-7, 2026-10-12): the
    // budget decision and shell mounting stay with the pattern (it owns the frame
    // context); the index->wrapper substitution itself executes in
    // FrameProxy::GetFrameNodeByIndex, gated by an explicit per-acquisition
    // declaration. Only a fill loop of an enabled host passes the declaration
    // down, so every other caller of the host acquisition keeps the unmodified
    // semantics. Cache/preload paths never substitute.
    bool allowPlaceholderSubstitution = false;
    if (!isCache && layoutWrapper) {
        const auto& host = layoutWrapper->GetHostNode();
        const auto& pattern = host ? host->GetPattern<GridPattern>() : nullptr;
        if (pattern && pattern->IsScrollPlaceholderEnabled()) {
            pattern->PrepareScrollPlaceholderForAcquisition(index);
            allowPlaceholderSubstitution = true;
        }
    }
    // Scroll placeholder load observation at the Grid child build call point: predict before
    // the real builder runs on an unbuilt index and sample its duration afterwards. Observation
    // only; the dummy empty-branch fallback is reported after the acquisition so it never feeds
    // the cost model.
    ScrollPlaceholderItemBuildScope buildScope(
        ScrollPlaceholderComponentType::GRID, layoutWrapper, index, isCache);
    if (layoutProperty->GetSupportLazyLoadingEmptyBranch().value_or(false)) {
        auto wrapper = layoutWrapper->GetOrCreateChildByIndex(
            index, addToRenderTree, isCache, allowPlaceholderSubstitution);
        buildScope.SetAcquiredWrapper(wrapper);
        if (!wrapper) {
            // The item builder produced nothing for this index: hand out the placeholder and
            // report it, so callers that must not treat it as a real item do not have to guess
            // from the node itself (a pooled placeholder may still carry a stale parent).
            isEmptyBranch = true;
            wrapper = CreateDummyGridItemChild();
        }
        return wrapper;
    }
    auto wrapper = layoutWrapper->GetOrCreateChildByIndex(
        index, addToRenderTree, isCache, allowPlaceholderSubstitution);
    buildScope.SetAcquiredWrapper(wrapper);
    return wrapper;
}

void GridLayoutBaseAlgorithm::UpdateGridDecodeCacheWindow(LayoutWrapper* layoutWrapper, int32_t cacheCount)
{
    CHECK_NULL_VOID(layoutWrapper);
    if (!ScrollableUtils::IsLowMemoryDeviceRuntime()) {
        return;
    }
    UpdateGridDecodeCacheWindowInternal(layoutWrapper, cacheCount);
}

void GridLayoutBaseAlgorithm::UpdateGridDecodeCacheWindowInternal(LayoutWrapper* layoutWrapper, int32_t cacheCount)
{
    auto host = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(host);
    auto props = host->GetLayoutProperty<GridLayoutProperty>();
    CHECK_NULL_VOID(props);
    if (props->GetShowCachedItemsValue(false)) {
        return;
    }
    if (cacheCount <= 0 || info_.gridMatrix_.empty()) {
        return;
    }
    const int32_t decodeWindow = ScrollableUtils::CalcDecodeWindowCount(cacheCount);
    if (decodeWindow <= 0) {
        return;
    }
    const int32_t startLine = info_.startMainLineIndex_;
    const int32_t endLine = info_.endMainLineIndex_;
    TAG_LOGD(AceLogTag::ACE_GRID,
        "decode window: cacheCount=%{public}d, window=%{public}d, visible=[%{public}d,%{public}d], "
        "decode=[%{public}d,%{public}d], cache=[%{public}d,%{public}d]",
        cacheCount, decodeWindow, startLine, endLine,
        startLine - decodeWindow, endLine + decodeWindow,
        startLine - cacheCount, endLine + cacheCount);
    auto decodeItems = CollectDecodeItems(startLine - decodeWindow, endLine + decodeWindow);
    ApplyItemDecodeState(host, decodeItems);
}

std::set<int32_t> GridLayoutBaseAlgorithm::CollectDecodeItems(int32_t decodeStartLine, int32_t decodeEndLine) const
{
    std::set<int32_t> decodeItems;
    for (auto lineIt = info_.gridMatrix_.lower_bound(decodeStartLine);
         lineIt != info_.gridMatrix_.end() && lineIt->first <= decodeEndLine; ++lineIt) {
        for (const auto& entry : lineIt->second) {
            int32_t itemIdx = entry.second;
            decodeItems.insert(itemIdx < 0 ? -itemIdx : itemIdx);
        }
    }
    return decodeItems;
}

void GridLayoutBaseAlgorithm::ApplyItemDecodeState(
    const RefPtr<FrameNode>& host, const std::set<int32_t>& decodeItems)
{
    CHECK_NULL_VOID(host);
    std::set<int32_t> processedNodeIds;
    const int32_t totalItemCount = info_.GetChildrenCount();
    for (int32_t idx = 0; idx < totalItemCount; ++idx) {
        auto itemFrameNode = AceType::Claim(host->GetFrameNodeChildByIndexWithoutBuild(idx));
        CHECK_NULL_CONTINUE(itemFrameNode);
        if (!processedNodeIds.insert(itemFrameNode->GetId()).second) {
            continue;
        }
        bool active = decodeItems.count(idx) > 0;
        ScrollableUtils::UpdateCachedItemDecodeState(itemFrameNode, active);
    }
}
} // namespace OHOS::Ace::NG
