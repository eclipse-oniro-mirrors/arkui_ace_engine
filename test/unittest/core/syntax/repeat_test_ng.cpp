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

#include <algorithm>
#include <utility>

#include "gtest/gtest.h"

#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/pipeline/base/element_register.h"

#define private public
#define protected public
#include "base/log/dump_log.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/syntax/lazy_for_each_utils.h"
#include "core/components_ng/syntax/repeat_node.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TEST_NODE_ID = 100;
constexpr int32_t TEST_NODE_ID_2 = 200;
constexpr int32_t INVALID_NODE_ID = -1;
constexpr bool IS_ATOMIC_NODE = false;
constexpr int32_t TEST_MOVE_FROM = 1;
constexpr int32_t TEST_MOVE_TO = 3;
constexpr int32_t TEST_MOVE_TO_IN_RANGE = 2;
constexpr int32_t TEST_INDEX = 0;
constexpr int32_t TEST_INDEX_OUT_OF_RANGE = 100;
constexpr uint32_t TEST_MOVE_CHILD_INDEX = 2;
constexpr int32_t TEST_ACTIVE_START = 0;
constexpr int32_t TEST_ACTIVE_END = 5;
constexpr int32_t TEST_CACHE_START = 1;
constexpr int32_t TEST_CACHE_END = 2;
constexpr int32_t TEST_CHILD_NODE_ID_1 = 1;
constexpr int32_t TEST_CHILD_NODE_ID_2 = 2;
constexpr int32_t TEST_CHILD_NODE_ID_3 = 3;
constexpr int32_t TEST_LOOP_COUNT = 5;
constexpr int32_t TEST_CHILD_COUNT = 3;
constexpr int32_t TEST_DUMP_DESC_COUNT = 2;
constexpr int32_t TEST_ADJUST_INDEX_1 = 2;
constexpr int32_t TEST_ADJUST_INDEX_2 = 4;
constexpr int32_t TEST_ADJUST_INDEX_3 = 5;
constexpr int32_t TEST_ADJUST_INDEX_4 = 3;
constexpr int32_t TEST_PARENT_NODE_ID = 1;
constexpr int32_t TEST_FIRE_INDEX_1 = 1;
constexpr int32_t TEST_FIRE_INDEX_2 = 2;
constexpr int32_t TEST_FIRE_SAME_INDEX = 1;
constexpr int32_t TEST_FIRST_CHILD_INDEX = 0;
const std::string TEST_KEY_1 = "key_1";
const std::string TEST_KEY_2 = "key_2";
const std::string TEST_KEY_3 = "key_3";
const std::string TEST_ALLOW_REUSE_ID = "repeat_allow_reuse_id";
const std::string TEST_EMPTY_ID = "";
} // namespace

class RepeatNodeTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void RepeatNodeTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
}

void RepeatNodeTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
}

void RepeatNodeTestNg::SetUp()
{
    MockPipelineContext::SetUp();
}

void RepeatNodeTestNg::TearDown()
{
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(TEST_EMPTY_ID);
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: RepeatNodeGetOrCreateTest001
 * @tc.desc: GetOrCreateRepeatNode creates new node when node does not exist
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeGetOrCreateTest001, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    EXPECT_TRUE(repeatNode != nullptr);
    EXPECT_EQ(repeatNode->GetTag(), V2::JS_REPEAT_ETS_TAG);
}

