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

#include <gmock/gmock.h>
#include "core/accessibility/accessibility_manager.h"

#include "gtest/gtest.h"

#define private public
#define protected public
#include "core/components_ng/pattern/web/web_pattern.h"
#include "core/components_ng/pattern/web/web_data_detector_adapter.h"
#include "core/components_ng/pattern/web/web_model_ng.h"
#include "core/components/web/resource/web_delegate.h"
#include "core/components_ng/pattern/text/text_model.h"
#include "core/components_ng/pattern/web/ani/web_model_static.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#undef protected
#undef private

#include <functional>

#include "base/json/json_util.h"
#include "core/components_ng/pattern/web/web_dom_document.h"
#include "test/unittest/core/pattern/web/mock_web_delegate.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
    void DialogTheme::Builder::ParseNewPattern(const RefPtr<ThemeConstants>& themeConstants,
        const RefPtr<DialogTheme>& theme) const{};
    void DialogTheme::Builder::ParsePattern(const RefPtr<ThemeConstants>& themeConstants,
        const RefPtr<DialogTheme>& theme) const{};
}

namespace OHOS::Ace::NG {
namespace {
RefPtr<WebPattern> g_webPattern = nullptr;
const std::string ALL_TEXT_DETECT_TYPES = "phoneNum,url,email,location,datetime";
}
class WebPatternTestNgPartOne : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void WebPatternTestNgPartOne::SetUpTestCase() {}
void WebPatternTestNgPartOne::TearDownTestCase() {}
void WebPatternTestNgPartOne::SetUp() {}

void WebPatternTestNgPartOne::TearDown()
{
    // The command-action knobs are process-global. Reset them here as well, so a case that aborts
    // through ASSERT_* cannot leak the deferred/pending action state into later cases.
    SetMockCommandActionDeferred(false);
    SetMockCommandActionResult(-1);
}

/**
 * @tc.name: InitSelectDataDetector_001
 * @tc.desc: InitSelectDataDetector.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, InitSelectDataDetector_001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    bool ret = webPattern->GetDataDetectorEnable();
    ASSERT_EQ(ret, false);
    webPattern->GetDataDetectorAdapter();
    webPattern->InitSelectDataDetector();
    TextDetectConfig config;
    webPattern->UpdateEnableSelectedDataDetector(true);
    webPattern->UpdateSelectedDataDetectorConfig(config);
    ret = webPattern->GetDataDetectorEnable();
    ASSERT_EQ(ret, false);
#endif
}

/**
 * @tc.name: SetSelectedDataDetectorConfig_001
 * @tc.desc: Test SetSelectedDataDetectorConfig with all branches.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, SetSelectedDataDetectorConfig_001, TestSize.Level0)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto adapter = AceType::MakeRefPtr<WebDataDetectorAdapter>(AceType::WeakClaim(AceType::RawPtr(g_webPattern)), 0);
    adapter->aiSupportStatus_ = AISupportStatus::SUPPORTED;

    adapter->SetSelectDataDetectorEnable(true);
    EXPECT_EQ(adapter->selectConfig_.enable, true);
    TextDetectConfig emptyConfig;
    emptyConfig.types = "";
    adapter->selectConfig_.useDDtypes = true;
    adapter->SetSelectedDataDetectorConfig(emptyConfig, false);
    EXPECT_FALSE(adapter->selectConfig_.useDDtypes);
    EXPECT_EQ(adapter->selectConfig_.types, ALL_TEXT_DETECT_TYPES);

    adapter->selectConfig_.useDDtypes = true;
    adapter->SetSelectedDataDetectorConfig(emptyConfig, true);
    EXPECT_TRUE(adapter->selectConfig_.useDDtypes);
    EXPECT_EQ(adapter->selectConfig_.types, ALL_TEXT_DETECT_TYPES);

    TextDetectConfig customConfig;
    customConfig.types = "email,location";
    adapter->selectConfig_.useDDtypes = true;
    adapter->SetSelectedDataDetectorConfig(customConfig, false);
    EXPECT_FALSE(adapter->selectConfig_.useDDtypes);
    EXPECT_EQ(adapter->selectConfig_.types, "email,location");

    customConfig.types = "phoneNum,url";
    adapter->selectConfig_.useDDtypes = true;
    adapter->SetSelectedDataDetectorConfig(customConfig, true);
    EXPECT_TRUE(adapter->selectConfig_.useDDtypes);
    EXPECT_EQ(adapter->selectConfig_.types, "phoneNum,url");
#endif
}

/**
 * @tc.name: GetSelectDataDetectorTypes_001
 * @tc.desc: Test GetSelectDataDetectorTypes with all branches.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, GetSelectDataDetectorTypes_001, TestSize.Level0)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto adapter = AceType::MakeRefPtr<WebDataDetectorAdapter>(AceType::WeakClaim(AceType::RawPtr(g_webPattern)), 0);
    adapter->aiSupportStatus_ = AISupportStatus::SUPPORTED;

    adapter->selectConfig_.enable = false;
    EXPECT_EQ(adapter->GetSelectDataDetectorTypes(), "");

    adapter->selectConfig_.enable = true;
    adapter->config_.enable = false;
    adapter->selectConfig_.types = "phoneNum,url";
    EXPECT_EQ(adapter->GetSelectDataDetectorTypes(), "phoneNum,url");

    adapter->selectConfig_.enable = true;
    adapter->config_.enable = true;
    adapter->selectConfig_.useDDtypes = false;
    adapter->selectConfig_.types = "phoneNum,url";
    EXPECT_EQ(adapter->GetSelectDataDetectorTypes(), "phoneNum,url");
    adapter->selectConfig_.useDDtypes = true;
#endif
}

/**
 * @tc.name: GetSelectDataDetectorTypes_002
 * @tc.desc: Test GetSelectDataDetectorTypes with different types input.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, GetSelectDataDetectorTypes_002, TestSize.Level0)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto adapter = AceType::MakeRefPtr<WebDataDetectorAdapter>(AceType::WeakClaim(AceType::RawPtr(g_webPattern)), 0);
    adapter->aiSupportStatus_ = AISupportStatus::SUPPORTED;

    adapter->config_.enable = true;
    adapter->selectConfig_.enable = true;
    adapter->selectConfig_.useDDtypes = true;
    adapter->config_.types = "email,location";
    EXPECT_EQ(adapter->GetSelectDataDetectorTypes(), "email,location");
    adapter->config_.types = "";
    EXPECT_EQ(adapter->GetSelectDataDetectorTypes(), ALL_TEXT_DETECT_TYPES);
#endif
}

/**
 * @tc.name: FilterAndMapTypes_001
 * @tc.desc: Test FilterAndMapTypes with multiple input scenarios in one test.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, FilterAndMapTypes_001, TestSize.Level0)
{
    std::string input1 = "";
    std::string expected1 = "";
    std::string result1 = WebDataDetectorAdapter::FilterAndMapTypes(input1);
    EXPECT_EQ(result1, expected1);

    std::string input2 = "phoneNum";
    std::string expected2 = "phoneNum";
    std::string result2 = WebDataDetectorAdapter::FilterAndMapTypes(input2);
    EXPECT_EQ(result2, expected2);

    std::string input3 = "invalidType";
    std::string expected3 = "";
    std::string result3 = WebDataDetectorAdapter::FilterAndMapTypes(input3);
    EXPECT_EQ(result3, expected3);

    std::string input4 = "phoneNum,phoneNum";
    std::string expected4 = "phoneNum";
    std::string result4 = WebDataDetectorAdapter::FilterAndMapTypes(input4);
    EXPECT_EQ(result4, expected4);

    std::string input5 = "phoneNum,url,email";
    std::string expected5 = "phoneNum,url,email";
    std::string result5 = WebDataDetectorAdapter::FilterAndMapTypes(input5);
    EXPECT_EQ(result5, expected5);
}

/**
 * @tc.name: SetEnableSelectedDataDetector001
 * @tc.desc: Test web_model_ng.cpp
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, SetEnableSelectedDataDetector001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    stack->Push(frameNode);

    auto webPattern = ViewStackProcessor::GetInstance()->GetMainFrameNodePattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    WebModelNG webModelNG;
    webModelNG.SetEnableSelectedDataDetector(true);
    EXPECT_TRUE(webPattern->GetOrCreateWebProperty()->CheckEnableSelectedDataDetector(true));
    webModelNG.SetEnableSelectedDataDetector(AccessibilityManager::RawPtr(frameNode), false);
    EXPECT_TRUE(webPattern->GetOrCreateWebProperty()->CheckEnableSelectedDataDetector(false));
#endif
}

/**
 * @tc.name: SetZoomControlAccess001
 * @tc.desc: Test web_model_ng.cpp
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, SetZoomControlAccess001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    stack->Push(frameNode);
    auto webPattern = ViewStackProcessor::GetInstance()->GetMainFrameNodePattern<WebPattern>();

    WebModelNG webModelNG;
    webModelNG.SetZoomControlAccess(true);
    EXPECT_EQ(webPattern->GetOrCreateWebProperty()->CheckZoomControlAccess(true), true);
    webModelNG.SetZoomControlAccess(false);
    EXPECT_EQ(webPattern->GetOrCreateWebProperty()->CheckZoomControlAccess(false), true);
#endif
}

/**
 * @tc.name: OnZoomControlAccessUpdate_001
 * @tc.desc: OnZoomControlAccessUpdate.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnZoomControlAccessUpdate_001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->OnZoomControlAccessUpdate(true);
#endif
}

/**
 * @tc.name: OnZoomControlAccessUpdate_002
 * @tc.desc: OnZoomControlAccessUpdate.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnZoomControlAccessUpdate_002, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->delegate_ = nullptr;
    webPattern->OnZoomControlAccessUpdate(true);
#endif
}


/**
 * @tc.name: OnStatusBarClick
 * @tc.desc: OnStatusBarClick.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnStatusBarClick, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->isBackToTopRunning_ = true;
    webPattern->OnStatusBarClick();
    EXPECT_TRUE(!webPattern->isBackToTopRunning_);
#endif
}

HWTEST_F(WebPatternTestNgPartOne, SendCommandStructuredResultBranches, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<WebPattern>();
    EXPECT_EQ(pattern->OnInjectionEventWithResult("{").errorType, CommandErrorType::INVALID_PARAM);
    EXPECT_EQ(pattern->OnInjectionEventWithResult(R"({"event_type":"unsupported"})").errorType,
        CommandErrorType::INVALID_COMMAND);
    EXPECT_EQ(pattern->OnInjectionEventWithResult(R"({"event_type":12})").errorType,
        CommandErrorType::INVALID_PARAM);
    pattern->delegate_ = nullptr;
    EXPECT_EQ(pattern->OnInjectionEventWithResult(R"({"event_type":"click","xpath":"/html/body"})").errorType,
        CommandErrorType::EXECUTE_FAIL);
    EXPECT_EQ(pattern->OnInjectionEventWithResult("[]").errorType, CommandErrorType::INVALID_PARAM);
    EXPECT_EQ(pattern->OnInjectionEventWithResult(R"([{"event_type":"unsupported"}])").errorType,
        CommandErrorType::INVALID_COMMAND);
}

namespace {
constexpr char ASYNC_CLICK_COMMAND[] = R"({"event_type":"click","XPath":"/html/body/div"})";
constexpr char ASYNC_INPUT_COPY_COMMAND[] = R"({"event_type":"inputCopy","XPath":"/html/body/input"})";
constexpr char NWE_SUCCESS_RESULT[] = R"({"code":10,"message":"command completed","data":{}})";

RefPtr<WebPattern> CreateWebPattern()
{
    auto* stack = ViewStackProcessor::GetInstance();
    if (!stack) {
        return nullptr;
    }
    auto nodeId = stack->ClaimNodeId();
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    if (!frameNode) {
        return nullptr;
    }
    stack->Push(frameNode);
    return frameNode->GetPattern<WebPattern>();
}

// Attaches a WebDelegate so the async command path can run; the command entry points of WebDelegate
// are substituted by mock_web_delegate.cpp, which is part of the shared web test sources.
void SetupDelegate(const RefPtr<WebPattern>& webPattern)
{
    if (!webPattern) {
        return;
    }
    auto pipelineContext = MockPipelineContext::GetCurrent();
    if (!pipelineContext) {
        return;
    }
    pipelineContext->SetupRootElement();
    auto context = AceType::WeakClaim(AceType::RawPtr(pipelineContext));
    auto delegate = AceType::MakeRefPtr<WebDelegate>(context, nullptr, "web", 0);
    webPattern->delegate_ = delegate;
}

struct AsyncCommandCapture {
    int32_t callCount = 0;
    CommandResult result;
    std::string details;
};

std::function<void(const CommandResult&, const std::string&)> RecordAsyncCommand(
    const std::shared_ptr<AsyncCommandCapture>& capture)
{
    return [capture](const CommandResult& result, const std::string& details) {
        capture->callCount++;
        capture->result = result;
        capture->details = details;
    };
}

// WebPattern::OnRecvCommandWithResultAsync returns whether the command was accepted: false for an
// empty callback and true for every dispatch path (web_pattern.cpp). The wrapper forwards that
// result so the EXPECT_TRUE assertions stay meaningful, while the observable behavior is checked
// through the callback captures.
bool RecvAsyncCommand(const RefPtr<WebPattern>& webPattern, const std::string& command,
    const std::function<void(const CommandResult&, const std::string&)>& callback)
{
    return webPattern->OnRecvCommandWithResultAsync(command, callback);
}

// Extracts the "code" field of the details JSON; -1 when the payload is absent or malformed.
int32_t GetCommandDetailsCode(const std::string& details)
{
    auto json = JsonUtil::ParseJsonString(details);
    if (!json || !json->IsObject()) {
        return -1;
    }
    auto code = json->GetValue("code");
    return code ? code->GetInt() : -1;
}

// This fixture does not prepare a pipeline context, while the async command cases need one so that
// SetupDelegate can attach a WebDelegate to the pattern.
struct ScopedMockPipeline {
    ScopedMockPipeline()
    {
        MockPipelineContext::SetUp();
    }
    ~ScopedMockPipeline()
    {
        auto stack = ViewStackProcessor::GetInstance();
        if (stack) {
            stack->ClearStack();
        }
        MockPipelineContext::TearDown();
    }
};
} // namespace

// Covers the 'if (!callback)' guard: an empty callback is rejected before any dispatch.

/**
 * @tc.name: OnRecvCommandWithResultAsyncNullCallback001
 * @tc.desc: Test OnRecvCommandWithResultAsync with a null callback.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncNullCallback001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    std::function<void(const CommandResult&, const std::string&)> emptyCallback;
    // An empty callback is rejected before any dispatch. This is the only path that returns false,
    // so assert it directly to keep the guard covered.
    EXPECT_FALSE(webPattern->OnRecvCommandWithResultAsync(ASYNC_CLICK_COMMAND, emptyCallback));
#endif
}

// Covers the malformed-JSON guard (JSON_IS_INVALID -> INVALID_PARAM, code 110).

/**
 * @tc.name: OnRecvCommandWithResultAsyncInvalidJson001
 * @tc.desc: Test OnRecvCommandWithResultAsync with an invalid json payload.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncInvalidJson001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    for (const char* command : { "not-a-json", "123" }) {
        auto capture = std::make_shared<AsyncCommandCapture>();
        EXPECT_TRUE(RecvAsyncCommand(webPattern, command, RecordAsyncCommand(capture)));
        ASSERT_EQ(capture->callCount, 1);
        EXPECT_FALSE(capture->result.success);
        EXPECT_EQ(capture->result.errorType, CommandErrorType::INVALID_PARAM);
        EXPECT_EQ(GetCommandDetailsCode(capture->details), 110);
    }

    // A pattern without a host still dispatches: the container scope falls back to the undefined id.
    auto barePattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(barePattern, nullptr);
    auto bareCapture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(barePattern, "not-a-json", RecordAsyncCommand(bareCapture)));
    EXPECT_EQ(bareCapture->callCount, 1);
#endif
}

// Covers the array command branches: empty array, non-object item, failing item and the path where
// every item succeeds.

/**
 * @tc.name: OnRecvCommandWithResultAsyncArrayPayloads001
 * @tc.desc: Test OnRecvCommandWithResultAsync with array payloads.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncArrayPayloads001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);

    auto emptyCapture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(webPattern, "[]", RecordAsyncCommand(emptyCapture)));
    ASSERT_EQ(emptyCapture->callCount, 1);
    EXPECT_FALSE(emptyCapture->result.success);
    EXPECT_EQ(emptyCapture->result.errorType, CommandErrorType::INVALID_PARAM);
    EXPECT_EQ(GetCommandDetailsCode(emptyCapture->details), 110);

    auto itemCapture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(webPattern, "[1]", RecordAsyncCommand(itemCapture)));
    ASSERT_EQ(itemCapture->callCount, 1);
    EXPECT_FALSE(itemCapture->result.success);
    EXPECT_EQ(itemCapture->result.errorType, CommandErrorType::INVALID_PARAM);
    EXPECT_EQ(GetCommandDetailsCode(itemCapture->details), 110);

    auto failCapture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(webPattern,
        R"([{"cmd":"no-event-type"}])", RecordAsyncCommand(failCapture)));
    ASSERT_EQ(failCapture->callCount, 1);
    EXPECT_FALSE(failCapture->result.success);
    EXPECT_EQ(GetCommandDetailsCode(failCapture->details), 111);

    SetupDelegate(webPattern);
    SetMockCommandActionDeferred(true);
    auto okCapture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(webPattern,
        R"([{"event_type":"inputCopy","XPath":"/html/body/input"}])", RecordAsyncCommand(okCapture)));
    ASSERT_EQ(okCapture->callCount, 1);
    EXPECT_TRUE(okCapture->result.success);
    EXPECT_EQ(GetCommandDetailsCode(okCapture->details), 10);
    SetMockCommandActionDeferred(false);
#endif
}

// Covers the 'cmd' shortcut branch: click/ShowCornerMark bypass the event_type routing and the
// success details stay empty.

/**
 * @tc.name: OnRecvCommandWithResultAsyncShortcutCommands001
 * @tc.desc: Test the shortcut command dispatch of OnRecvCommandWithResultAsync.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncShortcutCommands001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    for (const char* command : { R"({"cmd":"click"})", R"({"cmd":"ShowCornerMark"})" }) {
        auto capture = std::make_shared<AsyncCommandCapture>();
        EXPECT_TRUE(RecvAsyncCommand(webPattern, command, RecordAsyncCommand(capture)));
        ASSERT_EQ(capture->callCount, 1);
        EXPECT_TRUE(capture->details.empty());
    }
#endif
}

// Covers the event_type validation branches: duplicated keys, missing/non-string event_type, the
// non-async event types routed through the injection-event path, and the UNKNOWN branch that maps
// to INVALID_COMMAND with the FAILED web code.

/**
 * @tc.name: OnRecvCommandWithResultAsyncEventTypeValidation001
 * @tc.desc: Test the event_type validation of OnRecvCommandWithResultAsync.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncEventTypeValidation001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);

    auto dupCapture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(webPattern,
        R"({"event_type":"click","event_type":"scroll"})", RecordAsyncCommand(dupCapture)));
    ASSERT_EQ(dupCapture->callCount, 1);
    EXPECT_FALSE(dupCapture->result.success);
    EXPECT_EQ(dupCapture->result.errorType, CommandErrorType::INVALID_PARAM);
    EXPECT_EQ(GetCommandDetailsCode(dupCapture->details), 110);

    for (const char* command : { R"({"cmd":"no-event-type"})", R"({"event_type":5})", R"({"command":5})" }) {
        auto capture = std::make_shared<AsyncCommandCapture>();
        EXPECT_TRUE(RecvAsyncCommand(webPattern, command, RecordAsyncCommand(capture)));
        ASSERT_EQ(capture->callCount, 1);
        EXPECT_FALSE(capture->result.success);
        EXPECT_EQ(GetCommandDetailsCode(capture->details), 111);
    }

    auto selectCapture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(webPattern,
        R"({"event_type":"select","xpath":"/html/body/select","value":["option"]})",
        RecordAsyncCommand(selectCapture)));
    ASSERT_EQ(selectCapture->callCount, 1);
    EXPECT_FALSE(selectCapture->details.empty());

    auto unknownCapture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(webPattern,
        R"({"event_type":"no-such-event"})", RecordAsyncCommand(unknownCapture)));
    ASSERT_EQ(unknownCapture->callCount, 1);
    EXPECT_FALSE(unknownCapture->result.success);
    EXPECT_EQ(unknownCapture->result.errorType, CommandErrorType::INVALID_COMMAND);
    EXPECT_EQ(GetCommandDetailsCode(unknownCapture->details), 11);
#endif
}

// Covers the successful NWeb round trip: the callback stays idle until NWeb reports back, the
// completed flag suppresses a late second result.

/**
 * @tc.name: OnRecvCommandWithResultAsyncDeferredCompletion001
 * @tc.desc: Test the deferred result completion of OnRecvCommandWithResultAsync.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncDeferredCompletion001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    SetMockCommandActionDeferred(true);
    auto capture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(webPattern, ASYNC_CLICK_COMMAND, RecordAsyncCommand(capture)));
    EXPECT_EQ(capture->callCount, 0);

    CompleteMockCommandAction(NWE_SUCCESS_RESULT);
    ASSERT_EQ(capture->callCount, 1);
    EXPECT_TRUE(capture->result.success);
    EXPECT_EQ(GetCommandDetailsCode(capture->details), 10);

    CompleteMockCommandAction(R"({"code":131,"message":"Element not found by XPath.","data":{}})");
    EXPECT_EQ(capture->callCount, 1);
    SetMockCommandActionDeferred(false);
#endif
}

// Covers the NWeb error code mapping of the async result.

/**
 * @tc.name: OnRecvCommandWithResultAsyncDeferredErrorMapping001
 * @tc.desc: Test the error mapping of deferred results in OnRecvCommandWithResultAsync.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncDeferredErrorMapping001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    struct MappingCase {
        const char* nwebResult;
        CommandErrorType errorType;
        int32_t code;
    };
    const MappingCase cases[] = {
        { R"({"code":131,"message":"Element not found by XPath.","data":{}})", CommandErrorType::NODE_NOT_FOUND, 131 },
        { R"({"code":11,"message":"Web command execution failed.","data":{}})",
            CommandErrorType::INVALID_COMMAND, 11 },
        { R"({"code":112,"message":"json event message is error","data":{}})", CommandErrorType::INVALID_PARAM, 112 },
        { R"({"code":130,"message":"command execution timed out","data":{}})", CommandErrorType::EXECUTE_FAIL, 130 },
        { R"({"code":103,"message":"Pipeline context is unavailable.","data":{}})",
            CommandErrorType::EXECUTE_FAIL, 103 },
    };
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    for (const auto& item : cases) {
        SetMockCommandActionDeferred(true);
        auto capture = std::make_shared<AsyncCommandCapture>();
        EXPECT_TRUE(RecvAsyncCommand(webPattern, ASYNC_CLICK_COMMAND, RecordAsyncCommand(capture)));
        CompleteMockCommandAction(item.nwebResult);
        ASSERT_EQ(capture->callCount, 1);
        EXPECT_FALSE(capture->result.success);
        EXPECT_EQ(capture->result.errorType, item.errorType);
        EXPECT_EQ(GetCommandDetailsCode(capture->details), item.code);
    }
    SetMockCommandActionDeferred(false);
#endif
}

// Covers the malformed / incomplete NWeb result branches of ConvertNWebCommandResult.

/**
 * @tc.name: OnRecvCommandWithResultAsyncDeferredInvalidPayload001
 * @tc.desc: Test deferred results with invalid payloads in OnRecvCommandWithResultAsync.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncDeferredInvalidPayload001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    const char* results[] = {
        "not-a-json",
        "[1,2]",
        R"({"message":"done","data":{}})",
        R"({"code":10})",
        R"({"code":"10","message":"done","data":{}})",
        R"({"code":10,"message":1,"data":{}})",
        R"({"code":10,"message":"done"})",
        R"({"code":10,"message":"done","data":[]})",
    };
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    for (const char* nwebResult : results) {
        SetMockCommandActionDeferred(true);
        auto capture = std::make_shared<AsyncCommandCapture>();
        EXPECT_TRUE(RecvAsyncCommand(webPattern, ASYNC_CLICK_COMMAND, RecordAsyncCommand(capture)));
        CompleteMockCommandAction(nwebResult);
        ASSERT_EQ(capture->callCount, 1);
        EXPECT_FALSE(capture->result.success);
        EXPECT_EQ(capture->result.errorType, CommandErrorType::EXECUTE_FAIL);
        EXPECT_FALSE(capture->result.errorMessage.empty());
    }
    SetMockCommandActionDeferred(false);
#endif
}

// Covers the dispatch-failure branch: the delegate rejects the command, the web result code is
// forwarded to the callback together with its message.

/**
 * @tc.name: OnRecvCommandWithResultAsyncDispatchFailure001
 * @tc.desc: Test the dispatch failure mapping of OnRecvCommandWithResultAsync.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncDispatchFailure001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    SetMockCommandActionDeferred(false);
    auto capture = std::make_shared<AsyncCommandCapture>();
    EXPECT_TRUE(RecvAsyncCommand(webPattern, ASYNC_CLICK_COMMAND, RecordAsyncCommand(capture)));
    ASSERT_EQ(capture->callCount, 1);
    EXPECT_FALSE(capture->result.success);
    EXPECT_EQ(capture->result.errorType, CommandErrorType::EXECUTE_FAIL);
    EXPECT_FALSE(capture->result.errorMessage.empty());
    EXPECT_EQ(GetCommandDetailsCode(capture->details), -1);
#endif
}

// Covers the branch where the pattern is released before NWeb reports back: the weak claim cannot
// be upgraded and the callback receives DELEGATE_NULL.

/**
 * @tc.name: OnRecvCommandWithResultAsyncPatternReleased001
 * @tc.desc: Test OnRecvCommandWithResultAsync after the pattern is released.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncPatternReleased001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto capture = std::make_shared<AsyncCommandCapture>();
    {
        auto webPattern = AceType::MakeRefPtr<WebPattern>();
        ASSERT_NE(webPattern, nullptr);
        SetupDelegate(webPattern);
        SetMockCommandActionDeferred(true);
        EXPECT_TRUE(RecvAsyncCommand(webPattern, ASYNC_CLICK_COMMAND, RecordAsyncCommand(capture)));
    }
    CompleteMockCommandAction(NWE_SUCCESS_RESULT);
    ASSERT_EQ(capture->callCount, 1);
    EXPECT_FALSE(capture->result.success);
    EXPECT_EQ(capture->result.errorType, CommandErrorType::EXECUTE_FAIL);
    EXPECT_EQ(GetCommandDetailsCode(capture->details), 102);
    SetMockCommandActionDeferred(false);
#endif
}

// Covers the callback-aware overload of ExecuteClickScrollCommand.

/**
 * @tc.name: ExecuteClickScrollCommandWithCallback001
 * @tc.desc: Test ExecuteClickScrollCommand with a result callback.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, ExecuteClickScrollCommandWithCallback001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    SetMockCommandActionDeferred(true);
    std::string nwebResult;
    auto comJson = JsonUtil::ParseJsonString(ASYNC_CLICK_COMMAND);
    ASSERT_NE(comJson, nullptr);
    EXPECT_EQ(webPattern->ExecuteClickScrollCommand(comJson, "click",
        [&nwebResult](const std::string& result) { nwebResult = result; }),
        static_cast<int>(WebCommandResult::SUCCESS));
    EXPECT_TRUE(nwebResult.empty());
    CompleteMockCommandAction(NWE_SUCCESS_RESULT);
    EXPECT_EQ(nwebResult, NWE_SUCCESS_RESULT);
    SetMockCommandActionDeferred(false);
#endif
}

// Covers the callback-aware overload of ExecuteInputMethodCommand.

/**
 * @tc.name: ExecuteInputMethodCommandWithCallback001
 * @tc.desc: Test ExecuteInputMethodCommand with a result callback.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, ExecuteInputMethodCommandWithCallback001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    SetMockCommandActionDeferred(true);
    std::string nwebResult;
    auto comJson = JsonUtil::ParseJsonString(ASYNC_INPUT_COPY_COMMAND);
    ASSERT_NE(comJson, nullptr);
    EXPECT_EQ(webPattern->ExecuteInputMethodCommand(comJson, "inputCopy",
        [&nwebResult](const std::string& result) { nwebResult = result; }),
        static_cast<int>(WebCommandResult::SUCCESS));
    EXPECT_TRUE(nwebResult.empty());
    CompleteMockCommandAction(NWE_SUCCESS_RESULT);
    EXPECT_EQ(nwebResult, NWE_SUCCESS_RESULT);
    SetMockCommandActionDeferred(false);
#endif
}

// Covers the HighlightSpecifiedContent guards: no DOM document and no agent manager both return
// before the command is built.

/**
 * @tc.name: HighlightSpecifiedContentGuardBranches001
 * @tc.desc: Test the guard branches of HighlightSpecifiedContent.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, HighlightSpecifiedContentGuardBranches001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    // The constructor always creates a WebDomDocument, so the "no document" guard is only
    // reachable after the document is explicitly released.
    webPattern->webDomDocument_ = nullptr;
    webPattern->HighlightSpecifiedContent("content", {"1"}, "{}");
    EXPECT_EQ(webPattern->webDomDocument_, nullptr);

    webPattern->webDomDocument_ = AceType::MakeRefPtr<WebDomDocument>();
    webPattern->HighlightSpecifiedContent("content", {"1"}, "{}");
    EXPECT_NE(webPattern->webDomDocument_, nullptr);
#endif
}

namespace {
// Restores the configurable mock command result even when an assertion aborts the test early.
struct MockCommandActionResultReset {
    ~MockCommandActionResultReset()
    {
        SetMockCommandActionResult(-1);
    }
};
} // namespace

namespace {
// Every code that WebCommandResultMessage maps, with the classification that ConvertWebCommandResult
// takes for it. Codes produced by the click/scroll and inputMethod builders (web_command_wrapper.cpp)
// or by the delegate return (web_delegate.cpp:5315) reach the table through the normal path; codes
// whose only producer lives outside this UT target are delivered at the delegate boundary. Code 10
// (SUCCESS) needs no label of its own, because every caller runs after the SUCCESS early-return
// (web_pattern.cpp:11153) or behind the result != SUCCESS guard of ExecuteNWebCommandWithResultAsync.
struct CommandResultCodeCase {
    int32_t code;
    CommandErrorType errorType;
};
[[maybe_unused]] const CommandResultCodeCase K_WEB_COMMAND_RESULT_CODES[] = {
    { static_cast<int32_t>(WebCommandResult::FAILED), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::CONTEXT_NULL), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::TASK_EXECUTOR_NULL), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::ELEMENT_NOT_FOUND), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::WEB_NWEB_NULL), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::INPUT_EVENT_TYPE_MISMATCH), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_EVENT_TYPE), CommandErrorType::INVALID_COMMAND },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_XPATH), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_DURATION), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_VALUE_ERROR_ALIGN), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_OFFSET), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_CONTENT), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_INDEX), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_INDEX_DURATION), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_NO_NEED_KEYBOARD), CommandErrorType::INVALID_PARAM },
    // Remaining reachable codes. The input/select/gesture validators run behind
    // WebDelegate::GetNWebCommandActionManager(), which the shared web mock returns as nullptr, so
    // those codes are delivered at the delegate boundary where the wrapper codes also arrive.
    { static_cast<int32_t>(WebCommandResult::JSON_IS_INVALID), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_MISSING_EVENT_TYPE), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_MISSING_XPATH), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_MISSING_DURATION), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_MISSING_ALIGN), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_ALIGN), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_MISSING_OFFSET), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::WEB_EXECUTE_TIMEOUT), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::PAGE_NOT_READY), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_INPUT_XPATH), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_INPUT_VALUE), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_SELECT_XPATH), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_SELECT_OPTIONS), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_GESTURE_X), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_GESTURE_Y), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_GESTURE_DISTANCE), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_GESTURE_SCALE), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_GESTURE_COORDINATES), CommandErrorType::INVALID_PARAM },
    // Codes that no production path emits today. The message table still has to map every enum
    // value, so they are injected at the delegate boundary as well; the classification below is
    // the one taken by the restored ConvertWebCommandResult.
    { static_cast<int32_t>(WebCommandResult::JSON_VALUE_ERROR_EVENT_TYPE), CommandErrorType::INVALID_COMMAND },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_PARAM), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::ELEMENT_TYPE_MISMATCH), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::INPUT_TYPE_INVALID), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::INPUT_VALUE_FORMAT_INVALID), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::SELECT_INDEX_OUT_OF_RANGE), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::SELECT_VALUE_NOT_FOUND), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::SELECT_NOT_MULTIPLE), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::SELECT_OPTION_DISABLED), CommandErrorType::EXECUTE_FAIL },
    { static_cast<int32_t>(WebCommandResult::SELECT_EMPTY_OPTIONS), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_GESTURE_DURATION), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_GESTURE_TAP_COUNT), CommandErrorType::INVALID_PARAM },
    { static_cast<int32_t>(WebCommandResult::JSON_INVALID_GESTURE_SPEED), CommandErrorType::INVALID_PARAM },
};

// Event types dispatched by SendCommandToNWeb that no other case reaches, with the code that the sync
// path reports for each. The input-date family and the gesture family stop at the command-action
// manager guard, the input-method family reports its own validation code, and inputCut/inputCopy have
// no validation at all, so they reach the delegate and report its result.
struct SyncDispatchCase {
    const char* command;
    int32_t code;
};
[[maybe_unused]] const SyncDispatchCase K_SYNC_DISPATCH_CASES[] = {
    { R"({"event_type":"input-datetime-local","XPath":"/a","value":"1"})",
        static_cast<int32_t>(WebCommandResult::FAILED) },
    { R"({"event_type":"input-month","XPath":"/a","value":"1"})", static_cast<int32_t>(WebCommandResult::FAILED) },
    { R"({"event_type":"input-time","XPath":"/a","value":"1"})", static_cast<int32_t>(WebCommandResult::FAILED) },
    { R"({"event_type":"input-week","XPath":"/a","value":"1"})", static_cast<int32_t>(WebCommandResult::FAILED) },
    { R"({"event_type":"inputInsert"})", static_cast<int32_t>(WebCommandResult::JSON_INVALID_CONTENT) },
    { R"({"event_type":"inputModify"})", static_cast<int32_t>(WebCommandResult::JSON_INVALID_CONTENT) },
    { R"({"event_type":"inputSelect"})", static_cast<int32_t>(WebCommandResult::JSON_INVALID_INDEX) },
    { R"({"event_type":"inputCut","XPath":"/a"})", static_cast<int32_t>(WebCommandResult::SUCCESS) },
    { R"({"event_type":"inputCopy","XPath":"/a"})", static_cast<int32_t>(WebCommandResult::SUCCESS) },
    { R"({"event_type":"inputFocus"})", static_cast<int32_t>(WebCommandResult::JSON_INVALID_XPATH) },
    { R"({"event_type":"inputSetCursor"})", static_cast<int32_t>(WebCommandResult::JSON_INVALID_INDEX) },
    { R"({"event_type":"scrollGesture","x":1,"y":1,"xDistance":1,"yDistance":1})",
        static_cast<int32_t>(WebCommandResult::FAILED) },
    { R"({"event_type":"pinch","x":1,"y":1,"scale":1})", static_cast<int32_t>(WebCommandResult::FAILED) },
    { R"({"event_type":"longPress","x":1,"y":1})", static_cast<int32_t>(WebCommandResult::FAILED) },
};
} // namespace

// Drives every result code that WebCommandResultMessage maps, so both the message table and the
// ConvertWebCommandResult classification are exercised for each case label.

/**
 * @tc.name: WebCommandResultMessageCoverage001
 * @tc.desc: Test the message table and the classification of every command result code.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, WebCommandResultMessageCoverage001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    MockCommandActionResultReset resetGuard;
    // The result is reported synchronously by the delegate stub, so the deferred mode must be off.
    SetMockCommandActionDeferred(false);
    for (const auto& item : K_WEB_COMMAND_RESULT_CODES) {
        SetMockCommandActionResult(item.code);
        auto capture = std::make_shared<AsyncCommandCapture>();
        EXPECT_TRUE(RecvAsyncCommand(webPattern, ASYNC_CLICK_COMMAND, RecordAsyncCommand(capture)))
            << item.code;
        ASSERT_EQ(capture->callCount, 1) << item.code;
        EXPECT_FALSE(capture->result.success) << item.code;
        EXPECT_EQ(capture->result.errorType, item.errorType) << item.code;
        EXPECT_FALSE(capture->result.errorMessage.empty()) << item.code;
        EXPECT_EQ(GetCommandDetailsCode(capture->details), item.code) << item.code;
    }
    SetMockCommandActionResult(-1);
#endif
}

// Covers the batch-command branch of ExecuteInjectionEventWithDetails: "inputAutoFill" skips the
// event_type requirement and is dispatched to the auto-fill handler instead.

/**
 * @tc.name: OnRecvCommandWithResultAsyncBatchCommand001
 * @tc.desc: Test the batch command path of OnRecvCommandWithResultAsync.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncBatchCommand001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    for (int32_t pass = 0; pass < 2; ++pass) {
        if (pass == 1) {
            SetupDelegate(webPattern);
        }
        auto capture = std::make_shared<AsyncCommandCapture>();
        EXPECT_TRUE(RecvAsyncCommand(webPattern,
            R"({"command":"inputAutoFill","params":{"items":[]}})", RecordAsyncCommand(capture)));
        ASSERT_EQ(capture->callCount, 1);
        EXPECT_FALSE(capture->details.empty());
        EXPECT_NE(GetCommandDetailsCode(capture->details), -1);
    }
#endif
}

// Covers the click/scroll parameter validation codes with real payloads: every command below is
// rejected by WebCommandWrapper::ValidateClickParameters / ValidateScrollParameters before the
// delegate is called, and the code travels through ExecuteInjectionEventWithDetails into the
// result-message table.

/**
 * @tc.name: SyncClickScrollValidationCodes001
 * @tc.desc: Test the click and scroll validation codes of SendCommandToNWeb.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, SyncClickScrollValidationCodes001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    struct ValidationCase {
        const char* command;
        int32_t code;
    };
    // NodeObject::GetValue never returns nullptr for a missing key, so the missing-field cases
    // report the JSON_INVALID_* codes instead of the JSON_MISSING_* codes.
    // The codes below are written as the wire values of WebCommandResult (web_delegate.h) rather
    // than as enum names on purpose: this case is the only anchor for 115/117/119/120/122, so a
    // renumbering of the enum fails here.
    const ValidationCase cases[] = {
        { R"({"event_type":"click"})", 115 },                                          // XPath missing
        { R"({"event_type":"click","XPath":5})", 115 },                                // XPath not a string
        { R"({"event_type":"scroll","XPath":"/html/body"})", 117 },                    // duration missing
        { R"({"event_type":"scroll","XPath":"/html/body","duration":"x"})", 117 },     // duration not a number
        { R"({"event_type":"scroll","XPath":"/html/body","duration":100})", 119 },     // align missing
        { R"({"event_type":"scroll","XPath":"/html/body","duration":100,"align":5})", 119 },
        { R"({"event_type":"scroll","XPath":"/html/body","duration":100,"align":"middle"})", 120 },
        { R"({"event_type":"scroll","XPath":"/html/body","duration":100,"align":"top"})", 122 },
        { R"({"event_type":"scroll","XPath":"/html/body","duration":100,"align":"top","offset":"x"})", 122 },
    };
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    for (const auto& item : cases) {
        EXPECT_EQ(webPattern->OnInjectionEvent(item.command), item.code) << item.command;
        EXPECT_EQ(webPattern->OnInjectionEventWithResult(item.command).errorType,
            CommandErrorType::INVALID_PARAM) << item.command;
    }
#endif
}

// Covers the input-method branch of the async kind chain: each input* event type takes a different
// path and the parameter validation of each one reports its own code through the callback.

/**
 * @tc.name: OnRecvCommandWithResultAsyncInputMethodChain001
 * @tc.desc: Test the input method command chain of OnRecvCommandWithResultAsync.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, OnRecvCommandWithResultAsyncInputMethodChain001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    struct InputMethodCase {
        const char* command;
        int32_t code;
    };
    // Same wire-value anchoring as SyncClickScrollValidationCodes001: 230-233 are pinned here as
    // well as by the dedicated WebCommandResult_InputMethodErrorCodes_0100 case.
    const InputMethodCase cases[] = {
        { R"({"event_type":"inputInsert"})", 230 },                                       // content missing
        { R"({"event_type":"inputInsert","content":"text"})", 231 },                      // index missing
        { R"({"event_type":"inputModify"})", 230 },                                       // content missing
        { R"({"event_type":"inputSelect","start_index":2,"finish_index":2})", 232 },      // start >= finish
        { R"({"event_type":"inputFocus"})", 115 },                                        // XPath missing
        { R"({"event_type":"inputFocus","XPath":"/html/body/input","no_need_keyboard":5})", 233 },
        { R"({"event_type":"inputSetCursor"})", 231 },                                    // index missing
    };
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    for (const auto& item : cases) {
        auto capture = std::make_shared<AsyncCommandCapture>();
        EXPECT_TRUE(RecvAsyncCommand(webPattern, item.command, RecordAsyncCommand(capture)))
            << item.command;
        ASSERT_EQ(capture->callCount, 1) << item.command;
        EXPECT_FALSE(capture->result.success) << item.command;
        EXPECT_EQ(capture->result.errorType, CommandErrorType::INVALID_PARAM) << item.command;
        EXPECT_EQ(GetCommandDetailsCode(capture->details), item.code) << item.command;
    }

    // inputCut / inputCopy have no parameter validation, so they reach the delegate-null guard.
    for (const char* command : { R"({"event_type":"inputCut","XPath":"/html/body/input"})",
             R"({"event_type":"inputCopy","XPath":"/html/body/input"})" }) {
        auto capture = std::make_shared<AsyncCommandCapture>();
        EXPECT_TRUE(RecvAsyncCommand(webPattern, command, RecordAsyncCommand(capture)));
        ASSERT_EQ(capture->callCount, 1) << command;
        EXPECT_FALSE(capture->result.success) << command;
        EXPECT_EQ(capture->result.errorType, CommandErrorType::EXECUTE_FAIL) << command;
        EXPECT_EQ(GetCommandDetailsCode(capture->details), 102) << command;
    }
#endif
}

// Covers the delegate / command-action-manager guards of the synchronous dispatchers and the
// callback-less overloads: the shared mock returns no command action manager, so the input, select,
// gesture and auto-fill dispatchers stop at that guard.

/**
 * @tc.name: SyncCommandDispatchGuards001
 * @tc.desc: Test the dispatcher guards of the synchronous command path.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, SyncCommandDispatchGuards001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    MockCommandActionResultReset resetGuard;
    // Every expectation below depends on the delegate stub reporting the code synchronously.
    SetMockCommandActionDeferred(false);
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);

    // Without a delegate every dispatcher reports DELEGATE_NULL before touching the manager.
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":"input-date","XPath":"/a","value":"1"})"), 102);
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":"select","XPath":"/a","value":["1"]})"), 102);
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":"tap","x":1,"y":1})"), 102);
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"command":"inputAutoFill","params":{"items":[]}})"), 102);

    // With a delegate but no command action manager the dispatchers stop at the manager guard.
    // The auto-fill dispatcher is the exception: its manager guard reports WEB_NWEB_NULL.
    SetupDelegate(webPattern);
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":"select","XPath":"/a","value":["1"]})"), 11);
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":"tap","x":1,"y":1})"), 11);
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":"input-date","XPath":"/a","value":"1"})"), 11);
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"command":"inputAutoFill","params":{"items":[]}})"),
        static_cast<int>(WebCommandResult::WEB_NWEB_NULL));

    // The callback-less overload of ExecuteInputMethodCommand takes the log-only callback branch and
    // returns the delegate result unchanged; the mock delegate reports its default result.
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":"inputCopy","XPath":"/html/body/input"})"), -1);

    // The callback-less overload of ExecuteClickScrollCommand logs the result and reports the
    // element-not-found and general failure codes returned by the delegate.
    SetMockCommandActionResult(131);
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":"click","XPath":"/html/body/div"})"), 131);
    SetMockCommandActionResult(11);
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":"click","XPath":"/html/body/div"})"), 11);

#endif
}

// The event_type guard of SendCommandToNWeb distinguishes a missing field from a wrong type.

/**
 * @tc.name: SyncEventTypeValidation001
 * @tc.desc: Test the event_type field validation of SendCommandToNWeb.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, SyncEventTypeValidation001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    // NodeObject::GetValue never returns nullptr for a missing key, so a missing event_type is
    // reported as JSON_INVALID_EVENT_TYPE instead of JSON_MISSING_EVENT_TYPE.
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"cmd":"no-event-type"})"),
        static_cast<int>(WebCommandResult::JSON_INVALID_EVENT_TYPE));
    EXPECT_EQ(webPattern->OnInjectionEvent(R"({"event_type":5})"), 112);
#endif
}

// Code 10 keeps its success meaning: the positive path reports success and builds the success
// message instead of looking up the result-message table (web_pattern.cpp:11268-11273).

/**
 * @tc.name: SyncCommandSuccessPath001
 * @tc.desc: Test the success path of the synchronous command dispatch.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, SyncCommandSuccessPath001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    MockCommandActionResultReset resetGuard;
    SetMockCommandActionDeferred(false);
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    SetMockCommandActionResult(10);
    auto successResult =
        webPattern->OnInjectionEventWithResult(R"({"event_type":"click","XPath":"/html/body/div"})");
    EXPECT_TRUE(successResult.success);
#endif
}

// Covers the remaining event-type dispatch labels of SendCommandToNWeb; the payloads and their
// expected codes live in K_SYNC_DISPATCH_CASES.

/**
 * @tc.name: SyncEventTypeDispatchLabels001
 * @tc.desc: Test the remaining event type dispatch labels of SendCommandToNWeb.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternTestNgPartOne, SyncEventTypeDispatchLabels001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    ScopedMockPipeline pipelineGuard;
    MockCommandActionResultReset resetGuard;
    // The codes below are reported by the delegate stub, so the deferred mode must be off.
    SetMockCommandActionDeferred(false);
    auto webPattern = CreateWebPattern();
    ASSERT_NE(webPattern, nullptr);
    SetupDelegate(webPattern);
    SetMockCommandActionResult(10);
    for (const auto& item : K_SYNC_DISPATCH_CASES) {
        EXPECT_EQ(webPattern->OnInjectionEvent(item.command), item.code) << item.command;
    }
#endif
}

}
