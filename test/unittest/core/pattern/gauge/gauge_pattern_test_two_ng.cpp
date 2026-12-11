/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "gtest/internal/gtest-port.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_resource_adapter_v2.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_canvas.h"
#include "test/unittest/core/pattern/test_ng.h"

#include "base/geometry/offset.h"
#include "base/i18n/localization.h"
#include "base/log/log_wrapper.h"
#include "base/utils/utf_helper.h"
#include "core/components/progress/progress_theme.h"
#include "core/components/theme/theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/blank/blank_model_ng.h"
#include "core/components_ng/pattern/gauge/gauge_layout_algorithm.h"
#include "core/components_ng/pattern/gauge/gauge_model_ng.h"
#include "core/components_ng/pattern/gauge/gauge_modifier.h"
#include "core/components_ng/pattern/gauge/gauge_paint_method.h"
#include "core/components_ng/pattern/gauge/gauge_paint_property.h"
#include "core/components_ng/pattern/gauge/gauge_pattern.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_v2/inspector/inspector_constants.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {

class GaugePatternTestTwoNg : public TestNG {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
    void GetInstance();

    RefPtr<FrameNode> frameNode_;
    RefPtr<GaugePattern> pattern_;
    RefPtr<GaugeLayoutProperty> layoutProperty_;
    RefPtr<GaugePaintProperty> paintProperty_;
    RefPtr<GaugeAccessibilityProperty> accessibilityProperty_;
};

void GaugePatternTestTwoNg::SetUpTestSuite()
{
    TestNG::SetUpTestSuite();
    MockPipelineContext::GetCurrent()->SetUseFlushUITasks(true);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto themeConstants = CreateThemeConstants(THEME_PATTERN_PROGRESS);
    auto progressTheme = ProgressTheme::Builder().Build(themeConstants);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(progressTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(progressTheme));
    auto gaugeTheme = GaugeTheme::Builder().Build(themeConstants);
    EXPECT_CALL(*themeManager, GetTheme(GaugeTheme::TypeId())).WillRepeatedly(Return(gaugeTheme));
    EXPECT_CALL(*themeManager, GetTheme(GaugeTheme::TypeId(), _)).WillRepeatedly(Return(gaugeTheme));
}

void GaugePatternTestTwoNg::TearDownTestSuite()
{
    TestNG::TearDownTestSuite();
}

void GaugePatternTestTwoNg::SetUp() {}

void GaugePatternTestTwoNg::TearDown()
{
    frameNode_ = nullptr;
    pattern_ = nullptr;
    layoutProperty_ = nullptr;
    paintProperty_ = nullptr;
    accessibilityProperty_ = nullptr;
}

void GaugePatternTestTwoNg::GetInstance()
{
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    frameNode_ = AceType::DynamicCast<FrameNode>(element);
    pattern_ = frameNode_->GetPattern<GaugePattern>();
    layoutProperty_ = frameNode_->GetLayoutProperty<GaugeLayoutProperty>();
    paintProperty_ = frameNode_->GetPaintProperty<GaugePaintProperty>();
    accessibilityProperty_ = frameNode_->GetAccessibilityProperty<GaugeAccessibilityProperty>();
}

