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
#include "gtest/gtest.h"
#define protected public
#define private public

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/base/subwindow/mock_subwindow.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/subwindow/subwindow_manager.h"
#include "core/common/ace_engine.h"
#include "core/common/resource/resource_object.h"
#include "core/components/common/properties/border_image.h"
#include "core/components_ng/base/safe_area_inset_view.h"
#include "core/components_ng/base/view_abstract_model_ng.h"
#include "core/components_ng/base/popup_resource_type.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/components_ng/pattern/bubble/bubble_pattern.h"
#include "core/components_ng/pattern/menu/menu_manager.h"
#include "core/components_ng/pattern/menu/menu_theme.h"
#include "core/components_ng/pattern/menu/menu_view.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/sheet/sheet_style.h"
#include "core/components_ng/property/border_property.h"
#include "core/components_ng/property/safe_area_inset_property.h"
#include "core/event/key_event.h"
#include "ui/event/touch_event.h"

#undef private
#undef protected
using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
ViewAbstractModelNG viewAbstractModelNG;
const std::string TEST_TEXT = "testAccessibilityText";
const std::string TEST_DESCRIPTION = "testAccessibilityDescription";
const std::string TEST_IMPORTANCE = "yes";
const std::string TEST_HINT = "testAccessibilityTextHint";
const std::string TEST_PAGE_MODE = "testPageMode";
const std::string TEST_OTHER_PAGE_MODE = "testOtherPageMode";
const std::string TEST_STATE_DESCRIPTION = "testStateDescription";
const std::string TEST_INSPECTOR_KEY = "testInspectorKey";
const std::string TEST_RES_KEY = "testResKey";
const std::string TEST_BORDER_SRC = "borderImageSrc.png";
const std::string TEST_BUNDLE_NAME = "com.example.test";
const std::string TEST_MODULE_NAME = "entry";
} // namespace

class ViewAbstractModelTestFourNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void TearDown() override
    {
        ViewStackProcessor::GetInstance()->ClearStack();
        SubwindowManager::GetInstance()->subwindowMap_.clear();
        SubwindowManager::GetInstance()->instanceSubwindowMap_.clear();
    }
};

void ViewAbstractModelTestFourNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
}

void ViewAbstractModelTestFourNg::TearDownTestSuite()
{
    auto containerId = Container::CurrentId();
    if (AceEngine::Get().GetContainer(containerId) == MockContainer::Current()) {
        AceEngine::Get().RemoveContainer(containerId);
    }
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
    ViewStackProcessor::GetInstance()->ClearStack();
}

/**
 * @tc.name: RegisterRadiusesResObj001
 * @tc.desc: Test RegisterRadiusesResObj with topLeft key registers resource and reloads.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, RegisterRadiusesResObj001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register topLeft radius resource and reload it.
     * @tc.expected: Resource is registered and topLeft radius is updated.
     */
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(TEST_BUNDLE_NAME, TEST_MODULE_NAME, 0);
    ASSERT_NE(resObj, nullptr);
    NG::BorderRadiusProperty borderRadius;
    ViewAbstractModelNG::RegisterRadiusesResObj("borderRadius.topLeft", borderRadius, resObj);
    EXPECT_EQ(borderRadius.resMap_.size(), 1);
    borderRadius.ReloadResources();
    EXPECT_TRUE(borderRadius.radiusTopLeft.has_value());
    EXPECT_EQ(borderRadius.radiusTopLeft.value().Value(), 0.0);
    EXPECT_FALSE(borderRadius.radiusTopRight.has_value());
}

/**
 * @tc.name: RegisterRadiusesResObj002
 * @tc.desc: Test RegisterRadiusesResObj with topRight key registers resource and reloads.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, RegisterRadiusesResObj002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register topRight radius resource and reload it.
     * @tc.expected: Resource is registered and topRight radius is updated.
     */
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(TEST_BUNDLE_NAME, TEST_MODULE_NAME, 0);
    ASSERT_NE(resObj, nullptr);
    NG::BorderRadiusProperty borderRadius;
    ViewAbstractModelNG::RegisterRadiusesResObj("borderRadius.topRight", borderRadius, resObj);
    EXPECT_EQ(borderRadius.resMap_.size(), 1);
    borderRadius.ReloadResources();
    EXPECT_TRUE(borderRadius.radiusTopRight.has_value());
    EXPECT_EQ(borderRadius.radiusTopRight.value().Value(), 0.0);
    EXPECT_FALSE(borderRadius.radiusTopLeft.has_value());
}

/**
 * @tc.name: RegisterRadiusesResObj003
 * @tc.desc: Test RegisterRadiusesResObj with bottomLeft key registers resource and reloads.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, RegisterRadiusesResObj003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register bottomLeft radius resource and reload it.
     * @tc.expected: Resource is registered and bottomLeft radius is updated.
     */
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(TEST_BUNDLE_NAME, TEST_MODULE_NAME, 0);
    ASSERT_NE(resObj, nullptr);
    NG::BorderRadiusProperty borderRadius;
    ViewAbstractModelNG::RegisterRadiusesResObj("borderRadius.bottomLeft", borderRadius, resObj);
    EXPECT_EQ(borderRadius.resMap_.size(), 1);
    borderRadius.ReloadResources();
    EXPECT_TRUE(borderRadius.radiusBottomLeft.has_value());
    EXPECT_EQ(borderRadius.radiusBottomLeft.value().Value(), 0.0);
    EXPECT_FALSE(borderRadius.radiusBottomRight.has_value());
}

