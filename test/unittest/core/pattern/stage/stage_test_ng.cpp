/*
 * Copyright (c) 2023 iSoftStone Information Technology (Group) Co.,Ltd.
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

#define private public
#define protected public

#include "bridge/declarative_frontend/ng/entry_page_info.h"
#include "core/components_ng/pattern/container_modal/container_modal_pattern.h"
#include "test/mock/frameworks/core/common/mock_frontend.h"

#include "interfaces/inner_api/ui_session/ui_session_manager.h"
#include "test/mock/interfaces/inner_api/ui_session/mock_ui_session_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/common/ace_engine.h"
#include "core/common/container.h"
#include "core/common/container_scope.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/checkboxgroup/checkboxgroup_pattern.h"
#include "core/components_ng/pattern/custom/custom_measure_layout_node.h"
#include "core/components_ng/pattern/radio/radio_pattern.h"
#include "core/components_ng/pattern/stage/page_event_hub.h"
#include "core/components_ng/pattern/stage/page_pattern.h"
#include "core/components_ng/pattern/stage/page_transition_effect.h"
#include "core/components_ng/pattern/stage/page_transition_model_ng.h"
#include "core/components_ng/pattern/stage/stage_layout_algorithm.h"
#include "core/components_ng/pattern/stage/stage_pattern.h"
#include "core/pipeline/base/element_register.h"
#include "core/components_ng/pattern/stage/stage_manager.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string CHECK_STRING = "check";
const std::string TEST_GROUP_NAME = "testGroup";
const std::string ERROR_GROUP_NAME = "errorGroup";
const std::string FRAME_NODE_TAG = "testFrameNode";
const std::string TEST_ANIMATOR_ID = "testAnimatorId";
constexpr int32_t RADIO_ID_FIRST = 1;
constexpr int32_t RADIO_ID_SECOND = 2;
constexpr int32_t RADIO_ID_THIRD = 3;
constexpr int32_t CHECK_BOX_ID_FIRST = 4;
constexpr int32_t CHECK_BOX_ID_THIRD = 6;
constexpr int32_t CHECK_BOX_ID_FOURTH = 6;
constexpr int32_t TEST_CONTAINER_ID = 100;
constexpr int32_t AT_LEAST_TIME = 1;
const float NOPADDING = 0.0f;
const float RK356_WIDTH = 720.0f;
constexpr float RK356_HEIGHT = 1136.0f;
const float ROW_HEIGHT = 120.0f;
const SizeF CONTAINER_SIZE { RK356_WIDTH, RK356_HEIGHT };
int32_t flag = 0;
std::function<void()> FLAG_FUNC = []() { flag++; };
constexpr int32_t TEST_STATIC_PAGE_INDEX = 5;

// MockFrontend based frontend that reports a fixed page index for the static
// (ArkTS) page index query.
class TestArkTsFrontend : public MockFrontend {
public:
    int32_t GetCurrentPageIndex() const override
    {
        return TEST_STATIC_PAGE_INDEX;
    }
};
} // namespace

RefPtr<LayoutWrapperNode> CreatChildlayoutWrapper()
{
    auto firstFrameNode = FrameNode::CreateFrameNode("one", 1, AceType::MakeRefPtr<StagePattern>());
    RefPtr<GeometryNode> firstGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    firstGeometryNode->Reset();
    RefPtr<LayoutWrapperNode> firstLayoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(firstFrameNode, firstGeometryNode, firstFrameNode->GetLayoutProperty());
    return firstLayoutWrapper;
}

class StageTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        auto pipeline = AceType::DynamicCast<NG::MockPipelineContext>(PipelineBase::GetCurrentContext());
        auto stageNode = FrameNode::CreateFrameNode(
            V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
        pipeline->sharedTransitionManager_ = AceType::MakeRefPtr<SharedOverlayManager>(stageNode);
        MockContainer::SetUp();
        EXPECT_CALL(*MockContainer::Current(), WindowIsShow())
            .Times(testing::AtLeast(AT_LEAST_TIME))
            .WillRepeatedly(Return(true));
        ContainerScope::UpdateCurrent(TEST_CONTAINER_ID);
    }
    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
    void SetUp()
    {
        flag = 0;
        FLAG_FUNC = []() { flag++; };
    }

    void TearDown()
    {
        ::testing::Mock::VerifyAndClearExpectations(UiSessionManager::GetInstance());
    }
};

/**
 * @tc.name: PageEventHubTest001
 * @tc.desc: Testing Radio Correlation Functions of PageEventHub work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PageEventHubTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build a PageEventHub.
     */
    PageEventHub pageEventHub;
    auto groupManager = pageEventHub.GetGroupManager();
    ASSERT_NE(groupManager, nullptr);
    groupManager->UpdateRadioGroupValue(TEST_GROUP_NAME, RADIO_ID_FIRST);

    /**
     * @tc.steps: step2. Add radio to group.
     * @tc.expected: The HasRadioId function of PageEventHub meets expectations .
     */
    groupManager->AddRadioToGroup(TEST_GROUP_NAME, RADIO_ID_FIRST);
    EXPECT_TRUE(groupManager->HasRadioId(TEST_GROUP_NAME, RADIO_ID_FIRST));
    EXPECT_FALSE(groupManager->HasRadioId(ERROR_GROUP_NAME, RADIO_ID_FIRST));

    /**
     * @tc.steps: step3. Add another two radio to group.
     * @tc.expected: The HasRadioId function of PageEventHub meets expectations .
     */
    groupManager->AddRadioToGroup(TEST_GROUP_NAME, RADIO_ID_SECOND);
    groupManager->AddRadioToGroup(TEST_GROUP_NAME, RADIO_ID_THIRD);

    /**
     * @tc.steps: step4. Create real node and fake node to ElementRegister.
     */
    auto radioPattern = AceType::MakeRefPtr<RadioPattern>();
    auto radioNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, RADIO_ID_FIRST, radioPattern);
    ElementRegister::GetInstance()->AddReferenced(RADIO_ID_FIRST, radioNode);
    auto checkBoxGroup = AceType::MakeRefPtr<CheckBoxGroupPattern>();
    auto checkBoxGroupNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, RADIO_ID_SECOND, checkBoxGroup);
    ElementRegister::GetInstance()->AddReferenced(RADIO_ID_SECOND, checkBoxGroupNode);

    /**
     * @tc.steps: step5. UpdateRadioGroupValue.
     */
    groupManager->UpdateRadioGroupValue(TEST_GROUP_NAME, RADIO_ID_FIRST);
    groupManager->UpdateRadioGroupValue(TEST_GROUP_NAME, RADIO_ID_SECOND);

    /**
     * @tc.steps: step6. RemoveRadioFromGroup.
     * @tc.expected: The radio remove successful .
     */
    groupManager->RemoveRadioFromGroup(TEST_GROUP_NAME, RADIO_ID_FIRST);
    EXPECT_FALSE(groupManager->HasRadioId(TEST_GROUP_NAME, RADIO_ID_FIRST));
}

/**
 * @tc.name: PageEventHubTest002
 * @tc.desc: Testing CheckBox Correlation Functions of PageEventHub work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PageEventHubTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build a PageEventHub.
     * @tc.expected: The CheckBoxGroupMap size meets expectations .
     */
    PageEventHub pageEventHub;
    auto groupManager = pageEventHub.GetGroupManager();
    EXPECT_EQ(groupManager->GetCheckboxList(TEST_GROUP_NAME).size(), 0);

    /**
     * @tc.steps: step2. build error pattern and add to the group.
     * @tc.expected: The CheckBoxGroupMap[TEST_GROUP_NAME] has the error pattern.
     */
    auto errorPattern = AceType::MakeRefPtr<RadioPattern>();
    auto errorNode = FrameNode::CreateFrameNode(V2::CHECKBOXGROUP_ETS_TAG, CHECK_BOX_ID_FIRST, errorPattern);
    ElementRegister::GetInstance()->AddReferenced(CHECK_BOX_ID_FIRST, errorNode);
    groupManager->RemoveCheckBoxGroup(TEST_GROUP_NAME, CHECK_BOX_ID_FIRST);
    groupManager->AddCheckBoxGroup(TEST_GROUP_NAME, errorNode);
    EXPECT_EQ(groupManager->GetCheckboxGroup(TEST_GROUP_NAME), nullptr);

    /**
     * @tc.steps: step3. remove error pattern.
     * @tc.expected: The CheckBoxGroupMap[TEST_GROUP_NAME] has the error pattern.
     */
    ElementRegister::GetInstance()->RemoveItem(CHECK_BOX_ID_FIRST);
    groupManager->RemoveCheckBoxGroup(TEST_GROUP_NAME, CHECK_BOX_ID_FIRST);
    EXPECT_EQ(groupManager->GetCheckboxGroup(TEST_GROUP_NAME), nullptr);

    /**
     * @tc.steps: step4. add real checkBoxGroup and add to the group.
     * @tc.expected: add success.
     */
    auto checkBoxGroup = AceType::MakeRefPtr<CheckBoxGroupPattern>();
    auto checkBoxGroupNode = FrameNode::CreateFrameNode(V2::CHECKBOXGROUP_ETS_TAG, CHECK_BOX_ID_THIRD, checkBoxGroup);
    ElementRegister::GetInstance()->AddReferenced(CHECK_BOX_ID_THIRD, checkBoxGroupNode);
    groupManager->AddCheckBoxGroup(TEST_GROUP_NAME, checkBoxGroupNode);
    EXPECT_NE(groupManager->GetCheckboxGroup(TEST_GROUP_NAME), nullptr);

    /**
     * @tc.steps: step5. add checkBox to group
     * @tc.expected: add success.
     */
    groupManager->AddCheckBoxGroup(TEST_GROUP_NAME, nullptr);
    EXPECT_NE(groupManager->GetCheckboxGroup(TEST_GROUP_NAME), nullptr);

    /**
     * @tc.steps: step6. remove the checkBoxGroup from group.
     * @tc.expected: remove success.
     */
    ElementRegister::GetInstance()->RemoveItem(CHECK_BOX_ID_THIRD);
    groupManager->RemoveCheckBoxGroup(TEST_GROUP_NAME, CHECK_BOX_ID_THIRD);
    EXPECT_EQ(groupManager->GetCheckboxGroup(TEST_GROUP_NAME), nullptr);

    /**
     * @tc.steps: step7. add checkBoxGroup to group again.
     * @tc.expected: add success.
     */
    ElementRegister::GetInstance()->AddReferenced(CHECK_BOX_ID_THIRD, checkBoxGroupNode);
    groupManager->AddCheckBoxGroup(TEST_GROUP_NAME, nullptr);
    EXPECT_EQ(groupManager->GetCheckboxGroup(TEST_GROUP_NAME), nullptr);

    /**
     * @tc.steps: step8. build second checkBoxGroup to group.
     * @tc.expected: add fail.
     */
    auto checkBoxGroup2 = AceType::MakeRefPtr<CheckBoxGroupPattern>();
    auto checkBoxGroupNode2 =
        FrameNode::CreateFrameNode(V2::CHECKBOXGROUP_ETS_TAG, CHECK_BOX_ID_FOURTH, checkBoxGroup2);
    ElementRegister::GetInstance()->AddReferenced(CHECK_BOX_ID_FOURTH, checkBoxGroupNode2);
    groupManager->RemoveCheckBoxFromGroup(TEST_GROUP_NAME, CHECK_BOX_ID_FOURTH);
    EXPECT_EQ(groupManager->GetCheckboxGroup(TEST_GROUP_NAME), nullptr);
}

/**
 * @tc.name: PageEventHubTest003
 * @tc.desc: Testing CheckBox Correlation Functions of PageEventHub work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PageEventHubTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build a PageEventHub.
     * @tc.expected: The CheckBoxGroupMap size meets expectations .
     */
    PageEventHub pageEventHub;
    auto groupManager = pageEventHub.GetGroupManager();
    EXPECT_EQ(groupManager->GetCheckboxList(TEST_GROUP_NAME).size(), 0);

    /**
     * @tc.steps: step2. add real checkBoxGroup and add to the group.
     * @tc.expected: add success.
     */
    auto checkBoxGroup = AceType::MakeRefPtr<CheckBoxGroupPattern>();
    auto checkBoxGroupNode = FrameNode::CreateFrameNode("CheckboxGroup2", CHECK_BOX_ID_FIRST, checkBoxGroup);
    ElementRegister::GetInstance()->AddReferenced(CHECK_BOX_ID_FIRST, checkBoxGroupNode);
    groupManager->AddCheckBoxGroup(TEST_GROUP_NAME, checkBoxGroupNode);
    EXPECT_NE(groupManager->GetCheckboxGroup(TEST_GROUP_NAME), nullptr);

    /**
     * @tc.steps: step3. add checkBoxGroup to group
     * @tc.expected: add success.
     */
    auto checkBoxGroupNode2 = FrameNode::CreateFrameNode(V2::CHECKBOXGROUP_ETS_TAG, CHECK_BOX_ID_FIRST, checkBoxGroup);
    ElementRegister::GetInstance()->AddReferenced(12, checkBoxGroupNode2);
    groupManager->AddCheckBoxGroup(TEST_GROUP_NAME, checkBoxGroupNode2);
    ASSERT_NE(groupManager->GetCheckboxGroup(TEST_GROUP_NAME), nullptr);
    EXPECT_NE(groupManager->GetCheckboxGroup(TEST_GROUP_NAME)->GetTag(), V2::CHECKBOXGROUP_ETS_TAG);
}

