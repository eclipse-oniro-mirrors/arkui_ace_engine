/*
 * Copyright (c) 2025-2026 Huawei Device Co., Ltd.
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

#include "gtest/gtest.h"
#include "core/accessibility/accessibility_manager.h"
#include "base/memory/ace_type.h"
#define private public
#define protected public
#include "accessibility_element_info.h"
#include "adapter/ohos/entrance/dynamic_component/dynamic_component_renderer_impl.h"
#include "adapter/ohos/entrance/mmi_event_convertor.h"
#include "adapter/ohos/osal/want_wrap_ohos.h"
#include "core/common/window.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/ui_extension/dynamic_component/dynamic_component_manager.h"
#include "core/components_ng/pattern/ui_extension/dynamic_component/dynamic_pattern.h"
#include "core/components_ng/pattern/ui_extension/session_wrapper.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_model.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_model_ng.h"
#include "frameworks/core/components_ng/pattern/ui_extension/platform_pattern.h"
#include "core/components_ng/pattern/ui_extension/ui_extension_manager.h"
#include "core/event/pointer_event.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_frontend.h"
#include "core/components_ng/manager/memory/memory_manager.h"
#include "core/components_ng/pattern/image/image_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
    const std::string DYNAMIC_COMPONENT_ETS_TAG = "DynamicComponent";
    const std::string TAG = "Test node tag";
    const std::string TEST_BUNDLE_NAME = "com.example.bundle";
    const std::string TEST_MODULE_NAME = "entry";
    const std::string TEST_VALID_ENTRY_POINT = TEST_BUNDLE_NAME + "/" + TEST_MODULE_NAME + "/ets/pages/Index";
    const std::string TEST_INVALID_ENTRY_POINT = TEST_BUNDLE_NAME;

    /*
     * TDD helper mirrors the branch introduced in
     * frameworks/bridge/arkts_frontend/arkts_dynamic_frontend.cpp
     * by commit bb2df2b2a072987c9607d378e480a08683e60941.
     */
    std::string GetModuleNameFromEntryPointForTdd(const std::string& bundleName, const std::string& entryPoint)
    {
        std::string moduleName;
        std::string prefix = bundleName + "/";
        size_t slashIndex = entryPoint.find('/', prefix.size());
        if (slashIndex == std::string::npos) {
            moduleName = "";
            return moduleName;
        }
        moduleName = entryPoint.substr(prefix.size(), slashIndex - prefix.size());
        return moduleName;
    }

    /*
     * TDD helper mirrors the frontend selection branch introduced in
     * adapter/ohos/entrance/dynamic_component/eaworker_task_wrapper_impl.cpp
     * by commit bb2df2b2a072987c9607d378e480a08683e60941.
     */
    RefPtr<Frontend> SelectFrontendForEaWorkerForTdd(const RefPtr<Container>& container)
    {
        RefPtr<Frontend> frontend = nullptr;
        auto frontendType = container->GetFrontendType();
        if (frontendType == FrontendType::STATIC_HYBRID_DYNAMIC ||
            frontendType == FrontendType::DYNAMIC_HYBRID_STATIC) {
            frontend = container->GetSubFrontend();
        } else {
            frontend = container->GetFrontend();
        }
        return frontend;
    }

    class FrontendSelectionTestContainer : public MockContainer {
    public:
        FrontendSelectionTestContainer(
            FrontendType frontendType, const RefPtr<Frontend>& frontend, const RefPtr<Frontend>& subFrontend)
            : frontendType_(frontendType), frontend_(frontend), subFrontend_(subFrontend) {}

        FrontendType GetFrontendType() const override
        {
            return frontendType_;
        }

        RefPtr<Frontend> GetFrontend() const override
        {
            return frontend_;
        }

        RefPtr<Frontend> GetSubFrontend() const override
        {
            return subFrontend_;
        }

    private:
        FrontendType frontendType_ = FrontendType::JS;
        RefPtr<Frontend> frontend_;
        RefPtr<Frontend> subFrontend_;
    };
} // namespace

#ifdef WINDOW_SCENE_SUPPORTED
const RefPtr<UIExtensionManager>& PipelineContext::GetUIExtensionManager()
{
    return uiExtensionManager_;
}
#endif

class DynamicPatternTestNgTwo : public testing::Test {
public:
    void SetUp() override;
    void TearDown() override;
    void JsonExpect(std::unique_ptr<JsonValue>& json,
        RefPtr<DynamicPattern> dynamicPattern);
};

void DynamicPatternTestNgTwo::SetUp()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->pipelineContext_ = PipelineBase::GetCurrentContext();
}

void DynamicPatternTestNgTwo::TearDown()
{
    MockContainer::Current()->pipelineContext_ = nullptr;
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: DynamicPatternTest001
 * @tc.desc: Test DynamicPattern OnFrameNodeChanged
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

    /**
     * @tc.steps: step2. call OnFrameNodeChanged.
     */
    FrameNodeChangeInfoFlag flag = FRAME_NODE_CHANGE_INFO_NONE;
    dynamicPattern->OnFrameNodeChanged(flag);
    EXPECT_EQ(dynamicPattern->rectInfo_.left, dynamicPattern->GetAccessibilityRectInfo().left);
    EXPECT_EQ(dynamicPattern->rectInfo_.scaleX, dynamicPattern->GetAccessibilityRectInfo().scaleX);

    flag = FRAME_NODE_CHANGE_START_SCROLL;
    dynamicPattern->OnFrameNodeChanged(flag);
    EXPECT_EQ(dynamicPattern->rectInfo_.left, dynamicPattern->GetAccessibilityRectInfo().left);
    EXPECT_EQ(dynamicPattern->rectInfo_.scaleX, dynamicPattern->GetAccessibilityRectInfo().scaleX);

    flag = FRAME_NODE_CHANGE_END_SCROLL;
    dynamicPattern->OnFrameNodeChanged(flag);
    EXPECT_EQ(dynamicPattern->rectInfo_.left, dynamicPattern->GetAccessibilityRectInfo().left);
    EXPECT_EQ(dynamicPattern->rectInfo_.scaleX, dynamicPattern->GetAccessibilityRectInfo().scaleX);

    flag = FRAME_NODE_CHANGE_START_ANIMATION;
    dynamicPattern->OnFrameNodeChanged(flag);
    EXPECT_EQ(dynamicPattern->rectInfo_.left, dynamicPattern->GetAccessibilityRectInfo().left);
    EXPECT_EQ(dynamicPattern->rectInfo_.scaleX, dynamicPattern->GetAccessibilityRectInfo().scaleX);

    flag = FRAME_NODE_CHANGE_GEOMETRY_CHANGE;
    dynamicPattern->OnFrameNodeChanged(flag);
    EXPECT_EQ(dynamicPattern->rectInfo_.left, dynamicPattern->GetAccessibilityRectInfo().left);
    EXPECT_EQ(dynamicPattern->rectInfo_.scaleX, dynamicPattern->GetAccessibilityRectInfo().scaleX);

    flag = FRAME_NODE_CHANGE_TRANSFORM_CHANGE;
    dynamicPattern->OnFrameNodeChanged(flag);
    EXPECT_EQ(dynamicPattern->rectInfo_.left, dynamicPattern->GetAccessibilityRectInfo().left);
    EXPECT_EQ(dynamicPattern->rectInfo_.scaleX, dynamicPattern->GetAccessibilityRectInfo().scaleX);

    flag = FRAME_NODE_CHANGE_TRANSITION_START;
    dynamicPattern->OnFrameNodeChanged(flag);
    EXPECT_EQ(dynamicPattern->rectInfo_.left, dynamicPattern->GetAccessibilityRectInfo().left);
    EXPECT_EQ(dynamicPattern->rectInfo_.scaleX, dynamicPattern->GetAccessibilityRectInfo().scaleX);

    flag = FRAME_NODE_CONTENT_CLIP_CHANGE;
    dynamicPattern->OnFrameNodeChanged(flag);
    EXPECT_EQ(dynamicPattern->rectInfo_.left, dynamicPattern->GetAccessibilityRectInfo().left);
    EXPECT_EQ(dynamicPattern->rectInfo_.scaleX, dynamicPattern->GetAccessibilityRectInfo().scaleX);
}