/**
 * @tc.name: GaugeMeasuresOnlyContentBuilderNode
 * @tc.desc: Measure the content builder and clear stale drawing content from the ordinary child.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeMeasuresOnlyContentBuilderNode, TestSize.Level1)
{
    GaugeModelNG model;
    model.Create(50.0f, 0.0f, 100.0f);
    auto host = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(host, nullptr);
    auto pattern = host->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);

    auto content = BlankModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    auto ordinaryChild = BlankModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(content, nullptr);
    ASSERT_NE(ordinaryChild, nullptr);
    host->AddChild(ordinaryChild);
    GaugeModelNG::SetBuilderFunc(AceType::RawPtr(host), [content](GaugeConfiguration) { return content; });
    host->MarkModifyDone();
    ASSERT_EQ(pattern->GetContentModifierNode(), content);

    auto layoutProperty = host->GetLayoutProperty<GaugeLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(200.0f, 200.0f);
    layoutProperty->UpdateLayoutConstraint(constraint);
    layoutProperty->UpdateContentConstraint();
    auto hostGeometry = AceType::MakeRefPtr<GeometryNode>();
    LayoutWrapperNode wrapper(host, hostGeometry, layoutProperty);

    const SizeF contentSize(92.0f, 44.0f);
    auto contentGeometry = AceType::MakeRefPtr<GeometryNode>();
    contentGeometry->SetFrameSize(contentSize);
    contentGeometry->SetContentSize(contentSize);
    auto contentWrapper =
        AceType::MakeRefPtr<LayoutWrapperNode>(content, contentGeometry, content->GetLayoutProperty());
    // Reuse the custom node's measured size to isolate which children the gauge uses for its frame.
    contentWrapper->SetLayoutAlgorithm(
        AceType::MakeRefPtr<LayoutAlgorithmWrapper>(content->GetPattern()->CreateLayoutAlgorithm(), true));
    wrapper.AppendChild(contentWrapper);

    auto ordinaryGeometry = AceType::MakeRefPtr<GeometryNode>();
    ordinaryGeometry->SetFrameSize(SizeF(130.0f, 65.0f));
    ordinaryGeometry->SetContentSize(SizeF(130.0f, 65.0f));
    wrapper.AppendChild(
        AceType::MakeRefPtr<LayoutWrapperNode>(ordinaryChild, ordinaryGeometry, ordinaryChild->GetLayoutProperty()));

    auto algorithm = pattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    algorithm->Measure(&wrapper);
    EXPECT_EQ(ordinaryGeometry->GetContentSize(), SizeF());
    EXPECT_EQ(contentGeometry->GetContentSize(), contentSize);
    EXPECT_EQ(hostGeometry->GetFrameSize(), contentSize);
}

/**
 * @tc.name: GaugeWrapOrFixedPolicySuppressesDefaultCircleSize
 * @tc.desc: Explicit wrap and fixed policies suppress the default circular content size.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeWrapOrFixedPolicySuppressesDefaultCircleSize, TestSize.Level1)
{
    GaugeModelNG model;
    model.Create(50.0f, 0.0f, 100.0f);
    auto host = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(host, nullptr);
    auto pattern = host->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = host->GetLayoutProperty<GaugeLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutWrapperNode wrapper(host, AceType::MakeRefPtr<GeometryNode>(), layoutProperty);
    auto algorithm = pattern->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);

    LayoutConstraintF constraint;
    constraint.selfIdealSize = OptionalSizeF(140.0f, 80.0f);
    EXPECT_EQ(algorithm->MeasureContent(constraint, &wrapper), SizeF(80.0f, 80.0f));
    layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, true);
    EXPECT_EQ(algorithm->MeasureContent(constraint, &wrapper), SizeF());
    layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
    EXPECT_EQ(algorithm->MeasureContent(constraint, &wrapper), SizeF());
}

/**
 * @tc.name: GaugeTestSetGradientColorModeInit001
 * @tc.desc: Test SetGradientColorModeInit
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestSetGradientColorModeInit001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    /**
     * @tc.steps: step2. Test with SystemProperties::ConfigChangePerform() = false
     */
    g_isConfigChangePerform = false;
    gauge.SetGradientColorModeInit();
    std::vector<Color> colorVector = { Color::BLUE, Color::RED, Color::GREEN };
    std::vector<ColorStopArray> colors;
    ColorStopArray colorStopArray;
    for (const auto& color : colorVector) {
        colorStopArray.emplace_back(std::make_pair(color, Dimension(0.0)));
    }
    colors.emplace_back(colorStopArray);
    gauge.SetGradientInit(colors);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    gauge.SetGradientColorModeInit(frameNode);
    gauge.SetGradientInit(frameNode, colors);
    /**
     * @tc.steps: step2. Test with SystemProperties::ConfigChangePerform() = true
     */
    g_isConfigChangePerform = true;
    gauge.SetGradientInit(frameNode, colors);
    auto gaugePaintProperty = frameNode->GetPaintProperty<GaugePaintProperty>();
    ASSERT_NE(gaugePaintProperty, nullptr);
    EXPECT_TRUE(gaugePaintProperty->GetGradientColorsInit().has_value());
    EXPECT_EQ(gaugePaintProperty->GetGradientColorsInitValue(), colors);
}