/**
 * @tc.name: StageManagerTest001
 * @tc.desc: Testing PushPage and PopPage Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto thirdNode =
        FrameNode::CreateFrameNode("3", 3, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto fourthNode =
        FrameNode::CreateFrameNode("4", 4, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step3. PopPage.
     * @tc.expected: Expected no child failed.
     */
    EXPECT_FALSE(stageManager.PopPage(nullptr));

    /**
     * @tc.steps: step4. Push a Page into StageManager.
     * @tc.expected: Push successfully.
     */
    EXPECT_TRUE(stageManager.PushPage(firstNode));

    /**
     * @tc.steps: step5. Push another three Page with different parameters into StageManager.
     * @tc.expected: Push successfully.
     */
    stageManager.PushPage(secondNode, false, false);
    stageManager.PushPage(thirdNode, true, false);
    stageManager.stageNode_->GetGeometryNode()->SetFrameSize(SizeF(1.0f, 1.0f));
    stageManager.PushPage(fourthNode, false, true);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step6. Push an exist page.
     * @tc.expected: StageNode size not changed.
     */
    stageManager.PushPage(secondNode);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step7. PopPage with different parameters.
     * @tc.expected: removeChild meets expectations .
     */
    stageManager.SetSrcPage(fourthNode);
    stageManager.PopPage(thirdNode, false, false);
    EXPECT_EQ(stageNode->GetChildren().size(), 3);
    stageManager.SetSrcPage(thirdNode);
    stageManager.PopPage(secondNode, false, false);
    EXPECT_EQ(stageNode->GetChildren().size(), 2);

    // children.size() < 2
    stageManager.SetSrcPage(secondNode);
    stageManager.PopPage(firstNode, false, false);
    EXPECT_EQ(stageNode->GetChildren().size(), 1);
}

/**
 * @tc.name: StageManagerTest002
 * @tc.desc: Testing PopPageToIndex function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto thirdNode =
        FrameNode::CreateFrameNode("3", 3, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto fourthNode =
        FrameNode::CreateFrameNode("4", 4, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step2. Calling PopPageToIndex function.
     * @tc.expected: Children are empty and return false
     */
    EXPECT_FALSE(stageManager.PopPageToIndex(1));

    /**
     * @tc.steps: step3. Add first child node and recall PopPageToIndex.
     * @tc.expected: Children length is less than the current index and return false
     */
    stageManager.PushPage(firstNode);
    stageManager.SetSrcPage(firstNode);
    EXPECT_FALSE(stageManager.PopPageToIndex(1));

    /**
     * @tc.steps: step4. Add second child node and recall PopPageToIndex.
     * @tc.expected: Children length is equal to the current index and return true
     */
    stageManager.PushPage(secondNode);
    stageManager.SetSrcPage(secondNode);
    EXPECT_TRUE(stageManager.PopPageToIndex(1));

    /**
     * @tc.steps: step5. Add third child node and recall PopPageToIndex.
     * @tc.expected: stageManager child size meets expectations.
     */
    stageManager.PushPage(thirdNode);
    stageManager.PushPage(fourthNode);
    stageManager.SetSrcPage(fourthNode);
    stageManager.PopPageToIndex(1);
    EXPECT_EQ(stageNode->GetChildren().size(), 2);
    stageManager.SetSrcPage(secondNode);
    stageManager.PopPageToIndex(0);
    EXPECT_EQ(stageNode->GetChildren().size(), 1);

    /**
     * @tc.steps: step6. Add third child node and recall PopPageToIndex.
     * @tc.expected: return true
     */
    stageManager.PushPage(thirdNode);
    stageManager.PushPage(fourthNode);
    stageManager.SetSrcPage(fourthNode);
    EXPECT_TRUE(stageManager.PopPageToIndex(1, false, false));
}

/**
 * @tc.name: StageManagerTest003
 * @tc.desc: Testing CleanPageStack Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step2. Call CleanPageStack function.
     * @tc.expected:Children just one and return false
     */
    stageManager.PushPage(firstNode);
    EXPECT_FALSE(stageManager.CleanPageStack());

    /**
     * @tc.steps: step3. Add second child node and recall CleanPageStack.
     * @tc.expected: return true
     */
    stageManager.PushPage(secondNode);
    EXPECT_TRUE(stageManager.CleanPageStack());
}

/**
 * @tc.name: StageManagerTest004
 * @tc.desc: Testing GetLastPage and MovePageToFront Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step3. Calling the GetLastPage function.
     * @tc.expected: The manager GetLastPage return null.
     */
    EXPECT_EQ(stageManager.GetLastPage(), nullptr);

    /**
     * @tc.steps: step4. Calling the MovePageToFront function.
     * @tc.expected: return false.
     */
    EXPECT_FALSE(stageManager.MovePageToFront(firstNode));

    /**
     * @tc.steps: step5. StateManager put a page and recall MovePageToFront.
     * @tc.expected: return true.
     */
    stageManager.PushPage(firstNode);
    EXPECT_TRUE(stageManager.MovePageToFront(firstNode));

    /**
     * @tc.steps: step6. StateManager another page and recall MovePageToFront with different params.
     * @tc.expected: always return true.
     */
    stageManager.PushPage(secondNode);
    EXPECT_TRUE(stageManager.MovePageToFront(firstNode, false, true));
    EXPECT_TRUE(stageManager.MovePageToFront(secondNode, true, false));

    /**
     * @tc.steps: step7. Calling the GetLastPage function.
     * @tc.expected: The secondNode is last page.
     */
    EXPECT_EQ(stageManager.GetLastPage(), secondNode);
}
/**
 * @tc.name: StageManagerTest005
 * @tc.desc: Testing ReloadStage Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a StageManager.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step2. call ReloadStage.
     */
    stageManager.ReloadStage();

    /**
     * @tc.steps: step3. Create FrameNode and fake CustomNode.
     */
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    stageManager.PushPage(firstNode);
    auto secondNode = AceType::MakeRefPtr<CustomNode>(2, "2");
    secondNode->MountToParent(stageNode);

    /**
     * @tc.steps: step4. call ReloadStage.
     * @tc.expected: stageNode children size not changed
     */
    stageManager.ReloadStage();
    EXPECT_EQ(stageNode->GetChildren().size(), 2);
}

/**
 * @tc.name: StageManagerTest006
 * @tc.desc: Testing PushPage and PopPage Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto thirdNode =
        FrameNode::CreateFrameNode("3", 3, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto fourthNode =
        FrameNode::CreateFrameNode("4", 4, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);
    stageManager.PushPage(firstNode);
    stageManager.PushPage(secondNode);
    stageManager.PushPage(thirdNode);
    stageManager.PushPage(fourthNode);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step3. Create outPageNode and inPageNode.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    const auto& children = stageManager.stageNode_->GetChildren();
    bool needTransition = true;
    auto pageNode = children.back();
    const size_t transitionPageSize = 2;
    needTransition &= (children.size() >= transitionPageSize);
    if (needTransition) {
        pipeline->FlushPipelineImmediately();
    }
    stageManager.FirePageHide(pageNode, needTransition ? PageTransitionType::EXIT_POP : PageTransitionType::NONE);
    RefPtr<FrameNode> inPageNode;
    if (children.size() >= transitionPageSize) {
        auto newPageNode = *(++children.rbegin());
        stageManager.FirePageShow(
            newPageNode, needTransition ? PageTransitionType::ENTER_POP : PageTransitionType::NONE);
        inPageNode = AceType::DynamicCast<FrameNode>(newPageNode);
    }
    auto outPageNode = AceType::DynamicCast<FrameNode>(pageNode);

    /**
     * @tc.steps: step4. Call StartTransition,with route type NONE..
     * @tc.expected: Start Successful.
     */
    stageManager.SetSrcPage(outPageNode);
    stageManager.StartTransition(outPageNode, inPageNode, RouteType::NONE);
    inPageNode->OnAccessibilityEvent(AccessibilityEventType::CHANGE);
    EXPECT_EQ(stageManager.srcPageNode_, outPageNode);
    EXPECT_EQ(stageManager.destPageNode_, inPageNode);

    /**
     * @tc.steps: step5. Call StartTransition with route type POP.
     * @tc.expected: Start Successful. and call ui session on OnRouterChange with "routerPopPage".
     */
    MockUiSessionManager* mockUiSessionManager =
        reinterpret_cast<MockUiSessionManager*>(UiSessionManager::GetInstance());
    EXPECT_CALL(*mockUiSessionManager, OnRouterChange(_, "routerPopPage")).Times(testing::AtLeast(AT_LEAST_TIME));
    stageManager.StartTransition(outPageNode, inPageNode, RouteType::POP);

    /**
     * @tc.steps: step6. Call StartTransition with route type PUSH.
     * @tc.expected: Start Successful. and call ui session on OnRouterChange with "routerPushPage".
     */
    EXPECT_CALL(*mockUiSessionManager, OnRouterChange(_, "routerPushPage")).Times(testing::AtLeast(AT_LEAST_TIME));
    stageManager.StartTransition(outPageNode, inPageNode, RouteType::PUSH);
}

/**
 * @tc.name: StageManagerTest007
 * @tc.desc: Testing PushPage and PopPage Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto thirdNode =
        FrameNode::CreateFrameNode("3", 3, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto fourthNode =
        FrameNode::CreateFrameNode("4", 4, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step3. PopPage.
     * @tc.expected: Expected no child failed.
     */
    EXPECT_FALSE(stageManager.PopPage(nullptr));

    /**
     * @tc.steps: step4. Push a Page into StageManager.
     * @tc.expected: Push successfully.
     */
    EXPECT_TRUE(stageManager.PushPage(firstNode));

    /**
     * @tc.steps: step5. Push another three Page with different parameters into StageManager.
     * @tc.expected: Push successfully.
     */
    stageManager.PushPage(secondNode, false, false);
    stageManager.PushPage(thirdNode, true, false);
    stageManager.stageNode_->GetGeometryNode()->SetFrameSize(SizeF(1.0f, 1.0f));
    stageManager.PushPage(fourthNode, false, true);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step6. Push an exist page.
     * @tc.expected: StageNode size not changed.
     */
    stageManager.PushPage(secondNode);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step7. PopPage with different parameters.
     * @tc.expected: removeChild meets expectations .
     */
    stageManager.SetSrcPage(fourthNode);
    bool bResult = stageManager.PopPage(thirdNode, true, true);
    EXPECT_EQ(stageNode->GetChildren().size(), 3);
    EXPECT_TRUE(bResult);
}

/**
 * @tc.name: StageManagerTest008
 * @tc.desc: Testing PushPage and PopPage Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto thirdNode =
        FrameNode::CreateFrameNode("3", 3, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto fourthNode =
        FrameNode::CreateFrameNode("4", 4, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step3. PopPage.
     * @tc.expected: Expected no child failed.
     */
    EXPECT_FALSE(stageManager.PopPage(nullptr));

    /**
     * @tc.steps: step4. Push a Page into StageManager.
     * @tc.expected: Push successfully.
     */
    EXPECT_TRUE(stageManager.PushPage(firstNode));

    /**
     * @tc.steps: step5. Push another three Page with different parameters into StageManager.
     * @tc.expected: Push successfully.
     */
    stageManager.PushPage(secondNode, false, false);
    stageManager.PushPage(thirdNode, true, false);
    stageManager.stageNode_->GetGeometryNode()->SetFrameSize(SizeF(10.0f, 10.0f));
    stageManager.PushPage(fourthNode, false, true);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step6. Push an exist page.
     * @tc.expected: StageNode size not changed.
     */
    stageManager.PushPage(secondNode);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step7. PopPage with different parameters.
     * @tc.expected: removeChild meets expectations .
     */
    stageManager.SetSrcPage(fourthNode);
    bool bResult = stageManager.PopPage(thirdNode, true, true);
    EXPECT_EQ(stageNode->GetChildren().size(), 3);
    EXPECT_TRUE(bResult);
    stageManager.SetSrcPage(thirdNode);
    stageManager.PopPage(secondNode, true, false);
    EXPECT_EQ(stageNode->GetChildren().size(), 2);
}

/**
 * @tc.name: StageManagerTest009
 * @tc.desc: Testing PushPage and PopPage Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto thirdNode =
        FrameNode::CreateFrameNode("3", 3, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto fourthNode =
        FrameNode::CreateFrameNode("4", 4, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step3. PopPage.
     * @tc.expected: Expected no child failed.
     */
    EXPECT_FALSE(stageManager.PopPage(nullptr));

    /**
     * @tc.steps: step4. Push a Page into StageManager.
     * @tc.expected: Push successfully.
     */
    EXPECT_TRUE(stageManager.PushPage(firstNode));

    /**
     * @tc.steps: step5. Push another three Page with different parameters into StageManager.
     * @tc.expected: Push successfully.
     */
    stageManager.PushPage(secondNode, false, false);
    stageManager.PushPage(thirdNode, true, false);
    stageManager.stageNode_->GetGeometryNode()->SetFrameSize(SizeF(1.0f, 1.0f));
    stageManager.PushPage(fourthNode, false, true);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step6. Push an exist page.
     * @tc.expected: StageNode size not changed.
     */
    stageManager.PushPage(secondNode);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step7. PopPage with different parameters.
     * @tc.expected: removeChild meets expectations .
     */
    stageManager.SetSrcPage(fourthNode);
    bool bResult = stageManager.PopPage(thirdNode, true, false);
    EXPECT_EQ(stageNode->GetChildren().size(), 3);
    EXPECT_TRUE(bResult);
}

