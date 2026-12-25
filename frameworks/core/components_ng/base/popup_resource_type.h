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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_POPUP_RESOURCE_TYPE_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_POPUP_RESOURCE_TYPE_H

namespace OHOS::Ace {

// Identifies which popup color the resource object updates,
// used by ViewAbstractModel::CreateWithResourceObj and the popup bridge.
enum PopupType : int { POPUPTYPE_TEXTCOLOR, POPUPTYPE_POPUPCOLOR, POPUPTYPE_MASKCOLOR };

// Identifies which popup dimension option the resource object updates,
// used by ViewAbstractModel::CreateWithResourceObj and the popup bridge.
enum PopupOptionsType : int {
    POPUP_OPTIONTYPE_WIDTH,
    POPUP_OPTIONTYPE_ARROWWIDTH,
    POPUP_OPTIONTYPE_ARROWHEIGHT,
    POPUP_OPTIONTYPE_RADIUS,
    POPUP_OPTIONTYPE_OUTLINEWIDTH,
    POPUP_OPTIONTYPE_BORDERWIDTH,
    POPUP_OPTIONTYPE_OFFSETDX,
    POPUP_OPTIONTYPE_OFFSETDY,
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_BASE_POPUP_RESOURCE_TYPE_H