/**
 * @tc.name: RegisterRadiusesResObj004
 * @tc.desc: Test RegisterRadiusesResObj with bottomRight key registers resource and reloads.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, RegisterRadiusesResObj004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register bottomRight radius resource and reload it.
     * @tc.expected: Resource is registered and bottomRight radius is updated.
     */
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(TEST_BUNDLE_NAME, TEST_MODULE_NAME, 0);
    ASSERT_NE(resObj, nullptr);
    NG::BorderRadiusProperty borderRadius;
    ViewAbstractModelNG::RegisterRadiusesResObj("borderRadius.bottomRight", borderRadius, resObj);
    EXPECT_EQ(borderRadius.resMap_.size(), 1);
    borderRadius.ReloadResources();
    EXPECT_TRUE(borderRadius.radiusBottomRight.has_value());
    EXPECT_EQ(borderRadius.radiusBottomRight.value().Value(), 0.0);
    EXPECT_FALSE(borderRadius.radiusTopLeft.has_value());
}

/**
 * @tc.name: RegisterRadiusesResObj005
 * @tc.desc: Test RegisterRadiusesResObj with null resource and unknown key.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, RegisterRadiusesResObj005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Register with null resource object.
     * @tc.expected: Early return and no resource is registered.
     */
    NG::BorderRadiusProperty borderRadius;
    ViewAbstractModelNG::RegisterRadiusesResObj("borderRadius.topLeft", borderRadius, nullptr);
    EXPECT_EQ(borderRadius.resMap_.size(), 0);
    EXPECT_FALSE(borderRadius.HasResources());

    /**
     * @tc.steps: step2. Register with an unknown key and a valid resource object.
     * @tc.expected: Resource is registered but no radius branch is matched.
     */
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(TEST_BUNDLE_NAME, TEST_MODULE_NAME, 0);
    ASSERT_NE(resObj, nullptr);
    ViewAbstractModelNG::RegisterRadiusesResObj("", borderRadius, resObj);
    EXPECT_EQ(borderRadius.resMap_.size(), 1);
    borderRadius.ReloadResources();
    EXPECT_FALSE(borderRadius.radiusTopLeft.has_value());
    EXPECT_FALSE(borderRadius.radiusTopRight.has_value());
    EXPECT_FALSE(borderRadius.radiusBottomLeft.has_value());
    EXPECT_FALSE(borderRadius.radiusBottomRight.has_value());
}

/**
 * @tc.name: GetAccessibilityTextNullStates001
 * @tc.desc: Test GetAccessibilityText with null node, default node and text set node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, GetAccessibilityTextNullStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Get text with null frame node.
     * @tc.expected: Empty string is returned.
     */
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityText(nullptr), "");

    /**
     * @tc.steps: step2. Get text from a node without text.
     * @tc.expected: Empty string is returned.
     */
    const RefPtr<FrameNode> mainNode = FrameNode::CreateFrameNode("main", 21, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(mainNode, nullptr);
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityText(AceType::RawPtr(mainNode)), "");

    /**
     * @tc.steps: step3. Set text then read it back.
     * @tc.expected: The set text is returned.
     */
    ViewAbstractModelNG::SetAccessibilityText(AceType::RawPtr(mainNode), TEST_TEXT);
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityText(AceType::RawPtr(mainNode)), TEST_TEXT);
}

/**
 * @tc.name: GetAccessibilityDescriptionImportanceGroupNullStates001
 * @tc.desc: Test GetAccessibilityDescription/Importance/Group with null node, default node and value set node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, GetAccessibilityDescriptionImportanceGroupNullStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Get description, importance and group with null frame node.
     * @tc.expected: Empty string and false are returned.
     */
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityDescription(nullptr), "");
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityImportance(nullptr), "");
    EXPECT_FALSE(ViewAbstractModelNG::GetAccessibilityGroup(nullptr));

    /**
     * @tc.steps: step2. Get from a node whose property holds default values.
     * @tc.expected: Default values are returned.
     */
    const RefPtr<FrameNode> mainNode = FrameNode::CreateFrameNode("main", 22, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(mainNode, nullptr);
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityDescription(AceType::RawPtr(mainNode)), "");
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityImportance(AceType::RawPtr(mainNode)), "auto");
    EXPECT_FALSE(ViewAbstractModelNG::GetAccessibilityGroup(AceType::RawPtr(mainNode)));

    /**
     * @tc.steps: step3. Set values then get them back.
     * @tc.expected: The set values are returned.
     */
    ViewAbstractModelNG::SetAccessibilityDescription(AceType::RawPtr(mainNode), TEST_DESCRIPTION);
    ViewAbstractModelNG::SetAccessibilityImportance(AceType::RawPtr(mainNode), TEST_IMPORTANCE);
    ViewAbstractModelNG::SetAccessibilityGroup(AceType::RawPtr(mainNode), true);
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityDescription(AceType::RawPtr(mainNode)), TEST_DESCRIPTION);
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityImportance(AceType::RawPtr(mainNode)), TEST_IMPORTANCE);
    EXPECT_TRUE(ViewAbstractModelNG::GetAccessibilityGroup(AceType::RawPtr(mainNode)));
}