/**
 * @tc.name: StageManagerTest010
 * @tc.desc: Testing GetPageById Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto thirdNode =
        FrameNode::CreateFrameNode("3", 3, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto fourthNode =
        FrameNode::CreateFrameNode("4", 4, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step3. PopPage.
     * @tc.expected: Expected no child failed.
     */
    EXPECT_FALSE(stageManager.PopPage(nullptr));

    /**
     * @tc.steps: step4. Push a Page into StageManager.
     * @tc.expected: Push successfully.
     */
    EXPECT_TRUE(stageManager.PushPage(firstNode));

    /**
     * @tc.steps: step5. Push another three Page with different parameters into StageManager.
     * @tc.expected: Push successfully.
     */
    stageManager.PushPage(secondNode, false, false);
    stageManager.PushPage(thirdNode, true, false);
    stageManager.stageNode_->GetGeometryNode()->SetFrameSize(SizeF(1.0f, 1.0f));
    stageManager.PushPage(fourthNode, false, true);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    /**
     * @tc.steps: step6. GetPageById(0).
     * @tc.expected: Get successfully.
     */
    auto pageNode = stageManager.GetPageById(0);

    EXPECT_EQ(pageNode->tag_, firstNode->tag_);

    /**
     * @tc.steps: step6. GetPageById(other).
     * @tc.expected: Get nullptr.
     */
    pageNode = stageManager.GetPageById(5);
    EXPECT_FALSE(pageNode);
}

/**
 * @tc.name: StageManagerTest011
 * @tc.desc: Testing InsertPage Function of StageManager work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto thirdNode =
        FrameNode::CreateFrameNode("3", 3, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step3. Insert page bellow Top when stageNode has no child.
     * @tc.expected: Expected insert failed.
     */
    EXPECT_FALSE(stageManager.InsertPage(firstNode, true));
    EXPECT_EQ(stageNode->GetChildren().size(), 0);

    /**
     * @tc.steps: step4. Insert page to bottom when stageNode has no child.
     * @tc.expected: Expected insert failed.
     */
    EXPECT_FALSE(stageManager.InsertPage(firstNode, false));
    EXPECT_EQ(stageNode->GetChildren().size(), 0);

    /**
     * @tc.steps: step5. Push a Page into StageManager.
     * @tc.expected: Push successfully.
     */
    EXPECT_TRUE(stageManager.PushPage(firstNode));
    EXPECT_EQ(stageNode->GetChildren().size(), 1);
    EXPECT_EQ(stageNode->GetFirstChild(), firstNode);

    /**
     * @tc.steps: step6. Insert page bellow Top when stageNode has child.
     * @tc.expected: Expected insert success.
     */
    EXPECT_TRUE(stageManager.InsertPage(secondNode, true));
    EXPECT_EQ(stageNode->GetChildren().size(), 2);
    EXPECT_EQ(stageNode->GetFirstChild(), secondNode);

    /**
     * @tc.steps: step7. Insert page to bottom when stageNode has child.
     * @tc.expected: Expected insert success.
     */
    EXPECT_TRUE(stageManager.InsertPage(thirdNode, false));
    EXPECT_EQ(stageNode->GetChildren().size(), 3);
    EXPECT_EQ(stageNode->GetFirstChild(), thirdNode);
}

/**
 * @tc.name: StageManagerTest012
 * @tc.desc: Testing PageTransitionReport Function when context is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);
    RefPtr<MockPipelineContext> pipeline_bak = MockPipelineContext::pipeline_;
    MockPipelineContext::pipeline_ = nullptr;
    /**
     * @tc.steps: step3. execute PageTransitionReport Function when context is nullptr.
     * @tc.expected: Expected report success.
     */
    stageManager.PageTransitionReport("fromPage", "toPage");
    EXPECT_NE(stageNode, nullptr);

    /**
     * @tc.steps: step4. restore context
     */
    MockPipelineContext::pipeline_ = pipeline_bak;
}

/**
 * @tc.name: PagePattern FirePageTransitionStart001
 * @tc.desc: Test the PagePattern Fire Page Transition Start
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePattern_FirePageTransitionStart001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create some node and PagePattern.
     */
    auto parent = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto node = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    auto child = CustomMeasureLayoutNode::CreateCustomMeasureLayoutNode(2, "child");
    parent->AddChild(node);
    node->AddChild(child);
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>());
    pattern->AttachToFrameNode(node);
    pattern->ReloadPage();

    /**
     * @tc.steps: step2. add Element to nodeAnimatablePropertyMap_.
     * @tc.expected: GetAnimatablePropertyFloat seccuess.
     */
    auto FRAME_NODE = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<Pattern>());
    FRAME_NODE->nodeAnimatablePropertyMap_.emplace(
        "pageTransitionProperty", AceType::MakeRefPtr<NodeAnimatablePropertyBase>());
    pattern->frameNode_ = FRAME_NODE;
    EXPECT_TRUE(FRAME_NODE->GetAnimatablePropertyFloat("pageTransitionProperty"));
    pattern->FirePageTransitionStart();

    /**
     * @tc.steps: step3. create safeAreaInsets_ .
     * @tc.expected: create seccuessful.
     */
    auto pipeline = MockPipelineContext::GetCurrentContext();
    pipeline->SetInstallationFree(0);
    SafeAreaInsets::Inset insetleft;
    insetleft.end = 5;
    SafeAreaInsets::Inset insetTop;
    insetTop.end = 1;
    SafeAreaInsets::Inset insetRight;
    SafeAreaInsets::Inset insetBottom;
    insetBottom.start = RK356_HEIGHT - 1;
    insetBottom.end = RK356_HEIGHT;
    pipeline->safeAreaManager_->cutoutSafeArea_ = SafeAreaInsets(insetleft, insetTop, insetRight, insetBottom);

    /**
     * @tc.steps: step4. test BeforeCreateLayoutWrapper .
     * @tc.expected: GetInstallationFree is true.
     */
    pattern->BeforeCreateLayoutWrapper();
    EXPECT_FALSE(pipeline->GetInstallationFree());
}

/**
 * @tc.name: PagePattern FirePageTransitionFinish001
 * @tc.desc: Test the PagePattern Fire Page Transition Finish
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePattern_FirePageTransitionFinish001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create some node and PagePattern.
     */
    auto parent = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto node = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    auto child = CustomMeasureLayoutNode::CreateCustomMeasureLayoutNode(2, "child");
    parent->AddChild(node);
    node->AddChild(child);
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>());
    pattern->AttachToFrameNode(node);
    pattern->ReloadPage();

    /**
     * @tc.steps: step2. add Element to nodeAnimatablePropertyMap_.
     * @tc.expected: GetAnimatablePropertyFloat seccuess.
     */
    auto FRAME_NODE = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<Pattern>());
    FRAME_NODE->nodeAnimatablePropertyMap_.emplace(
        "pageTransitionProperty", AceType::MakeRefPtr<NodeAnimatablePropertyBase>());
    pattern->frameNode_ = FRAME_NODE;
    EXPECT_TRUE(FRAME_NODE->GetAnimatablePropertyFloat("pageTransitionProperty"));
    pattern->FirePageTransitionFinish();

    /**
     * @tc.steps: step3. create safeAreaInsets_ .
     * @tc.expected: create seccuessful.
     */
    auto pipeline = MockPipelineContext::GetCurrentContext();
    pipeline->SetInstallationFree(0);
    SafeAreaInsets::Inset insetleft;
    insetleft.end = 5;
    SafeAreaInsets::Inset insetTop;
    insetTop.end = 1;
    SafeAreaInsets::Inset insetRight;
    SafeAreaInsets::Inset insetBottom;
    insetBottom.start = RK356_HEIGHT - 1;
    insetBottom.end = RK356_HEIGHT;
    pipeline->safeAreaManager_->cutoutSafeArea_ = SafeAreaInsets(insetleft, insetTop, insetRight, insetBottom);

    /**
     * @tc.steps: step4. test BeforeCreateLayoutWrapper .
     * @tc.expected: GetInstallationFree is true.
     */
    pattern->BeforeCreateLayoutWrapper();
    EXPECT_FALSE(pipeline->GetInstallationFree());
}

/**
 * @tc.name: PagePatternTest001
 * @tc.desc: Testing OnDirtyLayoutWrapperSwap of PagePattern work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a PagePattern.
     */
    PagePattern pattern(AceType::MakeRefPtr<PageInfo>());
    /**
     * @tc.steps: step2. Calling the SetFirstBuildCallback function.
     * @tc.expected: The callback firstBuildCallback_ in the pagePattern not nullptr.
     */
    pattern.SetFirstBuildCallback(std::move(FLAG_FUNC));
    EXPECT_NE(pattern.firstBuildCallback_, nullptr);
    /**
     * @tc.steps: step3. try call OnDirtyLayoutWrapperSwap with different condition.
     * @tc.expected: the callback firstBuildCallback_ in the pagePattern cleared.
     */
    DirtySwapConfig config;
    pattern.OnDirtyLayoutWrapperSwap(nullptr, config);
    pattern.isFirstLoad_ = true;
    pattern.OnDirtyLayoutWrapperSwap(nullptr, config);
    pattern.OnDirtyLayoutWrapperSwap(nullptr, config);
    EXPECT_EQ(flag, 1);
    /**
     * @tc.steps: step4. Call SetFirstBuildCallback again.
     * @tc.expected: The callback will be executed immediately.
     */
    FLAG_FUNC = []() { flag++; };
    pattern.SetFirstBuildCallback(std::move(FLAG_FUNC));
    EXPECT_EQ(flag, 2);
    /**
     * @tc.steps: step4. Call SetFirstBuildCallback again and don's set func.
     * @tc.expected: The callback won't be executed.
     */
    pattern.SetFirstBuildCallback(nullptr);
    EXPECT_EQ(flag, 2);
}

/**
 * @tc.name: PagePatternTest002
 * @tc.desc: Testing BuildSharedTransitionMap of PagePattern work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a parent and some child node ,config the page.
     */
    auto node = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto child = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    child->GetRenderContext()->SetShareId("shareId");
    auto child2 = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 2, AceType::MakeRefPtr<StagePattern>());
    auto child3 = CustomNode::CreateCustomNode(3, "child");
    node->AddChild(child);
    node->AddChild(child2);
    node->AddChild(child3);
    PagePattern pattern(AceType::MakeRefPtr<PageInfo>());
    pattern.AttachToFrameNode(node);
    /**
     * @tc.steps: step2. Calling the BuildSharedTransitionMap function.
     * @tc.expected: The property sharedTransitionMap_ in the pagePattern size meets expectations.
     */
    pattern.BuildSharedTransitionMap();
    EXPECT_EQ(pattern.sharedTransitionMap_.size(), 1);
}

/**
 * @tc.name: PagePatternTest003
 * @tc.desc: Testing ProcessHideState And ProcessShowState of PagePattern work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create some node and PagePattern.
     */
    auto parent = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto node = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    auto child = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 2, AceType::MakeRefPtr<StagePattern>());
    parent->AddChild(node);
    node->AddChild(child);
    child->GetRenderContext()->SetShareId("shareId");
    PagePattern pattern(AceType::MakeRefPtr<PageInfo>());
    pattern.AttachToFrameNode(node);

    /**
     * @tc.steps: step2. Calling the ProcessShowState function.
     * @tc.expected: Call node isActive function return true.
     */
    pattern.ProcessShowState();
    EXPECT_TRUE(node->IsActive());

    /**
     * @tc.steps: step3. Calling the ProcessHideState function.
     * @tc.expected: Call node isActive function return false.
     */
    pattern.ProcessHideState();
    EXPECT_FALSE(node->IsActive());
}

/**
 * @tc.name: PagePatternTest004
 * @tc.desc: Testing the Show and Hide Related Methods of PagePattern.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest004, TestSize.Level1)
{
    Container::Current()->state_ = Frontend::State::ON_SHOW;
    /**
     * @tc.steps: step1. Create some node and PagePattern.
     */
    auto parent = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto node = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    auto child = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 2, AceType::MakeRefPtr<StagePattern>());
    parent->AddChild(node);
    node->AddChild(child);
    PagePattern pattern(AceType::MakeRefPtr<PageInfo>());
    pattern.AttachToFrameNode(node);
    /**
     * @tc.steps: step2. Calling the MarkRenderDone function.
     * @tc.expected: The property isRenderDone_ in the pagePattern is true
     */
    pattern.MarkRenderDone();
    EXPECT_TRUE(pattern.isRenderDone_);
    /**
     * @tc.steps: step3. Calling the OnShow and OnHide.
     * @tc.expected: The property isOnShow_ meets expectations.
     */
    pattern.OnShow();
    EXPECT_TRUE(pattern.isOnShow_);
    pattern.OnHide();
    EXPECT_FALSE(pattern.isOnShow_);
    /**
     * @tc.steps: step4. set show hide callback and call show hide again.
     * @tc.expected: The callback call times meets expectation.
     */
    pattern.SetOnPageShow(std::move(FLAG_FUNC));
    FLAG_FUNC = []() { flag++; };
    pattern.SetOnPageHide(std::move(FLAG_FUNC));
    pattern.OnShow();
    pattern.OnHide();
    EXPECT_EQ(flag, 2);
}

