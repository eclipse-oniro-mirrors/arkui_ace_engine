/*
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

#include <cstddef>
#include <gmock/gmock.h>
#include <memory>
#include <string>

#include "gtest/gtest.h"

#include "base/memory/ace_type.h"
#define protected public
#define private public
#include "foundation/arkui/ace_engine/test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/pattern/web/web_pattern.h"
#include "core/pipeline_ng/arkweb_transform_manager.h"
#include "frameworks/compatible/components/input/textinput_composed_element.h"
#undef private
#undef protected
#include "test/mock/frameworks/core/common/mock_theme_manager.h"

#include "core/components/web/resource/web_delegate.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "parameters.h"
#include "render_service_client/core/transaction/rs_transaction.h"
#include "frameworks/core/components/text_overlay/text_overlay_theme.h"
#include "frameworks/core/components_ng/pattern/web/web_model_ng.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::NWeb;
using ScriptItems = std::map<std::string, std::vector<std::string>>;
using WeakPtr = std::weak_ptr<OHOS::Ace::PipelineBase>;
using ErrorCallback = std::function<void(const std::string&)>;

namespace OHOS::Ace::NG {

class NWebQuickMenuParamsNeMockFirst : public OHOS::NWeb::NWebQuickMenuParams {
private:
    int32_t xCoord_ = 0;
    int32_t yCoord_ = 0;
    int32_t width_ = 0;
    int32_t height_ = 0;
    int32_t editStateFlags_ = QM_EF_NONE;
    int32_t selectX_ = 100;
    int32_t selectY_ = 200;
    int32_t selectWidth_ = 150;
    int32_t selectHeight_ = 50;

public:
    int32_t GetXCoord() override
    {
        return xCoord_;
    }

    int32_t GetYCoord() override
    {
        return yCoord_;
    }

    int32_t GetWidth() override
    {
        return width_;
    }

    int32_t GetHeight() override
    {
        return height_;
    }

    int32_t GetEditStateFlags() override
    {
        return editStateFlags_;
    }

    int32_t GetSelectX() override
    {
        return selectX_;
    }

    int32_t GetSelectY() override
    {
        return selectY_;
    }

    int32_t GetSelectWidth() override
    {
        return selectWidth_;
    }

    int32_t GetSelectXHeight() override
    {
        return selectHeight_;
    }

    std::shared_ptr<NWebTouchHandleState> GetTouchHandleState(NWebTouchHandleState::TouchHandleType type) override
    {
        return nullptr;
    }
};

class NWebQuickMenuParamsNeMockSecond : public OHOS::NWeb::NWebQuickMenuParams {
private:
    int32_t xCoord_ = 0;
    int32_t yCoord_ = 0;
    int32_t width_ = 0;
    int32_t height_ = 0;
    int32_t editStateFlags_ = QM_EF_NONE;
    int32_t selectX_ = 100;
    int32_t selectY_ = -10;
    int32_t selectWidth_ = 150;
    int32_t selectHeight_ = -10;

public:
    int32_t GetXCoord() override
    {
        return xCoord_;
    }

    int32_t GetYCoord() override
    {
        return yCoord_;
    }

    int32_t GetWidth() override
    {
        return width_;
    }

    int32_t GetHeight() override
    {
        return height_;
    }

    int32_t GetEditStateFlags() override
    {
        return editStateFlags_;
    }

    int32_t GetSelectX() override
    {
        return selectX_;
    }

    int32_t GetSelectY() override
    {
        return selectY_;
    }

    int32_t GetSelectWidth() override
    {
        return selectWidth_;
    }

    int32_t GetSelectXHeight() override
    {
        return selectHeight_;
    }

    std::shared_ptr<NWebTouchHandleState> GetTouchHandleState(NWebTouchHandleState::TouchHandleType type) override
    {
        return nullptr;
    }
};

class NWebQuickMenuParamsNeMockThird : public OHOS::NWeb::NWebQuickMenuParams {
private:
    int32_t xCoord_ = 0;
    int32_t yCoord_ = 0;
    int32_t width_ = 0;
    int32_t height_ = 0;
    int32_t editStateFlags_ = QM_EF_NONE;
    int32_t selectX_ = 100;
    int32_t selectY_ = -10;
    int32_t selectWidth_ = 150;
    int32_t selectHeight_ = 200;

public:
    int32_t GetXCoord() override
    {
        return xCoord_;
    }

    int32_t GetYCoord() override
    {
        return yCoord_;
    }

    int32_t GetWidth() override
    {
        return width_;
    }

    int32_t GetHeight() override
    {
        return height_;
    }

    int32_t GetEditStateFlags() override
    {
        return editStateFlags_;
    }

    int32_t GetSelectX() override
    {
        return selectX_;
    }

    int32_t GetSelectY() override
    {
        return selectY_;
    }

    int32_t GetSelectWidth() override
    {
        return selectWidth_;
    }

    int32_t GetSelectXHeight() override
    {
        return selectHeight_;
    }

    std::shared_ptr<NWebTouchHandleState> GetTouchHandleState(NWebTouchHandleState::TouchHandleType type) override
    {
        return nullptr;
    }
};

class NWebQuickMenuParamsNeMockForth : public OHOS::NWeb::NWebQuickMenuParams {
private:
    int32_t xCoord_ = 0;
    int32_t yCoord_ = 0;
    int32_t width_ = 0;
    int32_t height_ = 0;
    int32_t editStateFlags_ = QM_EF_NONE;
    int32_t selectX_ = 100;
    int32_t selectY_ = 20;
    int32_t selectWidth_ = 150;
    int32_t selectHeight_ = 200;

public:
    int32_t GetXCoord() override
    {
        return xCoord_;
    }

    int32_t GetYCoord() override
    {
        return yCoord_;
    }

    int32_t GetWidth() override
    {
        return width_;
    }

    int32_t GetHeight() override
    {
        return height_;
    }

    int32_t GetEditStateFlags() override
    {
        return editStateFlags_;
    }

    int32_t GetSelectX() override
    {
        return selectX_;
    }

    int32_t GetSelectY() override
    {
        return selectY_;
    }

    int32_t GetSelectWidth() override
    {
        return selectWidth_;
    }

    int32_t GetSelectXHeight() override
    {
        return selectHeight_;
    }

    std::shared_ptr<NWebTouchHandleState> GetTouchHandleState(NWebTouchHandleState::TouchHandleType type) override
    {
        return nullptr;
    }
};

class NWebTouchHandleStateNeMockFirst : public OHOS::NWeb::NWebTouchHandleState {
private:
    int32_t touchHandleId_ = 0;
    int32_t x_ = 0;
    int32_t y_ = 0;
    int32_t viewPortX_ = 10;
    int32_t viewPortY_ = 10;
    TouchHandleType touchHandleType_ = INVALID_HANDLE;
    bool enable_ = false;
    float alpha_ = 1.0f;
    float edgeHeight_ = 0.0f;

public:
    int32_t GetTouchHandleId() override
    {
        return touchHandleId_;
    }

    int32_t GetX() override
    {
        return x_;
    }

    int32_t GetY() override
    {
        return y_;
    }

    int32_t GetViewPortX() override
    {
        return viewPortX_;
    }

    int32_t GetViewPortY() override
    {
        return viewPortY_;
    }

    TouchHandleType GetTouchHandleType() override
    {
        return touchHandleType_;
    }

    bool IsEnable() override
    {
        return enable_;
    }

    float GetAlpha() override
    {
        return alpha_;
    }

    float GetEdgeHeight() override
    {
        return edgeHeight_;
    }
};

class NWebTouchHandleStateNeMockSecond : public OHOS::NWeb::NWebTouchHandleState {
private:
    int32_t touchHandleId_ = 0;
    int32_t x_ = 0;
    int32_t y_ = 0;
    int32_t viewPortX_ = 10;
    int32_t viewPortY_ = -10;
    TouchHandleType touchHandleType_ = INVALID_HANDLE;
    bool enable_ = false;
    float alpha_ = 1.0f;
    float edgeHeight_ = 0.0f;

public:
    int32_t GetTouchHandleId() override
    {
        return touchHandleId_;
    }

    int32_t GetX() override
    {
        return x_;
    }

    int32_t GetY() override
    {
        return y_;
    }

    int32_t GetViewPortX() override
    {
        return viewPortX_;
    }

    int32_t GetViewPortY() override
    {
        return viewPortY_;
    }

    TouchHandleType GetTouchHandleType() override
    {
        return touchHandleType_;
    }

    bool IsEnable() override
    {
        return enable_;
    }

    float GetAlpha() override
    {
        return alpha_;
    }

    float GetEdgeHeight() override
    {
        return edgeHeight_;
    }
};

class NWebTouchHandleStateNeMockThird : public OHOS::NWeb::NWebTouchHandleState {
private:
    int32_t touchHandleId_ = 0;
    int32_t x_ = 0;
    int32_t y_ = 0;
    int32_t viewPortX_ = 10;
    int32_t viewPortY_ = -300;
    TouchHandleType touchHandleType_ = INVALID_HANDLE;
    bool enable_ = false;
    float alpha_ = 1.0f;
    float edgeHeight_ = 0.0f;

public:
    int32_t GetTouchHandleId() override
    {
        return touchHandleId_;
    }

    int32_t GetX() override
    {
        return x_;
    }

    int32_t GetY() override
    {
        return y_;
    }

    int32_t GetViewPortX() override
    {
        return viewPortX_;
    }

    int32_t GetViewPortY() override
    {
        return viewPortY_;
    }

    TouchHandleType GetTouchHandleType() override
    {
        return touchHandleType_;
    }

    bool IsEnable() override
    {
        return enable_;
    }

    float GetAlpha() override
    {
        return alpha_;
    }

    float GetEdgeHeight() override
    {
        return edgeHeight_;
    }
};

class NWebTouchHandleStateNeMockForth : public OHOS::NWeb::NWebTouchHandleState {
private:
    int32_t touchHandleId_ = 0;
    int32_t x_ = 10;
    int32_t y_ = 10;
    int32_t viewPortX_ = 10;
    int32_t viewPortY_ = -300;
    TouchHandleType touchHandleType_ = INVALID_HANDLE;
    bool enable_ = false;
    float alpha_ = 1.0f;
    float edgeHeight_ = 500.0f;

public:
    int32_t GetTouchHandleId() override
    {
        return touchHandleId_;
    }

    int32_t GetX() override
    {
        return x_;
    }

    int32_t GetY() override
    {
        return y_;
    }

    int32_t GetViewPortX() override
    {
        return viewPortX_;
    }

    int32_t GetViewPortY() override
    {
        return viewPortY_;
    }

    TouchHandleType GetTouchHandleType() override
    {
        return touchHandleType_;
    }

    bool IsEnable() override
    {
        return enable_;
    }

    float GetAlpha() override
    {
        return alpha_;
    }

    float GetEdgeHeight() override
    {
        return edgeHeight_;
    }
};

class NWebTouchHandleStateNeMockFifth : public OHOS::NWeb::NWebTouchHandleState {
private:
    int32_t touchHandleId_ = 0;
    int32_t x_ = 10;
    int32_t y_ = 10;
    int32_t viewPortX_ = 10;
    int32_t viewPortY_ = -300;
    TouchHandleType touchHandleType_ = INVALID_HANDLE;
    bool enable_ = false;
    float alpha_ = 1.0f;
    float edgeHeight_ = -500.0f;

public:
    int32_t GetTouchHandleId() override
    {
        return touchHandleId_;
    }

    int32_t GetX() override
    {
        return x_;
    }

    int32_t GetY() override
    {
        return y_;
    }

    int32_t GetViewPortX() override
    {
        return viewPortX_;
    }

    int32_t GetViewPortY() override
    {
        return viewPortY_;
    }

    TouchHandleType GetTouchHandleType() override
    {
        return touchHandleType_;
    }

    bool IsEnable() override
    {
        return enable_;
    }

    float GetAlpha() override
    {
        return alpha_;
    }

    float GetEdgeHeight() override
    {
        return edgeHeight_;
    }
};

class NWebTouchHandleStateNeMockSixth : public OHOS::NWeb::NWebTouchHandleState {
private:
    int32_t touchHandleId_ = 0;
    int32_t x_ = 10;
    int32_t y_ = 10;
    int32_t viewPortX_ = 10;
    int32_t viewPortY_ = 10;
    TouchHandleType touchHandleType_ = INVALID_HANDLE;
    bool enable_ = false;
    float alpha_ = 1.0f;
    float edgeHeight_ = 500.0f;

public:
    int32_t GetTouchHandleId() override
    {
        return touchHandleId_;
    }

    int32_t GetX() override
    {
        return x_;
    }

    int32_t GetY() override
    {
        return y_;
    }

    int32_t GetViewPortX() override
    {
        return viewPortX_;
    }

    int32_t GetViewPortY() override
    {
        return viewPortY_;
    }

    TouchHandleType GetTouchHandleType() override
    {
        return touchHandleType_;
    }

    bool IsEnable() override
    {
        return enable_;
    }

    float GetAlpha() override
    {
        return alpha_;
    }

    float GetEdgeHeight() override
    {
        return edgeHeight_;
    }
};

class NWebTouchHandleStateNeMockSeventh : public OHOS::NWeb::NWebTouchHandleState {
private:
    int32_t touchHandleId_ = 0;
    int32_t x_ = 10;
    int32_t y_ = 10;
    int32_t viewPortX_ = 10;
    int32_t viewPortY_ = 10;
    TouchHandleType touchHandleType_ = INSERT_HANDLE;
    bool enable_ = false;
    float alpha_ = 1.0f;
    float edgeHeight_ = 0.0f;

public:
    int32_t GetTouchHandleId() override
    {
        return touchHandleId_;
    }

    int32_t GetX() override
    {
        return x_;
    }

    int32_t GetY() override
    {
        return y_;
    }

    int32_t GetViewPortX() override
    {
        return viewPortX_;
    }

    int32_t GetViewPortY() override
    {
        return viewPortY_;
    }

    TouchHandleType GetTouchHandleType() override
    {
        return touchHandleType_;
    }

    bool IsEnable() override
    {
        return enable_;
    }

    float GetAlpha() override
    {
        return alpha_;
    }

    float GetEdgeHeight() override
    {
        return edgeHeight_;
    }
};

class NWebTouchHandleStateNeMockEighth : public OHOS::NWeb::NWebTouchHandleState {
private:
    int32_t touchHandleId_ = 0;
    int32_t x_ = 10;
    int32_t y_ = 10;
    int32_t viewPortX_ = 10;
    int32_t viewPortY_ = 10;
    TouchHandleType touchHandleType_ = INSERT_HANDLE;
    bool enable_ = false;
    float alpha_ = 1.0f;
    float edgeHeight_ = 0.0f;

public:
    int32_t GetTouchHandleId() override
    {
        return touchHandleId_;
    }

    int32_t GetX() override
    {
        return x_;
    }

    int32_t GetY() override
    {
        return y_;
    }

    int32_t GetViewPortX() override
    {
        return viewPortX_;
    }

    int32_t GetViewPortY() override
    {
        return viewPortY_;
    }

    TouchHandleType GetTouchHandleType() override
    {
        return touchHandleType_;
    }

    bool IsEnable() override
    {
        return enable_;
    }

    float GetAlpha() override
    {
        return alpha_;
    }

    float GetEdgeHeight() override
    {
        return edgeHeight_;
    }
};

class NWebTouchHandleStateNeMockNineth : public OHOS::NWeb::NWebTouchHandleState {
private:
    int32_t touchHandleId_ = 0;
    int32_t x_ = 10;
    int32_t y_ = 10;
    int32_t viewPortX_ = 10;
    int32_t viewPortY_ = 10;
    TouchHandleType touchHandleType_ = INSERT_HANDLE;
    bool enable_ = false;
    float alpha_ = 1.0f;
    float edgeHeight_ = -1.0f;

public:
    int32_t GetTouchHandleId() override
    {
        return touchHandleId_;
    }

    int32_t GetX() override
    {
        return x_;
    }

    int32_t GetY() override
    {
        return y_;
    }

    int32_t GetViewPortX() override
    {
        return viewPortX_;
    }

    int32_t GetViewPortY() override
    {
        return viewPortY_;
    }

    TouchHandleType GetTouchHandleType() override
    {
        return touchHandleType_;
    }

    bool IsEnable() override
    {
        return enable_;
    }

    float GetAlpha() override
    {
        return alpha_;
    }

    float GetEdgeHeight() override
    {
        return edgeHeight_;
    }
};

class WebPatternNewBranchTestUT : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void WebPatternNewBranchTestUT::SetUpTestCase() {}
void WebPatternNewBranchTestUT::TearDownTestCase() {}
void WebPatternNewBranchTestUT::SetUp()
{
    MockPipelineContext::SetUp();
}
void WebPatternNewBranchTestUT::TearDown()
{
    MockPipelineContext::TearDown();
}

class NWebDateTimeChooserMock : public NWeb::NWebDateTimeChooser {
public:
    NWebDateTimeChooserMock() = default;
    NWeb::DateTimeChooserType GetType()
    {
        return NWeb::DateTimeChooserType::DTC_DATE;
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
};

class WebDelegateMock : public OHOS::Ace::WebDelegate {
public:
    WebDelegateMock(const WeakPtr<PipelineBase>& context, ErrorCallback&& onError, const std::string& type, int32_t id)
        : WebDelegate(context, std::move(onError), type, id)
    {}
    MOCK_METHOD0(GetIsSmoothDragResizeEnabled, bool());
    MOCK_METHOD0(GetPendingSizeStatus, bool());
};

class FullScreenEnterEventMock : public FullScreenEnterEvent {
public:
    FullScreenEnterEventMock(
        const RefPtr<FullScreenExitHandler>& handler, int videoNaturalWidth, int videoNaturalHeight)
        : FullScreenEnterEvent(handler, videoNaturalWidth, videoNaturalHeight)
    {}
    ~FullScreenEnterEventMock() = default;
    MOCK_METHOD0(GetHandler, RefPtr<FullScreenExitHandler>());
};

class FullScreenExitHandlerMock : public FullScreenExitHandler {
public:
    FullScreenExitHandlerMock() = default;
    ~FullScreenExitHandlerMock() = default;
    void ExitFullScreen() {};
};

/**
 * @tc.name: ReregisterArkWebTransformHintCallbackNullPipeline
 * @tc.desc: Test ReregisterArkWebTransformHintCallback returns early when pipeline is null.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, ReregisterArkWebTransformHintCallbackNullPipeline, TestSize.Level1)
{
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);

    // Delegated compositing is disabled by default (the system parameter is not set in
    // the test environment), enable it so the null-pipeline check is actually reached.
    webPattern->delegateCompositingEnabled_ = true;
    webPattern->ReregisterArkWebTransformHintCallback(nullptr);
    EXPECT_FALSE(webPattern->transformHintPipeline_.Upgrade());
    EXPECT_FALSE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());
}

/**
 * @tc.name: ReregisterArkWebTransformHintCallbackSamePipeline
 * @tc.desc: Test ReregisterArkWebTransformHintCallback keeps the callback when the same pipeline is passed twice.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, ReregisterArkWebTransformHintCallbackSamePipeline, TestSize.Level1)
{
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
    pipeline->GetArkWebTransformManager()->callbackId_ = 0;
    pipeline->GetArkWebTransformManager()->transformHint_ = 0;

    webPattern->delegateCompositingEnabled_ = true;
    webPattern->ReregisterArkWebTransformHintCallback(pipeline);
    EXPECT_EQ(webPattern->transformHintPipeline_.Upgrade(), pipeline);
    EXPECT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());
    EXPECT_EQ(webPattern->arkWebTransformHintChangedCallbackId_.value_or(-1), 1);
    EXPECT_EQ(pipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);

    // Same pipeline: re-registration must be skipped, so the callback id and map size stay unchanged.
    webPattern->ReregisterArkWebTransformHintCallback(pipeline);
    EXPECT_EQ(webPattern->arkWebTransformHintChangedCallbackId_.value_or(-1), 1);
    EXPECT_EQ(pipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);

    // Invoking the registered callback promotes the weak pattern and forwards the rotation.
    // (Rotation notify goes through ArkWebTransformManager, so the stored
    // callback is invoked directly here.)
    auto storedCallbackId = webPattern->arkWebTransformHintChangedCallbackId_.value_or(-1);
    auto callbackIter = pipeline->GetArkWebTransformManager()->callbackMap_.find(storedCallbackId);
    ASSERT_NE(callbackIter, pipeline->GetArkWebTransformManager()->callbackMap_.end());
    callbackIter->second(90, nullptr);
    EXPECT_EQ(webPattern->arkWebRotation_, 90u);

    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
    pipeline->GetArkWebTransformManager()->transformHint_ = 0;
}

/**
 * @tc.name: ReregisterArkWebTransformHintCallbackMovePipeline
 * @tc.desc: Test ReregisterArkWebTransformHintCallback unregisters from the old pipeline and registers on the new one.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, ReregisterArkWebTransformHintCallbackMovePipeline, TestSize.Level1)
{
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    auto oldPipeline = AceType::MakeRefPtr<MockPipelineContext>();
    auto newPipeline = AceType::MakeRefPtr<MockPipelineContext>();
    ASSERT_NE(oldPipeline, nullptr);
    ASSERT_NE(newPipeline, nullptr);
    oldPipeline->GetArkWebTransformManager()->callbackMap_.clear();
    oldPipeline->GetArkWebTransformManager()->callbackId_ = 0;
    newPipeline->GetArkWebTransformManager()->callbackMap_.clear();
    newPipeline->GetArkWebTransformManager()->callbackId_ = 0;
    webPattern->delegateCompositingEnabled_ = true;

    webPattern->ReregisterArkWebTransformHintCallback(oldPipeline);
    EXPECT_EQ(oldPipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
    EXPECT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());

    // Moving to a different pipeline unregisters the old callback before registering the new one.
    webPattern->ReregisterArkWebTransformHintCallback(newPipeline);
    EXPECT_TRUE(oldPipeline->GetArkWebTransformManager()->callbackMap_.empty());
    EXPECT_EQ(newPipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
    EXPECT_EQ(webPattern->transformHintPipeline_.Upgrade(), newPipeline);
    EXPECT_EQ(webPattern->arkWebTransformHintChangedCallbackId_.value_or(-1), 1);

    // When the stored callback id is empty, the old pipeline must not be unregistered again.
    oldPipeline->GetArkWebTransformManager()->callbackMap_[7] = [](uint32_t,
        const std::shared_ptr<Rosen::RSTransaction>&) {};
    webPattern->UpdateArkWebTransformHintChangedCallbackId(std::nullopt);
    webPattern->ReregisterArkWebTransformHintCallback(oldPipeline);
    EXPECT_EQ(oldPipeline->GetArkWebTransformManager()->callbackMap_.size(), 2u);
    EXPECT_EQ(webPattern->transformHintPipeline_.Upgrade(), oldPipeline);

    oldPipeline->GetArkWebTransformManager()->callbackMap_.clear();
    newPipeline->GetArkWebTransformManager()->callbackMap_.clear();
}

/**
 * @tc.name: ReregisterArkWebTransformHintCallbackPatternExpired
 * @tc.desc: Test the registered callback does nothing after the WebPattern is released.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, ReregisterArkWebTransformHintCallbackPatternExpired, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
    pipeline->GetArkWebTransformManager()->callbackId_ = 0;

    {
        auto webPattern = AceType::MakeRefPtr<WebPattern>();
        ASSERT_NE(webPattern, nullptr);
        webPattern->delegateCompositingEnabled_ = true;
        webPattern->ReregisterArkWebTransformHintCallback(pipeline);
        EXPECT_EQ(pipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
        EXPECT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());
        // The callback only holds a weak reference, releasing the pattern keeps the registration.
    }

    // Branch: the weak upgrade fails inside the callback, no rotation is forwarded and no crash happens.
    // (Rotation notify goes through ArkWebTransformManager, so the stored
    // callback is invoked directly here.)
    for (auto&& [id, callback] : pipeline->GetArkWebTransformManager()->callbackMap_) {
        callback(90, nullptr);
    }
    EXPECT_EQ(pipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);

    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
    pipeline->GetArkWebTransformManager()->transformHint_ = 0;
}

/**
 * @tc.name: ReregisterArkWebTransformHintCallbackOldPipelineExpired
 * @tc.desc: Test ReregisterArkWebTransformHintCallback skips the unregister when the previous
 *           pipeline already expired and registers on the new pipeline without crashing.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, ReregisterArkWebTransformHintCallbackOldPipelineExpired, TestSize.Level1)
{
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->delegateCompositingEnabled_ = true;
    auto newPipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(newPipeline, nullptr);
    newPipeline->GetArkWebTransformManager()->callbackMap_.clear();
    newPipeline->GetArkWebTransformManager()->callbackId_ = 0;

    {
        auto oldPipeline = AceType::MakeRefPtr<MockPipelineContext>();
        ASSERT_NE(oldPipeline, nullptr);
        oldPipeline->GetArkWebTransformManager()->callbackMap_.clear();
        oldPipeline->GetArkWebTransformManager()->callbackId_ = 0;
        webPattern->ReregisterArkWebTransformHintCallback(oldPipeline);
        EXPECT_EQ(oldPipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
        EXPECT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());
        // The old pipeline is destroyed here while the pattern still keeps its weak
        // reference and the registered callback id.
    }

    // Branch: the expired old pipeline cannot be unregistered, the new pipeline is registered instead.
    webPattern->ReregisterArkWebTransformHintCallback(newPipeline);
    EXPECT_EQ(newPipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
    EXPECT_EQ(webPattern->transformHintPipeline_.Upgrade(), newPipeline);
    EXPECT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());

    newPipeline->GetArkWebTransformManager()->callbackMap_.clear();
}

/**
 * @tc.name: OnDetachFromFrameNodeUnregisterArkWebTransformHint
 * @tc.desc: Test OnDetachFromFrameNode unregisters the ArkWeb transform hint callback from the
 *           recorded pipeline and resets the callback id and weak pipeline reference.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, OnDetachFromFrameNodeUnregisterArkWebTransformHint, TestSize.Level1)
{
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
    pipeline->GetArkWebTransformManager()->callbackId_ = 0;

    webPattern->delegateCompositingEnabled_ = true;
    webPattern->ReregisterArkWebTransformHintCallback(pipeline);
    ASSERT_EQ(pipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
    ASSERT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());

    // A delegate is required: OnDetachFromFrameNode returns early without one.
    webPattern->delegate_ = AceType::MakeRefPtr<WebDelegate>(WeakPtr<PipelineBase>(), nullptr, "web", 0);
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto pattern = AceType::MakeRefPtr<Pattern>();
    FrameNode node("exampleTag", 1, pattern, true, false);
    webPattern->OnDetachFromFrameNode(&node);

    EXPECT_TRUE(pipeline->GetArkWebTransformManager()->callbackMap_.empty());
    EXPECT_FALSE(webPattern->transformHintPipeline_.Upgrade());
    EXPECT_FALSE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());

    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
}

/**
 * @tc.name: SendRotationToGpuProcessEarlyReturn
 * @tc.desc: Test SendRotationToGpuProcess early return branches for same rotation,
 *           null transaction and invisible state.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, SendRotationToGpuProcessEarlyReturn, TestSize.Level1)
{
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);

    // Branch: rotation is unchanged, the method returns before updating any state.
    webPattern->arkWebRotation_ = 90;
    webPattern->SendRotationToGpuProcess(90, nullptr);
    EXPECT_EQ(webPattern->arkWebRotation_, 90u);

    // Branch: rotation changed but the transaction is null, rotation is still cached.
    webPattern->arkWebRotation_ = 0;
    webPattern->SendRotationToGpuProcess(180, nullptr);
    EXPECT_EQ(webPattern->arkWebRotation_, 180u);

    // Branch: non-null transaction but the web is invisible.
    auto rsTransaction = std::make_shared<Rosen::RSTransaction>();
    ASSERT_NE(rsTransaction, nullptr);
    webPattern->isVisible_ = false;
    webPattern->delegate_ = nullptr;
    webPattern->SendRotationToGpuProcess(270, rsTransaction);
    EXPECT_EQ(webPattern->arkWebRotation_, 270u);
    EXPECT_FALSE(webPattern->delegate_);

    // Branch: visible web with a non-null transaction but a null delegate.
    webPattern->isVisible_ = true;
    webPattern->SendRotationToGpuProcess(0, rsTransaction);
    EXPECT_EQ(webPattern->arkWebRotation_, 0u);
    EXPECT_FALSE(webPattern->delegate_);

    // Branch: delegate exists but delegated compositing is disabled by default.
    webPattern->delegate_ = AceType::MakeRefPtr<WebDelegate>(WeakPtr<PipelineBase>(), nullptr, "web", 0);
    ASSERT_NE(webPattern->delegate_, nullptr);
    webPattern->SendRotationToGpuProcess(90, rsTransaction);
    EXPECT_EQ(webPattern->arkWebRotation_, 90u);
    webPattern->delegate_ = nullptr;
}

/**
 * @tc.name: DelegateCompositingEnabledReadFromSystemParameter
 * @tc.desc: Test the WebPattern constructor (through InitMagnifier) initializes
 *           delegateCompositingEnabled_ from the web.delegatedCompositing.enable
 *           system parameter instead of OnAttachToMainTree.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, DelegateCompositingEnabledReadFromSystemParameter, TestSize.Level1)
{
    // Start from a known state and check the default disabled flag.
    ASSERT_TRUE(OHOS::system::SetParameter("web.delegatedCompositing.enable", "false"));
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    EXPECT_FALSE(webPattern->delegateCompositingEnabled_);

    // Parameter enabled at construction time: InitMagnifier in the constructor reads it.
    ASSERT_TRUE(OHOS::system::SetParameter("web.delegatedCompositing.enable", "true"));
    auto enabledPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(enabledPattern, nullptr);
    EXPECT_TRUE(enabledPattern->delegateCompositingEnabled_);

    // A later InitMagnifier call re-reads the current parameter value.
    ASSERT_TRUE(OHOS::system::SetParameter("web.delegatedCompositing.enable", "false"));
    enabledPattern->InitMagnifier();
    EXPECT_FALSE(enabledPattern->delegateCompositingEnabled_);
}

/**
 * @tc.name: OnDetachFromFrameNodeSkipArkWebCleanupWhenDisabled
 * @tc.desc: Test OnDetachFromFrameNode skips the ArkWeb transform hint callback cleanup
 *           when delegated compositing is disabled, keeping the registration and state.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, OnDetachFromFrameNodeSkipArkWebCleanupWhenDisabled, TestSize.Level1)
{
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
    pipeline->GetArkWebTransformManager()->callbackId_ = 0;

    // Register while the feature is enabled, then disable it before detaching.
    webPattern->delegateCompositingEnabled_ = true;
    webPattern->ReregisterArkWebTransformHintCallback(pipeline);
    ASSERT_EQ(pipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
    ASSERT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());

    webPattern->delegateCompositingEnabled_ = false;
    webPattern->delegate_ = AceType::MakeRefPtr<WebDelegate>(WeakPtr<PipelineBase>(), nullptr, "web", 0);
    ASSERT_NE(webPattern->delegate_, nullptr);
    auto pattern = AceType::MakeRefPtr<Pattern>();
    FrameNode node("exampleTag", 1, pattern, true, false);
    webPattern->OnDetachFromFrameNode(&node);

    // The cleanup branch is skipped: the callback stays registered and the state is kept.
    EXPECT_EQ(pipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
    EXPECT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());
    EXPECT_EQ(webPattern->transformHintPipeline_.Upgrade(), pipeline);

    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
}

/**
 * @tc.name: SendRotationToGpuProcessFirstRotationIsRecorded
 * @tc.desc: Test the very first rotation is always recorded even when it equals 0, because
 *           arkWebRotation_ is std::optional and an unset value never matches the input.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, SendRotationToGpuProcessFirstRotationIsRecorded, TestSize.Level1)
{
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    EXPECT_FALSE(webPattern->arkWebRotation_.has_value());

    // The first rotation 0 must not be skipped by the dedup branch.
    webPattern->SendRotationToGpuProcess(0, nullptr);
    EXPECT_TRUE(webPattern->arkWebRotation_.has_value());
    EXPECT_EQ(webPattern->arkWebRotation_.value(), 0u);

    // Once recorded, the same rotation is deduplicated and the cached value is kept.
    webPattern->SendRotationToGpuProcess(0, nullptr);
    EXPECT_EQ(webPattern->arkWebRotation_.value(), 0u);
}

/**
 * @tc.name: ArkWebTransformManagerNotifiesRegisteredWebPattern
 * @tc.desc: Test OnTransformHintChanged on the manager drives the callback registered by
 *           WebPattern and routes the rotation into SendRotationToGpuProcess.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, ArkWebTransformManagerNotifiesRegisteredWebPattern, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
    pipeline->GetArkWebTransformManager()->callbackId_ = 0;
    pipeline->GetArkWebTransformManager()->transformHint_ = 0;

    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    webPattern->delegateCompositingEnabled_ = true;
    webPattern->ReregisterArkWebTransformHintCallback(pipeline);
    ASSERT_EQ(pipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
    ASSERT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());

    // Notifying through the manager entry delivers the rotation to the web pattern.
    pipeline->GetArkWebTransformManager()->OnTransformHintChanged(90, nullptr);
    EXPECT_EQ(webPattern->arkWebRotation_, 90u);
    EXPECT_EQ(pipeline->GetArkWebTransformManager()->transformHint_, 90u);

    pipeline->GetArkWebTransformManager()->callbackMap_.clear();
    pipeline->GetArkWebTransformManager()->transformHint_ = 0;
}

/**
 * @tc.name: OnDetachFromFrameNodeArkWebPipelineExpired
 * @tc.desc: Test OnDetachFromFrameNode still clears the local callback state when the registered
 *           pipeline has already been released.
 * @tc.type: FUNC
 */
