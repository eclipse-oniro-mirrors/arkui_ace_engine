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

#include "compatible/components/popup/popup_modifier_compatible.h"

#include "compatible/components/popup/popup_component.h"
#include "compatible/components/popup/popup_component_v2.h"
#include "compatible/components/popup/popup_element_v2.h"
#include "compatible/components/popup/dom_popup.h"

#include "base/json/json_util.h"
#include "base/utils/utils.h"
#include "core/components_v2/inspector/inspector_composed_element.h"
#include "core/pipeline/base/component_group_element.h"

namespace OHOS::Ace::PopupModifier {
namespace {

// Mirrors InspectorComposedElement::GetPopupElement(): traverse the coverage
// children and return the last PopupElementV2 found.
RefPtr<PopupElementV2> FindPopupElement(const V2::InspectorComposedElement* inspector)
{
    CHECK_NULL_RETURN(inspector, nullptr);
    auto coverageElement =
        inspector->GetContentElement<ComponentGroupElement>(ComponentGroupElement::TypeId(), false);
    RefPtr<PopupElementV2> popupElement = nullptr;
    if (coverageElement) {
        for (const auto& element : coverageElement->GetChildren()) {
            if (AceType::DynamicCast<PopupElementV2>(element)) {
                popupElement = AceType::DynamicCast<PopupElementV2>(element);
            }
        }
    }
    return popupElement;
}

RefPtr<Component> CreatePopupComponentV2(const std::string& id, const std::string& name)
{
    return AceType::MakeRefPtr<PopupComponentV2>(id, name);
}

void BindPopup(const RefPtr<Component>& popup, const RefPtr<PopupParam>& param, const RefPtr<Component>& custom)
{
    auto popupComponentV2 = AceType::DynamicCast<PopupComponentV2>(popup);
    CHECK_NULL_VOID(popupComponentV2);
    CHECK_NULL_VOID(param);
    popupComponentV2->SetPopupParam(param);
    if (param->GetOnStateChange()) {
        auto changeEvent = EventMarker(param->GetOnStateChange());
        popupComponentV2->SetOnStateChange(changeEvent);
    }
    popupComponentV2->SetMessage(param->GetMessage());
    popupComponentV2->SetPlacementOnTop(param->GetPlacement() == Placement::TOP);

    auto btnPropFirst = param->GetPrimaryButtonProperties();
    if (btnPropFirst.touchFunc) {
        btnPropFirst.actionId = EventMarker([onTouch = btnPropFirst.touchFunc]() {
            TouchEventInfo info("unknown");
            onTouch(info);
        });
    }
    popupComponentV2->SetPrimaryButtonProperties(btnPropFirst);

    auto btnPropSecond = param->GetSecondaryButtonProperties();
    if (btnPropSecond.touchFunc) {
        btnPropSecond.actionId = EventMarker([onTouch = btnPropSecond.touchFunc]() {
            TouchEventInfo info("unknown");
            onTouch(info);
        });
    }
    popupComponentV2->SetSecondaryButtonProperties(btnPropSecond);

    if (custom) {
        popupComponentV2->SetCustomComponent(custom);
    }
}

void BindTips(const RefPtr<Component>& popup, const RefPtr<PopupParam>& param)
{
    auto popupComponentV2 = AceType::DynamicCast<PopupComponentV2>(popup);
    CHECK_NULL_VOID(popupComponentV2);
    CHECK_NULL_VOID(param);
    popupComponentV2->SetPopupParam(param);
    popupComponentV2->SetMessage(param->GetMessage());
    popupComponentV2->SetPlacementOnTop(param->GetPlacement() == Placement::TOP);
}

void CancelPopup(V2::InspectorComposedElement* inspector)
{
    auto popupElement = FindPopupElement(inspector);
    if (popupElement && popupElement->GetPopupComponent()) {
        auto popupComponent = popupElement->GetPopupComponent();
        if (popupComponent && popupComponent->GetPopupController()) {
            popupComponent->GetPopupController()->CancelPopup();
        }
    }
}

std::string GetBindPopup(const V2::InspectorComposedElement* inspector)
{
    auto popupElement = FindPopupElement(inspector);
    if (!popupElement) {
        return "";
    }
    std::string show;
    if (popupElement->IsShow()) {
        show = "true";
    } else {
        show = "false";
    }
    auto popupJson = JsonUtil::Create(true);
    popupJson->Put("message", popupElement->GetMessage().c_str());
    popupJson->Put("placementOnTop", popupElement->GetPlacementOnTop());
    auto primaryButtonJson = JsonUtil::Create(true);
    primaryButtonJson->Put("value", popupElement->GetPrimaryButtonValue().c_str());
    auto secondaryButtonJson = JsonUtil::Create(true);
    secondaryButtonJson->Put("value", popupElement->GetSecondaryButtonValue().c_str());

    popupJson->Put("primaryButton", primaryButtonJson);
    popupJson->Put("secondaryButton", secondaryButtonJson);
    return show + ", " + popupJson->ToString();
}

void BindIdNode(const RefPtr<Framework::DOMNode>& targetNode, const RefPtr<Framework::DOMNode>& idNode)
{
    auto popupNode = AceType::DynamicCast<Framework::DOMPopup>(targetNode);
    if (popupNode) {
        // DOMPopup bind node with ID node
        popupNode->BindIdNode(idNode);
    }
}

} // namespace

const ArkUIPopupModifierCompatible* GetPopupModifier()
{
    static const ArkUIPopupModifierCompatible instance = {
        .createPopupComponentV2 = CreatePopupComponentV2,
        .bindPopup = BindPopup,
        .bindTips = BindTips,
        .cancelPopup = CancelPopup,
        .getBindPopup = GetBindPopup,
        .bindIdNode = BindIdNode,
    };
    return &instance;
}

} // namespace OHOS::Ace::PopupModifier
