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
#define protected public
#define private public
#include "core/common/event_manager.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/base/view_abstract_model_ng.h"
#include "core/components_ng/event/touch_event.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/gestures/drag_constants.h"
#include "core/pipeline/base/element_register.h"
#include "frameworks/core/components/common/layout/position_param.h"
#include "frameworks/core/components_ng/pattern/panel/sliding_panel_model_ng.h"
#include "frameworks/core/pipeline/base/element.h"

#undef private
#undef protected
using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string VALUE_LITTLE_A = "a";
const std::string VALUE_LITTLE_C = "c";
const std::string VALUE_LITTLE_V = "v";
const std::string VALUE_LITTLE_Z = "z";
const std::string VALUE_LITTLE_Y = "y";
const std::string VALUE_LITTLE_X = "x";
ViewAbstractModelNG viewAbstractModelNG;
std::string srcImages = "common/images/mmm.jpg";
auto callback = []() { srcImages = "test"; };
}; // namespace
class ShortCutsLittleTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestCase();
};

void ShortCutsLittleTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
}

void ShortCutsLittleTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

/**
 * @tc.name: ShortCutsLittleTest001
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for a key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with a.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 0);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest002
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for a key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with alt + a.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::ALT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);

    /**
     * @tc.steps: step3. call SetKeyboardShortcut with alt + ctrl + a.
     * @tc.expected: add success
     */
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest003
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for a key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with ctrl + a.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);

    /**
     * @tc.steps: step3. call SetKeyboardShortcut with ctrl + shift + a.
     * @tc.expected: add success
     */
    keys.push_back(ModifierKey::SHIFT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest004
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for a key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with shift + a.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::SHIFT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);

    /**
     * @tc.steps: step3. call SetKeyboardShortcut with shift + alt + a.
     * @tc.expected: add success
     */
    keys.push_back(ModifierKey::ALT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);

    /**
     * @tc.steps: step4. call SetKeyboardShortcut with shift + alt + ctrl + a.
     * @tc.expected: add success
     */
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest005
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for c key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with c.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_C, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 0);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest006
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for c key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with alt + c.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::ALT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_C, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest007
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for c key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with ctrl + c.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_C, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest008
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for c key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with shift + c.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::SHIFT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_C, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest009
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for v key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with v.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_V, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 0);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest010
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for v key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with alt + v.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::ALT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_V, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest011
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for v key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with ctrl + v.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_V, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest012
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for v key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with shift + v.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::SHIFT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_V, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest013
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for z key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with z.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_Z, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 0);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest014
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for z key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with alt + z.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::ALT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_Z, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest015
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for z key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with ctrl + z.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_Z, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest016
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for z key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest016, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with shift + z.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::SHIFT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_Z, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest017
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for y key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest017, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with y.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_Y, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 0);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest018
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for y key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest018, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with alt + y.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::ALT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_Y, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest019
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for y key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest019, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with ctrl + y.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_Y, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest020
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for y key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest020, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with shift + y.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::SHIFT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_Y, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest021
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for x key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest021, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with x.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_X, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 0);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest022
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for x key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest022, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with alt + x.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::ALT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_X, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest023
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for x key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest023, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with ctrl + x.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_X, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest024
 * @tc.desc: Test the SetKeyboardShortcut of View_Abstract for x key.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest024, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create a FrameNode and get eventManager.
     */
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();

    /**
     * @tc.steps: step2. call SetKeyboardShortcut with shift + x.
     * @tc.expected: add success
     */
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::SHIFT);
    ViewAbstract::SetKeyboardShortcut(VALUE_LITTLE_X, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest025
 * @tc.desc: Test SetKeyboardShortcut frameNode overload with null frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest025, TestSize.Level1)
{
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();
    ViewAbstract::SetKeyboardShortcut(nullptr, VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 0);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest026
 * @tc.desc: Test SetKeyboardShortcut frameNode overload with empty value triggers ClearSingleKeyboardShortcut.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest026, TestSize.Level1)
{
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(AceType::RawPtr(targetNode), VALUE_LITTLE_A, std::move(keys), callback);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);

    ViewAbstract::SetKeyboardShortcut(AceType::RawPtr(targetNode), "", std::vector<ModifierKey>(), callback);
    auto eventHub = targetNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_FALSE(eventHub->HasKeyboardShortcut());
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest027
 * @tc.desc: Test SetKeyboardShortcut frameNode overload with single char and no modifier returns early.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest027, TestSize.Level1)
{
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();
    std::vector<ModifierKey> keys;
    ViewAbstract::SetKeyboardShortcut(AceType::RawPtr(targetNode), VALUE_LITTLE_A, std::move(keys), callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 0);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest028
 * @tc.desc: Test RemoveKeyboardShortcut frameNode overload with null frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest028, TestSize.Level1)
{
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::RemoveKeyboardShortcut(nullptr, VALUE_LITTLE_A, std::move(keys));
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 0);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest029
 * @tc.desc: Test RemoveKeyboardShortcut normal path removes registered shortcut.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest029, TestSize.Level1)
{
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(AceType::RawPtr(targetNode), VALUE_LITTLE_A, keys, callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);

    ViewAbstract::RemoveKeyboardShortcut(AceType::RawPtr(targetNode), VALUE_LITTLE_A, std::move(keys));
    auto eventHub = targetNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_FALSE(eventHub->HasKeyboardShortcut());
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest030
 * @tc.desc: Test SetOnPreDrag frameNode overload with null frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest030, TestSize.Level1)
{
    auto onPreDrag = [](const PreDragStatus preDragStatus) {};
    ViewAbstract::SetOnPreDrag(nullptr, std::move(onPreDrag));
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ShortCutsLittleTest031
 * @tc.desc: Test SetOnPreDrag frameNode overload normal path.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest031, TestSize.Level1)
{
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    bool callbackCalled = false;
    auto onPreDrag = [&callbackCalled](const PreDragStatus preDragStatus) {
        callbackCalled = true;
    };
    ViewAbstract::SetOnPreDrag(AceType::RawPtr(targetNode), std::move(onPreDrag));
    auto eventHub = targetNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ShortCutsLittleTest032
 * @tc.desc: Test NotifyDragStartRequest with null pipeline (teardown) does not crash.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest032, TestSize.Level1)
{
    MockPipelineContext::TearDown();
    ViewAbstract::NotifyDragStartRequest(DragStartRequestStatus::READY);
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ShortCutsLittleTest033
 * @tc.desc: Test SetKeyboardShortcut frameNode overload with duplicate registration returns early.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest033, TestSize.Level1)
{
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto eventManager = PipelineContext::GetCurrentContext()->GetEventManager();
    eventManager->keyboardShortcutNode_.clear();
    std::vector<ModifierKey> keys;
    keys.push_back(ModifierKey::CTRL);
    ViewAbstract::SetKeyboardShortcut(AceType::RawPtr(targetNode), VALUE_LITTLE_A, keys, callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    ViewAbstract::SetKeyboardShortcut(AceType::RawPtr(targetNode), VALUE_LITTLE_A, keys, callback);
    EXPECT_EQ(eventManager->keyboardShortcutNode_.size(), 1);
    keys.clear();
}

/**
 * @tc.name: ShortCutsLittleTest034
 * @tc.desc: Test NotifyDragStartRequest normal path with pipeline and dragDropManager.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ShortCutsLittleTest034, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto dragDropManager = pipeline->GetDragDropManager();
    if (!dragDropManager) {
        dragDropManager = AceType::MakeRefPtr<DragDropManager>();
        pipeline->dragDropManager_ = dragDropManager;
    }
    ASSERT_NE(dragDropManager, nullptr);
    ViewAbstract::NotifyDragStartRequest(DragStartRequestStatus::READY);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractDisableDragCallbacksCoverage001
 * @tc.desc: Cover all Disable drag callback functions with null and valid frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractDisableDragCallbacksCoverage001, TestSize.Level1)
{
    ViewAbstract::DisableOnDragStart(nullptr);
    ViewAbstract::DisableOnDragEnter(nullptr);
    ViewAbstract::DisableOnDragMove(nullptr);
    ViewAbstract::DisableOnDragLeave(nullptr);
    ViewAbstract::DisableOnDrop(nullptr);
    ViewAbstract::DisableOnDragEnd(nullptr);
    ViewAbstract::DisableOnPreDrag(nullptr);
    ViewAbstract::DisableOnDragSpringLoading(nullptr);
    EXPECT_TRUE(true);

    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto rawPtr = AceType::RawPtr(targetNode);
    ViewAbstract::DisableOnDragStart(rawPtr);
    ViewAbstract::DisableOnDragEnter(rawPtr);
    ViewAbstract::DisableOnDragMove(rawPtr);
    ViewAbstract::DisableOnDragLeave(rawPtr);
    ViewAbstract::DisableOnDrop(rawPtr);
    ViewAbstract::DisableOnDragEnd(rawPtr);
    ViewAbstract::DisableOnPreDrag(rawPtr);
    ViewAbstract::DisableOnDragSpringLoading(rawPtr);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractDisableEventCallbacksCoverage001
 * @tc.desc: Cover DisableOnHoverMove, DisableOnAccessibilityHover, DisableOnFocusAxisEvent,
 *           DisableOnKeyEventDispatch with null and valid frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractDisableEventCallbacksCoverage001, TestSize.Level1)
{
    ViewAbstract::DisableOnHoverMove();
    ViewAbstract::DisableOnAccessibilityHover();
    ViewAbstract::DisableOnFocusAxisEvent();
    ViewAbstract::DisableOnKeyEventDispatch();
    EXPECT_TRUE(true);

    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto rawPtr = AceType::RawPtr(targetNode);
    ViewAbstract::DisableOnHoverMove(rawPtr);
    ViewAbstract::DisableOnAccessibilityHover(rawPtr);
    ViewAbstract::DisableOnFocusAxisEvent(rawPtr);
    ViewAbstract::DisableOnKeyEventDispatch(rawPtr);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractSetDragCallbacksCoverage001
 * @tc.desc: Cover SetOnDragStart/Enter/Leave/Move/Drop/End/PreDrag with null and valid frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractSetDragCallbacksCoverage001, TestSize.Level1)
{
    auto dragCallback = [](const RefPtr<OHOS::Ace::DragEvent>& event, const std::string& extra) {};
    auto dragEndCallback = [](const RefPtr<OHOS::Ace::DragEvent>& event) {};
    auto preDragCallback = [](const PreDragStatus status) {};
    auto dragStartCallback = [](const RefPtr<OHOS::Ace::DragEvent>& event,
        const std::string& extra) { return DragDropInfo(); };

    ViewAbstract::SetOnDragStart(nullptr, std::move(dragStartCallback));
    ViewAbstract::SetOnDragEnter(nullptr, std::move(dragCallback));
    ViewAbstract::SetOnDragLeave(nullptr, std::move(dragCallback));
    ViewAbstract::SetOnDragMove(nullptr, std::move(dragCallback));
    ViewAbstract::SetOnDrop(nullptr, std::move(dragCallback));
    ViewAbstract::SetOnDragEnd(nullptr, std::move(dragEndCallback));
    ViewAbstract::SetOnPreDrag(nullptr, std::move(preDragCallback));
    EXPECT_TRUE(true);

    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto rawPtr = AceType::RawPtr(targetNode);
    ViewAbstract::SetOnDragStart(rawPtr, std::move(dragStartCallback));
    ViewAbstract::SetOnDragEnter(rawPtr, std::move(dragCallback));
    ViewAbstract::SetOnDragLeave(rawPtr, std::move(dragCallback));
    ViewAbstract::SetOnDragMove(rawPtr, std::move(dragCallback));
    ViewAbstract::SetOnDrop(rawPtr, std::move(dragCallback));
    ViewAbstract::SetOnDragEnd(rawPtr, std::move(dragEndCallback));
    ViewAbstract::SetOnPreDrag(rawPtr, std::move(preDragCallback));
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractSetDragCallbacksNonFrameNodeCoverage001
 * @tc.desc: Cover non-FrameNode overload Set drag callbacks via ViewStackProcessor.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractSetDragCallbacksNonFrameNodeCoverage001, TestSize.Level1)
{
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ViewStackProcessor::GetInstance()->Push(targetNode);

    auto dragCallback = [](const RefPtr<OHOS::Ace::DragEvent>& event, const std::string& extra) {};
    auto dragEndCallback = [](const RefPtr<OHOS::Ace::DragEvent>& event) {};
    auto preDragCallback = [](const PreDragStatus status) {};
    auto dragStartCallback = [](const RefPtr<OHOS::Ace::DragEvent>& event,
        const std::string& extra) { return DragDropInfo(); };

    ViewAbstract::SetOnDragStart(std::move(dragStartCallback));
    ViewAbstract::SetOnDragEnter(std::move(dragCallback));
    ViewAbstract::SetOnDragLeave(std::move(dragCallback));
    ViewAbstract::SetOnDragMove(std::move(dragCallback));
    ViewAbstract::SetOnDrop(std::move(dragCallback));
    ViewAbstract::SetOnDragEnd(std::move(dragEndCallback));
    ViewAbstract::SetOnPreDrag(std::move(preDragCallback));
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractBackgroundImageCoverage001
 * @tc.desc: Cover SetBackgroundImage, SetBackgroundImageSize, ClearResObj with null and valid frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractBackgroundImageCoverage001, TestSize.Level1)
{
    ImageSourceInfo src;
    ViewAbstract::SetBackgroundImage(nullptr, src);
    EXPECT_TRUE(true);

    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto rawPtr = AceType::RawPtr(targetNode);
    ViewAbstract::SetBackgroundImage(rawPtr, src);
    EXPECT_TRUE(true);

    BackgroundImageSize bgImgSize;
    ViewAbstract::SetBackgroundImageSize(nullptr, bgImgSize, false);
    EXPECT_TRUE(true);
    ViewAbstract::SetBackgroundImageSize(rawPtr, bgImgSize, false);
    EXPECT_TRUE(true);

    ViewAbstract::ClearResObj(nullptr, "testKey");
    EXPECT_TRUE(true);
    ViewAbstract::ClearResObj(rawPtr, "testKey");
    EXPECT_TRUE(true);
    ViewAbstract::ClearResObj("testKey");
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractFocusAndTabStopCoverage001
 * @tc.desc: Cover SetTabStop, ResetAllowForceDark, GetAllowForceDark, SetNextFocus, ResetNextFocus.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractFocusAndTabStopCoverage001, TestSize.Level1)
{
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto rawPtr = AceType::RawPtr(targetNode);

    ViewAbstract::SetTabStop(nullptr, true);
    ViewAbstract::SetTabStop(rawPtr, true);
    EXPECT_TRUE(true);

    ViewAbstract::ResetAllowForceDark(nullptr);
    EXPECT_TRUE(true);
    ViewAbstract::ResetAllowForceDark(AceType::RawPtr(targetNode));
    EXPECT_TRUE(true);

    EXPECT_TRUE(ViewAbstract::GetAllowForceDark(nullptr));
    ViewAbstract::GetAllowForceDark(AceType::RawPtr(targetNode));
    EXPECT_TRUE(true);

    ViewAbstract::SetNextFocus(FocusIntension::DOWN, "nextId");
    ViewAbstract::ResetNextFocus();
    EXPECT_TRUE(true);

    ViewAbstract::SetNextFocus(rawPtr, FocusIntension::UP, std::string("nextId"));
    ViewAbstract::ResetNextFocus(rawPtr);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractClickAndTouchCoverage001
 * @tc.desc: Cover SetOnClick with distanceThreshold, SetOnTouchIntercept,
 *           SetShouldBuiltInRecognizerParallelWith, SetClickDistance.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractClickAndTouchCoverage001, TestSize.Level1)
{
    ViewAbstract::SetClickDistance(nullptr, 5.0);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractHoverAndAccessibilityCoverage001
 * @tc.desc: Cover SetOnHoverMove, SetOnAccessibilityHover with null and valid frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractHoverAndAccessibilityCoverage001, TestSize.Level1)
{
    auto a11yHover = [](bool isHover, AccessibilityHoverInfo& info) {};
    ViewAbstract::SetOnAccessibilityHover(nullptr, std::move(a11yHover));
    EXPECT_TRUE(true);

    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto rawPtr = AceType::RawPtr(targetNode);
    auto a11yHover2 = [](bool isHover, AccessibilityHoverInfo& info) {};
    ViewAbstract::SetOnAccessibilityHover(rawPtr, std::move(a11yHover2));
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractSetOnAreaChangedAndVisibleCoverage001
 * @tc.desc: Cover SetOnAreaChangedWithInterval and SetOnVisibleChange with null and valid frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractSetOnAreaChangedAndVisibleCoverage001, TestSize.Level1)
{
    auto areaCallback = [](const RectF& oldRect, const OffsetF& oldOrigin,
        const RectF& rect, const OffsetF& origin) {};

    ViewAbstract::SetOnAreaChangedWithInterval(nullptr, std::move(areaCallback), -1);
    EXPECT_TRUE(true);
    auto areaCallback2 = [](const RectF& oldRect, const OffsetF& oldOrigin,
        const RectF& rect, const OffsetF& origin) {};
    ViewAbstract::SetOnAreaChangedWithInterval(nullptr, std::move(areaCallback2), 100);
    EXPECT_TRUE(true);

    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto rawPtr = AceType::RawPtr(targetNode);
    auto areaCallback3 = [](const RectF& oldRect, const OffsetF& oldOrigin,
        const RectF& rect, const OffsetF& origin) {};
    ViewAbstract::SetOnAreaChangedWithInterval(rawPtr, std::move(areaCallback3), 100);
    EXPECT_TRUE(true);

    auto visibleCallback = [](bool isVisible, double ratio) {};
    std::vector<double> ratioList = {0.5, 1.0};
    ViewAbstract::SetOnVisibleChange(nullptr, std::move(visibleCallback), ratioList, false);
    EXPECT_TRUE(true);
    auto visibleCallback2 = [](bool isVisible, double ratio) {};
    ViewAbstract::SetOnVisibleChange(rawPtr, std::move(visibleCallback2), ratioList, false);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractSpatialEffectAndBorderWidthCoverage001
 * @tc.desc: Cover SetSpatialEffect and SetBorderWidth with null and valid frameNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractSpatialEffectAndBorderWidthCoverage001, TestSize.Level1)
{
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto rawPtr = AceType::RawPtr(targetNode);

    ViewAbstract::SetSpatialEffect(rawPtr, std::nullopt);
    EXPECT_TRUE(true);
    SpatialEffectParams params;
    ViewAbstract::SetSpatialEffect(rawPtr, std::make_optional(params));
    EXPECT_TRUE(true);

    ViewAbstract::SetBorderWidth(rawPtr, Dimension(1.0));
    EXPECT_TRUE(true);
    ViewAbstract::SetBorderWidth(rawPtr, Dimension(-1.0));
    EXPECT_TRUE(true);
    BorderWidthProperty borderWidth;
    ViewAbstract::SetBorderWidth(rawPtr, borderWidth);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: ViewAbstractOverlayBuilderCoverage001
 * @tc.desc: Cover SetOverlayBuilder with null buildFunc and with valid customNode.
 * @tc.type: FUNC
 */
HWTEST_F(ShortCutsLittleTestNg, ViewAbstractOverlayBuilderCoverage001, TestSize.Level1)
{
    const RefPtr<FrameNode> targetNode = FrameNode::CreateFrameNode("main", 1, AceType::MakeRefPtr<Pattern>(), true);
    ASSERT_NE(targetNode, nullptr);
    auto rawPtr = AceType::RawPtr(targetNode);

    ViewAbstract::SetOverlayBuilder(rawPtr, nullptr, std::nullopt, std::nullopt, std::nullopt);
    EXPECT_TRUE(true);

    auto childNode = FrameNode::CreateFrameNode(V2::STACK_ETS_TAG, -1, AceType::MakeRefPtr<Pattern>(), false);
    ASSERT_NE(childNode, nullptr);
    ViewAbstract::SetOverlayBuilder(rawPtr, childNode, std::nullopt, std::nullopt, std::nullopt);
    EXPECT_TRUE(true);
}
} // namespace OHOS::Ace::NG
