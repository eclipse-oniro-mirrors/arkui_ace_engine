/*
 * Copyright (c) 2023-2026 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_SCROLLABLE_SCROLLABLE_UTILS_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_SCROLLABLE_SCROLLABLE_UTILS_H

#include <optional>
#include <string>

#include "base/geometry/axis.h"
#include "base/memory/referenced.h"
#include "base/utils/macros.h"
#include "core/components/common/layout/constants.h"
#include "core/components_ng/layout/layout_property.h"

namespace OHOS::Ace {
enum class FocusScrollMode;
enum class ScrollAlign;
} // namespace OHOS::Ace

namespace OHOS::Ace::NG {
class LayoutWrapper;
class ScrollablePaintProperty;
enum class ContentClipMode : int;

struct MoveOffsetParam {
    bool isVertical = false;
    float contentStartOffset = 0;
    float contentEndOffset = 0;
    bool noNeedMargin = false;
    bool isFromAccessibility = false;
};

struct FocusMoveOffsetParam {
    Axis axis;
    ScrollAlign align;
    FocusScrollMode mode;
    bool isReverse = false;
    float contentStartOffset = 0.0f;
    float contentEndOffset = 0.0f;
};

// Main-axis coordinates use the physical axis direction before logical reversal.
struct FocusScrollGeometry {
    float viewportStartInWindow;
    float viewportLength;
    float targetStartInViewport;
    float targetLength;
    double focusMargin;
};

struct ScrollableUtils {
    /**
     * @brief Disable lazyForEach prebuild cache item.
     *
     * @param node The host node.
     */
    static void DisableLazyForEachBuildCache(const RefPtr<UINode>& node);

    /**
     * @brief Checks if contentHeight needs to expand based on safeArea property.
     *
     * @param layoutProps The layout properties to check.
     * @param axis The scrollable axis.
     * @return The height expansion amount.
     */
    ACE_FORCE_EXPORT static float CheckHeightExpansion(const RefPtr<LayoutProperty>& layoutProps, Axis axis);

    /**
     * @brief Recycle items which are out of boundary.
     *
     * @param axis scroll direction
     * @param offset scroll offset, positive means scroll down, negative means scroll up.
     * @param start first item index
     * @param end last item index
     * @param wrapper layout wrapper
     */
    ACE_FORCE_EXPORT static void RecycleItemsOutOfBoundary(
        Axis axis, float offset, int32_t start, int32_t end, LayoutWrapper* wrapper);

    /**
     * @brief get moveoffset from parentFrameNode when curFrameNode focused.
     *
     * @param parentFrameNode parent framenode with scroll function
     * @param curFrameNode current focused framenode
     * @param isVertical vertical or not
     * @param contentStartOffset content start offset from parentFrameNode
     * @param contentEndOffset content end offset from parentFrameNode
     * @param isFromAccessibility whether the focus scroll request comes from accessibility
     */
    static float GetMoveOffset(
        const RefPtr<FrameNode>& parentFrameNode,
        const RefPtr<FrameNode>& curFrameNode,
        const MoveOffsetParam& param);

    static std::optional<FocusScrollGeometry> GetFocusScrollGeometry(
        const RefPtr<FrameNode>& container, const RefPtr<FrameNode>& target, Axis axis);

    // Nullopt skips alignment. Zero selects alignment without requesting movement.
    static std::optional<float> GetFocusMoveOffset(const RefPtr<FrameNode>& parentFrameNode,
        const RefPtr<FrameNode>& targetNode, const FocusMoveOffsetParam& param);
    static std::optional<float> GetFocusMoveOffset(const FocusScrollGeometry& geometry,
        const FocusMoveOffsetParam& param);
    /**
     * @brief get whether the main thread is busy.
     */
    static bool IsMainThreadBusy(const RefPtr<FrameNode>& frameNode);

    /**
     * @brief Check whether the child node is a lazy syntax node. This algorithm can be considered to be constant
     *        time complexity O(1) because the depth and number of child nodes of a FrameNode are limited.
     *
     * @param frameNode The scrollable frame node.
     */
    static bool IsChildLazy(const RefPtr<FrameNode>& frameNode, int32_t index);

    ACE_FORCE_EXPORT static std::optional<ImmersiveStrategy> StrategyForClipHostTag(const std::string& tag);

    ACE_FORCE_EXPORT static ContentClipMode ResolveEffectiveDefaultContentClip(
        const RefPtr<FrameNode>& host, const ScrollablePaintProperty* props);

    ACE_FORCE_EXPORT static ContentClipMode ResolveEffectiveDefaultContentClip(
        FrameNode* host, const ScrollablePaintProperty* props);

    ACE_FORCE_EXPORT static bool IsLowMemoryDevice(int32_t deviceMemoryGiB);

    ACE_FORCE_EXPORT static bool IsLowMemoryDeviceRuntime();

    ACE_FORCE_EXPORT static int32_t CalcDecodeWindowCount(int32_t cacheCount);

    ACE_FORCE_EXPORT static void UpdateCachedItemDecodeState(const RefPtr<UINode>& root, bool active);
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERNS_SCROLLABLE_SCROLLABLE_UTILS_H
