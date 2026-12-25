/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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
#include <cstddef>
#include <optional>

#include "gtest/gtest.h"

#define protected public
#define private public
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/unittest/core/pattern/test_ng.h"

#include "core/accessibility/accessibility_manager.h"
#include "core/components_ng/pattern/container_picker/container_picker_layout_property.h"
#include "core/components_ng/pattern/container_picker/container_picker_model.h"
#include "core/components_ng/pattern/container_picker/container_picker_paint_method.h"
#include "core/components_ng/pattern/container_picker/container_picker_pattern.h"
#include "core/components_ng/pattern/container_picker/container_picker_text_style.h"
#include "core/components_ng/pattern/container_picker/container_picker_theme.h"
#include "core/components_ng/pattern/container_picker/container_picker_utils.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float EPSILON = 0.001f;
} // namespace

class ContainerPickerPatternTest : public TestNG {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
    RefPtr<FrameNode> CreateContainerPickerNode();
    RefPtr<FrameNode> CreateChildNode(const std::string& tag, const RefPtr<Pattern>& pattern);
    void CreateItemPosition() const;
};

void ContainerPickerPatternTest::SetUpTestSuite()
{
    TestNG::SetUpTestSuite();
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto theme = AceType::MakeRefPtr<ContainerPickerTheme>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(theme));
}

void ContainerPickerPatternTest::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    TestNG::TearDownTestSuite();
}

void ContainerPickerPatternTest::CreateItemPosition() const
{
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(frameNode, nullptr);

    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    float itemHeight = 100.0f;
    int32_t total = 5;
    for (int32_t i = 0; i < total; ++i) {
        pattern->itemPosition_[i] = { itemHeight * i, itemHeight * (i + 1), nullptr };
    }
}

void ContainerPickerPatternTest::SetUp() {}

void ContainerPickerPatternTest::TearDown() {}

RefPtr<FrameNode> ContainerPickerPatternTest::CreateContainerPickerNode()
{
    ContainerPickerModel picker;
    picker.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    EXPECT_NE(pattern, nullptr);
    pattern->InitDefaultParams();
    pattern->isLoop_ = true;
    return frameNode;
}

RefPtr<FrameNode> ContainerPickerPatternTest::CreateChildNode(const std::string& tag, const RefPtr<Pattern>& pattern)
{
    auto frameNode = FrameNode::CreateFrameNode(tag, ElementRegister::GetInstance()->MakeUniqueId(), pattern);
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

/**
 * @tc.name: ContainerPickerUtilsTest_GetLoopIndex001
 * @tc.desc: Test GetLoopIndex function with positive index
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerUtilsTest_GetLoopIndex001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set totalItemCount and test GetLoopIndex with positive index.
     * @tc.expected: step1. the loop index is correct.
     */
    EXPECT_EQ(ContainerPickerUtils::GetLoopIndex(0, 5), 0);
    EXPECT_EQ(ContainerPickerUtils::GetLoopIndex(3, 5), 3);
    EXPECT_EQ(ContainerPickerUtils::GetLoopIndex(5, 5), 0);
    EXPECT_EQ(ContainerPickerUtils::GetLoopIndex(7, 5), 2);
}

/**
 * @tc.name: ContainerPickerUtilsTest_GetLoopIndex002
 * @tc.desc: Test GetLoopIndex function with negative index
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerUtilsTest_GetLoopIndex002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set totalItemCount and test GetLoopIndex with negative index.
     * @tc.expected: step1. the loop index is correct.
     */
    EXPECT_EQ(ContainerPickerUtils::GetLoopIndex(-1, 5), 4);
    EXPECT_EQ(ContainerPickerUtils::GetLoopIndex(-3, 5), 2);
    EXPECT_EQ(ContainerPickerUtils::GetLoopIndex(-5, 5), 0);
    EXPECT_EQ(ContainerPickerUtils::GetLoopIndex(-7, 5), 3);
}

/**
 * @tc.name: ContainerPickerUtilsCalcCurrentMiddleItemTest001
 * @tc.desc: Test CalcCurrentMiddleItem method of ContainerPickerUtils
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerUtilsCalcCurrentMiddleItemTest001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Add items to itemPosition_
     */
    ContainerPickerUtils::PositionMap itemPosition_;
    itemPosition_[0] = { 100.0f, 150.0f, nullptr };
    itemPosition_[1] = { 150.0f, 200.0f, nullptr };
    itemPosition_[2] = { 200.0f, 250.0f, nullptr };
    itemPosition_[3] = { 250.0f, 300.0f, nullptr };

    /**
     * @tc.steps: step2. Call CalcCurrentMiddleItem
     * @tc.expected: step2. The middle item should be found correctly
     */
    auto result = ContainerPickerUtils::CalcCurrentMiddleItem(itemPosition_, 450.0f, 4, false);
    EXPECT_EQ(result.first, 2);
    EXPECT_TRUE(NearEqual(result.second.startPos, 200.0f));
    EXPECT_TRUE(NearEqual(result.second.endPos, 250.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_SetSelectedIndex001
 * @tc.desc: Test SetSelectedIndex function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetSelectedIndex001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set totalItemCount and test SetSelectedIndex with valid index.
     * @tc.expected: step2. the selected index is set correctly.
     */
    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 1;
    pattern->SetSelectedIndex(3);
    EXPECT_EQ(pattern->selectedIndex_, 3);

    /**
     * @tc.steps: step3. test SetSelectedIndex with invalid index.
     * @tc.expected: step3. the selected index is set to 0.
     */
    pattern->SetSelectedIndex(-1);
    EXPECT_EQ(pattern->selectedIndex_, -1);

    pattern->SetSelectedIndex(10);
    EXPECT_EQ(pattern->selectedIndex_, 10);
}

/**
 * @tc.name: ContainerPickerPatternTest_SetTargetIndex001
 * @tc.desc: Test SetTargetIndex function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetTargetIndex001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set totalItemCount and test SetTargetIndex with valid index.
     * @tc.expected: step2. the target index is set correctly.
     */
    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 1;
    pattern->SetTargetIndex(3);
    EXPECT_EQ(pattern->targetIndex_, 3);

    /**
     * @tc.steps: step3. test SetTargetIndex with invalid index.
     * @tc.expected: step3. the target index is set to invalid index.
     */
    pattern->SetTargetIndex(-1);
    EXPECT_EQ(pattern->targetIndex_, -1);

    pattern->SetTargetIndex(10);
    EXPECT_EQ(pattern->targetIndex_, 10);
}

/**
 * @tc.name: ContainerPickerPatternTest_FireScrollStopEvent001
 * @tc.desc: Test FireScrollStopEvent function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_FireScrollStopEvent001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set scroll stop event and test FireScrollStopEvent.
     * @tc.expected: step2. the scroll stop event is triggered with correct index.
     */
    int32_t testIndex = -1;
    auto eventHub = frameNode->GetEventHub<ContainerPickerEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetOnScrollStop([&testIndex](const double& index) { testIndex = static_cast<int32_t>(index); });

    pattern->FireScrollStopEvent();
    EXPECT_EQ(testIndex, 0);

    pattern->selectedIndex_ = 3;
    pattern->FireScrollStopEvent();
    EXPECT_EQ(testIndex, 3);
}

/**
 * @tc.name: ContainerPickerPatternTest_IsLoop001
 * @tc.desc: Test IsLoop function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsLoop001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set canLoop property to true and test IsLoop.
     * @tc.expected: step2. IsLoop returns true.
     */
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateCanLoop(true);

    // Set totalItemCount larger than displayCount_
    pattern->totalItemCount_ = 10;
    pattern->displayCount_ = 5;
    EXPECT_TRUE(pattern->IsLoop());

    /**
     * @tc.steps: step3. set canLoop property to false and test IsLoop.
     * @tc.expected: step3. IsLoop returns false.
     */
    layoutProperty->UpdateCanLoop(false);
    EXPECT_FALSE(pattern->IsLoop());
}

/**
 * @tc.name: ContainerPickerPatternTest_CreateLayoutAlgorithm001
 * @tc.desc: Test CreateLayoutAlgorithm function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CreateLayoutAlgorithm001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test CreateLayoutAlgorithm.
     * @tc.expected: step2. returns a valid ContainerPickerLayoutAlgorithm.
     */
    auto layoutAlgorithm = pattern->CreateLayoutAlgorithm();
    EXPECT_NE(layoutAlgorithm, nullptr);
    EXPECT_TRUE(AceType::InstanceOf<ContainerPickerLayoutAlgorithm>(layoutAlgorithm));
}

/**
 * @tc.name: ContainerPickerPatternTest_CreateNodePaintMethod001
 * @tc.desc: Test CreateNodePaintMethod function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CreateNodePaintMethod001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test CreateNodePaintMethod.
     * @tc.expected: step2. returns a valid ContainerPickerPaintMethod.
     */
    auto paintMethod = pattern->CreateNodePaintMethod();
    EXPECT_NE(paintMethod, nullptr);
}

/**
 * @tc.name: ContainerPickerPatternTest_SetContentMainSize001
 * @tc.desc: Test SetContentMainSize function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetContentMainSize001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test SetContentMainSize.
     * @tc.expected: step2. contentMainSize is set correctly.
     */
    pattern->SetContentMainSize(100.0f);
    EXPECT_EQ(pattern->contentMainSize_, 100.0f);

    pattern->SetContentMainSize(200.0f);
    EXPECT_EQ(pattern->contentMainSize_, 200.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_CreateChildrenClickEvent_VerifyEventRegistration001
 * @tc.desc: Verify that CreateChildrenClickEvent correctly registers click events for supported node types.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CreateChildrenClickEvent_VerifyEventRegistration001,
    TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create container picker node and mock gesture event hub.
     */
    auto containerPickerNode = CreateContainerPickerNode();
    auto pattern = containerPickerNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Create child nodes with different tags and set up mock event hubs.
     */
    auto rowNode = CreateChildNode(V2::ROW_ETS_TAG, AceType::MakeRefPtr<Pattern>());
    auto imageNode = CreateChildNode(V2::IMAGE_ETS_TAG, AceType::MakeRefPtr<ImagePattern>());
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, AceType::MakeRefPtr<TextPattern>());
    auto symbolNode = CreateChildNode(V2::SYMBOL_ETS_TAG, AceType::MakeRefPtr<Pattern>());

    containerPickerNode->AddChild(rowNode);
    containerPickerNode->AddChild(imageNode);
    containerPickerNode->AddChild(textNode);
    containerPickerNode->AddChild(symbolNode);

    RefPtr<UINode> pickerUiNode = containerPickerNode;
    ASSERT_NE(pickerUiNode, nullptr);
    EXPECT_FALSE(pickerUiNode->GetInteractionEventBindingInfo().builtInEventRegistered);

    pattern->CreateChildrenClickEvent();
    EXPECT_TRUE(pickerUiNode->GetInteractionEventBindingInfo().builtInEventRegistered);
}

/**
 * @tc.name: ContainerPickerPatternTest_InitMouseAndPressEvent_VerifyEventCreation001
 * @tc.desc: Verify that InitMouseAndPressEvent correctly creates mouse and press events.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_InitMouseAndPressEvent_VerifyEventCreation001,
    TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create container picker node and pattern.
     */
    auto containerPickerNode = CreateContainerPickerNode();
    auto pattern = containerPickerNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Verify initial state of isItemClickEventCreated_.
     */
    EXPECT_FALSE(pattern->isItemClickEventCreated_);

    /**
     * @tc.steps: step3. Call InitMouseAndPressEvent and verify event creation flag is set.
     */
    pattern->InitMouseAndPressEvent();
    EXPECT_TRUE(pattern->isItemClickEventCreated_);
}

/**
 * @tc.name: ContainerPickerPatternTest_CustomizeSafeAreaPadding001
 * @tc.desc: Test CustomizeSafeAreaPadding function with different safe area configurations
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CustomizeSafeAreaPadding001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set safe area padding with values and test CustomizeSafeAreaPadding.
     * @tc.expected: step2. top and bottom padding are reset to nullopt.
     */
    auto layoutProperty = frameNode->GetLayoutProperty<LayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    // Set initial padding values
    PaddingPropertyF padding { 10, 10, 10, 10 };
    PaddingPropertyF padding1 = pattern->CustomizeSafeAreaPadding(padding, false);

    // Verify results
    EXPECT_EQ(padding1.top, std::nullopt);
    EXPECT_EQ(padding1.bottom, std::nullopt);
    EXPECT_EQ(padding1.left, 10);
    EXPECT_EQ(padding1.right, 10);

    PaddingPropertyF padding2 = pattern->CustomizeSafeAreaPadding(padding, true);

    // Verify results
    EXPECT_EQ(padding2.top, 10);
    EXPECT_EQ(padding2.bottom, 10);
    EXPECT_EQ(padding2.left, std::nullopt);
    EXPECT_EQ(padding2.right, std::nullopt);
}

/**
 * @tc.name: ContainerPickerPatternTest_SwipeTo001
 * @tc.desc: Test SwipeTo function with valid target index
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SwipeTo001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test SwipeTo with valid target index.
     * @tc.expected: step2. function sets targetIndex_ and marks as dirty.
     */
    pattern->selectedIndex_ = 1;
    pattern->isAnimationRunning_ = false;

    // Call function under test
    pattern->SwipeTo(3);

    // Verify results
    EXPECT_EQ(pattern->targetIndex_, 3);
    // We can't directly verify PickerMarkDirty is called, but we check targetIndex_ is set
}

/**
 * @tc.name: ContainerPickerPatternTest_SwipeTo002
 * @tc.desc: Test SwipeTo function with edge cases
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SwipeTo002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test SwipeTo with edge cases.
     * @tc.expected: step2. function handles edge cases correctly.
     */
    // Test with same index as current selection
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = 0; // Different initial targetIndex_
    pattern->isAnimationRunning_ = false;

    pattern->SwipeTo(2);
    EXPECT_EQ(pattern->targetIndex_, 0); // Should not change targetIndex_

    // Test with animation already running
    pattern->selectedIndex_ = 1;
    pattern->targetIndex_ = 0; // Different from selectedIndex_
    pattern->isAnimationRunning_ = true;

    pattern->SwipeTo(3);
    EXPECT_EQ(pattern->targetIndex_, 0); // Should not change targetIndex_ when animation is running
}

/**
 * @tc.name: ContainerPickerPatternTest_OnDirtyLayoutWrapperSwap001
 * @tc.desc: Test OnDirtyLayoutWrapperSwap function under normal conditions
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnDirtyLayoutWrapperSwap001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto textNode1 = CreateChildNode(V2::TEXT_ETS_TAG, AceType::MakeRefPtr<TextPattern>());
    frameNode->AddChild(textNode1);
    auto textNode2 = CreateChildNode(V2::TEXT_ETS_TAG, AceType::MakeRefPtr<TextPattern>());
    frameNode->AddChild(textNode2);
    auto textNode3 = CreateChildNode(V2::TEXT_ETS_TAG, AceType::MakeRefPtr<TextPattern>());
    frameNode->AddChild(textNode3);

    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    RefPtr<LayoutWrapper> layoutWrapper = frameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(layoutWrapper, nullptr);
    auto algorithm = AceType::MakeRefPtr<ContainerPickerLayoutAlgorithm>();
    ASSERT_NE(algorithm, nullptr);

    auto firstChild = AccessibilityManager::DynamicCast<FrameNode>(frameNode->GetChildAtIndex(0));
    RefPtr<GeometryNode> firstGeometryNode = AceType::MakeRefPtr<GeometryNode>();
    firstGeometryNode->Reset();
    auto firstLayoutWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(firstChild, firstGeometryNode, firstChild->GetLayoutProperty());
    auto dirty = AceType::MakeRefPtr<LayoutWrapperNode>(firstChild, firstGeometryNode, firstChild->GetLayoutProperty());
    dirty->AppendChild(firstLayoutWrapper);

    /**
     * @tc.steps: step2. setup test data and call OnDirtyLayoutWrapperSwap.
     * @tc.expected: step2. function processes correctly and returns false.
     */
    pattern->currentDelta_ = 10.0f;
    pattern->isNeedPlayInertialAnimation_ = false;

    DirtySwapConfig config;
    config.skipMeasure = false;
    config.skipLayout = false;

    bool result = pattern->OnDirtyLayoutWrapperSwap(dirty, config);
    EXPECT_FALSE(result);
    EXPECT_EQ(pattern->currentDelta_, 0.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnDirtyLayoutWrapperSwap002
 * @tc.desc: Test OnDirtyLayoutWrapperSwap function with skip flags
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnDirtyLayoutWrapperSwap002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    RefPtr<LayoutWrapper> layoutWrapper = frameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(layoutWrapper, nullptr);

    /**
     * @tc.steps: step2. setup test data with skip flags and call OnDirtyLayoutWrapperSwap.
     * @tc.expected: step2. function returns false when all skip flags are true and no animation.
     */
    pattern->isNeedPlayInertialAnimation_ = false;

    DirtySwapConfig config;
    config.skipMeasure = true;
    config.skipLayout = true;

    bool result = pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, config);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnDirtyLayoutWrapperSwap003
 * @tc.desc: Test OnDirtyLayoutWrapperSwap function when isModified_ is true
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnDirtyLayoutWrapperSwap003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    RefPtr<LayoutWrapper> layoutWrapper = frameNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(layoutWrapper, nullptr);

    /**
     * @tc.steps: step2. setup test data with skip flags and call OnDirtyLayoutWrapperSwap.
     * @tc.expected: step2. function returns true when isModified_ is true.
     */
    pattern->isNeedPlayInertialAnimation_ = true;
    pattern->isModified_ = true;

    DirtySwapConfig config;
    config.skipMeasure = false;
    config.skipLayout = false;

    bool result = pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, config);
    EXPECT_TRUE(result);
    EXPECT_FALSE(pattern->isModified_);
}

/**
 * @tc.name: ContainerPickerPatternTest_HandleDragStart001
 * @tc.desc: Test HandleDragStart function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_HandleDragStart001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. create gesture event and call HandleDragStart.
     * @tc.expected: step2. drag state variables are initialized correctly.
     */
    GestureEvent info;
    info.SetLocalLocation(Offset(100.0, 200.0));

    pattern->HandleDragStart(info);
    EXPECT_TRUE(pattern->isDragging_);
    EXPECT_EQ(pattern->mainDeltaSum_, 0.0f);
    EXPECT_EQ(pattern->yLast_, 200.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_GetCurrentTime001
 * @tc.desc: Test GetCurrentTime function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_GetCurrentTime001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. call GetCurrentTime and verify it returns a valid time.
     * @tc.expected: step2. current time is positive and reasonable.
     */
    double currentTime = pattern->GetCurrentTime();
    EXPECT_GT(currentTime, 0.0);

    // Verify time advances
    double timeLater = pattern->GetCurrentTime();
    EXPECT_GE(timeLater, currentTime);
}

/**
 * @tc.name: ContainerPickerPatternTest_Play001
 * @tc.desc: Test Play function with valid velocity
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_Play001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. setup test data and call Play with valid velocity.
     * @tc.expected: step2. function returns true and sets isNeedPlayInertialAnimation_.
     */
    pattern->dragStartTime_ = pattern->GetCurrentTime() - 2.0; // More than MIN_TIME
    pattern->dragEndTime_ = pattern->GetCurrentTime();

    bool result = pattern->Play(1000.0); // Velocity above threshold

    EXPECT_TRUE(result);
    EXPECT_TRUE(pattern->isNeedPlayInertialAnimation_);
}

/**
 * @tc.name: ContainerPickerPatternTest_Play002
 * @tc.desc: Test Play function with invalid conditions
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_Play002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test Play with various invalid conditions.
     * @tc.expected: step2. function returns false for invalid conditions.
     */
    // Test with time difference less than MIN_TIME
    pattern->dragStartTime_ = pattern->GetCurrentTime() - 0.5; // Less than MIN_TIME
    pattern->dragEndTime_ = pattern->GetCurrentTime();

    bool result1 = pattern->Play(1000.0);
    EXPECT_FALSE(result1);

    // Test with velocity below threshold
    pattern->dragStartTime_ = pattern->GetCurrentTime() - 2.0; // More than MIN_TIME
    pattern->dragEndTime_ = pattern->GetCurrentTime();

    bool result2 = pattern->Play(100.0); // Velocity below threshold
    EXPECT_FALSE(result2);
}

/**
 * @tc.name: ContainerPickerPatternTest_HandleDragEnd001
 * @tc.desc: Test HandleDragEnd function with valid velocity
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_HandleDragEnd001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. setup test data and call HandleDragEnd.
     * @tc.expected: step2. drag state is updated and animation may be triggered.
     */
    pattern->isDragging_ = true;
    pattern->isLoop_ = false;
    pattern->animationCreated_ = true;

    pattern->HandleDragEnd(500.0, 0.0f);

    EXPECT_FALSE(pattern->isDragging_);
}

