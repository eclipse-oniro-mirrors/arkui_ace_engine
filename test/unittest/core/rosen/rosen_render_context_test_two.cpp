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

#include <memory>

#include "modifier_ng/background/rs_background_ng_shader_modifier.h"
#include "modifier_ng/rs_modifier_ng.h"
#include "render_service_client/core/ui_effect/effect/include/brightness_blender.h"
#include "render_service_client/core/ui_effect/property/include/rs_ui_shader_base.h"
#include "test/unittest/core/rosen/rosen_render_context_test.h"

#include "base/image/image_color_filter.h"
#include "core/components/common/properties/blend_mode.h"
#include "core/components_ng/pattern/stage/page_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr char VIBRANCY_TEST_NODE_TAG[] = "vibrancyNode";
constexpr int32_t VIBRANCY_TEST_NODE_ID = -1;

bool HasForegroundNGBlender(const RefPtr<RosenRenderContext>& context)
{
    if (context == nullptr) {
        return false;
    }
    auto rsNode = context->GetRSNode();
    if (rsNode == nullptr) {
        return false;
    }
    auto modifier = rsNode->GetModifierByType(Rosen::ModifierNG::RSModifierType::BLENDER);
    return modifier != nullptr && modifier->HasProperty(Rosen::ModifierNG::RSPropertyType::FOREGROUND_NG_BLENDER);
}

bool HasAdaptiveBlender(const RefPtr<RosenRenderContext>& context)
{
    if (context == nullptr) {
        return false;
    }
    auto rsNode = context->GetRSNode();
    if (rsNode == nullptr) {
        return false;
    }
    auto modifier = rsNode->GetModifierByType(Rosen::ModifierNG::RSModifierType::BLENDER);
    return modifier != nullptr &&
        modifier->HasProperty(Rosen::ModifierNG::RSPropertyType::ADAPTIVE_DARK_BLENDER) &&
        modifier->HasProperty(Rosen::ModifierNG::RSPropertyType::ADAPTIVE_LIGHT_BLENDER);
}

Rosen::Vector4f GetBackgroundPointLightPosition(const RefPtr<RosenRenderContext>& context)
{
    const Rosen::Vector4f emptyPosition(0.0f, 0.0f, 0.0f, 0.0f);
    if (context == nullptr) {
        return emptyPosition;
    }
    auto rsNode = context->GetRSNode();
    if (rsNode == nullptr) {
        return emptyPosition;
    }
    auto modifier = rsNode->GetModifierByType(Rosen::ModifierNG::RSModifierType::BACKGROUND_NG_SHADER);
    if (modifier == nullptr || !modifier->HasProperty(Rosen::ModifierNG::RSPropertyType::BACKGROUND_NG_SHADER)) {
        return emptyPosition;
    }
    auto shaderModifier = std::static_pointer_cast<Rosen::ModifierNG::RSBackgroundNGShaderModifier>(modifier);
    if (shaderModifier == nullptr) {
        return emptyPosition;
    }
    auto shader = std::static_pointer_cast<Rosen::RSNGPointLight>(shaderModifier->GetBackgroundNGShader());
    if (shader == nullptr) {
        return emptyPosition;
    }
    auto position = shader->Getter<Rosen::PointLightLightPositionTag>();
    if (position == nullptr) {
        return emptyPosition;
    }
    return position->Get();
}

std::vector<float> MakeColorMatrix(int size)
{
    std::vector<float> matrix(size);
    if (size == Ace::ImageColorFilter::COLOR_FILTER_MATRIX_SIZE) {
        matrix[0] = 1.0f;
    }
    return matrix;
}
} // namespace

