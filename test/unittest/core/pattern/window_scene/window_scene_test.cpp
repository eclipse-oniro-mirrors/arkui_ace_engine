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

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_resource_register.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "test/unittest/core/common/asset/mock_asset.h"

#include "common/include/window_session_property.h"
#include "session_manager/include/scene_session_manager.h"

#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/window_scene/scene/mirror_window_scene.h"
#include "core/components_ng/pattern/window_scene/scene/window_node.h"
#include "core/components_ng/pattern/window_scene/scene/window_pattern.h"
#include "core/components_ng/pattern/window_scene/scene/window_scene.h"
#include "core/components_ng/pattern/window_scene/scene/window_scene_model.h"

#ifdef USE_HILOG
#include "hilog/log.h"
#endif

#undef private
#undef protected

#include "test/unittest/core/pattern/window_scene/mock/mock_perf_interfaces.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ABILITY_NAME = "MainAbility";
const std::string BUNDLE_NAME = "com.example.helloworld";
const std::string MODULE_NAME = "entry";
const uint32_t WAIT_SYNC_IN_NS = 200000;

#ifdef USE_HILOG
std::string g_logMsg;
void MyLogCallback(const LogType type, const LogLevel level, const unsigned int domain, const char* tag,
    const char* msg)
{
    g_logMsg = msg;
}
#endif
} // namespace

class WindowSceneTest : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
    static sptr<Rosen::SceneSessionManager> ssm_;

    RefPtr<WindowScene> CreateWindowSceneForStartingWindowTest(Rosen::SessionInfo& sessionInfo);
};

sptr<Rosen::SceneSessionManager> WindowSceneTest::ssm_ = nullptr;

void WindowSceneTest::SetUpTestSuite()
{
    ssm_ = &Rosen::SceneSessionManager::GetInstance();
    ASSERT_NE(ssm_, nullptr);
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void WindowSceneTest::TearDownTestSuite()
{
    ssm_ = nullptr;
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void WindowSceneTest::SetUp()
{
    ssm_->sceneSessionMap_.clear();
}

void WindowSceneTest::TearDown()
{
    usleep(WAIT_SYNC_IN_NS);
    ssm_->sceneSessionMap_.clear();
}

RefPtr<WindowScene> WindowSceneTest::CreateWindowSceneForStartingWindowTest(Rosen::SessionInfo& sessionInfo)
{
    auto session = ssm_->RequestSceneSession(sessionInfo);
    CHECK_EQUAL_RETURN(session, nullptr, nullptr);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    CHECK_EQUAL_RETURN(windowScene, nullptr, nullptr);

    Rosen::RSSurfaceNodeConfig config = {
        .SurfaceNodeName = "SurfaceNode"
    };
    session->surfaceNode_ = Rosen::RSSurfaceNode::Create(config);
    CHECK_EQUAL_RETURN(session->surfaceNode_, nullptr, nullptr);
    session->surfaceNode_->bufferAvailable_ = true;

    auto startingWindowNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->startingWindow_ = AceType::RawPtr(startingWindowNode);
    CHECK_EQUAL_RETURN(windowScene->startingWindow_, nullptr, nullptr);
    windowScene->startingWindow_->renderContext_ = AceType::MakeRefPtr<RenderContext>();
    CHECK_EQUAL_RETURN(windowScene->startingWindow_->renderContext_, nullptr, nullptr);
    return windowScene;
}

/**
 * @tc.name: ReportStartingWindowAnimationEnd_FirstCallReports
 * @tc.desc: First call to ReportStartingWindowAnimationEnd flips the reported flag
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, ReportStartingWindowAnimationEnd_FirstCallReports, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);

    /**
     * @tc.steps: step2. The report flag starts as false, first report turns it true.
     * @tc.expected: startingWindowAnimationReported_ flips from false to true.
     */
    EXPECT_FALSE(windowScene->startingWindowAnimationReported_);
    windowScene->ReportStartingWindowAnimationEnd();
    EXPECT_TRUE(windowScene->startingWindowAnimationReported_);
}

/**
 * @tc.name: ReportStartingWindowAnimationEnd_ReportOnlyOnce
 * @tc.desc: Repeating ReportStartingWindowAnimationEnd is deduplicated by the reported flag
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, ReportStartingWindowAnimationEnd_ReportOnlyOnce, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene and report for the first time.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    windowScene->ReportStartingWindowAnimationEnd();
    EXPECT_TRUE(windowScene->startingWindowAnimationReported_);

    /**
     * @tc.steps: step2. A repeated report is skipped by the guard.
     * @tc.expected: startingWindowAnimationReported_ keeps true.
     */
    windowScene->ReportStartingWindowAnimationEnd();
    EXPECT_TRUE(windowScene->startingWindowAnimationReported_);
}

/**
 * @tc.name: ReportStartingWindowAnimationEnd_ResetAndReportAgain
 * @tc.desc: Resetting the reported flag enables a subsequent report (new animation cycle)
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, ReportStartingWindowAnimationEnd_ResetAndReportAgain, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene and report for the first time.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    windowScene->ReportStartingWindowAnimationEnd();
    EXPECT_TRUE(windowScene->startingWindowAnimationReported_);

    /**
     * @tc.steps: step2. Reset the flag (simulate the animation start) and report again.
     * @tc.expected: startingWindowAnimationReported_ turns true again.
     */
    windowScene->startingWindowAnimationReported_ = false;
    windowScene->ReportStartingWindowAnimationEnd();
    EXPECT_TRUE(windowScene->startingWindowAnimationReported_);
}

/**
 * @tc.name: WindowSceneTest01
 * @tc.desc: Create WindowNode with invalid persistentId
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, WindowSceneTest01, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Create WindowNode.
     */
    int32_t persistentId = 0;
    WindowSceneModel::Create(persistentId);
    /**
     * @tc.steps: step2. Get and check WindowNode.
     */
    auto windowNode =
        AceType::DynamicCast<WindowNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_EQ(windowNode, nullptr);
}

/**
 * @tc.name: WindowSceneTest02
 * @tc.desc: Create WindowScene with valid persistentId
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, WindowSceneTest02, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Request scene session.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto session = Rosen::SceneSessionManager::GetInstance().RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    /**
     * @tc.steps: step2. Create WindowNode with persistentId.
     */
    int32_t persistentId = session->GetPersistentId();
    WindowSceneModel::Create(persistentId);
    /**
     * @tc.steps: step3. Get and check WindowNode.
     */
    auto windowNode =
        AceType::DynamicCast<WindowNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(windowNode, nullptr);
}

/**
 * @tc.name: BufferAvailableCallback01
 * @tc.desc: Buffer aviliable callback when enable app remove starting window and app not ready
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, BufferAvailableCallback01, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    windowScene->session_->enableRemoveStartingWindow_ = true;
    windowScene->session_->appBufferReady_ = false;
    /**
     * @tc.steps: step2. Test and check starting window.
     */
    EXPECT_NE(windowScene->startingWindow_, nullptr);
    windowScene->BufferAvailableCallback();
    EXPECT_EQ(windowScene->session_->surfaceNode_->bufferAvailable_, true);
}

