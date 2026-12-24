/*
 * Copyright (c) 2022-2026 Huawei Device Co., Ltd.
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

#include "core/components_ng/pattern/dialog/dialog_layout_algorithm.h"
#include "core/components_ng/manager/navigation/navigation_manager.h"
#include "core/components_ng/property/measure_utils.h"
#include "core/pipeline/container_window_manager.h"

#include "base/hiviewdfx/histogram_wrapper.h"
#include "core/components_ng/manager/handedness/handedness_config.h"
#include "base/image/image_color_filter.h"
#include "base/subwindow/subwindow_manager.h"
#include "base/utils/feature_param.h"
#include "core/common/ace_engine.h"
#include "core/components/common/layout/grid_column_info.h"
#include "core/components/container_modal/container_modal_constants.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "core/components_ng/manager/safe_area/safe_area_manager.h"
#include "core/components_ng/layout/overlay_safe_area_helper.h"
#include "core/components_ng/pattern/dialog/dialog_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_property.h"
#include "core/components_ng/pattern/navigation/navdestination_pattern_base.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/overlay/dialog_manager.h"
#if defined(ENABLE_SPLIT_MODE)
#include "core/components_ng/pattern/stage/force_split/parallel_stage_manager.h"
#endif
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "core/components_ng/pattern/scroll/scroll_pattern.h"
#include "core/components_ng/pattern/text/text_layout_algorithm.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

namespace OHOS::Ace::NG {
namespace {

// Using UX spec: Constrain max height within 4/5 of screen height.
constexpr double DIALOG_HEIGHT_RATIO = 0.8;
constexpr double DIALOG_HEIGHT_RATIO_FOR_LANDSCAPE = 0.9;
constexpr double DIALOG_HEIGHT_RATIO_FOR_CAR = 0.95;
// Using UX spec: Limit dialog to 9/10 of viewport height, centered.
constexpr double DIALOG_VIEWPORT_HEIGHT_RATIO = 0.9;
constexpr Dimension DIALOG_MIN_HEIGHT = 70.0_vp;
constexpr Dimension FULLSCREEN = 100.0_pct;
constexpr Dimension MULTIPLE_DIALOG_OFFSET_X = 48.0_vp;
constexpr Dimension INNER_SCROLL_MIN_HEIGHT = 100.0_vp;
constexpr Dimension MULTIPLE_DIALOG_OFFSET_Y = 48.0_vp;
constexpr Dimension SUBWINDOW_DIALOG_DEFAULT_WIDTH = 400.0_vp;
constexpr Dimension AVOID_LIMIT_PADDING = 8.0_vp;
// Handedness layout safe-area clearances.
constexpr Dimension HANDEDNESS_TOP_SAFE_PADDING = 8.0_vp;
constexpr Dimension HANDEDNESS_BOTTOM_SAFE_PADDING = 16.0_vp;
constexpr Dimension HANDEDNESS_HORIZONTAL_MARGIN_MD = 24.0_vp;
constexpr Dimension HANDEDNESS_HORIZONTAL_MARGIN_LG = 32.0_vp;
constexpr double EXPAND_DISPLAY_WINDOW_HEIGHT_RATIO = 0.67;
constexpr double EXPAND_DISPLAY_DIALOG_HEIGHT_RATIO = 0.9;
// Mirrors ParallelStageLayoutAlgorithm::SizeCalculationForForceSplit: the real split subtracts the
// divider width from the stage width before applying the ratio, so both columns are slightly narrower
// than the naive rootWidth * ratio / (1 - ratio). Dialog constraints must use the same geometry,
// otherwise a left-column dialog is laid out with the wrong width limit.
constexpr float SPLIT_DIVIDER_WIDTH = 1.0f;
constexpr double HALF = 2.0;
constexpr double LANDSCAPE_DIALOG_WIDTH_RATIO = 0.75;
constexpr Dimension SCROLL_MIN_HEIGHT_SUITOLD = 100.0_vp;
constexpr int32_t TEXT_ALIGN_CONTENT_CENTER = 1;
constexpr int32_t TEXT_ALIGN_TITLE_CENTER = 1;
constexpr int32_t ROW_CHILD_INDEX = 0;
constexpr double ONE_PX = 1.0;
constexpr char LIST_ETS_TAG[] = "List";
constexpr char NAVDESTINATION_VIEW_ETS_TAG[] = "NavDestination";

RefPtr<DialogPattern> GetDialogPattern(const RefPtr<DialogLayoutProperty>& prop)
{
    auto host = prop->GetHost();
    CHECK_NULL_RETURN(host, nullptr);
    return host->GetPattern<DialogPattern>();
}

// Resolve the split column where the dialog should be displayed: prefer the cached decision (decided once
// per dialog lifecycle), then the last touched column (tracked on ForceSplitManager, always available),
// then the real focused page's column (needs ParallelStageManager, only present in ENABLE_SPLIT_MODE
// builds). Any other case (no dialog pattern, no touch record, no real focus) returns NONE and callers
// keep the legacy right-column placement.
ForceSplitPageColumnType ResolveSplitColumnType(
    PipelineContext* pipeline, const RefPtr<DialogPattern>& dialogPattern)
{
    CHECK_NULL_RETURN(pipeline, ForceSplitPageColumnType::NONE);
    CHECK_NULL_RETURN(dialogPattern, ForceSplitPageColumnType::NONE);
    auto cachedColumn = dialogPattern->GetCachedSplitColumnType();
    if (cachedColumn.has_value()) {
        TAG_LOGD(AceLogTag::ACE_DIALOG, "dialog split column resolved from cache: %{public}d",
            static_cast<int32_t>(cachedColumn.value()));
        return cachedColumn.value();
    }
    ForceSplitPageColumnType column = ForceSplitPageColumnType::NONE;
    const char* source = "none";
    auto forceSplitMgr = pipeline->GetForceSplitManager();
    if (forceSplitMgr) {
        column = forceSplitMgr->GetLastTouchedColumnType();
        if (column != ForceSplitPageColumnType::NONE) {
            source = "lastTouchedColumn";
        }
    }
#if defined(ENABLE_SPLIT_MODE)
    if (column == ForceSplitPageColumnType::NONE) {
        auto stageManager = AceType::DynamicCast<ParallelStageManager>(pipeline->GetStageManager());
        if (stageManager) {
            auto focusPage = stageManager->GetFocusPage();
            // Only trust a page that currently holds real focus: GetFocusPage falls back to the structural
            // top primary/home page when nothing is focused, which would flip dialogs to the left column
            // in no-interaction scenarios where the legacy behavior places them on the right.
            if (focusPage && focusPage->GetFocusHub() && focusPage->GetFocusHub()->IsCurrentFocus()) {
                column = stageManager->GetPageColumnType(focusPage);
                source = "focusedPage";
            }
        }
    }
#endif
    TAG_LOGI(AceLogTag::ACE_DIALOG, "dialog split column resolved: %{public}d, source: %{public}s",
        static_cast<int32_t>(column), source);
    dialogPattern->SetCachedSplitColumnType(column);
    return column;
}
} // namespace

void DialogLayoutAlgorithm::Measure(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto hostNode = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(hostNode);
    ACE_UINODE_TRACE(hostNode);
    auto pipeline = hostNode->GetContext();
    CHECK_NULL_VOID(pipeline);
    auto dialogProp = AceType::DynamicCast<DialogLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(dialogProp);
    auto dialogPattern = hostNode->GetPattern<DialogPattern>();
    CHECK_NULL_VOID(dialogPattern);
    dialogTheme_ = dialogPattern->GetDialogTheme();
    CHECK_NULL_VOID(dialogTheme_);
    auto navigationManager = pipeline->GetNavigationManager();
    CHECK_NULL_VOID(navigationManager);
    auto forceSplitMgr = pipeline->GetForceSplitManager();
    CHECK_NULL_VOID(forceSplitMgr);
    NG::RectF floatButtons;
    dialogPattern->GetWindowButtonRect(floatButtons);
    floatButtonsHeight_ = floatButtons.Height();
    auto parent = hostNode->GetParent();
    expandDisplay_ = dialogTheme_->GetExpandDisplay() || dialogPattern->IsShowInFreeMultiWindow();
    keyboardAvoidMode_ = dialogPattern->GetDialogProperties().keyboardAvoidMode;
    keyboardAvoidDistance_ = dialogPattern->GetDialogProperties().keyboardAvoidDistance;
    isUIExtensionSubWindow_ = dialogPattern->IsUIExtensionSubWindow();
    hostWindowRect_ = dialogPattern->GetHostWindowRect();
    parentWindowRect_ = dialogPattern->GetParentWindowRect();
    displayModeInSubWindow_ = dialogProp->GetDisplayModeInSubWindowValue(DialogDisplayModeInSubWindow::SCREEN_BASED);
    customSize_ = dialogProp->GetUseCustomStyle().value_or(false);
    gridCount_ = dialogProp->GetGridCount().value_or(-1);
    isShowInSubWindow_ = dialogProp->GetShowInSubWindowValue(false);
    isModal_ = dialogProp->GetIsModal().value_or(true);
    hasAddMaskNode_ = (dialogPattern->GetDialogProperties().maskTransitionEffect != nullptr ||
        dialogPattern->GetDialogProperties().dialogTransitionEffect != nullptr) &&
        isModal_ && !isShowInSubWindow_;
    auto enableHoverMode = dialogProp->GetEnableHoverMode().value_or(false);
    hoverModeArea_ = dialogProp->GetHoverModeArea().value_or(HoverModeAreaType::BOTTOM_SCREEN);
    auto handednessMode = dialogProp->GetAdaptToHandedness().value_or(HandednessFollowMode::NONE);
    needAdaptForceSplitMode_ = pipeline->IsDisplayInForceSplitMode() && !IsEmbeddedDialog(hostNode) &&
                                (forceSplitMgr->GetDialogSupportSplit()) &&
                                (handednessMode == HandednessFollowMode::NONE);
    forceSplitRatio_ = forceSplitMgr->GetSplitRatio();
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    auto keyboardInsert = safeAreaManager->GetKeyboardInset();
    isKeyBoardShow_ = keyboardInsert.IsValid();
    isHoverMode_ = enableHoverMode ? pipeline->IsHalfFoldHoverStatus() : false;
    isWindowBased_ = displayModeInSubWindow_ == DialogDisplayModeInSubWindow::WINDOW_BASED && isShowInSubWindow_ &&
        !customSize_ && !isUIExtensionSubWindow_ && expandDisplay_;
    AdjustHoverModeForWaterfall(hostNode);

    auto windowManager = pipeline->GetWindowManager();
    CHECK_NULL_VOID(windowManager);
    dialogPattern->UpdateFontScale();
    isSuitOldMeasure_ = dialogPattern->GetIsSuitOldMeasure();
    auto dialogContext = dialogPattern->GetContext();
    CHECK_NULL_VOID(dialogContext);
    isSuitableForElderly_ = (dialogPattern->GetIsSuitableForAging() || dialogPattern->GetCustomNode()) &&
                            windowManager->GetWindowMode() != WindowMode::WINDOW_MODE_FLOATING &&
                            GreatOrEqual(dialogContext->GetFontScale(), 1.75f);
    auto isPickerDialog = dialogPattern->GetIsPickerDialog();
    if (isPickerDialog || customSize_) {
        isSuitableForElderly_ = false;
    }
    if (isSuitableForElderly_ || GreatOrEqual(dialogContext->GetFontScale(), 1.75f)) {
        dialogPattern->UpdateDeviceOrientation(SystemProperties::GetDeviceOrientation());
    }
    UpdateSafeArea(hostNode);
    isShowInFloatingWindow_ = dialogPattern->IsShowInFloatingWindow();
    ResizeDialogSubwindow(dialogPattern->IsShowInFreeMultiWindow(), isShowInSubWindow_, isShowInFloatingWindow_);
    auto layoutConstraint = dialogProp->GetLayoutConstraint();
    if (needAdaptForceSplitMode_) {
        // Constrain the dialog to the real width of its target column (resolved once per dialog), not a
        // fixed ratio: the left column uses (1 - ratio) of the root width, the right column uses ratio,
        // both after subtracting the divider — mirroring the stage split geometry.
        // 'pipeline' is a raw PipelineContext* here, matching the raw-pointer parameter.
        auto splitColumn = ResolveSplitColumnType(pipeline, dialogPattern);
        // Floor the secondary width and derive the primary width by subtraction, exactly like
        // ParallelStageLayoutAlgorithm::SizeCalculationForForceSplit, so dialog constraints land on the
        // same pixel geometry as the real split columns.
        float splittableWidth = pipeline->GetRootWidth() - SPLIT_DIVIDER_WIDTH;
        float secondaryWidth = std::max(std::floor(splittableWidth * forceSplitRatio_), 0.0f);
        float primaryWidth = std::max(splittableWidth - secondaryWidth, 0.0f);
        float columnWidth = splitColumn == ForceSplitPageColumnType::PRIMARY ? primaryWidth : secondaryWidth;
        TAG_LOGD(AceLogTag::ACE_DIALOG,
            "dialog force split measure, splitColumn: %{public}d, columnWidth: %{public}f",
            static_cast<int32_t>(splitColumn), columnWidth);
        layoutConstraint->percentReference.SetWidth(columnWidth);
        layoutConstraint->maxSize.SetWidth(columnWidth);
    }
    const auto& parentIdealSize = layoutConstraint->parentIdealSize;
    OptionalSizeF realSize;
    // dialog size fit screen.
    realSize.UpdateIllegalSizeWithCheck(parentIdealSize);
    UpdateDialogOffsetY(hostNode, dialogPattern, dialogProp, layoutConstraint->maxSize, realSize);
    auto currentWindowOffset = pipeline->GetCurrentWindowRect().GetOffset();
    wrapperOffset_ = OffsetF(currentWindowOffset.GetX(), currentWindowOffset.GetY() + stackRootDialogOffsetY_);
    layoutWrapper->GetGeometryNode()->SetFrameSize(realSize.ConvertToSizeT());
    layoutWrapper->GetGeometryNode()->SetContentSize(realSize.ConvertToSizeT());
    // update child layout constraint
    auto childLayoutConstraint = layoutWrapper->GetLayoutProperty()->CreateChildConstraint();
    if (needAdaptForceSplitMode_) {
        // Same target-column width as above (layoutConstraint->maxSize was already narrowed to it).
        childLayoutConstraint.percentReference.SetWidth(layoutConstraint->maxSize.Width());
        childLayoutConstraint.maxSize.SetWidth(layoutConstraint->maxSize.Width());
        childLayoutConstraint.minSize.SetWidth(ONE_PX);
        childLayoutConstraint.minSize.SetHeight(ONE_PX);
    }
    const auto& children = layoutWrapper->GetAllChildrenWithBuild();
    CHECK_NULL_VOID(!children.empty());
    auto child = children.front();
    // constraint child size unless developer is using customStyle
    if (!customSize_) {
        auto maxSize = layoutConstraint->maxSize;
        if (isSuitOldMeasure_) {
            maxSize.SetWidth(pipeline->GetRootWidth());
            maxSize.SetHeight(pipeline->GetRootHeight());
        }
        UpdateChildMaxSizeHeight(maxSize);
        childLayoutConstraint.UpdateMaxSizeWithCheck(maxSize);
        ComputeInnerLayoutParam(childLayoutConstraint, dialogProp);
        UpdateChildLayoutConstraint(dialogProp, childLayoutConstraint, child);
        // remove the height of the floating button
        auto childMaxSize = childLayoutConstraint.maxSize;
        auto maxHeightWithoutFloatButton = layoutConstraint->maxSize.Height() - floatButtonsHeight_;
        childMaxSize.SetHeight(std::min(childMaxSize.Height(), maxHeightWithoutFloatButton));
        childLayoutConstraint.UpdateMaxSizeWithCheck(childMaxSize);
        childLayoutConstraint.percentReference.SetHeight(
            std::min(childLayoutConstraint.percentReference.Height(), maxHeightWithoutFloatButton));
    }

    if (NeedAdaptToAgingWidth(hostNode)) {
        float widthRatio = needAdaptForceSplitMode_ ?
            (LANDSCAPE_DIALOG_WIDTH_RATIO * layoutConstraint->maxSize.Width()) :
            (LANDSCAPE_DIALOG_WIDTH_RATIO * pipeline->GetRootWidth());
        childLayoutConstraint.maxSize.SetWidth(widthRatio);
        if (needAdaptForceSplitMode_) {
            childLayoutConstraint.percentReference.SetWidth(widthRatio);
        }
    }
    PreMeasureForFixedStyleDialog(hostNode, childLayoutConstraint, child);
    // childSize_ and childOffset_ is used in Layout.
    child->Measure(childLayoutConstraint);
    if (!layoutWrapper->GetHostNode()->GetPattern<DialogPattern>()->GetCustomNode()) {
        if (isSuitOldMeasure_) {
            dialogMaxHeight_ = childLayoutConstraint.maxSize.Height();
        }
        AnalysisHeightOfChild(layoutWrapper, dialogTheme_->GetTextAlignTitle() == TEXT_ALIGN_TITLE_CENTER);
    }
}

void DialogLayoutAlgorithm::AdjustHoverModeForWaterfall(const RefPtr<FrameNode>& frameNode)
{
    CHECK_NULL_VOID(expandDisplay_);
    ACE_UINODE_TRACE(frameNode);
    auto pattern = frameNode->GetPattern<DialogPattern>();
    CHECK_NULL_VOID(pattern);
    auto dialogProp = DynamicCast<DialogLayoutProperty>(frameNode->GetLayoutProperty());
    CHECK_NULL_VOID(dialogProp);
    auto enableHoverMode = dialogProp->GetEnableHoverMode().value_or(false);
    if (!OverlayManager::IsNeedAvoidFoldCrease(frameNode, false, expandDisplay_, dialogProp->GetEnableHoverMode())) {
        return;
    }
    TAG_LOGI(AceLogTag::ACE_DIALOG, "enableHoverMode for waterfallMode, isShowInSubWindow: %{public}d",
        isShowInSubWindow_);
    if (enableHoverMode) {
        isHoverMode_ = true;
        hoverModeArea_ = dialogProp->GetHoverModeArea().value_or(HoverModeAreaType::TOP_SCREEN);
    } else if (IsDefaultPosition(dialogProp) && !dialogProp->GetEnableHoverMode().has_value()) {
        isHoverMode_ = true;
        hoverModeArea_ = HoverModeAreaType::TOP_SCREEN;
    }
}

bool DialogLayoutAlgorithm::IsDefaultPosition(const RefPtr<DialogLayoutProperty>& dialogProp)
{
    CHECK_NULL_RETURN(dialogProp, false);
    auto alignment = dialogProp->GetDialogAlignment().value_or(DialogAlignment::DEFAULT);
    auto offset = dialogProp->GetDialogOffset().value_or(DimensionOffset());
    return alignment == DialogAlignment::DEFAULT && NearZero(offset.GetX().Value()) && NearZero(offset.GetY().Value());
}

bool DialogLayoutAlgorithm::IsHandednessActive(const RefPtr<DialogLayoutProperty>& dialogProp)
{
    CHECK_NULL_RETURN(dialogProp, false);
    if (handednessMode_ == HandednessFollowMode::NONE) {
        return false;
    }
    bool hasCustomPlacement = !IsDefaultPosition(dialogProp);
    bool hasCustomStyle = dialogProp->GetUseCustomStyle().value_or(false);
    return !hasCustomPlacement && !hasCustomStyle;
}

std::pair<bool, OffsetF> DialogLayoutAlgorithm::ComputeHandednessOffset(
    const SizeF& childSize, const SizeF& selfSize, const RefPtr<DialogLayoutProperty>& dialogProp,
    const RefPtr<DialogPattern>& dialogPattern)
{
    if (!dialogProp) {
        return std::make_pair(false, OffsetF());
    }
    auto pipeline = GetPipelineContext();
    CHECK_NULL_RETURN(pipeline, std::make_pair(false, OffsetF()));
    CHECK_NULL_RETURN(dialogTheme_, std::make_pair(false, OffsetF()));
    CHECK_NULL_RETURN(dialogPattern, std::make_pair(false, OffsetF()));

    auto mainPipeline = DialogManager::GetMainPipelineContext(dialogProp->GetHost());
    CHECK_NULL_RETURN(mainPipeline, std::make_pair(false, OffsetF()));
    const auto& handednessManager = mainPipeline->GetHandednessManager();
    WidthBreakpoint widthBp;
    if (!handednessManager || !handednessManager->IsHandednessEnabled(&widthBp)) {
        return std::make_pair(false, OffsetF());
    }
    const auto& horizontalMargin = widthBp == WidthBreakpoint::WIDTH_MD ? HANDEDNESS_HORIZONTAL_MARGIN_MD
                                                                        : HANDEDNESS_HORIZONTAL_MARGIN_LG;
    float horizontalMarginPx = static_cast<float>(pipeline->NormalizeToPx(horizontalMargin));
    // Top: 8vp clearance from the top safe-area edge.
    float topPaddingPx = static_cast<float>(pipeline->NormalizeToPx(HANDEDNESS_TOP_SAFE_PADDING));
    // Bottom: 0 if a bottom safe area exists, otherwise 16vp clearance.
    float bottomPaddingPx = GreatNotEqual(safeAreaInsets_.bottom_.Length(), 0)
        ? safeAreaInsets_.bottom_.Length()
        : static_cast<float>(pipeline->NormalizeToPx(HANDEDNESS_BOTTOM_SAFE_PADDING));

    float topBound = static_cast<float>(safeAreaInsets_.top_.end) + topPaddingPx;
    float bottomBound = static_cast<float>(selfSize.Height()) - bottomPaddingPx;
    float leftBound = horizontalMarginPx;
    float rightBound = static_cast<float>(selfSize.Width()) - horizontalMarginPx;
    bool cacheValid = dialogPattern->IsHandednessLayoutCaptured();
    // If the dialog is too large to honor the safe-area bounds, handedness degrades to default layout.
    if (GreatNotEqual(childSize.Width(), rightBound - leftBound) ||
        GreatNotEqual(childSize.Height(), bottomBound - topBound)) {
        TAG_LOGW(AceLogTag::ACE_DIALOG,
            "Handedness: degrade, reason=dialog_too_large, childSize=(%{public}f, %{public}f), "
            "bounds=(%{public}f x %{public}f)",
            childSize.Width(), childSize.Height(), rightBound - leftBound, bottomBound - topBound);
        return std::make_pair(false, OffsetF());
    }

    auto clampToBounds = [&leftBound, &rightBound, &topBound, &bottomBound](
                             float x, float y, const SizeF& size) -> OffsetF {
        float clampedX = std::max(leftBound, std::min(x, rightBound - size.Width()));
        float clampedY = std::max(topBound, std::min(y, bottomBound - size.Height()));
        return OffsetF(clampedX, clampedY);
    };

    if (handednessMode_ == HandednessFollowMode::FOLLOW_ANCHOR) {
        // On first layout, query HandednessManager for the anchor position and cache the
        // returned nodeId on the pattern. On subsequent re-layouts, reuse the cached anchor
        // so the dialog position stays stable. If the window size changed since the last
        // layout (needRefreshAnchorPos_), re-query using the saved nodeId so the dialog
        // follows the same anchor component instead of whatever lastFocusNodeId_ points to now.
        auto anchor = ResolveHandednessAnchor(dialogPattern, handednessManager);
        if (!anchor.has_value()) {
            return std::make_pair(false, OffsetF());
        }
        float anchorX = anchor->GetX();
        float anchorY = anchor->GetY();
        // When the dialog is displayed in a sub-window, the anchor position returned by
        // HandednessManager is in the main window's coordinate system. Convert it into the
        // sub-window's coordinate system.
        AdjustAnchorForSubWindow(anchorX, anchorY, dialogProp, mainPipeline);
        float targetX = anchorX - childSize.Width() / HALF;
        float targetY = anchorY - childSize.Height() / HALF;
        auto finalOffset = clampToBounds(targetX, targetY, childSize);
        TAG_LOGI(AceLogTag::ACE_DIALOG,
            "Handedness: layout, mode=FOLLOW_ANCHOR, nodeId=%{public}d, anchor=(%{public}f, %{public}f), "
            "childSize=(%{public}f, %{public}f), isShowInSubWindow=%{public}d, "
            "finalOffset=%{public}s",
            dialogPattern->GetCachedAnchorNodeId(), anchorX, anchorY, childSize.Width(), childSize.Height(),
            isShowInSubWindow_, finalOffset.ToString().c_str());
        return std::make_pair(true, finalOffset);
    }
    if (handednessMode_ == HandednessFollowMode::FOLLOW_GRIP_HAND) {
        // On first layout, query HandednessManager for the grip-hand side and cache it on the pattern.
        // On subsequent re-layouts, reuse the cached side so the dialog position stays stable.
        PopupSide side;
        if (cacheValid) {
            side = dialogPattern->GetCachedPopupSide();
        } else {
            side = handednessManager->QueryPopupSideByHoldingHand();
            TAG_LOGI(AceLogTag::ACE_DIALOG,
                "FOLLOW_GRIP_HAND query popup side: %{public}s, cacheValid: %{public}d",
                PopupSideToString(side).c_str(), cacheValid);
            ACE_ENGINE_HISTOGRAM_ENUMERATION("Handedness.Dialog.Follow", static_cast<int32_t>(side), 3);
            dialogPattern->SetCachedPopupSide(side);
        }
        float centerY = (topBound + bottomBound - childSize.Height()) / HALF;
        float centerX = (leftBound + rightBound - childSize.Width()) / HALF;
        float offsetX = centerX;
        if (side == PopupSide::LEFT) {
            offsetX = leftBound;
        } else if (side == PopupSide::RIGHT) {
            offsetX = rightBound - childSize.Width();
        }
        auto finalOffset = clampToBounds(offsetX, centerY, childSize);
        TAG_LOGI(AceLogTag::ACE_DIALOG,
            "Handedness: layout, mode=FOLLOW_GRIP_HAND, side=%{public}s, childSize=(%{public}f, %{public}f), "
            "finalOffset=%{public}s",
            PopupSideToString(side).c_str(), childSize.Width(), childSize.Height(),
            finalOffset.ToString().c_str());
        return std::make_pair(true, finalOffset);
    }
    return std::make_pair(false, OffsetF());
}

std::optional<OffsetF> DialogLayoutAlgorithm::ResolveHandednessAnchor(const RefPtr<DialogPattern>& dialogPattern,
    const RefPtr<HandednessManager>& manager)
{
    const auto queryNodeId = dialogPattern->GetCachedAnchorNodeId();
    if (dialogPattern->IsHandednessLayoutCaptured() && !dialogPattern->NeedRefreshAnchorPos()) {
        return queryNodeId == -1 ? std::nullopt : dialogPattern->GetCachedAnchorPos();
    }
    auto [nodeId, anchorOffset] = manager->QueryLayoutAnchor(queryNodeId);
    dialogPattern->SetNeedRefreshAnchorPos(false);
    if (nodeId == -1) {
        dialogPattern->MarkHandednessLayoutCaptured();
        return dialogPattern->GetCachedAnchorPos();
    }
    if (!dialogPattern->IsHandednessLayoutCaptured()) {
        ACE_ENGINE_HISTOGRAM_ENUMERATION("Handedness.Dialog.Follow", 3, 3);
    }
    dialogPattern->SetCachedAnchorNodeId(nodeId);
    dialogPattern->SetCachedAnchorPos(anchorOffset);
    return anchorOffset;
}

void DialogLayoutAlgorithm::AdjustAnchorForSubWindow(float& anchorX, float& anchorY,
    const RefPtr<DialogLayoutProperty>& dialogProp, const RefPtr<PipelineContext>& mainPipeline)
{
    if (!isShowInSubWindow_ || !mainPipeline) {
        return;
    }
    auto host = dialogProp->GetHost();
    CHECK_NULL_VOID(host);
    auto subPipeline = host->GetContext();
    CHECK_NULL_VOID(subPipeline);
    auto mainWindowOffset = mainPipeline->GetCurrentWindowRect().GetOffset();
    auto subWindowOffset = subPipeline->GetCurrentWindowRect().GetOffset();
    anchorX += (mainWindowOffset.GetX() - subWindowOffset.GetX());
    anchorY += (mainWindowOffset.GetY() - subWindowOffset.GetY());
}

void DialogLayoutAlgorithm::ResizeDialogSubwindow(
    bool expandDisplay, bool isShowInSubWindow, bool isShowInFloatingWindow)
{
    if (expandDisplay && isShowInSubWindow && isShowInFloatingWindow) {
        auto currentId = Container::CurrentId();
        auto subWindow = SubwindowManager::GetInstance()->GetSubwindowByType(currentId, SubwindowType::TYPE_DIALOG);
        CHECK_NULL_VOID(subWindow);
        subWindow->ResizeDialogSubwindow();
    }
}

void DialogLayoutAlgorithm::UpdateChildMaxSizeHeight(SizeT<float>& maxSize)
{
    if (!isHoverMode_) {
        maxSize.MinusPadding(0, 0, safeAreaInsets_.top_.Length(), 0);
        if (Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_TWELVE) && LessNotEqual(gridCount_, 0)) {
            maxSize.MinusPadding(0, 0, 0, safeAreaInsets_.bottom_.Length());
        }
        return;
    }
    alignBottomScreen_ = !isKeyBoardShow_ && hoverModeArea_ == HoverModeAreaType::BOTTOM_SCREEN;
    if (alignBottomScreen_) {
        maxSize.MinusPadding(0, 0, foldCreaseRect.Bottom(), safeAreaInsets_.bottom_.Length());
        return;
    }
    maxSize.SetHeight(foldCreaseRect.Top() - safeAreaInsets_.top_.Length());
}

void DialogLayoutAlgorithm::UpdateChildLayoutConstraint(const RefPtr<DialogLayoutProperty>& dialogProp,
    LayoutConstraintF& childLayoutConstraint, RefPtr<LayoutWrapper>& childLayoutWrapper)
{
    CHECK_NULL_VOID(childLayoutWrapper && dialogProp);
    auto childLayoutProperty = childLayoutWrapper->GetLayoutProperty();
    CHECK_NULL_VOID(childLayoutProperty);
    auto childNode = childLayoutWrapper->GetHostNode();
    CHECK_NULL_VOID(childNode);
    auto dialogWidth = dialogProp->GetWidth().value_or(Dimension(-1, DimensionUnit::VP));
    auto dialogHeight = dialogProp->GetHeight().value_or(Dimension(-1, DimensionUnit::VP));
    if (NonNegative(dialogHeight.Value())) {
        childLayoutProperty->UpdateUserDefinedIdealSize(CalcSize(std::nullopt, CalcLength(dialogHeight)));
    }
    if (NonNegative(dialogWidth.Value())) {
        childLayoutProperty->UpdateUserDefinedIdealSize(CalcSize(CalcLength(dialogWidth), std::nullopt));
    }
    childLayoutConstraint.UpdateMaxSizeWithCheck(SizeF(
        dialogWidth.ConvertToPxWithSize(childLayoutConstraint.maxSize.Width()),
        dialogHeight.ConvertToPxWithSize(childLayoutConstraint.maxSize.Height())));
}

void DialogLayoutAlgorithm::AnalysisHeightOfChild(LayoutWrapper* layoutWrapper, bool isTitleCenter)
{
    float scrollHeight = 0.0f;
    float listHeight = 0.0f;
    float restHeight = 0.0f;
    float restWidth = 0.0f;
    RefPtr<LayoutWrapper> scroll;
    RefPtr<LayoutWrapper> list;

    auto hostNode = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(hostNode);
    auto dialogPattern = hostNode->GetPattern<DialogPattern>();
    CHECK_NULL_VOID(dialogPattern);
    auto child = dialogPattern->GetContentColumn();
    CHECK_NULL_VOID(child);
    restWidth = child->GetLayoutProperty()->GetContentLayoutConstraint()->maxSize.Width();
    restHeight = child->GetLayoutProperty()->GetContentLayoutConstraint()->maxSize.Height();
    for (const auto& grandson : child->GetAllChildrenWithBuild()) {
        if (grandson->GetHostTag() == V2::SCROLL_ETS_TAG) {
            scroll = grandson;
            scrollHeight = grandson->GetGeometryNode()->GetMarginFrameSize().Height();
        } else if (grandson->GetHostTag() == LIST_ETS_TAG) {
            list = grandson;
            listHeight = grandson->GetGeometryNode()->GetMarginFrameSize().Height();
        } else {
            restHeight -= grandson->GetGeometryNode()->GetMarginFrameSize().Height();
            AnalysisLayoutOfTitleColumn(layoutWrapper, grandson, isTitleCenter);
        }
    }

    if (scroll != nullptr) {
        AnalysisLayoutOfContent(layoutWrapper, scroll);
    }

    if (scroll != nullptr && list != nullptr) {
        Distribute(scrollHeight, listHeight, restHeight);
        auto childConstraint = CreateDialogChildConstraint(layoutWrapper, scrollHeight, restWidth);
        scroll->Measure(childConstraint);
        childConstraint = CreateDialogChildConstraint(layoutWrapper, listHeight, restWidth);
        list->Measure(childConstraint);
    } else {
        if (scroll != nullptr) {
            auto childConstraint =
                CreateDialogChildConstraint(layoutWrapper, std::min(restHeight, scrollHeight), restWidth);
            UpdateIsScrollHeightNegative(layoutWrapper, std::min(restHeight, scrollHeight));
            scroll->Measure(childConstraint);
        }
        if (list != nullptr) {
            auto childConstraint =
                CreateDialogChildConstraint(layoutWrapper, std::min(restHeight, listHeight), restWidth);
            list->Measure(childConstraint);
        }
    }
    UpdateInnerScrollAndListMaxHeight(scroll, list, scrollHeight, listHeight, restHeight);
}

void DialogLayoutAlgorithm::UpdateInnerScrollAndListMaxHeight(const RefPtr<LayoutWrapper>& scroll,
    const RefPtr<LayoutWrapper>& list, float scrollHeight, float listHeight, float restHeight)
{
    // When both scroll and list exist, set their max heights independently
    if (scroll && list) {
        auto scrollLayoutProperty = scroll->GetLayoutProperty();
        CHECK_NULL_VOID(scrollLayoutProperty);
        scrollLayoutProperty->UpdateCalcMaxSize(CalcSize(std::nullopt, CalcLength(scrollHeight)));
        auto listLayoutProperty = list->GetLayoutProperty();
        CHECK_NULL_VOID(listLayoutProperty);
        listLayoutProperty->UpdateCalcMaxSize(CalcSize(std::nullopt, CalcLength(listHeight)));
        return;
    }
    // When only one of them exists, limit its max height to the remaining space
    if (scroll) {
        auto scrollLayoutProperty = scroll->GetLayoutProperty();
        CHECK_NULL_VOID(scrollLayoutProperty);
        scrollLayoutProperty->UpdateCalcMaxSize(
            CalcSize(std::nullopt, CalcLength(std::min(restHeight, scrollHeight))));
    }
    if (list) {
        auto listLayoutProperty = list->GetLayoutProperty();
        CHECK_NULL_VOID(listLayoutProperty);
        listLayoutProperty->UpdateCalcMaxSize(
            CalcSize(std::nullopt, CalcLength(std::min(restHeight, listHeight))));
    }
}

void DialogLayoutAlgorithm::AnalysisLayoutOfTitleColumn(LayoutWrapper* layoutWrapper,
    const RefPtr<LayoutWrapper>& title, bool isTitleCenter)
{
    if (!isTitleCenter) {
        return;
    }
    auto hostNode = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(hostNode);
    ACE_UINODE_TRACE(hostNode);
    auto dialogPattern = hostNode->GetPattern<DialogPattern>();
    CHECK_NULL_VOID(dialogPattern);
    auto isTitleEmpty = dialogPattern->GetTitle().empty();
    auto isSubtitleEmpty = dialogPattern->GetSubtitle().empty();
    if (isTitleEmpty && isSubtitleEmpty) {
        return;
    }
    if (!isTitleEmpty && !isSubtitleEmpty) {
        auto titleChildren = title->GetAllChildrenWithBuild();
        for (const auto& titleChild : titleChildren) {
            AnalysisLayoutOfTitle(titleChild);
        }
    } else {
        AnalysisLayoutOfTitle(title);
    }
}

void DialogLayoutAlgorithm::AnalysisLayoutOfTitle(const RefPtr<LayoutWrapper>& title)
{
    auto hostNode = title->GetHostNode();
    CHECK_NULL_VOID(hostNode);
    if (hostNode->GetTag() != V2::ROW_ETS_TAG) {
        return;
    }
    auto textNode = AceType::DynamicCast<FrameNode>(title->GetChildByIndex(ROW_CHILD_INDEX));
    CHECK_NULL_VOID(textNode);
    auto layoutAlgorithmWrapper = textNode->GetLayoutAlgorithm();
    CHECK_NULL_VOID(layoutAlgorithmWrapper);
    auto textLayoutAlgorithm = DynamicCast<TextLayoutAlgorithm>(layoutAlgorithmWrapper->GetLayoutAlgorithm());
    CHECK_NULL_VOID(textLayoutAlgorithm);
    if (!GreatNotEqual(textLayoutAlgorithm->GetLineCount(), 1)) {
        auto titleRowProps = hostNode->GetLayoutProperty<LinearLayoutProperty>();
        CHECK_NULL_VOID(titleRowProps);
        titleRowProps->UpdateMainAxisAlign(FlexAlign::CENTER);
    }
}

void DialogLayoutAlgorithm::AnalysisLayoutOfContent(LayoutWrapper* layoutWrapper, const RefPtr<LayoutWrapper>& scroll)
{
    auto hostNode = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(hostNode);
    ACE_UINODE_TRACE(hostNode);
    auto dialogPattern = hostNode->GetPattern<DialogPattern>();
    CHECK_NULL_VOID(dialogPattern);
    auto text = scroll->GetAllChildrenWithBuild().front();
    CHECK_NULL_VOID(text);
    auto textLayoutProperty = DynamicCast<TextLayoutProperty>(text->GetLayoutProperty());
    CHECK_NULL_VOID(textLayoutProperty);
    if (!Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWENTY_SIX)) {
        textLayoutProperty->UpdateWordBreak(dialogPattern->GetDialogProperties().wordBreak);
    }
    auto layoutAlgorithmWrapper = text->GetLayoutAlgorithm();
    CHECK_NULL_VOID(layoutAlgorithmWrapper);
    auto textLayoutAlgorithm = DynamicCast<TextLayoutAlgorithm>(layoutAlgorithmWrapper->GetLayoutAlgorithm());
    CHECK_NULL_VOID(textLayoutAlgorithm);
    auto pipelineContext = GetPipelineContext();
    CHECK_NULL_VOID(pipelineContext);
    CHECK_NULL_VOID(dialogTheme_);
    auto scrollPropery = scroll->GetLayoutProperty();
    CHECK_NULL_VOID(scrollPropery);
    if (dialogTheme_->GetTextAlignContent() == TEXT_ALIGN_CONTENT_CENTER) {
        if (Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_ELEVEN) &&
            GreatNotEqual(textLayoutAlgorithm->GetLineCount(), 1)) {
            scrollPropery->UpdateAlignment(Alignment::CENTER_LEFT);
        } else {
            scrollPropery->UpdateAlignment(Alignment::CENTER);
        }
    } else {
        if (dialogPattern->GetTitle().empty() && dialogPattern->GetSubtitle().empty()) {
            if (Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_ELEVEN) &&
                GreatNotEqual(textLayoutAlgorithm->GetLineCount(), 1)) {
                scrollPropery->UpdateAlignment(Alignment::CENTER_LEFT);
            } else {
                scrollPropery->UpdateAlignment(Alignment::CENTER);
            }
        } else {
            scrollPropery->UpdateAlignment(Alignment::CENTER_LEFT);
        }
    }
}

void DialogLayoutAlgorithm::Distribute(float& scrollHeight, float& listHeight, float restHeight)
{
    if (scrollHeight + listHeight > restHeight) {
        if (scrollHeight > restHeight / 2.0 && listHeight > restHeight / 2.0) {
            scrollHeight = restHeight / 2.0;
            listHeight = restHeight / 2.0;
        } else if (scrollHeight > restHeight / 2.0) {
            scrollHeight = restHeight - listHeight;
        } else {
            listHeight = restHeight - scrollHeight;
        }
    }
}

LayoutConstraintF DialogLayoutAlgorithm::CreateDialogChildConstraint(
    LayoutWrapper* layoutWrapper, float height, float width)
{
    LayoutConstraintF childConstraint;
    auto dialogLayoutProperty = layoutWrapper->GetLayoutProperty();
    CHECK_NULL_RETURN(dialogLayoutProperty, childConstraint);
    childConstraint = dialogLayoutProperty->CreateChildConstraint();
    childConstraint.minSize.SetHeight(height);
    childConstraint.maxSize.SetHeight(height);
    childConstraint.percentReference.SetHeight(height);
    childConstraint.minSize.SetWidth(width);
    childConstraint.maxSize.SetWidth(width);
    childConstraint.percentReference.SetWidth(width);
    return childConstraint;
}

bool DialogLayoutAlgorithm::ComputeInnerLayoutSizeParam(LayoutConstraintF& innerLayout,
    const RefPtr<DialogLayoutProperty>& dialogProp)
{
    // when width is valid, gridCount_ is -1
    if (GreatOrEqual(gridCount_, 0)) {
        return false;
    }
    CHECK_NULL_RETURN(Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_TWELVE), false);
    auto pipeline = GetPipelineContext();
    CHECK_NULL_RETURN(pipeline, false);
    CHECK_NULL_RETURN(dialogTheme_, false);

    auto maxSize = innerLayout.maxSize;
    auto width =
        maxSize.Width() - dialogTheme_->GetMarginLeft().ConvertToPx() - dialogTheme_->GetMarginRight().ConvertToPx();
    auto defaultMaxWidth = dialogTheme_->GetContainerMaxWidth().ConvertToPx();
    width = defaultMaxWidth < width ? defaultMaxWidth : width;
    
    if (dialogProp->GetWidth().has_value()) {
        auto dialogWidth = dialogProp->GetWidth().value_or(Dimension(-1, DimensionUnit::VP));
        auto widthVal = dialogWidth.Unit() == DimensionUnit::PERCENT ? maxSize.Width() : dialogWidth.ConvertToPx();
        if (Positive(widthVal)) {
            width = widthVal;
        }
    }

    auto defaultMinHeight = DIALOG_MIN_HEIGHT.ConvertToPx();
    auto defaultMaxHeight = IsGetExpandDisplayValidHeight(dialogProp) ? expandDisplayValidHeight_ : maxSize.Height();
    innerLayout.minSize = SizeF(width, defaultMinHeight);
    double ratioHeight = dialogTheme_->GetDialogRatioHeight();
    innerLayout.maxSize = SizeF(width, defaultMaxHeight * ratioHeight);

    if (dialogProp->GetHeight().has_value()) {
        auto dialogHeight = dialogProp->GetHeight().value_or(Dimension(-1, DimensionUnit::VP));
        // covert user input height to px
        auto realHeight = dialogHeight.Unit() == DimensionUnit::PERCENT ?
            dialogHeight.ConvertToPxWithSize(defaultMaxHeight) : dialogHeight.ConvertToPx();
        // percent and abs height default max value
        auto height = dialogHeight.Unit() == DimensionUnit::PERCENT ? defaultMaxHeight : realHeight;
        // abnormal height proc
        if (NonPositive(realHeight)) {
            height = defaultMaxHeight * ratioHeight;
        }
        innerLayout.minSize = SizeF(width, 0.0);
        innerLayout.maxSize = SizeF(width, height);
    }
    if (NeedAdaptToAgingWidth(dialogProp->GetHost())) {
        innerLayout.minSize = SizeF(width, 0.0);
        float widthRatio = needAdaptForceSplitMode_ ?
            (LANDSCAPE_DIALOG_WIDTH_RATIO * maxSize.Width()) :
            (LANDSCAPE_DIALOG_WIDTH_RATIO * pipeline->GetRootWidth());
        innerLayout.maxSize.SetWidth(widthRatio);
    }
    // update percentRef
    innerLayout.percentReference = innerLayout.maxSize;
    return true;
}

bool DialogLayoutAlgorithm::IsGetExpandDisplayValidHeight(const RefPtr<DialogLayoutProperty>& dialogProp)
{
    CHECK_NULL_RETURN(
        expandDisplay_ && isShowInSubWindow_ && dialogProp && !(isModal_ && isUIExtensionSubWindow_), false);
    auto dialog = dialogProp->GetHost();
    CHECK_NULL_RETURN(dialog, false);
    ACE_UINODE_TRACE(dialog);
    auto pipelineContext = DialogManager::GetMainPipelineContext(dialog);
    CHECK_NULL_RETURN(pipelineContext, false);
    auto expandDisplayValidHeight =
        isHoverMode_ ? pipelineContext->GetDisplayAvailableRect().Height()
                     : OverlayManager::GetDisplayAvailableRect(dialog, static_cast<int32_t>(SubwindowType::TYPE_DIALOG))
                           .Height();
    if (Positive(expandDisplayValidHeight)) {
        expandDisplayValidHeight_ = expandDisplayValidHeight;
        return true;
    }
    return false;
}

float DialogLayoutAlgorithm::GetExpandDisplayDeviceHeight() const
{
    auto deviceHeight = static_cast<float>(SystemProperties::GetDevicePhysicalHeight());
    auto pipelineContext = GetPipelineContext();
    CHECK_NULL_RETURN(pipelineContext, deviceHeight);
    auto container = Container::GetContainer(pipelineContext->GetInstanceId());
    CHECK_NULL_RETURN(container, deviceHeight);
    auto displayInfo = container->GetDisplayInfo();
    if (displayInfo && Positive(displayInfo->GetHeight())) {
        deviceHeight = static_cast<float>(displayInfo->GetHeight());
    }
    return deviceHeight;
}

void DialogLayoutAlgorithm::ComputeInnerLayoutParam(LayoutConstraintF& innerLayout,
    const RefPtr<DialogLayoutProperty>& dialogProp)
{
    CHECK_EQUAL_VOID(ComputeInnerLayoutSizeParam(innerLayout, dialogProp), true);
    auto maxSize = innerLayout.maxSize;
    // Set different layout param for different devices
    // need to use theme json to replace this function.
    // get grid size type based on the screen where the dialog locate
    auto gridSizeType = ScreenSystemManager::GetInstance().GetSize(maxSize.Width());
    RefPtr<GridColumnInfo> columnInfo;
    if (SystemProperties::GetDeviceType() == DeviceType::CAR) {
        columnInfo = GridSystemManager::GetInstance().GetInfoByType(GridColumnType::CAR_DIALOG);
    } else {
        columnInfo = GridSystemManager::GetInstance().GetInfoByType(GridColumnType::DIALOG);
    }
    columnInfo->GetParent()->BuildColumnWidth(maxSize.Width());
    auto pipelineContext = GetPipelineContext();
    CHECK_NULL_VOID(pipelineContext);
    auto width = GetMaxWidthBasedOnGridType(columnInfo, gridSizeType, SystemProperties::GetDeviceType());
    if (Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_ELEVEN)) {
        width =
            SUBWINDOW_DIALOG_DEFAULT_WIDTH.ConvertToPx() < width ? SUBWINDOW_DIALOG_DEFAULT_WIDTH.ConvertToPx() : width;
    }
    if (SystemProperties::GetDeviceType() == DeviceType::WATCH) {
        innerLayout.minSize = SizeF(width, 0.0);
        innerLayout.maxSize = SizeF(width, maxSize.Height());
    } else if (SystemProperties::GetDeviceType() == DeviceType::PHONE) {
        if (SystemProperties::GetDeviceOrientation() == DeviceOrientation::LANDSCAPE) {
            innerLayout.minSize = SizeF(width, 0.0);
            innerLayout.maxSize = SizeF(width, maxSize.Height() * DIALOG_HEIGHT_RATIO_FOR_LANDSCAPE);
        } else {
            innerLayout.minSize = SizeF(width, 0.0);
            innerLayout.maxSize = SizeF(width, maxSize.Height() * DIALOG_HEIGHT_RATIO);
        }
    } else if (SystemProperties::GetDeviceType() == DeviceType::CAR) {
        innerLayout.minSize = SizeF(width, 0.0);
        innerLayout.maxSize = SizeF(width, maxSize.Height() * DIALOG_HEIGHT_RATIO_FOR_CAR);
    } else {
        innerLayout.minSize = SizeF(width, 0.0);
        innerLayout.maxSize = SizeF(width, maxSize.Height() * DIALOG_HEIGHT_RATIO);
    }
    if (Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_ELEVEN) && expandDisplay_) {
        auto maxHeight = GetExpandDisplayDeviceHeight() *
            EXPAND_DISPLAY_WINDOW_HEIGHT_RATIO * EXPAND_DISPLAY_DIALOG_HEIGHT_RATIO;
        innerLayout.minSize = SizeF(SUBWINDOW_DIALOG_DEFAULT_WIDTH.ConvertToPx(), 0.0);
        innerLayout.maxSize = SizeF(SUBWINDOW_DIALOG_DEFAULT_WIDTH.ConvertToPx(), maxHeight);
    }
    if (NeedAdaptToAgingWidth(dialogProp->GetHost())) {
        innerLayout.minSize = SizeF(width, 0.0);
        innerLayout.maxSize.SetWidth(pipelineContext->GetRootWidth() * LANDSCAPE_DIALOG_WIDTH_RATIO);
    }
    // update percentRef
    innerLayout.percentReference = innerLayout.maxSize;
}

double DialogLayoutAlgorithm::GetMaxWidthBasedOnGridType(
    const RefPtr<GridColumnInfo>& info, GridSizeType type, DeviceType deviceType)
{
    auto parentColumns = info->GetParent()->GetColumns();
    if (gridCount_ >= 0) {
        return info->GetWidth(std::min(gridCount_, parentColumns));
    }

    return info->GetWidth(std::min(GetDeviceColumns(type, deviceType), parentColumns));
}

int32_t DialogLayoutAlgorithm::GetDeviceColumns(GridSizeType type, DeviceType deviceType)
{
    int32_t deviceColumns;
    if (deviceType == DeviceType::WATCH) {
        if (type == GridSizeType::SM) {
            deviceColumns = 3; // 3: the number of deviceColumns
        } else if (type == GridSizeType::MD) {
            deviceColumns = 4; // 4: the number of deviceColumns
        } else {
            deviceColumns = 5; // 5: the number of deviceColumns
        }
    } else if (deviceType == DeviceType::PHONE) {
        if (type == GridSizeType::SM) {
            deviceColumns = 4; // 4: the number of deviceColumns
        } else if (type == GridSizeType::MD) {
            deviceColumns = 5; // 5: the number of deviceColumns
        } else {
            deviceColumns = 6; // 6: the number of deviceColumns
        }
    } else if (deviceType == DeviceType::CAR) {
        if (type == GridSizeType::SM) {
            deviceColumns = 4; // 4: the number of deviceColumns
        } else if (type == GridSizeType::MD) {
            deviceColumns = 6; // 6: the number of deviceColumns
        } else {
            deviceColumns = 8; // 8: the number of deviceColumns
        }
    } else if (deviceType == DeviceType::TABLET && type == GridSizeType::MD &&
               Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_ELEVEN)) {
        deviceColumns = 5; // 5: the number of deviceColumns
    } else {
        if (type == GridSizeType::SM) {
            deviceColumns = 2;
        } else if (type == GridSizeType::MD) {
            deviceColumns = 3;
        } else {
            deviceColumns = 4;
        }
    }
    return deviceColumns;
}

void DialogLayoutAlgorithm::ClipCustomMaskNode(const RefPtr<FrameNode>& dialog, const RectF& rect)
{
    auto maskNode = AceType::DynamicCast<FrameNode>(dialog->GetChildByIndex(1));
    CHECK_NULL_VOID(maskNode);
    auto ctx = maskNode->GetRenderContext();
    CHECK_NULL_VOID(ctx);
    ctx->ClipWithRect(rect);
    ctx->UpdateClipEdge(true);
}

void DialogLayoutAlgorithm::ProcessMaskRect(
    std::optional<DimensionRect> maskRect, const RefPtr<FrameNode>& dialog, bool isMask)
{
    CHECK_NULL_VOID(dialog);
    ACE_UINODE_TRACE(dialog);
    auto dialogContext = dialog->GetRenderContext();
    CHECK_NULL_VOID(dialogContext);
    auto width = maskRect->GetWidth();
    auto height = maskRect->GetHeight();
    auto offset = maskRect->GetOffset();
    if (width.IsNegative()) {
        width = FULLSCREEN;
    }
    if (height.IsNegative()) {
        height = FULLSCREEN;
    }
    auto rootWidth = PipelineContext::GetCurrentRootWidth();
    auto rootHeight = PipelineContext::GetCurrentRootHeight();
    RectF rect = RectF(offset.GetX().ConvertToPxWithSize(rootWidth), offset.GetY().ConvertToPxWithSize(rootHeight),
        width.ConvertToPxWithSize(rootWidth), height.ConvertToPxWithSize(rootHeight));
    auto isMaskFullScreen =
        rect == RectF(0.0, 0.0, PipelineContext::GetCurrentRootWidth(), PipelineContext::GetCurrentRootHeight());
    auto clipMask = isModal_ && isMask && !isMaskFullScreen;
    if (!isShowInSubWindow_ && clipMask) {
        if (hasAddMaskNode_) {
            ClipCustomMaskNode(dialog, rect);
        } else {
            dialogContext->ClipWithRect(rect);
            dialogContext->UpdateClipEdge(true);
        }
    }
    auto dialogPattern = dialog->GetPattern<DialogPattern>();
    CHECK_NULL_VOID(dialogPattern);
    auto extraMaskNode = dialogPattern->GetExtraMaskNode();
    auto maskNode = extraMaskNode ? extraMaskNode : dialog;
    auto gestureHub = maskNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gestureHub);
    std::vector<DimensionRect> mouseResponseRegion;
    mouseResponseRegion.emplace_back(width, height, offset);
    gestureHub->SetMouseResponseRegion(mouseResponseRegion);
    gestureHub->SetResponseRegion(mouseResponseRegion);
}

std::optional<DimensionRect> DialogLayoutAlgorithm::GetMaskRect(const RefPtr<FrameNode>& dialog)
{
    std::optional<DimensionRect> maskRect;
    auto dialogPattern = dialog->GetPattern<DialogPattern>();
    CHECK_NULL_RETURN(dialogPattern, maskRect);
    maskRect = dialogPattern->GetDialogProperties().maskRect;
    if (!isUIExtensionSubWindow_) {
        return maskRect;
    }

    if (expandDisplay_ && hostWindowRect_.GetSize().IsPositive()) {
        auto offset = DimensionOffset(Dimension(hostWindowRect_.GetX()), Dimension(hostWindowRect_.GetY()));
        maskRect = DimensionRect(Dimension(hostWindowRect_.Width()), Dimension(hostWindowRect_.Height()), offset);
    } else {
        maskRect = DimensionRect(CalcDimension(1, DimensionUnit::PERCENT), CalcDimension(1, DimensionUnit::PERCENT),
            DimensionOffset(CalcDimension(0, DimensionUnit::VP), CalcDimension(0, DimensionUnit::VP)));
    }
    return maskRect;
}

void DialogLayoutAlgorithm::UpdateCustomMaskNodeLayout(const RefPtr<FrameNode>& dialog)
{
    auto maskNodePtr = dialog->GetChildByIndex(1);
    CHECK_NULL_VOID(maskNodePtr);
    auto maskNode = AceType::DynamicCast<FrameNode>(maskNodePtr);
    CHECK_NULL_VOID(maskNode);
    auto maskNodeLayoutProp = maskNode->GetLayoutProperty();
    CHECK_NULL_VOID(maskNodeLayoutProp);
    auto maskGeometryNode = maskNode->GetGeometryNode();
    CHECK_NULL_VOID(maskGeometryNode);
    maskNodeLayoutProp->UpdateUserDefinedIdealSize(
        CalcSize(CalcLength(1.0, DimensionUnit::PERCENT), CalcLength(1.0, DimensionUnit::PERCENT)));
    maskGeometryNode->SetFrameOffset(OffsetF(0, 0));
    maskNode->Measure(dialog->GetLayoutConstraint());
    maskNode->Layout();
}

void DialogLayoutAlgorithm::Layout(LayoutWrapper* layoutWrapper)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto frameNode = layoutWrapper->GetHostNode();
    CHECK_NULL_VOID(frameNode);
    auto dialogProp = DynamicCast<DialogLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(dialogProp);
    auto pipelineContext = GetPipelineContext();
    CHECK_NULL_VOID(pipelineContext);
    auto dialogPattern = frameNode->GetPattern<DialogPattern>();
    CHECK_NULL_VOID(dialogPattern);
    dialogTheme_ = dialogPattern->GetDialogTheme();
    CHECK_NULL_VOID(dialogTheme_);
    ParseSubwindowId(dialogProp);
    auto selfSize = layoutWrapper->GetGeometryNode()->GetFrameSize();
    const auto& children = layoutWrapper->GetAllChildrenWithBuild();
    if (children.empty()) {
        return;
    }

    if (isModal_ && dialogPattern->GetDialogProperties().maskRect.has_value()) {
        std::optional<DimensionRect> maskRect = GetMaskRect(frameNode);
        ProcessMaskRect(maskRect, frameNode, true);
    }
    if (hasAddMaskNode_) {
        UpdateCustomMaskNodeLayout(frameNode);
    }
    auto child = children.front();
    auto childSize = child->GetGeometryNode()->GetMarginFrameSize();
    dialogChildSize_ = childSize;
    // is PcDevice MultipleDialog Offset to the bottom right
    if (dialogTheme_->GetMultipleDialogDisplay() != "stack" && !dialogProp->GetIsModal().value_or(true) &&
        dialogProp->GetShowInSubWindowValue(false)) {
        auto pipeline = frameNode->GetContextRefPtr();
        auto currentId = pipeline ? pipeline->GetInstanceId() : Container::CurrentIdSafely();
        auto subWindow = SubwindowManager::GetInstance()->GetSubwindowByType(currentId, SubwindowType::TYPE_DIALOG);
        CHECK_NULL_VOID(subWindow);
        auto subOverlayManager = subWindow->GetOverlayManager();
        CHECK_NULL_VOID(subOverlayManager);
        MultipleDialog(dialogProp, childSize, selfSize, subOverlayManager, dialogPattern);
    }
    dialogOffset_ = dialogProp->GetDialogOffset().value_or(DimensionOffset());
    alignment_ = dialogProp->GetDialogAlignment().value_or(DialogAlignment::DEFAULT);
    handednessMode_ = dialogProp->GetAdaptToHandedness().value_or(HandednessFollowMode::NONE);
    {
        auto debugMode = NG::GetHandednessDebugMode();
        if (debugMode == static_cast<int32_t>(HandednessFollowMode::FOLLOW_ANCHOR) ||
            debugMode == static_cast<int32_t>(HandednessFollowMode::FOLLOW_GRIP_HAND)) {
            TAG_LOGI(AceLogTag::ACE_DIALOG,
                "Handedness: debug_override, appMode=%{public}d -> debugMode=%{public}d",
                static_cast<int32_t>(handednessMode_), debugMode);
            handednessMode_ = static_cast<HandednessFollowMode>(debugMode);
        }
    }
    if (!handednessStateLogged_) {
        handednessStateLogged_ = true;
        bool active = true;
        const char* reason = "none";
        if (handednessMode_ == HandednessFollowMode::NONE) {
            active = false;
            reason = "mode_none";
        } else if (!IsDefaultPosition(dialogProp)) {
            active = false;
            reason = "custom_placement";
        } else if (dialogProp->GetUseCustomStyle().value_or(false)) {
            active = false;
            reason = "custom_style";
        }
        TAG_LOGI(AceLogTag::ACE_DIALOG,
            "Handedness: mode, adapt=%{public}d, active=%{public}d, reason=%{public}s",
            static_cast<int32_t>(handednessMode_), active ? 1 : 0, reason);
    }
    topLeftPoint_ = ComputeChildPosition(childSize, dialogProp, selfSize, dialogPattern);
    auto isNonUIExtensionSubwindow = isShowInSubWindow_ && !isUIExtensionSubWindow_;
    if ((!isModal_ || isNonUIExtensionSubwindow) && !dialogProp->GetIsSceneBoardDialog().value_or(false)) {
        ProcessMaskRect(
            DimensionRect(Dimension(childSize.Width()), Dimension(childSize.Height()), DimensionOffset(topLeftPoint_)),
            frameNode);
    }
    child->GetGeometryNode()->SetMarginFrameOffset(topLeftPoint_);
    AdjustHeightForKeyboard(layoutWrapper, child);
    child->Layout();
    SetSubWindowHotarea(dialogProp, childSize, selfSize, frameNode->GetId());
}

void DialogLayoutAlgorithm::AvoidScreen(
    OffsetF& topLeftPoint, const RefPtr<DialogLayoutProperty>& dialogProp, SizeF childSize)
{
    CHECK_NULL_VOID(dialogProp);
    auto dialogNode = dialogProp->GetHost();
    CHECK_NULL_VOID(dialogNode);
    ACE_UINODE_TRACE(dialogNode);
    auto pipelineContext = dialogNode->GetContextRefPtr();
    CHECK_NULL_VOID(pipelineContext);
    auto containerId = pipelineContext->GetInstanceId();
    auto container = AceEngine::Get().GetContainer(containerId);
    Rect availableRect;
    // In superFoldDisplayDevice, the rect is the full screen's available rect when the displayId is 0.
    if (SystemProperties::IsSuperFoldDisplayDevice() && container->GetDisplayId() == 0 &&
        (!isShowInSubWindow_ || (isUIExtensionSubWindow_ && isModal_))) {
        availableRect = container->GetFoldExpandAvailableRect();
    } else {
        availableRect = OverlayManager::GetDisplayAvailableRect(dialogNode,
            static_cast<int32_t>(SubwindowType::TYPE_DIALOG));
    }
    auto overScreen = LessNotEqual(availableRect.Width(), childSize.Width()) ||
                      LessNotEqual(availableRect.Height(), childSize.Height());
    // The following situations trigger avoidance:
    // 1.PC or freemultiwindowMode, customstyle is false.
    // 2.hopper UEC subwindow non-modal dialog.
    auto needAvoidScreen =
        ((DialogManager::GetInstance().IsPcOrFreeMultiWindow(dialogNode) && !customSize_) ||
            (SystemProperties::IsSuperFoldDisplayDevice() && !isModal_ && isUIExtensionSubWindow_)) &&
        !overScreen;
    if (!needAvoidScreen) {
        return;
    }
    auto realTopLeftPoint = topLeftPoint + wrapperOffset_;
    auto left = std::clamp(realTopLeftPoint.GetX(), static_cast<float>(availableRect.Left()),
        static_cast<float>(availableRect.Right() - childSize.Width()));
    auto top = std::clamp(realTopLeftPoint.GetY(), static_cast<float>(availableRect.Top()),
        static_cast<float>(availableRect.Bottom() - childSize.Height()));
    left = std::clamp(static_cast<float>(left - wrapperOffset_.GetX()), 0.0f,
        static_cast<float>(wrapperSize_.Width() - childSize.Width()));
    top = std::clamp(static_cast<float>(top - wrapperOffset_.GetY()), floatButtonsHeight_,
        static_cast<float>(wrapperSize_.Height() - childSize.Height()));
    topLeftPoint.SetX(left);
    topLeftPoint.SetY(top);
    TAG_LOGI(AceLogTag::ACE_DIALOG, "dialog avoid screen, wrapperOffset_: %{public}s, realTopLeftPoint: %{public}s, "
        "topLeftPoint: %{public}s, stackRootDialogOffsetY_: %{public}f", wrapperOffset_.ToString().c_str(),
        realTopLeftPoint.ToString().c_str(), topLeftPoint.ToString().c_str(), stackRootDialogOffsetY_);
}

void DialogLayoutAlgorithm::ParseSubwindowId(const RefPtr<DialogLayoutProperty>& dialogProp)
{
    CHECK_NULL_VOID(dialogProp);
    if (!dialogProp->GetShowInSubWindowValue(false)) {
        return;
    }

    subWindowId_ = Container::CurrentId();
    auto dialogNode = dialogProp->GetHost();
    CHECK_NULL_VOID(dialogNode);
    ACE_UINODE_TRACE(dialogNode);
    auto pipeline = dialogNode->GetContextRefPtr();
    CHECK_NULL_VOID(pipeline);
    subWindowId_ = pipeline->GetInstanceId();
}

void DialogLayoutAlgorithm::AdjustHeightForKeyboard(LayoutWrapper* layoutWrapper, const RefPtr<LayoutWrapper>& child)
{
    if (Container::LessThanAPITargetVersion(PlatformVersion::VERSION_TWELVE) || !child || !resizeFlag_ ||
        keyboardAvoidMode_ == KeyboardAvoidMode::NONE) {
        return;
    }
    auto hostNode = layoutWrapper->GetHostNode();
    ACE_UINODE_TRACE(hostNode);
    auto childLayoutProperty = child->GetLayoutProperty();
    auto dialogProp = DynamicCast<DialogLayoutProperty>(layoutWrapper->GetLayoutProperty());
    CHECK_NULL_VOID(childLayoutProperty);
    CHECK_NULL_VOID(dialogProp);
    auto childConstraint =
        CreateDialogChildConstraint(layoutWrapper, dialogChildSize_.Height(), dialogChildSize_.Width());
    auto dialogHeight = Dimension(dialogChildSize_.Height(), DimensionUnit::PX);
    auto dialogWidth = Dimension(dialogChildSize_.Width(), DimensionUnit::PX);
    if (!customSize_ && dialogProp->GetWidth().has_value()) {
        childLayoutProperty->UpdateUserDefinedIdealSize(CalcSize(CalcLength(dialogWidth), std::nullopt));
    }
    if (!customSize_ && dialogProp->GetHeight().has_value()) {
        childLayoutProperty->UpdateUserDefinedIdealSize(CalcSize(std::nullopt, CalcLength(dialogHeight)));
    }
    child->Measure(childConstraint);
    child->GetGeometryNode()->SetFrameSize(dialogChildSize_);
    auto renderContext = child->GetHostNode()->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    renderContext->SetClipToFrame(true);
    auto dialogPattern = hostNode->GetPattern<DialogPattern>();
    if (!(dialogPattern && dialogPattern->GetDialogProperties().colorFilterEffect.size() ==
        Ace::ImageColorFilter::COLOR_FILTER_MATRIX_SIZE)) {
        renderContext->UpdateClipEdge(true);
    }
}

void DialogLayoutAlgorithm::SetSubWindowHotarea(
    const RefPtr<DialogLayoutProperty>& dialogProp, SizeF childSize, SizeF selfSize, int32_t frameNodeId)
{
    if (!dialogProp->GetShowInSubWindowValue(false)) {
        return;
    }

    std::vector<Rect> rects;
    Rect rect;
    if (!dialogProp->GetIsSceneBoardDialog().value_or(false)) {
        rect = Rect(topLeftPoint_.GetX(), topLeftPoint_.GetY(), childSize.Width(), childSize.Height());
    } else {
        rect = Rect(0.0f, 0.0f, selfSize.Width(), selfSize.Height());
    }
    if (isUIExtensionSubWindow_ && isModal_) {
        rect = Rect(0.0f, 0.0f, selfSize.Width(), selfSize.Height());
    }
    rects.emplace_back(rect);
    SubwindowManager::GetInstance()->SetHotAreas(rects, SubwindowType::TYPE_DIALOG, frameNodeId, subWindowId_);
}

bool DialogLayoutAlgorithm::IsDialogTouchingBoundary(OffsetF topLeftPoint, SizeF childSize, SizeF selfSize)
{
    auto pipelineContext = GetPipelineContext();
    CHECK_NULL_RETURN(pipelineContext, false);
    auto safeAreaInsets = pipelineContext->GetSafeArea();
    float bottomSecurity = static_cast<float>(PORTRAIT_BOTTOM_SECURITY.ConvertToPx());
    auto height = safeAreaInsets.bottom_.start == 0 ? selfSize.Height() - bottomSecurity : safeAreaInsets.bottom_.start;
    auto width = selfSize.Width();
    if (topLeftPoint.GetY() + childSize.Height() >= height) {
        touchingBoundaryFlag_ = TouchingBoundaryType::TouchBottomBoundary;
    } else if (topLeftPoint.GetX() + childSize.Width() >= width) {
        touchingBoundaryFlag_ = TouchingBoundaryType::TouchRightBoundary;
    } else {
        touchingBoundaryFlag_ = TouchingBoundaryType::NotTouchBoundary;
        return false;
    }
    return true;
}

void DialogLayoutAlgorithm::MultipleDialog(const RefPtr<DialogLayoutProperty>& dialogProp, const SizeF& childSize,
    const SizeF& selfSize, const RefPtr<OverlayManager> subOverlayManager,
    const RefPtr<DialogPattern>& dialogPattern)
{
    std::map<int32_t, RefPtr<FrameNode>> DialogMap(
        subOverlayManager->GetDialogMap().begin(), subOverlayManager->GetDialogMap().end());
    int dialogMapSize = static_cast<int>(DialogMap.size());
    if (dialogMapSize > 1) {
        auto it = DialogMap.begin();
        for (int i = 1; i < dialogMapSize - 1; i++) {
            it++;
        }
        auto predialogProp = DynamicCast<DialogLayoutProperty>(it->second->GetLayoutProperty());
        auto firstdialogProp = DynamicCast<DialogLayoutProperty>(DialogMap.begin()->second->GetLayoutProperty());
        dialogProp->UpdateDialogOffset(predialogProp->GetDialogOffset().value_or(DimensionOffset()) +
                                       DimensionOffset(MULTIPLE_DIALOG_OFFSET_X, MULTIPLE_DIALOG_OFFSET_Y));
        dialogOffset_ = dialogProp->GetDialogOffset().value_or(DimensionOffset());
        alignment_ = dialogProp->GetDialogAlignment().value_or(DialogAlignment::DEFAULT);
        handednessMode_ = dialogProp->GetAdaptToHandedness().value_or(HandednessFollowMode::NONE);
        {
            auto debugMode = NG::GetHandednessDebugMode();
            if (debugMode == static_cast<int32_t>(HandednessFollowMode::FOLLOW_ANCHOR) ||
                debugMode == static_cast<int32_t>(HandednessFollowMode::FOLLOW_GRIP_HAND)) {
                handednessMode_ = static_cast<HandednessFollowMode>(debugMode);
            }
        }
        topLeftPoint_ = ComputeChildPosition(childSize, dialogProp, selfSize, dialogPattern);
        if (IsDialogTouchingBoundary(topLeftPoint_, childSize, selfSize)) {
            if (touchingBoundaryFlag_ == TouchingBoundaryType::TouchBottomBoundary) {
                dialogProp->UpdateDialogOffset(
                    DimensionOffset(predialogProp->GetDialogOffset().value_or(DimensionOffset()).GetX(),
                        firstdialogProp->GetDialogOffset().value_or(DimensionOffset()).GetY()));
            } else if (touchingBoundaryFlag_ == TouchingBoundaryType::TouchRightBoundary) {
                dialogProp->UpdateDialogOffset(firstdialogProp->GetDialogOffset().value_or(DimensionOffset()));
            }
        }
    }
}

void DialogLayoutAlgorithm::NarrowConstraintToSplitColumn(const RefPtr<PipelineContext>& pipelineContext,
    const RefPtr<DialogLayoutProperty>& prop, std::optional<LayoutConstraintF>& layoutConstraint)
{
    if (!needAdaptForceSplitMode_) {
        return;
    }
    // Idempotent absolute set (Measure already narrowed the same property constraint): keep the width
    // at the real target-column width instead of multiplying by the ratio again.
    auto splitColumn = ResolveSplitColumnType(RawPtr(pipelineContext), GetDialogPattern(prop));
    float splittableWidth = pipelineContext->GetRootWidth() - SPLIT_DIVIDER_WIDTH;
    float secondaryWidth = std::max(std::floor(splittableWidth * forceSplitRatio_), 0.0f);
    float primaryWidth = std::max(splittableWidth - secondaryWidth, 0.0f);
    float columnWidth = splitColumn == ForceSplitPageColumnType::PRIMARY ? primaryWidth : secondaryWidth;
    layoutConstraint->percentReference.SetWidth(columnWidth);
    layoutConstraint->maxSize.SetWidth(columnWidth);
}

void DialogLayoutAlgorithm::ComputeTopLeftPoint(OffsetF& topLeftPoint, const SizeF& childSize, SizeF maxSize,
    const RefPtr<DialogLayoutProperty>& prop, const RefPtr<DialogPattern>& dialogPattern)
{
    bool handednessApplied = false;
    if (IsHandednessActive(prop)) {
        auto handednessOffset = ComputeHandednessOffset(childSize, maxSize, prop, dialogPattern);
        if (handednessOffset.first) {
            topLeftPoint = handednessOffset.second;
            handednessApplied = true;
            if (dialogPattern && !dialogPattern->IsHandednessLayoutCaptured()) {
                dialogPattern->MarkHandednessLayoutCaptured();
            }
        }
    }
    if (!handednessApplied && !SetAlignmentSwitch(maxSize, childSize, topLeftPoint)) {
        topLeftPoint = OffsetF(maxSize.Width() - childSize.Width(),
            maxSize.Height() - childSize.Height()) / HALF;
    }
}

void DialogLayoutAlgorithm::ShiftTopLeftToSplitColumn(OffsetF& topLeftPoint,
    const RefPtr<PipelineContext>& pipelineContext, const RefPtr<DialogLayoutProperty>& prop)
{
    if (!needAdaptForceSplitMode_) {
        return;
    }
    // Shift to the target column using the real split geometry: the secondary column starts right
    // after primaryWidth + divider, matching ParallelStageLayoutAlgorithm's layout offsets.
    auto splitColumn = ResolveSplitColumnType(RawPtr(pipelineContext), GetDialogPattern(prop));
    float splittableWidth = pipelineContext->GetRootWidth() - SPLIT_DIVIDER_WIDTH;
    float secondaryWidth = std::max(std::floor(splittableWidth * forceSplitRatio_), 0.0f);
    float primaryWidth = std::max(splittableWidth - secondaryWidth, 0.0f);
    if (splitColumn == ForceSplitPageColumnType::PRIMARY) {
        TAG_LOGI(AceLogTag::ACE_DIALOG,
            "dialog adapt force split: splitColumn: %{public}d, placeOnPrimary, dialogId: %{public}d",
            static_cast<int32_t>(splitColumn), prop->GetHost() ? prop->GetHost()->GetId() : -1);
        return;
    }
    float secondaryStartX = primaryWidth + SPLIT_DIVIDER_WIDTH;
    topLeftPoint.SetX(topLeftPoint.GetX() + secondaryStartX);
    TAG_LOGI(AceLogTag::ACE_DIALOG,
        "dialog adapt force split: splitColumn: %{public}d, forceSplitRatio: %{public}f, "
        "secondaryStartX: %{public}f, dialogId: %{public}d",
        static_cast<int32_t>(splitColumn), forceSplitRatio_, secondaryStartX,
        prop->GetHost() ? prop->GetHost()->GetId() : -1);
}

OffsetF DialogLayoutAlgorithm::ComputeChildPosition(
    const SizeF& childSize, const RefPtr<DialogLayoutProperty>& prop, const SizeF& selfSize,
    const RefPtr<DialogPattern>& dialogPattern)
{
    auto pipelineContext = GetPipelineContext();
    CHECK_NULL_RETURN(pipelineContext, OffsetF());
    CHECK_NULL_RETURN(dialogTheme_, OffsetF());
    auto layoutConstraint = prop->GetLayoutConstraint();
    NarrowConstraintToSplitColumn(pipelineContext, prop, layoutConstraint);
    auto dialogOffsetX = ConvertToPx(CalcLength(dialogOffset_.GetX()),
        layoutConstraint->scaleProperty, selfSize.Width());
    auto dialogOffsetY = ConvertToPx(CalcLength(dialogOffset_.GetY()),
        layoutConstraint->scaleProperty, selfSize.Height());
    OffsetF dialogOffset(dialogOffsetX.value_or(0.0), dialogOffsetY.value_or(0.0));
    bool isHostWindowAlign = isUIExtensionSubWindow_ && expandDisplay_ && hostWindowRect_.GetSize().IsPositive();
    auto maxSize = isHostWindowAlign ? hostWindowRect_.GetSize() : layoutConstraint->maxSize;
    maxSize = isWindowBased_ ? parentWindowRect_.GetSize() : maxSize;
    wrapperSize_ = layoutConstraint->maxSize;
    OffsetF topLeftPoint;
    ComputeTopLeftPoint(topLeftPoint, childSize, maxSize, prop, dialogPattern);
    if (isHostWindowAlign && !isModal_) {
        topLeftPoint += hostWindowRect_.GetOffset();
    }
    ShiftTopLeftToSplitColumn(topLeftPoint, pipelineContext, prop);
    bool needAvoidKeyboard = keyboardAvoidMode_ != KeyboardAvoidMode::NONE;
    const auto& expandSafeAreaOpts = prop->GetSafeAreaExpandOpts();
    if (expandSafeAreaOpts && (expandSafeAreaOpts->type & SAFE_AREA_TYPE_KEYBOARD)) {
        needAvoidKeyboard = false;
    }
    auto childOffset = AdjustChildPosition(topLeftPoint, dialogOffset, childSize, needAvoidKeyboard);
    AvoidScreen(childOffset, prop, dialogChildSize_);
    AvoidTitlebarInSubwindow(childOffset, prop);
    return childOffset;
}

void DialogLayoutAlgorithm::AvoidTitlebarInSubwindow(
    OffsetF& topLeftPoint, const RefPtr<DialogLayoutProperty>& dialogProp)
{
    CHECK_NULL_VOID(isWindowBased_);
    auto host = dialogProp->GetHost();
    CHECK_NULL_VOID(host);
    auto pipelineContext = host->GetContext();
    CHECK_NULL_VOID(pipelineContext);
    auto currentWindowOffset = pipelineContext->GetCurrentWindowRect().GetOffset();
    topLeftPoint += (parentWindowRect_.GetOffset() - OffsetF(currentWindowOffset.GetX(), currentWindowOffset.GetY()));
    auto mainPipeline = DialogManager::GetMainPipelineContext(host);
    CHECK_NULL_VOID(mainPipeline);
    auto distanceFromTitle = parentWindowRect_.GetOffset().GetY() + floatButtonsHeight_ +
                             mainPipeline->GetContainerModalTitleHeight() - topLeftPoint.GetY() -
                             currentWindowOffset.GetY();
    if (Positive(distanceFromTitle)) {
        topLeftPoint.AddY(distanceFromTitle);
    }
}

bool DialogLayoutAlgorithm::IsAlignmentByWholeScreen()
{
    if (Container::LessThanAPIVersion(PlatformVersion::VERSION_TWELVE)) {
        return false;
    }

    switch (alignment_) {
        case DialogAlignment::TOP:
        case DialogAlignment::TOP_START:
        case DialogAlignment::TOP_END:
        case DialogAlignment::BOTTOM:
        case DialogAlignment::BOTTOM_START:
        case DialogAlignment::BOTTOM_END:
            return false;
        case DialogAlignment::CENTER:
        case DialogAlignment::CENTER_START:
        case DialogAlignment::CENTER_END:
        default:
            return true;
    }
}

void DialogLayoutAlgorithm::CaculateMaxSize(SizeF& maxSize)
{
    auto halfScreenHeight = maxSize.Height() / HALF;
    if (!customSize_ && isHoverMode_) {
        maxSize.SetHeight(halfScreenHeight);
    }
    if (!customSize_ && !IsAlignmentByWholeScreen()) {
        if (isHoverMode_ && hoverModeArea_ == HoverModeAreaType::TOP_SCREEN) {
            maxSize.SetHeight(foldCreaseRect.Top());
            return;
        }
        maxSize.MinusHeight(safeAreaBottomLength_);
    }
}

bool DialogLayoutAlgorithm::SetAlignmentSwitch(SizeF& maxSize, const SizeF& childSize, OffsetF& topLeftPoint)
{
    auto halfScreenHeight = maxSize.Height() / HALF;
    CaculateMaxSize(maxSize);
    // In landscape mode the cutout / gesture insets appear on the left/right
    // sides. Previously the horizontal alignment used maxSize.Width() directly,
    // so a TOP/CENTER/BOTTOM dialog could overlap the side cutouts. Shrinking
    // the layout span by the left/right safe-area insets and then shifting the
    // result by safeAreaLeft keeps the dialog inside the safe region.
    // Exception: customstyle (customSize_) dialogs do not avoid the left/right
    // safe area — their size and position are fully developer-defined, so the
    // insets must neither shrink the horizontal span nor shift the origin.
    float safeAreaLeft = customSize_ ? 0.0f : static_cast<float>(safeAreaInsets_.left_.Length());
    float safeAreaRight = customSize_ ? 0.0f : static_cast<float>(safeAreaInsets_.right_.Length());
    float rootWidth = 0.0f;
    auto pipelineContext = GetPipelineContext();
    if (pipelineContext) {
        rootWidth = pipelineContext->GetRootWidth();
    }
    // When maxSize.Width() equals the root width the right inset has not yet
    // been excluded upstream, so it must be subtracted here. If the layout is
    // already narrower than the root (e.g. sub-window), the right inset was
    // already consumed and must not be subtracted twice.
    bool rightInsetNotPreExcluded = GreatNotEqual(rootWidth, 0.0f) && NearEqual(maxSize.Width(), rootWidth, 0.5f);
    float shrunkWidth = std::max(0.0f, maxSize.Width() - safeAreaLeft);
    if (rightInsetNotPreExcluded) {
        shrunkWidth = std::max(0.0f, shrunkWidth - safeAreaRight);
    }
    TAG_LOGD(AceLogTag::ACE_DIALOG,
        "SetAlignmentSwitch safeArea left: %{public}f, right: %{public}f, "
        "shrunkWidth: %{public}f, rightInsetNotPreExcluded: %{public}d, customStyle: %{public}d",
        safeAreaLeft, safeAreaRight, shrunkWidth, rightInsetNotPreExcluded, customSize_);
    if (alignment_ != DialogAlignment::DEFAULT || Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_TWELVE)) {
        switch (alignment_) {
            case DialogAlignment::TOP:
                topLeftPoint = OffsetF((shrunkWidth - childSize.Width()) / HALF, 0.0);
                break;
            case DialogAlignment::CENTER:
                topLeftPoint =
                    OffsetF(shrunkWidth - childSize.Width(), maxSize.Height() - childSize.Height()) / HALF;
                break;
            case DialogAlignment::BOTTOM:
                topLeftPoint =
                    OffsetF((shrunkWidth - childSize.Width()) / HALF, maxSize.Height() - childSize.Height());
                break;
            case DialogAlignment::TOP_START:
                topLeftPoint = OffsetF(0.0, 0.0);
                break;
            case DialogAlignment::TOP_END:
                topLeftPoint = OffsetF(shrunkWidth - childSize.Width(), 0.0);
                break;
            case DialogAlignment::CENTER_START:
                topLeftPoint = OffsetF(0.0, maxSize.Height() - childSize.Height()) / HALF;
                break;
            case DialogAlignment::CENTER_END:
                topLeftPoint =
                    OffsetF(shrunkWidth - childSize.Width(), (maxSize.Height() - childSize.Height()) / HALF);
                break;
            case DialogAlignment::BOTTOM_START:
                topLeftPoint = OffsetF(0.0, maxSize.Height() - childSize.Height());
                break;
            case DialogAlignment::BOTTOM_END:
                topLeftPoint = OffsetF(shrunkWidth - childSize.Width(), maxSize.Height() - childSize.Height());
                break;
            default:
                topLeftPoint =
                    OffsetF(shrunkWidth - childSize.Width(), maxSize.Height() - childSize.Height()) / HALF;
                break;
        }
        // Shift the horizontally-computed X into the safe region (the
        // shrunkWidth calculation above only shrinks the span; the origin still
        // starts at 0, so safeAreaLeft must be added back to avoid the cutout).
        topLeftPoint.SetX(topLeftPoint.GetX() + safeAreaLeft);
        if (alignBottomScreen_) {
            topLeftPoint.SetY(topLeftPoint.GetY() + halfScreenHeight);
        }
        return true;
    }

    return SetAlignmentSwitchLessThanAPITwelve(maxSize, childSize, topLeftPoint);
}

bool DialogLayoutAlgorithm::SetAlignmentSwitchLessThanAPITwelve(const SizeF& maxSize, const SizeF& childSize,
    OffsetF& topLeftPoint)
{
    auto container = Container::Current();
    CHECK_NULL_RETURN(container, false);
    auto displayInfo = container->GetDisplayInfo();
    CHECK_NULL_RETURN(displayInfo, false);
    auto foldStatus = displayInfo->GetFoldStatus();
    if (Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_ELEVEN) && displayInfo->GetIsFoldable() &&
        (foldStatus == FoldStatus::EXPAND || foldStatus == FoldStatus::HALF_FOLD)) {
        topLeftPoint = OffsetF(maxSize.Width() - childSize.Width(), maxSize.Height() - childSize.Height()) / HALF;
        return true;
    }

    bool version10OrLarger = Container::GreatOrEqualAPIVersion(PlatformVersion::VERSION_TEN);
    if (version10OrLarger && SystemProperties::GetDeviceType() == DeviceType::PHONE) {
        if (SystemProperties::GetDeviceOrientation() == DeviceOrientation::LANDSCAPE) {
            topLeftPoint = OffsetF(maxSize.Width() - childSize.Width(), maxSize.Height() - childSize.Height()) / HALF;
            return true;
        }
        if (SystemProperties::GetDeviceOrientation() == DeviceOrientation::PORTRAIT) {
            topLeftPoint = OffsetF((maxSize.Width() - childSize.Width()) / HALF,
                std::max(maxSize.Height() - childSize.Height() - GetPaddingBottom(), 0.0));
            return true;
        }
    }
    return false;
}

void DialogLayoutAlgorithm::UpdateTouchRegion()
{
    //update touch region is not completed.
}

double DialogLayoutAlgorithm::GetPaddingBottom() const
{
    auto pipelineContext = GetPipelineContext();
    CHECK_NULL_RETURN(pipelineContext, 0);
    CHECK_NULL_RETURN(dialogTheme_, 0);
    auto bottom = dialogTheme_->GetDefaultDialogMarginBottom();
    if (keyboardAvoidDistance_.has_value()) {
        return pipelineContext->NormalizeToPx(keyboardAvoidDistance_.value());
    } else {
        return pipelineContext->NormalizeToPx(bottom);
    }
}

OffsetF DialogLayoutAlgorithm::AdjustChildPosition(
    OffsetF& topLeftPoint, const OffsetF& dialogOffset, const SizeF& childSize, bool needAvoidKeyboard)
{
    auto pipelineContext = GetPipelineContext();
    CHECK_NULL_RETURN(pipelineContext, topLeftPoint + dialogOffset);
    if (!customSize_ && LessNotEqual(topLeftPoint.GetY() + embeddedDialogOffsetY_, safeAreaInsets_.top_.end)) {
        topLeftPoint.SetY(safeAreaInsets_.top_.end);
    }
    if (alignBottomScreen_) {
        bool alignTop = alignment_ == DialogAlignment::TOP || alignment_ == DialogAlignment::TOP_START ||
            alignment_ == DialogAlignment::TOP_END;
        if (topLeftPoint.GetY() < foldCreaseRect.Bottom() || alignTop) {
            topLeftPoint.SetY(foldCreaseRect.Bottom());
        }
    }
    auto childOffset = topLeftPoint + dialogOffset;
    auto manager = pipelineContext->GetSafeAreaManager();
    auto keyboardInsert = manager->GetKeyboardInset();
    TAG_LOGD(AceLogTag::ACE_DIALOG, "keyboardInsert: %{public}s", keyboardInsert.ToString().c_str());
    auto dialogCorrectionEnabled = FeatureParam::IsDialogCorrectionEnabled();
    DialogOverflowAdjust(childOffset, childSize, dialogCorrectionEnabled);
    auto childBottom = childOffset.GetY() + childSize.Height() + embeddedDialogOffsetY_ + stackRootDialogOffsetY_;
    auto paddingBottom = static_cast<float>(GetPaddingBottom());
    if (needAvoidKeyboard && keyboardInsert.Length() > 0 && childBottom > (keyboardInsert.start - paddingBottom)) {
        auto limitPos = std::min(childOffset.GetY(),
            static_cast<float>(safeAreaInsets_.top_.Length() + AVOID_LIMIT_PADDING.ConvertToPx()));
        if (dialogCorrectionEnabled) {
            limitPos = static_cast<float>(safeAreaInsets_.top_.Length() + AVOID_LIMIT_PADDING.ConvertToPx());
        }
        childOffset.SetY(childOffset.GetY() - (childBottom - (keyboardInsert.start - paddingBottom)));

        if (Container::GreatOrEqualAPITargetVersion(PlatformVersion::VERSION_TWELVE) && childOffset.GetY() < limitPos) {
            resizeFlag_ = true;
            dialogChildSize_ = childSize;
            if (limitPos - childOffset.GetY() > dialogChildSize_.Height()) {
                dialogChildSize_.MinusHeight(dialogChildSize_.Height());
            } else {
                dialogChildSize_.MinusHeight(limitPos - childOffset.GetY());
            }
            childOffset.SetY(limitPos);
        }
    }
    return childOffset;
}

void DialogLayoutAlgorithm::DialogOverflowAdjust(
    OffsetF& childOffset, const SizeF& childSize, bool dialogCorrectionEnabled)
{
    if (!dialogCorrectionEnabled) {
        return;
    }

    auto availableTop = GreatNotEqual(safeAreaInsets_.top_.Length(), 0) ? safeAreaInsets_.top_.end : 0;
    auto availableBottom  =
        GreatNotEqual(safeAreaInsets_.bottom_.Length(), 0) ? safeAreaInsets_.bottom_.start : wrapperSize_.Height();
    // Calculate the dialog’s allowed vertical range
    auto limitAreaPadding = ((1 - DIALOG_VIEWPORT_HEIGHT_RATIO) / HALF) * (availableBottom  - availableTop);
    auto limitTop = availableTop + limitAreaPadding;
    auto limitBottom = availableBottom  - limitAreaPadding;
    // Adjust allowed area for foldable devices
    if (isHoverMode_) {
        if (hoverModeArea_ == HoverModeAreaType::TOP_SCREEN) {
            limitBottom = foldCreaseRect.Top();
        } else {
            limitTop = foldCreaseRect.Bottom();
        }
    }
    if (GreatNotEqual(limitTop, limitBottom)) {
        return;
    }

    // Case 1: Dialog exceeds the upper limit
    float childBottom = 0.0f;
    if (LessNotEqual(childOffset.GetY(), limitTop)) {
        childOffset.SetY(limitTop);
        childBottom = childOffset.GetY() + childSize.Height() + embeddedDialogOffsetY_ + stackRootDialogOffsetY_;
        if (GreatNotEqual(childBottom, limitBottom)) {
            resizeFlag_ = true;
            dialogChildSize_ = childSize;
            if (GreatNotEqual(childBottom - limitBottom, dialogChildSize_.Height())) {
                dialogChildSize_.MinusHeight(dialogChildSize_.Height());
            } else {
                dialogChildSize_.MinusHeight(childBottom - limitBottom);
            }
        }
        return;
    }

    // Case 2: Dialog exceeds the lower limit
    childBottom = childOffset.GetY() + childSize.Height() + embeddedDialogOffsetY_ + stackRootDialogOffsetY_;
    if (GreatNotEqual(childBottom, limitBottom)) {
        childOffset.SetY(childOffset.GetY() - (childBottom - limitBottom));
        if (LessNotEqual(childOffset.GetY(), limitTop)) {
            resizeFlag_ = true;
            dialogChildSize_ = childSize;
            if (GreatNotEqual(limitTop - childOffset.GetY(), dialogChildSize_.Height())) {
                dialogChildSize_.MinusHeight(dialogChildSize_.Height());
            } else {
                dialogChildSize_.MinusHeight(limitTop - childOffset.GetY());
            }
            childOffset.SetY(limitTop);
        }
    }
}

void DialogLayoutAlgorithm::UpdateSafeArea(const RefPtr<FrameNode>& frameNode)
{
    auto container = Container::Current();
    auto currentId = Container::CurrentId();
    CHECK_NULL_VOID(container);
    if (container->IsSubContainer()) {
        currentId = SubwindowManager::GetInstance()->GetParentContainerId(Container::CurrentId());
        container = AceEngine::Get().GetContainer(currentId);
        CHECK_NULL_VOID(container);
        ContainerScope scope(currentId);
    }
    auto pipelineContext = container->GetPipelineContext();
    CHECK_NULL_VOID(pipelineContext);
    auto context = AceType::DynamicCast<NG::PipelineContext>(pipelineContext);
    CHECK_NULL_VOID(context);
    // Safe area insets are sourced from OverlaySafeAreaHelper so Dialog avoids cutout/float-nav
    // via the same unified path as Toast/Menu (Func-04-02-01-Feat-09). avoidDisplayLimit is
    // NOT enabled here: the display-limit clip (Step 6 in ComputeDisplayableRect) intersects the
    // displayable rect with OverlayManager::GetDisplayAvailableRect, which may be in a different
    // coordinate system than the root rect during orientation change. Since safeAreaInsets_ only
    // needs the cutout/nav avoidance (Step 5, always in the same coordinate system as base),
    // skipping the display-limit clip keeps the rect subtraction correct on rotation.
    AvoidConfig config;
    config.avoidSafeArea = true;
    config.avoidDisplayLimit = false;
    auto displayable = OverlaySafeAreaHelper::ComputeDisplayableRect(
        frameNode, config, static_cast<int32_t>(SubwindowType::TYPE_DIALOG));
    auto base = context->GetRootRect();
    float topShrink = std::max(0.0f, displayable.Top() - base.Top());
    float bottomShrink = std::max(0.0f, base.Bottom() - displayable.Bottom());
    float leftShrink = std::max(0.0f, displayable.Left() - base.Left());
    float rightShrink = std::max(0.0f, base.Right() - displayable.Right());
    safeAreaInsets_.top_ = SafeAreaInsets::Inset { 0, static_cast<uint32_t>(topShrink) };
    safeAreaInsets_.bottom_ = SafeAreaInsets::Inset {
        static_cast<uint32_t>(std::max(0.0f, base.Height() - bottomShrink)),
        static_cast<uint32_t>(base.Height()) };
    safeAreaInsets_.left_ = SafeAreaInsets::Inset { 0, static_cast<uint32_t>(leftShrink) };
    safeAreaInsets_.right_ = SafeAreaInsets::Inset {
        static_cast<uint32_t>(std::max(0.0f, base.Width() - rightShrink)),
        static_cast<uint32_t>(base.Width()) };
    if (!IsEmbeddedDialog(frameNode)) {
        safeAreaBottomLength_ = safeAreaInsets_.bottom_.Length();
    }
    if (isHoverMode_) {
        auto displayInfo = container->GetDisplayInfo();
        CHECK_NULL_VOID(displayInfo);
        auto foldCreaseRects = displayInfo->GetCurrentFoldCreaseRegion();
        if (!foldCreaseRects.empty()) {
            foldCreaseRect = foldCreaseRects.front();
        }
    }
    TAG_LOGD(AceLogTag::ACE_DIALOG, "safeAreaInsets: %{public}s", safeAreaInsets_.ToString().c_str());
}

bool DialogLayoutAlgorithm::IsGlobalAvoidEnabled(const RefPtr<FrameNode>& frameNode) const
{
    auto pipeline = DialogManager::GetMainPipelineContext(frameNode);
    CHECK_NULL_RETURN(pipeline, false);
    auto safeAreaManager = pipeline->GetSafeAreaManager();
    CHECK_NULL_RETURN(safeAreaManager, false);
    return safeAreaManager->GetUseCutout();
}

void DialogLayoutAlgorithm::UpdateIsScrollHeightNegative(LayoutWrapper* layoutWrapper, float height)
{
    if (height < SCROLL_MIN_HEIGHT_SUITOLD.ConvertToPx()) {
        const auto& children = layoutWrapper->GetAllChildrenWithBuild();
        auto child = children.front();
        auto childSize = child->GetGeometryNode()->GetMarginFrameSize();
        if (childSize.Height() == dialogMaxHeight_ && childSize.Height() > 0) {
            auto hostNode = layoutWrapper->GetHostNode();
            CHECK_NULL_VOID(hostNode);
            auto dialogPattern = hostNode->GetPattern<DialogPattern>();
            CHECK_NULL_VOID(dialogPattern);
            dialogPattern->SetIsScrollHeightNegative(true);
        }
    }
}

bool DialogLayoutAlgorithm::IsSplitModeEmbeddedDialog(const RefPtr<FrameNode>& frameNode)
{
    CHECK_NULL_RETURN(frameNode, false);
    auto parent = AceType::DynamicCast<FrameNode>(frameNode->GetParent());
    CHECK_NULL_RETURN(parent, false);
    if (parent->GetTag() == NAVDESTINATION_VIEW_ETS_TAG) {
        auto navDestinationPattern = parent->GetPattern<NavDestinationPatternBase>();
        CHECK_NULL_RETURN(navDestinationPattern, false);
        auto navigation = AceType::DynamicCast<FrameNode>(navDestinationPattern->GetNavigationNode());
        CHECK_NULL_RETURN(navigation, false);
        auto navigationPattern = navigation->GetPattern<NavigationPattern>();
        CHECK_NULL_RETURN(navigationPattern, false);
        return navigationPattern->GetNavigationMode() == NavigationMode::SPLIT;
    }
    return false;
}

bool DialogLayoutAlgorithm::IsEmbeddedDialog(const RefPtr<FrameNode>& frameNode)
{
    auto parent = frameNode->GetParent();
    if (parent && (parent->GetTag() == V2::PAGE_ETS_TAG || parent->GetTag() == NAVDESTINATION_VIEW_ETS_TAG)) {
        return true;
    }
    return false;
}
 
float DialogLayoutAlgorithm::GetEmbeddedDialogOffsetY(const RefPtr<FrameNode>& frameNode)
{
    auto parent = AceType::DynamicCast<FrameNode>(frameNode->GetParent());
    CHECK_NULL_RETURN(parent, 0.0f);
    if (parent->GetTag() == V2::PAGE_ETS_TAG) {
        return parent->GetOffsetRelativeToWindow().GetY();
    }
    if (parent->GetTag() == NAVDESTINATION_VIEW_ETS_TAG) {
        return parent->GetGeometryNode()->GetParentAdjust().GetY();
    }
    return 0.0f;
}

float DialogLayoutAlgorithm::GetStackRootDialogOffsetY(const RefPtr<FrameNode>& frameNode)
{
    auto parent = AceType::DynamicCast<FrameNode>(frameNode->GetParent());
    CHECK_NULL_RETURN(parent, 0.0f);
    if (parent->GetTag() == V2::STACK_ETS_TAG && expandDisplay_ == true) {
        return parent->GetOffsetRelativeToWindow().GetY();
    }
    return 0.0f;
}

void DialogLayoutAlgorithm::UpdateDialogOffsetY(const RefPtr<FrameNode>& hostNode,
    const RefPtr<DialogPattern>& dialogPattern, const RefPtr<DialogLayoutProperty>& dialogProp,
    const SizeF& maxSize, OptionalSizeF& realSize)
{
    embeddedDialogOffsetY_ = 0.0f;
    stackRootDialogOffsetY_ = 0.0f;
    if (IsEmbeddedDialog(hostNode)) {
        if (!realSize.IsValid()) {
            realSize.UpdateIllegalSizeWithCheck(maxSize);
        }
        if (dialogPattern->GetDialogProperties().dialogImmersiveMode == ImmersiveMode::EXTEND) {
            SafeAreaExpandOpts opts = { .type = SAFE_AREA_TYPE_SYSTEM,
                .edges = SAFE_AREA_EDGE_TOP | SAFE_AREA_EDGE_BOTTOM };
            auto extraMaskNode = dialogPattern->GetExtraMaskNode();
            if (extraMaskNode) {
                auto maskLayoutProperty = extraMaskNode->GetLayoutProperty();
                CHECK_NULL_VOID(maskLayoutProperty);
                maskLayoutProperty->UpdateSafeAreaExpandOpts(opts);
            } else {
                dialogProp->UpdateSafeAreaExpandOpts(opts);
            }
        }
        embeddedDialogOffsetY_ = GetEmbeddedDialogOffsetY(hostNode);
    } else {
        stackRootDialogOffsetY_ = GetStackRootDialogOffsetY(hostNode);
    }
}

RefPtr<PipelineContext> DialogLayoutAlgorithm::GetPipelineContext() const
{
    auto context = context_.Upgrade();
    CHECK_NULL_RETURN(context, PipelineContext::GetCurrentContextSafelyWithCheck());
    return context;
}

bool DialogLayoutAlgorithm::NeedAdaptToAgingWidth(const RefPtr<FrameNode>& frameNode)
{
    CHECK_NULL_RETURN(frameNode, false);
    return isSuitableForElderly_ && SystemProperties::GetDeviceOrientation() == DeviceOrientation::LANDSCAPE &&
           !IsSplitModeEmbeddedDialog(frameNode);
}

void DialogLayoutAlgorithm::PreMeasureForFixedStyleDialog(const RefPtr<FrameNode>& dialog,
    const LayoutConstraintF childLayoutConstraint, RefPtr<LayoutWrapper> childLayoutWrapper)
{
    CHECK_NULL_VOID(dialog);
    auto dialogPattern = dialog->GetPattern<DialogPattern>();
    CHECK_NULL_VOID(dialogPattern);
    auto contentColumn = dialogPattern->GetContentColumn();
    CHECK_NULL_VOID(contentColumn);
    auto contentLayoutProp = contentColumn->GetLayoutProperty();
    CHECK_NULL_VOID(contentLayoutProp);

    // Reset scroll/list max size constraints before pre-measure
    ResetConstraint(contentColumn);
    CHECK_NULL_VOID(childLayoutWrapper);
    auto childLayoutProperty = childLayoutWrapper->GetLayoutProperty();
    CHECK_NULL_VOID(childLayoutProperty);
    childLayoutProperty->UpdateLayoutConstraint(childLayoutConstraint);
    childLayoutProperty->UpdateContentConstraint();
    auto constraint = childLayoutProperty->GetContentLayoutConstraint();
    if (!constraint.has_value()) {
        return;
    }

    ApplyDialogSizeToContent(dialog, contentLayoutProp, constraint.value());
    float contentHeightWithoutScroll = MeasureFixedContentHeight(contentColumn, constraint);
    // Rebuild buttons based on available width (may switch horizontal/vertical layout)
    dialogPattern->RebuildButtons(constraint.value());
    UpdateContentMaxSizeForScroll(contentLayoutProp, constraint.value(), contentHeightWithoutScroll);
    childLayoutProperty->UpdatePropertyChangeFlag(PROPERTY_UPDATE_MEASURE);
}

void DialogLayoutAlgorithm::ApplyDialogSizeToContent(const RefPtr<FrameNode>& dialog,
    const RefPtr<LayoutProperty>& contentLayoutProp, const LayoutConstraintF& constraint)
{
    CHECK_NULL_VOID(dialog);
    CHECK_NULL_VOID(contentLayoutProp);
    // Apply dialog width/height constraints to contentColumn
    auto dialogProp = AceType::DynamicCast<DialogLayoutProperty>(dialog->GetLayoutProperty());
    CHECK_NULL_VOID(dialogProp);
    auto dialogWidth = dialogProp->GetWidth().value_or(Dimension(-1, DimensionUnit::VP));
    auto dialogHeight = dialogProp->GetHeight().value_or(Dimension(-1, DimensionUnit::VP));
    if (NonNegative(dialogHeight.Value())) {
        contentLayoutProp->UpdateUserDefinedIdealSize(
            CalcSize(std::nullopt, CalcLength(constraint.maxSize.Height())));
        contentLayoutProp->UpdateCalcMaxSize(
            CalcSize(std::nullopt, CalcLength(constraint.maxSize.Height())));
    }
    if (NonNegative(dialogWidth.Value())) {
        contentLayoutProp->UpdateUserDefinedIdealSize(
            CalcSize(CalcLength(constraint.maxSize.Width()), std::nullopt));
        contentLayoutProp->UpdateCalcMaxSize(
            CalcSize(CalcLength(constraint.maxSize.Width()), std::nullopt));
    }
}

float DialogLayoutAlgorithm::MeasureFixedContentHeight(const RefPtr<FrameNode>& contentColumn,
    const std::optional<LayoutConstraintF>& constraint)
{
    CHECK_NULL_RETURN(contentColumn, 0.0f);
    // Measure non-scrollable children to calculate total fixed content height
    float contentHeightWithoutScroll = 0.0f;
    for (const auto& child : contentColumn->GetChildren()) {
        auto frameNode = AceType::DynamicCast<FrameNode>(child);
        CHECK_NULL_CONTINUE(frameNode);
        if (frameNode->GetTag() != V2::SCROLL_ETS_TAG && frameNode->GetTag() != LIST_ETS_TAG) {
            frameNode->Measure(constraint);
            auto childGeometryNode = frameNode->GetGeometryNode();
            CHECK_NULL_CONTINUE(childGeometryNode);
            contentHeightWithoutScroll += childGeometryNode->GetMarginFrameSize().Height();
        }
    }
    return contentHeightWithoutScroll;
}

void DialogLayoutAlgorithm::UpdateContentMaxSizeForScroll(const RefPtr<LayoutProperty>& contentLayoutProp,
    const LayoutConstraintF& constraint, float contentHeightWithoutScroll)
{
    CHECK_NULL_VOID(contentLayoutProp);
    // If inner scroll minimum height exceeds remaining space, skip setting max size
    float remainingHeightForScroll = constraint.maxSize.Height() - contentHeightWithoutScroll;
    if (GreatNotEqual(remainingHeightForScroll, INNER_SCROLL_MIN_HEIGHT.ConvertToPx())) {
        contentLayoutProp->UpdateCalcMaxSize(
            CalcSize(CalcLength(constraint.maxSize.Width()), CalcLength(constraint.maxSize.Height())));
    }
}

void DialogLayoutAlgorithm::ResetConstraint(const RefPtr<FrameNode>& frameNode)
{
    CHECK_NULL_VOID(frameNode);
    auto contentLayoutProp = frameNode->GetLayoutProperty();
    CHECK_NULL_VOID(contentLayoutProp);
    contentLayoutProp->ResetCalcMaxSize();
    // Reset max size constraint for scroll and list children
    for (const auto& child : frameNode->GetAllChildrenWithBuild()) {
        CHECK_NULL_CONTINUE(child);
        if (child->GetHostTag() == V2::SCROLL_ETS_TAG || child->GetHostTag() == LIST_ETS_TAG) {
            auto childLayoutProperty = child->GetLayoutProperty();
            CHECK_NULL_CONTINUE(childLayoutProperty);
            childLayoutProperty->ResetCalcMaxSize();
        }
    }
}
} // namespace OHOS::Ace::NG