/**
 * @tc.name: GaugeTestCheckDarkResource001
 * @tc.desc: Test CheckDarkResource
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestCheckDarkResource001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);
    /**
     * @tc.steps: step2. Test with ColorMode::DARK
     */
    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto result = pattern->CheckDarkResource(1);
    EXPECT_FALSE(result);
    /**
     * @tc.steps: step2. Test with ColorMode::LIGHT
     */
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    result = pattern->CheckDarkResource(1);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: GaugeTestProcessSingleColorStop001
 * @tc.desc: Test ProcessSingleColorStop
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestProcessSingleColorStop001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);

    Color color(0xFFFFFFFF);
    color.SetResourceId(0);
    std::function<uint32_t(uint32_t)> invertFunc = [](uint32_t val) -> uint32_t { return val ^ 0xFFFFFFFF; };
    auto result = pattern->ProcessSingleColorStop(color, invertFunc);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: GaugeNodeHidesBothPreviouslyVisibleLimitLabels
 * @tc.desc: Turning off limit labels clears both existing texts and collapses their layout sizes.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeNodeHidesBothPreviouslyVisibleLimitLabels, TestSize.Level1)
{
    GaugeModelNG model;
    model.Create(50.0f, 5.0f, 95.0f);
    GetInstance();
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    const auto previousPlatformVersion = pipeline->GetMinPlatformVersion();
    const auto platformVersion = static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN);
    auto node = AceType::RawPtr(frameNode_);
    const std::vector<ColorStopArray> colors { { { Color::BLUE, Dimension(0.0) }, { Color::RED, Dimension(1.0) } } };
    GaugeModelNG::SetGradientColors(node, colors, { 1.0f }, GaugeType::TYPE_CIRCULAR_SINGLE_SEGMENT_GRADIENT);
    GaugeModelNG::SetIsShowLimitValue(node, true);
    pipeline->SetMinPlatformVersion(platformVersion);
    frameNode_->MarkModifyDone();
    pipeline->SetMinPlatformVersion(previousPlatformVersion);

    auto minText = FrameNode::GetFrameNode(V2::TEXT_ETS_TAG, pattern_->GetMinValueTextId());
    auto maxText = FrameNode::GetFrameNode(V2::TEXT_ETS_TAG, pattern_->GetMaxValueTextId());
    ASSERT_NE(minText, nullptr);
    ASSERT_NE(maxText, nullptr);
    auto minLayout = minText->GetLayoutProperty<TextLayoutProperty>();
    auto maxLayout = maxText->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(minLayout, nullptr);
    ASSERT_NE(maxLayout, nullptr);
    auto localization = Localization::GetInstance();
    const bool useChineseNumbers = localization->GetLanguage() == "zh";
    ASSERT_EQ(minLayout->GetContentValue(),
        UtfUtils::Str8ToStr16(useChineseNumbers ? "5" : localization->NumberFormat(5)));
    ASSERT_EQ(maxLayout->GetContentValue(),
        UtfUtils::Str8ToStr16(useChineseNumbers ? "95" : localization->NumberFormat(95)));
    minText->GetGeometryNode()->SetFrameSize(SizeF(18.0f, 12.0f));
    maxText->GetGeometryNode()->SetFrameSize(SizeF(25.0f, 12.0f));

    GaugeModelNG::SetIsShowLimitValue(node, false);
    pipeline->SetMinPlatformVersion(platformVersion);
    frameNode_->MarkModifyDone();
    pipeline->SetMinPlatformVersion(previousPlatformVersion);

    EXPECT_FALSE(minLayout->HasContent());
    EXPECT_FALSE(maxLayout->HasContent());
    EXPECT_EQ(minText->GetGeometryNode()->GetFrameSize(), SizeF());
    EXPECT_EQ(maxText->GetGeometryNode()->GetFrameSize(), SizeF());
}