/**
 * @tc.name: SetAccessibilityTextAndHintStatic001
 * @tc.desc: Test static SetAccessibilityText and SetAccessibilityTextHint with null and valid node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetAccessibilityTextAndHintStatic001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call static setters with null frame node.
     * @tc.expected: Early return without crash.
     */
    ViewAbstractModelNG::SetAccessibilityText(nullptr, TEST_TEXT);
    ViewAbstractModelNG::SetAccessibilityTextHint(nullptr, TEST_HINT);

    /**
     * @tc.steps: step2. Call static setters with a valid frame node.
     * @tc.expected: Text and hint are written to the node property.
     */
    FrameNode frameNode("fourText", 23, AceType::MakeRefPtr<Pattern>());
    auto accessibilityProperty = frameNode.GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);

    ViewAbstractModelNG::SetAccessibilityText(&frameNode, TEST_TEXT);
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityText(&frameNode), TEST_TEXT);

    ViewAbstractModelNG::SetAccessibilityTextHint(&frameNode, TEST_HINT);
    EXPECT_EQ(accessibilityProperty->textTypeHint_, TEST_HINT);
}

/**
 * @tc.name: SetAccessibilityDescriptionStatic001
 * @tc.desc: Test static SetAccessibilityDescription with null and valid node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetAccessibilityDescriptionStatic001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call static setter with null frame node.
     * @tc.expected: Early return without crash.
     */
    ViewAbstractModelNG::SetAccessibilityDescription(nullptr, TEST_DESCRIPTION);

    /**
     * @tc.steps: step2. Call static setter with a valid frame node.
     * @tc.expected: Description is written to the node property.
     */
    FrameNode frameNode("fourDescription", 24, AceType::MakeRefPtr<Pattern>());
    auto accessibilityProperty = frameNode.GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);
    EXPECT_EQ(accessibilityProperty->GetAccessibilityDescription(), "");

    ViewAbstractModelNG::SetAccessibilityDescription(&frameNode, TEST_DESCRIPTION);
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityDescription(&frameNode), TEST_DESCRIPTION);
}

/**
 * @tc.name: SetAccessibilityNextFocusFamilyStatic001
 * @tc.desc: Test static importance, next focus id and next focus params setters.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetAccessibilityNextFocusFamilyStatic001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call static setters with null frame node.
     * @tc.expected: Early return without crash.
     */
    ViewAbstractModelNG::SetAccessibilityImportance(nullptr, TEST_IMPORTANCE);
    ViewAbstractModelNG::SetAccessibilityNextFocusId(nullptr, TEST_INSPECTOR_KEY);
    AccessibilityNextFocusParams params;
    params.nextFocusInspectorKey = TEST_INSPECTOR_KEY;
    params.descendantMode = true;
    ViewAbstractModelNG::SetAccessibilityNextFocusParams(nullptr, params);

    /**
     * @tc.steps: step2. Call static setters with a valid frame node.
     * @tc.expected: Importance is written to the node property.
     */
    FrameNode frameNode("fourNextFocus", 25, AceType::MakeRefPtr<Pattern>());
    auto accessibilityProperty = frameNode.GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);

    ViewAbstractModelNG::SetAccessibilityImportance(&frameNode, TEST_IMPORTANCE);
    EXPECT_EQ(ViewAbstractModelNG::GetAccessibilityImportance(&frameNode), TEST_IMPORTANCE);

    ViewAbstractModelNG::SetAccessibilityNextFocusId(&frameNode, TEST_INSPECTOR_KEY);
    ViewAbstractModelNG::SetAccessibilityNextFocusParams(&frameNode, params);
    EXPECT_NE(accessibilityProperty, nullptr);
}

