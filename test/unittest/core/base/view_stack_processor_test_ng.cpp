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
#include "gtest/gtest.h"

#define protected public
#define private public

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/common/properties/state_attributes.h"
#include "core/components_ng/base/group_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/root/root_pattern.h"
#include "core/components_ng/syntax/for_each_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr char TAG_ROOT[] = "root";
constexpr char TAG_CHILD[] = "child";
const auto MOCK_PATTERN_ROOT = AceType::MakeRefPtr<Pattern>();
const auto MOCK_PATTERN_CHILD = AceType::MakeRefPtr<Pattern>();
const auto PATTERN_ROOT = AceType::MakeRefPtr<Pattern>();
const auto FRAME_NODE_ROOT = FrameNode::CreateFrameNode(TAG_ROOT, 1, MOCK_PATTERN_ROOT, true);
const auto FRAME_NODE_CHILD = FrameNode::CreateFrameNode(TAG_CHILD, 2, MOCK_PATTERN_ROOT, false);
}; // namespace

class ViewStackProcessorTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
        MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
        MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
    }
    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

/**
 * @tc.name: ViewStackProcessorTestNg001
 * @tc.desc: Test the operation of view stack processor
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push isCustomView = false
     * @tc.expected: removeSilently_ is false
     */
    bool customViews[2] = { true, false };
    for (int i = 0; i < 2; ++i) {
        ViewStackProcessor::GetInstance()->Push(FRAME_NODE_ROOT, customViews[i]);
        auto node = ViewStackProcessor::GetInstance()->Finish();
        EXPECT_FALSE(node->removeSilently_);
    }
}

/**
 * @tc.name: ViewStackProcessorTestNg002
 * @tc.desc: Test the operation of view stack processor
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push childFrameNode
     * @tc.expected: mainFrameNode's tag is child
     */
    ViewStackProcessor::GetInstance()->Push(FRAME_NODE_CHILD);
    ViewStackProcessor::GetInstance()->Push(FRAME_NODE_ROOT);
    ViewStackProcessor::GetInstance()->ImplicitPopBeforeContinue();
    auto topFrameNodeOne = ViewStackProcessor::GetInstance()->GetMainElementNode();
    EXPECT_EQ(strcmp(topFrameNodeOne->GetTag().c_str(), TAG_CHILD), 0);
    /**
     * @tc.steps: step2. ImplicitPopBeforeContinue
     * @tc.expected: mainFrameNode's tag is child
     */
    ViewStackProcessor::GetInstance()->ImplicitPopBeforeContinue();
    auto topFrameNodeTwo = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_EQ(strcmp(topFrameNodeTwo->GetTag().c_str(), TAG_CHILD), 0);
}

/**
 * @tc.name: ViewStackProcessorTestNg003
 * @tc.desc: Test the operation of view stack processor
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. ImplicitPopBeforeContinue
     * @tc.expected: frameNode's isMeasureBoundary_ is false
     */
    ViewStackProcessor::GetInstance()->Push(FRAME_NODE_ROOT);
    ViewStackProcessor::GetInstance()->FlushImplicitAnimation();
    FRAME_NODE_ROOT->onMainTree_ = true;
    ViewStackProcessor::GetInstance()->FlushImplicitAnimation();
    ViewStackProcessor::GetInstance()->FlushRerenderTask();
    ViewStackProcessor::GetInstance()->Push(FRAME_NODE_ROOT);
    ViewStackProcessor::GetInstance()->FlushRerenderTask();
    ViewStackProcessor::GetInstance()->FlushRerenderTask();
    EXPECT_FALSE(FRAME_NODE_ROOT->isMeasureBoundary_);
}