/**
 * @tc.name: BufferAvailableCallback02
 * @tc.desc: Buffer aviliable callback when enable app remove starting window and app ready
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, BufferAvailableCallback02, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    windowScene->session_->enableRemoveStartingWindow_ = true;
    windowScene->session_->appBufferReady_ = true;
    /**
     * @tc.steps: step2. Test and check starting window.
     */
    windowScene->BufferAvailableCallback();
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: BufferAvailableCallback03
 * @tc.desc: Buffer aviliable callback when not enable app remove starting window and app ready
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, BufferAvailableCallback03, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    windowScene->session_->enableRemoveStartingWindow_ = false;
    windowScene->session_->appBufferReady_ = true;
    /**
     * @tc.steps: step2. Test and check starting window.
     */
    windowScene->BufferAvailableCallback();
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: BufferAvailableCallback04
 * @tc.desc: Buffer aviliable callback when not enable app remove starting window and app not ready
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, BufferAvailableCallback04, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    windowScene->session_->enableRemoveStartingWindow_ = false;
    windowScene->session_->appBufferReady_ = false;
    /**
     * @tc.steps: step2. Test and check starting window.
     */
    windowScene->BufferAvailableCallback();
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: BufferAvailableCallback05
 * @tc.desc: Buffer aviliable callback for prelaunch
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, BufferAvailableCallback05, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .isPrelaunch_ = true,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    windowScene->session_->enableRemoveStartingWindow_ = true;
    windowScene->session_->appBufferReady_ = true;
    /**
     * @tc.steps: step2. Test and check starting window.
     */
    windowScene->BufferAvailableCallback();
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: OnAppRemoveStartingWindow01
 * @tc.desc: App ready callback when enable app remove starting window and rs not ready
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAppRemoveStartingWindow01, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    windowScene->session_->enableRemoveStartingWindow_ = true;
    windowScene->session_->surfaceNode_->bufferAvailable_ = false;
    /**
     * @tc.steps: step2. Test and check starting window.
     */
    windowScene->OnAppRemoveStartingWindow();
    EXPECT_EQ(windowScene->session_->appBufferReady_, true);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_NE(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: OnAppRemoveStartingWindow02
 * @tc.desc: App ready callback when enable app remove starting window and rs ready
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAppRemoveStartingWindow02, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    windowScene->session_->enableRemoveStartingWindow_ = true;
    windowScene->session_->surfaceNode_->bufferAvailable_ = true;
    /**
     * @tc.steps: step2. Test and check starting window.
     */
    windowScene->OnAppRemoveStartingWindow();
    EXPECT_EQ(windowScene->session_->appBufferReady_, true);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: OnAppRemoveStartingWindow03
 * @tc.desc: App ready callback when not enable app remove starting window and rs ready
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAppRemoveStartingWindow03, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    windowScene->session_->enableRemoveStartingWindow_ = false;
    windowScene->session_->surfaceNode_->bufferAvailable_ = true;
    /**
     * @tc.steps: step2. Test and check starting window.
     */
    windowScene->OnAppRemoveStartingWindow();
    EXPECT_EQ(windowScene->session_->appBufferReady_, false);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_NE(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: OnAppRemoveStartingWindow04
 * @tc.desc: App ready callback when not enable app remove starting window and rs not ready
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAppRemoveStartingWindow04, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    windowScene->session_->enableRemoveStartingWindow_ = false;
    windowScene->session_->surfaceNode_->bufferAvailable_ = false;
    /**
     * @tc.steps: step2. Test and check starting window.
     */
    windowScene->OnAppRemoveStartingWindow();
    EXPECT_EQ(windowScene->session_->appBufferReady_, false);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_NE(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: OnPreLoadStartingWindowFinished_WithValidPreloadPixelMap
 * @tc.desc: Test OnPreLoadStartingWindowFinished when valid preload PixelMap is set
 * @tc.type: FUNC
 * @tc.level: Level1
 */
HWTEST_F(WindowSceneTest, OnPreLoadStartingWindowFinished_WithValidPreloadPixelMap, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto sceneSession_ = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(sceneSession_, nullptr);

    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);

    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    sceneSession_->ResetPreloadStartingWindow();
    std::shared_ptr<Media::PixelMap> pixelMap;
    std::pair<std::shared_ptr<uint8_t[]>, size_t> bufferInfo;
    pixelMap = nullptr;
    bufferInfo = {nullptr, 0};
    std::shared_ptr<Media::PixelMap> validPixelMap = std::make_shared<Media::PixelMap>();
    sceneSession_->SetPreloadStartingWindow(validPixelMap);
    sceneSession_->GetPreloadStartingWindow(pixelMap, bufferInfo);
    EXPECT_NE(pixelMap, nullptr);
    EXPECT_EQ(bufferInfo.first, nullptr);
    EXPECT_EQ(bufferInfo.second, 0);
    windowScene->OnPreLoadStartingWindowFinished();
    usleep(WAIT_SYNC_IN_NS);
    ASSERT_NE(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: OnPreLoadStartingWindowFinished_WithValidPreloadSvgBuffer
 * @tc.desc: Test OnPreLoadStartingWindowFinished when valid preload SVG buffer is set
 * @tc.type: FUNC
 * @tc.level: Level1
 */
HWTEST_F(WindowSceneTest, OnPreLoadStartingWindowFinished_WithValidPreloadSvgBuffer, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto sceneSession_ = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(sceneSession_, nullptr);

    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);

    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    sceneSession_->ResetPreloadStartingWindow();
    std::shared_ptr<Media::PixelMap> pixelMap;
    std::pair<std::shared_ptr<uint8_t[]>, size_t> bufferInfo;
    pixelMap = nullptr;
    bufferInfo = {nullptr, 0};
    auto svgBufferVec = std::make_shared<std::vector<uint8_t>>(10);
    std::shared_ptr<uint8_t[]> validSvgBuffer(svgBufferVec->data(), [](uint8_t*) {});
    std::pair<std::shared_ptr<uint8_t[]>, size_t> validBufferInfo = {validSvgBuffer, 10};
    sceneSession_->SetPreloadStartingWindow(validBufferInfo);
    sceneSession_->GetPreloadStartingWindow(pixelMap, bufferInfo);
    EXPECT_EQ(pixelMap, nullptr);
    EXPECT_NE(bufferInfo.first, nullptr);
    EXPECT_NE(bufferInfo.second, 0);
    windowScene->OnPreLoadStartingWindowFinished();
    usleep(WAIT_SYNC_IN_NS);
    ASSERT_NE(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: OnPreLoadStartingWindowFinished_WithNoPreloadData
 * @tc.desc: Test OnPreLoadStartingWindowFinished when no preload data is set
 * @tc.type: FUNC
 * @tc.level: Level1
 */
HWTEST_F(WindowSceneTest, OnPreLoadStartingWindowFinished_WithNoPreloadData, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto sceneSession_ = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(sceneSession_, nullptr);

    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);

    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    sceneSession_->ResetPreloadStartingWindow();
    std::shared_ptr<Media::PixelMap> pixelMap;
    std::pair<std::shared_ptr<uint8_t[]>, size_t> bufferInfo;
    pixelMap = nullptr;
    bufferInfo = {nullptr, 0};
    sceneSession_->GetPreloadStartingWindow(pixelMap, bufferInfo);
    EXPECT_EQ(pixelMap, nullptr);
    EXPECT_EQ(bufferInfo.first, nullptr);
    EXPECT_EQ(bufferInfo.second, 0);
    windowScene->OnPreLoadStartingWindowFinished();
    usleep(WAIT_SYNC_IN_NS);
    ASSERT_NE(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: OnPreLoadStartingWindowFinished_WithNoStartingWindow
 * @tc.desc: Test OnPreLoadStartingWindowFinished with no starting window
 * @tc.type: FUNC
 * @tc.level: Level1
 */
HWTEST_F(WindowSceneTest, OnPreLoadStartingWindowFinished_WithNoStartingWindow, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "ABILITY_NAME",
        .bundleName_ = "BUNDLE_NAME",
        .moduleName_ = "MODULE_NAME",
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    std::shared_ptr<Media::PixelMap> pixelMap;
    std::pair<std::shared_ptr<uint8_t[]>, size_t> bufferInfo;
    pixelMap = nullptr;
    bufferInfo = {nullptr, 0};
    session->GetPreloadStartingWindow(pixelMap, bufferInfo);
    ASSERT_EQ(pixelMap, nullptr);
}

/**
 * @tc.name: OnRestart
 * @tc.desc: notify restart app
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnRestart, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .isRestartInSameProcess_ = false,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    ASSERT_NE(windowScene->startingWindow_, nullptr);
    ASSERT_EQ(windowScene->snapshotWindow_, nullptr);

    windowScene->OnRestart();
    sessionInfo.isRestartInSameProcess_ = true;
    windowScene->session_->SetSessionInfo(sessionInfo);
    windowScene->OnRestart();
    usleep(WAIT_SYNC_IN_NS);
    ASSERT_EQ(windowScene->snapshotWindow_, nullptr);
}

/**
 * @tc.name: OnUpdateSnapshotWindow
 * @tc.desc: update snapshot window
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnUpdateSnapshotWindow, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    /**
     * @tc.steps: step2. Test and check snapshot window.
     */
    windowScene->OnUpdateSnapshotWindow();
    EXPECT_EQ(windowScene->session_->GetSnapshot(), nullptr);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(windowScene->snapshotWindow_, nullptr);
}

/**
 * @tc.name: OnAddSnapshot
 * @tc.desc: add snapshot
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAddSnapshot, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "ABILITY_NAME",
        .bundleName_ = "BUNDLE_NAME",
        .moduleName_ = "MODULE_NAME",
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    auto subFrameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->startingWindow_ = AceType::RawPtr(subFrameNode);
    windowScene->snapshotWindow_ = AceType::RawPtr(subFrameNode);
    windowScene->blankWindow_ = AceType::RawPtr(subFrameNode);

    bool addSnapshotDone = false;
    auto callback = [&addSnapshotDone]() {
        addSnapshotDone = true;
    };
    windowScene->OnAddSnapshot();
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(addSnapshotDone, false);
    windowScene->OnAddSnapshot(callback);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(addSnapshotDone, true);
    addSnapshotDone = false;
    windowScene->snapshotWindow_ = nullptr;
    windowScene->OnAddSnapshot(callback);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(addSnapshotDone, false);
    windowScene->startingWindow_ = nullptr;
    windowScene->OnAddSnapshot(callback);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(addSnapshotDone, false);
    windowScene->blankWindow_ = nullptr;
    windowScene->OnAddSnapshot();
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(addSnapshotDone, false);
    windowScene->OnAddSnapshot(callback);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(addSnapshotDone, true);
}

/**
 * @tc.name: OnRemoveSnapshot
 * @tc.desc: remove snapshot
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnRemoveSnapshot, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "ABILITY_NAME",
        .bundleName_ = "BUNDLE_NAME",
        .moduleName_ = "MODULE_NAME",
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    auto snapshotWindowNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->snapshotWindow_ = AceType::RawPtr(snapshotWindowNode);
    ASSERT_NE(windowScene->snapshotWindow_, nullptr);

    session->snapshot_ = std::make_shared<Media::PixelMap>();
    windowScene->OnRemoveSnapshot();
    usleep(WAIT_SYNC_IN_NS);
    ASSERT_NE(session->GetSnapshot(), nullptr);
}

/**
 * @tc.name: IsMainSessionRecent
 * @tc.desc: check main session recent
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, IsMainSessionRecent, TestSize.Level0)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "ABILITY_NAME",
        .bundleName_ = "BUNDLE_NAME",
        .moduleName_ = "MODULE_NAME",
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    Rosen::SessionInfo subSessionInfo = {
        .abilityName_ = "SUB_ABILITY_NAME",
        .bundleName_ = "SUB_BUNDLE_NAME",
        .moduleName_ = "SUB_MODULE_NAME",
    };
    auto subSession = ssm_->RequestSceneSession(subSessionInfo);
    ASSERT_NE(subSession, nullptr);
    auto subWindowScene = AceType::MakeRefPtr<WindowScene>(subSession);
    ASSERT_NE(subWindowScene, nullptr);
    auto subFrameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), subWindowScene);
    subWindowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(subFrameNode));
    ASSERT_NE(subWindowScene->GetHost(), nullptr);
    windowScene->AddChild(windowScene->GetHost(), subFrameNode, "subWindow");

    auto ret = subWindowScene->IsMainSessionRecent();
    EXPECT_EQ(ret, false);

    session->SetShowRecent(true);
    auto snapshotWindowNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->snapshotWindow_ = AceType::RawPtr(snapshotWindowNode);
    ASSERT_NE(windowScene->snapshotWindow_, nullptr);
    ret = subWindowScene->IsMainSessionRecent();
    EXPECT_EQ(ret, true);

    auto startingWindowNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->startingWindow_ = AceType::RawPtr(startingWindowNode);
    ASSERT_NE(windowScene->startingWindow_, nullptr);
    ret = subWindowScene->IsMainSessionRecent();
    EXPECT_EQ(ret, false);
}

/**
 * @tc.name: HideStartingWindow
 * @tc.desc: HideStartingWindow
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, HideStartingWindowInvisible, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .startWindowType_ = Rosen::StartWindowType::RETAIN_AND_INVISIBLE,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);

    /**
     * @tc.steps: step2. Set hiding.
     */
    windowScene->CreateStartingWindow();

    /**
     * @tc.steps: step3. Test and check
     */
    EXPECT_EQ(windowScene->session_->GetHidingStartingWindow(), true);
}

/**
 * @tc.name: HideStartingWindow01
 * @tc.desc: HideStartingWindow01
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, HideStartingWindowDefault01, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .startWindowType_ = Rosen::StartWindowType::DEFAULT,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);

    /**
     * @tc.steps: step2. Set default.
     */
    windowScene->CreateStartingWindow();

    /**
     * @tc.steps: step3. Test and check
     */
    EXPECT_EQ(windowScene->session_->GetHidingStartingWindow(), false);
}

/**
 * @tc.name: HideStartingWindow02
 * @tc.desc: HideStartingWindow02
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, HideStartingWindowDefault02, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .startWindowType_ = Rosen::StartWindowType::DEFAULT,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);

    /**
     * @tc.steps: step2. Set default.
     */
    windowScene->HideStartingWindow();

    /**
     * @tc.steps: step3. Test and check
     */
    EXPECT_EQ(windowScene->session_->GetHidingStartingWindow(), true);
}

/**
 * @tc.name: HideStartingWindowTimeout
 * @tc.desc: Test HideStartingWindow timeout log format
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, HideStartingWindowTimeout, TestSize.Level2)
{
    /**
     * @tc.steps: step1. Create windowScene with starting window.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .startWindowType_ = Rosen::StartWindowType::DEFAULT,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    ASSERT_NE(windowScene->startingWindow_, nullptr);

#ifdef USE_HILOG
    /**
     * @tc.steps: step2. Setup HiLog callback and clear buffer.
     */
    g_logMsg.clear();
    OH_LOG_SetCallback(MyLogCallback);

    /**
     * @tc.steps: step3. Call HideStartingWindow to trigger timeout task.
     */
    windowScene->HideStartingWindow();
    EXPECT_EQ(windowScene->session_->GetHidingStartingWindow(), true);
    usleep(WAIT_SYNC_IN_NS);

    /**
     * @tc.steps: step4. Get captured log and verify content.
     */
    if (g_logMsg.find("HideStartingWindow time out") != std::string::npos) {
        EXPECT_TRUE(g_logMsg.find("timeout:") != std::string::npos)
            << "Log should contain timeout field. Actual log: " << g_logMsg;
    }

    /**
     * @tc.steps: step5. Cleanup HiLog callback.
     */
    OH_LOG_SetCallback(nullptr);
    g_logMsg.clear();
#else
    /**
     * @tc.steps: step2-3. Call HideStartingWindow (HiLog not available).
     */
    windowScene->HideStartingWindow();
    EXPECT_EQ(windowScene->session_->GetHidingStartingWindow(), true);
#endif
}

/**
 * @tc.name: SetSubSessionVisible
 * @tc.desc: set sub session visible
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, SetSubSessionVisible, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    /**
     * @tc.steps: step2. Set sub session.
     */
    Rosen::SessionInfo subSessionInfo = {
        .abilityName_ = "SUB_ABILITY_NAME",
        .bundleName_ = "SUB_BUNDLE_NAME",
        .moduleName_ = "SUB_MODULE_NAME",
    };
    auto subSession = ssm_->RequestSceneSession(subSessionInfo);
    ASSERT_NE(subSession, nullptr);
    Rosen::RSSurfaceNodeConfig config = {
        .SurfaceNodeName = "SurfaceNode"
    };
    subSession->surfaceNode_ = Rosen::RSSurfaceNode::Create(config);
    ASSERT_NE(subSession->surfaceNode_, nullptr);
    subSession->surfaceNode_->SetVisible(false);
    windowScene->weakSubSessions_.push_back(subSession);
    /**
     * @tc.steps: step3. Test and check
     */
    windowScene->SetSubSessionVisible();
    ASSERT_EQ(subSession->surfaceNode_->GetStagingProperties().GetVisible(), true);
}