/**
 * @tc.name: SetAccessibilityGroupFamilyStatic001
 * @tc.desc: Test static group, text preferred and group options setters.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetAccessibilityGroupFamilyStatic001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call static setters with null frame node.
     * @tc.expected: Early return without crash.
     */
    ViewAbstractModelNG::SetAccessibilityGroup(nullptr, true);
    ViewAbstractModelNG::SetAccessibilityTextPreferred(nullptr, true);
    AccessibilityGroupOptions groupOptions;
    groupOptions.accessibilityTextPreferred = true;
    ViewAbstractModelNG::SetAccessibilityGroupOptions(nullptr, groupOptions);

    /**
     * @tc.steps: step2. Call static setters with a valid frame node.
     * @tc.expected: Group state, text preferred and group options are updated.
     */
    FrameNode frameNode("fourGroup", 26, AceType::MakeRefPtr<Pattern>());
    auto accessibilityProperty = frameNode.GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);

    ViewAbstractModelNG::SetAccessibilityGroup(&frameNode, true);
    EXPECT_TRUE(accessibilityProperty->IsAccessibilityGroup());

    ViewAbstractModelNG::SetAccessibilityTextPreferred(&frameNode, true);
    EXPECT_TRUE(accessibilityProperty->accessibilityTextPreferred_);

    ViewAbstractModelNG::SetAccessibilityGroupOptions(&frameNode, groupOptions);
    EXPECT_TRUE(accessibilityProperty->GetAccessibilityGroupOptions().accessibilityTextPreferred);
}

/**
 * @tc.name: SetAccessibilityUseSamePageStatic001
 * @tc.desc: Test static SetAccessibilityUseSamePage with null node, same page and different page.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetAccessibilityUseSamePageStatic001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call static setter with null frame node.
     * @tc.expected: Early return without crash.
     */
    ViewAbstractModelNG::SetAccessibilityUseSamePage(nullptr, TEST_PAGE_MODE);

    /**
     * @tc.steps: step2. Call with the same page mode as current value.
     * @tc.expected: Early return and page mode keeps unchanged.
     */
    const RefPtr<FrameNode> mainNode = FrameNode::CreateFrameNode("main", 27, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(mainNode, nullptr);
    auto accessibilityProperty = mainNode->GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);
    accessibilityProperty->SetAccessibilitySamePage(TEST_PAGE_MODE);

    ViewAbstractModelNG::SetAccessibilityUseSamePage(AceType::RawPtr(mainNode), TEST_PAGE_MODE);
    EXPECT_EQ(accessibilityProperty->GetAccessibilitySamePage(), TEST_PAGE_MODE);

    /**
     * @tc.steps: step3. Call with a different page mode on a node with context.
     * @tc.expected: Page mode is updated and page mode send path is entered.
     */
    auto context = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    mainNode->AttachContext(AceType::RawPtr(context));
    ViewAbstractModelNG::SetAccessibilityUseSamePage(AceType::RawPtr(mainNode), TEST_OTHER_PAGE_MODE);
    EXPECT_EQ(accessibilityProperty->GetAccessibilitySamePage(), TEST_OTHER_PAGE_MODE);
}

/**
 * @tc.name: SetAccessibilityDefaultFocusStatic001
 * @tc.desc: Test static SetAccessibilityDefaultFocus with null node, node without context and node with context.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetAccessibilityDefaultFocusStatic001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call static setter with null frame node.
     * @tc.expected: Early return without crash.
     */
    ViewAbstractModelNG::SetAccessibilityDefaultFocus(nullptr, true);

    /**
     * @tc.steps: step2. Call static setter on a node without context.
     * @tc.expected: Null pipeline guard returns without crash.
     */
    const RefPtr<FrameNode> mainNode = FrameNode::CreateFrameNode("main", 28, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(mainNode, nullptr);
    ViewAbstractModelNG::SetAccessibilityDefaultFocus(AceType::RawPtr(mainNode), true);

    /**
     * @tc.steps: step3. Call static setter on a node with context.
     * @tc.expected: Node is added to the default focus list.
     */
    auto context = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    mainNode->AttachContext(AceType::RawPtr(context));
    ViewAbstractModelNG::SetAccessibilityDefaultFocus(AceType::RawPtr(mainNode), false);
    EXPECT_NE(mainNode->GetContext(), nullptr);
}

/**
 * @tc.name: SetAccessibilityResetFamilyStatic001
 * @tc.desc: Test static selected, checked, scroll triggerable, role reset paths and state description.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetAccessibilityResetFamilyStatic001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call reset family setters with null frame node.
     * @tc.expected: Early return without crash.
     */
    ViewAbstractModelNG::SetAccessibilitySelected(nullptr, true, true);
    ViewAbstractModelNG::SetAccessibilityChecked(nullptr, true, true);
    ViewAbstractModelNG::SetAccessibilityScrollTriggerable(nullptr, true, true);
    ViewAbstractModelNG::SetAccessibilityRole(nullptr, TEST_TEXT, true);
    ViewAbstractModelNG::SetAccessibilityFocusDrawLevel(nullptr, 1);
    ViewAbstractModelNG::SetAccessibilityStateDescription(nullptr, TEST_STATE_DESCRIPTION);

    /**
     * @tc.steps: step2. Reset user selected, checked, scroll triggerable and role values.
     * @tc.expected: All user values are reset.
     */
    FrameNode frameNode("fourReset", 29, AceType::MakeRefPtr<Pattern>());
    auto accessibilityProperty = frameNode.GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);
    accessibilityProperty->SetUserSelected(true);
    accessibilityProperty->SetUserCheckedType(true);
    accessibilityProperty->SetUserScrollTriggerable(true);
    accessibilityProperty->SetAccessibilityCustomRole(TEST_TEXT);

    ViewAbstractModelNG::SetAccessibilitySelected(&frameNode, false, true);
    EXPECT_FALSE(accessibilityProperty->isSelected_.has_value());
    ViewAbstractModelNG::SetAccessibilityChecked(&frameNode, false, true);
    EXPECT_FALSE(accessibilityProperty->checkedType_.has_value());
    ViewAbstractModelNG::SetAccessibilityScrollTriggerable(&frameNode, false, true);
    EXPECT_TRUE(accessibilityProperty->isUserScrollTriggerable_);
    ViewAbstractModelNG::SetAccessibilityRole(&frameNode, "", true);
    EXPECT_NE(accessibilityProperty->accessibilityCustomRole_, TEST_TEXT);

    /**
     * @tc.steps: step3. Set focus draw level and state description.
     * @tc.expected: State description is written to the node property.
     */
    ViewAbstractModelNG::SetAccessibilityFocusDrawLevel(&frameNode, 2);
    ViewAbstractModelNG::SetAccessibilityStateDescription(&frameNode, TEST_STATE_DESCRIPTION);
    EXPECT_EQ(accessibilityProperty->GetAccessibilityStateDescription(), TEST_STATE_DESCRIPTION);
}

