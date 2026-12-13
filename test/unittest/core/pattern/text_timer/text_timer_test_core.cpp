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

#include <optional>
#include <utility>
#include <vector>

#include "gtest/gtest.h"

#define protected public
#define private public

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_resource_adapter_v2.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/common/container.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/text/text_theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/blank/blank_model_ng.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/texttimer/text_timer_event_hub.h"
#include "core/components_ng/pattern/texttimer/text_timer_layout_property.h"
#include "core/components_ng/pattern/texttimer/text_timer_model_ng.h"
#include "core/components_ng/pattern/texttimer/text_timer_model_static.h"
#include "core/components_ng/pattern/texttimer/text_timer_pattern.h"
#include "core/components_ng/pattern/root/root_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {

class TextTimerTestCore : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        auto textTheme = AceType::MakeRefPtr<TextTheme>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(textTheme));
    }

    static void TearDownTestCase()
    {
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: TextTimerNodeCallbackPublishesAndClearsPayload
 * @tc.desc: The normal node dispatches both timer values and stops dispatching after the listener is cleared.
 * @tc.type: FUNC
 */
HWTEST_F(TextTimerTestCore, TextTimerNodeCallbackPublishesAndClearsPayload, TestSize.Level1)
{
    constexpr int64_t utc = 1700000000000LL;
    constexpr int64_t elapsed = 3500;
    auto node = TextTimerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(node, nullptr);
    ASSERT_FALSE(node->IsFree());
    auto hub = node->GetEventHub<TextTimerEventHub>();
    ASSERT_NE(hub, nullptr);
    std::vector<std::pair<int64_t, int64_t>> events;

    TextTimerModelNG::SetOnTimer(AceType::RawPtr(node), [&events](int64_t deliveredUtc, int64_t deliveredElapsed) {
        events.emplace_back(deliveredUtc, deliveredElapsed);
    });
    hub->FireChangeEvent(utc, elapsed);
    ASSERT_EQ(events.size(), 1u);
    EXPECT_EQ(events.front().first, utc);
    EXPECT_EQ(events.front().second, elapsed);

    TextTimerModelNG::SetOnTimer(AceType::RawPtr(node), ChangeEvent {});
    hub->FireChangeEvent(utc + 1, elapsed + 1);
    EXPECT_EQ(events.size(), 1u);
}

/**
 * @tc.name: TextTimerDeferredNodeCallbackPreservesPayload
 * @tc.desc: The listener installed on a free node takes effect after the node's pending tasks are applied.
 * @tc.type: FUNC
 */
HWTEST_F(TextTimerTestCore, TextTimerDeferredNodeCallbackPreservesPayload, TestSize.Level1)
{
    constexpr int64_t utc = 1700000000040LL;
    constexpr int64_t elapsed = 5400;
    auto node = TextTimerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(node, nullptr);
    auto hub = node->GetEventHub<TextTimerEventHub>();
    ASSERT_NE(hub, nullptr);
    std::vector<std::pair<int64_t, int64_t>> events;

    node->SetIsFree(true);
    TextTimerModelNG::SetOnTimer(AceType::RawPtr(node), [&events](int64_t deliveredUtc, int64_t deliveredElapsed) {
        events.emplace_back(deliveredUtc, deliveredElapsed);
    });
    hub->FireChangeEvent(utc - 1, elapsed - 1);
    EXPECT_TRUE(events.empty());
    node->SetIsFree(false);
    node->ExecuteAfterAttachMainTreeTasks();
    hub->FireChangeEvent(utc, elapsed);

    ASSERT_EQ(events.size(), 1u);
    EXPECT_EQ(events.front().first, utc);
    EXPECT_EQ(events.front().second, elapsed);
}

/**
 * @tc.name: TextTimerFontSizeResourceRejectsNegativeAndPercentage
 * @tc.desc: A valid font-size resource reaches the displayed text while invalid dimensions use the theme size.
 * @tc.type: FUNC
 */
HWTEST_F(TextTimerTestCore, TextTimerFontSizeResourceRejectsNegativeAndPercentage, TestSize.Level1)
{
    constexpr int32_t resourceId = 11001;
    auto node = TextTimerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<TextTimerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = node->GetContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<TextTheme>();
    ASSERT_NE(theme, nullptr);
    auto child = AceType::DynamicCast<FrameNode>(node->GetFirstChild());
    ASSERT_NE(child, nullptr);
    auto textLayout = child->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayout, nullptr);
    auto resource = AceType::MakeRefPtr<ResourceObject>(resourceId, static_cast<int32_t>(ResourceType::FLOAT),
        std::vector<ResourceObjectParams> {}, "timer.test", "entry", Container::CurrentIdSafely());
    TextTimerModelNG::CreateWithResourceObj(AceType::RawPtr(node), JsTextTimerResourceType::FONTSIZE, resource);
    node->SetRerenderable(true);
    const bool oldColorChange = pipeline->IsSystemColorChange();
    pipeline->SetIsSystemColorChange(true);

    const Dimension validSize(27.0, DimensionUnit::FP);
    const Dimension themeSize = theme->GetTextStyle().GetFontSize();
    AddMockResourceData(resourceId, validSize);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    EXPECT_EQ(textLayout->GetFontSize(), validSize);
    AddMockResourceData(resourceId, Dimension(-3.0, DimensionUnit::FP));
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    EXPECT_EQ(textLayout->GetFontSize(), themeSize);
    AddMockResourceData(resourceId, validSize);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    EXPECT_EQ(textLayout->GetFontSize(), validSize);
    AddMockResourceData(resourceId, Dimension(0.6, DimensionUnit::PERCENT));
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    EXPECT_EQ(textLayout->GetFontSize(), themeSize);

    pipeline->SetIsSystemColorChange(oldColorChange);
    ResetMockResourceData();
}

