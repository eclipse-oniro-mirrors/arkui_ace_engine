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

#include <chrono>
#include <memory>
#include <ostream>
#include <sstream>
#include <thread>
#include <utility>

#include "gtest/gtest.h"

#define protected public
#define private public

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_frontend.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/log/dump_log.h"
#include "base/log/dump_perf.h"
#include "base/log/log_wrapper.h"
#include "core/common/builder_util.h"
#include "core/components/button/button_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/property/property.h"
#include "core/components_ng/token_theme/token_theme_storage.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/unittest/core/base/ui_node_test_ng.h"

#include "core/components_ng/pattern/stage/stage_pattern.h"
#include "core/components_ng/manager/select_overlay/select_overlay_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TEST_ID_THREE = 23;
constexpr int32_t TEST_ID_FOUR = 24;
constexpr int32_t TEST_ID_FIVE = 25;
constexpr int32_t INITIAL_THEME_SCOPE_ID = 100;
constexpr int32_t NEW_THEME_SCOPE_ID = 200;
constexpr int32_t NON_EXISTENT_ID = 99999;
const std::string INSPECTOR_LABEL_VALUE = "test_inspector_label";
const std::string EMPTY_INSPECTOR_LABEL = "";

class ObserverCallbackFrontend : public MockFrontend {
    DECLARE_ACE_TYPE(ObserverCallbackFrontend, MockFrontend);

public:
    bool IsDrawChildrenCallbackFuncExist(int32_t uniqueId) override
    {
        return observedUniqueId_ == uniqueId;
    }

    bool IsLayoutChildrenCallbackFuncExist(int32_t uniqueId) override
    {
        return observedUniqueId_ == uniqueId;
    }

    int32_t observedUniqueId_ = -1;
};

class NotDetachChildrenNode : public UINode {
    DECLARE_ACE_TYPE(NotDetachChildrenNode, UINode);

public:
    static RefPtr<NotDetachChildrenNode> CreateTestNode(int32_t nodeId)
    {
        return AceType::MakeRefPtr<NotDetachChildrenNode>(nodeId);
    }

    explicit NotDetachChildrenNode(int32_t nodeId) : UINode("NotDetachChildrenNode", nodeId) {}

    bool IsAtomicNode() const override
    {
        return false;
    }

    const std::list<RefPtr<UINode>>& GetChildren(bool notDetach = false) const override
    {
        return notDetach ? notDetachChildren_ : UINode::GetChildren(notDetach);
    }

    void AddNotDetachChild(const RefPtr<UINode>& child)
    {
        notDetachChildren_.emplace_back(child);
        child->SetParent(AceType::WeakClaim(this), false);
    }

private:
    std::list<RefPtr<UINode>> notDetachChildren_;
};
}

class UINodeTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
};

void UINodeTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
}

void UINodeTestNg::TearDownTestSuite()
{
    DetachGlobalTestNodes();
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: UINodeTestNg001
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. AddChild
     * @tc.expected: children_.size = 2
     */
    ONE->AddChild(TWO, 1, false);
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    auto testNode2 = TestNode::CreateTestNode(TEST_ID_TWO);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChild(testNode2, 1, false);
    EXPECT_EQ(ONE->children_.size(), 3);
    /**
     * @tc.steps: step2. remove child three
     */
    auto iter = ONE->RemoveChild(FOUR);
    EXPECT_EQ(iter, ONE->children_.end());
    ONE->RemoveChild(testNode);
    ONE->RemoveChild(testNode2, true);
    /**
     * @tc.steps: step3. remove child two
     * @tc.expected: distance = 0
     */
    auto distance = ONE->RemoveChildAndReturnIndex(TWO);
    EXPECT_EQ(distance, 0);
}

/**
 * @tc.name: UINodeTestNg002
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg002, TestSize.Level1)
{
    ONE->RemoveChildAtIndex(-1);
    ONE->AddChild(TWO, 1, false);
    /**
     * @tc.steps: step1. RemoveChildAtIndex
     * @tc.expected: children_.size = 0
     */
    ONE->RemoveChildAtIndex(0);
    EXPECT_EQ(ONE->children_.size(), 0);
    /**
     * @tc.steps: step2. GetChildAtIndex
     * @tc.expected: return nullptr
     */
    auto result = ONE->GetChildAtIndex(0);
    EXPECT_EQ(result, nullptr);
    ONE->AddChild(TWO, 1, false);
    auto node = ONE->GetChildAtIndex(0);
    EXPECT_EQ(strcmp(node->GetTag().c_str(), "two"), 0);
}

/**
 * @tc.name: UINodeTestNg003
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg003, TestSize.Level1)
{
    ONE->AddChild(TWO, 1, false);
    /**
     * @tc.steps: step1. ReplaceChild
     * @tc.expected: size = 2
     */
    ONE->ReplaceChild(nullptr, THREE);
    ONE->ReplaceChild(TWO, FOUR);
    EXPECT_EQ(ONE->children_.size(), 2);
    /**
     * @tc.steps: step2. set TWO's hostPageId_ 1 and Clean
     * @tc.expected: children_ = 0
     */
    TWO->hostPageId_ = 1;
    ONE->MountToParent(TWO, 1, false);
    ONE->Clean();
    EXPECT_EQ(ONE->children_.size(), 0);
}

/**
 * @tc.name: UINodeTestNg004
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. GetFocusParent
     * @tc.expected: parent is nullptr
     */
    auto frameNode = ONE->GetFocusParent();
    EXPECT_EQ(frameNode, nullptr);
    FocusType focusTypes[3] = { FocusType::SCOPE, FocusType::NODE, FocusType::DISABLE };
    auto parent = FrameNode::CreateFrameNode("parent", 2, AceType::MakeRefPtr<Pattern>());
    RefPtr<FrameNode> frameNodes[3] = { parent, nullptr, nullptr };
    /**
     * @tc.steps: step2. GetFocusParent adjust FocusType
     * @tc.expected: result is parent and nullptr
     */
    for (int i = 0; i < 3; ++i) {
        RefPtr<EventHub> eventHub = AceType::MakeRefPtr<EventHub>();
        auto focusHub = AceType::MakeRefPtr<FocusHub>(AceType::WeakClaim(AceType::RawPtr(eventHub)), focusTypes[i]);
        parent->focusHub_ = focusHub;
        parent->eventHub_ = eventHub;
        ONE->parent_ = parent;
        auto result = ONE->GetFocusParent();
        EXPECT_EQ(result, frameNodes[i]);
    }
    /**
     * @tc.steps: step3. create test node and try GetFirstFocusHubChild
     * @tc.expected: result is null
     */
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    EXPECT_EQ(testNode->GetFirstFocusHubChild(), nullptr);
    /**
     * @tc.steps: step4. config node parent and GetFocusParent;
     * @tc.expected: result is null
     */
    ONE->parent_ = testNode;
    testNode->parent_ = parent;
    auto result = ONE->GetFocusParent();
    EXPECT_EQ(result, nullptr);
}

/**
 * @tc.name: UINodeTestNg005
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. GetFocusChildren
     * @tc.expected: THREE's children size is 2
     */
    std::list<RefPtr<FrameNode>> children;
    RefPtr<EventHub> eventHubTwo = AceType::MakeRefPtr<EventHub>();
    auto focusHubTwo = AceType::MakeRefPtr<FocusHub>(AceType::WeakClaim(AceType::RawPtr(eventHubTwo)), FocusType::NODE);
    RefPtr<EventHub> eventHubFour = AceType::MakeRefPtr<EventHub>();
    auto focusHubFour = AceType::MakeRefPtr<FocusHub>(
        AceType::WeakClaim(AceType::RawPtr(eventHubFour)), FocusType::DISABLE);
    TWO->focusHub_ = focusHubTwo;
    TWO->eventHub_ = eventHubTwo;
    FOUR->focusHub_ = focusHubFour;
    FOUR->eventHub_ = eventHubFour;
    THREE->AddChild(TWO, 1, false);
    THREE->AddChild(FOUR, 1, false);
    THREE->AddChild(TestNode::CreateTestNode(TEST_ID_ONE), 1, false);
    THREE->GetFocusChildren(children);
    EXPECT_EQ(THREE->children_.size(), 3);
    THREE->Clean();
}

/**
 * @tc.name: UINodeTestNg006
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. AttachToMainTree and DetachFromMainTree
     * @tc.expected: onMainTree_ is false
     */
    bool mainTrees[2] = { true, false };
    TWO->AddChild(THREE, 1, false);
    for (int i = 0; i < 2; ++i) {
        TWO->onMainTree_ = mainTrees[i];
        TWO->AttachToMainTree();
        TWO->DetachFromMainTree();
        EXPECT_FALSE(TWO->onMainTree_);
    }
    TWO->Clean();
}

/**
 * @tc.name: UINodeTestNg007
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. MovePosition
     * @tc.expected: children_.size is 2
     */
    int32_t slots[4] = { 1, -1, 1, 2 };
    THREE->AddChild(FOUR);
    THREE->AddChild(FIVE);
    TWO->parent_ = THREE;
    for (int i = 0; i < 4; ++i) {
        TWO->MovePosition(slots[i]);
    }
    EXPECT_EQ(THREE->children_.size(), 3);
    THREE->Clean();
}

/**
 * @tc.name: UINodeTestNg008
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg008, TestSize.Level1)
{
    PropertyChangeFlag FLAG = 1;
    ONE->children_.clear();
    TWO->children_.clear();
    THREE->children_.clear();
    ONE->AddChild(TWO, 1, false);
    ONE->parent_ = THREE;
    ONE->UINode::UpdateLayoutPropertyFlag();
    ONE->UINode::AdjustParentLayoutFlag(FLAG);
    ONE->UINode::MarkNeedSyncRenderTree();
    ONE->UINode::RebuildRenderContextTree();
    ONE->DumpTree(0);
    EXPECT_EQ(ONE->children_.size(), 1);
}

/**
 * @tc.name: UINodeTestNg009
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. FrameCount and GetChildIndexById
     * @tc.expected: count is 2, pos is 0
     */
    int32_t count = ONE->FrameCount();
    EXPECT_EQ(count, 1);
    int32_t id1 = ONE->GetChildIndexById(4);
    int32_t id2 = ONE->GetChildIndexById(2);
    EXPECT_EQ(id1, -1);
    EXPECT_EQ(id2, 0);
    /**
     * @tc.steps: step2. GetChildFlatIndex
     * @tc.expected: count is 2, pos is 0
     */
    auto pair1 = ONE->GetChildFlatIndex(1);
    EXPECT_EQ(pair1.second, 0);
    auto pair2 = ONE->GetChildFlatIndex(2);
    EXPECT_EQ(pair2.second, 0);
}

/**
 * @tc.name: UINodeTestNg010
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the GetChildIndex and set input is null
     * @tc.expected: the return value is -1
     */
    int retIndex = ZERO->GetChildIndex(nullptr);
    EXPECT_EQ(retIndex, -1);
    /**
     * @tc.steps: step2. add one child for ZERO and call GetChildIndex
     * @tc.expected: step2. the return value is 0
     */
    ZERO->AddChild(ONE);
    retIndex = ZERO->GetChildIndex(ONE);
    EXPECT_EQ(retIndex, 0);
    /**
     * @tc.steps: step3. add two child for ZERO and call GetChildIndex
     * @tc.expected: the return value is 1
     */
    ZERO->AddChild(TWO);
    retIndex = ZERO->GetChildIndex(TWO);
    EXPECT_EQ(retIndex, 1);
    /**
     * @tc.steps: step4. add three child for ZERO and call GetChildIndex
     * @tc.expected: the return value is 2
     */
    ZERO->AddChild(THREE);
    retIndex = ZERO->GetChildIndex(THREE);
    EXPECT_EQ(retIndex, 2);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg011
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the MountToParent and set hostPageId_ is 0
     * @tc.expected: step2. mount failure
     */
    ZERO->hostPageId_ = 0;
    ONE->MountToParent(ZERO, 1, false);
    int retPageId = ONE->GetPageId();
    EXPECT_NE(retPageId, 0);
    ONE->Clean();
    /**
     * @tc.steps: step2. call the MountToParent and set hostPageId_ is 0
     * @tc.expected: mount sucess and pageid is 1
     */
    ZERO->hostPageId_ = 1;
    ZERO->SetInDestroying();
    ONE->MountToParent(ZERO, 1, false);
    retPageId = ONE->GetPageId();
    EXPECT_EQ(retPageId, 1);
    ZERO->SetDestroying(false);
    ONE->Clean();
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg012
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the GetFirstFocusHubChild function
     * @tc.expected: the return value is null
     */
    RefPtr<FocusHub> retFirstFocusHubChild = ZERO->GetFirstFocusHubChild();
    EXPECT_EQ(retFirstFocusHubChild, nullptr);
    /**
     * @tc.steps: step2. call the GetFirstFocusHubChild functionand and set focus type is DISABLE
     * @tc.expected: the return value is null
     */
    RefPtr<EventHub> eventHubZero = AceType::MakeRefPtr<EventHub>();
    auto focusHubZero = AceType::MakeRefPtr<FocusHub>(
        AceType::WeakClaim(AceType::RawPtr(eventHubZero)), FocusType::DISABLE);

    ZERO->focusHub_ = focusHubZero;
    ZERO->eventHub_ = eventHubZero;
    retFirstFocusHubChild = ZERO->GetFirstFocusHubChild();
    EXPECT_EQ(retFirstFocusHubChild, nullptr);
    /**
     * @tc.steps: step3. call the GetFirstFocusHubChild functionand set focus type is NODE
     * @tc.expected: the return focusHub type is NODE
     */
    focusHubZero = AceType::MakeRefPtr<FocusHub>(AceType::WeakClaim(AceType::RawPtr(eventHubZero)), FocusType::NODE);

    ZERO->focusHub_ = focusHubZero;
    ZERO->eventHub_ = eventHubZero;
    retFirstFocusHubChild = ZERO->GetFirstFocusHubChild();
    EXPECT_EQ(retFirstFocusHubChild->GetFocusType(), FocusType::NODE);
    ZERO->Clean();
    /**
     * @tc.steps: step4. call the GetFirstFocusHubChild functionand set focus type is SCOPE
     * @tc.expected: the return focusHub type is SCOPE
     */
    focusHubZero = AceType::MakeRefPtr<FocusHub>(AceType::WeakClaim(AceType::RawPtr(eventHubZero)), FocusType::SCOPE);

    ZERO->focusHub_ = focusHubZero;
    ZERO->eventHub_ = eventHubZero;
    retFirstFocusHubChild = ZERO->GetFirstFocusHubChild();
    EXPECT_EQ(retFirstFocusHubChild->GetFocusType(), FocusType::SCOPE);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg013
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child to ZERO and set focus type is NODE
     * @tc.expected: the return focusHub type is NODE
     */
    RefPtr<EventHub> eventHubZero = AceType::MakeRefPtr<EventHub>();
    auto focusHubZero = AceType::MakeRefPtr<FocusHub>(
        AceType::WeakClaim(AceType::RawPtr(eventHubZero)), FocusType::DISABLE);
    RefPtr<EventHub> eventHubOne = AceType::MakeRefPtr<EventHub>();
    auto focusHubOne = AceType::MakeRefPtr<FocusHub>(AceType::WeakClaim(AceType::RawPtr(eventHubOne)), FocusType::NODE);

    ZERO->focusHub_ = focusHubZero;
    ZERO->eventHub_ = eventHubZero;
    ONE->focusHub_ = focusHubOne;
    ONE->eventHub_ = eventHubOne;

    ZERO->AddChild(ONE, 1, false);
    RefPtr<FocusHub> retFirstFocusHubChild = ZERO->GetFirstFocusHubChild();
    EXPECT_EQ(retFirstFocusHubChild->GetFocusType(), FocusType::NODE);
    ZERO->Clean();
    /**
     * @tc.steps: step2. add one child to ZERO and set focus type is DISABLE
     * @tc.expected: the return value is null
     */
    focusHubOne = AceType::MakeRefPtr<FocusHub>(AceType::WeakClaim(AceType::RawPtr(eventHubOne)), FocusType::DISABLE);

    ONE->focusHub_ = focusHubOne;
    ONE->eventHub_ = eventHubOne;
    ZERO->AddChild(ONE, 1, false);
    retFirstFocusHubChild = ZERO->GetFirstFocusHubChild();
    EXPECT_EQ(retFirstFocusHubChild, nullptr);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg014
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child to ZERO and set focus type is SCOPE
     * @tc.expected: the return focusHub type is SCOPE
     */
    RefPtr<EventHub> eventHubZero = AceType::MakeRefPtr<EventHub>();
    auto focusHubZero = AceType::MakeRefPtr<FocusHub>(
        AceType::WeakClaim(AceType::RawPtr(eventHubZero)), FocusType::DISABLE);
    RefPtr<EventHub> eventHubOne = AceType::MakeRefPtr<EventHub>();
    auto focusHubOne = AceType::MakeRefPtr<FocusHub>(
        AceType::WeakClaim(AceType::RawPtr(eventHubOne)), FocusType::SCOPE);

    ZERO->focusHub_ = focusHubZero;
    ZERO->eventHub_ = eventHubZero;
    ONE->focusHub_ = focusHubOne;
    ONE->eventHub_ = eventHubOne;

    ZERO->AddChild(ONE, 1, false);
    RefPtr<FocusHub> retFirstFocusHubChild = ZERO->GetFirstFocusHubChild();
    EXPECT_EQ(retFirstFocusHubChild->GetFocusType(), FocusType::SCOPE);
    ZERO->Clean();
    /**
     * @tc.steps: step2. add one child to ZERO and set focus type is DISABLE
     * @tc.expected: the return value is null
     */
    focusHubOne = AceType::MakeRefPtr<FocusHub>(AceType::WeakClaim(AceType::RawPtr(eventHubOne)), FocusType::DISABLE);

    ONE->focusHub_ = focusHubOne;
    ONE->eventHub_ = eventHubOne;
    ZERO->AddChild(ONE, 1, false);
    retFirstFocusHubChild = ZERO->GetFirstFocusHubChild();
    EXPECT_EQ(retFirstFocusHubChild, nullptr);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg015
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the MovePosition and set parent_ is null
     * @tc.expected: parentNode is null
     */
    ZERO->parent_ = nullptr;
    ZERO->MovePosition(1);
    RefPtr<UINode> retParent = ZERO->GetParent();
    EXPECT_EQ(retParent, nullptr);
}

