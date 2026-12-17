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

#include <optional>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "base/log/log_wrapper.h"
#include "base/utils/layout_break_point.h"
#include "base/utils/system_properties.h"
#include "core/common/ace_application_info.h"
#include "core/common/container_consts.h"
#include "core/common/event_manager.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/gestures/recognizers/click_recognizer.h"
#include "core/components_ng/manager/handedness/handedness_config.h"
#include "core/components_ng/manager/handedness/handedness_manager.h"
#include "core/components_ng/pattern/bubble/bubble_pattern.h"
#include "core/components_ng/pattern/dialog/dialog_pattern.h"
#include "core/components_ng/pattern/menu/menu_tag_constants.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/sheet/sheet_presentation_layout_algorithm.h"
#include "core/components_ng/pattern/sheet/sheet_presentation_pattern.h"
#include "core/components_ng/syntax/if_else_node.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/base/element_register.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/common/mock_window.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t INVALID_NODE_ID = -1;
constexpr float FRAME_WIDTH = 100.0f;
constexpr float FRAME_HEIGHT = 50.0f;
constexpr float FRAME_OFFSET_X = 200.0f;
constexpr float FRAME_OFFSET_Y = 300.0f;

RefPtr<HandednessManager> GetHandednessManager()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    return pipeline ? pipeline->handednessManager_ : nullptr;
}

void ResetManagerState(const RefPtr<HandednessManager>& manager)
{
    if (!manager) {
        return;
    }
    manager->operatingHand_ = 0;
    manager->lastFocusNodeId_ = INVALID_NODE_ID;
    manager->touchAnchorNodeId_ = INVALID_NODE_ID;
    manager->touchAnchorPos_ = OffsetF(0.0f, 0.0f);
    manager->responseSequenceRecorded_ = false;
    manager->boundAnchorNodeId_ = INVALID_NODE_ID;
    manager->boundAnchorPos_ = OffsetF(0.0f, 0.0f);
    manager->launchAnchorFromHost_.reset();
    manager->overlayBoundTargetId_ = INVALID_NODE_ID;
    manager->webHandednessAnchorQueryFunc_ = nullptr;
}

class ScreenReaderGuard {
public:
    explicit ScreenReaderGuard(bool enabled)
        : previous_(AceApplicationInfo::GetInstance().IsAccessibilityScreenReadEnabled())
    {
        AceApplicationInfo::GetInstance().SetAccessibilityScreenReadEnabled(enabled);
    }
    ~ScreenReaderGuard()
    {
        AceApplicationInfo::GetInstance().SetAccessibilityScreenReadEnabled(previous_);
    }

private:
    bool previous_;
};

class LogLevelGuard {
public:
    explicit LogLevelGuard(LogLevel level) : previous_(LogWrapper::GetLogLevel())
    {
        LogWrapper::SetLogLevel(level);
    }
    ~LogLevelGuard()
    {
        LogWrapper::SetLogLevel(previous_);
    }

private:
    LogLevel previous_;
};

class LayoutBreakpointsGuard {
public:
    LayoutBreakpointsGuard()
        : widthBackup_(SystemProperties::widthLayoutBreakpoints_),
          heightBackup_(SystemProperties::heightLayoutBreakpoints_)
    {}
    ~LayoutBreakpointsGuard()
    {
        SystemProperties::widthLayoutBreakpoints_ = widthBackup_;
        SystemProperties::heightLayoutBreakpoints_ = heightBackup_;
    }

private:
    WidthLayoutBreakPoint widthBackup_;
    HeightLayoutBreakPoint heightBackup_;
};

RefPtr<FrameNode> CreateSimpleNode(const std::string& tag, const RefPtr<Pattern>& pattern = nullptr)
{
    return FrameNode::CreateFrameNode(tag, ElementRegister::GetInstance()->MakeUniqueId(),
        pattern ? pattern : AceType::MakeRefPtr<Pattern>());
}

std::pair<RefPtr<FrameNode>, RefPtr<FrameNode>> CreateActiveAttachedNode(
    const RefPtr<MockPipelineContext>& pipeline, const std::string& tag,
    float width, float height, float offsetX, float offsetY)
{
    auto node = CreateSimpleNode(tag);
    auto geoNode = node->GetGeometryNode();
    geoNode->SetFrameSize(SizeF(width, height));
    geoNode->SetFrameOffset(OffsetF(offsetX, offsetY));
    auto render = AceType::DynamicCast<MockRenderContext>(node->GetRenderContext());
    if (render) {
        render->SetPaintRectWithTransform(RectF(offsetX, offsetY, width, height));
    }
    auto root = CreateSimpleNode(V2::ROOT_ETS_TAG);
    auto rootRender = AceType::DynamicCast<MockRenderContext>(root->GetRenderContext());
    if (rootRender) {
        rootRender->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 1000.0f, 1000.0f));
    }
    root->AddChild(node);
    root->AttachContext(AceType::RawPtr(pipeline), true);
    root->AttachToMainTree(true);
    node->SetActive(true);
    root->SetActive(true);
    return { root, node };
}

void SetSmallWindowRect()
{
    MockPipelineContext::SetCurrentWindowRect(Rect(0, 0, 100, 100));
}

void SetLargeWindowRect()
{
    MockPipelineContext::SetCurrentWindowRect(Rect(0, 0, 720, 1280));
}

class HostRectContainer : public MockContainer {
public:
    using MockContainer::MockContainer;

    Rect GetUIExtensionHostWindowRect() override
    {
        return hostRect_;
    }

    Rect hostRect_;
};

RefPtr<MockPipelineContext> CreateNodePipeline(int32_t instanceId)
{
    auto nodePipeline = AceType::MakeRefPtr<NiceMock<MockPipelineContext>>();
    nodePipeline->SetThisInstanceId(instanceId);
    return nodePipeline;
}
} // namespace

class HandednessManagerTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    RefPtr<HostRectContainer> host_;
};

void HandednessManagerTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->window_ = std::make_shared<NiceMock<MockWindow>>();
    MockContainer::SetUp(pipeline);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    pipeline->SetThemeManager(themeManager);
}

void HandednessManagerTestNg::TearDownTestSuite()
{
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
}

void HandednessManagerTestNg::SetUp()
{
    auto pipeline = MockPipelineContext::GetCurrent();
    if (pipeline) {
        auto mgr = AceType::MakeRefPtr<HandednessManager>(WeakPtr(pipeline));
        pipeline->handednessManager_ = mgr;
        host_ = AceType::MakeRefPtr<NiceMock<HostRectContainer>>(pipeline);
        MockContainer::SetGetContainerCallback([host = host_](int32_t) { return host; });
    }
    SetLargeWindowRect();
}

