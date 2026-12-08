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

#include "core/pipeline/base/element_register.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::uint32_t POLARITY_UNICODE = 983061;
const std::uint32_t POLARITY_UNICODE_SECOND = 983062;
const std::uint32_t RENDER_STRATEGY_P = 2;
const std::uint32_t EFFECT_STRATEGY_P = 2;
const int32_t VARIABLE_WEIGHT_P = 350;
const float MIN_SCALE_P = 0.6f;
const float MAX_SCALE_P = 3.6f;
const double FONT_SIZE_PX = 30.0;
const double FONT_SIZE_LPX = 12.0;
const char* FONT_FAMILY_P = "PolarityFontA";

void DrainViewStack()
{
    auto* stack = ViewStackProcessor::GetInstance();
    if (stack == nullptr) {
        return;
    }
    stack->ClearStack();
}

RefPtr<FrameNode> MakeSymbolNode()
{
    return SymbolModelNG::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
}
} // namespace

class SymbolModelPolarityBatteryTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void SymbolModelPolarityBatteryTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
}

void SymbolModelPolarityBatteryTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void SymbolModelPolarityBatteryTestNg::SetUp()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
    DrainViewStack();
}

void SymbolModelPolarityBatteryTestNg::TearDown()
{
    DrainViewStack();
}

