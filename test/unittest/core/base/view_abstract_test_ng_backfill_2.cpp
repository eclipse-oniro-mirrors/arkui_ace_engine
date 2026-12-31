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

#include "test/unittest/core/base/view_abstract_test_ng.h"

#include "core/common/event_manager.h"
#include "core/common/resource/resource_parse_utils.h"
#include "core/components/common/properties/border_image.h"
#include "core/components/select/select_theme.h"
#include "core/components_ng/animation/geometry_transition.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/menu/menu_item/menu_item_model_ng.h"
#include "core/components_ng/pattern/stage/stage_pattern.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {

/**
 * @tc.name: ViewAbstractTestNg0045
 * @tc.desc: Verify view abstract test ng 0045 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0045, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0045 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    CHECK_NULL_VOID(frameNode);
    auto pattern = frameNode->GetPattern<Pattern>();
    CHECK_NULL_VOID(pattern);
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>("", "", -1);
    auto&& updateFunc = [weak = AceType::WeakClaim(frameNode)](const RefPtr<ResourceObject>& resObj) {};
    updateFunc(resObj);
    pattern->AddResObj("foregroundColor", resObj, std::move(updateFunc));
    std::string foregroundColor = pattern->GetResCacheMapByKey("foregroundColor");
    EXPECT_EQ(foregroundColor, "");
}

/**
 * @tc.name: ViewAbstractTestNg0046
 * @tc.desc: Verify view abstract test ng 0046 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0046, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0046 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    Color p3Red;
    p3Red.SetValue(0xffff0000);
    p3Red.SetColorSpace(ColorSpace::DISPLAY_P3);
    ViewAbstract::SetBackgroundColor(AceType::RawPtr(FRAME_NODE_REGISTER), p3Red);
    Color result = ViewAbstract::GetBackgroundColor(AceType::RawPtr(FRAME_NODE_REGISTER));
    EXPECT_EQ(result.GetColorSpace(), p3Red.GetColorSpace());
}

/**
 * @tc.name: ViewAbstractTestNg0047
 * @tc.desc: Verify view abstract test ng 0047 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0047, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0047 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    Color p3Red;
    p3Red.SetValue(0xffff0000);
    p3Red.SetColorSpace(ColorSpace::DISPLAY_P3);
    Color p3Green;
    p3Green.SetValue(0xff00ff00);
    p3Green.SetColorSpace(ColorSpace::DISPLAY_P3);
    Color p3Blue;
    p3Blue.SetValue(0xff0000ff);
    p3Blue.SetColorSpace(ColorSpace::DISPLAY_P3);
    GradientColor gradientColor;
    Gradient gradient;
    gradientColor.SetColor(p3Red);
    gradient.AddColor(gradientColor);
    gradientColor.SetColor(p3Green);
    gradient.AddColor(gradientColor);
    gradientColor.SetColor(p3Blue);
    gradient.AddColor(gradientColor);
    ViewAbstract::SetSweepGradient(AceType::RawPtr(FRAME_NODE_REGISTER), gradient);
    Gradient result = ViewAbstract::GetSweepGradient(AceType::RawPtr(FRAME_NODE_REGISTER));
    EXPECT_EQ(result.GetColors().front().GetColor().GetColorSpace(), p3Red.GetColorSpace());
    EXPECT_EQ(result.GetColors().back().GetColor().GetColorSpace(), p3Blue.GetColorSpace());
}

/**
 * @tc.name: ViewAbstractTestNg0048
 * @tc.desc: Verify view abstract test ng 0048 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0048, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0048 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);

    g_isConfigChangePerform = true;
    NG::Gradient gradient;
    ViewAbstract::SetLinearGradient(gradient);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string gradientStr = pattern->GetResCacheMapByKey("LinearGradient.gradient");
    EXPECT_EQ(gradientStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0049
 * @tc.desc: Verify view abstract test ng 0049 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0049, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0049 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    std::string foregroundColor = pattern->GetResCacheMapByKey("foregroundColor");
    EXPECT_EQ(foregroundColor, "");
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::CreateWithForegroundColorResourceObj(resObj);
    Color result;
    ResourceParseUtils::ParseResColor(resObj, result);
    foregroundColor = pattern->GetResCacheMapByKey("foregroundColor");
    EXPECT_EQ(foregroundColor, result.ColorToString());
}

/**
 * @tc.name: ViewAbstractTestNg0050
 * @tc.desc: Verify view abstract test ng 0050 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0050, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0050 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    std::string colorStr = pattern->GetResCacheMapByKey("outerBorderColorRes");
    EXPECT_EQ(colorStr, "");
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::CreateWithOuterBorderColorResourceObj(resObj);
    Color result;
    ResourceParseUtils::ParseResColor(resObj, result);
    colorStr = pattern->GetResCacheMapByKey("outerBorderColorRes");
    EXPECT_EQ(colorStr, result.ColorToString());
}

/**
 * @tc.name: ViewAbstractTestNg0051
 * @tc.desc: Verify view abstract test ng 0051 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0051, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0051 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    std::string radiusStr = pattern->GetResCacheMapByKey("outerBorderRadiusRes");
    EXPECT_EQ(radiusStr, "");
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::CreateWithOuterBorderRadiusResourceObj(resObj);
    CalcDimension result;
    ResourceParseUtils::ParseResDimensionVp(resObj, result);
    radiusStr = pattern->GetResCacheMapByKey("outerBorderRadiusRes");
    EXPECT_EQ(radiusStr, result.ToString());
}

/**
 * @tc.name: ViewAbstractTestNg0052
 * @tc.desc: Verify view abstract test ng 0052 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0052, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0052 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    std::string colorStr = pattern->GetResCacheMapByKey("LightColorRes");
    EXPECT_EQ(colorStr, "");
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::CreateWithLightColorResourceObj(resObj);
    Color result;
    ResourceParseUtils::ParseResColor(resObj, result);
    colorStr = pattern->GetResCacheMapByKey("LightColorRes");
    EXPECT_EQ(colorStr, result.ColorToString());
}

/**
 * @tc.name: ViewAbstractTestNg0053
 * @tc.desc: Verify view abstract test ng 0053 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0053, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0053 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    std::string widthStr = pattern->GetResCacheMapByKey("outerBorderWidthRes");
    EXPECT_EQ(widthStr, "");
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::CreateWithOuterBorderWidthResourceObj(resObj);
    CalcDimension result;
    ResourceParseUtils::ParseResDimensionVp(resObj, result);
    widthStr = pattern->GetResCacheMapByKey("outerBorderWidthRes");
    EXPECT_EQ(widthStr, result.ToString());
}

/**
 * @tc.name: ViewAbstractTestNg0054
 * @tc.desc: Verify view abstract test ng 0054 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0054, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0054 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    std::string colorStr = pattern->GetResCacheMapByKey("viewAbstract.colorBlend");
    EXPECT_EQ(colorStr, "");
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::CreateWithColorBlendResourceObj(resObj);
    Color result;
    ResourceParseUtils::ParseResColor(resObj, result);
    colorStr = pattern->GetResCacheMapByKey("viewAbstract.colorBlend");
    EXPECT_EQ(colorStr, result.ToString());
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
}

/**
 * @tc.name: ViewAbstractTestNg0055
 * @tc.desc: Verify view abstract test ng 0055 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0055, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0055 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    std::string opacityStr = pattern->GetResCacheMapByKey("viewAbstract.opacity");
    EXPECT_EQ(opacityStr, "");
    std::string bundleName = "app.float.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    g_isConfigChangePerform = true;
    ViewAbstract::CreateWithOpacityResourceObj(resObj);
    double result;
    ResourceParseUtils::ParseResDouble(resObj, result);
    opacityStr = pattern->GetResCacheMapByKey("viewAbstract.opacity");
    EXPECT_EQ(opacityStr, std::to_string(result));
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
}

/**
 * @tc.name: ViewAbstractTestNg0056
 * @tc.desc: Verify view abstract test ng 0056 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0056, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0056 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);

    g_isConfigChangePerform = true;
    NG::Gradient gradient;
    gradient.CreateGradientWithType(NG::GradientType::SWEEP);
    ViewAbstract::SetSweepGradient(gradient);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string gradientStr = pattern->GetResCacheMapByKey("SweepGradient.gradient");
    EXPECT_EQ(gradientStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0057
 * @tc.desc: Verify view abstract test ng 0057 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0057, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0057 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);

    g_isConfigChangePerform = true;
    NG::Gradient gradient;
    gradient.CreateGradientWithType(NG::GradientType::RADIAL);
    ViewAbstract::SetRadialGradient(gradient);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string gradientStr = pattern->GetResCacheMapByKey("RadialGradient.gradient");
    EXPECT_EQ(gradientStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0058
 * @tc.desc: Verify view abstract test ng 0058 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0058, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0058 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);

    g_isConfigChangePerform = true;
    ViewAbstract::SetClipEdge(frameNode, true);
    auto basicShape = AceType::MakeRefPtr<BasicShape>(BasicShapeType::CIRCLE);
    ViewAbstract::SetClipShape(basicShape);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string shapeStr = pattern->GetResCacheMapByKey("clipShape");
    EXPECT_EQ(shapeStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0059
 * @tc.desc: Verify view abstract test ng 0059 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0059, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0059 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    BlurStyleOption blurStyleOption;
    blurStyleOption.blurStyle = BlurStyle::NO_MATERIAL;
    blurStyleOption.colorMode = ThemeColorMode::SYSTEM;
    blurStyleOption.adaptiveColor = AdaptiveColor::DEFAULT;
    blurStyleOption.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    g_isConfigChangePerform = true;
    ViewAbstract::SetBackgroundBlurStyle(blurStyleOption);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;

    std::string blurStyleStr = pattern->GetResCacheMapByKey("backgroundBlurStyle.backgroundBlurStyleOptions");
    EXPECT_EQ(blurStyleStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0060
 * @tc.desc: Verify view abstract test ng 0060 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0060, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0060 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    EffectOption option;
    Color color = Color::TRANSPARENT;
    option.color = color;
    option.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    g_isConfigChangePerform = true;
    ViewAbstract::SetBackgroundEffect(option);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string effectStr = pattern->GetResCacheMapByKey("backgroundEffect");
    EXPECT_EQ(effectStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0061
 * @tc.desc: Verify view abstract test ng 0061 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0061, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0061 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = true;
    PixStretchEffectOption option;
    option.ResetValue();
    ViewAbstract::SetPixelStretchEffect(option);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string effectStr = pattern->GetResCacheMapByKey("pixelStretchEffect");
    EXPECT_EQ(effectStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0062
 * @tc.desc: Verify view abstract test ng 0062 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0062, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0062 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = true;
    NG::BorderRadiusProperty borderRadius;
    borderRadius.multiValued = true;
    ViewAbstract::SetOuterBorderRadius(borderRadius);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string borderRadiusStr = pattern->GetResCacheMapByKey("outerBorderRadius");
    EXPECT_EQ(borderRadiusStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0063
 * @tc.desc: Verify view abstract test ng 0063 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0063, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0063 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = true;
    BorderColorProperty borderColor;
    ViewAbstract::SetOuterBorderColor(borderColor);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string borderColorStr = pattern->GetResCacheMapByKey("outerBorderColor");
    EXPECT_EQ(borderColorStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0064
 * @tc.desc: Verify view abstract test ng 0064 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0064, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0064 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = true;
    BorderWidthProperty borderWidth;
    ViewAbstract::SetOuterBorderWidth(borderWidth);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string borderWidthStr = pattern->GetResCacheMapByKey("outerBorderWidth");
    EXPECT_EQ(borderWidthStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0065
 * @tc.desc: Verify view abstract test ng 0065 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0065, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0065 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = true;
    RefPtr<BasicShape> basicShape = AceType::MakeRefPtr<BasicShape>(BasicShapeType::CIRCLE);
    RefPtr<NG::ProgressMaskProperty> progressMaskProperty = AceType::MakeRefPtr<NG::ProgressMaskProperty>();
    progressMaskProperty->SetMaxValue(200.0f);
    progressMaskProperty->SetColor(Color(0xffff0000));
    progressMaskProperty->SetValue(1.0f);
    auto target = frameNode->GetRenderContext();
    ASSERT_NE(target, nullptr);
    target->UpdateClipMask(basicShape);
    ViewAbstract::SetProgressMask(progressMaskProperty);

    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string maskShape = pattern->GetResCacheMapByKey("ProgressMask");
    EXPECT_EQ(maskShape, "");
}

/**
 * @tc.name: ViewAbstractTestNg0066
 * @tc.desc: Verify view abstract test ng 0066 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0066, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0066 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    NG::TranslateOptions option;
    CalcDimension dimPositionX(30, DimensionUnit::VP);
    CalcDimension dimPositionY(20, DimensionUnit::VP);
    CalcDimension dimPositionZ(10, DimensionUnit::VP);
    option.x = dimPositionX;
    option.y = dimPositionY;
    option.z = dimPositionZ;
    g_isConfigChangePerform = true;
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    CHECK_NULL_VOID(frameNode);
    auto pattern = frameNode->GetPattern<Pattern>();
    CHECK_NULL_VOID(pattern);

    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    ViewAbstract::SetLightPosition(option);
    bool result = ViewStackProcessor::GetInstance()->IsCurrentVisualStateProcess();
    EXPECT_TRUE(result);

    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    std::string lightSource = pattern->GetResCacheMapByKey("pointLight.LightSource");
    EXPECT_EQ(lightSource, "");

    auto state = static_cast<VisualState>(INDEX);
    ViewStackProcessor::GetInstance()->SetVisualState(state);
    ViewStackProcessor::GetInstance()->ClearStack();
    ViewAbstract::SetLightPosition(option);
    g_isConfigChangePerform = false;
    result = ViewStackProcessor::GetInstance()->IsCurrentVisualStateProcess();
    EXPECT_FALSE(result);
}

/**
 * @tc.name: ViewAbstractTestNg0067
 * @tc.desc: Verify view abstract test ng 0067 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0067, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0067 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = true;
    Shadow shadow;
    ViewAbstract::SetBackShadow(shadow);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string shadowStr = pattern->GetResCacheMapByKey("shadow");
    EXPECT_EQ(shadowStr, "");
}

/**
 * @tc.name: ViewAbstractTestNg0068
 * @tc.desc: Verify view abstract test ng 0068 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0068, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0068 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    RefPtr<BasicShape> basicShape = AceType::MakeRefPtr<BasicShape>(BasicShapeType::CIRCLE);
    RefPtr<NG::ProgressMaskProperty> progressMaskProperty = AceType::MakeRefPtr<NG::ProgressMaskProperty>();
    progressMaskProperty->SetMaxValue(200.0f);
    progressMaskProperty->SetColor(Color(0xffff0000));
    progressMaskProperty->SetValue(1.0f);
    auto target = frameNode->GetRenderContext();
    ASSERT_NE(target, nullptr);
    ViewAbstract::SetProgressMask(frameNode, progressMaskProperty);
    g_isConfigChangePerform = true;

    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    ViewAbstract::SetMask(basicShape);
    bool result = ViewStackProcessor::GetInstance()->IsCurrentVisualStateProcess();
    EXPECT_TRUE(result);

    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    std::string maskShape = pattern->GetResCacheMapByKey("maskShape");
    EXPECT_EQ(maskShape, "");
}

/**
 * @tc.name: ViewAbstractTest069
 * @tc.desc: Verify view abstract test 069 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest069, TestSize.Level1)
{
    /**
     * @tc.steps: step1.Using static methods to set component properties
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);

    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::SetWidth(resObj);
    ViewAbstract::SetHeight(resObj);
    ViewAbstract::SetMinWidth(resObj);
    ViewAbstract::SetMinHeight(resObj);
    ViewAbstract::SetMaxWidth(resObj);
    ViewAbstract::SetMaxHeight(resObj);
    pattern->OnColorModeChange(1);
    ViewAbstract::ResetAspectRatio();
    ViewAbstract::SetDrawModifier(nullptr);

    /**
     * @tc.expected: Successfully set various properties of the top node on the stack
     */
    CalcDimension result;
    ResourceParseUtils::ParseResDimensionVpNG(resObj, result);
    EXPECT_EQ(pattern->GetResCacheMapByKey("width"), result.ToString());
    EXPECT_EQ(pattern->GetResCacheMapByKey("height"), result.ToString());
    EXPECT_EQ(pattern->GetResCacheMapByKey("constraintSize.minWidth"), result.ToString());
    EXPECT_EQ(pattern->GetResCacheMapByKey("constraintSize.minHeight"), result.ToString());
    EXPECT_EQ(pattern->GetResCacheMapByKey("constraintSize.maxWidth"), result.ToString());
    EXPECT_EQ(pattern->GetResCacheMapByKey("constraintSize.maxHeight"), result.ToString());
    pattern->RemoveResObj("width");
    pattern->RemoveResObj("height");
    pattern->RemoveResObj("constraintSize.minWidth");
    pattern->RemoveResObj("constraintSize.minHeight");
    pattern->RemoveResObj("constraintSize.maxWidth");
    pattern->RemoveResObj("constraintSize.maxHeight");
}

