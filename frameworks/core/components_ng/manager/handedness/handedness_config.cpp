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

#include "core/components_ng/manager/handedness/handedness_config.h"

#include "base/utils/layout_break_point.h"
#include "core/common/ace_application_info.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/bubble/bubble_pattern.h"
#include "core/components_ng/pattern/dialog/dialog_pattern.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"
#include "core/components_ng/property/measure_utils.h"
#if defined(OHOS_PLATFORM) && !defined(ACE_HOST_PRODUCT) && !defined(PREVIEW)
#include "parameters.h"
#endif

namespace OHOS::Ace::NG {

int32_t GetHandednessDebugMode()
{
#if defined(OHOS_PLATFORM) && !defined(ACE_HOST_PRODUCT) && !defined(PREVIEW)
    return system::GetIntParameter<int32_t>("debug.ace.handedness.mode", 0);
#else
    return 0;
#endif
}

bool IsScreenReaderEnabled()
{
    return AceApplicationInfo::GetInstance().IsAccessibilityScreenReadEnabled();
}

WidthBreakpoint CalcHandednessWidthBreakpoint(const Rect& windowRect, double density)
{
    if (density <= 1.0) {
        density = 1.0;
    }
    return GetCommonWidthBreakpoint(static_cast<double>(windowRect.Width()), density);
}

HeightBreakpoint CalcHandednessHeightBreakpoint(const Rect& windowRect)
{
    auto width = static_cast<double>(windowRect.Width());
    auto height = static_cast<double>(windowRect.Height());
    double aspectRatio = 0.0;
    if (GreatNotEqual(width, 0.0)) {
        aspectRatio = height / width;
    }
    return GetCommonHeightBreakpoint(aspectRatio);
}

int32_t GetOverlayBoundTargetId(const RefPtr<FrameNode>& node)
{
    auto current = node;
    while (current) {
        if (auto menuWrapper = current->GetPattern<MenuWrapperPattern>()) {
            return menuWrapper->GetTargetId();
        }
        if (auto bubble = current->GetPattern<BubblePattern>()) {
            return bubble->GetPopupTargetId();
        }
        current = current->GetAncestorNodeOfFrame(true);
    }
    return -1;
}

bool HasBubblePattern(const RefPtr<FrameNode>& node)
{
    return node && node->GetPattern<BubblePattern>() != nullptr;
}

bool IsMenuWrapperPattern(const RefPtr<FrameNode>& node)
{
    return node && node->GetPattern<MenuWrapperPattern>() != nullptr;
}

bool IsDialogMaskNode(const RefPtr<FrameNode>& node)
{
    auto dialogPattern = node ? node->GetPattern<DialogPattern>() : nullptr;
    return dialogPattern && dialogPattern->GetDialogProperties().isMask;
}

} // namespace OHOS::Ace::NG
