/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include <cstdio>
#include <fstream>
#include <gmock/gmock.h>
#include <memory>

#include "gtest/gtest.h"

#include "base/memory/ace_type.h"
#include "base/base64/base64_util.h"

#define private public
#define protected public
#include "core/accessibility/accessibility_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_interaction_interface.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/web/resource/web_delegate.h"
#include "core/components_ng/pattern/web/web_accessibility_child_tree_callback.h"
#include "core/components_ng/pattern/web/web_pattern.h"
#include "core/common/interaction/interaction_interface.h"
#include "core/event/touch_event.h"
#undef protected
#undef private
#include "test/mock/frameworks/core/common/mock_udmf.h"

#include "nweb_date_time_chooser.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline_ng/pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::NWeb {
class NWebDateTimeChooserCallbackImpl : public NWebDateTimeChooserCallback {
public:
    void Continue(bool success, const DateTime& value) override {}
};

class MockNWebSelectMenuBound : public NWebSelectMenuBound {
    int GetX() override
    {
        return ret;
    }
    int GetY() override
    {
        return ret;
    }
    int GetWidth() override
    {
        return ret;
    }
    int GetHeight() override
    {
        return ret;
    }
    int ret = -1;
};

class TaskExecutorImpl : public Ace::TaskExecutor {
public:
    TaskExecutorImpl() = default;
    explicit TaskExecutorImpl(bool delayRun) : delayRun_(delayRun) {}

    bool OnPostTask(Task&& task, TaskType type, uint32_t delayTime, const std::string& name,
        Ace::PriorityType priorityType = Ace::PriorityType::LOW,
        Ace::VsyncBarrierOption barrierOption = Ace::VsyncBarrierOption::NO_BARRIER) const override
    {
        CHECK_NULL_RETURN(task, false);
        if (delayRun_) {
            return true;
        }
        return true;
    }

    bool WillRunOnCurrentThread(TaskType type) const override
    {
        return true;
    }

    Task WrapTaskWithTraceId(Task&& /*task*/, int32_t /*id*/) const override
    {
        return nullptr;
    }

    void AddTaskObserver(Task&& callback) override {}

    void RemoveTaskObserver() override {}

    void RemoveTask(TaskType type, const std::string& name) override {}

    bool OnPostTaskWithoutTraceId(Task&& task, TaskType type, uint32_t delayTime, const std::string& name,
        Ace::PriorityType priorityType = Ace::PriorityType::LOW) const override
    {
        CHECK_NULL_RETURN(task, false);
        if (delayRun_) {
            return true;
        }
        task();
        return true;
    }

private:
    bool delayRun_ = false;
};
} // namespace OHOS::NWeb

namespace {
constexpr int32_t DRAG_START_X_POSITION = 10;
constexpr int32_t DRAG_START_Y_POSITION = 20;
constexpr double ROOT_WIDTH_VALUE = 10.0;
constexpr double ROOT_HEIGHT_VALUE = 10.0;
} // namespace

namespace OHOS::Ace::NG {
class UnifiedDataImpl : public Ace::UnifiedData {
public:
    int64_t GetSize() override
    {
        return 0;
    }
};

class PixelMapImpl : public OHOS::Ace::PixelMap {
public:
    int32_t GetWidth() const override
    {
        return 0;
    }
    int32_t GetHeight() const override
    {
        return 0;
    }
    bool GetPixelsVec(std::vector<uint8_t>& data) const override
    {
        return false;
    }
    const uint8_t* GetPixels() const override
    {
        return nullptr;
    }
    PixelFormat GetPixelFormat() const override
    {
        return static_cast<PixelFormat>(0);
    }
    AlphaType GetAlphaType() const override
    {
        return static_cast<AlphaType>(0);
    }
    AllocatorType GetAllocatorType() const override
    {
        return static_cast<AllocatorType>(0);
    }
    bool IsHdr() const override
    {
        return false;
    }
    int32_t GetRowStride() const override
    {
        return 0;
    }
    int32_t GetRowBytes() const override
    {
        return 0;
    }
    int32_t GetByteCount() const override
    {
        return 0;
    }
    void* GetPixelManager() const override
    {
        return nullptr;
    }
    void* GetRawPixelMapPtr() const override
    {
        return nullptr;
    }
    std::string GetId() override
    {
        return "";
    }
    uint32_t GetUniqueId()
    {
        return -1;
    }
    std::string GetModifyId() override
    {
        return "";
    }
    std::shared_ptr<Media::PixelMap> GetPixelMapSharedPtr() override
    {
        return nullptr;
    }
    void* GetWritablePixels() const override
    {
        return nullptr;
    }
    void Scale(float xAxis, float yAxis) override {}
    void Scale(float xAxis, float yAxis, const AceAntiAliasingOption& option) override {}
    void SavePixelMapToFile(const std::string& dst) const override {}
    RefPtr<PixelMap> GetCropPixelMap(const Rect& srcRect) override
    {
        return nullptr;
    }
    bool EncodeTlv(std::vector<uint8_t>& buff) override
    {
        return false;
    }
    uint32_t WritePixels(const WritePixelsOptions& opts) override
    {
        return 0;
    }
    uint32_t GetInnerColorGamut() const override
    {
        return 0;
    }
    void SetMemoryName(std::string pixelMapName) const override {}
    bool ReadPixel(int32_t x, int32_t y, uint32_t& pixel) const override
    {
        return false;
    }
};

class NWebDragDataDummy : public NWeb::NWebDragData {
public:
    std::string GetLinkURL() override
    {
        return linkUrl_;
    }
    std::string GetFragmentText() override
    {
        return fragmentText_;
    }
    std::string GetFragmentHtml() override
    {
        return fragmentHtml_;
    }
    bool GetPixelMapSetting(const void** data, size_t& len, int& width, int& height) override
    {
        return false;
    }
    bool SetFragmentHtml(const std::string& html) override
    {
        return false;
    }
    bool SetPixelMapSetting(const void* data, size_t len, int width, int height) override
    {
        return false;
    }
    bool SetLinkURL(const std::string& url) override
    {
        return false;
    }
    bool SetFragmentText(const std::string& Text) override
    {
        return false;
    }
    std::string GetLinkTitle() override
    {
        return "";
    }
    bool SetLinkTitle(const std::string& title) override
    {
        return false;
    }
    void GetDragStartPosition(int& x, int& y) override
    {
        x = 0;
        y = 0;
    }
    bool IsSingleImageContent() override
    {
        return false;
    }
    bool SetFileUri(const std::string& uri) override
    {
        return false;
    }
    std::string GetImageFileName() override
    {
        return imageFileName_;
    }
    void ClearImageFileNames() override {}
    DragOperationsMask GetAllowedDragOperation() const override
    {
        return DragOperationsMask::DRAG_ALLOW_EVERY;
    }
    void SetAllowedDragOperation(DragOperationsMask allowed_op) override {}

    bool isDataCleared_ = false;

    void ClearDragData() override
    {
        isDataCleared_ = true;
    }