/**
 * @tc.name: ViewAbstractTest070
 * @tc.desc: Verify view abstract test 070 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest070, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 070 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::SetPadding(resObj);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    EXPECT_EQ(pattern->GetResCacheMapByKey("padding"), "0.00px");
    pattern->RemoveResObj("padding");
    NG::PaddingProperty paddings;
    auto updateFunc = [](const RefPtr<ResourceObject>& resObj, NG::PaddingProperty& paddings) {
        paddings.bottom = NG::CalcLength(BOTTOM);
    };
    paddings.AddResource("bottom", resObj, std::move(updateFunc));
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetPadding(paddings);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    pattern->RemoveResObj("padding");
    auto layoutProperty = frameNode->GetLayoutProperty<LayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto& padding = layoutProperty->GetPaddingProperty();
    ASSERT_NE(padding, nullptr);
    EXPECT_EQ(padding->bottom, NG::CalcLength(BOTTOM));
}

/**
 * @tc.name: ViewAbstractTest071
 * @tc.desc: Verify view abstract test 071 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest071, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 071 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::SetMargin(resObj);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    EXPECT_EQ(pattern->GetResCacheMapByKey("margin"), "0.00px");
    pattern->RemoveResObj("margin");
    NG::MarginProperty margins;
    auto updateFunc = [](const RefPtr<ResourceObject>& resObj, NG::MarginProperty& margins) {
        margins.bottom = NG::CalcLength(BOTTOM);
    };
    margins.AddResource("margin.bottom", resObj, std::move(updateFunc));
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetMargin(margins);
    pattern->OnColorModeChange((uint32_t)ColorMode::DARK);
    g_isConfigChangePerform = false;
    pattern->RemoveResObj("margin");
    auto layoutProperty = frameNode->GetLayoutProperty<LayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto& margin = layoutProperty->GetMarginProperty();
    ASSERT_NE(margin, nullptr);
    EXPECT_EQ(margin->bottom, NG::CalcLength(BOTTOM));
}

/**
 * @tc.name: ViewAbstractTest072
 * @tc.desc: Verify view abstract test 072 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest072, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 072 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::SetBorderRadius(resObj);
    pattern->OnColorModeChange(1);
    EXPECT_EQ(pattern->GetResCacheMapByKey("borderRadius"), "0.00px");
    pattern->RemoveResObj("borderRadius");
    NG::BorderRadiusProperty borderRadius;
    auto updateFunc = [](const RefPtr<ResourceObject>& resObj, NG::BorderRadiusProperty& borderRadius) {
        borderRadius.radiusBottomLeft = BOTTOM;
    };
    borderRadius.AddResource("borderRadius.radiusBottomLeft", resObj, std::move(updateFunc));
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetBorderRadius(borderRadius);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;
    pattern->RemoveResObj("borderRadius");
    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    Dimension defaultDimension(0);
    BorderRadiusProperty defaultBorderRadius = { defaultDimension, defaultDimension, defaultDimension,
        defaultDimension };
    auto borderRadiusValue = context->GetBorderRadiusValue(defaultBorderRadius);
    EXPECT_EQ(borderRadiusValue.radiusBottomLeft, BOTTOM);
}

/**
 * @tc.name: ViewAbstractTest073
 * @tc.desc: Verify view abstract test 073 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest073, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 073 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::SetBorderColor(resObj);
    pattern->OnColorModeChange(1);
    EXPECT_EQ(pattern->GetResCacheMapByKey("borderColor"), "#FF000000");
    pattern->RemoveResObj("borderColor");
    NG::BorderColorProperty borderColor;
    auto updateFunc = [](const RefPtr<ResourceObject>& resObj, NG::BorderColorProperty& borderColor) {
        borderColor.bottomColor = BLUE;
    };
    borderColor.AddResource("borderColor.bottomColor", resObj, std::move(updateFunc));
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetBorderColor(borderColor);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;
    pattern->RemoveResObj("borderColor");
    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    Color defaultColor(0xff000000);
    BorderColorProperty defaultBorderColor = { defaultColor, defaultColor, defaultColor, defaultColor, std::nullopt,
        std::nullopt };
    auto borderColorValue = context->GetBorderColorValue(defaultBorderColor);
    EXPECT_EQ(borderColorValue.bottomColor, BLUE);
}

/**
 * @tc.name: ViewAbstractTest074
 * @tc.desc: Verify view abstract test 074 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest074, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 074 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::SetBorderWidth(resObj);
    pattern->OnColorModeChange(1);
    EXPECT_EQ(pattern->GetResCacheMapByKey("borderWidth"), "0.00px");
    pattern->RemoveResObj("borderWidth");
    NG::BorderWidthProperty borderWidth;
    auto updateFunc = [](const RefPtr<ResourceObject>& resObj, NG::BorderWidthProperty& borderWidth) {
        borderWidth.bottomDimen = BOTTOM;
    };
    borderWidth.AddResource("borderWidth.bottomDimen", resObj, std::move(updateFunc));
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetBorderWidth(borderWidth);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;
    pattern->RemoveResObj("borderWidth");

    auto layoutProperty = frameNode->GetLayoutProperty<LayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto& layoutBorderWidth = layoutProperty->GetBorderWidthProperty();
    ASSERT_NE(layoutBorderWidth, nullptr);
    EXPECT_EQ(layoutBorderWidth->bottomDimen, BOTTOM);

    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    Dimension defaultDimension(0);
    BorderWidthProperty defaultBorderWidth = { defaultDimension, defaultDimension, defaultDimension, defaultDimension };
    auto contextBorderWidth = context->GetBorderWidthValue(defaultBorderWidth);
    EXPECT_EQ(contextBorderWidth.bottomDimen, BOTTOM);
}

/**
 * @tc.name: ViewAbstractTest075
 * @tc.desc: Verify view abstract test 075 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest075, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 075 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    NG::BorderWidthProperty borderWidth;
    auto updateFunc = [](const RefPtr<ResourceObject>& resObj, NG::BorderWidthProperty& borderWidth) {
        borderWidth.bottomDimen = BOTTOM;
    };
    borderWidth.AddResource("borderWidth.bottomDimen", resObj, std::move(updateFunc));
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetDashGap(borderWidth);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;
    pattern->RemoveResObj("borderWidth");

    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    Dimension defaultDimension(0);
    BorderWidthProperty defaultBorderWidth = { defaultDimension, defaultDimension, defaultDimension, defaultDimension };
    auto contextBorderWidth = context->GetDashGapValue(defaultBorderWidth);
    EXPECT_EQ(contextBorderWidth.bottomDimen, BOTTOM);
}

/**
 * @tc.name: ViewAbstractTest076
 * @tc.desc: Verify view abstract test 076 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest076, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 076 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    NG::BorderWidthProperty borderWidth;
    borderWidth.bottomDimen = BOTTOM;
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetDashWidth(borderWidth);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;

    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    Dimension defaultDimension(0);
    BorderWidthProperty defaultBorderWidth = { defaultDimension, defaultDimension, defaultDimension, defaultDimension };
    auto contextBorderWidth = context->GetDashWidthValue(defaultBorderWidth);
    EXPECT_EQ(contextBorderWidth.bottomDimen, BOTTOM);
}

/**
 * @tc.name: ViewAbstractTest077
 * @tc.desc: Verify view abstract test 077 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest077, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 077 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::SetPosition(ZERO, ZERO, resObj, resObj);
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetPosition(ZERO, ZERO, resObj, resObj);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;

    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    OffsetT<Dimension> defaultDimension = { WIDTH, HEIGHT };
    auto positionValue = context->GetPositionValue(OffsetT<Dimension>(defaultDimension));
    EXPECT_EQ(positionValue.GetX(), ZERO);
    EXPECT_EQ(positionValue.GetY(), ZERO);
}

/**
 * @tc.name: ViewAbstractTest078
 * @tc.desc: Verify view abstract test 078 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest078, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 078 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::SetOffset(ZERO, ZERO, resObj, resObj);
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetOffset(ZERO, ZERO, resObj, resObj);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;

    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    OffsetT<Dimension> defaultDimension = { WIDTH, HEIGHT };
    auto offsetValue = context->GetOffsetValue(OffsetT<Dimension>(defaultDimension));
    EXPECT_EQ(offsetValue.GetX(), ZERO);
    EXPECT_EQ(offsetValue.GetY(), ZERO);
}

/**
 * @tc.name: ViewAbstractTest079
 * @tc.desc: Verify view abstract test 079 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest079, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 079 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    ViewAbstract::MarkAnchor(ZERO, ZERO, resObj, resObj);
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::MarkAnchor(ZERO, ZERO, resObj, resObj);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;

    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    OffsetT<Dimension> defaultDimension = { WIDTH, HEIGHT };
    auto anchorValue = context->GetAnchorValue(OffsetT<Dimension>(defaultDimension));
    EXPECT_EQ(anchorValue.GetX(), ZERO);
    EXPECT_EQ(anchorValue.GetY(), ZERO);
}

/**
 * @tc.name: ViewAbstractTest080
 * @tc.desc: Verify view abstract test 080 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest080, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 080 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    NG::PaddingProperty paddings;
    auto updateFunc = [](const RefPtr<ResourceObject>& resObj, NG::PaddingProperty& paddings) {
        paddings.bottom = NG::CalcLength(BOTTOM);
    };
    paddings.AddResource("paddings.bottom", resObj, std::move(updateFunc));
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetSafeAreaPadding(paddings);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;
    pattern->RemoveResObj("paddings");

    auto layoutProperty = frameNode->GetLayoutProperty<LayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto& safeAreaPaddingProperty = layoutProperty->GetSafeAreaPaddingProperty();
    ASSERT_NE(safeAreaPaddingProperty, nullptr);
    EXPECT_EQ(safeAreaPaddingProperty->bottom, NG::CalcLength(BOTTOM));
}

/**
 * @tc.name: ViewAbstractTest081
 * @tc.desc: Verify view abstract test 081 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest081, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 081 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    EdgesParam edgesParam;
    edgesParam.bottom = BOTTOM;

    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetPositionEdges(edgesParam);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;
    pattern->RemoveResObj("edgesParam");

    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    Dimension defaultDimension(0);
    EdgesParam defaultEdgesParam = { defaultDimension, defaultDimension, defaultDimension, defaultDimension,
        std::nullopt, std::nullopt };
    auto positionEdges = context->GetPositionEdgesValue(defaultEdgesParam);
    EXPECT_EQ(positionEdges.bottom, BOTTOM);
}

/**
 * @tc.name: ViewAbstractTest082
 * @tc.desc: Verify view abstract test 082 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTest082, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test 082 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    EdgesParam edgesParam;
    edgesParam.bottom = BOTTOM;
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetOffsetEdges(edgesParam);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;

    auto context = frameNode->GetRenderContext();
    ASSERT_NE(context, nullptr);
    Dimension defaultDimension(0);
    EdgesParam defaultEdgesParam = { defaultDimension, defaultDimension, defaultDimension, defaultDimension,
        std::nullopt, std::nullopt };
    auto positionEdges = context->GetOffsetEdgesValue(defaultEdgesParam);
    EXPECT_EQ(positionEdges.bottom, BOTTOM);
}

/**
 * @tc.name: ViewAbstractTestNg0083
 * @tc.desc: Verify view abstract test ng 0083 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0083, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0083 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<Pattern>();
    ASSERT_NE(pattern, nullptr);
    g_isConfigChangePerform = false;
    std::string key = "clipShape";
    viewAbstractModelNG.RemoveResObj(key);
    g_isConfigChangePerform = true;
    viewAbstractModelNG.RemoveResObj(key);
    g_isConfigChangePerform = false;
    std::string maskShape = pattern->GetResCacheMapByKey("clipShape");
    EXPECT_EQ(maskShape, "");
}

/**
 * @tc.name: ViewAbstractTestNg0084
 * @tc.desc: Verify view abstract test ng 0084 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0084, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0084 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    OffsetT<Dimension> value = { ZERO, ZERO };
    ViewAbstract::SetPosition(frameNode, value, resObj, resObj);
    ViewStackProcessor::GetInstance()->visualState_ = std::nullopt;
    g_isConfigChangePerform = true;
    ViewAbstract::SetPosition(frameNode, value, resObj, resObj);
    pattern->OnColorModeChange(1);
    g_isConfigChangePerform = false;

    auto context = frameNode->GetRenderContext();
    EXPECT_NE(context, nullptr);
    OffsetT<Dimension> defaultDimension = { WIDTH, HEIGHT };
    auto positionValue = context->GetPositionValue(OffsetT<Dimension>(defaultDimension));
    EXPECT_EQ(positionValue.GetX(), ZERO);
    EXPECT_EQ(positionValue.GetY(), ZERO);
}

/**
 * @tc.name: ViewAbstractTestNg0097
 * @tc.desc: Verify view abstract test ng 0097 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0097, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Prepare the test environment and inputs.
     * @tc.steps: step2. Exercise view abstract test ng 0097 and verify the result.
     * @tc.expected: All assertions pass as expected.
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);
    auto&& updateFunc = [](const RefPtr<ResourceObject>& resObj, EdgesParam& edges) {};
    EdgesParam edgesParam;
    edgesParam.AddResource("edges.top", resObj, std::move(updateFunc));
    EXPECT_EQ(edgesParam.resMap_.empty(), false);
    ViewAbstract::SetPositionEdges(frameNode, edgesParam);
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_EQ(renderContext->HasPositionEdges(), true);
}

/**
 * @tc.name: ViewAbstractTestNg0098
 * @tc.desc: Verify view abstract test ng 0098 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0098, TestSize.Level1)
{
    /**
     * @tc.steps: step1.Using static methods to set component properties
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);

    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);

    pattern->AddResCache("height", "0.00auto");
    pattern->AddResCache("width", "0.00auto");
    ViewAbstract::SetWidth(resObj);
    ViewAbstract::SetHeight(resObj);

    /**
     * @tc.expected: Successfully set various properties of the top node on the stack
     */
    CalcDimension result = Dimension(0.0f, DimensionUnit::AUTO);
    ResourceParseUtils::ParseResDimensionVpNG(resObj, result);
    EXPECT_EQ(pattern->GetResCacheMapByKey("width"), result.ToString());
    EXPECT_EQ(pattern->GetResCacheMapByKey("height"), result.ToString());
    pattern->RemoveResObj("width");
    pattern->RemoveResObj("height");
}