/**
 * @tc.name: PagePatternTest005
 * @tc.desc: Test the PageTransition related functions in the PagePattern work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create some node and PagePattern.
     */
    auto parent = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto node = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    auto child = CustomMeasureLayoutNode::CreateCustomMeasureLayoutNode(2, "child");
    parent->AddChild(node);
    node->AddChild(child);
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>());
    pattern->AttachToFrameNode(node);
    pattern->ReloadPage();

    /**
     * @tc.steps: step2. Create PageTransitionEffect with option.
     */
    PageTransitionOption option;
    option.routeType = RouteType::POP;
    auto effect = AceType::MakeRefPtr<PageTransitionEffect>(PageTransitionType::ENTER, option);

    /**
     * @tc.steps: step3. Calling the AddPageTransition function.
     * @tc.expected: Calling the GetTopTransition function returned not nullptr.
     */
    pattern->AddPageTransition(effect);
    EXPECT_NE(pattern->GetTopTransition(), nullptr);

    /**
     * @tc.steps: step5. SetUserCallback and recall TriggerPageTransition and StopPageTransition.
     */
    effect->SetUserCallback([](RouteType routeType, const float& value) {});
    pattern->SetPageTransitionFunc(std::move(FLAG_FUNC));
    /**
     * @tc.steps: step6.change some params ,recall TriggerPageTransition and StopPageTransition.
     * @tc.expected: The FLAG_FUNC call times meets expectation.
     */
    auto innerEffect = pattern->FindPageTransitionEffect(PageTransitionType::ENTER_POP);
    ASSERT_NE(effect, nullptr);
    innerEffect->animationOption_.delay = -1;
    /**
     * @tc.steps: step7.Calling the ClearPageTransitionEffect function.
     * @tc.expected: The GetTopTransition function returns a nullptr.
     */
    pattern->ClearPageTransitionEffect();
    EXPECT_EQ(pattern->GetTopTransition(), nullptr);
}

/**
 * @tc.name: PagePatternTest006
 * @tc.desc: Testing AddJsAnimator And GetJsAnimator of PagePattern work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create PagePattern.
     */
    PagePattern pattern(AceType::MakeRefPtr<PageInfo>());

    /**
     * @tc.steps: step2. Create AnimatorInfo.
     */
    auto animatorInfo = AceType::MakeRefPtr<Framework::AnimatorInfo>();

    /**
     * @tc.steps: step3. Calling the GetJsAnimator function in the PagePattern.
     * @tc.expected: The GetJsAnimator function returned nullptr;
     */
    EXPECT_EQ(pattern.GetJsAnimator(TEST_ANIMATOR_ID), nullptr);

    /**
     * @tc.steps: step4. Calling the SetAnimator function in the PagePattern.
     * @tc.expected: The GetJsAnimator function returned not nullptr;
     */
    animatorInfo->SetAnimator(AceType::MakeRefPtr<Animator>(TEST_ANIMATOR_ID.c_str()));
    pattern.AddJsAnimator(TEST_ANIMATOR_ID, animatorInfo);
    EXPECT_NE(pattern.GetJsAnimator(TEST_ANIMATOR_ID), nullptr);
}
/**
 * @tc.name: PagePatternTest007
 * @tc.desc: Test the PagePattern related functions in the PagePattern work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create some node and PagePattern.
     */
    auto parent = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto node = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    auto child = CustomMeasureLayoutNode::CreateCustomMeasureLayoutNode(2, "child");
    parent->AddChild(node);
    node->AddChild(child);
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>());
    pattern->AttachToFrameNode(node);
    pattern->ReloadPage();

    /**
     * @tc.steps: step2. add Element to nodeAnimatablePropertyMap_.
     * @tc.expected: GetAnimatablePropertyFloat seccuess.
     */
    auto FRAME_NODE = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<Pattern>());
    FRAME_NODE->nodeAnimatablePropertyMap_.emplace(
        "pageTransitionProperty", AceType::MakeRefPtr<NodeAnimatablePropertyBase>());
    pattern->frameNode_ = FRAME_NODE;
    EXPECT_TRUE(FRAME_NODE->GetAnimatablePropertyFloat("pageTransitionProperty"));

    /**
     * @tc.steps: step3. test BeforeCreateLayoutWrapper.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    pattern->BeforeCreateLayoutWrapper();
    EXPECT_FALSE(pipeline->GetInstallationFree());

    pipeline->windowManager_ = AceType::MakeRefPtr<WindowManager>();
    pipeline->safeAreaManager_->keyboardSafeAreaEnabled_ = true;
    pipeline->windowManager_->windowGetModeCallback_ = []() -> WindowMode { return WindowMode::WINDOW_MODE_FLOATING; };
    pipeline->SetWindowModal(WindowModal::CONTAINER_MODAL);
    auto inset = pipeline->GetSafeArea();
    inset.bottom_.start = 0;
    inset.bottom_.end = 1;
    pattern->BeforeCreateLayoutWrapper();
    EXPECT_FALSE(pipeline->GetInstallationFree());

    pipeline->SetInstallationFree(1);
    pattern->BeforeCreateLayoutWrapper();
    EXPECT_TRUE(pipeline->GetInstallationFree());

    /**
     * @tc.steps: step4. coverage AvoidKeyboard.
     * @tc.expected: true.
     */
    pipeline->safeAreaManager_->keyboardSafeAreaEnabled_ = true;
    bool bResult = pattern->AvoidKeyboard();
    EXPECT_TRUE(bResult);
}

/**
 * @tc.name: PagePatternTest008
 * @tc.desc: Test the PagePattern related functions in the PagePattern work correctly.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create some node and PagePattern.
     */
    auto parent = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto node = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    auto child = CustomMeasureLayoutNode::CreateCustomMeasureLayoutNode(2, "child");
    parent->AddChild(node);
    node->AddChild(child);
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>());
    pattern->AttachToFrameNode(node);
    pattern->ReloadPage();

    /**
     * @tc.steps: step2. add Element to nodeAnimatablePropertyMap_.
     * @tc.expected: GetAnimatablePropertyFloat seccuess.
     */
    auto FRAME_NODE = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<Pattern>());
    FRAME_NODE->nodeAnimatablePropertyMap_.emplace(
        "pageTransitionProperty", AceType::MakeRefPtr<NodeAnimatablePropertyBase>());
    pattern->frameNode_ = FRAME_NODE;
    EXPECT_TRUE(FRAME_NODE->GetAnimatablePropertyFloat("pageTransitionProperty"));

    /**
     * @tc.steps: step3. create safeAreaInsets_ .
     * @tc.expected: create seccuessful.
     */
    auto pipeline = MockPipelineContext::GetCurrentContext();
    pipeline->SetInstallationFree(0);
    SafeAreaInsets::Inset insetleft;
    insetleft.end = 5;
    SafeAreaInsets::Inset insetTop;
    insetTop.end = 1;
    SafeAreaInsets::Inset insetRight;
    SafeAreaInsets::Inset insetBottom;
    insetBottom.start = RK356_HEIGHT - 1;
    insetBottom.end = RK356_HEIGHT;
    pipeline->safeAreaManager_->cutoutSafeArea_ = SafeAreaInsets(insetleft, insetTop, insetRight, insetBottom);
    auto host = pattern->GetHost();
    auto props = host->GetLayoutProperty();
    props->UpdateSafeAreaInsets(pipeline->safeAreaManager_->cutoutSafeArea_);
    EXPECT_TRUE(props->GetSafeAreaInsets());

    /**
     * @tc.steps: step4. test BeforeCreateLayoutWrapper .
     * @tc.expected: GetInstallationFree is true.
     */
    pattern->BeforeCreateLayoutWrapper();
    EXPECT_FALSE(pipeline->GetInstallationFree());

    /**
     * @tc.steps: step5. coverage AvoidKeyboard.
     * @tc.expected: true.
     */
    pipeline->safeAreaManager_->keyboardSafeAreaEnabled_ = true;
    bool bResult = pattern->AvoidKeyboard();
    EXPECT_TRUE(bResult);

    /**
     * @tc.steps: step5. set keyboardInset_ to button.
     * @tc.expected: set success and Valid().
     */
    pipeline->GetSafeAreaManager()->keyboardInset_ = SafeAreaInsets::Inset(insetBottom);
    pattern->BeforeCreateLayoutWrapper();
    EXPECT_TRUE(pipeline->GetSafeAreaManager()->GetKeyboardInset().IsValid());
}

/**
 * @tc.name: PageTransitionModelTest001
 * @tc.desc: Testing .
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PageTransitionModelTest001, TestSize.Level1)
{
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    stageNode->pattern_ = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>());
    ViewStackProcessor::GetInstance()->SetPageNode(stageNode);

    /**
     * @tc.steps: step1. Create.
     * @tc.expected: pageTransitionEffects_ clear;
     */
    PageTransitionModelNG pageTransitionModel;
    pageTransitionModel.Create();
    EXPECT_EQ(stageNode->GetPattern<PagePattern>()->pageTransitionEffects_.size(), 0);

    pageTransitionModel.Pop();

    /**
     * @tc.steps: step2. CreateTransition.
     * @tc.expected: pageTransitionEffects_ add;
     */
    PageTransitionOption option;
    pageTransitionModel.CreateTransition(PageTransitionType::ENTER, option);
    EXPECT_EQ(stageNode->GetPattern<PagePattern>()->pageTransitionEffects_.size(), 1);

    /**
     * @tc.steps: step3. SetOpacityEffect.
     * @tc.expected: set Success;
     */
    pageTransitionModel.SetOpacityEffect(0.0);
    EXPECT_EQ(stageNode->GetPattern<PagePattern>()->GetTopTransition()->opacity_, 0.0);

    pageTransitionModel.SetOpacityEffect(10);
    EXPECT_EQ(stageNode->GetPattern<PagePattern>()->GetTopTransition()->opacity_, 10);

    /**
     * @tc.steps: step4. SetScaleEffect.
     * @tc.expected: set Success;
     */
    ScaleOptions scale(5.0, 6, 7, CalcDimension(), CalcDimension());
    pageTransitionModel.SetScaleEffect(scale);
    EXPECT_TRUE(stageNode->GetPattern<PagePattern>()->GetTopTransition()->scale_ == scale);

    /**
     * @tc.steps: step5. SetTranslateEffect.
     * @tc.expected: set Success;
     */
    TranslateOptions transop(5.0, 6, 7);
    pageTransitionModel.SetTranslateEffect(transop);
    EXPECT_TRUE(stageNode->GetPattern<PagePattern>()->GetTopTransition()->translate_ == transop);

    /**
     * @tc.steps: step6. SetSlideEffect.
     * @tc.expected: set Success;
     */
    pageTransitionModel.SetSlideEffect(SlideEffect::NONE);
    EXPECT_EQ(stageNode->GetPattern<PagePattern>()->GetTopTransition()->slide_, SlideEffect::NONE);

    /**
     * @tc.steps: step7. SetOnEnter.
     * @tc.expected: set Success;
     */
    int iTemp = 0;
    auto myLambda = [&iTemp](RouteType type, const float& y) { iTemp++; };
    pageTransitionModel.SetOnEnter(myLambda);
    stageNode->GetPattern<PagePattern>()->GetTopTransition()->userCallback_(RouteType::PUSH, 2);
    EXPECT_EQ(iTemp, 1);

    /**
     * @tc.steps: step8. SetOnExit.
     * @tc.expected: set Success;
     */
    auto myLambda2 = [&iTemp](RouteType type, const float& y) { iTemp--; };
    pageTransitionModel.SetOnExit(myLambda2);
    stageNode->GetPattern<PagePattern>()->GetTopTransition()->userCallback_(RouteType::PUSH, 2);
    EXPECT_EQ(iTemp, 0);
}

/**
 * @tc.name: PageTransitionModelTest002
 * @tc.desc: Testing .
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PageTransitionModelTest002, TestSize.Level1)
{
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    stageNode->pattern_ = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>());
    ViewStackProcessor::GetInstance()->SetPageNode(stageNode);
    PageTransitionModelNG pageTransitionModel;
    PageTransitionOption option;
    pageTransitionModel.CreateTransition(PageTransitionType::ENTER, option);
    /**
     * @tc.steps: step1. SetSlideEffect is START.
     * @tc.expected: set Success;
     */
    pageTransitionModel.SetSlideEffect(SlideEffect::START);
    EXPECT_EQ(stageNode->GetPattern<PagePattern>()->GetTopTransition()->slide_, SlideEffect::START);

    /**
     * @tc.steps: step2. SetSlideEffect is END.
     * @tc.expected: set Success;
     */
    pageTransitionModel.SetSlideEffect(SlideEffect::END);
    EXPECT_EQ(stageNode->GetPattern<PagePattern>()->GetTopTransition()->slide_, SlideEffect::END);
}

/**
 * @tc.name: StageLayoutAlgorithmTest001
 * @tc.desc: Testing .
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageLayoutAlgorithmTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. creat a layoutwrapper and SetLayoutAlgorithm for it.
     */
    auto rowFrameNode = FrameNode::CreateFrameNode("test", 0, AceType::MakeRefPtr<StagePattern>());
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    RefPtr<LayoutWrapperNode> layoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(rowFrameNode, geometryNode, rowFrameNode->GetLayoutProperty());

    auto rowLayoutPattern = rowFrameNode->GetPattern<StagePattern>();
    ASSERT_NE(rowLayoutPattern, nullptr);
    auto rowLayoutAlgorithm = rowLayoutPattern->CreateLayoutAlgorithm();
    ASSERT_NE(rowLayoutAlgorithm, nullptr);
    layoutWrapper->SetLayoutAlgorithm(AccessibilityManager::MakeRefPtr<LayoutAlgorithmWrapper>(rowLayoutAlgorithm));

    /**
     * @tc.steps: step2. layout parameter initialization.
     */
    LayoutConstraintF parentLayoutConstraint;
    parentLayoutConstraint.maxSize = CONTAINER_SIZE;
    parentLayoutConstraint.percentReference = CONTAINER_SIZE;
    parentLayoutConstraint.selfIdealSize.SetSize(SizeF(RK356_WIDTH, ROW_HEIGHT));
    PaddingProperty noPadding;
    noPadding.left = CalcLength(NOPADDING);
    noPadding.right = CalcLength(NOPADDING);
    noPadding.top = CalcLength(NOPADDING);
    noPadding.bottom = CalcLength(NOPADDING);

    /**
     * @tc.steps: step3. Perform element updates.
     */
    layoutWrapper->GetLayoutProperty()->UpdatePadding(noPadding);
    layoutWrapper->GetLayoutProperty()->UpdateLayoutConstraint(parentLayoutConstraint);
    layoutWrapper->GetLayoutProperty()->UpdateContentConstraint();

    /**
     * @tc.steps: step4. creat a childLayoutWrapper and add to layoutWrapper.
     */
    auto childLayoutWrapper = CreatChildlayoutWrapper();
    layoutWrapper->AppendChild(childLayoutWrapper);

    /**
     * @tc.steps: step5. call Measure and Layout.
     * @tc.expected: Set FrameOffset Success.
     */
    StageLayoutAlgorithm stageLayoutAlgorithm;
    stageLayoutAlgorithm.Measure(AccessibilityManager::RawPtr(layoutWrapper));
    stageLayoutAlgorithm.Layout(AccessibilityManager::RawPtr(layoutWrapper));
    auto childFrameSize = childLayoutWrapper->GetGeometryNode()->GetFrameSize();
    auto stageSize = layoutWrapper->GetGeometryNode()->GetFrameSize();
    bool bEqual =
        childLayoutWrapper->GetGeometryNode()->GetFrameOffset() ==
        OffsetF((stageSize.Width() - childFrameSize.Width()) / 2, (stageSize.Height() - childFrameSize.Height()) / 2);
    EXPECT_TRUE(bEqual);
}

