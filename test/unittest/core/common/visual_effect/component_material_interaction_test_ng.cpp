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

#define private public
#define protected public

#include "core/common/visual_effect/component_material_interaction.h"
#include "core/components/common/properties/ui_material.h"
#include "core/components_ng/event/touch_event.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/render/render_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr uint32_t LIGHT_ILLUMINATED_TYPE = 3;
constexpr float LARGE_COMPONENT_WIDTH = 500.0f;
constexpr float LARGE_COMPONENT_HEIGHT = 800.0f;

RefPtr<FrameNode> CreateMaterialNode(bool interactive, bool withLightEffect)
{
    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    auto renderContext = node->GetRenderContext();
    ImmersiveMaterialConfig config;
    config.interactive = interactive;
    if (withLightEffect) {
        config.lightEffectOptions = std::make_shared<LightEffectOptions>();
    }
    renderContext->SetImmersiveMaterialConfig(config);
    return node;
}
} // namespace

namespace {
// Duplicate the constants and struct from component_material_interaction.cpp
// since they are in an anonymous namespace and not accessible from tests.

// posZ
constexpr float LIGHT_POSITION_Z_NARROW_SHORT = 80.0f;
constexpr float LIGHT_POSITION_Z_MEDIUM_SHORT = 80.0f;
constexpr float LIGHT_POSITION_Z_LARGE_SHORT = 80.0f;
constexpr float LIGHT_POSITION_Z_NARROW_MID = 80.0f;
constexpr float LIGHT_POSITION_Z_MEDIUM_MID = 80.0f;
constexpr float LIGHT_POSITION_Z_LARGE_MID = 120.0f;
constexpr float LIGHT_POSITION_Z_NARROW_TALL = 80.0f;
constexpr float LIGHT_POSITION_Z_MEDIUM_TALL = 120.0f;
constexpr float LIGHT_POSITION_Z_LARGE_TALL = 160.0f;

// intensity
constexpr float LIGHT_INTENSITY_NARROW_SHORT = 2.0f;
constexpr float LIGHT_INTENSITY_NARROW_SHORT_DARK = 1.4f;
constexpr float LIGHT_INTENSITY_MEDIUM_SHORT = 2.4f;
constexpr float LIGHT_INTENSITY_LARGE_SHORT = 1.2f;
constexpr float LIGHT_INTENSITY_NARROW_MID = 2.4f;
constexpr float LIGHT_INTENSITY_MEDIUM_MID = 3.0f;
constexpr float LIGHT_INTENSITY_LARGE_MID = 1.8f;
constexpr float LIGHT_INTENSITY_NARROW_TALL = 1.4f;
constexpr float LIGHT_INTENSITY_MEDIUM_TALL = 1.8f;
constexpr float LIGHT_INTENSITY_LARGE_TALL = 0.8f;

// color
constexpr uint32_t COLOR_NARROW_SHORT_DARK = 0x99FFFFFF;
constexpr uint32_t COLOR_SHORT = 0xBFFFFFFF;
constexpr uint32_t COLOR_MID = 0x33FFFFFF;
constexpr uint32_t COLOR_TALL = 0xE5FFFFFF;
} // namespace

class ComponentMaterialInteractionTestNg : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
    }
    static void TearDownTestCase()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: GetLightEffectParamsBySize001
 * @tc.desc: Branch 1: width>=480 && height>=780 -> LARGE_TALL
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize001, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(500.0f, 800.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_LARGE_TALL);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_LARGE_TALL);
    EXPECT_EQ(params.color, Color(COLOR_TALL));
}

