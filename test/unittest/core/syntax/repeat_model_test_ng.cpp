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

#include <utility>
#include "gtest/gtest.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/pipeline/base/element_register.h"
#define private public
#define protected public
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/syntax/repeat_model_ng.h"
#include "core/components_ng/syntax/repeat_node.h"
#include "core/components_ng/syntax/syntax_item.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TEST_NODE_ID = 100;
constexpr int32_t TEST_NODE_ID_2 = 200;
constexpr bool IS_ATOMIC_NODE = false;
constexpr uint32_t TEST_MOVE_INDEX = 5;
constexpr uint32_t TEST_MOVE_INDEX_2 = 10;
constexpr uint32_t TEST_MOVE_VALID_INDEX_0 = 0;
constexpr uint32_t TEST_MOVE_VALID_INDEX_1 = 1;
constexpr int32_t INVALID_NODE_ID = -1;
constexpr int32_t TEST_CHILD_NODE_ID_1 = 1;
constexpr int32_t TEST_CHILD_NODE_ID_2 = 2;
constexpr int32_t TEST_LOOP_COUNT = 5;
const std::string TEST_KEY = "test_key";
const std::string TEST_KEY_2 = "test_key_2";
std::list<int32_t> removedElmtIds;
} // namespace

class RepeatSyntaxTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void RepeatSyntaxTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
}

void RepeatSyntaxTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
}

void RepeatSyntaxTestNg::SetUp()
{
    MockPipelineContext::SetUp();
}

void RepeatSyntaxTestNg::TearDown()
{
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: RepeatSyntaxStartRenderTest001
 * @tc.desc: StartRender creates RepeatNode and pushes to stack
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxStartRenderTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call StartRender on a cleared stack
     * @tc.expected: A RepeatNode is created, pushed to the stack and registered in ElementRegister
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    EXPECT_EQ(repeatNode->GetTag(), V2::JS_REPEAT_ETS_TAG);
    EXPECT_TRUE(repeatNode->GetChildren().empty());
}