/**
 * @tc.name: GetParentCrossAdoptBoundary
 * @tc.desc: Parent traversal crosses adoption only when explicitly requested.
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, GetParentCrossAdoptBoundary, TestSize.Level1)
{
    auto parent = FrameNode::CreateFrameNode(
        "parent", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    auto child = FrameNode::CreateFrameNode(
        "child", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(parent, nullptr);
    ASSERT_NE(child, nullptr);

    EXPECT_EQ(child->GetParent(true), nullptr);
    parent->AddChild(child);
    EXPECT_EQ(child->GetParent(), parent);
    EXPECT_EQ(child->GetParent(false), parent);
    EXPECT_EQ(child->GetParent(true), parent);

    parent->RemoveChild(child);
    parent->AdoptChild(child);
    EXPECT_EQ(child->GetParent(), nullptr);
    EXPECT_EQ(child->GetParent(false), nullptr);
    EXPECT_EQ(child->GetParent(true), parent);

    parent->RemoveAdoptedChild(child);
    EXPECT_EQ(child->GetParent(true), nullptr);
}

/**
 * @tc.name: UINodeTestNg016
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg016, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set propertyChangeFlag_ is PROPERTY_UPDATE_NORMAL and call the MarkDirtyNode
     * @tc.expected: the MarkDirtyNode function is run ok and children_.size() is 1
     */
    PropertyChangeFlag extraFLAG = PROPERTY_UPDATE_NORMAL;
    ZERO->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;
    ONE->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;

    ZERO->AddChild(ONE, 1, false);
    ZERO->UINode::MarkDirtyNode(extraFLAG);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
    /**
     * @tc.steps: step2. set propertyChangeFlag_ is PROPERTY_UPDATE_MEASURE and call the MarkDirtyNode
     * @tc.expected: the MarkDirtyNode function is run ok and children_.size() is 1
     */
    extraFLAG = PROPERTY_UPDATE_MEASURE;
    ZERO->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_MEASURE;
    ONE->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_MEASURE;
    ZERO->AddChild(ONE, 1, false);
    ZERO->UINode::MarkDirtyNode(extraFLAG);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
    /**
     * @tc.steps: step3. set propertyChangeFlag_ is PROPERTY_UPDATE_LAYOUT and call the MarkDirtyNode
     * @tc.expected: the MarkDirtyNode function is run ok and children_.size() is 1
     */
    extraFLAG = PROPERTY_UPDATE_LAYOUT;
    ZERO->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_LAYOUT;
    ONE->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_LAYOUT;
    ZERO->AddChild(ONE, 1, false);
    ZERO->UINode::MarkDirtyNode(extraFLAG);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg017
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg017, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set propertyChangeFlag_ is PROPERTY_UPDATE_NORMAL and call the MarkNeedFrameFlushDirty
     * @tc.expected: the MarkNeedFrameFlushDirty function is run ok
     */
    PropertyChangeFlag extraFLAG = PROPERTY_UPDATE_NORMAL;
    ZERO->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;
    ONE->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;

    ZERO->UINode::MarkNeedFrameFlushDirty(extraFLAG);
    EXPECT_EQ(ZERO->parent_.Upgrade(), nullptr);
    /**
     * @tc.steps: step2. set one parent_ for ONE and call the MarkNeedFrameFlushDirty
     * @tc.expected: the MarkNeedFrameFlushDirty function is run ok and parent_ is not null
     */
    ZERO->parent_ = ONE;
    ZERO->UINode::MarkNeedFrameFlushDirty(extraFLAG);
    ASSERT_NE(ZERO->parent_.Upgrade(), nullptr);
    ZERO->Clean();
    ZERO->parent_.Reset();
    /**
     * @tc.steps: step3. set propertyChangeFlag_ is PROPERTY_UPDATE_MEASURE and call the MarkNeedFrameFlushDirty
     * @tc.expected: the MarkNeedFrameFlushDirty function is run ok
     */
    extraFLAG = PROPERTY_UPDATE_MEASURE;
    ZERO->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_MEASURE;
    ONE->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_MEASURE;

    ZERO->UINode::MarkNeedFrameFlushDirty(extraFLAG);
    EXPECT_EQ(ZERO->parent_.Upgrade(), nullptr);
    /**
     * @tc.steps: step4. set one parent_ for ONE and call the MarkNeedFrameFlushDirty
     * @tc.expected: the MarkNeedFrameFlushDirty function is run ok and parent_ is not null
     */
    ZERO->parent_ = ONE;
    ZERO->UINode::MarkNeedFrameFlushDirty(extraFLAG);
    ASSERT_NE(ZERO->parent_.Upgrade(), nullptr);
    ZERO->Clean();
    ZERO->parent_.Reset();
    /**
     * @tc.steps: step5. set propertyChangeFlag_ is PROPERTY_UPDATE_LAYOUT and call the MarkNeedFrameFlushDirty
     * @tc.expected: the MarkNeedFrameFlushDirty function is run ok
     */
    extraFLAG = PROPERTY_UPDATE_LAYOUT;
    ZERO->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_LAYOUT;
    ONE->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_LAYOUT;

    ZERO->UINode::MarkNeedFrameFlushDirty(extraFLAG);
    EXPECT_EQ(ZERO->parent_.Upgrade(), nullptr);
    /**
     * @tc.steps: step6. set one parent_ for ONE and call the MarkNeedFrameFlushDirty
     * @tc.expected: the MarkNeedFrameFlushDirty function is run ok and parent_ is not null
     */
    ZERO->parent_ = ONE;
    ZERO->UINode::MarkNeedFrameFlushDirty(extraFLAG);
    ASSERT_NE(ZERO->parent_.Upgrade(), nullptr);
    ZERO->Clean();
    ZERO->parent_.Reset();
}

/**
 * @tc.name: UINodeTestNg018
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg018, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set ZERO->parent_ is null and call MarkNeedSyncRenderTree
     * @tc.expected: the MarkNeedSyncRenderTree function is run ok
     */
    ZERO->UINode::MarkNeedSyncRenderTree();
    EXPECT_EQ(ZERO->parent_.Upgrade(), nullptr);
    /**
     * @tc.steps: step2. set ZERO->parent_ is null and call RebuildRenderContextTree
     * @tc.expected: the RebuildRenderContextTree function is run ok
     */
    ZERO->UINode::RebuildRenderContextTree();
    EXPECT_EQ(ZERO->parent_.Upgrade(), nullptr);
}

/**
 * @tc.name: UINodeTestNg019
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg019, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the DetachFromMainTree
     * @tc.expected: onMainTree_ is false
     */
    bool mainTree = true;
    ZERO->onMainTree_ = mainTree;
    ZERO->DetachFromMainTree();
    EXPECT_FALSE(ZERO->onMainTree_);
    ZERO->Clean();
    ZERO->UINode::OnDetachFromMainTree();
}

/**
 * @tc.name: UINodeTestNg020
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg020, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child for ZERO and call AdjustLayoutWrapperTree
     * @tc.expected: children_.size is 1 and the AdjustLayoutWrapperTree function is run ok
     */
    ZERO->AddChild(ONE, 1, false);
    RefPtr<LayoutWrapperNode> retLayoutWrapper = ZERO->UINode::CreateLayoutWrapper(true, true);
    ZERO->UINode::AdjustLayoutWrapperTree(retLayoutWrapper, true, true);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg021
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg021, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child for ZERO and call GenerateOneDepthVisibleFrame
     * @tc.expected: children_.size is 1 and the GenerateOneDepthVisibleFrame function is run ok
     */
    std::list<RefPtr<FrameNode>> visibleList;

    ZERO->AddChild(ONE, 1, false);
    ZERO->GenerateOneDepthVisibleFrame(visibleList);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg022
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg022, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child for ZERO and call GenerateOneDepthAllFrame
     * @tc.expected: children_.size is 1 and the GenerateOneDepthAllFrame function is run ok
     */
    std::list<RefPtr<FrameNode>> visibleList;

    ZERO->AddChild(ONE, 1, false);
    ZERO->GenerateOneDepthAllFrame(visibleList);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg023
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg023, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child for ZERO and call TouchTest
     * @tc.expected: the return value is meetings expectations
     */
    TouchTestResult result;
    ResponseLinkResult responseLinkResult;
    TouchRestrict restrict;
    const PointF GLOBAL_POINT { 20.0f, 20.0f };
    const PointF LOCAL_POINT { 15.0f, 15.0f };
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    ZERO->AddChild(testNode, 1, false);
    HitTestResult retResult =
        ZERO->UINode::TouchTest(GLOBAL_POINT, LOCAL_POINT, LOCAL_POINT, restrict, result, 1, responseLinkResult);
    EXPECT_EQ(retResult, HitTestResult::OUT_OF_REGION);
    testNode->hitTestResult_ = HitTestResult::STOP_BUBBLING;
    retResult =
        ZERO->UINode::TouchTest(GLOBAL_POINT, LOCAL_POINT, LOCAL_POINT, restrict, result, 1, responseLinkResult);
    EXPECT_EQ(retResult, HitTestResult::STOP_BUBBLING);
    testNode->hitTestResult_ = HitTestResult::BUBBLING;
    retResult =
        ZERO->UINode::TouchTest(GLOBAL_POINT, LOCAL_POINT, LOCAL_POINT, restrict, result, 1, responseLinkResult);
    EXPECT_EQ(retResult, HitTestResult::BUBBLING);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg026
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg026, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child for ZERO and call TotalChildCount
     * @tc.expected: the return retCount is 1
     */
    ZERO->AddChild(ONE, 1, false);
    int32_t retCount = ZERO->UINode::FrameCount();
    EXPECT_EQ(retCount, 1);
    /**
     * @tc.steps: step2. add two child for ZERO and call TotalChildCount
     * @tc.expected: the return retCount is 2
     */
    ZERO->AddChild(TWO, 2, false);
    retCount = ZERO->TotalChildCount();
    EXPECT_EQ(retCount, 2);
    /**
     * @tc.steps: step3. add three child for ZERO and call TotalChildCount
     * @tc.expected: the return retCount is 3
     */
    ZERO->AddChild(THREE, 3, false);
    retCount = ZERO->TotalChildCount();
    EXPECT_EQ(retCount, 3);
    /**
     * @tc.steps: step4. add four child for ZERO and call TotalChildCount
     * @tc.expected: the return retCount is 4
     */
    ZERO->AddChild(FOUR, 4, false);
    retCount = ZERO->TotalChildCount();
    EXPECT_EQ(retCount, 4);
    ZERO->Clean();
    /**
     * @tc.steps: step5. clean ZERO's child and TotalChildCount
     * @tc.expected: the return retCount is 0
     */
    retCount = ZERO->TotalChildCount();
    EXPECT_EQ(retCount, 0);
}

/**
 * @tc.name: UINodeTestNg027
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg027, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child for ZERO and call Build
     * @tc.expected: the Build function is run ok
     */
    ZERO->AddChild(ONE, 1, false);
    ZERO->Build(nullptr);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg028
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg028, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child for ZERO and call SetActive
     * @tc.expected: the SetActive function is run ok
     */
    ZERO->AddChild(ONE, 1, false);
    ZERO->UINode::SetActive(true);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg029
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg029, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child for ZERO and call TryVisibleChangeOnDescendant
     * @tc.expected: the TryVisibleChangeOnDescendant function is run ok
     */
    ZERO->AddChild(ONE, 1, false);
    ZERO->UINode::TryVisibleChangeOnDescendant(VisibleType::INVISIBLE, VisibleType::VISIBLE);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg030
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg030, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add ONE child for ZERO and call GetChildFlatIndex
     * @tc.expected: pair1.second is 0
     */
    ZERO->AddChild(ONE, 1, false);
    auto pair = ZERO->GetChildFlatIndex(1);
    EXPECT_TRUE(pair.first);
    EXPECT_EQ(pair.second, 0);
    ZERO->Clean();
    /**
     * @tc.steps: step1. AddChild TESTUINode to ZERO and GetChildFlatIndex
     * @tc.expected: the return pair1.first is false and pair1.second is 1
     */
    ZERO->AddChild(TEN0, 1, false);
    pair = ZERO->GetChildFlatIndex(10);
    EXPECT_FALSE(pair.first);
    EXPECT_EQ(pair.second, 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg031
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg031, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child to ZERO and ChildrenUpdatedFrom
     * @tc.expected: childrenUpdatedFrom_ is 1
     */
    ZERO->ChildrenUpdatedFrom(1);
    EXPECT_EQ(ZERO->childrenUpdatedFrom_, 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg032
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg032, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add one child to ZERO and MarkRemoving
     * @tc.expected: the return retMark is false
     */
    ZERO->AddChild(ONE, 1, false);
    bool retMark = ZERO->UINode::MarkRemoving();
    EXPECT_FALSE(retMark);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg033
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg033, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the SetChildrenInDestroying
     * @tc.expected: children_.size = 0
     */
    ZERO->SetChildrenInDestroying();
    EXPECT_EQ(ZERO->children_.size(), 0);
    ZERO->Clean();
    /**
     * @tc.steps: step1. add two child to ZERO and call SetChildrenInDestroying
     * @tc.expected: step1. children_.size = 3
     */
    ZERO->AddChild(ONE, 1, false);
    ZERO->AddChild(TWO, 2, false);
    ZERO->children_.emplace_back(nullptr);
    ZERO->SetChildrenInDestroying();
    EXPECT_EQ(ZERO->children_.size(), 3);
    ONE->SetDestroying(false);
    TWO->SetDestroying(false);
    ZERO->children_.clear();
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg034
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg034, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add two child to ZERO and call RemoveChildAtIndex
     * @tc.expected: children_.size = 1
     */
    ZERO->AddChild(ONE, 1, false);
    ZERO->RemoveChildAtIndex(1);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg035
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg035, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the AddChild funtion and set child is null
     * @tc.expected: children_.size = 0
     */
    ZERO->AddChild(nullptr, 1, false);
    EXPECT_EQ(ZERO->children_.size(), 0);
    /**
     * @tc.steps: step2. AddChild
     * @tc.expected: children_.size = 1
     */
    ZERO->AddChild(TWO, 1, false);
    EXPECT_EQ(ZERO->children_.size(), 1);
    /**
     * @tc.steps: step3. call the RemoveChild funtion and set input is null
     * @tc.expected: the return value is children_.end()
     */
    auto interator = ZERO->RemoveChild(nullptr);
    EXPECT_EQ(interator, ZERO->children_.end());
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg036
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg036, TestSize.Level1)
{
    /**
     * @tc.steps: step1. GetChildAtIndex and set input is -1
     * @tc.expected: the return value is return nullptr
     */
    RefPtr<UINode> retChildAtIndex = ZERO->GetChildAtIndex(-1);
    EXPECT_EQ(retChildAtIndex, nullptr);
}

/**
 * @tc.name: UINodeTestNg037
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg037, TestSize.Level1)
{
    /**
     * @tc.steps: step1. ReplaceChild
     * @tc.expected: children_.size() is 0
     */
    ZERO->ReplaceChild(nullptr, nullptr);
    EXPECT_EQ(ZERO->children_.size(), 0);
}

/**
 * @tc.name: UINodeTestNg038
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg038, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the MarkDirtyNode.
     * @tc.expected: the MarkDirtyNode function is run ok.
     */
    PropertyChangeFlag FLAG = PROPERTY_UPDATE_NORMAL;
    ZERO->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;
    ONE->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;
    TWO->layoutProperty_->propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;

    ONE->parent_ = ZERO;
    TWO->parent_ = ONE;
    ZERO->MarkNeedFrameFlushDirty(FLAG);
    EXPECT_NE(ONE->parent_.Upgrade(), nullptr);
    EXPECT_NE(TWO->parent_.Upgrade(), nullptr);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg039
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg039, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the CreateLayoutWrapper
     * @tc.expected: the return value is null
     */
    RefPtr<LayoutWrapperNode> retLayoutWrapper = ZERO->UINode::CreateLayoutWrapper(true, true);
    EXPECT_EQ(retLayoutWrapper, nullptr);
    /**
     * @tc.steps: step2. add one child for ZERO and call CreateLayoutWrapper
     * @tc.expected: the return value is null
     */
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    ZERO->AddChild(testNode, 1, false);
    retLayoutWrapper = ZERO->UINode::CreateLayoutWrapper(true, true);
    testNode->AddChild(ONE, 1, false);
    retLayoutWrapper = ZERO->UINode::CreateLayoutWrapper(true, true);
    EXPECT_NE(retLayoutWrapper, nullptr);
    ZERO->Clean();
}

/**
 * @tc.name: UINodeTestNg040
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg040, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set onMainTree_ is true and call AddChild
     * @tc.expected: children_.size() is 2
     */
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto it = std::find(ZERO->children_.begin(), ZERO->children_.end(), ZERO);
    ZERO->onMainTree_ = true;
    ZERO->context_ = AceType::RawPtr(context);
    ZERO->DoAddChild(it, ONE, false);
    EXPECT_EQ(ZERO->children_.size(), 1);
    ZERO->DoAddChild(it, TWO, true);
    EXPECT_EQ(ZERO->children_.size(), 2);
    ZERO->onMainTree_ = false;
    ZERO->context_ = nullptr;
}

/**
 * @tc.name: UINodeTestNg042
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg042, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create some node
     */
    auto parent = FrameNode::CreateFrameNode(V2::COMMON_VIEW_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode(V2::COMMON_VIEW_ETS_TAG, 3, AceType::MakeRefPtr<Pattern>());
    auto child2 = FrameNode::CreateFrameNode(V2::COMMON_VIEW_ETS_TAG, 4, AceType::MakeRefPtr<Pattern>());
    /**
     * @tc.steps: step2. call AddDisappearingChild with different condition
     * @tc.expected: disappearingChildren_.size() is 2
     */
    parent->AddDisappearingChild(child);
    child2->isDisappearing_ = true;
    parent->AddDisappearingChild(child2);
    parent->AddDisappearingChild(child);
    EXPECT_EQ(parent->disappearingChildren_.size(), 2);
    /**
     * @tc.steps: step3. call RemoveDisappearingChild with different condition
     * @tc.expected: disappearingChildren_.size() is 1
     */
    parent->RemoveDisappearingChild(child);
    child->isDisappearing_ = true;
    parent->RemoveDisappearingChild(child);
    child = nullptr;
    parent->RemoveDisappearingChild(child);
    EXPECT_EQ(parent->disappearingChildren_.size(), 1);
}

