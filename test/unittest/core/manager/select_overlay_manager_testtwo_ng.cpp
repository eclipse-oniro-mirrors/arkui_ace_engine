/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#include <memory>
#include <optional>

#include "gtest/gtest.h"
#define private public
#define protected public

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/manager/post_event/post_event_manager.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_callback.h"
#include "core/components_ng/manager/select_content_overlay/select_overlay_holder.h"
#include "core/components_ng/manager/select_content_overlay/selection_container_manager.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_pattern.h"
#include "core/components_ng/pattern/select_overlay/select_overlay_property.h"
#include "core/components_ng/pattern/text/text_base.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/text_field/text_field_pattern.h"
#include "core/components_ng/property/property.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string ROOT_TAG("root");
constexpr int32_t NODE_ID = 143;
const OffsetF RIGHT_CLICK_OFFSET = OffsetF(10.0f, 10.0f);
const OffsetF ROOT_OFFSET = OffsetF(10.0f, 10.0f);
} // namespace

class SelectOverlayManagerTestTwoNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    RefPtr<SelectOverlayManager> selectOverlayManager_;
    RefPtr<SelectOverlayProxy> proxy_;
    RefPtr<FrameNode> root_;
    void Init();
};

class MockSelectOverlayHolder : public SelectOverlayHolder, public SelectOverlayCallback {
    DECLARE_ACE_TYPE(MockSelectOverlayHolder, SelectOverlayHolder, SelectOverlayCallback);

public:
    MockSelectOverlayHolder() = default;
    ~MockSelectOverlayHolder() = default;

    void SetOwner(const RefPtr<FrameNode>& node)
    {
        node_ = node;
    }

    RefPtr<FrameNode> GetOwner()
    {
        return node_;
    }

    RefPtr<SelectOverlayCallback> GetCallback() override
    {
        return Claim(this);
    }

    void OnUpdateSelectOverlayInfo(SelectOverlayInfo& overlayInfo, int32_t requestCode)
    {
        overlayInfo.enableHandleLevel = true;
        overlayInfo.handleLevelMode = handleLevelMode_;
        overlayInfo.menuInfo.menuIsShow = true;
    }

    void OnHandleLevelModeChanged(HandleLevelMode mode) override
    {
        handleLevelMode_ = mode;
    }

    bool CheckSwitchToMode(HandleLevelMode mode) override
    {
        return allowSwitchMode_;
    }

    bool CheckTouchInHostNode(const PointF& touchPoint)
    {
        return false;
    }

private:
    HandleLevelMode handleLevelMode_ = HandleLevelMode::OVERLAY;
    bool allowSwitchMode_ = false;
    RefPtr<FrameNode> node_;
};

void SelectOverlayManagerTestTwoNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
}

void SelectOverlayManagerTestTwoNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SelectOverlayManagerTestTwoNg::Init()
{
    SelectOverlayInfo selectOverlayInfo;
    selectOverlayInfo.singleLineHeight = NODE_ID;
    root_ = AceType::MakeRefPtr<FrameNode>(ROOT_TAG, -1, AceType::MakeRefPtr<Pattern>(), true);
    selectOverlayManager_ = AceType::MakeRefPtr<SelectOverlayManager>(root_);
    ASSERT_NE(selectOverlayManager_, nullptr);
    proxy_ = selectOverlayManager_->CreateAndShowSelectOverlay(selectOverlayInfo, nullptr);
    ASSERT_NE(proxy_, nullptr);
}

/**
 * @tc.name: RemoveHoldSelectionCallback
 * @tc.desc: test select_content_overlay_manager.cpp RemoveHoldSelectionCallback
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, RemoveHoldSelectionCallback001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    int32_t id = 1;
    auto holder = AceType::MakeRefPtr<SelectOverlayHolder>();
    HoldSelectionInfo holdSelectionInfo_;
    holdSelectionInfo_ = {};
    content.SetHolder(holder);
    content.SetHoldSelectionCallback(id, holdSelectionInfo_);
    EXPECT_EQ(content.selectionHoldId_, 1);
    content.RemoveHoldSelectionCallback(id);
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: RemoveHoldSelectionCallback
 * @tc.desc: test select_content_overlay_manager.cpp RemoveHoldSelectionCallback
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, RemoveHoldSelectionCallback002, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    int32_t id = 1;
    auto holder = AceType::MakeRefPtr<SelectOverlayHolder>();
    HoldSelectionInfo holdSelectionInfo_;
    holdSelectionInfo_ = {};
    content.SetHolder(holder);
    content.SetHoldSelectionCallback(id, holdSelectionInfo_);
    content.RemoveHoldSelectionCallback(5);
    EXPECT_EQ(content.selectionHoldId_, 1);
}

/**
 * @tc.name: RevertRectRelativeToRoot
 * @tc.desc: test select_content_overlay_manager.cpp RevertRectRelativeToRoot
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, RevertRectRelativeToRoot001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    int32_t id = 1;
    auto holder = AceType::MakeRefPtr<SelectOverlayHolder>();
    HoldSelectionInfo holdSelectionInfo_;
    holdSelectionInfo_ = {};
    content.SetHolder(holder);
    content.SetHoldSelectionCallback(id, holdSelectionInfo_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->handleLevelMode = HandleLevelMode::EMBED;
    RectF rect(1.0f, 20.0f, 100.0f, 150.0f);
    auto rectCopy = rect.GetOffset();
    content.RevertRectRelativeToRoot(rect);
    EXPECT_EQ(rectCopy, rect.GetOffset());
}

/**
 * @tc.name: DestroySelectOverlayNodeWithAnimation001
 * @tc.desc: test select_content_overlay_manager.cpp DestroySelectOverlayNodeWithAnimation
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, DestroySelectOverlayNodeWithAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step3. call DestroySelectOverlayNodeWithAnimation
     */
    content.DestroySelectOverlayNodeWithAnimation(frameNode);
    content.ClearAllStatus();
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: ResetSelectionRect001
 * @tc.desc: test select_content_overlay_manager.cpp ResetSelectionRect
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ResetSelectionRect001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);

    /**
     * @tc.steps: step2. SetHoldSelectionCallback
     */
    int32_t id = 1;
    auto holder = AceType::MakeRefPtr<SelectOverlayHolder>();
    HoldSelectionInfo holdSelectionInfo_;
    holdSelectionInfo_ = {};
    content.SetHolder(holder);
    content.SetHoldSelectionCallback(id, holdSelectionInfo_);
    EXPECT_EQ(content.selectionHoldId_, 1);

    /**
     * @tc.steps: step3. call ResetSelectionRect
     */
    content.ResetSelectionRect();
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: HandleSelectionEvent001
 * @tc.desc: test select_content_overlay_manager.cpp HandleSelectionEvent
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, HandleSelectionEvent001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);

    /**
     * @tc.steps: step2. SetHoldSelectionCallback
     */
    int32_t id = 1;
    auto holder = AceType::MakeRefPtr<SelectOverlayHolder>();
    HoldSelectionInfo holdSelectionInfo_;
    holdSelectionInfo_ = {};
    std::function<bool(const PointF&, bool)> checkTouchInArea = [](const PointF& point, bool) { return false; };
    std::function<void()> resetSelectionCallback = []() {};
    holdSelectionInfo_.checkTouchInArea = std::move(checkTouchInArea);
    holdSelectionInfo_.resetSelectionCallback = std::move(resetSelectionCallback);

    content.SetHolder(holder);
    content.SetHoldSelectionCallback(id, holdSelectionInfo_);
    EXPECT_EQ(content.selectionHoldId_, 1);

    /**
     * @tc.steps: step3. call HandleSelectionEvent
     */
    PointF point = PointF(0.0, 0.0);
    TouchEvent rawTouchEvent;
    rawTouchEvent.sourceType = SourceType::MOUSE;
    rawTouchEvent.type = TouchType::DOWN;
    content.HandleSelectionEvent(point, rawTouchEvent);
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: HandleSelectionEvent002
 * @tc.desc: test select_content_overlay_manager.cpp HandleSelectionEvent
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, HandleSelectionEvent002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);

    /**
     * @tc.steps: step2. SetHoldSelectionCallback
     */
    int32_t id = 1;
    auto holder = AceType::MakeRefPtr<SelectOverlayHolder>();
    HoldSelectionInfo holdSelectionInfo_;
    holdSelectionInfo_ = {};
    std::function<bool(const PointF&, bool)> checkTouchInArea = [](const PointF& point, bool) { return true; };
    std::function<void()> resetSelectionCallback = []() {};
    holdSelectionInfo_.checkTouchInArea = std::move(checkTouchInArea);
    holdSelectionInfo_.resetSelectionCallback = std::move(resetSelectionCallback);

    content.SetHolder(holder);
    content.SetHoldSelectionCallback(id, holdSelectionInfo_);
    EXPECT_EQ(content.selectionHoldId_, 1);

    /**
     * @tc.steps: step3. call HandleSelectionEvent
     */
    PointF point = PointF(0.0, 0.0);
    TouchEvent rawTouchEvent;
    rawTouchEvent.sourceType = SourceType::MOUSE;
    rawTouchEvent.type = TouchType::DOWN;
    content.HandleSelectionEvent(point, rawTouchEvent);
    EXPECT_EQ(content.selectionHoldId_, 1);
}

