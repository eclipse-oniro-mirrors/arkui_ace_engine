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

#ifndef FOUNDATION_ACE_TEST_UNITTEST_CORE_PATTERN_SECURITY_COMPONENT_MOCK_SECURITY_COMPONENT_HANDLER_MOCK_H
#define FOUNDATION_ACE_TEST_UNITTEST_CORE_PATTERN_SECURITY_COMPONENT_MOCK_SECURITY_COMPONENT_HANDLER_MOCK_H

#include <string>

#include "gmock/gmock.h"

#include "core/components_ng/pattern/security_component/security_component_handler.h"

namespace OHOS::Ace::NG {
class SecurityComponentHandlerMock {
public:
    SecurityComponentHandlerMock();
    ~SecurityComponentHandlerMock();

    MOCK_METHOD(bool, InitButtonRect,
        (Security::SecurityComponent::SecCompBase&, RefPtr<FrameNode>&, bool));
    MOCK_METHOD(bool, InitBaseInfo,
        (Security::SecurityComponent::SecCompBase&, RefPtr<FrameNode>&, bool));
    MOCK_METHOD(bool, InitChildInfo,
        (Security::SecurityComponent::SecCompBase&, RefPtr<FrameNode>&, bool));
    MOCK_METHOD(bool, InitButtonInfoValue,
        (RefPtr<FrameNode>&, Security::SecurityComponent::SecCompBase&,
            const Security::SecurityComponent::SecCompType&, std::string&, bool));

    static bool CallRealInitButtonInfoValue(RefPtr<FrameNode>& node,
        Security::SecurityComponent::SecCompBase& buttonInfo,
        const Security::SecurityComponent::SecCompType& scType, std::string& message,
        bool needQuerySmartEdgeState = false);
    static bool CallRealInitChildInfo(Security::SecurityComponent::SecCompBase& buttonInfo,
        RefPtr<FrameNode>& node, bool needQuerySmartEdgeState = false);
    static bool CallRealInitBaseInfo(Security::SecurityComponent::SecCompBase& buttonInfo,
        RefPtr<FrameNode>& node, bool needQuerySmartEdgeState = false);
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_TEST_UNITTEST_CORE_PATTERN_SECURITY_COMPONENT_MOCK_SECURITY_COMPONENT_HANDLER_MOCK_H