/**
 * @tc.name: UINodeTestNg043
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg043, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create some node
     */
    auto parent = FrameNode::CreateFrameNode("parent", 1, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child", 3, AceType::MakeRefPtr<Pattern>());
    parent->AddChild(child);
    /**
     * @tc.steps: step2. call GetFrameChildByIndex
     * @tc.expected: return nullptr
     */

    LayoutConstraintF parentLayoutConstraint;
    parentLayoutConstraint.maxSize.SetWidth(0);
    parentLayoutConstraint.maxSize.SetHeight(0);
    PerformanceCheckNodeMap un_Map;
    un_Map.emplace(0, PerformanceCheckNode());
    parent->UINode::OnSetCacheCount(3, parentLayoutConstraint);
    parent->UINode::DoRemoveChildInRenderTree(0, true);
    parent->UINode::DoRemoveChildInRenderTree(0, false);
    parent->UINode::DoRemoveChildInRenderTree(5, false);
    parent->UINode::GetFrameChildByIndex(0, false);
    EXPECT_FALSE(parent->UINode::GetDisappearingChildById("", 0));
    EXPECT_FALSE(parent->UINode::GetFrameChildByIndex(5, false));
}

/**
 * @tc.name: UINodeTestNg044
 * @tc.desc: Test ui node method of instanceid
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestNg044, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a uinode
     */
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    ASSERT_NE(testNode, nullptr);

    int32_t testId = 0;
    testNode->RegisterUpdateJSInstanceCallback([&testId](int32_t newId) { testId = newId; });

    /**
     * @tc.steps: step2. attach context
     */
    testNode->AttachContext(AceType::RawPtr(context), true);
    EXPECT_EQ(testNode->context_, AceType::RawPtr(context));
    EXPECT_EQ(testNode->instanceId_, context->GetInstanceId());
    EXPECT_EQ(testId, context->GetInstanceId());

    /**
     * @tc.steps: step3. detach context
     */
    testNode->DetachContext(true);
    EXPECT_EQ(testNode->context_, nullptr);
}
/**
 * @tc.name: UINodeTestGetHostPageId
 * @tc.desc: Test ui node method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetHostPageId, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call the MountToParent and set hostPageId_ is 0
     * @tc.expected: step2. mount failure
     */
    ZERO->hostPageId_ = 0;
    ONE->MountToParent(ZERO, 1, false);
    int retPageId = ONE->GetHostPageId();
    EXPECT_EQ(retPageId, 0);
    ONE->Clean();
    /**
     * @tc.steps: step2. call the MountToParent and set hostPageId_ is 0
     * @tc.expected: mount sucess and pageid is 1
     */
    ZERO->hostPageId_ = 1;
    ZERO->SetInDestroying();
    ONE->MountToParent(ZERO, 1, false);
    retPageId = ONE->GetHostPageId();
    EXPECT_EQ(retPageId, 1);
    ZERO->SetDestroying(false);
    ONE->Clean();
    ZERO->Clean();
}

/**
 * @tc.name: GetCurrentCustomNodeInfo001
 * @tc.desc: Test ui node method GetCurrentCustomNodeInfo
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, GetCurrentCustomNodeInfo001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent_test", parentId, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child_test", childId, AceType::MakeRefPtr<Pattern>());
    parent->AddChild(child);

    /**
     * @tc.steps: step2. call GetCurrentCustomNodeInfo
     * @tc.expected: return ""
     */
    std::string rusult = parent->UINode::GetCurrentCustomNodeInfo();
    EXPECT_EQ(rusult, "");
}

/**
 * @tc.name: GetCurrentCustomNodeInfo002
 * @tc.desc: Test ui node method GetCurrentCustomNodeInfo
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, GetCurrentCustomNodeInfo002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create custome node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childTwoId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = CustomNode::CreateCustomNode(parentId, "parent");
    auto child = CustomNode::CreateCustomNode(childId, "child");
    auto childTwo = CustomNode::CreateCustomNode(childTwoId, "child_two");
    parent->AddChild(child);
    parent->AddChild(childTwo);

    /**
     * @tc.steps: step2. cover branch parent is custome and call GetCurrentCustomNodeInfo
     * @tc.expected: return ""
     */
    std::string rusult = parent->UINode::GetCurrentCustomNodeInfo();
    EXPECT_EQ(rusult, "");
}

/**
 * @tc.name: GetFilePath001
 * @tc.desc: Test ui node method GetCurrentCustomNodeInfo
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, GetFilePath001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = FrameNode::CreateFrameNode("filePathNode", parentId, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(node, nullptr);
    node->tag_ = V2::COMMON_VIEW_ETS_TAG;

    node->SetFilePath("abc");
    EXPECT_EQ(node->GetFilePath(), "");
    node->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    node->SetFilePath("abc");
    EXPECT_EQ(node->GetFilePath(), "abc");
}

/**
 * @tc.name: GetFilePath002
 * @tc.desc: Test ui node method GetCurrentCustomNodeInfo
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, GetFilePath002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = FrameNode::CreateFrameNode("filePathNode", parentId, AceType::MakeRefPtr<Pattern>(), true);
    node->tag_ = V2::COMMON_VIEW_ETS_TAG;

    node->SetFilePath("a/b/c");
    EXPECT_EQ(node->GetFilePath(), "");
    node->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    node->SetFilePath("a/b/c");
    EXPECT_EQ(node->GetFilePath(), "a/b/c");
}

/**
 * @tc.name: GetPerformanceCheckData001
 * @tc.desc: Test ui node method GetCurrentCustomNodeInfo
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, GetPerformanceCheckData001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    parent->tag_ = V2::COMMON_VIEW_ETS_TAG;
    parent->nodeInfo_ = std::make_unique<PerformanceCheckNode>();

    /**
     * @tc.steps: step2. construct parameter performanceCheckNodeMap and call GetPerformanceCheckData
     * @tc.expected: isBuildByJS_ is false
     */
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    PerformanceCheckNodeMap nodeMap;
    PerformanceCheckNode performanceCheckNode = PerformanceCheckNode();
    nodeMap.emplace(nodeId, performanceCheckNode);

    parent->UINode::GetPerformanceCheckData(nodeMap);
    EXPECT_FALSE(parent->isBuildByJS_);

    /**
     * @tc.steps: step3. change parent tag_ and call GetPerformanceCheckData
     * @tc.expected: isBuildByJS_ is true
     */
    parent->tag_ = V2::MENU_ETS_TAG;
    parent->SetBuildByJs(true);
    parent->UINode::GetPerformanceCheckData(nodeMap);
    EXPECT_TRUE(parent->isBuildByJS_);
}