/**
 * @tc.name: RosenRenderContextTestTwo001
 * @tc.desc: OnVibrancyModeUpdate(BRIGHTEN) attaches a foreground NG blender on the RS node.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        VIBRANCY_TEST_NODE_TAG, VIBRANCY_TEST_NODE_ID, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);

    context->OnVibrancyModeUpdate(VibrancyMode::BRIGHTEN);
    EXPECT_TRUE(HasForegroundNGBlender(context));
}

/**
 * @tc.name: RosenRenderContextTestTwo002
 * @tc.desc: OnVibrancyModeUpdate keeps a valid NG blender across A->B->A switches.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo002, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        VIBRANCY_TEST_NODE_TAG, VIBRANCY_TEST_NODE_ID, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);

    context->OnVibrancyModeUpdate(VibrancyMode::DARKEN);
    EXPECT_TRUE(HasForegroundNGBlender(context));
    context->OnVibrancyModeUpdate(VibrancyMode::BRIGHTEN);
    EXPECT_TRUE(HasForegroundNGBlender(context));
    context->OnVibrancyModeUpdate(VibrancyMode::DARKEN);
    EXPECT_TRUE(HasForegroundNGBlender(context));
}

/**
 * @tc.name: RosenRenderContextTestTwo003
 * @tc.desc: OnVibrancyModeUpdate(DISABLED) detaches the foreground NG blender.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo003, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        VIBRANCY_TEST_NODE_TAG, VIBRANCY_TEST_NODE_ID, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);

    context->OnVibrancyModeUpdate(VibrancyMode::DARKEN);
    EXPECT_TRUE(HasForegroundNGBlender(context));
    context->OnVibrancyModeUpdate(VibrancyMode::DISABLED);
    EXPECT_FALSE(HasForegroundNGBlender(context));
}

/**
 * @tc.name: RosenRenderContextTestTwo004
 * @tc.desc: OnVibrancyModeUpdate(AUTO) attaches adaptive blenders and still applies an NG blender.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo004, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        VIBRANCY_TEST_NODE_TAG, VIBRANCY_TEST_NODE_ID, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);

    context->OnVibrancyModeUpdate(VibrancyMode::AUTO);
    EXPECT_TRUE(HasAdaptiveBlender(context));
    EXPECT_TRUE(HasForegroundNGBlender(context));
}

/**
 * @tc.name: RosenRenderContextTestTwo005
 * @tc.desc: ClearVibrancyState resets vibrancy mode and detaches the adaptive blenders.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo005, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        VIBRANCY_TEST_NODE_TAG, VIBRANCY_TEST_NODE_ID, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);

    context->UpdateVibrancyMode(VibrancyMode::AUTO);
    ASSERT_TRUE(context->HasVibrancyMode());
    ASSERT_TRUE(HasAdaptiveBlender(context));

    context->ClearVibrancyState();
    EXPECT_FALSE(context->HasVibrancyMode());
    EXPECT_FALSE(HasAdaptiveBlender(context));
}

/**
 * @tc.name: RosenRenderContextTestTwo006
 * @tc.desc: OnBackBlendModeUpdate clears the vibrancy mode so that blend mode is not shadowed by the NG blender.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo006, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        VIBRANCY_TEST_NODE_TAG, VIBRANCY_TEST_NODE_ID, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);

    context->UpdateVibrancyMode(VibrancyMode::AUTO);
    ASSERT_TRUE(context->HasVibrancyMode());

    context->UpdateBackBlendMode(BlendMode::SATURATION);
    EXPECT_FALSE(context->HasVibrancyMode());
}

/**
 * @tc.name: RosenRenderContextTestTwo007
 * @tc.desc: An external blender (SetBlender) and VibrancyMode are mutually exclusive; the last setter wins.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo007, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        VIBRANCY_TEST_NODE_TAG, VIBRANCY_TEST_NODE_ID, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);

    context->UpdateVibrancyMode(VibrancyMode::DARKEN);
    ASSERT_TRUE(context->HasVibrancyMode());
    EXPECT_TRUE(HasForegroundNGBlender(context));

    Rosen::BrightnessBlender blender;
    context->UpdateBlender(&blender);
    EXPECT_FALSE(context->HasVibrancyMode());
    EXPECT_TRUE(HasForegroundNGBlender(context));

    context->UpdateVibrancyMode(VibrancyMode::BRIGHTEN);
    EXPECT_TRUE(context->HasVibrancyMode());
    EXPECT_TRUE(HasForegroundNGBlender(context));
}

/**
 * @tc.name: RosenRenderContextTestTwo008
 * @tc.desc: OnFrontColorFilterEffectUpdate test, different branches.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo008, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        VIBRANCY_TEST_NODE_TAG, VIBRANCY_TEST_NODE_ID, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);
    auto matrix1 = MakeColorMatrix(0);
    auto matrix2 = MakeColorMatrix(Ace::ImageColorFilter::COLOR_FILTER_MATRIX_SIZE);
    // set a matrix with incorrect size.
    context->UpdateFrontColorFilterEffect(matrix1);
    // set a matrix with correct size.
    context->UpdateFrontColorFilterEffect(matrix2);
    auto getValueOpt = context->GetFrontColorFilterEffect();
    ASSERT_TRUE(getValueOpt.has_value());
    ASSERT_EQ((*getValueOpt).size(), matrix2.size());
    EXPECT_TRUE(NearEqual((*getValueOpt)[0], matrix2[0]));
}

/**
 * @tc.name: RosenRenderContextTestTwo009
 * @tc.desc: Background point light shader can be submitted, updated and cleared.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo009, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        VIBRANCY_TEST_NODE_TAG, VIBRANCY_TEST_NODE_ID, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);

    constexpr int32_t illuminatedType = 3;
    constexpr float lightIntensity = 2.0f;
    context->SetBackgroundLightIlluminated(illuminatedType);
    context->SetBackgroundLightBorderWidth(Dimension(0.5, DimensionUnit::VP));
    context->SetBackgroundLightIntensity(lightIntensity);
    context->SetBackgroundLightPosition(TranslateOptions(
        Dimension(10.0, DimensionUnit::VP), Dimension(20.0, DimensionUnit::VP), Dimension(80.0, DimensionUnit::VP)));
    context->SetBackgroundLightColor(Color(0xFFFFFFFF));
    context->SubmitBackgroundPointLight();

    auto rsNode = context->GetRSNode();
    auto modifier = rsNode->GetModifierByType(Rosen::ModifierNG::RSModifierType::BACKGROUND_NG_SHADER);
    ASSERT_NE(modifier, nullptr);
    ASSERT_TRUE(modifier->HasProperty(Rosen::ModifierNG::RSPropertyType::BACKGROUND_NG_SHADER));
    auto shaderModifier = std::static_pointer_cast<Rosen::ModifierNG::RSBackgroundNGShaderModifier>(modifier);
    auto shader = std::static_pointer_cast<Rosen::RSNGPointLight>(shaderModifier->GetBackgroundNGShader());
    ASSERT_NE(shader, nullptr);
    EXPECT_TRUE(NearEqual(shader->Getter<Rosen::PointLightLightIntensityTag>()->Get(), lightIntensity));
    EXPECT_EQ(shader->Getter<Rosen::PointLightIlluminatedTypeTag>()->Get(), illuminatedType);

    context->ClearBackgroundPointLight();
    // Clear keeps the shader attached but zeroes its light payload so that the render service can
    // unregister the point light source / illuminated node (detaching alone does not unregister).
    auto modifierAfterClear = rsNode->GetModifierByType(Rosen::ModifierNG::RSModifierType::BACKGROUND_NG_SHADER);
    ASSERT_NE(modifierAfterClear, nullptr);
    ASSERT_TRUE(modifierAfterClear->HasProperty(Rosen::ModifierNG::RSPropertyType::BACKGROUND_NG_SHADER));
    auto shaderModifierAfterClear =
        std::static_pointer_cast<Rosen::ModifierNG::RSBackgroundNGShaderModifier>(modifierAfterClear);
    auto shaderAfterClear =
        std::static_pointer_cast<Rosen::RSNGPointLight>(shaderModifierAfterClear->GetBackgroundNGShader());
    ASSERT_NE(shaderAfterClear, nullptr);
    EXPECT_TRUE(NearEqual(shaderAfterClear->Getter<Rosen::PointLightLightIntensityTag>()->Get(), 0.0f));
    EXPECT_EQ(shaderAfterClear->Getter<Rosen::PointLightIlluminatedTypeTag>()->Get(), 0);
}

/**
 * @tc.name: RosenRenderContextTestTwo010
 * @tc.desc: SetBackgroundLightPosition covers both the percent (currently unsupported) and the
 *   non-percent branches. Percent behavior is intentionally not asserted to avoid constraining a
 *   future implementation.
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo010, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        "pointLightPositionNode", -101, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    // Only y is percent, so the second operand of the percent check is exercised; no behavior asserted.
    context->SetBackgroundLightPosition(TranslateOptions(Dimension(10.0f, DimensionUnit::PX),
        Dimension(0.25f, DimensionUnit::PERCENT), Dimension(80.0f, DimensionUnit::PX)));
    // Only x is percent, so the first operand of the percent check is exercised; no behavior asserted.
    context->SetBackgroundLightPosition(TranslateOptions(Dimension(0.5f, DimensionUnit::PERCENT),
        Dimension(20.0f, DimensionUnit::PX), Dimension(80.0f, DimensionUnit::PX)));

    context->SetBackgroundLightPosition(TranslateOptions(
        Dimension(10.0f, DimensionUnit::PX), Dimension(20.0f, DimensionUnit::PX), Dimension(30.0f, DimensionUnit::PX)));
    context->SubmitBackgroundPointLight();

    auto position = GetBackgroundPointLightPosition(context);
    EXPECT_TRUE(NearEqual(position.x_, 10.0f));
    EXPECT_TRUE(NearEqual(position.y_, 20.0f));
    EXPECT_TRUE(NearEqual(position.z_, 30.0f));
}

/**
 * @tc.name: RosenRenderContextTestTwo011
 * @tc.desc: A positive point light detaches the material background point light; clearing the point light
 *   allows the material light shader to be submitted again (AC-6.1).
 * @tc.type: FUNC
 */
