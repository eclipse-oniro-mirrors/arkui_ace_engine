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

#include <cstdint>
#include <functional>
#include <memory>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#define protected public
#define private public

#include "core/common/multi_thread_build_manager.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/text/span/span_string.h"
#include "core/components/popup/popup_theme.h"
#include "core/pipeline/base/element_register.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
// Keep in sync with the defaults of view_abstract_multithread.cpp.
constexpr int32_t DEFAULT_AREA_CHANGE_INTERVAL = 1000;
constexpr uint32_t MIN_APPROXIMATE_UPDATE_INTERVAL = 100;
constexpr float CLICK_SCALE = 0.8f;

const std::string INSPECTOR_ID_OLD = "oldInspectorId";
const std::string INSPECTOR_ID_NEW = "newInspectorId";
const std::vector<double> VISIBLE_RATIOS = { 0.0, 0.5, 1.0 };

// Creates a thread safe node in free state, which is the only state a multithread setter defers work for.
RefPtr<FrameNode> CreateFreeSafeNode(const std::string& tag, int32_t nodeId)
{
    MultiThreadBuildManager::SetIsThreadSafeNodeScope(true);
    auto node = FrameNode::CreateFrameNode(tag, nodeId, AceType::MakeRefPtr<Pattern>(), true);
    node->setIsCNode(true);
    MultiThreadBuildManager::SetIsThreadSafeNodeScope(false);
    return node;
}

// Same as UINode::MarkNodeNotFree(): the node is registered as an attached node and then runs its deferred tasks.
void AttachToMainTree(const RefPtr<FrameNode>& node)
{
    node->SetIsFree(false);
    ElementRegister::GetInstance()->AddUINode(node);
    node->ExecuteAfterAttachMainTreeTasks();
}

// Gives a visible change callback to a node directly. In production it is registered through the pipeline, whose
// unittest implementation is not part of the code under test here.
void SetVisibleCallbackOnNode(const RefPtr<FrameNode>& node)
{
    VisibleCallbackInfo callback;
    callback.callback = [](bool, double) {};
    node->SetVisibleAreaUserCallback(VISIBLE_RATIOS, callback);
}
} // namespace

class ViewAbstractMultithreadTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void ViewAbstractMultithreadTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->pipelineContext_ = PipelineBase::GetCurrentContext();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    PipelineBase::GetCurrentContext()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<PopupTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<PopupTheme>()));
}