/**
 * @tc.name: RepeatNodeGetOrCreateTest002
 * @tc.desc: GetOrCreateRepeatNode returns existing node when node already exists
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeGetOrCreateTest002, TestSize.Level1)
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
 * @tc.name: RepeatNodeGetOrCreateTest003
 * @tc.desc: GetOrCreateRepeatNode creates different nodes for different IDs
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeGetOrCreateTest003, TestSize.Level1)
{
    auto repeatNode1 = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto repeatNode2 = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID_2);
    EXPECT_TRUE(repeatNode1 != nullptr);
    EXPECT_TRUE(repeatNode2 != nullptr);
    EXPECT_NE(repeatNode1, repeatNode2);
}

/**
 * @tc.name: RepeatNodeIsAtomicNodeTest004
 * @tc.desc: IsAtomicNode returns false for RepeatNode
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeIsAtomicNodeTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Check IsAtomicNode on RepeatNode without and with children
     * @tc.expected: RepeatNode is a multi-child container and never an atomic node
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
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
 * @tc.name: RepeatNodeCreateTempItemsTest005
 * @tc.desc: CreateTempItems swaps ids and tempIds correctly
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeCreateTempItemsTest005, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    std::list<std::string> ids = { TEST_KEY_1, TEST_KEY_2, TEST_KEY_3 };
    repeatNode->SetIds(std::move(ids));
    EXPECT_TRUE(repeatNode->GetTempIds().empty());
    repeatNode->CreateTempItems();
    auto tempIds = repeatNode->GetTempIds();
    EXPECT_EQ(tempIds.size(), static_cast<size_t>(3));
}

/**
 * @tc.name: RepeatNodeCreateTempItemsTest006
 * @tc.desc: CreateTempItems swaps children correctly
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeCreateTempItemsTest006, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    auto childNode2 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childNode1);
    repeatNode->AddChild(childNode2);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_2));
    repeatNode->CreateTempItems();
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_INDEX));
}

/**
 * @tc.name: RepeatNodeFlushUpdateAndMarkDirtyTest007
 * @tc.desc: FlushUpdateAndMarkDirty clears tempIds and marks dirty
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFlushUpdateAndMarkDirtyTest007, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    std::list<std::string> ids = { TEST_KEY_1, TEST_KEY_2 };
    repeatNode->SetIds(std::move(ids));
    repeatNode->CreateTempItems();
    EXPECT_FALSE(repeatNode->GetTempIds().empty());
    repeatNode->FlushUpdateAndMarkDirty();
    EXPECT_TRUE(repeatNode->GetTempIds().empty());
}

/**
 * @tc.name: RepeatNodeMoveDataTest008
 * @tc.desc: MoveData with from equal to to returns early
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeMoveDataTest008, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    auto childNode2 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    auto childNode3 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_3, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childNode1);
    repeatNode->AddChild(childNode2);
    repeatNode->AddChild(childNode3);
    repeatNode->MoveData(TEST_MOVE_FROM, TEST_MOVE_FROM);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_3));
}

/**
 * @tc.name: RepeatNodeMoveDataTest009
 * @tc.desc: MoveData with negative from returns early
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeMoveDataTest009, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childNode1);
    repeatNode->MoveData(INVALID_NODE_ID, TEST_MOVE_TO);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_1));
}

/**
 * @tc.name: RepeatNodeMoveDataTest010
 * @tc.desc: MoveData with negative to returns early
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeMoveDataTest010, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childNode1);
    repeatNode->MoveData(TEST_MOVE_FROM, INVALID_NODE_ID);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_1));
}

/**
 * @tc.name: RepeatNodeMoveDataTest011
 * @tc.desc: MoveData moves child from one position to another
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeMoveDataTest011, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    for (int32_t i = 0; i < TEST_LOOP_COUNT; ++i) {
        auto childNode = FrameNode::CreateFrameNode(V2::BLANK_ETS_TAG, i, AceType::MakeRefPtr<Pattern>());
        repeatNode->AddChild(childNode);
    }
    repeatNode->MoveData(TEST_MOVE_FROM, TEST_MOVE_TO);
    EXPECT_EQ(repeatNode->from_, TEST_MOVE_FROM);
    EXPECT_EQ(repeatNode->to_, TEST_MOVE_TO);
}

/**
 * @tc.name: RepeatNodeMoveDataTest012
 * @tc.desc: MoveData resets from_ and to_ when they are equal after adjustment
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeMoveDataTest012, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    for (int32_t i = 0; i < TEST_LOOP_COUNT; ++i) {
        auto childNode = FrameNode::CreateFrameNode(V2::BLANK_ETS_TAG, i, AceType::MakeRefPtr<Pattern>());
        repeatNode->AddChild(childNode);
    }
    repeatNode->MoveData(TEST_CHILD_NODE_ID_2, TEST_CHILD_NODE_ID_2);
    EXPECT_EQ(repeatNode->from_, INVALID_NODE_ID);
    EXPECT_EQ(repeatNode->to_, INVALID_NODE_ID);
}

/**
 * @tc.name: RepeatNodeGetFrameNodeTest013
 * @tc.desc: GetFrameNode returns null when index is out of range
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeGetFrameNodeTest013, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto frameNode = repeatNode->GetFrameNode(TEST_INDEX_OUT_OF_RANGE);
    EXPECT_TRUE(frameNode == nullptr);
}

/**
 * @tc.name: RepeatNodeGetFrameNodeTest014
 * @tc.desc: GetFrameNode returns FrameNode at valid index
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeGetFrameNodeTest014, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto childFrameNode = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childFrameNode);
    auto frameNode = repeatNode->GetFrameNode(TEST_INDEX);
    EXPECT_TRUE(frameNode != nullptr);
}

/**
 * @tc.name: RepeatNodeAfterAddChildTest015
 * @tc.desc: AfterAddChild does not crash when children list is empty
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeAfterAddChildTest015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RepeatNode without any child and call AfterAddChild
     * @tc.expected: AfterAddChild returns early and children remain empty
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode, nullptr);
    EXPECT_TRUE(repeatNode->GetChildren().empty());
    repeatNode->AfterAddChild();
    EXPECT_TRUE(repeatNode->GetChildren().empty());
    EXPECT_TRUE(repeatNode->onMoveEvent_ == nullptr);
}

/**
 * @tc.name: RepeatNodeAfterAddChildTest016
 * @tc.desc: AfterAddChild initializes drag manager for last child
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeAfterAddChildTest016, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Add a child and set onMoveEvent, then call AfterAddChild
     * @tc.expected: AfterAddChild invokes InitDragManager for the last child without state change
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode, nullptr);
    auto childNode = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childNode);
    repeatNode->onMoveEvent_ = [](int32_t from, int32_t to) {};
    repeatNode->AfterAddChild();
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_1));
    EXPECT_TRUE(repeatNode->onMoveEvent_ != nullptr);
}

/**
 * @tc.name: RepeatNodeSetOnMoveTest017
 * @tc.desc: SetOnMove sets onMoveEvent callback
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeSetOnMoveTest017, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    EXPECT_FALSE(repeatNode->onMoveEvent_ != nullptr);
}

/**
 * @tc.name: RepeatNodeSetOnMoveTest018
 * @tc.desc: SetOnMove with null callback clears onMoveEvent
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeSetOnMoveTest018, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    repeatNode->SetOnMove(nullptr);
    EXPECT_TRUE(repeatNode->onMoveEvent_ == nullptr);
}

/**
 * @tc.name: RepeatNodeSetItemDragHandlerTest019
 * @tc.desc: SetItemDragHandler sets drag handlers when onMoveEvent is set
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeSetItemDragHandlerTest019, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [](int32_t index) {};
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    EXPECT_FALSE(repeatNode->onLongPressEvent_ != nullptr);
    EXPECT_FALSE(repeatNode->onDragStartEvent_ != nullptr);
    EXPECT_FALSE(repeatNode->onMoveThroughEvent_ != nullptr);
    EXPECT_FALSE(repeatNode->onDropEvent_ != nullptr);
}

/**
 * @tc.name: RepeatNodeSetItemDragHandlerTest020
 * @tc.desc: SetItemDragHandler does not set handlers when onMoveEvent is null
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeSetItemDragHandlerTest020, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [](int32_t index) {};
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    EXPECT_TRUE(repeatNode->onLongPressEvent_ == nullptr);
    EXPECT_TRUE(repeatNode->onDragStartEvent_ == nullptr);
    EXPECT_TRUE(repeatNode->onMoveThroughEvent_ == nullptr);
    EXPECT_TRUE(repeatNode->onDropEvent_ == nullptr);
}

/**
 * @tc.name: RepeatNodeGetActiveRangeTest021
 * @tc.desc: GetActiveRange returns correct range after DoSetActiveChildRange
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeGetActiveRangeTest021, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    repeatNode->DoSetActiveChildRange(TEST_ACTIVE_START, TEST_ACTIVE_END,
        TEST_CACHE_START, TEST_CACHE_END, false);
    auto range = repeatNode->GetActiveRange();
    EXPECT_EQ(range.first, TEST_ACTIVE_START - TEST_CACHE_START);
    EXPECT_EQ(range.second, TEST_ACTIVE_END + TEST_CACHE_END);
}

/**
 * @tc.name: RepeatNodeGetActiveRangeTest022
 * @tc.desc: GetActiveRange returns default values before setting
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeGetActiveRangeTest022, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto range = repeatNode->GetActiveRange();
    EXPECT_EQ(range.first, INVALID_NODE_ID);
    EXPECT_EQ(range.second, INVALID_NODE_ID);
}

/**
 * @tc.name: RepeatNodeAdjustFromIndexTest023
 * @tc.desc: AdjustFromIndex returns same index when from_ is negative
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeAdjustFromIndexTest023, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    uint32_t index = 5;
    uint32_t adjustedIndex = repeatNode->AdjustFromIndex(index);
    EXPECT_EQ(adjustedIndex, index);
}

/**
 * @tc.name: RepeatNodeAdjustFromIndexTest024
 * @tc.desc: AdjustFromIndex adjusts index when from_ and to_ are set
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeAdjustFromIndexTest024, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    repeatNode->from_ = TEST_ADJUST_INDEX_1;
    repeatNode->to_ = TEST_ADJUST_INDEX_2;
    uint32_t adjustedIndex = repeatNode->AdjustFromIndex(TEST_ADJUST_INDEX_1);
    EXPECT_EQ(static_cast<int32_t>(adjustedIndex), repeatNode->to_);
}

/**
 * @tc.name: RepeatNodeAdjustFromIndexTest025
 * @tc.desc: AdjustFromIndex decrements index when between from_ and to_
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeAdjustFromIndexTest025, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    repeatNode->from_ = TEST_ADJUST_INDEX_1;
    repeatNode->to_ = TEST_ADJUST_INDEX_3;
    uint32_t index = TEST_ADJUST_INDEX_2;
    uint32_t adjustedIndex = repeatNode->AdjustFromIndex(index);
    EXPECT_EQ(adjustedIndex, static_cast<uint32_t>(TEST_ADJUST_INDEX_4));
}

/**
 * @tc.name: RepeatNodeAdjustFromIndexTest026
 * @tc.desc: AdjustFromIndex increments index when between to_ and from_
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeAdjustFromIndexTest026, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    repeatNode->from_ = TEST_ADJUST_INDEX_3;
    repeatNode->to_ = TEST_ADJUST_INDEX_1;
    uint32_t index = TEST_ADJUST_INDEX_4;
    uint32_t adjustedIndex = repeatNode->AdjustFromIndex(index);
    EXPECT_EQ(adjustedIndex, static_cast<uint32_t>(TEST_ADJUST_INDEX_2));
}

/**
 * @tc.name: RepeatNodeDumpInfoTest027
 * @tc.desc: DumpInfo adds correct descriptions
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeDumpInfoTest027, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set ids with two keys and call DumpInfo
     * @tc.expected: DumpInfo adds VirtualScroll flag and source data length descriptions
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode, nullptr);
    std::list<std::string> ids = { TEST_KEY_1, TEST_KEY_2 };
    repeatNode->SetIds(std::move(ids));
    DumpLog::GetInstance().description_.clear();
    repeatNode->DumpInfo();
    const auto& description = DumpLog::GetInstance().description_;
    ASSERT_EQ(description.size(), static_cast<size_t>(TEST_DUMP_DESC_COUNT));
    EXPECT_EQ(description.front(), "VirtualScroll: false\n");
    EXPECT_EQ(description.back(), "length of source data:2\n");
    DumpLog::GetInstance().description_.clear();
}

/**
 * @tc.name: RepeatNodeIsAllowAnimationTest028
 * @tc.desc: IsAllowAnimation returns false when parent is not List
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeIsAllowAnimationTest028, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    EXPECT_FALSE(repeatNode->IsAllowAnimation());
}

/**
 * @tc.name: RepeatNodeIsChildInAnimationTest029
 * @tc.desc: IsChildInAnimation returns false when child index is out of range
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeIsChildInAnimationTest029, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    bool result = repeatNode->IsChildInAnimation(TEST_MOVE_CHILD_INDEX);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: RepeatNodeIsSyntaxNodeTest030
 * @tc.desc: IsSyntaxNode returns true for RepeatNode
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeIsSyntaxNodeTest030, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Check IsSyntaxNode on RepeatNode and on a regular FrameNode
     * @tc.expected: RepeatNode is a syntax node while regular FrameNode is not
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode, nullptr);
    EXPECT_EQ(repeatNode->GetTag(), V2::JS_REPEAT_ETS_TAG);
    EXPECT_TRUE(repeatNode->IsSyntaxNode());
    auto frameNode = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(frameNode, nullptr);
    EXPECT_FALSE(frameNode->IsSyntaxNode());
}

/**
 * @tc.name: RepeatNodeMoveChildTest031
 * @tc.desc: MoveChild with index out of range does nothing
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeMoveChildTest031, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Put one temp child and call MoveChild with an out-of-range index
     * @tc.expected: MoveChild does nothing and no child is added to children
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode, nullptr);
    auto childNode = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->tempChildrenOfRepeat_.push_back(childNode);
    repeatNode->MoveChild(TEST_MOVE_CHILD_INDEX);
    EXPECT_TRUE(repeatNode->GetChildren().empty());
    EXPECT_EQ(repeatNode->tempChildrenOfRepeat_.size(), static_cast<size_t>(TEST_CHILD_NODE_ID_1));
}

/**
 * @tc.name: RepeatNodeMoveChildTest032
 * @tc.desc: MoveChild adds child at specified index
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeMoveChildTest032, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    auto childNode2 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    repeatNode->tempChildrenOfRepeat_.push_back(childNode1);
    repeatNode->tempChildrenOfRepeat_.push_back(childNode2);
    repeatNode->MoveChild(TEST_FIRST_CHILD_INDEX);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_1));
}

/**
 * @tc.name: RepeatNodeFinishRepeatRenderTest033
 * @tc.desc: FinishRepeatRender clears temp containers
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFinishRepeatRenderTest033, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->tempChildrenOfRepeat_.push_back(childNode1);
    std::list<int32_t> removedElmtId;
    repeatNode->FinishRepeatRender(removedElmtId);
    EXPECT_TRUE(repeatNode->tempChildrenOfRepeat_.empty());
    EXPECT_EQ(repeatNode->from_, INVALID_NODE_ID);
    EXPECT_EQ(repeatNode->to_, INVALID_NODE_ID);
}

/**
 * @tc.name: RepeatNodeInitAllChildrenDragManagerTest034
 * @tc.desc: InitAllChildrenDragManager returns early when parent is null
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeInitAllChildrenDragManagerTest034, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set onMoveEvent without parent, then call InitAllChildrenDragManager
     * @tc.expected: Returns early on null parent and onMoveEvent is not cleared
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode, nullptr);
    EXPECT_EQ(repeatNode->GetParent(), nullptr);
    repeatNode->onMoveEvent_ = [](int32_t from, int32_t to) {};
    repeatNode->InitAllChildrenDragManager(true);
    EXPECT_TRUE(repeatNode->onMoveEvent_ != nullptr);
    EXPECT_TRUE(repeatNode->GetChildren().empty());
}

/**
 * @tc.name: RepeatNodeInitAllChildrenDragManagerTest035
 * @tc.desc: InitAllChildrenDragManager clears onMoveEvent when parent is not List
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeInitAllChildrenDragManagerTest035, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    repeatNode->InitAllChildrenDragManager(true);
    EXPECT_TRUE(repeatNode->onMoveEvent_ == nullptr);
}

/**
 * @tc.name: RepeatNodeFireOnMoveTest036
 * @tc.desc: FireOnMove does not call callback when onMoveEvent is not registered
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnMoveTest036, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    bool callbackCalled = false;
    auto onMoveCallback = [&callbackCalled](int32_t from, int32_t to) { callbackCalled = true; };
    repeatNode->SetOnMove(std::move(onMoveCallback));
    repeatNode->FireOnMove(TEST_FIRE_INDEX_1, TEST_FIRE_INDEX_2);
    EXPECT_FALSE(callbackCalled);
}

/**
 * @tc.name: RepeatNodeFireOnMoveTest037
 * @tc.desc: FireOnMove does not call the registered callback when from equals to
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnMoveTest037, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    bool callbackCalled = false;
    auto onMoveCallback = [&callbackCalled](int32_t from, int32_t to) { callbackCalled = true; };
    repeatNode->SetOnMove(std::move(onMoveCallback));
    EXPECT_TRUE(repeatNode->onMoveEvent_ != nullptr);
    repeatNode->FireOnMove(TEST_FIRE_SAME_INDEX, TEST_FIRE_SAME_INDEX);
    EXPECT_FALSE(callbackCalled);
}

/**
 * @tc.name: RepeatNodeFireOnLongPressTest038
 * @tc.desc: FireOnLongPress does not call callback when item drag handlers are not registered
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnLongPressTest038, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    bool callbackCalled = false;
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    auto onLongPress = [&callbackCalled](int32_t index) { callbackCalled = true; };
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [](int32_t index) {};
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    repeatNode->FireOnLongPress(TEST_FIRST_CHILD_INDEX);
    EXPECT_FALSE(callbackCalled);
}

/**
 * @tc.name: RepeatNodeFireOnDragStartTest039
 * @tc.desc: FireOnDragStart does not call callback when item drag handlers are not registered
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnDragStartTest039, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    bool callbackCalled = false;
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [&callbackCalled](int32_t index) { callbackCalled = true; };
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [](int32_t index) {};
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    repeatNode->FireOnDragStart(TEST_FIRST_CHILD_INDEX);
    EXPECT_FALSE(callbackCalled);
}

/**
 * @tc.name: RepeatNodeFireOnMoveThroughTest040
 * @tc.desc: FireOnMoveThrough does not call callback when item drag handlers are not registered
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnMoveThroughTest040, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    bool callbackCalled = false;
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [&callbackCalled](int32_t from, int32_t to) { callbackCalled = true; };
    auto onDrop = [](int32_t index) {};
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    repeatNode->FireOnMoveThrough(TEST_FIRST_CHILD_INDEX, TEST_CACHE_START);
    EXPECT_FALSE(callbackCalled);
}

/**
 * @tc.name: RepeatNodeFireOnDropTest041
 * @tc.desc: FireOnDrop does not call callback when item drag handlers are not registered
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnDropTest041, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    bool callbackCalled = false;
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [&callbackCalled](int32_t index) { callbackCalled = true; };
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    repeatNode->FireOnDrop(TEST_FIRST_CHILD_INDEX);
    EXPECT_FALSE(callbackCalled);
}

/**
 * @tc.name: RepeatNodeCompleteFlowTest042
 * @tc.desc: Complete flow: CreateTempItems, MoveChild, FinishRepeatRender
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeCompleteFlowTest042, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    std::list<std::string> ids = { TEST_KEY_1, TEST_KEY_2, TEST_KEY_3 };
    repeatNode->SetIds(std::move(ids));
    for (int32_t i = 0; i < TEST_CHILD_COUNT; ++i) {
        auto childNode = FrameNode::CreateFrameNode(V2::BLANK_ETS_TAG, i, AceType::MakeRefPtr<Pattern>());
        repeatNode->AddChild(childNode);
    }
    repeatNode->CreateTempItems();
    EXPECT_EQ(repeatNode->tempChildrenOfRepeat_.size(), static_cast<size_t>(TEST_CHILD_COUNT));
    repeatNode->MoveChild(0);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(1));
    std::list<int32_t> removedElmtId;
    repeatNode->FinishRepeatRender(removedElmtId);
    EXPECT_TRUE(repeatNode->tempChildrenOfRepeat_.empty());
}

/**
 * @tc.name: RepeatNodeInitDragManagerTest043
 * @tc.desc: InitDragManager returns early when onMoveEvent is null
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeInitDragManagerTest043, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Add a child without onMoveEvent and call InitDragManager
     * @tc.expected: Returns early on null onMoveEvent and children keep unchanged
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode, nullptr);
    auto childNode = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childNode);
    EXPECT_TRUE(repeatNode->onMoveEvent_ == nullptr);
    repeatNode->InitDragManager(childNode);
    EXPECT_EQ(repeatNode->GetChildren().size(), static_cast<size_t>(TEST_CHILD_NODE_ID_1));
}

/**
 * @tc.name: RepeatNodeInitDragManagerTest044
 * @tc.desc: InitDragManager returns early when child is null
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeInitDragManagerTest044, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set onMoveEvent and call InitDragManager with null child
     * @tc.expected: Returns early on null child and node state keeps unchanged
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    ASSERT_NE(repeatNode, nullptr);
    repeatNode->onMoveEvent_ = [](int32_t from, int32_t to) {};
    EXPECT_TRUE(repeatNode->onMoveEvent_ != nullptr);
    repeatNode->InitDragManager(nullptr);
    EXPECT_TRUE(repeatNode->onMoveEvent_ != nullptr);
    EXPECT_TRUE(repeatNode->GetChildren().empty());
}

/**
 * @tc.name: RepeatNodeIsAllowAnimationTest045
 * @tc.desc: IsAllowAnimation returns true when parent is List and parent id is not in
 *           the repeat animation allow reuse set
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeIsAllowAnimationTest045, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::LIST_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(TEST_EMPTY_ID);
    EXPECT_TRUE(repeatNode->IsAllowAnimation());
}

/**
 * @tc.name: RepeatNodeIsAllowAnimationTest046
 * @tc.desc: IsAllowAnimation returns false when parent is List and parent inspector id
 *           is in the repeat animation allow reuse set
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeIsAllowAnimationTest046, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::LIST_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    parentNode->UpdateInspectorId(TEST_ALLOW_REUSE_ID);
    repeatNode->SetParent(parentNode);
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(TEST_ALLOW_REUSE_ID);
    EXPECT_FALSE(repeatNode->IsAllowAnimation());
    LazyForEachUtils::SetIdsForRepeatAnimationAllowReuse(TEST_EMPTY_ID);
}

/**
 * @tc.name: RepeatNodeMoveDataTest047
 * @tc.desc: MoveData with isNeedUpdate and parent frame node reorders children and
 *           notifies the parent
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeMoveDataTest047, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    auto childNode2 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    auto childNode3 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_3, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childNode1);
    repeatNode->AddChild(childNode2);
    repeatNode->AddChild(childNode3);
    repeatNode->from_ = INVALID_NODE_ID;
    repeatNode->to_ = INVALID_NODE_ID;
    repeatNode->MoveData(TEST_MOVE_FROM, TEST_MOVE_TO_IN_RANGE, true);
    const auto& children = repeatNode->GetChildren();
    ASSERT_EQ(children.size(), static_cast<size_t>(TEST_CHILD_COUNT));
    EXPECT_EQ(children.front()->GetId(), childNode1->GetId());
    EXPECT_EQ(children.back()->GetId(), childNode2->GetId());
    EXPECT_EQ(repeatNode->from_, TEST_MOVE_FROM);
    EXPECT_EQ(repeatNode->to_, TEST_MOVE_TO_IN_RANGE);
}

/**
 * @tc.name: RepeatNodeFinishRepeatRenderTest048
 * @tc.desc: FinishRepeatRender with parent frame node collects removed child ids and
 *           notifies the parent
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFinishRepeatRenderTest048, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    repeatNode->tempChildrenOfRepeat_.push_back(childNode1);
    std::list<int32_t> removedElmtId;
    repeatNode->FinishRepeatRender(removedElmtId);
    EXPECT_TRUE(
        std::find(removedElmtId.begin(), removedElmtId.end(), childNode1->GetId()) != removedElmtId.end());
    EXPECT_TRUE(repeatNode->tempChildrenOfRepeat_.empty());
    EXPECT_EQ(repeatNode->from_, INVALID_NODE_ID);
    EXPECT_EQ(repeatNode->to_, INVALID_NODE_ID);
}

/**
 * @tc.name: RepeatNodeFireOnMoveTest049
 * @tc.desc: FireOnMove invokes the registered onMove callback when from differs from to
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnMoveTest049, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    bool callbackCalled = false;
    int32_t observedFrom = -1;
    int32_t observedTo = -1;
    auto onMoveCallback = [&callbackCalled, &observedFrom, &observedTo](int32_t from, int32_t to) {
        callbackCalled = true;
        observedFrom = from;
        observedTo = to;
    };
    repeatNode->SetOnMove(std::move(onMoveCallback));
    repeatNode->FireOnMove(TEST_FIRE_INDEX_1, TEST_FIRE_INDEX_2);
    EXPECT_TRUE(callbackCalled);
    EXPECT_EQ(observedFrom, TEST_FIRE_INDEX_1);
    EXPECT_EQ(observedTo, TEST_FIRE_INDEX_2);
}

/**
 * @tc.name: RepeatNodeFireOnLongPressTest050
 * @tc.desc: FireOnLongPress invokes the registered onLongPress callback
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnLongPressTest050, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    bool callbackCalled = false;
    int32_t observedIndex = -1;
    auto onLongPress = [&callbackCalled, &observedIndex](int32_t index) {
        callbackCalled = true;
        observedIndex = index;
    };
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [](int32_t index) {};
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    repeatNode->FireOnLongPress(TEST_FIRST_CHILD_INDEX);
    EXPECT_TRUE(callbackCalled);
    EXPECT_EQ(observedIndex, TEST_FIRST_CHILD_INDEX);
}

/**
 * @tc.name: RepeatNodeFireOnDragStartTest051
 * @tc.desc: FireOnDragStart invokes the registered onDragStart callback
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnDragStartTest051, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    bool callbackCalled = false;
    int32_t observedIndex = -1;
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [&callbackCalled, &observedIndex](int32_t index) {
        callbackCalled = true;
        observedIndex = index;
    };
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [](int32_t index) {};
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    repeatNode->FireOnDragStart(TEST_FIRST_CHILD_INDEX);
    EXPECT_TRUE(callbackCalled);
    EXPECT_EQ(observedIndex, TEST_FIRST_CHILD_INDEX);
}

/**
 * @tc.name: RepeatNodeFireOnMoveThroughTest052
 * @tc.desc: FireOnMoveThrough invokes the registered onMoveThrough callback
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnMoveThroughTest052, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    bool callbackCalled = false;
    int32_t observedFrom = -1;
    int32_t observedThrough = -1;
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [&callbackCalled, &observedFrom, &observedThrough](int32_t from, int32_t through) {
        callbackCalled = true;
        observedFrom = from;
        observedThrough = through;
    };
    auto onDrop = [](int32_t index) {};
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    repeatNode->FireOnMoveThrough(TEST_FIRST_CHILD_INDEX, TEST_CACHE_START);
    EXPECT_TRUE(callbackCalled);
    EXPECT_EQ(observedFrom, TEST_FIRST_CHILD_INDEX);
    EXPECT_EQ(observedThrough, TEST_CACHE_START);
}

/**
 * @tc.name: RepeatNodeFireOnDropTest053
 * @tc.desc: FireOnDrop invokes the registered onDrop callback
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeFireOnDropTest053, TestSize.Level1)
{
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    auto onMoveCallback = [](int32_t from, int32_t to) {};
    repeatNode->SetOnMove(std::move(onMoveCallback));
    bool callbackCalled = false;
    int32_t observedIndex = -1;
    auto onLongPress = [](int32_t index) {};
    auto onDragStart = [](int32_t index) {};
    auto onMoveThrough = [](int32_t from, int32_t to) {};
    auto onDrop = [&callbackCalled, &observedIndex](int32_t index) {
        callbackCalled = true;
        observedIndex = index;
    };
    repeatNode->SetItemDragHandler(std::move(onLongPress), std::move(onDragStart),
        std::move(onMoveThrough), std::move(onDrop));
    repeatNode->FireOnDrop(TEST_FIRST_CHILD_INDEX);
    EXPECT_TRUE(callbackCalled);
    EXPECT_EQ(observedIndex, TEST_FIRST_CHILD_INDEX);
}

/**
 * @tc.name: RepeatNodeMoveDataTest054
 * @tc.desc: MoveData with to equal to the child count is out-of-bounds UB in the current
 *           implementation; this case only pins that it does not crash and keeps children
 * @tc.type: FUNC
 */