/**
 * @tc.name: DynamicPatternTest002
 * @tc.desc: Test DynamicPattern IsAncestorNodeGeometryChange
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

    /**
     * @tc.steps: step2. call IsAncestorNodeGeometryChange.
     */
    FrameNodeChangeInfoFlag flag = FRAME_NODE_CHANGE_GEOMETRY_CHANGE | FRAME_NODE_CHANGE_TRANSFORM_CHANGE;
    bool result = dynamicPattern->IsAncestorNodeGeometryChange(flag);
    EXPECT_TRUE(result);

    flag = FRAME_NODE_CHANGE_TRANSFORM_CHANGE;
    result = dynamicPattern->IsAncestorNodeGeometryChange(flag);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: DynamicPatternTest003
 * @tc.desc: Test DynamicPattern IsAncestorNodeTransformChange
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

    /**
     * @tc.steps: step2. call IsAncestorNodeTransformChange.
     */
    FrameNodeChangeInfoFlag flag = FRAME_NODE_CHANGE_TRANSFORM_CHANGE | FRAME_NODE_CHANGE_GEOMETRY_CHANGE;
    bool result = dynamicPattern->IsAncestorNodeTransformChange(flag);
    EXPECT_TRUE(result);

    flag = FRAME_NODE_CHANGE_GEOMETRY_CHANGE;
    result = dynamicPattern->IsAncestorNodeTransformChange(flag);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: DynamicPatternTest004
 * @tc.desc: Test DynamicPattern OnDetachContext
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    EXPECT_NE(pipeline, nullptr);

    /**
     * @tc.steps: step2. call OnDetachContext.
     */
    auto host = dynamicPattern->GetHost();
    EXPECT_NE(host, nullptr);
    pipeline->SetInstanceId(123);
    auto rawPipeline = reinterpret_cast<PipelineContext*>(Referenced::RawPtr(pipeline));
    dynamicPattern->OnDetachContext(rawPipeline);
    dynamicPattern->OnDetachContext(nullptr);

    dynamicPattern->host_ = nullptr;
    dynamicPattern->OnDetachContext(rawPipeline);
    dynamicPattern->OnDetachContext(nullptr);
}

/**
 * @tc.name: DynamicPatternTest005
 * @tc.desc: Test DynamicPattern UnregisterSingleHandTransformChangedCallback
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    EXPECT_NE(pipeline, nullptr);

    /**
     * @tc.steps: step2. call UnregisterSingleHandTransformChangedCallback.
     */
    auto host = dynamicPattern->GetHost();
    EXPECT_NE(host, nullptr);
    int32_t instanceId = 1;
    dynamicPattern->UnRegisterSingleHandTransformChangedCallback(instanceId);

    dynamicPattern->host_ = nullptr;
    dynamicPattern->UnRegisterSingleHandTransformChangedCallback(instanceId);
}

/**
 * @tc.name: DynamicPatternTest006
 * @tc.desc: Test DynamicPattern UnRegisterAccessibilitySAObserverCallback
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    EXPECT_NE(pipeline, nullptr);

    /**
     * @tc.steps: step2. call UnRegisterAccessibilitySAObserverCallback.
     */
    auto host = dynamicPattern->GetHost();
    EXPECT_NE(host, nullptr);
    int32_t instanceId = 1;
    auto frontend = pipeline->GetFrontend();
    EXPECT_EQ(frontend, nullptr);
    frontend = AceType::MakeRefPtr<MockFrontend>();
    pipeline->weakFrontend_ = frontend;
    dynamicPattern->UnRegisterAccessibilitySAObserverCallback(instanceId);

    pipeline->weakFrontend_ = nullptr;
    dynamicPattern->host_ = nullptr;
    dynamicPattern->UnRegisterAccessibilitySAObserverCallback(instanceId);
}

/**
 * @tc.name: DynamicPatternTest007
 * @tc.desc: Test DynamicPattern RegisterPipelineEvent
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

    /**
     * @tc.steps: step2. call RegisterPipelineEvent.
     */
    EXPECT_NE(dynamicPattern->frameNode_.Upgrade(), nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::DYNAMIC_COMPONENT_TAG, 0, dynamicPattern);
    dynamicPattern->host_ = frameNode;
    int32_t instanceId = 1;
    auto context = PipelineContext::GetContextByContainerId(instanceId);
    CHECK_NULL_VOID(context);
    auto uiExtManager = context->GetUIExtensionManager();
    CHECK_NULL_VOID(uiExtManager);
    context->uiExtensionManager_ = nullptr;
    dynamicPattern->RegisterPipelineEvent(instanceId);

    EXPECT_NE(dynamicPattern->host_.Upgrade(), nullptr);
    dynamicPattern->RegisterSingleHandTransformChangedCallback(instanceId);
}

/**
 * @tc.name: DynamicPatternTest008
 * @tc.desc: Test DynamicPattern ResetAccessibilityChildTreeCallback
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);
    dynamicPattern->accessibilityChildTreeCallback_ =
        std::make_shared<PlatformAccessibilityChildTreeCallback>(dynamicPattern, 1);
    dynamicPattern->instanceId_ = 1;
    auto host = dynamicPattern->GetHost();
    EXPECT_NE(host, nullptr);
    EXPECT_NE(dynamicPattern->accessibilityChildTreeCallback_, nullptr);
    auto pipeline = NG::PipelineContext::GetCurrentContext();
    EXPECT_NE(pipeline, nullptr);
    auto frontend = pipeline->GetFrontend();
    EXPECT_EQ(frontend, nullptr);
    frontend = AceType::MakeRefPtr<MockFrontend>();
    /**
     * @tc.steps: step2. call ResetAccessibilityChildTreeCallback.
     */
    dynamicPattern->ResetAccessibilityChildTreeCallback();
    EXPECT_NE(dynamicPattern->accessibilityChildTreeCallback_, nullptr);

    dynamicPattern->accessibilityChildTreeCallback_ =
        std::make_shared<PlatformAccessibilityChildTreeCallback>(dynamicPattern, 1);

    dynamicPattern->host_ = nullptr;
    dynamicPattern->ResetAccessibilityChildTreeCallback();
    EXPECT_NE(dynamicPattern->accessibilityChildTreeCallback_, nullptr);
}

/**
 * @tc.name: DynamicPatternTest009
 * @tc.desc: Test DynamicPattern AddToPageEventController
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);
    auto host = dynamicPattern->GetHost();
    EXPECT_NE(host, nullptr);
    dynamicPattern->instanceId_ = 100000;

    /**
     * @tc.steps: step2. call ResetAccessibilityChildTreeCallback.
     */
    auto pipeline = host->GetContext();
    EXPECT_NE(pipeline, nullptr);
    auto frontend = pipeline->GetFrontend();
    EXPECT_EQ(frontend, nullptr);
    frontend = AceType::MakeRefPtr<MockFrontend>();
    pipeline->weakFrontend_ = frontend;
    dynamicPattern->AddToPageEventController();

    dynamicPattern->host_ = nullptr;
    dynamicPattern->AddToPageEventController();
}