void ViewAbstractMultithreadTestNg::TearDownTestSuite()
{
    auto& pctx = MockContainer::Current()->pipelineContext_;
    pctx = nullptr;
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: BindPopupMultiThread001
 * @tc.desc: Test BindPopupMultiThread ignores a null target node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, BindPopupMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. bind a popup to a null target node
     * @tc.expected: nothing is deferred and no popup is bound to the prepared target node
     */
    auto targetNode = CreateFreeSafeNode("popupTarget", 60140);
    ASSERT_TRUE(targetNode->IsFree());
    auto customNode = FrameNode::CreateFrameNode("popupCustom", 60141, AceType::MakeRefPtr<Pattern>());
    auto param = AceType::MakeRefPtr<PopupParam>();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto overlayManager = pipeline->GetOverlayManager();
    ASSERT_NE(overlayManager, nullptr);
    BindPopupMultiThread(param, nullptr, customNode);
    EXPECT_EQ(targetNode->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_EQ(overlayManager->GetPopupInfo(targetNode->GetId()).popupNode, nullptr);

    /**
     * @tc.steps: step2. bind the popup to the prepared target node
     * @tc.expected: the popup is bound once the target node is attached
     */
    param->SetUseCustomComponent(true);
    BindPopupMultiThread(param, targetNode, customNode);
    AttachToMainTree(targetNode);
    EXPECT_NE(overlayManager->GetPopupInfo(targetNode->GetId()).popupNode, nullptr);
}

/**
 * @tc.name: BindPopupMultiThread002
 * @tc.desc: Test BindPopupMultiThread binds the popup only after the free node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, BindPopupMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a free target node and bind a custom popup to it
     * @tc.expected: the bind task is deferred, no popup is shown yet
     */
    auto targetNode = CreateFreeSafeNode("popupTarget", 60102);
    ASSERT_TRUE(targetNode->IsFree());
    auto customNode = FrameNode::CreateFrameNode("popupCustom", 60103, AceType::MakeRefPtr<Pattern>());
    auto param = AceType::MakeRefPtr<PopupParam>();
    param->SetUseCustomComponent(true);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto overlayManager = pipeline->GetOverlayManager();
    ASSERT_NE(overlayManager, nullptr);
    BindPopupMultiThread(param, targetNode, customNode);
    EXPECT_EQ(targetNode->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_EQ(overlayManager->GetPopupInfo(targetNode->GetId()).popupNode, nullptr);

    /**
     * @tc.steps: step2. attach the target node so the deferred task runs
     * @tc.expected: the popup bound to the target node is created
     */
    AttachToMainTree(targetNode);
    EXPECT_EQ(targetNode->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_NE(overlayManager->GetPopupInfo(targetNode->GetId()).popupNode, nullptr);
}

/**
 * @tc.name: BindTipsMultiThread001
 * @tc.desc: Test BindTipsMultiThread ignores a null target node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, BindTipsMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. bind tips to a null target node
     * @tc.expected: nothing is deferred and no tips is bound to the prepared target node
     */
    auto targetNode = CreateFreeSafeNode("tipsTarget", 60142);
    ASSERT_TRUE(targetNode->IsFree());
    auto param = AceType::MakeRefPtr<PopupParam>();
    auto spanString = AceType::MakeRefPtr<SpanString>(u"tips");
    BindTipsMultiThread(param, nullptr, spanString);
    EXPECT_EQ(targetNode->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(targetNode->hasBindTips_);
    EXPECT_TRUE(targetNode->destroyCallbacksMap_.empty());

    /**
     * @tc.steps: step2. bind tips to the prepared target node
     * @tc.expected: the tips is bound once the target node is attached
     */
    BindTipsMultiThread(param, targetNode, spanString);
    AttachToMainTree(targetNode);
    EXPECT_TRUE(targetNode->hasBindTips_);
}

/**
 * @tc.name: BindTipsMultiThread002
 * @tc.desc: Test BindTipsMultiThread binds the tips only after the free node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, BindTipsMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a free target node and bind tips to it
     * @tc.expected: the bind task is deferred, no tips is bound yet
     */
    auto targetNode = CreateFreeSafeNode("tipsTarget", 60104);
    ASSERT_TRUE(targetNode->IsFree());
    auto param = AceType::MakeRefPtr<PopupParam>();
    auto spanString = AceType::MakeRefPtr<SpanString>(u"tips");
    BindTipsMultiThread(param, targetNode, spanString);
    EXPECT_EQ(targetNode->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_FALSE(targetNode->hasBindTips_);
    EXPECT_TRUE(targetNode->destroyCallbacksMap_.empty());

    /**
     * @tc.steps: step2. attach the target node so the deferred task runs
     * @tc.expected: the tips is bound to the target node together with its destroy callback
     */
    AttachToMainTree(targetNode);
    EXPECT_EQ(targetNode->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_TRUE(targetNode->hasBindTips_);
    EXPECT_EQ(targetNode->destroyCallbacksMap_.size(), 1);
}

/**
 * @tc.name: BindTipsMultiThread003
 * @tc.desc: Test BindTipsMultiThread with a null popup param binds nothing to the target node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, BindTipsMultiThread003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. bind tips with a null popup param to a free target node
     * @tc.expected: the bind task is deferred
     */
    auto targetNode = CreateFreeSafeNode("tipsTarget", 60105);
    ASSERT_TRUE(targetNode->IsFree());
    auto spanString = AceType::MakeRefPtr<SpanString>(u"tips");
    BindTipsMultiThread(nullptr, targetNode, spanString);
    EXPECT_EQ(targetNode->afterAttachMainTreeTasks_.size(), 1);

    /**
     * @tc.steps: step2. attach the target node so the deferred task runs
     * @tc.expected: no tips and no destroy callback is bound to the target node
     */
    AttachToMainTree(targetNode);
    EXPECT_EQ(targetNode->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(targetNode->hasBindTips_);
    EXPECT_TRUE(targetNode->destroyCallbacksMap_.empty());
}

/**
 * @tc.name: SetInspectorIdMultiThread001
 * @tc.desc: Test SetInspectorIdMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetInspectorIdMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an inspector id on a null node
     * @tc.expected: no node is registered with the inspector id
     */
    auto elementRegister = ElementRegister::GetInstance();
    ASSERT_NE(elementRegister, nullptr);
    SetInspectorIdMultiThread(nullptr, INSPECTOR_ID_NEW);
    EXPECT_EQ(elementRegister->GetAttachedFrameNodeById(INSPECTOR_ID_NEW, true), nullptr);

    /**
     * @tc.steps: step2. set the inspector id on a free node
     * @tc.expected: the inspector id of the node is updated
     */
    auto node = CreateFreeSafeNode("inspector", 60143);
    ASSERT_TRUE(node->IsFree());
    SetInspectorIdMultiThread(AceType::RawPtr(node), INSPECTOR_ID_NEW);
    EXPECT_EQ(node->GetInspectorId().value(), INSPECTOR_ID_NEW);
}

/**
 * @tc.name: SetInspectorIdMultiThread002
 * @tc.desc: Test SetInspectorIdMultiThread with a node which has no inspector id.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetInspectorIdMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an inspector id on a free node
     * @tc.expected: the id is updated at once, its registration is deferred
     */
    auto node = CreateFreeSafeNode("inspector", 60106);
    ASSERT_TRUE(node->IsFree());
    auto elementRegister = ElementRegister::GetInstance();
    ASSERT_NE(elementRegister, nullptr);
    EXPECT_FALSE(node->GetInspectorId().has_value());
    SetInspectorIdMultiThread(AceType::RawPtr(node), INSPECTOR_ID_NEW);
    EXPECT_EQ(node->GetInspectorId().value(), INSPECTOR_ID_NEW);
    EXPECT_EQ(elementRegister->GetAttachedFrameNodeById(INSPECTOR_ID_NEW, true), nullptr);

    /**
     * @tc.steps: step2. attach the node so the deferred tasks run
     * @tc.expected: the node is registered with the new inspector id
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_EQ(elementRegister->GetAttachedFrameNodeById(INSPECTOR_ID_NEW, true), node);
}

/**
 * @tc.name: SetInspectorIdMultiThread003
 * @tc.desc: Test SetInspectorIdMultiThread replaces the old inspector id registration after the node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetInspectorIdMultiThread003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. make a node registered with an old inspector id, then set it free again
     * @tc.expected: the node is free and registered with the old inspector id
     */
    auto node = CreateFreeSafeNode("inspector", 60107);
    auto elementRegister = ElementRegister::GetInstance();
    ASSERT_NE(elementRegister, nullptr);
    SetInspectorIdMultiThread(AceType::RawPtr(node), INSPECTOR_ID_OLD);
    AttachToMainTree(node);
    ASSERT_EQ(elementRegister->GetAttachedFrameNodeById(INSPECTOR_ID_OLD, true), node);
    node->MarkNodeFree();
    ASSERT_TRUE(node->IsFree());

    /**
     * @tc.steps: step2. set a different inspector id on the free node
     * @tc.expected: the id is updated at once, the new id is not registered yet
     */
    SetInspectorIdMultiThread(AceType::RawPtr(node), INSPECTOR_ID_NEW);
    EXPECT_EQ(node->GetInspectorId().value(), INSPECTOR_ID_NEW);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 2);
    EXPECT_EQ(elementRegister->GetAttachedFrameNodeById(INSPECTOR_ID_NEW, true), nullptr);

    /**
     * @tc.steps: step3. attach the node so the deferred tasks run
     * @tc.expected: the node is registered with the new inspector id only
     */
    AttachToMainTree(node);
    EXPECT_EQ(elementRegister->GetAttachedFrameNodeById(INSPECTOR_ID_OLD, true), nullptr);
    EXPECT_EQ(elementRegister->GetAttachedFrameNodeById(INSPECTOR_ID_NEW, true), node);
}