/**
 * @tc.name: RepeatSyntaxStartRenderTest002
 * @tc.desc: StartRender creates non-atomic RepeatNode
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxStartRenderTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. StartRender then check IsAtomicNode without and with children
     * @tc.expected: RepeatNode is a multi-child container and never an atomic node
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    EXPECT_EQ(repeatNode->GetTag(), V2::JS_REPEAT_ETS_TAG);
    EXPECT_EQ(repeatNode->IsAtomicNode(), IS_ATOMIC_NODE);
    auto childNode = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childNode);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_1));
    EXPECT_EQ(repeatNode->IsAtomicNode(), IS_ATOMIC_NODE);
}

/**
 * @tc.name: RepeatSyntaxFinishRenderTest003
 * @tc.desc: FinishRender completes rendering and pops container.
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxFinishRenderTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. StartRender, mark stale move state, then FinishRender
     * @tc.expected: FinishRender resets move state, clears temp container and pops the node
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    repeatNode->from_ = TEST_NODE_ID;
    repeatNode->to_ = TEST_NODE_ID;
    removedElmtIds.clear();
    repeatModel.FinishRender(removedElmtIds);
    EXPECT_EQ(repeatNode->from_, INVALID_NODE_ID);
    EXPECT_EQ(repeatNode->to_, INVALID_NODE_ID);
    EXPECT_TRUE(repeatNode->tempChildrenOfRepeat_.empty());
    EXPECT_TRUE(removedElmtIds.empty());
}

/**
 * @tc.name: RepeatSyntaxFinishRenderTest004
 * @tc.desc: FinishRender without StartRender handles gracefully.
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxFinishRenderTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call FinishRender on an empty stack
     * @tc.expected: FinishRender returns early without crash and removed ids keep empty
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
    RepeatModelNG repeatModel;
    removedElmtIds.clear();
    repeatModel.FinishRender(removedElmtIds);
    repeatModel.FinishRender(removedElmtIds);
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
    EXPECT_TRUE(removedElmtIds.empty());
}

/**
 * @tc.name: RepeatSyntaxMoveChildTest005
 * @tc.desc: MoveChild triggers move callback with correct indices
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxMoveChildTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. StartRender, put one temp child, then MoveChild with index 0
     * @tc.expected: MoveChild moves the temp child into children
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    auto childNode = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->tempChildrenOfRepeat_.push_back(childNode);
    repeatModel.MoveChild(TEST_MOVE_VALID_INDEX_0);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_1));
    EXPECT_EQ(repeatNode->tempChildrenOfRepeat_.size(), static_cast<size_t>(TEST_CHILD_NODE_ID_1));
}

/**
 * @tc.name: RepeatSyntaxMoveChildTest006
 * @tc.desc: MoveChild with different indices.
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxMoveChildTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. StartRender, put two temp children, then MoveChild with index 0 and 1
     * @tc.expected: MoveChild moves both temp children into children in order
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    auto childNode2 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    repeatNode->tempChildrenOfRepeat_.push_back(childNode1);
    repeatNode->tempChildrenOfRepeat_.push_back(childNode2);
    repeatModel.MoveChild(TEST_MOVE_VALID_INDEX_0);
    repeatModel.MoveChild(TEST_MOVE_VALID_INDEX_1);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_2));
    EXPECT_EQ(repeatNode->GetChildren().front(), childNode1);
    EXPECT_EQ(repeatNode->GetChildren().back(), childNode2);
}

/**
 * @tc.name: RepeatSyntaxMoveChildTest007
 * @tc.desc: MoveChild without StartRender handles gracefully
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxMoveChildTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call MoveChild twice on an empty stack
     * @tc.expected: MoveChild returns early on null node without crash
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
    RepeatModelNG repeatModel;
    repeatModel.MoveChild(TEST_MOVE_INDEX);
    repeatModel.MoveChild(TEST_MOVE_INDEX_2);
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
}

/**
 * @tc.name: RepeatSyntaxCreateNewChildStartTest008
 * @tc.desc: CreateNewChildStart pushes key and creates SyntaxItem
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxCreateNewChildStartTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. StartRender then CreateNewChildStart with a key
     * @tc.expected: A SyntaxItem with the key is created and pushed onto the stack
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    repeatModel.CreateNewChildStart(TEST_KEY);
    auto syntaxItem = AceType::DynamicCast<SyntaxItem>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(syntaxItem, nullptr);
    EXPECT_EQ(syntaxItem->GetTag(), V2::JS_SYNTAX_ITEM_ETS_TAG);
    EXPECT_EQ(syntaxItem->GetKey(), TEST_KEY);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetKey(), TEST_KEY);
    repeatModel.CreateNewChildFinish(TEST_KEY);
}

/**
 * @tc.name: RepeatSyntaxCreateNewChildStartTest009
 * @tc.desc: CreateNewChildStart with different keys
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxCreateNewChildStartTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. StartRender then CreateNewChildStart with two nested keys
     * @tc.expected: The nested SyntaxItem is on top and the stack key is composed of both keys
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    repeatModel.CreateNewChildStart(TEST_KEY);
    repeatModel.CreateNewChildStart(TEST_KEY_2);
    auto syntaxItem = AceType::DynamicCast<SyntaxItem>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(syntaxItem, nullptr);
    EXPECT_EQ(syntaxItem->GetKey(), TEST_KEY + "_" + TEST_KEY_2);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetKey(), TEST_KEY + "_" + TEST_KEY_2);
    repeatModel.CreateNewChildFinish(TEST_KEY_2);
    repeatModel.CreateNewChildFinish(TEST_KEY);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetKey(), "");
}

/**
 * @tc.name: RepeatSyntaxCreateNewChildFinishTest010
 * @tc.desc: CreateNewChildFinish pops key and container
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxCreateNewChildFinishTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. CreateNewChildStart then CreateNewChildFinish with the same key
     * @tc.expected: The SyntaxItem is popped, the key is removed and the RepeatNode is back on top
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    repeatModel.CreateNewChildStart(TEST_KEY);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetKey(), TEST_KEY);
    repeatModel.CreateNewChildFinish(TEST_KEY);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetKey(), "");
    EXPECT_TRUE(AceType::DynamicCast<SyntaxItem>(ViewStackProcessor::GetInstance()->GetMainElementNode()) == nullptr);
    EXPECT_EQ(AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode()), repeatNode);
}

/**
 * @tc.name: RepeatSyntaxCreateNewChildFinishTest011
 * @tc.desc: CreateNewChildFinish without StartRender handles gracefully
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxCreateNewChildFinishTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. CreateNewChildStart then CreateNewChildFinish without StartRender
     * @tc.expected: The SyntaxItem and key are popped without a RepeatNode on the stack
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.CreateNewChildStart(TEST_KEY);
    auto syntaxItem = AceType::DynamicCast<SyntaxItem>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(syntaxItem, nullptr);
    repeatModel.CreateNewChildFinish(TEST_KEY);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetKey(), "");
}

/**
 * @tc.name: RepeatSyntaxAfterAddChildTest012
 * @tc.desc: AfterAddChild triggers node update
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxAfterAddChildTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. StartRender then AfterAddChild without any child
     * @tc.expected: AfterAddChild returns early and children remain empty
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    EXPECT_TRUE(repeatNode->GetChildren().empty());
    repeatModel.AfterAddChild();
    EXPECT_TRUE(repeatNode->GetChildren().empty());
    EXPECT_TRUE(repeatNode->onMoveEvent_ == nullptr);
}

/**
 * @tc.name: RepeatSyntaxAfterAddChildTest013
 * @tc.desc: AfterAddChild without StartRender handles gracefully
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxAfterAddChildTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call AfterAddChild twice on an empty stack
     * @tc.expected: AfterAddChild returns early on null node without crash
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
    RepeatModelNG repeatModel;
    repeatModel.AfterAddChild();
    repeatModel.AfterAddChild();
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
}

/**
 * @tc.name: RepeatSyntaxOnMoveTest014
 * @tc.desc: OnMove sets move callback
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxOnMoveTest014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. StartRender with a parent attached, then OnMove with a callback
     * @tc.expected: OnMove installs the move callback on the RepeatNode
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatModel.OnMove(std::move(onMoveCallback));
    EXPECT_TRUE(repeatNode->onMoveEvent_ != nullptr);
}

/**
 * @tc.name: RepeatSyntaxOnMoveTest015
 * @tc.desc: OnMove without StartRender handles gracefully
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxOnMoveTest015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call OnMove on an empty stack
     * @tc.expected: OnMove returns early on null node without crash
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
    RepeatModelNG repeatModel;
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatModel.OnMove(std::move(onMoveCallback));
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
}

/**
 * @tc.name: RepeatSyntaxSetItemDragHandlerTest016
 * @tc.desc: SetItemDragHandler sets drag handlers
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxSetItemDragHandlerTest016, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Install onMove callback first, then SetItemDragHandler
     * @tc.expected: All four drag handlers are set on the RepeatNode
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatModel.OnMove(std::move(onMoveCallback));
    ASSERT_TRUE(repeatNode->onMoveEvent_ != nullptr);
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [](int32_t index) {};
    repeatModel.SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    EXPECT_TRUE(repeatNode->onLongPressEvent_ != nullptr);
    EXPECT_TRUE(repeatNode->onDragStartEvent_ != nullptr);
    EXPECT_TRUE(repeatNode->onMoveThroughEvent_ != nullptr);
    EXPECT_TRUE(repeatNode->onDropEvent_ != nullptr);
}

/**
 * @tc.name: RepeatSyntaxSetItemDragHandlerTest017
 * @tc.desc: SetItemDragHandler without StartRender handles gracefully
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxSetItemDragHandlerTest017, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call SetItemDragHandler on an empty stack
     * @tc.expected: SetItemDragHandler returns early on null node without crash
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
    RepeatModelNG repeatModel;
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [](int32_t index) {};
    repeatModel.SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    EXPECT_TRUE(ViewStackProcessor::GetInstance()->GetMainElementNode() == nullptr);
}

/**
 * @tc.name: RepeatSyntaxGetOrCreateTest018
 * @tc.desc: GetOrCreateRepeatNode with same ID returns same instance
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxGetOrCreateTest018, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RepeatNode with TEST_NODE_ID and get it again
     * @tc.expected: Both calls return the same non-null instance registered in ElementRegister
     */
    auto repeatNode1 = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode1, nullptr);
    EXPECT_EQ(repeatNode1->GetId(), TEST_NODE_ID);
    EXPECT_EQ(repeatNode1->GetTag(), V2::JS_REPEAT_ETS_TAG);
    auto repeatNode2 = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode2, nullptr);
    EXPECT_EQ(repeatNode1, repeatNode2);
    auto registeredNode = ElementRegister::GetInstance()->GetUINodeById(TEST_NODE_ID);
    ASSERT_NE(registeredNode, nullptr);
    EXPECT_EQ(repeatNode1, registeredNode);
}

