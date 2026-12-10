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

#include <cstdint>
#include <memory>
#include <string>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/log/material_statistic_event_info.h"
#include "base/memory/ace_type.h"
#include "base/utils/utils.h"
#include "core/common/ace_application_info.h"
#include "core/common/statistic_event_reporter.h"
#include "core/components/common/properties/ui_material.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/manager/material/material_processor.h"
#include "core/components_ng/manager/material/material_processor_helper.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/sheet/sheet_presentation_pattern.h"
#include "core/components_ng/pattern/stage/page_info.h"
#include "core/components_ng/pattern/stage/page_pattern.h"
#include "core/components_ng/render/render_context.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/base/element_register.h"
#include "core/pipeline_ng/pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int64_t HUGE_DEADLINE = INT64_MAX;
constexpr double SCREEN_WIDTH = 720.0;
constexpr double SCREEN_HEIGHT = 1280.0;
// Keep in sync with material_processor.cpp TARGET_SELECT.
const std::string TARGET_SELECT_SOURCE = "Select ShowSelectMenu";
const std::string TARGET_TEXT_COPY_SOURCE = "SelectOverlayNode ShowSelectOverlay";
const std::string TARGET_TEXT_COPY_EXT_SOURCE = "extensionMenu";
const std::string TARGET_MENU_SOURCE = "MenuManager OnShowMenuAnimationFinished";
const std::string TARGET_POPUP_SOURCE = "overlay ShowPopupAnimationNG";
const std::string TARGET_SUB_MENU_SOURCE = "MenuItem ShowSubMenuHelper";

class MaterialDisablePattern : public Pattern {
public:
    int32_t onMaterialDisableCount_ = 0;
    void OnMaterialDisable() override
    {
        onMaterialDisableCount_++;
    }
};

int32_t MakeId()
{
    return ElementRegister::GetInstance()->MakeUniqueId();
}

RefPtr<FrameNode> CreateNode(const std::string& tag, const RefPtr<Pattern>& pattern = nullptr)
{
    auto nodePattern = pattern ? pattern : AceType::MakeRefPtr<Pattern>();
    auto node = FrameNode::CreateFrameNode(tag, MakeId(), nodePattern);
    // FrameNode::isActive_ defaults to false: the scope gate and the page context
    // stats skip inactive nodes, so activate every test node explicitly.
    node->SetActive(true);
    return node;
}

RefPtr<FrameNode> CreatePageNode(const std::string& url)
{
    auto pageInfo = AceType::MakeRefPtr<PageInfo>(MakeId(), url, url);
    auto node = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, MakeId(), AceType::MakeRefPtr<PagePattern>(pageInfo));
    node->SetActive(true);
    return node;
}

RefPtr<FrameNode> CreateNavDestinationNode(const std::string& name)
{
    auto node = FrameNode::CreateFrameNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, MakeId(), AceType::MakeRefPtr<NavDestinationPattern>());
    node->SetActive(true);
    auto navDestPattern = node->GetPattern<NavDestinationPattern>();
    if (navDestPattern) {
        navDestPattern->SetName(name);
    }
    return node;
}

void SetFrameSize(const RefPtr<FrameNode>& node, double width, double height)
{
    ASSERT_NE(node, nullptr);
    ASSERT_NE(node->GetGeometryNode(), nullptr);
    node->GetGeometryNode()->SetFrameSize(SizeF(static_cast<float>(width), static_cast<float>(height)));
}

void SetNodeHidden(const RefPtr<FrameNode>& node)
{
    node->GetLayoutProperty()->UpdateVisibility(VisibleType::INVISIBLE);
}

// Stores an IMMERSIVE material (the type tracked by the processor) on the rc.
void ApplyImmersiveMaterial(const RefPtr<FrameNode>& node)
{
    node->GetRenderContext()->SetSystemMaterial(MaterialUtils::GetInitMaterial(UiMaterialStyle::REGULAR));
}

// Stores a plain (NON-immersive) material, safe for the suppress/restore chains.
void ApplyPlainMaterial(const RefPtr<FrameNode>& node)
{
    node->GetRenderContext()->SetSystemMaterial(AceType::MakeRefPtr<UiMaterial>());
}

std::shared_ptr<StatisticEventReporter> GetReporter()
{
    return MockPipelineContext::GetCurrent()->GetStatisticEventReporter();
}

void FlushPredictTasks(int64_t deadline)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->OnIdle(deadline);
}

size_t CountEvents(MaterialStatisticEventType type)
{
    auto reporter = GetReporter();
    if (!reporter) {
        return 0;
    }
    size_t count = 0;
    for (const auto& event : reporter->pendingMaterialEvents_) {
        if (event.type == type) {
            count++;
        }
    }
    return count;
}

const RichOverlayMaterialAreaData* LastOverlayAreaEvent()
{
    auto reporter = GetReporter();
    if (!reporter) {
        return nullptr;
    }
    for (auto it = reporter->pendingMaterialEvents_.rbegin(); it != reporter->pendingMaterialEvents_.rend(); ++it) {
        if (it->type == MaterialStatisticEventType::MATERIAL_OVERLAY_AREA) {
            return &(it->overlayMaterialArea);
        }
    }
    return nullptr;
}

const RichMaterialNodeStatData* LastNodeStatEvent()
{
    auto reporter = GetReporter();
    if (!reporter) {
        return nullptr;
    }
    for (auto it = reporter->pendingMaterialEvents_.rbegin(); it != reporter->pendingMaterialEvents_.rend(); ++it) {
        if (it->type == MaterialStatisticEventType::MATERIAL_NODE_STAT) {
            return &(it->materialNodeStat);
        }
    }
    return nullptr;
}
} // namespace

class MaterialProcessorTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void MaterialProcessorTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> { return nullptr; });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    MockPipelineContext::GetCurrent()->SetRootSize(SCREEN_WIDTH, SCREEN_HEIGHT);
}