/**
 * @tc.name: SetInspectorIdMultiThread004
 * @tc.desc: Test SetInspectorIdMultiThread keeps the registration when the inspector id is unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetInspectorIdMultiThread004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. make a node registered with an inspector id, then set it free again
     * @tc.expected: the node is free and registered with the inspector id
     */
    auto node = CreateFreeSafeNode("inspector", 60108);
    auto elementRegister = ElementRegister::GetInstance();
    ASSERT_NE(elementRegister, nullptr);
    SetInspectorIdMultiThread(AceType::RawPtr(node), INSPECTOR_ID_NEW);
    AttachToMainTree(node);
    ASSERT_EQ(elementRegister->GetAttachedFrameNodeById(INSPECTOR_ID_NEW, true), node);
    node->MarkNodeFree();
    ASSERT_TRUE(node->IsFree());

    /**
     * @tc.steps: step2. set the same inspector id again and attach the node
     * @tc.expected: only the registration check is deferred and the registration of the inspector id is kept
     */
    SetInspectorIdMultiThread(AceType::RawPtr(node), INSPECTOR_ID_NEW);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    AttachToMainTree(node);
    EXPECT_EQ(elementRegister->GetAttachedFrameNodeById(INSPECTOR_ID_NEW, true), node);
}

/**
 * @tc.name: SetOnAreaChangedMultiThread001
 * @tc.desc: Test SetOnAreaChangedMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnAreaChangedMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an area change callback on a null node
     * @tc.expected: the prepared node keeps no callback and no deferred task
     */
    auto node = CreateFreeSafeNode("area", 60145);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    SetOnAreaChangedMultiThread(nullptr, [](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {});
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(eventHub->HasOnAreaChanged());

    /**
     * @tc.steps: step2. set the area change callback on the prepared node
     * @tc.expected: the callback is set at once and is kept once the node is attached
     */
    SetOnAreaChangedMultiThread(
        AceType::RawPtr(node), [](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {});
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
}

/**
 * @tc.name: SetOnAreaChangedMultiThread002
 * @tc.desc: Test SetOnAreaChangedMultiThread sets the callback at once and defers the registration.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnAreaChangedMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an area change callback on a free node
     * @tc.expected: the callback is set at once without a min interval, one task is deferred
     */
    auto node = CreateFreeSafeNode("area", 60112);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_FALSE(eventHub->HasOnAreaChanged());
    SetOnAreaChangedMultiThread(
        AceType::RawPtr(node), [](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {});
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
    EXPECT_EQ(node->onAreaChangeMinInterval_, 0);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the deferred task is consumed and the callback is kept
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
}

/**
 * @tc.name: SetOnAreaChangedWithIntervalMultiThread001
 * @tc.desc: Test SetOnAreaChangedWithIntervalMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnAreaChangedWithIntervalMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an area change callback with a min interval on a null node
     * @tc.expected: the prepared node keeps no callback and no interval
     */
    auto node = CreateFreeSafeNode("areaInterval", 60146);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    constexpr int32_t minInterval = 500;
    SetOnAreaChangedWithIntervalMultiThread(
        nullptr, [](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {}, minInterval);
    EXPECT_FALSE(eventHub->HasOnAreaChanged());
    EXPECT_EQ(node->onAreaChangeMinInterval_, 0);

    /**
     * @tc.steps: step2. set the area change callback on the prepared node
     * @tc.expected: the callback is set with the interval and is kept once the node is attached
     */
    SetOnAreaChangedWithIntervalMultiThread(
        AceType::RawPtr(node), [](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {}, minInterval);
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
    EXPECT_EQ(node->onAreaChangeMinInterval_, static_cast<uint32_t>(minInterval));
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
}

/**
 * @tc.name: SetOnAreaChangedWithIntervalMultiThread002
 * @tc.desc: Test SetOnAreaChangedWithIntervalMultiThread uses the given interval.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnAreaChangedWithIntervalMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an area change callback with a min interval on a free node
     * @tc.expected: the callback is set with the interval, the registration is deferred
     */
    auto node = CreateFreeSafeNode("areaInterval", 60113);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_FALSE(eventHub->HasOnAreaChanged());
    constexpr int32_t minInterval = 500;
    SetOnAreaChangedWithIntervalMultiThread(
        AceType::RawPtr(node), [](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {}, minInterval);
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
    EXPECT_EQ(node->onAreaChangeMinInterval_, static_cast<uint32_t>(minInterval));
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the callback and its interval are kept
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
    EXPECT_EQ(node->onAreaChangeMinInterval_, static_cast<uint32_t>(minInterval));
}

/**
 * @tc.name: SetOnAreaChangedWithIntervalMultiThread003
 * @tc.desc: Test SetOnAreaChangedWithIntervalMultiThread uses the default interval for a negative one.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnAreaChangedWithIntervalMultiThread003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an area change callback with a negative min interval on a free node
     * @tc.expected: the callback is set with the default interval
     */
    auto node = CreateFreeSafeNode("areaInterval", 60114);
    ASSERT_TRUE(node->IsFree());
    SetOnAreaChangedWithIntervalMultiThread(
        AceType::RawPtr(node), [](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {}, -1);
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
    EXPECT_EQ(node->onAreaChangeMinInterval_, static_cast<uint32_t>(DEFAULT_AREA_CHANGE_INTERVAL));
}

/**
 * @tc.name: SetOnVisibleChangeMultiThread001
 * @tc.desc: Test SetOnVisibleChangeMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnVisibleChangeMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a visible change callback on a null node
     * @tc.expected: the prepared node keeps no callback and no deferred task
     */
    auto node = CreateFreeSafeNode("visible", 60147);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    SetOnVisibleChangeMultiThread(nullptr, [](bool, double) {}, VISIBLE_RATIOS);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(eventHub->HasVisibleAreaCallback(true));

    /**
     * @tc.steps: step2. set the visible change callback on the prepared node
     * @tc.expected: the registration is deferred until the node is attached, nothing is set before
     */
    SetOnVisibleChangeMultiThread(AceType::RawPtr(node), [](bool, double) {}, VISIBLE_RATIOS);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_FALSE(eventHub->HasVisibleAreaCallback(true));
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
}

/**
 * @tc.name: SetOnVisibleChangeMultiThread002
 * @tc.desc: Test SetOnVisibleChangeMultiThread defers the registration of a free node only.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnVisibleChangeMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a visible change callback on a free node
     * @tc.expected: one task is deferred, nothing is set on the node yet
     */
    auto node = CreateFreeSafeNode("visible", 60115);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    SetOnVisibleChangeMultiThread(AceType::RawPtr(node), [](bool, double) {}, VISIBLE_RATIOS);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_FALSE(eventHub->HasVisibleAreaCallback(true));

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the deferred task is consumed
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);

    /**
     * @tc.steps: step3. set the visible change callback on the attached node again
     * @tc.expected: nothing is deferred for a node which is not free any more
     */
    SetOnVisibleChangeMultiThread(AceType::RawPtr(node), [](bool, double) {}, VISIBLE_RATIOS);
    EXPECT_FALSE(node->IsFree());
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
}