/**
 * @tc.name: GetPerformanceCheckData002
 * @tc.desc: Test ui node method GetCurrentCustomNodeInfo
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, GetPerformanceCheckData002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and childframe node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);

    parent->tag_ = V2::JS_FOR_EACH_ETS_TAG;
    parent->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    child->tag_ = V2::COMMON_VIEW_ETS_TAG;
    child->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    parent->AddChild(child);

    /**
     * @tc.steps: step2.  construct parameter performanceCheckNodeMap and call GetPerformanceCheckData
     * @tc.expected: isBuildByJS_ is false
     */
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    PerformanceCheckNodeMap nodeMap;
    PerformanceCheckNode performanceCheckNode = PerformanceCheckNode();
    nodeMap.emplace(nodeId, performanceCheckNode);

    parent->UINode::GetPerformanceCheckData(nodeMap);
    EXPECT_FALSE(parent->isBuildByJS_);

    /**
     * @tc.steps: step3. change child tag_ and call GetPerformanceCheckData
     * @tc.expected: isBuildByJS_ is false
     */
    child->tag_ = V2::JS_FOR_EACH_ETS_TAG;
    parent->UINode::GetPerformanceCheckData(nodeMap);
    EXPECT_FALSE(parent->isBuildByJS_);
}
HWTEST_F(UINodeTestNg, GetPerformanceCheckData003, TestSize.Level1)
{
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childTwoId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);
    auto childTwo = FrameNode::CreateFrameNode("childTwo", childTwoId, AceType::MakeRefPtr<Pattern>(), true);
    parent->tag_ = V2::JS_FOR_EACH_ETS_TAG;
    parent->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    child->tag_ = V2::COMMON_VIEW_ETS_TAG;
    child->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    childTwo->tag_ = V2::COMMON_VIEW_ETS_TAG;
    childTwo->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    parent->AddChild(child);
    parent->AddChild(childTwo);

    /**
     * @tc.steps: step2.  construct parameter performanceCheckNodeMap and call GetPerformanceCheckData
     * @tc.expected: isBuildByJS_ is false
     */
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    PerformanceCheckNodeMap nodeMap;
    PerformanceCheckNode performanceCheckNode = PerformanceCheckNode();
    nodeMap.emplace(nodeId, performanceCheckNode);

    parent->UINode::GetPerformanceCheckData(nodeMap);
    EXPECT_FALSE(parent->isBuildByJS_);

    /**
     * @tc.steps: step3. change child tag_ and call GetPerformanceCheckData
     * @tc.expected: isBuildByJS_ is false
     */
    child->tag_ = V2::JS_FOR_EACH_ETS_TAG;
    parent->UINode::GetPerformanceCheckData(nodeMap);
    EXPECT_FALSE(parent->isBuildByJS_);
}
HWTEST_F(UINodeTestNg, UpdateConfigurationUpdate001, TestSize.Level1)
{
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    parent->tag_ = V2::COMMON_VIEW_ETS_TAG;
    parent->nodeInfo_ = std::make_unique<PerformanceCheckNode>();

    /**
     * @tc.steps: step2.  construct parameter configurationChange and call UpdateConfigurationUpdate
     * @tc.expected: cover branch needCallChildrenUpdate_ is true
     */
    ConfigurationChange configurationChange;
    parent->UINode::UpdateConfigurationUpdate(configurationChange);
    EXPECT_TRUE(parent->needCallChildrenUpdate_);

    /**
     * @tc.steps: step3. create child frame node and call UpdateConfigurationUpdate
     * @tc.expected: cover branch children is not empty
     */
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childTwoId = ElementRegister::GetInstance()->MakeUniqueId();
    auto child = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);
    auto childTwo = FrameNode::CreateFrameNode("childTwo", childTwoId, AceType::MakeRefPtr<Pattern>(), true);
    child->tag_ = V2::COMMON_VIEW_ETS_TAG;
    child->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    childTwo->tag_ = V2::COMMON_VIEW_ETS_TAG;
    childTwo->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    parent->AddChild(child);
    parent->AddChild(childTwo);
    parent->UINode::UpdateConfigurationUpdate(configurationChange);
    EXPECT_TRUE(parent->needCallChildrenUpdate_);

    /**
     * @tc.steps: step4. set needCallChildrenUpdate_ and call UpdateConfigurationUpdate
     * @tc.expected: cover branch needCallChildrenUpdate_ is false
     */
    parent->SetNeedCallChildrenUpdate(false);
    parent->UINode::UpdateConfigurationUpdate(configurationChange);
    EXPECT_FALSE(parent->needCallChildrenUpdate_);
}
HWTEST_F(UINodeTestNg, DumpTreeById001, TestSize.Level1)
{
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);

    parent->tag_ = V2::JS_FOR_EACH_ETS_TAG;
    parent->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    child->tag_ = V2::COMMON_VIEW_ETS_TAG;
    child->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    parent->AddChild(child);
    /**
     * @tc.steps: step2. call DumpTreeById
     * @tc.expected: cover branch GetDumpFile is nullptr and result is false
     */
    DumpLog::GetInstance().Reset();
    bool result = parent->UINode::DumpTreeById(0, "");
    EXPECT_FALSE(result);

    /**
     * @tc.steps: step3. set DumpFile and call DumpTreeById
     * @tc.expected: cover branch GetDumpFile is not nullptr and result is true
     */
    std::unique_ptr<std::ostream> ostream = std::make_unique<std::ostringstream>();
    ASSERT_NE(ostream, nullptr);
    DumpLog::GetInstance().SetDumpFile(std::move(ostream));

    result = parent->UINode::DumpTreeById(0, "");
    EXPECT_TRUE(result);
    DumpLog::GetInstance().Reset();
}
HWTEST_F(UINodeTestNg, DumpTreeById002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);

    parent->tag_ = V2::JS_FOR_EACH_ETS_TAG;
    parent->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    child->tag_ = V2::COMMON_VIEW_ETS_TAG;
    child->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    parent->AddChild(child);

    std::unique_ptr<std::ostream> ostream = std::make_unique<std::ostringstream>();
    ASSERT_NE(ostream, nullptr);
    DumpLog::GetInstance().SetDumpFile(std::move(ostream));

    /**
     * @tc.steps: step2. construt parameter and call DumpTreeById
     * @tc.expected: result is false
     */
    bool result = parent->UINode::DumpTreeById(0, "DumpTreeById002");
    EXPECT_FALSE(result);

    /**
     * @tc.steps: step3. change parameter and call DumpTreeById
     * @tc.expected: result is false
     */
    result = parent->UINode::DumpTreeById(1, "");
    EXPECT_TRUE(result);
}
HWTEST_F(UINodeTestNg, UINodeTestNg045, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);

    /**
     * @tc.steps: step2. call IsContextTransparent
     * @tc.expected: result is True
     */
    parent->AddChild(child);
    EXPECT_TRUE(parent->UINode::IsContextTransparent());
    int32_t count = 0;
    int32_t depth = 0;

    parent->GetPageNodeCountAndDepth(&count, &depth);
    EXPECT_EQ(parent->depth_, Infinity<int32_t>());

    auto child1 = FrameNode::CreateFrameNode(
        "child1", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
    auto child2 = FrameNode::CreateFrameNode(
        "child2", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
    child2->tag_ = V2::JS_VIEW_ETS_TAG;
    child1->AddChild(child2);
    child1->AddChild(ONE);
    std::list<int32_t> removedElmtId;
    parent->UINode::CollectRemovedChildren(child1->GetChildren(), removedElmtId, true);
    parent->UINode::GetFrameChildByIndexWithoutExpanded(0);
    parent->UINode::SetJSViewActive(false);
    parent->UINode::RenderCustomChild(0);
    std::vector<RefPtr<UINode>> res;
    parent->DFSAllChild(child1, res);
    EXPECT_EQ(res.size(), 2);
}
HWTEST_F(UINodeTestNg, UINodeTestNg046, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);

    /**
     * @tc.steps: step2. call IsContextTransparent
     * @tc.expected: result is True
     */
    parent->AddChild(child);
    parent->AddChild(ONE);

    auto child1 = FrameNode::CreateFrameNode(
        "child1", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
    auto child2 = FrameNode::CreateFrameNode(
        "child2", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>(), true);
    child2->tag_ = V2::JS_VIEW_ETS_TAG;
    child1->AddChild(child2);
    std::list<int32_t> removedElmtId;
    EXPECT_TRUE(parent->UINode::GetContextWithCheck());
    EXPECT_EQ(parent->UINode::GetFrameNodeIndex(child, true), 0);
    EXPECT_EQ(parent->UINode::GetFrameNodeIndex(child1, false), -1);
}
HWTEST_F(UINodeTestNg, UINodeTestNg047, TestSize.Level1)
{
    /**
     * @tc.steps: step1. AddChild,child not exsit and siblingNode exsit
     * @tc.expected: children_.size = 3
     */
    EXPECT_EQ(ONE->children_.size(), 0);
    ONE->Clean();
    EXPECT_EQ(ONE->children_.size(), 0);
    ONE->AddChild(TWO, 1, false);
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    auto testNode2 = TestNode::CreateTestNode(TEST_ID_TWO);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChildBefore(testNode2, testNode);
    EXPECT_EQ(ONE->children_.size(), 3);
    ONE->Clean();

    /**
     * @tc.steps: step2. AddChild, both child and siblingNode not exsit
     * @tc.expected: children_.size = 3
     */
    ONE->AddChild(TWO, 1, false);
    const int32_t testId3 = 23;
    auto testNode3 = TestNode::CreateTestNode(testId3);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChildBefore(testNode3, testNode2);
    EXPECT_EQ(ONE->children_.size(), 3);
    ONE->Clean();

    /**
     * @tc.steps: step3. AddChild,  child  exsit
     * @tc.expected: children_.size = 3
     */
    ONE->AddChild(TWO, 1, false);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChild(testNode3, 1, false);
    ONE->AddChildBefore(testNode, testNode3);
    EXPECT_EQ(ONE->children_.size(), 3);
    ONE->Clean();
}
HWTEST_F(UINodeTestNg, UINodeTestNg048, TestSize.Level1)
{
    /**
     * @tc.steps: step1. AddChild,child exsit
     * @tc.expected: children_.size = 3
     */
    EXPECT_EQ(ONE->children_.size(), 0);
    ONE->Clean();
    EXPECT_EQ(ONE->children_.size(), 0);
    ONE->AddChild(TWO, 1, false);
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    auto testNode2 = TestNode::CreateTestNode(TEST_ID_TWO);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChildAfter(testNode2, testNode);
    EXPECT_EQ(ONE->children_.size(), 3);
    ONE->Clean();

    /**
     * @tc.steps: step3. AddChild, both child and siblingNode not exsit
     * @tc.expected: children_.size = 3
     */
    ONE->AddChild(TWO, 1, false);
    const int32_t testId3 = 23;
    auto testNode3 = TestNode::CreateTestNode(testId3);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChildBefore(testNode3, testNode2);
    EXPECT_EQ(ONE->children_.size(), 3);
    ONE->Clean();

    /**
     * @tc.steps: step2. AddChild, addModalUiextension is false and modalUiextensionCount_ > 0
     * @tc.expected: children_.size = 0
     */
    EXPECT_EQ(ONE->children_.size(), 0);
    ONE->UpdateModalUiextensionCount(true);
    ONE->AddChild(TWO, 1, false, false, false);
    ONE->RemoveImmediately();
    EXPECT_EQ(ONE->children_.size(), 1);
}
HWTEST_F(UINodeTestNg, UINodeTestNg050, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add child and GetContextWithCheck
     * @tc.expected: ret != nullptr
     */
    ONE->AddChild(TWO, 1, false);
    PipelineContext* ret = ONE->GetContextWithCheck();
    ASSERT_TRUE(ret != nullptr);
    ONE->Clean();
}
HWTEST_F(UINodeTestNg, UINodeTestNg051, TestSize.Level1)
{
    /**
     * @tc.steps: step1. add child and excute CurrentFrameCount
     * @tc.expected: count == 0
     */
    ONE->AddChild(TWO, 1, false);
    int32_t count = ONE->CurrentFrameCount();
    ASSERT_TRUE(count == 1);
    int64_t idCurrent = ONE->GenerateAccessibilityId();
    int64_t id = ONE->GenerateAccessibilityId();
    ASSERT_TRUE(id == idCurrent + 1);
    ONE->Clean();
}
HWTEST_F(UINodeTestNg, UINodeTestNg052, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a uinode
     */
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    ASSERT_NE(testNode, nullptr);
    testNode->AddChild(TWO, 1, false);
    /**
     * @tc.steps: step2. attach context
     */
    testNode->AttachContext(AceType::RawPtr(context), true);
    EXPECT_EQ(testNode->context_, AceType::RawPtr(context));
    /**
     * @tc.steps: step3. detach context
     */
    testNode->DetachContext(true);
    EXPECT_EQ(testNode->context_, nullptr);
}
HWTEST_F(UINodeTestNg, UINodeTestNg053, TestSize.Level1)
{
    /**
     * @tc.steps: step1. GetChildAtIndex and retParent nullptr  0000
     * @tc.expected: GetChildAtIndex and retParent nullptr
     */
    ZERO->parent_ = nullptr;
    RefPtr<UINode> retParent = ZERO->GetParent();
    RefPtr<UINode> retChildAtIndex = ZERO->GetChildAtIndex(-1);
    ZERO->GetBestBreakPoint(retChildAtIndex, retParent);
    EXPECT_EQ(retParent, nullptr);
    EXPECT_EQ(retChildAtIndex, nullptr);

    /**
     * @tc.steps: step2. GetChildAtIndex and retParent not nullptr 1100
     * @tc.expected: retParent2 nullptr and retChildAtIndex2 point to ZERO
     */
    ZERO->parent_ = nullptr;
    auto testNode25 = TestNode::CreateTestNode(25);
    ZERO->AddChild(testNode25, 1, false);
    RefPtr<UINode> retChildAtIndex2 = ZERO->GetChildAtIndex(0);
    RefPtr<UINode> retParent2 = ZERO;
    testNode25->GetBestBreakPoint(retChildAtIndex2, retParent2);
    EXPECT_EQ(retParent2, 0);
    EXPECT_EQ(retChildAtIndex2->GetTag(), ZERO->GetTag());
    ZERO->Clean();

    /**
     * @tc.steps: step3. GetChildAtIndex and retParent not nullptr,child IsDisappearing is true 1010
     * @tc.expected: retParent3  and retChildAtIndex3 point to ZERO
     */
    ASSERT_TRUE(ZERO->children_.size() == 0);
    ZERO->parent_ = nullptr;
    ZERO->AddChild(ONE, 1, false);
    ZERO->AddDisappearingChild(ONE, 0);
    RefPtr<UINode> retChildAtIndex3 = ZERO->GetChildAtIndex(0);
    RefPtr<UINode> retParent3 = ONE->GetParent();
    ONE->GetBestBreakPoint(retChildAtIndex3, retParent3);
    EXPECT_EQ(retParent3, 1);
    EXPECT_EQ(retChildAtIndex3->GetTag(), ONE->GetTag());
    ZERO->Clean();

    /**
     * @tc.steps: step4. GetChildAtIndex and retParent not nullptr, child testNode IsDisappearing is true 1110
     * @tc.expected: retParent4 point to ZERO and retChildAtIndex4 point to testNode
     */
    ZERO->parent_ = nullptr;
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    ZERO->AddChild(testNode, 1, false);
    testNode->AddChild(TWO, 1, false);
    ZERO->AddDisappearingChild(testNode, 0);
    RefPtr<UINode> retChildAtIndex4 = testNode->GetChildAtIndex(0);
    RefPtr<UINode> retParent4 = testNode;
    TWO->GetBestBreakPoint(retChildAtIndex4, retParent4);
    EXPECT_EQ(retParent4->GetTag(), ZERO->GetTag());
    EXPECT_EQ(retChildAtIndex4->GetTag(), testNode->GetTag());
    ZERO->Clean();

    /**
     * @tc.steps: step5. GetChildAtIndex and retParent not nullptr,all child  Disappearing  true 1011
     * @tc.expected: retParent5  and retChildAtIndex5 do not change
     */
    ZERO->parent_ = nullptr;
    auto testNode1 = TestNode::CreateTestNode(TEST_ID_ONE);
    ZERO->AddChild(testNode1, 1, false);
    testNode1->AddChild(TWO, 1, false);
    ZERO->AddDisappearingChild(testNode1, 0);
    testNode1->AddDisappearingChild(TWO, 0);
    RefPtr<UINode> retChildAtIndex5 = testNode1->GetChildAtIndex(0);
    RefPtr<UINode> retParent5 = testNode1;
    TWO->GetBestBreakPoint(retChildAtIndex5, retParent5);
    EXPECT_EQ(retParent5->GetTag(), testNode1->GetTag());
    EXPECT_EQ(retChildAtIndex5->GetTag(), TWO->GetTag());
    ZERO->Clean();
}
HWTEST_F(UINodeTestNg, UINodeTestNg054, TestSize.Level1)
{
    /**
     * @tc.steps: step1. GetChildAtIndex and retParent not nullptr,all child  Disappearing  true 1111
     * @tc.expected: retParent point to  testNode3 and retChildAtIndex point to  testNode4
     */
    ZERO->parent_ = nullptr;
    auto testNode3 = TestNode::CreateTestNode(TEST_ID_ONE);
    auto testNode4 = TestNode::CreateTestNode(TEST_ID_TWO);
    auto testNode5 = TestNode::CreateTestNode(23);
    ZERO->AddChild(testNode3, 1, false);
    testNode3->AddChild(testNode4, 1, false);
    testNode4->AddChild(testNode5, 1, false);
    ZERO->AddDisappearingChild(testNode3, 0);
    testNode3->AddDisappearingChild(testNode4, 0);
    RefPtr<UINode> retChildAtIndex = testNode4->GetChildAtIndex(0);
    RefPtr<UINode> retParent = testNode4;
    testNode4->GetBestBreakPoint(retChildAtIndex, retParent);
    EXPECT_EQ(retParent->GetTag(), testNode3->GetTag());
    EXPECT_EQ(retChildAtIndex->GetTag(), testNode4->GetTag());
    ZERO->Clean();
}
HWTEST_F(UINodeTestNg, UINodeTestNg055, TestSize.Level1)
{
    /**
     * @tc.steps: step1. child isDisappearing_ is false, not in ModifyChildren
     * @tc.expected: testNode3 has been deleted
     */
    ZERO->parent_ = nullptr;
    auto testNode1 = TestNode::CreateTestNode(TEST_ID_ONE);
    auto testNode2 = TestNode::CreateTestNode(TEST_ID_TWO);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    ZERO->AddChild(testNode1, 1, false);
    testNode1->AddChild(testNode2, 1, false);
    testNode2->AddChild(testNode3, 1, false);
    testNode3->RemoveFromParentCleanly(testNode3, testNode2);
    EXPECT_EQ(testNode2->children_.size(), 0);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode2->AddChild(testNode3, 1, false);
    testNode4->RemoveFromParentCleanly(testNode4, testNode2);
    EXPECT_EQ(testNode2->children_.size(), 1);
    ZERO->Clean();

    /**
     * @tc.steps: step2. child isDisappearing_ is true
     * @tc.expected: child isDisappearing_ is false
     */
    ZERO->parent_ = nullptr;
    auto testNode5 = TestNode::CreateTestNode(25);
    auto testNode6 = TestNode::CreateTestNode(26);
    const RefPtr<FrameNode> testNode7 =
        FrameNode::CreateFrameNode("testNode7", 1, AceType::MakeRefPtr<Pattern>(), true);
    ZERO->AddChild(testNode5, 1, false);
    testNode5->AddChild(testNode6, 1, false);
    testNode6->AddChild(testNode7, 1, false);
    testNode6->AddDisappearingChild(testNode7, 0);
    testNode7->RemoveFromParentCleanly(testNode7, testNode6);
    EXPECT_EQ(testNode7->isDisappearing_, false);
    ZERO->Clean();
}
HWTEST_F(UINodeTestNg, UINodeTestNg057, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a uinode and add child,skipSubAutoFillContainer is false
     * @tc.expected: expect no exception
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(nullptr, 1, false);
    auto viewDataWrap = ViewDataWrap::CreateViewDataWrap();
    testNode1->DumpViewDataPageNodes(viewDataWrap, false);
    ZERO->Clean();

    /**
     * @tc.steps: step2. construct a uinode and add child,skipSubAutoFillContainer is true
     * @tc.expected: expect no exception
     */
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode2", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNodePage = FrameNode::CreateFrameNode("page", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode3->AddChild(testNode4, 1, false);
    testNode3->AddChild(nullptr, 1, false);
    testNode3->AddChild(testNodePage, 1, false);
    auto viewDataWrap2 = ViewDataWrap::CreateViewDataWrap();
    DumpLog::GetInstance().result_.clear();
    testNode3->DumpViewDataPageNodes(viewDataWrap2, true);
    ZERO->Clean();
    EXPECT_NE(DumpLog::GetInstance().result_.find("testNode2"), std::string::npos);
}
HWTEST_F(UINodeTestNg, UINodeTestNg058, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a FrameNode with Disappearing child and OverlayNode child
     * @tc.expected: expect no exception
     */
    ZERO->parent_ = nullptr;
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 1, AceType::MakeRefPtr<Pattern>(), true);
    ZERO->AddChild(testNode1, 1, false);
    ZERO->AddChild(testNode2, 1, false);
    ZERO->AddDisappearingChild(testNode1, 0);
    testNode1->SetOverlayNode(testNode3);
    testNode1->AddDisappearingChild(testNode4, 0);
    DumpLog::GetInstance().result_.clear();
    testNode1->DumpTree(0);
    ZERO->Clean();
    EXPECT_NE(DumpLog::GetInstance().result_.find("testNode1"), std::string::npos);
}
HWTEST_F(UINodeTestNg, UINodeTestNg059, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a FrameNode with Disappearing child
     * @tc.expected: expect no exception
     */
    ZERO->parent_ = nullptr;
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    ZERO->AddChild(testNode1, 1, false);
    ZERO->AddChild(testNode2, 1, false);
    ZERO->AddDisappearingChild(testNode1, 0);
    testNode1->AddChild(testNode3, 0);
    testNode1->AddDisappearingChild(testNode4, 0);
    testNode1->DumpTreeById(0, "3");
    DumpLog::GetInstance().result_.clear();
    testNode1->DumpTreeById(0, "4");
    ZERO->Clean();
    EXPECT_NE(DumpLog::GetInstance().result_.find("testNode1"), std::string::npos);
}
HWTEST_F(UINodeTestNg, UINodeTestNg060, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a FrameNode with child
     * @tc.expected: expect no exception
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    RefPtr<LayoutWrapperNode> retLayoutWrapper = testNode1->UINode::CreateLayoutWrapper(true, true);
    testNode1->UINode::AdjustLayoutWrapperTree(retLayoutWrapper, false, false);
    EXPECT_EQ(testNode1->GetChildren().size(), 3);
}
HWTEST_F(UINodeTestNg, UINodeTestNg061, TestSize.Level1)
{
    /**
     * @tc.steps: step1. construct a FrameNode
     * @tc.expected: expect no exception
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode1->UINode::CreateExportTextureInfoIfNeeded();
    EXPECT_EQ(testNode1->GetExportTextureInfo() != nullptr, true);
    testNode1->UINode::CreateExportTextureInfoIfNeeded();
    EXPECT_EQ(testNode1->GetExportTextureInfo() != nullptr, true);
}
HWTEST_F(UINodeTestNg, UINodeTestNg062, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create custome node,SetIsV2 false,isLazyForEachNode true
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childTwoId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = CustomNode::CreateCustomNode(parentId, "parent");
    auto child = CustomNode::CreateCustomNode(childId, "child");
    auto childTwo = CustomNode::CreateCustomNode(childTwoId, "child_two");
    parent->AddChild(child);
    parent->AddChild(childTwo);
    parent->UINode::SetJSViewActive(true, true);
    child->SetIsV2(true);
    parent->UINode::SetJSViewActive(true, true);
    EXPECT_TRUE(child->GetJsActive());
}
HWTEST_F(UINodeTestNg, UINodeTestNg063, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create custome node,SetIsV2 false,isLazyForEachNode true
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    testNode1->OnRecycle();
    testNode1->OnReuse();
    testNode1->PaintDebugBoundaryTreeAll(true);
    bool ret = testNode1->IsContextTransparent();
    EXPECT_EQ(ret, true);
}
HWTEST_F(UINodeTestNg, UINodeTestNg064, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create node without child
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    std::vector<RefPtr<UINode>> ret;
    testNode1->DFSAllChild(testNode1, ret);
    EXPECT_EQ(ret.size(), 1);
    ret.clear();

    /**
     * @tc.steps: step2. create node with child
     */
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    testNode1->DFSAllChild(testNode1, ret);
    EXPECT_EQ(ret.size(), 3);
    ret.clear();
}
HWTEST_F(UINodeTestNg, UINodeTestNg065, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create FrameNode with child
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    int32_t* count = new int32_t(0);
    int32_t* depth = new int32_t(0);
    testNode1->GetPageNodeCountAndDepth(count, depth);
    EXPECT_EQ(*count, 4);
    delete count;
    delete depth;
}
HWTEST_F(UINodeTestNg, UINodeTestNg066, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create FrameNode with child
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode5 =
        FrameNode::CreateFrameNode("testNode5", 5, AceType::MakeRefPtr<Pattern>(), true);
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    testNode2->AddChild(testNode5, 1, false);
    testNode2->SetIsRootBuilderNode(true);
    std::list<int32_t> removedElmtId;
    testNode1->CollectRemovedChildren(testNode1->GetChildren(), removedElmtId, true);
    EXPECT_EQ(removedElmtId.size(), 2);
    testNode2->CollectRemovedChildren(testNode2->GetChildren(), removedElmtId, true);
    EXPECT_EQ(removedElmtId.size(), 3);
}
HWTEST_F(UINodeTestNg, UINodeTestNg067, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create FrameNode with child
     */
    auto testNode1 = TestNode::CreateTestNode(21);
    auto testNode2 = TestNode::CreateTestNode(22);
    auto testNode3 = TestNode::CreateTestNode(23);
    auto testNode4 = TestNode::CreateTestNode(24);
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    RefPtr<UINode> ret = testNode1->GetFrameChildByIndexWithoutExpanded(4);
    EXPECT_EQ(ret == nullptr, true);
}
HWTEST_F(UINodeTestNg, UINodeTestNg068, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create custome node,SetIsV2 false,isLazyForEachNode true
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childTwoId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = CustomNode::CreateCustomNode(parentId, "parent");
    auto child = CustomNode::CreateCustomNode(childId, "child");
    auto childTwo = CustomNode::CreateCustomNode(childTwoId, "child_two");
    auto childThree = TestNode::CreateTestNode(24);
    ExtraInfo extraInfo;
    extraInfo.page = "1";
    childTwo->SetExtraInfo(extraInfo);
    parent->AddChild(child);
    parent->AddChild(childTwo);
    parent->AddChild(childThree);
    std::shared_ptr<std::list<ExtraInfo>> extraInfos;
    parent->UINode::Build(extraInfos);
    extraInfos = std::make_shared<std::list<ExtraInfo>>();
    parent->UINode::Build(extraInfos);
    EXPECT_EQ(parent->GetChildren().size(), 3);
}
HWTEST_F(UINodeTestNg, UINodeTestNg069, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create FrameNode node,AddChild,AddDisappearingChild
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode5 =
        FrameNode::CreateFrameNode("testNode5", 5, AceType::MakeRefPtr<Pattern>(), true);
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    OffsetT<float> offset;
    std::list<RefPtr<FrameNode>> visibleList;
    testNode1->GenerateOneDepthVisibleFrameWithOffset(visibleList, offset);
    testNode1->AddDisappearingChild(testNode2, 1);
    testNode1->AddDisappearingChild(testNode3, 2);
    testNode1->AddDisappearingChild(testNode4, 3);
    testNode1->AddDisappearingChild(testNode5, 4);
    std::vector<RefPtr<FrameNode>> visibleNode;
    testNode1->GenerateOneDepthVisibleFrameWithTransition(visibleNode);
    testNode1->GenerateOneDepthVisibleFrameWithOffset(visibleList, offset);
    EXPECT_EQ(testNode1->GetChildren().size(), 3);
}
HWTEST_F(UINodeTestNg, UINodeTestNg070, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create FrameNode node and construct params
     */
    auto testNode1 = TestNode::CreateTestNode(21);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    PointT<float> globalPoint;
    PointT<float> parentLocalPoint;
    PointT<float> parentRevertPoint;
    TouchRestrict touchRestrict;
    MouseTestResult onMouseResult;
    MouseTestResult onHoverResult;
    RefPtr<FrameNode> hoverNode;
    HitTestResult ret =
        testNode1->UINode::MouseTest(globalPoint, parentLocalPoint, onMouseResult, onHoverResult, hoverNode);
    EXPECT_EQ(ret == HitTestResult::BUBBLING, true);
    AxisTestResult onAxisResult;
    HitTestResult ret2 =
        testNode1->UINode::AxisTest(globalPoint, parentLocalPoint, parentRevertPoint, touchRestrict, onAxisResult);
    EXPECT_EQ(ret2 == HitTestResult::OUT_OF_REGION, true);
}
HWTEST_F(UINodeTestNg, UINodeTestNg071, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create FrameNode node and construct params
     */
    auto testNode1 = TestNode::CreateTestNode(21);
    auto child = TestNode::CreateTestNode(22);
    testNode1->SetAccessibilityNodeVirtual();
    EXPECT_EQ(testNode1->IsAccessibilityVirtualNode(), true);
    testNode1->SetAccessibilityVirtualNodeParent(child);
    auto weakResult = testNode1->GetVirtualNodeParent();
    auto result = weakResult.Upgrade();
    ASSERT_NE(result, nullptr);
}
HWTEST_F(UINodeTestNg, UINodeTestNg072, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create FrameNode node and construct params
     */
    ZERO->hostPageId_ = 0;
    ZERO->SetInDestroying();
    EXPECT_NE(ZERO->OnRemoveFromParent(false), false);
    ZERO->SetDestroying(false);
    ZERO->Clean();
}
HWTEST_F(UINodeTestNg, GetPerformanceCheckData004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and childframe node
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childIdId2 = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);
    auto child2 = FrameNode::CreateFrameNode("child2", childIdId2, AceType::MakeRefPtr<Pattern>(), true);

    parent->tag_ = V2::JS_FOR_EACH_ETS_TAG;
    parent->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    child->tag_ = V2::COMMON_VIEW_ETS_TAG;
    child->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    parent->AddChild(child);

    /**
     * @tc.steps: step2.  construct parameter performanceCheckNodeMap and call GetPerformanceCheckData
     * @tc.expected: isBuildByJS_ is false
     */
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    PerformanceCheckNodeMap nodeMap;
    PerformanceCheckNode performanceCheckNode = PerformanceCheckNode();
    nodeMap.emplace(nodeId, performanceCheckNode);
    child->UINode::GetPerformanceCheckData(nodeMap);
    child2->tag_ = V2::COMMON_VIEW_ETS_TAG;
    child2->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    child->AddChild(child2, 1, false);
    auto childId4 = ElementRegister::GetInstance()->MakeUniqueId();
    auto child4 = FrameNode::CreateFrameNode("child4", childId4, AceType::MakeRefPtr<Pattern>(), true);
    child4->tag_ = V2::JS_FOR_EACH_ETS_TAG;
    child4->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    child->AddChild(child4, 1, false);
    // grandChildren exist
    auto childIdId3 = ElementRegister::GetInstance()->MakeUniqueId();
    auto child3 = FrameNode::CreateFrameNode("child3", childIdId3, AceType::MakeRefPtr<Pattern>(), true);
    child3->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    child2->AddChild(child3);
    child->UINode::GetPerformanceCheckData(nodeMap);

    /**
     * @tc.steps: step3. change child tag_ and call GetPerformanceCheckData
     * @tc.expected: isBuildByJS_ is false
     */
    child->tag_ = V2::JS_FOR_EACH_ETS_TAG;
    child->UINode::GetPerformanceCheckData(nodeMap);
    EXPECT_EQ(child->nodeInfo_->nodeTag, "ForEach");
}
HWTEST_F(UINodeTestNg, GetPerformanceCheckData005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a parent without nodeInfo and a child with nodeInfo
     */
    auto parentId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parent = FrameNode::CreateFrameNode("parent", parentId, AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);
    parent->nodeInfo_.reset();
    child->nodeInfo_ = std::make_unique<PerformanceCheckNode>();
    child->SetBuildByJs(true);
    parent->AddChild(child);

    /**
     * @tc.steps: step2. collect performance check data from the parent
     * @tc.expected: skip the parent and continue collecting the child
     */
    PerformanceCheckNodeMap nodeMap;
    parent->UINode::GetPerformanceCheckData(nodeMap);

    EXPECT_EQ(nodeMap.count(parentId), 0);
    ASSERT_EQ(nodeMap.count(childId), 1);
    EXPECT_EQ(nodeMap.at(childId).nodeTag, "child");
}
HWTEST_F(UINodeTestNg, CollectCleanedChildren, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set API13.
     */
    int originApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_THIRTEEN);

    /**
     * @tc.steps: step2. create FrameNode with child
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode5 =
        FrameNode::CreateFrameNode("testNode5", 5, AceType::MakeRefPtr<Pattern>(), true);

    /**
     * @tc.steps: step3. add child
     */
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    testNode2->AddChild(testNode5, 1, false);

    /**
     * @tc.steps: step4. test CollectCleanedChildren.
     */
    testNode2->isDisappearing_ = true;
    std::list<int32_t> removedElmtId2;
    std::list<int32_t> reservedElmtIds;
    testNode1->CollectCleanedChildren(testNode1->GetChildren(), removedElmtId2, reservedElmtIds, true);
    EXPECT_EQ(removedElmtId2.size(), 4);
    testNode2->CollectCleanedChildren(testNode2->GetChildren(), removedElmtId2, reservedElmtIds, false);
    EXPECT_EQ(removedElmtId2.size(), 5);

    /**
     * @tc.steps: step5. revert to the origin API.
     */
    AceApplicationInfo::GetInstance().SetApiTargetVersion(originApiVersion);
}
HWTEST_F(UINodeTestNg, CollectRemovedChildren001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set API12.
     */
    int originApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWELVE);

    /**
     * @tc.steps: step2. create FrameNode with child
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode5 =
        FrameNode::CreateFrameNode("testNode5", 5, AceType::MakeRefPtr<Pattern>(), true);

    /**
     * @tc.steps: step3. add child
     */
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    testNode2->AddChild(testNode5, 1, false);

    /**
     * @tc.steps: step4. test CollectRemovedChildren.
     */
    testNode2->isDisappearing_ = true;
    std::list<int32_t> removedElmtId1;
    testNode1->CollectRemovedChildren(testNode1->GetChildren(), removedElmtId1, true);
    EXPECT_EQ(removedElmtId1.size(), 2);
    testNode2->CollectRemovedChildren(testNode2->GetChildren(), removedElmtId1, true);
    EXPECT_EQ(removedElmtId1.size(), 3);

    /**
     * @tc.steps: step5. revert to the origin API.
     */
    AceApplicationInfo::GetInstance().SetApiTargetVersion(originApiVersion);
}
HWTEST_F(UINodeTestNg, CollectRemovedChildren002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set API13.
     */
    int originApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_THIRTEEN);

    /**
     * @tc.steps: step2. create FrameNode with child
     */
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode("testNode1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 3, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 4, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode5 =
        FrameNode::CreateFrameNode("testNode5", 5, AceType::MakeRefPtr<Pattern>(), true);

    /**
     * @tc.steps: step3. add child
     */
    testNode1->AddChild(testNode2, 1, false);
    testNode1->AddChild(testNode3, 1, false);
    testNode1->AddChild(testNode4, 1, false);
    testNode2->AddChild(testNode5, 1, false);

    /**
     * @tc.steps: step4. test CollectRemovedChildren.
     */
    testNode2->isDisappearing_ = true;
    std::list<int32_t> removedElmtId2;
    testNode1->CollectRemovedChildren(testNode1->GetChildren(), removedElmtId2, true);
    EXPECT_EQ(removedElmtId2.size(), 4);
    testNode2->CollectRemovedChildren(testNode2->GetChildren(), removedElmtId2, false);
    EXPECT_EQ(removedElmtId2.size(), 5);

    /**
     * @tc.steps: step5. revert to the origin API.
     */
    AceApplicationInfo::GetInstance().SetApiTargetVersion(originApiVersion);
}
HWTEST_F(UINodeTestNg, IsAutoFillContainerNode001, TestSize.Level1)
{
    const RefPtr<FrameNode> testNode1 =
        FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>(), false);
    EXPECT_TRUE(testNode1->IsAutoFillContainerNode());
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode(V2::NAVDESTINATION_VIEW_ETS_TAG, 2, AceType::MakeRefPtr<Pattern>(), false);
    EXPECT_TRUE(testNode2->IsAutoFillContainerNode());
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 3, AceType::MakeRefPtr<Pattern>(), false);
    EXPECT_TRUE(testNode3->IsAutoFillContainerNode());
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode(V2::SHEET_PAGE_TAG, 4, AceType::MakeRefPtr<Pattern>(), false);
    EXPECT_TRUE(testNode4->IsAutoFillContainerNode());
    const RefPtr<FrameNode> testNode5 =
        FrameNode::CreateFrameNode(V2::MODAL_PAGE_TAG, 5, AceType::MakeRefPtr<Pattern>(), false);
    EXPECT_TRUE(testNode5->IsAutoFillContainerNode());
    const RefPtr<FrameNode> testNode6 =
        FrameNode::CreateFrameNode(V2::POPUP_ETS_TAG, 6, AceType::MakeRefPtr<Pattern>(), false);
    EXPECT_TRUE(testNode6->IsAutoFillContainerNode());
    const RefPtr<FrameNode> testNode7 =
        FrameNode::CreateFrameNode("OTHER_TAG", 7, AceType::MakeRefPtr<Pattern>(), false);
    EXPECT_FALSE(testNode7->IsAutoFillContainerNode());
}
HWTEST_F(UINodeTestNg, AddFunc_API01, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode->AddChild(TWO, 1, false);
    testNode->AddChild(THREE, 1, false);
    std::list<RefPtr<UINode>>::iterator itr = testNode->children_.end();
    testNode->CanAddChildWhenTopNodeIsModalUec(itr);

    /**
     * @tc.steps: step2. change function parameters.
     */
    itr = testNode->children_.begin();
    testNode->CanAddChildWhenTopNodeIsModalUec(itr);
    itr = testNode->children_.begin();
    itr++;
    TWO->isAllowAddChildBelowModalUec_ = false;
    TWO->tag_ = V2::MODAL_PAGE_TAG;
    THREE->isAllowAddChildBelowModalUec_ = false;
    THREE->tag_ = V2::MODAL_PAGE_TAG;

    /**
     * @tc.steps: step3. test CanAddChildWhenTopNodeIsModalUec.
     */
    bool res = testNode->CanAddChildWhenTopNodeIsModalUec(itr);
    EXPECT_EQ(res, true);
}
HWTEST_F(UINodeTestNg, AddFunc_API02, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    EXPECT_EQ(testNode->children_.size(), 0);
    auto node = TestNode::CreateTestNode(TEST_ID_ONE);
    auto node2 = TestNode::CreateTestNode(TEST_ID_TWO);
    testNode->AddChild(node, 1, false);

    /**
     * @tc.steps: step2. test CanAddChildWhenTopNodeIsModalUec.
     */
    testNode->AddChildAfter(node, node);
    EXPECT_EQ(testNode->children_.size(), 1);
    testNode->AddChildAfter(node2, node);
    EXPECT_EQ(testNode->children_.size(), 2);
    testNode->Clean(false);
}
HWTEST_F(UINodeTestNg, AddFunc_API03, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    ONE->AddChild(TWO, 1, false);
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    auto testNode2 = TestNode::CreateTestNode(TEST_ID_TWO);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChild(testNode2, 1, false);
    EXPECT_EQ(ONE->children_.size(), 3);
    ONE->isDestroyingState_ = true;
    auto context = MockPipelineContext::GetCurrent();
    ONE->AttachContext(AceType::RawPtr(context), true);

    /**
     * @tc.steps: step2. observe the changes in the number of children after removal.
     */
    auto iter = ONE->RemoveChild(TWO);
    EXPECT_EQ(iter, ONE->children_.end());
    ONE->isDestroyingState_ = false;
    iter = ONE->RemoveChild(testNode);
    EXPECT_EQ(iter, ONE->children_.end());
}
HWTEST_F(UINodeTestNg, AddFunc_API04, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    ONE->AddChild(TWO, 1, false);
    auto iter = ONE->RemoveChild(TWO);
    EXPECT_NE(iter, ONE->children_.end());
    ONE->RemoveChildAtIndex(0);
    EXPECT_EQ(ONE->children_.size(), 0);

    /**
     * @tc.steps: step2. add child nodes, to compare the number of child nodes after cleaning.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode->AddChild(testNode2, 1, false);

    /**
     * @tc.steps: step3. test Clean.
     */
    testNode2->isDestroyingState_ = true;
    testNode->Clean(true, false);
    EXPECT_EQ(testNode->children_.size(), 0);
}
HWTEST_F(UINodeTestNg, AddFunc_API05, TestSize.Level1)
{
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto sibling = TestNode::CreateTestNode(TEST_ID_TWO);
    auto child = TestNode::CreateTestNode(TEST_ID_THREE);
    parent->AddChild(sibling);
    parent->SetInDestroying();
    parent->hostPageId_ = 3;

    child->MountToParentAfter(parent, sibling);
    ASSERT_EQ(parent->children_.size(), 2);
    EXPECT_EQ(parent->children_.back(), child);
    EXPECT_EQ(child->GetPageId(), 3);
    EXPECT_TRUE(child->IsInDestroying());
}
HWTEST_F(UINodeTestNg, AddFunc_API06, TestSize.Level1)
{
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto sibling = TestNode::CreateTestNode(TEST_ID_TWO);
    auto child = TestNode::CreateTestNode(TEST_ID_THREE);
    parent->AddChild(sibling);
    parent->SetInDestroying();
    parent->hostPageId_ = 5;

    child->MountToParentBefore(parent, sibling);
    ASSERT_EQ(parent->children_.size(), 2);
    EXPECT_EQ(parent->children_.front(), child);
    EXPECT_EQ(child->GetPageId(), 5);
    EXPECT_TRUE(child->IsInDestroying());
}
HWTEST_F(UINodeTestNg, AddFunc_API07, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);

    /**
     * @tc.steps: step2. set the variables to meet the conditional values and test the function.
     */
    testNode->isDestroyingState_ = true;
    auto context = MockPipelineContext::GetCurrent();
    testNode->AttachContext(AceType::RawPtr(context), true);
    bool res = testNode->OnRemoveFromParent(true);
    EXPECT_EQ(res, false);
    testNode->isDestroyingState_ = false;
    res = testNode->OnRemoveFromParent(true);
    EXPECT_EQ(res, true);
}
HWTEST_F(UINodeTestNg, AddFunc_API08, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto child = CustomNode::CreateCustomNode(childId, "child");

    /**
     * @tc.steps: step2. set the variables to meet the conditional values and test the function.
     */
    child->AddChild(testNode, 1, false);
    auto res = testNode->GetParentCustomNode();
    EXPECT_NE(res, nullptr);
}
HWTEST_F(UINodeTestNg, AddFunc_API09, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    std::list<RefPtr<UINode>>::iterator itr = testNode->children_.begin();
    testNode->DoAddChild(itr, ONE, true);

    /**
     * @tc.steps: step2. test GetFocusParentWithBoundary.
     */
    testNode->tag_ = V2::SCREEN_ETS_TAG;
    ONE->parent_ = testNode;
    auto res = ONE->GetFocusParentWithBoundary();

    /**
     * @tc.steps: step3. set the variables to meet the conditional values and test the function.
     */
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode2->AddChild(testNode3, 1, false);
    std::list<RefPtr<FocusHub>> focusNodes;
    testNode2->GetCurrentChildrenFocusHub(focusNodes);
    EXPECT_EQ(res, nullptr);
}
HWTEST_F(UINodeTestNg, AddFunc_API10, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    std::list<RefPtr<UINode>>::iterator itr = testNode->children_.begin();

    /**
     * @tc.steps: step2. test DoAddChild.
     */
    testNode->isAccessibilityVirtualNode_ = true;
    testNode->themeScopeId_ = 2;
    testNode->isAllowUseParentTheme_ = true;
    testNode->DoAddChild(itr, ONE, false);

    /**
     * @tc.steps: step2. set the variables to meet the conditional values and test AttachToMainTree.
     */
    TWO->AddChild(THREE, 1, false);
    bool recursive = true;
    PipelineContext* ret = TWO->GetContextWithCheck();
    ret->isOpenInvisibleFreeze_ = true;
    TWO->onMainTree_ = false;
    TWO->AttachToMainTree(recursive, ret);
    EXPECT_TRUE(TWO->onMainTree_);
    TWO->DetachFromMainTree();
    TWO->Clean();
}
HWTEST_F(UINodeTestNg, AddFunc_API11, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    TWO->AddChild(THREE, 1, false);
    TWO->onMainTree_ = false;
    TWO->nodeStatus_ = NodeStatus::BUILDER_NODE_OFF_MAINTREE;

    /**
     * @tc.steps: step2. test AttachToMainTree.
     */
    TWO->AttachToMainTree();
    EXPECT_TRUE(TWO->onMainTree_);
    TWO->DetachFromMainTree();
    TWO->Clean();
}
HWTEST_F(UINodeTestNg, AddFunc_API12, TestSize.Level1)
{
    /**
     * @tc.steps: step1. test SetFreeze.
     */
    ONE->SetUserFreeze(true);
    ONE->SetFreeze(true, true, true);
    ONE->SetFreeze(true, true, false);

    /**
     * @tc.steps: step2. set the variables to meet the conditional values.
     */
    TWO->AddChild(THREE, 1, false);
    TWO->onMainTree_ = false;
    TWO->nodeStatus_ = NodeStatus::BUILDER_NODE_OFF_MAINTREE;

    /**
     * @tc.steps: step3. test DetachFromMainTree.
     */
    TWO->AttachToMainTree();
    EXPECT_TRUE(TWO->onMainTree_);
    TWO->isDestroyingState_ = true;
    TWO->DetachFromMainTree();
    TWO->Clean();
}
HWTEST_F(UINodeTestNg, AddFunc_API13, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode->isDisappearing_ =true;
    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);

    /**
     * @tc.steps: step2. test DumpTreeJsonForDiff and DumpTree.
     */
    DumpLog::GetInstance().result_.clear();
    testNode->DumpTreeJsonForDiff(json);
    testNode->DumpTree(0, true);
    EXPECT_NE(DumpLog::GetInstance().result_.find("_"), std::string::npos);
}
HWTEST_F(UINodeTestNg, AddFunc_API14, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode->AddChild(ONE, 1, false);
    std::shared_ptr<JsonValue> json = JsonUtil::CreateSharedPtrJson(true);
    auto child = FrameNode::CreateFrameNode(V2::COMMON_VIEW_ETS_TAG, 3, AceType::MakeRefPtr<Pattern>());
    auto child2 = FrameNode::CreateFrameNode(V2::COMMON_VIEW_ETS_TAG, 4, AceType::MakeRefPtr<Pattern>());
    testNode->AddDisappearingChild(child);
    testNode->AddDisappearingChild(child2);

    /**
     * @tc.steps: step2. test DumpSimplifyTree and DumpTreeById.
     */
    testNode->DumpSimplifyTree(0, json);
    std::string str = "11";
    testNode->nodeId_ = 11;
    auto res = testNode->DumpTreeById(1, str, true);
    EXPECT_TRUE(res);
}
HWTEST_F(UINodeTestNg, AddFunc_API15, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    PointT<float> globalPoint;
    PointT<float> parentLocalPoint;
    MouseTestResult onMouseResult;
    MouseTestResult onHoverResult;
    RefPtr<FrameNode> hoverNode;
    auto testNode2 = TestNode::CreateTestNode(TEST_ID_TWO);
    testNode2->hitTestResult_ = HitTestResult::STOP_BUBBLING;
    testNode->AddChild(testNode2, 1, false);

    /**
     * @tc.steps: step2. set the variables to meet the conditional values and test NotifyChange.
     */
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 1, AceType::MakeRefPtr<Pattern>(), true);
    int32_t changeIdx = 0;
    int32_t count = 0;
    int64_t id = 0;
    testNode4->AddChild(ONE, 1, false);
    ONE->UINode::NotifyChange(changeIdx, count, id, SelectOverlayNode::NotificationType::START_CHANGE_POSITION);

    /**
     * @tc.steps: step3. set the variables to meet the conditional values and test UpdateThemeScopeUpdate.
     */
    const RefPtr<FrameNode> testNode5 =
        FrameNode::CreateFrameNode("testNode5", 1, AceType::MakeRefPtr<Pattern>(), true);
    int32_t themeScopeId = 3;
    testNode5->themeScopeId_ = 5;
    testNode5->UpdateThemeScopeUpdate(themeScopeId);
    themeScopeId = 5;
    testNode5->needCallChildrenUpdate_ = true;
    testNode5->UpdateThemeScopeUpdate(themeScopeId);

    /**
     * @tc.steps: step4. test AddDisappearingChild and MouseTest.
     */
    auto parent = FrameNode::CreateFrameNode(V2::COMMON_VIEW_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>(), true);
    parent->AddDisappearingChild(parent);
    HitTestResult ret =
        testNode->UINode::MouseTest(globalPoint, parentLocalPoint, onMouseResult, onHoverResult, hoverNode);
    EXPECT_EQ(ret == HitTestResult::STOP_BUBBLING, true);
}
HWTEST_F(UINodeTestNg, AddFunc_API16, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    auto testNode2 = TestNode::CreateTestNode(TEST_ID_ONE);
    testNode2->hitTestResult_ = HitTestResult::BUBBLING;
    testNode->AddChild(testNode2, 1, false);
    auto testNode3 = TestNode::CreateTestNode(TEST_ID_TWO);
    testNode3->hitTestResult_ = HitTestResult::STOP_BUBBLING;
    testNode4->AddChild(testNode3, 1, false);

    /**
     * @tc.steps: step2. set the variables to meet the conditional values and test AxisTest.
     */
    TouchRestrict touchRestrict;
    AxisTestResult onAxisResult;
    PointT<float> globalPoint;
    PointT<float> parentLocalPoint;
    PointT<float> parentRevertPoint;
    HitTestResult ret =
        testNode->UINode::AxisTest(globalPoint, parentLocalPoint, parentRevertPoint, touchRestrict, onAxisResult);
    EXPECT_EQ(ret == HitTestResult::BUBBLING, true);
}
HWTEST_F(UINodeTestNg, AddFunc_API17, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function and test CollectReservedChildren.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    std::list<int32_t> reservedElmtId;
    testNode->CollectReservedChildren(reservedElmtId);
    testNode->tag_ = V2::JS_VIEW_ETS_TAG;
    testNode->CollectReservedChildren(reservedElmtId);

    /**
     * @tc.steps: step2. set the variables to meet the conditional values and test GetContainerComponentText.
     */
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode2->AddChild(ONE, 1, false);
    ONE->tag_ = V2::TEXT_ETS_TAG;
    std::u16string text;
    testNode2->GetContainerComponentText(text);
    ONE->tag_ = V2::TEXT_COMPONENT_TAG;
    testNode2->GetContainerComponentText(text);

    /**
     * @tc.steps: step3. set the variables to meet the conditional values.
     */
    TouchRestrict touchRestrict;
    AxisTestResult onAxisResult;
    PointT<float> globalPoint;
    PointT<float> parentLocalPoint;
    PointT<float> parentRevertPoint;
    auto testNode3 = TestNode::CreateTestNode(TEST_ID_TWO);
    testNode3->hitTestResult_ = HitTestResult::STOP_BUBBLING;

    /**
     * @tc.steps: step4. test AxisTest.
     */
    testNode->AddChild(testNode3, 1, false);
    HitTestResult ret =
        testNode->UINode::AxisTest(globalPoint, parentLocalPoint, parentRevertPoint, touchRestrict, onAxisResult);
    EXPECT_EQ(ret == HitTestResult::STOP_BUBBLING, true);
}
HWTEST_F(UINodeTestNg, AddFunc_API18, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function.
     */
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    auto testNode2 = TestNode::CreateTestNode(TEST_ID_ONE);
    testNode->AddChild(testNode2, 1, false);
    bool isDestroying = false;
    bool cleanStatus = false;
    testNode->isInDestroying_ = false;

    /**
     * @tc.steps: step2. test SetDestroying.
     */
    testNode->SetDestroying(isDestroying, cleanStatus);
    testNode->isInDestroying_ = true;
    testNode2->isCNode_ = true;
    testNode->SetDestroying(isDestroying, cleanStatus);

    /**
     * @tc.steps: step3. set the variables to meet the conditional values.
     */
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 1, AceType::MakeRefPtr<Pattern>(), true);
    testNode->AddChild(testNode3, 1, false);
    testNode3->AddChild(testNode4, 1, false);

    /**
     * @tc.steps: step4. test HasSkipNode.
     */
    bool res = testNode->HasSkipNode();
    EXPECT_FALSE(res);
    testNode4->tag_ = V2::WEB_ETS_TAG;
    res = testNode->HasSkipNode();
    EXPECT_TRUE(res);
    testNode3->tag_ = V2::WEB_ETS_TAG;
    res = testNode->HasSkipNode();
    EXPECT_TRUE(res);
}
HWTEST_F(UINodeTestNg, AddFunc_API19, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare the environment variables for the function and test LessThanAPITargetVersion.
     */
    const int32_t originApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode("testNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    bool res = testNode->LessThanAPITargetVersion(PlatformVersion::VERSION_THIRTEEN);
    EXPECT_TRUE(res);
    const RefPtr<FrameNode> testNode2 =
        FrameNode::CreateFrameNode("testNode2", 1, AceType::MakeRefPtr<Pattern>(), true);
    int32_t apiTargetVersion  = 1;
    AceApplicationInfo::GetInstance().SetApiTargetVersion(apiTargetVersion);
    auto context = MockPipelineContext::GetCurrent();
    testNode2->context_ = AceType::RawPtr(context);
    res = testNode2->LessThanAPITargetVersion(PlatformVersion::VERSION_SIX);

    /**
     * @tc.steps: step2. set the variables to meet the conditional values and test TraversingCheck.
     */
    const RefPtr<FrameNode> testNode3 =
        FrameNode::CreateFrameNode("testNode3", 0, AceType::MakeRefPtr<Pattern>());
    const RefPtr<FrameNode> testNode4 =
        FrameNode::CreateFrameNode("testNode4", 0, AceType::MakeRefPtr<Pattern>());
    bool withAbort = false;
    testNode3->isTraversing_ = true;
    testNode3->TraversingCheck(testNode4, withAbort);
    testNode3->TraversingCheck(nullptr, withAbort);
    EXPECT_TRUE(res);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(originApiVersion);
}
HWTEST_F(UINodeTestNg, GetInteractionEventBindingInfo001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create uiNode.
     * @tc.expected: uiNode is not null.
     */
    char tagRoot[] = "root";
    auto patternRoot = AceType::MakeRefPtr<Pattern>();
    auto frameNodeRoot = FrameNode::CreateFrameNode(tagRoot, 1, patternRoot, true);
    ViewStackProcessor::GetInstance()->Push(frameNodeRoot);
    auto uiNode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ASSERT_NE(uiNode, nullptr);

    /**
     * @tc.steps: step2. Bind onClick with JS.
     * @tc.expected: InteractionEventBindingInfo.baseEventRegistered = true.
     */
    uiNode->setIsCNode(false);
    ViewStackProcessor::GetInstance()->Push(uiNode);
    GestureEventFunc tapEventFunc;
    ViewAbstract::SetOnClick(std::move(tapEventFunc));
    EXPECT_TRUE(uiNode->GetInteractionEventBindingInfo().baseEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().nodeEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().nativeEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().builtInEventRegistered);
}
HWTEST_F(UINodeTestNg, GetInteractionEventBindingInfo002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create uiNode.
     * @tc.expected: uiNode is not null.
     */
    char tagRoot[] = "root";
    auto patternRoot = AceType::MakeRefPtr<Pattern>();
    auto frameNodeRoot = FrameNode::CreateFrameNode(tagRoot, 1, patternRoot, true);
    ViewStackProcessor::GetInstance()->Push(frameNodeRoot);
    auto uiNode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ASSERT_NE(uiNode, nullptr);

    /**
     * @tc.steps: step2. Bind onClick with attributeModifier.
     * @tc.expected: InteractionEventBindingInfo.baseEventRegistered = true.
     */
    uiNode->setIsCNode(false);
    ViewStackProcessor::GetInstance()->Push(uiNode);
    auto topUINode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ASSERT_NE(topUINode, nullptr);
    auto frameNode = AceType::DynamicCast<FrameNode>(topUINode);
    ASSERT_NE(frameNode, nullptr);
    GestureEventFunc tapEventFunc;
    ViewAbstract::SetOnClick(AceType::RawPtr(frameNode), std::move(tapEventFunc));
    EXPECT_TRUE(uiNode->GetInteractionEventBindingInfo().baseEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().nodeEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().nativeEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().builtInEventRegistered);
}
HWTEST_F(UINodeTestNg, GetInteractionEventBindingInfo003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create uiNode.
     * @tc.expected: uiNode is not null.
     */
    char tagRoot[] = "root";
    auto patternRoot = AceType::MakeRefPtr<Pattern>();
    auto frameNodeRoot = FrameNode::CreateFrameNode(tagRoot, 1, patternRoot, true);
    ViewStackProcessor::GetInstance()->Push(frameNodeRoot);
    auto uiNode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ASSERT_NE(uiNode, nullptr);

    /**
     * @tc.steps: step2. Bind onClick with capi.
     * @tc.expected: InteractionEventBindingInfo.nativeEventRegistered = true.
     */
    uiNode->setIsCNode(true);
    ViewStackProcessor::GetInstance()->Push(uiNode);
    auto topUINode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ASSERT_NE(topUINode, nullptr);
    auto frameNode = AceType::DynamicCast<FrameNode>(topUINode);
    ASSERT_NE(frameNode, nullptr);
    GestureEventFunc tapEventFunc;
    ViewAbstract::SetOnClick(AceType::RawPtr(frameNode), std::move(tapEventFunc));
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().baseEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().nodeEventRegistered);
    EXPECT_TRUE(uiNode->GetInteractionEventBindingInfo().nativeEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().builtInEventRegistered);
    ViewAbstract::DisableOnClick(AceType::RawPtr(frameNode));
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().nativeEventRegistered);
}
HWTEST_F(UINodeTestNg, GetInteractionEventBindingInfo004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create uiNode.
     * @tc.expected: uiNode is not null.
     */
    char tagRoot[] = "root";
    auto patternRoot = AceType::MakeRefPtr<Pattern>();
    auto frameNodeRoot = FrameNode::CreateFrameNode(tagRoot, 1, patternRoot, true);
    ViewStackProcessor::GetInstance()->Push(frameNodeRoot);
    auto uiNode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ASSERT_NE(uiNode, nullptr);

    /**
     * @tc.steps: step2. Bind onClick with frameNode commomEvens.
     * @tc.expected: InteractionEventBindingInfo.nodeEventRegistered = true.
     */
    uiNode->setIsCNode(false);
    ViewStackProcessor::GetInstance()->Push(uiNode);
    auto topUINode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ASSERT_NE(topUINode, nullptr);
    auto frameNode = AceType::DynamicCast<FrameNode>(topUINode);
    ASSERT_NE(frameNode, nullptr);
    GestureEventFunc tapEventFunc;
    ViewAbstract::SetFrameNodeCommonOnClick(AceType::RawPtr(frameNode), std::move(tapEventFunc));
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().baseEventRegistered);
    EXPECT_TRUE(uiNode->GetInteractionEventBindingInfo().nodeEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().nativeEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().builtInEventRegistered);
}
HWTEST_F(UINodeTestNg, GetInteractionEventBindingInfo005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create uiNode.
     * @tc.expected: uiNode is not null.
     */
    char tagRoot[] = "root";
    auto patternRoot = AceType::MakeRefPtr<Pattern>();
    auto frameNodeRoot = FrameNode::CreateFrameNode(tagRoot, 1, patternRoot, true);
    ViewStackProcessor::GetInstance()->Push(frameNodeRoot);
    auto uiNode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ASSERT_NE(uiNode, nullptr);

    /**
     * @tc.steps: step2. Bind onClick with buitIn.
     * @tc.expected: InteractionEventBindingInfo.builtInEventRegistered = true.
     */
    uiNode->setIsCNode(false);
    ViewStackProcessor::GetInstance()->Push(uiNode);
    auto topUINode = ViewStackProcessor::GetInstance()->GetMainElementNode();
    ASSERT_NE(topUINode, nullptr);
    auto frameNode = AceType::DynamicCast<FrameNode>(topUINode);
    ASSERT_NE(frameNode, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    EXPECT_TRUE(eventHub);
    auto gestureEventHub = AceType::MakeRefPtr<GestureEventHub>(eventHub);
    EXPECT_TRUE(gestureEventHub);
    auto clickCallback = [](GestureEvent& info) {};
    auto clickEvent = AceType::MakeRefPtr<ClickEvent>(std::move(clickCallback));
    gestureEventHub->AddClickEvent(clickEvent);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().baseEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().nodeEventRegistered);
    EXPECT_FALSE(uiNode->GetInteractionEventBindingInfo().nativeEventRegistered);
    EXPECT_TRUE(uiNode->GetInteractionEventBindingInfo().builtInEventRegistered);
}
HWTEST_F(UINodeTestNg, AddChildOPTTest001, TestSize.Level1)
{
    ONE->Clean();
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    auto testNode2 = TestNode::CreateTestNode(TEST_ID_TWO);
    ONE->AddChild(TWO, 1, false);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChild(testNode2, 1, false);
    ONE->AddChildBefore(testNode, testNode2);
    EXPECT_EQ(ONE->children_.size(), 3);
    ONE->Clean();
    ONE->AddChild(TWO, 1, false);
    ONE->AddChild(testNode, 1, false);
    ONE->AddChild(testNode2, 1, false);
    ONE->AddChildAfter(testNode2, testNode);
    EXPECT_EQ(ONE->children_.size(), 3);
    ONE->Clean();
}
HWTEST_F(UINodeTestNg, FindTopNavDestination001, TestSize.Level1)
{
    /**
     * @tc.steps1: initialize parameters.
     * @tc.expected: All pointer is non-null.
     */
    auto stageNode = FrameNode::CreateFrameNode("testFrameNode", 0, AceType::MakeRefPtr<StagePattern>());
    stageNode->SetActive(true);
    auto firstNode =
        FrameNode::CreateFrameNode("page", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    firstNode->SetActive(true);
    stageNode->AddChild(firstNode);
    auto navigationGroupNode = NavigationGroupNode::GetOrCreateGroupNode(
        V2::NAVIGATION_VIEW_ETS_TAG, 11, []() { return AceType::MakeRefPtr<NavigationPattern>(); }
    );
    navigationGroupNode->SetActive(true);
    RefPtr<NavigationPattern> navigationPattern = navigationGroupNode->GetPattern<NavigationPattern>();
    navigationPattern->navigationStack_ = AceType::MakeRefPtr<NavigationStack>();
    firstNode->AddChild(navigationGroupNode);

    /**
     * @tc.steps2: make some NavDestinationNode.
     */
    auto navDestinationNode1 = FrameNode::CreateFrameNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 21, AceType::MakeRefPtr<Pattern>(), true);
    auto navDestinationNode2 = FrameNode::CreateFrameNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 22, AceType::MakeRefPtr<Pattern>(), true);
    auto navDestinationNode3 = FrameNode::CreateFrameNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 23, AceType::MakeRefPtr<Pattern>(), true);
    auto navDestinationNode4 = FrameNode::CreateFrameNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, 24, AceType::MakeRefPtr<Pattern>(), true);
    NavPathList navPathList;
    navPathList.emplace_back(std::make_pair("pageOne", navDestinationNode1));
    navPathList.emplace_back(std::make_pair("pageTwo", navDestinationNode2));
    navPathList.emplace_back(std::make_pair("pageThree", navDestinationNode3));
    navPathList.emplace_back(std::make_pair("pageFour", navDestinationNode4));
    navigationPattern->navigationStack_->SetNavPathList(navPathList);

    std::list<RefPtr<NG::FrameNode>> navDesNodes;
    stageNode->FindTopNavDestination(navDesNodes);
    ASSERT_NE(navDesNodes.size(), 0);
    auto topNavNode = navDesNodes.back();
    ASSERT_NE(topNavNode, nullptr);
    EXPECT_EQ(topNavNode, navDestinationNode4);

    /**
     * @tc.steps3: set pageNode inactive
     */
    std::list<RefPtr<NG::FrameNode>> inactiveNavDesNodes;
    firstNode->SetActive(false);

    stageNode->FindTopNavDestination(inactiveNavDesNodes);
    ASSERT_EQ(inactiveNavDesNodes.size(), 0);
}
HWTEST_F(UINodeTestNg, UINodeTestNg074, TestSize.Level1)
{
    /**
     * @tc.steps1: step1. create node with darkMode
     * @tc.expected: node isDarkMethod_ is true
     */
    MockContainer::SetUp();
    EXPECT_FALSE(ONE->isDarkMode_);
    g_isConfigChangePerform = true;
    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto lightNode = FrameNode::CreateFrameNode("lightNode", 1000, AceType::MakeRefPtr<Pattern>());
    EXPECT_TRUE(lightNode->isDarkMode_);

    /**
     * @tc.steps2: step1. create node with lightMode
     * @tc.expected: node isDarkMethod_ is false
     */
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    auto darkNode = FrameNode::CreateFrameNode("darkNode", 1001, AceType::MakeRefPtr<Pattern>());
    EXPECT_FALSE(darkNode->isDarkMode_);

    /**
     * @tc.steps3: step1. create node with no container
     * @tc.expected: node isDarkMethod_ is false
     */
    MockContainer::TearDown();
    auto noContainerNode = FrameNode::CreateFrameNode("noContainerNode", 1002, AceType::MakeRefPtr<Pattern>());
    EXPECT_FALSE(noContainerNode->isDarkMode_);
    g_isConfigChangePerform = false;
}
HWTEST_F(UINodeTestNg, UpdateForceDarkAllowedNode001, TestSize.Level1)
{
    /**
     * @tc.steps1: step1. create node.
     */
    auto rootNode = FrameNode::CreateFrameNode("rootNode", 10000, AceType::MakeRefPtr<Pattern>());
    auto parentNode = FrameNode::CreateFrameNode("parentNode", 10000, AceType::MakeRefPtr<Pattern>());
    auto childNode = FrameNode::CreateFrameNode("childNode", 10000, AceType::MakeRefPtr<Pattern>());
    auto grandSonNode = FrameNode::CreateFrameNode("grandSonNode", 10000, AceType::MakeRefPtr<Pattern>());
    auto otherNode = FrameNode::CreateFrameNode("otherNode", 10000, AceType::MakeRefPtr<Pattern>());

    parentNode->AllowForceDark(false);
    parentNode->AllowForceDarkByUser(true);

    /**
     * @tc.steps2: grandSonNode UpdateForceDarkAllowedNode with ConfigChangePerform is false
     * @tc.expected: otherNode->GetForceDarkAllowed() is true
     */
    grandSonNode->AddChild(otherNode);
    EXPECT_TRUE(otherNode->GetForceDarkAllowed());

    g_isConfigChangePerform = true;
    /**
     * @tc.steps3: childNode UpdateForceDarkAllowedNode with ConfigChangePerform is true
     * @tc.expected: grandSonNode->GetForceDarkAllowed() is true
     */
    childNode->AddChild(grandSonNode);
    EXPECT_TRUE(grandSonNode->GetForceDarkAllowed());

    /**
     * @tc.steps4: parentNode UpdateForceDarkAllowedNode with parentNode forceDarkAllowed_ is false
     * @tc.expected: childNode->GetForceDarkAllowed() is false
     */
    parentNode->AddChild(childNode);
    EXPECT_FALSE(childNode->GetForceDarkAllowed());

    /**
     * @tc.steps4: rootNode UpdateForceDarkAllowedNode with rootNode forceDarkAllowed_ is true
     * @tc.expected: parentNode->GetForceDarkAllowed() is false
     */
    rootNode->AddChild(parentNode);
    EXPECT_FALSE(parentNode->GetForceDarkAllowed());

    /**
     * @tc.steps5: rootNode AllowForceDark false
     * @tc.expected: parentNode->GetForceDarkAllowed() is false
     */
    rootNode->AllowForceDark(false);
    EXPECT_FALSE(parentNode->GetForceDarkAllowed());
    g_isConfigChangePerform = false;
}
HWTEST_F(UINodeTestNg, TestFrameNodeByInspectorId001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a uinode
     */
    const std::string& existingId = "testNode";
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode(existingId, 1, AceType::MakeRefPtr<Pattern>(), true);

    /**
     * @tc.steps: step2. Test Add/Remove FrameNodeByInspectorId
     */
    ElementRegister::GetInstance()->AddFrameNodeByInspectorId(existingId, testNode, testNode->GetId());
    ElementRegister::GetInstance()->RemoveFrameNodeByInspectorId(existingId, testNode->GetId());
    auto node = ElementRegister::GetInstance()->GetAttachedFrameNodeById(existingId);
    EXPECT_EQ(node, 0);
}