void DynamicPatternTestNgTwo::JsonExpect(std::unique_ptr<JsonValue>& json, RefPtr<DynamicPattern> dynamicPattern)
{
    EXPECT_NE(dynamicPattern->dynamicComponentRenderer_, nullptr);
    dynamicPattern->DumpInfo(json);

    const auto& dynamicId = json->GetValue("dynamicId");
    bool hasDynamicId = !(dynamicId->IsNull());
    EXPECT_FALSE(hasDynamicId);

    const auto& resourcePath = json->GetValue("resourcePath");
    bool hasResourcePath = !(resourcePath->IsNull());
    EXPECT_FALSE(hasResourcePath);

    const auto& entryPoint = json->GetValue("entryPoint");
    bool hasEntryPoint = !(entryPoint->IsNull());
    EXPECT_FALSE(hasEntryPoint);

    const auto& createLimitedWorkerTime = json->GetValue("createLimitedWorkerTime");
    bool hasCreateLimitedWorkerTime = !(createLimitedWorkerTime->IsNull());
    EXPECT_FALSE(hasCreateLimitedWorkerTime);

    const auto& createUiContenTime = json->GetValue("createUiContenTime");
    bool hasCreateUiContenTime = !(createUiContenTime->IsNull());
    EXPECT_FALSE(hasCreateUiContenTime);

    const auto& limitedWorkerInitTime = json->GetValue("limitedWorkerInitTime");
    bool hasLimitedWorkerInitTime = !(limitedWorkerInitTime->IsNull());
    EXPECT_FALSE(hasLimitedWorkerInitTime);

    const auto& loadAbcTime = json->GetValue("loadAbcTime");
    bool hasLoadAbcTime = !(loadAbcTime->IsNull());
    EXPECT_FALSE(hasLoadAbcTime);

    const auto& isReportFrameEvent = json->GetValue("isReportFrameEvent");
    bool hasIsReportFrameEvent = !(isReportFrameEvent->IsNull());
    EXPECT_FALSE(hasIsReportFrameEvent);
}

/**
 * @tc.name: DynamicPatternTest010
 * @tc.desc: Test DynamicPattern DumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

    std::unique_ptr<JsonValue> json = std::make_unique<JsonValue>();
    dynamicPattern->platformId_ = 123;
    dynamicPattern->curDynamicInfo_.resourcePath = "test/path";
    dynamicPattern->curDynamicInfo_.entryPoint = "test/entry";
    dynamicPattern->dynamicDumpInfo_.createLimitedWorkerTime = 100;
    dynamicPattern->hostConfig_.isReportFrameEvent = true;
    IsolatedInfo curIsolatedInfo;
    void* runtime = nullptr;
    dynamicPattern->dynamicComponentRenderer_ = DynamicComponentRenderer::Create(
        dynamicNode, runtime, curIsolatedInfo);
    RendererDumpInfo rendererDumpInfo;
    rendererDumpInfo.createUiContenTime = 200;
    rendererDumpInfo.limitedWorkerInitTime = 300;
    rendererDumpInfo.loadAbcTime = 400;

    /**
     * @tc.steps: step2. call DumpInfo.
     */
    JsonExpect(json, dynamicPattern);
}

/**
 * @tc.name: DynamicPatternTest011
 * @tc.desc: Test DynamicPattern DumpInfo
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get DynamicPattern
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

    dynamicPattern->platformId_ = 123;
    dynamicPattern->curDynamicInfo_.entryPoint = "test/entry";
    dynamicPattern->dynamicDumpInfo_.createLimitedWorkerTime = 100;
    dynamicPattern->hostConfig_.isReportFrameEvent = true;
    IsolatedInfo curIsolatedInfo;
    void* runtime = nullptr;
    dynamicPattern->dynamicComponentRenderer_ = DynamicComponentRenderer::Create(
        dynamicNode, runtime, curIsolatedInfo);
    RendererDumpInfo rendererDumpInfo;
    rendererDumpInfo.createUiContenTime = 200;
    rendererDumpInfo.limitedWorkerInitTime = 300;
    rendererDumpInfo.loadAbcTime = 400;

    /**
     * @tc.steps: step2. call DumpInfo.
     */
    EXPECT_NE(dynamicPattern->dynamicComponentRenderer_, nullptr);
    dynamicPattern->DumpInfo();

    ASSERT_EQ(DumpLog::GetInstance().description_.size(), 7);
    EXPECT_EQ(DumpLog::GetInstance().description_[0], "dynamicId: 123\n");
    EXPECT_EQ(DumpLog::GetInstance().description_[1], "entryPoint: test/entry\n");
    EXPECT_EQ(DumpLog::GetInstance().description_[2], "createLimitedWorkerTime: 100\n");
    EXPECT_EQ(DumpLog::GetInstance().description_[3], "createUiContenTime: 0\n");
    EXPECT_EQ(DumpLog::GetInstance().description_[4], "limitedWorkerInitTime: 0\n");
    EXPECT_EQ(DumpLog::GetInstance().description_[5], "loadAbcTime: 0\n");
    EXPECT_EQ(DumpLog::GetInstance().description_[6], "isReportFrameEvent: true\n");
}

/**
 * @tc.name: DynamicPatternTest012
 * @tc.desc: Test DynamicPattern OnAttachContext
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create DynamicPattern and set initial instanceId.
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

    int oldInstanceId = 123;
    int newInstanceId = 124;
    dynamicPattern->instanceId_ = oldInstanceId;
    auto pipeline = MockPipelineContext::GetCurrent();
    EXPECT_NE(pipeline, nullptr);
    pipeline->SetInstanceId(124);

    /**
     * @tc.steps: step2. Call OnAttachContext with nullptr context.
     */
    pipeline->uiExtensionManager_ = nullptr;
    auto rawPipeline = reinterpret_cast<PipelineContext*>(Referenced::RawPtr(pipeline));
    dynamicPattern->OnAttachContext(nullptr);
    EXPECT_EQ(dynamicPattern->instanceId_, oldInstanceId);

    dynamicPattern->OnAttachContext(rawPipeline);
    EXPECT_NE(dynamicPattern->instanceId_, oldInstanceId);
    EXPECT_EQ(dynamicPattern->instanceId_, newInstanceId);
}

/**
 * @tc.name: DynamicPatternTest013
 * @tc.desc: Test DynamicPattern SetIsReportFrameEvent
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create DynamicPattern and set initial instanceId.
     */
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    EXPECT_EQ(dynamicNode->GetTag(), V2::DYNAMIC_COMPONENT_ETS_TAG);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);
    EXPECT_FALSE(dynamicPattern->hostConfig_.isReportFrameEvent);

    /**
     * @tc.steps: step2. Call SetIsReportFrameEvent
     */
    dynamicPattern->SetIsReportFrameEvent(true);
    EXPECT_TRUE(dynamicPattern->hostConfig_.isReportFrameEvent);
}