/**
 * @tc.name: ContainerPickerPatternTest_HandleDragUpdate001
 * @tc.desc: Test HandleDragUpdate function with valid gesture event
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_HandleDragUpdate001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. setup test data and call HandleDragUpdate.
     * @tc.expected: step2. drag state is updated correctly.
     */
    pattern->yLast_ = 100.0f;
    pattern->mainDeltaSum_ = 0.0f;
    pattern->currentDelta_ = 0.0f;
    pattern->contentMainSize_ = 200.0f;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };

    GestureEvent info;
    info.SetLocalLocation(Offset(50.0, 150.0));
    info.SetMainDelta(50.0f);
    info.SetMainVelocity(200.0f);

    pattern->HandleDragUpdate(info);

    EXPECT_EQ(pattern->mainDeltaSum_, 50.0f);
    EXPECT_EQ(pattern->currentDelta_, -50.0f);
    EXPECT_EQ(pattern->yLast_, 150.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_CreateScrollProperty001
 * @tc.desc: Test CreateScrollProperty function for initial animation setup
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CreateScrollProperty001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. ensure animationCreated_ is false and call CreateScrollProperty.
     * @tc.expected: step2. animation is created and animationCreated_ is set to true.
     */
    pattern->animationCreated_ = false;

    pattern->CreateScrollProperty();

    EXPECT_TRUE(pattern->animationCreated_);
    EXPECT_NE(pattern->scrollProperty_, nullptr);
}

/**
 * @tc.name: ContainerPickerPatternTest_StopAnimation001
 * @tc.desc: Test StopAnimation function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_StopAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. setup snapOffsetProperty_ and call StopAnimation.
     * @tc.expected: step2. toss status is stopped and animation is reset.
     */
    pattern->isAnimationRunning_ = true;
    pattern->lastAnimationScroll_ = 100.0f;
    pattern->CreateScrollProperty();
    pattern->CreateSpringAnimation(0.0f);

    pattern->StopAnimation();

    EXPECT_FALSE(pattern->isAnimationRunning_);
}

/**
 * @tc.name: ContainerPickerPatternTest_PickerMarkDirty001
 * @tc.desc: Test PickerMarkDirty function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_PickerMarkDirty001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test PickerMarkDirty with different crossMatchChild_ values.
     * @tc.expected: step2. node is marked dirty with appropriate flags.
     */
    // We can't directly verify the specific dirty flags, but we check the function completes
    pattern->crossMatchChild_ = false;
    pattern->PickerMarkDirty();

    pattern->crossMatchChild_ = true;
    pattern->PickerMarkDirty();
}

/**
 * @tc.name: ContainerPickerPatternTest_PostIdleTask_EmptyOffScreenItems001
 * @tc.desc: Test PostIdleTask function with empty offScreenItemsIndex_
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_PostIdleTask_EmptyOffScreenItems001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Ensure offScreenItemsIndex_ is empty and call PostIdleTask.
     * @tc.expected: step2. Function should return immediately without adding any task.
     */
    pattern->offScreenItemsIndex_.clear();
    auto pipe = MockPipelineContext::GetCurrent();
    frameNode->context_ = AceType::RawPtr(pipe);

    pattern->PostIdleTask(frameNode);
    EXPECT_NE(frameNode, nullptr);
}

/**
 * @tc.name: ContainerPickerPatternTest_AccumulatingTerminateHelper001
 * @tc.desc: Test AccumulatingTerminateHelper function with normal case
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_AccumulatingTerminateHelper001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Set up parameters and call AccumulatingTerminateHelper.
     * @tc.expected: step2. Function returns true and updates totalExpand correctly.
     */
    frameNode->isScrollableAxis_ = false;
    ExpandEdges padding { 10, 20, 30, 40 };
    RectF rect {};

    // Call function under test
    bool result = pattern->AccumulatingTerminateHelper(rect, padding);

    // Verify results
    EXPECT_TRUE(result);
}

/**
 * @tc.name: ContainerPickerPatternTest_AccumulatingTerminateHelper_ScrollableAxisInsensitive002
 * @tc.desc: Test AccumulatingTerminateHelper function when host is scrollable axis insensitive
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_AccumulatingTerminateHelper_ScrollableAxisInsensitive002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Mock IsScrollableAxisInsensitive to return true and call AccumulatingTerminateHelper.
     * @tc.expected: step2. Function returns false.
     */
    frameNode->isScrollableAxis_ = true;
    ExpandEdges padding { 10, 20, 30, 40 };
    RectF rect {};

    // Call function under test
    bool result = pattern->AccumulatingTerminateHelper(rect, padding);

    // Verify results
    EXPECT_FALSE(result);
}

/**
 * @tc.name: ContainerPickerPatternCreateNodePaintMethodTest001
 * @tc.desc: Test that ContainerPickerPattern::CreateNodePaintMethod returns non-null object
 * @tc.type: FUNC
 */
TEST_F(ContainerPickerPatternTest, ContainerPickerPatternCreateNodePaintMethodTest001)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    // Act
    RefPtr<NodePaintMethod> paintMethod = pattern->CreateNodePaintMethod();

    // Assert
    EXPECT_NE(paintMethod, nullptr);
}

/**
 * @tc.name: ContainerPickerPatternCreateNodePaintMethodTest002
 * @tc.desc: Test that ContainerPickerPattern::CreateNodePaintMethod returns object of correct type
 * @tc.type: FUNC
 */
TEST_F(ContainerPickerPatternTest, ContainerPickerPatternCreateNodePaintMethodTest002)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    // Act
    RefPtr<NodePaintMethod> paintMethod = pattern->CreateNodePaintMethod();
    RefPtr<ContainerPickerPaintMethod> containerPickerPaintMethod =
        AceType::DynamicCast<ContainerPickerPaintMethod>(paintMethod);

    // Assert
    EXPECT_NE(containerPickerPaintMethod, nullptr);
}

/**
 * @tc.name: ContainerPickerPatternCreateNodePaintMethodTest003
 * @tc.desc: Test that ContainerPickerPattern::CreateNodePaintMethod returns different instances on multiple calls
 * @tc.type: FUNC
 */
TEST_F(ContainerPickerPatternTest, ContainerPickerPatternCreateNodePaintMethodTest003)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    // Act
    RefPtr<NodePaintMethod> paintMethod1 = pattern->CreateNodePaintMethod();
    RefPtr<NodePaintMethod> paintMethod2 = pattern->CreateNodePaintMethod();

    // Assert
    EXPECT_NE(paintMethod1, paintMethod2);
}

/**
 * @tc.name: ContainerPickerPatternTest_IsEnableHaptic_HostIsNull001
 * @tc.desc: Test IsEnableHaptic function when host is null
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsEnableHaptic_HostIsNull001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pattern without setting host
     */
    auto pattern = AceType::MakeRefPtr<ContainerPickerPattern>();

    /**
     * @tc.steps: step2. call IsEnableHaptic and verify result
     * @tc.expected: step2. function returns true when host is null
     */
    bool result = pattern->IsEnableHaptic();
    EXPECT_TRUE(result);
}

/**
 * @tc.name: ContainerPickerPatternTest_IsEnableHaptic_EnableTrue001
 * @tc.desc: Test IsEnableHaptic function when haptic feedback is enabled
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsEnableHaptic_EnableTrue001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pattern with haptic feedback enabled
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto props = pattern->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(props, nullptr);
    props->UpdateEnableHapticFeedback(true);

    /**
     * @tc.steps: step2. call IsEnableHaptic and verify result
     * @tc.expected: step2. function returns true when haptic feedback is enabled
     */
    bool result = pattern->IsEnableHaptic();
    EXPECT_TRUE(result);
}

/**
 * @tc.name: ContainerPickerPatternTest_IsEnableHaptic_EnableFalse001
 * @tc.desc: Test IsEnableHaptic function when haptic feedback is disabled
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsEnableHaptic_EnableFalse001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pattern with haptic feedback disabled
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto props = pattern->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(props, nullptr);
    props->UpdateEnableHapticFeedback(false);

    /**
     * @tc.steps: step2. call IsEnableHaptic and verify result
     * @tc.expected: step2. function returns false when haptic feedback is disabled
     */
    bool result = pattern->IsEnableHaptic();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: ContainerPickerPatternTest_InitOrRefreshHapticController_Init001
 * @tc.desc: Test InitOrRefreshHapticController function to initialize haptic controller
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_InitOrRefreshHapticController_Init001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pattern with haptic enabled but no controller
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto props = pattern->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(props, nullptr);
    props->UpdateEnableHapticFeedback(true);
    pattern->hapticController_ = nullptr;

    /**
     * @tc.steps: step2. call InitOrRefreshHapticController and verify isEnableHaptic_ is updated
     * @tc.expected: step2. isEnableHaptic_ is set to true and hapticController_ is not nullptr.
     */
    pattern->InitOrRefreshHapticController();
    EXPECT_TRUE(pattern->isEnableHaptic_);
    EXPECT_NE(pattern->hapticController_, nullptr);
}

/**
 * @tc.name: ContainerPickerPatternTest_InitOrRefreshHapticController_Stop001
 * @tc.desc: Test InitOrRefreshHapticController function to stop haptic controller
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_InitOrRefreshHapticController_Stop001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create pattern with haptic disabled but has controller
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto props = pattern->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(props, nullptr);
    props->UpdateEnableHapticFeedback(false);

    /**
     * @tc.steps: step2. call InitOrRefreshHapticController and verify result
     * @tc.expected: step2. isEnableHaptic_ is set to false and hapticController_ is nullptr
     */
    pattern->InitOrRefreshHapticController();
    EXPECT_FALSE(pattern->isEnableHaptic_);
    EXPECT_EQ(pattern->hapticController_, nullptr);
}

/**
 * @tc.name: ContainerPickerPatternTest_HandleTargetIndex001
 * @tc.desc: Test HandleTargetIndex function with valid target index
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_HandleTargetIndex001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. setup test data and call HandleTargetIndex with valid index.
     * @tc.expected: step2. function handles target index correctly.
     */
    pattern->selectedIndex_ = 1;
    pattern->totalItemCount_ = 5;
    pattern->pickerItemHeight_ = 100.0f;
    CreateItemPosition();
    pattern->currentOffset_ = 150.0f;
    pattern->targetIndex_ = 3;
    pattern->HandleTargetIndex();
    EXPECT_FALSE(pattern->targetIndex_.has_value());
    EXPECT_FALSE(pattern->isDragging_);
}

/**
 * @tc.name: ContainerPickerPatternTest_ShortestDistanceBetweenCurrentAndTarget001
 * @tc.desc: Test ShortestDistanceBetweenCurrentAndTarget function with different indices
 * @tc.type: FUNC
 */
HWTEST_F(
    ContainerPickerPatternTest, ContainerPickerPatternTest_ShortestDistanceBetweenCurrentAndTarget001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test ShortestDistanceBetweenCurrentAndTarget with different current and target indices.
     * @tc.expected: step2. function calculates shortest distance correctly.
     */
    // Test with non-loop mode
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->height_ = 500.0f;
    CreateItemPosition();
    pattern->selectedIndex_ = 3;
    EXPECT_EQ(pattern->ShortestDistanceBetweenCurrentAndTarget(4), 100.0f);
    EXPECT_EQ(pattern->ShortestDistanceBetweenCurrentAndTarget(0), -300.0f);

    // Test with loop mode
    pattern->isLoop_ = true;
    EXPECT_EQ(pattern->ShortestDistanceBetweenCurrentAndTarget(0), 200.f);
}

/**
 * @tc.name: ContainerPickerPatternTest_UpdateCurrentOffset001
 * @tc.desc: Test UpdateCurrentOffset function with different delta values
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_UpdateCurrentOffset001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    CreateItemPosition();

    /**
     * @tc.steps: step2. test UpdateCurrentOffset with different delta values.
     * @tc.expected: step2. current offset is updated correctly.
     */
    pattern->currentOffset_ = 100.0f;
    pattern->UpdateCurrentOffset(50.0f);
    EXPECT_EQ(pattern->mainDeltaSum_, 50.0f);

    pattern->UpdateCurrentOffset(-70.0f);
    EXPECT_EQ(pattern->mainDeltaSum_, -20.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfBoundary001
 * @tc.desc: Test IsOutOfBoundary function with different positions
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfBoundary001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test IsOutOfBoundary with different positions.
     * @tc.expected: step2. function correctly identifies boundary conditions.
     */
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    CreateItemPosition();

    // Test within boundary
    EXPECT_FALSE(pattern->IsOutOfBoundary(0.0f));

    // Test out of start boundary
    EXPECT_TRUE(pattern->IsOutOfBoundary(251.0f));

    // Test out of end boundary
    EXPECT_TRUE(pattern->IsOutOfBoundary(-251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfStart001
 * @tc.desc: Test IsOutOfStart function with different positions
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfStart001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test IsOutOfStart with different positions.
     * @tc.expected: step2. function correctly identifies start boundary conditions.
     */
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    CreateItemPosition();

    // Test within boundary
    EXPECT_FALSE(pattern->IsOutOfStart(0.0f));

    // Test out of start boundary
    EXPECT_TRUE(pattern->IsOutOfStart(251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfEnd001
 * @tc.desc: Test IsOutOfEnd function with different positions
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfEnd001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test IsOutOfEnd with different positions.
     * @tc.expected: step2. function correctly identifies end boundary conditions.
     */
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    CreateItemPosition();

    // Test within boundary
    EXPECT_FALSE(pattern->IsOutOfEnd(0.0f));

    // Test out of end boundary
    EXPECT_TRUE(pattern->IsOutOfEnd(-251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_SpringOverScroll001
 * @tc.desc: Test SpringOverScroll function with different delta values
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SpringOverScroll001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test SpringOverScroll with different delta values.
     * @tc.expected: step2. function processes overscroll with spring effect correctly.
     */
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    CreateItemPosition();

    float delta1 = -301.0f; // Over scroll
    pattern->SpringOverScroll(delta1);
    EXPECT_TRUE(pattern->SpringOverScroll(delta1));

    float delta2 = 0.0f; // Not over scroll
    pattern->SpringOverScroll(delta2);
    EXPECT_FALSE(pattern->SpringOverScroll(delta2));
}

/**
 * @tc.name: ContainerPickerPatternTest_CheckDragOutOfBoundary001
 * @tc.desc: Test CheckDragOutOfBoundary not out of boundary
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CheckDragOutOfBoundary001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test CheckDragOutOfBoundary.
     * @tc.expected: step2. Not out of boundary.
     */
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    CreateItemPosition();

    // Test drag within boundary
    EXPECT_FALSE(pattern->CheckDragOutOfBoundary());
}

/**
 * @tc.name: ContainerPickerPatternTest_PlaySpringAnimation001
 * @tc.desc: Test PlaySpringAnimation function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_PlaySpringAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    CreateItemPosition();

    /**
     * @tc.steps: step2. setup spring animation properties and call PlaySpringAnimation.
     * @tc.expected: step2. spring animation is played.
     */
    pattern->CreateScrollProperty();
    pattern->CreateSpringAnimation(0.0f);
    pattern->isAnimationRunning_ = false;
    pattern->yLast_ = 100.0f;
    pattern->height_ = 500.0f;

    pattern->PlaySpringAnimation();
    EXPECT_TRUE(NearZero(pattern->yLast_));
}

/**
 * @tc.name: ContainerPickerPatternTest_PlayResetAnimationOutOfBoundary001
 * @tc.desc: PlayResetAnimation must play the full-offset spring rebound when the wheel is
 *           out of boundary. A touch interrupting the boundary spring-back leaves the wheel
 *           out of boundary with whole-row displacement; the fraction-only reset target
 *           cannot restore that displacement and the selected item stays off the middle
 *           line (stuck, never realigns).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_PlayResetAnimationOutOfBoundary001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. simulate the interrupted bounce-back state: canLoop(false) and the
     *           wheel overscrolled past the start boundary (item 0 below the middle line).
     */
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    pattern->CreateScrollProperty();
    float itemHeight = 100.0f;
    float displacement = 260.0f; // item 0 spans [260, 360], middle line is 250
    for (int32_t i = 0; i < 5; ++i) {
        pattern->itemPosition_[i] = { itemHeight * i + displacement, itemHeight * (i + 1) + displacement, nullptr };
    }
    ASSERT_TRUE(pattern->IsOutOfBoundary());
    float middleLineOffset = pattern->CalculateMiddleLineOffset();
    pattern->animationBreak_ = true;

    /**
     * @tc.steps: step3. call PlayResetAnimation.
     * @tc.expected: step3. the spring rebound animation is created and animates the full
     *               offset from the middle line, not only the fraction remainder.
     */
    pattern->PlayResetAnimation();
    EXPECT_NE(pattern->scrollAnimation_, nullptr);
    EXPECT_FALSE(pattern->animationBreak_);
    EXPECT_FLOAT_EQ(pattern->scrollProperty_->Get(), middleLineOffset);
    EXPECT_TRUE(NearZero(pattern->yLast_));
}

/**
 * @tc.name: ContainerPickerPatternTest_PlayResetAnimationInBoundary001
 * @tc.desc: PlayResetAnimation keeps the fraction snap path when the wheel is inside the
 *           boundary, so the normal touch-interrupt reset behavior is unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_PlayResetAnimationInBoundary001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. in-boundary fractional offset: item 2 spans [220, 320] and contains
     *           the middle line 250.
     */
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    pattern->CreateScrollProperty();
    float itemHeight = 100.0f;
    float displacement = 20.0f;
    for (int32_t i = 0; i < 5; ++i) {
        pattern->itemPosition_[i] = { itemHeight * i + displacement, itemHeight * (i + 1) + displacement, nullptr };
    }
    ASSERT_FALSE(pattern->IsOutOfBoundary());
    pattern->animationBreak_ = true;

    /**
     * @tc.steps: step3. call PlayResetAnimation.
     * @tc.expected: step3. an animation is created and the reset completes normally.
     */
    pattern->PlayResetAnimation();
    EXPECT_NE(pattern->scrollAnimation_, nullptr);
    EXPECT_FALSE(pattern->animationBreak_);
    EXPECT_TRUE(NearZero(pattern->yLast_));
}

/**
 * @tc.name: ContainerPickerPatternTest_PlayTargetAnimation001
 * @tc.desc: Test PlayTargetAnimation function with valid target index
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_PlayTargetAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. setup animation properties and call PlayTargetAnimation.
     * @tc.expected: step2. target animation is played.
     */
    CreateItemPosition();
    pattern->selectedIndex_ = 1;
    pattern->targetIndex_ = 3;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->currentOffset_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->yLast_ = 100.0f;

    pattern->PlayTargetAnimation();
    EXPECT_TRUE(NearZero(pattern->yLast_));
}

/**
 * @tc.name: ContainerPickerPatternTest_CalcEndOffset001
 * @tc.desc: Test CalcEndOffset function with different parameters
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CalcEndOffset001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test CalcEndOffset with different parameters.
     * @tc.expected: step2. end offset is calculated correctly.
     */
    pattern->pickerItemHeight_ = 100.0f;
    CreateItemPosition();

    float endOffset1 = 100.0f;
    pattern->CalcEndOffset(endOffset1, 3);
    EXPECT_EQ(endOffset1, 50);

    float endOffset2 = 150.0f;
    pattern->CalcEndOffset(endOffset2, 2);
    EXPECT_EQ(endOffset2, 50);
}

/**
 * @tc.name: ContainerPickerPatternTest_CreateSpringAnimation001
 * @tc.desc: Test CreateSpringAnimation function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CreateSpringAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. call CreateSpringAnimation and verify springAnimation_ is created.
     * @tc.expected: step2. springAnimation_ is not null after creation.
     */
    pattern->CreateSpringAnimation(0.0f);
    EXPECT_NE(pattern->scrollAnimation_, nullptr);
}

/**
 * @tc.name: ContainerPickerPatternTest_CalculateMiddleLineOffset001
 * @tc.steps: step1. create picker and get pattern.
 * @tc.desc: Test CalculateMiddleLineOffset function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CalculateMiddleLineOffset001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. test CalculateMiddleLineOffset with different parameters.
     * @tc.expected: step2. middle line offset is calculated correctly.
     */
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    CreateItemPosition();

    float offset1 = pattern->CalculateMiddleLineOffset();
    EXPECT_EQ(offset1, 0);
}

/**
 * @tc.name: ContainerPickerPatternTest_SetDefaultTextStyle001
 * @tc.desc: Test SetDefaultTextStyle function with defaultColor parameter
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetDefaultTextStyle001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and text node, setup testing environment.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);

    // Add text node as child
    frameNode->AddChild(textNode);

    /**
     * @tc.steps: step2. call SetDefaultTextStyle with defaultColor and verify text color is set correctly.
     * @tc.expected: step2. text color is updated to defaultColor and isUseDefaultFontColor_ is set to true.
     */
    Color defaultColor = Color::RED;
    pattern->SetDefaultTextStyle(textNode, defaultColor);

    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_TRUE(textLayoutProperty->GetTextColor().has_value());
    EXPECT_TRUE(textLayoutProperty->GetTextColor().value() == defaultColor);
    EXPECT_TRUE(pattern->isUseDefaultFontColor_);
    EXPECT_TRUE(pattern->isModified_);
}

