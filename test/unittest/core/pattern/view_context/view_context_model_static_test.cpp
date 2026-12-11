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
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/animation/curve.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/view_context/view_context_model_static.h"
#include "core/pipeline_ng/pipeline_context.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t DURATION_FIRST = 300;
constexpr int32_t DURATION_SECOND = 500;
constexpr int32_t DURATION_THIRD = 400;
constexpr int32_t DEFAULT_DURATION = 0;

RefPtr<FrameNode> CreateTestNode(const std::string& tag)
{
    return FrameNode::CreateCommonNode(tag, ElementRegister::GetInstance()->MakeUniqueId(), true,
        AceType::MakeRefPtr<Pattern>());
}

AnimationOption MakeOption(int32_t duration)
{
    AnimationOption option;
    option.SetDuration(duration);
    option.SetCurve(Curves::EASE_OUT);
    option.SetOnFinishEvent([]() {});
    return option;
}
} // namespace

class ViewContextModelStaticTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockContainer::SetUp();
        MockPipelineContext::SetUp();
        MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    }

    static void TearDownTestCase()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }

    void SetUp() override
    {
        // other suites may leave a non default implicit animation option behind:
        // start every test from the default state
        ViewStackProcessor::GetInstance()->SetImplicitAnimationOption(AnimationOption());
    }

    void TearDown() override
    {
        // keep the shared implicit animation option clean for other suites
        ViewStackProcessor::GetInstance()->SetImplicitAnimationOption(AnimationOption());
        MockPipelineContext::GetCurrent()->SetUseFlushUITasks(false);
    }
};

/**
 * @tc.name: OpenCloseAnimationNullNode001
 * @tc.desc: Test OpenAnimation/CloseAnimation with a null node: no state changes.
 * @tc.type: FUNC
 */
HWTEST_F(ViewContextModelStaticTest, OpenCloseAnimationNullNode001, TestSize.Level1)
{
    auto node = CreateTestNode("nullGuard");
    /**
     * @tc.steps: step1. close on an empty stack.
     */
    ViewContextModelStatic::CloseAnimation(node.GetRawPtr());
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DEFAULT_DURATION);

    /**
     * @tc.steps: step2. open/close with a null node.
     * @tc.expected: no crash and the implicit animation option stays untouched.
     */
    auto option = MakeOption(DURATION_FIRST);
    ViewContextModelStatic::OpenAnimation(nullptr, option);
    ViewContextModelStatic::OpenAnimation(nullptr, std::nullopt);
    ViewContextModelStatic::CloseAnimation(nullptr);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DEFAULT_DURATION);
}

/**
 * @tc.name: CloseAnimationEmptyStack001
 * @tc.desc: Test CloseAnimation with an empty call stack: early return without
 *           touching the implicit animation option.
 * @tc.type: FUNC
 */
HWTEST_F(ViewContextModelStaticTest, CloseAnimationEmptyStack001, TestSize.Level1)
{
    auto node = CreateTestNode("emptyStack");
    // preset a non default option to prove the early return does not reset it
    ViewStackProcessor::GetInstance()->SetImplicitAnimationOption(MakeOption(DURATION_SECOND));
    ViewContextModelStatic::CloseAnimation(node.GetRawPtr());
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DURATION_SECOND);
}

/**
 * @tc.name: OpenAnimationWithoutOption001
 * @tc.desc: Test OpenAnimation without an option: the open is undefined, neither the
 *           open nor the matching close changes the implicit animation option.
 * @tc.type: FUNC
 */
HWTEST_F(ViewContextModelStaticTest, OpenAnimationWithoutOption001, TestSize.Level1)
{
    auto node = CreateTestNode("noOption");
    ViewStackProcessor::GetInstance()->SetImplicitAnimationOption(MakeOption(DURATION_SECOND));

    /**
     * @tc.steps: step1. open without an option.
     * @tc.expected: the implicit animation option keeps the preset value.
     */
    ViewContextModelStatic::OpenAnimation(node.GetRawPtr(), std::nullopt);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DURATION_SECOND);

    /**
     * @tc.steps: step2. close the undefined open.
     * @tc.expected: the implicit animation option still keeps the preset value.
     */
    ViewContextModelStatic::CloseAnimation(node.GetRawPtr());
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DURATION_SECOND);
}

/**
 * @tc.name: OpenAnimationWithOption001
 * @tc.desc: Test OpenAnimation with an option: the implicit animation option is taken
 *           from the option and reset by the matching close.
 * @tc.type: FUNC
 */
HWTEST_F(ViewContextModelStaticTest, OpenAnimationWithOption001, TestSize.Level1)
{
    auto node = CreateTestNode("withOption");
    auto option = MakeOption(DURATION_FIRST);

    /**
     * @tc.steps: step1. open with an option.
     * @tc.expected: the implicit animation option carries the option duration.
     */
    ViewContextModelStatic::OpenAnimation(node.GetRawPtr(), option);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DURATION_FIRST);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetIteration(), option.GetIteration());

    /**
     * @tc.steps: step2. close the animation.
     * @tc.expected: the implicit animation option is reset to the default.
     */
    ViewContextModelStatic::CloseAnimation(node.GetRawPtr());
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DEFAULT_DURATION);
}

