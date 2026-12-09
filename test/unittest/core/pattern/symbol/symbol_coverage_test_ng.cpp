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

#include <functional>
#include <optional>

#include "gmock/gmock-actions.h"
#include "gmock/gmock-matchers.h"
#include "gtest/gtest.h"

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "core/common/resource/resource_object.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/root/root_pattern.h"
#include "core/components_ng/pattern/symbol/constants.h"
#include "core/components_ng/pattern/symbol/symbol_effect_options.h"
#include "core/components_ng/pattern/symbol/symbol_model_ng.h"
#include "core/components_ng/pattern/symbol/symbol_model_static.h"
#include "core/components_ng/pattern/symbol/symbol_source_info.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "frameworks/core/components_ng/pattern/root/root_pattern.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::uint32_t CREATE_VALUE = 983041;
const std::uint32_t CREATE_SYMBOL_GLYPH_VALUE = 983042;
const std::uint32_t RENDER_STRATEGY_FIRST = 1;
const std::uint32_t RENDER_STRATEGY_SECOND = 2;
const std::uint32_t EFFECT_STRATEGY_FIRST = 1;
const std::uint32_t EFFECT_STRATEGY_SECOND = 2;
const int32_t VARIABLE_FONT_WEIGHT_FIRST = 400;
const int32_t VARIABLE_FONT_WEIGHT_SECOND = 700;
const float MIN_FONT_SCALE_FIRST = 0.5f;
const float MIN_FONT_SCALE_SECOND = 0.75f;
const float MAX_FONT_SCALE_FIRST = 2.5f;
const float MAX_FONT_SCALE_SECOND = 3.0f;

RefPtr<TextLayoutProperty> ClaimStackTextLayout()
{
    auto* rawNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    if (rawNode == nullptr) {
        return nullptr;
    }
    return rawNode->GetLayoutProperty<TextLayoutProperty>();
}

RefPtr<FrameNode> FinishAndCheckSymbolFrame()
{
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_NE(frameNode, nullptr);
    if (frameNode) {
        EXPECT_NE(frameNode->GetPattern<TextPattern>(), nullptr);
    }
    return frameNode;
}
} // namespace

class SymbolModelStackBatteryTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void SymbolModelStackBatteryTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
}

void SymbolModelStackBatteryTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SymbolModelStackBatteryTestNg::SetUp()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
}

void SymbolModelStackBatteryTestNg::TearDown()
{
    ViewStackProcessor::GetInstance()->ClearStack();
}