/**
 * @tc.name: StackEntryPolarityBattery001
 * @tc.desc: SymbolModelNG Create and CreateSymbolGlyph stack entries write SymbolSourceInfo
 * @tc.target: symbol_model_ng.cpp:34:1
 * @tc.target: symbol_model_ng.cpp:34:4
 * @tc.target: symbol_model_ng.cpp:35:0
 * @tc.target: symbol_model_ng.cpp:47:1
 * @tc.target: symbol_model_ng.cpp:47:4
 * @tc.target: symbol_model_ng.cpp:48:0
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, StackEntryPolarityBattery001, TestSize.Level1)
{
    // ===== 靶点 symbol_model_ng.cpp:34 =====
    // ===== 靶点 symbol_model_ng.cpp:35 =====
    {
        EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
        SymbolModelNG model;
        model.Create(POLARITY_UNICODE);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetSymbolSourceInfo().has_value());
        EXPECT_EQ(layout->GetSymbolSourceInfo().value().GetUnicode(), POLARITY_UNICODE);
    }
    // ===== 靶点 symbol_model_ng.cpp:47 =====
    // ===== 靶点 symbol_model_ng.cpp:48 =====
    {
        EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
        SymbolModelNG::CreateSymbolGlyph(POLARITY_UNICODE_SECOND);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        ASSERT_NE(frameNode, nullptr);
        auto layout = frameNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layout, nullptr);
        EXPECT_TRUE(layout->GetSymbolSourceInfo().has_value());
        EXPECT_EQ(layout->GetSymbolSourceInfo().value().GetUnicode(), POLARITY_UNICODE_SECOND);
    }
}

/**
 * @tc.name: StackFontStylePolarityBattery001
 * @tc.desc: FontStyle-group stack setter guard polarity on empty stack
 * @tc.target: symbol_model_ng.cpp:59:1
 * @tc.target: symbol_model_ng.cpp:59:3
 * @tc.target: symbol_model_ng.cpp:59:4
 * @tc.target: symbol_model_ng.cpp:64:1
 * @tc.target: symbol_model_ng.cpp:64:3
 * @tc.target: symbol_model_ng.cpp:64:4
 * @tc.target: symbol_model_ng.cpp:69:1
 * @tc.target: symbol_model_ng.cpp:69:3
 * @tc.target: symbol_model_ng.cpp:69:4
 * @tc.target: symbol_model_ng.cpp:74:1
 * @tc.target: symbol_model_ng.cpp:74:3
 * @tc.target: symbol_model_ng.cpp:74:4
 * @tc.target: symbol_model_ng.cpp:79:1
 * @tc.target: symbol_model_ng.cpp:79:3
 * @tc.target: symbol_model_ng.cpp:79:4
 * @tc.target: symbol_model_ng.cpp:109:1
 * @tc.target: symbol_model_ng.cpp:109:3
 * @tc.target: symbol_model_ng.cpp:109:4
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, StackFontStylePolarityBattery001, TestSize.Level1)
{
    std::vector<std::string> familiesP = { FONT_FAMILY_P };
    // S4: empty-stack call flips frameNode-null guard polarity
    // ===== 靶点 symbol_model_ng.cpp:59 =====
    // ===== 靶点 symbol_model_ng.cpp:64 =====
    // ===== 靶点 symbol_model_ng.cpp:69 =====
    // ===== 靶点 symbol_model_ng.cpp:74 =====
    // ===== 靶点 symbol_model_ng.cpp:79 =====
    // ===== 靶点 symbol_model_ng.cpp:109 =====
    {
        EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
        SymbolModelNG model;
        model.SetFontWeight(FontWeight::W500);
        model.SetFontFamilies(familiesP);
        SymbolModelNG::SetSymbolFontFamilies(familiesP);
        model.SetSymbolType(SymbolType::CUSTOM);
        model.SetVariableFontWeight(VARIABLE_WEIGHT_P);
        SymbolModelNG::SetSymbolGlyphType(SymbolType::CUSTOM);
        EXPECT_TRUE(ViewStackProcessor::GetInstance()->IsEmpty());
    }
}

/**
 * @tc.name: StackFontStyleResetPolarityBattery001
 * @tc.desc: FontStyle-group stack reset and enable flag guard polarity on empty stack
 * @tc.target: symbol_model_ng.cpp:84:1
 * @tc.target: symbol_model_ng.cpp:84:3
 * @tc.target: symbol_model_ng.cpp:84:4
 * @tc.target: symbol_model_ng.cpp:84:7
 * @tc.target: symbol_model_ng.cpp:89:1
 * @tc.target: symbol_model_ng.cpp:89:3
 * @tc.target: symbol_model_ng.cpp:89:4
 * @tc.target: symbol_model_ng.cpp:94:1
 * @tc.target: symbol_model_ng.cpp:94:3
 * @tc.target: symbol_model_ng.cpp:94:4
 * @tc.target: symbol_model_ng.cpp:94:7
 * @tc.target: symbol_model_ng.cpp:99:1
 * @tc.target: symbol_model_ng.cpp:99:3
 * @tc.target: symbol_model_ng.cpp:99:4
 * @tc.target: symbol_model_ng.cpp:104:1
 * @tc.target: symbol_model_ng.cpp:104:3
 * @tc.target: symbol_model_ng.cpp:104:4
 * @tc.target: symbol_model_ng.cpp:104:7
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, StackFontStyleResetPolarityBattery001, TestSize.Level1)
{
    // S4: empty-stack call flips frameNode-null guard polarity
    // ===== 靶点 symbol_model_ng.cpp:84 =====
    // ===== 靶点 symbol_model_ng.cpp:89 =====
    // ===== 靶点 symbol_model_ng.cpp:94 =====
    // ===== 靶点 symbol_model_ng.cpp:99 =====
    // ===== 靶点 symbol_model_ng.cpp:104 =====
    {
        EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
        SymbolModelNG model;
        model.SetEnableVariableFontWeight(true);
        model.ResetVariableFontWeight();
        model.ResetEnableVariableFontWeight();
        model.SetEnableDeviceFontWeightCategory(true);
        model.ResetEnableDeviceFontWeightCategory();
        EXPECT_TRUE(ViewStackProcessor::GetInstance()->IsEmpty());
    }
}

/**
 * @tc.name: StackScaleStrategyPolarityBattery001
 * @tc.desc: Scale and strategy stack setter guard polarity on empty stack
 * @tc.target: symbol_model_ng.cpp:114:1
 * @tc.target: symbol_model_ng.cpp:114:4
 * @tc.target: symbol_model_ng.cpp:115:1
 * @tc.target: symbol_model_ng.cpp:115:4
 * @tc.target: symbol_model_ng.cpp:120:1
 * @tc.target: symbol_model_ng.cpp:120:3
 * @tc.target: symbol_model_ng.cpp:120:4
 * @tc.target: symbol_model_ng.cpp:135:1
 * @tc.target: symbol_model_ng.cpp:135:3
 * @tc.target: symbol_model_ng.cpp:135:4
 * @tc.target: symbol_model_ng.cpp:171:1
 * @tc.target: symbol_model_ng.cpp:171:3
 * @tc.target: symbol_model_ng.cpp:171:4
 * @tc.target: symbol_model_ng.cpp:176:1
 * @tc.target: symbol_model_ng.cpp:176:3
 * @tc.target: symbol_model_ng.cpp:176:4
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, StackScaleStrategyPolarityBattery001, TestSize.Level1)
{
    // S4: empty-stack call flips frameNode-null guard polarity (L115 unreachable: L114 guard returns)
    // ===== 靶点 symbol_model_ng.cpp:114 =====
    // ===== 靶点 symbol_model_ng.cpp:120 =====
    // ===== 靶点 symbol_model_ng.cpp:135 =====
    // ===== 靶点 symbol_model_ng.cpp:171 =====
    // ===== 靶点 symbol_model_ng.cpp:176 =====
    {
        EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
        SymbolModelNG model;
        model.SetFontSize(Dimension(FONT_SIZE_PX, DimensionUnit::PX));
        model.SetSymbolRenderingStrategy(RENDER_STRATEGY_P);
        model.SetSymbolEffect(EFFECT_STRATEGY_P);
        model.SetMinFontScale(MIN_SCALE_P);
        model.SetMaxFontScale(MAX_SCALE_P);
        EXPECT_TRUE(ViewStackProcessor::GetInstance()->IsEmpty());
    }
}

/**
 * @tc.name: StackFontColorPolarityBattery001
 * @tc.desc: Font color, clip edge and effect options stack guard polarity on empty stack
 * @tc.target: symbol_model_ng.cpp:125:1
 * @tc.target: symbol_model_ng.cpp:125:4
 * @tc.target: symbol_model_ng.cpp:127:1
 * @tc.target: symbol_model_ng.cpp:127:4
 * @tc.target: symbol_model_ng.cpp:129:1
 * @tc.target: symbol_model_ng.cpp:129:3
 * @tc.target: symbol_model_ng.cpp:129:4
 * @tc.target: symbol_model_ng.cpp:143:0
 * @tc.target: symbol_model_ng.cpp:166:1
 * @tc.target: symbol_model_ng.cpp:166:4
 * @tc.target: symbol_model_ng.cpp:167:0
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, StackFontColorPolarityBattery001, TestSize.Level1)
{
    std::vector<Color> colorsP = { Color::FromRGB(90, 160, 220) };
    std::vector<Color> colorsEmpty;
    // S4: empty-stack call flips frameNode-null guard polarity (L127/L129 unreachable: L125 guard returns)
    // ===== 靶点 symbol_model_ng.cpp:125 =====
    // ===== 靶点 symbol_model_ng.cpp:127 =====
    // ===== 靶点 symbol_model_ng.cpp:129 =====
    {
        EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
        SymbolModelNG model;
        model.SetFontColor(colorsP);
        model.SetFontColor(colorsEmpty);
        // ===== 靶点 symbol_model_ng.cpp:143 =====
        model.SetClipEdge();
        // ===== 靶点 symbol_model_ng.cpp:166 =====
        // ===== 靶点 symbol_model_ng.cpp:167 =====
        SymbolEffectOptions scaleP(SymbolEffectType::SCALE);
        model.SetSymbolEffectOptions(scaleP);
        EXPECT_TRUE(ViewStackProcessor::GetInstance()->IsEmpty());
    }
}

/**
 * @tc.name: StackShaderPolarityBattery001
 * @tc.desc: Shader style stack setter and reset guard polarity on empty stack
 * @tc.target: symbol_model_ng.cpp:400:1
 * @tc.target: symbol_model_ng.cpp:400:3
 * @tc.target: symbol_model_ng.cpp:400:4
 * @tc.target: symbol_model_ng.cpp:410:1
 * @tc.target: symbol_model_ng.cpp:410:3
 * @tc.target: symbol_model_ng.cpp:410:4
 * @tc.target: symbol_model_ng.cpp:410:7
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, StackShaderPolarityBattery001, TestSize.Level1)
{
    SymbolGradient gradientP;
    gradientP.type = SymbolGradientType::COLOR_SHADER;
    gradientP.symbolColor = { Color::FromRGB(200, 120, 90) };
    std::vector<SymbolGradient> shaderP = { gradientP };
    // S4: empty-stack call flips frameNode-null guard polarity
    // ===== 靶点 symbol_model_ng.cpp:400 =====
    // ===== 靶点 symbol_model_ng.cpp:410 =====
    {
        EXPECT_EQ(ViewStackProcessor::GetInstance()->GetMainFrameNode(), nullptr);
        SymbolModelNG model;
        model.SetShaderStyle(shaderP);
        model.ResetShaderStyle();
        EXPECT_TRUE(ViewStackProcessor::GetInstance()->IsEmpty());
    }
}

/**
 * @tc.name: FnEntryPolarityBattery001
 * @tc.desc: SymbolModelNG CreateFrameNode returns symbol node and reuses registered node for same id
 * @tc.target: symbol_model_ng.cpp:55:1
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, FnEntryPolarityBattery001, TestSize.Level1)
{
    // ===== 靶点 symbol_model_ng.cpp:55 =====
    {
        auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
        auto nodeFirst = SymbolModelNG::CreateFrameNode(nodeId);
        ASSERT_NE(nodeFirst, nullptr);
        auto pattern = nodeFirst->GetPattern<TextPattern>();
        ASSERT_NE(pattern, nullptr);
        auto layoutFirst = nodeFirst->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutFirst, nullptr);
        EXPECT_FALSE(layoutFirst->GetSymbolSourceInfo().has_value());
        auto nodeSecond = SymbolModelNG::CreateFrameNode(nodeId);
        ASSERT_NE(nodeSecond, nullptr);
        EXPECT_EQ(AceType::RawPtr(nodeFirst), AceType::RawPtr(nodeSecond));
    }
}

/**
 * @tc.name: FnFontColorFamilyPolarityBattery001
 * @tc.desc: FN-style font color family round trip with nullptr guard polarity
 * @tc.target: symbol_model_ng.cpp:221:1
 * @tc.target: symbol_model_ng.cpp:221:2
 * @tc.target: symbol_model_ng.cpp:222:0
 * @tc.target: symbol_model_ng.cpp:223:1
 * @tc.target: symbol_model_ng.cpp:223:2
 * @tc.target: symbol_model_ng.cpp:225:0
 * @tc.target: symbol_model_ng.cpp:225:1
 * @tc.target: symbol_model_ng.cpp:225:2
 * @tc.target: symbol_model_ng.cpp:225:3
 * @tc.target: symbol_model_ng.cpp:225:4
 * @tc.target: symbol_model_ng.cpp:225:5
 * @tc.target: symbol_model_ng.cpp:225:6
 * @tc.target: symbol_model_ng.cpp:420:0
 * @tc.target: symbol_model_ng.cpp:420:1
 * @tc.target: symbol_model_ng.cpp:420:2
 * @tc.target: symbol_model_ng.cpp:420:3
 * @tc.target: symbol_model_ng.cpp:441:0
 * @tc.target: symbol_model_ng.cpp:441:1
 * @tc.target: symbol_model_ng.cpp:441:2
 * @tc.target: symbol_model_ng.cpp:441:3
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, FnFontColorFamilyPolarityBattery001, TestSize.Level1)
{
    std::vector<Color> colorsP = { Color::FromRGB(120, 200, 80) };
    std::vector<Color> colorsEmpty;
    std::vector<RefPtr<ResourceObject>> resObjs;
    // S1: valid symbol node round trips
    // ===== 靶点 symbol_model_ng.cpp:221 =====
    // ===== 靶点 symbol_model_ng.cpp:222 =====
    // ===== 靶点 symbol_model_ng.cpp:223 =====
    // ===== 靶点 symbol_model_ng.cpp:225 =====
    {
        auto nodeA = MakeSymbolNode();
        ASSERT_NE(nodeA, nullptr);
        auto layoutA = nodeA->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutA, nullptr);
        SymbolModelNG::SetFontColor(AceType::RawPtr(nodeA), colorsP);
        EXPECT_TRUE(layoutA->GetSymbolColorList().has_value());
        EXPECT_EQ(layoutA->GetSymbolColorList().value(), colorsP);
        EXPECT_TRUE(layoutA->GetTextColorFlagByUser().has_value());
        EXPECT_TRUE(layoutA->GetTextColorFlagByUser().value());
        SymbolModelNG::SetFontColor(AceType::RawPtr(nodeA), colorsEmpty);
        EXPECT_TRUE(layoutA->GetSymbolColorList().has_value());
        EXPECT_TRUE(layoutA->GetSymbolColorList().value().empty());
        EXPECT_FALSE(layoutA->GetTextColorFlagByUser().has_value());
        // ===== 靶点 symbol_model_ng.cpp:420 =====
        SymbolModelNG::SetIsFontColorResource(AceType::RawPtr(nodeA), true);
        SymbolModelNG::SetIsFontColorResource(AceType::RawPtr(nodeA), true);
        EXPECT_TRUE(SymbolModelNG::GetIsFontColorResource(AceType::RawPtr(nodeA)));
        // ===== 靶点 symbol_model_ng.cpp:441 =====
        SymbolModelNG::SetFontColorResource(AceType::RawPtr(nodeA), resObjs);
        EXPECT_TRUE(layoutA->GetFontColorResource().has_value());
    }
    // S2: nullptr direct call flips null-param guard polarity
    {
        auto sentinelNode = MakeSymbolNode();
        ASSERT_NE(sentinelNode, nullptr);
        auto sentinelLayout = sentinelNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(sentinelLayout, nullptr);
        SymbolModelNG::SetFontColor(nullptr, colorsP);
        SymbolModelNG::SetFontColor(nullptr, colorsEmpty);
        SymbolModelNG::SetIsFontColorResource(nullptr, true);
        SymbolModelNG::SetFontColorResource(nullptr, resObjs);
        EXPECT_FALSE(sentinelLayout->GetSymbolColorList().has_value());
        EXPECT_FALSE(sentinelLayout->GetIsFontColorResource().has_value());
        EXPECT_FALSE(sentinelLayout->GetFontColorResource().has_value());
    }
}

/**
 * @tc.name: FnFontSizePolarityBattery001
 * @tc.desc: FN-style SetFontSize round trip with valid, LPX and invalid dimensions plus guard polarity
 * @tc.target: symbol_model_ng.cpp:231:1
 * @tc.target: symbol_model_ng.cpp:232:0
 * @tc.target: symbol_model_ng.cpp:232:1
 * @tc.target: symbol_model_ng.cpp:232:2
 * @tc.target: symbol_model_ng.cpp:232:3
 * @tc.target: symbol_model_ng.cpp:233:0
 * @tc.target: symbol_model_ng.cpp:233:1
 * @tc.target: symbol_model_ng.cpp:236:1
 * @tc.target: symbol_model_ng.cpp:236:2
 * @tc.target: symbol_model_ng.cpp:237:1
 * @tc.target: symbol_model_ng.cpp:237:2
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, FnFontSizePolarityBattery001, TestSize.Level1)
{
    // S1: valid symbol node round trips (valid, LPX, invalid dimension paths)
    // ===== 靶点 symbol_model_ng.cpp:231 =====
    // ===== 靶点 symbol_model_ng.cpp:232 =====
    // ===== 靶点 symbol_model_ng.cpp:233 =====
    // ===== 靶点 symbol_model_ng.cpp:236 =====
    // ===== 靶点 symbol_model_ng.cpp:237 =====
    {
        auto nodeA = MakeSymbolNode();
        ASSERT_NE(nodeA, nullptr);
        auto layoutA = nodeA->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutA, nullptr);
        SymbolModelNG::SetFontSize(AceType::RawPtr(nodeA), Dimension(FONT_SIZE_PX, DimensionUnit::PX));
        SymbolModelNG::SetFontSize(AceType::RawPtr(nodeA), Dimension(FONT_SIZE_PX, DimensionUnit::PX));
        EXPECT_EQ(layoutA->GetFontSizeValue(Dimension(-1.0, DimensionUnit::PX)),
            Dimension(FONT_SIZE_PX, DimensionUnit::PX));
        SymbolModelNG::SetFontSize(AceType::RawPtr(nodeA), Dimension(FONT_SIZE_LPX, DimensionUnit::LPX));
        EXPECT_EQ(layoutA->GetFontSizeValue(Dimension(-1.0, DimensionUnit::PX)),
            Dimension(FONT_SIZE_LPX, DimensionUnit::LPX));
        auto nodeInvalid = MakeSymbolNode();
        ASSERT_NE(nodeInvalid, nullptr);
        auto layoutInvalid = nodeInvalid->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutInvalid, nullptr);
        SymbolModelNG::SetFontSize(AceType::RawPtr(nodeInvalid), Dimension(-5.0, DimensionUnit::PX));
        EXPECT_EQ(layoutInvalid->GetFontSizeValue(Dimension(-1.0, DimensionUnit::PX)), Dimension());
    }
    // S2: nullptr direct call flips null-param guard polarity
    {
        auto sentinelNode = MakeSymbolNode();
        ASSERT_NE(sentinelNode, nullptr);
        auto sentinelLayout = sentinelNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(sentinelLayout, nullptr);
        SymbolModelNG::SetFontSize(nullptr, Dimension(FONT_SIZE_PX, DimensionUnit::PX));
        SymbolModelNG::SetFontSize(nullptr, Dimension(-5.0, DimensionUnit::PX));
        SymbolModelNG::SetFontSize(nullptr, Dimension(FONT_SIZE_LPX, DimensionUnit::LPX));
        EXPECT_EQ(sentinelLayout->GetFontSizeValue(Dimension(-1.0, DimensionUnit::PX)),
            Dimension(-1.0, DimensionUnit::PX));
    }
}

/**
 * @tc.name: FnWeightFamilyPolarityBattery001
 * @tc.desc: FN-style weight family round trip with nullptr guard polarity
 * @tc.target: symbol_model_ng.cpp:242:0
 * @tc.target: symbol_model_ng.cpp:242:2
 * @tc.target: symbol_model_ng.cpp:247:0
 * @tc.target: symbol_model_ng.cpp:247:1
 * @tc.target: symbol_model_ng.cpp:247:2
 * @tc.target: symbol_model_ng.cpp:247:3
 * @tc.target: symbol_model_ng.cpp:252:0
 * @tc.target: symbol_model_ng.cpp:252:1
 * @tc.target: symbol_model_ng.cpp:252:2
 * @tc.target: symbol_model_ng.cpp:252:3
 * @tc.target: symbol_model_ng.cpp:252:4
 * @tc.target: symbol_model_ng.cpp:252:5
 * @tc.target: symbol_model_ng.cpp:252:6
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, FnWeightFamilyPolarityBattery001, TestSize.Level1)
{
    // S1: valid symbol node round trips
    // ===== 靶点 symbol_model_ng.cpp:242 =====
    // ===== 靶点 symbol_model_ng.cpp:247 =====
    // ===== 靶点 symbol_model_ng.cpp:252 =====
    {
        auto nodeA = MakeSymbolNode();
        ASSERT_NE(nodeA, nullptr);
        auto layoutA = nodeA->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutA, nullptr);
        SymbolModelNG::SetFontWeight(AceType::RawPtr(nodeA), FontWeight::W500);
        SymbolModelNG::SetFontWeight(AceType::RawPtr(nodeA), FontWeight::W500);
        SymbolModelNG::SetFontWeight(AceType::RawPtr(nodeA), FontWeight::W900);
        EXPECT_EQ(layoutA->GetFontWeightValue(FontWeight::W100), FontWeight::W900);
        SymbolModelNG::SetVariableFontWeight(AceType::RawPtr(nodeA), VARIABLE_WEIGHT_P);
        EXPECT_EQ(layoutA->GetVariableFontWeightValue(-1), VARIABLE_WEIGHT_P);
        SymbolModelNG::ResetVariableFontWeight(AceType::RawPtr(nodeA));
        SymbolModelNG::ResetVariableFontWeight(AceType::RawPtr(nodeA));
        EXPECT_FALSE(layoutA->GetVariableFontWeight().has_value());
    }
    // S2: nullptr direct call flips null-param guard polarity
    {
        auto sentinelNode = MakeSymbolNode();
        ASSERT_NE(sentinelNode, nullptr);
        auto sentinelLayout = sentinelNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(sentinelLayout, nullptr);
        SymbolModelNG::SetFontWeight(nullptr, FontWeight::W500);
        SymbolModelNG::SetVariableFontWeight(nullptr, VARIABLE_WEIGHT_P);
        SymbolModelNG::ResetVariableFontWeight(nullptr);
        EXPECT_EQ(sentinelLayout->GetFontWeightValue(FontWeight::W100), FontWeight::W100);
        EXPECT_EQ(sentinelLayout->GetVariableFontWeightValue(-1), -1);
    }
}

/**
 * @tc.name: FnEnableFlagFamilyPolarityBattery001
 * @tc.desc: FN-style enable flag family round trip with nullptr guard polarity
 * @tc.target: symbol_model_ng.cpp:257:0
 * @tc.target: symbol_model_ng.cpp:257:1
 * @tc.target: symbol_model_ng.cpp:257:2
 * @tc.target: symbol_model_ng.cpp:257:3
 * @tc.target: symbol_model_ng.cpp:262:0
 * @tc.target: symbol_model_ng.cpp:262:1
 * @tc.target: symbol_model_ng.cpp:262:2
 * @tc.target: symbol_model_ng.cpp:262:3
 * @tc.target: symbol_model_ng.cpp:262:4
 * @tc.target: symbol_model_ng.cpp:262:5
 * @tc.target: symbol_model_ng.cpp:262:6
 * @tc.target: symbol_model_ng.cpp:267:0
 * @tc.target: symbol_model_ng.cpp:267:1
 * @tc.target: symbol_model_ng.cpp:267:2
 * @tc.target: symbol_model_ng.cpp:267:3
 * @tc.target: symbol_model_ng.cpp:272:0
 * @tc.target: symbol_model_ng.cpp:272:1
 * @tc.target: symbol_model_ng.cpp:272:2
 * @tc.target: symbol_model_ng.cpp:272:3
 * @tc.target: symbol_model_ng.cpp:272:4
 * @tc.target: symbol_model_ng.cpp:272:5
 * @tc.target: symbol_model_ng.cpp:272:6
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, FnEnableFlagFamilyPolarityBattery001, TestSize.Level1)
{
    // S1: valid symbol node round trips
    // ===== 靶点 symbol_model_ng.cpp:257 =====
    // ===== 靶点 symbol_model_ng.cpp:262 =====
    // ===== 靶点 symbol_model_ng.cpp:267 =====
    // ===== 靶点 symbol_model_ng.cpp:272 =====
    {
        auto nodeA = MakeSymbolNode();
        ASSERT_NE(nodeA, nullptr);
        auto layoutA = nodeA->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutA, nullptr);
        SymbolModelNG::SetEnableVariableFontWeight(AceType::RawPtr(nodeA), true);
        SymbolModelNG::SetEnableVariableFontWeight(AceType::RawPtr(nodeA), true);
        EXPECT_TRUE(layoutA->GetEnableVariableFontWeightValue(false));
        SymbolModelNG::ResetEnableVariableFontWeight(AceType::RawPtr(nodeA));
        EXPECT_FALSE(layoutA->GetEnableVariableFontWeight().has_value());
        SymbolModelNG::SetEnableDeviceFontWeightCategory(AceType::RawPtr(nodeA), true);
        EXPECT_TRUE(layoutA->GetEnableDeviceFontWeightCategoryValue(false));
        SymbolModelNG::ResetEnableDeviceFontWeightCategory(AceType::RawPtr(nodeA));
        EXPECT_FALSE(layoutA->GetEnableDeviceFontWeightCategory().has_value());
    }
    // S2: nullptr direct call flips null-param guard polarity
    {
        auto sentinelNode = MakeSymbolNode();
        ASSERT_NE(sentinelNode, nullptr);
        auto sentinelLayout = sentinelNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(sentinelLayout, nullptr);
        SymbolModelNG::SetEnableVariableFontWeight(nullptr, true);
        SymbolModelNG::ResetEnableVariableFontWeight(nullptr);
        SymbolModelNG::SetEnableDeviceFontWeightCategory(nullptr, true);
        SymbolModelNG::ResetEnableDeviceFontWeightCategory(nullptr);
        EXPECT_FALSE(sentinelLayout->GetEnableVariableFontWeightValue(false));
        EXPECT_FALSE(sentinelLayout->GetEnableDeviceFontWeightCategoryValue(false));
    }
}

/**
 * @tc.name: FnStrategyFamilyPolarityBattery001
 * @tc.desc: FN-style strategy and glyph initialize family round trip with guard polarity
 * @tc.target: symbol_model_ng.cpp:277:0
 * @tc.target: symbol_model_ng.cpp:277:2
 * @tc.target: symbol_model_ng.cpp:282:0
 * @tc.target: symbol_model_ng.cpp:282:2
 * @tc.target: symbol_model_ng.cpp:287:0
 * @tc.target: symbol_model_ng.cpp:287:1
 * @tc.target: symbol_model_ng.cpp:287:2
 * @tc.target: symbol_model_ng.cpp:287:3
 * @tc.target: symbol_model_ng.cpp:288:0
 * @tc.target: symbol_model_ng.cpp:288:1
 * @tc.target: symbol_model_ng.cpp:288:2
 * @tc.target: symbol_model_ng.cpp:288:3
 * @tc.target: symbol_model_ng.cpp:293:1
 * @tc.target: symbol_model_ng.cpp:293:2
 * @tc.target: symbol_model_ng.cpp:294:1
 * @tc.target: symbol_model_ng.cpp:294:2
 * @tc.target: symbol_model_ng.cpp:297:0
 * @tc.target: symbol_model_ng.cpp:297:3
 * @tc.target: symbol_model_ng.cpp:298:0
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, FnStrategyFamilyPolarityBattery001, TestSize.Level1)
{
    // S1: valid symbol node round trips
    // ===== 靶点 symbol_model_ng.cpp:277 =====
    // ===== 靶点 symbol_model_ng.cpp:282 =====
    // ===== 靶点 symbol_model_ng.cpp:287 =====
    // ===== 靶点 symbol_model_ng.cpp:288 =====
    // ===== 靶点 symbol_model_ng.cpp:293 =====
    // ===== 靶点 symbol_model_ng.cpp:294 =====
    // ===== 靶点 symbol_model_ng.cpp:297 =====
    // ===== 靶点 symbol_model_ng.cpp:298 =====
    {
        auto nodeA = MakeSymbolNode();
        ASSERT_NE(nodeA, nullptr);
        auto layoutA = nodeA->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutA, nullptr);
        SymbolModelNG::SetRenderingStrategy(AceType::RawPtr(nodeA), RENDER_STRATEGY_P);
        EXPECT_EQ(layoutA->GetSymbolRenderingStrategyValue(99u), RENDER_STRATEGY_P);
        SymbolModelNG::SetSymbolEffect(AceType::RawPtr(nodeA), EFFECT_STRATEGY_P);
        EXPECT_EQ(layoutA->GetSymbolEffectStrategyValue(99u), EFFECT_STRATEGY_P);
        SymbolModelNG::InitialSymbol(AceType::RawPtr(nodeA), POLARITY_UNICODE);
        EXPECT_TRUE(layoutA->GetSymbolSourceInfo().has_value());
        EXPECT_EQ(layoutA->GetSymbolSourceInfo().value().GetUnicode(), POLARITY_UNICODE);
        EXPECT_EQ(layoutA->GetSymbolTypeValue(SymbolType::SYSTEM), SymbolType::SYSTEM);
        auto nodeCustom = MakeSymbolNode();
        ASSERT_NE(nodeCustom, nullptr);
        auto layoutCustom = nodeCustom->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutCustom, nullptr);
        SymbolModelNG::InitialCustomSymbol(AceType::RawPtr(nodeCustom), POLARITY_UNICODE_SECOND, FONT_FAMILY_P);
        EXPECT_TRUE(layoutCustom->GetSymbolSourceInfo().has_value());
        EXPECT_EQ(layoutCustom->GetSymbolSourceInfo().value().GetUnicode(), POLARITY_UNICODE_SECOND);
        EXPECT_EQ(layoutCustom->GetSymbolTypeValue(SymbolType::SYSTEM), SymbolType::CUSTOM);
        EXPECT_TRUE(layoutCustom->GetFontFamily().has_value());
        EXPECT_EQ(layoutCustom->GetFontFamily().value(), std::vector<std::string>({ FONT_FAMILY_P }));
    }
    // S2: nullptr direct call flips null-param guard polarity
    {
        auto sentinelNode = MakeSymbolNode();
        ASSERT_NE(sentinelNode, nullptr);
        auto sentinelLayout = sentinelNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(sentinelLayout, nullptr);
        SymbolModelNG::SetRenderingStrategy(nullptr, RENDER_STRATEGY_P);
        SymbolModelNG::SetSymbolEffect(nullptr, EFFECT_STRATEGY_P);
        SymbolModelNG::InitialSymbol(nullptr, POLARITY_UNICODE);
        SymbolModelNG::InitialCustomSymbol(nullptr, POLARITY_UNICODE_SECOND, FONT_FAMILY_P);
        EXPECT_EQ(sentinelLayout->GetSymbolRenderingStrategyValue(99u), 99u);
        EXPECT_EQ(sentinelLayout->GetSymbolEffectStrategyValue(99u), 99u);
        EXPECT_FALSE(sentinelLayout->GetSymbolSourceInfo().has_value());
        EXPECT_FALSE(sentinelLayout->GetFontFamily().has_value());
    }
}

/**
 * @tc.name: FnEffectOptionsFamilyPolarityBattery001
 * @tc.desc: FN-style effect options family round trip with nullptr guard polarity
 * @tc.target: symbol_model_ng.cpp:308:0
 * @tc.target: symbol_model_ng.cpp:308:3
 * @tc.target: symbol_model_ng.cpp:309:1
 * @tc.target: symbol_model_ng.cpp:314:1
 * @tc.target: symbol_model_ng.cpp:314:2
 * @tc.target: symbol_model_ng.cpp:315:0
 * @tc.target: symbol_model_ng.cpp:324:0
 * @tc.target: symbol_model_ng.cpp:324:1
 * @tc.target: symbol_model_ng.cpp:324:2
 * @tc.target: symbol_model_ng.cpp:324:3
 * @tc.target: symbol_model_ng.cpp:325:0
 * @tc.target: symbol_model_ng.cpp:325:1
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, FnEffectOptionsFamilyPolarityBattery001, TestSize.Level1)
{
    // S1: valid symbol node round trips across PULSE, HIERARCHICAL fill styles and SCALE
    // ===== 靶点 symbol_model_ng.cpp:308 =====
    // ===== 靶点 symbol_model_ng.cpp:309 =====
    // ===== 靶点 symbol_model_ng.cpp:314 =====
    // ===== 靶点 symbol_model_ng.cpp:315 =====
    {
        auto nodeA = MakeSymbolNode();
        ASSERT_NE(nodeA, nullptr);
        auto layoutA = nodeA->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutA, nullptr);
        SymbolEffectOptions pulseP(SymbolEffectType::PULSE);
        pulseP.SetIsActive(true);
        SymbolModelNG::SetSymbolEffectOptions(AceType::RawPtr(nodeA), pulseP);
        EXPECT_TRUE(layoutA->GetSymbolEffectOptions().has_value());
        EXPECT_EQ(layoutA->GetSymbolEffectOptions().value().GetEffectType(), SymbolEffectType::PULSE);
        EXPECT_TRUE(layoutA->GetIsLoopAnimation());
        SymbolEffectOptions hierarchicalP(SymbolEffectType::HIERARCHICAL, FillStyle::ITERATIVE);
        hierarchicalP.SetIsTxtActive(true);
        SymbolModelNG::SetSymbolEffectOptions(AceType::RawPtr(nodeA), hierarchicalP);
        SymbolEffectOptions scaleP(SymbolEffectType::SCALE);
        SymbolModelNG::SetSymbolEffectOptions(AceType::RawPtr(nodeA), scaleP);
        EXPECT_FALSE(layoutA->GetIsLoopAnimation());
        // ===== 靶点 symbol_model_ng.cpp:324 =====
        // ===== 靶点 symbol_model_ng.cpp:325 =====
        SymbolModelNG::SetSymbolEffect(AceType::RawPtr(nodeA), scaleP);
        EXPECT_TRUE(layoutA->GetSymbolEffectOptions().has_value());
        EXPECT_EQ(layoutA->GetSymbolEffectOptions().value().GetEffectType(), SymbolEffectType::SCALE);
    }
    // S2: nullptr direct call flips null-param guard polarity
    {
        auto sentinelNode = MakeSymbolNode();
        ASSERT_NE(sentinelNode, nullptr);
        auto sentinelLayout = sentinelNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(sentinelLayout, nullptr);
        SymbolEffectOptions optsP(SymbolEffectType::SCALE);
        SymbolModelNG::SetSymbolEffectOptions(nullptr, optsP);
        SymbolModelNG::SetSymbolEffect(nullptr, optsP);
        EXPECT_FALSE(sentinelLayout->GetSymbolEffectOptions().has_value());
        EXPECT_FALSE(sentinelLayout->GetIsLoopAnimation());
    }
}

/**
 * @tc.name: FnScaleShadowPolarityBattery001
 * @tc.desc: FN-style scale and shadow family round trip with nullptr guard polarity
 * @tc.target: symbol_model_ng.cpp:340:0
 * @tc.target: symbol_model_ng.cpp:340:1
 * @tc.target: symbol_model_ng.cpp:340:2
 * @tc.target: symbol_model_ng.cpp:340:3
 * @tc.target: symbol_model_ng.cpp:345:0
 * @tc.target: symbol_model_ng.cpp:345:1
 * @tc.target: symbol_model_ng.cpp:345:2
 * @tc.target: symbol_model_ng.cpp:345:3
 * @tc.target: symbol_model_ng.cpp:375:0
 * @tc.target: symbol_model_ng.cpp:375:2
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, FnScaleShadowPolarityBattery001, TestSize.Level1)
{
    // S1: valid symbol node round trips
    // ===== 靶点 symbol_model_ng.cpp:340 =====
    // ===== 靶点 symbol_model_ng.cpp:345 =====
    // ===== 靶点 symbol_model_ng.cpp:375 =====
    {
        auto nodeA = MakeSymbolNode();
        ASSERT_NE(nodeA, nullptr);
        auto layoutA = nodeA->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutA, nullptr);
        SymbolModelNG::SetMinFontScale(AceType::RawPtr(nodeA), MIN_SCALE_P);
        SymbolModelNG::SetMinFontScale(AceType::RawPtr(nodeA), MIN_SCALE_P);
        EXPECT_FLOAT_EQ(layoutA->GetMinFontScaleValue(-1.0f), MIN_SCALE_P);
        SymbolModelNG::SetMaxFontScale(AceType::RawPtr(nodeA), MAX_SCALE_P);
        EXPECT_FLOAT_EQ(layoutA->GetMaxFontScaleValue(-1.0f), MAX_SCALE_P);
        SymbolShadow shadowP;
        shadowP.radius = 8.0f;
        SymbolModelNG::SetSymbolShadow(AceType::RawPtr(nodeA), shadowP);
        EXPECT_TRUE(layoutA->HasSymbolShadow());
        EXPECT_FLOAT_EQ(layoutA->GetSymbolShadow().value().radius, 8.0f);
    }
    // S2: nullptr direct call flips null-param guard polarity
    {
        auto sentinelNode = MakeSymbolNode();
        ASSERT_NE(sentinelNode, nullptr);
        auto sentinelLayout = sentinelNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(sentinelLayout, nullptr);
        SymbolShadow shadowP;
        SymbolModelNG::SetMinFontScale(nullptr, MIN_SCALE_P);
        SymbolModelNG::SetMaxFontScale(nullptr, MAX_SCALE_P);
        SymbolModelNG::SetSymbolShadow(nullptr, shadowP);
        EXPECT_FLOAT_EQ(sentinelLayout->GetMinFontScaleValue(-1.0f), -1.0f);
        EXPECT_FLOAT_EQ(sentinelLayout->GetMaxFontScaleValue(-1.0f), -1.0f);
        EXPECT_FALSE(sentinelLayout->HasSymbolShadow());
    }
}

/**
 * @tc.name: FnShaderFamilyPolarityBattery001
 * @tc.desc: FN-style shader family round trip with nullptr guard polarity
 * @tc.target: symbol_model_ng.cpp:405:0
 * @tc.target: symbol_model_ng.cpp:405:1
 * @tc.target: symbol_model_ng.cpp:405:2
 * @tc.target: symbol_model_ng.cpp:405:3
 * @tc.target: symbol_model_ng.cpp:415:0
 * @tc.target: symbol_model_ng.cpp:415:1
 * @tc.target: symbol_model_ng.cpp:415:2
 * @tc.target: symbol_model_ng.cpp:415:3
 * @tc.target: symbol_model_ng.cpp:415:4
 * @tc.target: symbol_model_ng.cpp:415:5
 * @tc.target: symbol_model_ng.cpp:415:6
 * @tc.type: FUNC
 */