HWTEST_F(WebPatternNewBranchTestUT, OnDetachFromFrameNodeArkWebPipelineExpired, TestSize.Level1)
{
    auto webPattern = AceType::MakeRefPtr<WebPattern>();
    ASSERT_NE(webPattern, nullptr);
    {
        auto pipeline = AceType::MakeRefPtr<MockPipelineContext>();
        ASSERT_NE(pipeline, nullptr);
        pipeline->GetArkWebTransformManager()->callbackMap_.clear();
        pipeline->GetArkWebTransformManager()->callbackId_ = 0;
        webPattern->delegateCompositingEnabled_ = true;
        webPattern->ReregisterArkWebTransformHintCallback(pipeline);
        ASSERT_EQ(pipeline->GetArkWebTransformManager()->callbackMap_.size(), 1u);
        ASSERT_TRUE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());
        ASSERT_EQ(webPattern->transformHintPipeline_.Upgrade(), pipeline);
    } // the pipeline is released here, only the weak reference remains

    auto pattern = AceType::MakeRefPtr<Pattern>();
    FrameNode node("exampleTag", 1, pattern, true, false);
    webPattern->OnDetachFromFrameNode(&node);

    // The unregister is skipped but the local state is still cleaned up.
    EXPECT_FALSE(webPattern->arkWebTransformHintChangedCallbackId_.has_value());
    EXPECT_EQ(webPattern->transformHintPipeline_.Upgrade(), nullptr);
}
} // namespace OHOS::Ace::NG