/**
 * @tc.name: GetLightEffectParamsBySize002
 * @tc.desc: Branch 2: height<48 && width<96, LIGHT -> NARROW_SHORT LIGHT
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize002, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(80.0f, 40.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_NARROW_SHORT);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_NARROW_SHORT);
    EXPECT_EQ(params.color, Color(COLOR_TALL));
}

/**
 * @tc.name: GetLightEffectParamsBySize003
 * @tc.desc: Branch 3: height<48 && width<96, DARK -> NARROW_SHORT DARK
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize003, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(80.0f, 40.0f, ColorMode::DARK);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_NARROW_SHORT);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_NARROW_SHORT_DARK);
    EXPECT_EQ(params.color, Color(COLOR_NARROW_SHORT_DARK));
}

/**
 * @tc.name: GetLightEffectParamsBySize004
 * @tc.desc: Branch 4: height<48 && 96<=width<360 -> MEDIUM_SHORT
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize004, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(200.0f, 40.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_MEDIUM_SHORT);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_MEDIUM_SHORT);
    EXPECT_EQ(params.color, Color(COLOR_SHORT));
}

/**
 * @tc.name: GetLightEffectParamsBySize005
 * @tc.desc: Branch 5: height<48 && width>=360 -> LARGE_SHORT
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize005, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(400.0f, 40.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_LARGE_SHORT);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_LARGE_SHORT);
    EXPECT_EQ(params.color, Color(COLOR_SHORT));
}

/**
 * @tc.name: GetLightEffectParamsBySize006
 * @tc.desc: Branch 6: 48<=height<56 && width<96 -> NARROW_MID
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize006, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(80.0f, 52.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_NARROW_MID);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_NARROW_MID);
    EXPECT_EQ(params.color, Color(COLOR_MID));
}

/**
 * @tc.name: GetLightEffectParamsBySize007
 * @tc.desc: Branch 7: 48<=height<56 && 96<=width<360 -> MEDIUM_MID
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize007, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(200.0f, 52.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_MEDIUM_MID);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_MEDIUM_MID);
    EXPECT_EQ(params.color, Color(COLOR_MID));
}

/**
 * @tc.name: GetLightEffectParamsBySize008
 * @tc.desc: Branch 8: 48<=height<56 && width>=360 -> LARGE_MID
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize008, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(400.0f, 52.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_LARGE_MID);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_LARGE_MID);
    EXPECT_EQ(params.color, Color(COLOR_MID));
}

/**
 * @tc.name: GetLightEffectParamsBySize009
 * @tc.desc: Branch 9: height>=56 (not LARGE_TALL) && width<96 -> NARROW_TALL
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize009, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(80.0f, 100.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_NARROW_TALL);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_NARROW_TALL);
    EXPECT_EQ(params.color, Color(COLOR_MID));
}

/**
 * @tc.name: GetLightEffectParamsBySize010
 * @tc.desc: Branch 10: height>=56 (not LARGE_TALL) && 96<=width<360 -> MEDIUM_TALL
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize010, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(200.0f, 100.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_MEDIUM_TALL);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_MEDIUM_TALL);
    EXPECT_EQ(params.color, Color(COLOR_TALL));
}

/**
 * @tc.name: GetLightEffectParamsBySize011
 * @tc.desc: Branch 11: height>=56 (not LARGE_TALL) && width>=360 -> LARGE_TALL
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, GetLightEffectParamsBySize011, TestSize.Level1)
{
    auto params = ControlInteractionBase::GetLightEffectParamsBySize(400.0f, 100.0f, ColorMode::LIGHT);
    EXPECT_FLOAT_EQ(params.posZ, LIGHT_POSITION_Z_LARGE_TALL);
    EXPECT_FLOAT_EQ(params.intensity, LIGHT_INTENSITY_LARGE_TALL);
    EXPECT_EQ(params.color, Color(COLOR_TALL));
}

/**
 * @tc.name: InitInteractionOffset001
 * @tc.desc: Test InitInteractionOffset with null node
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, InitInteractionOffset001, TestSize.Level1)
{
    ControlInteractionInfo info;
    ControlInteractionBase::InitInteractionOffset(nullptr, info);
    EXPECT_FALSE(info.curFrameSize.has_value());
}

/**
 * @tc.name: InitInteractionOffset002
 * @tc.desc: Test InitInteractionOffset with a normal node
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, InitInteractionOffset002, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    node->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    ControlInteractionInfo info;
    ControlInteractionBase::InitInteractionOffset(node, info);
    ASSERT_TRUE(info.curFrameSize.has_value());
    EXPECT_FLOAT_EQ(info.curFrameSize->Width(), 100.0f);
    EXPECT_FLOAT_EQ(info.curFrameSize->Height(), 50.0f);
    EXPECT_FLOAT_EQ(info.innerMoveOffset.ConvertToPx(), Dimension(2.3f, DimensionUnit::VP).ConvertToPx());
    EXPECT_FLOAT_EQ(info.outerMoveOffset.ConvertToPx(), Dimension(0.575f, DimensionUnit::VP).ConvertToPx());
}

/**
 * @tc.name: IsInteractiveEnabled001
 * @tc.desc: Test IsInteractiveEnabled with null node / no config / config on-off
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, IsInteractiveEnabled001, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    EXPECT_FALSE(ControlInteractionBase::IsInteractiveEnabled(nullNode));

    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    RefPtr<FrameNode> refNode = node;
    EXPECT_FALSE(ControlInteractionBase::IsInteractiveEnabled(refNode));

    auto interactiveNode = CreateMaterialNode(true, false);
    RefPtr<FrameNode> interactiveRef = interactiveNode;
    EXPECT_TRUE(ControlInteractionBase::IsInteractiveEnabled(interactiveRef));

    auto nonInteractiveNode = CreateMaterialNode(false, true);
    RefPtr<FrameNode> nonInteractiveRef = nonInteractiveNode;
    EXPECT_FALSE(ControlInteractionBase::IsInteractiveEnabled(nonInteractiveRef));
}

/**
 * @tc.name: IsLightEffectEnabled001
 * @tc.desc: Test IsLightEffectEnabled with null node / no light options / with light options
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, IsLightEffectEnabled001, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    EXPECT_FALSE(ControlInteractionBase::IsLightEffectEnabled(nullNode));

    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    RefPtr<FrameNode> refNode = node;
    EXPECT_FALSE(ControlInteractionBase::IsLightEffectEnabled(refNode));

    auto lightNode = CreateMaterialNode(false, true);
    RefPtr<FrameNode> lightRef = lightNode;
    EXPECT_TRUE(ControlInteractionBase::IsLightEffectEnabled(lightRef));
}

/**
 * @tc.name: InitLightEffect001
 * @tc.desc: Test InitLightEffect applies light via background shader, PointLight property group untouched
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, InitLightEffect001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    ControlInteractionBase::InitLightEffect(node);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    // Since the inner-interface change, the illuminated type and border width are applied to the
    // background point light shader (RS level, covered by rosen_render_context_test_two), so the
    // PointLight property group must stay untouched.
    EXPECT_FALSE(renderContext->GetLightIlluminated().has_value());
    EXPECT_FALSE(renderContext->GetIlluminatedBorderWidth().has_value());
    EXPECT_FALSE(renderContext->GetPointLight());
}

/**
 * @tc.name: InitLightEffect002
 * @tc.desc: Test InitLightEffect with null node
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, InitLightEffect002, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    ControlInteractionBase::InitLightEffect(nullNode);
}

/**
 * @tc.name: UninitLightEffect001
 * @tc.desc: Test UninitLightEffect with null node and node without config
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, UninitLightEffect001, TestSize.Level1)
{
    ControlInteractionBase::UninitLightEffect(nullptr);

    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    ControlInteractionBase::UninitLightEffect(AceType::RawPtr(node));
}

/**
 * @tc.name: UninitLightEffect002
 * @tc.desc: Test UninitLightEffect with config but no light effect options
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, UninitLightEffect002, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, false);
    ControlInteractionBase::UninitLightEffect(AceType::RawPtr(node));
    auto renderContext = node->GetRenderContext();
    auto illuminated = renderContext->GetLightIlluminated();
    EXPECT_FALSE(illuminated.has_value());
}

/**
 * @tc.name: UninitLightEffect003
 * @tc.desc: Test UninitLightEffect preserves user point light properties (clears background shader only)
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, UninitLightEffect003, TestSize.Level1)
{
    auto node = CreateMaterialNode(false, true);
    auto renderContext = node->GetRenderContext();
    // User-owned point light properties must be preserved: UninitLightEffect only clears the
    // material background point light shader and must not reset the PointLight property group.
    renderContext->UpdateLightColor(Color::RED);
    renderContext->UpdateLightIlluminated(LIGHT_ILLUMINATED_TYPE);
    renderContext->UpdateLightIntensity(2.0f);
    renderContext->UpdateLightPosition(TranslateOptions(Dimension(1.0f), Dimension(1.0f), Dimension(1.0f)));
    ControlInteractionBase::UninitLightEffect(AceType::RawPtr(node));
    EXPECT_TRUE(renderContext->GetLightColor().has_value());
    EXPECT_TRUE(renderContext->GetLightIlluminated().has_value());
    EXPECT_TRUE(renderContext->GetLightIntensity().has_value());
    EXPECT_TRUE(renderContext->GetLightPosition().has_value());
}

/**
 * @tc.name: UninitLightEffect004
 * @tc.desc: Test UninitLightEffect when config exists with light options but no properties are set
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, UninitLightEffect004, TestSize.Level1)
{
    auto node = CreateMaterialNode(false, true);
    ControlInteractionBase::UninitLightEffect(AceType::RawPtr(node));
    auto renderContext = node->GetRenderContext();
    EXPECT_FALSE(renderContext->GetLightColor().has_value());
    EXPECT_FALSE(renderContext->GetLightIlluminated().has_value());
    EXPECT_FALSE(renderContext->GetLightIntensity().has_value());
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());
}

/**
 * @tc.name: UpdateLightPositionAndColor001
 * @tc.desc: Test UpdateLightPositionAndColor with null node / no light effect options
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, UpdateLightPositionAndColor001, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    ControlInteractionBase::UpdateLightPositionAndColor(nullNode, 10.0f, 10.0f);

    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    ControlInteractionBase::UpdateLightPositionAndColor(node, 10.0f, 10.0f);
    EXPECT_FALSE(node->GetRenderContext()->GetLightPosition().has_value());
}

/**
 * @tc.name: UpdateLightPositionAndColor002
 * @tc.desc: Test UpdateLightPositionAndColor with empty paint rect, default params
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, UpdateLightPositionAndColor002, TestSize.Level1)
{
    auto node = CreateMaterialNode(false, true);
    ControlInteractionBase::UpdateLightPositionAndColor(node, 10.0f, 20.0f);
    auto renderContext = node->GetRenderContext();
    // Position/intensity are applied to the background point light shader (RS level), the
    // PointLight property group must stay untouched.
    EXPECT_FALSE(renderContext->GetLightIntensity().has_value());
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());
    EXPECT_FALSE(renderContext->GetPointLight());
}

/**
 * @tc.name: UpdateLightPositionAndColor003
 * @tc.desc: Test UpdateLightPositionAndColor with non-empty paint rect, LARGE_TALL params
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, UpdateLightPositionAndColor003, TestSize.Level1)
{
    auto node = CreateMaterialNode(false, true);
    node->GetGeometryNode()->SetFrameSize(SizeF(LARGE_COMPONENT_WIDTH, LARGE_COMPONENT_HEIGHT));
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdatePaintRect(RectF(0.0f, 0.0f, LARGE_COMPONENT_WIDTH, LARGE_COMPONENT_HEIGHT));
    ControlInteractionBase::UpdateLightPositionAndColor(node, 10.0f, 20.0f);
    // LARGE_TALL params are applied to the background point light shader (RS level), the
    // PointLight property group must stay untouched.
    EXPECT_FALSE(renderContext->GetLightIntensity().has_value());
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());
    EXPECT_FALSE(renderContext->GetPointLight());
}

/**
 * @tc.name: UpdateLightPositionAndColor004
 * @tc.desc: Test UpdateLightPositionAndColor with user color in light effect options
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, UpdateLightPositionAndColor004, TestSize.Level1)
{
    auto node = CreateMaterialNode(false, true);
    auto renderContext = node->GetRenderContext();
    auto config = renderContext->GetImmersiveMaterialConfig();
    ASSERT_TRUE(config.has_value());
    ASSERT_NE(config->lightEffectOptions, nullptr);
    config->lightEffectOptions->color = Color::BLUE;
    ControlInteractionBase::UpdateLightPositionAndColor(node, 10.0f, 20.0f);
    // User color is applied to the background point light shader (RS level), the PointLight
    // property group must stay untouched.
    EXPECT_FALSE(renderContext->GetLightColor().has_value());
    EXPECT_FALSE(renderContext->GetPointLight());
}

/**
 * @tc.name: ResetLightPositionAndColor001
 * @tc.desc: Test ResetLightPositionAndColor with null node / no light options
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, ResetLightPositionAndColor001, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    ControlInteractionBase::ResetLightPositionAndColor(nullNode);

    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    ControlInteractionBase::ResetLightPositionAndColor(node);
    EXPECT_FALSE(node->GetRenderContext()->GetLightIntensity().has_value());
}

/**
 * @tc.name: ResetLightPositionAndColor002
 * @tc.desc: Test ResetLightPositionAndColor preserves user point light properties (shader-only reset)
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, ResetLightPositionAndColor002, TestSize.Level1)
{
    auto node = CreateMaterialNode(false, true);
    auto renderContext = node->GetRenderContext();
    // User-owned point light properties must be preserved: ResetLightPositionAndColor only zeroes
    // the background point light shader intensity and must not touch the PointLight property group.
    renderContext->UpdateLightColor(Color::RED);
    renderContext->UpdateLightPosition(TranslateOptions(Dimension(1.0f), Dimension(1.0f), Dimension(80.0f)));
    renderContext->UpdateLightIntensity(3.0f);
    ControlInteractionBase::ResetLightPositionAndColor(node);
    EXPECT_TRUE(renderContext->GetLightColor().has_value());
    EXPECT_TRUE(renderContext->GetLightPosition().has_value());
    auto intensity = renderContext->GetLightIntensity();
    ASSERT_TRUE(intensity.has_value());
    EXPECT_FLOAT_EQ(intensity.value(), 3.0f);
}

/**
 * @tc.name: HandleTouchCancel001
 * @tc.desc: Test HandleTouchCancel with null node
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchCancel001, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    ControlInteractionBase::HandleTouchCancel(nullNode);
}

/**
 * @tc.name: HandleTouchCancel002
 * @tc.desc: Test HandleTouchCancel with light effect enabled and interactive disabled
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchCancel002, TestSize.Level1)
{
    auto node = CreateMaterialNode(false, true);
    auto renderContext = node->GetRenderContext();
    // Cancel resets the background point light shader only; the PointLight property group must
    // stay untouched (also: presetting PointLight props would disable the light effect path).
    ControlInteractionBase::HandleTouchCancel(node);
    EXPECT_FALSE(renderContext->GetLightColor().has_value());
    EXPECT_FALSE(renderContext->GetLightIntensity().has_value());
}

/**
 * @tc.name: HandleTouchCancel003
 * @tc.desc: Test HandleTouchCancel with light effect and interactive both enabled
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchCancel003, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, true);
    auto renderContext = node->GetRenderContext();
    // Cancel resets the background point light shader only; the PointLight property group must
    // stay untouched (also: presetting PointLight props would disable the light effect path).
    ControlInteractionBase::HandleTouchCancel(node);
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchEvent001
 * @tc.desc: Test HandleTouchEvent with null node and empty touches
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchEvent001, TestSize.Level1)
{
    RefPtr<FrameNode> nullNode = nullptr;
    TouchEventInfo info("onTouch");
    ControlInteractionBase::HandleTouchEvent(nullNode, info);

    auto node = CreateMaterialNode(true, true);
    ControlInteractionBase::HandleTouchEvent(node, info);
    EXPECT_FALSE(node->GetRenderContext()->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchEvent002
 * @tc.desc: Test HandleTouchEvent with more than one finger, trigger cancel
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchEvent002, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, true);
    auto renderContext = node->GetRenderContext();
    TouchEventInfo info("onTouch");
    TouchLocationInfo touchInfo1(1);
    touchInfo1.SetTouchType(TouchType::DOWN);
    info.AddTouchLocationInfo(std::move(touchInfo1));
    TouchLocationInfo touchInfo2(2);
    touchInfo2.SetTouchType(TouchType::DOWN);
    info.AddTouchLocationInfo(std::move(touchInfo2));
    ControlInteractionBase::HandleTouchEvent(node, info);
    // Multi-finger triggers cancel: background point light shader is reset only, the PointLight
    // property group must stay untouched.
    EXPECT_FALSE(renderContext->GetLightIntensity().has_value());
}

/**
 * @tc.name: HandleTouchEvent003
 * @tc.desc: Test HandleTouchEvent with DOWN touch, interactive and light effect enabled
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchEvent003, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, true);
    node->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    auto renderContext = node->GetRenderContext();
    TouchEventInfo info("onTouch");
    TouchLocationInfo touchInfo(1);
    touchInfo.SetTouchType(TouchType::DOWN);
    touchInfo.SetLocalLocation(Offset(50.0f, 25.0f));
    info.AddTouchLocationInfo(std::move(touchInfo));
    ControlInteractionBase::HandleTouchEvent(node, info);
    // DOWN applies the light via the background point light shader (RS level), the PointLight
    // property group must stay untouched.
    EXPECT_FALSE(renderContext->GetLightIntensity().has_value());
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchEvent004
 * @tc.desc: Test HandleTouchEvent with MOVE touch, small component
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchEvent004, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, true);
    node->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    auto renderContext = node->GetRenderContext();
    TouchEventInfo info("onTouch");
    TouchLocationInfo touchInfo(1);
    touchInfo.SetTouchType(TouchType::MOVE);
    touchInfo.SetLocalLocation(Offset(50.0f, 25.0f));
    info.AddTouchLocationInfo(std::move(touchInfo));
    ControlInteractionBase::HandleTouchEvent(node, info);
    // MOVE applies the light via the background point light shader (RS level), the PointLight
    // property group must stay untouched.
    EXPECT_FALSE(renderContext->GetLightIntensity().has_value());
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchEvent005
 * @tc.desc: Test HandleTouchEvent with UP and CANCEL touch types
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchEvent005, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, true);
    auto renderContext = node->GetRenderContext();
    TouchEventInfo info("onTouch");
    TouchLocationInfo touchInfo(1);
    touchInfo.SetTouchType(TouchType::UP);
    touchInfo.SetLocalLocation(Offset(50.0f, 25.0f));
    info.AddTouchLocationInfo(std::move(touchInfo));
    ControlInteractionBase::HandleTouchEvent(node, info);
    // UP triggers cancel: background point light shader is reset only, the PointLight property
    // group must stay untouched.
    EXPECT_FALSE(renderContext->GetLightIntensity().has_value());

    TouchEventInfo cancelInfo("onTouch");
    TouchLocationInfo cancelTouchInfo(1);
    cancelTouchInfo.SetTouchType(TouchType::CANCEL);
    cancelTouchInfo.SetLocalLocation(Offset(50.0f, 25.0f));
    cancelInfo.AddTouchLocationInfo(std::move(cancelTouchInfo));
    ControlInteractionBase::HandleTouchEvent(node, cancelInfo);
}

/**
 * @tc.name: HandleTouchDown001
 * @tc.desc: Test HandleTouchDown with null frame size, early return after light update
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchDown001, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, true);
    ControlInteractionInfo info;
    ControlInteractionBase::HandleTouchDown(node, Offset(10.0f, 10.0f), info);
    // Light position is applied to the background point light shader (RS level), the PointLight
    // property group must stay untouched.
    EXPECT_FALSE(node->GetRenderContext()->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchDown002
 * @tc.desc: Test HandleTouchDown with interactive disabled
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchDown002, TestSize.Level1)
{
    auto node = CreateMaterialNode(false, true);
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(100.0f, 50.0f);
    ControlInteractionBase::HandleTouchDown(node, Offset(10.0f, 10.0f), info);
    // Light position is applied to the background point light shader (RS level), the PointLight
    // property group must stay untouched.
    EXPECT_FALSE(node->GetRenderContext()->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchDown003
 * @tc.desc: Test HandleTouchDown with large component
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchDown003, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, false);
    node->GetGeometryNode()->SetFrameSize(SizeF(LARGE_COMPONENT_WIDTH, LARGE_COMPONENT_HEIGHT));
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(LARGE_COMPONENT_WIDTH, LARGE_COMPONENT_HEIGHT);
    ControlInteractionBase::HandleTouchDown(node, Offset(400.0f, 700.0f), info);
}

/**
 * @tc.name: HandleTouchDown004
 * @tc.desc: Test HandleTouchDown with small component and center position
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchDown004, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, false);
    node->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(100.0f, 50.0f);
    ControlInteractionBase::HandleTouchDown(node, Offset(50.0f, 25.0f), info);
}

/**
 * @tc.name: HandleTouchDown005
 * @tc.desc: Test HandleTouchDown with NearZero frame size
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchDown005, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, false);
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(0.0f, 0.0f);
    ControlInteractionBase::HandleTouchDown(node, Offset(0.0f, 0.0f), info);
}

/**
 * @tc.name: HandleTouchMove001
 * @tc.desc: Test HandleTouchMove with interactive disabled and null frame size
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchMove001, TestSize.Level1)
{
    auto node = CreateMaterialNode(false, true);
    ControlInteractionInfo info;
    ControlInteractionBase::HandleTouchMove(node, Offset(10.0f, 10.0f), info);
    // Light position is applied to the background point light shader (RS level), the PointLight
    // property group must stay untouched.
    EXPECT_FALSE(node->GetRenderContext()->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchMove002
 * @tc.desc: Test HandleTouchMove with large component
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchMove002, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, false);
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(LARGE_COMPONENT_WIDTH, LARGE_COMPONENT_HEIGHT);
    ControlInteractionBase::HandleTouchMove(node, Offset(400.0f, 700.0f), info);
}

/**
 * @tc.name: HandleTouchMove003
 * @tc.desc: Test HandleTouchMove with small component and center position
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchMove003, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, false);
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(100.0f, 50.0f);
    ControlInteractionBase::HandleTouchMove(node, Offset(50.0f, 25.0f), info);
}

/**
 * @tc.name: RegisterMaterialInteractionEvent001
 * @tc.desc: Test RegisterMaterialInteractionEvent with null node
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, RegisterMaterialInteractionEvent001, TestSize.Level1)
{
    std::shared_ptr<ImmersiveOptions> options = std::make_shared<ImmersiveOptions>();
    RefPtr<FrameNode> nullNode = nullptr;
    ControlInteractionBase::RegisterMaterialInteractionEvent(nullNode, options, true);
}

/**
 * @tc.name: RegisterMaterialInteractionEvent002
 * @tc.desc: Test RegisterMaterialInteractionEvent without light effect
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, RegisterMaterialInteractionEvent002, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    std::shared_ptr<ImmersiveOptions> options = std::make_shared<ImmersiveOptions>();
    ControlInteractionBase::RegisterMaterialInteractionEvent(node, options, false);
    EXPECT_FALSE(node->GetRenderContext()->GetLightIlluminated().has_value());
}

/**
 * @tc.name: RegisterMaterialInteractionEvent003
 * @tc.desc: Test RegisterMaterialInteractionEvent with light effect enabled in options
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, RegisterMaterialInteractionEvent003, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    std::shared_ptr<ImmersiveOptions> options = std::make_shared<ImmersiveOptions>();
    options->lightEffectOptions = LightEffectOptions();
    ControlInteractionBase::RegisterMaterialInteractionEvent(node, options, true);
    // Illuminated type is applied to the background point light shader (RS level), the PointLight
    // property group must stay untouched.
    EXPECT_FALSE(node->GetRenderContext()->GetLightIlluminated().has_value());
}

/**
 * @tc.name: RegisterMaterialInteractionEvent004
 * @tc.desc: Test RegisterMaterialInteractionEvent with enableLightEffect but null options
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, RegisterMaterialInteractionEvent004, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG, 1, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    std::shared_ptr<ImmersiveOptions> options;
    ControlInteractionBase::RegisterMaterialInteractionEvent(node, options, true);
    EXPECT_FALSE(node->GetRenderContext()->GetLightIlluminated().has_value());
}


/**
 * @tc.name: HandleTouchDownTddEdge001
 * @tc.desc: Test HandleTouchDown near component edges covers outer scale branches
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchDownTddEdge001, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, true);
    node->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(100.0f, 50.0f);
    // click far outside the frame so normalized x/y exceed inner threshold
    ControlInteractionBase::HandleTouchDown(node, Offset(-50.0f, 60.0f), info);
    ControlInteractionBase::HandleTouchDown(node, Offset(150.0f, -10.0f), info);
    // out-of-frame clicks refresh the background point light shader only; the PointLight
    // property group must stay untouched
    EXPECT_FALSE(node->GetRenderContext()->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchDownTddEdge002
 * @tc.desc: Test HandleTouchDown on large component near edges covers outer scale branches
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchDownTddEdge002, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, false);
    node->GetGeometryNode()->SetFrameSize(SizeF(LARGE_COMPONENT_WIDTH, LARGE_COMPONENT_HEIGHT));
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(LARGE_COMPONENT_WIDTH, LARGE_COMPONENT_HEIGHT);
    // positions far outside the large component frame
    ControlInteractionBase::HandleTouchDown(node, Offset(-100.0f, 900.0f), info);
    ControlInteractionBase::HandleTouchDown(node, Offset(700.0f, -100.0f), info);
    // light effect disabled: touch outside must not create a light position
    EXPECT_FALSE(node->GetRenderContext()->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchMoveTddEdge001
 * @tc.desc: Test HandleTouchMove near edges covers outer scale and offset branches
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchMoveTddEdge001, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, true);
    node->GetGeometryNode()->SetFrameSize(SizeF(100.0f, 50.0f));
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(100.0f, 50.0f);
    // move far outside the frame so normalized x/y exceed inner threshold
    ControlInteractionBase::HandleTouchMove(node, Offset(-50.0f, 60.0f), info);
    ControlInteractionBase::HandleTouchMove(node, Offset(150.0f, -10.0f), info);
    // out-of-frame moves refresh the background point light shader only; the PointLight
    // property group must stay untouched
    EXPECT_FALSE(node->GetRenderContext()->GetLightPosition().has_value());
}

/**
 * @tc.name: HandleTouchMoveTddEdge002
 * @tc.desc: Test HandleTouchMove on large component near edges
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, HandleTouchMoveTddEdge002, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, false);
    node->GetGeometryNode()->SetFrameSize(SizeF(LARGE_COMPONENT_WIDTH, LARGE_COMPONENT_HEIGHT));
    ControlInteractionInfo info;
    info.curFrameSize = SizeF(LARGE_COMPONENT_WIDTH, LARGE_COMPONENT_HEIGHT);
    ControlInteractionBase::HandleTouchMove(node, Offset(-100.0f, 900.0f), info);
    ControlInteractionBase::HandleTouchMove(node, Offset(700.0f, -100.0f), info);
    // light effect disabled: move outside must not create a light position
    EXPECT_FALSE(node->GetRenderContext()->GetLightPosition().has_value());
}

/**
 * @tc.name: RegisterMaterialInteractionEventTdd001
 * @tc.desc: Test RegisterMaterialInteractionEvent touch lambda executes on touch event
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, RegisterMaterialInteractionEventTdd001, TestSize.Level1)
{
    auto node = CreateMaterialNode(true, true);
    auto options = std::make_shared<ImmersiveOptions>();
    options->lightEffectOptions = LightEffectOptions();
    ControlInteractionBase::RegisterMaterialInteractionEvent(node, options, true);
    // light-effect options initialized: illuminated state and border width are applied to the
    // background point light shader (RS level), the PointLight property group must stay untouched
    EXPECT_FALSE(node->GetRenderContext()->GetLightIlluminated().has_value());
    EXPECT_FALSE(node->GetRenderContext()->GetIlluminatedBorderWidth().has_value());
    ControlInteractionBase::RegisterMaterialInteractionEvent(nullptr, options, true);
}

/**
 * @tc.name: PointLightDisablesLightEffect001
 * @tc.desc: Once the point light intensity is positive, the material interaction light effect is disabled;
 *   zero intensity is treated as no point light so the material light effect stays enabled.
 * @tc.type: FUNC
 */
HWTEST_F(ComponentMaterialInteractionTestNg, PointLightDisablesLightEffect001, TestSize.Level1)
{
    auto node = AceType::MakeRefPtr<FrameNode>("pointLightMaterialNode", -1, AceType::MakeRefPtr<Pattern>());
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_FALSE(renderContext->GetPointLight());

    ImmersiveMaterialConfig config;
    config.interactive = true;
    config.lightEffectOptions = std::make_shared<LightEffectOptions>();
    renderContext->SetImmersiveMaterialConfig(config);
    EXPECT_TRUE(ControlInteractionBase::IsLightEffectEnabled(node));

    renderContext->UpdateLightIntensity(3.0f);

    EXPECT_TRUE(renderContext->GetPointLight());
    EXPECT_FALSE(ControlInteractionBase::IsLightEffectEnabled(node));

    renderContext->UpdateLightIntensity(0.0f);
    EXPECT_TRUE(ControlInteractionBase::IsLightEffectEnabled(node));
}
} // namespace OHOS::Ace::NG
