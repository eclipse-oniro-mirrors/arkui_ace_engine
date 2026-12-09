/*
 * Copyright (c) 2024-2025 Huawei Device Co., Ltd.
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
#include <string>
#include <utility>

#include "gtest/gtest.h"

// Add the following two macro definitions to test the private and protected method.
#define private public
#define protected public
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/geometry/dimension.h"
#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/log/dump_log.h"
#include "base/memory/ace_type.h"
#include "core/accessibility/accessibility_manager.h"
#include "core/common/multi_thread_build_manager.h"
#include "core/components/checkable/checkable_component.h"
#include "core/components/checkable/checkable_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/checkbox/checkbox_model.h"
#include "core/components_ng/pattern/checkbox/checkbox_model_ng.h"
#include "core/components_ng/pattern/checkbox/checkbox_paint_property.h"
#include "core/components_ng/pattern/checkbox/checkbox_pattern.h"
#include "core/components_ng/pattern/checkboxgroup/checkboxgroup_model_ng.h"
#include "core/components_ng/pattern/checkboxgroup/checkboxgroup_paint_method.h"
#include "core/components_ng/pattern/checkboxgroup/checkboxgroup_paint_property.h"
#include "core/components_ng/pattern/checkboxgroup/checkboxgroup_pattern.h"

#include "core/components_ng/pattern/stage/page_event_hub.h"
#include "core/pipeline/base/render_node.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "core/components_ng/pattern/stage/stage_manager.h"
#include "core/components_ng/pattern/stage/stage_pattern.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
const std::string CHECKBOXGROUP_NAME = "checkboxGroup";
constexpr int CHILD_NODE_ID = 100;
const Color DEFAULT_COLOR = Color::BLACK;

// Constants for CheckBoxGroupPattern TDD branch-coverage tests.
constexpr int32_t ELEMENT_ID_GROUP = 200;
constexpr int32_t ELEMENT_ID_CHILD_A = 201;
constexpr int32_t ELEMENT_ID_CHILD_B = 202;
constexpr int32_t ELEMENT_ID_PARENT = 203;
constexpr int32_t ELEMENT_ID_NAV_CONTENT = 204;
constexpr int32_t ELEMENT_ID_MODIFIER = 205;
constexpr int32_t ELEMENT_ID_CHECKBOX = 206;
constexpr int EXPECTED_CHILD_COUNT = 2;
const std::string CHILD_NAME_A = "checkboxA";
const std::string CHILD_NAME_B = "checkboxB";
const std::string GROUP_INSPECTOR_ID = "groupInspectorId";
const std::string PRESET_NAV_ID = "presetNav";
const std::string OLD_GROUP_NAME = "oldGroup";
const std::string NAVDESTINATION_CONTENT_TAG = "NavDestinationContent";

// Constants for InitializeModifierParam theme-driven values.
constexpr float THEME_BORDER_WIDTH_PX = 2.0f;
constexpr float THEME_BORDER_RADIUS_PX = 4.0f;
constexpr float THEME_CHECK_MARK_SIZE_PX = 24.0f;
const Color THEME_POINT_COLOR = Color::RED;
const Color THEME_ACTIVE_COLOR = Color::BLUE;
const Color THEME_INACTIVE_COLOR = Color::GRAY;
} // namespace

class CheckBoxGroupPatternTestNG : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void CheckBoxGroupPatternTestNG::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<CheckboxTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<CheckboxTheme>()));
    RefPtr<FrameNode> stageNode = AceType::MakeRefPtr<FrameNode>("STAGE", -1, AceType::MakeRefPtr<Pattern>());
    auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    MockPipelineContext::GetCurrent()->stageManager_ = stageManager;
}

void CheckBoxGroupPatternTestNG::TearDownTestCase()
{
    MockPipelineContext::TearDown();
}

void CheckBoxGroupPatternTestNG::SetUp() {}

void CheckBoxGroupPatternTestNG::TearDown() {}

/**
 * @tc.name: CheckBoxGroupPatternTest001
 * @tc.desc: Test CheckBoxGroup.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternTest001, TestSize.Level1)
{
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    /**
     * @tc.steps: step1. Init CheckBoxGroup model
     */
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);

    /**
     * @tc.steps: step2. Set parameters to CheckBoxGroup property
     */
    checkBoxGroupModelNG.SetCheckboxGroupStyle(CheckBoxStyle::SQUARE_STYLE);

    /**
     * @tc.steps: step3. Get paint property and get CheckBox property
     * @tc.expected: Check the CheckBox property value
     */
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto parintProperty = frameNode->GetPaintProperty<CheckBoxGroupPaintProperty>();
    ASSERT_NE(parintProperty, nullptr);
    EXPECT_EQ(parintProperty->GetCheckBoxGroupSelectedStyle(), CheckBoxStyle::SQUARE_STYLE);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: CheckBoxGroupPatternTest002
 * @tc.desc: Test OnDirtyLayoutWrapperSwap.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternTest002, TestSize.Level1)
{
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    /**
     * @tc.steps: step1. Init CheckBoxGroup model
     */
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);

    /**
     * @tc.steps: step2 Create frameNode
     * @tc.expected: Create successfully.
     */
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(
        frameNode, AceType::MakeRefPtr<GeometryNode>(), AceType::MakeRefPtr<LayoutProperty>());

    /**
     * @tc.steps: step3. Call OnDirtyLayoutWrapperSwap
     */
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    EXPECT_NE(pattern, nullptr);
    DirtySwapConfig config;
    config.skipLayout = false;
    config.skipMeasure = false;
    EXPECT_TRUE(pattern->OnDirtyLayoutWrapperSwap(layoutWrapper, config.skipLayout, config.skipMeasure));
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: CheckBoxGroupPatternTest003
 * @tc.desc: Test CheckBoxGroupIsTrue.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternTest003, TestSize.Level1)
{
    /*
     * @tc.steps: step1. create checkBoxFrameNode and some parameters.
     */
    auto child1 = AceType::MakeRefPtr<FrameNode>("STAGE", -1, AceType::MakeRefPtr<CheckBoxPattern>());
    auto checkboxPaintProperty = AceType::MakeRefPtr<CheckBoxPaintProperty>();
    checkboxPaintProperty->UpdateCheckBoxSelect(true);
    child1->paintProperty_ = checkboxPaintProperty;
    auto checkBoxeventHub = AceType::MakeRefPtr<CheckBoxEventHub>();
    checkBoxeventHub->SetGroupName(CHECKBOXGROUP_NAME);
    child1->eventHub_ = checkBoxeventHub;

    /**
     * @tc.steps: step2 Create checkBoxPattern
     * @tc.expected: Create successfully.
     */
    auto checkBoxPattern = AceType::MakeRefPtr<CheckBoxPattern>();
    ASSERT_NE(checkBoxPattern, nullptr);
    checkBoxPattern->frameNode_ = AceType::WeakClaim(AceType::RawPtr(child1));
    EXPECT_NE(checkBoxPattern->GetHost(), nullptr);

    /*
     * @tc.steps: step3. create stageManager.
     */
    auto pipelineContext = PipelineContext::GetCurrentContext();
    RefPtr<FrameNode> stageNode = AceType::MakeRefPtr<FrameNode>("STAGE", -1, AceType::MakeRefPtr<CheckBoxPattern>());
    auto pageNode = AceType::MakeRefPtr<FrameNode>("STAGE", 0, AceType::MakeRefPtr<CheckBoxPattern>());
    auto pageEventHub = AceType::MakeRefPtr<NG::PageEventHub>();
    auto groupManager = pageEventHub->GetGroupManager();
    pageNode->eventHub_ = pageEventHub;

    stageNode->AddChild(pageNode);
    auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    pipelineContext->stageManager_ = stageManager;

    /*
     * @tc.steps: step4. create list with Children
     */
    auto checkBoxGroupPattern = AceType::MakeRefPtr<CheckBoxGroupPattern>();
    checkBoxPattern->groupManager_ = GroupManager::GetGroupManager();
    checkBoxGroupPattern->groupManager_ = GroupManager::GetGroupManager();
    auto frameNode = AceType::MakeRefPtr<FrameNode>(V2::CHECKBOXGROUP_ETS_TAG, 2, checkBoxGroupPattern);

    auto groupPaintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    groupPaintProperty->isCheckBoxCallbackDealed_ = true;
    frameNode->paintProperty_ = groupPaintProperty;
    groupManager->AddCheckBoxGroup(CHECKBOXGROUP_NAME, frameNode);
    auto child2 = AceType::MakeRefPtr<FrameNode>("test3", 3, AceType::MakeRefPtr<Pattern>());
    auto paintProperty = AceType::MakeRefPtr<CheckBoxPaintProperty>();
    paintProperty->UpdateCheckBoxSelect(true);
    child2->paintProperty_ = paintProperty;
    groupManager->AddCheckBoxToGroup(CHECKBOXGROUP_NAME, child2);
    ElementRegister::GetInstance()->AddReferenced(2, frameNode);
    ElementRegister::GetInstance()->AddReferenced(3, child1);
    ElementRegister::GetInstance()->AddReferenced(4, child2);

    /*
     * @tc.steps: step5. call CheckBoxGroupIsTrue,
     * @tc.expected: groupPaintProperty.GetIsCheckBoxCallbackDealed() is true and exit error
     */
    checkBoxPattern->CheckBoxGroupIsTrue();
    EXPECT_TRUE(groupPaintProperty->GetIsCheckBoxCallbackDealed());
    CheckBoxStyle style;
    checkBoxGroupPattern->GetCheckBoxGroupStyle(child2, style);
    EXPECT_EQ(style, CheckBoxStyle::CIRCULAR_STYLE);
    /*
     * @tc.steps: step6. set CheckBoxSelect is false and call CheckBoxGroupIsTrue
     * @tc.expected: GetSelectStatus is NONE
     */
    groupPaintProperty->isCheckBoxCallbackDealed_ = false;
    checkboxPaintProperty->UpdateCheckBoxSelect(false);

    checkBoxPattern->CheckBoxGroupIsTrue();
    EXPECT_EQ(groupPaintProperty->GetSelectStatus(), CheckBoxGroupPaintProperty::SelectStatus::NONE);
}