    // Configurable getters for HandleOnDragStart tests; defaults keep legacy behavior
    // (all empty), so existing tests using NWebDragDataDummy are unaffected.
    std::string imageFileName_;
    std::string fragmentText_;
    std::string fragmentHtml_;
    std::string linkUrl_;
};

class NWebDragDataTrueDummy : public NWeb::NWebDragData {
public:
    explicit NWebDragDataTrueDummy(const std::string& html = "<p>This is some fragment html</p>")
        : fragmentHtml_(html) {}
    std::string GetLinkURL() override
    {
        return "https://example.com";
    }
    std::string GetFragmentText() override
    {
        return "This is some fragment text";
    }
    std::string GetFragmentHtml() override
    {
        return fragmentHtml_;
    }
    bool GetPixelMapSetting(const void** data, size_t& len, int& width, int& height) override
    {
        return true;
    }
    bool SetFragmentHtml(const std::string& html) override
    {
        return true;
    }
    bool SetPixelMapSetting(const void* data, size_t len, int width, int height) override
    {
        return true;
    }
    bool SetLinkURL(const std::string& url) override
    {
        return true;
    }
    bool SetFragmentText(const std::string& Text) override
    {
        return true;
    }
    std::string GetLinkTitle() override
    {
        return "Example Link Title";
    }
    bool SetLinkTitle(const std::string& title) override
    {
        return true;
    }
    void GetDragStartPosition(int& x, int& y) override
    {
        x = DRAG_START_X_POSITION;
        y = DRAG_START_Y_POSITION;
    }
    bool IsSingleImageContent() override
    {
        return true;
    }
    bool SetFileUri(const std::string& uri) override
    {
        return true;
    }
    std::string GetImageFileName() override
    {
        return "example_image.jpg";
    }
    void ClearImageFileNames() override {}
    DragOperationsMask GetAllowedDragOperation() const override
    {
        return DragOperationsMask::DRAG_ALLOW_EVERY;
    }
    void SetAllowedDragOperation(DragOperationsMask allowed_op) override {}

    std::string fragmentHtml_;
};

class WebPatternAddTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void WebPatternAddTestNg::SetUpTestCase() {}
void WebPatternAddTestNg::TearDownTestCase() {}
void WebPatternAddTestNg::SetUp()
{
    MockPipelineContext::SetUp();
}
void WebPatternAddTestNg::TearDown()
{
    MockPipelineContext::TearDown();
}

class NWebDateTimeChooserTestImpl : public NWeb::NWebDateTimeChooser {
public:
    NWebDateTimeChooserTestImpl() = default;
    NWeb::DateTimeChooserType GetType()
    {
        return ret;
    }

    double GetStep()
    {
        return 0;
    }

    NWeb::DateTime GetMinimum()
    {
        NWeb::DateTime time = {};
        return time;
    }

    NWeb::DateTime GetMaximum()
    {
        NWeb::DateTime time = {};
        return time;
    }

    NWeb::DateTime GetDialogValue()
    {
        NWeb::DateTime time = {};
        return time;
    }

    MOCK_METHOD0(GetHasSelected, bool());