/**
 * @tc.name: ViewStackProcessorTestNg004
 * @tc.desc: Test the operation of view stack processor
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. push key one and two
     * @tc.expected: GetKey is "one_two"
     */
    const std::string keyOne("one");
    const std::string keyTwo("two");
    ViewStackProcessor::GetInstance()->PushKey(keyOne);
    ViewStackProcessor::GetInstance()->PushKey(keyTwo);
    EXPECT_EQ(strcmp(ViewStackProcessor::GetInstance()->GetKey().c_str(), "one_two"), 0);
    /**
     * @tc.steps: step2. pop key one and two
     * @tc.expected: GetKey is ""
     */
    ViewStackProcessor::GetInstance()->PopKey();
    ViewStackProcessor::GetInstance()->PopKey();
    EXPECT_EQ(strcmp(ViewStackProcessor::GetInstance()->GetKey().c_str(), ""), 0);
    ViewStackProcessor::GetInstance()->ProcessViewId("three");
    EXPECT_EQ(strcmp(ViewStackProcessor::GetInstance()->GetKey().c_str(), ""), 0);
    /**
     * @tc.steps: step3. push a empty key and do pop key
     * @tc.expected: GetKey is ""
     */
    ViewStackProcessor::GetInstance()->PushKey("");
    ViewStackProcessor::GetInstance()->PopKey();
    EXPECT_EQ(strcmp(ViewStackProcessor::GetInstance()->GetKey().c_str(), ""), 0);
    /**
     * @tc.steps: step4. create ScopedViewStackProcessor
     * @tc.expected: not nullptr
     */
    auto scoped = std::make_shared<ScopedViewStackProcessor>();
    EXPECT_NE(scoped->instance_, nullptr);
    scoped = nullptr;
}

/**
 * @tc.name: ViewStackProcessorTestNg005
 * @tc.desc: Test the SetVisualState and GetVisualState in view stack processor
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get instance and set different states and show result
     * @tc.expected: GetVisualState value meeting expectations.
     */
    auto instance = ViewStackProcessor::GetInstance();
    instance->SetVisualState(VisualState::DISABLED);
    EXPECT_EQ(instance->GetVisualState(), 4);
    instance->SetVisualState(VisualState::FOCUSED);
    EXPECT_EQ(instance->GetVisualState(), 2);
    instance->SetVisualState(VisualState::PRESSED);
    EXPECT_EQ(instance->GetVisualState(), 1);
    instance->SetVisualState(VisualState::NORMAL);
    EXPECT_EQ(instance->GetVisualState(), 0);
    instance->SetVisualState(VisualState::HOVER);
    EXPECT_EQ(instance->GetVisualState(), 16);
    /**
     * @tc.steps: step2. clear visual state
     * @tc.expected: IsCurrentVisualStateProcess meeting expectations.
     */
    EXPECT_FALSE(instance->IsCurrentVisualStateProcess());
    instance->ClearVisualState();
    EXPECT_TRUE(instance->IsCurrentVisualStateProcess());
}