/**
 * @tc.name: ViewAbstractTestNg0099
 * @tc.desc: Verify view abstract test ng 0099 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0099, TestSize.Level1)
{
    /**
     * @tc.steps: step1.Using static methods to set component properties
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);

    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);

    pattern->AddResCache("width", "xxxxxx");
    ViewAbstract::SetWidth(resObj);
    pattern->AddResCache("height", "xxxxxx");
    ViewAbstract::SetHeight(resObj);
    pattern->AddResCache("constraintSize.minWidth", "xxxxxx");
    ViewAbstract::SetMinWidth(resObj);
    pattern->AddResCache("constraintSize.minHeight", "xxxxxx");
    ViewAbstract::SetMinHeight(resObj);
    pattern->AddResCache("constraintSize.maxWidth", "xxxxxx");
    ViewAbstract::SetMaxWidth(resObj);
    pattern->AddResCache("constraintSize.maxHeight", "xxxxxx");
    ViewAbstract::SetMaxHeight(resObj);
    pattern->OnColorModeChange(0);

    /**
     * @tc.expected: Successfully set various properties of the top node on the stack
     */
    auto layoutProperty = frameNode->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);
    auto&& layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    CHECK_NULL_VOID(layoutConstraint);
    auto defaultValue = Dimension(0.00, DimensionUnit::PX);
    EXPECT_EQ(layoutConstraint->selfIdealSize->Height(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->selfIdealSize->Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->maxSize.value().Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->maxSize.value().Height(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->minSize.value().Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->minSize.value().Height(), NG::CalcLength(defaultValue));
    pattern->RemoveResObj("width");
    pattern->RemoveResObj("height");
    pattern->RemoveResObj("constraintSize.minWidth");
    pattern->RemoveResObj("constraintSize.minHeight");
    pattern->RemoveResObj("constraintSize.maxWidth");
    pattern->RemoveResObj("constraintSize.maxHeight");
}

/**
 * @tc.name: ViewAbstractTestNg0100
 * @tc.desc: Verify view abstract test ng 0100 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0100, TestSize.Level1)
{
    /**
     * @tc.steps: step1.Using static methods to set component properties
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);

    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);

    pattern->AddResCache("width", "xxxxxx");
    ViewAbstract::SetWidth(frameNode, resObj);
    pattern->AddResCache("height", "xxxxxx");
    ViewAbstract::SetHeight(frameNode, resObj);
    pattern->AddResCache("constraintSize.minWidth", "xxxxxx");
    ViewAbstract::SetMinWidth(frameNode, resObj);
    pattern->AddResCache("constraintSize.minHeight", "xxxxxx");
    ViewAbstract::SetMinHeight(frameNode, resObj);
    pattern->AddResCache("constraintSize.maxWidth", "xxxxxx");
    ViewAbstract::SetMaxWidth(frameNode, resObj);
    pattern->AddResCache("constraintSize.maxHeight", "xxxxxx");
    ViewAbstract::SetMaxHeight(frameNode, resObj);
    pattern->OnColorModeChange(0);

    /**
     * @tc.expected: Successfully set various properties of the top node on the stack
     */
    auto layoutProperty = frameNode->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);
    auto&& layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    CHECK_NULL_VOID(layoutConstraint);
    auto defaultValue = Dimension(0.00, DimensionUnit::PX);
    EXPECT_EQ(layoutConstraint->selfIdealSize->Height(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->selfIdealSize->Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->maxSize.value().Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->maxSize.value().Height(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->minSize.value().Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->minSize.value().Height(), NG::CalcLength(defaultValue));
    pattern->RemoveResObj("width");
    pattern->RemoveResObj("height");
    pattern->RemoveResObj("constraintSize.minWidth");
    pattern->RemoveResObj("constraintSize.minHeight");
    pattern->RemoveResObj("constraintSize.maxWidth");
    pattern->RemoveResObj("constraintSize.maxHeight");
}

/**
 * @tc.name: ViewAbstractTestNg0101
 * @tc.desc: Verify view abstract test ng 0101 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0101, TestSize.Level1)
{
    /**
     * @tc.steps: step1.Using static methods to set component properties
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);

    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);

    auto dimensionResult = Dimension(-10.0, DimensionUnit::PX);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(20);
    pattern->AddResCache("width", dimensionResult.ToString());
    ViewAbstract::SetWidth(resObj);
    pattern->AddResCache("height", dimensionResult.ToString());
    ViewAbstract::SetHeight(resObj);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(0);

    /**
     * @tc.expected: Successfully set various properties of the top node on the stack
     */
    auto layoutProperty = frameNode->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);
    auto&& layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    CHECK_NULL_VOID(layoutConstraint);
    auto defaultValue = Dimension(0.00, DimensionUnit::PX);
    EXPECT_EQ(layoutConstraint->selfIdealSize->Height(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->selfIdealSize->Width(), NG::CalcLength(defaultValue));
    pattern->RemoveResObj("width");
    pattern->RemoveResObj("height");
}