/**
 * @tc.name: GaugeTestProcessSingleColorStop002
 * @tc.desc: Test ProcessSingleColorStop
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestProcessSingleColorStop002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);

    Color color(0xFFFFFFFF);
    color.SetResourceId(0);
    std::function<uint32_t(uint32_t)> invertFunc = nullptr;
    auto result = pattern->ProcessSingleColorStop(color, invertFunc);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: GaugeBuilderMeasurePreservesFrameStartingAtApiEighteen
 * @tc.desc: Measuring builder content clears stale content and preserves frame geometry at the newer API boundary.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeBuilderMeasurePreservesFrameStartingAtApiEighteen, TestSize.Level1)
{
    GaugeModelNG model;
    model.Create(50.0f, 0.0f, 100.0f);
    GetInstance();
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    auto content = BlankModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(content, nullptr);
    GaugeModelNG::SetBuilderFunc(AceType::RawPtr(frameNode_), [content](GaugeConfiguration) { return content; });
    frameNode_->MarkModifyDone();
    ASSERT_EQ(pattern_->GetContentModifierNode(), content);

    auto container = MockContainer::Current();
    ASSERT_NE(container, nullptr);
    auto geometry = frameNode_->GetGeometryNode();
    auto layout = frameNode_->GetLayoutProperty<GaugeLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    auto algorithm = pattern_->CreateLayoutAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    ASSERT_NE(geometry, nullptr);
    LayoutWrapperNode wrapper(frameNode_, geometry, layout);
    const SizeF frameSize(92.0f, 48.0f);
    const SizeF staleContentSize(26.0f, 12.0f);
    LayoutConstraintF constraint;
    geometry->SetFrameSize(frameSize);
    geometry->SetContentSize(staleContentSize);

    const auto previousVersion = container->GetApiTargetVersion();
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_EIGHTEEN));
    const auto modernMeasure = algorithm->MeasureContent(constraint, &wrapper);
    const auto modernFrameSize = geometry->GetFrameSize();
    const bool modernContentCleared = !geometry->GetContent();

    geometry->SetFrameSize(frameSize);
    geometry->SetContentSize(staleContentSize);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_SEVENTEEN));
    const auto legacyMeasure = algorithm->MeasureContent(constraint, &wrapper);
    container->SetApiTargetVersion(previousVersion);

    EXPECT_FALSE(modernMeasure.has_value());
    EXPECT_TRUE(modernContentCleared);
    EXPECT_EQ(modernFrameSize, frameSize);
    EXPECT_FALSE(legacyMeasure.has_value());
    EXPECT_FALSE(geometry->GetContent());
    EXPECT_EQ(geometry->GetFrameSize(), SizeF());
}

/**
 * @tc.name: GaugeResetClearsSavedGradientAndJsFlag
 * @tc.desc: Resetting a node gradient clears its saved colors and JS flag when configuration changes are supported.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeResetClearsSavedGradientAndJsFlag, TestSize.Level1)
{
    GaugeModelNG model;
    model.Create(50.0f, 0.0f, 100.0f);
    GetInstance();
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(paintProperty_, nullptr);
    const std::vector<ColorStopArray> colors { { { Color::BLUE, Dimension(0.0) }, { Color::RED, Dimension(1.0) } } };
    auto node = AceType::RawPtr(frameNode_);
    GaugeModelNG::SetGradientColors(node, colors, { 1.0f }, GaugeType::TYPE_CIRCULAR_SINGLE_SEGMENT_GRADIENT);

    const bool previousConfigChange = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    GaugeModelNG::SetGradientInit(node, colors);
    GaugeModelNG::SetUseGradient(node, true);
    const auto savedBeforeReset = paintProperty_->GetGradientColorsInit();
    const auto jsFlagBeforeReset = paintProperty_->GetUseJsLinearGradient();
    GaugeModelNG::ResetGradientColors(node);
    g_isConfigChangePerform = previousConfigChange;

    ASSERT_TRUE(savedBeforeReset.has_value());
    EXPECT_EQ(savedBeforeReset.value(), colors);
    EXPECT_EQ(jsFlagBeforeReset, true);
    EXPECT_FALSE(paintProperty_->HasGradientColors());
    EXPECT_FALSE(paintProperty_->HasGradientColorsInit());
    EXPECT_FALSE(paintProperty_->HasValues());
    EXPECT_FALSE(paintProperty_->HasGaugeType());
    EXPECT_EQ(paintProperty_->GetUseJsLinearGradient(), false);
}

/**
 * @tc.name: GaugeTestProcessSingleColorStop003
 * @tc.desc: Test ProcessSingleColorStop
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestProcessSingleColorStop003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);

    Color color(0xFFFFFFFF);
    color.SetResourceId(123);
    std::function<uint32_t(uint32_t)> invertFunc = [](uint32_t val) -> uint32_t { return val ^ 0xFFFFFFFF; };
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    auto result = pattern->ProcessSingleColorStop(color, invertFunc);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: GaugeTestProcessSingleColorStop004
 * @tc.desc: Test ProcessSingleColorStop
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestProcessSingleColorStop004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);

    Color color(0xFFFFFFFF);
    color.SetResourceId(123);
    std::function<uint32_t(uint32_t)> invertFunc = [](uint32_t val) -> uint32_t { return val ^ 0xFFFFFFFF; };
    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto result = pattern->ProcessSingleColorStop(color, invertFunc);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: GaugeTestProcessSingleColorStop005
 * @tc.desc: Test ProcessSingleColorStop
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestProcessSingleColorStop005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);

    Color color(0xFFFFFFFF);
    color.SetResourceId(123);
    std::function<uint32_t(uint32_t)> invertFunc = nullptr;

    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto result = pattern->ProcessSingleColorStop(color, invertFunc);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: GaugeNodeCreationStoresRangeAndInitializesRenderingFlags
 * @tc.desc: The node model preserves the input range and initializes rendering flags when configuration supports them.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeNodeCreationStoresRangeAndInitializesRenderingFlags, TestSize.Level1)
{
    const bool oldConfigChange = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    GaugeModelNG::CreateFrameNode(12.0f, 5.0f, 24.0f);
    auto host = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    g_isConfigChangePerform = oldConfigChange;
    ASSERT_NE(host, nullptr);
    auto paint = host->GetPaintProperty<GaugePaintProperty>();
    ASSERT_NE(paint, nullptr);
    EXPECT_EQ(paint->GetValue(), 12.0f);
    EXPECT_EQ(paint->GetMin(), 5.0f);
    EXPECT_EQ(paint->GetMax(), 24.0f);
    EXPECT_EQ(paint->GetUseJsLinearGradient(), false);
    EXPECT_EQ(paint->GetUseSpecialDefaultIndicator(), false);
}

/**
 * @tc.name: GaugeNodeSetterTogglesLimitValueVisibility
 * @tc.desc: The node-based limit value setter writes both explicit visibility states.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeNodeSetterTogglesLimitValueVisibility, TestSize.Level1)
{
    GaugeModelNG::CreateFrameNode(50.0f, 0.0f, 100.0f);
    auto host = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(host, nullptr);
    auto layout = host->GetLayoutProperty<GaugeLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    GaugeModelNG::SetIsShowLimitValue(AceType::RawPtr(host), true);
    EXPECT_EQ(layout->GetIsShowLimitValue(), true);
    GaugeModelNG::SetIsShowLimitValue(AceType::RawPtr(host), false);
    EXPECT_EQ(layout->GetIsShowLimitValue(), false);
}

/**
 * @tc.name: GaugeNodeSetterTogglesDescriptionVisibility
 * @tc.desc: The node-based description setter writes both explicit visibility states.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeNodeSetterTogglesDescriptionVisibility, TestSize.Level1)
{
    GaugeModelNG::CreateFrameNode(50.0f, 0.0f, 100.0f);
    auto host = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(host, nullptr);
    auto layout = host->GetLayoutProperty<GaugeLayoutProperty>();
    ASSERT_NE(layout, nullptr);
    GaugeModelNG::SetIsShowDescription(AceType::RawPtr(host), true);
    EXPECT_EQ(layout->GetIsShowDescription(), true);
    GaugeModelNG::SetIsShowDescription(AceType::RawPtr(host), false);
    EXPECT_EQ(layout->GetIsShowDescription(), false);
}

/**
 * @tc.name: GaugeNodeSpecialIndicatorSetterRespectsConfiguration
 * @tc.desc: Special indicator changes apply when configuration supports them and keep the last value otherwise.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeNodeSpecialIndicatorSetterRespectsConfiguration, TestSize.Level1)
{
    GaugeModelNG::CreateFrameNode(50.0f, 0.0f, 100.0f);
    auto host = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(host, nullptr);
    auto paint = host->GetPaintProperty<GaugePaintProperty>();
    ASSERT_NE(paint, nullptr);
    auto node = AceType::RawPtr(host);
    const bool oldConfigChange = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    GaugeModelNG::SetUseSpecialDefaultIndicator(node, true);
    const auto enabledValue = paint->GetUseSpecialDefaultIndicator();
    g_isConfigChangePerform = false;
    GaugeModelNG::SetUseSpecialDefaultIndicator(node, false);
    const auto preservedValue = paint->GetUseSpecialDefaultIndicator();
    g_isConfigChangePerform = true;
    GaugeModelNG::SetUseSpecialDefaultIndicator(node, false);
    g_isConfigChangePerform = oldConfigChange;
    EXPECT_EQ(enabledValue, true);
    EXPECT_EQ(preservedValue, true);
    EXPECT_EQ(paint->GetUseSpecialDefaultIndicator(), false);
}

/**
 * @tc.name: GaugeTestProcessGradientColors001
 * @tc.desc: Test ProcessGradientColors
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestProcessGradientColors001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);

    Color color(0xFFFFFFFF);
    color.SetResourceId(123);
    std::function<uint32_t(uint32_t)> invertFunc = nullptr;
    std::vector<std::vector<std::pair<Color, Dimension>>> gradientColors = { { { color, Dimension(0.0f) },
        { Color(0xFF0000FF, 321), Dimension(1.0f) } } };
    auto result = pattern->ProcessGradientColors(gradientColors, invertFunc);
    EXPECT_TRUE(result);
}

/**
 * @tc.name: GaugeTestProcessGradientColors002
 * @tc.desc: Test ProcessGradientColors
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestProcessGradientColors002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);

    Color color(0xFFFFFFFF);
    color.SetResourceId(123);
    std::function<uint32_t(uint32_t)> invertFunc = [](uint32_t val) -> uint32_t { return val ^ 0xFFFFFFFF; };

    std::vector<std::vector<std::pair<Color, Dimension>>> gradientColors = { { { color, Dimension(0.0f) },
        { Color(0xFF0000FF, 321), Dimension(1.0f) } } };
    auto result = pattern->ProcessGradientColors(gradientColors, invertFunc);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: GaugeNodeShadowReloadsResolvedRadius
 * @tc.desc: Reloading a resource-backed node shadow refreshes its paint radius and preserves its offsets.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeNodeShadowReloadsResolvedRadius, TestSize.Level1)
{
    GaugeModelNG model;
    model.Create(50.0f, 0.0f, 100.0f);
    GetInstance();
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(paintProperty_, nullptr);
    ASSERT_FALSE(paintProperty_->HasShadowOptions());

    GaugeShadowOptions shadow;
    shadow.radius = 3.0f;
    shadow.offsetX = 4.0f;
    shadow.offsetY = 5.0f;
    shadow.AddResource("gauge.shadow.radius", AceType::MakeRefPtr<ResourceObject>(),
        [](const RefPtr<ResourceObject>&, GaugeShadowOptions& resolved) { resolved.radius = 11.0f; });

    const bool previousConfigChange = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    GaugeModelNG::SetShadowOptions(AceType::RawPtr(frameNode_), shadow);
    const auto previousShadow = paintProperty_->GetShadowOptions();
    pattern_->OnColorModeChange(static_cast<uint32_t>(Container::CurrentColorMode()));
    g_isConfigChangePerform = previousConfigChange;

    ASSERT_TRUE(previousShadow.has_value());
    EXPECT_FLOAT_EQ(previousShadow->radius, 3.0f);
    const auto resolvedShadow = paintProperty_->GetShadowOptions();
    ASSERT_TRUE(resolvedShadow.has_value());
    EXPECT_FLOAT_EQ(resolvedShadow->radius, 11.0f);
    EXPECT_FLOAT_EQ(resolvedShadow->offsetX, 4.0f);
    EXPECT_FLOAT_EQ(resolvedShadow->offsetY, 5.0f);
}

/**
 * @tc.name: GaugeColorConfigurationPreservesJsGradient
 * @tc.desc: Returning to the initial color mode restores the saved gradient only for a non-JS gradient.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeColorConfigurationPreservesJsGradient, TestSize.Level1)
{
    GaugeModelNG model;
    model.Create(50.0f, 0.0f, 100.0f);
    GetInstance();
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    ASSERT_NE(paintProperty_, nullptr);

    const std::vector<ColorStopArray> initialColors {
        { { Color::BLUE, Dimension(0.0) }, { Color::GREEN, Dimension(1.0) } }
    };
    const std::vector<ColorStopArray> currentColors {
        { { Color::RED, Dimension(0.0) }, { Color::WHITE, Dimension(1.0) } }
    };
    auto node = AceType::RawPtr(frameNode_);
    GaugeModelNG::SetGradientColors(node, currentColors, { 1.0f }, GaugeType::TYPE_CIRCULAR_SINGLE_SEGMENT_GRADIENT);
    ASSERT_EQ(paintProperty_->GetGradientColorsValue(), currentColors);

    const bool previousConfigChange = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    GaugeModelNG::SetGradientColorModeInit(node);
    GaugeModelNG::SetGradientInit(node, initialColors);
    GaugeModelNG::SetUseGradient(node, true);
    pattern_->OnColorConfigurationUpdate();
    const auto jsGradientColors = paintProperty_->GetGradientColorsValue();
    GaugeModelNG::SetUseGradient(node, false);
    pattern_->OnColorConfigurationUpdate();
    g_isConfigChangePerform = previousConfigChange;

    EXPECT_EQ(jsGradientColors, currentColors);
    EXPECT_EQ(paintProperty_->GetGradientColorsValue(), initialColors);
}

/**
 * @tc.name: GaugeTestOnColorConfigurationUpdate001
 * @tc.desc: Test OnColorConfigurationUpdate
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestOnColorConfigurationUpdate001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = true;
    auto gaugePaintProperty = frameNode->GetPaintProperty<GaugePaintProperty>();
    ASSERT_NE(gaugePaintProperty, nullptr);
    gaugePaintProperty->UpdateUseJsLinearGradient(false);
    std::vector<Color> colorVector = { Color::BLUE, Color::RED, Color::GREEN };
    std::vector<ColorStopArray> colors;
    ColorStopArray colorStopArray;
    for (const auto& color : colorVector) {
        colorStopArray.emplace_back(std::make_pair(color, Dimension(0.0)));
    }
    colors.emplace_back(colorStopArray);
    gaugePaintProperty->UpdateGradientColors(colors);
    gauge.SetGradientInit(frameNode, colors);
    gaugePaintProperty->UpdateColorModeInit(static_cast<int>(ColorMode::DARK));
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    pattern->OnColorConfigurationUpdate();

    MockContainer::SetMockColorMode(ColorMode::DARK);
    pattern->OnColorConfigurationUpdate();
    EXPECT_EQ(gaugePaintProperty->GetGradientColorsValue(), gaugePaintProperty->GetGradientColorsInitValue());

    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    std::vector<ColorStopArray> colors2;
    ColorStopArray colorStopArray2;
    Color color1(0xFFFFFFFF);
    color1.SetResourceId(123);
    colorStopArray2.emplace_back(std::make_pair(color1, Dimension(0.0)));
    colorStopArray2.emplace_back(std::make_pair(color1, Dimension(1.0)));
    colors2.emplace_back(colorStopArray2);
    gaugePaintProperty->UpdateGradientColors(colors2);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(gaugePaintProperty->GetGradientColorsValue(), gaugePaintProperty->GetGradientColorsInitValue());
}

/**
 * @tc.name: GaugeTestOnColorConfigurationUpdate002
 * @tc.desc: Test OnColorConfigurationUpdate
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeTestOnColorConfigurationUpdate002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create GaugeModelNG.
     */
    GaugeModelNG gauge;
    gauge.Create(50.0f, 100.0f, 0.0f);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    g_isConfigChangePerform = true;
    auto pattern = frameNode->GetPattern<GaugePattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = true;
    auto gaugePaintProperty = frameNode->GetPaintProperty<GaugePaintProperty>();
    ASSERT_NE(gaugePaintProperty, nullptr);
    gaugePaintProperty->UpdateUseJsLinearGradient(false);
    std::vector<Color> colorVector = { Color::BLUE, Color::RED, Color::GREEN };
    std::vector<ColorStopArray> colors;
    ColorStopArray colorStopArray;
    for (const auto& color : colorVector) {
        colorStopArray.emplace_back(std::make_pair(color, Dimension(0.0)));
    }
    colors.emplace_back(colorStopArray);
    gaugePaintProperty->UpdateGradientColors(colors);
    MockContainer::SetMockColorMode(ColorMode::LIGHT);

    /**
     * @tc.steps: step2.call OnColorConfigurationUpdate.
     */
    pattern->OnColorConfigurationUpdate();
    gaugePaintProperty->UpdateColorModeInit(static_cast<int>(ColorMode::DARK));

    MockContainer::SetMockColorMode(ColorMode::DARK);
    pattern->OnColorConfigurationUpdate();
    gauge.SetGradientInit(frameNode, colors);
    pattern->OnColorConfigurationUpdate();
    EXPECT_EQ(gaugePaintProperty->GetGradientColorsValue(), gaugePaintProperty->GetGradientColorsInitValue());

    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    std::vector<ColorStopArray> colors2;
    ColorStopArray colorStopArray2;
    Color color1(0xFFFFFFFF);
    colorStopArray2.emplace_back(std::make_pair(color1, Dimension(0.0)));
    colors2.emplace_back(colorStopArray2);
    gaugePaintProperty->UpdateGradientColors(colors2);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(gaugePaintProperty->GetGradientColorsValue(), gaugePaintProperty->GetGradientColorsInitValue());
}