HWTEST_F(RosenRenderContextTest, RosenRenderContextTestTwo011, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(
        "pointLightSuppressNode", -105, []() { return AceType::MakeRefPtr<PagePattern>(nullptr); });
    auto context = InitRosenRenderContext(frameNode);
    ASSERT_NE(context, nullptr);
    ASSERT_NE(context->GetRSNode(), nullptr);
    ASSERT_FALSE(context->GetPointLight());

    auto getBackgroundShader = [](const RefPtr<RosenRenderContext>& ctx) -> std::shared_ptr<Rosen::RSNGPointLight> {
        auto rsNode = ctx->GetRSNode();
        if (rsNode == nullptr) {
            return nullptr;
        }
        auto modifier = rsNode->GetModifierByType(Rosen::ModifierNG::RSModifierType::BACKGROUND_NG_SHADER);
        if (modifier == nullptr || !modifier->HasProperty(Rosen::ModifierNG::RSPropertyType::BACKGROUND_NG_SHADER)) {
            return nullptr;
        }
        auto shaderModifier = std::static_pointer_cast<Rosen::ModifierNG::RSBackgroundNGShaderModifier>(modifier);
        if (shaderModifier == nullptr) {
            return nullptr;
        }
        return std::static_pointer_cast<Rosen::RSNGPointLight>(shaderModifier->GetBackgroundNGShader());
    };

    // Make the material background point light active.
    context->SetBackgroundLightIlluminated(3);
    context->SetBackgroundLightIntensity(2.0f);
    context->SubmitBackgroundPointLight();
    auto shader = getBackgroundShader(context);
    ASSERT_NE(shader, nullptr);
    EXPECT_TRUE(NearEqual(shader->Getter<Rosen::PointLightLightIntensityTag>()->Get(), 2.0f));
    EXPECT_EQ(shader->Getter<Rosen::PointLightIlluminatedTypeTag>()->Get(), 3);

    // A zero point light intensity must not detach the existing material background shader.
    context->UpdateLightIntensity(0.0f);
    auto shaderAfterZero = getBackgroundShader(context);
    ASSERT_NE(shaderAfterZero, nullptr);
    EXPECT_TRUE(NearEqual(shaderAfterZero->Getter<Rosen::PointLightLightIntensityTag>()->Get(), 2.0f));
    EXPECT_EQ(shaderAfterZero->Getter<Rosen::PointLightIlluminatedTypeTag>()->Get(), 3);

    // Setting point light intensity creates the PointLight property group and triggers OnLightIntensityUpdate,
    // which must detach the active material background point light so it cannot override the point light.
    context->UpdateLightIntensity(3.0f);

    EXPECT_TRUE(context->GetPointLight());
    EXPECT_EQ(getBackgroundShader(context), nullptr);

    // Positive intensity with no cached material shader is a no-op; switching back to zero still works.
    context->UpdateLightIntensity(0.0f);
    context->UpdateLightIntensity(3.0f);
    EXPECT_EQ(getBackgroundShader(context), nullptr);

    // Once the point light is off, a new material background light shader can be submitted and restored.
    context->UpdateLightIntensity(0.0f);
    context->SetBackgroundLightIlluminated(3);
    context->SetBackgroundLightIntensity(2.0f);
    context->SubmitBackgroundPointLight();
    auto shaderAfterResume = getBackgroundShader(context);
    ASSERT_NE(shaderAfterResume, nullptr);
    EXPECT_TRUE(NearEqual(shaderAfterResume->Getter<Rosen::PointLightLightIntensityTag>()->Get(), 2.0f));
    EXPECT_EQ(shaderAfterResume->Getter<Rosen::PointLightIlluminatedTypeTag>()->Get(), 3);
}
} // namespace OHOS::Ace::NG