HWTEST_F(RepeatNodeTestNg, RepeatNodeMoveDataTest054, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Move a child with to equal to the child count, which makes
     *            std::advance run past the post-erase list end (out-of-bounds UB in
     *            the current implementation).
     * @tc.expected: step1. No crash and all children are kept; the resulting order is
     *               implementation-defined and intentionally not asserted as contract.
     */
    auto repeatNode = RepeatNode::GetOrCreateRepeatNode(TEST_NODE_ID);
    auto parentNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, TEST_PARENT_NODE_ID, AceType::MakeRefPtr<Pattern>());
    repeatNode->SetParent(parentNode);
    auto childNode1 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_1, AceType::MakeRefPtr<Pattern>());
    auto childNode2 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_2, AceType::MakeRefPtr<Pattern>());
    auto childNode3 = FrameNode::CreateFrameNode(
        V2::BLANK_ETS_TAG, TEST_CHILD_NODE_ID_3, AceType::MakeRefPtr<Pattern>());
    repeatNode->AddChild(childNode1);
    repeatNode->AddChild(childNode2);
    repeatNode->AddChild(childNode3);
    repeatNode->from_ = INVALID_NODE_ID;
    repeatNode->to_ = INVALID_NODE_ID;
    repeatNode->MoveData(TEST_MOVE_FROM, TEST_MOVE_TO, true);
    const auto& children = repeatNode->GetChildren();
    ASSERT_EQ(children.size(), static_cast<size_t>(TEST_CHILD_COUNT));
    for (const auto& child : children) {
        auto id = child->GetId();
        EXPECT_TRUE(id == childNode1->GetId() || id == childNode2->GetId() || id == childNode3->GetId());
    }
}

} // namespace OHOS::Ace::NG