/**
 * @tc.name: CheckBoxGroupPatternTest004
 * @tc.desc: Test OnColorConfigurationUpdate.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternTest004, TestSize.Level1)
{
    /*
     * @tc.steps: step1. create CheckBoxGroup model.
     */
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);

    /**
     * @tc.steps: step2 Create frameNode and pattern
     * @tc.expected: Create successfully.
     */
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step3. Create mock theme manager
     * @tc.expected: create successfully.
     */
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<CheckboxTheme>();
    ASSERT_NE(theme, nullptr);
    theme->inactiveColor_ = DEFAULT_COLOR;
    theme->pointColor_ = DEFAULT_COLOR;
    theme->activeColor_ = DEFAULT_COLOR;

    /*
     * @tc.steps: step3. call OnColorConfigurationUpdate
     * @tc.expected: SelectedColor, UnSelectedColor and MarkColor are Color::BLACK.
     */
    pattern->OnColorConfigurationUpdate();
    auto paintProperty = frameNode->GetPaintProperty<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    EXPECT_EQ(paintProperty->GetCheckBoxGroupSelectedColor(), DEFAULT_COLOR);
    EXPECT_EQ(paintProperty->GetCheckBoxGroupCheckMarkColor(), DEFAULT_COLOR);
    EXPECT_EQ(paintProperty->GetCheckBoxGroupUnSelectedColor(), DEFAULT_COLOR);
}

/**
 * @tc.name: CheckBoxGroupPatternTest005
 * @tc.desc: Test OnClick
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBoxGroup model
     */
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);

    /**
     * @tc.steps: step2 Create frameNode and pattern
     * @tc.expected: Create successfully.
     */
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto host = pattern->GetHost();
    /**
     * @tc.steps: step3. Call OnClick
     * @tc.expected: updateFlag_ is false
     */
    pattern->UpdateState();
    pattern->OnClick();
    EXPECT_FALSE(pattern->updateFlag_);
}

/**
 * @tc.name: CheckBoxGroupPatternTest006
 * @tc.desc: Test UpdateCheckBoxStyle.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternTest006, TestSize.Level1)
{
    /*
     * @tc.steps: step1. create checkBoxFrameNode and some parameters.
     */
    auto child = AceType::MakeRefPtr<FrameNode>("STAGE", -1, AceType::MakeRefPtr<CheckBoxPattern>());
    auto checkboxPaintProperty = AceType::MakeRefPtr<CheckBoxPaintProperty>();
    child->paintProperty_ = checkboxPaintProperty;
    auto checkBoxEventHub = AceType::MakeRefPtr<CheckBoxEventHub>();
    checkBoxEventHub->SetEnabled(false);
    checkBoxEventHub->SetGroupName(CHECKBOXGROUP_NAME);
    checkBoxEventHub->SetEnabled(true);

    /**
     * @tc.steps: step2 Create pattern
     * @tc.expected: Create successfully.
     */
    auto checkBoxPattern = AceType::MakeRefPtr<CheckBoxPattern>();
    checkBoxPattern->frameNode_ = AceType::WeakClaim(AceType::RawPtr(child));
    EXPECT_NE(checkBoxPattern->GetHost(), nullptr);

    /*
     * @tc.steps: step3. create stageManager.
     */
    auto pipelineContext = PipelineContext::GetCurrentContext();
    RefPtr<FrameNode> stageNode = AceType::MakeRefPtr<FrameNode>("STAGE", -1, AceType::MakeRefPtr<CheckBoxPattern>());
    auto pageNode = AceType::MakeRefPtr<FrameNode>("STAGE", 0, AceType::MakeRefPtr<CheckBoxPattern>());
    auto pageEventHub = AceType::MakeRefPtr<NG::PageEventHub>();
    auto groupManager = pageEventHub->GetGroupManager();
    pageNode->eventHub_ = pageEventHub;

    stageNode->AddChild(pageNode);
    auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    pipelineContext->stageManager_ = stageManager;

    /*
     * @tc.steps: step4. create list with Children
     */
    auto checkBoxGroupPattern = AceType::MakeRefPtr<CheckBoxGroupPattern>();
    checkBoxPattern->groupManager_ = GroupManager::GetGroupManager();
    checkBoxGroupPattern->groupManager_ = GroupManager::GetGroupManager();
    auto frameNode = AceType::MakeRefPtr<FrameNode>(V2::CHECKBOXGROUP_ETS_TAG, 2, checkBoxGroupPattern);
    auto checkBoxGroupEventHub = AceType::MakeRefPtr<CheckBoxGroupEventHub>();
    checkBoxGroupEventHub->SetGroupName(CHECKBOXGROUP_NAME);
    checkBoxGroupEventHub->SetEnabled(false);
    frameNode->eventHub_ = checkBoxGroupEventHub;

    auto groupPaintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    groupPaintProperty->isCheckBoxCallbackDealed_ = true;
    frameNode->paintProperty_ = groupPaintProperty;
    groupManager->AddCheckBoxGroup(CHECKBOXGROUP_NAME, frameNode);

    ElementRegister::GetInstance()->AddReferenced(2, AceType::WeakClaim(AceType::RawPtr(child)));
    ElementRegister::GetInstance()->AddReferenced(3, nullptr);

    /*
     * @tc.steps: step5. call UpdateCheckBoxStyle
     * @tc.expected: IsEnabled is true
     */
    checkBoxGroupPattern->UpdateCheckBoxStyle();
    EXPECT_TRUE(checkBoxEventHub->IsEnabled());
}