/**
@tc.name: SetObserverParentForLayoutChildren001
@tc.desc: Test SetObserverParentForLayoutChildren
@tc.type: FUNC
*/
HWTEST_F(UINodeTestNg, SetObserverParentForLayoutChildren001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a uinode
     */
    auto rootNode = FrameNode::CreateFrameNode("rootNode", 1, AceType::MakeRefPtr<Pattern>(), true);
    auto parentNode = FrameNode::CreateFrameNode("parentNode", 2, AceType::MakeRefPtr<Pattern>(), true);
    EXPECT_EQ(rootNode->IsObservedByLayoutChildren(), false);

    rootNode->SetObserverParentForLayoutChildren(parentNode);
    EXPECT_EQ(rootNode->IsObservedByLayoutChildren(), true);
    /**
     * @tc.steps: step2. Test free node GetObserverParentForLayoutChildren
     */
    EXPECT_EQ(rootNode->GetObserverParentForLayoutChildren(), parentNode);
    rootNode->ClearObserverParentForLayoutChildren();
    EXPECT_EQ(rootNode->IsObservedByLayoutChildren(), false);
}

/**
 * @tc.name: UINodeTestAttachToMainTreeUpdateDrawLayoutChildObserver001
 * @tc.desc: Test AttachToMainTree updates draw/layout child observer for children bypassing DoAddChild
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestAttachToMainTreeUpdateDrawLayoutChildObserver001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. prepare context and frontend callback for parent unique id
     */
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto weakFrontendBackup = context->weakFrontend_;
    auto frontend = AceType::MakeRefPtr<ObserverCallbackFrontend>();
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);
    frontend->observedUniqueId_ = parent->GetId();
    context->weakFrontend_ = frontend;

    /**
     * @tc.steps: step2. simulate components maintaining children without DoAddChild
     * @tc.expected: child has no observer before attach
     */
    parent->children_.emplace_back(child);
    child->SetParent(AceType::WeakClaim(AceType::RawPtr(parent)), false);
    EXPECT_FALSE(child->IsObservedByDrawChildren());
    EXPECT_FALSE(child->IsObservedByLayoutChildren());

    /**
     * @tc.steps: step3. attach parent to main tree
     * @tc.expected: child observer is updated from parent during attach
     */
    parent->AttachToMainTree(false, AceType::RawPtr(context));
    EXPECT_NE(child->GetObserverParentForDrawChildren(), nullptr);
    EXPECT_NE(child->GetObserverParentForLayoutChildren(), nullptr);

    parent->DetachFromMainTree();
    context->weakFrontend_ = weakFrontendBackup;
}