/**
 * @tc.name: PagePatternTest009
 * @tc.desc: test OnBackPressed
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest009, TestSize.Level1)
{
    const auto& pageNode = ViewStackProcessor::GetInstance()->GetPageNode();
    auto pattern = pageNode->GetPattern<PagePattern>();
    auto result = pattern->OnBackPressed();
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: PagePatternTest010
 * @tc.desc: test OnBackPressed
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest010, TestSize.Level1)
{
    const auto& pageNode = ViewStackProcessor::GetInstance()->GetPageNode();
    auto pattern = pageNode->GetPattern<PagePattern>();
    auto result = pattern->OnBackPressed();
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: PagePatternTest011
 * @tc.desc: test OnBackPressed
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest011, TestSize.Level1)
{
    const auto& pageNode = ViewStackProcessor::GetInstance()->GetPageNode();
    auto pattern = pageNode->GetPattern<PagePattern>();
    auto backPressedFunc = []() -> bool { return false; };
    pattern->isPageInTransition_ = false;
    pattern->SetOnBackPressed(backPressedFunc);
    auto result = pattern->OnBackPressed();
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: PagePatternTest012
 * @tc.desc: test OnBackPressed
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest012, TestSize.Level1)
{
    const auto& pageNode = ViewStackProcessor::GetInstance()->GetPageNode();
    auto pattern = pageNode->GetPattern<PagePattern>();
    auto backPressedFunc = []() -> bool { return false; };
    pattern->isPageInTransition_ = false;
    pattern->SetOnBackPressed(backPressedFunc);
    auto overlayManagernode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto overlayManger = AceType::MakeRefPtr<OverlayManager>(overlayManagernode);
    pattern->overlayManager_ = overlayManger;
    auto result = pattern->OnBackPressed();
    EXPECT_EQ(result, false);
}

/**
 * @tc.name: PagePatternTest015
 * @tc.desc: test OnBackPressed
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest015, TestSize.Level1)
{
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto testStageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    auto UInode = AceType::DynamicCast<NG::UINode>(testStageManager);
    testStageManager->stageNode_->children_.push_back(UInode);
    testStageManager->stageInTrasition_ = true;
    auto nodeTest = testStageManager->GetPrevPageWithTransition();
    EXPECT_EQ(testStageManager->stageInTrasition_, true);
}

/**
 * @tc.name: PagePatternTest016
 * @tc.desc: test OnBackPressed
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest016, TestSize.Level1)
{
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto testStageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    auto UInode = AceType::DynamicCast<NG::UINode>(testStageManager);
    testStageManager->stageNode_->children_.push_back(UInode);
    testStageManager->stageInTrasition_ = false;
    auto nodeTest = testStageManager->GetPrevPageWithTransition();
    EXPECT_EQ(testStageManager->stageInTrasition_, false);
}

/**
 * @tc.name: PagePatternTest017
 * @tc.desc: test GetLastPageWithTransition
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest017, TestSize.Level1)
{
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto testStageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    auto UInode = AceType::DynamicCast<NG::UINode>(testStageManager);
    testStageManager->stageNode_->children_.push_back(UInode);
    testStageManager->stageInTrasition_ = false;
    testStageManager->stageNode_->children_.clear();
    auto nodeTest = testStageManager->GetLastPageWithTransition();
    EXPECT_EQ(testStageManager->stageInTrasition_, false);
}

/**
 * @tc.name: PagePatternTest018
 * @tc.desc: test OnBackPressed
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTest018, TestSize.Level1)
{
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto testStageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    auto UInode = AceType::DynamicCast<NG::UINode>(testStageManager);
    testStageManager->stageNode_->children_.push_back(UInode);
    testStageManager->stageInTrasition_ = false;
    testStageManager->stageNode_->children_.clear();
    auto nodeTest = testStageManager->GetPrevPageWithTransition();
    EXPECT_EQ(testStageManager->stageInTrasition_, false);
}

/**
 * @tc.name: GetTopPagesWithTransition001
 * @tc.desc: test branch: if (page)
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, GetTopPagesWithTransition001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StageManager.
     */
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(stageNode, nullptr);
    auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    ASSERT_NE(stageManager, nullptr);

    /**
     * @tc.steps: step2. Call function GetTopPagesWithTransition.
     *                   Branch: if (page) {
     *                   Condition: page => nullptr
     * @tc.expected: No pageNode will return.
     */
    auto topPages = stageManager->GetTopPagesWithTransition();
    ASSERT_TRUE(topPages.empty());

    /**
     * @tc.steps: step3. Add one pageNode to StageNode, and call function GetTopPagesWithTransition again.
     *                   Branch: if (page) {
     *                   Condition: page != nullptr.
     * @tc.expected: Only one pageNode will return.
     */
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(1, "testUrl", "testPath");
    ASSERT_NE(pageInfo, nullptr);
    auto pagePattern = AceType::MakeRefPtr<PagePattern>(pageInfo);
    ASSERT_NE(pagePattern, nullptr);
    auto pageNode =
        FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pagePattern);
    ASSERT_NE(pageNode, nullptr);
    stageNode->AddChild(pageNode);
    topPages = stageManager->GetTopPagesWithTransition();
    ASSERT_EQ(topPages.size(), 1);
    ASSERT_EQ(topPages[0], pageNode);
}

/**
 * @tc.name: GetTopPagePaths001
 * @tc.desc: test branch: for (auto& page : pages)
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, GetTopPagePaths001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StageNode and StageManager.
     */
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(stageNode, nullptr);
    auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    ASSERT_NE(stageManager, nullptr);
    std::string pageUrl = "";
    const std::string TEST_PATH = "TestPath/TestName";
    auto testGetPagePathCallback = [&pageUrl, &TEST_PATH](const std::string& url) -> std::string {
        pageUrl = url;
        return TEST_PATH;
    };
    stageManager->SetGetPagePathCallback(std::move(testGetPagePathCallback));

    /**
     * @tc.steps: step2. Call function GetTopPagePaths.
     *                   Branch: for (auto& page : pages)
     *                   Condition: pages is empty
     * @tc.expected: No pagePath will return.
     */
    auto topPagePaths = stageManager->GetTopPagePaths();
    ASSERT_TRUE(topPagePaths.empty());

    /**
     * @tc.steps: step3. Add one page to StageNode, then call function GetTopPagePaths again.
     *                   Branch: for (auto& page : pages)
     *                   Condition: pages contains one page
     * @tc.expected: One pagePath will return.
     */
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(1, "myUrl", "myPath");
    ASSERT_NE(pageInfo, nullptr);
    auto pagePattern = AceType::MakeRefPtr<PagePattern>(pageInfo);
    ASSERT_NE(pagePattern, nullptr);
    auto pageNode =
        FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pagePattern);
    ASSERT_NE(pageNode, nullptr);
    stageNode->AddChild(pageNode);
    topPagePaths = stageManager->GetTopPagePaths();
    ASSERT_EQ(topPagePaths.size(), 1);
    ASSERT_EQ(topPagePaths[0], TEST_PATH);
    ASSERT_EQ(pageUrl, "myUrl");
}

/**
 * @tc.name: MovePageToFront
 * @tc.desc: test animationPage equal srcPage
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, MovePageToFront, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create StagePattern and some PagePattern.
     */
    auto stageNode = FrameNode::CreateFrameNode(FRAME_NODE_TAG, 0, AceType::MakeRefPtr<StagePattern>());
    auto firstNode =
        FrameNode::CreateFrameNode("1", 1, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto secondNode =
        FrameNode::CreateFrameNode("2", 2, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto thirdNode =
        FrameNode::CreateFrameNode("3", 3, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto fourthNode =
        FrameNode::CreateFrameNode("4", 4, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));

    /**
     * @tc.steps: step2. Create a StageManager based on stageNode.
     */
    StageManager stageManager(stageNode);
    stageManager.PushPage(firstNode);
    stageManager.PushPage(secondNode, false, false);
    stageManager.PushPage(thirdNode, true, false);
    stageManager.PushPage(fourthNode, false, true);
    EXPECT_EQ(stageNode->GetChildren().size(), 4);

    stageManager.srcPageNode_ = thirdNode;

    stageManager.MovePageToFront(firstNode);
    EXPECT_EQ(stageManager.animationSrcPage_, stageManager.srcPageNode_);
}

// ===================== Branch coverage tests for page_pattern.cpp / stage_manager.cpp =====================

/**
 * @tc.name: PagePatternSlideTransitionEffect001
 * @tc.desc: Branch: all direction cases of PagePattern::SlideTransitionEffect in
 *           left-to-right and right-to-left layout modes.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternSlideTransitionEffect001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a PagePattern without host (SlideTransitionEffect
     *                   only computes the translate offset).
     */
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    ASSERT_NE(pattern, nullptr);
    const RectF rect(10.0f, 20.0f, 100.0f, 200.0f);
    const bool rtlBak = AceApplicationInfo::GetInstance().IsRightToLeft();

    /**
     * @tc.steps: step2. Call SlideTransitionEffect for every slide direction.
     * @tc.expected: Branch: SlideEffect::LEFT / RIGHT / TOP / BOTTOM / START / END / NONE.
     */
    TranslateOptions slideLeft;
    pattern->SlideTransitionEffect(SlideEffect::LEFT, rect, slideLeft);
    EXPECT_EQ(slideLeft.x, Dimension(-rect.Width()));

    TranslateOptions slideRight;
    pattern->SlideTransitionEffect(SlideEffect::RIGHT, rect, slideRight);
    EXPECT_EQ(slideRight.x, Dimension(rect.Width()));

    TranslateOptions slideBottom;
    pattern->SlideTransitionEffect(SlideEffect::BOTTOM, rect, slideBottom);
    EXPECT_EQ(slideBottom.y, Dimension(rect.Height()));

    TranslateOptions slideTop;
    pattern->SlideTransitionEffect(SlideEffect::TOP, rect, slideTop);
    EXPECT_EQ(slideTop.y, Dimension(-rect.Height()));

    // Branch: SlideEffect::START / END with IsRightToLeft() == false
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;
    TranslateOptions startLtr;
    pattern->SlideTransitionEffect(SlideEffect::START, rect, startLtr);
    EXPECT_EQ(startLtr.x, Dimension(-rect.Width()));
    TranslateOptions endLtr;
    pattern->SlideTransitionEffect(SlideEffect::END, rect, endLtr);
    EXPECT_EQ(endLtr.x, Dimension(rect.Width()));

    // Branch: SlideEffect::START / END with IsRightToLeft() == true
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    TranslateOptions startRtl;
    pattern->SlideTransitionEffect(SlideEffect::START, rect, startRtl);
    EXPECT_EQ(startRtl.x, Dimension(rect.Width()));
    TranslateOptions endRtl;
    pattern->SlideTransitionEffect(SlideEffect::END, rect, endRtl);
    EXPECT_EQ(endRtl.x, Dimension(-rect.Width()));

    // Branch: SlideEffect::NONE keeps the default translate.
    TranslateOptions slideNone;
    pattern->SlideTransitionEffect(SlideEffect::NONE, rect, slideNone);
    EXPECT_EQ(slideNone.x, Dimension(0.0f));
    EXPECT_EQ(slideNone.y, Dimension(0.0f));

    AceApplicationInfo::GetInstance().isRightToLeft_ = rtlBak;
}