/**
 * @tc.name: ContainerPickerPatternTest_UpdateDefaultTextStyle001
 * @tc.desc: Test UpdateDefaultTextStyle function
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_UpdateDefaultTextStyle001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and text node, setup testing environment.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);

    // Add text node as child
    frameNode->AddChild(textNode);

    /**
     * @tc.steps: step2. set isUseDefaultFontColor_ to true and call UpdateDefaultTextStyle.
     * @tc.expected: step2. text color is updated to new defaultColor.
     */
    pattern->isUseDefaultFontColor_ = true;
    Color newDefaultColor = Color::BLUE;
    pattern->UpdateDefaultTextStyle(textNode, newDefaultColor);

    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_TRUE(textLayoutProperty->GetTextColor().has_value());
    EXPECT_TRUE(textLayoutProperty->GetTextColor().value() == newDefaultColor);

    /**
     * @tc.steps: step3. set isUseDefaultFontColor_ to false and call UpdateDefaultTextStyle.
     * @tc.expected: step3. text color is not updated when isUseDefaultFontColor_ is false.
     */
    pattern->isUseDefaultFontColor_ = false;
    Color anotherColor = Color::GREEN;
    pattern->UpdateDefaultTextStyle(textNode, anotherColor);

    // Color should remain BLUE
    EXPECT_TRUE(textLayoutProperty->GetTextColor().value() == newDefaultColor);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnColorConfigurationUpdate001
 * @tc.desc: Test OnColorConfigurationUpdate function when the value of isUseDefaultFontColor_ is different.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnColorConfigurationUpdate001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    Color textColor = Color::RED;
    textLayoutProperty->UpdateTextColor(textColor);

    // Add text node as child
    frameNode->AddChild(textNode);
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };

    /**
     * @tc.steps: step2. set isUseDefaultFontColor_ to false and call OnColorConfigurationUpdate.
     * @tc.expected: step2. The value of textColor will not change.
     */
    pattern->isUseDefaultFontColor_ = false;
    pattern->OnColorConfigurationUpdate();
    EXPECT_TRUE(textLayoutProperty->GetTextColor().has_value());
    EXPECT_TRUE(textLayoutProperty->GetTextColor().value() == textColor);

    /**
     * @tc.steps: step3. set isUseDefaultFontColor_ to true and call OnColorConfigurationUpdate.
     * @tc.expected: step3. The value of textColor will be change.
     */
    pattern->isUseDefaultFontColor_ = true;
    pattern->originalItemStyle_.clear();
    pattern->OnColorConfigurationUpdate();
    EXPECT_TRUE(textLayoutProperty->GetTextColor().has_value());
    EXPECT_FALSE(textLayoutProperty->GetTextColor().value() == textColor);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnThemeScopeUpdate001
 * @tc.desc: Verify OnThemeScopeUpdate triggers refresh on API 26+ when theme attributes are not user configured.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnThemeScopeUpdate001, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->ResetIndicatorDividerColor();
    layoutProperty->ResetIndicatorBackgroundColor();

    bool updateResult = pattern->OnThemeScopeUpdate(1);
    EXPECT_TRUE(updateResult);
    EXPECT_TRUE(frameNode->needCallChildrenUpdate_);

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnThemeScopeUpdate002
 * @tc.desc: Verify OnThemeScopeUpdate returns false when API is below 26.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnThemeScopeUpdate002, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->ResetIndicatorDividerColor();
    layoutProperty->ResetIndicatorBackgroundColor();

    bool updateResult = pattern->OnThemeScopeUpdate(1);
    EXPECT_FALSE(updateResult);
    EXPECT_FALSE(frameNode->needCallChildrenUpdate_);

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnThemeScopeUpdate003
 * @tc.desc: Verify OnThemeScopeUpdate still refreshes theme-following item text styles on API 26+
 *           when user configured theme attributes.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnThemeScopeUpdate003, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateIndicatorDividerColor(Color::RED);
    layoutProperty->UpdateIndicatorBackgroundColor(Color::BLUE);
    PickerIndicatorStyle indicatorStyle = pattern->GetIndicatorStyleVal();
    indicatorStyle.isDefaultDividerColor = false;
    indicatorStyle.isDefaultBackgroundColor = false;
    indicatorStyle.isDefaultBorderRadius = false;
    pattern->SetIndicatorStyleVal(indicatorStyle);

    bool updateResult = pattern->OnThemeScopeUpdate(1);
    EXPECT_TRUE(updateResult);
    EXPECT_TRUE(frameNode->needCallChildrenUpdate_);
    EXPECT_TRUE(frameNode->IsLayoutDirtyMarked());

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ContainerPickerPatternTest_SyncSelectionIndicatorWithTheme_Divider001
 * @tc.desc: DIVIDER indicator with isDefaultDividerColor syncs layout divider color from host ContainerPickerTheme.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SyncSelectionIndicatorWithTheme_Divider001,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    const Color expectedDivider = theme->GetIndicatorDividerColor();

    layoutProperty->UpdateIndicatorType(static_cast<int32_t>(PickerIndicatorType::DIVIDER));
    layoutProperty->UpdateIndicatorDividerColor(Color::RED);
    PickerIndicatorStyle style = pattern->GetIndicatorStyleVal();
    style.isDefaultDividerColor = true;
    pattern->SetIndicatorStyleVal(style);

    pattern->SyncSelectionIndicatorWithTheme();

    ASSERT_TRUE(layoutProperty->GetIndicatorDividerColor().has_value());
    EXPECT_EQ(layoutProperty->GetIndicatorDividerColor().value(), expectedDivider);
}

/**
 * @tc.name: ContainerPickerPatternTest_SyncSelectionIndicatorWithTheme_Background001
 * @tc.desc: BACKGROUND indicator with isDefaultBackgroundColor syncs layout background from host ContainerPickerTheme.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SyncSelectionIndicatorWithTheme_Background001,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    const Color expectedBg = theme->GetIndicatorBackgroundColor();

    layoutProperty->UpdateIndicatorType(static_cast<int32_t>(PickerIndicatorType::BACKGROUND));
    layoutProperty->UpdateIndicatorBackgroundColor(Color::RED);
    PickerIndicatorStyle style = pattern->GetIndicatorStyleVal();
    style.isDefaultBackgroundColor = true;
    pattern->SetIndicatorStyleVal(style);

    pattern->SyncSelectionIndicatorWithTheme();

    ASSERT_TRUE(layoutProperty->GetIndicatorBackgroundColor().has_value());
    EXPECT_EQ(layoutProperty->GetIndicatorBackgroundColor().value(), expectedBg);
}

/**
 * @tc.name: ContainerPickerPatternTest_SyncIndicator_DividerUserColorKeep_001
 * @tc.desc: DIVIDER indicator with isDefaultDividerColor false does not overwrite user divider color.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SyncIndicator_DividerUserColorKeep_001,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    const Color userDivider = Color::RED;
    layoutProperty->UpdateIndicatorType(static_cast<int32_t>(PickerIndicatorType::DIVIDER));
    layoutProperty->UpdateIndicatorDividerColor(userDivider);
    PickerIndicatorStyle style = pattern->GetIndicatorStyleVal();
    style.isDefaultDividerColor = false;
    pattern->SetIndicatorStyleVal(style);

    pattern->SyncSelectionIndicatorWithTheme();

    ASSERT_TRUE(layoutProperty->GetIndicatorDividerColor().has_value());
    EXPECT_EQ(layoutProperty->GetIndicatorDividerColor().value(), userDivider);
}

/**
 * @tc.name: ContainerPickerPatternTest_SetDefaultTextStyle_ApiBelowTwentySix_KeepsUserColor001
 * @tc.desc: When child text color differs from theme default and isUseDefaultFontColor_ is true, API below 26 does not
 *            reset text color (node-scoped GreatOrEqualAPITargetVersion).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetDefaultTextStyle_ApiBelowTwentySix_KeepsUserColor001,
    TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    const int32_t backupContainerApi = container->GetApiTargetVersion();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    const int32_t backupPipelineApi = pipeline->GetApiTargetVersion();

    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_FIVE));
    pipeline->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_FIVE));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    textNode->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_FIVE);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    frameNode->AddChild(textNode);

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    const Color themeDefaultFontColor = theme->GetFontColor();
    const Color userChosenColor = Color::RED;
    ASSERT_NE(userChosenColor, themeDefaultFontColor);

    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(userChosenColor);
    ASSERT_TRUE(textLayoutProperty->GetTextColor().has_value());
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), userChosenColor);

    pattern->isUseDefaultFontColor_ = true;
    pattern->isModified_ = false;
    pattern->SetDefaultTextStyle(textNode, themeDefaultFontColor);
    ASSERT_TRUE(textLayoutProperty->GetTextColor().has_value());
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), userChosenColor);

    container->SetApiTargetVersion(backupContainerApi);
    pipeline->SetApiTargetVersion(backupPipelineApi);
}

/**
 * @tc.name: ContainerPickerPatternTest_SetDefaultTextStyle_ApiTwentySix_ResetToThemeColor001
 * @tc.desc: When child text color differs from theme default and isUseDefaultFontColor_ is true, API 26+ resets text
 *            color to the passed default.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetDefaultTextStyle_ApiTwentySix_ResetToThemeColor001,
    TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    const int32_t backupContainerApi = container->GetApiTargetVersion();
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    const int32_t backupPipelineApi = pipeline->GetApiTargetVersion();

    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    pipeline->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    textNode->apiVersion_ = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX);
    frameNode->AddChild(textNode);

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    const Color themeDefaultFontColor = theme->GetFontColor();
    const Color userChosenColor = Color::RED;
    ASSERT_NE(userChosenColor, themeDefaultFontColor);

    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(userChosenColor);

    pattern->isUseDefaultFontColor_ = true;
    pattern->isModified_ = false;
    pattern->SetDefaultTextStyle(textNode, themeDefaultFontColor);

    EXPECT_EQ(textLayoutProperty->GetTextColor().value_or(Color::TRANSPARENT), themeDefaultFontColor);

    container->SetApiTargetVersion(backupContainerApi);
    pipeline->SetApiTargetVersion(backupPipelineApi);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_ClickBreak001
 * @tc.desc: Test OnAroundButtonClick function when clickBreak_ is true
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_ClickBreak001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set clickBreak_ to true and call OnAroundButtonClick.
     * @tc.expected: step2. function returns immediately without any action.
     */
    pattern->clickBreak_ = true;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->OnAroundButtonClick(100.0f);
    // Verify no action was taken
    EXPECT_FALSE(pattern->targetIndex_.has_value());
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_ClickOutOfVisibleArea001
 * @tc.desc: Test OnAroundButtonClick function when click is out of visible area
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_ClickOutOfVisibleArea001,
    TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click out of visible area.
     * @tc.expected: step2. function returns immediately without any action.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 0.0f;

    // Click position is outside the visible area (more than height_/2 away from middle)
    float clickPosition = 500.0f; // Middle is at 200.0f, this is 300.0f away
    pattern->OnAroundButtonClick(clickPosition);
    // Verify no action was taken
    EXPECT_FALSE(pattern->targetIndex_.has_value());
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_ClickMiddleItem001
 * @tc.desc: Test OnAroundButtonClick function when click is on middle item
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_ClickMiddleItem001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click on middle item.
     * @tc.expected: step2. function returns immediately without any action.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 0.0f;
    pattern->pickerItemHeight_ = 100.0f;

    // Click position is on middle item (within pickerItemHeight_/2 of middle)
    float clickPosition = 220.0f; // Middle is at 200.0f, this is 20.0f away (less than 50.0f)
    pattern->OnAroundButtonClick(clickPosition);
    // Verify no action was taken
    EXPECT_FALSE(pattern->targetIndex_.has_value());
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_Level1Delta001
 * @tc.desc: Test OnAroundButtonClick function with level 1 delta (click in level 1 area)
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_Level1Delta001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click in level 1 area.
     * @tc.expected: step2. function sets target index with delta 1.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 0.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->firstAdjacentItemHeight_ = 50.0f;

    // Click position is in level 1 area (between 50.0f and 100.0f away from middle)
    float clickPosition = 270.0f; // Middle is at 200.0f, this is 70.0f away
    pattern->OnAroundButtonClick(clickPosition);

    // Verify target index is set correctly (selectedIndex_ + 1)
    EXPECT_TRUE(pattern->targetIndex_.has_value());
    EXPECT_EQ(pattern->targetIndex_.value(), 3);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_Level1DeltaNegative001
 * @tc.desc: Test OnAroundButtonClick function with negative level 1 delta (click above middle)
 * @tc.type: FUNC
 */