/**
 * @tc.name: ViewStackProcessorTestNg006
 * @tc.desc: Test the Push and PopContainer in view stack processor
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Get instance and try PopContainer
     * @tc.expected: actually nothing happened because elementsStack no value.
     */
    auto instance = ViewStackProcessor::GetInstance();
    instance->PopContainer();
    EXPECT_EQ(instance->elementsStack_.size(), 0);
    /**
     * @tc.steps: step2. Create some node
     */
    auto pipe = MockPipelineContext::GetCurrent();
    const auto root = FrameNode::CreateFrameNode(TAG_CHILD, 0, AceType::MakeRefPtr<RootPattern>(), true);
    const auto child = FrameNode::CreateFrameNode(TAG_CHILD, 3, AceType::MakeRefPtr<RootPattern>(), true);
    const auto child2 = FrameNode::CreateFrameNode(TAG_CHILD, 4, AceType::MakeRefPtr<Pattern>(), true);
    root->context_ = AceType::RawPtr(pipe);
    child->context_ = AceType::RawPtr(pipe);
    child2->context_ = AceType::RawPtr(pipe);
    /**
     * @tc.steps: step3. Push root into container
     * @tc.expected: Pop failed elementsStack_ size still 1.
     */
    instance->Push(root);
    instance->PopContainer();
    EXPECT_EQ(instance->elementsStack_.size(), 1);
    /**
     * @tc.steps: step4. pop root and put FRAME_NODE_ROOT into container
     * @tc.expected: Pop failed elementsStack_ size still 1.
     */
    FRAME_NODE_ROOT->context_ = AceType::RawPtr(pipe);
    instance->elementsStack_.pop();
    instance->Push(FRAME_NODE_ROOT);
    instance->PopContainer();
    EXPECT_EQ(instance->elementsStack_.size(), 1);
    /**
     * @tc.steps: step5. push child2 and child into instance
     * @tc.expected: Pop success elementsStack_ size residue 1.
     */
    instance->Push(child2);
    instance->Push(child);
    instance->ImplicitPopBeforeContinue();
    EXPECT_EQ(instance->elementsStack_.size(), 2);
    instance->PopContainer();
    EXPECT_EQ(instance->elementsStack_.size(), 1);
    /**
     * @tc.steps: step6. push child2 again
     * @tc.expected: Pop success elementsStack_ size residue 1.
     */
    instance->Push(child2);
    instance->PopContainer();
    EXPECT_EQ(instance->elementsStack_.size(), 1);
}

/**
 * @tc.name: ViewStackProcessorTestNg007
 * @tc.desc: Test the operation of view stack processor
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. clear PrebuildCompCmds.
     */
    auto& prebuildComponentCmds = ViewStackProcessor::GetInstance()->GetPrebuildComponentCmds();
    while (!prebuildComponentCmds.empty()) {
        prebuildComponentCmds.pop();
    }
    /**
     * @tc.steps: step2. PushPrebuildCompCmd.
     * @tc.expected: PrebuildCompCmds is not empty.
     */
    ViewStackProcessor::GetInstance()->PushPrebuildCompCmd();
    EXPECT_FALSE(ViewStackProcessor::GetInstance()->GetPrebuildComponentCmds().empty());
    /**
     * @tc.steps: step3. pop PrebuildCompCmd.
     * @tc.expected: PrebuildCompCmds is empty.
     */
    if (!prebuildComponentCmds.empty()) {
        prebuildComponentCmds.pop();
    }
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetPrebuildComponentCmds().empty());
}