/**
 * @tc.name: GaugeStrokeWidthResourceRejectsPercentage001
 * @tc.desc: Test that a percentage resource resets gauge stroke width after a valid update.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeStrokeWidthResourceRejectsPercentage001, TestSize.Level1)
{
    constexpr int32_t resourceId = 10001;
    auto resource = AceType::MakeRefPtr<ResourceObject>(resourceId, static_cast<int32_t>(ResourceType::STRING),
        std::vector<ResourceObjectParams> {}, "gauge.test", "entry", Container::CurrentIdSafely());
    GaugeModelNG model;
    model.Create(50.0f, 0.0f, 100.0f);
    model.CreateWithResourceObj(GaugeResourceType::STROKE_WIDTH, resource);
    GetInstance();
    ASSERT_NE(pattern_, nullptr);

    AddMockResourceData(resourceId, std::string("6vp"));
    pattern_->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    EXPECT_EQ(paintProperty_->GetStrokeWidth(), 6.0_vp);
    EXPECT_EQ(layoutProperty_->GetStrokeWidth(), 6.0_vp);

    AddMockResourceData(resourceId, std::string("30%"));
    pattern_->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    EXPECT_EQ(paintProperty_->GetStrokeWidth(), Dimension(0.0));
    EXPECT_EQ(layoutProperty_->GetStrokeWidth(), Dimension(0.0));
    ResetMockResourceData();
}

/**
 * @tc.name: GaugeIndicatorSpaceResourceRejectsNegative001
 * @tc.desc: Test that a negative resource restores default indicator spacing after a valid update.
 * @tc.type: FUNC
 */