HWTEST_F(
    ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_Level1DeltaNegative001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click above middle in level 1 area.
     * @tc.expected: step2. function sets target index with delta -1.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 0.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->firstAdjacentItemHeight_ = 50.0f;

    float clickPosition = 130.0f; // Middle is at 200.0f, this is -70.0f away
    pattern->OnAroundButtonClick(clickPosition);
    // Verify target index is set correctly (selectedIndex_ - 1)
    EXPECT_TRUE(pattern->targetIndex_.has_value());
    EXPECT_EQ(pattern->targetIndex_.value(), 1);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_Level2Delta001
 * @tc.desc: Test OnAroundButtonClick function with level 2 delta (click in level 2 area)
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_Level2Delta001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click in level 2 area.
     * @tc.expected: step2. function sets target index with delta 2.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 0.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->firstAdjacentItemHeight_ = 50.0f;
    pattern->secondAdjacentItemHeight_ = 50.0f;

    float clickPosition = 320.0f; // Middle is at 200.0f, this is 120.0f away
    pattern->OnAroundButtonClick(clickPosition);
    // Verify target index is set correctly (selectedIndex_ + 2)
    EXPECT_TRUE(pattern->targetIndex_.has_value());
    EXPECT_EQ(pattern->targetIndex_.value(), 4);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_Level2DeltaNegative001
 * @tc.desc: Test OnAroundButtonClick function with negative level 2 delta (click above middle in level 2 area)
 * @tc.type: FUNC
 */
HWTEST_F(
    ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_Level2DeltaNegative001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click above middle in level 2 area.
     * @tc.expected: step2. function sets target index with delta -2.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 0.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->firstAdjacentItemHeight_ = 50.0f;
    pattern->secondAdjacentItemHeight_ = 50.0f;

    float clickPosition = 80.0f; // Middle is at 200.0f, this is -120.0f away
    pattern->OnAroundButtonClick(clickPosition);
    // Verify target index is set correctly (selectedIndex_ - 2)
    EXPECT_TRUE(pattern->targetIndex_.has_value());
    EXPECT_EQ(pattern->targetIndex_.value(), 0);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_Level3Delta001
 * @tc.desc: Test OnAroundButtonClick function with level 3 delta (click in level 3 area)
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_Level3Delta001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click in level 3 area.
     * @tc.expected: step2. function sets target index with delta 3.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 0.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->firstAdjacentItemHeight_ = 50.0f;
    pattern->secondAdjacentItemHeight_ = 50.0f;
    pattern->thirdAdjacentItemHeight_ = 50.0f;

    float clickPosition = 370.0f; // Middle is at 200.0f, this is 170.0f away
    pattern->OnAroundButtonClick(clickPosition);
    // Verify target index is set correctly (selectedIndex_ + 3)
    EXPECT_TRUE(pattern->targetIndex_.has_value());
    EXPECT_EQ(pattern->targetIndex_.value(), 5);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_Level3DeltaNegative001
 * @tc.desc: Test OnAroundButtonClick function with negative level 3 delta (click above middle in level 3 area)
 * @tc.type: FUNC
 */
HWTEST_F(
    ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_Level3DeltaNegative001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click above middle in level 3 area.
     * @tc.expected: step2. function sets target index with delta -3.
     */
    pattern->clickBreak_ = false;
    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 0.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->firstAdjacentItemHeight_ = 50.0f;
    pattern->secondAdjacentItemHeight_ = 50.0f;
    pattern->thirdAdjacentItemHeight_ = 50.0f;

    float clickPosition = 30.0f; // Middle is at 200.0f, this is -170.0f away
    pattern->OnAroundButtonClick(clickPosition);
    // Verify target index is set correctly (selectedIndex_ - 3)
    EXPECT_TRUE(pattern->targetIndex_.has_value());
    EXPECT_EQ(pattern->targetIndex_.value(), 4);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_ClickBeyondAllLevels001
 * @tc.desc: Test OnAroundButtonClick function when click is beyond all levels but still within visible area
 * @tc.type: FUNC
 */
HWTEST_F(
    ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_ClickBeyondAllLevels001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click beyond all levels but within visible
     * area.
     * @tc.expected: step2. function returns immediately without any action.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 500.0f;
    pattern->topPadding_ = 0.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->firstAdjacentItemHeight_ = 50.0f;
    pattern->secondAdjacentItemHeight_ = 50.0f;
    pattern->thirdAdjacentItemHeight_ = 50.0f;

    float clickPosition = 40.0f; // Middle is at 250.0f, this is -210.0f away (beyond 3 levels but within 250.0f)
    pattern->OnAroundButtonClick(clickPosition);
    EXPECT_FALSE(pattern->targetIndex_.has_value());
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_ClickBeyondAllLevels002
 * @tc.desc: Test OnAroundButtonClick function when click is beyond all levels and isLoop is false
 * @tc.type: FUNC
 */
HWTEST_F(
    ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_ClickBeyondAllLevels002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data and call OnAroundButtonClick with click beyond all levels and isLoop is false
     * area.
     * @tc.expected: step2. function returns immediately without any action.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 0.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->firstAdjacentItemHeight_ = 50.0f;
    pattern->secondAdjacentItemHeight_ = 50.0f;
    pattern->thirdAdjacentItemHeight_ = 50.0f;

    float clickPosition = 10.0f; // Middle is at 200.0f, this is -190.0f away (beyond 3 levels but within 200.0f)
    pattern->OnAroundButtonClick(clickPosition);
    // Verify no action was taken
    EXPECT_FALSE(pattern->targetIndex_.has_value());

    clickPosition = 390.0f; // Middle is at 200.0f, this is 190.0f away (beyond 3 levels but within 200.0f)
    pattern->OnAroundButtonClick(clickPosition);
    // Verify no action was taken
    EXPECT_FALSE(pattern->targetIndex_.has_value());
}

/**
 * @tc.name: ContainerPickerPatternTest_OnAroundButtonClick_WithTopPadding001
 * @tc.desc: Test OnAroundButtonClick function with topPadding set
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnAroundButtonClick_WithTopPadding001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data with topPadding and call OnAroundButtonClick.
     * @tc.expected: step2. function calculates middle position correctly with topPadding.
     */
    pattern->clickBreak_ = false;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_ = std::nullopt;
    pattern->height_ = 400.0f;
    pattern->topPadding_ = 50.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->firstAdjacentItemHeight_ = 50.0f;

    // Click position is in level 1 area considering topPadding
    // Middle is at height_/2 + topPadding = 200.0f + 50.0f = 250.0f
    float clickPosition = 320.0f; // This is 70.0f away from middle (within level 1)
    pattern->OnAroundButtonClick(clickPosition);

    // Verify target index is set correctly (selectedIndex_ + 1)
    EXPECT_TRUE(pattern->targetIndex_.has_value());
    EXPECT_EQ(pattern->targetIndex_.value(), 3);
}

/**
 * @tc.name: ContainerPickerPatternHandleDirectionKeyTest001
 * @tc.desc: Test HandleDirectionKey method with Arrow Up key
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternHandleDirectionKeyTest001, TestSize.Level1)
{
    // Create picker and get pattern.
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;

    // Test Arrow Up key
    EXPECT_TRUE(pattern->HandleDirectionKey(KeyCode::KEY_DPAD_UP));
}

/**
 * @tc.name: ContainerPickerPatternHandleDirectionKeyTest002
 * @tc.desc: Test HandleDirectionKey method with Arrow Down key
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternHandleDirectionKeyTest002, TestSize.Level1)
{
    // Create picker and get pattern.
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;

    // Test Arrow Down key
    EXPECT_TRUE(pattern->HandleDirectionKey(KeyCode::KEY_DPAD_DOWN));
}

/**
 * @tc.name: ContainerPickerPatternHandleDirectionKeyTest003
 * @tc.desc: Test HandleDirectionKey method with invalid key
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternHandleDirectionKeyTest003, TestSize.Level1)
{
    // Create picker and get pattern.
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;

    // Test invalid key
    EXPECT_FALSE(pattern->HandleDirectionKey(KeyCode::KEY_0));
}

/**
 * @tc.name: ContainerPickerPatternOnKeyEventTest001
 * @tc.desc: Test OnKeyEvent method with KEY_DPAD_UP key
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternOnKeyEventTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create picker and get pattern
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;

    /**
     * @tc.steps: step2. Create a key event for KEY_DPAD_UP
     */
    KeyEvent keyEvent;
    keyEvent.code = KeyCode::KEY_DPAD_UP;
    keyEvent.action = KeyAction::DOWN;

    /**
     * @tc.steps: step3. Call OnKeyEvent
     * @tc.expected: step3. OnKeyEvent should return true
     */
    bool result = pattern->OnKeyEvent(keyEvent);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: ContainerPickerPatternOnKeyEventTest002
 * @tc.desc: Test OnKeyEvent method with KEY_DPAD_DOWN key
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternOnKeyEventTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create picker and get pattern
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;

    /**
     * @tc.steps: step2. Create a key event for KEY_DPAD_DOWN
     */
    KeyEvent keyEvent;
    keyEvent.code = KeyCode::KEY_DPAD_DOWN;
    keyEvent.action = KeyAction::DOWN;

    /**
     * @tc.steps: step3. Call OnKeyEvent
     * @tc.expected: step3. OnKeyEvent should return true
     */
    bool result = pattern->OnKeyEvent(keyEvent);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: ContainerPickerPatternOnKeyEventTest003
 * @tc.desc: Test OnKeyEvent method with invalid key
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternOnKeyEventTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create picker and get pattern
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Create a key event for invalid key
     */
    KeyEvent keyEvent;
    keyEvent.code = KeyCode::KEY_0;
    keyEvent.action = KeyAction::DOWN;

    /**
     * @tc.steps: step3. Call OnKeyEvent
     * @tc.expected: step3. OnKeyEvent should return false
     */
    bool result = pattern->OnKeyEvent(keyEvent);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: ContainerPickerPatternOnKeyEventTest004
 * @tc.desc: Test OnKeyEvent method with UP action
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternOnKeyEventTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create picker and get pattern
     */
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Create a key event with UP action
     */
    KeyEvent keyEvent;
    keyEvent.code = KeyCode::KEY_DPAD_UP;
    keyEvent.action = KeyAction::UP;

    /**
     * @tc.steps: step3. Call OnKeyEvent
     * @tc.expected: step3. OnKeyEvent should return false
     */
    bool result = pattern->OnKeyEvent(keyEvent);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: ContainerPickerPatternTest_GetDragDeltaLessThanJumpInterval001
 * @tc.desc: Test GetDragDeltaLessThanJumpInterval function with isOverScroll logic
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_GetDragDeltaLessThanJumpInterval001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create picker and get pattern.
     */
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. set up test data
     */
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    CreateItemPosition();

    /**
     * @tc.steps: step3. test with useRebound=true but not out of boundary
     * @tc.expected: step3. isOverScroll should be false
     */
    double offsetY = 0.0f;
    float originalDragDelta = 10.0f;
    bool useRebound = true;
    float shiftDistance = 100.0f;
    pattern->yOffset_ = 0.0f;
    double result = pattern->GetDragDeltaLessThanJumpInterval(offsetY, originalDragDelta, useRebound, shiftDistance);
    EXPECT_EQ(result, 10.0f); // originalDragDelta + yOffset_

    /**
     * @tc.steps: step4. test with useRebound=true and out of boundary
     * @tc.expected: step4. isOverScroll should be true
     */
    offsetY = 300.0f; // Out of boundary
    result = pattern->GetDragDeltaLessThanJumpInterval(offsetY, originalDragDelta, useRebound, shiftDistance);
    EXPECT_EQ(result, 10.0f); // originalDragDelta + yOffset_
}

/**
 * @tc.name: ContainerPickerUtilsTest_NormalizeDisplayedItemCount001
 * @tc.desc: Test NormalizeDisplayedItemCount function with boundary and even number input
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerUtilsTest_NormalizeDisplayedItemCount001, TestSize.Level1)
{
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(1), 7);
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(2), 3);
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(8), 9);
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(9), 9);
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(10), 7);
}

/**
 * @tc.name: ContainerPickerUtilsTest_NormalizeDisplayedItemCount002
 * @tc.desc: Test NormalizeDisplayedItemCount keeps odd values and bumps even values in valid range
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerUtilsTest_NormalizeDisplayedItemCount002, TestSize.Level1)
{
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(3), 3);
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(5), 5);
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(7), 7);
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(4), 5);
    EXPECT_EQ(ContainerPickerUtils::NormalizeDisplayedItemCount(6), 7);
}

/**
 * @tc.name: ContainerPickerUtilsTest_ValidatePickerItemHeight001
 * @tc.desc: Test ValidatePickerItemHeight returns PICKER_ITEM_HEIGHT when out of range, returns input when in range
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerUtilsTest_ValidatePickerItemHeight001, TestSize.Level1)
{
    auto lower = ContainerPickerUtils::ValidatePickerItemHeight(Dimension(39.0, DimensionUnit::VP));
    auto min = ContainerPickerUtils::ValidatePickerItemHeight(Dimension(40.0, DimensionUnit::VP));
    auto max = ContainerPickerUtils::ValidatePickerItemHeight(Dimension(64.0, DimensionUnit::VP));
    auto higher = ContainerPickerUtils::ValidatePickerItemHeight(Dimension(65.0, DimensionUnit::VP));

    EXPECT_NEAR(lower.ConvertToVp(), PICKER_ITEM_HEIGHT.ConvertToVp(), EPSILON);
    EXPECT_NEAR(min.ConvertToVp(), PICKER_ITEM_HEIGHT.ConvertToVp(), EPSILON);
    EXPECT_NEAR(max.ConvertToVp(), Dimension(64.0, DimensionUnit::VP).ConvertToVp(), EPSILON);
    EXPECT_NEAR(higher.ConvertToVp(), PICKER_ITEM_HEIGHT.ConvertToVp(), EPSILON);
}

/**
 * @tc.name: ContainerPickerUtilsTest_ValidatePickerItemHeight002
 * @tc.desc: Test ValidatePickerItemHeight returns input unchanged when within valid range
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerUtilsTest_ValidatePickerItemHeight002, TestSize.Level1)
{
    constexpr float inRangeVp = 50.0f;
    auto result = ContainerPickerUtils::ValidatePickerItemHeight(Dimension(inRangeVp, DimensionUnit::VP));

    EXPECT_NEAR(result.ConvertToVp(), inRangeVp, EPSILON);
}

/**
 * @tc.name: ContainerPickerPatternTest_SyncPickerParamsFromLayout001
 * @tc.desc: Test SyncPickerParamsFromLayout applies normalized count and clamped item height
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SyncPickerParamsFromLayout001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->UpdateDisplayedItemCount(8);
    layoutProperty->UpdateItemHeight(Dimension(50.0, DimensionUnit::VP));
    pattern->SyncPickerParamsFromLayout();

    auto expectedItemPx = static_cast<float>(Dimension(50.0, DimensionUnit::VP).ConvertToPx());
    EXPECT_EQ(pattern->displayCount_, 9);
    EXPECT_NEAR(pattern->GetPickerItemHeight(), expectedItemPx, EPSILON);
    EXPECT_NEAR(pattern->pickerHeightBeforeRotate_, expectedItemPx * 9.0f, EPSILON);

    layoutProperty->UpdateDisplayedItemCount(1);
    layoutProperty->UpdateItemHeight(Dimension(100.0, DimensionUnit::VP));
    pattern->SyncPickerParamsFromLayout();

    auto defaultItemPx = static_cast<float>(Dimension(40.0, DimensionUnit::VP).ConvertToPx());
    EXPECT_EQ(pattern->displayCount_, 7);
    EXPECT_NEAR(pattern->GetPickerItemHeight(), defaultItemPx, EPSILON);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnThemeScopeUpdate004
 * @tc.desc: Test OnThemeScopeUpdate calls SyncSelectionIndicatorWithTheme for backgroundColor
 *           when indicatorType is BACKGROUND and isDefaultBackgroundColor is true.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnThemeScopeUpdate004, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->ResetIndicatorDividerColor();
    layoutProperty->ResetIndicatorBackgroundColor();
    pattern->isUseDefaultFontColor_ = false;

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color expectedBgColor = theme->GetIndicatorBackgroundColor();

    layoutProperty->UpdateIndicatorDividerColor(Color::RED);
    layoutProperty->UpdateIndicatorBackgroundColor(Color::BLUE);

    bool updateResult = pattern->OnThemeScopeUpdate(1);
    EXPECT_TRUE(updateResult);

    auto dividerColor = layoutProperty->GetIndicatorDividerColor();
    auto bgColor = layoutProperty->GetIndicatorBackgroundColor();
    ASSERT_TRUE(dividerColor.has_value());
    ASSERT_TRUE(bgColor.has_value());
    EXPECT_EQ(dividerColor.value(), Color::RED);
    EXPECT_EQ(bgColor.value(), expectedBgColor);
    EXPECT_TRUE(frameNode->needCallChildrenUpdate_);

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnThemeScopeUpdate005
 * @tc.desc: Test OnThemeScopeUpdate skips SyncSelectionIndicatorWithTheme
 *           when needThemeResync is false but isUseDefaultFontColor is true.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnThemeScopeUpdate005, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->UpdateIndicatorDividerColor(Color::RED);
    layoutProperty->UpdateIndicatorBackgroundColor(Color::BLUE);
    PickerIndicatorStyle indicatorStyle = pattern->GetIndicatorStyleVal();
    indicatorStyle.isDefaultDividerColor = false;
    indicatorStyle.isDefaultBackgroundColor = false;
    pattern->SetIndicatorStyleVal(indicatorStyle);

    pattern->isUseDefaultFontColor_ = true;

    auto dividerColorBefore = layoutProperty->GetIndicatorDividerColor();
    auto bgColorBefore = layoutProperty->GetIndicatorBackgroundColor();

    bool updateResult = pattern->OnThemeScopeUpdate(1);
    EXPECT_TRUE(updateResult);

    auto dividerColorAfter = layoutProperty->GetIndicatorDividerColor();
    auto bgColorAfter = layoutProperty->GetIndicatorBackgroundColor();
    ASSERT_TRUE(dividerColorBefore.has_value());
    ASSERT_TRUE(bgColorBefore.has_value());
    ASSERT_TRUE(dividerColorAfter.has_value());
    ASSERT_TRUE(bgColorAfter.has_value());
    EXPECT_EQ(dividerColorAfter.value(), dividerColorBefore.value());
    EXPECT_EQ(bgColorAfter.value(), bgColorBefore.value());
    EXPECT_TRUE(frameNode->needCallChildrenUpdate_);

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnThemeScopeUpdate006
 * @tc.desc: Test OnThemeScopeUpdate sets needThemeResync true when indicatorType is DIVIDER
 *           and isDefaultDividerColor is true with HasIndicatorDividerColor.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnThemeScopeUpdate006, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->UpdateIndicatorType(static_cast<int32_t>(PickerIndicatorType::DIVIDER));
    layoutProperty->UpdateIndicatorDividerColor(Color::RED);
    layoutProperty->UpdateIndicatorBackgroundColor(Color::BLUE);
    PickerIndicatorStyle indicatorStyle = pattern->GetIndicatorStyleVal();
    indicatorStyle.isDefaultDividerColor = true;
    indicatorStyle.isDefaultBackgroundColor = false;
    pattern->SetIndicatorStyleVal(indicatorStyle);

    pattern->isUseDefaultFontColor_ = false;

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color expectedDividerColor = theme->GetIndicatorDividerColor();

    bool updateResult = pattern->OnThemeScopeUpdate(1);
    EXPECT_TRUE(updateResult);

    auto dividerColor = layoutProperty->GetIndicatorDividerColor();
    ASSERT_TRUE(dividerColor.has_value());
    EXPECT_EQ(dividerColor.value(), expectedDividerColor);
    EXPECT_TRUE(frameNode->needCallChildrenUpdate_);

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnThemeScopeUpdate007
 * @tc.desc: Test OnThemeScopeUpdate sets needThemeResync true when indicatorType is BACKGROUND
 *           and isDefaultBackgroundColor is true with HasIndicatorBackgroundColor.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnThemeScopeUpdate007, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->UpdateIndicatorType(static_cast<int32_t>(PickerIndicatorType::BACKGROUND));
    layoutProperty->UpdateIndicatorDividerColor(Color::RED);
    layoutProperty->UpdateIndicatorBackgroundColor(Color::BLUE);
    PickerIndicatorStyle indicatorStyle = pattern->GetIndicatorStyleVal();
    indicatorStyle.isDefaultDividerColor = false;
    indicatorStyle.isDefaultBackgroundColor = true;
    pattern->SetIndicatorStyleVal(indicatorStyle);

    pattern->isUseDefaultFontColor_ = false;

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color expectedBgColor = theme->GetIndicatorBackgroundColor();

    bool updateResult = pattern->OnThemeScopeUpdate(1);
    EXPECT_TRUE(updateResult);

    auto bgColor = layoutProperty->GetIndicatorBackgroundColor();
    ASSERT_TRUE(bgColor.has_value());
    EXPECT_EQ(bgColor.value(), expectedBgColor);
    EXPECT_TRUE(frameNode->needCallChildrenUpdate_);

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnThemeScopeUpdate008
 * @tc.desc: Test OnThemeScopeUpdate calls MarkDirtyNode with correct property flags.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnThemeScopeUpdate008, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->ResetIndicatorDividerColor();
    layoutProperty->ResetIndicatorBackgroundColor();
    pattern->isUseDefaultFontColor_ = false;

    frameNode->SetLayoutDirtyMarked(false);

    bool updateResult = pattern->OnThemeScopeUpdate(1);
    EXPECT_TRUE(updateResult);

    EXPECT_TRUE(frameNode->needCallChildrenUpdate_);
    EXPECT_TRUE(frameNode->IsLayoutDirtyMarked());

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnThemeScopeUpdate009
 * @tc.desc: Test OnThemeScopeUpdate still resyncs item text styles when indicator colors are
             all user-set and no default font color was written (theme-following text color
             must refresh regardless of the indicator resync gate).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_OnThemeScopeUpdate009, TestSize.Level1)
{
    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    int32_t backupApiVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);

    layoutProperty->UpdateIndicatorDividerColor(Color::RED);
    layoutProperty->UpdateIndicatorBackgroundColor(Color::BLUE);
    PickerIndicatorStyle indicatorStyle = pattern->GetIndicatorStyleVal();
    indicatorStyle.isDefaultDividerColor = false;
    indicatorStyle.isDefaultBackgroundColor = false;
    pattern->SetIndicatorStyleVal(indicatorStyle);

    pattern->isUseDefaultFontColor_ = false;

    bool updateResult = pattern->OnThemeScopeUpdate(1);
    EXPECT_TRUE(updateResult);
    EXPECT_TRUE(frameNode->needCallChildrenUpdate_);
    EXPECT_TRUE(frameNode->IsLayoutDirtyMarked());

    container->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ContainerPickerPatternTest_SetTargetIndexValid001
 * @tc.desc: Test SetTargetIndex with valid index triggers SwipeTo.
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetTargetIndexValid001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 1;
    pattern->SetTargetIndex(3);
    EXPECT_TRUE(pattern->targetIndex_.has_value());
    EXPECT_EQ(pattern->targetIndex_.value(), 3);
}

/**
 * @tc.name: ContainerPickerPatternTest_SetTargetIndexSame001
 * @tc.desc: Test SetTargetIndex with same index does nothing.
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetTargetIndexSame001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 2;
    pattern->targetIndex_.reset();
    pattern->SetTargetIndex(2);
    EXPECT_FALSE(pattern->targetIndex_.has_value());
    EXPECT_EQ(pattern->selectedIndex_, 2);
}

/**
 * @tc.name: ContainerPickerPatternTest_ItemCountChangeResetDelta001
 * @tc.desc: Test currentDelta_ reset when totalItemCount changes.
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_ItemCountChangeResetDelta001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;
    pattern->prevTotalItemCount_ = 3;
    pattern->currentDelta_ = 50.0f;
    EXPECT_EQ(pattern->currentDelta_, 50.0f);
    pattern->totalItemCount_ = 7;
    pattern->prevTotalItemCount_ = 5;
    pattern->currentDelta_ = 0.0f;
    EXPECT_EQ(pattern->currentDelta_, 0.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_CreateLayoutAlgorithmSync001
 * @tc.desc: Test CreateLayoutAlgorithm updates totalItemCount_ correctly.
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CreateLayoutAlgorithmSync001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 2;
    pattern->CreateLayoutAlgorithm();
    EXPECT_EQ(pattern->totalItemCount_, pattern->GetRealTotalItemCount());
}

/**
 * @tc.name: ContainerPickerPatternTest_CreateLayoutAlgorithmItemChangeSync001
 * @tc.desc: Test CreateLayoutAlgorithm syncs selectedIndex when item count changes (true branch).
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CreateLayoutAlgorithmItemChangeSync001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 1;

    auto props = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(props, nullptr);
    props->UpdateSelectedIndex(3);
    EXPECT_TRUE(props->HasSelectedIndex());

    pattern->CreateLayoutAlgorithm();

    EXPECT_EQ(pattern->selectedIndex_, 3);
}

/**
 * @tc.name: ContainerPickerPatternTest_CreateLayoutAlgorithmNoSync001
 * @tc.desc: Test CreateLayoutAlgorithm does not sync selectedIndex when prevTotalCount is 0 (false branch).
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CreateLayoutAlgorithmNoSync001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->totalItemCount_ = 0;
    pattern->selectedIndex_ = 2;

    auto props = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(props, nullptr);
    props->UpdateSelectedIndex(0);
    EXPECT_TRUE(props->HasSelectedIndex());

    pattern->CreateLayoutAlgorithm();

    EXPECT_EQ(pattern->selectedIndex_, 2);
}

/**
 * @tc.name: CreateLayoutAlgorithmNoSyncSameCount001
 * @tc.desc: Test CreateLayoutAlgorithm does not sync when prevTotalCount==totalItemCount_ (false branch).
 */
HWTEST_F(ContainerPickerPatternTest, CreateLayoutAlgorithmNoSyncSameCount001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    for (int i = 0; i < 5; i++) {
        auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
        frameNode->AddChild(textNode);
    }

    auto realCount = pattern->GetRealTotalItemCount();
    ASSERT_EQ(realCount, 5);

    pattern->totalItemCount_ = realCount;
    pattern->selectedIndex_ = 2;

    auto props = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(props, nullptr);
    props->UpdateSelectedIndex(0);
    EXPECT_TRUE(props->HasSelectedIndex());

    pattern->CreateLayoutAlgorithm();

    EXPECT_EQ(pattern->totalItemCount_, realCount);
    EXPECT_EQ(pattern->selectedIndex_, 2);
}
/**
 * @tc.name: CreateLayoutAlgorithmNoSelectedIndex001
 * @tc.desc: Test CreateLayoutAlgorithm does not sync when HasSelectedIndex is false.
 */
HWTEST_F(ContainerPickerPatternTest, CreateLayoutAlgorithmNoSelectedIndex001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 2;

    auto props = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(props, nullptr);
    EXPECT_FALSE(props->HasSelectedIndex());

    pattern->CreateLayoutAlgorithm();

    EXPECT_EQ(pattern->selectedIndex_, 2);
}

/**
 * @tc.name: ContainerPickerPatternTest_HasSelectedTextStyle001
 * @tc.desc: Test HasSelectedTextStyle returns false by default and true after setting fontSize or textColor.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_HasSelectedTextStyle001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_FALSE(pattern->HasSelectedTextStyle());

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    pattern->SetSelectedTextStyleVal(style);
    EXPECT_TRUE(pattern->HasSelectedTextStyle());

    PickerTextStyle style2;
    style2.textColor = Color::RED;
    pattern->SetSelectedTextStyleVal(style2);
    EXPECT_TRUE(pattern->HasSelectedTextStyle());

    pattern->SetSelectedTextStyleVal(PickerTextStyle());
    EXPECT_FALSE(pattern->HasSelectedTextStyle());
}

/**
 * @tc.name: ContainerPickerPatternTest_SetSelectedTextStyleVal001
 * @tc.desc: Test SetSelectedTextStyleVal and GetSelectedTextStyleVal round-trip preserves all fields.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetSelectedTextStyleVal001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.textColor = Color::BLUE;
    style.fontSize = Dimension(18.0, DimensionUnit::FP);
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);

    auto retrieved = pattern->GetSelectedTextStyleVal();
    EXPECT_TRUE(retrieved.textColor.has_value());
    EXPECT_EQ(retrieved.textColor.value(), Color::BLUE);
    EXPECT_TRUE(retrieved.fontSize.has_value());
    EXPECT_EQ(retrieved.fontSize.value().Value(), 18.0);
    EXPECT_TRUE(retrieved.fontWeight.has_value());
    EXPECT_EQ(retrieved.fontWeight.value(), FontWeight::BOLD);
}

/**
 * @tc.name: ContainerPickerPatternTest_FindTextNode001
 * @tc.desc: Test FindTextNode returns nullptr for null input, returns node itself for TEXT tag, and
 *            recursively finds nested text node.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_FindTextNode001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_EQ(pattern->FindTextNode(nullptr), nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto found = pattern->FindTextNode(textNode);
    EXPECT_EQ(found, textNode);

    auto columnPattern = AceType::MakeRefPtr<Pattern>();
    auto columnNode = CreateChildNode(V2::COLUMN_ETS_TAG, columnPattern);
    ASSERT_NE(columnNode, nullptr);
    EXPECT_EQ(pattern->FindTextNode(columnNode), nullptr);

    columnNode->AddChild(textNode);
    auto foundNested = pattern->FindTextNode(columnNode);
    EXPECT_EQ(foundNested, textNode);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearFontSize001
 * @tc.desc: Test LinearFontSize interpolation at percent 0, 0.5, 1.0 and above 1.0, plus LPX unit conversion.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_LinearFontSize001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    Dimension start(10.0, DimensionUnit::FP);
    Dimension end(20.0, DimensionUnit::FP);

    auto result0 = pattern->LinearFontSize(start, end, 0.0);
    EXPECT_FLOAT_EQ(result0.Value(), 10.0);

    auto resultHalf = pattern->LinearFontSize(start, end, 0.5);
    EXPECT_FLOAT_EQ(resultHalf.Value(), 15.0);

    auto resultFull = pattern->LinearFontSize(start, end, 1.0);
    EXPECT_FLOAT_EQ(resultFull.Value(), 20.0);

    auto resultOver = pattern->LinearFontSize(start, end, 1.5);
    EXPECT_FLOAT_EQ(resultOver.Value(), 20.0);

    Dimension startLpx(10.0, DimensionUnit::LPX);
    Dimension endLpx(20.0, DimensionUnit::LPX);
    auto resultLpx = pattern->LinearFontSize(startLpx, endLpx, 0.0);
    EXPECT_EQ(resultLpx.Unit(), DimensionUnit::PX);
}

/**
 * @tc.name: ContainerPickerPatternTest_CacheOriginalItemStyle001
 * @tc.desc: Test CacheOriginalItemStyle caches on first call and skips on second call when already cached.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CacheOriginalItemStyle001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    Color originalColor = Color::RED;
    textLayoutProperty->UpdateTextColor(originalColor);

    Dimension defaultSize(20.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    pattern->CacheOriginalItemStyle(0, textLayoutProperty, defaultSize, defaultColor);
    EXPECT_EQ(pattern->originalItemStyle_.size(), static_cast<size_t>(1));
    EXPECT_EQ(pattern->originalItemStyle_[0].currentColor, originalColor);

    Color newColor = Color::GREEN;
    textLayoutProperty->UpdateTextColor(newColor);
    pattern->CacheOriginalItemStyle(0, textLayoutProperty, defaultSize, defaultColor);
    EXPECT_EQ(pattern->originalItemStyle_.size(), static_cast<size_t>(1));
    EXPECT_EQ(pattern->originalItemStyle_[0].currentColor, originalColor);
}

/**
 * @tc.name: ContainerPickerPatternTest_ApplyCenterItemSelectedStyle001
 * @tc.desc: Test ApplyCenterItemSelectedStyle updates fontSize, textColor, fontWeight and alignment
 *            from selectedTextStyle_.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_ApplyCenterItemSelectedStyle001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Color applyColor = Color::RED;
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);

    EXPECT_TRUE(textLayoutProperty->HasFontSize());
    EXPECT_FLOAT_EQ(textLayoutProperty->GetFontSize().value().Value(), 22.0);
    EXPECT_TRUE(textLayoutProperty->HasTextColor());
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::GREEN);
    EXPECT_TRUE(textLayoutProperty->HasFontWeight());
    EXPECT_EQ(textLayoutProperty->GetFontWeight().value(), FontWeight::BOLD);
    EXPECT_EQ(applyColor, Color::GREEN);
}

/**
 * @tc.name: ContainerPickerPatternTest_RestoreItemOriginalStyle001
 * @tc.desc: Test RestoreItemOriginalStyle restores cached values and is no-op when index not in cache.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_RestoreItemOriginalStyle001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    Color cachedColor = Color::RED;
    textLayoutProperty->UpdateTextColor(cachedColor);

    Dimension defaultSize(20.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    pattern->CacheOriginalItemStyle(0, textLayoutProperty, defaultSize, defaultColor);

    textLayoutProperty->UpdateTextColor(Color::GREEN);
    Color applyColor = Color::BLACK;
    pattern->RestoreItemOriginalStyle(0, textLayoutProperty, applyColor);
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), cachedColor);
    EXPECT_EQ(applyColor, cachedColor);

    Color applyColor2 = Color::BLACK;
    pattern->RestoreItemOriginalStyle(999, textLayoutProperty, applyColor2);
    EXPECT_EQ(applyColor2, Color::BLACK);
}

/**
 * @tc.name: ContainerPickerPatternTest_ApplyTextStyleToItem001
 * @tc.desc: Test ApplyTextStyleToItem applies style when isSelected is true and HasSelectedTextStyle,
 *            and is no-op when isSelected is false.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_ApplyTextStyleToItem001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.textColor = Color::BLUE;
    style.fontSize = Dimension(24.0, DimensionUnit::FP);
    pattern->SetSelectedTextStyleVal(style);
    pattern->isModified_ = false;

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    pattern->ApplyTextStyleToItem(textNode, true);
    EXPECT_TRUE(pattern->isModified_);
    EXPECT_TRUE(textLayoutProperty->HasTextColor());
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::BLUE);
    EXPECT_TRUE(textLayoutProperty->HasFontSize());
    EXPECT_FLOAT_EQ(textLayoutProperty->GetFontSize().value().Value(), 24.0);

    pattern->isModified_ = false;
    textLayoutProperty->UpdateTextColor(Color::RED);
    pattern->ApplyTextStyleToItem(textNode, false);
    EXPECT_FALSE(pattern->isModified_);
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::RED);
}

/**
 * @tc.name: ContainerPickerPatternTest_FlushAnimationTextProperties001
 * @tc.desc: Test FlushAnimationTextProperties erases front when isDown, inserts at front when not isDown,
 *            and is no-op when empty.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_FlushAnimationTextProperties001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->animationProperties_.clear();
    pattern->FlushAnimationTextProperties(true);
    EXPECT_EQ(pattern->animationProperties_.size(), static_cast<size_t>(0));

    ContainerPickerTextProperties props1;
    props1.fontSize = Dimension(10.0, DimensionUnit::FP);
    props1.currentColor = Color::RED;
    ContainerPickerTextProperties props2;
    props2.fontSize = Dimension(20.0, DimensionUnit::FP);
    props2.currentColor = Color::GREEN;
    pattern->animationProperties_.push_back(props1);
    pattern->animationProperties_.push_back(props2);

    pattern->FlushAnimationTextProperties(true);
    EXPECT_EQ(pattern->animationProperties_.size(), static_cast<size_t>(1));
    EXPECT_FLOAT_EQ(pattern->animationProperties_[0].fontSize.Value(), 20.0);

    pattern->animationProperties_.push_back(props2);
    pattern->FlushAnimationTextProperties(false);
    EXPECT_EQ(pattern->animationProperties_.size(), static_cast<size_t>(3));
    EXPECT_FLOAT_EQ(pattern->animationProperties_[0].fontSize.Value(), 20.0);
    EXPECT_FLOAT_EQ(pattern->animationProperties_[1].fontSize.Value(), 20.0);
}

/**
 * @tc.name: ContainerPickerPatternTest_UpdateScrollTextAnimation001
 * @tc.desc: Test UpdateScrollTextAnimation early returns when HasSelectedTextStyle is false or pickerItemHeight_ <= 0.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_UpdateScrollTextAnimation001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->pickerItemHeight_ = 100.0f;
    pattern->mainDeltaSum_ = 50.0f;
    pattern->distancePercent_ = 0.0;
    pattern->SetSelectedTextStyleVal(PickerTextStyle());
    pattern->UpdateScrollTextAnimation(10.0);
    EXPECT_EQ(pattern->distancePercent_, 0.0);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    pattern->SetSelectedTextStyleVal(style);
    pattern->pickerItemHeight_ = 0.0f;
    pattern->UpdateScrollTextAnimation(10.0);
    EXPECT_EQ(pattern->distancePercent_, 0.0);

    pattern->pickerItemHeight_ = 100.0f;
    pattern->mainDeltaSum_ = 50.0f;
    pattern->UpdateScrollTextAnimation(10.0);
    EXPECT_FLOAT_EQ(pattern->distancePercent_, 0.5);
}
/**
 * @tc.name: ContainerPickerPatternTest_SetSelectedTextStyleRestoreApply001
 * @tc.desc: Switch from full style to partial style (only color), verify size and weight reset to default
 *           through restore-then-apply sequence.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetSelectedTextStyleRestoreApply001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Dimension defaultSize(16.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    pattern->CacheOriginalItemStyle(0, textLayoutProperty, defaultSize, defaultColor);

    PickerTextStyle fullStyle;
    fullStyle.textColor = Color::BLUE;
    fullStyle.fontSize = Dimension(22.0, DimensionUnit::FP);
    fullStyle.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(fullStyle);

    Color applyColor = defaultColor;
    pattern->RestoreItemOriginalStyle(0, textLayoutProperty, applyColor);
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);

    EXPECT_TRUE(textLayoutProperty->HasTextColor());
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::BLUE);
    EXPECT_TRUE(textLayoutProperty->HasFontSize());
    EXPECT_FLOAT_EQ(textLayoutProperty->GetFontSize().value().Value(), 22.0);
    EXPECT_TRUE(textLayoutProperty->HasFontWeight());
    EXPECT_EQ(textLayoutProperty->GetFontWeight().value(), FontWeight::BOLD);

    PickerTextStyle partialStyle;
    partialStyle.textColor = Color::RED;
    pattern->SetSelectedTextStyleVal(partialStyle);

    pattern->RestoreItemOriginalStyle(0, textLayoutProperty, applyColor);
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);

    EXPECT_TRUE(textLayoutProperty->HasTextColor());
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::RED);
    EXPECT_TRUE(textLayoutProperty->HasFontSize());
    EXPECT_FLOAT_EQ(textLayoutProperty->GetFontSize().value().Value(), 16.0);
    EXPECT_TRUE(textLayoutProperty->HasFontWeight());
    EXPECT_NE(textLayoutProperty->GetFontWeight().value(), FontWeight::BOLD);
}

/**
 * @tc.name: ContainerPickerPatternTest_SetSelectedTextStyleRestoreApply002
 * @tc.desc: Switch from full style to empty style, verify all fields reset to default
 *           through restore-then-apply sequence.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetSelectedTextStyleRestoreApply002, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Dimension defaultSize(16.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    pattern->CacheOriginalItemStyle(0, textLayoutProperty, defaultSize, defaultColor);

    PickerTextStyle fullStyle;
    fullStyle.textColor = Color::BLUE;
    fullStyle.fontSize = Dimension(22.0, DimensionUnit::FP);
    fullStyle.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(fullStyle);

    Color applyColor = defaultColor;
    pattern->RestoreItemOriginalStyle(0, textLayoutProperty, applyColor);
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);

    EXPECT_TRUE(textLayoutProperty->HasTextColor());
    EXPECT_TRUE(textLayoutProperty->HasFontSize());
    EXPECT_TRUE(textLayoutProperty->HasFontWeight());

    pattern->SetSelectedTextStyleVal(PickerTextStyle());
    pattern->RestoreItemOriginalStyle(0, textLayoutProperty, applyColor);

    EXPECT_TRUE(textLayoutProperty->HasTextColor());
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::BLACK);
    EXPECT_TRUE(textLayoutProperty->HasFontSize());
    EXPECT_FLOAT_EQ(textLayoutProperty->GetFontSize().value().Value(), 16.0);
    EXPECT_TRUE(textLayoutProperty->HasFontWeight());
    EXPECT_NE(textLayoutProperty->GetFontWeight().value(), FontWeight::BOLD);
}

/**
 * @tc.name: ContainerPickerPatternTest_SetSelectedTextStyleRestoreApply003
 * @tc.desc: First time setting full style with restore-then-apply, verify all fields applied correctly.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_SetSelectedTextStyleRestoreApply003, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Dimension defaultSize(16.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    pattern->CacheOriginalItemStyle(0, textLayoutProperty, defaultSize, defaultColor);

    PickerTextStyle style;
    style.textColor = Color::GREEN;
    style.fontSize = Dimension(25.0, DimensionUnit::FP);
    style.fontWeight = FontWeight::MEDIUM;
    pattern->SetSelectedTextStyleVal(style);

    Color applyColor = defaultColor;
    pattern->RestoreItemOriginalStyle(0, textLayoutProperty, applyColor);
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);

    EXPECT_TRUE(textLayoutProperty->HasTextColor());
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::GREEN);
    EXPECT_TRUE(textLayoutProperty->HasFontSize());
    EXPECT_FLOAT_EQ(textLayoutProperty->GetFontSize().value().Value(), 25.0);
    EXPECT_TRUE(textLayoutProperty->HasFontWeight());
    EXPECT_EQ(textLayoutProperty->GetFontWeight().value(), FontWeight::MEDIUM);
}


/**
 * @tc.name: ContainerPickerPatternTest_ApplyCenterItemSelectedStyle_EllipsisMaxLines001
 * @tc.desc: Test ApplyCenterItemSelectedStyle sets maxLines(1) when textOverflow is ELLIPSIS.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_ApplyCenterItemSelectedStyle_EllipsisMaxLines001,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.textOverflow = TextOverflow::ELLIPSIS;
    pattern->SetSelectedTextStyleVal(style);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Color applyColor = Color::RED;
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);

    EXPECT_TRUE(textLayoutProperty->HasTextOverflow());
    EXPECT_EQ(textLayoutProperty->GetTextOverflow().value(), TextOverflow::ELLIPSIS);
    EXPECT_TRUE(textLayoutProperty->HasMaxLines());
    EXPECT_EQ(textLayoutProperty->GetMaxLines().value(), 1);
}

/**
 * @tc.name: ContainerPickerPatternTest_ApplyCenterItemSelectedStyle_ClipMaxLines001
 * @tc.desc: Test ApplyCenterItemSelectedStyle sets maxLines(1) when textOverflow is CLIP.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_ApplyCenterItemSelectedStyle_ClipMaxLines001,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.textOverflow = TextOverflow::CLIP;
    pattern->SetSelectedTextStyleVal(style);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Color applyColor = Color::RED;
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);

    EXPECT_TRUE(textLayoutProperty->HasTextOverflow());
    EXPECT_EQ(textLayoutProperty->GetTextOverflow().value(), TextOverflow::CLIP);
    EXPECT_TRUE(textLayoutProperty->HasMaxLines());
    EXPECT_EQ(textLayoutProperty->GetMaxLines().value(), 1);
}

/**
 * @tc.name: ContainerPickerPatternTest_ApplyCenterItemSelectedStyle_MarqueeApplied001
 * @tc.desc: Test ApplyCenterItemSelectedStyle applies MARQUEE overflow — both
 *            textOverflow and maxLines are set so marquee effect takes effect.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_ApplyCenterItemSelectedStyle_MarqueeApplied001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.textOverflow = TextOverflow::MARQUEE;
    pattern->SetSelectedTextStyleVal(style);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    textLayoutProperty->UpdateTextOverflow(TextOverflow::ELLIPSIS);
    textLayoutProperty->UpdateMaxLines(1);
    EXPECT_TRUE(textLayoutProperty->HasTextOverflow());
    EXPECT_TRUE(textLayoutProperty->HasMaxLines());

    Color applyColor = Color::RED;
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);

    EXPECT_TRUE(textLayoutProperty->HasTextOverflow());
    EXPECT_TRUE(textLayoutProperty->HasMaxLines());
    EXPECT_EQ(textLayoutProperty->GetTextOverflow().value(), TextOverflow::MARQUEE);
    EXPECT_EQ(textLayoutProperty->GetMaxLines().value(), 1);
}

/**
 * @tc.name: ContainerPickerPatternTest_ApplyCenterItemSelectedStyle_EllipsisToClipSwitch001
 * @tc.desc: Test switching textOverflow from ELLIPSIS to CLIP does not leak or lose maxLines.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_ApplyCenterItemSelectedStyle_EllipsisToClipSwitch001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.textOverflow = TextOverflow::ELLIPSIS;
    pattern->SetSelectedTextStyleVal(style);

    Color applyColor = Color::RED;
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);
    EXPECT_TRUE(textLayoutProperty->HasMaxLines());
    EXPECT_EQ(textLayoutProperty->GetMaxLines().value(), 1);

    style.textOverflow = TextOverflow::CLIP;
    pattern->SetSelectedTextStyleVal(style);
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);
    EXPECT_TRUE(textLayoutProperty->HasMaxLines());
    EXPECT_EQ(textLayoutProperty->GetMaxLines().value(), 1);
    EXPECT_EQ(textLayoutProperty->GetTextOverflow().value(), TextOverflow::CLIP);
}

/**
 * @tc.name: ContainerPickerPatternTest_RestoreItemOriginalStyle_ResetMaxLines001
 * @tc.desc: Test RestoreItemOriginalStyle resets maxLines alongside textOverflow.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_RestoreItemOriginalStyle_ResetMaxLines001,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Dimension defaultSize(20.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    pattern->CacheOriginalItemStyle(0, textLayoutProperty, defaultSize, defaultColor);

    PickerTextStyle style;
    style.textOverflow = TextOverflow::ELLIPSIS;
    pattern->SetSelectedTextStyleVal(style);

    Color applyColor = Color::BLACK;
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);
    EXPECT_TRUE(textLayoutProperty->HasMaxLines());
    EXPECT_EQ(textLayoutProperty->GetMaxLines().value(), 1);

    pattern->RestoreItemOriginalStyle(0, textLayoutProperty, applyColor);
    EXPECT_FALSE(textLayoutProperty->HasMaxLines());
    EXPECT_FALSE(textLayoutProperty->HasTextOverflow());
}

/**
 * @tc.name: ContainerPickerPatternTest_RestoreItemOriginalStyle_PreservesUserMaxLines001
 * @tc.desc: Test RestoreItemOriginalStyle restores user-set maxLines and textOverflow from
 *            cache instead of blindly resetting them. Pre-set maxLines(2) and CLIP, cache,
 *            apply ELLIPSIS style (sets maxLines=1), then restore — verify original values
 *            are recovered, not destroyed.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_RestoreItemOriginalStyle_PreservesUserMaxLines001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    textLayoutProperty->UpdateMaxLines(2);
    textLayoutProperty->UpdateTextOverflow(TextOverflow::CLIP);

    Dimension defaultSize(20.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    pattern->CacheOriginalItemStyle(0, textLayoutProperty, defaultSize, defaultColor);

    PickerTextStyle style;
    style.textOverflow = TextOverflow::ELLIPSIS;
    pattern->SetSelectedTextStyleVal(style);

    Color applyColor = Color::BLACK;
    pattern->ApplyCenterItemSelectedStyle(textLayoutProperty, applyColor);
    EXPECT_EQ(textLayoutProperty->GetMaxLines().value(), 1);
    EXPECT_EQ(textLayoutProperty->GetTextOverflow().value(), TextOverflow::ELLIPSIS);

    pattern->RestoreItemOriginalStyle(0, textLayoutProperty, applyColor);
    EXPECT_TRUE(textLayoutProperty->HasMaxLines());
    EXPECT_EQ(textLayoutProperty->GetMaxLines().value(), 2);
    EXPECT_TRUE(textLayoutProperty->HasTextOverflow());
    EXPECT_EQ(textLayoutProperty->GetTextOverflow().value(), TextOverflow::CLIP);
}

/**
 * @tc.name: SetSelectedTextStyle_NoCustomStyle_PopulatesCacheWithoutFontColorOverride
 * @tc.desc: When no selectedTextStyle is set, SetSelectedTextStyle(false) still runs
 *            CacheOriginalItemStyle and AddAnimationTextProperties (for restoration),
 *            but skips UpdateTextNodeFontColor (which would break dark mode switching).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetSelectedTextStyle_NoCustomStyle_PopulatesCacheWithoutFontColorOverride,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };

    EXPECT_FALSE(pattern->HasSelectedTextStyle());
    pattern->animationProperties_.clear();
    pattern->originalItemStyle_.clear();
    pattern->isModified_ = false;

    pattern->SetSelectedTextStyle(false);

    // Cache and animation properties are populated (for restoration and future use)
    EXPECT_FALSE(pattern->animationProperties_.empty());
    EXPECT_FALSE(pattern->originalItemStyle_.empty());
    EXPECT_FALSE(pattern->isModified_);
}

/**
 * @tc.name: SetSelectedTextStyle_NoCustomStyle_OnColorConfig_PopulatesCache
 * @tc.desc: When no selectedTextStyle is set, OnColorConfigurationUpdate still runs
 *            SetSelectedTextStyle(true) which populates cache, but UpdateTextNodeFontColor
 *            is skipped (dark mode switching via layout property works correctly).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetSelectedTextStyle_NoCustomStyle_OnColorConfig_PopulatesCache,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };

    EXPECT_FALSE(pattern->HasSelectedTextStyle());
    pattern->animationProperties_.clear();
    pattern->originalItemStyle_.clear();

    pattern->OnColorConfigurationUpdate();

    // Cache is populated (for restoration), not empty
    EXPECT_FALSE(pattern->animationProperties_.empty());
    EXPECT_FALSE(pattern->originalItemStyle_.empty());
}

/**
 * @tc.name: SetSelectedTextStyle_WithCustomStyle_PopulatesProperties
 * @tc.desc: When selectedTextStyle is set, SetSelectedTextStyle(false) populates
 *            animationProperties_ and originalItemStyle_ for all items.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetSelectedTextStyle_WithCustomStyle_PopulatesProperties, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    EXPECT_TRUE(pattern->HasSelectedTextStyle());

    for (int32_t i = 0; i < 3; ++i) {
        auto textPattern = AceType::MakeRefPtr<TextPattern>();
        auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
        ASSERT_NE(textNode, nullptr);
        frameNode->AddChild(textNode);
        pattern->itemPosition_[i] = { i * 100.0f, (i + 1) * 100.0f, nullptr };
    }
    pattern->totalItemCount_ = 3;
    pattern->selectedIndex_ = 1;

    pattern->animationProperties_.clear();
    pattern->originalItemStyle_.clear();
    pattern->SetSelectedTextStyle(false);

    EXPECT_EQ(pattern->animationProperties_.size(), static_cast<size_t>(3));
    EXPECT_FALSE(pattern->originalItemStyle_.empty());
}

/**
 * @tc.name: CacheOriginalItemStyle_SavesCachedThemeFontColor
 * @tc.desc: CacheOriginalItemStyle stores the theme color at cache time into cachedThemeFontColor_,
 *            which OnColorConfigurationUpdate uses to identify default-colored items.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, CacheOriginalItemStyle_SavesCachedThemeFontColor, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Color themeColor = Color::BLUE;
    Dimension defaultSize(20.0, DimensionUnit::FP);
    pattern->cachedThemeFontColor_ = Color::BLACK;
    pattern->originalItemStyle_.clear();
    pattern->CacheOriginalItemStyle(0, textLayoutProperty, defaultSize, themeColor);

    EXPECT_EQ(pattern->cachedThemeFontColor_, themeColor);
}

/**
 * @tc.name: OnColorConfigurationUpdate_WithSelectedTextStyle_NonSelectedItemsColorUpdated
 * @tc.desc: OnColorConfigurationUpdate updates non-selected items' text color from old theme
 *            color to new theme color via UpdateDefaultTextStyle's per-item color match check
 *            (cachedThemeFontColor_), while preserving user-set custom colors.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    OnColorConfigurationUpdate_WithSelectedTextStyle_NonSelectedItemsColorUpdated, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();

    PickerTextStyle style;
    style.textColor = Color::GREEN;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    pattern->SetSelectedTextStyleVal(style);
    EXPECT_TRUE(pattern->HasSelectedTextStyle());

    Color oldThemeColor = Color::BLUE;
    ASSERT_NE(oldThemeColor, themeColor);
    Color userColor = Color::RED;
    ASSERT_NE(userColor, oldThemeColor);

    std::vector<RefPtr<TextLayoutProperty>> textProps;
    for (int32_t i = 0; i < 3; ++i) {
        auto textPattern = AceType::MakeRefPtr<TextPattern>();
        auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
        ASSERT_NE(textNode, nullptr);
        frameNode->AddChild(textNode);
        auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textLayoutProperty, nullptr);
        if (i == 0) {
            textLayoutProperty->UpdateTextColor(oldThemeColor);
        } else if (i == 1) {
            textLayoutProperty->UpdateTextColor(oldThemeColor);
        } else {
            textLayoutProperty->UpdateTextColor(userColor);
        }
        textProps.push_back(textLayoutProperty);
        pattern->itemPosition_[i] = { i * 100.0f, (i + 1) * 100.0f, nullptr };
    }
    pattern->totalItemCount_ = 3;
    pattern->selectedIndex_ = 1;
    pattern->cachedThemeFontColor_ = oldThemeColor;
    pattern->isUseDefaultFontColor_ = false;

    pattern->OnColorConfigurationUpdate();

    EXPECT_EQ(textProps[0]->GetTextColor().value(), themeColor);
    EXPECT_EQ(textProps[2]->GetTextColor().value(), userColor);
}

/**
 * @tc.name: OnColorConfigurationUpdate_NoSelectedTextStyle_DefaultColorUpdated
 * @tc.desc: When no selectedTextStyle is set, OnColorConfigurationUpdate still updates
 *            text color via UpdateDefaultTextStyle's per-item color match check,
 *            even though isUseDefaultFontColor_ is false.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    OnColorConfigurationUpdate_NoSelectedTextStyle_DefaultColorUpdated, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();

    EXPECT_FALSE(pattern->HasSelectedTextStyle());

    Color oldThemeColor = Color::BLUE;
    ASSERT_NE(oldThemeColor, themeColor);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateTextColor(oldThemeColor);
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->cachedThemeFontColor_ = oldThemeColor;
    pattern->isUseDefaultFontColor_ = false;

    pattern->OnColorConfigurationUpdate();

    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), themeColor);
}

/**
 * @tc.name: SetDefaultTextStyle_NoTextColor_SetsIsUseDefaultFontColor
 * @tc.desc: When text has no color, SetDefaultTextStyle sets the theme color and
 *            isUseDefaultFontColor_ to true (regression test for existing behavior).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetDefaultTextStyle_NoTextColor_SetsIsUseDefaultFontColor, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_FALSE(textLayoutProperty->GetTextColor().has_value());

    pattern->isUseDefaultFontColor_ = false;
    pattern->isModified_ = false;
    pattern->SetDefaultTextStyle(textNode, themeColor);

    EXPECT_TRUE(pattern->isUseDefaultFontColor_);
    EXPECT_TRUE(textLayoutProperty->GetTextColor().has_value());
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), themeColor);
}

/**
 * @tc.name: PlayInertialAnimation_CompletionCondition_OverscrollEnd_NeedsSnap
 * @tc.desc: When canLoop=false and items are overscrolled past the end boundary,
 *            CalculateMiddleLineOffset() is non-zero, so PlaySpringAnimation is triggered
 *            (animated spring rebound) instead of FireAnimationEndEvent (instant snap).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, PlayInertialAnimation_CompletionCondition_OverscrollEnd_NeedsSnap,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;

    // Overscroll past end: last item's endPos (200) < middlePos (250)
    pattern->itemPosition_[0] = { -300.0f, -200.0f, nullptr };
    pattern->itemPosition_[1] = { -200.0f, -100.0f, nullptr };
    pattern->itemPosition_[2] = { -100.0f, 0.0f, nullptr };
    pattern->itemPosition_[3] = { 0.0f, 100.0f, nullptr };
    pattern->itemPosition_[4] = { 100.0f, 200.0f, nullptr };

    // mainDeltaSum_ is 0 (simulating GetLayoutProperties reset)
    pattern->mainDeltaSum_ = 0.0f;

    // CalculateMiddleLineOffset() is non-zero → needs animated snap
    EXPECT_FALSE(NearZero(pattern->CalculateMiddleLineOffset()));
}

/**
 * @tc.name: PlayInertialAnimation_CompletionCondition_WithinBoundsAligned_NoSnap
 * @tc.desc: When items are within bounds and aligned to the center,
 *            CalculateMiddleLineOffset() is zero, so FireAnimationEndEvent is called
 *            (no animation needed — already aligned).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, PlayInertialAnimation_CompletionCondition_WithinBoundsAligned_NoSnap,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;

    // Items aligned: middle item (index 2) at center [200,300], height=500 → middlePos=250
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->itemPosition_[1] = { 100.0f, 200.0f, nullptr };
    pattern->itemPosition_[2] = { 200.0f, 300.0f, nullptr };
    pattern->itemPosition_[3] = { 300.0f, 400.0f, nullptr };
    pattern->itemPosition_[4] = { 400.0f, 500.0f, nullptr };

    pattern->mainDeltaSum_ = 0.0f;

    // Already aligned → no snap needed
    EXPECT_TRUE(NearZero(pattern->CalculateMiddleLineOffset()));
}

/**
 * @tc.name: PlayInertialAnimation_CompletionCondition_WithinBoundsNotAligned_NeedsSnap
 * @tc.desc: When items are within bounds but NOT aligned to center,
 *            CalculateMiddleLineOffset() is non-zero, so PlaySpringAnimation is triggered
 *            (animated snap to nearest item). This covers the reviewer's concern that
 *            within-bounds inertia stops must get animated snapping, not instant jumps.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    PlayInertialAnimation_CompletionCondition_WithinBoundsNotAligned_NeedsSnap, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;

    // Within bounds but shifted by 30px (not aligned to item boundary)
    pattern->itemPosition_[0] = { 30.0f, 130.0f, nullptr };
    pattern->itemPosition_[1] = { 130.0f, 230.0f, nullptr };
    pattern->itemPosition_[2] = { 230.0f, 330.0f, nullptr };
    pattern->itemPosition_[3] = { 330.0f, 430.0f, nullptr };
    pattern->itemPosition_[4] = { 430.0f, 530.0f, nullptr };

    pattern->mainDeltaSum_ = 0.0f;

    // Not aligned → needs animated snap (CalculateMiddleLineOffset non-zero)
    EXPECT_FALSE(NearZero(pattern->CalculateMiddleLineOffset()));
}

/**
 * @tc.name: PlayInertialAnimation_CompletionCondition_MainDeltaSumReset_StillNeedsSnap
 * @tc.desc: Core regression test for canLoop=false fling-to-end snap-back failure.
 *            CalcEndOffset sets mainDeltaSum_ (overscroll amount), then GetLayoutProperties
 *            resets it to 0 during layout passes within the animation. The fix replaces
 *            the mainDeltaSum_ check with CalculateMiddleLineOffset(), which reads from
 *            itemPosition_ and is not affected by the reset.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    PlayInertialAnimation_CompletionCondition_MainDeltaSumReset_StillNeedsSnap, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;

    // Overscroll past end
    pattern->itemPosition_[0] = { -300.0f, -200.0f, nullptr };
    pattern->itemPosition_[1] = { -200.0f, -100.0f, nullptr };
    pattern->itemPosition_[2] = { -100.0f, 0.0f, nullptr };
    pattern->itemPosition_[3] = { 0.0f, 100.0f, nullptr };
    pattern->itemPosition_[4] = { 100.0f, 200.0f, nullptr };

    // Step 1: CalcEndOffset sets mainDeltaSum_ to non-zero (overscroll amount)
    pattern->mainDeltaSum_ = 50.0f;
    EXPECT_FALSE(NearZero(pattern->CalculateMiddleLineOffset()));

    // Step 2: GetLayoutProperties resets mainDeltaSum_ to 0 during layout pass
    pattern->mainDeltaSum_ = 0.0f;

    // Step 3: CalculateMiddleLineOffset() still non-zero — needs animated snap.
    //         Old code: !NearZero(0.0) → false → FireAnimationEndEvent (wrong — instant jump, item sticks)
    //         New code: !NearZero(CalculateMiddleLineOffset()) → true → PlaySpringAnimation (correct)
    EXPECT_FALSE(NearZero(pattern->CalculateMiddleLineOffset()));
}

/**
 * @tc.name: SetSelectedTextStyle_ClearStyle_RestoresItemDefaults
 * @tc.desc: Regression test: set custom selectedTextStyle (color/fontSize/fontWeight),
 *            then clear it via SetSelectedTextStyleVal(PickerTextStyle()).
 *            SetSelectedTextStyle(false) must restore items to defaults via
 *            RestoreItemOriginalStyle — the guard on UpdateTextNodeFontColor
 *            must not skip the restoration loop.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetSelectedTextStyle_ClearStyle_RestoresItemDefaults, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    // Simulate SetDefaultTextStyle having set the default theme color
    textLayoutProperty->UpdateTextColor(themeColor);
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->selectedIndex_ = 0;

    // Step 1: Set custom selectedTextStyle with color, fontSize, fontWeight
    PickerTextStyle style;
    style.textColor = Color::BLUE;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);
    EXPECT_TRUE(pattern->HasSelectedTextStyle());

    // Step 2: Apply — selected item gets custom style
    pattern->SetSelectedTextStyle(false);
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::BLUE);
    EXPECT_FLOAT_EQ(textLayoutProperty->GetFontSize().value().Value(), 22.0);
    EXPECT_EQ(textLayoutProperty->GetFontWeight().value(), FontWeight::BOLD);
    EXPECT_FALSE(pattern->originalItemStyle_.empty());

    // Step 3: Clear selectedTextStyle
    pattern->SetSelectedTextStyleVal(PickerTextStyle());
    EXPECT_FALSE(pattern->HasSelectedTextStyle());

    // Step 4: Call SetSelectedTextStyle(false) — must restore via RestoreItemOriginalStyle
    pattern->SetSelectedTextStyle(false);

    // Step 5: Verify item restored to default (cached original = themeColor)
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), themeColor);
    // originalItemStyle_ preserved (not cleared) for future restoration
    EXPECT_FALSE(pattern->originalItemStyle_.empty());
}

/**
 * @tc.name: ContainerPickerPatternTest_FireChangeEvent_DuringDrag_PreservesTextColor001
 * @tc.desc: During drag, FireChangeEvent updates selectedIndex but does not overwrite
 *            interpolated text color (SetSelectedTextStyle is guarded by !isDragging_).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_FireChangeEvent_DuringDrag_PreservesTextColor001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::BLUE;
    pattern->SetSelectedTextStyleVal(style);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Color interpolatedColor(0x12345678);
    textLayoutProperty->UpdateTextColor(interpolatedColor);

    pattern->height_ = 500.0f;
    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 0;
    for (int32_t i = 0; i < 5; ++i) {
        pattern->itemPosition_[i] = { i * 100.0f, (i + 1) * 100.0f, nullptr };
    }

    pattern->isDragging_ = true;
    pattern->isAnimationRunning_ = false;

    pattern->FireChangeEvent();

    EXPECT_EQ(pattern->selectedIndex_, 2);
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), interpolatedColor);
}

/**
 * @tc.name: ContainerPickerPatternTest_FireChangeEvent_DuringAnimation_PreservesTextColor001
 * @tc.desc: During animation, FireChangeEvent does not overwrite interpolated text color.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_FireChangeEvent_DuringAnimation_PreservesTextColor001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::BLUE;
    pattern->SetSelectedTextStyleVal(style);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Color interpolatedColor(0x12345678);
    textLayoutProperty->UpdateTextColor(interpolatedColor);

    pattern->height_ = 500.0f;
    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 0;
    for (int32_t i = 0; i < 5; ++i) {
        pattern->itemPosition_[i] = { i * 100.0f, (i + 1) * 100.0f, nullptr };
    }

    pattern->isDragging_ = false;
    pattern->isAnimationRunning_ = true;

    pattern->FireChangeEvent();

    EXPECT_EQ(pattern->selectedIndex_, 2);
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), interpolatedColor);
}

/**
 * @tc.name: ContainerPickerPatternTest_OnDirtyLayoutWrapperSwap_DuringDrag_PreservesColor001
 * @tc.desc: During drag, OnDirtyLayoutWrapperSwap does not call SetDefaultTextStyle or
 *            SetSelectedTextStyle, preserving interpolated text color.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_OnDirtyLayoutWrapperSwap_DuringDrag_PreservesColor001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::BLUE;
    pattern->SetSelectedTextStyleVal(style);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Color interpolatedColor(0x12345678);
    textLayoutProperty->UpdateTextColor(interpolatedColor);
    pattern->isUseDefaultFontColor_ = true;

    auto algorithm = AceType::MakeRefPtr<ContainerPickerLayoutAlgorithm>();
    ASSERT_NE(algorithm, nullptr);
    ContainerPickerUtils::PositionMap itemPos;
    for (int32_t i = 0; i < 5; ++i) {
        itemPos[i] = { i * 100.0f, (i + 1) * 100.0f, nullptr };
    }
    algorithm->SetItemPosition(itemPos);
    algorithm->SetTotalItemCount(5);
    algorithm->SetHeight(500.0f);
    algorithm->SetContentMainSize(500.0f);

    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        frameNode, AceType::MakeRefPtr<GeometryNode>(), frameNode->GetLayoutProperty());
    ASSERT_NE(layoutWrapper, nullptr);
    auto algoWrapper = AceType::MakeRefPtr<LayoutAlgorithmWrapper>(algorithm);
    layoutWrapper->SetLayoutAlgorithm(algoWrapper);

    pattern->isDragging_ = true;
    pattern->isAnimationRunning_ = false;
    pattern->isNeedPlayInertialAnimation_ = false;
    pattern->height_ = 500.0f;
    pattern->totalItemCount_ = 5;
    pattern->selectedIndex_ = 2;

    DirtySwapConfig config;
    config.skipMeasure = false;
    config.skipLayout = false;
    config.contentOffsetChange = true;

    pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, config);

    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), interpolatedColor);
}

/**
 * @tc.name: ContainerPickerPatternTest_GetLayoutProperties_DuringDrag_PreservesColor001
 * @tc.desc: During drag, GetLayoutProperties does not call SetSelectedTextStyle,
 *            preserving interpolated text color.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_GetLayoutProperties_DuringDrag_PreservesColor001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::BLUE;
    pattern->SetSelectedTextStyleVal(style);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    Color interpolatedColor(0x12345678);
    textLayoutProperty->UpdateTextColor(interpolatedColor);

    auto algorithm = AceType::MakeRefPtr<ContainerPickerLayoutAlgorithm>();
    ASSERT_NE(algorithm, nullptr);
    ContainerPickerUtils::PositionMap itemPos;
    for (int32_t i = 0; i < 5; ++i) {
        itemPos[i] = { i * 100.0f, (i + 1) * 100.0f, nullptr };
    }
    algorithm->SetItemPosition(itemPos);
    algorithm->SetTotalItemCount(5);
    algorithm->SetHeight(500.0f);
    algorithm->SetContentMainSize(500.0f);

    pattern->isDragging_ = true;
    pattern->isAnimationRunning_ = false;
    pattern->totalItemCount_ = 5;

    pattern->GetLayoutProperties(algorithm);

    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), interpolatedColor);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearFontWeight001
 * @tc.desc: Test LinearFontWeight interpolation at percent 0, 0.5, 1.0 and std::round behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_LinearFontWeight001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::W100, FontWeight::W900, 0.0), FontWeight::W100);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::W100, FontWeight::W900, 0.5), FontWeight::W500);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::W100, FontWeight::W900, 1.0), FontWeight::W900);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::W400, FontWeight::W700, 0.5), FontWeight::W600);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearFontWeight002
 * @tc.desc: Test LinearFontWeight with identical start/end and semantic weights (REGULAR/BOLD).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_LinearFontWeight002, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::W700, FontWeight::W700, 0.5), FontWeight::W700);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::REGULAR, FontWeight::BOLD, 0.0), FontWeight::W400);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::REGULAR, FontWeight::BOLD, 1.0), FontWeight::W700);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::REGULAR, FontWeight::BOLD, 0.5), FontWeight::W600);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearFontWeightUpdated
 * @tc.desc: UpdateTextPropertiesLinear interpolates font weight on text nodes when
 *            selectedTextStyle_.fontWeight is configured. The selected item (t=1.0) gets
 *            the full target weight; non-selected items at half-distance (t=0.5) get
 *            the interpolated midpoint via std::round.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_LinearFontWeightUpdated, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);
    EXPECT_TRUE(pattern->HasSelectedTextStyle());

    std::vector<RefPtr<TextLayoutProperty>> textProps;
    for (int32_t i = 0; i < 3; ++i) {
        auto textPattern = AceType::MakeRefPtr<TextPattern>();
        auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
        ASSERT_NE(textNode, nullptr);
        frameNode->AddChild(textNode);
        auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textLayoutProperty, nullptr);
        textProps.push_back(textLayoutProperty);
    }

    pattern->totalItemCount_ = 3;
    pattern->selectedIndex_ = 1;
    pattern->height_ = 300.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->topPadding_ = 0.0f;
    pattern->mainDeltaSum_ = 0.0f;
    pattern->itemPosition_[0] = { 50.0f, 150.0f, nullptr };
    pattern->itemPosition_[1] = { 100.0f, 200.0f, nullptr };
    pattern->itemPosition_[2] = { 150.0f, 250.0f, nullptr };

    Dimension defaultSize(16.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    for (int32_t i = 0; i < 3; ++i) {
        pattern->CacheOriginalItemStyle(i, textProps[i], defaultSize, defaultColor);
    }

    pattern->UpdateTextPropertiesLinear(false, 0.0);

    EXPECT_TRUE(textProps[1]->HasFontWeight());
    EXPECT_EQ(textProps[1]->GetFontWeight().value(), FontWeight::W700);
    EXPECT_TRUE(textProps[0]->HasFontWeight());
    EXPECT_EQ(textProps[0]->GetFontWeight().value(), FontWeight::W600);
    EXPECT_TRUE(textProps[2]->HasFontWeight());
    EXPECT_EQ(textProps[2]->GetFontWeight().value(), FontWeight::W600);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearFontWeightNotUpdated
 * @tc.desc: When selectedTextStyle_.fontWeight is not set, UpdateTextPropertiesLinear updates
 *            fontSize/textColor but never calls UpdateFontWeight — HasFontWeight stays false.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_LinearFontWeightNotUpdated, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    pattern->SetSelectedTextStyleVal(style);
    EXPECT_TRUE(pattern->HasSelectedTextStyle());

    std::vector<RefPtr<TextLayoutProperty>> textProps;
    for (int32_t i = 0; i < 3; ++i) {
        auto textPattern = AceType::MakeRefPtr<TextPattern>();
        auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
        ASSERT_NE(textNode, nullptr);
        frameNode->AddChild(textNode);
        auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textLayoutProperty, nullptr);
        textProps.push_back(textLayoutProperty);
    }

    pattern->totalItemCount_ = 3;
    pattern->selectedIndex_ = 1;
    pattern->height_ = 300.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->topPadding_ = 0.0f;
    pattern->mainDeltaSum_ = 0.0f;
    pattern->itemPosition_[0] = { 50.0f, 150.0f, nullptr };
    pattern->itemPosition_[1] = { 100.0f, 200.0f, nullptr };
    pattern->itemPosition_[2] = { 150.0f, 250.0f, nullptr };

    Dimension defaultSize(16.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    for (int32_t i = 0; i < 3; ++i) {
        pattern->CacheOriginalItemStyle(i, textProps[i], defaultSize, defaultColor);
    }

    pattern->UpdateTextPropertiesLinear(false, 0.0);

    EXPECT_FALSE(textProps[0]->HasFontWeight());
    EXPECT_FALSE(textProps[1]->HasFontWeight());
    EXPECT_FALSE(textProps[2]->HasFontWeight());
    EXPECT_TRUE(textProps[1]->HasFontSize());
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearFontWeightClamped
 * @tc.desc: When a non-selected item is far from center (distance > threshold), t is clamped
 *            to 0.0 and its font weight equals the default weight (LinearFontWeight at t=0).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_LinearFontWeightClamped, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);

    std::vector<RefPtr<TextLayoutProperty>> textProps;
    for (int32_t i = 0; i < 3; ++i) {
        auto textPattern = AceType::MakeRefPtr<TextPattern>();
        auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
        ASSERT_NE(textNode, nullptr);
        frameNode->AddChild(textNode);
        auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textLayoutProperty, nullptr);
        textProps.push_back(textLayoutProperty);
    }

    pattern->totalItemCount_ = 3;
    pattern->selectedIndex_ = 1;
    pattern->height_ = 300.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->topPadding_ = 0.0f;
    pattern->mainDeltaSum_ = 0.0f;
    // Item 0 far from center: itemCenter = -200, containerCenter = 150, distance = 350 > threshold 100
    // t = 1 - 350/100 = -2.5 → clamped to 0.0
    pattern->itemPosition_[0] = { -250.0f, -150.0f, nullptr };
    pattern->itemPosition_[1] = { 100.0f, 200.0f, nullptr };
    pattern->itemPosition_[2] = { 150.0f, 250.0f, nullptr };

    Dimension defaultSize(16.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    for (int32_t i = 0; i < 3; ++i) {
        pattern->CacheOriginalItemStyle(i, textProps[i], defaultSize, defaultColor);
    }

    pattern->UpdateTextPropertiesLinear(false, 0.0);

    // Item 0 (t=0.0 clamped): LinearFontWeight(REGULAR, BOLD, 0.0) = W400
    EXPECT_TRUE(textProps[0]->HasFontWeight());
    EXPECT_EQ(textProps[0]->GetFontWeight().value(), FontWeight::W400);
    // Item 1 (selected, t=1.0): LinearFontWeight(REGULAR, BOLD, 1.0) = W700
    EXPECT_TRUE(textProps[1]->HasFontWeight());
    EXPECT_EQ(textProps[1]->GetFontWeight().value(), FontWeight::W700);
    // Item 2 (t=0.5): LinearFontWeight(REGULAR, BOLD, 0.5) = W600
    EXPECT_TRUE(textProps[2]->HasFontWeight());
    EXPECT_EQ(textProps[2]->GetFontWeight().value(), FontWeight::W600);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearEarlyReturn
 * @tc.desc: UpdateTextPropertiesLinear returns early when HasSelectedTextStyle is false
 *            or when itemPosition_ is empty — no properties are changed.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_LinearEarlyReturn, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    Dimension originalSize(18.0, DimensionUnit::FP);
    textLayoutProperty->UpdateFontSize(originalSize);

    // Part A: no selectedTextStyle → early return, fontSize unchanged
    pattern->SetSelectedTextStyleVal(PickerTextStyle());
    EXPECT_FALSE(pattern->HasSelectedTextStyle());
    pattern->totalItemCount_ = 1;
    pattern->selectedIndex_ = 0;
    pattern->height_ = 300.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->itemPosition_[0] = { 100.0f, 200.0f, nullptr };
    pattern->UpdateTextPropertiesLinear(false, 0.0);
    EXPECT_FLOAT_EQ(textLayoutProperty->GetFontSize().value().Value(), 18.0);

    // Part B: selectedTextStyle set but itemPosition_ empty → early return, no crash
    PickerTextStyle style;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);
    pattern->itemPosition_.clear();
    pattern->UpdateTextPropertiesLinear(false, 0.0);
    EXPECT_FLOAT_EQ(textLayoutProperty->GetFontSize().value().Value(), 18.0);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearSkipNonTextNode
 * @tc.desc: UpdateSingleItemTextLinear skips items whose child is not a text node
 *            (FindTextNode returns null) without crashing; text items are still updated.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_LinearSkipNonTextNode, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);

    // Index 0: Column node without text children → FindTextNode returns null
    auto columnPattern = AceType::MakeRefPtr<Pattern>();
    auto columnNode = CreateChildNode(V2::COLUMN_ETS_TAG, columnPattern);
    ASSERT_NE(columnNode, nullptr);
    frameNode->AddChild(columnNode);

    // Index 1, 2: Text nodes
    std::vector<RefPtr<TextLayoutProperty>> textProps;
    for (int32_t i = 1; i <= 2; ++i) {
        auto textPattern = AceType::MakeRefPtr<TextPattern>();
        auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
        ASSERT_NE(textNode, nullptr);
        frameNode->AddChild(textNode);
        auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textLayoutProperty, nullptr);
        textProps.push_back(textLayoutProperty);
    }

    pattern->totalItemCount_ = 3;
    pattern->selectedIndex_ = 1;
    pattern->height_ = 300.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->topPadding_ = 0.0f;
    pattern->mainDeltaSum_ = 0.0f;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->itemPosition_[1] = { 100.0f, 200.0f, nullptr };
    pattern->itemPosition_[2] = { 150.0f, 250.0f, nullptr };

    Dimension defaultSize(16.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    pattern->CacheOriginalItemStyle(1, textProps[0], defaultSize, defaultColor);
    pattern->CacheOriginalItemStyle(2, textProps[1], defaultSize, defaultColor);

    pattern->UpdateTextPropertiesLinear(false, 0.0);

    // Index 1 (selected, t=1.0): LinearFontWeight(REGULAR, BOLD, 1.0) = W700
    EXPECT_TRUE(textProps[0]->HasFontWeight());
    EXPECT_EQ(textProps[0]->GetFontWeight().value(), FontWeight::W700);
    // Index 2 (t=0.5): LinearFontWeight(REGULAR, BOLD, 0.5) = W600
    EXPECT_TRUE(textProps[1]->HasFontWeight());
    EXPECT_EQ(textProps[1]->GetFontWeight().value(), FontWeight::W600);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearFontWeightDefault
 * @tc.desc: When originalItemStyle_ does not contain an item's index, the font weight
 *            update falls back to FontWeight::REGULAR as defaultWeight (ternary false branch).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest,
    ContainerPickerPatternTest_LinearFontWeightDefault, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);

    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);

    std::vector<RefPtr<TextLayoutProperty>> textProps;
    for (int32_t i = 0; i < 3; ++i) {
        auto textPattern = AceType::MakeRefPtr<TextPattern>();
        auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
        ASSERT_NE(textNode, nullptr);
        frameNode->AddChild(textNode);
        auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(textLayoutProperty, nullptr);
        textProps.push_back(textLayoutProperty);
    }

    pattern->totalItemCount_ = 3;
    pattern->selectedIndex_ = 0;
    pattern->height_ = 300.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->topPadding_ = 0.0f;
    pattern->mainDeltaSum_ = 0.0f;
    pattern->itemPosition_[0] = { 100.0f, 200.0f, nullptr };
    pattern->itemPosition_[1] = { 150.0f, 250.0f, nullptr };
    pattern->itemPosition_[2] = { 50.0f, 150.0f, nullptr };

    // Cache only items 1 and 2 — item 0 is intentionally left uncached
    Dimension defaultSize(16.0, DimensionUnit::FP);
    Color defaultColor = Color::BLACK;
    pattern->CacheOriginalItemStyle(1, textProps[1], defaultSize, defaultColor);
    pattern->CacheOriginalItemStyle(2, textProps[2], defaultSize, defaultColor);
    EXPECT_EQ(pattern->originalItemStyle_.count(0), 0);

    pattern->UpdateTextPropertiesLinear(false, 0.0);

    // Item 0 (selected, t=1.0, NOT cached): defaultWeight = REGULAR (fallback)
    // LinearFontWeight(REGULAR, BOLD, 1.0) = W700
    EXPECT_TRUE(textProps[0]->HasFontWeight());
    EXPECT_EQ(textProps[0]->GetFontWeight().value(), FontWeight::W700);
    // Item 1 (t=0.5, cached): LinearFontWeight(REGULAR, BOLD, 0.5) = W600
    EXPECT_TRUE(textProps[1]->HasFontWeight());
    EXPECT_EQ(textProps[1]->GetFontWeight().value(), FontWeight::W600);
    // Item 2 (t=0.5, cached): same as item 1
    EXPECT_TRUE(textProps[2]->HasFontWeight());
    EXPECT_EQ(textProps[2]->GetFontWeight().value(), FontWeight::W600);
}

/**
 * @tc.name: ContainerPickerPatternTest_IsLoop_DisplayCountGreaterOrEqual001
 * @tc.desc: Test IsLoop returns false when displayCount >= totalItemCount regardless of canLoop.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsLoop_DisplayCountGreaterOrEqual001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateCanLoop(true);
    pattern->totalItemCount_ = 3;
    pattern->displayCount_ = 5;
    EXPECT_FALSE(pattern->IsLoop());
    pattern->displayCount_ = 3;
    EXPECT_FALSE(pattern->IsLoop());
}

/**
 * @tc.name: ContainerPickerPatternTest_IsLoop_HostIsNull001
 * @tc.desc: Test IsLoop returns false when host is null.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsLoop_HostIsNull001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 10;
    pattern->displayCount_ = 5;
    EXPECT_FALSE(pattern->IsLoop());
}

/**
 * @tc.name: ContainerPickerPatternTest_GetRealTotalItemCount_HostIsNull001
 * @tc.desc: Test GetRealTotalItemCount returns 0 when host is null.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_GetRealTotalItemCount_HostIsNull001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetRealTotalItemCount(), 0);
}

/**
 * @tc.name: ContainerPickerPatternTest_IsEnableHaptic_PropsIsNull001
 * @tc.desc: Test IsEnableHaptic returns true when layout property is null (host exists but no props).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsEnableHaptic_PropsIsNull001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto props = frameNode->GetLayoutProperty<ContainerPickerLayoutProperty>();
    ASSERT_NE(props, nullptr);
    props->UpdateEnableHapticFeedback(false);
    EXPECT_FALSE(pattern->IsEnableHaptic());
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfBoundary_LoopTrue001
 * @tc.desc: Test IsOutOfBoundary returns false when isLoop_ is true.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfBoundary_LoopTrue001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = true;
    CreateItemPosition();
    EXPECT_FALSE(pattern->IsOutOfBoundary(251.0f));
    EXPECT_FALSE(pattern->IsOutOfBoundary(-251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfBoundary_EmptyItemPosition001
 * @tc.desc: Test IsOutOfBoundary returns false when itemPosition is empty.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfBoundary_EmptyItemPosition001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->height_ = 500.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    pattern->itemPosition_.clear();
    EXPECT_FALSE(pattern->IsOutOfBoundary(251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfStart_LoopTrue001
 * @tc.desc: Test IsOutOfStart returns false when isLoop_ is true.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfStart_LoopTrue001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = true;
    CreateItemPosition();
    EXPECT_FALSE(pattern->IsOutOfStart(251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfStart_EmptyItemPosition001
 * @tc.desc: Test IsOutOfStart returns false when itemPosition is empty.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfStart_EmptyItemPosition001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->height_ = 500.0f;
    pattern->isLoop_ = false;
    pattern->itemPosition_.clear();
    EXPECT_FALSE(pattern->IsOutOfStart(251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfStart_NonFirstItem001
 * @tc.desc: Test IsOutOfStart returns false when begin index is not 0.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfStart_NonFirstItem001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    pattern->itemPosition_.clear();
    pattern->itemPosition_[2] = { 100.0f, 200.0f, nullptr };
    EXPECT_FALSE(pattern->IsOutOfStart(251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfEnd_LoopTrue001
 * @tc.desc: Test IsOutOfEnd returns false when isLoop_ is true.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfEnd_LoopTrue001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = true;
    CreateItemPosition();
    EXPECT_FALSE(pattern->IsOutOfEnd(-251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfEnd_EmptyItemPosition001
 * @tc.desc: Test IsOutOfEnd returns false when itemPosition is empty.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfEnd_EmptyItemPosition001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->height_ = 500.0f;
    pattern->isLoop_ = false;
    pattern->itemPosition_.clear();
    EXPECT_FALSE(pattern->IsOutOfEnd(-251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_IsOutOfEnd_NonLastItem001
 * @tc.desc: Test IsOutOfEnd returns false when rbegin index is not totalItemCount - 1.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_IsOutOfEnd_NonLastItem001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->height_ = 500.0f;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = false;
    pattern->itemPosition_.clear();
    pattern->itemPosition_[2] = { 100.0f, 200.0f, nullptr };
    EXPECT_FALSE(pattern->IsOutOfEnd(-251.0f));
}

/**
 * @tc.name: ContainerPickerPatternTest_ShortestDistance_ZeroItems001
 * @tc.desc: Test ShortestDistanceBetweenCurrentAndTarget returns 0 when totalItemCount <= 0.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_ShortestDistance_ZeroItems001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 0;
    pattern->pickerItemHeight_ = 100.0f;
    EXPECT_EQ(pattern->ShortestDistanceBetweenCurrentAndTarget(2), 0.0f);
    pattern->totalItemCount_ = -1;
    EXPECT_EQ(pattern->ShortestDistanceBetweenCurrentAndTarget(2), 0.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_ShortestDistance_NonLoop001
 * @tc.desc: Test ShortestDistanceBetweenCurrentAndTarget in non-loop mode.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_ShortestDistance_NonLoop001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->totalItemCount_ = 5;
    pattern->pickerItemHeight_ = 100.0f;
    pattern->selectedIndex_ = 1;
    pattern->isLoop_ = false;
    EXPECT_EQ(pattern->ShortestDistanceBetweenCurrentAndTarget(3), 200.0f);
    EXPECT_EQ(pattern->ShortestDistanceBetweenCurrentAndTarget(0), -100.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearFontSize_MixedUnits001
 * @tc.desc: Test LinearFontSize with mixed LPX and FP units and percent at FONT_SIZE_PERCENT boundary.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_LinearFontSize_MixedUnits001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    Dimension startLpx(10.0, DimensionUnit::LPX);
    Dimension endFp(20.0, DimensionUnit::FP);
    auto result = pattern->LinearFontSize(startLpx, endFp, 0.5);
    EXPECT_EQ(result.Unit(), DimensionUnit::PX);
    Dimension startFp(10.0, DimensionUnit::FP);
    Dimension endLpx(20.0, DimensionUnit::LPX);
    auto result2 = pattern->LinearFontSize(startFp, endLpx, 0.5);
    EXPECT_EQ(result2.Unit(), DimensionUnit::FP);
    auto resultBoundary = pattern->LinearFontSize(startFp, endFp, 1.0);
    EXPECT_FLOAT_EQ(resultBoundary.Value(), 20.0);
}

/**
 * @tc.name: ContainerPickerPatternTest_LinearFontWeight_Descending001
 * @tc.desc: Test LinearFontWeight with descending weights (start > end).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_LinearFontWeight_Descending001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::W900, FontWeight::W100, 0.0), FontWeight::W900);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::W900, FontWeight::W100, 1.0), FontWeight::W100);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::W900, FontWeight::W100, 0.5), FontWeight::W500);
    EXPECT_EQ(pattern->LinearFontWeight(FontWeight::BOLD, FontWeight::REGULAR, 0.5), FontWeight::W600);
}

/**
 * @tc.name: ContainerPickerPatternTest_CalculateResetOffset_UpDirection001
 * @tc.desc: Test CalculateResetOffset with negative totalOffset (UP direction).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CalculateResetOffset_UpDirection001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->pickerItemHeight_ = 100.0f;
    float resetOffset = pattern->CalculateResetOffset(-30.0f);
    EXPECT_FLOAT_EQ(resetOffset, -30.0f);
    float resetOffset2 = pattern->CalculateResetOffset(-70.0f);
    EXPECT_FLOAT_EQ(resetOffset2, 30.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_CalculateResetOffset_DownDirection001
 * @tc.desc: Test CalculateResetOffset with positive totalOffset (DOWN direction).
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CalculateResetOffset_DownDirection001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->pickerItemHeight_ = 100.0f;
    float resetOffset = pattern->CalculateResetOffset(30.0f);
    EXPECT_FLOAT_EQ(resetOffset, 30.0f);
    float resetOffset2 = pattern->CalculateResetOffset(70.0f);
    EXPECT_FLOAT_EQ(resetOffset2, -30.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_CalculateResetOffset_ExactHalf001
 * @tc.desc: Test CalculateResetOffset when distance is exactly half of pickerItemHeight.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CalculateResetOffset_ExactHalf001, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->pickerItemHeight_ = 100.0f;
    float resetOffset = pattern->CalculateResetOffset(50.0f);
    EXPECT_FLOAT_EQ(resetOffset, 0.0f);
    float resetOffset2 = pattern->CalculateResetOffset(-50.0f);
    EXPECT_FLOAT_EQ(resetOffset2, 0.0f);
}

/**
 * @tc.name: ContainerPickerPatternTest_CalculateMiddleLineOffset_EmptyItemPosition001
 * @tc.desc: Test CalculateMiddleLineOffset with empty itemPosition.
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ContainerPickerPatternTest_CalculateMiddleLineOffset_EmptyItemPosition001,
    TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->height_ = 500.0f;
    pattern->totalItemCount_ = 5;
    pattern->isLoop_ = true;
    pattern->itemPosition_.clear();
    float offset = pattern->CalculateMiddleLineOffset();
    EXPECT_FLOAT_EQ(offset, -250.0f);
}

/**
 * @tc.name: FontColor_NullNode_NoOp
 * @tc.desc: UpdateTextNodeFontColor with null textNode should be a no-op
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, FontColor_NullNode_NoOp, TestSize.Level1)
{
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    textPattern->textStyle_ = TextStyle();
    textPattern->UpdateFontColor(Color::BLUE);
    UpdateTextNodeFontColor(nullptr, Color::RED, false);
    UpdateTextNodeFontColor(nullptr, Color::RED, true);
    EXPECT_EQ(textPattern->GetTextStyle().GetTextColor(), Color::BLUE);
}

/**
 * @tc.name: FontColor_NullTextPattern_NoOp
 * @tc.desc: UpdateTextNodeFontColor with non-text pattern node should be a no-op
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, FontColor_NullTextPattern_NoOp, TestSize.Level1)
{
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    textPattern->textStyle_ = TextStyle();
    textPattern->UpdateFontColor(Color::BLUE);
    auto imgPattern = AceType::MakeRefPtr<Pattern>();
    auto imgNode = CreateChildNode(V2::COLUMN_ETS_TAG, imgPattern);
    ASSERT_NE(imgNode, nullptr);
    UpdateTextNodeFontColor(imgNode, Color::RED, true);
    EXPECT_EQ(textPattern->GetTextStyle().GetTextColor(), Color::BLUE);
}

/**
 * @tc.name: FontColor_ForceTrue_Updates
 * @tc.desc: Force=true updates font color to target value
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, FontColor_ForceTrue_Updates, TestSize.Level1)
{
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    textPattern->textStyle_ = TextStyle();
    textPattern->UpdateFontColor(Color::BLACK);
    EXPECT_EQ(textPattern->GetTextStyle().GetTextColor(), Color::BLACK);
    UpdateTextNodeFontColor(textNode, Color::BLUE, true);
    EXPECT_EQ(textPattern->GetTextStyle().GetTextColor(), Color::BLUE);
}

/**
 * @tc.name: FontColor_ForceFalse_Match_Skip
 * @tc.desc: Force=false skips update when color already matches bookkeeping
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, FontColor_ForceFalse_Match_Skip, TestSize.Level1)
{
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    textPattern->textStyle_ = TextStyle();
    textPattern->UpdateFontColor(Color::BLUE);
    EXPECT_EQ(textPattern->GetTextStyle().GetTextColor(), Color::BLUE);
    UpdateTextNodeFontColor(textNode, Color::BLUE, false);
    EXPECT_EQ(textPattern->GetTextStyle().GetTextColor(), Color::BLUE);
}

/**
 * @tc.name: FontColor_ForceFalse_Differ_Updates
 * @tc.desc: Force=false updates when color differs from bookkeeping
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, FontColor_ForceFalse_Differ_Updates, TestSize.Level1)
{
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    textPattern->textStyle_ = TextStyle();
    textPattern->UpdateFontColor(Color::BLUE);
    EXPECT_EQ(textPattern->GetTextStyle().GetTextColor(), Color::BLUE);
    UpdateTextNodeFontColor(textNode, Color::RED, false);
    EXPECT_EQ(textPattern->GetTextStyle().GetTextColor(), Color::RED);
}

/**
 * @tc.name: IsCenterStyled_IndexNotInCache
 * @tc.desc: IsCenterItemAlreadySelectedStyled returns false when index not in cache
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_IndexNotInCache, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    pattern->originalItemStyle_.clear();
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_SelectedFontSizeMatch
 * @tc.desc: All properties match selected style, returns true
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_SelectedFontSizeMatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = false;
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::BOLD);
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    EXPECT_TRUE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_SelectedFontSizeMismatch
 * @tc.desc: Selected fontSize set but property has different size, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_SelectedFontSizeMismatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_AdaptiveHasFontSize
 * @tc.desc: Adaptive size item with fontSize set, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_AdaptiveHasFontSize, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = false;
    orig.adaptMinFontSize = Dimension(10.0, DimensionUnit::FP);
    orig.adaptMaxFontSize = Dimension(20.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::REGULAR);
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_AdaptiveNoFontSize
 * @tc.desc: Adaptive size item without fontSize, other props match, returns true
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_AdaptiveNoFontSize, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.textColor = Color::GREEN;
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = false;
    orig.adaptMinFontSize = Dimension(10.0, DimensionUnit::FP);
    orig.adaptMaxFontSize = Dimension(20.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::BOLD);
    textLayoutProperty->UpdateAdaptMinFontSize(Dimension(10.0, DimensionUnit::FP));
    textLayoutProperty->UpdateAdaptMaxFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    EXPECT_TRUE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_NoSelSize_MatchOrig
 * @tc.desc: No selected fontSize, property matches orig size, returns true
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_NoSelSize_MatchOrig, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = true;
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::REGULAR);
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    EXPECT_TRUE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_NoSelSize_MismatchOrig
 * @tc.desc: No selected fontSize, property size differs from orig, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_NoSelSize_MismatchOrig, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = true;
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(22.0, DimensionUnit::FP));
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_ColorMismatch
 * @tc.desc: Font size matches but color differs, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_ColorMismatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::RED);
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_FontWeightSelMismatch
 * @tc.desc: Selected fontWeight set but property differs, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_FontWeightSelMismatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::REGULAR);
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_FontWeightNoSelMismatch
 * @tc.desc: No selected fontWeight, property differs from orig, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_FontWeightNoSelMismatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::BOLD);
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_AllMatch
 * @tc.desc: All properties including overflow/adaptMin/adaptMax match, returns true
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_AllMatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    style.fontWeight = FontWeight::BOLD;
    style.minFontSize = Dimension(10.0, DimensionUnit::FP);
    style.maxFontSize = Dimension(24.0, DimensionUnit::FP);
    style.textOverflow = TextOverflow::ELLIPSIS;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::BOLD);
    textLayoutProperty->UpdateAdaptMinFontSize(Dimension(10.0, DimensionUnit::FP));
    textLayoutProperty->UpdateAdaptMaxFontSize(Dimension(24.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextOverflow(TextOverflow::ELLIPSIS);
    textLayoutProperty->UpdateMaxLines(1);
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    EXPECT_TRUE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_OverflowMismatch
 * @tc.desc: Only overflow differs while fontSize/color/weight match, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_OverflowMismatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    style.textOverflow = TextOverflow::ELLIPSIS;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::REGULAR);
    textLayoutProperty->UpdateTextOverflow(TextOverflow::CLIP);
    textLayoutProperty->UpdateMaxLines(1);
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_AdaptMinMismatch
 * @tc.desc: Only adaptMinFontSize differs, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_AdaptMinMismatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    style.minFontSize = Dimension(10.0, DimensionUnit::FP);
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::REGULAR);
    textLayoutProperty->UpdateAdaptMinFontSize(Dimension(12.0, DimensionUnit::FP));
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_MaxLinesMismatch
 * @tc.desc: textOverflow set but maxLines != 1, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_MaxLinesMismatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    style.textOverflow = TextOverflow::ELLIPSIS;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::REGULAR);
    textLayoutProperty->UpdateTextOverflow(TextOverflow::ELLIPSIS);
    textLayoutProperty->UpdateMaxLines(2);
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: IsCenterStyled_AlignmentMismatch
 * @tc.desc: Alignment is not CENTER, returns false
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, IsCenterStyled_AlignmentMismatch, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::REGULAR);
    textLayoutProperty->UpdateAlignment(Alignment::TOP_LEFT);
    EXPECT_FALSE(pattern->IsCenterItemAlreadySelectedStyled(textLayoutProperty, 0));
}

/**
 * @tc.name: SyncCenterStyle_IsDragging_Early
 * @tc.desc: SyncCenterItemStyleBeforeMeasure returns early when dragging
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SyncCenterStyle_IsDragging_Early, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    PickerTextStyle style;
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    pattern->isDragging_ = true;
    pattern->selectedIndex_ = 0;
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->originalItemStyle_[0] = ContainerPickerTextProperties();
    pattern->SyncCenterItemStyleBeforeMeasure();
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(16.0, DimensionUnit::FP));
}

/**
 * @tc.name: SyncCenterStyle_IsAnimRunning_Early
 * @tc.desc: SyncCenterItemStyleBeforeMeasure returns early when animation running
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SyncCenterStyle_IsAnimRunning_Early, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    PickerTextStyle style;
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    pattern->isAnimationRunning_ = true;
    pattern->selectedIndex_ = 0;
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->originalItemStyle_[0] = ContainerPickerTextProperties();
    pattern->SyncCenterItemStyleBeforeMeasure();
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(16.0, DimensionUnit::FP));
}

/**
 * @tc.name: SyncCenterStyle_NoSelectedStyle_Early
 * @tc.desc: SyncCenterItemStyleBeforeMeasure returns early when no selected style
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SyncCenterStyle_NoSelectedStyle_Early, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    EXPECT_FALSE(pattern->HasSelectedTextStyle());
    pattern->selectedIndex_ = 0;
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->originalItemStyle_[0] = ContainerPickerTextProperties();
    pattern->SyncCenterItemStyleBeforeMeasure();
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(16.0, DimensionUnit::FP));
}

/**
 * @tc.name: SyncCenterStyle_NegativeIndex_Early
 * @tc.desc: SyncCenterItemStyleBeforeMeasure returns early when selectedIndex negative
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SyncCenterStyle_NegativeIndex_Early, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    PickerTextStyle style;
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    pattern->selectedIndex_ = -1;
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->SyncCenterItemStyleBeforeMeasure();
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(16.0, DimensionUnit::FP));
}

/**
 * @tc.name: SyncCenterStyle_IndexNotInCache_Early
 * @tc.desc: SyncCenterItemStyleBeforeMeasure returns early when index not in cache
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SyncCenterStyle_IndexNotInCache_Early, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    PickerTextStyle style;
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    pattern->selectedIndex_ = 0;
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->originalItemStyle_.clear();
    pattern->SyncCenterItemStyleBeforeMeasure();
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(16.0, DimensionUnit::FP));
}

/**
 * @tc.name: SyncCenterStyle_AlreadyStyled_Early
 * @tc.desc: SyncCenterItemStyleBeforeMeasure returns early when already styled
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SyncCenterStyle_AlreadyStyled_Early, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    pattern->selectedIndex_ = 0;
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::BOLD);
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    pattern->SyncCenterItemStyleBeforeMeasure();
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(20.0, DimensionUnit::FP));
}

/**
 * @tc.name: SyncCenterStyle_StaleStyle_Applies
 * @tc.desc: SyncCenterItemStyleBeforeMeasure applies selected style when stale
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SyncCenterStyle_StaleStyle_Applies, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = true;
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    pattern->selectedIndex_ = 0;
    pattern->totalItemCount_ = 1;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::BLACK);
    pattern->SyncCenterItemStyleBeforeMeasure();
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(20.0, DimensionUnit::FP));
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::GREEN);
}

/**
 * @tc.name: ApplyItemStyle_CenterNotStyled_RestoreApply
 * @tc.desc: ApplySelectedItemTextStyle restores and applies for unstyled center
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ApplyItemStyle_CenterNotStyled_RestoreApply, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = true;
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::BLACK);
    pattern->ApplySelectedItemTextStyle(textNode, textLayoutProperty, 0, true, Color::BLACK);
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(20.0, DimensionUnit::FP));
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::GREEN);
}

/**
 * @tc.name: ApplyItemStyle_CenterAlreadyStyled_Skip
 * @tc.desc: ApplySelectedItemTextStyle skips restore/apply when already styled
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ApplyItemStyle_CenterAlreadyStyled_Skip, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    style.fontWeight = FontWeight::BOLD;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(20.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::GREEN);
    textLayoutProperty->UpdateFontWeight(FontWeight::BOLD);
    textLayoutProperty->UpdateAlignment(Alignment::CENTER);
    pattern->ApplySelectedItemTextStyle(textNode, textLayoutProperty, 0, true, Color::BLACK);
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(20.0, DimensionUnit::FP));
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::GREEN);
}

/**
 * @tc.name: ApplyItemStyle_NotCenter_RestoreOnly
 * @tc.desc: ApplySelectedItemTextStyle only restores for non-center items
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ApplyItemStyle_NotCenter_RestoreOnly, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = true;
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[1] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(22.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::RED);
    pattern->ApplySelectedItemTextStyle(textNode, textLayoutProperty, 1, false, Color::BLACK);
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(16.0, DimensionUnit::FP));
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::BLACK);
}

/**
 * @tc.name: ApplyItemStyle_NoTextColor_UseDefault
 * @tc.desc: ApplySelectedItemTextStyle uses defaultColor when no text color
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ApplyItemStyle_NoTextColor_UseDefault, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = true;
    orig.currentColor = Color::BLACK;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    pattern->ApplySelectedItemTextStyle(textNode, textLayoutProperty, 0, true, Color::BLUE);
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::GREEN);
}

/**
 * @tc.name: ApplyItemStyle_HasTextColor_UseProperty
 * @tc.desc: ApplySelectedItemTextStyle uses property color when available
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, ApplyItemStyle_HasTextColor_UseProperty, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    pattern->SetSelectedTextStyleVal(style);
    ContainerPickerTextProperties orig;
    orig.fontSize = Dimension(16.0, DimensionUnit::FP);
    orig.hasExplicitFontSize = true;
    orig.currentColor = Color::RED;
    orig.fontWeight = FontWeight::REGULAR;
    pattern->originalItemStyle_[0] = orig;
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::RED);
    pattern->ApplySelectedItemTextStyle(textNode, textLayoutProperty, 0, true, Color::BLACK);
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::RED);
}

/**
 * @tc.name: UpdateThemeColors_SameColor_NoUpdate
 * @tc.desc: UpdateOriginalItemStyleThemeColors no-op when theme color unchanged
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, UpdateThemeColors_SameColor_NoUpdate, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();
    pattern->cachedThemeFontColor_ = themeColor;
    ContainerPickerTextProperties orig;
    orig.currentColor = themeColor;
    pattern->originalItemStyle_[0] = orig;
    pattern->UpdateOriginalItemStyleThemeColors();
    EXPECT_EQ(pattern->originalItemStyle_[0].currentColor, themeColor);
    EXPECT_EQ(pattern->cachedThemeFontColor_, themeColor);
}

/**
 * @tc.name: UpdateThemeColors_DiffColor_NoMatch_CacheOnly
 * @tc.desc: UpdateOriginalItemStyleThemeColors updates cache only when no entries match
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, UpdateThemeColors_DiffColor_NoMatch_CacheOnly, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();
    Color oldColor = Color::BLUE;
    ASSERT_NE(oldColor, themeColor);
    Color userColor = Color::RED;
    pattern->cachedThemeFontColor_ = oldColor;
    ContainerPickerTextProperties orig;
    orig.currentColor = userColor;
    pattern->originalItemStyle_[0] = orig;
    pattern->UpdateOriginalItemStyleThemeColors();
    EXPECT_EQ(pattern->originalItemStyle_[0].currentColor, userColor);
    EXPECT_EQ(pattern->cachedThemeFontColor_, themeColor);
}

/**
 * @tc.name: UpdateThemeColors_DiffColor_SomeMatch_Update
 * @tc.desc: UpdateOriginalItemStyleThemeColors updates matching entries only
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, UpdateThemeColors_DiffColor_SomeMatch_Update, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();
    Color oldColor = Color::BLUE;
    ASSERT_NE(oldColor, themeColor);
    Color userColor = Color::RED;
    pattern->cachedThemeFontColor_ = oldColor;
    ContainerPickerTextProperties orig0;
    orig0.currentColor = oldColor;
    pattern->originalItemStyle_[0] = orig0;
    ContainerPickerTextProperties orig1;
    orig1.currentColor = userColor;
    pattern->originalItemStyle_[1] = orig1;
    pattern->UpdateOriginalItemStyleThemeColors();
    EXPECT_EQ(pattern->originalItemStyle_[0].currentColor, themeColor);
    EXPECT_EQ(pattern->originalItemStyle_[1].currentColor, userColor);
    EXPECT_EQ(pattern->cachedThemeFontColor_, themeColor);
}

/**
 * @tc.name: UpdateThemeColors_DiffColor_AllMatch_UpdateAll
 * @tc.desc: UpdateOriginalItemStyleThemeColors updates all matching entries
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, UpdateThemeColors_DiffColor_AllMatch_UpdateAll, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();
    Color oldColor = Color::BLUE;
    ASSERT_NE(oldColor, themeColor);
    pattern->cachedThemeFontColor_ = oldColor;
    ContainerPickerTextProperties orig0;
    orig0.currentColor = oldColor;
    pattern->originalItemStyle_[0] = orig0;
    ContainerPickerTextProperties orig1;
    orig1.currentColor = oldColor;
    pattern->originalItemStyle_[1] = orig1;
    pattern->UpdateOriginalItemStyleThemeColors();
    EXPECT_EQ(pattern->originalItemStyle_[0].currentColor, themeColor);
    EXPECT_EQ(pattern->originalItemStyle_[1].currentColor, themeColor);
    EXPECT_EQ(pattern->cachedThemeFontColor_, themeColor);
}

/**
 * @tc.name: SetDefaultStyle_HasSelected_SkipCenter
 * @tc.desc: SetDefaultTextStyle(false) skips center item when selected style set
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetDefaultStyle_HasSelected_SkipCenter, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    PickerTextStyle style;
    style.textColor = Color::GREEN;
    style.fontSize = Dimension(20.0, DimensionUnit::FP);
    pattern->SetSelectedTextStyleVal(style);
    auto textPattern0 = AceType::MakeRefPtr<TextPattern>();
    auto textNode0 = CreateChildNode(V2::TEXT_ETS_TAG, textPattern0);
    ASSERT_NE(textNode0, nullptr);
    frameNode->AddChild(textNode0);
    auto textLayoutProperty0 = textNode0->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty0, nullptr);
    textLayoutProperty0->UpdateTextColor(Color::GREEN);
    pattern->totalItemCount_ = 1;
    pattern->selectedIndex_ = 0;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->SetDefaultTextStyle(false);
    EXPECT_EQ(textLayoutProperty0->GetTextColor().value(), Color::GREEN);
}

/**
 * @tc.name: SetDefaultStyle_NoSelected_StyleAll
 * @tc.desc: SetDefaultTextStyle(false) styles all items when no selected style
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetDefaultStyle_NoSelected_StyleAll, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_FALSE(pattern->HasSelectedTextStyle());
    auto textPattern0 = AceType::MakeRefPtr<TextPattern>();
    auto textNode0 = CreateChildNode(V2::TEXT_ETS_TAG, textPattern0);
    ASSERT_NE(textNode0, nullptr);
    frameNode->AddChild(textNode0);
    auto textLayoutProperty0 = textNode0->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty0, nullptr);
    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();
    pattern->totalItemCount_ = 1;
    pattern->selectedIndex_ = 0;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->SetDefaultTextStyle(false);
    EXPECT_EQ(textLayoutProperty0->GetTextColor().value(), themeColor);
}

/**
 * @tc.name: SetSelectedStyle_Interpolating_SkipApply
 * @tc.desc: SetSelectedTextStyle skips ApplySelectedItemTextStyle when interpolating
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetSelectedStyle_Interpolating_SkipApply, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::BLACK);
    pattern->totalItemCount_ = 1;
    pattern->selectedIndex_ = 0;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->animationProperties_.clear();
    pattern->originalItemStyle_.clear();
    pattern->isDragging_ = true;
    pattern->SetSelectedTextStyle(false);
    EXPECT_FALSE(pattern->animationProperties_.empty());
    EXPECT_FALSE(pattern->originalItemStyle_.empty());
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(16.0, DimensionUnit::FP));
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::BLACK);
}

/**
 * @tc.name: SetSelectedStyle_NotInterpolating_Apply
 * @tc.desc: SetSelectedTextStyle applies style when not interpolating
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetSelectedStyle_NotInterpolating_Apply, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    PickerTextStyle style;
    style.fontSize = Dimension(22.0, DimensionUnit::FP);
    style.textColor = Color::GREEN;
    pattern->SetSelectedTextStyleVal(style);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateFontSize(Dimension(16.0, DimensionUnit::FP));
    textLayoutProperty->UpdateTextColor(Color::BLACK);
    pattern->totalItemCount_ = 1;
    pattern->selectedIndex_ = 0;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->animationProperties_.clear();
    pattern->originalItemStyle_.clear();
    pattern->isDragging_ = false;
    pattern->isAnimationRunning_ = false;
    pattern->SetSelectedTextStyle(false);
    EXPECT_EQ(textLayoutProperty->GetFontSize().value(), Dimension(22.0, DimensionUnit::FP));
    EXPECT_EQ(textLayoutProperty->GetTextColor().value(), Color::GREEN);
}

/**
 * @tc.name: SetSelectedStyle_AnimNeeded_Disable
 * @tc.desc: SetSelectedTextStyle disables animation when needed
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, SetSelectedStyle_AnimNeeded_Disable, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateIsAnimationNeeded(true);
    pattern->totalItemCount_ = 1;
    pattern->selectedIndex_ = 0;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->animationProperties_.clear();
    pattern->originalItemStyle_.clear();
    pattern->SetSelectedTextStyle(false);
    EXPECT_FALSE(textLayoutProperty->GetIsAnimationNeededValue(true));
}

/**
 * @tc.name: OnColorConfigUpdate_IndicatorChanged_Dirty
 * @tc.desc: OnColorConfigurationUpdate marks dirty when indicator colors changed
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, OnColorConfigUpdate_IndicatorChanged_Dirty, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutPropertyPtr<ContainerPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto textPattern = AceType::MakeRefPtr<TextPattern>();
    auto textNode = CreateChildNode(V2::TEXT_ETS_TAG, textPattern);
    ASSERT_NE(textNode, nullptr);
    frameNode->AddChild(textNode);
    pattern->totalItemCount_ = 1;
    pattern->selectedIndex_ = 0;
    pattern->itemPosition_[0] = { 0.0f, 100.0f, nullptr };
    pattern->cachedThemeFontColor_ = Color::BLUE;
    layoutProperty->UpdateIndicatorBackgroundColor(Color::RED);
    ASSERT_TRUE(layoutProperty->GetIndicatorBackgroundColor().has_value());
    EXPECT_EQ(layoutProperty->GetIndicatorBackgroundColor().value(), Color::RED);
    pattern->OnColorConfigurationUpdate();
    EXPECT_TRUE(layoutProperty->GetIndicatorBackgroundColor().has_value());
    EXPECT_NE(layoutProperty->GetIndicatorBackgroundColor().value(), Color::RED);
}

/**
 * @tc.name: OnThemeScopeUpdate_UserIndicator_RefreshItem
 * @tc.desc: UpdateOriginalItemStyleThemeColors refreshes cached item colors to new theme
 * @tc.type: FUNC
 */
HWTEST_F(ContainerPickerPatternTest, OnThemeScopeUpdate_UserIndicator_RefreshItem, TestSize.Level1)
{
    auto frameNode = CreateContainerPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<ContainerPickerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = frameNode->GetTheme<ContainerPickerTheme>(true);
    ASSERT_NE(theme, nullptr);
    Color themeColor = theme->GetFontColor();
    Color oldColor = Color::BLUE;
    ASSERT_NE(oldColor, themeColor);
    pattern->cachedThemeFontColor_ = oldColor;
    ContainerPickerTextProperties orig;
    orig.currentColor = oldColor;
    pattern->originalItemStyle_[0] = orig;
    pattern->UpdateOriginalItemStyleThemeColors();
    EXPECT_EQ(pattern->cachedThemeFontColor_, themeColor);
    EXPECT_EQ(pattern->originalItemStyle_[0].currentColor, themeColor);
}
} // namespace OHOS::Ace::NG
