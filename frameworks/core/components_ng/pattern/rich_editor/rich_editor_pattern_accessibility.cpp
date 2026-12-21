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

#include "base/log/log_wrapper.h"
#include "base/utils/utf_helper.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_pattern.h"
#include "core/components_ng/property/accessibility_property.h"

namespace OHOS::Ace::NG {

void RichEditorPattern::SetAccessibilityAction()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto property = host->GetAccessibilityProperty<AccessibilityProperty>();
    CHECK_NULL_VOID(property);
    property->SetActionSetSelection([weakPtr = WeakClaim(this)](int32_t start, int32_t end, bool isForward) {
        TAG_LOGI(AceLogTag::ACE_RICH_TEXT,
            "Accessibility SetSelection, range=[%{public}d,%{public}d], isForward=%{public}d", start, end, isForward);
        const auto& pattern = weakPtr.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->SetSelection(start, end, std::nullopt, isForward);
    });

    property->SetActionSetIndex([weakPtr = WeakClaim(this)](int32_t index) {
        TAG_LOGI(AceLogTag::ACE_RICH_TEXT, "Accessibility SetCaretOffset, index=%{public}d", index);
        const auto& pattern = weakPtr.Upgrade();
        CHECK_NULL_VOID(pattern);
        if (pattern->SetCaretOffset(index)) {
            auto host = pattern->GetHost();
            CHECK_NULL_VOID(host);
            // Keep pre-onReady requests pending until fresh layout geometry is available.
            pattern->needMoveCaretToContentRect_ = true;
            host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
        }
    });

    property->SetActionGetIndex([weakPtr = WeakClaim(this)]() -> int32_t {
        TAG_LOGI(AceLogTag::ACE_RICH_TEXT, "Accessibility GetCaretPosition");
        const auto& pattern = weakPtr.Upgrade();
        CHECK_NULL_RETURN(pattern, -1);
        return pattern->GetCaretPosition();
    });
    SetAccessibilityEditAction();

    property->SetSwitchEditableMode([weakPtr = WeakClaim(this)](bool switchToEditable) {
        TAG_LOGI(AceLogTag::ACE_RICH_TEXT, "Accessibility SwitchEditableMode=%{public}d", switchToEditable);
        const auto& pattern = weakPtr.Upgrade();
        CHECK_NULL_VOID(pattern);
        if (!switchToEditable) {
            pattern->StopEditing();
            return;
        }
        IF_TRUE(auto focusHub = pattern->GetFocusHub(), focusHub->RequestFocusImmediately());
    });
}

void RichEditorPattern::SetAccessibilityEditAction()
{
    auto host = GetHost();
    CHECK_NULL_VOID(host);
    auto property = host->GetAccessibilityProperty<AccessibilityProperty>();
    CHECK_NULL_VOID(property);
    property->SetActionSetText([weakPtr = WeakClaim(this)](const std::string& value) {
        std::u16string u16Value = UtfUtils::Str8ToStr16(value);
        TAG_LOGI(AceLogTag::ACE_RICH_TEXT, "EditAction setText, length: %{public}d",
            static_cast<int32_t>(u16Value.length()));
        const auto& pattern = weakPtr.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->InsertValueByOperationType(u16Value, OperationType::ACCESSIBILITY);
    });

    property->SetActionCopy([weakPtr = WeakClaim(this)]() {
        TAG_LOGI(AceLogTag::ACE_RICH_TEXT, "EditAction copy");
        const auto& pattern = weakPtr.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->HandleOnCopy();
        pattern->CloseSelectionMenu();
    });

    property->SetActionCut([weakPtr = WeakClaim(this)]() {
        TAG_LOGI(AceLogTag::ACE_RICH_TEXT, "EditAction cut");
        const auto& pattern = weakPtr.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->suppressAccessibilityEvent_ = false;
        pattern->HandleOnCut();
    });

    property->SetActionPaste([weakPtr = WeakClaim(this)]() {
        TAG_LOGI(AceLogTag::ACE_RICH_TEXT, "EditAction paste");
        const auto& pattern = weakPtr.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->suppressAccessibilityEvent_ = false;
        pattern->HandleOnPaste();
        pattern->CloseSelectionMenu();
    });

    property->SetActionClearSelection([weakPtr = WeakClaim(this)]() {
        TAG_LOGI(AceLogTag::ACE_RICH_TEXT, "EditAction clearSelection");
        const auto& pattern = weakPtr.Upgrade();
        CHECK_NULL_VOID(pattern);
        pattern->CloseSelectionMenu();
        pattern->ResetSelection();
        pattern->StartTwinkling();
    });
}

bool RichEditorPattern::IsAccessibilityClick()
{
    auto host = GetHost();
    CHECK_NULL_RETURN(host, false);
    auto accessibilityProperty = host->GetAccessibilityProperty<AccessibilityProperty>();
    CHECK_NULL_RETURN(accessibilityProperty, false);
    return accessibilityProperty->GetAccessibilityFocusState();
}

} // namespace OHOS::Ace::NG