/**
 * @tc.name: TestPostAfterAttachMainTreeTask001
 * @tc.desc: Test PostAfterAttachMainTreeTask
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, TestPostAfterAttachMainTreeTask001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a uinode
     */
    const std::string& existingId = "testNode";
    const RefPtr<FrameNode> testNode =
        FrameNode::CreateFrameNode(existingId, 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(testNode, nullptr);
    testNode->afterAttachMainTreeTasks_.clear();

    /**
     * @tc.steps: step2. Test free node PostAfterAttachMainTreeTask
     */
    testNode->SetIsFree(true);
    testNode->PostAfterAttachMainTreeTask([]() { return; });
    EXPECT_EQ(testNode->afterAttachMainTreeTasks_.size(), 1);

    /**
     * @tc.steps: step2. Test not free node PostAfterAttachMainTreeTask
     */
    testNode->afterAttachMainTreeTasks_.clear();
    testNode->SetIsFree(false);
    testNode->PostAfterAttachMainTreeTask([]() { return; });
    EXPECT_EQ(testNode->afterAttachMainTreeTasks_.size(), 0);
}

/**
 * @tc.name: TestFrameNodeByInspectorId002
 * @tc.desc: Test adding multiple nodes with same inspector ID
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, TestFrameNodeByInspectorId002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create multiple nodes with same inspector ID
     */
    const std::string& inspectorId = "multiNodeTest";
    const RefPtr<FrameNode> node1 = FrameNode::CreateFrameNode("tag1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> node2 = FrameNode::CreateFrameNode("tag2", 2, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> node3 = FrameNode::CreateFrameNode("tag3", 3, AceType::MakeRefPtr<Pattern>(), true);

    /**
     * @tc.steps: step2. Set inspectorId for all nodes and attach to main tree
     */
    node1->UpdateInspectorId(inspectorId);
    node2->UpdateInspectorId(inspectorId);
    node3->UpdateInspectorId(inspectorId);
    node1->AttachToMainTree();
    node2->AttachToMainTree();
    node3->AttachToMainTree();

    /**
     * @tc.steps: step3. Verify nodes can be retrieved by inspectorId
     */
    auto retrievedNode = ElementRegister::GetInstance()->GetAttachedFrameNodeById(inspectorId);
    EXPECT_NE(retrievedNode, nullptr);

    /**
     * @tc.steps: step4. Clean up
     */
    ElementRegister::GetInstance()->RemoveFrameNodeByInspectorId(inspectorId, node1->GetId());
    ElementRegister::GetInstance()->RemoveFrameNodeByInspectorId(inspectorId, node2->GetId());
    ElementRegister::GetInstance()->RemoveFrameNodeByInspectorId(inspectorId, node3->GetId());
}