/**
 * @tc.name: SetOnVisibleAreaApproximateChangeMultiThread001
 * @tc.desc: Test SetOnVisibleAreaApproximateChangeMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnVisibleAreaApproximateChangeMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an approximate visible change callback on a null node
     * @tc.expected: the prepared node keeps no callback and no deferred task
     */
    auto node = CreateFreeSafeNode("visibleApproximate", 60148);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    constexpr int32_t expectedUpdateInterval = 500;
    SetOnVisibleAreaApproximateChangeMultiThread(nullptr, [](bool, double) {}, VISIBLE_RATIOS, expectedUpdateInterval);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(eventHub->GetThrottledVisibleAreaCallback().callback);

    /**
     * @tc.steps: step2. set the callback on the prepared node
     * @tc.expected: the node holds the throttled callback once it is attached
     */
    SetOnVisibleAreaApproximateChangeMultiThread(
        AceType::RawPtr(node), [](bool, double) {}, VISIBLE_RATIOS, expectedUpdateInterval);
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_TRUE(eventHub->GetThrottledVisibleAreaCallback().callback);
    EXPECT_EQ(eventHub->GetThrottledVisibleAreaCallback().period, static_cast<uint32_t>(expectedUpdateInterval));
}

/**
 * @tc.name: SetOnVisibleAreaApproximateChangeMultiThread002
 * @tc.desc: Test SetOnVisibleAreaApproximateChangeMultiThread uses the expected update interval.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnVisibleAreaApproximateChangeMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an approximate visible change callback on a free node
     * @tc.expected: the node holds no callback yet, one task is deferred
     */
    auto node = CreateFreeSafeNode("visibleApproximate", 60116);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    constexpr int32_t expectedUpdateInterval = 500;
    SetOnVisibleAreaApproximateChangeMultiThread(
        AceType::RawPtr(node), [](bool, double) {}, VISIBLE_RATIOS, expectedUpdateInterval);
    EXPECT_FALSE(eventHub->GetThrottledVisibleAreaCallback().callback);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the node holds the throttled callback with the expected interval and the ratios
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    const auto& callback = eventHub->GetThrottledVisibleAreaCallback();
    EXPECT_TRUE(callback.callback);
    EXPECT_FALSE(callback.isCurrentVisible);
    EXPECT_EQ(callback.period, static_cast<uint32_t>(expectedUpdateInterval));
    EXPECT_EQ(eventHub->GetThrottledVisibleAreaRatios(), VISIBLE_RATIOS);
}