/**
 * @tc.name: SymbolSourceInfoBattery001
 * @tc.desc: SymbolModelNG Create and CreateSymbolGlyph stack entries write SymbolSourceInfo unicode
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, SymbolSourceInfoBattery001, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetSymbolSourceInfo().has_value());
        EXPECT_EQ(layout->GetSymbolSourceInfo().value().GetUnicode(), CREATE_VALUE);
    }
    {
        SymbolModelNG::CreateSymbolGlyph(CREATE_SYMBOL_GLYPH_VALUE);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetSymbolSourceInfo().has_value());
        EXPECT_EQ(layout->GetSymbolSourceInfo().value().GetUnicode(), CREATE_SYMBOL_GLYPH_VALUE);
    }
}

/**
 * @tc.name: FontStyleWeightFamilyBattery001
 * @tc.desc: FontStyle-group stack setters round trip (weight, families, variable weight, enable flags)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, FontStyleWeightFamilyBattery001, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetFontWeightValue(FontWeight::W100) : FontWeight::W100;
        model.SetFontWeight(FontWeight::W500);
        model.SetFontWeight(FontWeight::W500);
        model.SetFontWeight(FontWeight::W900);
        auto after = layout ? layout->GetFontWeightValue(FontWeight::W100) : FontWeight::W100;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_EQ(after, FontWeight::W900);
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetFontFamily() : std::optional<std::vector<std::string>>();
        std::vector<std::string> familiesFirst = { "CustomFontA" };
        std::vector<std::string> familiesSecond = { "CustomFontB" };
        model.SetFontFamilies(familiesFirst);
        model.SetFontFamilies(familiesFirst);
        model.SetFontFamilies(familiesSecond);
        auto after = layout ? layout->GetFontFamily() : std::optional<std::vector<std::string>>();
        FinishAndCheckSymbolFrame();
        EXPECT_FALSE(before.has_value());
        EXPECT_TRUE(after.has_value());
        if (after.has_value()) {
            EXPECT_EQ(after.value(), familiesSecond);
        }
    }
}

/**
 * @tc.name: FontStyleWeightFamilyBattery002
 * @tc.desc: FontStyle-group weight/family setters round trip part 2 (symbol families, variable weight)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, FontStyleWeightFamilyBattery002, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetFontFamily() : std::optional<std::vector<std::string>>();
        std::vector<std::string> symbolFamiliesFirst = { "SymbolFontA" };
        std::vector<std::string> symbolFamiliesSecond = { "SymbolFontB" };
        SymbolModelNG::SetSymbolFontFamilies(symbolFamiliesFirst);
        SymbolModelNG::SetSymbolFontFamilies(symbolFamiliesFirst);
        SymbolModelNG::SetSymbolFontFamilies(symbolFamiliesSecond);
        auto after = layout ? layout->GetFontFamily() : std::optional<std::vector<std::string>>();
        FinishAndCheckSymbolFrame();
        EXPECT_FALSE(before.has_value());
        EXPECT_TRUE(after.has_value());
        if (after.has_value()) {
            EXPECT_EQ(after.value(), symbolFamiliesSecond);
        }
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetVariableFontWeightValue(-1) : -1;
        model.SetVariableFontWeight(VARIABLE_FONT_WEIGHT_FIRST);
        model.SetVariableFontWeight(VARIABLE_FONT_WEIGHT_FIRST);
        model.SetVariableFontWeight(VARIABLE_FONT_WEIGHT_SECOND);
        auto after = layout ? layout->GetVariableFontWeightValue(-1) : -1;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_EQ(after, VARIABLE_FONT_WEIGHT_SECOND);
    }
}

/**
 * @tc.name: FontStyleWeightFamilyBattery003
 * @tc.desc: FontStyle-group weight/family setters round trip part 3 (enable variable font weight)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, FontStyleWeightFamilyBattery003, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetEnableVariableFontWeightValue(true) : true;
        model.SetEnableVariableFontWeight(true);
        model.SetEnableVariableFontWeight(true);
        model.SetEnableVariableFontWeight(false);
        auto after = layout ? layout->GetEnableVariableFontWeightValue(true) : true;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_FALSE(after);
    }
}

/**
 * @tc.name: FontStyleScaleFamilyBattery001
 * @tc.desc: FontStyle-group scale setters round trip (device weight category, font size with LPX, min/max scale)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, FontStyleScaleFamilyBattery001, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetEnableDeviceFontWeightCategoryValue(true) : true;
        model.SetEnableDeviceFontWeightCategory(true);
        model.SetEnableDeviceFontWeightCategory(true);
        model.SetEnableDeviceFontWeightCategory(false);
        auto after = layout ? layout->GetEnableDeviceFontWeightCategoryValue(true) : true;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_FALSE(after);
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetFontSizeValue(Dimension(1.0, DimensionUnit::PX))
                             : Dimension(1.0, DimensionUnit::PX);
        model.SetFontSize(Dimension(25.0, DimensionUnit::PX));
        model.SetFontSize(Dimension(25.0, DimensionUnit::PX));
        model.SetFontSize(Dimension(35.0, DimensionUnit::PX));
        auto after = layout ? layout->GetFontSizeValue(Dimension(1.0, DimensionUnit::PX))
                             : Dimension(1.0, DimensionUnit::PX);
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_EQ(after, Dimension(35.0, DimensionUnit::PX));
    }
}

/**
 * @tc.name: FontStyleScaleFamilyBattery002
 * @tc.desc: FontStyle-group scale setters round trip part 2 (LPX size, min font scale)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, FontStyleScaleFamilyBattery002, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetFontSizeValue(Dimension(1.0, DimensionUnit::PX))
                             : Dimension(1.0, DimensionUnit::PX);
        model.SetFontSize(Dimension(10.0, DimensionUnit::LPX));
        auto after = layout ? layout->GetFontSizeValue(Dimension(1.0, DimensionUnit::PX))
                             : Dimension(1.0, DimensionUnit::PX);
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_EQ(after, Dimension(10.0, DimensionUnit::LPX));
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetMinFontScaleValue(-1.0f) : -1.0f;
        model.SetMinFontScale(MIN_FONT_SCALE_FIRST);
        model.SetMinFontScale(MIN_FONT_SCALE_FIRST);
        model.SetMinFontScale(MIN_FONT_SCALE_SECOND);
        auto after = layout ? layout->GetMinFontScaleValue(-1.0f) : -1.0f;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_FLOAT_EQ(after, MIN_FONT_SCALE_SECOND);
    }
}

/**
 * @tc.name: FontStyleScaleFamilyBattery003
 * @tc.desc: FontStyle-group scale setters round trip part 3 (max font scale)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, FontStyleScaleFamilyBattery003, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetMaxFontScaleValue(-1.0f) : -1.0f;
        model.SetMaxFontScale(MAX_FONT_SCALE_FIRST);
        model.SetMaxFontScale(MAX_FONT_SCALE_FIRST);
        model.SetMaxFontScale(MAX_FONT_SCALE_SECOND);
        auto after = layout ? layout->GetMaxFontScaleValue(-1.0f) : -1.0f;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_FLOAT_EQ(after, MAX_FONT_SCALE_SECOND);
    }
}

/**
 * @tc.name: FontStyleResetFamilyBattery001
 * @tc.desc: FontStyle-group stack resets clear previously set values (variable weight, enable flags)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, FontStyleResetFamilyBattery001, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        model.SetVariableFontWeight(VARIABLE_FONT_WEIGHT_FIRST);
        model.ResetVariableFontWeight();
        model.ResetVariableFontWeight();
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetFontStyle() != nullptr);
        EXPECT_FALSE(layout->GetVariableFontWeight().has_value());
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        model.SetEnableVariableFontWeight(true);
        model.ResetEnableVariableFontWeight();
        model.ResetEnableVariableFontWeight();
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_FALSE(layout->GetEnableVariableFontWeight().has_value());
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        model.SetEnableDeviceFontWeightCategory(true);
        model.ResetEnableDeviceFontWeightCategory();
        model.ResetEnableDeviceFontWeightCategory();
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_FALSE(layout->GetEnableDeviceFontWeightCategory().has_value());
    }
}

/**
 * @tc.name: SymbolColorListFamilyBattery001
 * @tc.desc: SetFontColor stack round trip with non-empty and empty color vectors including flag reset
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, SymbolColorListFamilyBattery001, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto beforeFlag = layout ? layout->GetTextColorFlagByUser().has_value() : false;
        std::vector<Color> colorsFirst = { Color::FromRGB(255, 100, 100) };
        std::vector<Color> colorsSecond = { Color::FromRGB(100, 255, 100) };
        model.SetFontColor(colorsFirst);
        model.SetFontColor(colorsFirst);
        model.SetFontColor(colorsSecond);
        auto afterList = layout ? layout->GetSymbolColorList() : std::optional<std::vector<Color>>();
        auto frameNode = FinishAndCheckSymbolFrame();
        EXPECT_FALSE(beforeFlag);
        EXPECT_TRUE(afterList.has_value());
        if (afterList.has_value()) {
            EXPECT_EQ(afterList.value(), colorsSecond);
        }
        auto layoutCheck = frameNode ? frameNode->GetLayoutProperty<TextLayoutProperty>() : nullptr;
        ASSERT_NE(layoutCheck, nullptr);
        EXPECT_TRUE(layoutCheck->GetTextColorFlagByUser().has_value());
        EXPECT_TRUE(layoutCheck->GetTextColorFlagByUser().value());
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        std::vector<Color> colorsReset = { Color::FromRGB(255, 100, 100) };
        std::vector<Color> colorsEmpty;
        model.SetFontColor(colorsReset);
        auto flagSet = layout ? layout->GetTextColorFlagByUser().has_value() : false;
        model.SetFontColor(colorsEmpty);
        auto flagAfterReset = layout ? layout->GetTextColorFlagByUser() : std::optional<bool>();
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layoutCheck = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutCheck, nullptr);
        EXPECT_TRUE(flagSet);
        EXPECT_FALSE(flagAfterReset.has_value());
        EXPECT_TRUE(layoutCheck->GetSymbolColorList().has_value());
        EXPECT_TRUE(layoutCheck->GetSymbolColorList().value().empty());
    }
}

/**
 * @tc.name: SymbolGlyphTypeFamilyBattery001
 * @tc.desc: SymbolStyle stack setters round trip (symbol type, glyph type, rendering strategy, effect strategy)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, SymbolGlyphTypeFamilyBattery001, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetSymbolTypeValue(SymbolType::SYSTEM) : SymbolType::SYSTEM;
        model.SetSymbolType(SymbolType::SYSTEM);
        model.SetSymbolType(SymbolType::SYSTEM);
        model.SetSymbolType(SymbolType::CUSTOM);
        auto after = layout ? layout->GetSymbolTypeValue(SymbolType::SYSTEM) : SymbolType::SYSTEM;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_EQ(after, SymbolType::CUSTOM);
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetSymbolTypeValue(SymbolType::SYSTEM) : SymbolType::SYSTEM;
        SymbolModelNG::SetSymbolGlyphType(SymbolType::SYSTEM);
        SymbolModelNG::SetSymbolGlyphType(SymbolType::SYSTEM);
        SymbolModelNG::SetSymbolGlyphType(SymbolType::CUSTOM);
        auto after = layout ? layout->GetSymbolTypeValue(SymbolType::SYSTEM) : SymbolType::SYSTEM;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_EQ(after, SymbolType::CUSTOM);
    }
}

/**
 * @tc.name: SymbolGlyphTypeFamilyBattery002
 * @tc.desc: Symbol glyph/type family round trip part 2 (rendering strategy, effect strategy)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, SymbolGlyphTypeFamilyBattery002, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetSymbolRenderingStrategyValue(99u) : 99u;
        model.SetSymbolRenderingStrategy(RENDER_STRATEGY_FIRST);
        model.SetSymbolRenderingStrategy(RENDER_STRATEGY_FIRST);
        model.SetSymbolRenderingStrategy(RENDER_STRATEGY_SECOND);
        auto after = layout ? layout->GetSymbolRenderingStrategyValue(99u) : 99u;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_EQ(after, RENDER_STRATEGY_SECOND);
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto layout = ClaimStackTextLayout();
        auto before = layout ? layout->GetSymbolEffectStrategyValue(99u) : 99u;
        model.SetSymbolEffect(EFFECT_STRATEGY_FIRST);
        model.SetSymbolEffect(EFFECT_STRATEGY_FIRST);
        model.SetSymbolEffect(EFFECT_STRATEGY_SECOND);
        auto after = layout ? layout->GetSymbolEffectStrategyValue(99u) : 99u;
        FinishAndCheckSymbolFrame();
        EXPECT_NE(before, after);
        EXPECT_EQ(after, EFFECT_STRATEGY_SECOND);
    }
}

/**
 * @tc.name: SymbolEffectOptionsFamilyBattery001
 * @tc.desc: SetSymbolEffectOptions stack round trip across PULSE, HIERARCHICAL fill styles and other types
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, SymbolEffectOptionsFamilyBattery001, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        SymbolEffectOptions pulseOptions(SymbolEffectType::PULSE);
        pulseOptions.SetIsActive(true);
        model.SetSymbolEffectOptions(pulseOptions);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetSymbolEffectOptions().has_value());
        EXPECT_EQ(layout->GetSymbolEffectOptions().value().GetEffectType(), SymbolEffectType::PULSE);
        EXPECT_TRUE(layout->GetIsLoopAnimation());
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        SymbolEffectOptions iterativeOptions(SymbolEffectType::HIERARCHICAL, FillStyle::ITERATIVE);
        iterativeOptions.SetIsActive(true);
        model.SetSymbolEffectOptions(iterativeOptions);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetSymbolEffectOptions().has_value());
        EXPECT_EQ(layout->GetSymbolEffectOptions().value().GetEffectType(), SymbolEffectType::HIERARCHICAL);
        EXPECT_TRUE(layout->GetIsLoopAnimation());
    }
}

/**
 * @tc.name: SymbolEffectOptionsFamilyBattery002
 * @tc.desc: Symbol effect options family round trip part 2 (cumulative fill, scale effect)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, SymbolEffectOptionsFamilyBattery002, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        SymbolEffectOptions cumulativeOptions(SymbolEffectType::HIERARCHICAL, FillStyle::CUMULATIVE);
        model.SetSymbolEffectOptions(cumulativeOptions);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetSymbolEffectOptions().has_value());
        EXPECT_EQ(layout->GetSymbolEffectOptions().value().GetEffectType(), SymbolEffectType::HIERARCHICAL);
        EXPECT_FALSE(layout->GetIsLoopAnimation());
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        SymbolEffectOptions scaleOptions(SymbolEffectType::SCALE);
        model.SetSymbolEffectOptions(scaleOptions);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetSymbolEffectOptions().has_value());
        EXPECT_EQ(layout->GetSymbolEffectOptions().value().GetEffectType(), SymbolEffectType::SCALE);
        EXPECT_FALSE(layout->GetIsLoopAnimation());
    }
}

/**
 * @tc.name: SymbolEffectOptionsFamilyBattery003
 * @tc.desc: Symbol effect options family round trip part 3 (same-value double set then scale)
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, SymbolEffectOptionsFamilyBattery003, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        SymbolEffectOptions pulseAgainFirst(SymbolEffectType::PULSE);
        pulseAgainFirst.SetIsActive(true);
        SymbolEffectOptions pulseAgainSecond(SymbolEffectType::PULSE);
        pulseAgainSecond.SetIsActive(true);
        SymbolEffectOptions scaleAgain(SymbolEffectType::SCALE);
        model.SetSymbolEffectOptions(pulseAgainFirst);
        model.SetSymbolEffectOptions(pulseAgainSecond);
        model.SetSymbolEffectOptions(scaleAgain);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetSymbolEffectOptions().has_value());
        EXPECT_EQ(layout->GetSymbolEffectOptions().value().GetEffectType(), SymbolEffectType::SCALE);
    }
}

/**
 * @tc.name: SymbolClipEdgeFamilyBattery001
 * @tc.desc: SetClipEdge stack call marks the main frame node dirty
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, SymbolClipEdgeFamilyBattery001, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        auto* rawNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
        EXPECT_NE(rawNode, nullptr);
        auto before = rawNode ? rawNode->IsLayoutDirtyMarked() : false;
        model.SetClipEdge();
        auto after = rawNode ? rawNode->IsLayoutDirtyMarked() : false;
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        EXPECT_FALSE(before);
        EXPECT_TRUE(after);
    }
}

/**
 * @tc.name: SymbolShaderStyleFamilyBattery001
 * @tc.desc: SetShaderStyle and ResetShaderStyle stack round trip of ShaderStyle property
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelStackBatteryTestNg, SymbolShaderStyleFamilyBattery001, TestSize.Level1)
{
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        SymbolGradient gradientFirst;
        gradientFirst.type = SymbolGradientType::COLOR_SHADER;
        gradientFirst.symbolColor = { Color::FromRGB(255, 100, 100) };
        SymbolGradient gradientSecond;
        gradientSecond.type = SymbolGradientType::LINEAR_GRADIENT;
        gradientSecond.symbolColor = { Color::FromRGB(100, 100, 255) };
        std::vector<SymbolGradient> shaderFirst = { gradientFirst };
        std::vector<SymbolGradient> shaderSecond = { gradientSecond };
        model.SetShaderStyle(shaderFirst);
        model.SetShaderStyle(shaderFirst);
        model.SetShaderStyle(shaderSecond);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetShaderStyle().has_value());
        EXPECT_EQ(layout->GetShaderStyle().value(), shaderSecond);
    }
    {
        SymbolModelNG model;
        model.Create(CREATE_VALUE);
        SymbolGradient gradientReset;
        gradientReset.type = SymbolGradientType::COLOR_SHADER;
        gradientReset.symbolColor = { Color::FromRGB(255, 100, 100) };
        std::vector<SymbolGradient> shaderReset = { gradientReset };
        model.SetShaderStyle(shaderReset);
        model.ResetShaderStyle();
        model.ResetShaderStyle();
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto pattern = frameNode->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_FALSE(layout->GetShaderStyle().has_value());
    }
}
} // namespace OHOS::Ace::NG