/**
 * @tc.name: CheckBoxGroupPatternTest007
 * @tc.desc: Test OnDetachFromFrameNode.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBoxGroup model
     */
    CheckBoxGroupModelNG checkBoxModelNG;
    checkBoxModelNG.Create(CHECKBOXGROUP_NAME);

    /**
     * @tc.steps: step2 Create frameNode and pattern
     * @tc.expected: Create successfully.
     */
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    EXPECT_NE(pattern, nullptr);

    RefPtr<FrameNode> stageNode = AceType::MakeRefPtr<FrameNode>("STAGE", -1, AceType::MakeRefPtr<Pattern>());
    FrameNode& ref = *stageNode;
    auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);

    auto pipelineContext = PipelineContext::GetCurrentContext();
    EXPECT_NE(pipelineContext->stageManager_, nullptr);
    auto child = AceType::MakeRefPtr<FrameNode>("test1", 1, AceType::MakeRefPtr<Pattern>());
    pipelineContext->stageManager_->stageNode_ = frameNode;
    RefPtr<EventHub> eventHub = AceType::MakeRefPtr<PageEventHub>();
    EXPECT_NE(eventHub, nullptr);
    child->eventHub_ = eventHub;
    frameNode->AddChild(child);

    /**
     * @tc.steps: step3 Call OnDetachFromFrameNode
     * @tc.expected: stageNode_ isn't null.
     */
    pattern->OnDetachFromFrameNode(&ref);
    EXPECT_NE(stageManager->stageNode_, nullptr);
}

/**
 * @tc.name: CheckBoxGroupPatternTest008
 * @tc.desc: Test GetInnerFocusPaintRect.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternTest008, TestSize.Level1)
{
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));

    /*
     * @tc.steps: step1. Create CheckBoxGroup model.
     */
    CheckBoxGroupModelNG checkBoxModelNG;
    checkBoxModelNG.Create(CHECKBOXGROUP_NAME);

    /**
     * @tc.steps: step2 Create frameNode
     * @tc.expected: Create successfully.
     */

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step3. Set parameters to CheckBoxGroup property
     */
    auto groupPaintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    groupPaintProperty->UpdateCheckBoxGroupSelectedStyle(CheckBoxStyle::CIRCULAR_STYLE);
    frameNode->paintProperty_ = groupPaintProperty;
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    EXPECT_NE(pattern, nullptr);
    RefPtr<EventHub> eventHub = AccessibilityManager::MakeRefPtr<EventHub>();
    RefPtr<FocusHub> focusHub = AccessibilityManager::MakeRefPtr<FocusHub>(
        AccessibilityManager::WeakClaim(AccessibilityManager::RawPtr(eventHub)), FocusType::DISABLE, false);
    pattern->InitOnKeyEvent(focusHub);

    /*
     * @tc.steps: step4. Call GetInnerFocusPaintRect.
     */
    RoundRect paintRect;
    pattern->GetInnerFocusPaintRect(paintRect);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: CheckBoxGroupPatternTest009
 * @tc.desc: Test OnDetachFromFrameNode without eventHub.
 * @tc.type: FUNC
 */
 HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternTest009, TestSize.Level1)
 {
     /**
      * @tc.steps: step1. Init CheckBoxGroup model
      */
     CheckBoxGroupModelNG checkBoxModelNG;
     checkBoxModelNG.Create(CHECKBOXGROUP_NAME);
 
     /**
      * @tc.steps: step2 Create frameNode and pattern
      * @tc.expected: Create successfully.
      */
     auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
     EXPECT_NE(frameNode, nullptr);
     auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
     EXPECT_NE(pattern, nullptr);

     RefPtr<FrameNode> stageNode = AceType::MakeRefPtr<FrameNode>("STAGE", -1, AceType::MakeRefPtr<Pattern>());
     FrameNode& ref = *stageNode;
     auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
 
     /**
      * @tc.steps: step3 Call OnDetachFromFrameNode
      * @tc.expected: stageNode_ isn't null.
      */
     pattern->OnDetachFromFrameNode(&ref);
     EXPECT_NE(stageManager->stageNode_, nullptr);
 }

/**
 * @tc.name: CheckBoxGroupContentModifierTest010
 * @tc.desc: SetBuilderFunc and get value
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupContentModifierTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBoxGroup node
     */
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    /**
     * @tc.steps: step2. Set checkBoxGroupConfiguration
     */
    checkBoxGroupModelNG.SetChangeValue(Referenced::RawPtr(frameNode), true);
    auto eventHub = frameNode->GetEventHub<NG::CheckBoxGroupEventHub>();
    CHECK_NULL_VOID(eventHub);
    eventHub->SetGroupName(CHECKBOXGROUP_NAME);
    eventHub->SetEnabled(true);
    /**
     * @tc.steps: step3. make builderFunc
     */
    auto node = [](CheckBoxGroupConfiguration config) -> RefPtr<FrameNode> {
        EXPECT_EQ(CHECKBOXGROUP_NAME, config.name_);
        EXPECT_EQ(CheckBoxGroupPaintProperty::SelectStatus::ALL, config.status_);
        EXPECT_EQ(true, config.enabled_);
        RefPtr<FrameNode> child =
            AceType::MakeRefPtr<FrameNode>("child", CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
        return child;
    };
    /**
     * @tc.steps: step4. Set parameters to pattern builderFunc
     */
    EXPECT_EQ(pattern->BuildContentModifierNode(), nullptr);
    checkBoxGroupModelNG.SetBuilderFunc(Referenced::RawPtr(frameNode), node);
    EXPECT_NE(pattern->BuildContentModifierNode(), nullptr);
}