/**
 * @tc.name: ViewStackProcessorTestNg008
 * @tc.desc: Test GetOrCreateMainFrameNodeFocusHub and GetMainFrameNodeFocusHub
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg008, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    while (!instance->elementsStack_.empty()) {
        instance->elementsStack_.pop();
    }
    auto focusHub = instance->GetOrCreateMainFrameNodeFocusHub();
    EXPECT_EQ(focusHub, nullptr);
    auto focusHub2 = instance->GetMainFrameNodeFocusHub();
    EXPECT_EQ(focusHub2, nullptr);
    instance->Push(FRAME_NODE_ROOT);
    auto focusHub3 = instance->GetMainFrameNodeFocusHub();
    EXPECT_EQ(focusHub3, nullptr);
    instance->Finish();
}

/**
 * @tc.name: ViewStackProcessorTestNg009
 * @tc.desc: Test Push with null element and PushPtr
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg009, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    size_t stackSize = instance->elementsStack_.size();
    instance->Push(nullptr);
    EXPECT_EQ(instance->elementsStack_.size(), stackSize);
    instance->PushPtr(0);
    EXPECT_EQ(instance->elementsStack_.size(), stackSize);
    auto pipe = MockPipelineContext::GetCurrent();
    auto node = FrameNode::CreateFrameNode("pushptr", 10, AceType::MakeRefPtr<Pattern>(), true);
    node->context_ = AceType::RawPtr(pipe);
    instance->PushPtr(reinterpret_cast<int64_t>(AceType::RawPtr(node)));
    EXPECT_EQ(instance->elementsStack_.size(), stackSize + 1);
    instance->Finish();
}

/**
 * @tc.name: ViewStackProcessorTestNg010
 * @tc.desc: Test FlushImplicitAnimation with empty stack
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg010, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    while (!instance->elementsStack_.empty()) {
        instance->elementsStack_.pop();
    }
    size_t stackSize = instance->elementsStack_.size();
    instance->FlushImplicitAnimation();
    EXPECT_EQ(instance->elementsStack_.size(), stackSize);
}

/**
 * @tc.name: ViewStackProcessorTestNg011
 * @tc.desc: Test SetVisualState SELECTED and with non-null eventHub
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg011, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    while (!instance->elementsStack_.empty()) {
        instance->elementsStack_.pop();
    }
    instance->SetVisualState(VisualState::SELECTED);
    EXPECT_EQ(instance->GetVisualState(), 8);
    instance->Push(FRAME_NODE_ROOT);
    instance->SetVisualState(VisualState::NORMAL);
    EXPECT_EQ(instance->GetVisualState(), 0);
    instance->ClearVisualState();
    instance->Finish();
}

/**
 * @tc.name: ViewStackProcessorTestNg012
 * @tc.desc: Test IsCurrentVisualStateProcess with non-null eventHub
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg012, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    while (!instance->elementsStack_.empty()) {
        instance->elementsStack_.pop();
    }
    instance->Push(FRAME_NODE_ROOT);
    instance->SetVisualState(VisualState::NORMAL);
    bool result = instance->IsCurrentVisualStateProcess();
    EXPECT_TRUE(result);
    instance->ClearVisualState();
    instance->Finish();
}

/**
 * @tc.name: ViewStackProcessorTestNg013
 * @tc.desc: Test StartGetAccessRecordingFor and StopGetAccessRecording with containerId set
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg013, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    instance->SetRebuildContainerId(100);
    instance->StartGetAccessRecordingFor(200);
    EXPECT_EQ(instance->accountGetAccessToNodeId_, 200);
    instance->StopGetAccessRecording();
    EXPECT_EQ(instance->accountGetAccessToNodeId_, ElementRegister::UndefinedElementId);
    EXPECT_EQ(instance->restoreInstanceId_, OHOS::Ace::INSTANCE_ID_UNDEFINED);
    instance->SetRebuildContainerId(OHOS::Ace::INSTANCE_ID_UNDEFINED);
}

/**
 * @tc.name: ViewStackProcessorTestNg014
 * @tc.desc: Test ProcessViewId with non-empty viewKey_
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg014, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    instance->PushKey("prefix");
    auto result = instance->ProcessViewId("viewId");
    EXPECT_EQ(result, "prefix_viewId");
    instance->PopKey();
}

/**
 * @tc.name: ViewStackProcessorTestNg015
 * @tc.desc: Test ApplyParentThemeScopeId and ApplyParentSelectionContainerId with different IDs
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg015, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    while (!instance->elementsStack_.empty()) {
        instance->elementsStack_.pop();
    }
    auto pipe = MockPipelineContext::GetCurrent();
    auto parent = FrameNode::CreateFrameNode("parent", 20, AceType::MakeRefPtr<Pattern>(), true);
    parent->themeScopeId_ = 5;
    parent->selectionContainerId_ = 7;
    parent->context_ = AceType::RawPtr(pipe);
    instance->Push(parent);

    auto child = FrameNode::CreateFrameNode("child", 21, AceType::MakeRefPtr<Pattern>(), true);
    child->context_ = AceType::RawPtr(pipe);
    instance->Push(child);
    EXPECT_EQ(child->GetThemeScopeId(), 5);
    EXPECT_EQ(child->GetSelectionContainerId(), 7);
    instance->Finish();
    instance->Finish();
}

/**
 * @tc.name: ViewStackProcessorTestNg016
 * @tc.desc: Test ResetGestureProcessor, SetImplicitAnimationOption, GetNewUINode
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg016, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    instance->GetOrCreateGestureProcessor();
    EXPECT_NE(instance->gestureStack_, nullptr);
    instance->ResetGestureProcessor();
    EXPECT_EQ(instance->gestureStack_, nullptr);

    AnimationOption option;
    option.SetDuration(500);
    instance->SetImplicitAnimationOption(option);
    EXPECT_EQ(instance->GetImplicitAnimationOption().GetDuration(), 500);

    while (!instance->elementsStack_.empty()) {
        instance->elementsStack_.pop();
    }
    instance->Push(FRAME_NODE_ROOT);
    auto node = instance->GetNewUINode();
    EXPECT_NE(node, nullptr);
}

/**
 * @tc.name: ViewStackProcessorTestNg017
 * @tc.desc: Test ScopedViewStackProcessor with instance parameter and SwapViewStackProcessor
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg017, TestSize.Level1)
{
    auto customInstance = std::make_unique<ViewStackProcessor>();
    customInstance->PushKey("custom");
    std::string originalKey = ViewStackProcessor::GetInstance()->GetKey();
    {
        ScopedViewStackProcessor scoped(customInstance, INSTANCE_ID_UNDEFINED);
        auto instance = ViewStackProcessor::GetInstance();
        EXPECT_EQ(instance->GetKey(), "custom");
    }
    auto restoredInstance = ViewStackProcessor::GetInstance();
    EXPECT_EQ(restoredInstance->GetKey(), originalKey);
}

/**
 * @tc.name: ViewStackProcessorTestNg018
 * @tc.desc: Test Finish with ForEachNode
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg018, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    while (!instance->elementsStack_.empty()) {
        instance->elementsStack_.pop();
    }
    auto pipe = MockPipelineContext::GetCurrent();
    auto forEachNode = ForEachNode::GetOrCreateForEachNode(300);
    forEachNode->context_ = AceType::RawPtr(pipe);
    instance->Push(forEachNode);
    auto node = instance->Finish();
    EXPECT_NE(node, nullptr);
}

/**
 * @tc.name: ViewStackProcessorTestNg019
 * @tc.desc: Test Pop with GroupNode parent
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg019, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    while (!instance->elementsStack_.empty()) {
        instance->elementsStack_.pop();
    }
    auto pipe = MockPipelineContext::GetCurrent();
    auto groupNode = AceType::MakeRefPtr<GroupNode>("group", 400, AceType::MakeRefPtr<Pattern>(), true);
    groupNode->context_ = AceType::RawPtr(pipe);
    instance->Push(groupNode);

    auto child = FrameNode::CreateFrameNode("child", 401, AceType::MakeRefPtr<Pattern>(), true);
    child->context_ = AceType::RawPtr(pipe);
    instance->Push(child);
    instance->Pop();
    EXPECT_EQ(instance->elementsStack_.size(), 1);
    instance->Finish();
}

/**
 * @tc.name: ViewStackProcessorTestNg020
 * @tc.desc: Test Pop with non-FrameNode current node
 * @tc.type: FUNC
 */
HWTEST_F(ViewStackProcessorTestNg, ViewStackProcessorTestNg020, TestSize.Level1)
{
    auto instance = ViewStackProcessor::GetInstance();
    while (!instance->elementsStack_.empty()) {
        instance->elementsStack_.pop();
    }
    auto pipe = MockPipelineContext::GetCurrent();
    auto parent = FrameNode::CreateFrameNode("parent", 500, AceType::MakeRefPtr<Pattern>(), true);
    parent->context_ = AceType::RawPtr(pipe);
    instance->Push(parent);

    auto forEachNode = ForEachNode::GetOrCreateForEachNode(501);
    forEachNode->context_ = AceType::RawPtr(pipe);
    instance->Push(forEachNode);
    instance->Pop();
    EXPECT_EQ(instance->elementsStack_.size(), 1);
    instance->Finish();
}

} // namespace OHOS::Ace::NG