/**
 * @tc.name: SetOnVisibleAreaApproximateChangeMultiThread003
 * @tc.desc: Test SetOnVisibleAreaApproximateChangeMultiThread raises a too small interval to the minimum one.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetOnVisibleAreaApproximateChangeMultiThread003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an approximate visible change callback with a too small interval
     * @tc.expected: the minimum update interval is used
     */
    auto node = CreateFreeSafeNode("visibleApproximate", 60117);
    ASSERT_TRUE(node->IsFree());
    constexpr int32_t tooSmallInterval = 50;
    SetOnVisibleAreaApproximateChangeMultiThread(
        AceType::RawPtr(node), [](bool, double) {}, VISIBLE_RATIOS, tooSmallInterval);
    AttachToMainTree(node);
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_EQ(eventHub->GetThrottledVisibleAreaCallback().period, MIN_APPROXIMATE_UPDATE_INTERVAL);
}

/**
 * @tc.name: ResetAreaChangedMultiThread001
 * @tc.desc: Test ResetAreaChangedMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, ResetAreaChangedMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set an area change callback on a node, then reset the area change callback of a null node
     * @tc.expected: the callback of the node is kept
     */
    auto node = CreateFreeSafeNode("areaReset", 60149);
    ASSERT_TRUE(node->IsFree());
    SetOnAreaChangedMultiThread(
        AceType::RawPtr(node), [](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {});
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    ASSERT_TRUE(eventHub->HasOnAreaChanged());
    ResetAreaChangedMultiThread(nullptr);
    EXPECT_TRUE(eventHub->HasOnAreaChanged());
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
}

/**
 * @tc.name: ResetAreaChangedMultiThread002
 * @tc.desc: Test ResetAreaChangedMultiThread removes the area change callback after the node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, ResetAreaChangedMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set then reset an area change callback on a free node
     * @tc.expected: both operations are deferred
     */
    auto node = CreateFreeSafeNode("areaReset", 60118);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    constexpr int32_t minInterval = 500;
    SetOnAreaChangedWithIntervalMultiThread(
        AceType::RawPtr(node), [](const RectF&, const OffsetF&, const RectF&, const OffsetF&) {}, minInterval);
    ASSERT_TRUE(eventHub->HasOnAreaChanged());
    ResetAreaChangedMultiThread(AceType::RawPtr(node));
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 2);

    /**
     * @tc.steps: step2. attach the node so the deferred tasks run
     * @tc.expected: the callback and its interval are cleared
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(eventHub->HasOnAreaChanged());
    EXPECT_EQ(node->onAreaChangeMinInterval_, 0);
}

/**
 * @tc.name: ResetVisibleChangeMultiThread001
 * @tc.desc: Test ResetVisibleChangeMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, ResetVisibleChangeMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a visible change callback on a node, then reset the visible callback of a null node
     * @tc.expected: the callback of the node is kept
     */
    auto node = CreateFreeSafeNode("visibleReset", 60150);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    SetVisibleCallbackOnNode(node);
    ASSERT_TRUE(eventHub->HasVisibleAreaCallback(true));
    ResetVisibleChangeMultiThread(nullptr);
    EXPECT_TRUE(eventHub->HasVisibleAreaCallback(true));
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
}