/**
 * @tc.name: OnLayoutFinished
 * @tc.desc: OnLayoutFinished Test
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnLayoutFinished, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    windowScene->session_->SetShowRecent(true);
    windowScene->OnLayoutFinished();
    EXPECT_EQ(windowScene->session_->GetShowRecent(), true);
}

/**
 * @tc.name: OnRemovePrelaunchStartingWindow
 * @tc.desc: OnRemovePrelaunchStartingWindow Test
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnRemovePrelaunchStartingWindow, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Create windowScene.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    windowScene->session_->SetShowRecent(true);
    windowScene->OnRemovePrelaunchStartingWindow();
    EXPECT_EQ(windowScene->session_->GetShowRecent(), true);

    windowScene->session_->SetShowRecent(false);
    windowScene->OnRemovePrelaunchStartingWindow();
    EXPECT_EQ(windowScene->session_->GetShowRecent(), false);
}

/**
 * @tc.name: OnAttachToFrameNode
 * @tc.desc: OnAttachToFrameNode Test
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAttachToFrameNode, TestSize.Level0)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "ABILITY_NAME",
        .bundleName_ = "BUNDLE_NAME",
        .moduleName_ = "MODULE_NAME",
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    session->state_ = Rosen::SessionState::STATE_DISCONNECT;
    session->SetShowRecent(true);
    auto key = Rosen::defaultStatus;
    session->scenePersistence_->isSavingSnapshot_ = true;
    windowScene->WindowPattern::OnAttachToFrameNode();
    EXPECT_EQ(session->GetShowRecent(), true);

    session->state_ = Rosen::SessionState::STATE_BACKGROUND;
    session->SetShowRecent(false);
    usleep(WAIT_SYNC_IN_NS);
    session->isAppLockControl_.store(false);
    session->scenePersistence_->hasSnapshot_[key] = true;
    windowScene->WindowPattern::OnAttachToFrameNode();
    EXPECT_EQ(windowScene->attachToFrameNodeFlag_, true);

    session->SetShowRecent(false);
    usleep(WAIT_SYNC_IN_NS);
    session->isAppLockControl_.store(true);
    windowScene->WindowPattern::OnAttachToFrameNode();
    EXPECT_EQ(windowScene->attachToFrameNodeFlag_, true);

    session->SetShowRecent(true);
    session->isAppLockControl_.store(false);
    windowScene->WindowPattern::OnAttachToFrameNode();
    EXPECT_EQ(windowScene->attachToFrameNodeFlag_, true);

    session->SetShowRecent(true);
    session->isAppLockControl_.store(true);
    windowScene->WindowPattern::OnAttachToFrameNode();
    EXPECT_EQ(windowScene->attachToFrameNodeFlag_, true);

    session->state_ = Rosen::SessionState::STATE_ACTIVE;
    session->SetShowRecent(false);
    usleep(WAIT_SYNC_IN_NS);
    session->isAppLockControl_.store(false);
    windowScene->WindowPattern::OnAttachToFrameNode();
    EXPECT_EQ(windowScene->attachToFrameNodeFlag_, true);

    session->isAppLockControl_.store(true);
    windowScene->WindowPattern::OnAttachToFrameNode();
    EXPECT_EQ(windowScene->attachToFrameNodeFlag_, true);
    usleep(WAIT_SYNC_IN_NS);
}

/**
 * @tc.name: OnAttachToFrameNodeForPrelaunch01
 * @tc.desc: OnAttachToFrameNodeForPrelaunch test snapshot
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAttachToFrameNodeForPrelaunch01, TestSize.Level0)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "ABILITY_NAME",
        .bundleName_ = "BUNDLE_NAME",
        .moduleName_ = "MODULE_NAME",
        .isPrelaunch_ = true,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    session->SetSessionState(Rosen::SessionState::STATE_DISCONNECT);
    session->SetShowRecent(true);
    windowScene->WindowPattern::OnAttachToFrameNode();
    EXPECT_TRUE(session->GetShowRecent());
}

/**
 * @tc.name: OnAttachToFrameNodeForPrelaunch02
 * @tc.desc: OnAttachToFrameNodeForPrelaunch test buffer available
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAttachToFrameNodeForPrelaunch02, TestSize.Level0)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "ABILITY_NAME",
        .bundleName_ = "BUNDLE_NAME",
        .moduleName_ = "MODULE_NAME",
        .isPrelaunch_ = true,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);

    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    Rosen::RSSurfaceNodeConfig config = {
        .SurfaceNodeName = "SurfaceNode"
    };
    session->SetSurfaceNode(Rosen::RSSurfaceNode::Create(config));

    session->SetSessionState(Rosen::SessionState::STATE_CONNECT);
    windowScene->WindowPattern::OnAttachToFrameNode();
    EXPECT_FALSE(windowScene->session_->surfaceNode_->bufferAvailable_);
}

/**
 * @tc.name: OnDirtyLayoutWrapperSwap_ReplaceBlankWithStarting
 * @tc.desc: Test OnDirtyLayoutWrapperSwap replaces blank window with starting window when pending replace
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnDirtyLayoutWrapperSwap_ReplaceBlankWithStarting, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .isPrelaunch_ = true,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    auto context = MockPipelineContext::GetCurrent();
    frameNode->context_ = AceType::RawPtr(context);

    /**
     * @tc.steps: step1. Null the pipeline task executor so that CleanBlankWindow skips posting
     *            its delayed clean task (CHECK_NULL_VOID(taskExecutor)); the blank window survives
     *            for later verification. Note: blank window logic requires non-PC window and free
     *            multi window disabled (default system config), so keep the defaults here.
     */
    auto pipelineContext = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    auto containerPipeline = container->pipelineContext_;
    ASSERT_NE(containerPipeline, nullptr);
    auto originalExecutor = pipelineContext->taskExecutor_;
    auto originalContainerExecutor = containerPipeline->taskExecutor_;
    pipelineContext->taskExecutor_ = nullptr;
    containerPipeline->taskExecutor_ = nullptr;
    windowScene->attachToFrameNodeFlag_ = true;
    windowScene->needReplaceBlankWithStarting_ = true;

    /**
     * @tc.steps: step2. Trigger OnDirtyLayoutWrapperSwap with size mismatched to layout rect.
     */
    auto layoutProperty = frameNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetFrameSize(SizeF(100.0f, 100.0f));
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode, layoutProperty);
    ASSERT_NE(layoutWrapper, nullptr);
    DirtySwapConfig dirtySwapConfig;
    auto result = windowScene->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);

    /**
     * @tc.steps: step3. Capture state and restore executor before asserting, so that assertion
     *            failures neither crash on stale pointers nor leak the null executor.
     */
    auto blankWindow = windowScene->blankWindow_;
    auto startingWindow = windowScene->startingWindow_;
    auto replaceFlag = windowScene->needReplaceBlankWithStarting_;
    pipelineContext->taskExecutor_ = originalExecutor;
    containerPipeline->taskExecutor_ = originalContainerExecutor;

    /**
     * @tc.steps: step4. Blank window is replaced by starting window and flag is consumed.
     */
    EXPECT_EQ(result, false);
    EXPECT_EQ(replaceFlag, false);
    EXPECT_EQ(startingWindow, nullptr);
    ASSERT_NE(blankWindow, nullptr);
    EXPECT_EQ(blankWindow->GetTag(), V2::IMAGE_ETS_TAG);

    /**
     * @tc.steps: step5. Blank window exists → CreateAndAttachBlankWindow is skipped, flag keeps.
     */
    pipelineContext->taskExecutor_ = nullptr;
    containerPipeline->taskExecutor_ = nullptr;
    windowScene->attachToFrameNodeFlag_ = true;
    windowScene->needReplaceBlankWithStarting_ = true;
    result = windowScene->OnDirtyLayoutWrapperSwap(layoutWrapper, dirtySwapConfig);
    auto replaceFlagSecond = windowScene->needReplaceBlankWithStarting_;
    auto blankWindowSecond = windowScene->blankWindow_;
    pipelineContext->taskExecutor_ = originalExecutor;
    containerPipeline->taskExecutor_ = originalContainerExecutor;

    EXPECT_EQ(result, false);
    EXPECT_EQ(replaceFlagSecond, true);
    ASSERT_NE(blankWindowSecond, nullptr);
    EXPECT_EQ(blankWindowSecond->GetTag(), V2::IMAGE_ETS_TAG);
}