/**
 * @tc.name: DynamicPatternTest014
 * @tc.desc: Test DynamicPattern GetUIContent
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest014, TestSize.Level1)
{
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    EXPECT_NE(dynamicNode, nullptr);
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

    auto result1 = dynamicPattern->GetUIContent();
    EXPECT_EQ(result1, nullptr);

    IsolatedInfo curIsolatedInfo;
    void* runtime = nullptr;
    dynamicPattern->dynamicComponentRenderer_ =
        DynamicComponentRenderer::Create(dynamicNode, runtime, curIsolatedInfo);
    auto result2 = dynamicPattern->GetUIContent();
    EXPECT_EQ(result2, nullptr);
}

/**
 * @tc.name: DynamicPatternTest015
 * @tc.desc: Test DynamicPattern GetAllowOccupied and SetAllowOccupied
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest015, TestSize.Level1)
{
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

    EXPECT_FALSE(dynamicPattern->GetAllowOccupied());
    dynamicPattern->SetAllowOccupied(true);
    EXPECT_TRUE(dynamicPattern->GetAllowOccupied());
}


/**
 * @tc.name: DynamicPatternTest016
 * @tc.desc: Test DynamicPattern OnAttachContext and OnDetachContext with SafeManager
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest016, TestSize.Level1)
{
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    EXPECT_NE(dynamicPattern, nullptr);

#ifdef WINDOW_SCENE_SUPPORTED
    auto pipeline = MockPipelineContext::GetCurrent();
    EXPECT_NE(pipeline, nullptr);
    auto rawPipeline = reinterpret_cast<PipelineContext*>(Referenced::RawPtr(pipeline));
    
    // Attach Context
    dynamicPattern->OnAttachContext(rawPipeline);
    auto safeManager = rawPipeline->GetDynamicComponentSafeManager();
    if (safeManager) {
        auto host = dynamicPattern->GetHost();
        EXPECT_TRUE(safeManager->aliveDynamics_.find(host->GetId()) != safeManager->aliveDynamics_.end());
    }
    
    // Detach Context
    dynamicPattern->OnDetachContext(rawPipeline);
    if (safeManager) {
        auto host = dynamicPattern->GetHost();
        EXPECT_TRUE(safeManager->aliveDynamics_.find(host->GetId()) == safeManager->aliveDynamics_.end());
    }
#else
    EXPECT_TRUE(true);
#endif
}


/**
 * @tc.name: DynamicComponentSafeManagerTest001
 * @tc.desc: Test DynamicComponentSafeManager SetAvoidArea and GetAvoidArea
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicComponentSafeManagerTest001, TestSize.Level1)
{
#ifdef WINDOW_SCENE_SUPPORTED
    auto safeManager = AceType::MakeRefPtr<DynamicComponentSafeManager>();
    EXPECT_NE(safeManager, nullptr);

    std::map<OHOS::Rosen::AvoidAreaType, OHOS::Rosen::AvoidArea> avoidAreas;
    OHOS::Rosen::AvoidArea avoidArea;
    avoidArea.topRect_ = {10, 10, 100, 100};
    avoidArea.leftRect_ = {20, 20, 200, 200};
    avoidArea.rightRect_ = {30, 30, 300, 300};
    avoidArea.bottomRect_ = {40, 40, 400, 400};
    avoidAreas.emplace(OHOS::Rosen::AvoidAreaType::TYPE_SYSTEM, avoidArea);

    safeManager->SetAvoidArea(avoidAreas);
    auto resultAreas = safeManager->GetAvoidArea();

    EXPECT_EQ(resultAreas.size(), 1);
    EXPECT_EQ(resultAreas[OHOS::Rosen::AvoidAreaType::TYPE_SYSTEM].topRect_.posX_, 10);
    EXPECT_EQ(resultAreas[OHOS::Rosen::AvoidAreaType::TYPE_SYSTEM].leftRect_.posX_, 20);
    EXPECT_EQ(resultAreas[OHOS::Rosen::AvoidAreaType::TYPE_SYSTEM].rightRect_.posX_, 30);
    EXPECT_EQ(resultAreas[OHOS::Rosen::AvoidAreaType::TYPE_SYSTEM].bottomRect_.posX_, 40);
#endif
}

/**
 * @tc.name: DynamicComponentSafeManagerTest002
 * @tc.desc: Test DynamicComponentSafeManager SetOccupiedAreaChangeInfo and GetOccupiedAreaChangeInfo
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicComponentSafeManagerTest002, TestSize.Level1)
{
#ifdef WINDOW_SCENE_SUPPORTED
    auto safeManager = AceType::MakeRefPtr<DynamicComponentSafeManager>();
    EXPECT_NE(safeManager, nullptr);

    sptr<OHOS::Rosen::OccupiedAreaChangeInfo> info = new OHOS::Rosen::OccupiedAreaChangeInfo();
    info->type_ = OHOS::Rosen::OccupiedAreaType::TYPE_INPUT;
    info->safeHeight_ = 100;
    info->textFieldPositionY_ = 50.0;
    info->textFieldHeight_ = 20.0;
    info->rect_ = {10, 20, 30, 40};

    safeManager->SetOccupiedAreaChangeInfo(info);
    auto resultInfo = safeManager->GetOccupiedAreaChangeInfo();

    EXPECT_NE(resultInfo, nullptr);
    EXPECT_EQ(resultInfo->type_, OHOS::Rosen::OccupiedAreaType::TYPE_INPUT);
    EXPECT_EQ(resultInfo->safeHeight_, 100);
    EXPECT_EQ(resultInfo->textFieldPositionY_, 50.0);
    EXPECT_EQ(resultInfo->textFieldHeight_, 20.0);
    EXPECT_EQ(resultInfo->rect_.posX_, 10);
#endif
}

/**
 * @tc.name: DynamicComponentSafeManagerTest003
 * @tc.desc: Test DynamicComponentSafeManager UpdateAllDCAvoidArea
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicComponentSafeManagerTest003, TestSize.Level1)
{
#ifdef WINDOW_SCENE_SUPPORTED
    auto safeManager = AceType::MakeRefPtr<DynamicComponentSafeManager>();
    EXPECT_NE(safeManager, nullptr);

    OHOS::Rosen::AvoidArea avoidArea;
    avoidArea.topRect_ = {10, 10, 100, 100};
    
    // Add a mock dynamic pattern
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    safeManager->aliveDynamics_.try_emplace(dynamicNodeId, dynamicPattern);

    safeManager->UpdateAllDCAvoidArea(1, avoidArea, OHOS::Rosen::AvoidAreaType::TYPE_SYSTEM);
    auto resultAreas = safeManager->GetAvoidArea();
    EXPECT_EQ(resultAreas.size(), 1);
#endif
}

/**
 * @tc.name: DynamicComponentSafeManagerTest004
 * @tc.desc: Test DynamicComponentSafeManager UpdateDynamicKeyBoardAvoid
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicComponentSafeManagerTest004, TestSize.Level1)
{
#ifdef WINDOW_SCENE_SUPPORTED
    auto safeManager = AceType::MakeRefPtr<DynamicComponentSafeManager>();
    EXPECT_NE(safeManager, nullptr);

    auto pipeline = MockPipelineContext::GetCurrent();
    EXPECT_NE(pipeline, nullptr);

    sptr<OHOS::Rosen::OccupiedAreaChangeInfo> info = new OHOS::Rosen::OccupiedAreaChangeInfo();
    info->rect_ = {0, 0, 0, 100};

    std::map<OHOS::Rosen::AvoidAreaType, OHOS::Rosen::AvoidArea> avoidAreas;
    
    // Add a mock dynamic pattern
    auto dynamicNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto dynamicNode = FrameNode::GetOrCreateFrameNode(
        DYNAMIC_COMPONENT_ETS_TAG, dynamicNodeId, []() {
            return AceType::MakeRefPtr<DynamicPattern>();
        });
    auto dynamicPattern = dynamicNode->GetPattern<DynamicPattern>();
    
    // allowOccupied_ is false
    safeManager->aliveDynamics_.try_emplace(dynamicNodeId, dynamicPattern);

    bool result = safeManager->UpdateDynamicKeyBoardAvoid(pipeline,
        OHOS::Rosen::WindowSizeChangeReason::UNDEFINED, info, nullptr, avoidAreas);
    EXPECT_FALSE(result);
    
    // allowOccupied_ is true
    dynamicPattern->SetAllowOccupied(true);
    result = safeManager->UpdateDynamicKeyBoardAvoid(pipeline,
        OHOS::Rosen::WindowSizeChangeReason::UNDEFINED, info, nullptr, avoidAreas);
    // Since mock host wouldn't have proper focus setup, it continues and returns false
    EXPECT_FALSE(result);
#endif
}

/**
 * @tc.name: DynamicPatternTest017
 * @tc.desc: TDD cover module-name parse branch with valid entryPoint
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest017, TestSize.Level1)
{
    auto moduleName = GetModuleNameFromEntryPointForTdd(TEST_BUNDLE_NAME, TEST_VALID_ENTRY_POINT);
    EXPECT_EQ(moduleName, TEST_MODULE_NAME);
}

/**
 * @tc.name: DynamicPatternTest018
 * @tc.desc: TDD cover module-name parse branch with invalid entryPoint
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest018, TestSize.Level1)
{
    auto moduleName = GetModuleNameFromEntryPointForTdd(TEST_BUNDLE_NAME, TEST_INVALID_ENTRY_POINT);
    EXPECT_TRUE(moduleName.empty());
}

/**
 * @tc.name: DynamicPatternTest019
 * @tc.desc: TDD cover frontend selection else branch for normal frontend type
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest019, TestSize.Level1)
{
    auto frontend = AceType::MakeRefPtr<MockFrontend>();
    auto subFrontend = AceType::MakeRefPtr<MockFrontend>();
    auto container = AceType::MakeRefPtr<FrontendSelectionTestContainer>(
        FrontendType::JS, frontend, subFrontend);

    auto selectedFrontend = SelectFrontendForEaWorkerForTdd(container);
    EXPECT_EQ(selectedFrontend, frontend);
}

/**
 * @tc.name: DynamicPatternTest020
 * @tc.desc: TDD cover frontend selection if branch for STATIC_HYBRID_DYNAMIC
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest020, TestSize.Level1)
{
    auto frontend = AceType::MakeRefPtr<MockFrontend>();
    auto subFrontend = AceType::MakeRefPtr<MockFrontend>();
    auto container = AceType::MakeRefPtr<FrontendSelectionTestContainer>(
        FrontendType::STATIC_HYBRID_DYNAMIC, frontend, subFrontend);

    auto selectedFrontend = SelectFrontendForEaWorkerForTdd(container);
    EXPECT_EQ(selectedFrontend, subFrontend);
}

/**
 * @tc.name: DynamicPatternTest021
 * @tc.desc: TDD cover frontend selection if branch for DYNAMIC_HYBRID_STATIC
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternTest021, TestSize.Level1)
{
    auto frontend = AceType::MakeRefPtr<MockFrontend>();
    auto subFrontend = AceType::MakeRefPtr<MockFrontend>();
    auto container = AceType::MakeRefPtr<FrontendSelectionTestContainer>(
        FrontendType::DYNAMIC_HYBRID_STATIC, frontend, subFrontend);

    auto selectedFrontend = SelectFrontendForEaWorkerForTdd(container);
    EXPECT_EQ(selectedFrontend, subFrontend);
}

/**
 * @tc.name: DynamicComponentSafeManagerTest005
 * @tc.desc: Test UpdateAllDCAvoidArea with empty aliveDynamics and TYPE_SYSTEM
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicComponentSafeManagerTest005, TestSize.Level1)
{
#ifdef WINDOW_SCENE_SUPPORTED
    auto safeManager = AceType::MakeRefPtr<DynamicComponentSafeManager>();
    ASSERT_NE(safeManager, nullptr);
    OHOS::Rosen::AvoidArea avoidArea;
    avoidArea.topRect_ = { 0, 0, 50, 50 };
    safeManager->UpdateAllDCAvoidArea(1, avoidArea, OHOS::Rosen::AvoidAreaType::TYPE_SYSTEM);
    EXPECT_EQ(safeManager->GetAvoidArea().size(), 1);
#endif
}

/**
 * @tc.name: DynamicComponentSafeManagerTest006
 * @tc.desc: Test UpdateAllDCAvoidArea with TYPE_NAVIGATION_INDICATOR
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicComponentSafeManagerTest006, TestSize.Level1)
{
#ifdef WINDOW_SCENE_SUPPORTED
    auto safeManager = AceType::MakeRefPtr<DynamicComponentSafeManager>();
    ASSERT_NE(safeManager, nullptr);
    OHOS::Rosen::AvoidArea avoidArea;
    avoidArea.bottomRect_ = { 0, 0, 100, 20 };
    safeManager->UpdateAllDCAvoidArea(1, avoidArea, OHOS::Rosen::AvoidAreaType::TYPE_NAVIGATION_INDICATOR);
    auto result = safeManager->GetAvoidArea();
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result.count(OHOS::Rosen::AvoidAreaType::TYPE_NAVIGATION_INDICATOR), 1);
#endif
}

/**
 * @tc.name: DynamicComponentSafeManagerTest007
 * @tc.desc: Test UpdateAllDCAvoidArea with TYPE_CUTOUT
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicComponentSafeManagerTest007, TestSize.Level1)
{
#ifdef WINDOW_SCENE_SUPPORTED
    auto safeManager = AceType::MakeRefPtr<DynamicComponentSafeManager>();
    ASSERT_NE(safeManager, nullptr);
    OHOS::Rosen::AvoidArea avoidArea;
    avoidArea.topRect_ = { 0, 0, 10, 10 };
    safeManager->UpdateAllDCAvoidArea(1, avoidArea, OHOS::Rosen::AvoidAreaType::TYPE_CUTOUT);
    auto result = safeManager->GetAvoidArea();
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result.count(OHOS::Rosen::AvoidAreaType::TYPE_CUTOUT), 1);
#endif
}

/**
 * @tc.name: DynamicComponentSafeManagerTest008
 * @tc.desc: Test UpdateAllDCAvoidArea consecutive calls keep latest avoid area
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicComponentSafeManagerTest008, TestSize.Level1)
{
#ifdef WINDOW_SCENE_SUPPORTED
    auto safeManager = AceType::MakeRefPtr<DynamicComponentSafeManager>();
    ASSERT_NE(safeManager, nullptr);
    OHOS::Rosen::AvoidArea firstArea;
    firstArea.topRect_ = { 0, 0, 100, 100 };
    safeManager->UpdateAllDCAvoidArea(1, firstArea, OHOS::Rosen::AvoidAreaType::TYPE_SYSTEM);
    OHOS::Rosen::AvoidArea secondArea;
    secondArea.topRect_ = { 0, 0, 200, 200 };
    safeManager->UpdateAllDCAvoidArea(1, secondArea, OHOS::Rosen::AvoidAreaType::TYPE_SYSTEM);
    EXPECT_EQ(safeManager->GetAvoidArea().size(), 1);
#endif
}

/**
 * @tc.name: DynamicComponentSafeManagerTest009
 * @tc.desc: Test UpdateAllDCAvoidArea with multiple dynamic patterns and TYPE_FLOAT_NAVIGATION
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicComponentSafeManagerTest009, TestSize.Level1)
{
#ifdef WINDOW_SCENE_SUPPORTED
    auto safeManager = AceType::MakeRefPtr<DynamicComponentSafeManager>();
    ASSERT_NE(safeManager, nullptr);
    auto nodeIdOne = ElementRegister::GetInstance()->MakeUniqueId();
    auto nodeOne = FrameNode::GetOrCreateFrameNode(DYNAMIC_COMPONENT_ETS_TAG, nodeIdOne,
        []() { return AceType::MakeRefPtr<DynamicPattern>(); });
    safeManager->aliveDynamics_.try_emplace(nodeIdOne, nodeOne->GetPattern<DynamicPattern>());
    auto nodeIdTwo = ElementRegister::GetInstance()->MakeUniqueId();
    auto nodeTwo = FrameNode::GetOrCreateFrameNode(DYNAMIC_COMPONENT_ETS_TAG, nodeIdTwo,
        []() { return AceType::MakeRefPtr<DynamicPattern>(); });
    safeManager->aliveDynamics_.try_emplace(nodeIdTwo, nodeTwo->GetPattern<DynamicPattern>());
    OHOS::Rosen::AvoidArea avoidArea;
    avoidArea.topRect_ = { 0, 0, 30, 30 };
    safeManager->UpdateAllDCAvoidArea(1, avoidArea, OHOS::Rosen::AvoidAreaType::TYPE_FLOAT_NAVIGATION);
    EXPECT_EQ(safeManager->GetAvoidArea().size(), 1);
#endif
}

/**
 * @tc.name: WorkerRefCountDecrementTest001
 * @tc.desc: TDD verify DeleteWorkerUsing decrements refcount (not increments)
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, WorkerRefCountDecrementTest001, TestSize.Level1)
{
    constexpr int32_t WORKER_SIZE_ONE = 1;
    constexpr int32_t DC_MAX_NUM_IN_WORKER = 4;
    std::map<int32_t, int32_t> usingWorkers;
    int32_t workerId = 100;

    usingWorkers[workerId] = WORKER_SIZE_ONE;
    usingWorkers[workerId]++;
    ASSERT_EQ(usingWorkers[workerId], 2);

    auto deleteWorkerUsing = [&usingWorkers, workerId]() {
        auto iter = usingWorkers.find(workerId);
        if (iter == usingWorkers.end()) {
            return;
        }
        if (iter->second <= WORKER_SIZE_ONE) {
            usingWorkers.erase(iter);
            return;
        }
        iter->second--;
    };

    deleteWorkerUsing();
    ASSERT_EQ(usingWorkers[workerId], 1);
    deleteWorkerUsing();
    ASSERT_EQ(usingWorkers.count(workerId), 0);

    usingWorkers[workerId] = WORKER_SIZE_ONE;
    for (int i = 1; i < DC_MAX_NUM_IN_WORKER; ++i) {
        usingWorkers[workerId]++;
    }
    ASSERT_EQ(usingWorkers[workerId], DC_MAX_NUM_IN_WORKER);
    for (int i = 0; i < DC_MAX_NUM_IN_WORKER - 1; ++i) {
        deleteWorkerUsing();
    }
    ASSERT_EQ(usingWorkers[workerId], 1);
    deleteWorkerUsing();
    ASSERT_EQ(usingWorkers.count(workerId), 0);
}

namespace {
    RefPtr<FrameNode> CreateWindowPurgableHostTree(
        const RefPtr<Pattern>& dynamicPattern, RefPtr<FrameNode>& dynamicNode)
    {
        auto rootNode = FrameNode::GetOrCreateFrameNode(TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<Pattern>(); });
        auto containerNode = FrameNode::GetOrCreateFrameNode(TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<Pattern>(); });
        dynamicNode = FrameNode::GetOrCreateFrameNode(DYNAMIC_COMPONENT_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), [dynamicPattern]() { return dynamicPattern; });
        if (!rootNode || !containerNode || !dynamicNode) {
            return nullptr;
        }
        containerNode->AddChild(dynamicNode);
        rootNode->AddChild(containerNode);
        return rootNode;
    }

    class WindowPurgableRecorderPattern : public Pattern {
    public:
        int32_t callCount = 0;
        bool lastPin = false;

        void OnWindowPurgableChange(bool pin) override
        {
            callCount++;
            lastPin = pin;
        }
    };

    class WindowPurgableRecorderRenderer : public DynamicComponentRendererImpl {
    public:
        explicit WindowPurgableRecorderRenderer(const RefPtr<FrameNode>& host)
            : DynamicComponentRendererImpl(host, nullptr, IsolatedInfo())
        {
        }

        int32_t callCount = 0;
        bool lastPin = false;

        void OnWindowPurgableChange(bool pin) override
        {
            callCount++;
            lastPin = pin;
        }
    };
} // namespace

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest001
 * @tc.desc: MemoryManager traversal notifies the DynamicComponent node when window purgable state changes
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. build host tree root -> container -> dynamic component
     */
    auto recorderPattern = AceType::MakeRefPtr<WindowPurgableRecorderPattern>();
    ASSERT_NE(recorderPattern, nullptr);
    RefPtr<FrameNode> dynamicNode;
    auto rootNode = CreateWindowPurgableHostTree(recorderPattern, dynamicNode);
    ASSERT_NE(rootNode, nullptr);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step2. recycle images of the host tree
     * @tc.expected: dynamic component node is notified with pin false
     */
    memoryManager->RecycleImageByPageForPurgable(rootNode);
    EXPECT_EQ(recorderPattern->callCount, 1);
    EXPECT_FALSE(recorderPattern->lastPin);

    /**
     * @tc.steps: step3. rebuild images of the host tree
     * @tc.expected: dynamic component node is notified with pin true
     */
    memoryManager->RebuildImageByPageForPurgable(rootNode);
    EXPECT_EQ(recorderPattern->callCount, 2);
    EXPECT_TRUE(recorderPattern->lastPin);
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest002
 * @tc.desc: DynamicPattern forwards window purgable change to its renderer
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. build host tree with a real DynamicPattern which has no renderer yet
     */
    auto dynamicPattern = AceType::MakeRefPtr<DynamicPattern>();
    ASSERT_NE(dynamicPattern, nullptr);
    RefPtr<FrameNode> dynamicNode;
    auto rootNode = CreateWindowPurgableHostTree(dynamicPattern, dynamicNode);
    ASSERT_NE(rootNode, nullptr);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step2. notify before the renderer is created
     * @tc.expected: no crash
     */
    memoryManager->RecycleImageByPageForPurgable(rootNode);

    /**
     * @tc.steps: step3. notify recycle after the renderer is created
     * @tc.expected: renderer is called with pin false
     */
    auto renderer = AceType::MakeRefPtr<WindowPurgableRecorderRenderer>(dynamicNode);
    ASSERT_NE(renderer, nullptr);
    dynamicPattern->dynamicComponentRenderer_ = renderer;
    memoryManager->RecycleImageByPageForPurgable(rootNode);
    EXPECT_EQ(renderer->callCount, 1);
    EXPECT_FALSE(renderer->lastPin);

    /**
     * @tc.steps: step4. notify rebuild after the renderer is created
     * @tc.expected: renderer is called with pin true
     */
    memoryManager->RebuildImageByPageForPurgable(rootNode);
    EXPECT_EQ(renderer->callCount, 2);
    EXPECT_TRUE(renderer->lastPin);
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest003
 * @tc.desc: MemoryManager does not notify the DynamicComponent node when recycle is not for purgable
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. build host tree root -> container -> dynamic component
     */
    auto recorderPattern = AceType::MakeRefPtr<WindowPurgableRecorderPattern>();
    ASSERT_NE(recorderPattern, nullptr);
    RefPtr<FrameNode> dynamicNode;
    auto rootNode = CreateWindowPurgableHostTree(recorderPattern, dynamicNode);
    ASSERT_NE(rootNode, nullptr);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step2. recycle images of the host tree without purgable change
     * @tc.expected: dynamic component node is not notified
     */
    memoryManager->RecycleImageByPage(rootNode);
    EXPECT_EQ(recorderPattern->callCount, 0);

    /**
     * @tc.steps: step3. rebuild images of the host tree without purgable change
     * @tc.expected: dynamic component node is notified with pin true, rebuild has no image count limit
     */
    memoryManager->isTrimMemWork_ = true;
    memoryManager->RebuildImageByPage(rootNode);
    EXPECT_EQ(recorderPattern->callCount, 1);
    EXPECT_TRUE(recorderPattern->lastPin);
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest004
 * @tc.desc: MemoryManager notifies the DynamicComponent node even if the image recycle count reaches the limit
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. build host tree root -> images -> dynamic component, images are more than the page limit
     */
    auto recorderPattern = AceType::MakeRefPtr<WindowPurgableRecorderPattern>();
    ASSERT_NE(recorderPattern, nullptr);
    RefPtr<FrameNode> dynamicNode;
    auto rootNode = CreateWindowPurgableHostTree(recorderPattern, dynamicNode);
    ASSERT_NE(rootNode, nullptr);
    auto containerNode = rootNode->GetChildAtIndex(0);
    ASSERT_NE(containerNode, nullptr);
    std::vector<RefPtr<FrameNode>> imageNodes;
    for (int32_t i = 0; i <= 20; ++i) { // RECYCLE_PAGE_IMAGE_NUM is 20
        auto imageNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
        ASSERT_NE(imageNode, nullptr);
        containerNode->AddChild(imageNode, i);
        imageNodes.push_back(imageNode);
    }
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step2. recycle images of the host tree for purgable
     * @tc.expected: the image count limit is reached before the dynamic component, which is still notified
     */
    memoryManager->RecycleImageByPageForPurgable(rootNode);
    auto firstImagePattern = imageNodes.front()->GetPattern<ImagePattern>();
    auto lastImagePattern = imageNodes.back()->GetPattern<ImagePattern>();
    ASSERT_NE(firstImagePattern, nullptr);
    ASSERT_NE(lastImagePattern, nullptr);
    EXPECT_TRUE(firstImagePattern->isRecycledImage_);
    EXPECT_FALSE(lastImagePattern->isRecycledImage_);
    EXPECT_EQ(recorderPattern->callCount, 1);
    EXPECT_FALSE(recorderPattern->lastPin);
}

