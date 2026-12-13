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

#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/progress/progress_theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/loading_progress/loading_progress_layout_property.h"
#include "core/components_ng/pattern/loading_progress/loading_progress_model_ng.h"
#include "core/components_ng/pattern/loading_progress/loading_progress_pattern.h"
#include "core/components_ng/pattern/root/root_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {

class LoadingProgressTestCore : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        auto progressTheme = AceType::MakeRefPtr<ProgressTheme>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(progressTheme));
        EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(progressTheme));
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }

    static void TearDownTestCase()
    {
        MockPipelineContext::TearDown();
    }

protected:
    void SetUp() override
    {
        node_ = LoadingProgressModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
        ASSERT_NE(node_, nullptr);
        auto pattern = node_->GetPattern<LoadingProgressPattern>();
        ASSERT_NE(pattern, nullptr);
        algorithm_ = pattern->CreateLayoutAlgorithm();
        ASSERT_NE(algorithm_, nullptr);
    }

    std::optional<SizeF> MeasureContent(LayoutCalPolicy widthPolicy, LayoutCalPolicy heightPolicy)
    {
        auto layout = node_->GetLayoutProperty();
        layout->UpdateLayoutPolicyProperty(widthPolicy, true);
        layout->UpdateLayoutPolicyProperty(heightPolicy, false);
        LayoutWrapperNode wrapper(node_, node_->GetGeometryNode(), layout);
        LayoutConstraintF constraint;
        constraint.selfIdealSize.SetWidth(120.0f);
        constraint.selfIdealSize.SetHeight(80.0f);
        return algorithm_->MeasureContent(constraint, &wrapper);
    }

    RefPtr<FrameNode> node_;
    RefPtr<LayoutAlgorithm> algorithm_;
};

/**
 * @tc.name: MeasureContentWithWrapContentWidth001
 * @tc.desc: A wrapping width suppresses the intrinsic spinner size even when height matches its parent.
 * @tc.type: FUNC
 */
HWTEST_F(LoadingProgressTestCore, MeasureContentWithWrapContentWidth001, TestSize.Level1)
{
    auto size = MeasureContent(LayoutCalPolicy::WRAP_CONTENT, LayoutCalPolicy::MATCH_PARENT);
    ASSERT_TRUE(size.has_value());
    EXPECT_EQ(size.value(), SizeF(0.0f, 0.0f));
}

/**
 * @tc.name: MeasureContentWithFixedIdealHeight001
 * @tc.desc: A fixed ideal height suppresses the intrinsic spinner size even when width matches its parent.
 * @tc.type: FUNC
 */
HWTEST_F(LoadingProgressTestCore, MeasureContentWithFixedIdealHeight001, TestSize.Level1)
{
    auto size = MeasureContent(LayoutCalPolicy::MATCH_PARENT, LayoutCalPolicy::FIX_AT_IDEAL_SIZE);
    ASSERT_TRUE(size.has_value());
    EXPECT_EQ(size.value(), SizeF(0.0f, 0.0f));
}

/**
 * @tc.name: MeasureContentWithMatchParent001
 * @tc.desc: Matching the parent on both axes measures a square constrained by the smaller ideal dimension.
 * @tc.type: FUNC
 */
HWTEST_F(LoadingProgressTestCore, MeasureContentWithMatchParent001, TestSize.Level1)
{
    auto size = MeasureContent(LayoutCalPolicy::MATCH_PARENT, LayoutCalPolicy::MATCH_PARENT);
    ASSERT_TRUE(size.has_value());
    EXPECT_EQ(size.value(), SizeF(80.0f, 80.0f));
}

/**
 * @tc.name: DetachRestartsRecycleFromFollowScale001
 * @tc.desc: Removing a spinner from the main tree resets its reduced follow scale to the recycle scale.
 * @tc.type: FUNC
 */
HWTEST_F(LoadingProgressTestCore, DetachRestartsRecycleFromFollowScale001, TestSize.Level1)
{
    auto pattern = node_->GetPattern<LoadingProgressPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintMethod = pattern->CreateNodePaintMethod();
    ASSERT_NE(paintMethod, nullptr);
    auto modifier = AceType::DynamicCast<LoadingProgressModifier>(paintMethod->GetContentModifier(nullptr));
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(modifier, nullptr);
    ASSERT_NE(pipeline, nullptr);
    ASSERT_FALSE(modifier->GetVisible());
    modifier->ChangeSizeScaleData(0.0f);
    ASSERT_LT(modifier->sizeScale_->Get(), 1.0f);

    node_->AttachToMainTree(false, AceType::RawPtr(pipeline));
    EXPECT_TRUE(node_->IsOnMainTree());
    EXPECT_FALSE(modifier->isLoading_);
    node_->DetachFromMainTree();

    EXPECT_FALSE(node_->IsOnMainTree());
    EXPECT_TRUE(modifier->isLoading_);
    EXPECT_FLOAT_EQ(modifier->sizeScale_->Get(), 1.0f);
}

/**
 * @tc.name: ThreadLifecycleRestoresWindowCallback001
 * @tc.desc: Thread-safe detach removes the window listener so the next attach can register it again.
 * @tc.type: FUNC
 */
HWTEST_F(LoadingProgressTestCore, ThreadLifecycleRestoresWindowCallback001, TestSize.Level1)
{
    auto pattern = node_->GetPattern<LoadingProgressPattern>();
    auto pipeline = MockPipelineContext::GetCurrent();
    auto eventHub = node_->GetEventHub<EventHub>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pipeline, nullptr);
    ASSERT_NE(eventHub, nullptr);
    auto nodeId = node_->GetId();
    ASSERT_EQ(pipeline->onWindowStateChangedCallbacks_.count(nodeId), 1u);

    pattern->OnDetachFromMainTreeMultiThread();
    EXPECT_EQ(pipeline->onWindowStateChangedCallbacks_.count(nodeId), 0u);

    pattern->OnAttachToMainTreeMultiThread();
    EXPECT_EQ(pipeline->onWindowStateChangedCallbacks_.count(nodeId), 1u);
    EXPECT_TRUE(eventHub->GetVisibleAreaCallback(false).callback);

    pattern->OnDetachFromMainTreeMultiThread();
    EXPECT_EQ(pipeline->onWindowStateChangedCallbacks_.count(nodeId), 0u);
}

} // namespace
} // namespace OHOS::Ace::NG