/**
 * @tc.name: TextTimerShadowResourceRefreshesDisplayedBlurRadius
 * @tc.desc: Reloading a shadow resource updates the radius applied to the timer's text child.
 * @tc.type: FUNC
 */
HWTEST_F(TextTimerTestCore, TextTimerShadowResourceRefreshesDisplayedBlurRadius, TestSize.Level1)
{
    constexpr int32_t resourceId = 11002;
    auto node = TextTimerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<TextTimerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto child = AceType::DynamicCast<FrameNode>(node->GetFirstChild());
    ASSERT_NE(child, nullptr);
    auto textLayout = child->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayout, nullptr);
    auto resource = AceType::MakeRefPtr<ResourceObject>(resourceId, static_cast<int32_t>(ResourceType::FLOAT),
        std::vector<ResourceObjectParams> {}, "timer.test", "entry", Container::CurrentIdSafely());
    Shadow shadow;
    shadow.SetBlurRadius(2.0);
    shadow.AddResource("shadow.radius", resource, [](const RefPtr<ResourceObject>& radiusResource, Shadow& value) {
        double radius = 0.0;
        if (ResourceParseUtils::ParseResDouble(radiusResource, radius)) {
            value.SetBlurRadius(radius);
        }
    });

    const bool oldConfigChange = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    TextTimerModelNG::SetTextShadow(AceType::RawPtr(node), { shadow });
    g_isConfigChangePerform = oldConfigChange;
    node->MarkModifyDone();
    EXPECT_EQ(textLayout->GetTextShadow(), (std::vector<Shadow> { shadow }));

    node->SetRerenderable(true);
    AddMockResourceData(resourceId, 9.0);
    pattern->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    auto expected = shadow;
    expected.SetBlurRadius(9.0);
    EXPECT_EQ(textLayout->GetTextShadow(), (std::vector<Shadow> { expected }));
    ResetMockResourceData();
}

/**
 * @tc.name: TextTimerColorConfigurationRespectsUserTypography
 * @tc.desc: Color configuration keeps explicit typography and applies theme values when its overrides are cleared.
 * @tc.type: FUNC
 */