/**
 * @tc.name: CreateAndAttachBlankWindow_ReplaceWithStarting
 * @tc.desc: Test CreateAndAttachBlankWindow replaces blank window with starting window when pending replace
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, CreateAndAttachBlankWindow_ReplaceWithStarting, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .isPrelaunch_ = true,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    auto context = MockPipelineContext::GetCurrent();
    frameNode->context_ = AceType::RawPtr(context);

    /**
     * @tc.steps: step1. Null the pipeline task executor so that CleanBlankWindow skips posting
     *            its delayed clean task (CHECK_NULL_VOID(taskExecutor)).
     */
    auto pipelineContext = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    auto containerPipeline = container->pipelineContext_;
    ASSERT_NE(containerPipeline, nullptr);
    auto originalExecutor = pipelineContext->taskExecutor_;
    auto originalContainerExecutor = containerPipeline->taskExecutor_;
    pipelineContext->taskExecutor_ = nullptr;
    containerPipeline->taskExecutor_ = nullptr;

    /**
     * @tc.steps: step2. Pending replace → blank window is created from starting window.
     */
    windowScene->needReplaceBlankWithStarting_ = true;
    auto result = windowScene->CreateAndAttachBlankWindow(frameNode, SizeF(100.0f, 100.0f));

    /**
     * @tc.steps: step3. Capture state and restore executor before asserting.
     */
    auto blankWindow = windowScene->blankWindow_;
    auto startingWindow = windowScene->startingWindow_;
    auto replaceFlag = windowScene->needReplaceBlankWithStarting_;
    pipelineContext->taskExecutor_ = originalExecutor;
    containerPipeline->taskExecutor_ = originalContainerExecutor;

    EXPECT_EQ(result, true);
    EXPECT_EQ(replaceFlag, false);
    EXPECT_EQ(startingWindow, nullptr);
    ASSERT_NE(blankWindow, nullptr);
    EXPECT_EQ(blankWindow->GetTag(), V2::IMAGE_ETS_TAG);
}