    size_t GetSuggestionIndex()
    {
        size_t size = 0;
        return size;
    }
    NWeb::DateTimeChooserType ret = NWeb::DateTimeChooserType::DTC_DATE;
};

/**
 * @tc.name: CalculateTooltipOffset
 * @tc.desc: CalculateTooltipOffset
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, CalculateTooltipOffset, TestSize.Level1)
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
    auto tooltipOffset = std::make_shared<OffsetF>();
    ASSERT_NE(tooltipOffset, nullptr);
    RefPtr<FrameNode> tooltipNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(tooltipNode, nullptr);
    auto pipeline = MockPipelineContext::GetCurrentContext();
    pipeline->rootWidth_ = ROOT_WIDTH_VALUE;
    pipeline->rootHeight_ = ROOT_HEIGHT_VALUE;
    webPattern->CalculateTooltipOffset(tooltipNode, *tooltipOffset);
#endif
}

/**
 * @tc.name: ShowDateTimeDialog
 * @tc.desc: ShowDateTimeDialog
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, ShowDateTimeDialog, TestSize.Level1)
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
    std::shared_ptr<NWebDateTimeChooserTestImpl> chooser = std::make_shared<NWebDateTimeChooserTestImpl>();
    ASSERT_NE(chooser, nullptr);
    std::shared_ptr<OHOS::NWeb::NWebDateTimeChooserCallbackImpl> callback =
        std::make_shared<OHOS::NWeb::NWebDateTimeChooserCallbackImpl>();
    ASSERT_NE(callback, nullptr);
    std::vector<std::shared_ptr<OHOS::NWeb::NWebDateTimeSuggestion>> suggestions;
    suggestions.clear();
    EXPECT_EQ(suggestions.size(), 0);
    EXPECT_CALL(*chooser, GetHasSelected).WillRepeatedly(Return(false));
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<NWeb::TaskExecutorImpl>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
    MockContainer::Current()->pipelineContext_->SetupRootElement();
    auto theme = AceType::MakeRefPtr<MockThemeManager>();
    RefPtr<DialogTheme> expectedTheme = AccessibilityManager::MakeRefPtr<DialogTheme>();
    MockPipelineContext::GetCurrent()->SetThemeManager(theme);
    EXPECT_CALL(*theme, GetTheme(::testing::_)).WillRepeatedly(Return(expectedTheme));
    bool result = false;
    result = webPattern->ShowDateTimeDialog(chooser, suggestions, callback);
    MockContainer::TearDown();
    EXPECT_TRUE(result);
#endif
}

/**
 * @tc.name: OnDateTimeChooserPopup
 * @tc.desc: OnDateTimeChooserPopup
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnDateTimeChooserPopup, TestSize.Level1)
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
    std::shared_ptr<NWebDateTimeChooserTestImpl> chooser = std::make_shared<NWebDateTimeChooserTestImpl>();
    ASSERT_NE(chooser, nullptr);
    std::shared_ptr<OHOS::NWeb::NWebDateTimeChooserCallbackImpl> callback =
        std::make_shared<OHOS::NWeb::NWebDateTimeChooserCallbackImpl>();
    ASSERT_NE(callback, nullptr);
    std::vector<std::shared_ptr<OHOS::NWeb::NWebDateTimeSuggestion>> suggestions;
    EXPECT_CALL(*chooser, GetHasSelected).WillRepeatedly(Return(false));
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<NWeb::TaskExecutorImpl>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
    MockContainer::Current()->pipelineContext_->SetupRootElement();
    auto theme = AceType::MakeRefPtr<MockThemeManager>();
    RefPtr<DialogTheme> expectedTheme = AccessibilityManager::MakeRefPtr<DialogTheme>();
    MockPipelineContext::GetCurrent()->SetThemeManager(theme);
    EXPECT_CALL(*theme, GetTheme(::testing::_)).WillRepeatedly(Return(expectedTheme));
    webPattern->OnDateTimeChooserPopup(chooser, suggestions, callback);
    EXPECT_EQ(suggestions.size(), 0);
    EXPECT_NE(chooser->ret, NWeb::DTC_TIME);
    MockContainer::TearDown();
#endif
}

/**
 * @tc.name: GetSelectPopupPostion
 * @tc.desc: GetSelectPopupPostion
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, GetSelectPopupPostion, TestSize.Level1)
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
    auto nWebSelect = std::make_shared<NWeb::MockNWebSelectMenuBound>();
    auto ret = webPattern->GetSelectPopupPostion(nWebSelect);
    EXPECT_EQ(ret.GetX(), -1);
#endif
}

/**
 * @tc.name: GetDragPixelMapSize
 * @tc.desc: GetDragPixelMapSize.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, GetDragPixelMapSize, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->pixelMap_ = AccessibilityManager::MakeRefPtr<PixelMapImpl>();
    SizeF pixelMapSize = webPattern->GetDragPixelMapSize();
    EXPECT_EQ(pixelMapSize, SizeF(0, 0));
#endif
}

/**
 * @tc.name: OnDragFileNameStart
 * @tc.desc: OnDragFileNameStart.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnDragFileNameStart, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->tempDir_ = "abc";
    RefPtr<UnifiedDataImpl> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    ASSERT_NE(aceUnifiedData, nullptr);
    auto mockUdmfClient = AceType::DynamicCast<MockUdmfClient>(UdmfClient::GetInstance());
    ASSERT_NE(mockUdmfClient, nullptr);
    EXPECT_CALL(*mockUdmfClient, AddFileUriRecord(RefPtr<UnifiedData>(aceUnifiedData),
                                     ElementsAreArray({ "file:///abc/dragdrop/test.txt" })))
        .WillOnce(Return(false));
    webPattern->OnDragFileNameStart(aceUnifiedData, "test.txt");
    std::string fullName = "abc/dragdrop/test.txt";
    EXPECT_EQ(webPattern->delegate_->tempDir_ + "/dragdrop/test.txt", fullName);
#endif
}

/**
 * @tc.name: HandleDoubleClickEvent_001
 * @tc.desc: HandleDoubleClickEvent.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleDoubleClickEvent_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    MouseInfo info1;
    info1.SetButton(MouseButton::LEFT_BUTTON);
    info1.SetAction(MouseAction::PRESS);
    info1.SetLocalLocation({ 10.0, 10.0 });
    int64_t firstTimeStamp =
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch())
            .count();
    std::chrono::milliseconds millisec1(firstTimeStamp);
    TimeStamp time1(millisec1);
    info1.SetTimeStamp(time1);
    webPattern->HandleDoubleClickEvent(info1);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    MouseInfo info2;
    info2.SetButton(MouseButton::LEFT_BUTTON);
    info2.SetAction(MouseAction::PRESS);
    info2.SetLocalLocation({ 10.0, 10.0 });
    int64_t secondTimeStamp =
        std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch())
            .count();
    std::chrono::milliseconds millisec2(secondTimeStamp);
    TimeStamp time2(millisec2);
    info2.SetTimeStamp(time2);
    bool result = webPattern->HandleDoubleClickEvent(info2);
    EXPECT_FALSE(result);
#endif
}

/**
 * @tc.name: HandleDoubleClickEvent_002
 * @tc.desc: HandleDoubleClickEvent.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleDoubleClickEvent_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    MouseClickInfo mouseInfo1;
    mouseInfo1.x = 1;
    mouseInfo1.y = 1;
    webPattern->mouseClickQueue_.push(mouseInfo1);
    MouseClickInfo mouseInfo2;
    mouseInfo2.x = 2;
    mouseInfo2.y = 2;
    webPattern->mouseClickQueue_.push(mouseInfo2);
    MouseClickInfo mouseInfo3;
    mouseInfo3.x = 3;
    mouseInfo3.y = 3;
    webPattern->mouseClickQueue_.push(mouseInfo3);

    MouseInfo info4;
    info4.SetButton(MouseButton::LEFT_BUTTON);
    info4.SetAction(MouseAction::PRESS);
    MouseClickInfo mouseInfo4;
    mouseInfo4.x = 10;
    mouseInfo4.y = 10;
    info4.SetLocalLocation(Offset(mouseInfo4.x, mouseInfo4.y));
    bool result = webPattern->HandleDoubleClickEvent(info4);
    EXPECT_FALSE(result);
#endif
}

/**
 * @tc.name: GenerateDragDropInfo
 * @tc.desc: GenerateDragDropInfo.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, GenerateDragDropInfo, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    WebPattern webpattern;
    webpattern.delegate_ = nullptr;
    NG::DragDropInfo dragDropInfo;
    auto pixelMapImpl = AceType::MakeRefPtr<PixelMapImpl>();
    dragDropInfo.pixelMap = pixelMapImpl;
    bool result = webpattern.GenerateDragDropInfo(dragDropInfo);
    EXPECT_TRUE(result);
#endif
}

/**
 * @tc.name: HandleOnDropMove_001
 * @tc.desc: HandleOnDropMove.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDropMove_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->isDragging_ = true;
    webPattern->isW3cDragEvent_ = false;
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webPattern->HandleOnDropMove(info);
    EXPECT_FALSE(webPattern->isW3cDragEvent_);
#endif
}

/**
 * @tc.name: HandleOnDropMove_002
 * @tc.desc: HandleOnDropMove.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDropMove_002, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    WebPattern webpattern;
    webpattern.delegate_ = nullptr;
    webpattern.isDragging_ = true;
    webpattern.isW3cDragEvent_ = true;
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webpattern.HandleOnDropMove(info);
    EXPECT_FALSE(webpattern.isDragStartFromWeb_);
#endif
}

/**
 * @tc.name: HandleOnDropMove_003
 * @tc.desc: HandleOnDropMove.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDropMove_003, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->isDragging_ = true;
    webPattern->isW3cDragEvent_ = true;
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webPattern->HandleOnDropMove(info);
#endif
}

/**
 * @tc.name: InitWebEventHubDragDropStart
 * @tc.desc: InitWebEventHubDragDropStart.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, InitWebEventHubDragDropStart, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    RefPtr<OHOS::Ace::NG::WebEventHub> eventHub = AceType::MakeRefPtr<OHOS::Ace::NG::WebEventHub>();
    webPattern->InitWebEventHubDragDropStart(eventHub);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    std::string extraParams = "123";
    eventHub->GetOnDragStart()(info, extraParams);
    EXPECT_EQ(webPattern->dropX_, 0);
    EXPECT_EQ(webPattern->dropY_, 0);
#endif
}

/**
 * @tc.name: InitWebEventHubDragMove_001
 * @tc.desc: InitWebEventHubDragMove.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, InitWebEventHubDragMove_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    RefPtr<OHOS::Ace::NG::WebEventHub> eventHub = AceType::MakeRefPtr<OHOS::Ace::NG::WebEventHub>();
    webPattern->InitWebEventHubDragMove(eventHub);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    std::string extraParams = "123";
    webPattern->isDragging_ = false;
    EXPECT_FALSE(webPattern->isDragging_);
    eventHub->GetOrCreateDragDropCallbackSet()->GetOrCreateInnerDragDropCallback()->onDragMove(info, extraParams);
    EXPECT_FALSE(webPattern->isDragging_);
#endif
}

/**
 * @tc.name: InitWebEventHubDragMove_002
 * @tc.desc: InitWebEventHubDragMove.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, InitWebEventHubDragMove_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    RefPtr<OHOS::Ace::NG::WebEventHub> eventHub = AceType::MakeRefPtr<OHOS::Ace::NG::WebEventHub>();
    webPattern->InitWebEventHubDragMove(eventHub);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    std::string extraParams = "123";
    webPattern->isDragging_ = true;
    EXPECT_TRUE(webPattern->isDragging_);
    for (uint32_t i = 0; i < 30; ++i) {
        eventHub->GetOrCreateDragDropCallbackSet()->GetOrCreateInnerDragDropCallback()->onDragMove(info, extraParams);
    }
    EXPECT_TRUE(webPattern->isDragging_);
#endif
}

/**
 * @tc.name: InitWebEventHubDragDropEnd_001
 * @tc.desc: InitWebEventHubDragDropEnd.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, InitWebEventHubDragDropEnd_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    RefPtr<OHOS::Ace::NG::WebEventHub> eventHub = AceType::MakeRefPtr<OHOS::Ace::NG::WebEventHub>();
    webPattern->InitWebEventHubDragDropEnd(eventHub);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    std::string extraParams = "123";
    webPattern->isDragging_ = false;
    EXPECT_FALSE(webPattern->isDragging_);
    eventHub->GetOrCreateDragDropCallbackSet()->GetOrCreateInnerDragDropCallback()->onDrop(info, extraParams);
    EXPECT_FALSE(webPattern->isDragging_);
#endif
}

/**
 * @tc.name: InitWebEventHubDragDropEnd_002
 * @tc.desc: InitWebEventHubDragDropEnd.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, InitWebEventHubDragDropEnd_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    RefPtr<OHOS::Ace::NG::WebEventHub> eventHub = AceType::MakeRefPtr<OHOS::Ace::NG::WebEventHub>();
    webPattern->InitWebEventHubDragDropEnd(eventHub);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    std::string extraParams = "123";
    webPattern->isDragging_ = true;
    EXPECT_TRUE(webPattern->isDragging_);
    eventHub->GetOrCreateDragDropCallbackSet()->GetOrCreateInnerDragDropCallback()->onDrop(info, extraParams);
    EXPECT_EQ(webPattern->dropX_, 0);
    EXPECT_EQ(webPattern->dropY_, 0);
#endif
}

/**
 * @tc.name: InitDragEventWithUserOnDragStart_001
 * @tc.desc: The private onWebDragStart path chains the framework-internal drag start with the user
 *           callback; the user callback runs after the inner one and its result takes precedence.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, InitDragEventWithUserOnDragStart_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    bool userCalled = false;
    auto userFunc = [&userCalled](const RefPtr<OHOS::Ace::DragEvent>&, const std::string&) {
        userCalled = true;
        DragDropInfo userInfo;
        userInfo.extraInfo = "userExtra";
        return userInfo;
    };
    RefPtr<OHOS::Ace::NG::WebEventHub> eventHub = AceType::MakeRefPtr<OHOS::Ace::NG::WebEventHub>();
    webPattern->InitDragEventWithUserOnDragStart(gestureHub, eventHub, std::move(userFunc));

    auto chained = eventHub->GetOnDragStart();
    ASSERT_TRUE(chained != nullptr);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    auto result = chained(info, "123");
    EXPECT_TRUE(userCalled);
    EXPECT_EQ(result.extraInfo, "userExtra");
#endif
}

/**
 * @tc.name: HandleOnDragStart_001
 * @tc.desc: HandleOnDragStart.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDragStart_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->pixelMap_ = AccessibilityManager::MakeRefPtr<PixelMapImpl>();
    auto mockNWebDragData = std::make_shared<NWebDragDataDummy>();
    webPattern->delegate_->dragData_ = mockNWebDragData;
    RefPtr<UnifiedDataImpl> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    ASSERT_NE(aceUnifiedData, nullptr);
    auto mockUdmfClient = AceType::DynamicCast<MockUdmfClient>(UdmfClient::GetInstance());
    ASSERT_NE(mockUdmfClient, nullptr);
    EXPECT_CALL(*mockUdmfClient, CreateUnifiedData()).WillOnce(Return(aceUnifiedData));
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webPattern->HandleOnDragStart(info);
    EXPECT_FALSE(webPattern->isDragEndMenuShow_);
#endif
}

/**
 * @tc.name: HandleOnDragStart_002
 * @tc.desc: HandleOnDragStart.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDragStart_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->pixelMap_ = AccessibilityManager::MakeRefPtr<PixelMapImpl>();
    auto mockNWebDragData = std::make_shared<NWebDragDataTrueDummy>();
    webPattern->delegate_->dragData_ = mockNWebDragData;
    RefPtr<UnifiedDataImpl> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    ASSERT_NE(aceUnifiedData, nullptr);
    auto mockUdmfClient = AceType::DynamicCast<MockUdmfClient>(UdmfClient::GetInstance());
    ASSERT_NE(mockUdmfClient, nullptr);
    EXPECT_CALL(*mockUdmfClient, CreateUnifiedData()).WillOnce(Return(aceUnifiedData));
    EXPECT_CALL(*mockUdmfClient,
        AddFileUriRecord(RefPtr<UnifiedData>(aceUnifiedData),
            ElementsAreArray({ "file:///data/storage/el2/base/haps/entry/temp/dragdrop/example_image.jpg" })))
        .Times(1);
    EXPECT_CALL(*mockUdmfClient,
        AddPlainTextRecord(RefPtr<UnifiedData>(aceUnifiedData), "This is some fragment text"))
        .Times(1);
    EXPECT_CALL(*mockUdmfClient,
        AddHtmlRecord(RefPtr<UnifiedData>(aceUnifiedData), "<p>This is some fragment html</p>", ""))
        .Times(1);
    EXPECT_CALL(*mockUdmfClient,
        AddLinkRecord(RefPtr<UnifiedData>(aceUnifiedData), "https://example.com", "Example Link Title"))
        .Times(1);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webPattern->HandleOnDragStart(info);
    EXPECT_FALSE(webPattern->isDragEndMenuShow_);
#endif
}

/**
 * @tc.name: OnDeregister_001
 * @tc.desc: OnDeregister.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnDeregister_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(nullptr, 1);
    bool ret = accessibilityChildTreeCallback->OnDeregister();
    EXPECT_FALSE(ret);
#endif
}

/**
 * @tc.name: OnSetChildTree001
 * @tc.desc: OnSetChildTree.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnSetChildTree_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(nullptr, 1);
    bool ret = accessibilityChildTreeCallback->OnSetChildTree(1, 1);
    EXPECT_FALSE(ret);
#endif
}

/**
 * @tc.name: OnDumpChildInfo_001
 * @tc.desc: OnDumpChildInfo.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnDumpChildInfo_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(nullptr, 1);
    std::vector<std::string> params = { "params1", "params2" };
    std::vector<std::string> info = { "info1", "info2" };
    bool ret = accessibilityChildTreeCallback->OnDumpChildInfo(params, info);
    EXPECT_FALSE(ret);
#endif
}

/**
 * @tc.name: OnClearRegisterFlag_001
 * @tc.desc: OnClearRegisterFlag.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnClearRegisterFlag_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(nullptr, 1);
    accessibilityChildTreeCallback->OnClearRegisterFlag();
    EXPECT_FALSE(accessibilityChildTreeCallback->isReg_);
#endif
}

/**
 * @tc.name: OnRegister_001
 * @tc.desc: OnRegister with null web pattern returns false and keeps unregistered state.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnRegister_001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(nullptr, 1);
    bool ret = accessibilityChildTreeCallback->OnRegister(1, 1);
    EXPECT_FALSE(ret);
    EXPECT_FALSE(accessibilityChildTreeCallback->isReg_);
    EXPECT_EQ(accessibilityChildTreeCallback->registeredTreeId_, 0);
#endif
}

/**
 * @tc.name: OnRegister_002
 * @tc.desc: First OnRegister fails when register child tree fails, registered state stays unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnRegister_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(webPattern, 1);
    bool ret = accessibilityChildTreeCallback->OnRegister(1, 1);
    EXPECT_FALSE(ret);
    EXPECT_FALSE(accessibilityChildTreeCallback->isReg_);
    EXPECT_EQ(accessibilityChildTreeCallback->registeredTreeId_, 0);
#endif
}

/**
 * @tc.name: OnRegister_003
 * @tc.desc: OnRegister with the same registered tree id returns true directly without re-register.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnRegister_003, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(webPattern, 1);
    accessibilityChildTreeCallback->isReg_ = true;
    accessibilityChildTreeCallback->registeredTreeId_ = 1;
    bool ret = accessibilityChildTreeCallback->OnRegister(1, 1);
    EXPECT_TRUE(ret);
    EXPECT_TRUE(accessibilityChildTreeCallback->isReg_);
    EXPECT_EQ(accessibilityChildTreeCallback->registeredTreeId_, 1);
#endif
}

/**
 * @tc.name: OnRegister_004
 * @tc.desc: OnRegister with a new tree id retries register and keeps old state when retry fails.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnRegister_004, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(webPattern, 1);
    accessibilityChildTreeCallback->isReg_ = true;
    accessibilityChildTreeCallback->registeredTreeId_ = 1;
    accessibilityChildTreeCallback->SetIsDelayed(true);
    bool ret = accessibilityChildTreeCallback->OnRegister(1, 2);
    EXPECT_FALSE(ret);
    EXPECT_TRUE(accessibilityChildTreeCallback->isReg_);
    EXPECT_EQ(accessibilityChildTreeCallback->registeredTreeId_, 1);
    EXPECT_TRUE(accessibilityChildTreeCallback->isDelayed_);
#endif
}

/**
 * @tc.name: OnDeregister_002
 * @tc.desc: OnDeregister succeeds when treeId is zero and resets registered tree id.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnDeregister_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<NWeb::TaskExecutorImpl>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
    MockContainer::Current()->pipelineContext_->SetupRootElement();
    webPattern->treeId_ = 0;
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(webPattern, 1);
    accessibilityChildTreeCallback->isReg_ = true;
    accessibilityChildTreeCallback->registeredTreeId_ = 1;
    bool ret = accessibilityChildTreeCallback->OnDeregister();
    EXPECT_TRUE(ret);
    EXPECT_FALSE(accessibilityChildTreeCallback->isReg_);
    EXPECT_EQ(accessibilityChildTreeCallback->registeredTreeId_, 0);
    MockContainer::TearDown();
#endif
}

/**
 * @tc.name: OnDeregister_003
 * @tc.desc: OnDeregister fails and keeps registered state when deregister child tree fails.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnDeregister_003, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->treeId_ = 1;
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(webPattern, 1);
    accessibilityChildTreeCallback->isReg_ = true;
    accessibilityChildTreeCallback->registeredTreeId_ = 1;
    bool ret = accessibilityChildTreeCallback->OnDeregister();
    EXPECT_FALSE(ret);
    EXPECT_TRUE(accessibilityChildTreeCallback->isReg_);
    EXPECT_EQ(accessibilityChildTreeCallback->registeredTreeId_, 1);
#endif
}

/**
 * @tc.name: OnClearRegisterFlag_002
 * @tc.desc: OnClearRegisterFlag resets registered tree id.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnClearRegisterFlag_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto accessibilityChildTreeCallback = std::make_shared<WebAccessibilityChildTreeCallback>(webPattern, 1);
    accessibilityChildTreeCallback->isReg_ = true;
    accessibilityChildTreeCallback->registeredTreeId_ = 1;
    accessibilityChildTreeCallback->OnClearRegisterFlag();
    EXPECT_FALSE(accessibilityChildTreeCallback->isReg_);
    EXPECT_EQ(accessibilityChildTreeCallback->registeredTreeId_, 0);
#endif
}

/**
 * @tc.name: GetAccessibilityVisible_001
 * @tc.desc: GetAccessibilityVisible.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, GetAccessibilityVisible_001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    WebPattern webpattern;
    webpattern.delegate_ = nullptr;
    bool ret = webpattern.GetAccessibilityVisible(1);
    EXPECT_TRUE(ret);
#endif
}

/**
 * @tc.name: GetAccessibilityVisible_002
 * @tc.desc: GetAccessibilityVisible.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, GetAccessibilityVisible_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    bool ret = webPattern->GetAccessibilityVisible(1);
    EXPECT_FALSE(ret);
#endif
}

/**
 * @tc.name: InitDragEvent006
 * @tc.desc: InitDragEvent.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, NotifyStartDragTask001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    EXPECT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    EXPECT_NE(frameNode, nullptr);
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    EXPECT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();
    EXPECT_NE(webPattern->delegate_, nullptr);
    WeakPtr<EventHub> eventHub = nullptr;
    RefPtr<GestureEventHub> gestureHub = AceType::MakeRefPtr<GestureEventHub>(eventHub);
    EXPECT_NE(gestureHub, nullptr);
    auto pipeline = MockPipelineContext::GetCurrentContext();
    auto dragDropManager = pipeline->dragDropManager_;
    dragDropManager->dragDropState_ = OHOS::Ace::NG::DragDropMgrState::DRAGGING;
    bool result = webPattern->NotifyStartDragTask(false);
    EXPECT_FALSE(result);
    pipeline->dragDropManager_ = nullptr;
    result = webPattern->NotifyStartDragTask(false);
    EXPECT_FALSE(result);
#endif
}

/**
 * @tc.name: HandleOnDragDropFile001
 * @tc.desc: WebPatternAddTestNg.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDragDropFile001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    EXPECT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    EXPECT_NE(frameNode, nullptr);
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    EXPECT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();
    EXPECT_NE(webPattern->delegate_, nullptr);
    RefPtr<UnifiedDataImpl> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    EXPECT_NE(aceUnifiedData, nullptr);
    webPattern->delegate_->dragData_ = std::make_shared<NWebDragDataTrueDummy>();
    auto mockUdmfClient = AceType::DynamicCast<MockUdmfClient>(UdmfClient::GetInstance());
    EXPECT_NE(mockUdmfClient, nullptr);
    std::vector<std::string> urlVec = { "abc/dragdrop/test.txt" };
    EXPECT_CALL(*mockUdmfClient, GetFileUriEntry(RefPtr<UnifiedData>(aceUnifiedData), _))
        .WillOnce(testing::Invoke([&](const RefPtr<UnifiedData>& data, std::vector<std::string>& outUrlVec) {
            outUrlVec = urlVec;
            EXPECT_FALSE(outUrlVec.empty());
            return true;
        }));
    webPattern->HandleOnDragDropFile(aceUnifiedData);
#endif
}

/**
 * @tc.name: handleDragCancelTask001
 * @tc.desc: WebPatternAddTestNg.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, handleDragCancelTask001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto* stack = ViewStackProcessor::GetInstance();
    EXPECT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    EXPECT_NE(frameNode, nullptr);
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    EXPECT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();
    EXPECT_NE(webPattern->delegate_, nullptr);
    WeakPtr<EventHub> eventHub = nullptr;
    RefPtr<GestureEventHub> gestureHub = AceType::MakeRefPtr<GestureEventHub>(eventHub);
    EXPECT_NE(gestureHub, nullptr);
    webPattern->InitDragEvent(gestureHub);
    EXPECT_NE(webPattern->dragEvent_, nullptr);
    auto drag_cancel_task = webPattern->dragEvent_->GetActionCancelEventFunc();
    EXPECT_NE(drag_cancel_task, nullptr);
    drag_cancel_task();
    EXPECT_FALSE(webPattern->isDragging_);
#endif
}

/**
 * @tc.name: handleDragCancelTask001
 * @tc.desc: handleOnDragEnterId001.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, handleOnDragEnterId001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    RefPtr<OHOS::Ace::NG::WebEventHub> eventHub = AceType::MakeRefPtr<OHOS::Ace::NG::WebEventHub>();
    webPattern->InitWebEventHubDragDropStart(eventHub);
    std::string extraParams = "123";
    eventHub->FireCustomerOnDragFunc(DragFuncType::DRAG_ENTER, nullptr, extraParams);
    EXPECT_FALSE(webPattern->isDragging_);
#endif
}

/**
 * @tc.name: HandleTouchUpResetDragState001
 * @tc.desc: WebPatternAddTestNg.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleTouchUpResetDragState001, TestSize.Level1)
{
#ifdef OHOS_STANDARD_SYSTEM
    auto stack = ViewStackProcessor::GetInstance();
    ASSERT_NE(stack, nullptr);
    auto nodeId = stack->ClaimNodeId();
    auto frameNode =
        FrameNode::GetOrCreateFrameNode(V2::WEB_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<WebPattern>(); });
    stack->Push(frameNode);
    auto webPattern = frameNode->GetPattern<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->OnModifyDone();
    TouchEventInfo info("info");
    TouchLocationInfo touchInfo(1);
    info.changedTouches_.push_back(touchInfo);
    webPattern->isDragging_ = true;
    webPattern->isReceivedArkDrag_ = true;
    EXPECT_CALL(
        *(AceType::DynamicCast<MockInteractionInterface>(MockInteractionInterface::GetInstance())), IsDragStart())
        .WillRepeatedly(testing::Return(false));
    webPattern->HandleTouchUp(info, true);
    EXPECT_FALSE(webPattern->isDragging_);

    webPattern->isDragging_ = true;
    webPattern->isReceivedArkDrag_ = true;
    EXPECT_CALL(
        *(AceType::DynamicCast<MockInteractionInterface>(MockInteractionInterface::GetInstance())), IsDragStart())
        .WillRepeatedly(testing::Return(true));
    webPattern->HandleTouchUp(info, true);
    EXPECT_TRUE(webPattern->isDragging_);

    auto pipeline = MockPipelineContext::GetCurrentContext();
    pipeline->dragDropManager_ = nullptr;
    webPattern->isDragging_ = true;
    webPattern->isReceivedArkDrag_ = true;
    webPattern->HandleTouchUp(info, true);
    EXPECT_FALSE(webPattern->isDragging_);

    MockPipelineContext::TearDown();
    webPattern->isDragging_ = true;
    webPattern->isReceivedArkDrag_ = true;
    webPattern->HandleTouchUp(info, true);
    EXPECT_FALSE(webPattern->isDragging_);
    EXPECT_CALL(
        *(AceType::DynamicCast<MockInteractionInterface>(MockInteractionInterface::GetInstance())), IsDragStart())
        .WillRepeatedly(testing::Return(false));
#endif
}

/**
 * @tc.name: ClearDragData_001
 * @tc.desc: ClearDragData.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, ClearDragData_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->pixelMap_ = AccessibilityManager::MakeRefPtr<PixelMapImpl>();
    auto mockNWebDragData = std::make_shared<NWebDragDataDummy>();
    webPattern->delegate_->dragData_ = mockNWebDragData;
    EXPECT_FALSE(mockNWebDragData->isDataCleared_);
    webPattern->ClearDragData();
    EXPECT_TRUE(mockNWebDragData->isDataCleared_);
#endif
}

/**
 * @tc.name: RewriteHtmlImgSrc_001
 * @tc.desc: RewriteHtmlImgSrc — normal case: <img src="old"> is replaced with fileUri.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, RewriteHtmlImgSrc_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    std::string html = R"(<img src="file:///old/path/image.jpg" style="width:100px;">)";
    std::string fileUri = "file:///data/storage/el2/base/haps/entry/temp/dragdrop/test.jpg";
    webPattern->RewriteHtmlImgSrc(html, fileUri);
    EXPECT_NE(html.find(fileUri), std::string::npos);
    EXPECT_EQ(html.find("file:///old/path/image.jpg"), std::string::npos);
#endif
}

/**
 * @tc.name: RewriteHtmlImgSrc_002
 * @tc.desc: RewriteHtmlImgSrc — no <img tag in HTML, htmlContent unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, RewriteHtmlImgSrc_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    std::string html = "<p>This is some fragment html</p>";
    std::string original = html;
    std::string fileUri = "file:///data/storage/el2/base/haps/entry/temp/dragdrop/test.jpg";
    webPattern->RewriteHtmlImgSrc(html, fileUri);
    EXPECT_EQ(html, original);
#endif
}

/**
 * @tc.name: RewriteHtmlImgSrc_003
 * @tc.desc: RewriteHtmlImgSrc — <img tag exists but no  src=" attribute, htmlContent unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, RewriteHtmlImgSrc_003, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    std::string html = R"(<img data-src="something.jpg">)";
    std::string original = html;
    std::string fileUri = "file:///data/storage/el2/base/haps/entry/temp/dragdrop/test.jpg";
    webPattern->RewriteHtmlImgSrc(html, fileUri);
    EXPECT_EQ(html, original);
#endif
}

/**
 * @tc.name: RewriteHtmlImgSrc_004
 * @tc.desc: RewriteHtmlImgSrc — <img src=" present but no closing quote, htmlContent unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, RewriteHtmlImgSrc_004, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    std::string html = R"(<img src="no_closing_quote)";
    std::string original = html;
    std::string fileUri = "file:///data/storage/el2/base/haps/entry/temp/dragdrop/test.jpg";
    webPattern->RewriteHtmlImgSrc(html, fileUri);
    EXPECT_EQ(html, original);
#endif
}

/**
 * @tc.name: RewriteHtmlImgSrc_005
 * @tc.desc: RewriteHtmlImgSrc — does not match data-src attribute, only matches  src=".
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, RewriteHtmlImgSrc_005, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    std::string html = R"(<img data-src="data_value.jpg" src="real_src.jpg">)";
    std::string fileUri = "file:///new/path/test.jpg";
    webPattern->RewriteHtmlImgSrc(html, fileUri);
    EXPECT_NE(html.find(fileUri), std::string::npos);
    EXPECT_EQ(html.find("real_src.jpg"), std::string::npos);
    // data-src should still be intact
    EXPECT_NE(html.find("data-src=\"data_value.jpg\""), std::string::npos);
#endif
}

/**
 * @tc.name: HandleOnDragStart_003
 * @tc.desc: HandleOnDragStart with image file and HTML containing <img src>, verifies RewriteHtmlImgSrc is called.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDragStart_003, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->pixelMap_ = AccessibilityManager::MakeRefPtr<PixelMapImpl>();
    webPattern->delegate_->tempDir_ = "/data/storage/el2/base/haps/entry/temp";
    std::string originalHtml = R"(<img src="file:///old/path/image.jpg" alt="test">)";
    auto mockNWebDragData = std::make_shared<NWebDragDataTrueDummy>(originalHtml);
    webPattern->delegate_->dragData_ = mockNWebDragData;
    RefPtr<UnifiedDataImpl> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    ASSERT_NE(aceUnifiedData, nullptr);
    auto mockUdmfClient = AceType::DynamicCast<MockUdmfClient>(UdmfClient::GetInstance());
    ASSERT_NE(mockUdmfClient, nullptr);
    EXPECT_CALL(*mockUdmfClient, CreateUnifiedData()).WillOnce(Return(aceUnifiedData));
    EXPECT_CALL(*mockUdmfClient,
        AddFileUriRecord(RefPtr<UnifiedData>(aceUnifiedData),
            ElementsAreArray({ "file:///data/storage/el2/base/haps/entry/temp/dragdrop/example_image.jpg" })))
        .WillOnce(Return(true));
    EXPECT_CALL(*mockUdmfClient,
        AddPlainTextRecord(RefPtr<UnifiedData>(aceUnifiedData), "This is some fragment text"))
        .Times(1);
    // After RewriteHtmlImgSrc, the html should contain the rewritten fileUri instead of the original src.
    std::string expectedHtml =
        R"(<img src="file:///data/storage/el2/base/haps/entry/temp/dragdrop/example_image.jpg" alt="test">)";
    EXPECT_CALL(*mockUdmfClient,
        AddHtmlRecord(RefPtr<UnifiedData>(aceUnifiedData), expectedHtml, ""))
        .Times(1);
    EXPECT_CALL(*mockUdmfClient,
        AddLinkRecord(RefPtr<UnifiedData>(aceUnifiedData), "https://example.com", "Example Link Title"))
        .Times(1);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webPattern->HandleOnDragStart(info);
    EXPECT_FALSE(webPattern->isDragEndMenuShow_);
#endif
}

/**
 * @tc.name: HandleOnDragStart_004
 * @tc.desc: HandleOnDragStart with no image file name, RewriteHtmlImgSrc not called.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDragStart_004, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->pixelMap_ = AccessibilityManager::MakeRefPtr<PixelMapImpl>();
    auto mockNWebDragData = std::make_shared<NWebDragDataDummy>();
    webPattern->delegate_->dragData_ = mockNWebDragData;
    RefPtr<UnifiedDataImpl> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    ASSERT_NE(aceUnifiedData, nullptr);
    auto mockUdmfClient = AceType::DynamicCast<MockUdmfClient>(UdmfClient::GetInstance());
    ASSERT_NE(mockUdmfClient, nullptr);
    EXPECT_CALL(*mockUdmfClient, CreateUnifiedData()).WillOnce(Return(aceUnifiedData));
    // No AddFileUriRecord expected because fileName is empty
    // No AddHtmlRecord expected because htmlContent is empty (NWebDragDataDummy returns "")
    // No AddPlainTextRecord expected because plainContent is empty
    // No AddLinkRecord expected because linkUrl is empty
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webPattern->HandleOnDragStart(info);
    EXPECT_FALSE(webPattern->isDragEndMenuShow_);
#endif
}

/**
 * @tc.name: OnDragFileNameStart_002
 * @tc.desc: OnDragFileNameStart returns the udmfUri string, verifies return value.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, OnDragFileNameStart_002, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->tempDir_ = "/data/storage/el2/base/haps/entry/temp";
    RefPtr<UnifiedDataImpl> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    ASSERT_NE(aceUnifiedData, nullptr);
    auto mockUdmfClient = AceType::DynamicCast<MockUdmfClient>(UdmfClient::GetInstance());
    ASSERT_NE(mockUdmfClient, nullptr);
    std::string expectedUri = "file:///data/storage/el2/base/haps/entry/temp/dragdrop/test.jpg";
    EXPECT_CALL(*mockUdmfClient, AddFileUriRecord(RefPtr<UnifiedData>(aceUnifiedData),
                                     ElementsAreArray({ expectedUri })))
        .WillOnce(Return(false));
    std::string result = webPattern->OnDragFileNameStart(aceUnifiedData, "test.jpg");
    // OnDragFileNameStart returns "" when AddFileUriRecord fails, so the caller falls back
    // to not rewriting the HTML <img src>.
    EXPECT_TRUE(result.empty());
#endif
}

/**
 * @tc.name: HandleOnDragStart_NoTagForImageDrag_001
 * @tc.desc: Image drag (fileName non-empty): HTML <img src> rewritten to three-slash
 *   file:/// form and SetTagProperty NOT called.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDragStart_NoTagForImageDrag_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->pixelMap_ = AccessibilityManager::MakeRefPtr<PixelMapImpl>();
    webPattern->delegate_->tempDir_ = "/data/storage/el2/base/haps/entry/temp";
    auto mockNWebDragData = std::make_shared<NWebDragDataDummy>();
    mockNWebDragData->imageFileName_ = "test.jpg";
    std::string originalHtml = R"(<img src="old.png" alt="drag image">)";
    mockNWebDragData->fragmentHtml_ = originalHtml;
    webPattern->delegate_->dragData_ = mockNWebDragData;
    RefPtr<UnifiedData> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    ASSERT_NE(aceUnifiedData, nullptr);
    auto mockUdmfClient = static_cast<MockUdmfClient*>(UdmfClient::GetInstance());
    ASSERT_NE(mockUdmfClient, nullptr);
    EXPECT_CALL(*mockUdmfClient, CreateUnifiedData()).WillOnce(Return(aceUnifiedData));
    std::string expectedUri = "file:///data/storage/el2/base/haps/entry/temp/dragdrop/test.jpg";
    EXPECT_CALL(*mockUdmfClient, AddFileUriRecord(aceUnifiedData, ElementsAreArray({ expectedUri })))
        .WillOnce(Return(true));
    // Capture the HTML record content to verify the <img src> rewrite.
    std::string capturedHtml;
    EXPECT_CALL(*mockUdmfClient, AddHtmlRecord(aceUnifiedData, _, ""))
        .WillOnce([&capturedHtml](const RefPtr<UnifiedData>&, const std::string& htmlContent,
                      const std::string&) { capturedHtml = htmlContent; });
    // Image drag: the records_to_entries tag must NOT be set.
    EXPECT_CALL(*mockUdmfClient, SetTagProperty(_, _)).Times(0);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webPattern->HandleOnDragStart(info);
    EXPECT_NE(capturedHtml.find(expectedUri), std::string::npos);
    EXPECT_EQ(capturedHtml.find("old.png"), std::string::npos);
#endif
}

/**
 * @tc.name: HandleOnDragStart_TagForTextDrag_001
 * @tc.desc: Text drag (fileName empty, plainContent non-empty): SetTagProperty IS called
 *   with the records_to_entries_data_format tag; no AddFileUriRecord.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDragStart_TagForTextDrag_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->pixelMap_ = AccessibilityManager::MakeRefPtr<PixelMapImpl>();
    auto mockNWebDragData = std::make_shared<NWebDragDataDummy>();
    mockNWebDragData->fragmentText_ = "plain drag text";
    webPattern->delegate_->dragData_ = mockNWebDragData;
    RefPtr<UnifiedData> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    ASSERT_NE(aceUnifiedData, nullptr);
    auto mockUdmfClient = static_cast<MockUdmfClient*>(UdmfClient::GetInstance());
    ASSERT_NE(mockUdmfClient, nullptr);
    EXPECT_CALL(*mockUdmfClient, CreateUnifiedData()).WillOnce(Return(aceUnifiedData));
    // fileName is empty: no file uri record expected.
    EXPECT_CALL(*mockUdmfClient, AddFileUriRecord(_, _)).Times(0);
    EXPECT_CALL(*mockUdmfClient, AddPlainTextRecord(aceUnifiedData, "plain drag text")).Times(1);
    // Text drag: the records_to_entries tag must be set.
    EXPECT_CALL(*mockUdmfClient,
        SetTagProperty(aceUnifiedData, "records_to_entries_data_format"))
        .Times(1);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webPattern->HandleOnDragStart(info);
    // The web drag start attaches the payload synchronously; data and the readiness flag must be
    // set as a pair, otherwise ArkTS DragEvent.getData() in onWebDragStart falls back to the
    // (not yet existing) udKey and returns undefined.
    EXPECT_EQ(AceType::RawPtr(info->GetData()), AceType::RawPtr(aceUnifiedData));
    EXPECT_TRUE(info->IsGetDataSuccess());
#endif
}

/**
 * @tc.name: HandleOnDragStart_NoRewriteWhenTempDirEmpty_001
 * @tc.desc: fileName non-empty but tempDir_ empty: fullName stays empty so the HTML
 *   <img src> rewrite must NOT fire; HTML record keeps the original img src. The tag
 *   is dropped for image drags (fileName non-empty) regardless of tempDir_.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, HandleOnDragStart_NoRewriteWhenTempDirEmpty_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->delegate_->pixelMap_ = AccessibilityManager::MakeRefPtr<PixelMapImpl>();
    // tempDir_ left empty: OnDragFileNameStart uses its hardcoded /data/storage/... fallback.
    auto mockNWebDragData = std::make_shared<NWebDragDataDummy>();
    mockNWebDragData->imageFileName_ = "fallback.jpg";
    std::string originalHtml = R"(<img src="original_src.png" alt="keep me">)";
    mockNWebDragData->fragmentHtml_ = originalHtml;
    webPattern->delegate_->dragData_ = mockNWebDragData;
    RefPtr<UnifiedData> aceUnifiedData = AceType::MakeRefPtr<UnifiedDataImpl>();
    ASSERT_NE(aceUnifiedData, nullptr);
    auto mockUdmfClient = static_cast<MockUdmfClient*>(UdmfClient::GetInstance());
    ASSERT_NE(mockUdmfClient, nullptr);
    EXPECT_CALL(*mockUdmfClient, CreateUnifiedData()).WillOnce(Return(aceUnifiedData));
    // OnDragFileNameStart still adds a file uri record from its hardcoded fallback path.
    std::string fallbackUri = "file:///data/storage/el2/base/haps/entry/temp/dragdrop/fallback.jpg";
    EXPECT_CALL(*mockUdmfClient, AddFileUriRecord(aceUnifiedData, ElementsAreArray({ fallbackUri })))
        .WillOnce(Return(true));
    // Capture the HTML record content to verify NO rewrite happened.
    std::string capturedHtml;
    EXPECT_CALL(*mockUdmfClient, AddHtmlRecord(aceUnifiedData, _, ""))
        .WillOnce([&capturedHtml](const RefPtr<UnifiedData>&, const std::string& htmlContent,
                      const std::string&) { capturedHtml = htmlContent; });
    // fileName non-empty: image drag, tag must NOT be set.
    EXPECT_CALL(*mockUdmfClient, SetTagProperty(_, _)).Times(0);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    webPattern->HandleOnDragStart(info);
    // fullName was empty, so the rewrite must not have fired: original src preserved.
    EXPECT_NE(capturedHtml.find("original_src.png"), std::string::npos);
    EXPECT_EQ(capturedHtml.find(fallbackUri), std::string::npos);
#endif
}

/**
 * @tc.name: InitDragEvent_OnWebDragStartPrecedence_001
 * @tc.desc: When the public .onDragStart and the private onWebDragStart are both registered,
 *           InitDragEvent takes the private path: the public callback is replaced by the inner
 *           registration and never invoked, onWebDragStart runs after the inner callback and its
 *           result takes precedence.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, InitDragEvent_OnWebDragStartPrecedence_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    // OnModifyDone -> InitEvent -> InitDragEvent already took the common path and created
    // dragEvent_; reset it so the private onWebDragStart path can be exercised.
    webPattern->dragEvent_ = nullptr;
    webPattern->isWebDragStartInited_ = false;

    auto eventHub = frameNode->GetEventHub<WebEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool privateCalled = false;
    bool publicCalled = false;
    eventHub->SetOnWebDragStart([&privateCalled](const RefPtr<OHOS::Ace::DragEvent>&, const std::string&) {
        privateCalled = true;
        DragDropInfo info;
        info.extraInfo = "privateExtra";
        return info;
    });
    eventHub->SetOnDragStart([&publicCalled](const RefPtr<OHOS::Ace::DragEvent>&, const std::string&) {
        publicCalled = true;
        DragDropInfo info;
        info.extraInfo = "publicExtra";
        return info;
    });

    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    webPattern->InitDragEvent(gestureHub);
    EXPECT_TRUE(webPattern->isWebDragStartInited_);
    // The private path intentionally does not create dragEvent_.
    EXPECT_EQ(webPattern->dragEvent_, nullptr);

    auto chained = eventHub->GetOnDragStart();
    ASSERT_TRUE(chained != nullptr);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    auto result = chained(info, "123");
    EXPECT_TRUE(privateCalled);
    // The public callback was overwritten by the inner registration and must not run.
    EXPECT_FALSE(publicCalled);
    EXPECT_EQ(result.extraInfo, "privateExtra");
#endif
}

/**
 * @tc.name: InitDragEvent_OneShotGuard_001
 * @tc.desc: The private onWebDragStart path does not create dragEvent_, so a second InitDragEvent
 *           (e.g. OnModifyDone re-entry) must be blocked by isWebDragStartInited_ and produce no
 *           further side effects.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, InitDragEvent_OneShotGuard_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->dragEvent_ = nullptr;
    webPattern->isWebDragStartInited_ = false;

    auto eventHub = frameNode->GetEventHub<WebEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetOnWebDragStart([](const RefPtr<OHOS::Ace::DragEvent>&, const std::string&) {
        DragDropInfo info;
        info.extraInfo = "privateExtra";
        return info;
    });

    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    webPattern->InitDragEvent(gestureHub);
    EXPECT_TRUE(webPattern->isWebDragStartInited_);
    EXPECT_EQ(webPattern->dragEvent_, nullptr);

    // Sentinel: InitDragEventWithUserOnDragStart resets isDisableDrag_ to false. If the second
    // call were not short-circuited by the one-shot guard, the sentinel would be overwritten.
    webPattern->isDisableDrag_ = true;
    webPattern->InitDragEvent(gestureHub);
    EXPECT_TRUE(webPattern->isDisableDrag_);
    EXPECT_TRUE(webPattern->isWebDragStartInited_);
    EXPECT_EQ(webPattern->dragEvent_, nullptr);
#endif
}

/**
 * @tc.name: InitDragEventWithUserOnDragStart_EmptyUserResult_001
 * @tc.desc: The chained lambda runs the user callback even when the inner callback yields an empty
 *           DragDropInfo; when the user result is also empty the inner result is preserved.
 *           NOTE: an actually-null innerFunc is unreachable through the public/private API because
 *           InitWebEventHubDragDropStart unconditionally installs the inner onDragStart before the
 *           chained lambda captures it, so this covers the reachable "inner yields nothing" path.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternAddTestNg, InitDragEventWithUserOnDragStart_EmptyUserResult_001, TestSize.Level1)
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
    webPattern->OnModifyDone();
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    bool userCalled = false;
    auto userFunc = [&userCalled](const RefPtr<OHOS::Ace::DragEvent>&, const std::string&) {
        userCalled = true;
        return DragDropInfo();
    };
    RefPtr<OHOS::Ace::NG::WebEventHub> eventHub = AceType::MakeRefPtr<OHOS::Ace::NG::WebEventHub>();
    webPattern->InitDragEventWithUserOnDragStart(gestureHub, eventHub, std::move(userFunc));

    auto chained = eventHub->GetOnDragStart();
    ASSERT_TRUE(chained != nullptr);
    RefPtr<OHOS::Ace::DragEvent> info = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    auto result = chained(info, "123");
    EXPECT_TRUE(userCalled);
    EXPECT_EQ(result.extraInfo, "");
#endif
}
} // namespace OHOS::Ace::NG