HWTEST_F(TextTimerTestCore, TextTimerColorConfigurationRespectsUserTypography, TestSize.Level1)
{
    auto node = TextTimerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<TextTimerPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layout = node->GetLayoutProperty<TextTimerLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    auto pipeline = node->GetContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<TextTheme>();
    ASSERT_NE(theme, nullptr);
    const auto& themedStyle = theme->GetTextStyle();
    const Color customColor(0xFF1122A4);
    const Dimension customSize(31.0, DimensionUnit::FP);
    const std::vector<std::string> customFamily { "monospace" };
    TextTimerModelNG::SetFontColor(AceType::RawPtr(node), customColor);
    layout->UpdateFontSize(customSize);
    layout->UpdateFontWeight(FontWeight::W800);
    layout->UpdateFontFamily(customFamily);
    layout->UpdateTextFontSizeSetByUser(true);
    layout->UpdateTextFontWeightSetByUser(true);
    layout->UpdateTextFontFamilySetByUser(true);

    const bool oldConfigChange = g_isConfigChangePerform;
    const bool oldColorChange = pipeline->IsSystemColorChange();
    g_isConfigChangePerform = true;
    pipeline->SetIsSystemColorChange(true);
    pattern->OnColorConfigurationUpdate();
    EXPECT_EQ(layout->GetTextColor(), customColor);
    EXPECT_EQ(layout->GetFontSize(), customSize);
    EXPECT_EQ(layout->GetFontWeight(), FontWeight::W800);
    EXPECT_EQ(layout->GetFontFamily(), customFamily);

    layout->UpdateTextColorSetByUser(false);
    layout->UpdateTextFontSizeSetByUser(false);
    layout->UpdateTextFontWeightSetByUser(false);
    layout->UpdateTextFontFamilySetByUser(false);
    pattern->OnColorConfigurationUpdate();
    pipeline->SetIsSystemColorChange(oldColorChange);
    g_isConfigChangePerform = oldConfigChange;
    EXPECT_EQ(layout->GetTextColor(), themedStyle.GetTextColor());
    EXPECT_EQ(layout->GetFontSize(), themedStyle.GetFontSize());
    EXPECT_EQ(layout->GetFontWeight(), themedStyle.GetFontWeight());
    EXPECT_EQ(layout->GetFontFamily(), themedStyle.GetFontFamilies());
}

/**
 * @tc.name: TextTimerNodeFontWeightUpdatesItsTextChild
 * @tc.desc: A changed node font weight is stored on the timer and applied to the displayed text.
 * @tc.type: FUNC
 */
HWTEST_F(TextTimerTestCore, TextTimerNodeFontWeightUpdatesItsTextChild, TestSize.Level1)
{
    auto node = TextTimerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(node, nullptr);
    auto timerLayout = node->GetLayoutProperty<TextTimerLayoutProperty>();
    ASSERT_NE(timerLayout, nullptr);
    auto child = AceType::DynamicCast<FrameNode>(node->GetFirstChild());
    ASSERT_NE(child, nullptr);
    auto textLayout = child->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayout, nullptr);

    TextTimerModelNG::SetFontWeight(AceType::RawPtr(node), FontWeight::W300);
    node->MarkModifyDone();
    EXPECT_EQ(timerLayout->GetFontWeight(), FontWeight::W300);
    EXPECT_EQ(textLayout->GetFontWeight(), FontWeight::W300);
    TextTimerModelNG::SetFontWeight(AceType::RawPtr(node), FontWeight::BOLD);
    node->MarkModifyDone();
    EXPECT_EQ(timerLayout->GetFontWeight(), FontWeight::BOLD);
    EXPECT_EQ(textLayout->GetFontWeight(), FontWeight::BOLD);
}

/**
 * @tc.name: TextTimerDeclarativeModelReusesTextAndClearsUserStyleFlags
 * @tc.desc: Building again with the same declarative node ID keeps one text child and resets prior style flags.
 * @tc.type: FUNC
 */