/**
 * @tc.name: HandleSelectionEvent003
 * @tc.desc: test select_content_overlay_manager.cpp HandleSelectionEvent
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, HandleSelectionEvent003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);
    content.menuNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(content.menuNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step2. mount menuNode to root node
     */
    frameNode->SetParent(root_);

    /**
     * @tc.steps: step3. SetHoldSelectionCallback
     */
    int32_t id = 1;
    auto holder = AceType::MakeRefPtr<SelectOverlayHolder>();
    HoldSelectionInfo holdSelectionInfo_;
    holdSelectionInfo_ = {};
    std::function<bool(const PointF&, bool)> checkTouchInArea = [](const PointF& point, bool) { return false; };
    std::function<void()> resetSelectionCallback = []() {};
    holdSelectionInfo_.checkTouchInArea = std::move(checkTouchInArea);
    holdSelectionInfo_.resetSelectionCallback = std::move(resetSelectionCallback);

    content.SetHolder(holder);
    content.SetHoldSelectionCallback(id, holdSelectionInfo_);
    EXPECT_EQ(content.selectionHoldId_, 1);

    /**
     * @tc.steps: step4. call HandleSelectionEvent
     */
    PointF point = PointF(0.0, 0.0);
    TouchEvent rawTouchEvent;
    rawTouchEvent.sourceType = SourceType::MOUSE;
    rawTouchEvent.type = TouchType::DOWN;
    content.HandleSelectionEvent(point, rawTouchEvent);
    EXPECT_EQ(content.selectionHoldId_, 1);
}

/**
 * @tc.name: IsTouchInHandleLevelOverlayArea001
 * @tc.desc: test select_content_overlay_manager.cpp IsTouchInHandleLevelOverlayArea
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, IsTouchInHandleLevelOverlayArea001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);
    content.menuNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(content.menuNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step3. call IsTouchInHandleLevelOverlayArea
     */
    content.IsTouchInHandleLevelOverlayArea(PointF(0.0, 0.0));
    ASSERT_NE(content.menuNode_.Upgrade(), nullptr);
}

/**
 * @tc.name: IsTouchInHandleLevelOverlayArea002
 * @tc.desc: test select_content_overlay_manager.cpp IsTouchInHandleLevelOverlayArea
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, IsTouchInHandleLevelOverlayArea002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto handleNode =
        SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_, SelectOverlayMode::HANDLE_ONLY);
    ASSERT_NE(handleNode, nullptr);
    content.handleNode_ = AceType::WeakClaim(AceType::RawPtr(handleNode));
    ASSERT_NE(content.handleNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step3. call IsTouchInHandleLevelOverlayArea
     */
    content.IsTouchInHandleLevelOverlayArea(PointF(0.0, 0.0));
    ASSERT_NE(content.handleNode_.Upgrade(), nullptr);
}

/**
 * @tc.name: MarkSelectOverlayDirty001
 * @tc.desc: test select_content_overlay_manager.cpp MarkSelectOverlayDirty
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, MarkSelectOverlayDirty001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = false;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);
    content.selectOverlayNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step2. mount menuNode to root node
     */
    frameNode->SetParent(root_);

    /**
     * @tc.steps: step3. call MarkSelectOverlayDirty
     */
    content.MarkSelectOverlayDirty(PROPERTY_UPDATE_MEASURE_SELF);
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);
}

/**
 * @tc.name: MarkSelectOverlayDirty002
 * @tc.desc: test select_content_overlay_manager.cpp MarkSelectOverlayDirty
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, MarkSelectOverlayDirty002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = false;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);
    content.selectOverlayNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step2. call MarkSelectOverlayDirty
     */
    content.MarkSelectOverlayDirty(PROPERTY_UPDATE_MEASURE_SELF);
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);
}