/**
 * @tc.name: ViewAbstractTestNg0102
 * @tc.desc: Verify view abstract test ng 0102 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0102, TestSize.Level1)
{
    /**
     * @tc.steps: step1.Using static methods to set component properties
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);

    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);

    auto dimensionResult = Dimension(10.0, DimensionUnit::PX);
    pattern->AddResCache("width", dimensionResult.ToString());
    pattern->AddResCache("constraintSize.minWidth", dimensionResult.ToString());
    ViewAbstract::SetMinWidth(resObj);
    pattern->AddResCache("constraintSize.minHeight", dimensionResult.ToString());
    ViewAbstract::SetMinHeight(resObj);
    pattern->AddResCache("constraintSize.maxWidth", dimensionResult.ToString());
    ViewAbstract::SetMaxWidth(resObj);
    pattern->AddResCache("constraintSize.maxHeight", dimensionResult.ToString());
    ViewAbstract::SetMaxHeight(resObj);
    pattern->OnColorModeChange(0);

    /**
     * @tc.expected: Successfully set various properties of the top node on the stack
     */
    auto layoutProperty = frameNode->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);
    auto&& layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    CHECK_NULL_VOID(layoutConstraint);
    auto defaultValue = Dimension(10.00, DimensionUnit::PX);
    EXPECT_EQ(layoutConstraint->maxSize.value().Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->maxSize.value().Height(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->minSize.value().Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->minSize.value().Height(), NG::CalcLength(defaultValue));
    pattern->RemoveResObj("constraintSize.minWidth");
    pattern->RemoveResObj("constraintSize.minHeight");
    pattern->RemoveResObj("constraintSize.maxWidth");
    pattern->RemoveResObj("constraintSize.maxHeight");
}

