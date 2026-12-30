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

#include "base/json/json_util.h"
#include "base/memory/ace_type.h"

#define private public
#define protected public
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/page_scene/page_scene_text_input_runtime.h"
#undef private
#undef protected

#include "core/components_ng/pattern/pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t TEST_PROCESS_ID = 1001;
constexpr int32_t SECOND_PROCESS_ID = 1002;
constexpr int32_t TEST_ROOT_ID = 2000;
constexpr int32_t TEST_INPUT_ID = 2001;
constexpr int32_t TEST_INPUT_ID2 = 2002;
constexpr int32_t TEST_INPUT_ID3 = 2003;
constexpr int32_t MATCH_THRESHOLD = 2;
constexpr float INPUT_X = 10.0f;
constexpr float INPUT_Y = 20.0f;
constexpr float INPUT_WIDTH = 200.0f;
constexpr float INPUT_HEIGHT = 40.0f;

const std::string TEXT_RULE_JSON = R"({
    "version": 1,
    "ruleSetId": "default_scene_rules",
    "sourceConfig": { "arkui": true, "web": false },
    "rules": [
        {
            "ruleId": "text_editor_rule_001",
            "sceneType": "TEXT_EDITOR",
            "enabled": true,
            "scope": { "onlyVisible": true, "rectCulling": false },
            "selector": { "nodeTypes": ["TextInput", "TextArea", "Search", "RichEditor"] },
            "condition": { "operator": "COUNT_GTE", "threshold": 2 },
            "report": { "includeNodeIds": true, "includeNodeTypes": true },
            "policy": { "reportOnRegister": true, "deduplicate": true, "minReportIntervalMs": 0 }
        }
    ]
})";

RefPtr<FrameNode> CreateTestNode(const std::string& tag, int32_t nodeId, PipelineContext* context)
{
    auto node = FrameNode::CreateFrameNode(tag, nodeId, AceType::MakeRefPtr<Pattern>());
    if (!node) {
        return nullptr;
    }
    node->GetLayoutProperty()->UpdateVisibility(VisibleType::VISIBLE);
    node->SetActive(true);
    node->onMainTree_ = true;
    node->context_ = context;
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetFrameOffset(OffsetF(INPUT_X, INPUT_Y));
    geometryNode->SetFrameSize(SizeF(INPUT_WIDTH, INPUT_HEIGHT));
    node->SetGeometryNode(geometryNode);
    auto renderContext = AceType::MakeRefPtr<MockRenderContext>();
    renderContext->SetPaintRectWithTransform(RectF(INPUT_X, INPUT_Y, INPUT_WIDTH, INPUT_HEIGHT));
    node->renderContext_ = renderContext;
    auto focusHub = node->GetOrCreateFocusHub();
    focusHub->SetFocusType(FocusType::NODE);
    focusHub->SetFocusable(true);
    return node;
}

} // namespace

class PageSceneTextInputRuntimeTestNg : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
    }
    static void TearDownTestCase()
    {
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: PageSceneTextInputRuntime_Registry001
 * @tc.desc: Input hosts register/deregister by object identity; non-input tags are ignored.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_Registry001, TestSize.Level1)
{
    RefPtr<PipelineContext> pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    ASSERT_NE(pipeline, nullptr);
    PageSceneTextInputRuntime runtime;
    auto input = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID, pipeline.GetRawPtr());
    auto column = CreateTestNode(V2::COLUMN_ETS_TAG, TEST_INPUT_ID2, pipeline.GetRawPtr());
    runtime.AddInputHost(input);
    runtime.AddInputHost(column);
    EXPECT_EQ(runtime.GetRegistrySize(), 1u);
    runtime.AddInputHost(input);
    EXPECT_EQ(runtime.GetRegistrySize(), 1u);
    runtime.RemoveInputHost(input);
    EXPECT_EQ(runtime.GetRegistrySize(), 0u);
}