/**
 * @tc.name: CloseWithOverlayId001
 * @tc.desc: test select_content_overlay_manager.cpp CloseWithOverlayId
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, CloseWithOverlayId001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    auto holder = AceType::MakeRefPtr<SelectOverlayHolder>();
    content.SetHolder(holder);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = false;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);
    content.selectOverlayNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step2. mount menuNode to root node
     */
    frameNode->SetParent(root_);

    /**
     * @tc.steps: step3. call CloseWithOverlayId
     */
    content.CloseWithOverlayId(frameNode->GetId(), CloseReason::CLOSE_REASON_NORMAL, true);
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: CloseWithOverlayId002
 * @tc.desc: test select_content_overlay_manager.cpp CloseWithOverlayId
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, CloseWithOverlayId002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    auto holder = AceType::MakeRefPtr<SelectOverlayHolder>();
    content.SetHolder(holder);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);
    content.menuNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(content.menuNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step2. mount menuNode to root node
     */
    frameNode->SetParent(root_);

    /**
     * @tc.steps: step3. call CloseWithOverlayId
     */
    content.CloseWithOverlayId(frameNode->GetId(), CloseReason::CLOSE_REASON_NORMAL, true);
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: ConvertPointRelativeToNode001
 * @tc.desc: test select_content_overlay_manager.cpp ConvertPointRelativeToNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ConvertPointRelativeToNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step2. mount menuNode to root node
     */
    frameNode->SetParent(root_);

    /**
     * @tc.steps: step3. call ConvertPointRelativeToNode
     */
    PointF point = PointF(0.0, 0.0);
    content.ConvertPointRelativeToNode(frameNode, point);
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: ConvertPointRelativeToNode002
 * @tc.desc: test select_content_overlay_manager.cpp ConvertPointRelativeToNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ConvertPointRelativeToNode002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step2. mount menuNode to root node
     */
    frameNode->SetParent(root_);

    /**
     * @tc.steps: step3. call ConvertPointRelativeToNode
     */
    PointF point = PointF(0.0, 0.0);
    auto pipeline = PipelineContext::GetCurrentContextSafelyWithCheck();
    ASSERT_NE(pipeline, nullptr);
    pipeline->postEventManager_ = AceType::MakeRefPtr<PostEventManager>();
    pipeline->postEventManager_->targetNode_ = root_;
    content.ConvertPointRelativeToNode(frameNode, point);
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: ConvertPointRelativeToNode003
 * @tc.desc: test select_content_overlay_manager.cpp ConvertPointRelativeToNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ConvertPointRelativeToNode003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step2. mount menuNode to root node
     */
    frameNode->SetParent(root_);

    /**
     * @tc.steps: step3. call ConvertPointRelativeToNode
     */
    PointF point = PointF(0.0, 0.0);
    auto pipeline = PipelineContext::GetCurrentContextSafelyWithCheck();
    pipeline = nullptr;
    content.ConvertPointRelativeToNode(frameNode, point);
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: ConvertPointRelativeToNode004
 * @tc.desc: test select_content_overlay_manager.cpp ConvertPointRelativeToNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ConvertPointRelativeToNode004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step2. mount menuNode to root node
     */
    frameNode->SetParent(root_);

    /**
     * @tc.steps: step3. call ConvertPointRelativeToNode
     */
    PointF point = PointF(0.0, 0.0);
    auto pipeline = PipelineContext::GetCurrentContextSafelyWithCheck();
    ASSERT_NE(pipeline, nullptr);
    pipeline->postEventManager_ = AceType::MakeRefPtr<PostEventManager>();
    pipeline->postEventManager_->targetNode_ = nullptr;
    content.ConvertPointRelativeToNode(frameNode, point);
    EXPECT_EQ(content.selectionHoldId_, -1);
}

/**
 * @tc.name: IsTouchInNormalSelectOverlayArea001
 * @tc.desc: test select_content_overlay_manager.cpp IsTouchInNormalSelectOverlayArea
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, IsTouchInNormalSelectOverlayArea001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = false;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);
    content.selectOverlayNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step3. call IsTouchInNormalSelectOverlayArea
     */
    content.IsTouchInNormalSelectOverlayArea(PointF(0.0, 0.0));
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);
}

/**
 * @tc.name: IsTouchInNormalSelectOverlayArea002
 * @tc.desc: test select_content_overlay_manager.cpp IsTouchInNormalSelectOverlayArea
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, IsTouchInNormalSelectOverlayArea002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.isUsingMouse = true;
    selectInfo.enableHandleLevel = false;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    auto wrapperNode_ = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuWrapperPattern>(1));
    ASSERT_NE(wrapperNode_, nullptr);
    content.selectOverlayNode_ = AceType::WeakClaim(AceType::RawPtr(wrapperNode_));
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step3. call IsTouchInNormalSelectOverlayArea
     */
    content.IsTouchInNormalSelectOverlayArea(PointF(0.0, 0.0));
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);
}

/**
 * @tc.name: GetHandleOverlayNode001
 * @tc.desc: test select_content_overlay_manager.cpp GetHandleOverlayNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, GetHandleOverlayNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto handleNode =
        SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_, SelectOverlayMode::HANDLE_ONLY);
    ASSERT_NE(handleNode, nullptr);
    content.handleNode_ = AceType::WeakClaim(AceType::RawPtr(handleNode));
    ASSERT_NE(content.handleNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step3. call GetHandleOverlayNode
     */
    auto weakHandleNode = content.GetHandleOverlayNode();
    ASSERT_NE(weakHandleNode, nullptr);
}

/**
 * @tc.name: MarkHandleDirtyNode001
 * @tc.desc: test select_content_overlay_manager.cpp MarkHandleDirtyNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, MarkHandleDirtyNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;
    selectInfo.isUseOverlayNG = true;

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto handleNode =
        SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_, SelectOverlayMode::HANDLE_ONLY);
    ASSERT_NE(handleNode, nullptr);
    content.handleNode_ = AceType::WeakClaim(AceType::RawPtr(handleNode));
    ASSERT_NE(content.handleNode_.Upgrade(), nullptr);

    /**
     * @tc.steps: step3. call MarkHandleDirtyNode
     */
    content.MarkHandleDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
    ASSERT_NE(content.handleNode_.Upgrade(), nullptr);
}

/**
 * @tc.name: UpdateRightClickSubWindowMenuProps001
 * @tc.desc: test select_content_overlay_manager.cpp UpdateRightClickSubWindowMenuProps
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, UpdateRightClickSubWindowMenuProps001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.isUsingMouse = true;
    selectInfo.enableHandleLevel = false;
    selectInfo.menuInfo.showCut = true;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    auto wrapperNode_ = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<MenuWrapperPattern>(1));
    ASSERT_NE(wrapperNode_, nullptr);
    content.selectOverlayNode_ = AceType::WeakClaim(AceType::RawPtr(wrapperNode_));
    auto selectoverlayNode = content.selectOverlayNode_.Upgrade();
    ASSERT_NE(selectoverlayNode, nullptr);

    /**
     * @tc.steps: step3. call UpdateRightClickSubWindowMenuProps
     */
    content.UpdateRightClickSubWindowMenuProps(selectoverlayNode);
    ASSERT_NE(content.selectOverlayNode_.Upgrade(), nullptr);
}