/**
 * @tc.name: CheckBoxGroupContentModifierTest011
 * @tc.desc: SetBuilderFunc and get value
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupContentModifierTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBoxGroup node
     */
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    /**
     * @tc.steps: step2. Set checkBoxGroupConfiguration
     */
    auto eventHub = frameNode->GetEventHub<NG::CheckBoxGroupEventHub>();
    CHECK_NULL_VOID(eventHub);
    eventHub->SetGroupName(CHECKBOXGROUP_NAME);
    eventHub->SetEnabled(false);
    pattern->SetCheckBoxGroupSelect(true);
    /**
     * @tc.steps: step3. make builderFunc
     */
    auto makeFunc = [](CheckBoxGroupConfiguration config) -> RefPtr<FrameNode> {
        EXPECT_EQ(CHECKBOXGROUP_NAME, config.name_);
        EXPECT_EQ(CheckBoxGroupPaintProperty::SelectStatus::NONE, config.status_);
        EXPECT_EQ(false, config.enabled_);
        RefPtr<FrameNode> child =
            AceType::MakeRefPtr<FrameNode>("child", CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
        return child;
    };
    /**
     * @tc.steps: step4. Set parameters to pattern builderFunc
     */
    pattern->SetBuilderFunc(makeFunc);
    pattern->FireBuilder();
    EXPECT_NE(pattern->contentModifierNode_, nullptr);
}

/**
 * @tc.name: CheckBoxGroupContentModifierTest012
 * @tc.desc: SetBuilderFunc and get value
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupContentModifierTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBoxGroup node
     */
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    /**
     * @tc.steps: step2. Set checkBoxGroupConfiguration
     */
    auto eventHub = frameNode->GetEventHub<NG::CheckBoxGroupEventHub>();
    CHECK_NULL_VOID(eventHub);
    eventHub->SetGroupName(CHECKBOXGROUP_NAME);
    eventHub->SetEnabled(true);
    pattern->OnClick();
    EXPECT_EQ(pattern->contentModifierNode_, nullptr);
    /**
     * @tc.steps: step3. make builderFunc
     */
    auto makeFunc = [](CheckBoxGroupConfiguration config) -> RefPtr<FrameNode> {
        EXPECT_EQ(CHECKBOXGROUP_NAME, config.name_);
        EXPECT_EQ(CheckBoxGroupPaintProperty::SelectStatus::ALL, config.status_);
        EXPECT_EQ(true, config.enabled_);
        RefPtr<FrameNode> child =
            AceType::MakeRefPtr<FrameNode>("child", CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
        return child;
    };
    /**
     * @tc.steps: step4. Set parameters to pattern builderFunc
     */
    pattern->SetBuilderFunc(makeFunc);
    pattern->FireBuilder();
    pattern->OnClick();
    EXPECT_NE(pattern->contentModifierNode_, nullptr);
}

/**
 * @tc.name: CheckBoxGroupContentModifierTest013
 * @tc.desc: Test CheckBoxGroup pattern method OnTouchUp.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupContentModifierTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBoxGroup node
     */
    CheckBoxGroupModelNG CheckBoxGroupModelNG;
    CheckBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);

    /**
     * @tc.steps: step2. Get CheckBoxGroup pattern object
     */
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step3. Set CheckBoxGroup pattern variable and call OnTouchUp
     * @tc.expected: Check the CheckBoxGroup pattern value
     */
    pattern->isHover_ = false;
    pattern->OnTouchUp();
    EXPECT_EQ(pattern->touchHoverType_, TouchHoverAnimationType::NONE);
    pattern->isHover_ = true;
    pattern->OnTouchUp();
    EXPECT_EQ(pattern->touchHoverType_, TouchHoverAnimationType::PRESS_TO_HOVER);

    /**
     * @tc.steps: step4. make builderFunc
     */
    auto makeFunc = [](CheckBoxGroupConfiguration config) -> RefPtr<FrameNode> {
        EXPECT_EQ(CHECKBOXGROUP_NAME, config.name_);
        EXPECT_EQ(CheckBoxGroupPaintProperty::SelectStatus::NONE, config.status_);
        EXPECT_EQ(true, config.enabled_);
        RefPtr<FrameNode> child =
            AceType::MakeRefPtr<FrameNode>("child", CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
        return child;
    };
    /**
     * @tc.steps: step5. Set parameters to pattern builderFunc
     */
    pattern->SetBuilderFunc(makeFunc);
    pattern->contentModifierNode_ = pattern->BuildContentModifierNode();
    pattern->touchHoverType_ = TouchHoverAnimationType::FOCUS;
    pattern->isHover_ = false;
    pattern->OnTouchUp();
    EXPECT_EQ(pattern->touchHoverType_, TouchHoverAnimationType::FOCUS);
}

/**
 * @tc.name: CheckBoxGroupContentModifierTest014
 * @tc.desc: Test CheckBoxGroup pattern method OnTouchDown.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupContentModifierTest014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBoxGroup node
     */
    CheckBoxGroupModelNG CheckBoxGroupModelNG;
    CheckBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);

    /**
     * @tc.steps: step2. Get CheckBoxGroup pattern object
     */
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step3. Set CheckBoxGroup pattern variable and call OnTouchDown
     * @tc.expected: Check the CheckBoxGroup pattern value
     */
    pattern->isHover_ = false;
    pattern->touchHoverType_ = TouchHoverAnimationType::FOCUS;
    pattern->OnTouchDown();
    EXPECT_EQ(pattern->touchHoverType_, TouchHoverAnimationType::PRESS);
    pattern->isHover_ = true;
    pattern->OnTouchDown();
    EXPECT_EQ(pattern->touchHoverType_, TouchHoverAnimationType::HOVER_TO_PRESS);

    /**
     * @tc.steps: step4. make builderFunc
     */
    auto makeFunc = [](CheckBoxGroupConfiguration config) -> RefPtr<FrameNode> {
        EXPECT_EQ(CHECKBOXGROUP_NAME, config.name_);
        EXPECT_EQ(CheckBoxGroupPaintProperty::SelectStatus::NONE, config.status_);
        EXPECT_EQ(true, config.enabled_);
        RefPtr<FrameNode> child =
            AceType::MakeRefPtr<FrameNode>("child", CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
        return child;
    };
    /**
     * @tc.steps: step5. Set parameters to pattern builderFunc
     */
    pattern->SetBuilderFunc(makeFunc);
    pattern->contentModifierNode_ = pattern->BuildContentModifierNode();
    pattern->touchHoverType_ = TouchHoverAnimationType::FOCUS;
    pattern->isHover_ = false;
    pattern->OnTouchDown();
    EXPECT_EQ(pattern->touchHoverType_, TouchHoverAnimationType::FOCUS);
}