/**
 * @tc.name: RepeatSyntaxGetOrCreateTest019
 * @tc.desc: GetOrCreateRepeatNode with different IDs returns different instances
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxGetOrCreateTest019, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RepeatNodes with two different node IDs
     * @tc.expected: Different IDs return different non-null instances with matching ids
     */
    auto repeatNode1 = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode1, nullptr);
    EXPECT_EQ(repeatNode1->GetId(), TEST_NODE_ID);
    auto repeatNode2 = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID_2);
    ASSERT_NE(repeatNode2, nullptr);
    EXPECT_EQ(repeatNode2->GetId(), TEST_NODE_ID_2);
    EXPECT_NE(repeatNode1, repeatNode2);
}

/**
 * @tc.name: RepeatSyntaxCompleteFlowTest020
 * @tc.desc: Complete flow: StartRender, CreateNewChild, FinishRender
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxCompleteFlowTest020, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Full flow: StartRender, CreateNewChild, AfterAddChild, FinishRender
     * @tc.expected: Each stage leaves the expected stack state and FinishRender unwinds it
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    repeatNode->from_ = TEST_NODE_ID;
    repeatModel.CreateNewChildStart(TEST_KEY);
    auto syntaxItem = AceType::DynamicCast<SyntaxItem>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(syntaxItem, nullptr);
    EXPECT_EQ(syntaxItem->GetKey(), TEST_KEY);
    repeatModel.CreateNewChildFinish(TEST_KEY);
    EXPECT_EQ(AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode()), repeatNode);
    repeatModel.AfterAddChild();
    removedElmtIds.clear();
    repeatModel.FinishRender(removedElmtIds);
    EXPECT_EQ(repeatNode->from_, INVALID_NODE_ID);
    EXPECT_TRUE(repeatNode->tempChildrenOfRepeat_.empty());
    EXPECT_TRUE(removedElmtIds.empty());
}

/**
 * @tc.name: RepeatSyntaxMultipleChildrenTest021
 * @tc.desc: Create multiple children in sequence
 * @tc.type: FUNC
 */
HWTEST_F(RepeatSyntaxTestNg, RepeatSyntaxMultipleChildrenTest021, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create five children in sequence, then FinishRender
     * @tc.expected: Each child gets a unique SyntaxItem on top and the stack is fully unwound
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    RepeatModelNG repeatModel;
    repeatModel.StartRender();
    auto repeatNode = AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(repeatNode, nullptr);
    for (int32_t i = 0; i < TEST_LOOP_COUNT; ++i) {
        std::string key = "key_" + std::to_string(i);
        repeatModel.CreateNewChildStart(key);
        auto syntaxItem = AceType::DynamicCast<SyntaxItem>(ViewStackProcessor::GetInstance()->GetMainElementNode());
        ASSERT_NE(syntaxItem, nullptr);
        EXPECT_EQ(syntaxItem->GetKey(), key);
        repeatModel.CreateNewChildFinish(key);
    }
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetKey(), "");
    EXPECT_EQ(AceType::DynamicCast<RepeatNode>(ViewStackProcessor::GetInstance()->GetMainElementNode()), repeatNode);
    removedElmtIds.clear();
    repeatModel.FinishRender(removedElmtIds);
}

} // namespace OHOS::Ace::NG