/**
 * @tc.name: PagePatternGetPageTransitionEffect001
 * @tc.desc: Branch: PagePattern::GetPageTransitionEffect with slide effect, with
 *           translate effect and without both.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternGetPageTransitionEffect001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a PagePattern attached to a page node.
     */
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    ASSERT_NE(pattern, nullptr);
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(pageNode, nullptr);

    PageTransitionOption option;
    /**
     * @tc.steps: step2. Call GetPageTransitionEffect with a slide effect.
     * @tc.expected: Branch: transition->GetSlideEffect().has_value() == true.
     */
    auto slideTransition = AceType::MakeRefPtr<PageTransitionEffect>(PageTransitionType::ENTER_POP, option);
    slideTransition->SetSlideEffect(SlideEffect::LEFT);
    auto slideResult = pattern->GetPageTransitionEffect(slideTransition);
    ASSERT_NE(slideResult, nullptr);
    EXPECT_EQ(slideResult->GetPageTransitionType(), PageTransitionType::ENTER_POP);
    ASSERT_TRUE(slideResult->GetTranslateEffect().has_value());
    EXPECT_TRUE(slideResult->GetPageTransitionRectF().has_value());
    EXPECT_TRUE(slideResult->GetDefaultPageTransitionRectF().has_value());

    /**
     * @tc.steps: step3. Call GetPageTransitionEffect with a translate effect.
     * @tc.expected: Branch: transition->GetTranslateEffect().has_value() == true.
     */
    auto translateTransition = AceType::MakeRefPtr<PageTransitionEffect>(PageTransitionType::ENTER_PUSH, option);
    translateTransition->SetTranslateEffect(TranslateOptions(10.0f, 20.0f, 0.0f));
    auto translateResult = pattern->GetPageTransitionEffect(translateTransition);
    ASSERT_NE(translateResult, nullptr);
    ASSERT_TRUE(translateResult->GetTranslateEffect().has_value());

    /**
     * @tc.steps: step4. Call GetPageTransitionEffect without slide/translate.
     * @tc.expected: Branch: both has_value() == false, translate stays default.
     */
    auto plainTransition = AceType::MakeRefPtr<PageTransitionEffect>(PageTransitionType::EXIT_PUSH, option);
    auto plainResult = pattern->GetPageTransitionEffect(plainTransition);
    ASSERT_NE(plainResult, nullptr);
    ASSERT_TRUE(plainResult->GetTranslateEffect().has_value());
    EXPECT_EQ(plainResult->GetTranslateEffect().value().x, Dimension(0.0f));
}

/**
 * @tc.name: PagePatternTriggerPageTransition001
 * @tc.desc: Branch: custom transition path of TriggerPageTransition when the found
 *           effect has a user callback.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTriggerPageTransition001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a page node with PagePattern and attach it to main tree.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(pageNode, nullptr);
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));

    /**
     * @tc.steps: step2. Register a transition effect with slide and user callback.
     */
    int32_t userCallbackCount = 0;
    PageTransitionOption option;
    auto effect = AceType::MakeRefPtr<PageTransitionEffect>(PageTransitionType::ENTER, option);
    effect->SetSlideEffect(SlideEffect::LEFT);
    effect->SetUserCallback([&userCallbackCount](RouteType routeType, const float& value) { userCallbackCount++; });
    pattern->AddPageTransition(effect);

    /**
     * @tc.steps: step3. Call TriggerPageTransition.
     * @tc.expected: Branch: effect && effect->GetUserCallback() == true (custom path),
     *                   TriggerDefaultTransition(nullptr, type) => isCustomTransition_ == true,
     *                   mock animation triggers the finish callback synchronously.
     */
    pattern->TriggerPageTransition(nullptr, PageTransitionType::ENTER_POP);
    EXPECT_GE(userCallbackCount, 1);
    EXPECT_TRUE(pattern->isCustomTransition_);
    EXPECT_EQ(pattern->pageTransitionFinish_, nullptr);
}

/**
 * @tc.name: PagePatternTriggerPageTransition002
 * @tc.desc: Branch: default transition path of TriggerPageTransition and every
 *           GetDefaultPageTransition type in LTR/RTL modes.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternTriggerPageTransition002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a page node without any custom transition effect.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    const bool rtlBak = AceApplicationInfo::GetInstance().IsRightToLeft();
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(pageNode, nullptr);
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));

    /**
     * @tc.steps: step2. Trigger a default enter-push transition with a finish callback.
     * @tc.expected: Branch: no user callback => TriggerDefaultTransition(non-null onFinish)
     *                   => isCustomTransition_ == false, mock animation runs the finish
     *                   callback synchronously.
     */
    int32_t finishCount = 0;
    std::function<void()> onFinish = [&finishCount]() { finishCount++; };
    AceApplicationInfo::GetInstance().isRightToLeft_ = false;
    pattern->TriggerPageTransition(onFinish, PageTransitionType::ENTER_PUSH);
    EXPECT_FALSE(pattern->isCustomTransition_);
    EXPECT_EQ(finishCount, 1);
    EXPECT_EQ(pattern->pageTransitionFinish_, nullptr);

    /**
     * @tc.steps: step3. Trigger the remaining default transition types in LTR.
     * @tc.expected: Branch: GetDefaultPageTransition(ENTER_POP) and (EXIT_PUSH) with
     *                   IsRightToLeft() == false.
     */
    pattern->TriggerPageTransition(nullptr, PageTransitionType::ENTER_POP);
    pattern->TriggerPageTransition(nullptr, PageTransitionType::EXIT_PUSH);

    /**
     * @tc.steps: step3.5. Trigger with a type that is neither enter nor exit.
     * @tc.expected: Branch: TriggerDefaultTransition returns early, the finish
     *                   callback stays pending.
     */
    pattern->TriggerPageTransition(nullptr, PageTransitionType::NONE);
    EXPECT_NE(pattern->pageTransitionFinish_, nullptr);

    /**
     * @tc.steps: step4. Trigger all types again in RTL mode.
     * @tc.expected: Branch: UpdateEnterPushEffect / UpdateDefaultEnterPopEffect /
     *                   UpdateExitPushEffect with IsRightToLeft() == true.
     */
    AceApplicationInfo::GetInstance().isRightToLeft_ = true;
    pattern->TriggerPageTransition(onFinish, PageTransitionType::ENTER_PUSH);
    EXPECT_EQ(finishCount, 2);
    pattern->TriggerPageTransition(nullptr, PageTransitionType::ENTER_POP);
    pattern->TriggerPageTransition(nullptr, PageTransitionType::EXIT_PUSH);

    AceApplicationInfo::GetInstance().isRightToLeft_ = rtlBak;
}

/**
 * @tc.name: PagePatternRecordPageEvent001
 * @tc.desc: Branch: RecordPageEvent recorder switch on/off and show/hide event types.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternRecordPageEvent001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create patterns with EntryPageInfo and plain PageInfo.
     */
    auto entryPageInfo = AceType::MakeRefPtr<EntryPageInfo>(1, "pages/index", "pages/index", "{\"k\":\"v\"}");
    ASSERT_NE(entryPageInfo, nullptr);
    auto entryPattern = AceType::MakeRefPtr<PagePattern>(entryPageInfo);
    ASSERT_NE(entryPattern, nullptr);
    auto plainPattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(2, "url", "path"));
    ASSERT_NE(plainPattern, nullptr);

    /**
     * @tc.steps: step2. Record show/hide with recorder enabled (default switches).
     * @tc.expected: Branch: IsPageRecordEnable() == true, isShow == true/false,
     *                   entryPageInfo != nullptr (SetShowTime / duration path) and
     *                   entryPageInfo == nullptr for the plain page info.
     */
    entryPattern->RecordPageEvent(true);
    EXPECT_GT(entryPageInfo->GetShowTime(), 0);
    entryPattern->RecordPageEvent(false);
    plainPattern->RecordPageEvent(true);
    plainPattern->RecordPageEvent(false);

    /**
     * @tc.steps: step3. Enable the page param switch and record again.
     * @tc.expected: Branch: IsPageParamRecordEnable() == true.
     */
    std::vector<bool> switches(static_cast<int32_t>(Recorder::EventCategory::CATEGORY_END), false);
    switches[static_cast<int32_t>(Recorder::EventCategory::CATEGORY_PAGE)] = true;
    switches[static_cast<int32_t>(Recorder::EventCategory::CATEGORY_PAGE_PARAM)] = true;
    Recorder::EventRecorder::Get().UpdateEventSwitch(switches);
    entryPattern->RecordPageEvent(true);
    // Branch: entryPageInfo->GetShowTime() == 0 keeps duration 0.
    entryPageInfo->SetShowTime(0);
    entryPattern->RecordPageEvent(false);

    /**
     * @tc.steps: step4. Disable the page recorder switch.
     * @tc.expected: Branch: IsPageRecordEnable() == false => early return.
     */
    std::vector<bool> offSwitches(static_cast<int32_t>(Recorder::EventCategory::CATEGORY_END), false);
    Recorder::EventRecorder::Get().UpdateEventSwitch(offSwitches);
    entryPageInfo->SetShowTime(0);
    entryPattern->RecordPageEvent(true);
    EXPECT_EQ(entryPageInfo->GetShowTime(), 0);
    entryPattern->RecordPageEvent(false);

    /**
     * @tc.steps: step5. Restore the default recorder switches.
     */
    std::vector<bool> defaultSwitches(static_cast<int32_t>(Recorder::EventCategory::CATEGORY_END), false);
    defaultSwitches[static_cast<int32_t>(Recorder::EventCategory::CATEGORY_PAGE)] = true;
    Recorder::EventRecorder::Get().UpdateEventSwitch(defaultSwitches);
}

/**
 * @tc.name: PagePatternRestoreInfo001
 * @tc.desc: Branch: SetRestoreInfo json parsing branches and GetComponentInfo.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternRestoreInfo001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a PagePattern.
     */
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Set a non-array restore info.
     * @tc.expected: Branch: values->IsArray() == false => nothing restored.
     */
    pattern->SetRestoreInfo("{\"componentId\":\"a\"}");
    std::string info;
    EXPECT_FALSE(pattern->GetComponentInfo("a", info));

    /**
     * @tc.steps: step3. Set an array with invalid/valid items.
     * @tc.expected: Branch: item !IsObject / !Contains(componentId) / !Contains(info)
     *                   are skipped, valid item is restored.
     */
    pattern->SetRestoreInfo("[\"str\", 5, {\"info\":\"i\"}, {\"componentId\":\"id3\"},"
        " {\"componentId\":\"id4\",\"info\":\"info4\"}]");
    EXPECT_FALSE(pattern->GetComponentInfo("id3", info));
    EXPECT_TRUE(pattern->GetComponentInfo("id4", info));
    EXPECT_EQ(info, "info4");
    // Branch: restored info is erased after the first read.
    EXPECT_FALSE(pattern->GetComponentInfo("id4", info));

    /**
     * @tc.steps: step4. Set a fully valid restore info.
     * @tc.expected: Branch: valid item inserted and read back.
     */
    pattern->SetRestoreInfo("[{\"componentId\":\"id5\",\"info\":\"info5\"}]");
    EXPECT_TRUE(pattern->GetComponentInfo("id5", info));
    EXPECT_EQ(info, "info5");
}

/**
 * @tc.name: PagePatternOnWindowSizeChanged001
 * @tc.desc: Branch: OnWindowSizeChanged reason / in-transition / custom-transition checks.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternOnWindowSizeChanged001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a page node attached to main tree.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(pageNode, nullptr);
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));

    /**
     * @tc.steps: step2. Call OnWindowSizeChanged with a non-rotation reason.
     * @tc.expected: Branch: type != WindowSizeChangeReason::ROTATION => early return.
     */
    pattern->SetPageInTransition(true);
    pattern->OnWindowSizeChanged(100, 200, WindowSizeChangeReason::RESIZE);
    EXPECT_TRUE(pattern->GetPageInTransition());

    /**
     * @tc.steps: step3. Call with rotation reason while page is not in transition.
     * @tc.expected: Branch: !isPageInTransition_ => early return.
     */
    pattern->SetPageInTransition(false);
    pattern->OnWindowSizeChanged(100, 200, WindowSizeChangeReason::ROTATION);
    EXPECT_FALSE(pattern->GetPageInTransition());

    /**
     * @tc.steps: step4. Call during a custom transition.
     * @tc.expected: Branch: isCustomTransition_ => early return.
     */
    pattern->SetPageInTransition(true);
    pattern->isCustomTransition_ = true;
    pattern->OnWindowSizeChanged(100, 200, WindowSizeChangeReason::ROTATION);
    EXPECT_TRUE(pattern->GetPageInTransition());

    /**
     * @tc.steps: step5. Call during a default transition.
     * @tc.expected: Branch: rotation aborts the stage animation and fires the
     *                   page transition finish callback.
     */
    pattern->isCustomTransition_ = false;
    pattern->pageTransitionFinish_ = std::make_shared<std::function<void()>>(nullptr);
    pattern->OnWindowSizeChanged(100, 200, WindowSizeChangeReason::ROTATION);
    EXPECT_TRUE(pattern->GetPageInTransition());
    EXPECT_EQ(pattern->pageTransitionFinish_, nullptr);
}

/**
 * @tc.name: PagePatternVisibleChange001
 * @tc.desc: Branch: OnVisibleChange / NotifyRouterPageSizeChange / BeforeSyncGeometryProperties.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternVisibleChange001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a page node with a known frame size.
     */
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(pageNode, nullptr);
    pageNode->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 200.0f));

    /**
     * @tc.steps: step2. Call OnVisibleChange(false).
     * @tc.expected: Branch: !isVisible => early return.
     */
    pattern->OnVisibleChange(false);
    EXPECT_FALSE(pattern->needNotifySizeChangeWhenVisible_);

    /**
     * @tc.steps: step3. Call OnVisibleChange(true) with pending size notification.
     * @tc.expected: Branch: needNotifySizeChangeWhenVisible_ == true =>
     *                   NotifyRouterPageSizeChange and flag reset.
     */
    pattern->needNotifySizeChangeWhenVisible_ = true;
    pattern->OnVisibleChange(true);
    EXPECT_FALSE(pattern->needNotifySizeChangeWhenVisible_);

    /**
     * @tc.steps: step4. Call NotifyRouterPageSizeChange directly.
     */
    pattern->NotifyRouterPageSizeChange();

    /**
     * @tc.steps: step5. Call BeforeSyncGeometryProperties with skipping config.
     * @tc.expected: Branch: config.skipLayout / config.skipMeasure => early return.
     */
    DirtySwapConfig config;
    config.skipLayout = true;
    config.skipMeasure = false;
    pattern->BeforeSyncGeometryProperties(config);

    /**
     * @tc.steps: step6. Call without the dynamic page size callback.
     * @tc.expected: Branch: dynamicPageSizeCallback_ == nullptr => early return.
     */
    config.skipLayout = false;
    pattern->BeforeSyncGeometryProperties(config);

    /**
     * @tc.steps: step7. Install the callback and call again.
     * @tc.expected: Branch: dynamicPageSizeCallback_ invoked with the frame size.
     */
    SizeF reportedSize;
    pattern->SetDynamicPageSizeCallback([&reportedSize](const SizeF& size) { reportedSize = size; });
    pattern->BeforeSyncGeometryProperties(config);
    EXPECT_EQ(reportedSize, SizeF(100.0f, 200.0f));
}