/**
 * @tc.name: CheckBoxGroupContentModifierTest015
 * @tc.desc: Test CheckBoxGroup pattern method UpdateUIStatus.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupContentModifierTest015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init CheckBoxGroup node
     */
    CheckBoxGroupModelNG CheckBoxGroupModelNG;
    CheckBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);

    /**
     * @tc.steps: step2. Get CheckBoxGroup pattern object
     */
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step3. Set CheckBoxGroup pattern variable and call UpdateUIStatus
     * @tc.expected: Check the CheckBoxGroup pattern value
     */
    pattern->uiStatus_ = UIStatus::ON_TO_OFF;
    pattern->UpdateUIStatus(true);
    EXPECT_EQ(pattern->uiStatus_, UIStatus::OFF_TO_ON);
    EXPECT_EQ(pattern->contentModifierNode_, nullptr);

    /**
     * @tc.steps: step4. make builderFunc
     */
    auto makeFunc = [](CheckBoxGroupConfiguration config) -> RefPtr<FrameNode> {
        RefPtr<FrameNode> child =
            AceType::MakeRefPtr<FrameNode>("child", CHILD_NODE_ID, AceType::MakeRefPtr<Pattern>());
        return child;
    };
    /**
     * @tc.steps: step5. Set parameters to pattern builderFunc
     */
    pattern->SetBuilderFunc(makeFunc);
    pattern->contentModifierNode_ = pattern->BuildContentModifierNode();

    pattern->UpdateUIStatus(true);
    EXPECT_EQ(pattern->uiStatus_, UIStatus::OFF_TO_ON);
    EXPECT_TRUE(pattern->UseContentModifier());
}

/**
 * @tc.name: OnAttachToMainTreeMultiThreadTest001
 * @tc.desc: Test OnAttachToMainTreeMultiThread
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, OnAttachToMainTreeMultiThreadTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a checkboxgroup node and get its pattern and event hub.
     */
    auto frameNode =
        FrameNode::CreateFrameNode(V2::CHECKBOXGROUP_ETS_TAG, 2, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    /**
     * @tc.steps: step2. Call OnAttachToMainTreeMultiThread.
     * @tc.expected: The result is expected.
     */
    pattern->OnAttachToMainTreeMultiThread();
    EXPECT_FALSE(pattern->updateFlag_);
}

/**
 * @tc.name: OnDetachFromMainTreeMultiThreadTest001
 * @tc.desc: Test OnDetachFromMainTreeMultiThread
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, OnDetachFromMainTreeMultiThreadTest001, TestSize.Level0)
{
    /**
     * @tc.steps: step1 Create frameNode and pattern
     * @tc.expected: Create successfully.
     */
    CheckBoxGroupModelNG checkBoxModelNG;
    checkBoxModelNG.Create(CHECKBOXGROUP_NAME);
    auto stageNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(stageNode, nullptr);
    auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    auto child = FrameNode::CreateFrameNode(V2::CHECKBOXGROUP_ETS_TAG, 2, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(child, nullptr);
    auto pattern = child->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(stageManager->stageNode_, nullptr);
    stageManager->stageNode_->children_.push_back(child);
    stageNode->AddChild(child);
    pattern->currentNavId_ = "test";
    /**
     * @tc.steps: step2 Call OnAttachToMainTreeMultiThread
     * @tc.expected: currentNavId_ is "".
     */
    pattern->OnAttachToMainTreeMultiThread();
    EXPECT_EQ(pattern->currentNavId_, "");
    /**
     * @tc.steps: step3 Call OnDetachFromMainTreeMultiThread
     * @tc.expected: stageNode_ isn't null.
     */
    pattern->OnDetachFromMainTreeMultiThread();
    EXPECT_NE(stageManager->stageNode_, nullptr);
}

/**
 * @tc.name: OnInjectionEvent001
 * @tc.desc: test OnInjectionEvent
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, OnInjectionEvent001, TestSize.Level1)
{
    /*
     * @tc.steps: step1. Create CheckBoxGroup model.
     */
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);

    std::string jsonCommandFalse = R"({"cmd":"selectCheckBoxGroup","selectStatus": false})";
    int32_t resultfalse = pattern->OnInjectionEvent(jsonCommandFalse);
    EXPECT_EQ(resultfalse, RET_SUCCESS);
    auto paintProperty = frameNode->GetPaintProperty<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto status = paintProperty->GetSelectStatus();
    bool selectStatus = status == CheckBoxGroupPaintProperty::SelectStatus::ALL ? true : false;
    EXPECT_EQ(selectStatus, false);

    std::string jsonCommandTrue = R"({"cmd":"selectCheckBoxGroup","selectStatus": true})";
    int32_t resultTrue = pattern->OnInjectionEvent(jsonCommandTrue);
    EXPECT_EQ(resultTrue, RET_SUCCESS);
    status = paintProperty->GetSelectStatus();
    selectStatus = status == CheckBoxGroupPaintProperty::SelectStatus::ALL ? true : false;
    EXPECT_EQ(selectStatus, true);

    std::string jsonCommandUndifine = R"({"cmd":"selectCheckBoxGroup","selectStatus": "undifine"})";
    int32_t resultUndifine = pattern->OnInjectionEvent(jsonCommandUndifine);
    EXPECT_EQ(resultUndifine, RET_FAILED);
    status = paintProperty->GetSelectStatus();
    selectStatus = status == CheckBoxGroupPaintProperty::SelectStatus::ALL ? true : false;
    EXPECT_EQ(selectStatus, true);

    std::string jsonCommandCheckbox = R"({"cmd":"selectCheckBox","selectStatus": "false"})";
    int32_t resultCheckbox = pattern->OnInjectionEvent(jsonCommandCheckbox);
    EXPECT_EQ(resultCheckbox, RET_FAILED);
    status = paintProperty->GetSelectStatus();
    selectStatus = status == CheckBoxGroupPaintProperty::SelectStatus::ALL ? true : false;
    EXPECT_EQ(selectStatus, true);
}

/**
 * @tc.name: UpdateGroupManager001
 * @tc.desc: test UpdateGroupManager
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, UpdateGroupManager001, TestSize.Level1)
{
    auto stageNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG, 1, AceType::MakeRefPtr<StagePattern>());
    ASSERT_NE(stageNode, nullptr);
    auto pageNode = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 2, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(pageNode, nullptr);
    auto pageEventHub = AceType::MakeRefPtr<NG::PageEventHub>();
    ASSERT_NE(pageEventHub, nullptr);
    pageNode->eventHub_ = pageEventHub;
    pageNode->MountToParent(stageNode);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto stageManager = context->GetStageManager();
    ASSERT_NE(stageManager, nullptr);
    stageManager->stageNode_ = stageNode;
    auto checkBoxGroupNode = FrameNode::CreateFrameNode(V2::CHECKBOXGROUP_ETS_TAG, 3,
        AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(checkBoxGroupNode, nullptr);
    auto pattern = checkBoxGroupNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_EQ(pattern->groupManager_.Upgrade(), nullptr);

    pattern->UpdateGroupManager();
    EXPECT_NE(pattern->groupManager_.Upgrade(), nullptr);
}

/**
 * @tc.name: CheckBoxGroupPatternDumpInfo001
 * @tc.desc: Test DumpInfo when eventHub is null (no host attached).
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternDumpInfo001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a CheckBoxGroupPattern without attaching to a frameNode.
     */
    auto pattern = AceType::MakeRefPtr<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    DumpLog::GetInstance().description_.clear();

    /**
     * @tc.steps: step2. Call DumpInfo.
     * @tc.expected: DumpInfo returns early because GetHost returns null so eventHub is null.
     */
    pattern->DumpInfo();
    EXPECT_TRUE(DumpLog::GetInstance().description_.empty());
}