/**
 * @tc.name: ResetVisibleChangeMultiThread002
 * @tc.desc: Test ResetVisibleChangeMultiThread removes the visible callback after the node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, ResetVisibleChangeMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. give a visible change callback to a free node, then reset it
     * @tc.expected: the reset is deferred, the callback is kept until the node is attached
     */
    auto node = CreateFreeSafeNode("visibleReset", 60119);
    ASSERT_TRUE(node->IsFree());
    auto eventHub = node->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    SetVisibleCallbackOnNode(node);
    ASSERT_TRUE(eventHub->HasVisibleAreaCallback(true));
    ResetVisibleChangeMultiThread(AceType::RawPtr(node));
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_TRUE(eventHub->HasVisibleAreaCallback(true));

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the callback is cleared
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(eventHub->HasVisibleAreaCallback(true));
}

/**
 * @tc.name: SetNeedFocusMultiThread001
 * @tc.desc: Test SetNeedFocusMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetNeedFocusMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. request and drop focus for a null node
     * @tc.expected: the prepared node keeps no deferred task and gets no focus hub
     */
    auto node = CreateFreeSafeNode("focus", 60151);
    ASSERT_TRUE(node->IsFree());
    SetNeedFocusMultiThread(nullptr, true);
    SetNeedFocusMultiThread(nullptr, false);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    AttachToMainTree(node);
    EXPECT_EQ(node->GetFocusHub(), nullptr);

    /**
     * @tc.steps: step2. request focus for a node which is free again
     * @tc.expected: the focus hub of the node is created by the deferred task
     */
    node->MarkNodeFree();
    ASSERT_TRUE(node->IsFree());
    SetNeedFocusMultiThread(AceType::RawPtr(node), true);
    AttachToMainTree(node);
    EXPECT_NE(node->GetFocusHub(), nullptr);
}

/**
 * @tc.name: SetNeedFocusMultiThread002
 * @tc.desc: Test SetNeedFocusMultiThread requests focus only after the free node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetNeedFocusMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. request focus for a free node
     * @tc.expected: the focus request is deferred, the node gets no focus hub yet
     */
    auto node = CreateFreeSafeNode("focus", 60120);
    ASSERT_TRUE(node->IsFree());
    EXPECT_EQ(node->GetFocusHub(), nullptr);
    SetNeedFocusMultiThread(AceType::RawPtr(node), true);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_EQ(node->GetFocusHub(), nullptr);

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the focus hub of the node is created and the node is not focused yet
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    auto focusHub = node->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    EXPECT_FALSE(focusHub->IsCurrentFocus());
}

/**
 * @tc.name: SetNeedFocusMultiThread003
 * @tc.desc: Test SetNeedFocusMultiThread drops the focus request of a node without attached context.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetNeedFocusMultiThread003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. drop focus for a free node which has no attached context
     * @tc.expected: the deferred task is consumed without focusing the node
     */
    auto node = CreateFreeSafeNode("focus", 60121);
    ASSERT_TRUE(node->IsFree());
    SetNeedFocusMultiThread(AceType::RawPtr(node), false);
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_EQ(node->GetAttachedContext(), nullptr);
    EXPECT_NE(node->GetFocusHub(), nullptr);
    EXPECT_FALSE(node->GetFocusHub()->IsCurrentFocus());
}

/**
 * @tc.name: SetNeedFocusMultiThread004
 * @tc.desc: Test SetNeedFocusMultiThread drops focus to the view root of the attached context.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetNeedFocusMultiThread004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. drop focus for a free node attached to a context
     * @tc.expected: the deferred task is consumed without focusing the node
     */
    auto node = CreateFreeSafeNode("focus", 60122);
    ASSERT_TRUE(node->IsFree());
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    node->AttachContext(AceType::RawPtr(pipeline));
    ASSERT_NE(node->GetAttachedContext(), nullptr);
    SetNeedFocusMultiThread(AceType::RawPtr(node), false);
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_NE(node->GetFocusHub(), nullptr);
    EXPECT_FALSE(node->GetFocusHub()->IsCurrentFocus());
}

/**
 * @tc.name: SetBackgroundEffectMultiThread001
 * @tc.desc: Test SetBackgroundEffectMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetBackgroundEffectMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a background effect on a null node
     * @tc.expected: the prepared node keeps no deferred task and no effect
     */
    auto node = CreateFreeSafeNode("effect", 60152);
    ASSERT_TRUE(node->IsFree());
    EffectOption effectOption;
    effectOption.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    g_isConfigChangePerform = false;
    SetBackgroundEffectMultiThread(nullptr, effectOption, SysOptions());
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(node->GetRenderContext()->GetBackgroundEffect().has_value());

    /**
     * @tc.steps: step2. set the background effect on the prepared node
     * @tc.expected: the effect is applied once the node is attached
     */
    SetBackgroundEffectMultiThread(AceType::RawPtr(node), effectOption, SysOptions());
    AttachToMainTree(node);
    ASSERT_TRUE(node->GetRenderContext()->GetBackgroundEffect().has_value());
    EXPECT_EQ(node->GetRenderContext()->GetBackgroundEffect().value().policy,
        BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE);
}

