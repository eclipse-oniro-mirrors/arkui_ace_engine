/*
 * Copyright (c) 2025 iSoftStone Information Technology (Group) Co.,Ltd.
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
#include <cstdint>
#include <fcntl.h>
#include <functional>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

#include "gtest/gtest.h"

#define protected public
#define private public
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/utils/utils.h"
#include "core/common/ace_application_info.h"
#include "core/common/inspector_tree_input_guard.h"
#include "core/components_ng/base/inspector.h"
#include "core/components_ng/base/inspector_filter.h"
#include "core/components_ng/base/simplified_inspector.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/dump_utils/inspector_tree_selection.h"
#include "core/components_ng/pattern/navigation/navigation_group_node.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/stage/stage_manager.h"
#include "core/components_ng/pattern/stage/stage_pattern.h"
#include "core/components_ng/pattern/stage/page_pattern.h"
#include "core/components_ng/pattern/text/span_node.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "base/json/json_util.h"
#include "core/components_ng/pattern/custom/custom_node.h"
#include "test/mock/frameworks/core/components_ng/render/mock_canvas_image.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
}; // namespace-*//

const char INSPECTOR_BUNDLE[] = "bundleName";
const char INSPECTOR_ABILITY[] = "ability";
const char INSPECTOR_PAGE_URL[] = "pageUrl";
const char INSPECTOR_ATTRS[] = "$attrs";
const char INSPECTOR_ATTR_ID[] = "id";
const char INSPECTOR_ENABLED[] = "enabled";
const char INSPECTOR_OPACITY[] = "opacity";
const char INSPECTOR_ZINDEX[] = "zindex";
const char INSPECTOR_VISIBILITY[] = "visibility";
const char INSPECTOR_LABEL[] = "label";
const char INSPECTOR_CONTENT[] = "content";
const char INSPECTOR_CHILDREN_COUNT[] = "$childrenCount";

class SimplifiedInspectorTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
    }
    static void TearDownTestSuite()
    {
        MockPipelineContext::TearDown();
    }
};

namespace {
RefPtr<FrameNode> ScopeNode(const std::string& tag)
{
    auto node = FrameNode::CreateFrameNode(tag, ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    node->SetActive(true);
    return node;
}

RefPtr<NavigationGroupNode> ScopeNavigation(const NavPathList& paths)
{
    auto nav = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), [] { return AceType::MakeRefPtr<NavigationPattern>(); });
    nav->SetActive(true);
    auto stack = AceType::MakeRefPtr<NavigationStack>();
    stack->SetNavPathList(paths);
    nav->GetPattern<NavigationPattern>()->SetNavigationStack(stack);
    auto bar = ScopeNode("bar");
    nav->SetNavBarNode(bar);
    nav->AddChild(bar);
    return nav;
}

InspectorTreeStartNodes SelectScope(const RefPtr<FrameNode>& page, uint32_t mask)
{
    return DumpUtil::CollectInspectorStartNodes(page, nullptr, page, nullptr, mask);
}
} // namespace

HWTEST_F(SimplifiedInspectorTestNg, NavigationScopeMatrix, TestSize.Level1)
{
    auto page = ScopeNode(V2::PAGE_ETS_TAG);
    auto container = ScopeNode("stack");
    auto bottom = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto top = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto nav = ScopeNavigation({ { "bottom", bottom }, { "top", top } });
    auto sibling = ScopeNode("sibling");
    auto outer = ScopeNode("outer");
    page->AddChild(container);
    page->AddChild(outer);
    container->AddChild(nav);
    container->AddChild(sibling);
    for (uint32_t mask = 0; mask < 8; ++mask) {
        SCOPED_TRACE(mask);
        std::vector<RefPtr<FrameNode>> expected;
        if (mask & 2U) {
            expected.push_back(AceType::DynamicCast<FrameNode>(nav->GetNavBarNode()));
        }
        if (!(mask & 1U)) {
            expected.push_back(bottom);
        }
        expected.push_back(top);
        if (mask & 4U) {
            expected.push_back(sibling);
            expected.push_back(outer);
        }
        EXPECT_EQ(SelectScope(page, mask).startNodes.pageStartNodes, expected);
    }
    nav->lastStandardIndex_ = 1;
    EXPECT_EQ(SelectScope(page, 0).startNodes.pageStartNodes, (std::vector<RefPtr<FrameNode>> { top }));
    nav->customHomeDestination_ = bottom;
    nav->SetUseHomeDestination(true);
    EXPECT_EQ(SelectScope(page, 8U).startNodes.pageStartNodes, SelectScope(page, 0U).startNodes.pageStartNodes);
    EXPECT_EQ(SelectScope(page, 13U).startNodes.pageStartNodes, SelectScope(page, 5U).startNodes.pageStartNodes);
    EXPECT_EQ(SelectScope(page, UINT32_MAX).startNodes.pageStartNodes, SelectScope(page, 7U).startNodes.pageStartNodes);
    nav->lastStandardIndex_ = -1;
    EXPECT_EQ(SelectScope(page, 2).startNodes.pageStartNodes, (std::vector<RefPtr<FrameNode>> { bottom, top }));
    auto legacy = DumpUtil::CollectInspectorStartNodes(page, nullptr, page, nullptr);
    ASSERT_FALSE(legacy.pageStartNodes.empty());
    EXPECT_EQ(legacy.pageStartNodes.front(), nav->GetNavBarNode());
}