void HandednessManagerTestNg::TearDown()
{
    MockContainer::SetGetContainerCallback(nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->SetIsCurrentInForceSplitMode(false);
    pipeline->RegisterWindowDensityCallback(nullptr);
    SetLargeWindowRect();
}

// ================ SetOperatingHand / GetOperatingHand ================

/**
 * @tc.name: SetOperatingHand001
 * @tc.desc: Test SetOperatingHand with left hand (1)
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetOperatingHand001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    manager->SetOperatingHand(1);
    EXPECT_EQ(manager->GetOperatingHand(), 1);
}

/**
 * @tc.name: SetOperatingHand002
 * @tc.desc: Test SetOperatingHand with right hand (2)
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetOperatingHand002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    manager->SetOperatingHand(2);
    EXPECT_EQ(manager->GetOperatingHand(), 2);
}

/**
 * @tc.name: SetOperatingHand003
 * @tc.desc: Test SetOperatingHand with unknown hand (0)
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetOperatingHand003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    manager->SetOperatingHand(0);
    EXPECT_EQ(manager->GetOperatingHand(), 0);
}

// ================ SetLastFocusNodeId / GetLastFocusNodeId ================

/**
 * @tc.name: SetLastFocusNodeId001
 * @tc.desc: Test SetLastFocusNodeId with valid id
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetLastFocusNodeId001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    manager->SetLastFocusNodeId(42, OffsetF(0.0f, 0.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), 42);
}

/**
 * @tc.name: SetLastFocusNodeId002
 * @tc.desc: Test SetLastFocusNodeId with -1 (invalid)
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetLastFocusNodeId002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    manager->SetLastFocusNodeId(INVALID_NODE_ID, OffsetF(0.0f, 0.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
}

// ================ IsBreakpointMet ================

/**
 * @tc.name: IsBreakpointMet001
 * @tc.desc: Large window (720x1280) meets breakpoint condition
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, IsBreakpointMet001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    SetLargeWindowRect();
    EXPECT_TRUE(manager->IsBreakpointMet());
}

/**
 * @tc.name: IsBreakpointMet002
 * @tc.desc: Small window does not meet breakpoint condition
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, IsBreakpointMet002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    SetSmallWindowRect();
    EXPECT_FALSE(manager->IsBreakpointMet());
}

/**
 * @tc.name: IsBreakpointMet003
 * @tc.desc: Wide window (1600x400) meets breakpoint via WIDTH_LG
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, IsBreakpointMet003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    MockPipelineContext::SetCurrentWindowRect(Rect(0, 0, 1600, 400));
    EXPECT_TRUE(manager->IsBreakpointMet());
}

/**
 * @tc.name: IsBreakpointMet004
 * @tc.desc: Narrow-tall window (SM width + LG height) does NOT meet the follow breakpoint
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, IsBreakpointMet004, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    host_->hostRect_ = Rect(0, 0, 400, 1280);
    EXPECT_FALSE(manager->IsBreakpointMet());
}

/**
 * @tc.name: IsBreakpointMet005
 * @tc.desc: Medium-width short window (MD width + SM height) does NOT meet the follow breakpoint
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, IsBreakpointMet005, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    host_->hostRect_ = Rect(0, 0, 720, 400);
    EXPECT_FALSE(manager->IsBreakpointMet());
}

// ================ QueryHoldHandPosture / QueryHoldHandPostureFromMsdp ================

/**
 * @tc.name: QueryHoldHandPosture001
 * @tc.desc: Test QueryHoldHandPosture returns 0 when MSDP unavailable (test env)
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryHoldHandPosture001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    // MSDP_MOTION_EXISTS not defined in test => returns 0
    EXPECT_EQ(manager->QueryHoldHandPosture(), 0);
}

/**
 * @tc.name: QueryHoldHandPostureFromMsdp001
 * @tc.desc: Test QueryHoldHandPostureFromMsdp returns 0 when MSDP unavailable
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryHoldHandPostureFromMsdp001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    EXPECT_EQ(manager->QueryHoldHandPostureFromMsdp(), 0);
}

// ================ QueryPopupSideByHoldingHand ================

/**
 * @tc.name: QueryPopupSideByHoldingHand001
 * @tc.desc: Breakpoint not met => returns CENTER
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryPopupSideByHoldingHand001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetSmallWindowRect();
    EXPECT_EQ(manager->QueryPopupSideByHoldingHand(), PopupSide::CENTER);
}

/**
 * @tc.name: QueryPopupSideByHoldingHand002
 * @tc.desc: Breakpoint met, posture=0 (unknown) => CENTER
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryPopupSideByHoldingHand002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    // MSDP unavailable => posture=0 => CENTER
    EXPECT_EQ(manager->QueryPopupSideByHoldingHand(), PopupSide::CENTER);
}

/**
 * @tc.name: QueryPopupSideByHoldingHand003
 * @tc.desc: Breakpoint met, posture=0, operatingHand=1 => CENTER (posture 0 always CENTER)
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryPopupSideByHoldingHand003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    manager->SetOperatingHand(1);
    // posture=0 in test env => CENTER
    EXPECT_EQ(manager->QueryPopupSideByHoldingHand(), PopupSide::CENTER);
}

// ================ CalcPopupSide ================

/**
 * @tc.name: CalcPopupSide001
 * @tc.desc: posture=1 (left holding), operatingHand=0 (unrecognized) => LEFT (fallback to holding hand)
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide001, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(1, 0), PopupSide::LEFT);
}

/**
 * @tc.name: CalcPopupSide002
 * @tc.desc: posture=1 (left holding), operatingHand=1 (left) => LEFT
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide002, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(1, 1), PopupSide::LEFT);
}

/**
 * @tc.name: CalcPopupSide003
 * @tc.desc: posture=1 (left holding), operatingHand=2 (right, crossed) => CENTER
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide003, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(1, 2), PopupSide::CENTER);
}

/**
 * @tc.name: CalcPopupSide004
 * @tc.desc: posture=2 (right holding), operatingHand=0 (unrecognized) => RIGHT (fallback to holding hand)
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide004, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(2, 0), PopupSide::RIGHT);
}

/**
 * @tc.name: CalcPopupSide005
 * @tc.desc: posture=2 (right holding), operatingHand=2 (right) => RIGHT
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide005, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(2, 2), PopupSide::RIGHT);
}

/**
 * @tc.name: CalcPopupSide006
 * @tc.desc: posture=2 (right holding), operatingHand=1 (left, crossed) => CENTER
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide006, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(2, 1), PopupSide::CENTER);
}

/**
 * @tc.name: CalcPopupSide007
 * @tc.desc: posture=3 (both hands holding), operatingHand=1 => LEFT
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide007, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(3, 1), PopupSide::LEFT);
}

/**
 * @tc.name: CalcPopupSide008
 * @tc.desc: posture=3 (both hands holding), operatingHand=2 => RIGHT
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide008, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(3, 2), PopupSide::RIGHT);
}

/**
 * @tc.name: CalcPopupSide009
 * @tc.desc: posture=3 (both hands holding), operatingHand=0 (unrecognized) => CENTER
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide009, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(3, 0), PopupSide::CENTER);
}

/**
 * @tc.name: CalcPopupSide010
 * @tc.desc: posture=0/16/-1 (unknown or invalid) => CENTER
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CalcPopupSide010, TestSize.Level1)
{
    EXPECT_EQ(HandednessManager::CalcPopupSide(0, 1), PopupSide::CENTER);
    EXPECT_EQ(HandednessManager::CalcPopupSide(0, 2), PopupSide::CENTER);
    EXPECT_EQ(HandednessManager::CalcPopupSide(16, 1), PopupSide::CENTER);
    EXPECT_EQ(HandednessManager::CalcPopupSide(-1, 0), PopupSide::CENTER);
}

// ================ QueryAnchorPosition (no-arg overload) ================

/**
 * @tc.name: QueryAnchorPosition001
 * @tc.desc: Breakpoint not met => returns {-1, (0,0)}
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPosition001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetSmallWindowRect();
    auto [nodeId, offset] = manager->QueryAnchorPosition();
    EXPECT_EQ(nodeId, INVALID_NODE_ID);
    EXPECT_EQ(offset.GetX(), 0.0f);
    EXPECT_EQ(offset.GetY(), 0.0f);
}

/**
 * @tc.name: QueryAnchorPosition002
 * @tc.desc: Breakpoint met, lastFocusNodeId=-1 (no valid node) => {-1, (0,0)}
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPosition002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto [nodeId, offset] = manager->QueryAnchorPosition();
    EXPECT_EQ(nodeId, INVALID_NODE_ID);
    EXPECT_EQ(offset.GetX(), 0.0f);
    EXPECT_EQ(offset.GetY(), 0.0f);
}

// ================ QueryAnchorPosition(nodeId) ================

/**
 * @tc.name: QueryAnchorPositionWithId001
 * @tc.desc: Breakpoint not met => returns {-1, (0,0)}
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionWithId001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    SetSmallWindowRect();
    auto [nodeId, offset] = manager->QueryAnchorPosition(1);
    EXPECT_EQ(nodeId, INVALID_NODE_ID);
    EXPECT_EQ(offset.GetX(), 0.0f);
    EXPECT_EQ(offset.GetY(), 0.0f);
}

/**
 * @tc.name: QueryAnchorPositionWithId002
 * @tc.desc: Breakpoint met, nodeId=-1, lastFocusNodeId=-1 => {-1, (0,0)}
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionWithId002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto [nodeId, offset] = manager->QueryAnchorPosition(INVALID_NODE_ID);
    EXPECT_EQ(nodeId, INVALID_NODE_ID);
    EXPECT_EQ(offset.GetX(), 0.0f);
    EXPECT_EQ(offset.GetY(), 0.0f);
}

/**
 * @tc.name: QueryAnchorPositionWithId003
 * @tc.desc: Breakpoint met, nodeId is valid but not registered => {-1, (0,0)}
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionWithId003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto [nodeId, offset] = manager->QueryAnchorPosition(999999);
    EXPECT_EQ(nodeId, INVALID_NODE_ID);
    EXPECT_EQ(offset.GetX(), 0.0f);
    EXPECT_EQ(offset.GetY(), 0.0f);
}

/**
 * @tc.name: QueryAnchorPositionWithId004
 * @tc.desc: Breakpoint met, valid registered FrameNode => returns center coordinates
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionWithId004, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();

    auto frameNode = FrameNode::CreateFrameNode("test", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(frameNode, nullptr);
    int32_t nodeId = frameNode->GetId();

    auto geoNode = frameNode->GetGeometryNode();
    ASSERT_NE(geoNode, nullptr);
    geoNode->SetFrameSize(SizeF(FRAME_WIDTH, FRAME_HEIGHT));
    geoNode->SetFrameOffset(OffsetF(FRAME_OFFSET_X, FRAME_OFFSET_Y));

    auto [resultNodeId, resultOffset] = manager->QueryAnchorPosition(nodeId);
    EXPECT_EQ(resultNodeId, nodeId);
}

/**
 * @tc.name: QueryAnchorPositionWithId005
 * @tc.desc: Same-window node (context == manager pipeline) => anchor is live center,
 *           no window-rect translation applied
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionWithId005, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();

    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);

    auto frameNode = FrameNode::CreateFrameNode("test", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(frameNode, nullptr);
    int32_t nodeId = frameNode->GetId();

    auto geoNode = frameNode->GetGeometryNode();
    ASSERT_NE(geoNode, nullptr);
    geoNode->SetFrameSize(SizeF(FRAME_WIDTH, FRAME_HEIGHT));
    geoNode->SetFrameOffset(OffsetF(FRAME_OFFSET_X, FRAME_OFFSET_Y));
    // Attach to the same pipeline as the manager => instance ids match, no translation.
    frameNode->AttachContext(AceType::RawPtr(pipeline), false);

    auto [resultNodeId, resultOffset] = manager->QueryAnchorPosition(nodeId);
    EXPECT_EQ(resultNodeId, nodeId);
    constexpr float EXPECTED_X = FRAME_OFFSET_X + FRAME_WIDTH / 2.0f;
    constexpr float EXPECTED_Y = FRAME_OFFSET_Y + FRAME_HEIGHT / 2.0f;
    EXPECT_FLOAT_EQ(resultOffset.GetX(), EXPECTED_X);
    EXPECT_FLOAT_EQ(resultOffset.GetY(), EXPECTED_Y);
}

/**
 * @tc.name: QueryAnchorPositionBreakpoint001
 * @tc.desc: FOLLOW_ANCHOR uses IsBreakpointMet: SM width + LG height (the former
 *           vertical-only case) no longer enables anchor follow => {-1, (0,0)}
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionBreakpoint001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    host_->hostRect_ = Rect(0, 0, 400, 1280);
    auto [nodeId, offset] = manager->QueryAnchorPosition(1);
    EXPECT_EQ(nodeId, INVALID_NODE_ID);
    EXPECT_EQ(offset.GetX(), 0.0f);
    EXPECT_EQ(offset.GetY(), 0.0f);
}

/**
 * @tc.name: QueryAnchorPositionBreakpoint002
 * @tc.desc: FOLLOW_ANCHOR uses IsBreakpointMet: MD width + SM height no longer enables
 *           anchor follow => {-1, (0,0)}
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionBreakpoint002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    host_->hostRect_ = Rect(0, 0, 720, 400);
    auto [nodeId, offset] = manager->QueryAnchorPosition(1);
    EXPECT_EQ(nodeId, INVALID_NODE_ID);
    EXPECT_EQ(offset.GetX(), 0.0f);
    EXPECT_EQ(offset.GetY(), 0.0f);
}

/**
 * @tc.name: QueryAnchorPositionCrossWindow001
 * @tc.desc: Node belongs to a different pipeline instance (subwindow). The unit test
 *           environment shares one static window rect across all mock pipelines, so the
 *           cross-window translation sees a zero delta and degrades to the recorded
 *           touch snapshot instead of the translated live center.
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionCrossWindow001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();

    constexpr int32_t NODE_INSTANCE_ID = 100;
    auto nodePipeline = CreateNodePipeline(NODE_INSTANCE_ID);
    ASSERT_NE(nodePipeline, nullptr);

    auto frameNode = FrameNode::CreateFrameNode("test", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(frameNode, nullptr);
    int32_t nodeId = frameNode->GetId();

    auto geoNode = frameNode->GetGeometryNode();
    ASSERT_NE(geoNode, nullptr);
    geoNode->SetFrameSize(SizeF(FRAME_WIDTH, FRAME_HEIGHT));
    geoNode->SetFrameOffset(OffsetF(FRAME_OFFSET_X, FRAME_OFFSET_Y));

    // Build a realistic subwindow tree (root -> content): the live-anchor path's
    // trustworthiness check needs a coordinate ancestor (GetVisibleRect zeroes the
    // visible rect for parentless nodes), a root-tagged boundary node (detached check),
    // on-main-tree state, active state (FrameNode::isActive_ defaults to false) and
    // non-empty paint rects (mock render contexts return an empty rect otherwise).
    // A bare parentless inactive node wrongly degrades to the (0, 0) touch snapshot
    // recorded below, which is exactly what this case must NOT do.
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(rootNode, nullptr);
    rootNode->AddChild(frameNode);
    auto nodeRender = AceType::DynamicCast<MockRenderContext>(frameNode->GetRenderContext());
    auto rootRender = AceType::DynamicCast<MockRenderContext>(rootNode->GetRenderContext());
    ASSERT_NE(nodeRender, nullptr);
    ASSERT_NE(rootRender, nullptr);
    nodeRender->SetPaintRectWithTransform(RectF(FRAME_OFFSET_X, FRAME_OFFSET_Y, FRAME_WIDTH, FRAME_HEIGHT));
    rootRender->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 1000.0f, 1000.0f));
    rootNode->AttachContext(AceType::RawPtr(nodePipeline), true);
    rootNode->AttachToMainTree(true);
    frameNode->SetActive(true);

    EXPECT_EQ(manager->QueryAnchorPosition(nodeId).second, OffsetF(250, 325));

    // Mirror the touch-down focus id on the manager, as the EventManager chain does.
    manager->SetLastFocusNodeId(nodeId, OffsetF(0.0f, 0.0f));

    auto [resultNodeId, resultOffset] = manager->QueryAnchorPosition();
    EXPECT_EQ(resultNodeId, nodeId);
    // All mock pipelines share one static window rect, so the cross-window delta is zero
    // and the live center cannot be translated; the query degrades to the recorded
    // touch snapshot (0, 0) instead of the live center.
    EXPECT_FLOAT_EQ(resultOffset.GetX(), 0.0f);
    EXPECT_FLOAT_EQ(resultOffset.GetY(), 0.0f);
}

HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionCrossWindow002, TestSize.Level1)
{
    const OffsetF center(20, 40);
    const Rect managerRect(50, 30, 960, 720);
    auto shiftedX = HandednessManager::TranslateWindowOffset(Rect(180, 10, 720, 600), managerRect, center);
    auto shiftedY = HandednessManager::TranslateWindowOffset(Rect(50, 80, 720, 600), managerRect, center);
    ASSERT_TRUE(shiftedX.has_value());
    ASSERT_TRUE(shiftedY.has_value());
    EXPECT_EQ(shiftedX.value(), OffsetF(150, 20));
    EXPECT_EQ(shiftedY.value(), OffsetF(20, 90));
    EXPECT_FALSE(HandednessManager::TranslateWindowOffset(managerRect, managerRect, center));
}

HWTEST_F(HandednessManagerTestNg, QueryAnchorPositionCrossWindow003, TestSize.Level1)
{
    auto current = MockPipelineContext::GetCurrent();
    auto manager = GetHandednessManager();
    auto boundary = CreateSimpleNode("boundary");
    auto frame = CreateSimpleNode("frame");
    const OffsetF center(10, 20);
    HandednessManager expired { WeakPtr<PipelineContext>() };
    EXPECT_EQ(expired.TranslateToManagerWindow(boundary, frame, center), center);
    boundary->DetachContext();
    frame->DetachContext();
    MockPipelineContext::pipeline_.Reset();
    auto detached = manager->TranslateToManagerWindow(boundary, frame, center);
    MockPipelineContext::pipeline_ = current;
    EXPECT_EQ(detached, center);
}

// ================ EventManager::UpdateHandednessOnTouchDown ================

/**
 * @tc.name: UpdateHandednessOnTouchDown001
 * @tc.desc: Touch down with no touchTestResults for the event id => no crash, no SetLastFocusNodeId
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, UpdateHandednessOnTouchDown001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);

    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    TouchEvent event;
    event.id = 0;
    event.type = TouchType::DOWN;
    // touchTestResults_ is empty => resultIter == end => skip
    eventManager->UpdateHandednessOnTouchDown(event);
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
}

/**
 * @tc.name: UpdateHandednessOnTouchDown002
 * @tc.desc: Touch down with empty touchTestResults list for the event id => no SetLastFocusNodeId
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, UpdateHandednessOnTouchDown002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);

    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    // Insert an empty result list
    eventManager->touchTestResults_[1] = TouchTestResult{};
    TouchEvent event;
    event.id = 1;
    event.type = TouchType::DOWN;
    eventManager->UpdateHandednessOnTouchDown(event);
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
}

// ================ EventManager::UpdateHandednessOnTouchUp ================

/**
 * @tc.name: UpdateHandednessOnTouchUp001
 * @tc.desc: Touch up sets operatingHand on the manager
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, UpdateHandednessOnTouchUp001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);

    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    TouchEvent event;
    event.id = 0;
    event.type = TouchType::UP;
    event.operatingHand = 2;
    eventManager->UpdateHandednessOnTouchUp(event);
    EXPECT_EQ(manager->GetOperatingHand(), 2);
}

/**
 * @tc.name: UpdateHandednessOnTouchUp002
 * @tc.desc: Touch up with operatingHand=1 sets left hand
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, UpdateHandednessOnTouchUp002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);

    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    TouchEvent event;
    event.id = 0;
    event.type = TouchType::UP;
    event.operatingHand = 1;
    eventManager->UpdateHandednessOnTouchUp(event);
    EXPECT_EQ(manager->GetOperatingHand(), 1);
}
class FakeTouchEventTarget : public TouchEventTarget {
public:
    explicit FakeTouchEventTarget(const WeakPtr<NG::FrameNode>& node)
    {
        node_ = node;
    }
    bool DispatchEvent(const TouchEvent& point) override
    {
        return true;
    }
    bool HandleEvent(const TouchEvent& point) override
    {
        return true;
    }
};

// ================ SetResponseNodeId ================

/**
 * @tc.name: SetResponseNodeId001
 * @tc.desc: nodeId < 0 => ignored, no state change
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    manager->SetResponseNodeId(INVALID_NODE_ID, OffsetF(0.0f, 0.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
    EXPECT_FALSE(manager->responseSequenceRecorded_);
}

/**
 * @tc.name: SetResponseNodeId002
 * @tc.desc: A winner already recorded in the sequence => later winners ignored
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto firstNode = CreateSimpleNode("test");
    manager->SetResponseNodeId(firstNode->GetId(), OffsetF(10.0f, 20.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), firstNode->GetId());
    auto secondNode = CreateSimpleNode("test2");
    manager->SetResponseNodeId(secondNode->GetId(), OffsetF(30.0f, 40.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), firstNode->GetId());
}

/**
 * @tc.name: SetResponseNodeId003
 * @tc.desc: First plain winner records node and touch snapshot
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto node = CreateSimpleNode("test");
    manager->SetResponseNodeId(node->GetId(), OffsetF(100.0f, 200.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), node->GetId());
    EXPECT_TRUE(manager->responseSequenceRecorded_);
    EXPECT_EQ(manager->touchAnchorNodeId_, node->GetId());
}

/**
 * @tc.name: SetResponseNodeId004
 * @tc.desc: ResetResponseSequence allows the next sequence to record again
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId004, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto firstNode = CreateSimpleNode("test");
    manager->SetResponseNodeId(firstNode->GetId(), OffsetF(0.0f, 0.0f));
    manager->ResetResponseSequence();
    auto secondNode = CreateSimpleNode("test2");
    manager->SetResponseNodeId(secondNode->GetId(), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), secondNode->GetId());
}

/**
 * @tc.name: SetResponseNodeId005
 * @tc.desc: Winner on MenuWrapper tag clears anchor state
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId005, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto node = CreateSimpleNode(MENU_WRAPPER_ETS_TAG);
    manager->SetResponseNodeId(node->GetId(), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
    EXPECT_EQ(manager->touchAnchorNodeId_, INVALID_NODE_ID);
    EXPECT_TRUE(manager->responseSequenceRecorded_);
}

/**
 * @tc.name: SetResponseNodeId006
 * @tc.desc: Winner on SheetWrapper / SheetMask tags clears anchor state
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId006, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto sheetWrapper = CreateSimpleNode("SheetWrapper");
    manager->SetResponseNodeId(sheetWrapper->GetId(), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
    manager->ResetResponseSequence();
    auto sheetMask = CreateSimpleNode("SheetMask");
    manager->SetResponseNodeId(sheetMask->GetId(), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
}

/**
 * @tc.name: SetResponseNodeId007
 * @tc.desc: Winner on a Bubble host node clears anchor state
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId007, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto node = FrameNode::CreateFrameNode("popup", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<BubblePattern>(1, "target"));
    ASSERT_NE(node, nullptr);
    manager->SetResponseNodeId(node->GetId(), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
}

/**
 * @tc.name: SetResponseNodeId008
 * @tc.desc: Menu item winner under a MenuWrapper captures the bound target anchor
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId008, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto [root, target] = CreateActiveAttachedNode(pipeline, "target", 100.0f, 50.0f, 200.0f, 300.0f);
    auto menuWrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG,
        AceType::MakeRefPtr<MenuWrapperPattern>(target->GetId()));
    auto menuItem = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    menuWrapper->AddChild(menuItem);
    manager->SetResponseNodeId(menuItem->GetId(), OffsetF(10.0f, 20.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), menuItem->GetId());
    EXPECT_EQ(manager->boundAnchorNodeId_, target->GetId());
    auto [nodeId, offset] = manager->QueryAnchorPosition(menuItem->GetId());
    EXPECT_EQ(nodeId, menuItem->GetId());
    EXPECT_FLOAT_EQ(offset.GetX(), 250.0f);
    EXPECT_FLOAT_EQ(offset.GetY(), 325.0f);
}

/**
 * @tc.name: SetResponseNodeId009
 * @tc.desc: Bubble content winner captures the popup target anchor
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId009, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto [root, target] = CreateActiveAttachedNode(pipeline, "target", 100.0f, 50.0f, 200.0f, 300.0f);
    auto bubbleHost = FrameNode::CreateFrameNode("popup", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<BubblePattern>(target->GetId(), "target"));
    auto bubbleContent = CreateSimpleNode("test");
    bubbleHost->AddChild(bubbleContent);
    auto subPipeline = CreateNodePipeline(MIN_SUBCONTAINER_ID + 1);
    bubbleHost->AttachContext(AceType::RawPtr(subPipeline), true);
    manager->SetResponseNodeId(bubbleContent->GetId(), OffsetF(10.0f, 20.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), bubbleContent->GetId());
    EXPECT_EQ(manager->boundAnchorNodeId_, target->GetId());
    EXPECT_EQ(manager->boundAnchorPos_, OffsetF(250.0f, 325.0f));
}

// ================ IsStructuralOverlayNode / ShouldCaptureOverlayBinding ================

/**
 * @tc.name: HandednessHelperDirect001
 * @tc.desc: IsStructuralOverlayNode returns false for null and normal nodes
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, HandednessHelperDirect001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    RefPtr<FrameNode> nullNode;
    EXPECT_FALSE(manager->IsStructuralOverlayNode(nullNode));
    EXPECT_FALSE(HasBubblePattern(nullNode));
    EXPECT_FALSE(IsMenuWrapperPattern(nullNode));
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(nullNode, RectF()));
    EXPECT_FALSE(manager->ResolveOverlayBoundAnchor(nullNode));
    EXPECT_FALSE(manager->GetFallbackAnchor(INVALID_NODE_ID));
    manager->CaptureOverlayBoundTargetId(nullNode);
    EXPECT_EQ(manager->overlayBoundTargetId_, INVALID_NODE_ID);
    EXPECT_FALSE(manager->IsStructuralOverlayNode(CreateSimpleNode("test")));
    EXPECT_TRUE(manager->IsStructuralOverlayNode(CreateSimpleNode(MENU_WRAPPER_ETS_TAG)));
    EXPECT_TRUE(manager->IsStructuralOverlayNode(CreateSimpleNode("SheetWrapper")));
}

/**
 * @tc.name: HandednessHelperDirect002
 * @tc.desc: ShouldCaptureOverlayBinding: null, subcontainer, menu tags, normal tag
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, HandednessHelperDirect002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    RefPtr<FrameNode> nullNode;
    EXPECT_FALSE(manager->ShouldCaptureOverlayBinding(nullNode));
    EXPECT_TRUE(manager->ShouldCaptureOverlayBinding(CreateSimpleNode(MENU_ITEM_ETS_TAG)));
    EXPECT_TRUE(manager->ShouldCaptureOverlayBinding(CreateSimpleNode(MENU_ETS_TAG)));
    EXPECT_TRUE(manager->ShouldCaptureOverlayBinding(CreateSimpleNode(MENU_ITEM_GROUP_ETS_TAG)));
    EXPECT_FALSE(manager->ShouldCaptureOverlayBinding(CreateSimpleNode("test")));
    auto subPipeline = CreateNodePipeline(MIN_SUBCONTAINER_ID + 1);
    ASSERT_NE(subPipeline, nullptr);
    auto subNode = CreateSimpleNode("test");
    subNode->AttachContext(AceType::RawPtr(subPipeline), false);
    EXPECT_TRUE(manager->ShouldCaptureOverlayBinding(subNode));
}

// ================ CaptureTouchPointSnapshot ================

/**
 * @tc.name: CaptureTouchPointSnapshot001
 * @tc.desc: Snapshot with viewScale <= 0 keeps raw display coordinates
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CaptureTouchPointSnapshot001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    float backupScale = pipeline->viewScale_;
    pipeline->viewScale_ = 0.0f;
    auto node = CreateSimpleNode("test");
    manager->SetLastFocusNodeId(node->GetId(), OffsetF(300.0f, 400.0f));
    pipeline->viewScale_ = backupScale;
    EXPECT_EQ(manager->touchAnchorNodeId_, node->GetId());
    EXPECT_FLOAT_EQ(manager->touchAnchorPos_.GetX(), 300.0f);
    EXPECT_FLOAT_EQ(manager->touchAnchorPos_.GetY(), 400.0f);
}

/**
 * @tc.name: CaptureTouchPointSnapshot002
 * @tc.desc: Subwindow touch pins the overlay bound target id at DOWN
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CaptureTouchPointSnapshot002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto target = CreateSimpleNode("target");
    auto menuWrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG,
        AceType::MakeRefPtr<MenuWrapperPattern>(target->GetId()));
    auto menuItem = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    menuWrapper->AddChild(menuItem);
    auto subPipeline = CreateNodePipeline(MIN_SUBCONTAINER_ID + 1);
    ASSERT_NE(subPipeline, nullptr);
    menuWrapper->AttachContext(AceType::RawPtr(subPipeline), true);
    manager->SetLastFocusNodeId(menuItem->GetId(), OffsetF(100.0f, 100.0f));
    EXPECT_EQ(manager->overlayBoundTargetId_, target->GetId());
}

/**
 * @tc.name: CaptureTouchPointSnapshot003
 * @tc.desc: Snapshot with expired pipeline leaves no anchor
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, CaptureTouchPointSnapshot003, TestSize.Level1)
{
    HandednessManager expiredManager { WeakPtr<PipelineContext>() };
    auto node = CreateSimpleNode("test");
    expiredManager.SetLastFocusNodeId(node->GetId(), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(expiredManager.touchAnchorNodeId_, INVALID_NODE_ID);
}

/**
 * @tc.name: QueryBreakpoint001
 * @tc.desc: Host window drives both breakpoints
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryBreakpoint001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetSmallWindowRect();
    host_->hostRect_ = Rect(0, 0, 900, 600);
    auto bp = manager->QueryWindowSizeBreakpoint();
    EXPECT_EQ(bp.widthBreakpoint, WidthBreakpoint::WIDTH_LG);
    EXPECT_EQ(bp.heightBreakpoint, HeightBreakpoint::HEIGHT_SM);
    EXPECT_TRUE(manager->IsBreakpointMet());
}

/**
 * @tc.name: QueryBreakpoint002
 * @tc.desc: Empty host rect falls back to the local window
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryBreakpoint002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto bp = manager->QueryWindowSizeBreakpoint();
    EXPECT_EQ(bp.widthBreakpoint, WidthBreakpoint::WIDTH_MD);
    EXPECT_EQ(bp.heightBreakpoint, HeightBreakpoint::HEIGHT_LG);
}

/**
 * @tc.name: QueryBreakpoint003
 * @tc.desc: Without a container the local window drives the breakpoint
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryBreakpoint003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    MockContainer::SetGetContainerCallback([](int32_t) -> RefPtr<Container> { return nullptr; });
    EXPECT_EQ(manager->QueryWindowSizeBreakpoint().widthBreakpoint, WidthBreakpoint::WIDTH_MD);
    MockPipelineContext::SetCurrentWindowRect(Rect(0, 0, 1600, 400));
    EXPECT_EQ(manager->QueryWindowSizeBreakpoint().widthBreakpoint, WidthBreakpoint::WIDTH_XL);
}

/**
 * @tc.name: QueryBreakpoint004
 * @tc.desc: Expired manager falls back to WIDTH_SM / HEIGHT_SM
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryBreakpoint004, TestSize.Level1)
{
    HandednessManager expiredManager { WeakPtr<PipelineContext>() };
    EXPECT_EQ(expiredManager.QueryWindowSizeBreakpoint().widthBreakpoint, WidthBreakpoint::UNDEFINED);
    EXPECT_FALSE(expiredManager.IsBreakpointMet());
}

/**
 * @tc.name: QueryBreakpoint005
 * @tc.desc: CalcWidthBreakpointFromRect covers all width ladders
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryBreakpoint005, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    EXPECT_EQ(CalcHandednessWidthBreakpoint(Rect(0, 0, 100, 100), 1.0), WidthBreakpoint::WIDTH_XS);
    EXPECT_EQ(CalcHandednessWidthBreakpoint(Rect(0, 0, 320, 100), 1.0), WidthBreakpoint::WIDTH_SM);
    EXPECT_EQ(CalcHandednessWidthBreakpoint(Rect(0, 0, 600, 100), 1.0), WidthBreakpoint::WIDTH_MD);
    EXPECT_EQ(CalcHandednessWidthBreakpoint(Rect(0, 0, 840, 100), 1.0), WidthBreakpoint::WIDTH_LG);
    EXPECT_EQ(CalcHandednessWidthBreakpoint(Rect(0, 0, 1440, 100), 1.0), WidthBreakpoint::WIDTH_XL);
}

/**
 * @tc.name: QueryBreakpoint006
 * @tc.desc: CalcWidthBreakpointFromRect returns XXL when XL threshold is configured
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryBreakpoint006, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    LayoutBreakpointsGuard guard;
    SystemProperties::widthLayoutBreakpoints_ = WidthLayoutBreakPoint(320.0, 600.0, 840.0, 1440.0, 2000.0);
    EXPECT_EQ(CalcHandednessWidthBreakpoint(Rect(0, 0, 2500, 100), 1.0), WidthBreakpoint::WIDTH_XXL);
    EXPECT_EQ(CalcHandednessWidthBreakpoint(Rect(0, 0, 1600, 100), 1.0), WidthBreakpoint::WIDTH_XL);
}

/**
 * @tc.name: QueryBreakpoint007
 * @tc.desc: CalcWidthBreakpointFromRect honors a density above 1.0
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryBreakpoint007, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->RegisterWindowDensityCallback([] { return 2.0; });
    host_->hostRect_ = Rect(0, 0, 1000, 100);
    EXPECT_EQ(manager->QueryWindowSizeBreakpoint().widthBreakpoint, WidthBreakpoint::WIDTH_SM);
    host_->hostRect_ = Rect(0, 0, 2000, 100);
    EXPECT_EQ(manager->QueryWindowSizeBreakpoint().widthBreakpoint, WidthBreakpoint::WIDTH_LG);
}

/**
 * @tc.name: QueryBreakpoint008
 * @tc.desc: CalcHeightBreakpointFromRect covers SM/MD/LG and zero-width guard
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryBreakpoint008, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    EXPECT_EQ(CalcHandednessHeightBreakpoint(Rect(0, 0, 0, 0)), HeightBreakpoint::HEIGHT_SM);
    EXPECT_EQ(CalcHandednessHeightBreakpoint(Rect(0, 0, 720, 500)), HeightBreakpoint::HEIGHT_SM);
    EXPECT_EQ(CalcHandednessHeightBreakpoint(Rect(0, 0, 720, 720)), HeightBreakpoint::HEIGHT_MD);
    EXPECT_EQ(CalcHandednessHeightBreakpoint(Rect(0, 0, 720, 1000)), HeightBreakpoint::HEIGHT_LG);
}

/**
 * @tc.name: QueryBreakpoint009
 * @tc.desc: IsBreakpointMet uses current CCM thresholds for the host
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, QueryBreakpoint009, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    LayoutBreakpointsGuard guard;
    host_->hostRect_ = Rect(0, 0, 500, 1000);
    EXPECT_FALSE(manager->IsBreakpointMet());
    SystemProperties::widthLayoutBreakpoints_ = WidthLayoutBreakPoint(300, 500, 900, 1400);
    EXPECT_TRUE(manager->IsBreakpointMet());
}

// ================ Screen reader gating ================

/**
 * @tc.name: ScreenReaderGating001
 * @tc.desc: QueryPopupSideByHoldingHand stays CENTER while screen reader is on
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, ScreenReaderGating001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    ScreenReaderGuard guard(true);
    EXPECT_EQ(manager->QueryPopupSideByHoldingHand(), PopupSide::CENTER);
}

/**
 * @tc.name: ScreenReaderGating002
 * @tc.desc: QueryAnchorPosition returns invalid while screen reader is on
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, ScreenReaderGating002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto node = CreateSimpleNode("UIExtensionComponent");
    manager->SetLastFocusNodeId(node->GetId(), OffsetF(64, 128));
    ASSERT_EQ(manager->QueryAnchorPosition().first, node->GetId());
    ScreenReaderGuard guard(true);
    auto [nodeId, offset] = manager->QueryAnchorPosition();
    EXPECT_EQ(nodeId, INVALID_NODE_ID);
}

HWTEST_F(HandednessManagerTestNg, LayoutEligibility001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    manager->SetLaunchAnchorFromHost(OffsetF(400, 360));
    auto host = manager->QueryLayoutAnchor(INVALID_NODE_ID);
    ASSERT_EQ(host.first, HandednessManager::HOST_ANCHOR_ID);
    EXPECT_EQ(host.second, OffsetF(400, 360));
    {
        ScreenReaderGuard guard(true);
        EXPECT_FALSE(manager->IsHandednessEnabled());
        EXPECT_FALSE(manager->QueryAnchorPositionFromHost());
        EXPECT_EQ(manager->QueryLayoutAnchor(host.first).first, INVALID_NODE_ID);
    }
    host_->hostRect_ = Rect(0, 0, 720, 400);
    EXPECT_FALSE(manager->IsHandednessEnabled());
    EXPECT_EQ(manager->QueryLayoutAnchor(INVALID_NODE_ID).first, INVALID_NODE_ID);
    host_->hostRect_ = Rect(0, 0, 720, 576);
    EXPECT_TRUE(manager->IsHandednessEnabled());
    auto pipeline = MockPipelineContext::GetCurrent();
    pipeline->SetIsCurrentInForceSplitMode(true);
    EXPECT_FALSE(manager->IsHandednessEnabled());
    EXPECT_FALSE(manager->QueryAnchorPositionFromHost());
    EXPECT_EQ(manager->QueryPopupSideByHoldingHand(), PopupSide::CENTER);
    pipeline->SetIsCurrentInForceSplitMode(false);
    EXPECT_EQ(manager->QueryLayoutAnchor(host.first), host);
}

HWTEST_F(HandednessManagerTestNg, LayoutEligibility002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    auto& info = AceApplicationInfo::GetInstance();
    const bool previous = info.IsAccessibilityEnabled();
    ScreenReaderGuard guard(false);
    info.SetAccessibilityEnabled(true);
    manager->SetLaunchAnchorFromHost(OffsetF(12, 34));
    EXPECT_TRUE(manager->IsHandednessEnabled());
    EXPECT_EQ(manager->QueryLayoutAnchor(INVALID_NODE_ID).second, OffsetF(12, 34));
    info.SetAccessibilityEnabled(previous);
}

HWTEST_F(HandednessManagerTestNg, CustomBreakpointBoundaries001, TestSize.Level1)
{
    LayoutBreakpointsGuard guard;
    auto manager = GetHandednessManager();
    SystemProperties::heightLayoutBreakpoints_ = HeightLayoutBreakPoint(0.5, 1.5);
    host_->hostRect_ = Rect(0, 0, 600, 299);
    EXPECT_FALSE(manager->IsBreakpointMet());
    host_->hostRect_ = Rect(0, 0, 600, 300);
    EXPECT_TRUE(manager->IsBreakpointMet());
    for (size_t i = 0; i < 5; ++i) {
        const std::vector<double> widths { 300.0, 500.0, 800.0, 1400.0, 2000.0 };
        SystemProperties::widthLayoutBreakpoints_ = WidthLayoutBreakPoint(
            std::vector<double>(widths.begin(), widths.begin() + i));
        EXPECT_EQ(CalcHandednessWidthBreakpoint(Rect(0, 0, 2100, 1000), 1.0), static_cast<WidthBreakpoint>(i));
    }
}

HWTEST_F(HandednessManagerTestNg, LayoutAnchorRefresh001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    manager->SetLaunchAnchorFromHost(OffsetF(450, 270));
    auto host = manager->QueryLayoutAnchor(INVALID_NODE_ID);
    auto first = CreateSimpleNode("Web");
    auto second = CreateSimpleNode("Web");
    manager->SetWebHandednessAnchorQueryFunc(
        [](const RefPtr<Pattern>&, int32_t id) -> std::optional<std::pair<int32_t, OffsetF>> {
            return std::make_pair(id, OffsetF(123, 321));
        });
    manager->SetLastFocusNodeId(first->GetId(), OffsetF(100, 200));
    auto local = manager->QueryLayoutAnchor(INVALID_NODE_ID);
    ASSERT_EQ(local.first, first->GetId());
    manager->SetLastFocusNodeId(second->GetId(), OffsetF(650, 200));
    MockPipelineContext::SetCurrentWindowRect(Rect(50, 70, 900, 800));
    EXPECT_EQ(manager->QueryLayoutAnchor(local.first), local);
    EXPECT_EQ(manager->QueryLayoutAnchor(host.first).second, OffsetF(400, 200));
    ElementRegister::GetInstance()->RemoveItem(first->GetId());
    EXPECT_EQ(manager->QueryLayoutAnchor(local.first).first, INVALID_NODE_ID);
}

// ================ Web anchor query ================

/**
 * @tc.name: WebAnchorQuery001
 * @tc.desc: Registered web query function result wins for a web node
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, WebAnchorQuery001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto webNode = CreateSimpleNode("Web");
    manager->SetWebHandednessAnchorQueryFunc(
        [](const RefPtr<Pattern>&, int32_t nodeId) -> std::optional<std::pair<int32_t, OffsetF>> {
            return std::make_pair(nodeId, OffsetF(123.0f, 456.0f));
        });
    auto [resultNodeId, resultOffset] = manager->QueryAnchorPosition(webNode->GetId());
    EXPECT_EQ(resultNodeId, webNode->GetId());
    EXPECT_FLOAT_EQ(resultOffset.GetX(), 123.0f);
    EXPECT_FLOAT_EQ(resultOffset.GetY(), 456.0f);
}

/**
 * @tc.name: WebAnchorQuery002
 * @tc.desc: Web query returning nullopt falls through to the live path
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, WebAnchorQuery002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto webNode = CreateSimpleNode("Web");
    manager->SetWebHandednessAnchorQueryFunc(
        [](const RefPtr<Pattern>&, int32_t) -> std::optional<std::pair<int32_t, OffsetF>> {
            return std::nullopt;
        });
    auto [resultNodeId, resultOffset] = manager->QueryAnchorPosition(webNode->GetId());
    EXPECT_EQ(resultNodeId, webNode->GetId());
}

HWTEST_F(HandednessManagerTestNg, WebAnchorFallback001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    auto node = CreateSimpleNode("Web");
    manager->SetWebHandednessAnchorQueryFunc(
        [](const RefPtr<Pattern>&, int32_t) -> std::optional<std::pair<int32_t, OffsetF>> {
            return std::make_pair(-1, OffsetF());
        });
    manager->SetLastFocusNodeId(node->GetId(), OffsetF(43, 65));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(43, 65));
    manager->SetResponseNodeId(999999, OffsetF(21, 35));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(21, 35));
    HandednessManager expired { WeakPtr<PipelineContext>() };
    expired.SetResponseNodeId(node->GetId(), OffsetF(50, 60));
    EXPECT_FALSE(expired.QueryAnchorPositionFromHost());
    EXPECT_EQ(expired.touchAnchorNodeId_, INVALID_NODE_ID);
}

HWTEST_F(HandednessManagerTestNg, MissingAnchorGeometry001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    auto branch = IfElseNode::GetOrCreateIfElseNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(branch, nullptr);
    auto node = CreateSimpleNode("button");
    auto render = AceType::DynamicCast<MockRenderContext>(node->GetRenderContext());
    ASSERT_NE(render, nullptr);
    auto geometry = node->GetGeometryNode();
    render->SetPaintRectWithTransform(RectF(0, 0, 50, 0));
    node->SetGeometryNode(nullptr);
    EXPECT_EQ(manager->QueryAnchorPosition(node->GetId()).first, INVALID_NODE_ID);
    node->SetGeometryNode(geometry);
    EXPECT_EQ(manager->QueryAnchorPosition(branch->GetId()).first, INVALID_NODE_ID);
    auto [root, target] = CreateActiveAttachedNode(MockPipelineContext::GetCurrent(), "empty", 0, 0, 0, 0);
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(target, RectF(0, 0, 50, 50)));
}

// ================ UIExtensionComponent touch snapshot ================

/**
 * @tc.name: UecTouchSnapshot001
 * @tc.desc: Touching a UIExtensionComponent node returns the DOWN snapshot directly
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, UecTouchSnapshot001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto uecNode = CreateSimpleNode("UIExtensionComponent");
    manager->SetLastFocusNodeId(uecNode->GetId(), OffsetF(88.0f, 99.0f));
    auto [nodeId, offset] = manager->QueryAnchorPosition(uecNode->GetId());
    EXPECT_EQ(nodeId, uecNode->GetId());
    EXPECT_FLOAT_EQ(offset.GetX(), 88.0f);
    EXPECT_FLOAT_EQ(offset.GetY(), 99.0f);
}

// ================ Launch anchor from host ================

/**
 * @tc.name: LaunchAnchorFromHost001
 * @tc.desc: Host anchor is converted into the manager window space
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, LaunchAnchorFromHost001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    MockPipelineContext::SetCurrentWindowRect(Rect(60, 40, 720, 1280));
    manager->SetLaunchAnchorFromHost(OffsetF(460.0f, 840.0f));
    auto anchor = manager->QueryAnchorPositionFromHost();
    ASSERT_TRUE(anchor.has_value());
    EXPECT_FLOAT_EQ(anchor->GetX(), 400.0f);
    EXPECT_FLOAT_EQ(anchor->GetY(), 800.0f);
}

/**
 * @tc.name: LaunchAnchorFromHost002
 * @tc.desc: Without a host anchor the query returns nullopt
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, LaunchAnchorFromHost002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    EXPECT_FALSE(manager->QueryAnchorPositionFromHost().has_value());
}

/**
 * @tc.name: LaunchAnchorFromHost003
 * @tc.desc: Expired context cannot qualify a host anchor
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, LaunchAnchorFromHost003, TestSize.Level1)
{
    HandednessManager expiredManager { WeakPtr<PipelineContext>() };
    expiredManager.SetLaunchAnchorFromHost(OffsetF(460.0f, 840.0f));
    auto anchor = expiredManager.QueryAnchorPositionFromHost();
    EXPECT_FALSE(anchor.has_value());
}

// ================ Overlay anchor query paths ================

/**
 * @tc.name: OverlayAnchor001
 * @tc.desc: Captured anchor follows the live bound target while it stays trustworthy
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, OverlayAnchor001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto [root, target] = CreateActiveAttachedNode(pipeline, "target", 100.0f, 50.0f, 200.0f, 300.0f);
    auto menuWrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG,
        AceType::MakeRefPtr<MenuWrapperPattern>(target->GetId()));
    auto menuItem = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    menuWrapper->AddChild(menuItem);
    manager->SetResponseNodeId(menuItem->GetId(), OffsetF(10.0f, 20.0f));
    auto [nodeId, offset] = manager->QueryAnchorPosition(menuItem->GetId());
    EXPECT_EQ(nodeId, menuItem->GetId());
    EXPECT_FLOAT_EQ(offset.GetX(), 250.0f);
    EXPECT_FLOAT_EQ(offset.GetY(), 325.0f);
}

/**
 * @tc.name: OverlayAnchor002
 * @tc.desc: Lazy binding resolution for overlay content without a captured anchor
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, OverlayAnchor002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto [root, target] = CreateActiveAttachedNode(pipeline, "target", 100.0f, 50.0f, 200.0f, 300.0f);
    auto menuWrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG,
        AceType::MakeRefPtr<MenuWrapperPattern>(target->GetId()));
    auto menuItem = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    menuWrapper->AddChild(menuItem);
    auto [nodeId, offset] = manager->QueryAnchorPosition(menuItem->GetId());
    EXPECT_EQ(nodeId, menuItem->GetId());
    EXPECT_FLOAT_EQ(offset.GetX(), 250.0f);
    EXPECT_FLOAT_EQ(offset.GetY(), 325.0f);
}

/**
 * @tc.name: OverlayAnchor003
 * @tc.desc: Destroyed bound target degrades to the captured snapshot position
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, OverlayAnchor003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto [root, target] = CreateActiveAttachedNode(pipeline, "target", 100.0f, 50.0f, 200.0f, 300.0f);
    auto menuWrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG,
        AceType::MakeRefPtr<MenuWrapperPattern>(target->GetId()));
    auto menuItem = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    menuWrapper->AddChild(menuItem);
    manager->SetResponseNodeId(menuItem->GetId(), OffsetF(10.0f, 20.0f));
    int32_t boundNodeId = target->GetId();
    ElementRegister::GetInstance()->RemoveItem(boundNodeId);
    auto [nodeId, offset] = manager->QueryAnchorPosition(menuItem->GetId());
    EXPECT_EQ(nodeId, menuItem->GetId());
    EXPECT_FLOAT_EQ(offset.GetX(), 250.0f);
    EXPECT_FLOAT_EQ(offset.GetY(), 325.0f);
}

/**
 * @tc.name: OverlayAnchor004
 * @tc.desc: Pinned overlay target id resolves lazily at query time
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, OverlayAnchor004, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto [root, target] = CreateActiveAttachedNode(pipeline, "target", 100.0f, 50.0f, 200.0f, 300.0f);
    auto menuWrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG,
        AceType::MakeRefPtr<MenuWrapperPattern>(target->GetId()));
    auto menuItem = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    menuWrapper->AddChild(menuItem);
    auto subPipeline = CreateNodePipeline(MIN_SUBCONTAINER_ID + 1);
    ASSERT_NE(subPipeline, nullptr);
    menuWrapper->AttachContext(AceType::RawPtr(subPipeline), true);
    manager->SetLastFocusNodeId(menuItem->GetId(), OffsetF(10.0f, 20.0f));
    ASSERT_EQ(manager->overlayBoundTargetId_, target->GetId());
    ElementRegister::GetInstance()->RemoveItem(menuItem->GetId());
    auto [nodeId, offset] = manager->QueryAnchorPosition();
    EXPECT_EQ(nodeId, menuItem->GetId());
    EXPECT_EQ(offset, OffsetF(250, 325));
}

/**
 * @tc.name: OverlayAnchor005
 * @tc.desc: Plain node without overlay binding uses the touch snapshot only when untrusted
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, OverlayAnchor005, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto node = CreateSimpleNode("test");
    manager->SetLastFocusNodeId(node->GetId(), OffsetF(30.0f, 40.0f));
    auto [nodeId, offset] = manager->QueryAnchorPosition();
    EXPECT_EQ(nodeId, node->GetId());
    EXPECT_EQ(offset, OffsetF(30, 40));
}

HWTEST_F(HandednessManagerTestNg, OverlayAnchor006, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    auto [root, target] = CreateActiveAttachedNode(MockPipelineContext::GetCurrent(), "target", 100, 50, 200, 300);
    auto wrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG, AceType::MakeRefPtr<MenuWrapperPattern>(target->GetId()));
    auto item = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    root->AddChild(wrapper);
    wrapper->AddChild(item);
    manager->SetResponseNodeId(item->GetId(), OffsetF(700, 30));
    ASSERT_EQ(manager->boundAnchorNodeId_, target->GetId());
    auto render = AceType::DynamicCast<MockRenderContext>(target->GetRenderContext());
    ASSERT_NE(render, nullptr);
    render->SetPaintRectWithTransform(RectF(300, 400, 100, 50));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(350, 425));
    target->SetActive(false);
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(250, 325));
    ElementRegister::GetInstance()->RemoveItem(item->GetId());
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(250, 325));
}

HWTEST_F(HandednessManagerTestNg, OverlayAnchor007, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    auto target = CreateSimpleNode("inactive");
    auto wrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG, AceType::MakeRefPtr<MenuWrapperPattern>(target->GetId()));
    auto item = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    wrapper->AddChild(item);
    manager->SetResponseNodeId(item->GetId(), OffsetF(35, 48));
    EXPECT_EQ(manager->boundAnchorNodeId_, INVALID_NODE_ID);
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(35, 48));
    ElementRegister::GetInstance()->RemoveItem(target->GetId());
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(35, 48));
    ElementRegister::GetInstance()->RemoveItem(item->GetId());
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(35, 48));
}

HWTEST_F(HandednessManagerTestNg, OverlayAnchor008, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    auto item = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    manager->SetResponseNodeId(item->GetId(), OffsetF(20, 25));
    EXPECT_EQ(manager->overlayBoundTargetId_, INVALID_NODE_ID);
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(20, 25));
    manager->ResetResponseSequence();
    auto host = CreateSimpleNode("popup", AceType::MakeRefPtr<BubblePattern>(999999, "target"));
    auto content = CreateSimpleNode("Text");
    host->AddChild(content);
    manager->SetResponseNodeId(content->GetId(), OffsetF(81, 42));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(81, 42));
}

/**
 * @tc.name: SetResponseNodeId010
 * @tc.desc: A dialog-mask winner clears the anchor instead of recording the click position;
 *           a plain dialog node (non-mask) still records normally
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetResponseNodeId010, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto previous = CreateSimpleNode("previous");
    manager->SetLastFocusNodeId(previous->GetId(), OffsetF(50, 60));
    EXPECT_EQ(manager->GetLastFocusNodeId(), previous->GetId());

    DialogProperties maskProps;
    maskProps.isMask = true;
    auto maskDialog = CreateSimpleNode(V2::DIALOG_ETS_TAG, AceType::MakeRefPtr<DialogPattern>(nullptr, nullptr));
    ASSERT_NE(maskDialog, nullptr);
    maskDialog->GetPattern<DialogPattern>()->SetDialogProperties(maskProps);
    EXPECT_TRUE(IsDialogMaskNode(maskDialog));
    manager->SetResponseNodeId(maskDialog->GetId(), OffsetF(400, 500));
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
    EXPECT_EQ(manager->touchAnchorNodeId_, INVALID_NODE_ID);
    EXPECT_TRUE(manager->responseSequenceRecorded_);
    EXPECT_FALSE(IsDialogMaskNode(CreateSimpleNode(V2::DIALOG_ETS_TAG, AceType::MakeRefPtr<DialogPattern>(nullptr, nullptr))));
    RefPtr<FrameNode> nullNode;
    EXPECT_FALSE(IsDialogMaskNode(nullNode));

    auto dialogNode = CreateSimpleNode(V2::DIALOG_ETS_TAG, AceType::MakeRefPtr<DialogPattern>(nullptr, nullptr));
    manager->ResetResponseSequence();
    manager->SetResponseNodeId(dialogNode->GetId(), OffsetF(30, 40));
    EXPECT_EQ(manager->GetLastFocusNodeId(), dialogNode->GetId());
    ElementRegister::GetInstance()->RemoveItem(dialogNode->GetId());
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(30, 40));
}

// ================ Anchor trustworthiness ================

/**
 * @tc.name: AnchorTrust001
 * @tc.desc: Removing node degrades to the touch snapshot
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, AnchorTrust001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto node = CreateSimpleNode("test");
    manager->SetLastFocusNodeId(node->GetId(), OffsetF(30.0f, 40.0f));
    node->MarkRemoving();
    auto [nodeId, offset] = manager->QueryAnchorPosition();
    EXPECT_EQ(nodeId, node->GetId());
    EXPECT_FLOAT_EQ(offset.GetX(), 30.0f);
    EXPECT_FLOAT_EQ(offset.GetY(), 40.0f);
}

/**
 * @tc.name: AnchorTrust002
 * @tc.desc: Inactive node degrades to the touch snapshot
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, AnchorTrust002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto node = CreateSimpleNode("test");
    manager->SetLastFocusNodeId(node->GetId(), OffsetF(30.0f, 40.0f));
    auto [nodeId, offset] = manager->QueryAnchorPosition();
    EXPECT_EQ(nodeId, node->GetId());
    EXPECT_FLOAT_EQ(offset.GetX(), 30.0f);
    EXPECT_FLOAT_EQ(offset.GetY(), 40.0f);
}

HWTEST_F(HandednessManagerTestNg, AnchorTrust003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    auto [root, node] = CreateActiveAttachedNode(MockPipelineContext::GetCurrent(), "button", 100, 50, 200, 300);
    auto render = AceType::DynamicCast<MockRenderContext>(node->GetRenderContext());
    ASSERT_NE(render, nullptr);
    manager->SetLastFocusNodeId(node->GetId(), OffsetF(75, 90));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(250, 325));
    render->SetPaintRectWithTransform(RectF(990, 300, 100, 50));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(75, 90));
    render->SetPaintRectWithTransform(RectF(950, 300, 100, 50));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(1000, 325));
    render->SetPaintRectWithTransform(RectF(1200, 300, 100, 50));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(75, 90));
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(node, RectF(0, 0, 0, 20)));
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(node, RectF(0, 0, 20, 0)));
}

HWTEST_F(HandednessManagerTestNg, AnchorTrust004, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    auto node = CreateSimpleNode("button");
    node->SetActive(true);
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(node, RectF(0, 0, 100, 50)));
    auto leaf = CreateSimpleNode("leaf");
    auto parent = CreateSimpleNode("detached");
    parent->AddChild(leaf);
    parent->AttachToMainTree(true);
    parent->SetActive(true);
    leaf->SetActive(true);
    for (auto& child : { parent, leaf }) {
        auto render = AceType::DynamicCast<MockRenderContext>(child->GetRenderContext());
        ASSERT_NE(render, nullptr);
        render->SetPaintRectWithTransform(RectF(0, 0, 100, 50));
    }
    manager->SetLastFocusNodeId(leaf->GetId(), OffsetF(4, 9));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(4, 9));
    parent->SetWindowBoundary(true);
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(50, 25));
}

// ================ EventManager::UpdateHandednessOnGestureAccepted ================

/**
 * @tc.name: UpdateHandednessOnGestureAccepted001
 * @tc.desc: Null frame node is ignored safely
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, UpdateHandednessOnGestureAccepted001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    RefPtr<NG::FrameNode> nullNode;
    eventManager->UpdateHandednessOnGestureAccepted(nullNode, NG::OffsetF(0.0f, 0.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
}

/**
 * @tc.name: UpdateHandednessOnGestureAccepted002
 * @tc.desc: Valid frame node records the response node
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, UpdateHandednessOnGestureAccepted002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = CreateSimpleNode("test");
    eventManager->UpdateHandednessOnGestureAccepted(node, NG::OffsetF(10.0f, 20.0f));
    EXPECT_EQ(manager->GetLastFocusNodeId(), node->GetId());
}

// ================ EventManager::UpdateHandednessOnTouchDown with hit target ================

/**
 * @tc.name: UpdateHandednessOnTouchDown003
 * @tc.desc: Touch down with a real hit target records the focus node and snapshot
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, UpdateHandednessOnTouchDown003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    auto eventManager = AceType::MakeRefPtr<EventManager>();
    ASSERT_NE(eventManager, nullptr);
    auto node = CreateSimpleNode("test");
    eventManager->touchTestResults_[2] = TouchTestResult{ AceType::MakeRefPtr<FakeTouchEventTarget>(node) };
    TouchEvent event;
    event.id = 2;
    event.type = TouchType::DOWN;
    event.screenX = 100.0f;
    event.screenY = 200.0f;
    eventManager->UpdateHandednessOnTouchDown(event);
    EXPECT_EQ(manager->GetLastFocusNodeId(), node->GetId());
    EXPECT_EQ(manager->touchAnchorNodeId_, node->GetId());
    EXPECT_EQ(manager->touchAnchorPos_, OffsetF(100, 200));
    ElementRegister::GetInstance()->RemoveItem(node->GetId());
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(100, 200));
}

// ================ SetDismissalAnchor (sheet will-dismiss) ================

/**
 * @tc.name: SetDismissalAnchor001
 * @tc.desc: Null anchor node leaves the anchor state untouched
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetDismissalAnchor001, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    RefPtr<FrameNode> nullNode;
    manager->SetDismissalAnchor(nullNode);
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
    EXPECT_EQ(manager->touchAnchorNodeId_, INVALID_NODE_ID);
    EXPECT_FALSE(manager->responseSequenceRecorded_);
}

/**
 * @tc.name: SetDismissalAnchor002
 * @tc.desc: Untrustworthy anchor node is skipped, stale anchor preserved
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetDismissalAnchor002, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto previous = CreateSimpleNode("previous");
    manager->SetLastFocusNodeId(previous->GetId(), OffsetF(12, 34));
    auto inactive = CreateSimpleNode("inactive");
    manager->SetDismissalAnchor(inactive);
    EXPECT_EQ(manager->GetLastFocusNodeId(), previous->GetId());
    EXPECT_EQ(manager->touchAnchorNodeId_, previous->GetId());
    EXPECT_FALSE(manager->responseSequenceRecorded_);
}

/**
 * @tc.name: SetDismissalAnchor003
 * @tc.desc: Sheet dismissal anchors the dialog to the sheet itself across re-queries
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, SetDismissalAnchor003, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    SetLargeWindowRect();
    auto [root, sheet] = CreateActiveAttachedNode(pipeline, "Sheet", 200.0f, 400.0f, 260.0f, 300.0f);
    manager->SetLastFocusNodeId(999999, OffsetF(1, 2));
    manager->SetDismissalAnchor(sheet);
    EXPECT_EQ(manager->GetLastFocusNodeId(), sheet->GetId());
    EXPECT_EQ(manager->touchAnchorNodeId_, sheet->GetId());
    EXPECT_EQ(manager->touchAnchorPos_, OffsetF(360.0f, 500.0f));
    EXPECT_TRUE(manager->responseSequenceRecorded_);
    auto stray = CreateSimpleNode("stray");
    manager->SetResponseNodeId(stray->GetId(), OffsetF(9, 9));
    EXPECT_EQ(manager->GetLastFocusNodeId(), sheet->GetId());
    auto [nodeId, offset] = manager->QueryAnchorPosition();
    EXPECT_EQ(nodeId, sheet->GetId());
    EXPECT_EQ(offset, OffsetF(360.0f, 500.0f));
    ElementRegister::GetInstance()->RemoveItem(sheet->GetId());
    auto [fallbackId, fallback] = manager->QueryAnchorPosition();
    EXPECT_EQ(fallbackId, sheet->GetId());
    EXPECT_EQ(fallback, OffsetF(360.0f, 500.0f));
    manager->ResetResponseSequence();
    manager->SetResponseNodeId(stray->GetId(), OffsetF(9, 9));
    EXPECT_EQ(manager->GetLastFocusNodeId(), stray->GetId());
}

// ================ SetWebHandednessAnchorQueryFunc registration ================

/**
 * @tc.name: WebAnchorQuery003
 * @tc.desc: Passing nullptr clears the registration
 * @tc.type: FUNC
 */
HWTEST_F(HandednessManagerTestNg, WebAnchorQuery003, TestSize.Level1)
{
    auto manager = GetHandednessManager();
    ASSERT_NE(manager, nullptr);
    ResetManagerState(manager);
    manager->SetWebHandednessAnchorQueryFunc(
        [](const RefPtr<Pattern>&, int32_t) -> std::optional<std::pair<int32_t, OffsetF>> {
            return std::nullopt;
        });
    EXPECT_NE(manager->webHandednessAnchorQueryFunc_, nullptr);
    manager->SetWebHandednessAnchorQueryFunc(nullptr);
    EXPECT_EQ(manager->webHandednessAnchorQueryFunc_, nullptr);
}

// ================ Sheet handedness layout cache ================

HWTEST_F(HandednessManagerTestNg, SheetLayoutCache001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    auto manager = GetHandednessManager();
    auto first = CreateSimpleNode("Web");
    auto next = CreateSimpleNode("Button");
    manager->SetWebHandednessAnchorQueryFunc(
        [](const RefPtr<Pattern>&, int32_t id) -> std::optional<std::pair<int32_t, OffsetF>> {
            return std::make_pair(id, OffsetF(80, 100));
        });
    manager->SetLastFocusNodeId(first->GetId(), OffsetF(80, 100));
    auto pattern = AceType::MakeRefPtr<SheetPresentationPattern>(first->GetId(), "Web", nullptr);
    auto sheet = CreateSimpleNode("Sheet", pattern);
    sheet->AttachContext(AceType::RawPtr(pipeline), false);
    auto layout = [&sheet](float width) {
        SheetPresentationLayoutAlgorithm algo;
        algo.sheetStyle_.adaptToHandedness = HandednessFollowMode::FOLLOW_ANCHOR;
        algo.sheetMaxWidth_ = width;
        algo.sheetWidth_ = 360.0f;
        return algo.ComputeHandednessOffsetX(AceType::RawPtr(sheet), (width - 360.0f) / 2.0f);
    };
    pipeline->SetIsCurrentInForceSplitMode(true);
    EXPECT_FLOAT_EQ(layout(720), 180);
    EXPECT_FALSE(pattern->handednessReported_);
    pipeline->SetIsCurrentInForceSplitMode(false);
    EXPECT_LT(layout(720), 180);
    EXPECT_TRUE(pattern->handednessReported_);
    manager->SetLastFocusNodeId(next->GetId(), OffsetF(680, 100));
    {
        ScreenReaderGuard guard(true);
        EXPECT_FLOAT_EQ(layout(720), 180);
    }
    MockPipelineContext::SetCurrentWindowRect(Rect(0, 0, 720, 400));
    EXPECT_FLOAT_EQ(layout(720), 180);
    MockPipelineContext::SetCurrentWindowRect(Rect(0, 0, 900, 400));
    EXPECT_LT(layout(900), 270);
    EXPECT_EQ(pattern->GetHandednessAnchorNodeId(), first->GetId());
    EXPECT_FALSE(pattern->MarkHandednessReported());
    auto secondSheet = AceType::MakeRefPtr<SheetPresentationPattern>(first->GetId(), "Web", nullptr);
    EXPECT_TRUE(secondSheet->MarkHandednessReported());
}

HWTEST_F(HandednessManagerTestNg, GestureWinnerSnapshot001, TestSize.Level1)
{
    class TrackingClickRecognizer : public ClickRecognizer {
    public:
        std::map<int32_t, TouchEvent> GetTouchPoints() override
        {
            ADD_FAILURE() << "Gesture acceptance must not copy the touch map";
            return {};
        }
    };
    auto manager = GetHandednessManager();
    auto down = CreateSimpleNode("Child");
    auto winner = CreateSimpleNode("Button");
    manager->SetLastFocusNodeId(down->GetId(), OffsetF(10, 20));
    auto click = AceType::MakeRefPtr<TrackingClickRecognizer>();
    click->AttachFrameNode(WeakPtr(winner));
    click->touchPoints_[1].screenX = 260;
    click->touchPoints_[1].screenY = 320;
    click->SetOnClick([&](const ClickInfo&) { EXPECT_EQ(manager->GetLastFocusNodeId(), down->GetId()); });
    click->AboutToAccept();
    EXPECT_EQ(manager->GetLastFocusNodeId(), winner->GetId());
    EXPECT_EQ(manager->touchAnchorPos_, OffsetF(260, 320));
}

HWTEST_F(HandednessManagerTestNg, LogSuppression001, TestSize.Level1)
{
    LogLevelGuard levelGuard(LogLevel::FATAL);
    ScreenReaderGuard readerGuard(false);
    auto pipeline = MockPipelineContext::GetCurrent();
    auto manager = GetHandednessManager();
    ResetManagerState(manager);
    SetLargeWindowRect();

    EXPECT_EQ(manager->QueryAnchorPosition().first, INVALID_NODE_ID);
    EXPECT_EQ(manager->QueryAnchorPosition(999999).first, INVALID_NODE_ID);
    auto branch = IfElseNode::GetOrCreateIfElseNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(branch, nullptr);
    EXPECT_EQ(manager->QueryAnchorPosition(branch->GetId()).first, INVALID_NODE_ID);
    EXPECT_EQ(manager->QueryHoldHandPostureFromMsdp(), 0);
    EXPECT_EQ(manager->QueryPopupSideByHoldingHand(), PopupSide::CENTER);

    auto removing = CreateSimpleNode("removing");
    removing->MarkRemoving();
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(removing, RectF(0, 0, 100, 50)));
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(CreateSimpleNode("idle"), RectF(0, 0, 100, 50)));
    auto offTree = CreateSimpleNode("offTree");
    offTree->SetActive(true);
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(offTree, RectF(0, 0, 100, 50)));
    manager->SetDismissalAnchor(offTree);
    EXPECT_EQ(manager->GetLastFocusNodeId(), INVALID_NODE_ID);
    auto [root, attached] = CreateActiveAttachedNode(pipeline, "attached", 100, 50, 200, 300);
    auto render = AceType::DynamicCast<MockRenderContext>(attached->GetRenderContext());
    ASSERT_NE(render, nullptr);
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(attached, RectF(0, 0, 0, 50)));
    render->SetPaintRectWithTransform(RectF(990, 300, 100, 50));
    EXPECT_FALSE(manager->IsAnchorNodeTrustworthy(attached, RectF(0, 0, 100, 50)));
    render->SetPaintRectWithTransform(RectF(200, 300, 100, 50));

    auto ghostWrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG, AceType::MakeRefPtr<MenuWrapperPattern>(999999));
    auto ghostItem = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    ghostWrapper->AddChild(ghostItem);
    manager->SetLastFocusNodeId(ghostItem->GetId(), OffsetF(30, 40));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(30, 40));

    auto [hostRoot, target] = CreateActiveAttachedNode(pipeline, "target", 100, 50, 200, 300);
    auto menuWrapper = CreateSimpleNode(MENU_WRAPPER_ETS_TAG, AceType::MakeRefPtr<MenuWrapperPattern>(target->GetId()));
    auto menuItem = CreateSimpleNode(MENU_ITEM_ETS_TAG);
    menuWrapper->AddChild(menuItem);
    auto subPipeline = CreateNodePipeline(MIN_SUBCONTAINER_ID + 1);
    menuWrapper->AttachContext(AceType::RawPtr(subPipeline), true);
    manager->SetResponseNodeId(menuItem->GetId(), OffsetF(10, 20));
    ASSERT_EQ(manager->boundAnchorNodeId_, target->GetId());
    ElementRegister::GetInstance()->RemoveItem(menuItem->GetId());
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(250, 325));

    auto dying = CreateSimpleNode("dying");
    dying->SetActive(true);
    manager->SetLastFocusNodeId(dying->GetId(), OffsetF(5, 6));
    dying->MarkRemoving();
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(5, 6));

    ResetManagerState(manager);
    auto parent = CreateSimpleNode("detached");
    auto leaf = CreateSimpleNode("leaf");
    parent->AddChild(leaf);
    parent->AttachContext(AceType::RawPtr(pipeline), false);
    parent->AttachToMainTree(true);
    parent->SetActive(true);
    leaf->SetActive(true);
    auto parentRender = AceType::DynamicCast<MockRenderContext>(parent->GetRenderContext());
    auto leafRender = AceType::DynamicCast<MockRenderContext>(leaf->GetRenderContext());
    ASSERT_NE(parentRender, nullptr);
    ASSERT_NE(leafRender, nullptr);
    parentRender->SetPaintRectWithTransform(RectF(0, 0, 1000, 1000));
    leafRender->SetPaintRectWithTransform(RectF(0, 0, 100, 50));
    manager->SetLastFocusNodeId(leaf->GetId(), OffsetF(4, 9));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(4, 9));

    ResetManagerState(manager);
    auto nodePipeline = CreateNodePipeline(100);
    auto cross = CreateSimpleNode("cross");
    auto crossRoot = CreateSimpleNode(V2::ROOT_ETS_TAG);
    crossRoot->AddChild(cross);
    auto crossRender = AceType::DynamicCast<MockRenderContext>(cross->GetRenderContext());
    auto crossRootRender = AceType::DynamicCast<MockRenderContext>(crossRoot->GetRenderContext());
    ASSERT_NE(crossRender, nullptr);
    ASSERT_NE(crossRootRender, nullptr);
    crossRender->SetPaintRectWithTransform(RectF(200, 300, 100, 50));
    crossRootRender->SetPaintRectWithTransform(RectF(0, 0, 1000, 1000));
    crossRoot->AttachContext(AceType::RawPtr(nodePipeline), true);
    crossRoot->AttachToMainTree(true);
    cross->SetActive(true);
    manager->SetLastFocusNodeId(cross->GetId(), OffsetF(0, 0));
    EXPECT_EQ(manager->QueryAnchorPosition().second, OffsetF(0, 0));
}
} // namespace OHOS::Ace::NG