/**
 * @tc.name: SetBackgroundEffectMultiThread002
 * @tc.desc: Test SetBackgroundEffectMultiThread applies the effect after the free node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetBackgroundEffectMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a background effect on a free node
     * @tc.expected: the effect is not applied yet
     */
    auto node = CreateFreeSafeNode("effect", 60123);
    ASSERT_TRUE(node->IsFree());
    EffectOption effectOption;
    effectOption.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    g_isConfigChangePerform = false;
    SetBackgroundEffectMultiThread(AceType::RawPtr(node), effectOption, SysOptions());
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_FALSE(node->GetRenderContext()->GetBackgroundEffect().has_value());

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the effect is applied with its window active state policy
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    ASSERT_TRUE(node->GetRenderContext()->GetBackgroundEffect().has_value());
    EXPECT_EQ(node->GetRenderContext()->GetBackgroundEffect().value().policy,
        BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE);
}

/**
 * @tc.name: SetBackgroundEffectMultiThread003
 * @tc.desc: Test SetBackgroundEffectMultiThread applies an effect which does not follow the window state.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetBackgroundEffectMultiThread003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a default background effect on a free node
     * @tc.expected: the effect is not applied yet
     */
    auto node = CreateFreeSafeNode("effect", 60124);
    ASSERT_TRUE(node->IsFree());
    g_isConfigChangePerform = false;
    SetBackgroundEffectMultiThread(AceType::RawPtr(node), EffectOption(), SysOptions());
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_FALSE(node->GetRenderContext()->GetBackgroundEffect().has_value());

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the effect is applied with the default policy
     */
    AttachToMainTree(node);
    ASSERT_TRUE(node->GetRenderContext()->GetBackgroundEffect().has_value());
    EXPECT_NE(node->GetRenderContext()->GetBackgroundEffect().value().policy,
        BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE);
}

/**
 * @tc.name: SetBackgroundEffectMultiThread004
 * @tc.desc: Test SetBackgroundEffectMultiThread reloads the effect resource on configuration change.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetBackgroundEffectMultiThread004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a background effect on a free node while configuration change is performing
     * @tc.expected: no resource is recorded before the node is attached
     */
    auto node = CreateFreeSafeNode("effect", 60125);
    ASSERT_TRUE(node->IsFree());
    auto pattern = node->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = true;
    SetBackgroundEffectMultiThread(AceType::RawPtr(node), EffectOption(), SysOptions());
    EXPECT_EQ(node->pattern_->resourceMgr_, nullptr);

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the background effect resource is recorded and the effect is applied
     */
    AttachToMainTree(node);
    auto& updater = node->pattern_->resourceMgr_->resMap_["backgroundEffect"];
    ASSERT_TRUE(updater.updateFunc);
    EXPECT_TRUE(node->GetRenderContext()->GetBackgroundEffect().has_value());

    /**
     * @tc.steps: step3. clear the effect, then run the registered reload function
     * @tc.expected: the background effect is applied again
     */
    node->GetRenderContext()->UpdateBackgroundEffect(std::nullopt);
    ASSERT_FALSE(node->GetRenderContext()->GetBackgroundEffect().has_value());
    updater.updateFunc(updater.obj);
    EXPECT_TRUE(node->GetRenderContext()->GetBackgroundEffect().has_value());
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: SetClickEffectLevelMultiThread001
 * @tc.desc: Test SetClickEffectLevelMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetClickEffectLevelMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a click effect on a null node
     * @tc.expected: the prepared node keeps no deferred task and no click effect
     */
    auto node = CreateFreeSafeNode("click", 60153);
    ASSERT_TRUE(node->IsFree());
    SetClickEffectLevelMultiThread(nullptr, ClickEffectLevel::MIDDLE, CLICK_SCALE);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(node->GetRenderContext()->HasClickEffectLevel());

    /**
     * @tc.steps: step2. set the click effect on the prepared node
     * @tc.expected: the click effect is applied once the node is attached
     */
    SetClickEffectLevelMultiThread(AceType::RawPtr(node), ClickEffectLevel::MIDDLE, CLICK_SCALE);
    AttachToMainTree(node);
    ASSERT_TRUE(node->GetRenderContext()->HasClickEffectLevel());
    EXPECT_EQ(node->GetRenderContext()->GetClickEffectLevel().value().level, ClickEffectLevel::MIDDLE);
}

/**
 * @tc.name: SetClickEffectLevelMultiThread002
 * @tc.desc: Test SetClickEffectLevelMultiThread applies the click effect after the free node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetClickEffectLevelMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a click effect on a free node
     * @tc.expected: the click effect is not applied yet
     */
    auto node = CreateFreeSafeNode("click", 60126);
    ASSERT_TRUE(node->IsFree());
    ClickEffectInfo clickEffectInfo;
    clickEffectInfo.level = ClickEffectLevel::MIDDLE;
    clickEffectInfo.scaleNumber = CLICK_SCALE;
    SetClickEffectLevelMultiThread(AceType::RawPtr(node), clickEffectInfo.level, clickEffectInfo.scaleNumber);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_FALSE(node->GetRenderContext()->HasClickEffectLevel());

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the click effect is applied with the given level and scale
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    ASSERT_TRUE(node->GetRenderContext()->HasClickEffectLevel());
    EXPECT_EQ(node->GetRenderContext()->GetClickEffectLevel().value(), clickEffectInfo);
}