HWTEST_F(SimplifiedInspectorTestNg, NavigationScopeEmptyAndMixedNeighbors, TestSize.Level1)
{
    auto page = ScopeNode(V2::PAGE_ETS_TAG);
    EXPECT_EQ(SelectScope(page, 7).startNodes.pageStartNodes, (std::vector<RefPtr<FrameNode>> { page }));
    auto first = ScopeNavigation({});
    page->AddChild(first);
    auto mixed = ScopeNode("column");
    auto label = ScopeNode("label");
    auto bottom = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto top = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto nav = ScopeNavigation({ { "bottom", bottom }, { "top", top } });
    nav->AddChild(bottom);
    nav->AddChild(top);
    mixed->AddChild(label);
    mixed->AddChild(nav);
    page->AddChild(mixed);
    auto another = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    page->AddChild(ScopeNavigation({ { "other", another } }));
    EXPECT_TRUE(SelectScope(page, 0).startNodes.pageStartNodes.empty());
    auto selection = SelectScope(page, 5);
    EXPECT_EQ(selection.startNodes.pageStartNodes, (std::vector<RefPtr<FrameNode>> { mixed, another }));
    EXPECT_EQ(selection.selection.neighborBegin, 0U);
    EXPECT_EQ(selection.selection.excludedIds.count(bottom->GetId()), 1U);
    EXPECT_EQ(selection.selection.excludedIds.count(top->GetId()), 0U);
    EXPECT_EQ(selection.selection.excludedIds.count(label->GetId()), 0U);
}

HWTEST_F(SimplifiedInspectorTestNg, NavigationScopeBoundariesAndInterrupt, TestSize.Level1)
{
    EXPECT_TRUE(SelectScope(nullptr, 7).startNodes.pageStartNodes.empty());
    auto page = ScopeNode(V2::PAGE_ETS_TAG);
    auto inactive = ScopeNavigation({});
    page->AddChild(inactive);
    inactive->SetActive(false);
    auto before = ScopeNode("before");
    page->AddChild(before);
    auto ancestor = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto child = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    ancestor->AddChild(child);
    auto nav = ScopeNavigation({ { "child", child }, { "ancestor", ancestor } });
    page->AddChild(nav);
    auto wrapper = CustomNode::CreateCustomNode(ElementRegister::GetInstance()->MakeUniqueId(), "wrapper");
    auto extra = ScopeNode("extra");
    wrapper->AddChild(extra);
    page->AddChild(wrapper);
    auto mixed = ScopeNode("mixed");
    auto empty = ScopeNavigation({});
    mixed->AddChild(empty);
    page->AddChild(mixed);
    auto selection = SelectScope(page, 4);
    EXPECT_EQ(selection.startNodes.pageStartNodes, (std::vector<RefPtr<FrameNode>> { ancestor, before, extra, mixed }));
    EXPECT_EQ(selection.selection.excludedIds.count(empty->GetId()), 1U);
    nav->GetPattern<NavigationPattern>()->SetNavigationStack(nullptr);
    EXPECT_TRUE(SelectScope(nav, 4).startNodes.pageStartNodes.empty());
    EXPECT_EQ(SelectScope(nav, 6).startNodes.pageStartNodes.size(), 1U);
    nav->GetPattern<NavigationPattern>()->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    for (int limit = 1; limit <= 10; ++limit) {
        int checks = 0;
        InspectorTreeInputGuard guard(1, [&]() { return ++checks >= limit; });
        SelectScope(page, 6);
        EXPECT_TRUE(guard.IsInterrupted());
    }
}

HWTEST_F(SimplifiedInspectorTestNg, NavigationScopeNestedNeighborSelection, TestSize.Level1)
{
    auto page = ScopeNode(V2::PAGE_ETS_TAG);
    auto first = ScopeNavigation({});
    page->AddChild(first);

    auto wrapper = ScopeNode("column");
    auto lower = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto upper = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto second = ScopeNavigation({ { "lower", lower }, { "upper", upper } });
    second->lastStandardIndex_ = 0;
    second->AddChild(lower);
    second->AddChild(upper);

    auto nestedWrapper = ScopeNode("nestedWrapper");
    auto nestedLower = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto nestedUpper = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto nested = ScopeNavigation({ { "nestedLower", nestedLower }, { "nestedUpper", nestedUpper } });
    nested->lastStandardIndex_ = 0;
    nestedWrapper->AddChild(nested);
    nested->AddChild(nestedLower);
    nested->AddChild(nestedUpper);
    upper->AddChild(nestedWrapper);
    wrapper->AddChild(second);
    page->AddChild(wrapper);

    auto allPages = SelectScope(page, 4);
    EXPECT_EQ(allPages.selection.excludedIds.count(nestedLower->GetId()), 0U);
    EXPECT_EQ(allPages.selection.excludedIds.count(nestedUpper->GetId()), 0U);
    EXPECT_EQ(allPages.selection.excludedIds.count(nested->GetNavBarNode()->GetId()), 1U);

    auto topOnly = SelectScope(page, 5);
    EXPECT_EQ(topOnly.selection.excludedIds.count(nestedLower->GetId()), 1U);
    EXPECT_EQ(topOnly.selection.excludedIds.count(nestedUpper->GetId()), 0U);
    EXPECT_EQ(topOnly.selection.excludedIds.count(nested->GetNavBarNode()->GetId()), 1U);
}

HWTEST_F(SimplifiedInspectorTestNg, NavigationScopeDirectSiblingNestedNavigation, TestSize.Level1)
{
    auto page = ScopeNode(V2::PAGE_ETS_TAG);
    page->AddChild(ScopeNavigation({}));

    auto lower = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto upper = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto siblingNavigation = ScopeNavigation({ { "lower", lower }, { "upper", upper } });
    siblingNavigation->lastStandardIndex_ = 0;
    siblingNavigation->AddChild(lower);
    siblingNavigation->AddChild(upper);

    auto nestedLower = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto nestedUpper = ScopeNode(V2::NAVDESTINATION_VIEW_ETS_TAG);
    auto nestedNavigation = ScopeNavigation({ { "nestedLower", nestedLower }, { "nestedUpper", nestedUpper } });
    nestedNavigation->lastStandardIndex_ = 0;
    nestedNavigation->AddChild(nestedLower);
    nestedNavigation->AddChild(nestedUpper);
    upper->AddChild(nestedNavigation);
    page->AddChild(siblingNavigation);

    auto allPages = SelectScope(page, 4);
    EXPECT_EQ(allPages.startNodes.pageStartNodes, (std::vector<RefPtr<FrameNode>> { lower, upper }));
    EXPECT_EQ(allPages.selection.excludedIds.count(nestedLower->GetId()), 0U);
    EXPECT_EQ(allPages.selection.excludedIds.count(nestedUpper->GetId()), 0U);
    EXPECT_EQ(allPages.selection.excludedIds.count(nestedNavigation->GetNavBarNode()->GetId()), 1U);

    auto topOnly = SelectScope(page, 5);
    EXPECT_EQ(topOnly.startNodes.pageStartNodes, (std::vector<RefPtr<FrameNode>> { upper }));
    EXPECT_EQ(topOnly.selection.excludedIds.count(nestedLower->GetId()), 1U);
    EXPECT_EQ(topOnly.selection.excludedIds.count(nestedUpper->GetId()), 0U);
    EXPECT_EQ(topOnly.selection.excludedIds.count(nestedNavigation->GetNavBarNode()->GetId()), 1U);
}