/**
 * @tc.name: ViewAbstractTestNg0103
 * @tc.desc: Verify view abstract test ng 0103 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0103, TestSize.Level1)
{
    /**
     * @tc.steps: step1.Using static methods to set component properties
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);

    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);

    auto dimensionResult = Dimension(-10.0, DimensionUnit::PX);
    pattern->AddResCache("constraintSize.minWidth", dimensionResult.ToString());
    ViewAbstract::SetMinWidth(frameNode, resObj);
    pattern->AddResCache("constraintSize.minHeight", dimensionResult.ToString());
    ViewAbstract::SetMinHeight(frameNode, resObj);
    pattern->AddResCache("constraintSize.maxWidth", dimensionResult.ToString());
    ViewAbstract::SetMaxWidth(frameNode, resObj);
    pattern->AddResCache("constraintSize.maxHeight", dimensionResult.ToString());
    ViewAbstract::SetMaxHeight(frameNode, resObj);
    pattern->OnColorModeChange(0);

    /**
     * @tc.expected: Successfully set various properties of the top node on the stack
     */
    auto layoutProperty = frameNode->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);
    auto&& layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    CHECK_NULL_VOID(layoutConstraint);
    auto defaultValue = Dimension(-10.00, DimensionUnit::PX);
    EXPECT_EQ(layoutConstraint->maxSize.value().Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->maxSize.value().Height(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->minSize.value().Width(), NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutConstraint->minSize.value().Height(), NG::CalcLength(defaultValue));
    pattern->RemoveResObj("constraintSize.minWidth");
    pattern->RemoveResObj("constraintSize.minHeight");
    pattern->RemoveResObj("constraintSize.maxWidth");
    pattern->RemoveResObj("constraintSize.maxHeight");
}