HWTEST_F(GaugePatternTestTwoNg, GaugeIndicatorSpaceResourceRejectsNegative001, TestSize.Level1)
{
    constexpr int32_t resourceId = 10002;
    auto resource = AceType::MakeRefPtr<ResourceObject>(resourceId, static_cast<int32_t>(ResourceType::STRING),
        std::vector<ResourceObjectParams> {}, "gauge.test", "entry", Container::CurrentIdSafely());
    GaugeModelNG model;
    model.Create(50.0f, 0.0f, 100.0f);
    model.CreateWithResourceObj(GaugeResourceType::INDICATOR_SPACE, resource);
    GetInstance();
    ASSERT_NE(pattern_, nullptr);
    auto pipeline = frameNode_->GetContext();
    ASSERT_NE(pipeline, nullptr);
    const bool wasSystemColorChange = pipeline->IsSystemColorChange();
    pipeline->SetIsSystemColorChange(true);

    AddMockResourceData(resourceId, std::string("6vp"));
    pattern_->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    EXPECT_EQ(paintProperty_->GetIndicatorSpace(), 6.0_vp);

    AddMockResourceData(resourceId, std::string("-4vp"));
    pattern_->OnColorModeChange(static_cast<uint32_t>(ColorMode::LIGHT));
    EXPECT_EQ(paintProperty_->GetIndicatorSpace(), INDICATOR_DISTANCE_TO_TOP);
    pipeline->SetIsSystemColorChange(wasSystemColorChange);
    ResetMockResourceData();
}
} // namespace OHOS::Ace::NG