/**
 * @tc.name: SimplifiedInspectorTestNg001
 * @tc.desc: Test the operation of GetSimplifiedInspector
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg001, TestSize.Level1)
{
    auto id = ElementRegister::GetInstance()->MakeUniqueId();
    RefPtr<FrameNode> ONE = FrameNode::CreateFrameNode("one", id, AceType::MakeRefPtr<Pattern>(), true);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    context->stageManager_ = AceType::MakeRefPtr<StageManager>(ONE);
    int32_t containerId = 1;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {
            ASSERT_NE(result, nullptr);
            EXPECT_NE(result->c_str(), "");
        },
        false);
    inspector->GetInspectorAsync(collector);
    auto result = inspector->GetInspector();
    EXPECT_NE(result, "");
    context->stageManager_ = nullptr;
}

/**
* @tc.name: SimplifiedInspectorTestNg002
* @tc.desc: Test the operation of FilterEmptyInitially
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. context
     * @tc.expected: expect context not nullptr
     */
    auto id = ElementRegister::GetInstance()->MakeUniqueId();
    RefPtr<FrameNode> stageNode = FrameNode::CreateFrameNode("one", id, AceType::MakeRefPtr<Pattern>(), true);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    context->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    context->stageManager_ = AceType::MakeRefPtr<StageManager>(stageNode);
    auto pageId = ElementRegister::GetInstance()->MakeUniqueId();
    const RefPtr<FrameNode> pageA = FrameNode::CreateFrameNode("PageA", pageId,
        AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>(10, "page/Index", "page/Index")));
    stageNode->AddChild(pageA);
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {
            ASSERT_NE(result, nullptr);
            auto inspectorJson = JsonUtil::ParseJsonString(*result);
            EXPECT_EQ(inspectorJson->GetValue("pageUrl")->GetString(), "page/Index");
        },
        false);
    inspector->GetInspectorBackgroundAsync(collector);
    auto result = collector->GetJson()->ToString();
    EXPECT_EQ(result, "{}");
    context->stageManager_ = nullptr;
}