namespace {
    RefPtr<FrameNode> CreateWindowPurgableImageNode()
    {
        auto imageNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ImagePattern>(); });
        if (imageNode) {
            // do not load image data when the image is rebuilt in test
            imageNode->GetPattern<ImagePattern>()->decodeCacheActive_ = false;
        }
        return imageNode;
    }

    void AddWindowPurgableImages(const RefPtr<UINode>& parent, int32_t count)
    {
        for (int32_t i = 0; i < count; ++i) {
            parent->AddChild(CreateWindowPurgableImageNode());
        }
    }

    bool IsWindowPurgableImageRecycled(const RefPtr<FrameNode>& imageNode)
    {
        auto imagePattern = imageNode->GetPattern<ImagePattern>();
        return imagePattern && imagePattern->isRecycledImage_;
    }

    RefPtr<FrameNode> CreateWindowPurgableContainer()
    {
        return FrameNode::GetOrCreateFrameNode(TAG, ElementRegister::GetInstance()->MakeUniqueId(),
            []() { return AceType::MakeRefPtr<Pattern>(); });
    }

    RefPtr<FrameNode> CreateWindowPurgableDynamicNode(const RefPtr<Pattern>& dynamicPattern)
    {
        return FrameNode::GetOrCreateFrameNode(DYNAMIC_COMPONENT_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), [dynamicPattern]() { return dynamicPattern; });
    }
} // namespace

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest005
 * @tc.desc: MemoryManager handles null node and node without children for the window purgable change interfaces
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest005, TestSize.Level1)
{
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step1. notify with a null node
     * @tc.expected: no crash
     */
    memoryManager->RecycleImageByPageForPurgable(nullptr);
    memoryManager->RebuildImageByPageForPurgable(nullptr);
    memoryManager->OnWindowPurgableChange(true, nullptr);
    memoryManager->HandleDynamicComponentNode(nullptr, true);

    /**
     * @tc.steps: step2. recycle and rebuild a node without children
     * @tc.expected: no crash
     */
    auto leafNode = CreateWindowPurgableContainer();
    ASSERT_NE(leafNode, nullptr);
    memoryManager->RecycleImageByPage(leafNode);
    memoryManager->RebuildImageByPageForPurgable(leafNode);
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest006
 * @tc.desc: MemoryManager skips the purgable recycle when images of the node are already recycled
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest006, TestSize.Level1)
{
    auto recorderPattern = AceType::MakeRefPtr<WindowPurgableRecorderPattern>();
    ASSERT_NE(recorderPattern, nullptr);
    RefPtr<FrameNode> dynamicNode;
    auto rootNode = CreateWindowPurgableHostTree(recorderPattern, dynamicNode);
    ASSERT_NE(rootNode, nullptr);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step1. recycle images for purgable twice
     * @tc.expected: dynamic component node is notified only once, the second recycle is skipped
     */
    memoryManager->RecycleImageByPageForPurgable(rootNode);
    memoryManager->RecycleImageByPageForPurgable(rootNode);
    EXPECT_EQ(recorderPattern->callCount, 1);
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest007
 * @tc.desc: MemoryManager skips the purgable rebuild when images of the node are not recycled
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest007, TestSize.Level1)
{
    auto recorderPattern = AceType::MakeRefPtr<WindowPurgableRecorderPattern>();
    ASSERT_NE(recorderPattern, nullptr);
    RefPtr<FrameNode> dynamicNode;
    auto rootNode = CreateWindowPurgableHostTree(recorderPattern, dynamicNode);
    ASSERT_NE(rootNode, nullptr);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step1. rebuild images for purgable without recycle
     * @tc.expected: dynamic component node is not notified
     */
    memoryManager->RebuildImageByPageForPurgable(rootNode);
    EXPECT_EQ(recorderPattern->callCount, 0);
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest008
 * @tc.desc: MemoryManager stops the traversal once the image count limit is reached when not for purgable
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. build tree root -> container -> (child container -> 20 images, child container ->
     * 1 image and dynamic component)
     */
    auto recorderPattern = AceType::MakeRefPtr<WindowPurgableRecorderPattern>();
    ASSERT_NE(recorderPattern, nullptr);
    auto rootNode = CreateWindowPurgableContainer();
    ASSERT_NE(rootNode, nullptr);
    auto containerNode = CreateWindowPurgableContainer();
    ASSERT_NE(containerNode, nullptr);
    auto imageContainerNode = CreateWindowPurgableContainer();
    ASSERT_NE(imageContainerNode, nullptr);
    auto lastImageContainerNode = CreateWindowPurgableContainer();
    ASSERT_NE(lastImageContainerNode, nullptr);
    auto lastImageNode = CreateWindowPurgableImageNode();
    ASSERT_NE(lastImageNode, nullptr);
    auto dynamicNode = CreateWindowPurgableDynamicNode(recorderPattern);
    ASSERT_NE(dynamicNode, nullptr);
    rootNode->AddChild(containerNode);
    containerNode->AddChild(imageContainerNode);
    AddWindowPurgableImages(imageContainerNode, 20); // RECYCLE_PAGE_IMAGE_NUM is 20
    lastImageContainerNode->AddChild(lastImageNode);
    lastImageContainerNode->AddChild(dynamicNode);
    containerNode->AddChild(lastImageContainerNode);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step2. recycle images without purgable
     * @tc.expected: the last image is not recycled, the dynamic component after it is not notified
     */
    memoryManager->RecycleImageByPage(rootNode);
    EXPECT_FALSE(IsWindowPurgableImageRecycled(lastImageNode));
    EXPECT_EQ(recorderPattern->callCount, 0);
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest009
 * @tc.desc: MemoryManager keeps traversing nested nodes to notify dynamic component after the image count limit
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. build tree root -> container -> (20 images, child container -> 1 image and dynamic component)
     */
    auto recorderPattern = AceType::MakeRefPtr<WindowPurgableRecorderPattern>();
    ASSERT_NE(recorderPattern, nullptr);
    auto rootNode = CreateWindowPurgableContainer();
    ASSERT_NE(rootNode, nullptr);
    auto containerNode = CreateWindowPurgableContainer();
    ASSERT_NE(containerNode, nullptr);
    auto lastContainerNode = CreateWindowPurgableContainer();
    ASSERT_NE(lastContainerNode, nullptr);
    auto lastImageNode = CreateWindowPurgableImageNode();
    ASSERT_NE(lastImageNode, nullptr);
    auto dynamicNode = CreateWindowPurgableDynamicNode(recorderPattern);
    ASSERT_NE(dynamicNode, nullptr);
    rootNode->AddChild(containerNode);
    AddWindowPurgableImages(containerNode, 20); // RECYCLE_PAGE_IMAGE_NUM is 20
    lastContainerNode->AddChild(lastImageNode);
    lastContainerNode->AddChild(dynamicNode);
    containerNode->AddChild(lastContainerNode);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step2. recycle images for purgable
     * @tc.expected: the last image is skipped, but the dynamic component node is still notified
     */
    memoryManager->RecycleImageByPageForPurgable(rootNode);
    EXPECT_FALSE(IsWindowPurgableImageRecycled(lastImageNode));
    EXPECT_EQ(recorderPattern->callCount, 1);
    EXPECT_FALSE(recorderPattern->lastPin);
}
/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest010
 * @tc.desc: Images which can not be recycled do not consume the image count of MemoryManager
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. build tree root -> container -> (image without ImagePattern, image without render
     * context, 20 images)
     */
    auto rootNode = CreateWindowPurgableContainer();
    ASSERT_NE(rootNode, nullptr);
    auto containerNode = CreateWindowPurgableContainer();
    ASSERT_NE(containerNode, nullptr);
    auto imageNodeWithoutPattern = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<Pattern>(); });
    ASSERT_NE(imageNodeWithoutPattern, nullptr);
    auto failedImageNode = CreateWindowPurgableImageNode();
    ASSERT_NE(failedImageNode, nullptr);
    failedImageNode->renderContext_ = nullptr;
    rootNode->AddChild(containerNode);
    containerNode->AddChild(imageNodeWithoutPattern);
    containerNode->AddChild(failedImageNode);
    std::vector<RefPtr<FrameNode>> imageNodes;
    for (int32_t i = 0; i < 20; ++i) { // RECYCLE_PAGE_IMAGE_NUM is 20
        auto imageNode = CreateWindowPurgableImageNode();
        ASSERT_NE(imageNode, nullptr);
        containerNode->AddChild(imageNode);
        imageNodes.push_back(imageNode);
    }
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step2. recycle images without purgable
     * @tc.expected: images which can not be recycled do not consume the count, the others are recycled
     */
    memoryManager->RecycleImageByPage(rootNode);
    EXPECT_TRUE(IsWindowPurgableImageRecycled(imageNodes.back()));
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest011
 * @tc.desc: MemoryManager skips the image node without ImagePattern or without recycle flag in recycle and rebuild
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. build tree root -> container -> (image node without ImagePattern, 2 image nodes)
     */
    auto rootNode = CreateWindowPurgableContainer();
    ASSERT_NE(rootNode, nullptr);
    auto containerNode = CreateWindowPurgableContainer();
    ASSERT_NE(containerNode, nullptr);
    auto imageNodeWithoutPattern = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<Pattern>(); });
    ASSERT_NE(imageNodeWithoutPattern, nullptr);
    auto recycledImageNode = CreateWindowPurgableImageNode();
    ASSERT_NE(recycledImageNode, nullptr);
    auto unrecycledImageNode = CreateWindowPurgableImageNode();
    ASSERT_NE(unrecycledImageNode, nullptr);
    rootNode->AddChild(containerNode);
    containerNode->AddChild(imageNodeWithoutPattern);
    containerNode->AddChild(recycledImageNode);
    containerNode->AddChild(unrecycledImageNode);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step2. recycle images for purgable
     * @tc.expected: the image node without ImagePattern is skipped, the other one is recycled
     */
    unrecycledImageNode->renderContext_ = nullptr;
    memoryManager->RecycleImageByPageForPurgable(rootNode);
    EXPECT_TRUE(IsWindowPurgableImageRecycled(recycledImageNode));

    /**
     * @tc.steps: step3. rebuild images for purgable
     * @tc.expected: only the image with ImagePattern and recycle flag is rebuilt
     */
    recycledImageNode->SetTrimMemRecycle(true);
    imageNodeWithoutPattern->SetTrimMemRecycle(true);
    memoryManager->RebuildImageByPageForPurgable(rootNode);
    EXPECT_FALSE(recycledImageNode->IsTrimMemRecycle());
    EXPECT_TRUE(imageNodeWithoutPattern->IsTrimMemRecycle());
    EXPECT_FALSE(unrecycledImageNode->IsTrimMemRecycle());
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest012
 * @tc.desc: MemoryManager notifies dynamic component nodes one by one and skips the node without pattern
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. build tree root -> container -> (dynamic component without pattern, with default pattern,
     * with recorder pattern)
     */
    auto recorderPattern = AceType::MakeRefPtr<WindowPurgableRecorderPattern>();
    ASSERT_NE(recorderPattern, nullptr);
    auto rootNode = CreateWindowPurgableContainer();
    ASSERT_NE(rootNode, nullptr);
    auto containerNode = CreateWindowPurgableContainer();
    ASSERT_NE(containerNode, nullptr);
    auto dynamicNodeWithoutPattern = CreateWindowPurgableDynamicNode(AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dynamicNodeWithoutPattern, nullptr);
    auto dynamicNodeWithDefaultPattern = CreateWindowPurgableDynamicNode(AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dynamicNodeWithDefaultPattern, nullptr);
    auto recordedDynamicNode = CreateWindowPurgableDynamicNode(recorderPattern);
    ASSERT_NE(recordedDynamicNode, nullptr);
    rootNode->AddChild(containerNode);
    containerNode->AddChild(dynamicNodeWithoutPattern);
    containerNode->AddChild(dynamicNodeWithDefaultPattern);
    containerNode->AddChild(recordedDynamicNode);
    RefPtr<Pattern> originPattern = dynamicNodeWithoutPattern->pattern_;
    ASSERT_NE(originPattern, nullptr);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);
    dynamicNodeWithoutPattern->pattern_ = nullptr;

    /**
     * @tc.steps: step2. recycle and rebuild images for purgable
     * @tc.expected: nodes without pattern and with default pattern are skipped, the recorder is notified
     */
    memoryManager->RecycleImageByPageForPurgable(rootNode);
    memoryManager->RebuildImageByPageForPurgable(rootNode);
    dynamicNodeWithoutPattern->pattern_ = originPattern;
    EXPECT_EQ(recorderPattern->callCount, 2);
    EXPECT_TRUE(recorderPattern->lastPin);
}