/**
 * @tc.name: CheckBoxGroupPatternDumpInfo002
 * @tc.desc: Test DumpInfo when paintProperty is null.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternDumpInfo002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a frameNode and get pattern.
     */
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, 1, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);

    /**
     * @tc.steps: step2. Set paintProperty to nullptr and clear DumpLog.
     */
    frameNode->paintProperty_ = nullptr;
    DumpLog::GetInstance().description_.clear();

    /**
     * @tc.steps: step3. Call DumpInfo.
     * @tc.expected: GroupName is added then DumpInfo returns early because paintProperty is null.
     */
    pattern->DumpInfo();
    EXPECT_EQ(DumpLog::GetInstance().description_.size(), 1);
    EXPECT_EQ(DumpLog::GetInstance().description_.back(), "GroupName: \n");
}

/**
 * @tc.name: CheckBoxGroupPatternDumpInfo003
 * @tc.desc: Test DumpInfo when all optional properties are not set (all if conditions false).
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternDumpInfo003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a frameNode with an empty CheckBoxGroupPaintProperty.
     */
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, 2, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    frameNode->paintProperty_ = paintProperty;
    DumpLog::GetInstance().description_.clear();

    /**
     * @tc.steps: step2. Call DumpInfo.
     * @tc.expected: Only GroupName and SelectStatus are added, all if branches are false.
     */
    pattern->DumpInfo();
    EXPECT_EQ(DumpLog::GetInstance().description_.size(), 2);
    EXPECT_EQ(DumpLog::GetInstance().description_.back(), "SelectStatus: NONE\n");
}

/**
 * @tc.name: CheckBoxGroupPatternDumpInfo004
 * @tc.desc: Test DumpInfo when HasCheckBoxGroupSelectedStyle is true.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternDumpInfo004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a frameNode with CheckBoxGroupSelectedStyle set to CIRCULAR.
     */
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, 3, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateCheckBoxGroupSelectedStyle(CheckBoxStyle::CIRCULAR_STYLE);
    frameNode->paintProperty_ = paintProperty;
    DumpLog::GetInstance().description_.clear();

    /**
     * @tc.steps: step2. Call DumpInfo.
     * @tc.expected: Shape description is added.
     */
    pattern->DumpInfo();
    bool found = false;
    for (const auto& desc : DumpLog::GetInstance().description_) {
        if (desc == "Shape: CIRCULAR\n") {
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found);
}

/**
 * @tc.name: CheckBoxGroupPatternDumpInfo005
 * @tc.desc: Test DumpInfo when HasCheckBoxGroupSelectedColor is true.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternDumpInfo005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a frameNode with CheckBoxGroupSelectedColor set to BLACK.
     */
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, 4, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateCheckBoxGroupSelectedColor(Color::BLACK);
    frameNode->paintProperty_ = paintProperty;
    DumpLog::GetInstance().description_.clear();

    /**
     * @tc.steps: step2. Call DumpInfo.
     * @tc.expected: SelectedColor description is added as the last entry.
     */
    pattern->DumpInfo();
    EXPECT_EQ(DumpLog::GetInstance().description_.back(), "SelectedColor: #FF000000\n");
}

/**
 * @tc.name: CheckBoxGroupPatternDumpInfo006
 * @tc.desc: Test DumpInfo when HasCheckBoxGroupUnSelectedColor is true.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternDumpInfo006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a frameNode with CheckBoxGroupUnSelectedColor set to BLACK.
     */
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, 5, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateCheckBoxGroupUnSelectedColor(Color::BLACK);
    frameNode->paintProperty_ = paintProperty;
    DumpLog::GetInstance().description_.clear();

    /**
     * @tc.steps: step2. Call DumpInfo.
     * @tc.expected: UnSelectedColor description is added as the last entry.
     */
    pattern->DumpInfo();
    EXPECT_EQ(DumpLog::GetInstance().description_.back(), "UnSelectedColor: #FF000000\n");
}

/**
 * @tc.name: CheckBoxGroupPatternDumpInfo007
 * @tc.desc: Test DumpInfo when HasCheckBoxGroupCheckMarkSize is true.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternDumpInfo007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a frameNode with CheckBoxGroupCheckMarkSize set.
     */
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, 6, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateCheckBoxGroupCheckMarkSize(10.0_vp);
    frameNode->paintProperty_ = paintProperty;
    DumpLog::GetInstance().description_.clear();

    /**
     * @tc.steps: step2. Call DumpInfo.
     * @tc.expected: MarkSize description is added as the last entry.
     */
    pattern->DumpInfo();
    EXPECT_EQ(DumpLog::GetInstance().description_.back(), "MarkSize: 10.00vp\n");
}

/**
 * @tc.name: CheckBoxGroupPatternDumpInfo008
 * @tc.desc: Test DumpInfo when HasCheckBoxGroupCheckMarkWidth is true.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternDumpInfo008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a frameNode with CheckBoxGroupCheckMarkWidth set.
     */
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, 7, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateCheckBoxGroupCheckMarkWidth(10.0_vp);
    frameNode->paintProperty_ = paintProperty;
    DumpLog::GetInstance().description_.clear();

    /**
     * @tc.steps: step2. Call DumpInfo.
     * @tc.expected: MarkWidth description is added as the last entry.
     */
    pattern->DumpInfo();
    EXPECT_EQ(DumpLog::GetInstance().description_.back(), "MarkWidth: 10.00vp\n");
}

/**
 * @tc.name: CheckBoxGroupPatternDumpInfo009
 * @tc.desc: Test DumpInfo when HasCheckBoxGroupCheckMarkColor is true.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternDumpInfo009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a frameNode with CheckBoxGroupCheckMarkColor set to BLUE.
     */
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, 8, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateCheckBoxGroupCheckMarkColor(Color::BLUE);
    frameNode->paintProperty_ = paintProperty;
    DumpLog::GetInstance().description_.clear();

    /**
     * @tc.steps: step2. Call DumpInfo.
     * @tc.expected: MarkColor description is added as the last entry.
     */
    pattern->DumpInfo();
    EXPECT_EQ(DumpLog::GetInstance().description_.back(), "MarkColor: #FF0000FF\n");
}