/**
 * @tc.name: PagePatternAttachDetach001
 * @tc.desc: Branch: OnAttachToMainTree / SetPageIndexForStatic / OnAttachToFrameNode /
 *           OnDetachFromFrameNode / OnDetachFromMainTree / ContentChangeByDetaching.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternAttachDetach001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a stage node and a page node.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(1, "url", "path");
    auto pattern = AceType::MakeRefPtr<PagePattern>(pageInfo);
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(stageNode, nullptr);
    ASSERT_NE(pageNode, nullptr);
    pageNode->MountToParent(stageNode);

    int32_t disposeCount = 0;
    pattern->SetOnNodeDisposeCallback([&disposeCount]() { disposeCount++; });

    /**
     * @tc.steps: step2. Attach the page node to the main tree.
     * @tc.expected: Branch: OnAttachToMainTree with null delegate => SetPageIndexForStatic,
     *                   state becomes ABOUT_TO_APPEAR.
     */
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));
    EXPECT_EQ(pattern->GetPageState(), RouterPageState::ABOUT_TO_APPEAR);
    EXPECT_EQ(pageInfo->GetPageIndex(), -1);

    /**
     * @tc.steps: step3. Call OnAttachToFrameNode directly.
     * @tc.expected: Branch: measure type updated to MATCH_PARENT.
     */
    pattern->OnAttachToFrameNode();
    EXPECT_EQ(pageNode->GetLayoutProperty()->GetMeasureType(), MeasureType::MATCH_PARENT);

    /**
     * @tc.steps: step4. Call OnDetachFromFrameNode directly.
     */
    pattern->OnDetachFromFrameNode(AceType::RawPtr(pageNode));

    /**
     * @tc.steps: step5. Remove the page node from the stage node.
     * @tc.expected: Branch: OnDetachFromMainTree fires the dispose callback and sets
     *                   ABOUT_TO_DISAPPEAR; ContentChangeByDetaching runs.
     */
    stageNode->RemoveChild(pageNode);
    EXPECT_EQ(pattern->GetPageState(), RouterPageState::ABOUT_TO_DISAPPEAR);
    EXPECT_EQ(disposeCount, 1);

    /**
     * @tc.steps: step6. Call ContentChangeByDetaching directly.
     */
    pattern->ContentChangeByDetaching(AceType::RawPtr(pipeline));
}

/**
 * @tc.name: PagePatternSetPageIndexForStatic001
 * @tc.desc: Branch: SetPageIndexForStatic with null / ARK_TS / non-ARK_TS frontend.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternSetPageIndexForStatic001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a PagePattern.
     */
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(1, "url", "path");
    auto pattern = AceType::MakeRefPtr<PagePattern>(pageInfo);
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Call SetPageIndexForStatic without a frontend.
     * @tc.expected: Branch: container->GetFrontend() == nullptr => early return.
     */
    pattern->SetPageIndexForStatic();
    EXPECT_EQ(pageInfo->GetPageIndex(), -1);

    /**
     * @tc.steps: step3. Set an ARK_TS mock frontend.
     * @tc.expected: Branch: delegate->GetType() == FrontendType::ARK_TS => page index set.
     */
    auto frontend = AceType::MakeRefPtr<TestArkTsFrontend>();
    ASSERT_NE(frontend, nullptr);
    frontend->type_ = FrontendType::ARK_TS;
    RefPtr<Frontend> baseFrontend = frontend;
    ON_CALL(*MockContainer::Current(), GetFrontend()).WillByDefault(Return(baseFrontend));
    pattern->SetPageIndexForStatic();
    EXPECT_EQ(pageInfo->GetPageIndex(), TEST_STATIC_PAGE_INDEX);

    /**
     * @tc.steps: step4. Change the frontend type to JS.
     * @tc.expected: Branch: delegate->GetType() != FrontendType::ARK_TS => early return.
     */
    frontend->type_ = FrontendType::JS;
    pageInfo->SetPageIndex(-1);
    pattern->SetPageIndexForStatic();
    EXPECT_EQ(pageInfo->GetPageIndex(), -1);

    /**
     * @tc.steps: step5. Restore the mock frontend default.
     */
    ON_CALL(*MockContainer::Current(), GetFrontend()).WillByDefault(Return(nullptr));
}

/**
 * @tc.name: PagePatternRemoveJsChildImmediately001
 * @tc.desc: Branch: RemoveJsChildImmediately guard branches and the delayed destroy path.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternRemoveJsChildImmediately001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a stage, a page holding the pattern and a js page.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    auto jsPage = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(2, "url2", "path2")));
    ASSERT_NE(pageNode, nullptr);
    ASSERT_NE(jsPage, nullptr);
    pageNode->MountToParent(stageNode);
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));
    jsPage->MountToParent(stageNode);
    jsPage->AttachToMainTree(false, AceType::RawPtr(pipeline));

    const int32_t apiVersionBak = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));

    /**
     * @tc.steps: step2. Call with the custom node delete switch off.
     * @tc.expected: Branch: !context->IsCustomNodeDeleteInTransition() => early return.
     */
    pattern->RemoveJsChildImmediately(jsPage, PageTransitionType::EXIT_POP);
    EXPECT_FALSE(jsPage->IsInDestroying());

    /**
     * @tc.steps: step3. Enable the switch and call with a non EXIT_POP type.
     * @tc.expected: Branch: transactionType != EXIT_POP => early return.
     */
    pipeline->SetIsCustomNodeDeleteInTransition(true);
    pattern->RemoveJsChildImmediately(jsPage, PageTransitionType::EXIT_PUSH);
    EXPECT_FALSE(jsPage->IsInDestroying());

    /**
     * @tc.steps: step4. Register an effect with user callback.
     * @tc.expected: Branch: effect && effect->GetUserCallback() => early return.
     */
    PageTransitionOption option;
    auto effect = AceType::MakeRefPtr<PageTransitionEffect>(PageTransitionType::EXIT, option);
    effect->SetUserCallback([](RouteType routeType, const float& value) {});
    pattern->AddPageTransition(effect);
    pattern->RemoveJsChildImmediately(jsPage, PageTransitionType::EXIT_POP);
    EXPECT_FALSE(jsPage->IsInDestroying());
    pattern->ClearPageTransitionEffect();

    /**
     * @tc.steps: step5. Add a web child node to the js page.
     * @tc.expected: Branch: page->HasSkipNode() == true => early return.
     */
    auto webNode = FrameNode::CreateFrameNode(
        V2::WEB_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    jsPage->AddChild(webNode);
    pattern->RemoveJsChildImmediately(jsPage, PageTransitionType::EXIT_POP);
    EXPECT_FALSE(jsPage->IsInDestroying());
    stageNode->RemoveChild(jsPage);

    /**
     * @tc.steps: step6. Call with a fresh page and a real task executor.
     * @tc.expected: Branch: the delayed task is posted; the mock task executor runs it
     *                   synchronously so the js child is set destroying.
     */
    auto freshPage = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(3, "url3", "path3")));
    freshPage->MountToParent(stageNode);
    freshPage->AttachToMainTree(false, AceType::RawPtr(pipeline));
    auto taskExecutorBak = MockContainer::Current()->GetTaskExecutor();
    MockContainer::Current()->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
    pattern->RemoveJsChildImmediately(freshPage, PageTransitionType::EXIT_POP);
    MockContainer::Current()->SetTaskExecutor(taskExecutorBak);
    EXPECT_TRUE(freshPage->IsInDestroying());

    /**
     * @tc.steps: step7. Restore global state.
     */
    pipeline->SetIsCustomNodeDeleteInTransition(false);
    MockContainer::Current()->SetApiTargetVersion(apiVersionBak);
}

/**
 * @tc.name: PagePatternFinishOutPage001
 * @tc.desc: Branch: FinishOutPage animation id / transition type / remove paths.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternFinishOutPage001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a stage and a page mounted on it.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(stageNode, nullptr);
    ASSERT_NE(pageNode, nullptr);
    pageNode->MountToParent(stageNode);
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));
    pattern->SetAnimationId(10);

    /**
     * @tc.steps: step2. Call with a mismatched animation id.
     * @tc.expected: Branch: animationId_ != animationId => early return.
     */
    pattern->SetPageInTransition(true);
    pattern->FinishOutPage(999, PageTransitionType::EXIT_PUSH);
    EXPECT_TRUE(pattern->GetPageInTransition());
    EXPECT_EQ(stageNode->GetChildren().size(), 1);

    /**
     * @tc.steps: step3. Call with an invalid transition type.
     * @tc.expected: Branch: type is neither EXIT_PUSH nor EXIT_POP => early return.
     */
    pattern->FinishOutPage(10, PageTransitionType::ENTER_PUSH);
    EXPECT_TRUE(pattern->GetPageInTransition());
    EXPECT_EQ(stageNode->GetChildren().size(), 1);

    /**
     * @tc.steps: step4. Call with EXIT_PUSH and isNeedRemove_ == false.
     * @tc.expected: Branch: hide state path, page stays in the stage.
     */
    pattern->FinishOutPage(10, PageTransitionType::EXIT_PUSH);
    EXPECT_FALSE(pattern->GetPageInTransition());
    EXPECT_EQ(stageNode->GetChildren().size(), 1);

    /**
     * @tc.steps: step5. Mark the page destroying and call with EXIT_POP.
     * @tc.expected: Branch: outPage->IsInDestroying() is reset; EXIT_POP removes the
     *                   page from the stage.
     */
    pageNode->SetDestroying();
    EXPECT_TRUE(pageNode->IsInDestroying());
    pattern->SetPageInTransition(true);
    pattern->FinishOutPage(10, PageTransitionType::EXIT_POP);
    EXPECT_EQ(stageNode->GetChildren().size(), 0);
}

/**
 * @tc.name: PagePatternFinishInPage001
 * @tc.desc: Branch: FinishInPage animation id / transition type / full path.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternFinishInPage001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a stage and a page mounted on it.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(stageNode, nullptr);
    ASSERT_NE(pageNode, nullptr);
    pageNode->MountToParent(stageNode);
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));
    pattern->SetAnimationId(20);

    /**
     * @tc.steps: step2. Call with a mismatched animation id.
     * @tc.expected: Branch: animationId_ != animationId => early return.
     */
    pattern->SetPageInTransition(true);
    pattern->FinishInPage(999, PageTransitionType::ENTER_PUSH);
    EXPECT_TRUE(pattern->GetPageInTransition());
    EXPECT_EQ(stageNode->GetChildren().size(), 1);

    /**
     * @tc.steps: step3. Call with an invalid transition type.
     * @tc.expected: Branch: type is neither ENTER_PUSH nor ENTER_POP => early return.
     */
    pattern->FinishInPage(20, PageTransitionType::EXIT_POP);
    EXPECT_TRUE(pattern->GetPageInTransition());
    EXPECT_EQ(stageNode->GetChildren().size(), 1);

    /**
     * @tc.steps: step4. Call with a valid enter type.
     * @tc.expected: Branch: full path resets the transition state.
     */
    pattern->FinishInPage(20, PageTransitionType::ENTER_PUSH);
    EXPECT_FALSE(pattern->GetPageInTransition());
    EXPECT_EQ(stageNode->GetChildren().size(), 1);
}

/**
 * @tc.name: PagePatternFocus001
 * @tc.desc: Branch: GetNextFocusNode early returns and GetScopeFocusAlgorithm fallbacks.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, PagePatternFocus001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a page node attached to main tree.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(pageNode, nullptr);
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));

    /**
     * @tc.steps: step2. Call GetNextFocusNode with an empty current focus node.
     * @tc.expected: Branch: currentFocusNode.Upgrade() == nullptr => return nullptr.
     */
    WeakPtr<FocusHub> emptyFocus;
    auto next = pattern->GetNextFocusNode(FocusStep::UP, emptyFocus);
    EXPECT_EQ(next.Upgrade(), nullptr);

    /**
     * @tc.steps: step3. Call GetNextFocusNode with the page focus hub.
     * @tc.expected: Branch: root container is not a ContainerModal node => return nullptr.
     */
    auto focusHub = pageNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    WeakPtr<FocusHub> current(focusHub);
    next = pattern->GetNextFocusNode(FocusStep::UP, current);
    EXPECT_EQ(next.Upgrade(), nullptr);
    next = pattern->GetNextFocusNode(FocusStep::TAB, current);
    EXPECT_EQ(next.Upgrade(), nullptr);

    /**
     * @tc.steps: step4. Call GetScopeFocusAlgorithm without a container modal child.
     * @tc.expected: Branch: container tag mismatch => default algorithm returned.
     */
    auto algorithm = pattern->GetScopeFocusAlgorithm();
    EXPECT_TRUE(algorithm.isVertical);
    EXPECT_TRUE(algorithm.isLeftToRight);
    EXPECT_EQ(algorithm.scopeType, ScopeType::OTHERS);
    EXPECT_EQ(algorithm.getNextFocusNode, nullptr);

    /**
     * @tc.steps: step5. Add a container modal node without toolbar as root child.
     * @tc.expected: Branch: pattern found but GetIsHaveToolBar() == false => default
     *                   algorithm returned.
     */
    auto containerModalNode = FrameNode::CreateFrameNode(V2::CONTAINER_MODAL_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ContainerModalPattern>());
    ASSERT_NE(containerModalNode, nullptr);
    pipeline->rootNode_->children_.push_front(containerModalNode);
    auto algorithmWithModal = pattern->GetScopeFocusAlgorithm();
    EXPECT_EQ(algorithmWithModal.getNextFocusNode, nullptr);
    pipeline->rootNode_->children_.pop_front();
}

