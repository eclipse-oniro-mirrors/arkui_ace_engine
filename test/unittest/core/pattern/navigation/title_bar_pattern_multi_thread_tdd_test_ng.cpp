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
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/navigation/title_bar_node.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
RefPtr<TitleBarNode> CreateTitleBar()
{
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    return titleBarNode;
}
} // namespace

class TitleBarMultiThreadTddTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }

    static void TearDownTestSuite()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }

    void TearDown() override
    {
        auto pipeline = MockPipelineContext::GetCurrent();
        if (pipeline) {
            pipeline->SetMinPlatformVersion(0);
        }
    }
};

/**
 * @tc.name: TitleBarAttachToFrameNodeMultiThread001
 * @tc.desc: OnAttachToFrameNodeMultiThread enables clipping on the render context and applies
 *           the top safe-area expand options only for API versions >= 11
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarMultiThreadTddTestNg, TitleBarAttachToFrameNodeMultiThread001, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBar();
    ASSERT_NE(titleBarNode, nullptr);
    auto pattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto layoutProperty = titleBarNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);

    // API version below 11: only the clip flags are set.
    MockPipelineContext::GetCurrent()->SetMinPlatformVersion(0);
    pattern->OnAttachToFrameNodeMultiThread();
    EXPECT_TRUE(renderContext->GetClipEdge());
    EXPECT_EQ(layoutProperty->GetSafeAreaExpandOpts(), nullptr);

    // API version >= 11: safe-area expand opts applied on the top edge.
    MockPipelineContext::GetCurrent()->SetMinPlatformVersion(12);
    pattern->OnAttachToFrameNodeMultiThread();
    EXPECT_TRUE(renderContext->GetClipEdge());
    const auto& expandOpts = layoutProperty->GetSafeAreaExpandOpts();
    ASSERT_NE(expandOpts, nullptr);
    EXPECT_EQ(expandOpts->edges, SAFE_AREA_EDGE_TOP);
    EXPECT_EQ(expandOpts->type, SAFE_AREA_TYPE_SYSTEM | SAFE_AREA_TYPE_CUTOUT);
}

/**
 * @tc.name: TitleBarDetachFromMainTreeMultiThread001
 * @tc.desc: OnDetachFromMainTreeMultiThread unregisters the half-fold hover callback when the
 *           id is registered, and does nothing otherwise
 * @tc.type: FUNC
 */
HWTEST_F(TitleBarMultiThreadTddTestNg, TitleBarDetachFromMainTreeMultiThread001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto titleBarNode = CreateTitleBar();
    ASSERT_NE(titleBarNode, nullptr);
    auto pattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(pattern, nullptr);

    // Node creation goes through OnAttachToFrameNode, which registers a half-fold
    // hover callback on the pipeline.
    ASSERT_TRUE(pattern->HasHalfFoldHoverChangedCallbackId());
    EXPECT_EQ(pipeline->halfFoldHoverChangedCallbackMap_.size(), 1u);

    // Detach unregisters the registered callback from the pipeline.
    pattern->OnDetachFromMainTreeMultiThread();
    EXPECT_TRUE(pipeline->halfFoldHoverChangedCallbackMap_.empty());

    // With a registered id: the callback is removed from the pipeline.
    auto callbackId = pipeline->RegisterHalfFoldHoverChangedCallback([](bool isHover) {});
    EXPECT_GT(callbackId, 0);
    pattern->UpdateHalfFoldHoverChangedCallbackId(callbackId);
    pattern->OnDetachFromMainTreeMultiThread();
    EXPECT_EQ(pipeline->halfFoldHoverChangedCallbackMap_.count(callbackId), 0u);
}
} // namespace OHOS::Ace::NG
