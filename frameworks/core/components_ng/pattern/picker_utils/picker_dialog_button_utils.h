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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_PICKER_UTILS_PICKER_DIALOG_BUTTON_UTILS_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_PICKER_UTILS_PICKER_DIALOG_BUTTON_UTILS_H

#include <optional>

#include "base/memory/ace_type.h"
#include "core/components/common/properties/color.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/date_picker/picker_theme.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/interfaces/native/node/node_button_modifier.h"

namespace OHOS::Ace::NG {

struct DialogButtonColorContext {
    WeakPtr<FrameNode> weakButtonConfirm;
    WeakPtr<FrameNode> weakButtonCancel;
    bool useButtonFocusArea = false;
    std::optional<Color> confirmButtonFontColorByUser;
    std::optional<Color> cancelButtonFontColorByUser;
};

class PickerDialogButtonUtils {
public:
    static void UpdateDialogButtonTextColor(
        const DialogButtonColorContext& ctx, const RefPtr<PickerTheme>& pickerTheme)
    {
        auto buttonConfirmNode = ctx.weakButtonConfirm.Upgrade();
        auto buttonCancelNode = ctx.weakButtonCancel.Upgrade();
        CHECK_EQUAL_VOID(!buttonConfirmNode && !buttonCancelNode, true);

        auto* buttonModifier = NodeModifier::GetButtonCustomModifier();
        CHECK_NULL_VOID(buttonModifier);
        auto themeTextColor = ctx.useButtonFocusArea
            ? pickerTheme->GetTitleStyle().GetTextColor()
            : pickerTheme->GetOptionStyle(true, false).GetTextColor();
        UpdateSingleButtonTextColor(buttonConfirmNode, ctx.confirmButtonFontColorByUser, themeTextColor,
            buttonModifier);
        UpdateSingleButtonTextColor(buttonCancelNode, ctx.cancelButtonFontColorByUser, themeTextColor,
            buttonModifier);
    }

private:
    static void UpdateSingleButtonTextColor(const RefPtr<FrameNode>& buttonNode,
        const std::optional<Color>& fontColorByUser, const Color& themeTextColor,
        const ArkUIButtonCustomModifier* buttonModifier)
    {
        CHECK_NULL_VOID(buttonNode);
        auto fontColor = fontColorByUser.value_or(themeTextColor);
        auto textNode = AceType::DynamicCast<FrameNode>(buttonNode->GetFirstChild());
        if (textNode) {
            auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
            if (textLayoutProperty) {
                textLayoutProperty->UpdateTextColor(fontColor);
                textNode->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
            }
        }
        buttonModifier->updateFontColorToLayoutProp(
            reinterpret_cast<ArkUINodeHandle>(AceType::RawPtr(buttonNode)), fontColor);
        buttonNode->MarkModifyDone();
    }
};

} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_PICKER_UTILS_PICKER_DIALOG_BUTTON_UTILS_H