/**
 * @tc.name: CreateAndAttachBlankWindow_CreateBlankWindow
 * @tc.desc: Test CreateAndAttachBlankWindow creates plain blank window without pending replace
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, CreateAndAttachBlankWindow_CreateBlankWindow, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .isPrelaunch_ = true,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    auto context = MockPipelineContext::GetCurrent();
    frameNode->context_ = AceType::RawPtr(context);

    /**
     * @tc.steps: step1. Null the pipeline task executor so that CleanBlankWindow skips posting
     *            its delayed clean task (CHECK_NULL_VOID(taskExecutor)).
     */
    auto pipelineContext = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipelineContext, nullptr);
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    auto containerPipeline = container->pipelineContext_;
    ASSERT_NE(containerPipeline, nullptr);
    auto originalExecutor = pipelineContext->taskExecutor_;
    auto originalContainerExecutor = containerPipeline->taskExecutor_;
    pipelineContext->taskExecutor_ = nullptr;
    containerPipeline->taskExecutor_ = nullptr;

    /**
     * @tc.steps: step2. No pending replace → plain blank window is created.
     */
    windowScene->needReplaceBlankWithStarting_ = false;
    auto result = windowScene->CreateAndAttachBlankWindow(frameNode, SizeF(100.0f, 100.0f));

    /**
     * @tc.steps: step3. Capture state and restore executor before asserting.
     */
    auto blankWindow = windowScene->blankWindow_;
    auto startingWindow = windowScene->startingWindow_;
    auto replaceFlag = windowScene->needReplaceBlankWithStarting_;
    pipelineContext->taskExecutor_ = originalExecutor;
    containerPipeline->taskExecutor_ = originalContainerExecutor;

    EXPECT_EQ(result, true);
    EXPECT_EQ(replaceFlag, false);
    EXPECT_EQ(startingWindow, nullptr);
    ASSERT_NE(blankWindow, nullptr);
    EXPECT_EQ(blankWindow->GetTag(), V2::WINDOW_SCENE_ETS_TAG);
}