/**
 * @tc.name: FocusFirstFocusableChildInMenu001
 * @tc.desc: test select_content_overlay_manager.cpp FocusFirstFocusableChildInMenu
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, FocusFirstFocusableChildInMenu001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;
    
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);
    content.menuNode_ = AceType::WeakClaim(AceType::RawPtr(frameNode));
    ASSERT_NE(content.menuNode_.Upgrade(), nullptr);
    content.FocusFirstFocusableChildInMenu();
    EXPECT_TRUE(frameNode->GetContext()->taskScheduler_->afterLayoutCallbacksInImplicitAnimationTask_.empty());
    EXPECT_TRUE(frameNode->GetContext()->taskScheduler_->afterLayoutTasks_.empty());
}

/**
 * @tc.name: DestroySelectOverlayNode
 * @tc.desc: test select_content_overlay_manager.cpp DestroySelectOverlayNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, DestroySelectOverlayNode, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    auto menuNode =
        SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_, SelectOverlayMode::MENU_ONLY);
    ASSERT_NE(menuNode, nullptr);
    menuNode->MountToParent(root_);
    /**
     * @tc.steps: step3. call DestroySelectOverlayNode
     */
    content.DestroySelectOverlayNode(menuNode);
    EXPECT_FALSE(menuNode->IsInDestroying());
}

/**
 * @tc.name: DestroySelectOverlayNode001
 * @tc.desc: test select_content_overlay_manager.cpp DestroySelectOverlayNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, DestroySelectOverlayNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    auto menuNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_, SelectOverlayMode::MENU_ONLY);
    ASSERT_NE(menuNode, nullptr);
    menuNode->MountToParent(root_);
    auto selectOverlayPattern = menuNode->GetPattern<SelectOverlayPattern>();
    ASSERT_NE(selectOverlayPattern, nullptr);
    selectOverlayPattern->SetIsMenuShowInSubWindow(true);

    /**
     * @tc.steps: step3. call DestroySelectOverlayNode
     */
    content.DestroySelectOverlayNode(menuNode);
    EXPECT_FALSE(menuNode->IsInDestroying());
}

/**
 * @tc.name: DestroySelectOverlayNode002
 * @tc.desc: test select_content_overlay_manager.cpp DestroySelectOverlayNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, DestroySelectOverlayNode002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = false;
    selectInfo.isUsingMouse = true;
    selectInfo.isUseOverlayNG = true;

    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuWrapperPattern>(1));
    ASSERT_NE(menuNode, nullptr);
    menuNode->MountToParent(root_);
    auto menuWrapperPattern = menuNode->GetPattern<MenuWrapperPattern>();
    ASSERT_NE(menuWrapperPattern, nullptr);
    menuWrapperPattern->SetIsSelectOverlaySubWindowWrapper(true);

    /**
     * @tc.steps: step3. call DestroySelectOverlayNode
     */
    content.DestroySelectOverlayNode(menuNode);
    EXPECT_TRUE(content.shareOverlayInfo_->isUsingMouse);
}

/**
 * @tc.name: CreateSelectOverlayNode001
 * @tc.desc: test SelectOverlayNode.cpp CreateSelectOverlayNode
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, CreateSelectOverlayNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. init SelectContentOverlayManager
     */
    Init();
    auto content = SelectContentOverlayManager(root_);
    SelectOverlayInfo selectInfo;
    selectInfo.enableHandleLevel = true;
    selectInfo.menuInfo.showCut = true;
    selectInfo.menuInfo.showCopyAll = true;
    selectInfo.menuInfo.showAIWrite = true;

    /**
     * @tc.steps: step2. CreateSelectOverlayNode
     */
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>(selectInfo);
    ASSERT_NE(content.shareOverlayInfo_, nullptr);
    auto frameNode = SelectOverlayNode::CreateSelectOverlayNode(content.shareOverlayInfo_);
    ASSERT_NE(frameNode, nullptr);
    auto size = frameNode->GetChildren().size();
    EXPECT_EQ(size, 1);
}