/**
 * @tc.name: CloseAnimationNodeMismatch001
 * @tc.desc: Test CloseAnimation with a node different from the stack top: rejected
 *           without popping; the stack unwinds in LIFO order.
 * @tc.type: FUNC
 */
HWTEST_F(ViewContextModelStaticTest, CloseAnimationNodeMismatch001, TestSize.Level1)
{
    auto nodeA = CreateTestNode("nodeA");
    auto nodeB = CreateTestNode("nodeB");
    auto option = MakeOption(DURATION_FIRST);

    // stack: [A(option)]
    ViewContextModelStatic::OpenAnimation(nodeA.GetRawPtr(), option);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DURATION_FIRST);
    // stack: [A(option), B(undefined)]
    ViewContextModelStatic::OpenAnimation(nodeB.GetRawPtr(), std::nullopt);

    /**
     * @tc.steps: step1. close A while B is on top.
     * @tc.expected: rejected, the implicit animation option is untouched.
     */
    ViewContextModelStatic::CloseAnimation(nodeA.GetRawPtr());
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DURATION_FIRST);

    /**
     * @tc.steps: step2. close B (undefined open).
     * @tc.expected: popped without resetting the implicit animation option.
     */
    ViewContextModelStatic::CloseAnimation(nodeB.GetRawPtr());
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DURATION_FIRST);

    /**
     * @tc.steps: step3. close A again (now on top).
     * @tc.expected: popped and the implicit animation option is reset.
     */
    ViewContextModelStatic::CloseAnimation(nodeA.GetRawPtr());
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DEFAULT_DURATION);
}

/**
 * @tc.name: OpenAnimationInfiniteIteration001
 * @tc.desc: Test OpenAnimation with an infinite iteration and no dirty nodes: the
 *           warning branch is skipped.
 * @tc.type: FUNC
 */
HWTEST_F(ViewContextModelStaticTest, OpenAnimationInfiniteIteration001, TestSize.Level1)
{
    auto node = CreateTestNode("infiniteClean");
    // make sure no dirty node is pending from earlier tests
    MockPipelineContext::GetCurrent()->taskScheduler_->dirtyLayoutNodes_.clear();
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(false);

    auto option = MakeOption(DURATION_THIRD);
    option.SetIteration(ANIMATION_REPEAT_INFINITE);

    /**
     * @tc.steps: open with an infinite iteration while the dirty node lists are empty.
     * @tc.expected: no warning path taken, the option is still applied.
     */
    ViewContextModelStatic::OpenAnimation(node.GetRawPtr(), option);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DURATION_THIRD);
    ViewContextModelStatic::CloseAnimation(node.GetRawPtr());
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DEFAULT_DURATION);
}

/**
 * @tc.name: OpenAnimationInfiniteIteration002
 * @tc.desc: Test OpenAnimation with an infinite iteration while dirty nodes are
 *           pending and layouting is not running: the warning branch is taken.
 * @tc.type: FUNC
 */
HWTEST_F(ViewContextModelStaticTest, OpenAnimationInfiniteIteration002, TestSize.Level1)
{
    auto node = CreateTestNode("infiniteDirty");
    auto dirtyNode = CreateTestNode("dirtyNode");
    MockPipelineContext::GetCurrent()->taskScheduler_->dirtyLayoutNodes_.clear();
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
    MockPipelineContext::GetCurrent()->AddDirtyLayoutNode(dirtyNode);
    ASSERT_FALSE(MockPipelineContext::GetCurrent()->IsDirtyLayoutNodesEmpty());
    ASSERT_FALSE(MockPipelineContext::GetCurrent()->IsLayouting());

    auto option = MakeOption(DURATION_THIRD);
    option.SetIteration(ANIMATION_REPEAT_INFINITE);

    /**
     * @tc.steps: open with an infinite iteration while a dirty layout node exists.
     * @tc.expected: the warning branch runs and the option is applied.
     */
    ViewContextModelStatic::OpenAnimation(node.GetRawPtr(), option);
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DURATION_THIRD);
    ViewContextModelStatic::CloseAnimation(node.GetRawPtr());
    EXPECT_EQ(ViewStackProcessor::GetInstance()->GetImplicitAnimationOption().GetDuration(), DEFAULT_DURATION);
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(false);
}

/**
 * @tc.name: OpenAnimationMarksNodeDirty001
 * @tc.desc: Test OpenAnimation with an option marks the node dirty.
 * @tc.type: FUNC
 */
HWTEST_F(ViewContextModelStaticTest, OpenAnimationMarksNodeDirty001, TestSize.Level1)
{
    auto node = CreateTestNode("dirtyMark");
    MockPipelineContext::GetCurrent()->taskScheduler_->dirtyLayoutNodes_.clear();
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);

    /**
     * @tc.steps: open with an option while task flushing is enabled.
     * @tc.expected: the node is added to the dirty layout nodes.
     */
    ViewContextModelStatic::OpenAnimation(node.GetRawPtr(), MakeOption(DURATION_FIRST));
    const auto& dirtyNodes = MockPipelineContext::GetCurrent()->GetDirtyLayoutNodes();
    bool found = false;
    for (const auto& dirty : dirtyNodes) {
        if (dirty->GetId() == node->GetId()) {
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found);
    ViewContextModelStatic::CloseAnimation(node.GetRawPtr());
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(false);
}
} // namespace OHOS::Ace::NG