/**
 * @tc.name: StageManagerAbortAnimation001
 * @tc.desc: Branch: base StageManager::AbortAnimation with registered and null animations.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerAbortAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Get the base StageManager instance of the mock pipeline.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto stageManager = pipeline->GetStageManager();
    ASSERT_NE(stageManager, nullptr);
    stageManager->AbortAnimation();
    EXPECT_TRUE(stageManager->pushAnimations_.empty());
    EXPECT_TRUE(stageManager->popAnimations_.empty());

    /**
     * @tc.steps: step2. Prepare two pages mounted on a stage node.
     */
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto srcPage = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "src", "src")));
    auto destPage = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(2, "dest", "dest")));
    ASSERT_NE(stageNode, nullptr);
    srcPage->MountToParent(stageNode);
    destPage->MountToParent(stageNode);
    srcPage->AttachToMainTree(false, AceType::RawPtr(pipeline));
    destPage->AttachToMainTree(false, AceType::RawPtr(pipeline));

    /**
     * @tc.steps: step3. Start a push transition.
     * @tc.expected: Branch: animations registered on the stage manager.
     */
    stageManager->StartTransition(srcPage, destPage, RouteType::PUSH);
    EXPECT_FALSE(stageManager->pushAnimations_.empty());
    EXPECT_FALSE(stageManager->popAnimations_.empty());

    /**
     * @tc.steps: step4. Call AbortAnimation.
     * @tc.expected: Branch: non-empty lists with valid animations are stopped and cleared.
     */
    stageManager->AbortAnimation();
    EXPECT_TRUE(stageManager->pushAnimations_.empty());
    EXPECT_TRUE(stageManager->popAnimations_.empty());

    /**
     * @tc.steps: step5. Insert null animations and call AbortAnimation again.
     * @tc.expected: Branch: null entries are skipped, lists are cleared.
     */
    stageManager->pushAnimations_.emplace_back(nullptr);
    stageManager->popAnimations_.emplace_back(nullptr);
    stageManager->AbortAnimation();
    EXPECT_TRUE(stageManager->pushAnimations_.empty());
    EXPECT_TRUE(stageManager->popAnimations_.empty());
}

/**
 * @tc.name: StageManagerSyncPageSafeArea001
 * @tc.desc: Branch: SyncPageSafeArea with/without pages and transition state.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerSyncPageSafeArea001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create an empty StageManager.
     */
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(stageNode, nullptr);
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step2. Call SyncPageSafeArea on the empty stage.
     * @tc.expected: Branch: GetLastPageWithTransition() == nullptr => early return.
     */
    stageManager.SyncPageSafeArea(true);
    stageManager.SyncPageSafeArea(false);
    EXPECT_EQ(stageNode->GetChildren().size(), 0);

    /**
     * @tc.steps: step3. Add two pages to the stage.
     */
    auto firstPage = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 1,
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "first", "first")));
    auto secondPage = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 2,
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(2, "second", "second")));
    stageNode->AddChild(firstPage);
    stageNode->AddChild(secondPage);
    stageManager.SetSrcPage(firstPage);

    /**
     * @tc.steps: step4. Call SyncPageSafeArea with both arguments.
     * @tc.expected: Branch: last page marked dirty with LAYOUT/MEASURE, overlay managers
     *                   are null so MarkDirtyOverlay returns early.
     */
    stageManager.SyncPageSafeArea(true);
    stageManager.SyncPageSafeArea(false);
    EXPECT_EQ(stageNode->GetChildren().size(), 2);

    /**
     * @tc.steps: step5. Mark the stage in transition and call again.
     * @tc.expected: Branch: GetPrevPageWithTransition() returns the src page.
     */
    stageManager.SetStageInTrasition(true);
    stageManager.SyncPageSafeArea(true);
    stageManager.SetStageInTrasition(false);
    EXPECT_EQ(stageNode->GetChildren().size(), 2);
}

/**
 * @tc.name: StageManagerCheckPageFocus001
 * @tc.desc: Branch: CheckPageFocus with no page / api version branches.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerCheckPageFocus001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a StageManager without pages.
     */
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(stageNode, nullptr);
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step2. Call CheckPageFocus on the empty stage.
     * @tc.expected: Branch: pageNode == nullptr => return true.
     */
    EXPECT_TRUE(stageManager.CheckPageFocus());

    /**
     * @tc.steps: step3. Add a page and call again.
     * @tc.expected: Branch: api target version < 18 => GetLastPage, focus hub exists but
     *                   is not the current focus => return false.
     */
    auto pageNode = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 1,
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path")));
    stageNode->AddChild(pageNode);
    EXPECT_FALSE(stageManager.CheckPageFocus());

    /**
     * @tc.steps: step4. Raise the api target version.
     * @tc.expected: Branch: GreatOrEqualAPITargetVersion(VERSION_EIGHTEEN) =>
     *                   GetLastPageWithTransition path.
     */
    const int32_t apiVersionBak = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    EXPECT_FALSE(stageManager.CheckPageFocus());
    MockContainer::Current()->SetApiTargetVersion(apiVersionBak);
}

/**
 * @tc.name: StageManagerReportCapiPop001
 * @tc.desc: Branch: ReportCapiPopWithoutTransition early returns via PopPage.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerReportCapiPop001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a stage with two pages.
     */
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(stageNode, nullptr);
    StageManager stageManager(stageNode);
    auto firstPage = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 1,
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "first", "first")));
    auto secondPage = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 2,
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(2, "second", "second")));
    stageManager.PushPage(firstPage);
    stageManager.PushPage(secondPage);

    /**
     * @tc.steps: step2. Pop without a src page set.
     * @tc.expected: Branch: outPage == nullptr => ReportCapiPopWithoutTransition returns.
     */
    EXPECT_TRUE(stageManager.PopPage(firstPage, true, false));
    EXPECT_EQ(stageNode->GetChildren().size(), 2);

    /**
     * @tc.steps: step3. Pop with src page equal to the in page.
     * @tc.expected: Branch: outPage == inPage => ReportCapiPopWithoutTransition returns.
     */
    stageManager.SetSrcPage(firstPage);
    EXPECT_TRUE(stageManager.PopPage(firstPage, true, false));
    EXPECT_EQ(stageNode->GetChildren().size(), 1);

    /**
     * @tc.steps: step4. Pop without showing the next page.
     * @tc.expected: Branch: inPage == nullptr => ReportCapiPopWithoutTransition returns.
     */
    stageManager.SetSrcPage(secondPage);
    EXPECT_TRUE(stageManager.PopPage(nullptr, false, false));
    EXPECT_EQ(stageNode->GetChildren().size(), 0);

    /**
     * @tc.steps: step5. Push a fresh page and pop it with an unattached in page.
     * @tc.expected: Branch: context == nullptr or no capi subscription =>
     *                   ReportCapiPopWithoutTransition returns without reporting.
     */
    auto fourthPage = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 4,
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(4, "fourth", "fourth")));
    stageManager.PushPage(fourthPage);
    stageManager.SetSrcPage(fourthPage);
    auto detachedPage = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 3,
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(3, "third", "third")));
    EXPECT_TRUE(stageManager.PopPage(detachedPage, true, false));
    EXPECT_EQ(stageNode->GetChildren().size(), 0);
}

/**
 * @tc.name: StageManagerPageChangeCloseKeyboard001
 * @tc.desc: Branch: PageChangeCloseKeyboard container id and scene board window branches.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerPageChangeCloseKeyboard001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a StageManager.
     */
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(stageNode, nullptr);
    StageManager stageManager(stageNode);
    const int32_t currentIdBak = Container::CurrentId();

    /**
     * @tc.steps: step2. Call with the default container id.
     * @tc.expected: Branch: Container::CurrentId() != CONTAINER_ID_DIVIDE_SIZE.
     */
    stageManager.PageChangeCloseKeyboard();

    /**
     * @tc.steps: step3. Set the divide size as current container id.
     * @tc.expected: Branch: CurrentId == CONTAINER_ID_DIVIDE_SIZE and
     *                   IsSceneBoardWindow() == false => keyboard closed.
     */
    Container::UpdateCurrent(CONTAINER_ID_DIVIDE_SIZE);
    stageManager.PageChangeCloseKeyboard();
    EXPECT_FALSE(MockContainer::Current()->IsSceneBoardWindow());

    /**
     * @tc.steps: step4. Mark the container as scene board window.
     * @tc.expected: Branch: IsSceneBoardWindow() == true => keyboard not closed.
     */
    MockContainer::Current()->SetIsSceneBoardWindow(true);
    stageManager.PageChangeCloseKeyboard();
    EXPECT_TRUE(MockContainer::Current()->IsSceneBoardWindow());

    /**
     * @tc.steps: step5. Restore global state.
     */
    MockContainer::Current()->SetIsSceneBoardWindow(false);
    Container::UpdateCurrent(currentIdBak);
}

/**
 * @tc.name: StageManagerGetPagePath001
 * @tc.desc: Branch: GetPagePath with null page / page without pattern / valid page.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerGetPagePath001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a StageManager.
     */
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(stageNode, nullptr);
    StageManager stageManager(stageNode);

    /**
     * @tc.steps: step2. Call with a null page node.
     * @tc.expected: Branch: pageNode == nullptr => empty path.
     */
    EXPECT_EQ(stageManager.GetPagePath(nullptr), "");

    /**
     * @tc.steps: step3. Call with a node that has no PagePattern.
     * @tc.expected: Branch: pattern == nullptr => empty path.
     */
    auto plainNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    EXPECT_EQ(stageManager.GetPagePath(plainNode), "");

    /**
     * @tc.steps: step4. Call with a page node.
     * @tc.expected: Branch: page info path is returned.
     */
    auto pageNode = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 2,
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "myUrl", "myPath")));
    EXPECT_EQ(stageManager.GetPagePath(pageNode), "myPath");
}

/**
 * @tc.name: StageManagerFirePageShow001
 * @tc.desc: Branch: FirePageShow needFocus true/false and unrendered page.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerFirePageShow001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a page mounted on a stage.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(pageNode, nullptr);
    pageNode->MountToParent(stageNode);
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));

    /**
     * @tc.steps: step2. Fire show before the page is rendered.
     * @tc.expected: Branch: !isRenderDone_ => OnShow returns early.
     */
    StageManager::FirePageShow(pageNode, PageTransitionType::NONE, true);
    EXPECT_FALSE(pattern->IsOnShow());

    /**
     * @tc.steps: step3. Mark render done and fire show with focus.
     * @tc.expected: Branch: needFocus == true => FocusViewShow + OnShow executed.
     */
    pattern->MarkRenderDone();
    StageManager::FirePageShow(pageNode, PageTransitionType::NONE, true);
    EXPECT_TRUE(pattern->IsOnShow());

    /**
     * @tc.steps: step4. Reset the show state and fire show without focus.
     * @tc.expected: Branch: needFocus == false => OnShow still executed.
     */
    pattern->isOnShow_ = false;
    StageManager::FirePageShow(pageNode, PageTransitionType::NONE, false);
    EXPECT_TRUE(pattern->IsOnShow());
}

/**
 * @tc.name: StageManagerUpdateColorModeForPage001
 * @tc.desc: Branch: UpdateColorModeForPage config change switch / null page / color states.
 * @tc.type: FUNC
 */
HWTEST_F(StageTestNg, StageManagerUpdateColorModeForPage001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a page attached to main tree.
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto stageNode = FrameNode::CreateFrameNode(
        V2::STAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(stageNode, nullptr);
    StageManager stageManager(stageNode);
    auto pattern = AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(1, "url", "path"));
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    ASSERT_NE(pageNode, nullptr);
    pageNode->AttachToMainTree(false, AceType::RawPtr(pipeline));
    pageNode->SetActive(true);

    /**
     * @tc.steps: step2. Call with the config change perform disabled.
     * @tc.expected: Branch: SystemProperties::ConfigChangePerform() == false => no change.
     */
    stageManager.UpdateColorModeForPage(pageNode);
    EXPECT_FALSE(pageNode->CheckIsDarkMode());

    /**
     * @tc.steps: step3. Enable config change perform. NOTE: the mock switch is one-way,
     *                   so this test is intentionally the last one of the suite.
     */
    SystemProperties::SetConfigChangePerform();

    /**
     * @tc.steps: step4. Call with a null page.
     * @tc.expected: Branch: page == nullptr => early return.
     */
    stageManager.UpdateColorModeForPage(nullptr);

    /**
     * @tc.steps: step5. Call with matching color modes.
     * @tc.expected: Branch: page->CheckIsDarkMode() == colorMode => early return.
     */
    stageManager.UpdateColorModeForPage(pageNode);
    EXPECT_FALSE(pageNode->CheckIsDarkMode());

    /**
     * @tc.steps: step6. Set the page to dark mode and call again.
     * @tc.expected: Branch: color mismatch => NotifyColorModeChange resets the page to
     *                   the pipeline color mode and marks it rerenderable.
     */
    pageNode->SetDarkMode(true);
    stageManager.UpdateColorModeForPage(pageNode);
    EXPECT_FALSE(pageNode->CheckIsDarkMode());
    EXPECT_TRUE(pageNode->GetRerenderable());
}
} // namespace OHOS::Ace::NG