/**
 * @tc.name: OnBoundsChanged
 * @tc.desc: OnBoundsChanged Test
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnBoundsChanged, TestSize.Level0)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "ABILITY_NAME",
        .bundleName_ = "BUNDLE_NAME",
        .moduleName_ = "MODULE_NAME",
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    Rosen::Vector4f bounds {1.0, 1.0, 1.0, 1.0};
    session->SetShowRecent(true);
    windowScene->OnBoundsChanged(bounds);
    EXPECT_EQ(session->GetShowRecent(), true);
    session->SetShowRecent(false);
    usleep(WAIT_SYNC_IN_NS);
    windowScene->OnBoundsChanged(bounds);
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(session->GetShowRecent(), false);
    bounds.x_ = 0.0;
    bounds.y_ = 2.0;
    windowScene->frameNode_.Reset();
    session->SetShowRecent(true);
    windowScene->OnBoundsChanged(bounds);
    EXPECT_EQ(session->GetShowRecent(), true);
    usleep(WAIT_SYNC_IN_NS);
}

/**
 * @tc.name: OnAttachToMainTree001
 * @tc.desc: Test OnAttachToMainTree when IsMainSessionRecent returns true
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAttachToMainTree001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create main window scene
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    
    Rosen::RSSurfaceNodeConfig config = {
        .SurfaceNodeName = "SurfaceNode"
    };
    session->surfaceNode_ = Rosen::RSSurfaceNode::Create(config);
    ASSERT_NE(session->surfaceNode_, nullptr);
    
    auto snapshotWindowNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->snapshotWindow_ = AceType::RawPtr(snapshotWindowNode);
    ASSERT_NE(windowScene->snapshotWindow_, nullptr);
    
    windowScene->startingWindow_ = nullptr;
    session->SetShowRecent(true);
    
    /**
     * @tc.steps: step2. Create sub window scene
     */
    Rosen::SessionInfo subSessionInfo = {
        .abilityName_ = "SUB_ABILITY_NAME",
        .bundleName_ = "SUB_BUNDLE_NAME",
        .moduleName_ = "SUB_MODULE_NAME",
    };
    auto subSession = ssm_->RequestSceneSession(subSessionInfo);
    ASSERT_NE(subSession, nullptr);
    
    Rosen::RSSurfaceNodeConfig subConfig = {
        .SurfaceNodeName = "SubSurfaceNode"
    };
    subSession->surfaceNode_ = Rosen::RSSurfaceNode::Create(subConfig);
    ASSERT_NE(subSession->surfaceNode_, nullptr);
    
    auto subWindowScene = AceType::MakeRefPtr<WindowScene>(subSession);
    ASSERT_NE(subWindowScene, nullptr);
    auto subFrameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), subWindowScene);
    subWindowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(subFrameNode));
    ASSERT_NE(subWindowScene->GetHost(), nullptr);
    
    windowScene->AddChild(windowScene->GetHost(), subFrameNode, "subWindow");
    
    /**
     * @tc.steps: step3. Verify IsMainSessionRecent returns true
     */
    auto ret = subWindowScene->IsMainSessionRecent();
    EXPECT_EQ(ret, true);
}

/**
 * @tc.name: DisposeSnapshotAndBlankWindow
 * @tc.desc: DisposeSnapshotAndBlankWindow Test
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, DisposeSnapshotAndBlankWindow, TestSize.Level0)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "ABILITY_NAME",
        .bundleName_ = "BUNDLE_NAME",
        .moduleName_ = "MODULE_NAME",
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    auto snapshotWindowNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->snapshotWindow_ = AceType::RawPtr(snapshotWindowNode);
    ASSERT_NE(windowScene->snapshotWindow_, nullptr);

    windowScene->isScaledSnapshot_ = false;
    windowScene->DisposeSnapshotAndBlankWindow();
    ASSERT_NE(windowScene->snapshotWindow_, nullptr);

    windowScene->isScaledSnapshot_ = false;
    windowScene->DisposeSnapshotAndBlankWindow();
    ASSERT_NE(windowScene->snapshotWindow_, nullptr);
    windowScene->frameNode_ = nullptr;
    windowScene->snapshotWindow_ = nullptr;
}

/**
 * @tc.name: OnActivation_TryUseSnapshot_KeepSnapshot
 * @tc.desc: Test OnActivation when TryUseSnapshot is true and HasPersistentSnapshot is true,
 *           the snapshot window should be kept (not removed) and needSnapshot set to true.
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnActivation_TryUseSnapshot_KeepSnapshot, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene with STATE_DISCONNECT + showingInRecents + snapshotWindow_.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    session->SetSessionState(Rosen::SessionState::STATE_DISCONNECT);
    session->SetShowRecent(true);
    session->SetTryUseSnapshot(true);
    auto key = Rosen::defaultStatus;
    session->scenePersistence_->SetHasSnapshot(true, key);

    auto snapshotWindowNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->snapshotWindow_ = AceType::RawPtr(snapshotWindowNode);
    ASSERT_NE(windowScene->snapshotWindow_, nullptr);

    /**
     * @tc.steps: step2. Call OnActivation, the tryUseSnapshot branch should keep snapshot window.
     */
    session->needSnapshot_ = false;
    windowScene->OnActivation();
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_NE(windowScene->snapshotWindow_, nullptr);
    EXPECT_EQ(session->needSnapshot_, true);
    EXPECT_EQ(session->GetShowRecent(), false);
}

/**
 * @tc.name: OnActivation_TryUseSnapshot_FallbackToRemove
 * @tc.desc: Test OnActivation when TryUseSnapshot is false, the snapshot window should be removed
 *           and startingWindow recreated (fallback branch).
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnActivation_TryUseSnapshot_FallbackToRemove, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create windowScene with STATE_DISCONNECT + showingInRecents + snapshotWindow_.
     */
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    session->scenePersistence_ = sptr<Rosen::ScenePersistence>::MakeSptr("bundleName", 1);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);

    session->SetSessionState(Rosen::SessionState::STATE_DISCONNECT);
    session->SetShowRecent(true);
    session->SetTryUseSnapshot(false);
    auto key = Rosen::defaultStatus;
    session->scenePersistence_->SetHasSnapshot(true, key);

    auto snapshotWindowNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->snapshotWindow_ = AceType::RawPtr(snapshotWindowNode);
    ASSERT_NE(windowScene->snapshotWindow_, nullptr);

    /**
     * @tc.steps: step2. Call OnActivation, the fallback branch should remove snapshot window.
     */
    windowScene->OnActivation();
    usleep(WAIT_SYNC_IN_NS);
    EXPECT_EQ(windowScene->snapshotWindow_, nullptr);
    EXPECT_NE(windowScene->startingWindow_, nullptr);
}

/**
 * @tc.name: ReportStartingWindowAnimationEnd_PassesSessionBundleName
 * @tc.desc: ReportStartingWindowAnimationEnd forwards the session bundleName to PerfInterfaces
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, ReportStartingWindowAnimationEnd_PassesSessionBundleName, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Clean the observation state and create a windowScene with BUNDLE_NAME.
     */
    ResetNotifySplashExitTimeForTest();
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    ASSERT_EQ(windowScene->session_->GetSessionInfo().bundleName_, BUNDLE_NAME);
    /**
     * @tc.steps: step2. Trigger the starting window animation end report.
     * @tc.expected: The session bundleName is forwarded unchanged exactly once.
     */
    windowScene->ReportStartingWindowAnimationEnd();
    EXPECT_EQ(GetNotifySplashExitTimeCallCountForTest(), 1);
    EXPECT_EQ(GetLastSplashExitBundleNameForTest(), BUNDLE_NAME);
    EXPECT_GT(GetLastSplashExitTimeForTest(), 0);
}