/**
 * @tc.name: GetSheetContextThreeStates001
 * @tc.desc: Test GetSheetContext without instance id, with unknown instance id and with registered container.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, GetSheetContextThreeStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Get sheet context without instance id.
     * @tc.expected: Current context is returned.
     */
    NG::SheetStyle sheetStyle;
    auto context = viewAbstractModelNG.GetSheetContext(sheetStyle);
    EXPECT_NE(context, nullptr);

    /**
     * @tc.steps: step2. Get sheet context with an instance id without container.
     * @tc.expected: Null context is returned.
     */
    sheetStyle.instanceId = 40001;
    EXPECT_EQ(viewAbstractModelNG.GetSheetContext(sheetStyle), nullptr);

    /**
     * @tc.steps: step3. Register a container for the instance id and get context again.
     * @tc.expected: Context of the registered container is returned.
     */
    AceEngine& aceEngine = AceEngine::Get();
    aceEngine.AddContainer(sheetStyle.instanceId.value(), MockContainer::container_);
    EXPECT_NE(aceEngine.GetContainer(sheetStyle.instanceId.value()), nullptr);
    EXPECT_NE(viewAbstractModelNG.GetSheetContext(sheetStyle), nullptr);

    /**
     * @tc.steps: step4. Remove the container and get context again.
     * @tc.expected: Null context is returned.
     */
    aceEngine.RemoveContainer(sheetStyle.instanceId.value());
    EXPECT_EQ(viewAbstractModelNG.GetSheetContext(sheetStyle), nullptr);
}

