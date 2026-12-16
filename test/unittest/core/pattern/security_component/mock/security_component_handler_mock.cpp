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

#include "security_component_handler_mock.h"

namespace OHOS::Ace::NG {
using Security::SecurityComponent::SecCompBase;
using Security::SecurityComponent::SecCompType;

namespace {
SecurityComponentHandlerMock* g_handlerMock = nullptr;
} // namespace

bool RealInitButtonRect(SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
    asm("__real__ZN4OHOS3Ace2NG24SecurityComponentHandler14InitButtonRectERNS_8Security17SecurityComponent11SecCompBaseERNS0_6RefPtrINS1_9FrameNodeEEEb");
bool RealInitBaseInfo(SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
    asm("__real__ZN4OHOS3Ace2NG24SecurityComponentHandler12InitBaseInfoERNS_8Security17SecurityComponent11SecCompBaseERNS0_6RefPtrINS1_9FrameNodeEEEb");
bool RealInitChildInfo(SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
    asm("__real__ZN4OHOS3Ace2NG24SecurityComponentHandler13InitChildInfoERNS_8Security17SecurityComponent11SecCompBaseERNS0_6RefPtrINS1_9FrameNodeEEEb");
bool RealInitButtonInfoValue(RefPtr<FrameNode>& node, SecCompBase& buttonInfo, const SecCompType& scType,
    std::string& message, bool needQuerySmartEdgeState)
    asm("__real__ZN4OHOS3Ace2NG24SecurityComponentHandler19InitButtonInfoValueERNS0_6RefPtrINS1_9FrameNodeEEERNS_8Security17SecurityComponent11SecCompBaseERKNS8_11SecCompTypeERNSt3__h12basic_stringIcNSE_11char_traitsIcEENSE_9allocatorIcEEEEb");

bool WrapInitButtonRect(SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
    asm("__wrap__ZN4OHOS3Ace2NG24SecurityComponentHandler14InitButtonRectERNS_8Security17SecurityComponent11SecCompBaseERNS0_6RefPtrINS1_9FrameNodeEEEb");
bool WrapInitBaseInfo(SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
    asm("__wrap__ZN4OHOS3Ace2NG24SecurityComponentHandler12InitBaseInfoERNS_8Security17SecurityComponent11SecCompBaseERNS0_6RefPtrINS1_9FrameNodeEEEb");
bool WrapInitChildInfo(SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
    asm("__wrap__ZN4OHOS3Ace2NG24SecurityComponentHandler13InitChildInfoERNS_8Security17SecurityComponent11SecCompBaseERNS0_6RefPtrINS1_9FrameNodeEEEb");
bool WrapInitButtonInfoValue(RefPtr<FrameNode>& node, SecCompBase& buttonInfo, const SecCompType& scType,
    std::string& message, bool needQuerySmartEdgeState)
    asm("__wrap__ZN4OHOS3Ace2NG24SecurityComponentHandler19InitButtonInfoValueERNS0_6RefPtrINS1_9FrameNodeEEERNS_8Security17SecurityComponent11SecCompBaseERKNS8_11SecCompTypeERNSt3__h12basic_stringIcNSE_11char_traitsIcEENSE_9allocatorIcEEEEb");

SecurityComponentHandlerMock::SecurityComponentHandlerMock()
{
    g_handlerMock = this;
}

SecurityComponentHandlerMock::~SecurityComponentHandlerMock()
{
    if (g_handlerMock == this) {
        g_handlerMock = nullptr;
    }
}

bool SecurityComponentHandlerMock::CallRealInitButtonInfoValue(RefPtr<FrameNode>& node, SecCompBase& buttonInfo,
    const SecCompType& scType, std::string& message, bool needQuerySmartEdgeState)
{
    return RealInitButtonInfoValue(node, buttonInfo, scType, message, needQuerySmartEdgeState);
}

bool SecurityComponentHandlerMock::CallRealInitChildInfo(
    SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
{
    return RealInitChildInfo(buttonInfo, node, needQuerySmartEdgeState);
}

bool SecurityComponentHandlerMock::CallRealInitBaseInfo(
    SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
{
    return RealInitBaseInfo(buttonInfo, node, needQuerySmartEdgeState);
}

bool WrapInitButtonRect(SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
{
    if (g_handlerMock != nullptr) {
        return g_handlerMock->InitButtonRect(buttonInfo, node, needQuerySmartEdgeState);
    }
    return RealInitButtonRect(buttonInfo, node, needQuerySmartEdgeState);
}

bool WrapInitBaseInfo(SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
{
    if (g_handlerMock != nullptr) {
        return g_handlerMock->InitBaseInfo(buttonInfo, node, needQuerySmartEdgeState);
    }
    return RealInitBaseInfo(buttonInfo, node, needQuerySmartEdgeState);
}

bool WrapInitChildInfo(SecCompBase& buttonInfo, RefPtr<FrameNode>& node, bool needQuerySmartEdgeState)
{
    if (g_handlerMock != nullptr) {
        return g_handlerMock->InitChildInfo(buttonInfo, node, needQuerySmartEdgeState);
    }
    return RealInitChildInfo(buttonInfo, node, needQuerySmartEdgeState);
}

bool WrapInitButtonInfoValue(RefPtr<FrameNode>& node, SecCompBase& buttonInfo, const SecCompType& scType,
    std::string& message, bool needQuerySmartEdgeState)
{
    if (g_handlerMock != nullptr) {
        return g_handlerMock->InitButtonInfoValue(node, buttonInfo, scType, message, needQuerySmartEdgeState);
    }
    return RealInitButtonInfoValue(node, buttonInfo, scType, message, needQuerySmartEdgeState);
}
} // namespace OHOS::Ace::NG