/**
 * @tc.name: SetTextSelectionHolderId001
 * @tc.desc: Test SetTextSelectionHolderId when id differs from current, holder id is updated.
 * @tc.target: select_content_overlay_manager.cpp:1194:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, SetTextSelectionHolderId001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    EXPECT_EQ(content.GetTextSelectionHolderId(), -1);
    content.SetTextSelectionHolderId(7);
    EXPECT_EQ(content.GetTextSelectionHolderId(), 7);
    EXPECT_EQ(content.textSelectHolderId_, 7);
}

/**
 * @tc.name: SetTextSelectionHolderIdEqualSkip002
 * @tc.desc: Test SetTextSelectionHolderId when id equals current, update is skipped.
 * @tc.target: select_content_overlay_manager.cpp:1194:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, SetTextSelectionHolderIdEqualSkip002, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.SetTextSelectionHolderId(7);
    EXPECT_EQ(content.textSelectHolderId_, 7);
    content.SetTextSelectionHolderId(7);
    EXPECT_EQ(content.textSelectHolderId_, 7);
}

/**
 * @tc.name: RemoveTextSelectionHolderId001
 * @tc.desc: Test RemoveTextSelectionHolderId when id matches, holder id resets to -1.
 * @tc.target: select_content_overlay_manager.cpp:1186:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, RemoveTextSelectionHolderId001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.SetTextSelectionHolderId(7);
    EXPECT_EQ(content.textSelectHolderId_, 7);
    content.RemoveTextSelectionHolderId(7);
    EXPECT_EQ(content.textSelectHolderId_, -1);
}

/**
 * @tc.name: SetHoldSelectionCallbackResetCb001
 * @tc.desc: Test SetHoldSelectionCallback fires previous resetSelectionCallback when id changes.
 * @tc.target: select_content_overlay_manager.cpp:1172:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, SetHoldSelectionCallbackResetCb001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    bool callbackFired = false;
    HoldSelectionInfo info1;
    info1.resetSelectionCallback = [&callbackFired]() { callbackFired = true; };
    content.SetHoldSelectionCallback(1, info1);
    EXPECT_EQ(content.selectionHoldId_, 1);
    EXPECT_FALSE(callbackFired);
    HoldSelectionInfo info2;
    content.SetHoldSelectionCallback(2, info2);
    EXPECT_TRUE(callbackFired);
    EXPECT_EQ(content.selectionHoldId_, 2);
}

/**
 * @tc.name: GetOwnerDebugInfoWithOwner001
 * @tc.desc: Test GetOwnerDebugInfo when holder has an owner, returns bracketed tag and id.
 * @tc.target: select_content_overlay_manager.cpp:1459:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, GetOwnerDebugInfoWithOwner001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    auto holder = AceType::MakeRefPtr<MockSelectOverlayHolder>();
    auto ownerId = ElementRegister::GetInstance()->MakeUniqueId();
    auto ownerNode = FrameNode::CreateFrameNode("TestOwnerTag", ownerId, AceType::MakeRefPtr<Pattern>());
    holder->SetOwner(ownerNode);
    content.SetHolder(holder);
    std::string expected = "[TestOwnerTag," + std::to_string(ownerId) + "]";
    EXPECT_EQ(content.GetOwnerDebugInfo(), expected);
}

/**
 * @tc.name: GetOwnerDebugInfoNoOwner002
 * @tc.desc: Test GetOwnerDebugInfo when holder has no owner, returns empty string.
 * @tc.target: select_content_overlay_manager.cpp:1459:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, GetOwnerDebugInfoNoOwner002, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    auto holder = AceType::MakeRefPtr<MockSelectOverlayHolder>();
    content.SetHolder(holder);
    EXPECT_EQ(content.GetOwnerDebugInfo(), "");
}

/**
 * @tc.name: SwitchToHandleModeEqualSkip001
 * @tc.desc: Test SwitchToHandleMode when mode equals current, returns early without change.
 * @tc.target: select_content_overlay_manager.cpp:437:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, SwitchToHandleModeEqualSkip001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->handleLevelMode = HandleLevelMode::OVERLAY;
    content.SwitchToHandleMode(HandleLevelMode::OVERLAY, true);
    EXPECT_EQ(content.shareOverlayInfo_->handleLevelMode, HandleLevelMode::OVERLAY);
}

/**
 * @tc.name: SwitchToHandleModeChangeMode002
 * @tc.desc: Test SwitchToHandleMode to a different mode with forceChange updates mode and notifies callback.
 * @tc.target: select_content_overlay_manager.cpp:437:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, SwitchToHandleModeChangeMode002, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->handleLevelMode = HandleLevelMode::OVERLAY;
    auto holder = AceType::MakeRefPtr<MockSelectOverlayHolder>();
    content.SetHolder(holder);
    EXPECT_EQ(holder->handleLevelMode_, HandleLevelMode::OVERLAY);
    content.SwitchToHandleMode(HandleLevelMode::EMBED, true);
    EXPECT_EQ(content.shareOverlayInfo_->handleLevelMode, HandleLevelMode::EMBED);
    EXPECT_EQ(holder->handleLevelMode_, HandleLevelMode::EMBED);
}

/**
 * @tc.name: ConvertHandleRelativeToParentNonOffset001
 * @tc.desc: Test ConvertHandleRelativeToParent when modal offset is zero, paintRect offset is preserved.
 * @tc.target: select_content_overlay_manager.cpp:1394:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ConvertHandleRelativeToParentNonOffset001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    auto holder = AceType::MakeRefPtr<MockSelectOverlayHolder>();
    content.SetHolder(holder);
    SelectHandleInfo info;
    info.paintRect = RectF(10.0f, 20.0f, 5.0f, 15.0f);
    auto beforeOffset = info.paintRect.GetOffset();
    content.ConvertHandleRelativeToParent(info);
    EXPECT_EQ(info.paintRect.GetOffset(), beforeOffset);
}

/**
 * @tc.name: UpdateIsSingleHandle001
 * @tc.desc: Test UpdateIsSingleHandle when overlay is open, isSingleHandle is updated.
 * @tc.target: select_content_overlay_manager.cpp:1614:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, UpdateIsSingleHandle001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = false;
    auto overlayNode = FrameNode::CreateFrameNode("test_overlay", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root_);
    content.selectOverlayNode_ = overlayNode;
    content.shareOverlayInfo_->isSingleHandle = false;
    content.UpdateIsSingleHandle(true);
    EXPECT_TRUE(content.shareOverlayInfo_->isSingleHandle);
}

/**
 * @tc.name: IsMenuShow001
 * @tc.desc: Test IsMenuShow when overlay is open and menuIsShow is true, returns true.
 * @tc.target: select_content_overlay_manager.cpp:1037:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, IsMenuShow001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = false;
    auto overlayNode = FrameNode::CreateFrameNode("test_overlay", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root_);
    content.selectOverlayNode_ = overlayNode;
    content.shareOverlayInfo_->menuInfo.menuIsShow = true;
    EXPECT_TRUE(content.IsMenuShow());
}

/**
 * @tc.name: IsHandleReverse001
 * @tc.desc: Test IsHandleReverse when overlay is open and handleReverse is true, returns true.
 * @tc.target: select_content_overlay_manager.cpp:1052:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, IsHandleReverse001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = false;
    auto overlayNode = FrameNode::CreateFrameNode("test_overlay", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root_);
    content.selectOverlayNode_ = overlayNode;
    content.shareOverlayInfo_->handleReverse = true;
    EXPECT_TRUE(content.IsHandleReverse());
}

/**
 * @tc.name: GetShowMenuType001
 * @tc.desc: Test GetShowMenuType when overlay is open, returns the configured menu type.
 * @tc.target: select_content_overlay_manager.cpp:1077:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, GetShowMenuType001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->enableHandleLevel = false;
    auto overlayNode = FrameNode::CreateFrameNode("test_overlay", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    overlayNode->MountToParent(root_);
    content.selectOverlayNode_ = overlayNode;
    content.shareOverlayInfo_->menuInfo.menuType = OptionMenuType::MOUSE_MENU;
    EXPECT_EQ(content.GetShowMenuType(), OptionMenuType::MOUSE_MENU);
}

/**
 * @tc.name: IsRightClickSubWindowMenu001
 * @tc.desc: Test IsRightClickSubWindowMenu when using mouse with subwindow wrapper, returns true.
 * @tc.target: select_content_overlay_manager.cpp:1561:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, IsRightClickSubWindowMenu001, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->isUsingMouse = true;
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<MenuWrapperPattern>(1));
    menuNode->MountToParent(root_);
    auto menuWrapperPattern = menuNode->GetPattern<MenuWrapperPattern>();
    menuWrapperPattern->SetIsSelectOverlaySubWindowWrapper(true);
    content.selectOverlayNode_ = menuNode;
    EXPECT_TRUE(content.IsRightClickSubWindowMenu());
}

/**
 * @tc.name: IsRightClickSubWindowMenu002
 * @tc.desc: Test IsRightClickSubWindowMenu when not using mouse, returns false.
 * @tc.target: select_content_overlay_manager.cpp:1561:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, IsRightClickSubWindowMenu002, TestSize.Level1)
{
    Init();
    auto content = SelectContentOverlayManager(root_);
    content.shareOverlayInfo_ = std::make_shared<SelectOverlayInfo>();
    content.shareOverlayInfo_->isUsingMouse = false;
    EXPECT_FALSE(content.IsRightClickSubWindowMenu());
}

/**
 * @tc.name: GetSelectionContainerNotFound001
 * @tc.desc: Test SelectionContainerManager GetSelectionContainer with unknown id returns nullptr.
 * @tc.target: selection_container_manager.cpp:46:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, GetSelectionContainerNotFound001, TestSize.Level1)
{
    SelectionContainerManager mgr;
    EXPECT_EQ(mgr.GetSelectionContainer(999), nullptr);
}

/**
 * @tc.name: GetChildListNotFound001
 * @tc.desc: Test SelectionContainerManager GetChildList with unknown id returns empty vector.
 * @tc.target: selection_container_manager.cpp:135:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, GetChildListNotFound001, TestSize.Level1)
{
    SelectionContainerManager mgr;
    EXPECT_TRUE(mgr.GetChildList(999).empty());
}

namespace {
class StubSelectionContainer : public SelectionContainer {
    DECLARE_ACE_TYPE(StubSelectionContainer, SelectionContainer);
public:
    StubSelectionContainer() = default;
    ~StubSelectionContainer() override = default;
    std::u16string GetSelectionText() override
    {
        return selectionText_;
    }
    RefPtr<FrameNode> GetHostNode() const override
    {
        return hostNode_;
    }
    void CloseSelectOverlay(bool, CloseReason) override
    {
    }
    void ProcessOverlay(const OverlayRequest&) override
    {
        ++processOverlayCount_;
    }
    void SwitchToOverlayMode() override
    {
    }
    void ToggleMenu() override
    {
    }
    void HideMenu(bool, bool) override
    {
    }
    void DisableMenu() override
    {
    }
    void UpdateAISelectMenu() override
    {
    }
    bool IsCurrentMenuVisibile() override
    {
        return false;
    }
    bool IsUsingMouse() override
    {
        return false;
    }
    void UpdateHandleColor() override
    {
    }
    bool SelectOverlayIsOn() override
    {
        return false;
    }
    void HandleOnCopy() override
    {
        ++copyCount_;
    }
    void HandleOnSelectAll() override
    {
    }
    bool GetEnableHapticFeedback() const override
    {
        return false;
    }
    CopyOptions GetCopyOption() const override
    {
        return copyOption_;
    }
    std::optional<Color> GetSelectedBackgroundColor() const override
    {
        return std::nullopt;
    }
    void SaveOldSelectedType() override
    {
        ++saveOldSelectedTypeCount_;
    }
    void OnSelectionRangeChanged(const std::vector<std::u16string>& texts,
        const std::vector<ChildSelectionInfo>&) override
    {
        ++rangeChangedCount_;
        lastTextCount_ = static_cast<int>(texts.size());
    }
    void OnSelectionMovingChildChange(const RefPtr<SelectionContainerChild>&) override
    {
        ++movingChildChangeCount_;
    }
    void OnChildSelectionSpanTypeChanged(int32_t, const ChildSelectionSummary&,
        const ChildSelectionSummary&) override
    {
        ++spanTypeChangedCount_;
    }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    CopyOptions copyOption_ = CopyOptions::None;
    int processOverlayCount_ = 0;
    int copyCount_ = 0;
    int saveOldSelectedTypeCount_ = 0;
    int rangeChangedCount_ = 0;
    int lastTextCount_ = 0;
    int movingChildChangeCount_ = 0;
    int spanTypeChangedCount_ = 0;
};

class StubSelectionContainerChild : public SelectionContainerChild {
    DECLARE_ACE_TYPE(StubSelectionContainerChild, SelectionContainerChild);
public:
    StubSelectionContainerChild() = default;
    ~StubSelectionContainerChild() override = default;
    std::u16string GetSelectionText() override
    {
        return selectionText_;
    }
    RefPtr<FrameNode> GetHostNode() const override
    {
        return hostNode_;
    }
    std::optional<RectF> GetFirstHandleRect() override
    {
        return std::nullopt;
    }
    std::optional<RectF> GetSecondHandleRect() override
    {
        return std::nullopt;
    }
    HandleVisibleContentResult GetHandleVisibleContentRect(const RectF&, RectF&, HandleLevelMode) override
    {
        return HandleVisibleContentResult::INVISIBLE;
    }
    std::optional<RectF> GetAncestorNodeViewPortForChild() override
    {
        return std::nullopt;
    }
    SelectionIndexRange GetSelectionIndexesByPoints(const OffsetF&, const OffsetF&) override
    {
        return { startIndex_, endIndex_ };
    }
    void SelectTextByIndex(int32_t start, int32_t end) override
    {
        startIndex_ = start;
        endIndex_ = end;
        ++selectTextCount_;
    }
    std::u16string GetSelectAllText() override
    {
        return selectAllText_;
    }
    bool HasSelectableText() const override
    {
        return hasSelectableText_;
    }
    bool IsSelectAll() const override
    {
        return isSelectAll_;
    }
    void UpdateSelectionHandleInfo() override
    {
        ++updateHandleInfoCount_;
    }
    void ReportSelectionText() override
    {
        ++reportCount_;
    }

    RefPtr<FrameNode> hostNode_;
    std::u16string selectionText_;
    std::u16string selectAllText_;
    int32_t startIndex_ = -1;
    int32_t endIndex_ = -1;
    bool hasSelectableText_ = false;
    bool isSelectAll_ = false;
    int selectTextCount_ = 0;
    int updateHandleInfoCount_ = 0;
    int reportCount_ = 0;
};
} // namespace

/**
 * @tc.name: RegisterChildNewChildEmplace001
 * @tc.desc: Test SelectionContainer RegisterChild appends a new child and marks sort dirty.
 * @tc.target: selection_container.cpp:146:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, RegisterChildNewChildEmplace001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->hostNode_ = host;
    RefPtr<SelectionContainerChild> child = stubChild;
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->sortDirty_ = false;
    EXPECT_TRUE(container->registeredChildList_.empty());
    container->RegisterChild(child);
    EXPECT_EQ(static_cast<int>(container->registeredChildList_.size()), 1);
    EXPECT_TRUE(container->sortDirty_);
}

/**
 * @tc.name: RegisterChildDedupEqualSkip001
 * @tc.desc: Test SelectionContainer RegisterChild skips re-registering an existing child id.
 * @tc.target: selection_container.cpp:160:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, RegisterChildDedupEqualSkip001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->hostNode_ = host;
    RefPtr<SelectionContainerChild> child = stubChild;
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->RegisterChild(child);
    EXPECT_EQ(static_cast<int>(container->registeredChildList_.size()), 1);
    container->RegisterChild(child); // same child/host id -> dedup early return
    EXPECT_EQ(static_cast<int>(container->registeredChildList_.size()), 1);
}

/**
 * @tc.name: UnregisterChildTargetFound001
 * @tc.desc: Test SelectionContainer UnregisterChild erases target and resets fixed child.
 * @tc.target: selection_container.cpp:169:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, UnregisterChildTargetFound001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->hostNode_ = host;
    RefPtr<SelectionContainerChild> child = stubChild;
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->RegisterChild(child);
    container->selectionFixedChild_ = child;
    container->selectionFixedIndex_ = 7;
    int32_t childId = host->GetId();
    container->UnregisterChild(childId);
    EXPECT_TRUE(container->registeredChildList_.empty());
    EXPECT_EQ(container->selectionFixedChild_.Upgrade(), nullptr);
    EXPECT_EQ(container->selectionFixedIndex_, -1);
}

/**
 * @tc.name: HandleSelectionStartNoHostSetsFields001
 * @tc.desc: Test SelectionContainer HandleSelectionStart skips ConvertPoint when host null and sets fields.
 * @tc.target: selection_container.cpp:239:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, HandleSelectionStartNoHostSetsFields001, TestSize.Level1)
{
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    RefPtr<SelectionContainerChild> child = stubChild;
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    EXPECT_FALSE(container->hasSelectionStartEvent_);
    bool handled = container->HandleSelectionStart(OffsetF(5.0f, 7.0f), child, 4, 9, true);
    EXPECT_TRUE(handled);
    EXPECT_TRUE(container->hasSelectionStartEvent_);
    EXPECT_EQ(container->selectionStartIndex_, 4);
    EXPECT_EQ(container->selectionEndIndex_, 9);
    EXPECT_EQ(container->selectionFixedIndex_, 4); // startIndex>=0 -> fixedIndex=startIndex
    EXPECT_EQ(container->selectionFixedChild_.Upgrade(), child);
}

/**
 * @tc.name: IsSelectionSessionOwnerMatch001
 * @tc.desc: Test SelectionContainer IsSelectionSessionOwner returns true for fixed child and false otherwise.
 * @tc.target: selection_container.cpp:255:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, IsSelectionSessionOwnerMatch001, TestSize.Level1)
{
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    RefPtr<SelectionContainerChild> child = stubChild;
    auto stubOther = AceType::MakeRefPtr<StubSelectionContainerChild>();
    RefPtr<SelectionContainerChild> other = stubOther;
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->selectionFixedChild_ = child;
    EXPECT_TRUE(container->IsSelectionSessionOwner(child));
    EXPECT_FALSE(container->IsSelectionSessionOwner(other));
}

/**
 * @tc.name: UpdateSelectionMovingChildChange001
 * @tc.desc: Test SelectionContainer UpdateSelectionMovingChild sets child and notifies on change only.
 * @tc.target: selection_container.cpp:486:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, UpdateSelectionMovingChildChange001, TestSize.Level1)
{
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    RefPtr<SelectionContainerChild> child = stubChild;
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    EXPECT_EQ(container->movingChildChangeCount_, 0);
    EXPECT_EQ(container->selectionMovingChild_.Upgrade(), nullptr);
    container->UpdateSelectionMovingChild(child); // old null != child -> set + notify
    EXPECT_EQ(container->movingChildChangeCount_, 1);
    EXPECT_EQ(container->selectionMovingChild_.Upgrade(), child);
    container->UpdateSelectionMovingChild(child); // old == child -> skip
    EXPECT_EQ(container->movingChildChangeCount_, 1);
}

/**
 * @tc.name: ResetSelectionSessionState001
 * @tc.desc: Test SelectionContainer ResetSelectionSessionState clears session fields.
 * @tc.target: selection_container.cpp:478:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ResetSelectionSessionState001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->hasSelectionStartEvent_ = true;
    container->selectionStartIndex_ = 12;
    container->selectionEndIndex_ = 34;
    container->fixedHandleIsTopOnStart_ = false;
    container->ResetSelectionSessionState();
    EXPECT_FALSE(container->hasSelectionStartEvent_);
    EXPECT_EQ(container->selectionStartIndex_, -1);
    EXPECT_EQ(container->selectionEndIndex_, -1);
    EXPECT_TRUE(container->fixedHandleIsTopOnStart_);
}

/**
 * @tc.name: RefreshChildSortResultEmpty001
 * @tc.desc: Test SelectionContainer RefreshChildSortResult clears sortDirty when no registered children.
 * @tc.target: selection_container.cpp:618:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, RefreshChildSortResultEmpty001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->sortDirty_ = true;
    EXPECT_TRUE(container->registeredChildList_.empty());
    container->RefreshChildSortResult();
    EXPECT_FALSE(container->sortDirty_);
}

/**
 * @tc.name: ProcessSelectionEndCommonNoStartEvent001
 * @tc.desc: Test SelectionContainer ProcessSelectionEndCommon returns false without a start event.
 * @tc.target: selection_container.cpp:372:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ProcessSelectionEndCommonNoStartEvent001, TestSize.Level1)
{
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->hasSelectionStartEvent_ = false;
    EXPECT_EQ(container->saveOldSelectedTypeCount_, 0);
    bool handled = container->ProcessSelectionEndCommon(true);
    EXPECT_FALSE(handled);
    EXPECT_EQ(container->saveOldSelectedTypeCount_, 0); // early return, no side effects
}

/**
 * @tc.name: ProcessSelectionEndCommonFixedChildPath001
 * @tc.desc: Test SelectionContainer ProcessSelectionEndCommon falls back to fixed child and shows overlay.
 * @tc.target: selection_container.cpp:370:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ProcessSelectionEndCommonFixedChildPath001, TestSize.Level1)
{
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->hasSelectableText_ = true;
    RefPtr<SelectionContainerChild> child = stubChild;
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->hasSelectionStartEvent_ = true;
    container->selectionFixedChild_ = child; // start/end empty -> fall back to fixed
    EXPECT_EQ(container->saveOldSelectedTypeCount_, 0);
    EXPECT_EQ(container->processOverlayCount_, 0);
    bool handled = container->ProcessSelectionEndCommon(true);
    EXPECT_TRUE(handled);
    EXPECT_EQ(container->saveOldSelectedTypeCount_, 1); // hasSelectableText -> SaveOldSelectedType
    EXPECT_EQ(container->processOverlayCount_, 1); // showOverlay && hasSelectableText
    EXPECT_FALSE(container->hasSelectionStartEvent_); // ResetSelectionSessionState ran
}

/**
 * @tc.name: ResetAllSelectionWithChild001
 * @tc.desc: Test SelectionContainer ResetAllSelection clears children and notifies on had selection.
 * @tc.target: selection_container.cpp:497:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ResetAllSelectionWithChild001, TestSize.Level1)
{
    Init();
    auto host = AceType::MakeRefPtr<FrameNode>("host", -1, AceType::MakeRefPtr<Pattern>(), true);
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->hostNode_ = host;
    stubChild->selectionText_ = u"hello";
    RefPtr<SelectionContainerChild> child = stubChild;
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->RegisterChild(child);
    container->selectedChildren_.emplace_back(child);
    container->selectionStartIndex_ = 5;
    EXPECT_EQ(container->rangeChangedCount_, 0);
    container->ResetAllSelection();
    EXPECT_EQ(stubChild->selectTextCount_, 1); // SelectTextByIndex(-1,-1)
    EXPECT_EQ(stubChild->startIndex_, -1);
    EXPECT_TRUE(container->selectedChildren_.empty());
    EXPECT_EQ(container->selectionStartIndex_, -1);
    EXPECT_EQ(container->rangeChangedCount_, 1); // hadSelection -> OnSelectionRangeChanged({})
    EXPECT_EQ(container->lastTextCount_, 0);
}

/**
 * @tc.name: RecordSelectedChildSetsBoundary001
 * @tc.desc: Test SelectionContainer RecordSelectedChild clears old selection and pins boundary to child.
 * @tc.target: selection_container.cpp:550:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, RecordSelectedChildSetsBoundary001, TestSize.Level1)
{
    auto stubOld = AceType::MakeRefPtr<StubSelectionContainerChild>();
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    RefPtr<SelectionContainerChild> oldChild = stubOld;
    RefPtr<SelectionContainerChild> child = stubChild;
    auto container = AceType::MakeRefPtr<StubSelectionContainer>();
    container->selectedChildren_.emplace_back(oldChild);
    EXPECT_EQ(stubOld->selectTextCount_, 0);
    container->RecordSelectedChild(child);
    EXPECT_EQ(stubOld->selectTextCount_, 1); // old != child -> SelectTextByIndex(-1,-1)
    EXPECT_EQ(static_cast<int>(container->selectedChildren_.size()), 1);
    EXPECT_EQ(container->selectionStartChild_.Upgrade(), child);
    EXPECT_EQ(container->selectionEndChild_.Upgrade(), child);
}

/**
 * @tc.name: ChildGetSelectionCopyPayload001
 * @tc.desc: Test SelectionContainerChild GetSelectionCopyPayload fills plainText from selection.
 * @tc.target: selection_container_child.cpp:60:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ChildGetSelectionCopyPayload001, TestSize.Level1)
{
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->selectionText_ = u"payload_text";
    auto payload = stubChild->GetSelectionCopyPayload();
    EXPECT_EQ(payload.plainText, u"payload_text");
    EXPECT_EQ(payload.spanString, nullptr);
}

/**
 * @tc.name: ChildIsSelectionSessionOwnerDelegated001
 * @tc.desc: Test SelectionContainerChild IsSelectionSessionOwner delegates to linked container.
 * @tc.target: selection_container_child.cpp:246:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ChildIsSelectionSessionOwnerDelegated001, TestSize.Level1)
{
    auto stubContainer = AceType::MakeRefPtr<StubSelectionContainer>();
    RefPtr<SelectionContainer> container = stubContainer;
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->SetSelectionContainer(container);
    RefPtr<SelectionContainerChild> child = stubChild;
    stubContainer->selectionFixedChild_ = child;
    bool owner = stubChild->IsSelectionSessionOwner();
    EXPECT_TRUE(owner);
}

/**
 * @tc.name: ChildHandleOnCopyDelegated001
 * @tc.desc: Test SelectionContainerChild HandleOnCopy delegates to container and returns true.
 * @tc.target: selection_container_child.cpp:706:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, ChildHandleOnCopyDelegated001, TestSize.Level1)
{
    auto stubContainer = AceType::MakeRefPtr<StubSelectionContainer>();
    RefPtr<SelectionContainer> container = stubContainer;
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->SetSelectionContainer(container);
    EXPECT_EQ(stubContainer->copyCount_, 0);
    bool handled = stubChild->HandleOnCopy();
    EXPECT_TRUE(handled);
    EXPECT_EQ(stubContainer->copyCount_, 1);
}

/**
 * @tc.name: GetContainerCopyOptionDelegated001
 * @tc.desc: Test SelectionContainerChild GetContainerCopyOption delegates to container copy option.
 * @tc.target: selection_container_child.cpp:626:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, GetContainerCopyOptionDelegated001, TestSize.Level1)
{
    auto stubContainer = AceType::MakeRefPtr<StubSelectionContainer>();
    stubContainer->copyOption_ = CopyOptions::Local; // distinct from no-container fallback InApp
    RefPtr<SelectionContainer> container = stubContainer;
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->SetSelectionContainer(container);
    auto result = stubChild->GetContainerCopyOption();
    EXPECT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), CopyOptions::Local);
}

/**
 * @tc.name: SyncShiftFlagRoundTrip001
 * @tc.desc: Test SelectionContainerChild SyncShiftFlagToContainer and IsContainerShiftFlagSet round trip.
 * @tc.target: selection_container_child.cpp:792:0
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, SyncShiftFlagRoundTrip001, TestSize.Level1)
{
    auto stubContainer = AceType::MakeRefPtr<StubSelectionContainer>();
    RefPtr<SelectionContainer> container = stubContainer;
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->SetSelectionContainer(container);
    EXPECT_FALSE(stubContainer->IsShiftFlagSet());
    stubChild->SyncShiftFlagToContainer(true);
    EXPECT_TRUE(stubContainer->IsShiftFlagSet());
    EXPECT_TRUE(stubChild->IsContainerShiftFlagSet());
    stubChild->SyncShiftFlagToContainer(false);
    EXPECT_FALSE(stubChild->IsContainerShiftFlagSet());
}

/**
 * @tc.name: NotifyContainerSpanTypeEqualSkip001
 * @tc.desc: Test SelectionContainerChild NotifyContainerSelectionSpanTypeChanged skips when unchanged.
 * @tc.target: selection_container_child.cpp:908:1
 * @tc.type: FUNC
 */
HWTEST_F(SelectOverlayManagerTestTwoNg, NotifyContainerSpanTypeEqualSkip001, TestSize.Level1)
{
    auto stubContainer = AceType::MakeRefPtr<StubSelectionContainer>();
    RefPtr<SelectionContainer> container = stubContainer;
    auto stubChild = AceType::MakeRefPtr<StubSelectionContainerChild>();
    stubChild->SetSelectionContainer(container);
    // default lastReportedSelectionSummary_ == default ChildSelectionSummary -> equal -> early return
    EXPECT_FALSE(stubChild->lastReportedSelectionSummary_.has_value());
    stubChild->NotifyContainerSelectionSpanTypeChanged(ChildSelectionSummary {});
    EXPECT_EQ(stubContainer->spanTypeChangedCount_, 0); // OnChildSelectionSpanTypeChanged NOT called
    EXPECT_FALSE(stubChild->lastReportedSelectionSummary_.has_value()); // unchanged
}

} // namespace OHOS::Ace::NG