/**
 * @tc.name: BackgroundInspectorUsesCapturedSize
 * @tc.desc: A resize after tree collection must not change the serialized root dimensions.
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, BackgroundInspectorUsesCapturedSize, TestSize.Level1)
{
    class InspectorTaskExecutor : public MockTaskExecutor {
    public:
        bool OnPostTask(Task&& task, TaskType type, uint32_t delayTime, const std::string& name, PriorityType priority,
            VsyncBarrierOption barrier) const override
        {
            if (type == TaskType::BACKGROUND) {
                pending_ = std::move(task);
                return true;
            }
            return MockTaskExecutor::OnPostTask(std::move(task), type, delayTime, name, priority, barrier);
        }
        mutable Task pending_;
    };
    auto context = MockPipelineContext::GetCurrent();
    ASSERT_NE(context, nullptr);
    auto stage = FrameNode::CreateFrameNode(
        "stage", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<StagePattern>(), true);
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(10, "page/Index", "page/Index");
    stage->AddChild(FrameNode::CreateFrameNode(
        "page", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<PagePattern>(pageInfo)));
    auto executor = AceType::MakeRefPtr<InspectorTaskExecutor>();
    auto oldExecutor = context->GetTaskExecutor();
    context->SetTaskExecutor(executor);
    auto oldStage = std::exchange(context->stageManager_, AceType::MakeRefPtr<StageManager>(stage));
    const auto oldWidth = context->GetRootWidth();
    const auto oldHeight = context->GetRootHeight();
    const auto oldScale = context->GetViewScale();
    context->SetRootSize(320, 480);
    context->SetViewScale(2.0f);
    TreeParams params {};
    params.enableBackground = true;
    auto inspector = std::make_shared<SimplifiedInspector>(100, params);
    std::shared_ptr<std::string> result;
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [&result](const std::shared_ptr<std::string> json) { result = json; }, true);
    inspector->GetInspectorBackgroundAsync(collector);
    context->SetRootSize(oldWidth, oldHeight);
    context->SetViewScale(oldScale);
    context->SetTaskExecutor(oldExecutor);
    context->stageManager_ = oldStage;

    auto task = std::move(executor->pending_);
    ASSERT_TRUE(task);
    task();
    ASSERT_NE(result, nullptr);
    auto json = JsonUtil::ParseJsonString(*result);
    ASSERT_NE(json, nullptr);
    EXPECT_EQ(json->GetString("width"), std::to_string(640.0));
    EXPECT_EQ(json->GetString("height"), std::to_string(960.0));
}

/**
* @tc.name: SimplifiedInspectorTestNg003
* @tc.desc: Test the operation of FilterEmptyInitially
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg003, TestSize.Level1)
{
    auto id = ElementRegister::GetInstance()->MakeUniqueId();
    RefPtr<FrameNode> stageNode = FrameNode::CreateFrameNode("one", id, AceType::MakeRefPtr<Pattern>(), true);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    context->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    context->stageManager_ = AceType::MakeRefPtr<StageManager>(stageNode);
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->GetInspectorBackgroundAsync(collector);
    auto result = collector->GetJson()->ToString();
    EXPECT_EQ(result, "{}");
}

/**
* @tc.name: SimplifiedInspectorTestNg004
* @tc.desc: Test the operation of FilterEmptyInitially
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg004, TestSize.Level1)
{
    auto id = ElementRegister::GetInstance()->MakeUniqueId();
    RefPtr<FrameNode> stageNode = FrameNode::CreateFrameNode("one", id, AceType::MakeRefPtr<Pattern>(), true);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    context->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    context->stageManager_ = AceType::MakeRefPtr<StageManager>(stageNode);
    int32_t containerId = 100;
    TreeParams params { true };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->GetInspectorBackgroundAsync(collector);
    EXPECT_FALSE(inspector->isBackground_);
    EXPECT_TRUE(inspector->isAsync_);
}

/**
* @tc.name: SimplifiedInspectorTestNg005
* @tc.desc: Test GetWebContentIfNeed
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg005, TestSize.Level1)
{
    auto id = ElementRegister::GetInstance()->MakeUniqueId();
    RefPtr<FrameNode> stageNode = FrameNode::CreateFrameNode("one", id, AceType::MakeRefPtr<Pattern>(), true);
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    context->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    context->stageManager_ = AceType::MakeRefPtr<StageManager>(stageNode);
    int32_t containerId = 100;
    TreeParams params { true };
    params.isVisibleOnly = false;
    params.enableWeb = true;
    params.webContentJs = "hello";
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->isAsync_ = true;
    inspector->collector_ = collector;
    stageNode->tag_ = V2::WEB_ETS_TAG;
    inspector->GetWebContentIfNeed(stageNode);
    EXPECT_FALSE(inspector->isBackground_);
}

/**
* @tc.name: SimplifiedInspectorTestNg006
* @tc.desc: Test GetComponentImageInfo
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg006, TestSize.Level1)
{
    auto stageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    RefPtr<FrameNode> stageNode = FrameNode::CreateFrameNode("one", stageNodeId, AceType::MakeRefPtr<Pattern>(), true);
    auto pageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pageNode = NG::FrameNode::GetOrCreateFrameNode("page", pageNodeId, []() {
        return AceType::MakeRefPtr<NG::PagePattern>(AceType::MakeRefPtr<NG::PageInfo>(1, "index", "index.js"));
    });
    stageNode->AddChild(pageNode);
    auto rowId = ElementRegister::GetInstance()->MakeUniqueId();
    auto rowNode =
        NG::FrameNode::GetOrCreateFrameNode("Row", rowId, []() { return AceType::MakeRefPtr<NG::Pattern>(); });
    pageNode->AddChild(rowNode);
    auto imgId = ElementRegister::GetInstance()->MakeUniqueId();
    auto imgNode =
        NG::FrameNode::GetOrCreateFrameNode("Image", imgId, []() { return AceType::MakeRefPtr<NG::Pattern>(); });
    rowNode->AddChild(imgNode);

    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    context->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    context->stageManager_ = AceType::MakeRefPtr<StageManager>(stageNode);

    ComponentParams params;
    params.mode = 0;
    params.aceId = imgId;
    auto result = std::make_shared<ComponentResult>();
    result->callback = [](const std::pair<int32_t, std::shared_ptr<Media::PixelMap>>& pixelMapInfo){};
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->GetComponentImageInfo(result);
    ASSERT_FALSE(result->isOk);

    params.mode = 1;
    params.aceId = imgId;
    inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->GetComponentImageInfo(result);
    ASSERT_FALSE(result->isOk);

    params.mode = 2;
    params.aceId = imgId;
    inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->GetComponentImageInfo(result);
    ASSERT_TRUE(result->isOk);

    params.mode = 3;
    params.aceId = imgId;
    inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->GetComponentImageInfo(result);
    ASSERT_TRUE(result->isOk);
}

/**
* @tc.name: SimplifiedInspectorTestNg006
* @tc.desc: Test GetImagePixelMap
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg007, TestSize.Level1)
{
    auto imgId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pattern = AceType::MakeRefPtr<ImagePattern>();
    pattern->image_ = AceType::MakeRefPtr<MockCanvasImage>();
    auto imgNode = NG::FrameNode::GetOrCreateFrameNode("Image", imgId, [pattern]() { return pattern; });
    ComponentParams params;
    params.mode = 0;
    params.aceId = imgId;
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    auto ret = inspector->GetImagePixelMap(imgNode);
    ASSERT_EQ(ret, nullptr);
}

/**
* @tc.name: SimplifiedInspectorTestNg008
* @tc.desc: Test GetInspector web lang branch
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg008, TestSize.Level1)
{
    TreeParams params;
    params.infoType = InspectorInfoType::WEB_LANG;
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    auto result = inspector->GetInspector();
    EXPECT_EQ(result, "");
}

/**
* @tc.name: SimplifiedInspectorTestNg009
* @tc.desc: Test GetInspectorStep1 stage manager null
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg009, TestSize.Level1)
{
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto backupStageManager = context->stageManager_;
    context->stageManager_ = nullptr;
    TreeParams params;
    auto inspector = std::make_shared<SimplifiedInspector>(context->GetInstanceId(), params);
    auto jsonRoot = JsonUtil::Create(true);
    RefPtr<FrameNode> pageRootNode;
    auto ret = inspector->GetInspectorStep1(jsonRoot, pageRootNode);
    EXPECT_FALSE(ret);
    EXPECT_EQ(pageRootNode, nullptr);
    context->stageManager_ = backupStageManager;
}

/**
* @tc.name: SimplifiedInspectorTestNg010
* @tc.desc: Test FillInspectorAttrs branches
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg010, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto frameNode = FrameNode::CreateFrameNode("dummy", nodeId, AceType::MakeRefPtr<Pattern>(), true);
    frameNode->UpdateInspectorId("dummy_id");

    TreeParams newParams;
    newParams.isNewVersion = true;
    newParams.isContentOnly = true;
    auto newInspector = std::make_shared<SimplifiedInspector>(0, newParams);
    auto newJsonNode = JsonUtil::Create(true);
    newInspector->FillInspectorAttrs(frameNode, newJsonNode);
    auto newAttrs = newJsonNode->GetValue("$attrs");
    ASSERT_NE(newAttrs, nullptr);
    EXPECT_EQ(newAttrs->GetInt64("accessilityId"), frameNode->GetAccessibilityId());

    TreeParams oldParams;
    oldParams.isNewVersion = false;
    oldParams.enableFullAttrs = false;
    auto oldInspector = std::make_shared<SimplifiedInspector>(0, oldParams);
    auto oldJsonNode = JsonUtil::Create(true);
    oldInspector->FillInspectorAttrs(frameNode, oldJsonNode);
    EXPECT_EQ(oldJsonNode->GetString("id"), "dummy_id");
    auto oldAttrs = oldJsonNode->GetValue("$attrs");
    ASSERT_NE(oldAttrs, nullptr);
    EXPECT_TRUE(oldAttrs->Contains("enabled"));
    EXPECT_TRUE(oldAttrs->Contains("opacity"));
    EXPECT_TRUE(oldAttrs->Contains("zindex"));
    EXPECT_TRUE(oldAttrs->Contains("visibility"));

    TreeParams fullParams;
    fullParams.isNewVersion = false;
    fullParams.enableFullAttrs = true;
    auto fullInspector = std::make_shared<SimplifiedInspector>(0, fullParams);
    auto fullJsonNode = JsonUtil::Create(true);
    fullInspector->FillInspectorAttrs(frameNode, fullJsonNode);
    auto fullAttrs = fullJsonNode->GetValue("$attrs");
    ASSERT_NE(fullAttrs, nullptr);
    EXPECT_EQ(fullAttrs->GetString("id"), "dummy_id");
}

/**
* @tc.name: SimplifiedInspectorTestNg011
* @tc.desc: Test CheckNodeRect branch paths
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg011, TestSize.Level1)
{
    TreeParams params;
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto frameNode = FrameNode::CreateFrameNode("node", nodeId, AceType::MakeRefPtr<Pattern>(), true);

    RectF rect;
    frameNode->renderContext_ = nullptr;
    EXPECT_FALSE(inspector->CheckNodeRect(frameNode, rect, false));

    auto renderContext = AceType::MakeRefPtr<MockRenderContext>();
    renderContext->SetHostNode(frameNode);
    renderContext->UpdatePaintRect(RectF(0.0f, 0.0f, 0.0f, 0.0f));
    renderContext->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 0.0f, 0.0f));
    frameNode->renderContext_ = renderContext;
    EXPECT_FALSE(inspector->CheckNodeRect(frameNode, rect, false));

    renderContext->UpdatePaintRect(RectF(0.0f, 0.0f, 10.0f, 10.0f));
    renderContext->SetPaintRectWithTransform(RectF(1000.0f, 1000.0f, 10.0f, 10.0f));
    inspector->deviceRect_.SetRect(0.0f, 0.0f, 10.0f, 10.0f);
    EXPECT_FALSE(inspector->CheckNodeRect(frameNode, rect, true));

    renderContext->SetPaintRectWithTransform(RectF(0.0f, 0.0f, 10.0f, 10.0f));
    EXPECT_TRUE(inspector->CheckNodeRect(frameNode, rect, false));
}

/**
* @tc.name: SimplifiedInspectorTestNg012
* @tc.desc: Test GetFrameNodeChildren background and internal paths
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg012, TestSize.Level1)
{
    TreeParams params;
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->isBackground_ = true;
    inspector->pageId_ = 100;

    auto pageId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pageNode = FrameNode::CreateFrameNode("page", pageId, AceType::MakeRefPtr<Pattern>(), true);
    pageNode->SetHostPageId(200);
    std::list<RefPtr<UINode>> children;
    inspector->GetFrameNodeChildren(pageNode, children);
    EXPECT_TRUE(children.empty());
    EXPECT_EQ(collector->cacheNodes_.size(), 1);

    auto internalId = ElementRegister::GetInstance()->MakeUniqueId();
    auto internalNode = FrameNode::CreateFrameNode("row", internalId, AceType::MakeRefPtr<Pattern>(), true);
    internalNode->SetInternal();
    auto childId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childNode = FrameNode::CreateFrameNode("child", childId, AceType::MakeRefPtr<Pattern>(), true);
    internalNode->AddChild(childNode);
    children.clear();
    inspector->isBackground_ = false;
    inspector->GetFrameNodeChildren(internalNode, children);
    ASSERT_EQ(children.size(), 1);
    EXPECT_EQ(children.front(), childNode);
}

/**
* @tc.name: SimplifiedInspectorTestNg013
* @tc.desc: Test ExecuteUICommand invalid and not found paths
* @tc.type: FUNC
*/
HWTEST_F(SimplifiedInspectorTestNg, SimplifiedInspectorTestNg013, TestSize.Level1)
{
    auto context = PipelineContext::GetCurrentContext();
    ASSERT_NE(context, nullptr);
    auto backupStageManager = context->stageManager_;
    auto stageId = ElementRegister::GetInstance()->MakeUniqueId();
    auto stageNode = FrameNode::CreateFrameNode("stage", stageId, AceType::MakeRefPtr<Pattern>(), true);
    auto pageId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pageNode = FrameNode::CreateFrameNode("page", pageId, AceType::MakeRefPtr<Pattern>(), true);
    stageNode->AddChild(pageNode);
    context->stageManager_ = AceType::MakeRefPtr<StageManager>(stageNode);

    std::string invalidResult;
    UICommandParams invalidParams { "invalid" };
    auto invalidCollector = std::make_shared<Recorder::InspectorTreeCollector>(
        [&invalidResult](const std::shared_ptr<std::string> result) {
            if (result) {
                invalidResult = *result;
            }
        }, false);
    auto invalidInspector = std::make_shared<SimplifiedInspector>(0, invalidParams);
    invalidInspector->ExecuteUICommand(invalidCollector);
    auto invalidJson = JsonUtil::ParseJsonString(invalidResult);
    ASSERT_NE(invalidJson, nullptr);
    EXPECT_EQ(invalidJson->GetInt("code"), 101);

    std::string nodeResult;
    UICommandParams nodeParams { "{\"action\":\"scroll\",\"targetType\":1,\"targetId\":12345,"
        "\"scrollOffset\":1.0,\"scrollAlign\":0}" };
    auto nodeCollector = std::make_shared<Recorder::InspectorTreeCollector>(
        [&nodeResult](const std::shared_ptr<std::string> result) {
            if (result) {
                nodeResult = *result;
            }
        }, false);
    auto nodeInspector = std::make_shared<SimplifiedInspector>(0, nodeParams);
    nodeInspector->ExecuteUICommand(nodeCollector);
    auto nodeJson = JsonUtil::ParseJsonString(nodeResult);
    ASSERT_NE(nodeJson, nullptr);
    EXPECT_EQ(nodeJson->GetInt("code"), 102);

    std::string webResult;
    UICommandParams webParams { "{\"action\":\"scroll\",\"targetType\":2,\"targetId\":12345,"
        "\"scrollOffset\":1.0,\"scrollAlign\":0,\"webContentJs\":\"js\"}" };
    auto webCollector = std::make_shared<Recorder::InspectorTreeCollector>(
        [&webResult](const std::shared_ptr<std::string> result) {
            if (result) {
                webResult = *result;
            }
        }, false);
    auto webInspector = std::make_shared<SimplifiedInspector>(0, webParams);
    webInspector->ExecuteUICommand(webCollector);
    auto webJson = JsonUtil::ParseJsonString(webResult);
    ASSERT_NE(webJson, nullptr);
    EXPECT_EQ(webJson->GetInt("code"), 102);

    context->stageManager_ = backupStageManager;
}