HWTEST_F(TextTimerTestCore, TextTimerDeclarativeModelReusesTextAndClearsUserStyleFlags, TestSize.Level1)
{
    auto* stack = ViewStackProcessor::GetInstance();
    const auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto build = [stack, nodeId]() {
        stack->StartGetAccessRecordingFor(nodeId);
        TextTimerModelNG::CreateTextTimerModel();
        auto node = AceType::DynamicCast<FrameNode>(stack->Finish());
        stack->StopGetAccessRecording();
        return node;
    };
    auto node = build();
    ASSERT_NE(node, nullptr);
    ASSERT_EQ(node->TotalChildCount(), 1);
    auto child = node->GetFirstChild();
    ASSERT_NE(child, nullptr);
    auto layout = node->GetLayoutProperty<TextTimerLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    layout->UpdateTextColorSetByUser(true);
    layout->UpdateTextFontSizeSetByUser(true);
    layout->UpdateTextFontWeightSetByUser(true);
    layout->UpdateTextFontFamilySetByUser(true);

    auto rebuilt = build();
    ASSERT_EQ(rebuilt, node);
    EXPECT_EQ(rebuilt->TotalChildCount(), 1);
    EXPECT_EQ(rebuilt->GetFirstChild(), child);
    EXPECT_FALSE(layout->HasTextColorSetByUser());
    EXPECT_FALSE(layout->HasTextFontSizeSetByUser());
    EXPECT_FALSE(layout->HasTextFontWeightSetByUser());
    EXPECT_FALSE(layout->HasTextFontFamilySetByUser());
}

/**
 * @tc.name: TextTimerOneFractionDigitPublishesTenths
 * @tc.desc: One fractional digit reports completed tenths and emits no event while the tenth is unchanged.
 * @tc.type: FUNC
 */
HWTEST_F(TextTimerTestCore, TextTimerOneFractionDigitPublishesTenths, TestSize.Level1)
{
    auto node = TextTimerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<TextTimerPattern>();
    ASSERT_NE(pattern, nullptr);
    TextTimerModelNG::SetFormat(AceType::RawPtr(node), "HH:mm:ss.S");
    std::vector<int64_t> elapsedEvents;
    TextTimerModelNG::SetOnTimer(AceType::RawPtr(node), [&elapsedEvents](int64_t, int64_t elapsed) {
        elapsedEvents.push_back(elapsed);
    });
    node->MarkModifyDone();

    pattern->Tick(1349);
    EXPECT_EQ(elapsedEvents, (std::vector<int64_t> { 13 }));
    pattern->Tick(1);
    EXPECT_EQ(elapsedEvents, (std::vector<int64_t> { 13 }));
    pattern->Tick(50);
    EXPECT_EQ(elapsedEvents, (std::vector<int64_t> { 13, 14 }));
    TextTimerModelNG::SetOnTimer(AceType::RawPtr(node), ChangeEvent {});
}

/**
 * @tc.name: TextTimerNodeBuilderReceivesModelStartTime
 * @tc.desc: A builder registered through the node model receives the configured start time and supplies the child.
 * @tc.type: FUNC
 */
HWTEST_F(TextTimerTestCore, TextTimerNodeBuilderReceivesModelStartTime, TestSize.Level1)
{
    constexpr int32_t startTime = 4500;
    auto node = TextTimerModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(node, nullptr);
    auto layout = node->GetLayoutProperty<TextTimerLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    auto content = BlankModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(content, nullptr);
    ASSERT_NE(node->GetFirstChild(), content);

    TextTimerModelNG::SetStartTime(AceType::RawPtr(node), startTime);
    EXPECT_EQ(layout->GetStartTime(), startTime);
    std::optional<int32_t> builderStartTime;
    TextTimerModelNG::SetBuilderFunc(AceType::RawPtr(node), [&builderStartTime, content](
        const TextTimerConfiguration& config) {
        builderStartTime = config.startTime_;
        return content;
    });
    node->MarkModifyDone();

    EXPECT_EQ(builderStartTime, startTime);
    EXPECT_EQ(node->GetFirstChild(), content);
}

} // namespace
} // namespace OHOS::Ace::NG