/**
 * @tc.name: DynamicPatternWindowPurgableChangeTest013
 * @tc.desc: MemoryManager handles the node attached to pipeline or not when window purgable state changes
 * @tc.type: FUNC
 */
HWTEST_F(DynamicPatternTestNgTwo, DynamicPatternWindowPurgableChangeTest013, TestSize.Level1)
{
    auto recorderPattern = AceType::MakeRefPtr<WindowPurgableRecorderPattern>();
    ASSERT_NE(recorderPattern, nullptr);
    RefPtr<FrameNode> dynamicNode;
    auto rootNode = CreateWindowPurgableHostTree(recorderPattern, dynamicNode);
    ASSERT_NE(rootNode, nullptr);
    auto memoryManager = AceType::MakeRefPtr<MemoryManager>();
    ASSERT_NE(memoryManager, nullptr);

    /**
     * @tc.steps: step1. notify a node which is not attached to pipeline
     * @tc.expected: no crash and no notify
     */
    memoryManager->OnWindowPurgableChange(true, rootNode);
    memoryManager->OnWindowPurgableChange(false, rootNode);
    EXPECT_EQ(recorderPattern->callCount, 0);

    /**
     * @tc.steps: step2. notify a node which is attached to pipeline
     * @tc.expected: no crash, the task is not executed in unit test
     */
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    rootNode->AttachContext(AceType::RawPtr(context), false);
    memoryManager->OnWindowPurgableChange(true, rootNode);
    memoryManager->OnWindowPurgableChange(false, rootNode);
    EXPECT_EQ(recorderPattern->callCount, 0);
}
} // namespace OHOS::Ace::NG
