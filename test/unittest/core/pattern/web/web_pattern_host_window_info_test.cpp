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

#include <gmock/gmock.h>

#include "gtest/gtest.h"

#include "base/memory/ace_type.h"

// clang-format off
#define private public
#define protected public
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/pattern/web/web_pattern.h"
#undef protected
#undef private
// clang-format on

#include "mock_nweb_for_window_info.h"
#include "mock_web_delegate.h"

#include "core/components/web/resource/web_delegate.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline_ng/pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr uint32_t TEST_HOST_WINDOW_ID = 117;
constexpr uint32_t TEST_FOCUS_WINDOW_ID = 217;

// Container callback redirecting Container::GetContainer to a controllable MockContainer.
RefPtr<MockContainer> g_hostWindowInfoContainer = nullptr;
RefPtr<Container> HostWindowInfoGetContainer(int32_t containerId)
{
    return g_hostWindowInfoContainer;
}
} // namespace

class WebPatternHostWindowInfoTest : public testing::Test {
public:
    static void SetUpTestCase() {}
    static void TearDownTestCase()
    {
        MockPipelineContext::TearDown();
    }
    void SetUp() override
    {
        MockPipelineContext::SetUp();
        auto* stack = ViewStackProcessor::GetInstance();
        ASSERT_NE(stack, nullptr);
        auto nodeId = stack->ClaimNodeId();
        frameNode_ = FrameNode::GetOrCreateFrameNode(
            V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
        stack->Push(frameNode_);
        webPattern_ = frameNode_->GetPattern<WebPattern>();
        ASSERT_NE(webPattern_, nullptr);
        webPattern_->hostWindowInfoCallbackId_ = -1;
        webPattern_->lastSyncedHostWindowId_ = 0;
        webPattern_->lastSyncedFocusWindowId_ = 0;
        webPattern_->delegate_ = nullptr;
        ResetMockNWeb();
    }
    void TearDown() override
    {
        ResetMockNWeb();
        MockContainer::SetGetContainerCallback(nullptr);
        g_hostWindowInfoContainer = nullptr;
        webPattern_ = nullptr;
        frameNode_ = nullptr;
    }

protected:
    RefPtr<FrameNode> frameNode_;
    RefPtr<WebPattern> webPattern_;
};

/**
 * @tc.name: OnHostWindowInfoChanged001
 * @tc.desc: delegate is null -> guarded return, no crash, lastSyncedHostWindowId_ unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, OnHostWindowInfoChanged001, TestSize.Level1)
{
    webPattern_->delegate_ = nullptr;
    webPattern_->lastSyncedHostWindowId_ = 0;
    webPattern_->OnHostWindowInfoChanged(TEST_HOST_WINDOW_ID, TEST_FOCUS_WINDOW_ID);
    EXPECT_EQ(webPattern_->lastSyncedHostWindowId_, 0u);
    EXPECT_EQ(webPattern_->lastSyncedFocusWindowId_, 0u);
}

/**
 * @tc.name: OnHostWindowInfoChanged002
 * @tc.desc: hostWindowId == 0 debounce branch -> no nweb calls, lastSyncedHostWindowId_ unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, OnHostWindowInfoChanged002, TestSize.Level1)
{
    auto delegate =
        AceType::MakeRefPtr<WebDelegate>(PipelineContext::GetCurrentContext(), nullptr, "", Container::CurrentId());
    ASSERT_NE(delegate, nullptr);
    webPattern_->delegate_ = delegate;

    webPattern_->lastSyncedHostWindowId_ = 0;
    webPattern_->OnHostWindowInfoChanged(0, TEST_FOCUS_WINDOW_ID);
    // Guarded by the invalid-id branch: nweb untouched (GetNweb not even reached), id unknown yet.
    EXPECT_EQ(webPattern_->lastSyncedHostWindowId_, 0u);
    EXPECT_EQ(webPattern_->lastSyncedFocusWindowId_, 0u);
}

/**
 * @tc.name: OnHostWindowInfoChanged003
 * @tc.desc: hostWindowId == lastSyncedHostWindowId_ debounce branch -> no nweb calls.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, OnHostWindowInfoChanged003, TestSize.Level1)
{
    auto delegate =
        AceType::MakeRefPtr<WebDelegate>(PipelineContext::GetCurrentContext(), nullptr, "", Container::CurrentId());
    ASSERT_NE(delegate, nullptr);
    webPattern_->delegate_ = delegate;

    webPattern_->lastSyncedHostWindowId_ = TEST_HOST_WINDOW_ID;
    webPattern_->lastSyncedFocusWindowId_ = TEST_FOCUS_WINDOW_ID;
    webPattern_->OnHostWindowInfoChanged(TEST_HOST_WINDOW_ID, TEST_FOCUS_WINDOW_ID);
    EXPECT_EQ(webPattern_->lastSyncedHostWindowId_, TEST_HOST_WINDOW_ID);
    EXPECT_EQ(webPattern_->lastSyncedFocusWindowId_, TEST_FOCUS_WINDOW_ID);
}

/**
 * @tc.name: OnHostWindowInfoChanged004
 * @tc.desc: GetNweb() returns nullptr -> retry semantics: lastSyncedHostWindowId_ NOT updated.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, OnHostWindowInfoChanged004, TestSize.Level1)
{
    auto delegate =
        AceType::MakeRefPtr<WebDelegate>(PipelineContext::GetCurrentContext(), nullptr, "", Container::CurrentId());
    ASSERT_NE(delegate, nullptr);
    webPattern_->delegate_ = delegate;
    // No injected mock: GetNweb returns nullptr (default mock behavior).

    webPattern_->lastSyncedHostWindowId_ = 0;
    webPattern_->OnHostWindowInfoChanged(TEST_HOST_WINDOW_ID, TEST_FOCUS_WINDOW_ID);
    // The id must NOT be recorded so the next notification retries (debounce-safe).
    EXPECT_EQ(webPattern_->lastSyncedHostWindowId_, 0u);
    EXPECT_EQ(webPattern_->lastSyncedFocusWindowId_, 0u);
}

/**
 * @tc.name: UnregisterHostWindowInfoChangedCallback001
 * @tc.desc: null pipelineContext -> guarded return (no crash), id unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, UnregisterHostWindowInfoChangedCallback001, TestSize.Level1)
{
    webPattern_->hostWindowInfoCallbackId_ = 3;
    webPattern_->UnregisterHostWindowInfoChangedCallback(nullptr);
    EXPECT_EQ(webPattern_->hostWindowInfoCallbackId_, 3);
}

/**
 * @tc.name: UnregisterHostWindowInfoChangedCallback002
 * @tc.desc: id == -1 (never registered) -> guarded return (no crash).
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, UnregisterHostWindowInfoChangedCallback002, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    webPattern_->hostWindowInfoCallbackId_ = -1;
    webPattern_->UnregisterHostWindowInfoChangedCallback(pipeline);
    EXPECT_EQ(webPattern_->hostWindowInfoCallbackId_, -1);
}

/**
 * @tc.name: UnregisterHostWindowInfoChangedCallback003
 * @tc.desc: after a sync, unregister also forgets the synced ids, so a rebuilt NWeb after
 *           detach/re-attach (component reuse) is not swallowed by the dedup.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, UnregisterHostWindowInfoChangedCallback003, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    webPattern_->hostWindowInfoCallbackId_ = 5;
    webPattern_->lastSyncedHostWindowId_ = TEST_HOST_WINDOW_ID;
    webPattern_->lastSyncedFocusWindowId_ = TEST_FOCUS_WINDOW_ID;
    webPattern_->UnregisterHostWindowInfoChangedCallback(pipeline);
    EXPECT_EQ(webPattern_->hostWindowInfoCallbackId_, -1);
    EXPECT_EQ(webPattern_->lastSyncedHostWindowId_, 0u);
    EXPECT_EQ(webPattern_->lastSyncedFocusWindowId_, 0u);
}

/**
 * @tc.name: RegisterHostWindowInfoChangedCallback001
 * @tc.desc: null pipelineContext -> guarded return, id stays -1.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, RegisterHostWindowInfoChangedCallback001, TestSize.Level1)
{
    webPattern_->RegisterHostWindowInfoChangedCallback(nullptr);
    EXPECT_EQ(webPattern_->hostWindowInfoCallbackId_, -1);
}

/**
 * @tc.name: RegisterHostWindowInfoChangedCallback002
 * @tc.desc: Container::GetContainer returns null -> guarded return, id stays -1.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, RegisterHostWindowInfoChangedCallback002, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    MockContainer::SetGetContainerCallback([](int32_t) -> RefPtr<Container> { return nullptr; });

    webPattern_->RegisterHostWindowInfoChangedCallback(pipeline);
    EXPECT_EQ(webPattern_->hostWindowInfoCallbackId_, -1);
    auto container = AceType::MakeRefPtr<MockContainer>(pipeline);
    container->SetIsUIExtensionWindow(true);
    g_hostWindowInfoContainer = container;
    MockContainer::SetGetContainerCallback(HostWindowInfoGetContainer);

    // Register through the pattern; the pipeline stores the callback.
    webPattern_->RegisterHostWindowInfoChangedCallback(pipeline);
    webPattern_->hostWindowInfoCallbackId_ = 1;
    container->SetIsUIExtensionWindow(false);
    webPattern_->RegisterHostWindowInfoChangedCallback(pipeline);
    webPattern_->hostWindowInfoCallbackId_ = -1;
    webPattern_->RegisterHostWindowInfoChangedCallback(pipeline);
    EXPECT_EQ(webPattern_->hostWindowInfoCallbackId_, -1);
}

/**
 * @tc.name: OnHostWindowInfoChanged005
 * @tc.desc: focusWindowId == 0 means "no focus window" upstream: SetWindowId still syncs,
 *           SetFocusWindowId is skipped and 0 is recorded for the dedup.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternHostWindowInfoTest, OnHostWindowInfoChanged005, TestSize.Level1)
{
    auto delegate =
        AceType::MakeRefPtr<WebDelegate>(PipelineContext::GetCurrentContext(), nullptr, "", Container::CurrentId());
    ASSERT_NE(delegate, nullptr);
    webPattern_->delegate_ = delegate;
    auto mockNWeb = std::make_shared<OHOS::NWeb::NWebMockForWindowInfo>();
    SetMockNWeb(mockNWeb);

    webPattern_->OnHostWindowInfoChanged(TEST_HOST_WINDOW_ID, 0);
    ASSERT_EQ(mockNWeb->setWindowIdCalls_.size(), 1u);
    EXPECT_EQ(mockNWeb->setWindowIdCalls_[0], TEST_HOST_WINDOW_ID);
}
} // namespace OHOS::Ace::NG