void MaterialProcessorTestNg::TearDownTestCase()
{
    MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void MaterialProcessorTestNg::SetUp()
{
    // Drain predict tasks left over from previous tests with a huge deadline so
    // they run to completion instead of being re-posted.
    MockPipelineContext::GetCurrent()->OnIdle(HUGE_DEADLINE);
    AceApplicationInfo::GetInstance().SetUIMaterialState("");
    AceApplicationInfo::GetInstance().SetIsSystemApp(false);
    MockPipelineContext::GetCurrent()->statisticEventReporter_ = std::make_shared<StatisticEventReporter>();
}

void MaterialProcessorTestNg::TearDown()
{
    AceApplicationInfo::GetInstance().SetUIMaterialState("");
    AceApplicationInfo::GetInstance().SetIsSystemApp(false);
    MockPipelineContext::GetCurrent()->SetRootSize(SCREEN_WIDTH, SCREEN_HEIGHT);
    MockPipelineContext::GetCurrent()->OnIdle(HUGE_DEADLINE);
}

/**
 * @tc.name: RegisterAndUnregister001
 * @tc.desc: Test Register/Unregister of material nodes: null node is ignored,
 *           registered node is tracked by id, unregister unknown id is a no-op.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, RegisterAndUnregister001, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->Register(nullptr);
    EXPECT_TRUE(processor->materialNodes_.empty());

    auto node = CreateNode("test");
    processor->Register(node);
    EXPECT_EQ(processor->materialNodes_.size(), 1);

    processor->Unregister(node->GetId());
    EXPECT_TRUE(processor->materialNodes_.empty());
    processor->Unregister(node->GetId()); // unknown id: no crash
    EXPECT_TRUE(processor->materialNodes_.empty());
}

/**
 * @tc.name: RegisterPageContextNode001
 * @tc.desc: Test RegisterPageContextNode/UnregisterPageContextNode: null node is
 *           ignored, node tracked by id, unregister unknown id is a no-op.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, RegisterPageContextNode001, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(nullptr);
    EXPECT_TRUE(processor->pageContextStats_.empty());

    auto node = CreateNode("test");
    processor->RegisterPageContextNode(node);
    EXPECT_EQ(processor->pageContextStats_.size(), 1);

    processor->UnregisterPageContextNode(node->GetId());
    EXPECT_TRUE(processor->pageContextStats_.empty());
    processor->UnregisterPageContextNode(node->GetId()); // unknown id: no crash
    EXPECT_TRUE(processor->pageContextStats_.empty());
}

/**
 * @tc.name: ApplyScopeGate001
 * @tc.desc: ApplyScopeGate with a null pipeline returns immediately without
 *           pruning registered nodes.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate001, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    processor->Register(node);
    processor->ApplyScopeGate(nullptr);
    EXPECT_EQ(processor->materialNodes_.size(), 1);
}

/**
 * @tc.name: ApplyScopeGate002
 * @tc.desc: ApplyScopeGate returns early when material is globally disabled:
 *           registered node is not pruned and not suppressed.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate002, TestSize.Level1)
{
    AceApplicationInfo::GetInstance().SetUIMaterialState("disable");
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_EQ(processor->materialNodes_.size(), 1);
    EXPECT_FALSE(node->GetRenderContext()->IsMaterialSuppressed());
}

/**
 * @tc.name: ApplyScopeGate003
 * @tc.desc: ApplyScopeGate prunes entries whose weak node reference expired,
 *           keeping live nodes registered.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate003, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    {
        auto stale = CreateNode("stale");
        processor->Register(stale);
    } // stale destroyed: ElementRegister only holds a weak reference
    auto live = CreateNode("live");
    ApplyPlainMaterial(live);
    live->SetInTitleBar(true);
    processor->Register(live);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_EQ(processor->materialNodes_.size(), 1);
    EXPECT_FALSE(live->GetRenderContext()->IsMaterialSuppressed());
}

/**
 * @tc.name: ApplyScopeGate004
 * @tc.desc: ApplyScopeGate prunes nodes marked as destroying.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate004, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    processor->Register(node);
    node->SetInDestroying();
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_TRUE(processor->materialNodes_.empty());
}

/**
 * @tc.name: ApplyScopeGate005
 * @tc.desc: ApplyScopeGate prunes nodes whose context differs from the target
 *           pipeline (multi-instance case).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate005, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    processor->Register(node);
    auto otherPipeline = AceType::MakeRefPtr<MockPipelineContext>();
    processor->ApplyScopeGate(otherPipeline);
    EXPECT_TRUE(processor->materialNodes_.empty());
}

/**
 * @tc.name: ApplyScopeGate006
 * @tc.desc: ApplyScopeGate skips invisible/inactive nodes without suppressing
 *           them and keeps them registered.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate006, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    SetNodeHidden(node);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_EQ(processor->materialNodes_.size(), 1);
    EXPECT_FALSE(node->GetRenderContext()->IsMaterialSuppressed());
    EXPECT_NE(node->GetRenderContext()->GetSystemMaterial(), nullptr);
}

/**
 * @tc.name: ApplyScopeGate007
 * @tc.desc: ApplyScopeGate suppresses the material of an out-of-scope node:
 *           saved material snapshot kept, material cleared, suppressed flag set,
 *           pattern notified via OnMaterialDisable.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate007, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto pattern = AceType::MakeRefPtr<MaterialDisablePattern>();
    auto node = FrameNode::CreateFrameNode("test", MakeId(), pattern);
    node->SetActive(true);
    ApplyPlainMaterial(node);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());

    auto rc = node->GetRenderContext();
    EXPECT_TRUE(rc->IsMaterialSuppressed());
    EXPECT_EQ(rc->GetSystemMaterial(), nullptr);
    auto saved = rc->GetSavedMaterialForSuppress();
    ASSERT_NE(saved, nullptr);
    EXPECT_EQ(saved->GetType(), static_cast<int32_t>(MaterialType::NONE));
    EXPECT_EQ(pattern->onMaterialDisableCount_, 1);
    EXPECT_FALSE(rc->IsMaterialLimiterUpdating());
}

/**
 * @tc.name: ApplyScopeGate008
 * @tc.desc: ApplyScopeGate does not re-suppress an already suppressed node:
 *           saved material snapshot is not overwritten.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate008, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto pattern = AceType::MakeRefPtr<MaterialDisablePattern>();
    auto node = FrameNode::CreateFrameNode("test", MakeId(), pattern);
    node->SetActive(true);
    ApplyPlainMaterial(node);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    ASSERT_TRUE(node->GetRenderContext()->IsMaterialSuppressed());

    // Second pass while still out of scope: stays suppressed, no new snapshot.
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    auto rc = node->GetRenderContext();
    EXPECT_TRUE(rc->IsMaterialSuppressed());
    EXPECT_EQ(rc->GetSystemMaterial(), nullptr);
    EXPECT_NE(rc->GetSavedMaterialForSuppress(), nullptr);
    EXPECT_EQ(pattern->onMaterialDisableCount_, 1);
}

/**
 * @tc.name: ApplyScopeGate009
 * @tc.desc: ApplyScopeGate does nothing for an out-of-scope node without any
 *           material on the render context.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate009, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test"); // no material set
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_FALSE(node->GetRenderContext()->IsMaterialSuppressed());
    EXPECT_EQ(node->GetRenderContext()->GetSystemMaterial(), nullptr);
}

/**
 * @tc.name: ApplyScopeGate010
 * @tc.desc: ApplyScopeGate keeps material effective for nodes inside a titleBar.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate010, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    node->SetInTitleBar(true);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    auto rc = node->GetRenderContext();
    EXPECT_FALSE(rc->IsMaterialSuppressed());
    EXPECT_NE(rc->GetSystemMaterial(), nullptr);
    EXPECT_EQ(rc->GetSavedMaterialForSuppress(), nullptr);
}

/**
 * @tc.name: ApplyScopeGate011
 * @tc.desc: ApplyScopeGate keeps material effective for nodes inside a bottom TabBar.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate011, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    node->SetInBottomTabBar(true);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_FALSE(node->GetRenderContext()->IsMaterialSuppressed());
    EXPECT_NE(node->GetRenderContext()->GetSystemMaterial(), nullptr);
}

/**
 * @tc.name: ApplyScopeGate012
 * @tc.desc: ApplyScopeGate keeps material effective for system apps regardless of scope.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate012, TestSize.Level1)
{
    AceApplicationInfo::GetInstance().SetIsSystemApp(true);
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_FALSE(node->GetRenderContext()->IsMaterialSuppressed());
    EXPECT_NE(node->GetRenderContext()->GetSystemMaterial(), nullptr);
}

/**
 * @tc.name: ApplyScopeGate013
 * @tc.desc: ApplyScopeGate keeps material effective for unrestricted components
 *           (Slider / Toggle / Select tags).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate013, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto slider = CreateNode(V2::SLIDER_ETS_TAG);
    auto toggle = CreateNode(V2::TOGGLE_ETS_TAG);
    auto select = CreateNode(V2::SELECT_ETS_TAG);
    ApplyPlainMaterial(slider);
    ApplyPlainMaterial(toggle);
    ApplyPlainMaterial(select);
    processor->Register(slider);
    processor->Register(toggle);
    processor->Register(select);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_FALSE(slider->GetRenderContext()->IsMaterialSuppressed());
    EXPECT_FALSE(toggle->GetRenderContext()->IsMaterialSuppressed());
    EXPECT_FALSE(select->GetRenderContext()->IsMaterialSuppressed());
}

/**
 * @tc.name: ApplyScopeGate014
 * @tc.desc: ApplyScopeGate keeps material effective for scope-exempt nodes
 *           (popup / dialog / menu / sheet overlays).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate014, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    node->GetRenderContext()->SetMaterialScopeExempt(true);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_FALSE(node->GetRenderContext()->IsMaterialSuppressed());
    EXPECT_NE(node->GetRenderContext()->GetSystemMaterial(), nullptr);
}

/**
 * @tc.name: ApplyScopeGate015
 * @tc.desc: ApplyScopeGate keeps material effective for nodes inside a custom select menu.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate015, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    node->SetInCustomSelectMenu(true);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_FALSE(node->GetRenderContext()->IsMaterialSuppressed());
    EXPECT_NE(node->GetRenderContext()->GetSystemMaterial(), nullptr);
}

/**
 * @tc.name: ApplyScopeGate016
 * @tc.desc: ApplyScopeGate restores the suppressed material when the node re-enters
 *           scope (titleBar): material back, suppressed flag cleared, snapshot cleared.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate016, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    ASSERT_TRUE(node->GetRenderContext()->IsMaterialSuppressed());

    node->SetInTitleBar(true);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    auto rc = node->GetRenderContext();
    EXPECT_FALSE(rc->IsMaterialSuppressed());
    EXPECT_NE(rc->GetSystemMaterial(), nullptr);
    EXPECT_EQ(rc->GetSystemMaterial()->GetType(), static_cast<int32_t>(MaterialType::NONE));
    EXPECT_EQ(rc->GetSavedMaterialForSuppress(), nullptr);
    EXPECT_FALSE(rc->IsMaterialLimiterUpdating());
}

/**
 * @tc.name: ApplyScopeGate017
 * @tc.desc: ApplyScopeGate restore path handles a suppressed node without a saved
 *           material snapshot (restores to a null material without crash).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate017, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    node->GetRenderContext()->SetMaterialSuppressed(true); // manual, no snapshot
    node->SetInBottomTabBar(true);
    processor->Register(node);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    auto rc = node->GetRenderContext();
    EXPECT_FALSE(rc->IsMaterialSuppressed());
    EXPECT_EQ(rc->GetSavedMaterialForSuppress(), nullptr);
}

/**
 * @tc.name: ApplyScopeGate018
 * @tc.desc: ApplyScopeGate full suppress/restore cycle: suppress out of scope, then
 *           restore via system app flag, then suppress again after leaving scope.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ApplyScopeGate018, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto node = CreateNode("test");
    ApplyPlainMaterial(node);
    processor->Register(node);

    // 1. out of scope -> suppressed
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    ASSERT_TRUE(node->GetRenderContext()->IsMaterialSuppressed());

    // 2. system app -> restored
    AceApplicationInfo::GetInstance().SetIsSystemApp(true);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    ASSERT_FALSE(node->GetRenderContext()->IsMaterialSuppressed());
    ASSERT_NE(node->GetRenderContext()->GetSystemMaterial(), nullptr);

    // 3. leaves scope again -> suppressed once more
    AceApplicationInfo::GetInstance().SetIsSystemApp(false);
    processor->ApplyScopeGate(MockPipelineContext::GetCurrent());
    EXPECT_TRUE(node->GetRenderContext()->IsMaterialSuppressed());
    EXPECT_EQ(node->GetRenderContext()->GetSystemMaterial(), nullptr);
    EXPECT_NE(node->GetRenderContext()->GetSavedMaterialForSuppress(), nullptr);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea001
 * @tc.desc: ReportOverlayNodeMaterialArea ignores Select menus (source TARGET_SELECT).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea001, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode(V2::SELECT_ETS_TAG);
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host, TARGET_SELECT_SOURCE);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 0);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea002
 * @tc.desc: ReportOverlayNodeMaterialArea ignores a null host.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea002, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->ReportOverlayNodeMaterialArea(nullptr);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 0);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea003
 * @tc.desc: ReportOverlayNodeMaterialArea skips a node whose material is not
 *           immersive and whose parent is not Slider/Toggle.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea003, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("test");
    SetFrameSize(host, 600.0, 400.0);
    ApplyPlainMaterial(host); // NON-immersive material
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 0);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea004
 * @tc.desc: ReportOverlayNodeMaterialArea skips a node without any material when
 *           its parent is not Slider/Toggle.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea004, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("test");
    SetFrameSize(host, 600.0, 400.0);
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 0);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea005
 * @tc.desc: ReportOverlayNodeMaterialArea with a Toggle parent reports even
 *           without an immersive material; target tag resolves to the parent tag.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea005, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto parent = CreateNode(V2::TOGGLE_ETS_TAG);
    auto host = CreateNode("test");
    parent->AddChild(host);
    SetFrameSize(host, 600.0, 400.0);
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 1);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "Toggle");
    EXPECT_EQ(data->nodeId, host->GetId());
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea006
 * @tc.desc: ReportOverlayNodeMaterialArea with a Slider parent reports without
 *           needing an immersive material.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea006, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto parent = CreateNode(V2::SLIDER_ETS_TAG);
    auto host = CreateNode("test");
    parent->AddChild(host);
    SetFrameSize(host, 600.0, 400.0);
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 1);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "Slider");
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea007
 * @tc.desc: ReportOverlayNodeMaterialArea skips zero-area nodes.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea007, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("test");
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 0);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea008
 * @tc.desc: ReportOverlayNodeMaterialArea reports a node whose own tag is in the
 *           target tag list; event carries full geometry data.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea008, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("Toast");
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 1);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "Toast");
    EXPECT_EQ(data->nodeId, host->GetId());
    EXPECT_DOUBLE_EQ(data->width, 600.0);
    EXPECT_DOUBLE_EQ(data->height, 400.0);
    EXPECT_DOUBLE_EQ(data->area, 240000.0);
    EXPECT_DOUBLE_EQ(data->screenWidth, SCREEN_WIDTH);
    EXPECT_DOUBLE_EQ(data->screenHeight, SCREEN_HEIGHT);
    EXPECT_NEAR(data->areaPercent, 240000.0 / (SCREEN_WIDTH * SCREEN_HEIGHT), 1e-9);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea009
 * @tc.desc: ReportOverlayNodeMaterialArea maps the text copy source to "Text Copy".
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea009, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("test");
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host, TARGET_TEXT_COPY_SOURCE);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 1);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "Text Copy");
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea010
 * @tc.desc: ReportOverlayNodeMaterialArea maps the extension menu source to "Text Copy ExtMenu".
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea010, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("test");
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host, TARGET_TEXT_COPY_EXT_SOURCE);
    FlushPredictTasks(HUGE_DEADLINE);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "Text Copy ExtMenu");
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea011
 * @tc.desc: ReportOverlayNodeMaterialArea maps the menu source to "Menu or Select Menu".
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea011, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("test");
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host, TARGET_MENU_SOURCE);
    FlushPredictTasks(HUGE_DEADLINE);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "Menu or Select Menu");
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea012
 * @tc.desc: ReportOverlayNodeMaterialArea maps the popup source to "Popup or Tips".
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea012, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("test");
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host, TARGET_POPUP_SOURCE);
    FlushPredictTasks(HUGE_DEADLINE);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "Popup or Tips");
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea013
 * @tc.desc: ReportOverlayNodeMaterialArea maps the sub menu source to "Sub Menu".
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea013, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("test");
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host, TARGET_SUB_MENU_SOURCE);
    FlushPredictTasks(HUGE_DEADLINE);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "Sub Menu");
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea014
 * @tc.desc: ReportOverlayNodeMaterialArea leaves an empty target tag when neither
 *           the node tag, the parent tag nor the source matches a known target.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea014, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto parent = CreateNode("Column");
    auto host = CreateNode("test");
    parent->AddChild(host);
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 1);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "");
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea015
 * @tc.desc: ReportOverlayNodeMaterialArea drops events below the area threshold
 *           (area / screen area < 0.2).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea015, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("Toast");
    SetFrameSize(host, 100.0, 100.0); // 10000 / 921600 < 0.2
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 0);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea016
 * @tc.desc: ReportOverlayNodeMaterialArea skips reporting when the screen size is
 *           zero (no predict task posted).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea016, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->SetRootSize(0.0, 0.0);
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("Toast");
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 0);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea017
 * @tc.desc: ReportOverlayNodeMaterialArea re-posts the flush task to the next
 *           predict phase when the deadline is exceeded, then completes.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea017, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto host = CreateNode("Toast");
    SetFrameSize(host, 600.0, 400.0);
    ApplyImmersiveMaterial(host);
    processor->ReportOverlayNodeMaterialArea(host);
    // Deadline already exceeded: the task re-posts itself, nothing is sent yet.
    FlushPredictTasks(0);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 0);
    // Next predict phase with a valid deadline: the re-posted task completes.
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 1);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tag, "Toast");
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea018
 * @tc.desc: ReportOverlayNodeMaterialArea uses the sheet presentation pattern
 *           height for a SheetPage with bottom style.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea018, TestSize.Level1)
{
    auto sheetPattern = AceType::MakeRefPtr<SheetPresentationPattern>(-1, "", nullptr);
    sheetPattern->sheetType_ = SheetType::SHEET_BOTTOM; // bottom style
    sheetPattern->height_ = 500.0f;
    auto host = FrameNode::CreateFrameNode(V2::SHEET_PAGE_TAG, MakeId(), sheetPattern);
    SetFrameSize(host, 720.0, 600.0); // frame height overridden by pattern height
    ApplyImmersiveMaterial(host);
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 1);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_DOUBLE_EQ(data->height, 500.0);
    EXPECT_DOUBLE_EQ(data->width, 720.0);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea019
 * @tc.desc: ReportOverlayNodeMaterialArea uses the center height for a SheetPage
 *           with center style.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea019, TestSize.Level1)
{
    auto sheetPattern = AceType::MakeRefPtr<SheetPresentationPattern>(-1, "", nullptr);
    sheetPattern->sheetType_ = SheetType::SHEET_CENTER; // not bottom style
    sheetPattern->SetCenterHeight(400.0f);
    auto host = FrameNode::CreateFrameNode(V2::SHEET_PAGE_TAG, MakeId(), sheetPattern);
    SetFrameSize(host, 720.0, 600.0);
    ApplyImmersiveMaterial(host);
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 1);
    auto* data = LastOverlayAreaEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_DOUBLE_EQ(data->height, 400.0);
}

/**
 * @tc.name: ReportOverlayNodeMaterialArea020
 * @tc.desc: ReportOverlayNodeMaterialArea skips a SheetPage node without a sheet
 *           presentation pattern (GetOverlayDimensions returns false).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportOverlayNodeMaterialArea020, TestSize.Level1)
{
    auto host = CreateNode(V2::SHEET_PAGE_TAG); // plain pattern, no SheetPresentationPattern
    SetFrameSize(host, 720.0, 600.0);
    ApplyImmersiveMaterial(host);
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->ReportOverlayNodeMaterialArea(host);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_OVERLAY_AREA), 0);
}

/**
 * @tc.name: ReportPageContextStats001
 * @tc.desc: ReportPageContextStats with no registered page context nodes does not
 *           emit an event.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats001, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->ReportPageContextStats(-1, PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats002
 * @tc.desc: ReportPageContextStats prunes page context entries whose weak node
 *           reference expired.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats002, TestSize.Level1)
{
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    {
        auto stale = CreateNode("stale");
        processor->RegisterPageContextNode(stale);
    } // destroyed: ElementRegister only holds a weak reference
    processor->ReportPageContextStats(-1, PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_TRUE(processor->pageContextStats_.empty());
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats003
 * @tc.desc: ReportPageContextStats returns early when the screen size is zero.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats003, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->SetRootSize(0.0, 0.0);
    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    auto page = CreatePageNode("pages/index");
    auto node = CreateNode("test");
    page->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(page->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
    EXPECT_EQ(processor->pageContextStats_.size(), 1); // node kept registered
}

/**
 * @tc.name: ReportPageContextStats004
 * @tc.desc: ReportPageContextStats classifies a node in a Navigation NavBar and
 *           emits a stat event with nav container info and the navbar name.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats004, TestSize.Level1)
{
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto navBar = CreateNode(V2::NAVBAR_ETS_TAG);
    auto node = CreateNode("test");
    navigation->AddChild(navBar);
    navBar->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(navBar->GetId(), PageLogContainerType::NavContainer);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 1);
    auto* data = LastNodeStatEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->containerType, "navigation-tabs-page");
    EXPECT_EQ(data->containerId, navigation->GetId());
    EXPECT_EQ(data->navCount, 1);
    EXPECT_EQ(data->tabsCount, 0);
    EXPECT_EQ(data->pageCount, 0);
    EXPECT_EQ(data->navName, "navbar");
    EXPECT_EQ(data->pageName, "");
    EXPECT_EQ(data->tabIndex, -1);
    ASSERT_EQ(data->entries.size(), 1);
    EXPECT_EQ(data->entries[0].nodeId, node->GetId());
    EXPECT_EQ(data->entries[0].tag, "test");
    EXPECT_EQ(data->entries[0].containerId, navigation->GetId());
    EXPECT_DOUBLE_EQ(data->entries[0].width, 600.0);
    EXPECT_DOUBLE_EQ(data->entries[0].height, 400.0);
    EXPECT_DOUBLE_EQ(data->entries[0].area, 240000.0);
    EXPECT_NEAR(data->areaPercent, 240000.0 / (SCREEN_WIDTH * SCREEN_HEIGHT), 1e-9);
}

/**
 * @tc.name: ReportPageContextStats005
 * @tc.desc: ReportPageContextStats resolves the nav destination name and reports
 *           the node in the nav container.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats005, TestSize.Level1)
{
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto navDest = CreateNavDestinationNode("myDest");
    auto node = CreateNode("test");
    navigation->AddChild(navDest);
    navDest->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(navDest->GetId(), PageLogContainerType::NavContainer);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 1);
    auto* data = LastNodeStatEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->navCount, 1);
    EXPECT_EQ(data->containerId, navigation->GetId());
    EXPECT_EQ(data->navName, "myDest");
    EXPECT_EQ(data->pageName, "");
}

/**
 * @tc.name: ReportPageContextStats006
 * @tc.desc: ReportPageContextStats resolves the page url when the nav destination
 *           is nested in a page.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats006, TestSize.Level1)
{
    auto page = CreatePageNode("pages/detail");
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto navDest = CreateNavDestinationNode("destInPage");
    auto node = CreateNode("test");
    page->AddChild(navigation);
    navigation->AddChild(navDest);
    navDest->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(navDest->GetId(), PageLogContainerType::NavContainer);
    FlushPredictTasks(HUGE_DEADLINE);
    auto* data = LastNodeStatEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->navName, "destInPage");
    EXPECT_EQ(data->pageName, "pages/detail");
}

/**
 * @tc.name: ReportPageContextStats007
 * @tc.desc: ReportPageContextStats classifies a node in a TabContent and emits a
 *           stat event with tab container info and the tab index.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats007, TestSize.Level1)
{
    auto tabs = CreateNode(V2::TABS_ETS_TAG);
    auto tabContent = CreateNode(V2::TAB_CONTENT_ITEM_ETS_TAG);
    auto node = CreateNode("test");
    tabs->AddChild(tabContent);
    tabContent->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(tabContent->GetId(), PageLogContainerType::TabContainer, 3);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 1);
    auto* data = LastNodeStatEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tabsCount, 1);
    EXPECT_EQ(data->navCount, 0);
    EXPECT_EQ(data->pageCount, 0);
    // data.containerId always carries the nav container id: no nav node -> -1
    EXPECT_EQ(data->containerId, -1);
    EXPECT_EQ(data->tabIndex, 3);
    ASSERT_EQ(data->entries.size(), 1);
    EXPECT_EQ(data->entries[0].containerId, tabs->GetId());
}

/**
 * @tc.name: ReportPageContextStats008
 * @tc.desc: ReportPageContextStats classifies a node in a page and emits a stat
 *           event with the page container info and page url.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats008, TestSize.Level1)
{
    auto page = CreatePageNode("pages/index");
    auto node = CreateNode("test");
    page->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(page->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 1);
    auto* data = LastNodeStatEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->pageCount, 1);
    EXPECT_EQ(data->navCount, 0);
    EXPECT_EQ(data->tabsCount, 0);
    // data.containerId always carries the nav container id: no nav node -> -1
    EXPECT_EQ(data->containerId, -1);
    EXPECT_EQ(data->pageName, "pages/index");
    ASSERT_EQ(data->entries.size(), 1);
    EXPECT_EQ(data->entries[0].containerId, page->GetId());
}

/**
 * @tc.name: ReportPageContextStats009
 * @tc.desc: ReportPageContextStats mixes nav and page nodes in one batch when a
 *           navigation is nested in a page.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats009, TestSize.Level1)
{
    auto page = CreatePageNode("pages/mixed");
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto navBar = CreateNode(V2::NAVBAR_ETS_TAG);
    auto navNode = CreateNode("navChild");
    auto pageNode = CreateNode("pageChild");
    page->AddChild(navigation);
    navigation->AddChild(navBar);
    navBar->AddChild(navNode);
    page->AddChild(pageNode);
    SetFrameSize(navNode, 600.0, 400.0);
    SetFrameSize(pageNode, 600.0, 400.0);
    navNode->SetInTitleBar(true);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(navNode);
    processor->RegisterPageContextNode(pageNode);
    processor->ReportPageContextStats(page->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 1);
    auto* data = LastNodeStatEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->navCount, 1);
    EXPECT_EQ(data->pageCount, 1);
    // data.containerId always carries the nav container id (the navigation ancestor)
    EXPECT_EQ(data->containerId, navigation->GetId());
    EXPECT_EQ(data->pageName, "pages/mixed");
    ASSERT_EQ(data->entries.size(), 2);
    // nav entry keeps the navigation container id and the title bar flag
    EXPECT_EQ(data->entries[0].containerId, navigation->GetId());
    EXPECT_TRUE(data->entries[0].inTitleBar);
    EXPECT_FALSE(data->entries[0].inBottomTabBar);
    EXPECT_EQ(data->entries[1].containerId, page->GetId());
    EXPECT_FALSE(data->entries[1].inTitleBar);
}

/**
 * @tc.name: ReportPageContextStats010
 * @tc.desc: ReportPageContextStats skips an invisible node (IsVisibleAndActive false).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats010, TestSize.Level1)
{
    auto page = CreatePageNode("pages/index");
    auto node = CreateNode("test");
    page->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);
    SetNodeHidden(node);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(page->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
    EXPECT_EQ(processor->pageContextStats_.size(), 1); // skipped, kept for later
}

/**
 * @tc.name: ReportPageContextStats011
 * @tc.desc: ReportPageContextStats skips a node whose tab content container is
 *           invisible.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats011, TestSize.Level1)
{
    auto tabs = CreateNode(V2::TABS_ETS_TAG);
    auto tabContent = CreateNode(V2::TAB_CONTENT_ITEM_ETS_TAG);
    auto node = CreateNode("test");
    tabs->AddChild(tabContent);
    tabContent->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);
    SetNodeHidden(tabContent);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(tabContent->GetId(), PageLogContainerType::TabContainer);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats012
 * @tc.desc: ReportPageContextStats skips a node whose nav container (navbar) is
 *           invisible.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats012, TestSize.Level1)
{
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto navBar = CreateNode(V2::NAVBAR_ETS_TAG);
    auto node = CreateNode("test");
    navigation->AddChild(navBar);
    navBar->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);
    SetNodeHidden(navBar);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(navBar->GetId(), PageLogContainerType::NavContainer);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats013
 * @tc.desc: ReportPageContextStats skips a node whose nav container (navDestination)
 *           is invisible.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats013, TestSize.Level1)
{
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto navDest = CreateNavDestinationNode("dest");
    auto node = CreateNode("test");
    navigation->AddChild(navDest);
    navDest->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);
    SetNodeHidden(navDest);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(navDest->GetId(), PageLogContainerType::NavContainer);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats014
 * @tc.desc: ReportPageContextStats skips a node without any container ancestor
 *           (MatchesPageScope: all ids -1).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats014, TestSize.Level1)
{
    auto node = CreateNode("orphan");
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(node->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats015
 * @tc.desc: ReportPageContextStats skips a page node when the target container id
 *           does not match its page id.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats015, TestSize.Level1)
{
    auto page = CreatePageNode("pages/index");
    auto otherPage = CreatePageNode("pages/other");
    auto node = CreateNode("test");
    page->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(otherPage->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats016
 * @tc.desc: ReportPageContextStats skips a nav node when neither a navbar nor a
 *           navDestination exists (MatchesNavContainerScope).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats016, TestSize.Level1)
{
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto node = CreateNode("test"); // directly under Navigation, no NavBar/NavDestination
    navigation->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(navigation->GetId(), PageLogContainerType::NavContainer);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats017
 * @tc.desc: ReportPageContextStats skips a nav node when the target id differs
 *           from its navBar/navDestination ids.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats017, TestSize.Level1)
{
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto navBar = CreateNode(V2::NAVBAR_ETS_TAG);
    auto node = CreateNode("test");
    navigation->AddChild(navBar);
    navBar->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(navigation->GetId(), PageLogContainerType::NavContainer);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats018
 * @tc.desc: ReportPageContextStats skips a tabs node when the target id differs
 *           from its tabContent id (MatchesTabContainerScope).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats018, TestSize.Level1)
{
    auto tabs = CreateNode(V2::TABS_ETS_TAG);
    auto tabContent = CreateNode(V2::TAB_CONTENT_ITEM_ETS_TAG);
    auto node = CreateNode("test");
    tabs->AddChild(tabContent);
    tabContent->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(tabs->GetId(), PageLogContainerType::TabContainer);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats019
 * @tc.desc: ReportPageContextStats skips every node for an unknown container type
 *           (MatchesContainerScope default branch).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats019, TestSize.Level1)
{
    auto page = CreatePageNode("pages/index");
    auto node = CreateNode("test");
    page->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(page->GetId(), static_cast<PageLogContainerType>(99)); // invalid type
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats020
 * @tc.desc: ReportPageContextStats drops the batch when the total material area is
 *           below the report threshold.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats020, TestSize.Level1)
{
    auto page = CreatePageNode("pages/index");
    auto node = CreateNode("test");
    page->AddChild(node);
    SetFrameSize(node, 10.0, 10.0); // 100 / 921600 < 0.2

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(page->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats021
 * @tc.desc: ReportPageContextStats re-posts the flush task when the deadline is
 *           exceeded, then completes on the next predict phase.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats021, TestSize.Level1)
{
    auto page = CreatePageNode("pages/index");
    auto node = CreateNode("test");
    page->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(page->GetId(), PageLogContainerType::Page);
    // Deadline already exceeded: task re-posts itself, nothing is sent yet.
    FlushPredictTasks(0);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
    // Re-posted task completes with a valid deadline.
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 1);
    auto* data = LastNodeStatEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->pageName, "pages/index");
}

/**
 * @tc.name: ReportPageContextStats022
 * @tc.desc: ReportPageContextStats emits no event when all registered nodes were
 *           skipped (empty batch after flush).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats022, TestSize.Level1)
{
    auto page = CreatePageNode("pages/index");
    auto hidden = CreateNode("hidden");
    page->AddChild(hidden);
    SetFrameSize(hidden, 600.0, 400.0);
    SetNodeHidden(hidden);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(hidden);
    processor->ReportPageContextStats(page->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 0);
}

/**
 * @tc.name: ReportPageContextStats023
 * @tc.desc: ReportPageContextStats resolves an empty page name for a page-tagged
 *           target without a PagePattern.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats023, TestSize.Level1)
{
    auto page = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, MakeId(), AceType::MakeRefPtr<Pattern>());
    auto node = CreateNode("test");
    page->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    processor->ReportPageContextStats(page->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 1);
    auto* data = LastNodeStatEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->pageCount, 1);
    EXPECT_EQ(data->pageName, "");
}

/**
 * @tc.name: ReportPageContextStats024
 * @tc.desc: ReportPageContextStats resolves an empty page name when the page
 *           ancestor of the target node was already unregistered.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ReportPageContextStats024, TestSize.Level1)
{
    auto tabs = CreateNode(V2::TABS_ETS_TAG);
    auto tabContent = CreateNode(V2::TAB_CONTENT_ITEM_ETS_TAG);
    auto node = CreateNode("test");
    tabs->AddChild(tabContent);
    tabContent->AddChild(node);
    SetFrameSize(node, 600.0, 400.0);

    // Target node with a page ancestor that is removed from the register before
    // name resolution: GetPageUrlByContainerId finds no frame node.
    auto page = CreatePageNode("pages/gone");
    auto target = CreateNode("target");
    page->AddChild(target);
    ElementRegister::GetInstance()->RemoveItem(page->GetId());

    auto processor = AceType::MakeRefPtr<MaterialProcessor>();
    processor->RegisterPageContextNode(node);
    // Tabs-scope node matches any target when its own pageId is -1.
    processor->ReportPageContextStats(target->GetId(), PageLogContainerType::Page);
    FlushPredictTasks(HUGE_DEADLINE);
    EXPECT_EQ(CountEvents(MaterialStatisticEventType::MATERIAL_NODE_STAT), 1);
    auto* data = LastNodeStatEvent();
    ASSERT_NE(data, nullptr);
    EXPECT_EQ(data->tabsCount, 1);
    EXPECT_EQ(data->pageName, "");
}

/**
 * @tc.name: CollectContainerInfo001
 * @tc.desc: CollectContainerInfo returns all defaults for a node without ancestors.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, CollectContainerInfo001, TestSize.Level1)
{
    auto node = CreateNode("test");
    auto ci = CollectContainerInfo(node);
    EXPECT_EQ(ci.navigationId, -1);
    EXPECT_EQ(ci.tabsId, -1);
    EXPECT_EQ(ci.pageId, -1);
    EXPECT_EQ(ci.navDestinationId, -1);
    EXPECT_EQ(ci.navBarId, -1);
    EXPECT_EQ(ci.tabContentId, -1);
    EXPECT_EQ(ci.containerId, -1);
}

/**
 * @tc.name: CollectContainerInfo002
 * @tc.desc: CollectContainerInfo finds the page ancestor.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, CollectContainerInfo002, TestSize.Level1)
{
    auto page = CreatePageNode("pages/index");
    auto node = CreateNode("test");
    page->AddChild(node);
    auto ci = CollectContainerInfo(node);
    EXPECT_EQ(ci.pageId, page->GetId());
    EXPECT_EQ(ci.containerId, page->GetId());
    EXPECT_EQ(ci.navigationId, -1);
    EXPECT_EQ(ci.tabsId, -1);
}

/**
 * @tc.name: CollectContainerInfo003
 * @tc.desc: CollectContainerInfo finds the navigation ancestor.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, CollectContainerInfo003, TestSize.Level1)
{
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto node = CreateNode("test");
    navigation->AddChild(node);
    auto ci = CollectContainerInfo(node);
    EXPECT_EQ(ci.navigationId, navigation->GetId());
    EXPECT_EQ(ci.containerId, navigation->GetId());
    EXPECT_EQ(ci.pageId, -1);
    EXPECT_EQ(ci.tabsId, -1);
}

/**
 * @tc.name: CollectContainerInfo004
 * @tc.desc: CollectContainerInfo finds the tabs ancestor.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, CollectContainerInfo004, TestSize.Level1)
{
    auto tabs = CreateNode(V2::TABS_ETS_TAG);
    auto node = CreateNode("test");
    tabs->AddChild(node);
    auto ci = CollectContainerInfo(node);
    EXPECT_EQ(ci.tabsId, tabs->GetId());
    EXPECT_EQ(ci.containerId, tabs->GetId());
    EXPECT_EQ(ci.navigationId, -1);
    EXPECT_EQ(ci.pageId, -1);
}

/**
 * @tc.name: CollectContainerInfo005
 * @tc.desc: CollectContainerInfo collects navbar and navDestination ids.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, CollectContainerInfo005, TestSize.Level1)
{
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto navBar = CreateNode(V2::NAVBAR_ETS_TAG);
    auto node = CreateNode("test");
    navigation->AddChild(navBar);
    navBar->AddChild(node);
    auto ci = CollectContainerInfo(node);
    EXPECT_EQ(ci.navigationId, navigation->GetId());
    EXPECT_EQ(ci.navBarId, navBar->GetId());
    EXPECT_EQ(ci.navDestinationId, -1);
    EXPECT_EQ(ci.containerId, navigation->GetId());

    auto navDest = CreateNavDestinationNode("dest");
    navigation->AddChild(navDest);
    auto navDestChild = CreateNode("test");
    navDest->AddChild(navDestChild);
    // CollectContainerInfo walks the ancestor chain, so query from a child node
    auto ciDest = CollectContainerInfo(navDestChild);
    EXPECT_EQ(ciDest.navigationId, navigation->GetId());
    EXPECT_EQ(ciDest.navDestinationId, navDest->GetId());
    EXPECT_EQ(ciDest.navBarId, -1);
}

/**
 * @tc.name: CollectContainerInfo006
 * @tc.desc: CollectContainerInfo collects the tabContent id.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, CollectContainerInfo006, TestSize.Level1)
{
    auto tabs = CreateNode(V2::TABS_ETS_TAG);
    auto tabContent = CreateNode(V2::TAB_CONTENT_ITEM_ETS_TAG);
    auto node = CreateNode("test");
    tabs->AddChild(tabContent);
    tabContent->AddChild(node);
    auto ci = CollectContainerInfo(node);
    EXPECT_EQ(ci.tabsId, tabs->GetId());
    EXPECT_EQ(ci.tabContentId, tabContent->GetId());
    EXPECT_EQ(ci.containerId, tabs->GetId());
}

/**
 * @tc.name: CollectContainerInfo007
 * @tc.desc: CollectContainerInfo walks the full chain: the nearest container wins
 *           and each id type keeps its nearest ancestor.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, CollectContainerInfo007, TestSize.Level1)
{
    auto page = CreatePageNode("pages/full");
    auto navigation = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto navBar = CreateNode(V2::NAVBAR_ETS_TAG);
    auto column = CreateNode("Column");
    auto node = CreateNode("test");
    page->AddChild(navigation);
    navigation->AddChild(navBar);
    navBar->AddChild(column);
    column->AddChild(node);

    auto ci = CollectContainerInfo(node);
    EXPECT_EQ(ci.pageId, page->GetId());
    EXPECT_EQ(ci.navigationId, navigation->GetId());
    EXPECT_EQ(ci.navBarId, navBar->GetId());
    // nearest PAGE / NAVIGATION / TABS ancestor of the node is the Navigation
    EXPECT_EQ(ci.containerId, navigation->GetId());
    EXPECT_EQ(ci.tabsId, -1);
    EXPECT_EQ(ci.tabContentId, -1);
    EXPECT_EQ(ci.navDestinationId, -1);
}

/**
 * @tc.name: CollectContainerInfo008
 * @tc.desc: CollectContainerInfo keeps the nearest container when two containers
 *           of the same kind are nested.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, CollectContainerInfo008, TestSize.Level1)
{
    auto outer = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto inner = CreateNode(V2::NAVIGATION_VIEW_ETS_TAG);
    auto node = CreateNode("test");
    outer->AddChild(inner);
    inner->AddChild(node);
    auto ci = CollectContainerInfo(node);
    EXPECT_EQ(ci.navigationId, inner->GetId());
    EXPECT_EQ(ci.containerId, inner->GetId());
}

/**
 * @tc.name: ResolveTargetNames001
 * @tc.desc: ResolveTargetNames leaves names untouched for an unknown target id.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ResolveTargetNames001, TestSize.Level1)
{
    std::string navName = "navSentinel";
    std::string pageName = "pageSentinel";
    ResolveTargetNames(-1, PageLogContainerType::Page, navName, pageName);
    EXPECT_EQ(navName, "navSentinel");
    EXPECT_EQ(pageName, "pageSentinel");
}

/**
 * @tc.name: ResolveTargetNames002
 * @tc.desc: ResolveTargetNames resolves the nav destination name.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ResolveTargetNames002, TestSize.Level1)
{
    auto navDest = CreateNavDestinationNode("destName");
    std::string navName;
    std::string pageName;
    ResolveTargetNames(navDest->GetId(), PageLogContainerType::NavContainer, navName, pageName);
    EXPECT_EQ(navName, "destName");
    EXPECT_EQ(pageName, "");
}

/**
 * @tc.name: ResolveTargetNames003
 * @tc.desc: ResolveTargetNames maps a NavBar target to the default navbar name for
 *           the NavContainer type.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ResolveTargetNames003, TestSize.Level1)
{
    auto navBar = CreateNode(V2::NAVBAR_ETS_TAG);
    std::string navName;
    std::string pageName;
    ResolveTargetNames(navBar->GetId(), PageLogContainerType::NavContainer, navName, pageName);
    EXPECT_EQ(navName, "navbar");
    EXPECT_EQ(pageName, "");
}

/**
 * @tc.name: ResolveTargetNames004
 * @tc.desc: ResolveTargetNames does not resolve the navbar name for other container
 *           types.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ResolveTargetNames004, TestSize.Level1)
{
    auto navBar = CreateNode(V2::NAVBAR_ETS_TAG);
    std::string navName;
    std::string pageName;
    ResolveTargetNames(navBar->GetId(), PageLogContainerType::TabContainer, navName, pageName);
    EXPECT_EQ(navName, "");
    EXPECT_EQ(pageName, "");
}

/**
 * @tc.name: ResolveTargetNames005
 * @tc.desc: ResolveTargetNames resolves the page url for a page target with a
 *           PagePattern.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ResolveTargetNames005, TestSize.Level1)
{
    auto page = CreatePageNode("pages/target");
    std::string navName;
    std::string pageName;
    ResolveTargetNames(page->GetId(), PageLogContainerType::Page, navName, pageName);
    EXPECT_EQ(navName, "");
    EXPECT_EQ(pageName, "pages/target");
}

/**
 * @tc.name: ResolveTargetNames006
 * @tc.desc: ResolveTargetNames resolves the page url through the target's page
 *           ancestor when the target itself is not a page.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ResolveTargetNames006, TestSize.Level1)
{
    auto page = CreatePageNode("pages/ancestor");
    auto child = CreateNode("test");
    page->AddChild(child);
    std::string navName;
    std::string pageName;
    ResolveTargetNames(child->GetId(), PageLogContainerType::Page, navName, pageName);
    EXPECT_EQ(pageName, "pages/ancestor");
}

/**
 * @tc.name: ResolveTargetNames007
 * @tc.desc: ResolveTargetNames keeps an empty page name when the target has no page
 *           ancestor.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ResolveTargetNames007, TestSize.Level1)
{
    auto child = CreateNode("test");
    std::string navName;
    std::string pageName;
    ResolveTargetNames(child->GetId(), PageLogContainerType::Page, navName, pageName);
    EXPECT_EQ(pageName, "");
}

/**
 * @tc.name: ResolveTargetNames008
 * @tc.desc: ResolveTargetNames keeps an empty page name for a page-tagged target
 *           without a PagePattern.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, ResolveTargetNames008, TestSize.Level1)
{
    auto page = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, MakeId(), AceType::MakeRefPtr<Pattern>());
    std::string navName;
    std::string pageName;
    ResolveTargetNames(page->GetId(), PageLogContainerType::Page, navName, pageName);
    EXPECT_EQ(pageName, "");
}

/**
 * @tc.name: GetOverlayDimensions001
 * @tc.desc: GetOverlayDimensions returns the geometry frame size and area.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, GetOverlayDimensions001, TestSize.Level1)
{
    auto host = CreateNode("test");
    SetFrameSize(host, 300.0, 250.0);
    double width = 0.0;
    double height = 0.0;
    double area = 0.0;
    EXPECT_TRUE(GetOverlayDimensions(host, width, height, area));
    EXPECT_DOUBLE_EQ(width, 300.0);
    EXPECT_DOUBLE_EQ(height, 250.0);
    EXPECT_DOUBLE_EQ(area, 75000.0);
}

/**
 * @tc.name: GetOverlayDimensions002
 * @tc.desc: GetOverlayDimensions returns false for a zero area.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, GetOverlayDimensions002, TestSize.Level1)
{
    auto host = CreateNode("test");
    SetFrameSize(host, 0.0, 0.0);
    double width = 0.0;
    double height = 0.0;
    double area = 0.0;
    EXPECT_FALSE(GetOverlayDimensions(host, width, height, area));
}

/**
 * @tc.name: GetOverlayDimensions003
 * @tc.desc: GetOverlayDimensions returns false for a SheetPage without a sheet
 *           presentation pattern.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, GetOverlayDimensions003, TestSize.Level1)
{
    auto host = CreateNode(V2::SHEET_PAGE_TAG); // plain Pattern
    SetFrameSize(host, 300.0, 250.0);
    double width = 0.0;
    double height = 0.0;
    double area = 0.0;
    EXPECT_FALSE(GetOverlayDimensions(host, width, height, area));
}

/**
 * @tc.name: GetOverlayDimensions004
 * @tc.desc: GetOverlayDimensions uses the sheet pattern height for a bottom style
 *           sheet.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, GetOverlayDimensions004, TestSize.Level1)
{
    auto sheetPattern = AceType::MakeRefPtr<SheetPresentationPattern>(-1, "", nullptr);
    sheetPattern->sheetType_ = SheetType::SHEET_BOTTOM;
    sheetPattern->height_ = 500.0f;
    auto host = FrameNode::CreateFrameNode(V2::SHEET_PAGE_TAG, MakeId(), sheetPattern);
    SetFrameSize(host, 720.0, 600.0);
    double width = 0.0;
    double height = 0.0;
    double area = 0.0;
    EXPECT_TRUE(GetOverlayDimensions(host, width, height, area));
    EXPECT_DOUBLE_EQ(width, 720.0);
    EXPECT_DOUBLE_EQ(height, 500.0);
    EXPECT_DOUBLE_EQ(area, 720.0 * 500.0);
}

/**
 * @tc.name: GetOverlayDimensions005
 * @tc.desc: GetOverlayDimensions uses the center height for a center style sheet.
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, GetOverlayDimensions005, TestSize.Level1)
{
    auto sheetPattern = AceType::MakeRefPtr<SheetPresentationPattern>(-1, "", nullptr);
    sheetPattern->sheetType_ = SheetType::SHEET_CENTER;
    sheetPattern->SetCenterHeight(400.0f);
    auto host = FrameNode::CreateFrameNode(V2::SHEET_PAGE_TAG, MakeId(), sheetPattern);
    SetFrameSize(host, 720.0, 600.0);
    double width = 0.0;
    double height = 0.0;
    double area = 0.0;
    EXPECT_TRUE(GetOverlayDimensions(host, width, height, area));
    EXPECT_DOUBLE_EQ(width, 720.0);
    EXPECT_DOUBLE_EQ(height, 400.0);
    EXPECT_DOUBLE_EQ(area, 720.0 * 400.0);
}

/**
 * @tc.name: GetOverlayDimensions006
 * @tc.desc: GetOverlayDimensions returns false for a sheet whose computed area is
 *           zero (bottom style with zero height).
 * @tc.type: FUNC
 */
HWTEST_F(MaterialProcessorTestNg, GetOverlayDimensions006, TestSize.Level1)
{
    auto sheetPattern = AceType::MakeRefPtr<SheetPresentationPattern>(-1, "", nullptr);
    sheetPattern->sheetType_ = SheetType::SHEET_BOTTOM; // height_ stays 0
    auto host = FrameNode::CreateFrameNode(V2::SHEET_PAGE_TAG, MakeId(), sheetPattern);
    SetFrameSize(host, 720.0, 0.0);
    double width = 0.0;
    double height = 0.0;
    double area = 0.0;
    EXPECT_FALSE(GetOverlayDimensions(host, width, height, area));
}
} // namespace OHOS::Ace::NG
