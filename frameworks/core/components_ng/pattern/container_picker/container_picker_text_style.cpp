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

#include "container_picker_text_style.h"

#include "core/components_ng/pattern/text/text_pattern.h"

namespace OHOS::Ace::NG {
void UpdateTextNodeFontColor(const RefPtr<FrameNode>& textNode, const Color& color, bool force)
{
    CHECK_NULL_VOID(textNode);
    auto textPattern = textNode->GetPattern<TextPattern>();
    if (textPattern) {
        // Skipping no-op writes avoids a layout<->dirty loop (UpdateFontColor always marks
        // the host dirty when the text has spans/children). But GetTextStyle() is only
        // bookkeeping: a fronted reset (e.g. .fontColor(undefined) on color-mode switch)
        // can make the render layer stale while bookkeeping already matches. So restore/apply
        // paths pass force=true; the host interpolation path keeps the guarded skip.
        if (!force && textPattern->GetTextStyle().GetTextColor() == color) {
            return;
        }
        textPattern->UpdateFontColor(color);
    }
}
} // namespace OHOS::Ace::NG