/**
 * @tc.name: TestFrameNodeByInspectorId003
 * @tc.desc: Test removing specific node from multiple nodes with same inspector ID
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, TestFrameNodeByInspectorId003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create multiple nodes with same inspector ID
     */
    const std::string& inspectorId = "removeTest";
    const RefPtr<FrameNode> node1 = FrameNode::CreateFrameNode("tag1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> node2 = FrameNode::CreateFrameNode("tag2", 2, AceType::MakeRefPtr<Pattern>(), true);

    /**
     * @tc.steps: step2. Set inspectorId for both nodes and attach to main tree
     */
    node1->UpdateInspectorId(inspectorId);
    node2->UpdateInspectorId(inspectorId);
    node1->AttachToMainTree();
    node2->AttachToMainTree();

    /**
     * @tc.steps: step3. Remove first node, second should still exist
     */
    ElementRegister::GetInstance()->RemoveFrameNodeByInspectorId(inspectorId, node1->GetId());
    auto retrievedNode = ElementRegister::GetInstance()->GetAttachedFrameNodeById(inspectorId);
    EXPECT_NE(retrievedNode, nullptr);
    EXPECT_EQ(retrievedNode->GetId(), node2->GetId());

    /**
     * @tc.steps: step4. Clean up
     */
    ElementRegister::GetInstance()->RemoveFrameNodeByInspectorId(inspectorId, node2->GetId());
}

/**
 * @tc.name: TestFrameNodeByInspectorId004
 * @tc.desc: Test nodes with different inspector IDs
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, TestFrameNodeByInspectorId004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create nodes with different inspector IDs
     */
    const std::string& inspectorId1 = "testId1";
    const std::string& inspectorId2 = "testId2";
    const RefPtr<FrameNode> node1 = FrameNode::CreateFrameNode("tag1", 1, AceType::MakeRefPtr<Pattern>(), true);
    const RefPtr<FrameNode> node2 = FrameNode::CreateFrameNode("tag2", 2, AceType::MakeRefPtr<Pattern>(), true);

    /**
     * @tc.steps: step2. Set inspectorId for nodes and attach to main tree
     */
    node1->UpdateInspectorId(inspectorId1);
    node2->UpdateInspectorId(inspectorId2);
    node1->AttachToMainTree();
    node2->AttachToMainTree();

    /**
     * @tc.steps: step3. Verify nodes can be retrieved by their respective inspector IDs
     */
    auto retrievedNode1 = ElementRegister::GetInstance()->GetAttachedFrameNodeById(inspectorId1);
    auto retrievedNode2 = ElementRegister::GetInstance()->GetAttachedFrameNodeById(inspectorId2);
    EXPECT_NE(retrievedNode1, nullptr);
    EXPECT_NE(retrievedNode2, nullptr);
    EXPECT_EQ(retrievedNode1->GetId(), node1->GetId());
    EXPECT_EQ(retrievedNode2->GetId(), node2->GetId());

    /**
     * @tc.steps: step4. Clean up
     */
    ElementRegister::GetInstance()->RemoveFrameNodeByInspectorId(inspectorId1, node1->GetId());
    ElementRegister::GetInstance()->RemoveFrameNodeByInspectorId(inspectorId2, node2->GetId());
}

/**
 * @tc.name: UINodeTestAddChildAfter001
 * @tc.desc: Test AddChildAfter with valid sibling node
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestAddChildAfter001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child1 = TestNode::CreateTestNode(TEST_ID_TWO);
    auto child2 = TestNode::CreateTestNode(TEST_ID_THREE);
    auto newChild = TestNode::CreateTestNode(TEST_ID_FOUR);

    /**
     * @tc.steps: step2. add child1 and child2 to parent
     */
    parent->AddChild(child1, 0, false);
    parent->AddChild(child2, 1, false);
    EXPECT_EQ(parent->children_.size(), 2);

    /**
     * @tc.steps: step3. add newChild after child1 using AddChildAfter
     */
    parent->AddChildAfter(newChild, child1);

    /**
     * @tc.expected: newChild should be at index 1 (between child1 and child2)
     */
    EXPECT_EQ(parent->children_.size(), 3);
    auto childAt0 = parent->GetChildAtIndex(0);
    auto childAt1 = parent->GetChildAtIndex(1);
    auto childAt2 = parent->GetChildAtIndex(2);
    EXPECT_EQ(childAt0, child1);
    EXPECT_EQ(childAt1, newChild);
    EXPECT_EQ(childAt2, child2);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestAddChildAfter002
 * @tc.desc: Test AddChildAfter with invalid sibling node
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestAddChildAfter002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child1 = TestNode::CreateTestNode(TEST_ID_TWO);
    auto newChild = TestNode::CreateTestNode(TEST_ID_THREE);
    auto invalidSibling = TestNode::CreateTestNode(TEST_ID_FIVE);

    /**
     * @tc.steps: step2. add child1 to parent
     */
    parent->AddChild(child1, 0, false);

    /**
     * @tc.steps: step3. add newChild after invalidSibling (not in parent)
     */
    parent->AddChildAfter(newChild, invalidSibling);

    /**
     * @tc.expected: newChild should be added at end before last
     */
    EXPECT_EQ(parent->children_.size(), 2);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestAddChildBefore001
 * @tc.desc: Test AddChildBefore with valid sibling node
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestAddChildBefore001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child1 = TestNode::CreateTestNode(TEST_ID_TWO);
    auto child2 = TestNode::CreateTestNode(TEST_ID_THREE);
    auto newChild = TestNode::CreateTestNode(TEST_ID_FOUR);

    /**
     * @tc.steps: step2. add child1 and child2 to parent
     */
    parent->AddChild(child1, 0, false);
    parent->AddChild(child2, 1, false);
    EXPECT_EQ(parent->children_.size(), 2);

    /**
     * @tc.steps: step3. add newChild before child2 using AddChildBefore
     */
    parent->AddChildBefore(newChild, child2);

    /**
     * @tc.expected: newChild should be at index 1 (between child1 and child2)
     */
    EXPECT_EQ(parent->children_.size(), 3);
    auto childAt0 = parent->GetChildAtIndex(0);
    auto childAt1 = parent->GetChildAtIndex(1);
    auto childAt2 = parent->GetChildAtIndex(2);
    EXPECT_EQ(childAt0, child1);
    EXPECT_EQ(childAt1, newChild);
    EXPECT_EQ(childAt2, child2);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestMovePositionAlreadyInPlace
 * @tc.desc: Test MovePosition when node is already at target position
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestMovePositionAlreadyInPlace, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child1 = TestNode::CreateTestNode(TEST_ID_TWO);
    auto child2 = TestNode::CreateTestNode(TEST_ID_THREE);
    auto child3 = TestNode::CreateTestNode(TEST_ID_FOUR);

    /**
     * @tc.steps: step2. add children to parent
     */
    parent->AddChild(child1, 0, false);
    parent->AddChild(child2, 1, false);
    parent->AddChild(child3, 2, false);

    /**
     * @tc.steps: step3. move child2 to position 1 (where it already is)
     */
    auto initialSize = parent->children_.size();
    child2->MovePosition(1);

    /**
     * @tc.expected: children size should remain the same, order unchanged
     */
    EXPECT_EQ(parent->children_.size(), initialSize);
    auto childAt0 = parent->GetChildAtIndex(0);
    auto childAt1 = parent->GetChildAtIndex(1);
    auto childAt2 = parent->GetChildAtIndex(2);
    EXPECT_EQ(childAt0, child1);
    EXPECT_EQ(childAt1, child2);
    EXPECT_EQ(childAt2, child3);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestUpdateThemeScopeIdNoChange
 * @tc.desc: Test UpdateThemeScopeId when themeScopeId is the same
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestUpdateThemeScopeIdNoChange, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);

    /**
     * @tc.steps: step2. add child to parent and set initial themeScopeId
     */
    parent->AddChild(child, 0, false);
    parent->UpdateThemeScopeId(INITIAL_THEME_SCOPE_ID);

    /**
     * @tc.steps: step3. update with the same themeScopeId
     */
    parent->UpdateThemeScopeId(INITIAL_THEME_SCOPE_ID);

    /**
     * @tc.expected: themeScopeId should remain unchanged
     */
    EXPECT_EQ(parent->GetThemeScopeId(), INITIAL_THEME_SCOPE_ID);
    EXPECT_EQ(child->GetThemeScopeId(), INITIAL_THEME_SCOPE_ID);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestUpdateThemeScopeIdWithChange
 * @tc.desc: Test UpdateThemeScopeId with different themeScopeId
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestUpdateThemeScopeIdWithChange, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);

    /**
     * @tc.steps: step2. add child to parent and set initial themeScopeId
     */
    parent->AddChild(child, 0, false);
    parent->UpdateThemeScopeId(INITIAL_THEME_SCOPE_ID);

    /**
     * @tc.steps: step3. update with a different themeScopeId
     */
    parent->UpdateThemeScopeId(NEW_THEME_SCOPE_ID);

    /**
     * @tc.expected: themeScopeId should be updated for both parent and child
     */
    EXPECT_EQ(parent->GetThemeScopeId(), NEW_THEME_SCOPE_ID);
    EXPECT_EQ(child->GetThemeScopeId(), NEW_THEME_SCOPE_ID);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestGetThemeDefaultNodeScopeId
 * @tc.desc: Test GetTheme uses node theme scope id by default
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetThemeDefaultNodeScopeId, TestSize.Level1)
{
    auto node = TestNode::CreateTestNode(TEST_ID_ONE);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto theme = AceType::MakeRefPtr<ButtonTheme>();
    node->SetThemeScopeId(NEW_THEME_SCOPE_ID);
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);

    EXPECT_CALL(*themeManager, GetTheme(_, NEW_THEME_SCOPE_ID)).WillOnce(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_)).Times(0);

    auto result = node->GetTheme<ButtonTheme>();

    EXPECT_EQ(result, theme);
    MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
    node->Clean();
}