HWTEST_F(SymbolModelPolarityBatteryTestNg, FnShaderFamilyPolarityBattery001, TestSize.Level1)
{
    // S1: valid symbol node round trips
    // ===== 靶点 symbol_model_ng.cpp:405 =====
    // ===== 靶点 symbol_model_ng.cpp:415 =====
    {
        SymbolGradient gradientA;
        gradientA.type = SymbolGradientType::COLOR_SHADER;
        gradientA.symbolColor = { Color::FromRGB(120, 90, 200) };
        std::vector<SymbolGradient> shaderA = { gradientA };
        auto nodeA = MakeSymbolNode();
        ASSERT_NE(nodeA, nullptr);
        auto layoutA = nodeA->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(layoutA, nullptr);
        SymbolModelNG::SetShaderStyle(AceType::RawPtr(nodeA), shaderA);
        SymbolModelNG::SetShaderStyle(AceType::RawPtr(nodeA), shaderA);
        EXPECT_TRUE(layoutA->GetShaderStyle().has_value());
        EXPECT_EQ(layoutA->GetShaderStyle().value(), shaderA);
        SymbolModelNG::ResetShaderStyle(AceType::RawPtr(nodeA));
        SymbolModelNG::ResetShaderStyle(AceType::RawPtr(nodeA));
        EXPECT_FALSE(layoutA->GetShaderStyle().has_value());
    }
    // S2: nullptr direct call flips null-param guard polarity
    {
        SymbolGradient gradientB;
        gradientB.type = SymbolGradientType::LINEAR_GRADIENT;
        gradientB.symbolColor = { Color::FromRGB(90, 200, 120) };
        std::vector<SymbolGradient> shaderB = { gradientB };
        auto sentinelNode = MakeSymbolNode();
        ASSERT_NE(sentinelNode, nullptr);
        auto sentinelLayout = sentinelNode->GetLayoutProperty<TextLayoutProperty>();
        ASSERT_NE(sentinelLayout, nullptr);
        SymbolModelNG::SetShaderStyle(nullptr, shaderB);
        SymbolModelNG::ResetShaderStyle(nullptr);
        EXPECT_FALSE(sentinelLayout->GetShaderStyle().has_value());
    }
}

} // namespace OHOS::Ace::NG