/**
 * @tc.name: GetInspectorStep2Test001
 * @tc.desc: Test GetInspectorStep2 with valid page root node and children
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorStep2Test001, TestSize.Level1)
{
    auto pageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pageNode = NG::FrameNode::GetOrCreateFrameNode("page", pageNodeId, []() {
        return AceType::MakeRefPtr<NG::PagePattern>(AceType::MakeRefPtr<NG::PageInfo>(1, "index", "index.js"));
    });
    auto rowId = ElementRegister::GetInstance()->MakeUniqueId();
    auto rowNode = NG::FrameNode::GetOrCreateFrameNode("Row", rowId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    pageNode->AddChild(rowNode);
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);

    auto jsonRoot = JsonUtil::Create(true);
    inspector->collector_ = collector;
    bool result = inspector->GetInspectorStep2(jsonRoot, pageNode);
    ASSERT_TRUE(result);
    EXPECT_EQ(jsonRoot->GetString(INSPECTOR_BUNDLE), AceApplicationInfo::GetInstance().GetPackageName());
    EXPECT_EQ(jsonRoot->GetString(INSPECTOR_ABILITY), AceApplicationInfo::GetInstance().GetAbilityName());
    EXPECT_EQ(jsonRoot->GetString(INSPECTOR_PAGE_URL), "index");
    EXPECT_EQ(jsonRoot->GetInt(INSPECTOR_CHILDREN_COUNT), 1);
}

/**
 * @tc.name: GetInspectorStep2Test002
 * @tc.desc: Test GetInspectorStep2 with null page pattern
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorStep2Test002, TestSize.Level1)
{
    auto pageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pageNode = NG::FrameNode::GetOrCreateFrameNode("page", pageNodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);

    auto jsonRoot = JsonUtil::Create(true);
    inspector->collector_ = collector;
    bool result = inspector->GetInspectorStep2(jsonRoot, pageNode);
    ASSERT_FALSE(result);
}

/**
 * @tc.name: GetInspectorStep2Test003
 * @tc.desc: Test GetInspectorStep2 with null page info
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorStep2Test003, TestSize.Level1)
{
    auto pageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pageNode = NG::FrameNode::GetOrCreateFrameNode("page", pageNodeId, []() {
        return AceType::MakeRefPtr<NG::PagePattern>(nullptr);
    });
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);

    auto jsonRoot = JsonUtil::Create(true);
    inspector->collector_ = collector;
    bool result = inspector->GetInspectorStep2(jsonRoot, pageNode);
    ASSERT_FALSE(result);
}

/**
 * @tc.name: GetInspectorStep2Test004
 * @tc.desc: Test GetInspectorStep2 with no children
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorStep2Test004, TestSize.Level1)
{
    auto pageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pageNode = NG::FrameNode::GetOrCreateFrameNode("page", pageNodeId, []() {
        return AceType::MakeRefPtr<NG::PagePattern>(AceType::MakeRefPtr<NG::PageInfo>(1, "index", "index.js"));
    });
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);

    auto jsonRoot = JsonUtil::Create(true);
    inspector->collector_ = collector;
    bool result = inspector->GetInspectorStep2(jsonRoot, pageNode);
    ASSERT_TRUE(result);
    EXPECT_EQ(jsonRoot->GetInt(INSPECTOR_CHILDREN_COUNT), 0);
}

/**
 * @tc.name: GetInspectorStep2Test005
 * @tc.desc: Test GetInspectorStep2 with multiple children
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorStep2Test005, TestSize.Level1)
{
    auto pageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pageNode = NG::FrameNode::GetOrCreateFrameNode("page", pageNodeId, []() {
        return AceType::MakeRefPtr<NG::PagePattern>(AceType::MakeRefPtr<NG::PageInfo>(1, "index", "index.js"));
    });
    auto rowId1 = ElementRegister::GetInstance()->MakeUniqueId();
    auto rowNode1 = NG::FrameNode::GetOrCreateFrameNode("Row", rowId1, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    pageNode->AddChild(rowNode1);
    auto rowId2 = ElementRegister::GetInstance()->MakeUniqueId();
    auto rowNode2 = NG::FrameNode::GetOrCreateFrameNode("Row", rowId2, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    pageNode->AddChild(rowNode2);
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);

    auto jsonRoot = JsonUtil::Create(true);
    inspector->collector_ = collector;
    bool result = inspector->GetInspectorStep2(jsonRoot, pageNode);
    ASSERT_TRUE(result);
    EXPECT_EQ(jsonRoot->GetInt(INSPECTOR_CHILDREN_COUNT), 2);
}

/**
 * @tc.name: GetFrameNodeChildrenTest001
 * @tc.desc: Test GetFrameNodeChildren with a valid FrameNode
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetFrameNodeChildrenTest001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("Row", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    std::list<RefPtr<UINode>> children;
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->GetFrameNodeChildren(node, children);
    EXPECT_EQ(children.size(), 1);
    EXPECT_EQ(children.front(), node);
}

/**
 * @tc.name: GetFrameNodeChildrenTest002
 * @tc.desc: Test GetFrameNodeChildren with a valid SpanNode
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetFrameNodeChildrenTest002, TestSize.Level1)
{
    auto spanNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto spanNode = AceType::MakeRefPtr<SpanNode>(spanNodeId);
    std::list<RefPtr<UINode>> children;
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->GetFrameNodeChildren(spanNode, children);
    EXPECT_EQ(children.size(), 1);
    EXPECT_EQ(children.front(), spanNode);
}

/**
 * @tc.name: GetFrameNodeChildrenTest003
 * @tc.desc: Test GetFrameNodeChildren with a valid CustomNode
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetFrameNodeChildrenTest003, TestSize.Level1)
{
    RefPtr<CustomNode> customNode = CustomNode::CreateCustomNode(1, "test1");
    std::list<RefPtr<UINode>> children;
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->GetFrameNodeChildren(customNode, children);
    EXPECT_EQ(children.size(), 0);
}

/**
 * @tc.name: GetFrameNodeChildrenTest004
 * @tc.desc: Test GetFrameNodeChildren with a page node having different pageId
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetFrameNodeChildrenTest004, TestSize.Level1)
{
    auto pageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto pageNode = NG::FrameNode::GetOrCreateFrameNode("page", pageNodeId, []() {
        return AceType::MakeRefPtr<NG::PagePattern>(AceType::MakeRefPtr<NG::PageInfo>(2, "index", "index.js"));
    });
    std::list<RefPtr<UINode>> children;
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->GetFrameNodeChildren(pageNode, children);
    EXPECT_EQ(children.size(), 0);
}

/**
 * @tc.name: GetFrameNodeChildrenTest005
 * @tc.desc: Test GetFrameNodeChildren with a stage node
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetFrameNodeChildrenTest005, TestSize.Level1)
{
    auto stageNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto stageNode = NG::FrameNode::GetOrCreateFrameNode("stage", stageNodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    std::list<RefPtr<UINode>> children;
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->GetFrameNodeChildren(stageNode, children);
    EXPECT_EQ(children.size(), 0);
}

/**
 * @tc.name: GetFrameNodeChildrenTest006
 * @tc.desc: Test GetFrameNodeChildren with a null node
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetFrameNodeChildrenTest006, TestSize.Level1)
{
    RefPtr<UINode> node = nullptr;
    std::list<RefPtr<UINode>> children;
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->GetFrameNodeChildren(node, children);
    EXPECT_EQ(children.size(), 0);
}

/**
 * @tc.name: GetFrameNodeChildrenTest007
 * @tc.desc: Test GetFrameNodeChildren with a node having children
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetFrameNodeChildrenTest007, TestSize.Level1)
{
    auto parentNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parentNode = NG::FrameNode::GetOrCreateFrameNode("parent", parentNodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto childNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childNode = NG::FrameNode::GetOrCreateFrameNode("child", childNodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    parentNode->AddChild(childNode);
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);

    std::list<RefPtr<UINode>> children;
    inspector->collector_ = collector;
    inspector->GetFrameNodeChildren(parentNode, children);
    EXPECT_EQ(children.size(), 1);
    EXPECT_EQ(children.front(), parentNode);
}

/**
 * @tc.name: GetInspectorChildrenTest001
 * @tc.desc: Test GetInspectorChildren with a valid SpanNode
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorChildrenTest001, TestSize.Level1)
{
    auto spanNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto spanNode = AceType::MakeRefPtr<SpanNode>(spanNodeId);
    auto jsonNodeArray = JsonUtil::CreateArray(true);
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->GetInspectorChildren(spanNode, jsonNodeArray, true);
    EXPECT_EQ(jsonNodeArray->GetArraySize(), 0);
}

/**
 * @tc.name: GetInspectorChildrenTest002
 * @tc.desc: Test GetInspectorChildren with a null FrameNode
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorChildrenTest002, TestSize.Level1)
{
    RefPtr<FrameNode> node = nullptr;
    auto jsonNodeArray = JsonUtil::CreateArray(true);
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->GetInspectorChildren(node, jsonNodeArray, true);
    EXPECT_EQ(jsonNodeArray->GetArraySize(), 0);
}

/**
 * @tc.name: GetInspectorChildrenTest003
 * @tc.desc: Test GetInspectorChildren with an inactive node and enableAllNodes false
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorChildrenTest003, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("Row", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    node->SetActive(false);
    auto jsonNodeArray = JsonUtil::CreateArray(true);
    TreeParams params { false };
    params.enableAllNodes = false;
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->GetInspectorChildren(node, jsonNodeArray, false);
    EXPECT_EQ(jsonNodeArray->GetArraySize(), 0);
}

/**
 * @tc.name: GetInspectorChildrenTest004
 * @tc.desc: Test GetInspectorChildren with a visible node and isVisibleOnly true
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorChildrenTest004, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("Row", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto layoutProperty = node->GetLayoutProperty();
    layoutProperty->UpdateVisibility(VisibleType::VISIBLE);
    auto jsonNodeArray = JsonUtil::CreateArray(true);
    TreeParams params { false };
    params.isVisibleOnly = true;
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->deviceRect_.SetRect(0, 0, 100, 100);
    inspector->GetInspectorChildren(node, jsonNodeArray, true);
    EXPECT_EQ(jsonNodeArray->GetArraySize(), 0);
}

/**
 * @tc.name: GetInspectorChildrenTest005
 * @tc.desc: Test GetInspectorChildren with a non-visible node and isVisibleOnly true
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorChildrenTest005, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("Row", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto layoutProperty = node->GetLayoutProperty();
    layoutProperty->UpdateVisibility(VisibleType::GONE);
    auto jsonNodeArray = JsonUtil::CreateArray(true);
    TreeParams params { false };
    params.isVisibleOnly = true;
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->deviceRect_.SetRect(0, 0, 100, 100);
    inspector->GetInspectorChildren(node, jsonNodeArray, true);
    EXPECT_EQ(jsonNodeArray->GetArraySize(), 0);
}

/**
 * @tc.name: GetInspectorChildrenTest006
 * @tc.desc: Test GetInspectorChildren with a node having children
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, GetInspectorChildrenTest006, TestSize.Level1)
{
    auto parentNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto parentNode = NG::FrameNode::GetOrCreateFrameNode("parent", parentNodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto childNodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto childNode = NG::FrameNode::GetOrCreateFrameNode("child", childNodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    parentNode->AddChild(childNode);
    auto jsonNodeArray = JsonUtil::CreateArray(true);
    int32_t containerId = 100;
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(containerId, params);
    auto collector = std::make_shared<Recorder::InspectorTreeCollector>(
        [](const std::shared_ptr<std::string> result) {}, false);
    inspector->collector_ = collector;
    inspector->GetInspectorChildren(parentNode, jsonNodeArray, true);
    EXPECT_EQ(jsonNodeArray->GetArraySize(), 0);
}

/**
 * @tc.name: FillInspectorAttrsTest001
 * @tc.desc: Test FillInspectorAttrs with isNewVersion true
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, FillInspectorAttrsTest001, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("test", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto jsonNode = JsonUtil::Create(true);
    TreeParams params { false };
    params.isNewVersion = true;
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->FillInspectorAttrs(node, jsonNode);
    EXPECT_TRUE(jsonNode->Contains(INSPECTOR_ATTRS));
}

/**
 * @tc.name: FillInspectorAttrsTest002
 * @tc.desc: Test FillInspectorAttrs with enableFullAttrs true
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, FillInspectorAttrsTest002, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("test", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto jsonNode = JsonUtil::Create(true);
    TreeParams params { false };
    params.enableFullAttrs = true;
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->FillInspectorAttrs(node, jsonNode);
    EXPECT_TRUE(jsonNode->Contains(INSPECTOR_ATTRS));
}

/**
 * @tc.name: FillInspectorAttrsTest003
 * @tc.desc: Test FillInspectorAttrs with label and content present
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, FillInspectorAttrsTest003, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("test", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto jsonNode = JsonUtil::Create(true);
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->FillInspectorAttrs(node, jsonNode);
    EXPECT_TRUE(jsonNode->Contains(INSPECTOR_ATTR_ID));
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_ENABLED));
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_OPACITY));
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_ZINDEX));
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_VISIBILITY));
}

/**
 * @tc.name: FillInspectorAttrsTest004
 * @tc.desc: Test FillInspectorAttrs with label absent
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, FillInspectorAttrsTest004, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("test", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto jsonNode = JsonUtil::Create(true);
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->FillInspectorAttrs(node, jsonNode);
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_LABEL));
}

/**
 * @tc.name: FillInspectorAttrsTest005
 * @tc.desc: Test FillInspectorAttrs with content absent
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, FillInspectorAttrsTest005, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("test", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto jsonNode = JsonUtil::Create(true);
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->FillInspectorAttrs(node, jsonNode);
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_CONTENT));
}

/**
 * @tc.name: FillInspectorAttrsTest006
 * @tc.desc: Test FillInspectorAttrs with node having no attributes
 * @tc.type: FUNC
 */