/**
 * @tc.name: UINodeTestGetThemeWithIsolationDisabled
 * @tc.desc: Test GetTheme uses node theme scope id when api version isolation is disabled
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetThemeWithIsolationDisabled, TestSize.Level1)
{
    auto node = TestNode::CreateTestNode(TEST_ID_ONE);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto theme = AceType::MakeRefPtr<ButtonTheme>();
    node->SetThemeScopeId(NEW_THEME_SCOPE_ID);
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);

    EXPECT_CALL(*themeManager, GetTheme(_, NEW_THEME_SCOPE_ID)).WillOnce(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_)).Times(0);

    auto result = node->GetTheme<ButtonTheme>(false);

    EXPECT_EQ(result, theme);
    MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
    node->Clean();
}

/**
 * @tc.name: UINodeTestGetThemeWithIsolationEnabledBelowApi26
 * @tc.desc: Test GetTheme uses invalid themeScopeId when api version isolation is enabled below api 26
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetThemeWithIsolationEnabledBelowApi26, TestSize.Level1)
{
    auto node = TestNode::CreateTestNode(TEST_ID_ONE);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto theme = AceType::MakeRefPtr<ButtonTheme>();
    node->SetThemeScopeId(NEW_THEME_SCOPE_ID);
    auto context = MockPipelineContext::GetCurrent();
    node->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_FIVE);
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);

    EXPECT_CALL(*themeManager, GetTheme(_, TokenThemeStorage::INVALID_THEME_SCOPE_ID)).WillOnce(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_)).Times(0);

    auto result = node->GetTheme<ButtonTheme>(true);

    EXPECT_EQ(result, theme);
    MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
    MockPipelineContext::GetCurrent()->SetApiTargetVersion(0);
    node->Clean();
}

/**
 * @tc.name: UINodeTestGetThemeWithIsolationEnabledAtApi26
 * @tc.desc: Test GetTheme uses node themeScopeId when api version isolation is enabled at api 26
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetThemeWithIsolationEnabledAtApi26, TestSize.Level1)
{
    auto node = TestNode::CreateTestNode(TEST_ID_ONE);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto theme = AceType::MakeRefPtr<ButtonTheme>();
    node->SetThemeScopeId(NEW_THEME_SCOPE_ID);
    node->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX);
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);

    EXPECT_CALL(*themeManager, GetTheme(_, NEW_THEME_SCOPE_ID)).WillOnce(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_)).Times(0);

    auto result = node->GetTheme<ButtonTheme>(true);

    EXPECT_EQ(result, theme);
    MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
    node->Clean();
}

/**
 * @tc.name: UINodeTestGetThemeWithoutContext
 * @tc.desc: Test GetTheme returns nullptr when context is unavailable
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetThemeWithoutContext, TestSize.Level1)
{
    auto node = TestNode::CreateTestNode(TEST_ID_ONE);
    auto backupPipeline = MockPipelineContext::pipeline_;
    MockPipelineContext::pipeline_.Reset();

    auto result = node->GetTheme<ButtonTheme>();

    EXPECT_EQ(result, nullptr);
    MockPipelineContext::pipeline_ = backupPipeline;
    node->Clean();
}

/**
 * @tc.name: UINodeTestGetChildFlatIndexWithNullNode
 * @tc.desc: Test GetChildFlatIndex when node is not found in registry
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetChildFlatIndexWithNullNode, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent node
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);

    /**
     * @tc.steps: step2. call GetChildFlatIndex with non-existent id
     */
    auto result = parent->GetChildFlatIndex(NON_EXISTENT_ID);

    /**
     * @tc.expected: should return {false, 0} when node not found
     */
    EXPECT_FALSE(result.first);
    EXPECT_EQ(result.second, 0);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestAddDisappearingChildWithLoop
 * @tc.desc: Test AddDisappearingChild with potential loop detection
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestAddDisappearingChildWithLoop, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);

    /**
     * @tc.steps: step2. add child to parent to establish hierarchy
     */
    parent->AddChild(child, 0, false);

    /**
     * @tc.steps: step3. attempt to add parent as disappearing child of child (would create loop)
     */
    auto initialDisappearingSize = child->disappearingChildren_.size();
    child->AddDisappearingChild(parent, 0);

    /**
     * @tc.expected: loop should be detected and child not added
     */
    EXPECT_EQ(child->disappearingChildren_.size(), initialDisappearingSize);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestOnRemoveFromParentWithTransition
 * @tc.desc: Test OnRemoveFromParent with transition allowed
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestOnRemoveFromParentWithTransition, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);

    /**
     * @tc.steps: step2. add child to parent and attach to main tree
     */
    parent->AddChild(child, 0, false);
    child->onMainTree_ = true;

    /**
     * @tc.steps: step3. call OnRemoveFromParent with allowTransition=true
     */
    auto result = child->OnRemoveFromParent(true);

    /**
     * @tc.expected: should return true and detach from main tree
     */
    EXPECT_TRUE(result);
    EXPECT_FALSE(child->onMainTree_);
    EXPECT_EQ(child->parent_.Upgrade(), nullptr);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestAddChildWithAdoptedNode
 * @tc.desc: Test AddChild with already adopted node
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestAddChildWithAdoptedNode, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);

    /**
     * @tc.steps: step2. mark child as adopted
     */
    child->SetIsAdopted(true);

    /**
     * @tc.steps: step3. attempt to add adopted child to parent
     */
    auto initialSize = parent->children_.size();
    parent->AddChild(child, 0, false);

    /**
     * @tc.expected: child should not be added (already adopted)
     */
    EXPECT_EQ(parent->children_.size(), initialSize);
    child->SetIsAdopted(false);
    parent->Clean();
}

/**
 * @tc.name: UINodeTestRemoveChildSilently
 * @tc.desc: Test RemoveChildSilently method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestRemoveChildSilently, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent and child nodes
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);

    /**
     * @tc.steps: step2. add child to parent
     */
    parent->AddChild(child, 0, false);
    EXPECT_EQ(parent->children_.size(), 1);

    /**
     * @tc.steps: step3. remove child silently
     */
    auto result = parent->RemoveChildSilently(child);

    /**
     * @tc.expected: should return true and child should be removed
     */
    EXPECT_TRUE(result);
    EXPECT_EQ(parent->children_.size(), 0);
}

/**
 * @tc.name: UINodeTestRemoveChildSilentlyWithNull
 * @tc.desc: Test RemoveChildSilently with null child
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestRemoveChildSilentlyWithNull, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent node
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);

    /**
     * @tc.steps: step2. attempt to remove null child silently
     */
    auto result = parent->RemoveChildSilently(nullptr);

    /**
     * @tc.expected: should return false
     */
    EXPECT_FALSE(result);
}

/**
 * @tc.name: UINodeTestGetParentFrameNode
 * @tc.desc: Test GetParentFrameNode method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetParentFrameNode, TestSize.Level1)
{
    /**
+     * @tc.steps: step1. create test node and frame node hierarchy
+     */
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    auto frameNode = FrameNode::CreateFrameNode("parent", 2, AceType::MakeRefPtr<Pattern>());
    auto grandFrameNode = FrameNode::CreateFrameNode("grandparent", 3, AceType::MakeRefPtr<Pattern>());

    /**
+     * @tc.steps: step2. build hierarchy: testNode -> frameNode -> grandFrameNode
+     */
    frameNode->parent_ = grandFrameNode;
    testNode->parent_ = frameNode;

    /**
+     * @tc.steps: step3. call GetParentFrameNode on testNode
+     */
    auto parentFrame = testNode->GetParentFrameNode();

    /**
+     * @tc.expected: should return frameNode (first FrameNode ancestor)
+     */
    EXPECT_EQ(parentFrame, frameNode);
}

/**
 * @tc.name: UINodeTestGetParentCustomNode
 * @tc.desc: Test GetParentCustomNode method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetParentCustomNode, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create test node and custom node hierarchy
     */
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    auto customNode = CustomNode::CreateCustomNode(2, "custom");
    auto grandCustomNode = CustomNode::CreateCustomNode(3, "grandCustom");

    /**
     * @tc.steps: step2. build hierarchy: testNode -> customNode -> grandCustomNode
     */
    customNode->parent_ = grandCustomNode;
    testNode->parent_ = customNode;

    /**
     * @tc.steps: step3. call GetParentCustomNode on testNode
     */
    auto parentCustom = testNode->GetParentCustomNode();

    /**
     * @tc.expected: should return customNode (first CustomNode ancestor)
     */
    EXPECT_EQ(parentCustom, customNode);
}

/**
 * @tc.name: UINodeTestInspectorLabel
 * @tc.desc: Test SetInspectorLabel and GetInspectorLabel.
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestInspectorLabel, TestSize.Level1)
{
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    ASSERT_NE(testNode, nullptr);
    EXPECT_TRUE(testNode->GetInspectorLabel().empty());

    testNode->SetInspectorLabel(INSPECTOR_LABEL_VALUE);
    EXPECT_EQ(testNode->GetInspectorLabel(), INSPECTOR_LABEL_VALUE);

    testNode->SetInspectorLabel(EMPTY_INSPECTOR_LABEL);
    EXPECT_EQ(testNode->GetInspectorLabel(), EMPTY_INSPECTOR_LABEL);
}

/**
 * @tc.name: UINodeTestGetPath001
 * @tc.desc: Test GetPath method with single node
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetPath001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a single node without parent
     */
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);

    /**
     * @tc.steps: step2. call GetPath on the node
     * @tc.expected: returns "/testNode" (no parent, no index)
     */
    auto path = testNode->GetPath();
    EXPECT_EQ(path, "/" + testNode->GetTag());
}

/**
 * @tc.name: UINodeTestGetPath002
 * @tc.desc: Test GetPath method with parent-child hierarchy
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetPath002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent-child hierarchy
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child1 = TestNode::CreateTestNode(TEST_ID_TWO);
    auto child2 = TestNode::CreateTestNode(TEST_ID_THREE);

    /**
     * @tc.steps: step2. build hierarchy
     */
    parent->AddChild(child1);
    parent->AddChild(child2);

    /**
     * @tc.steps: step3. call GetPath on child1
     * @tc.expected: returns "/parentTag[childIndex]/child1Tag[0]"
     */
    auto path = child1->GetPath();
    EXPECT_TRUE(path.find(parent->GetTag()) != std::string::npos);
    EXPECT_TRUE(path.find("[0]") != std::string::npos);
    EXPECT_TRUE(path.find(child1->GetTag()) != std::string::npos);
}

/**
 * @tc.name: UINodeTestGetPath003
 * @tc.desc: Test GetPath method with nested hierarchy
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetPath003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create nested hierarchy
     */
    auto root = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child1 = TestNode::CreateTestNode(TEST_ID_TWO);
    auto grandChild1 = TestNode::CreateTestNode(TEST_ID_THREE);

    /**
     * @tc.steps: step2. build hierarchy: root -> child1 -> grandChild1
     */
    root->AddChild(child1);
    child1->AddChild(grandChild1);

    /**
     * @tc.steps: step3. call GetPath on grandChild1
     * @tc.expected: returns full path with all ancestors
     */
    auto path = grandChild1->GetPath();
    EXPECT_TRUE(path.find(root->GetTag()) != std::string::npos);
    EXPECT_TRUE(path.find(child1->GetTag()) != std::string::npos);
    EXPECT_TRUE(path.find(grandChild1->GetTag()) != std::string::npos);
}

/**
 * @tc.name: UINodeTestGetPath004
 * @tc.desc: Test GetPath method with multiple children at same level
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestGetPath004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create parent with multiple children
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child0 = TestNode::CreateTestNode(TEST_ID_TWO);
    auto child1 = TestNode::CreateTestNode(TEST_ID_THREE);
    auto child2 = TestNode::CreateTestNode(TEST_ID_FOUR);

    /**
     * @tc.steps: step2. add children in order
     */
    parent->AddChild(child0);
    parent->AddChild(child1);
    parent->AddChild(child2);

    /**
     * @tc.steps: step3. verify each child has correct index in path
     */
    auto path0 = child0->GetPath();
    EXPECT_TRUE(path0.find("[0]") != std::string::npos);

    auto path1 = child1->GetPath();
    EXPECT_TRUE(path1.find("[1]") != std::string::npos);

    auto path2 = child2->GetPath();
    EXPECT_TRUE(path2.find("[2]") != std::string::npos);
}

/**
 * @tc.name: DumpSimplifyPerf001
 * @tc.desc: Test RecordSlowNode keeps the top N slowest custom nodes in descending order.
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, DumpSimplifyPerf001, TestSize.Level1)
{
    DumpSimplifyPerf perf;
    for (int32_t i = 0; i < 10; ++i) {
        perf.RecordSlowNode(i, (i + 1) * 1000000, i + 1);
    }
    EXPECT_EQ(perf.slowNodes.size(), static_cast<size_t>(DumpSimplifyPerf::MAX_SLOW_NODE_COUNT));
    EXPECT_EQ(perf.slowNodes[0].nodeId, 9);
    EXPECT_EQ(perf.slowNodes[0].stateCount, 10);
    EXPECT_EQ(perf.slowNodes[7].nodeId, 2);
    EXPECT_EQ(perf.slowNodes[7].stateCount, 3);

    perf.RecordSlowNode(100, 1000000, 1);
    for (const auto& node : perf.slowNodes) {
        EXPECT_NE(node.nodeId, 100);
    }
    perf.RecordSlowNode(11, 20000000, 100);
    EXPECT_EQ(perf.slowNodes[0].nodeId, 11);
    EXPECT_EQ(perf.slowNodes[1].nodeId, 9);
    EXPECT_EQ(perf.slowNodes[7].nodeId, 3);

    perf.Reset();
    EXPECT_EQ(perf.nodeCount, 0u);
    EXPECT_EQ(perf.slowNodes[0].nodeId, -1);
}

/**
 * @tc.name: DumpTreePerf001
 * @tc.desc: Test DumpTree counts visited nodes and maximum depth.
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, DumpTreePerf001, TestSize.Level1)
{
    auto root = FrameNode::CreateFrameNode("perfRoot", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>(), true);
    auto child = FrameNode::CreateFrameNode("perfChild", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>(), true);
    auto grandChild = FrameNode::CreateFrameNode("perfGrandChild", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>(), true);
    root->AddChild(child);
    child->AddChild(grandChild);
    root->SetActive(true);
    child->SetActive(true);
    grandChild->SetActive(true);

    auto& dumpLog = DumpLog::GetInstance();
    auto previousStream = std::move(dumpLog.ostream_);
    auto previousResult = std::move(dumpLog.result_);
    auto previousDescriptions = std::move(dumpLog.description_);
    auto previousPerf = GetDumpSimplifyPerf();
    dumpLog.SetDumpFile(std::make_unique<std::ostringstream>());
    dumpLog.result_.clear();
    dumpLog.description_.clear();
    GetDumpSimplifyPerf().Reset();

    root->DumpTree(0);

    auto& perf = GetDumpSimplifyPerf();
    EXPECT_EQ(perf.nodeCount, 3u);
    EXPECT_EQ(perf.maxDepth, 2);
    dumpLog.SetDumpFile(std::move(previousStream));
    dumpLog.result_ = std::move(previousResult);
    dumpLog.description_ = std::move(previousDescriptions);
    GetDumpSimplifyPerf() = previousPerf;
}

/**
 * @tc.name: CustomNodeDumpPerf001
 * @tc.desc: Test CustomNode::DumpInfo accumulates custom node and state counts.
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, CustomNodeDumpPerf001, TestSize.Level1)
{
    auto customNode = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "dumpPerfCustom");
    ASSERT_NE(customNode, nullptr);
    const std::string dumpInfo = R"({
        "viewInfo": {
            "ComponentName": "TestComponent",
            "isV2": true,
            "isCompFreezeAllowed_": false,
            "isViewActive_": true
        },
        "observedPropertiesInfo": [
            {
                "decorator": "@State",
                "propertyName": "count",
                "value": "1",
                "id": 1,
                "inRenderingElementId": 10,
                "dependentElementIds": [100, 101]
            },
            {
                "decorator": "@Prop",
                "propertyName": "title",
                "value": "hello",
                "id": 2,
                "inRenderingElementId": 11,
                "dependentElementIds": []
            }
        ]
    })";
    customNode->SetOnDumpInspectorFunc([dumpInfo]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
        return dumpInfo;
    });

    auto& dumpLog = DumpLog::GetInstance();
    auto previousDescriptions = std::move(dumpLog.description_);
    auto previousPerf = GetDumpSimplifyPerf();
    dumpLog.description_.clear();
    GetDumpSimplifyPerf().Reset();

    customNode->DumpInfo();

    auto& perf = GetDumpSimplifyPerf();
    EXPECT_EQ(perf.customNodeCount, 1u);
    EXPECT_EQ(perf.stateCount, 2u);
    EXPECT_GT(perf.jsCostNs, 0);
    EXPECT_GE(perf.parseCostNs, 0);
    EXPECT_EQ(perf.slowNodes[0].nodeId, customNode->GetId());
    EXPECT_EQ(perf.slowNodes[0].stateCount, 2);
    dumpLog.description_ = std::move(previousDescriptions);
    GetDumpSimplifyPerf() = previousPerf;
}

/**
 * @tc.name: UINodeTestIsPreMake001
 * @tc.desc: Test IsPreMake method default value
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestIsPreMake001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create node without PreMakeScope
     * @tc.expected: isPreMake_ is false by default
     */
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    EXPECT_FALSE(testNode->IsPreMake());
}

/**
 * @tc.name: UINodeTestIsPreMake002
 * @tc.desc: Test SetPreMake method
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestIsPreMake002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create node and set preload flag
     */
    auto testNode = TestNode::CreateTestNode(TEST_ID_ONE);
    testNode->SetPreMake(true);
    EXPECT_TRUE(testNode->IsPreMake());

    /**
     * @tc.steps: step2. reset preload flag
     */
    testNode->SetPreMake(false);
    EXPECT_FALSE(testNode->IsPreMake());
}

/**
 * @tc.name: UINodeTestDetachFromMainTreeByPreMakeFlag001
 * @tc.desc: Test DetachFromMainTreeByPreMakeFlag with no preload children
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestDetachFromMainTreeByPreMakeFlag001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create node with regular children (not preload)
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);
    parent->AddChild(child);

    /**
     * @tc.steps: step2. call DetachFromMainTreeByPreMakeFlag
     * @tc.expected: no crash, children still present
     */
    parent->DetachFromMainTreeByPreMakeFlag();
    EXPECT_EQ(parent->GetChildren().size(), 1);
}

/**
 * @tc.name: UINodeTestDetachFromMainTreeByPreMakeFlag002
 * @tc.desc: Test DetachFromMainTreeByPreMakeFlag with preload child
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestDetachFromMainTreeByPreMakeFlag002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create node with preload child
     */
    auto parent = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);
    child->SetPreMake(true);
    parent->AddChild(child);

    /**
     * @tc.steps: step2. call DetachFromMainTreeByPreMakeFlag
     * @tc.expected: method processes preload child correctly
     */
    parent->DetachFromMainTreeByPreMakeFlag();
    EXPECT_TRUE(parent->GetChildren().size() > 0);
}

/**
 * @tc.name: UINodeTestDetachFromMainTreeByPreMakeFlag003
 * @tc.desc: Test DetachFromMainTreeByPreMakeFlag with nested preload children
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestDetachFromMainTreeByPreMakeFlag003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create nested hierarchy with preload flag on leaf
     */
    auto root = TestNode::CreateTestNode(TEST_ID_ONE);
    auto child = TestNode::CreateTestNode(TEST_ID_TWO);
    auto grandChild = TestNode::CreateTestNode(TEST_ID_THREE);
    grandChild->SetPreMake(true);

    root->AddChild(child);
    child->AddChild(grandChild);

    /**
     * @tc.steps: step2. call DetachFromMainTreeByPreMakeFlag on root
     * @tc.expected: method traverses hierarchy correctly
     */
    root->DetachFromMainTreeByPreMakeFlag();
    EXPECT_TRUE(root->GetChildren().size() > 0);
}

/**
 * @tc.name: UINodeTestDetachFromMainTreeByPreMakeFlag004
 * @tc.desc: Test DetachFromMainTreeByPreMakeFlag with empty children
 * @tc.type: FUNC
 */
HWTEST_F(UINodeTestNg, UINodeTestDetachFromMainTreeByPreMakeFlag004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create node without children
     */
    auto node = TestNode::CreateTestNode(TEST_ID_ONE);

    /**
     * @tc.steps: step2. call DetachFromMainTreeByPreMakeFlag
     * @tc.expected: no crash, method handles empty children correctly
     */
    node->DetachFromMainTreeByPreMakeFlag();
    EXPECT_TRUE(node->GetChildren().empty());
}
} // namespace OHOS::Ace::NG
