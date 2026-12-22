/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef TEST_MOCK_ADAPTER_MOCK_UI_SESSION_MANAGER_H
#define TEST_MOCK_ADAPTER_MOCK_UI_SESSION_MANAGER_H

#include "interfaces/inner_api/ui_session/ui_session_manager.h"
#include "interfaces/inner_api/ui_session/component_tree_query_type.h"

#include "gmock/gmock.h"

namespace OHOS::Ace {
class MockUiSessionManager : public UiSessionManager {
public:
    MockUiSessionManager() = default;
    ~MockUiSessionManager() override = default;

    MOCK_METHOD5(NotifySendCommandPatternWithResult,
        void(int32_t, const std::string&, const CommandResultCallback&, const SecurityAuthInfo&, int32_t));
    MOCK_METHOD4(SendCommandWithResult, void(const std::string&, const CommandResultCallback&,
        const SecurityAuthInfo&, int32_t));
    MOCK_METHOD2(MakeCommandResultCallback, CommandResultCallback(int32_t, uint64_t));
    MOCK_METHOD2(OnRouterChange, void(const std::string& path, const std::string& event));
    MOCK_METHOD0(GetSelectTextEventRegistered, bool());
    MOCK_METHOD2(ReportContentChangeEvent, void(ChangeType type, const std::string& simpleTree));
    MOCK_METHOD0(GetPageSceneRulesRegistered, bool());
    MOCK_METHOD((std::vector<std::pair<int32_t, std::string>>), GetPageSceneTextRuleSetJsons, (), (override));
    MOCK_METHOD((std::vector<std::pair<int32_t, std::string>>), GetPageSceneOnRegisterTextRuleJsons, (), (override));
    MOCK_METHOD0(NotifyPageSceneContentChanged, void());
    MOCK_METHOD0(FlushPageSceneNodeChanged, void());
    MOCK_METHOD0(FlushPendingSearchClicksIfStable, void());
    MOCK_METHOD0(GetComponentChangeEventRegistered, bool());
    MOCK_METHOD1(NeedComponentChangeTypeReporting, bool(uint32_t));
    MOCK_METHOD3(SendPageTextToAI, void(int32_t nodeId, const std::string& text, int64_t version));
    MOCK_METHOD1(GetPageTranslateText, int32_t(const std::string& request));
    MOCK_METHOD1(StartPageTranslate, int32_t(const std::string& request));
    MOCK_METHOD0(EndPageTranslate, void());
    MOCK_METHOD1(ResetPageTranslate, void(int32_t nodeId));
    MOCK_METHOD1(SendPageTranslateResult, void(const std::string& result));
    MOCK_METHOD2(GetCurrentAbilityLanguageInfo, int32_t(std::string&, std::string&));
    MOCK_METHOD2(SaveProcessId, void(std::string key, int32_t id));
    MOCK_METHOD2(GetInspectorTree, void(ParamConfig config, int32_t windowId));
    MOCK_METHOD2(GetVisibleInspectorTree, void(ParamConfig config, int32_t windowId));
    MOCK_METHOD1(ComponentTreeQuery, void(const ComponentTreeQueryRequest& request));
    MOCK_METHOD4(NotifySendCommandPattern,
        void(int32_t id, const std::string& command, const SecurityAuthInfo& securityAuth, int32_t windowId));
    MOCK_METHOD4(NotifySendCommandSyncPattern,
        int32_t(int32_t id, const std::string& command, const SecurityAuthInfo& securityAuth, int32_t windowId));
    MOCK_METHOD3(SendCommand,
        void(const std::string& command, const SecurityAuthInfo& securityAuth, int32_t windowId));
};
}
#endif