HWTEST_F(SimplifiedInspectorTestNg, FillInspectorAttrsTest006, TestSize.Level1)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NG::FrameNode::GetOrCreateFrameNode("test", nodeId, []() {
        return AceType::MakeRefPtr<NG::Pattern>();
    });
    auto jsonNode = JsonUtil::Create(true);
    TreeParams params { false };
    auto inspector = std::make_shared<SimplifiedInspector>(0, params);
    inspector->FillInspectorAttrs(node, jsonNode);
    EXPECT_TRUE(jsonNode->Contains(INSPECTOR_ATTR_ID));
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_ENABLED));
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_OPACITY));
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_ZINDEX));
    EXPECT_FALSE(jsonNode->Contains(INSPECTOR_VISIBILITY));
}
#ifndef CROSS_PLATFORM
// A pending input arriving after traversal starts must stop siblings and parent attribute collection.
HWTEST_F(SimplifiedInspectorTestNg, InputInterruptStopsTraversal, TestSize.Level1)
{
    auto root = FrameNode::CreateFrameNode("Root", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    for (int i = 0; i < 10; ++i) {
        root->AddChild(FrameNode::CreateFrameNode("Child", ElementRegister::GetInstance()->MakeUniqueId(),
            AceType::MakeRefPtr<Pattern>()));
    }
    int probes = 0;
    InspectorTreeInputGuard guard(3, [&probes]() { return ++probes == 2; });
    auto tree = JsonUtil::CreateSharedPtrJson();
    root->DumpSimplifyTreeWithParamConfig(0, tree, false);
    EXPECT_TRUE(InspectorTreeInputGuard::IsInterrupted());
    EXPECT_EQ(probes, 2);
    EXPECT_FALSE(tree->Contains("$type"));
}

HWTEST_F(SimplifiedInspectorTestNg, InputInterruptRecovery, TestSize.Level1)
{
    auto root = FrameNode::CreateFrameNode("Root", ElementRegister::GetInstance()->MakeUniqueId(),
        AceType::MakeRefPtr<Pattern>());
    {
        InspectorTreeInputGuard guard(1, []() { return true; });
        auto tree = JsonUtil::CreateSharedPtrJson();
        root->DumpSimplifyTreeWithParamConfig(0, tree, false);
        EXPECT_FALSE(tree->Contains("$type"));
    }
    InspectorTreeInputGuard guard(1, []() { return false; });
    auto tree = JsonUtil::CreateSharedPtrJson();
    root->DumpSimplifyTreeWithParamConfig(0, tree, false);
    EXPECT_FALSE(InspectorTreeInputGuard::IsInterrupted());
    EXPECT_TRUE(tree->Contains("$type"));
}
#endif
} // namespace OHOS::Ace::NG