/**
 * @tc.name: ViewAbstractTestNg0104
 * @tc.desc: Verify view abstract test ng 0104 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0104, TestSize.Level1)
{
    /**
     * @tc.steps: step1.Using static methods to set component properties
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);

    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);

    auto dimensionResult = Dimension(10.0, DimensionUnit::PX);
    pattern->AddResCache("margin", dimensionResult.ToString());
    ViewAbstract::SetMargin(resObj);
    pattern->AddResCache("padding", dimensionResult.ToString());
    ViewAbstract::SetPadding(resObj);

    /**
     * @tc.expected: Successfully set various properties of the top node on the stack
     */
    auto layoutProperty = frameNode->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);
    auto defaultValue = Dimension(10.00, DimensionUnit::PX);
    EXPECT_EQ(layoutProperty->GetPaddingProperty()->top, NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutProperty->GetMarginProperty()->top, NG::CalcLength(defaultValue));
    pattern->RemoveResObj("margin");
    pattern->RemoveResObj("padding");
}

/**
 * @tc.name: ViewAbstractTestNg0105
 * @tc.desc: Verify view abstract test ng 0105 behavior.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractTestNg, ViewAbstractTestNg0105, TestSize.Level1)
{
    /**
     * @tc.steps: step1.Using static methods to set component properties
     */
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern();
    ASSERT_NE(pattern, nullptr);

    std::string bundleName = "com.example.test";
    std::string moduleName = "entry";
    RefPtr<ResourceObject> resObj = AceType::MakeRefPtr<ResourceObject>(bundleName, moduleName, 0);

    pattern->AddResCache("margin", "xxxxxx");
    ViewAbstract::SetMargin(resObj);
    pattern->AddResCache("padding", "xxxxxx");
    ViewAbstract::SetPadding(resObj);

    /**
     * @tc.expected: Successfully set various properties of the top node on the stack
     */
    auto layoutProperty = frameNode->GetLayoutProperty();
    CHECK_NULL_VOID(layoutProperty);
    auto defaultValue = Dimension(0.00, DimensionUnit::PX);
    EXPECT_EQ(layoutProperty->GetPaddingProperty()->top, NG::CalcLength(defaultValue));
    EXPECT_EQ(layoutProperty->GetMarginProperty()->top, NG::CalcLength(defaultValue));
    pattern->RemoveResObj("margin");
    pattern->RemoveResObj("padding");
}

} // namespace OHOS::Ace::NG