/**
 * @tc.name: PageSceneTextInputRuntime_SnapshotPrunesInvalid001
 * @tc.desc: The snapshot prunes detached and expired nodes.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_SnapshotPrunesInvalid001, TestSize.Level1)
{
    RefPtr<PipelineContext> pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    PageSceneTextInputRuntime runtime;
    auto attached = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID, pipeline.GetRawPtr());
    auto detached = CreateTestNode(V2::TEXTAREA_ETS_TAG, TEST_INPUT_ID2, pipeline.GetRawPtr());
    auto expired = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID3, pipeline.GetRawPtr());
    ASSERT_NE(detached, nullptr);
    ASSERT_NE(expired, nullptr);
    detached->onMainTree_ = false;
    runtime.AddInputHost(attached);
    runtime.AddInputHost(detached);
    runtime.AddInputHost(expired);
    expired.Reset();
    auto snapshot = runtime.GetCandidateSnapshot();
    ASSERT_EQ(snapshot.size(), 1u);
    EXPECT_EQ(snapshot.front()->GetId(), TEST_INPUT_ID);
    EXPECT_EQ(runtime.GetRegistrySize(), 1u);
    attached->onMainTree_ = false;
    snapshot = runtime.GetCandidateSnapshot();
    EXPECT_TRUE(snapshot.empty());
}

/**
 * @tc.name: PageSceneTextInputRuntime_MatchAndExit001
 * @tc.desc: Threshold match reports once; dropping below threshold reports a single EXIT.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_MatchAndExit001, TestSize.Level1)
{
    RefPtr<PipelineContext> pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    PageSceneTextInputRuntime runtime;
    const auto* ruleSet = runtime.GetCompiledRuleSet(TEXT_RULE_JSON);
    ASSERT_NE(ruleSet, nullptr);

    auto first = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID, pipeline.GetRawPtr());
    auto second = CreateTestNode(V2::TEXTAREA_ETS_TAG, TEST_INPUT_ID2, pipeline.GetRawPtr());
    runtime.AddInputHost(first);
    runtime.AddInputHost(second);
    auto candidates = runtime.GetCandidateSnapshot();

    auto matched = runtime.MatchFromCandidates(TEST_PROCESS_ID, *ruleSet, candidates, RectF {}, false);
    ASSERT_TRUE(matched.has_value());
    EXPECT_TRUE(matched->matched);
    EXPECT_EQ(matched->matchedCount, MATCH_THRESHOLD);
    EXPECT_EQ(matched->eventName, "TEXT_EDITOR");
    EXPECT_TRUE(runtime.ShouldReport(TEST_PROCESS_ID, matched.value()));

    runtime.RemoveInputHost(second);
    candidates = runtime.GetCandidateSnapshot();
    auto unmatched = runtime.MatchFromCandidates(
        TEST_PROCESS_ID, *ruleSet, candidates, RectF {}, false);
    ASSERT_TRUE(unmatched.has_value());
    EXPECT_FALSE(unmatched->matched);
    EXPECT_EQ(unmatched->eventName, "TEXT_EDITOR_EXIT");
    EXPECT_TRUE(runtime.ShouldReport(TEST_PROCESS_ID, unmatched.value()));
    EXPECT_FALSE(runtime.ShouldReport(TEST_PROCESS_ID, unmatched.value()));
}

/**
 * @tc.name: PageSceneTextInputRuntime_ViewportCulling001
 * @tc.desc: The caller's viewport controls whether input nodes pass rectangle culling.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_ViewportCulling001, TestSize.Level1)
{
    auto pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    PageSceneTextInputRuntime runtime;
    auto ruleSet = PageSceneRuleManager::ParseRuleSet(TEXT_RULE_JSON);
    ASSERT_TRUE(ruleSet.has_value());
    ASSERT_EQ(ruleSet->rules.size(), 1u);
    ruleSet->rules.front().rectCulling = true;
    auto input = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID, pipeline.GetRawPtr());
    auto area = CreateTestNode(V2::TEXTAREA_ETS_TAG, TEST_INPUT_ID2, pipeline.GetRawPtr());
    std::vector<RefPtr<FrameNode>> candidates { input, area };
    const RectF outsideViewport(0.0f, 0.0f, INPUT_X, INPUT_Y);
    auto result = runtime.MatchFromCandidates(
        TEST_PROCESS_ID, *ruleSet, candidates, outsideViewport, false);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->matchedCount, 0);

    const RectF inputViewport(INPUT_X, INPUT_Y, INPUT_WIDTH, INPUT_HEIGHT);
    result = runtime.MatchFromCandidates(TEST_PROCESS_ID, *ruleSet, candidates, inputViewport, false);
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->matchedCount, MATCH_THRESHOLD);
    EXPECT_TRUE(result->matched);
}

/**
 * @tc.name: PageSceneTextInputRuntime_Deduplicate001
 * @tc.desc: Identical node-id lists are suppressed; get results bypass the report gate.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_Deduplicate001, TestSize.Level1)
{
    RefPtr<PipelineContext> pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    PageSceneTextInputRuntime runtime;
    const auto* ruleSet = runtime.GetCompiledRuleSet(TEXT_RULE_JSON);
    auto first = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID, pipeline.GetRawPtr());
    auto second = CreateTestNode(V2::TEXTAREA_ETS_TAG, TEST_INPUT_ID2, pipeline.GetRawPtr());
    runtime.AddInputHost(first);
    runtime.AddInputHost(second);
    auto candidates = runtime.GetCandidateSnapshot();

    auto matched = runtime.MatchFromCandidates(TEST_PROCESS_ID, *ruleSet, candidates, RectF {}, false);
    ASSERT_TRUE(matched.has_value());
    EXPECT_TRUE(runtime.ShouldReport(TEST_PROCESS_ID, matched.value()));
    auto repeated = runtime.MatchFromCandidates(TEST_PROCESS_ID, *ruleSet, candidates, RectF {}, false);
    ASSERT_TRUE(repeated.has_value());
    EXPECT_FALSE(runtime.ShouldReport(TEST_PROCESS_ID, repeated.value()));

    auto forced = runtime.MatchFromCandidates(TEST_PROCESS_ID, *ruleSet, candidates, RectF {}, true);
    ASSERT_TRUE(forced.has_value());
    EXPECT_EQ(forced->eventName, "TEXT_EDITOR");
}

/**
 * @tc.name: PageSceneTextInputRuntime_EmptyCandidates001
 * @tc.desc: An empty snapshot yields a valid unmatched result without a crash.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_EmptyCandidates001, TestSize.Level1)
{
    PageSceneTextInputRuntime runtime;
    const auto* ruleSet = runtime.GetCompiledRuleSet(TEXT_RULE_JSON);
    std::vector<RefPtr<FrameNode>> candidates;
    auto result = runtime.MatchFromCandidates(TEST_PROCESS_ID, *ruleSet, candidates, RectF {}, false);
    ASSERT_TRUE(result.has_value());
    EXPECT_FALSE(result->matched);
    EXPECT_EQ(result->matchedCount, 0);
    EXPECT_EQ(result->eventName, "TEXT_EDITOR_EXIT");
    EXPECT_FALSE(runtime.ShouldReport(TEST_PROCESS_ID, result.value()));
}

/**
 * @tc.name: PageSceneTextInputRuntime_PipelineIsolation001
 * @tc.desc: Report state is per-runtime: another pipeline's empty scan cannot clear this one.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_PipelineIsolation001, TestSize.Level1)
{
    RefPtr<PipelineContext> pipelineA = AceType::MakeRefPtr<MockPipelineContext>();
    PageSceneTextInputRuntime runtimeA;
    PageSceneTextInputRuntime runtimeB;
    const auto* ruleSetA = runtimeA.GetCompiledRuleSet(TEXT_RULE_JSON);
    auto first = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID, pipelineA.GetRawPtr());
    auto second = CreateTestNode(V2::TEXTAREA_ETS_TAG, TEST_INPUT_ID2, pipelineA.GetRawPtr());
    runtimeA.AddInputHost(first);
    runtimeA.AddInputHost(second);
    auto matched = runtimeA.MatchFromCandidates(
        TEST_PROCESS_ID, *ruleSetA, runtimeA.GetCandidateSnapshot(), RectF {}, false);
    ASSERT_TRUE(matched.has_value());
    EXPECT_TRUE(runtimeA.ShouldReport(TEST_PROCESS_ID, matched.value()));

    const auto* ruleSetB = runtimeB.GetCompiledRuleSet(TEXT_RULE_JSON);
    auto emptyScan = runtimeB.MatchFromCandidates(
        TEST_PROCESS_ID, *ruleSetB, runtimeB.GetCandidateSnapshot(), RectF {}, false);
    ASSERT_TRUE(emptyScan.has_value());
    EXPECT_FALSE(runtimeB.ShouldReport(TEST_PROCESS_ID, emptyScan.value()));

    runtimeA.RemoveInputHost(second);
    auto exit = runtimeA.MatchFromCandidates(
        TEST_PROCESS_ID, *ruleSetA, runtimeA.GetCandidateSnapshot(), RectF {}, false);
    ASSERT_TRUE(exit.has_value());
    EXPECT_TRUE(runtimeA.ShouldReport(TEST_PROCESS_ID, exit.value()));
}

/**
 * @tc.name: PageSceneTextInputRuntime_CompiledRuleCache001
 * @tc.desc: The same active rule JSON reuses its compiled rule set.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_CompiledRuleCache001, TestSize.Level1)
{
    PageSceneTextInputRuntime runtime;
    const auto* first = runtime.GetCompiledRuleSet(TEXT_RULE_JSON);
    ASSERT_NE(first, nullptr);
    const auto* cached = runtime.GetCompiledRuleSet(TEXT_RULE_JSON);
    EXPECT_EQ(first, cached);
}

/**
 * @tc.name: PageSceneTextInputRuntime_InflightDedup001
 * @tc.desc: A second identical detection task is rejected until the first ends (B2).
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_InflightDedup001, TestSize.Level1)
{
    PageSceneTextInputRuntime runtime;
    EXPECT_TRUE(runtime.TryBeginDetection(TEST_PROCESS_ID, TEXT_RULE_JSON));
    EXPECT_FALSE(runtime.TryBeginDetection(TEST_PROCESS_ID, TEXT_RULE_JSON));
    EXPECT_TRUE(runtime.TryBeginDetection(SECOND_PROCESS_ID, TEXT_RULE_JSON));
    runtime.EndDetection(TEST_PROCESS_ID, TEXT_RULE_JSON);
    EXPECT_TRUE(runtime.TryBeginDetection(TEST_PROCESS_ID, TEXT_RULE_JSON));
}

/**
 * @tc.name: PageSceneTextInputRuntime_GetReentry001
 * @tc.desc: The explicit get guard rejects re-entry until completion.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_GetReentry001, TestSize.Level1)
{
    PageSceneTextInputRuntime runtime;
    EXPECT_TRUE(runtime.BeginGet(TEST_PROCESS_ID));
    EXPECT_FALSE(runtime.BeginGet(TEST_PROCESS_ID));
    runtime.CompleteGet(TEST_PROCESS_ID);
    EXPECT_TRUE(runtime.BeginGet(TEST_PROCESS_ID));
}

/**
 * @tc.name: PageSceneTextInputRuntime_PendingGate001
 * @tc.desc: Pending is marked once and consumed exactly once.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_PendingGate001, TestSize.Level1)
{
    PageSceneTextInputRuntime runtime;
    EXPECT_FALSE(runtime.ConsumePending());
    runtime.MarkPending();
    runtime.MarkPending();
    EXPECT_TRUE(runtime.ConsumePending());
    EXPECT_FALSE(runtime.ConsumePending());
}

/**
 * @tc.name: PageSceneTextInputRuntime_GateAndBootstrap001
 * @tc.desc: Bootstrap collects input hosts already on the live main tree when rules become available.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_Bootstrap001, TestSize.Level1)
{
    RefPtr<PipelineContext> pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    ASSERT_NE(pipeline, nullptr);
    auto root = CreateTestNode(V2::COLUMN_ETS_TAG, TEST_ROOT_ID, pipeline.GetRawPtr());
    PageSceneTextInputRuntime runtime(root);
    auto input = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID, pipeline.GetRawPtr());
    auto second = CreateTestNode(V2::TEXTAREA_ETS_TAG, TEST_INPUT_ID2, pipeline.GetRawPtr());
    input->MountToParent(root);
    second->MountToParent(root);
    auto column = CreateTestNode(V2::COLUMN_ETS_TAG, TEST_INPUT_ID3, pipeline.GetRawPtr());
    column->MountToParent(root);

    runtime.BootstrapFromTree();
    EXPECT_EQ(runtime.GetRegistrySize(), 2u);
    auto snapshot = runtime.GetCandidateSnapshot();
    EXPECT_EQ(snapshot.size(), 2u);

    runtime.AddInputHost(second);
    EXPECT_EQ(runtime.GetRegistrySize(), 2u);
    runtime.MarkPending();
    EXPECT_TRUE(runtime.ConsumePending());
}

/**
 * @tc.name: PageSceneTextInputRuntime_GateNoHostSeen001
 * @tc.desc: Bootstrap skips ordinary nodes when there are no supported input hosts.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_BootstrapNoInputs001, TestSize.Level1)
{
    RefPtr<PipelineContext> pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    ASSERT_NE(pipeline, nullptr);
    auto root = CreateTestNode(V2::COLUMN_ETS_TAG, TEST_ROOT_ID, pipeline.GetRawPtr());
    PageSceneTextInputRuntime runtime(root);
    auto column = CreateTestNode(V2::COLUMN_ETS_TAG, TEST_INPUT_ID, pipeline.GetRawPtr());
    column->MountToParent(root);

    runtime.BootstrapFromTree();
    EXPECT_EQ(runtime.GetRegistrySize(), 0u);
    auto snapshot = runtime.GetCandidateSnapshot();
    EXPECT_TRUE(snapshot.empty());
}

/**
 * @tc.name: PageSceneTextInputRuntime_WeakRoot001
 * @tc.desc: Viewport follows the live root and the runtime does not retain it.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_WeakRoot001, TestSize.Level1)
{
    auto pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    auto root = CreateTestNode(V2::COLUMN_ETS_TAG, TEST_ROOT_ID, pipeline.GetRawPtr());
    ASSERT_NE(root, nullptr);
    PageSceneTextInputRuntime runtime(root);
    EXPECT_FLOAT_EQ(runtime.GetViewportRect().Width(), INPUT_WIDTH);
    auto render = AceType::DynamicCast<MockRenderContext>(root->GetRenderContext());
    ASSERT_NE(render, nullptr);
    render->SetPaintRectWithTransform(RectF(INPUT_X, INPUT_Y, INPUT_HEIGHT, INPUT_WIDTH));
    EXPECT_FLOAT_EQ(runtime.GetViewportRect().Width(), INPUT_HEIGHT);
    WeakPtr<FrameNode> weakRoot(root);
    root.Reset();
    EXPECT_TRUE(weakRoot.Invalid());
    EXPECT_FLOAT_EQ(runtime.GetViewportRect().Width(), 0.0f);
}

/**
 * @tc.name: PageSceneTextInputRuntime_ForceReport001
 * @tc.desc: forceReport skips the dedup/interval gates and still refreshes the report state.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_ForceReport001, TestSize.Level1)
{
    RefPtr<PipelineContext> pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    PageSceneTextInputRuntime runtime;
    const auto* ruleSet = runtime.GetCompiledRuleSet(TEXT_RULE_JSON);
    ASSERT_NE(ruleSet, nullptr);
    auto first = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID, pipeline.GetRawPtr());
    auto second = CreateTestNode(V2::TEXTAREA_ETS_TAG, TEST_INPUT_ID2, pipeline.GetRawPtr());
    runtime.AddInputHost(first);
    runtime.AddInputHost(second);
    auto candidates = runtime.GetCandidateSnapshot();
    auto matched = runtime.MatchFromCandidates(TEST_PROCESS_ID, *ruleSet, candidates, RectF {}, false);
    ASSERT_TRUE(matched.has_value());
    EXPECT_TRUE(matched->matched);
    EXPECT_TRUE(runtime.ShouldReport(TEST_PROCESS_ID, matched.value(), true));
    EXPECT_FALSE(runtime.ShouldReport(TEST_PROCESS_ID, matched.value()));
    EXPECT_TRUE(runtime.ShouldReport(TEST_PROCESS_ID, matched.value(), true));
    EXPECT_FALSE(runtime.ShouldReport(TEST_PROCESS_ID, matched.value()));
}

/**
 * @tc.name: PageSceneTextInputRuntime_ForceReportUnmatched001
 * @tc.desc: forceReport never creates a report from an unmatched result without prior state.
 * @tc.type: FUNC
 */
HWTEST_F(PageSceneTextInputRuntimeTestNg, PageSceneTextInputRuntime_ForceReportUnmatched001, TestSize.Level1)
{
    RefPtr<PipelineContext> pipeline = AceType::MakeRefPtr<MockPipelineContext>();
    PageSceneTextInputRuntime runtime;
    const auto* ruleSet = runtime.GetCompiledRuleSet(TEXT_RULE_JSON);
    ASSERT_NE(ruleSet, nullptr);
    auto single = CreateTestNode(V2::TEXTINPUT_ETS_TAG, TEST_INPUT_ID, pipeline.GetRawPtr());
    runtime.AddInputHost(single);
    auto candidates = runtime.GetCandidateSnapshot();
    auto unmatched = runtime.MatchFromCandidates(
        TEST_PROCESS_ID, *ruleSet, candidates, RectF {}, false);
    ASSERT_TRUE(unmatched.has_value());
    EXPECT_FALSE(unmatched->matched);
    EXPECT_FALSE(runtime.ShouldReport(TEST_PROCESS_ID, unmatched.value(), true));
}
} // namespace OHOS::Ace::NG