/**
 * @tc.name: ReportStartingWindowAnimationEnd_PassesSubBundleName
 * @tc.desc: ReportStartingWindowAnimationEnd preserves a bundleName containing a sub-bundle suffix
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, ReportStartingWindowAnimationEnd_PassesSubBundleName, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Clean the observation state and create a windowScene with a sub bundleName.
     */
    const std::string subBundleName = "com.example.helloworld:sub";
    ResetNotifySplashExitTimeForTest();
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = subBundleName,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    /**
     * @tc.steps: step2. Trigger the starting window animation end report.
     * @tc.expected: The sub bundleName is forwarded character by character without truncation.
     */
    windowScene->ReportStartingWindowAnimationEnd();
    EXPECT_EQ(GetNotifySplashExitTimeCallCountForTest(), 1);
    EXPECT_EQ(GetLastSplashExitBundleNameForTest(), subBundleName);
    EXPECT_EQ(GetLastSplashExitBundleNameForTest().length(), subBundleName.length());
}

/**
 * @tc.name: ReportStartingWindowAnimationEnd_DedupKeepsFirstBundleName
 * @tc.desc: A duplicated report is skipped, so the bundleName is forwarded only on the first call
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, ReportStartingWindowAnimationEnd_DedupKeepsFirstBundleName, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Clean the observation state and report once.
     */
    ResetNotifySplashExitTimeForTest();
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    windowScene->ReportStartingWindowAnimationEnd();
    ASSERT_EQ(GetNotifySplashExitTimeCallCountForTest(), 1);
    /**
     * @tc.steps: step2. Report again for the same animation cycle.
     * @tc.expected: No additional bundleName is forwarded and the observed value is unchanged.
     */
    windowScene->ReportStartingWindowAnimationEnd();
    EXPECT_EQ(GetNotifySplashExitTimeCallCountForTest(), 1);
    EXPECT_EQ(GetLastSplashExitBundleNameForTest(), BUNDLE_NAME);
    EXPECT_TRUE(windowScene->startingWindowAnimationReported_);
}

/**
 * @tc.name: ReportStartingWindowAnimationEnd_ResetForwardsBundleNameAgain
 * @tc.desc: Resetting the reported flag makes the next report forward bundleName again
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, ReportStartingWindowAnimationEnd_ResetForwardsBundleNameAgain, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Report once, then reset the flag to simulate a new animation cycle.
     */
    ResetNotifySplashExitTimeForTest();
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    windowScene->ReportStartingWindowAnimationEnd();
    ASSERT_EQ(GetNotifySplashExitTimeCallCountForTest(), 1);
    windowScene->startingWindowAnimationReported_ = false;
    /**
     * @tc.steps: step2. Report again after the reset.
     * @tc.expected: bundleName is forwarded a second time.
     */
    windowScene->ReportStartingWindowAnimationEnd();
    EXPECT_EQ(GetNotifySplashExitTimeCallCountForTest(), 2);
    EXPECT_EQ(GetLastSplashExitBundleNameForTest(), BUNDLE_NAME);
}