/**
 * @tc.name: SetUseEffectMultiThread001
 * @tc.desc: Test SetUseEffectMultiThread ignores a null node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetUseEffectMultiThread001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set effects on a null node
     * @tc.expected: the prepared node keeps no deferred task and no effect
     */
    auto node = CreateFreeSafeNode("useEffect", 60154);
    ASSERT_TRUE(node->IsFree());
    SetUseEffectMultiThread(nullptr, true, EffectType::WINDOW_EFFECT);
    SetUseEffectMultiThread(nullptr, false, EffectType::DEFAULT);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(node->GetRenderContext()->HasUseEffect());

    /**
     * @tc.steps: step2. set a window effect on the prepared node
     * @tc.expected: the effect is applied once the node is attached
     */
    SetUseEffectMultiThread(AceType::RawPtr(node), true, EffectType::WINDOW_EFFECT);
    AttachToMainTree(node);
    ASSERT_TRUE(node->GetRenderContext()->GetUseEffect().has_value());
    EXPECT_TRUE(node->GetRenderContext()->GetUseEffect().value());
    EXPECT_EQ(node->GetRenderContext()->GetUseEffectType().value(), EffectType::WINDOW_EFFECT);
}

/**
 * @tc.name: SetUseEffectMultiThread002
 * @tc.desc: Test SetUseEffectMultiThread applies a window effect after the free node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetUseEffectMultiThread002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set a window effect on a free node
     * @tc.expected: the effect is not applied yet
     */
    auto node = CreateFreeSafeNode("useEffect", 60127);
    ASSERT_TRUE(node->IsFree());
    SetUseEffectMultiThread(AceType::RawPtr(node), true, EffectType::WINDOW_EFFECT);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_FALSE(node->GetRenderContext()->HasUseEffect());

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the effect is enabled with the window effect type
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    ASSERT_TRUE(node->GetRenderContext()->GetUseEffect().has_value());
    EXPECT_TRUE(node->GetRenderContext()->GetUseEffect().value());
    EXPECT_EQ(node->GetRenderContext()->GetUseEffectType().value(), EffectType::WINDOW_EFFECT);
}

/**
 * @tc.name: SetUseEffectMultiThread003
 * @tc.desc: Test SetUseEffectMultiThread disables the effect after the free node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, SetUseEffectMultiThread003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. disable the effect of a free node
     * @tc.expected: nothing is applied yet
     */
    auto node = CreateFreeSafeNode("useEffect", 60128);
    ASSERT_TRUE(node->IsFree());
    SetUseEffectMultiThread(AceType::RawPtr(node), false, EffectType::WINDOW_EFFECT);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 1);
    EXPECT_FALSE(node->GetRenderContext()->HasUseEffect());

    /**
     * @tc.steps: step2. attach the node so the deferred task runs
     * @tc.expected: the effect is disabled
     */
    AttachToMainTree(node);
    EXPECT_EQ(node->afterAttachMainTreeTasks_.size(), 0);
    ASSERT_TRUE(node->GetRenderContext()->GetUseEffect().has_value());
    EXPECT_FALSE(node->GetRenderContext()->GetUseEffect().value());
}

/**
 * @tc.name: MultithreadSetterOnAttachedNode001
 * @tc.desc: Test multithread setters do nothing on nodes which are not free.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractMultithreadTestNg, MultithreadSetterOnAttachedNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call a multithread setter on a node which is not thread safe
     * @tc.expected: no task is deferred and no click effect is applied
     */
    auto attachedNode = FrameNode::CreateFrameNode("attached", 60129, AceType::MakeRefPtr<Pattern>());
    ASSERT_FALSE(attachedNode->IsFree());
    SetClickEffectLevelMultiThread(AceType::RawPtr(attachedNode), ClickEffectLevel::MIDDLE, CLICK_SCALE);
    EXPECT_EQ(attachedNode->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(attachedNode->GetRenderContext()->HasClickEffectLevel());

    /**
     * @tc.steps: step2. call a multithread setter on a thread safe node which is already attached
     * @tc.expected: no task is deferred and no click effect is applied
     */
    auto freeNode = CreateFreeSafeNode("attachedSafe", 60130);
    ASSERT_TRUE(freeNode->IsFree());
    AttachToMainTree(freeNode);
    ASSERT_FALSE(freeNode->IsFree());
    SetClickEffectLevelMultiThread(AceType::RawPtr(freeNode), ClickEffectLevel::MIDDLE, CLICK_SCALE);
    EXPECT_EQ(freeNode->afterAttachMainTreeTasks_.size(), 0);
    EXPECT_FALSE(freeNode->GetRenderContext()->HasClickEffectLevel());
}
} // namespace OHOS::Ace::NG
