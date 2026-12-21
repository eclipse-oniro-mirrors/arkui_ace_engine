/*
 * Copyright (c) 2024-2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "base/error/error_code.h"
#include "core/components_ng/base/frame_node.h"
#include "core/interfaces/native/utility/accessor_utils.h"
#include "core/interfaces/native/utility/callback_helper.h"
#include "core/interfaces/native/utility/callback_keeper.h"
#include "core/interfaces/native/utility/converter.h"
#include "core/interfaces/native/utility/reverse_converter.h"
#include "arkoala_api_generated.h"
#include "core/interfaces/native/implementation/touch_pad_event_peer.h"

namespace OHOS::Ace::NG::GeneratedModifier {
namespace {
bool IsValidModifierKeys(const std::vector<std::string>& keysStr)
{
    if (keysStr.empty()) {
        return false;
    }
    std::vector<std::string> validKeyCodes = { "ctrl", "shift", "alt", "fn" };
    for (auto str : keysStr) {
        std::transform(str.begin(), str.end(), str.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (std::find(validKeyCodes.begin(), validKeyCodes.end(), str) == validKeyCodes.end()) {
            return false;
        }
    }
    return true;
}
} // namespace
namespace TouchPadEventAccessor {
void DestroyPeerImpl(Ark_TouchPadEvent peer)
{
    auto peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    if (peerImpl) {
        delete peerImpl;
    }
}
Ark_TouchPadEvent ConstructImpl()
{
    return reinterpret_cast<Ark_TouchPadEvent>(TouchPadEventPeer::Create());
}
Ark_NativePointer GetFinalizerImpl()
{
    return reinterpret_cast<void *>(&DestroyPeerImpl);
}
void StopPropagationImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->stopPropagation = true;
}
Ark_Int64 GetTimestampImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->timestamp : 0;
}
void SetTimestampImpl(Ark_TouchPadEvent peer, Ark_Int64 timestamp)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->timestamp = timestamp;
}
Ark_SourceType GetSourceImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->source : ARK_SOURCE_TYPE_UNKNOWN;
}
void SetSourceImpl(Ark_TouchPadEvent peer, Ark_SourceType source)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->source = source;
}
Ark_SourceTool GetSourceToolImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->sourceTool : ARK_SOURCE_TOOL_UNKNOWN;
}
void SetSourceToolImpl(Ark_TouchPadEvent peer, Ark_SourceTool sourceTool)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->sourceTool = sourceTool;
}
Ark_Int32 GetDeviceIdImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->deviceId : 0;
}
void SetDeviceIdImpl(Ark_TouchPadEvent peer, Ark_Int32 deviceId)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->deviceId = deviceId;
}
Ark_Float64 GetDisplayXImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->displayX : 0.0;
}
void SetDisplayXImpl(Ark_TouchPadEvent peer, Ark_Float64 displayX)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->displayX = displayX;
}
Ark_Float64 GetDisplayYImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->displayY : 0.0;
}
void SetDisplayYImpl(Ark_TouchPadEvent peer, Ark_Float64 displayY)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->displayY = displayY;
}
Ark_Float64 GetWindowXImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->windowX : 0.0;
}
void SetWindowXImpl(Ark_TouchPadEvent peer, Ark_Float64 windowX)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->windowX = windowX;
}
Ark_Float64 GetWindowYImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->windowY : 0.0;
}
void SetWindowYImpl(Ark_TouchPadEvent peer, Ark_Float64 windowY)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->windowY = windowY;
}
Ark_Float64 GetXImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->x : 0.0;
}
void SetXImpl(Ark_TouchPadEvent peer, Ark_Float64 x)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->x = x;
}
Ark_Float64 GetYImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->y : 0.0;
}
void SetYImpl(Ark_TouchPadEvent peer, Ark_Float64 y)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->y = y;
}
Ark_Float64 GetGlobalDisplayXImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->globalDisplayX : 0.0;
}
void SetGlobalDisplayXImpl(Ark_TouchPadEvent peer, Ark_Float64 globalDisplayX)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->globalDisplayX = globalDisplayX;
}
Ark_Float64 GetGlobalDisplayYImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->globalDisplayY : 0.0;
}
void SetGlobalDisplayYImpl(Ark_TouchPadEvent peer, Ark_Float64 globalDisplayY)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->globalDisplayY = globalDisplayY;
}
Ark_Float64 GetDeviceWidthImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->deviceWidth : 0.0;
}
void SetDeviceWidthImpl(Ark_TouchPadEvent peer, Ark_Float64 deviceWidth)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->deviceWidth = deviceWidth;
}
Ark_Float64 GetDeviceHeightImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    return peerImpl ? peerImpl->deviceHeight : 0.0;
}
void SetDeviceHeightImpl(Ark_TouchPadEvent peer, Ark_Float64 deviceHeight)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    peerImpl->deviceHeight = deviceHeight;
}
Array_TouchPadEventContact GetContactsImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    Array_TouchPadEventContact result = {};
    CHECK_NULL_RETURN(peerImpl, result);
    result.array = reinterpret_cast<Ark_TouchPadEventContact*>(peerImpl->contacts.data());
    result.length = static_cast<Ark_Int32>(peerImpl->contacts.size());
    return result;
}
void SetContactsImpl(Ark_TouchPadEvent peer, const Array_TouchPadEventContact* contacts)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    CHECK_NULL_VOID(contacts);
    peerImpl->contacts.clear();
    for (Ark_Int32 i = 0; i < contacts->length; i++) {
        const auto& src = contacts->array[i];
        TouchPadEventContactPeer peerContact;
        peerContact.id = src.id;
        peerContact.phase = src.phase;
        peerContact.positionX = src.positionX;
        peerContact.positionY = src.positionY;
        peerImpl->contacts.emplace_back(peerContact);
    }
}
Ark_TouchPadEventContact GetChangedContactImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    Ark_TouchPadEventContact result = {};
    CHECK_NULL_RETURN(peerImpl, result);
    result.id = peerImpl->changedContact.id;
    result.phase = peerImpl->changedContact.phase;
    result.positionX = peerImpl->changedContact.positionX;
    result.positionY = peerImpl->changedContact.positionY;
    return result;
}
void SetChangedContactImpl(Ark_TouchPadEvent peer, const Ark_TouchPadEventContact* changedContact)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    CHECK_NULL_VOID(changedContact);
    peerImpl->changedContact.id = changedContact->id;
    peerImpl->changedContact.phase = changedContact->phase;
    peerImpl->changedContact.positionX = changedContact->positionX;
    peerImpl->changedContact.positionY = changedContact->positionY;
}
Ark_EventTarget GetTargetImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    Ark_EventTarget result = {};
    CHECK_NULL_RETURN(peerImpl, result);
    result.area = peerImpl->target.area;
    result.id = peerImpl->target.id;
    return result;
}
void SetTargetImpl(Ark_TouchPadEvent peer, const Ark_EventTarget* target)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    CHECK_NULL_VOID(target);
    peerImpl->target.area = target->area;
    peerImpl->target.id = target->id;
}
Opt_Int32 GetTargetDisplayIdImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    Opt_Int32 result = {};
    CHECK_NULL_RETURN(peerImpl, result);
    result.tag = INTEROP_TAG_INT32;
    result.value = peerImpl->targetDisplayId;
    return result;
}
void SetTargetDisplayIdImpl(Ark_TouchPadEvent peer, const Opt_Int32* targetDisplayId)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_VOID(peerImpl);
    CHECK_NULL_VOID(targetDisplayId);
    peerImpl->targetDisplayId = targetDisplayId->value;
}
ModifierKeyStateGetter GetGetModifierKeyStateImpl(Ark_TouchPadEvent peer)
{
    auto* peerImpl = reinterpret_cast<TouchPadEventPeer *>(peer);
    CHECK_NULL_RETURN(peerImpl, ModifierKeyStateGetter {});
    return CallbackKeeper::ReturnReverseCallback<ModifierKeyStateGetter,
        std::function<void(const Array_String, const Callback_Boolean_Void)>>(
        [peerImpl](const Array_String keys, const Callback_Boolean_Void continuation) {
        auto keysStr = Converter::Convert<std::vector<std::string>>(keys);
        if (!IsValidModifierKeys(keysStr)) {
            AccessorUtils::ThrowTSException(ERROR_CODE_PARAM_INVALID, "indicate the keys are illegal");
            return;
        }
        Ark_Boolean arkResult = Converter::ArkValue<Ark_Boolean>(
            AccessorUtils::CheckKeysPressed(keysStr, peerImpl->pressedKeyCodes));
        CallbackHelper(continuation).InvokeSync(arkResult);
    });
}
void SetGetModifierKeyStateImpl(Ark_TouchPadEvent peer, const ModifierKeyStateGetter* getModifierKeyState) {}
} // TouchPadEventAccessor
const GENERATED_ArkUITouchPadEventAccessor* GetTouchPadEventAccessor()
{
    static const GENERATED_ArkUITouchPadEventAccessor TouchPadEventAccessorImpl {
        TouchPadEventAccessor::DestroyPeerImpl,
        TouchPadEventAccessor::ConstructImpl,
        TouchPadEventAccessor::GetFinalizerImpl,
        TouchPadEventAccessor::StopPropagationImpl,
        TouchPadEventAccessor::GetTimestampImpl,
        TouchPadEventAccessor::SetTimestampImpl,
        TouchPadEventAccessor::GetSourceImpl,
        TouchPadEventAccessor::SetSourceImpl,
        TouchPadEventAccessor::GetSourceToolImpl,
        TouchPadEventAccessor::SetSourceToolImpl,
        TouchPadEventAccessor::GetDeviceIdImpl,
        TouchPadEventAccessor::SetDeviceIdImpl,
        TouchPadEventAccessor::GetDisplayXImpl,
        TouchPadEventAccessor::SetDisplayXImpl,
        TouchPadEventAccessor::GetDisplayYImpl,
        TouchPadEventAccessor::SetDisplayYImpl,
        TouchPadEventAccessor::GetWindowXImpl,
        TouchPadEventAccessor::SetWindowXImpl,
        TouchPadEventAccessor::GetWindowYImpl,
        TouchPadEventAccessor::SetWindowYImpl,
        TouchPadEventAccessor::GetXImpl,
        TouchPadEventAccessor::SetXImpl,
        TouchPadEventAccessor::GetYImpl,
        TouchPadEventAccessor::SetYImpl,
        TouchPadEventAccessor::GetGlobalDisplayXImpl,
        TouchPadEventAccessor::SetGlobalDisplayXImpl,
        TouchPadEventAccessor::GetGlobalDisplayYImpl,
        TouchPadEventAccessor::SetGlobalDisplayYImpl,
        TouchPadEventAccessor::GetDeviceWidthImpl,
        TouchPadEventAccessor::SetDeviceWidthImpl,
        TouchPadEventAccessor::GetDeviceHeightImpl,
        TouchPadEventAccessor::SetDeviceHeightImpl,
        TouchPadEventAccessor::GetContactsImpl,
        TouchPadEventAccessor::SetContactsImpl,
        TouchPadEventAccessor::GetChangedContactImpl,
        TouchPadEventAccessor::SetChangedContactImpl,
        TouchPadEventAccessor::GetTargetImpl,
        TouchPadEventAccessor::SetTargetImpl,
        TouchPadEventAccessor::GetTargetDisplayIdImpl,
        TouchPadEventAccessor::SetTargetDisplayIdImpl,
        TouchPadEventAccessor::GetGetModifierKeyStateImpl,
        TouchPadEventAccessor::SetGetModifierKeyStateImpl,
    };
    return &TouchPadEventAccessorImpl;
}
}