/**
 * @tc.name: BindSheetEarlyExitStates001
 * @tc.desc: Test BindSheet early exits with empty stack and null sheet context.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, BindSheetEarlyExitStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Bind sheet without a main frame node.
     * @tc.expected: Early return without crash.
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    NG::SheetStyle sheetStyle;
    viewAbstractModelNG.BindSheet(true, nullptr, nullptr, nullptr, sheetStyle, nullptr, nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);

    /**
     * @tc.steps: step2. Bind sheet with a target node but unknown instance id.
     * @tc.expected: Null sheet context guard returns without crash.
     */
    const RefPtr<FrameNode> mainNode = FrameNode::CreateFrameNode("main", 30, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(mainNode, nullptr);
    ViewStackProcessor::GetInstance()->Push(mainNode);
    sheetStyle.instanceId = 40002;
    viewAbstractModelNG.BindSheet(true, nullptr, nullptr, nullptr, sheetStyle, nullptr, nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);

    /**
     * @tc.steps: step3. Bind sheet with sub window style and unknown instance id.
     * @tc.expected: Null sheet context guard returns without crash.
     */
    NG::SheetStyle subwindowStyle;
    subwindowStyle.instanceId = 40002;
    subwindowStyle.showInSubWindow = true;
    viewAbstractModelNG.BindSheet(false, nullptr, nullptr, nullptr, subwindowStyle, nullptr, nullptr, nullptr,
        nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
    EXPECT_NE(mainNode, nullptr);
}

/**
 * @tc.name: SetSafeAreaInsetEarlyStates001
 * @tc.desc: Test SetSafeAreaInset with empty stack, empty options and edges without builders.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetSafeAreaInsetEarlyStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call the stack based overload with an empty stack.
     * @tc.expected: Null main frame node guard returns without crash.
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    SafeAreaInsetOptions options;
    SafeAreaInsetBuilderArray builders;
    ViewAbstractModelNG::SetSafeAreaInset(options, std::move(builders));

    /**
     * @tc.steps: step2. Call the frame node overload with a null frame node.
     * @tc.expected: Null frame node guard returns without crash.
     */
    ViewAbstractModelNG::SetSafeAreaInset(nullptr, options, std::move(builders));

    /**
     * @tc.steps: step3. Call with empty options on a valid node.
     * @tc.expected: Empty options trigger the reset path without crash.
     */
    const RefPtr<FrameNode> mainNode = FrameNode::CreateFrameNode("main", 31, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(mainNode, nullptr);
    ViewAbstractModelNG::SetSafeAreaInset(AceType::RawPtr(mainNode), options, std::move(builders));
    EXPECT_EQ(mainNode->GetSafeAreaInsetNode(), nullptr);

    /**
     * @tc.steps: step4. Call with an edge option but an empty builder.
     * @tc.expected: The edge is dropped and the reset path runs without crash.
     */
    SafeAreaInsetOptions edgeOptions;
    edgeOptions.edges[0] = SafeAreaInsetEdgeOptions {};
    SafeAreaInsetBuilderArray emptyBuilders;
    ViewAbstractModelNG::SetSafeAreaInset(AceType::RawPtr(mainNode), edgeOptions, std::move(emptyBuilders));
    EXPECT_EQ(mainNode->GetSafeAreaInsetNode(), nullptr);
}

/**
 * @tc.name: SetSafeAreaInsetBuilderStates001
 * @tc.desc: Test SetSafeAreaInset with a builder producing content and a builder producing nothing.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetSafeAreaInsetBuilderStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Set safe area inset with a builder that pushes content node.
     * @tc.expected: Safe area inset node is created for the host node.
     */
    const RefPtr<FrameNode> mainNode = FrameNode::CreateFrameNode("main", 32, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(mainNode, nullptr);
    const RefPtr<FrameNode> contentNode =
        FrameNode::CreateFrameNode("fourSafeAreaContent", 33, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(contentNode, nullptr);
    SafeAreaInsetOptions options;
    options.edges[0] = SafeAreaInsetEdgeOptions {};
    SafeAreaInsetBuilderArray builders;
    builders[0] = [contentNode]() { ViewStackProcessor::GetInstance()->Push(contentNode); };
    ViewAbstractModelNG::SetSafeAreaInset(AceType::RawPtr(mainNode), options, std::move(builders));
    EXPECT_NE(mainNode->GetSafeAreaInsetNode(), nullptr);

    /**
     * @tc.steps: step2. Set safe area inset with a builder that pushes nothing.
     * @tc.expected: Content is empty so the previous inset is reset.
     */
    SafeAreaInsetOptions bottomOptions;
    bottomOptions.edges[2] = SafeAreaInsetEdgeOptions {};
    SafeAreaInsetBuilderArray emptyBuilders;
    emptyBuilders[2] = []() {};
    ViewAbstractModelNG::SetSafeAreaInset(AceType::RawPtr(mainNode), bottomOptions, std::move(emptyBuilders));
    EXPECT_EQ(mainNode->GetSafeAreaInsetNode(), nullptr);
}

/**
 * @tc.name: SetBorderImageBitsetStates001
 * @tc.desc: Test SetBorderImage with null border image, empty bitset and all bits.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetBorderImageBitsetStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare a main frame node and a border image.
     */
    const RefPtr<FrameNode> mainNode = FrameNode::CreateFrameNode("main", 34, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(mainNode, nullptr);
    ViewStackProcessor::GetInstance()->Push(mainNode);
    auto renderContext = mainNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto borderImage = AceType::MakeRefPtr<BorderImage>(TEST_BORDER_SRC);
    ASSERT_NE(borderImage, nullptr);
    borderImage->SetBundleName(TEST_BUNDLE_NAME);
    borderImage->SetModuleName(TEST_MODULE_NAME);

    /**
     * @tc.steps: step2. Set border image with a null border image.
     * @tc.expected: Null guard returns without crash.
     */
    viewAbstractModelNG.SetBorderImage(nullptr, BorderImage::OUTSET_BIT);
    EXPECT_FALSE(renderContext->GetHasBorderImageOutset().value_or(false));

    /**
     * @tc.steps: step3. Set border image with no bit set.
     * @tc.expected: All border image flags keep false.
     */
    viewAbstractModelNG.SetBorderImage(borderImage, 0);
    EXPECT_FALSE(renderContext->GetHasBorderImageOutset().value_or(false));
    EXPECT_FALSE(renderContext->GetHasBorderImageSlice().value_or(false));
    EXPECT_FALSE(renderContext->GetHasBorderImageRepeat().value_or(false));
    EXPECT_FALSE(renderContext->GetHasBorderImageWidth().value_or(false));
    EXPECT_FALSE(renderContext->GetBorderImageSource().has_value());

    /**
     * @tc.steps: step4. Set border image with all bits set.
     * @tc.expected: All border image flags become true and source is set.
     */
    uint8_t allBits = BorderImage::SOURCE_BIT | BorderImage::OUTSET_BIT | BorderImage::SLICE_BIT |
        BorderImage::REPEAT_BIT | BorderImage::WIDTH_BIT;
    viewAbstractModelNG.SetBorderImage(borderImage, allBits);
    EXPECT_TRUE(renderContext->GetHasBorderImageOutset().value_or(false));
    EXPECT_TRUE(renderContext->GetHasBorderImageSlice().value_or(false));
    EXPECT_TRUE(renderContext->GetHasBorderImageRepeat().value_or(false));
    EXPECT_TRUE(renderContext->GetHasBorderImageWidth().value_or(false));
    EXPECT_TRUE(renderContext->GetBorderImageSource().has_value());
}

/**
 * @tc.name: SetOnKeyPreImeOverloads001
 * @tc.desc: Test SetOnKeyPreIme stack based overload and frame node overload.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, SetOnKeyPreImeOverloads001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call the stack based overload with an empty stack.
     * @tc.expected: Null focus hub guard returns without crash.
     */
    ViewStackProcessor::GetInstance()->ClearStack();
    OnKeyConsumeFunc onKeyCallback = [](KeyEventInfo& event) { return true; };
    viewAbstractModelNG.SetOnKeyPreIme(std::move(onKeyCallback));

    /**
     * @tc.steps: step2. Call the frame node overload with a valid frame node.
     * @tc.expected: On key pre ime callback is registered on the focus hub.
     */
    const RefPtr<FrameNode> mainNode = FrameNode::CreateFrameNode("main", 35, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(mainNode, nullptr);
    auto focusHub = mainNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    OnKeyConsumeFunc validNodeCallback = [](KeyEventInfo& event) { return true; };
    ViewAbstractModelNG::SetOnKeyPreIme(AceType::RawPtr(mainNode), std::move(validNodeCallback));
    EXPECT_NE(focusHub->GetOnKeyPreIme(), nullptr);

    /**
     * @tc.steps: step3. Call the stack based overload with the node pushed.
     * @tc.expected: Callback is registered through the main frame node focus hub.
     */
    ViewStackProcessor::GetInstance()->Push(mainNode);
    OnKeyConsumeFunc stackCallback = [](KeyEventInfo& event) { return false; };
    viewAbstractModelNG.SetOnKeyPreIme(std::move(stackCallback));
    EXPECT_NE(focusHub->GetOnKeyPreIme(), nullptr);
}

/**
 * @tc.name: CreateWithDimensionResourceObjStates001
 * @tc.desc: Test CreateWithDimensionResourceObj with null node, plain pattern, null and valid resource object.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, CreateWithDimensionResourceObjStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare a dimension resource object.
     */
    std::vector<ResourceObjectParams> params = { { "", ResourceObjectParamType::NONE } };
    auto resObj = AceType::MakeRefPtr<ResourceObject>(0, 10007, params, "", "", 0);
    ASSERT_NE(resObj, nullptr);

    /**
     * @tc.steps: step2. Call with a null frame node.
     * @tc.expected: Null frame node guard returns without crash.
     */
    ViewAbstractModelNG::CreateWithDimensionResourceObj(nullptr, resObj, POPUP_OPTIONTYPE_WIDTH);

    /**
     * @tc.steps: step3. Call with a plain pattern node.
     * @tc.expected: Null bubble pattern guard returns without crash.
     */
    const RefPtr<FrameNode> plainNode = FrameNode::CreateFrameNode("plain", 36, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(plainNode, nullptr);
    ViewAbstractModelNG::CreateWithDimensionResourceObj(plainNode, resObj, POPUP_OPTIONTYPE_WIDTH);

    /**
     * @tc.steps: step4. Call with a bubble node and a null resource object.
     * @tc.expected: Old resource is removed and null guard returns without crash.
     */
    const RefPtr<FrameNode> bubbleNode = FrameNode::CreateFrameNode(
        V2::POPUP_ETS_TAG, 37, AceType::MakeRefPtr<BubblePattern>(), true);
    ASSERT_NE(bubbleNode, nullptr);
    auto pattern = bubbleNode->GetPattern<BubblePattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetPopupParam(AceType::MakeRefPtr<PopupParam>());
    ViewAbstractModelNG::CreateWithDimensionResourceObj(bubbleNode, nullptr, POPUP_OPTIONTYPE_WIDTH);
    EXPECT_EQ(pattern->GetResCacheMapByKey("popupOptionswidth"), "");

    /**
     * @tc.steps: step5. Call with a bubble node and a valid resource object.
     * @tc.expected: Resource object is registered on the bubble pattern.
     */
    ViewAbstractModelNG::CreateWithDimensionResourceObj(bubbleNode, resObj, POPUP_OPTIONTYPE_WIDTH);
    ASSERT_NE(pattern->resourceMgr_, nullptr);
}

/**
 * @tc.name: RemoveResObjStates001
 * @tc.desc: Test RemoveResObj with config change perform disabled, null node and valid nodes.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, RemoveResObjStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call with config change perform disabled.
     * @tc.expected: Early return without crash.
     */
    EXPECT_FALSE(SystemProperties::ConfigChangePerform());
    const RefPtr<FrameNode> plainNode = FrameNode::CreateFrameNode("plain", 38, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(plainNode, nullptr);
    ViewAbstractModelNG::RemoveResObj(AceType::RawPtr(plainNode), TEST_RES_KEY);

    /**
     * @tc.steps: step2. Enable config change perform and call with a null frame node.
     * @tc.expected: Null frame node guard returns without crash.
     */
    g_isConfigChangePerform = true;
    ViewAbstractModelNG::RemoveResObj(nullptr, TEST_RES_KEY);

    /**
     * @tc.steps: step3. Call with a plain pattern node and a bubble pattern node.
     * @tc.expected: Pattern remove resource paths run without crash.
     */
    ViewAbstractModelNG::RemoveResObj(AceType::RawPtr(plainNode), TEST_RES_KEY);
    const RefPtr<FrameNode> bubbleNode = FrameNode::CreateFrameNode(
        V2::POPUP_ETS_TAG, 39, AceType::MakeRefPtr<BubblePattern>(), true);
    ASSERT_NE(bubbleNode, nullptr);
    ViewAbstractModelNG::RemoveResObj(AceType::RawPtr(bubbleNode), TEST_RES_KEY);
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: BindContextMenuWithLongPressOptions001
 * @tc.desc: Test BindContextMenuWithLongPressOptions with a null target node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, BindContextMenuWithLongPressOptions001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Call with a null target node.
     * @tc.expected: Null target node guard returns without crash.
     */
    MenuParam menuParam;
    std::vector<NG::OptionParam> params;
    params.push_back(OptionParam());
    ViewAbstractModelNG::BindContextMenuWithLongPressOptions(nullptr, std::move(params), menuParam, nullptr);
    EXPECT_EQ(menuParam.previewMode, MenuPreviewMode::NONE);
    EXPECT_FALSE(menuParam.enableArrow.has_value());
}

/**
 * @tc.name: BindContextMenuWithLongPressOptions002
 * @tc.desc: Test BindContextMenuWithLongPressOptions with preview mode none.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, BindContextMenuWithLongPressOptions002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Bind context menu with long press options in none preview mode.
     * @tc.expected: Long press event is bound and enable arrow keeps default.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 40, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto gestureHub = targetNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    MenuParam menuParam;
    std::vector<NG::OptionParam> params;
    params.push_back(OptionParam());
    std::function<void()> previewBuildFunc = nullptr;
    ViewAbstractModelNG::BindContextMenuWithLongPressOptions(
        targetNode, std::move(params), menuParam, std::move(previewBuildFunc));
    EXPECT_EQ(gestureHub->GetPreviewMode(), MenuPreviewMode::NONE);
    EXPECT_FALSE(menuParam.enableArrow.has_value());
    EXPECT_NE(gestureHub->GetLongPressEventActuator(), nullptr);
}

/**
 * @tc.name: BindContextMenuWithLongPressOptions003
 * @tc.desc: Test BindContextMenuWithLongPressOptions with image preview mode.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, BindContextMenuWithLongPressOptions003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Bind context menu with long press options in image preview mode.
     * @tc.expected: Preview mode is set and enable arrow is disabled.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 41, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto gestureHub = targetNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    MenuParam menuParam;
    menuParam.previewMode = MenuPreviewMode::IMAGE;
    menuParam.isShowHoverImage = false;
    std::vector<NG::OptionParam> params;
    params.push_back(OptionParam());
    std::function<void()> previewBuildFunc = nullptr;
    ViewAbstractModelNG::BindContextMenuWithLongPressOptions(
        targetNode, std::move(params), menuParam, std::move(previewBuildFunc));
    EXPECT_EQ(gestureHub->GetPreviewMode(), MenuPreviewMode::IMAGE);
    ASSERT_TRUE(menuParam.enableArrow.has_value());
    EXPECT_FALSE(menuParam.enableArrow.value());
    EXPECT_NE(gestureHub->GetLongPressEventActuator(), nullptr);
}

/**
 * @tc.name: BindContextMenuWithLongPressOptions004
 * @tc.desc: Test BindContextMenuWithLongPressOptions with hover image and a preview builder.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelTestFourNg, BindContextMenuWithLongPressOptions004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Bind context menu with hover image and a preview builder.
     * @tc.expected: Hover long press duration branch runs and long press event is bound.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 42, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto gestureHub = targetNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    MenuParam menuParam;
    menuParam.previewMode = MenuPreviewMode::NONE;
    menuParam.isShowHoverImage = true;
    std::vector<NG::OptionParam> params;
    params.push_back(OptionParam());
    std::function<void()> previewBuildFunc = []() {};
    ViewAbstractModelNG::BindContextMenuWithLongPressOptions(
        targetNode, std::move(params), menuParam, std::move(previewBuildFunc));
    EXPECT_EQ(gestureHub->GetPreviewMode(), MenuPreviewMode::NONE);
    EXPECT_FALSE(menuParam.enableArrow.has_value());
    EXPECT_NE(gestureHub->GetLongPressEventActuator(), nullptr);
    EXPECT_NE(targetNode, nullptr);
}
} // namespace OHOS::Ace::NG