/**
 * @tc.name: CheckBoxGroupPatternUpdateStateSkipFlag001
 * @tc.desc: Test UpdateState skip branch when HasChangeEvent is true and skipFlag_ is true.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternUpdateStateSkipFlag001, TestSize.Level1)
{
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = frameNode->GetEventHub<CheckBoxGroupEventHub>();
    ASSERT_NE(eventHub, nullptr);

    // Finish() already ran OnModifyDone -> UpdateState -> InitPreGroup, so preGroup_ equals the
    // current group name. Re-arm select/changeEvent/skipFlag_/updateFlag_ to reach the skip branch.
    auto paintProperty = frameNode->GetPaintProperty<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateCheckBoxGroupSelect(true);
    pattern->SetSkipFlag(true);
    pattern->SetUpdateFlag(true);
    auto changeEvent = [](const BaseEventInfo* info) {};
    eventHub->SetChangeEvent(changeEvent);
    EXPECT_TRUE(eventHub->HasChangeEvent());

    pattern->UpdateState();

    // Skip branch: skipFlag_ cleared, early return keeps updateFlag_ armed, select consumed.
    EXPECT_FALSE(pattern->skipFlag_);
    EXPECT_TRUE(pattern->updateFlag_);
    EXPECT_FALSE(paintProperty->HasCheckBoxGroupSelect());
}

/**
 * @tc.name: CheckBoxGroupPatternUpdateStateSkipFlag002
 * @tc.desc: Test UpdateState proceed path when the skip condition is false (no change event).
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternUpdateStateSkipFlag002, TestSize.Level1)
{
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = frameNode->GetEventHub<CheckBoxGroupEventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<CheckBoxGroupPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);

    paintProperty->UpdateCheckBoxGroupSelect(true);
    pattern->SetUpdateFlag(true);
    pattern->SetSkipFlag(false);
    EXPECT_FALSE(eventHub->HasChangeEvent());

    pattern->UpdateState();

    // Not skipped: updateFlag_ cleared after status propagation; selectStatus becomes ALL.
    EXPECT_FALSE(pattern->skipFlag_);
    EXPECT_FALSE(pattern->updateFlag_);
    EXPECT_EQ(paintProperty->GetSelectStatus(), CheckBoxGroupPaintProperty::SelectStatus::ALL);
}

/**
 * @tc.name: CheckBoxGroupPatternUpdateStatePreGroupDiff001
 * @tc.desc: Test UpdateState branch where preGroup differs from the current group name.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternUpdateStatePreGroupDiff001, TestSize.Level1)
{
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);

    // Finish set preGroup_ to the current group; overwrite to a stale value to force the
    // preGroup != group branch, which re-registers the group and syncs preGroup_.
    pattern->SetPreGroup(OLD_GROUP_NAME);
    ASSERT_NE(pattern->GetPreGroup().value_or(""), CHECKBOXGROUP_NAME);

    pattern->UpdateState();

    EXPECT_EQ(pattern->GetPreGroup().value_or(""), CHECKBOXGROUP_NAME);
}

/**
 * @tc.name: CheckBoxGroupPatternOnAfterModifyDoneList001
 * @tc.desc: Test OnAfterModifyDone initSelected path iterates the registered checkbox list.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternOnAfterModifyDoneList001, TestSize.Level1)
{
    auto groupFrameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, ELEMENT_ID_GROUP, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(groupFrameNode, nullptr);
    auto pattern = groupFrameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto groupEventHub = AceType::MakeRefPtr<CheckBoxGroupEventHub>();
    groupEventHub->SetGroupName(CHECKBOXGROUP_NAME);
    groupFrameNode->eventHub_ = groupEventHub;
    groupFrameNode->paintProperty_ = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    pattern->groupManager_ = GroupManager::GetGroupManager();
    ASSERT_NE(pattern->groupManager_.Upgrade(), nullptr);
    groupFrameNode->UpdateInspectorId(GROUP_INSPECTOR_ID);
    pattern->initSelected_ = true;

    // Register checkbox children so GetCheckboxList returns a non-empty list and the loop body
    // (reading each child's name) executes.
    auto registerChild = [&pattern](int32_t id, const std::string& name) {
        auto child = FrameNode::CreateFrameNode("Checkbox", id, AceType::MakeRefPtr<CheckBoxPattern>());
        EXPECT_NE(child, nullptr);
        auto childHub = AceType::MakeRefPtr<CheckBoxEventHub>();
        childHub->SetName(name);
        child->eventHub_ = childHub;
        child->paintProperty_ = AceType::MakeRefPtr<CheckBoxPaintProperty>();
        pattern->GetGroupManager()->AddCheckBoxToGroup(CHECKBOXGROUP_NAME, child);
        return child;
    };
    // Hold the returned RefPtrs for the duration of the test: GroupManager stores WeakPtr<FrameNode>
    // for each child, and GetCheckboxList Upgrades them — if the children are destroyed first the
    // WeakPtrs dangle and the list reads back empty.
    [[maybe_unused]] auto childA = registerChild(ELEMENT_ID_CHILD_A, CHILD_NAME_A);
    [[maybe_unused]] auto childB = registerChild(ELEMENT_ID_CHILD_B, CHILD_NAME_B);

    pattern->OnAfterModifyDone();

    EXPECT_TRUE(pattern->initSelected_);
    EXPECT_FALSE(groupFrameNode->GetInspectorId().value_or("").empty());
    auto list = pattern->GetGroupManager()->GetCheckboxList(CHECKBOXGROUP_NAME);
    EXPECT_EQ(static_cast<int>(list.size()), EXPECTED_CHILD_COUNT);
}

/**
 * @tc.name: CheckBoxGroupPatternInitializeModifierParam001
 * @tc.desc: Test InitializeModifierParam populates paint parameters from the CheckboxTheme.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternInitializeModifierParam001, TestSize.Level1)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto theme = AceType::MakeRefPtr<CheckboxTheme>();
    ASSERT_NE(theme, nullptr);
    theme->borderWidth_ = Dimension(THEME_BORDER_WIDTH_PX);
    theme->borderRadius_ = Dimension(THEME_BORDER_RADIUS_PX);
    theme->defaultWidth_ = Dimension(THEME_CHECK_MARK_SIZE_PX);
    theme->pointColor_ = THEME_POINT_COLOR;
    theme->activeColor_ = THEME_ACTIVE_COLOR;
    theme->inactiveColor_ = THEME_INACTIVE_COLOR;
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(theme));

    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, ELEMENT_ID_GROUP, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);

    CheckBoxGroupModifier::Parameters paintParameters;
    pattern->InitializeModifierParam(paintParameters);

    EXPECT_FLOAT_EQ(paintParameters.borderWidth, THEME_BORDER_WIDTH_PX);
    EXPECT_FLOAT_EQ(paintParameters.borderRadius, THEME_BORDER_RADIUS_PX);
    EXPECT_FLOAT_EQ(paintParameters.checkMarkPaintSize, THEME_CHECK_MARK_SIZE_PX);
    EXPECT_EQ(paintParameters.pointColor, THEME_POINT_COLOR);
    EXPECT_EQ(paintParameters.activeColor, THEME_ACTIVE_COLOR);
    EXPECT_EQ(paintParameters.inactiveColor, THEME_INACTIVE_COLOR);
    EXPECT_EQ(paintParameters.uiStatus, UIStatus::UNSELECTED);
    EXPECT_EQ(paintParameters.status, CheckBoxGroupPaintProperty::SelectStatus::NONE);
}

/**
 * @tc.name: CheckBoxGroupPatternFireBuilder001
 * @tc.desc: Test FireBuilder null-makeFunc path nulls a pre-existing content modifier node.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternFireBuilder001, TestSize.Level1)
{
    CheckBoxGroupModelNG checkBoxGroupModelNG;
    checkBoxGroupModelNG.Create(CHECKBOXGROUP_NAME);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);

    // makeFunc_ stays unset (default). A non-null content modifier node makes the inner
    // `if (contentModifierNode_)` branch null it and mark the host dirty.
    auto modifierNode = FrameNode::CreateFrameNode(
        "ContentModifier", ELEMENT_ID_MODIFIER, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(modifierNode, nullptr);
    pattern->contentModifierNode_ = modifierNode;
    EXPECT_NE(pattern->contentModifierNode_, nullptr);

    pattern->FireBuilder();
    EXPECT_EQ(pattern->contentModifierNode_, nullptr);

    // Second call with already-null node: inner branch skipped, no crash, still null.
    pattern->FireBuilder();
    EXPECT_EQ(pattern->contentModifierNode_, nullptr);
}

/**
 * @tc.name: CheckBoxGroupPatternOnAttachToMainTree001
 * @tc.desc: Test OnAttachToMainTree clears currentNavId_ under a non-NavDestinationContent parent.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternOnAttachToMainTree001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, ELEMENT_ID_GROUP, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = AceType::MakeRefPtr<CheckBoxGroupEventHub>();
    eventHub->SetGroupName(CHECKBOXGROUP_NAME);
    frameNode->eventHub_ = eventHub;
    frameNode->paintProperty_ = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    pattern->groupManager_ = GroupManager::GetGroupManager();

    auto parent = FrameNode::CreateFrameNode("STAGE", ELEMENT_ID_PARENT, AceType::MakeRefPtr<Pattern>());
    parent->AddChild(frameNode);
    pattern->currentNavId_ = PRESET_NAV_ID;

    // No NavDestinationContent ancestor -> post-loop branch clears the stale currentNavId_.
    pattern->OnAttachToMainTree();
    EXPECT_EQ(pattern->currentNavId_.value_or(""), "");
}

/**
 * @tc.name: CheckBoxGroupPatternOnAttachToMainTreeNavDest001
 * @tc.desc: Test OnAttachToMainTree sets currentNavId_ under a NavDestinationContent parent.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternOnAttachToMainTreeNavDest001, TestSize.Level1)
{
    auto frameNode = FrameNode::CreateFrameNode(
        V2::CHECKBOXGROUP_ETS_TAG, ELEMENT_ID_GROUP, AceType::MakeRefPtr<CheckBoxGroupPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<CheckBoxGroupPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = AceType::MakeRefPtr<CheckBoxGroupEventHub>();
    eventHub->SetGroupName(CHECKBOXGROUP_NAME);
    frameNode->eventHub_ = eventHub;
    frameNode->paintProperty_ = AceType::MakeRefPtr<CheckBoxGroupPaintProperty>();
    pattern->groupManager_ = GroupManager::GetGroupManager();

    auto navContent = FrameNode::CreateFrameNode(
        NAVDESTINATION_CONTENT_TAG, ELEMENT_ID_NAV_CONTENT, AceType::MakeRefPtr<Pattern>());
    navContent->AddChild(frameNode);

    // Parent chain contains a NavDestinationContent node -> currentNavId_ becomes its node id.
    pattern->OnAttachToMainTree();
    EXPECT_EQ(pattern->currentNavId_.value_or(""), std::to_string(ELEMENT_ID_NAV_CONTENT));
}

/**
 * @tc.name: CheckBoxGroupPatternSetCheckBoxStyle001
 * @tc.desc: Test SetCheckBoxStyle applies group style when checkbox style is unset (enter branch).
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternSetCheckBoxStyle001, TestSize.Level1)
{
    auto groupPattern = AceType::MakeRefPtr<CheckBoxGroupPattern>();
    ASSERT_NE(groupPattern, nullptr);

    auto checkboxNode = FrameNode::CreateFrameNode(
        "Checkbox", ELEMENT_ID_CHECKBOX, AceType::MakeRefPtr<CheckBoxPattern>());
    ASSERT_NE(checkboxNode, nullptr);
    auto paintProperty = AceType::MakeRefPtr<CheckBoxPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    checkboxNode->paintProperty_ = paintProperty;
    auto checkboxPattern = checkboxNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkboxPattern, nullptr);
    EXPECT_EQ(checkboxPattern->GetOriginalCheckboxStyle(), OriginalCheckBoxStyle::CIRCULAR_STYLE);
    EXPECT_FALSE(paintProperty->HasCheckBoxSelectedStyle());

    // Condition true (style unset) -> sets originalStyle NONE and applies the group style.
    groupPattern->SetCheckBoxStyle(paintProperty, checkboxNode, CheckBoxStyle::SQUARE_STYLE);
    EXPECT_EQ(checkboxPattern->GetOriginalCheckboxStyle(), OriginalCheckBoxStyle::NONE);
    EXPECT_EQ(paintProperty->GetCheckBoxSelectedStyleValue(), CheckBoxStyle::SQUARE_STYLE);
}

/**
 * @tc.name: CheckBoxGroupPatternSetCheckBoxStyle002
 * @tc.desc: Test SetCheckBoxStyle skips when style is set and originalStyle is not NONE.
 * @tc.type: FUNC
 */