/**
 * @tc.name: IsUIExtensionHideNonSecureWindow_NullSession
 * @tc.desc: IsUIExtensionHideNonSecureWindow returns false when session_ is null
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, IsUIExtensionHideNonSecureWindow_NullSession, TestSize.Level1)
{
    sptr<Rosen::Session> nullSession = nullptr;
    auto windowScene = AceType::MakeRefPtr<WindowScene>(nullSession);
    ASSERT_NE(windowScene, nullptr);
    EXPECT_FALSE(windowScene->IsUIExtensionHideNonSecureWindow());
}

/**
 * @tc.name: IsUIExtensionHideNonSecureWindow_NoSelfSceneSession
 * @tc.desc: IsUIExtensionHideNonSecureWindow returns false when the self scene session is not found
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, IsUIExtensionHideNonSecureWindow_NoSelfSceneSession, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "NoSelfSceneSession",
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    ssm_->sceneSessionMap_.erase(session->GetPersistentId());

    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    EXPECT_FALSE(windowScene->IsUIExtensionHideNonSecureWindow());
}

/**
 * @tc.name: IsUIExtensionHideNonSecureWindow_NegativeParentId
 * @tc.desc: IsUIExtensionHideNonSecureWindow returns false when parent persistent id is negative
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, IsUIExtensionHideNonSecureWindow_NegativeParentId, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "NegativeParentId",
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    auto sceneSession = ssm_->GetSceneSession(session->GetPersistentId());
    ASSERT_NE(sceneSession, nullptr);
    sceneSession->SetParentPersistentId(-1);

    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    EXPECT_FALSE(windowScene->IsUIExtensionHideNonSecureWindow());
}

/**
 * @tc.name: IsUIExtensionHideNonSecureWindow_NoParentSceneSession
 * @tc.desc: IsUIExtensionHideNonSecureWindow returns false when the parent scene session is not found
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, IsUIExtensionHideNonSecureWindow_NoParentSceneSession, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = "NoParentSceneSession",
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto session = ssm_->RequestSceneSession(sessionInfo);
    ASSERT_NE(session, nullptr);
    auto sceneSession = ssm_->GetSceneSession(session->GetPersistentId());
    ASSERT_NE(sceneSession, nullptr);
    sceneSession->SetParentPersistentId(0x7FFFFFFF);

    auto windowScene = AceType::MakeRefPtr<WindowScene>(session);
    ASSERT_NE(windowScene, nullptr);
    EXPECT_FALSE(windowScene->IsUIExtensionHideNonSecureWindow());
}

/**
 * @tc.name: IsUIExtensionHideNonSecureWindow_ParentExtInfos
 * @tc.desc: IsUIExtensionHideNonSecureWindow returns false for empty parent ext infos and true
 *           after the hide non secure window flag is set
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, IsUIExtensionHideNonSecureWindow_ParentExtInfos, TestSize.Level1)
{
    Rosen::SessionInfo parentInfo = {
        .abilityName_ = "ParentAbility",
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto parentSession = ssm_->RequestSceneSession(parentInfo);
    ASSERT_NE(parentSession, nullptr);
    auto parentPersistentId = parentSession->GetPersistentId();

    Rosen::SessionInfo childInfo = {
        .abilityName_ = "ChildAbility",
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto childSession = ssm_->RequestSceneSession(childInfo);
    ASSERT_NE(childSession, nullptr);
    auto childSceneSession = ssm_->GetSceneSession(childSession->GetPersistentId());
    ASSERT_NE(childSceneSession, nullptr);
    childSceneSession->SetParentPersistentId(parentPersistentId);
    auto parentSceneSession = ssm_->GetSceneSession(parentPersistentId);
    ASSERT_NE(parentSceneSession, nullptr);

    auto windowScene = AceType::MakeRefPtr<WindowScene>(childSession);
    ASSERT_NE(windowScene, nullptr);
    EXPECT_FALSE(windowScene->IsUIExtensionHideNonSecureWindow());

    Rosen::UIExtensionTokenInfo tokenInfo;
    tokenInfo.persistentId = 4321;
    parentSceneSession->AddExtensionTokenInfo(tokenInfo);
    parentSceneSession->UpdateExtWindowFlags(4321, Rosen::ExtensionWindowFlags(1),
        Rosen::ExtensionWindowFlags(1));
    EXPECT_TRUE(windowScene->IsUIExtensionHideNonSecureWindow());
}

/**
 * @tc.name: OnAttachToMainTree_HideByUIExtensionSkipsVisible
 * @tc.desc: OnAttachToMainTree returns early and keeps the surface invisible when the child window
 *           is hidden by UIExtension and the main session is not recent
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAttachToMainTree_HideByUIExtensionSkipsVisible, TestSize.Level1)
{
    Rosen::SessionInfo parentInfo = {
        .abilityName_ = "OnAttachParent",
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto parentSession = ssm_->RequestSceneSession(parentInfo);
    ASSERT_NE(parentSession, nullptr);
    auto parentPersistentId = parentSession->GetPersistentId();
    auto parentSceneSession = ssm_->GetSceneSession(parentPersistentId);
    ASSERT_NE(parentSceneSession, nullptr);
    Rosen::UIExtensionTokenInfo tokenInfo;
    tokenInfo.persistentId = 4322;
    parentSceneSession->AddExtensionTokenInfo(tokenInfo);
    parentSceneSession->UpdateExtWindowFlags(4322, Rosen::ExtensionWindowFlags(1),
        Rosen::ExtensionWindowFlags(1));

    Rosen::SessionInfo childInfo = {
        .abilityName_ = "OnAttachChild",
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .windowType_ = static_cast<uint32_t>(Rosen::WindowType::WINDOW_TYPE_APP_SUB_WINDOW),
    };
    auto childSession = ssm_->RequestSceneSession(childInfo);
    ASSERT_NE(childSession, nullptr);
    auto childSceneSession = ssm_->GetSceneSession(childSession->GetPersistentId());
    ASSERT_NE(childSceneSession, nullptr);
    childSceneSession->SetParentPersistentId(parentPersistentId);

    auto windowScene = AceType::MakeRefPtr<WindowScene>(childSession);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    Rosen::RSSurfaceNodeConfig config = {
        .SurfaceNodeName = "HideByUIExtensionSurfaceNode"
    };
    childSession->surfaceNode_ = Rosen::RSSurfaceNode::Create(config);
    ASSERT_NE(childSession->surfaceNode_, nullptr);
    childSession->surfaceNode_->SetVisible(false);

    windowScene->OnAttachToMainTree();
    EXPECT_FALSE(childSession->surfaceNode_->GetStagingProperties().GetVisible());
}

/**
 * @tc.name: OnAttachToMainTree_NormalPathSetsVisible
 * @tc.desc: OnAttachToMainTree follows the original path and sets the surface visible when the window
 *           is not hidden by UIExtension and the main session is not recent
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, OnAttachToMainTree_NormalPathSetsVisible, TestSize.Level1)
{
    Rosen::SessionInfo childInfo = {
        .abilityName_ = "NormalAttachChild",
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
        .windowType_ = static_cast<uint32_t>(Rosen::WindowType::WINDOW_TYPE_APP_SUB_WINDOW),
    };
    auto childSession = ssm_->RequestSceneSession(childInfo);
    ASSERT_NE(childSession, nullptr);
    auto windowScene = AceType::MakeRefPtr<WindowScene>(childSession);
    ASSERT_NE(windowScene, nullptr);
    auto frameNode = FrameNode::CreateFrameNode(V2::WINDOW_SCENE_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), windowScene);
    windowScene->frameNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(windowScene->GetHost(), nullptr);
    Rosen::RSSurfaceNodeConfig config = {
        .SurfaceNodeName = "NormalSurfaceNode"
    };
    childSession->surfaceNode_ = Rosen::RSSurfaceNode::Create(config);
    ASSERT_NE(childSession->surfaceNode_, nullptr);
    childSession->surfaceNode_->SetVisible(false);

    windowScene->OnAttachToMainTree();
    EXPECT_TRUE(childSession->surfaceNode_->GetStagingProperties().GetVisible());
}

/**
 * @tc.name: SetSubSessionVisible_SkipWhenHideByUIExtension
 * @tc.desc: SetSubSessionVisible skips setting sub sessions visible when the main scene session has
 *           the hide non secure window flag
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, SetSubSessionVisible_SkipWhenHideByUIExtension, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    auto mainSceneSession = ssm_->GetSceneSession(windowScene->session_->GetPersistentId());
    ASSERT_NE(mainSceneSession, nullptr);
    Rosen::UIExtensionTokenInfo tokenInfo;
    tokenInfo.persistentId = 4323;
    mainSceneSession->AddExtensionTokenInfo(tokenInfo);
    mainSceneSession->UpdateExtWindowFlags(4323, Rosen::ExtensionWindowFlags(1),
        Rosen::ExtensionWindowFlags(1));

    Rosen::SessionInfo subSessionInfo = {
        .abilityName_ = "HideByUIExtensionSubAbility",
        .bundleName_ = "SUB_BUNDLE_NAME",
        .moduleName_ = "SUB_MODULE_NAME",
    };
    auto subSession = ssm_->RequestSceneSession(subSessionInfo);
    ASSERT_NE(subSession, nullptr);
    Rosen::RSSurfaceNodeConfig config = {
        .SurfaceNodeName = "HideByUIExtensionSubSurfaceNode"
    };
    subSession->surfaceNode_ = Rosen::RSSurfaceNode::Create(config);
    ASSERT_NE(subSession->surfaceNode_, nullptr);
    subSession->surfaceNode_->SetVisible(false);
    windowScene->weakSubSessions_.push_back(subSession);

    windowScene->SetSubSessionVisible();
    EXPECT_FALSE(subSession->surfaceNode_->GetStagingProperties().GetVisible());
}

/**
 * @tc.name: SetSubSessionVisible_NormalWhenMainSessionMissing
 * @tc.desc: SetSubSessionVisible follows the original path and sets sub sessions visible when the main
 *           scene session is not found
 * @tc.type: FUNC
 */
HWTEST_F(WindowSceneTest, SetSubSessionVisible_NormalWhenMainSessionMissing, TestSize.Level1)
{
    Rosen::SessionInfo sessionInfo = {
        .abilityName_ = ABILITY_NAME,
        .bundleName_ = BUNDLE_NAME,
        .moduleName_ = MODULE_NAME,
    };
    auto windowScene = CreateWindowSceneForStartingWindowTest(sessionInfo);
    ASSERT_NE(windowScene, nullptr);
    ssm_->sceneSessionMap_.erase(windowScene->session_->GetPersistentId());

    Rosen::SessionInfo subSessionInfo = {
        .abilityName_ = "NoMainSceneSessionSubAbility",
        .bundleName_ = "SUB_BUNDLE_NAME",
        .moduleName_ = "SUB_MODULE_NAME",
    };
    auto subSession = ssm_->RequestSceneSession(subSessionInfo);
    ASSERT_NE(subSession, nullptr);
    Rosen::RSSurfaceNodeConfig config = {
        .SurfaceNodeName = "NoMainSceneSessionSubSurfaceNode"
    };
    subSession->surfaceNode_ = Rosen::RSSurfaceNode::Create(config);
    ASSERT_NE(subSession->surfaceNode_, nullptr);
    subSession->surfaceNode_->SetVisible(false);
    windowScene->weakSubSessions_.push_back(subSession);

    windowScene->SetSubSessionVisible();
    EXPECT_TRUE(subSession->surfaceNode_->GetStagingProperties().GetVisible());
}

} // namespace OHOS::Ace::NG
