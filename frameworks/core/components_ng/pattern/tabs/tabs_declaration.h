/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_TABS_TABS_DECLARATION_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_TABS_TABS_DECLARATION_H

#include "ui/view/components/tabs/tabs_declaration.h"

namespace OHOS::Ace::NG {
enum class TabsMiniBarStyle {
    COLLAPSE = 0,
    EXPAND,
};

enum class TabsMiniBarLayoutMode {
    HORIZONTAL = 0,
    VERTICAL,
};

enum class TabsMiniBarChangeMode {
    NORMAL = 0,
    USER_CLICK,
    APP_TRIGGER,
};

// MiniBar layout strategy: positioning mode picked by the TabsLayoutAlgorithm
// based on the active MiniBar configuration and the current window width.
// Defined here (a lightweight enum header) so that tabs_layout_algorithm.h can
// reference it without pulling in the heavy mini_bar_handler.h.
enum class MiniBarLayoutStrategy {
    // No MiniBar is active; the TabBar keeps its default floating-bar layout.
    NONE = 0,
    // Single-line layout: the MiniBar anchors to one screen edge and the
    // TabBar to the opposite edge, both vertically centered on the bar row.
    MINI_BAR_1,
    // Single-line layout: when expanded the MiniBar and the round-button
    // TabBar are centered as one group; when folded the TabBar is centered
    // and the MiniBar anchors to the edge.
    MINI_BAR_2,
    // Single-line layout: when expanded the TabBar anchors to one edge and
    // the MiniBar to the opposite; when folded the TabBar is centered and
    // the MiniBar anchors to the edge.
    MINI_BAR_3,
    // Single-line layout: both the TabBar and the MiniBar anchor to their
    // respective screen edges, independently of the fold state.
    MINI_BAR_4,
    // Two-line layout (narrow window, width < 600vp): the MiniBar sits on the
    // bar row above the TabBar when collapsed and slides down to share the
    // row when expanded; both stay inside a centered zone.
    MINI_BAR_TWO_LINE_1,
    // Two-line layout variant (reserved for future two-line positioning tweaks;
    // currently routes to the same helper as MINI_BAR_TWO_LINE_1).
    MINI_BAR_TWO_LINE_2,
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_TABS_TABS_DECLARATION_H
