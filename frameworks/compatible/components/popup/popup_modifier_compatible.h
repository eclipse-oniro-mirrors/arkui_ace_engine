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

#ifndef FOUNDATION_ACE_FRAMEWORKS_COMPATIBLE_COMPONENTS_POPUP_POPUP_MODIFIER_COMPATIBLE_H
#define FOUNDATION_ACE_FRAMEWORKS_COMPATIBLE_COMPONENTS_POPUP_POPUP_MODIFIER_COMPATIBLE_H

#include <string>

namespace OHOS::Ace {
class Component;
class Element;
class PopupParam;

namespace V2 {
class InspectorComposedElement;
} // namespace V2

namespace Framework {
class DOMNode;
} // namespace Framework

template<typename T>
class RefPtr;

// Boundary contract between the main engine (libace_compatible.z.so) and the
// split-out legacy popup component (libace_compatible_components.z.so).
// Signatures only use core public types; concrete PopupComponent(V2) /
// PopupElementV2 / DOMPopup never cross the boundary.
struct ArkUIPopupModifierCompatible {
    // ① Factory: replaces view_stack_processor's `new PopupComponentV2`.
    RefPtr<Component> (*createPopupComponentV2)(const std::string& id, const std::string& name);
    // ② BindPopup: aggregates the 7 declarative-old-pipeline setters.
    void (*bindPopup)(const RefPtr<Component>& popup, const RefPtr<PopupParam>& param,
                      const RefPtr<Component>& custom);
    // ③ BindTips: subset of bindPopup.
    void (*bindTips)(const RefPtr<Component>& popup, const RefPtr<PopupParam>& param);
    // ④ Inspector destructor: traverse children and cancel the popup.
    void (*cancelPopup)(V2::InspectorComposedElement* inspector);
    // ⑤ Inspector read: bindPopup json text.
    std::string (*getBindPopup)(const V2::InspectorComposedElement* inspector);
    // ⑥ DOM post-binding: DOMPopup::BindIdNode (replaces dom_document DynamicCast).
    void (*bindIdNode)(const RefPtr<Framework::DOMNode>& targetNode, const RefPtr<Framework::DOMNode>& idNode);
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_COMPATIBLE_COMPONENTS_POPUP_POPUP_MODIFIER_COMPATIBLE_H