HWTEST_F(CheckBoxGroupPatternTestNG, CheckBoxGroupPatternSetCheckBoxStyle002, TestSize.Level1)
{
    auto groupPattern = AceType::MakeRefPtr<CheckBoxGroupPattern>();
    ASSERT_NE(groupPattern, nullptr);

    auto checkboxNode = FrameNode::CreateFrameNode(
        "Checkbox", ELEMENT_ID_CHECKBOX, AceType::MakeRefPtr<CheckBoxPattern>());
    ASSERT_NE(checkboxNode, nullptr);
    auto paintProperty = AceType::MakeRefPtr<CheckBoxPaintProperty>();
    paintProperty->UpdateCheckBoxSelectedStyle(CheckBoxStyle::CIRCULAR_STYLE);
    checkboxNode->paintProperty_ = paintProperty;
    auto checkboxPattern = checkboxNode->GetPattern<CheckBoxPattern>();
    ASSERT_NE(checkboxPattern, nullptr);
    checkboxPattern->SetOriginalCheckboxStyle(OriginalCheckBoxStyle::CIRCULAR_STYLE);

    // Condition false (style set AND originalStyle != NONE) -> block skipped, values unchanged.
    groupPattern->SetCheckBoxStyle(paintProperty, checkboxNode, CheckBoxStyle::SQUARE_STYLE);
    EXPECT_EQ(checkboxPattern->GetOriginalCheckboxStyle(), OriginalCheckBoxStyle::CIRCULAR_STYLE);
    EXPECT_EQ(paintProperty->GetCheckBoxSelectedStyleValue(), CheckBoxStyle::CIRCULAR_STYLE);
}
} // namespace OHOS::Ace::NG
