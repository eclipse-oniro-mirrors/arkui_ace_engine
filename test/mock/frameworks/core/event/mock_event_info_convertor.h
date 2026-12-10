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

#ifndef TEST_MOCK_FRAMEWORKS_CORE_EVENT_MOCK_EVENT_INFO_CONVERTOR_H
#define TEST_MOCK_FRAMEWORKS_CORE_EVENT_MOCK_EVENT_INFO_CONVERTOR_H

// Test-side control point for the EventInfoConvertor mock defined in
// mock_event_info_convertor.cpp. The switch state is file-local to that
// translation unit and reachable only through the get/set pair: the default
// (false) keeps the stub behavior, tests must restore it in TearDown.
namespace OHOS::Ace::NG::MockEventInfoConvertor {
void SetMouse2TouchEventXcomponentAndWebOnly(bool enabled);
bool GetMouse2TouchEventXcomponentAndWebOnly();
} // namespace OHOS::Ace::NG::MockEventInfoConvertor

#endif // TEST_MOCK_FRAMEWORKS_CORE_EVENT_MOCK_EVENT_INFO_CONVERTOR_H
