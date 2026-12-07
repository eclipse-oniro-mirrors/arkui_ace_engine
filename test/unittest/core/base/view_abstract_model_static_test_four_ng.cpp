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
#include "gtest/gtest.h"

#define protected public
#define private public
#include "base/geometry/shape.h"
#include "base/subwindow/subwindow_manager.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/unittest/core/base/view_abstract_test_ng.h"

#include "core/components/common/properties/shadow.h"
#include "core/components_ng/animation/geometry_transition.h"
#include "core/components_ng/base/extension_handler.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/modifier.h"
#include "core/components_ng/base/ui_node.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/components_ng/manager/safe_area/safe_area_manager.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/sheet/sheet_style.h"
#include "core/components_ng/property/position_property.h"

#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
class ViewAbstractModelStaticTestFourNg : public testing::Test {};

namespace {
constexpr int32_t STATIC_FOUR_NODE_ID = 30001;
constexpr float STATIC_FOUR_FLOAT_ONE = 1.0f;
constexpr float STATIC_FOUR_FLOAT_TWO = 2.0f;
constexpr float STATIC_FOUR_FLOAT_THREE = 3.0f;
constexpr float STATIC_FOUR_FLOAT_FOUR = 4.0f;
constexpr float STATIC_FOUR_FLOAT_FIVE = 5.0f;
constexpr float STATIC_FOUR_GRAY_SCALE = 0.25f;
constexpr float STATIC_FOUR_BRIGHTNESS = 0.75f;
constexpr float STATIC_FOUR_CONTRAST = 0.5f;
constexpr float STATIC_FOUR_INVERT = 0.5f;
constexpr double STATIC_FOUR_SPHERICAL = 0.8;
constexpr double STATIC_FOUR_LIGHT_UP = 0.4;
constexpr double STATIC_FOUR_OPACITY = 0.3;
constexpr char STATIC_FOUR_CALC_WIDTH[] = "calc(100% - 10vp)";
constexpr char STATIC_FOUR_CALC_HEIGHT[] = "calc(50% + 20vp)";
constexpr char STATIC_FOUR_CALC_MIN_WIDTH[] = "calc(30% - 5vp)";
constexpr char STATIC_FOUR_CALC_MIN_HEIGHT[] = "calc(60% + 5vp)";
constexpr char STATIC_FOUR_BG_SRC[] = "resource://four_bg.png";
constexpr char STATIC_FOUR_OVERLAY_TEXT[] = "overlayFourTitle";
constexpr char STATIC_FOUR_GEOMETRY_ID[] = "geometry_four";
constexpr char STATIC_FOUR_GEOMETRY_ID_TWO[] = "geometry_four_two";
constexpr char STATIC_FOUR_INSPECTOR_LABEL[] = "inspector_four";
constexpr char STATIC_FOUR_TOUCH_ID[] = "touchFour";
constexpr double STATIC_FOUR_EFFECT_RADIUS = 5.0;
constexpr double STATIC_FOUR_BLUR_RADIUS = 10.0;
constexpr float STATIC_FOUR_GRAVITY_INTENSITY = 0.6f;

RefPtr<FrameNode> CreateStaticFourFrameNode(int32_t nodeId = STATIC_FOUR_NODE_ID)
{
    return AceType::MakeRefPtr<FrameNode>("staticFourTest", nodeId, AceType::MakeRefPtr<Pattern>());
}

RefPtr<PipelineContext> AttachStaticFourPipeline(const RefPtr<FrameNode>& frameNode)
{
    auto pipeline = AceType::MakeRefPtr<NG::PipelineContext>();
    pipeline->eventManager_ = AceType::MakeRefPtr<EventManager>();
    auto rootNode = AceType::MakeRefPtr<FrameNode>("root", -1, AceType::MakeRefPtr<Pattern>());
    pipeline->rootNode_ = rootNode;
    pipeline->overlayManager_ = AceType::MakeRefPtr<NG::OverlayManager>(rootNode);
    frameNode->context_ = AceType::RawPtr(pipeline);
    return pipeline;
}
} // namespace

/**
 * @tc.name: SetPixelStretchEffectOptionStates001
 * @tc.desc: Test SetPixelStretchEffect with vp option, empty optional and lpx option.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetPixelStretchEffectOptionStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set pixel stretch effect with all vp edges.
     * @tc.expected: option is stored and no lpx attribute is registered.
     */
    PixStretchEffectOption vpOption;
    vpOption.left = Dimension(STATIC_FOUR_FLOAT_ONE, DimensionUnit::VP);
    vpOption.top = Dimension(STATIC_FOUR_FLOAT_TWO, DimensionUnit::VP);
    vpOption.right = Dimension(STATIC_FOUR_FLOAT_THREE, DimensionUnit::VP);
    vpOption.bottom = Dimension(STATIC_FOUR_FLOAT_FOUR, DimensionUnit::VP);
    ViewAbstractModelStatic::SetPixelStretchEffect(AceType::RawPtr(frameNode), vpOption);
    ASSERT_TRUE(renderContext->GetPixelStretchEffect().has_value());
    EXPECT_EQ(renderContext->GetPixelStretchEffect().value(), vpOption);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_PIXEL_STRETCH_EFFECT), 0);

    /**
     * @tc.steps: step3. set pixel stretch effect with empty optional.
     * @tc.expected: pixel stretch effect is reset and lpx attribute stays unregistered.
     */
    ViewAbstractModelStatic::SetPixelStretchEffect(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetPixelStretchEffect().has_value());
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_PIXEL_STRETCH_EFFECT), 0);

    /**
     * @tc.steps: step4. set pixel stretch effect with left edge in lpx on a fresh node.
     * @tc.expected: option is stored and lpx attribute is registered.
     */
    auto lpxNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 1);
    ASSERT_NE(lpxNode, nullptr);
    auto lpxContext = lpxNode->GetRenderContext();
    ASSERT_NE(lpxContext, nullptr);
    PixStretchEffectOption lpxOption;
    lpxOption.left = Dimension(STATIC_FOUR_FLOAT_ONE, DimensionUnit::LPX);
    lpxOption.top = Dimension(STATIC_FOUR_FLOAT_TWO, DimensionUnit::VP);
    lpxOption.right = Dimension(STATIC_FOUR_FLOAT_THREE, DimensionUnit::VP);
    lpxOption.bottom = Dimension(STATIC_FOUR_FLOAT_FOUR, DimensionUnit::VP);
    ViewAbstractModelStatic::SetPixelStretchEffect(AceType::RawPtr(lpxNode), lpxOption);
    ASSERT_TRUE(lpxContext->GetPixelStretchEffect().has_value());
    EXPECT_EQ(lpxContext->GetPixelStretchEffect().value(), lpxOption);
    EXPECT_EQ(lpxNode->lpxAttributes_.count(LpxAttribute::LPX_PIXEL_STRETCH_EFFECT), 1);
}

/**
 * @tc.name: SetUseEffectFourCombos001
 * @tc.desc: Test SetUseEffect with four combinations of two optionals.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetUseEffectFourCombos001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. both optionals are empty.
     * @tc.expected: use effect and use effect type are reset.
     */
    ViewAbstractModelStatic::SetUseEffect(AceType::RawPtr(frameNode), std::nullopt, std::nullopt);
    EXPECT_FALSE(renderContext->GetUseEffect().has_value());
    EXPECT_FALSE(renderContext->GetUseEffectType().has_value());

    /**
     * @tc.steps: step3. both optionals have value.
     * @tc.expected: use effect is true and effect type is default.
     */
    ViewAbstractModelStatic::SetUseEffect(AceType::RawPtr(frameNode), true, EffectType::DEFAULT);
    ASSERT_TRUE(renderContext->GetUseEffect().has_value());
    EXPECT_TRUE(renderContext->GetUseEffect().value());
    ASSERT_TRUE(renderContext->GetUseEffectType().has_value());
    EXPECT_EQ(renderContext->GetUseEffectType().value(), EffectType::DEFAULT);

    /**
     * @tc.steps: step4. effect flag has value and effect type is empty.
     * @tc.expected: use effect is false and effect type is reset.
     */
    ViewAbstractModelStatic::SetUseEffect(AceType::RawPtr(frameNode), false, std::nullopt);
    ASSERT_TRUE(renderContext->GetUseEffect().has_value());
    EXPECT_FALSE(renderContext->GetUseEffect().value());
    EXPECT_FALSE(renderContext->GetUseEffectType().has_value());

    /**
     * @tc.steps: step5. effect flag is empty and effect type has value.
     * @tc.expected: use effect is reset and effect type is window effect.
     */
    ViewAbstractModelStatic::SetUseEffect(AceType::RawPtr(frameNode), std::nullopt, EffectType::WINDOW_EFFECT);
    EXPECT_FALSE(renderContext->GetUseEffect().has_value());
    ASSERT_TRUE(renderContext->GetUseEffectType().has_value());
    EXPECT_EQ(renderContext->GetUseEffectType().value(), EffectType::WINDOW_EFFECT);
}

/**
 * @tc.name: SetOuterBorderWidthLpxAndValue001
 * @tc.desc: Test SetOuterBorderWidth with vp edges, empty edges and lpx edge.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetOuterBorderWidthLpxAndValue001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set outer border width with all vp edges.
     * @tc.expected: width property is stored and no lpx attribute is registered.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    BorderWidthProperty vpWidth;
    vpWidth.leftDimen = Dimension(STATIC_FOUR_FLOAT_ONE, DimensionUnit::VP);
    vpWidth.topDimen = Dimension(STATIC_FOUR_FLOAT_TWO, DimensionUnit::VP);
    vpWidth.rightDimen = Dimension(STATIC_FOUR_FLOAT_THREE, DimensionUnit::VP);
    vpWidth.bottomDimen = Dimension(STATIC_FOUR_FLOAT_FOUR, DimensionUnit::VP);
    vpWidth.multiValued = true;
    ViewAbstractModelStatic::SetOuterBorderWidth(AceType::RawPtr(frameNode), vpWidth);
    ASSERT_TRUE(renderContext->GetOuterBorderWidth().has_value());
    EXPECT_EQ(renderContext->GetOuterBorderWidth().value(), vpWidth);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_OUTER_BORDER_WIDTH), 0);

    /**
     * @tc.steps: step2. set outer border width with all edges empty.
     * @tc.expected: property is still stored and no lpx attribute is registered.
     */
    auto emptyNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 1);
    ASSERT_NE(emptyNode, nullptr);
    auto emptyContext = emptyNode->GetRenderContext();
    ASSERT_NE(emptyContext, nullptr);
    BorderWidthProperty emptyWidth;
    ViewAbstractModelStatic::SetOuterBorderWidth(AceType::RawPtr(emptyNode), emptyWidth);
    ASSERT_TRUE(emptyContext->GetOuterBorderWidth().has_value());
    EXPECT_EQ(emptyContext->GetOuterBorderWidth().value(), emptyWidth);
    EXPECT_EQ(emptyNode->lpxAttributes_.count(LpxAttribute::LPX_OUTER_BORDER_WIDTH), 0);

    /**
     * @tc.steps: step3. set outer border width with left edge in lpx.
     * @tc.expected: property is stored and lpx attribute is registered.
     */
    auto lpxNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 2);
    ASSERT_NE(lpxNode, nullptr);
    auto lpxContext = lpxNode->GetRenderContext();
    ASSERT_NE(lpxContext, nullptr);
    BorderWidthProperty lpxWidth = vpWidth;
    lpxWidth.leftDimen = Dimension(STATIC_FOUR_FLOAT_ONE, DimensionUnit::LPX);
    ViewAbstractModelStatic::SetOuterBorderWidth(AceType::RawPtr(lpxNode), lpxWidth);
    ASSERT_TRUE(lpxContext->GetOuterBorderWidth().has_value());
    EXPECT_EQ(lpxContext->GetOuterBorderWidth().value(), lpxWidth);
    EXPECT_EQ(lpxNode->lpxAttributes_.count(LpxAttribute::LPX_OUTER_BORDER_WIDTH), 1);
}

/**
 * @tc.name: SetOuterBorderRadiusLpxAndValue001
 * @tc.desc: Test SetOuterBorderRadius with vp corners, empty corners and lpx corner.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetOuterBorderRadiusLpxAndValue001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set outer border radius with all vp corners.
     * @tc.expected: radius property is stored and no lpx attribute is registered.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    BorderRadiusProperty vpRadius;
    vpRadius.radiusTopLeft = Dimension(STATIC_FOUR_FLOAT_ONE, DimensionUnit::VP);
    vpRadius.radiusTopRight = Dimension(STATIC_FOUR_FLOAT_TWO, DimensionUnit::VP);
    vpRadius.radiusBottomRight = Dimension(STATIC_FOUR_FLOAT_THREE, DimensionUnit::VP);
    vpRadius.radiusBottomLeft = Dimension(STATIC_FOUR_FLOAT_FOUR, DimensionUnit::VP);
    vpRadius.multiValued = true;
    ViewAbstractModelStatic::SetOuterBorderRadius(AceType::RawPtr(frameNode), vpRadius);
    ASSERT_TRUE(renderContext->GetOuterBorderRadius().has_value());
    EXPECT_EQ(renderContext->GetOuterBorderRadius().value(), vpRadius);
    EXPECT_EQ(frameNode->lpxAttributes_.count(LpxAttribute::LPX_OUTER_BORDER_RADIUS), 0);

    /**
     * @tc.steps: step2. set outer border radius with all corners empty.
     * @tc.expected: property is still stored and no lpx attribute is registered.
     */
    auto emptyNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 1);
    ASSERT_NE(emptyNode, nullptr);
    auto emptyContext = emptyNode->GetRenderContext();
    ASSERT_NE(emptyContext, nullptr);
    BorderRadiusProperty emptyRadius;
    ViewAbstractModelStatic::SetOuterBorderRadius(AceType::RawPtr(emptyNode), emptyRadius);
    ASSERT_TRUE(emptyContext->GetOuterBorderRadius().has_value());
    EXPECT_EQ(emptyContext->GetOuterBorderRadius().value(), emptyRadius);
    EXPECT_EQ(emptyNode->lpxAttributes_.count(LpxAttribute::LPX_OUTER_BORDER_RADIUS), 0);

    /**
     * @tc.steps: step3. set outer border radius with top left corner in lpx.
     * @tc.expected: property is stored and lpx attribute is registered.
     */
    auto lpxNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 2);
    ASSERT_NE(lpxNode, nullptr);
    auto lpxContext = lpxNode->GetRenderContext();
    ASSERT_NE(lpxContext, nullptr);
    BorderRadiusProperty lpxRadius = vpRadius;
    lpxRadius.radiusTopLeft = Dimension(STATIC_FOUR_FLOAT_ONE, DimensionUnit::LPX);
    ViewAbstractModelStatic::SetOuterBorderRadius(AceType::RawPtr(lpxNode), lpxRadius);
    ASSERT_TRUE(lpxContext->GetOuterBorderRadius().has_value());
    EXPECT_EQ(lpxContext->GetOuterBorderRadius().value(), lpxRadius);
    EXPECT_EQ(lpxNode->lpxAttributes_.count(LpxAttribute::LPX_OUTER_BORDER_RADIUS), 1);
}

/**
 * @tc.name: SetLightPositionOptionalCombos001
 * @tc.desc: Test SetLightPosition with all set, each side empty and all empty.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetLightPositionOptionalCombos001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    CalcDimension posX(STATIC_FOUR_FLOAT_ONE, DimensionUnit::VP);
    CalcDimension posY(STATIC_FOUR_FLOAT_TWO, DimensionUnit::VP);
    CalcDimension posZ(STATIC_FOUR_FLOAT_THREE, DimensionUnit::VP);

    /**
     * @tc.steps: step2. set light position with all three optionals set.
     * @tc.expected: light position is stored with given coordinates.
     */
    ViewAbstractModelStatic::SetLightPosition(AceType::RawPtr(frameNode), posX, posY, posZ);
    ASSERT_TRUE(renderContext->GetLightPosition().has_value());
    EXPECT_EQ(renderContext->GetLightPosition().value().x, posX);
    EXPECT_EQ(renderContext->GetLightPosition().value().y, posY);
    EXPECT_EQ(renderContext->GetLightPosition().value().z, posZ);

    /**
     * @tc.steps: step3. set light position with position x empty.
     * @tc.expected: light position is reset.
     */
    ViewAbstractModelStatic::SetLightPosition(AceType::RawPtr(frameNode), std::nullopt, posY, posZ);
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());

    /**
     * @tc.steps: step4. set light position with position y empty.
     * @tc.expected: light position is reset.
     */
    ViewAbstractModelStatic::SetLightPosition(AceType::RawPtr(frameNode), posX, std::nullopt, posZ);
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());

    /**
     * @tc.steps: step5. set light position with position z empty.
     * @tc.expected: light position is reset.
     */
    ViewAbstractModelStatic::SetLightPosition(AceType::RawPtr(frameNode), posX, posY, std::nullopt);
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());

    /**
     * @tc.steps: step6. set light position with all optionals empty.
     * @tc.expected: light position keeps reset.
     */
    ViewAbstractModelStatic::SetLightPosition(
        AceType::RawPtr(frameNode), std::nullopt, std::nullopt, std::nullopt);
    EXPECT_FALSE(renderContext->GetLightPosition().has_value());
}

/**
 * @tc.name: SetLightIntensityAndColorStates001
 * @tc.desc: Test SetLightIntensity and SetLightColor with value and empty optional.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetLightIntensityAndColorStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set light intensity with value, then with empty optional.
     * @tc.expected: intensity is stored then reset.
     */
    ViewAbstractModelStatic::SetLightIntensity(AceType::RawPtr(frameNode), STATIC_FOUR_BRIGHTNESS);
    ASSERT_TRUE(renderContext->GetLightIntensity().has_value());
    EXPECT_EQ(renderContext->GetLightIntensity().value(), STATIC_FOUR_BRIGHTNESS);

    ViewAbstractModelStatic::SetLightIntensity(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetLightIntensity().has_value());

    /**
     * @tc.steps: step3. set light color with value, then with empty optional.
     * @tc.expected: color is stored then reset.
     */
    ViewAbstractModelStatic::SetLightColor(AceType::RawPtr(frameNode), Color::BLUE);
    ASSERT_TRUE(renderContext->GetLightColor().has_value());
    EXPECT_EQ(renderContext->GetLightColor().value(), Color::BLUE);

    ViewAbstractModelStatic::SetLightColor(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetLightColor().has_value());
}

/**
 * @tc.name: SetBackgroundImageSetAndReset001
 * @tc.desc: Test SetBackgroundImage with value and empty optional.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetBackgroundImageSetAndReset001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set background image with source info.
     * @tc.expected: source info is stored on render context.
     */
    ImageSourceInfo src(STATIC_FOUR_BG_SRC, "bundleFour", "moduleFour");
    ViewAbstractModelStatic::SetBackgroundImage(AceType::RawPtr(frameNode), src);
    ASSERT_TRUE(renderContext->GetBackgroundImage().has_value());
    EXPECT_EQ(renderContext->GetBackgroundImage().value().GetSrc(), STATIC_FOUR_BG_SRC);

    /**
     * @tc.steps: step3. set background image with empty optional.
     * @tc.expected: background image is reset.
     */
    ViewAbstractModelStatic::SetBackgroundImage(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetBackgroundImage().has_value());
}

/**
 * @tc.name: SetBackgroundImageRepeatSetAndReset001
 * @tc.desc: Test SetBackgroundImageRepeat with value and empty optional.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetBackgroundImageRepeatSetAndReset001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set background image repeat with repeat x.
     * @tc.expected: repeat mode is stored on render context.
     */
    ViewAbstractModelStatic::SetBackgroundImageRepeat(AceType::RawPtr(frameNode), ImageRepeat::REPEAT_X);
    ASSERT_TRUE(renderContext->GetBackgroundImageRepeat().has_value());
    EXPECT_EQ(renderContext->GetBackgroundImageRepeat().value(), ImageRepeat::REPEAT_X);

    /**
     * @tc.steps: step3. set background image repeat with empty optional.
     * @tc.expected: repeat mode is reset.
     */
    ViewAbstractModelStatic::SetBackgroundImageRepeat(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetBackgroundImageRepeat().has_value());
}

/**
 * @tc.name: SetRotateVectorCombos001
 * @tc.desc: Test SetRotate with wrong size, all empty, partially set and mixed vectors.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetRotateVectorCombos001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set rotate with a vector whose size is not five.
     * @tc.expected: early return keeps rotate unset.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    std::vector<std::optional<float>> wrongSize = {
        STATIC_FOUR_FLOAT_ONE, STATIC_FOUR_FLOAT_TWO, STATIC_FOUR_FLOAT_THREE, STATIC_FOUR_FLOAT_FOUR
    };
    ViewAbstractModelStatic::SetRotate(AceType::RawPtr(frameNode), wrongSize);
    EXPECT_FALSE(renderContext->GetTransformRotate().has_value());

    /**
     * @tc.steps: step2. set rotate with all five entries empty.
     * @tc.expected: z axis falls back to one, others keep zero.
     */
    std::vector<std::optional<float>> allEmpty(5, std::nullopt);
    ViewAbstractModelStatic::SetRotate(AceType::RawPtr(frameNode), allEmpty);
    ASSERT_TRUE(renderContext->GetTransformRotate().has_value());
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->x, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->y, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->z, 1.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->w, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->v, 0.0f);

    /**
     * @tc.steps: step3. set rotate with only x axis set.
     * @tc.expected: x keeps value and other entries fall back to zero.
     */
    std::vector<std::optional<float>> onlyX = {
        STATIC_FOUR_FLOAT_ONE, std::nullopt, std::nullopt, std::nullopt, std::nullopt
    };
    ViewAbstractModelStatic::SetRotate(AceType::RawPtr(frameNode), onlyX);
    ASSERT_TRUE(renderContext->GetTransformRotate().has_value());
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->x, STATIC_FOUR_FLOAT_ONE);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->y, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->z, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->w, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->v, 0.0f);

    /**
     * @tc.steps: step4. set rotate with y, angle and perspective entries set.
     * @tc.expected: missing entries fall back to zero and set entries are kept.
     */
    std::vector<std::optional<float>> mixed = {
        std::nullopt, STATIC_FOUR_FLOAT_TWO, std::nullopt, STATIC_FOUR_FLOAT_FOUR, STATIC_FOUR_FLOAT_FIVE
    };
    ViewAbstractModelStatic::SetRotate(AceType::RawPtr(frameNode), mixed);
    ASSERT_TRUE(renderContext->GetTransformRotate().has_value());
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->x, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->y, STATIC_FOUR_FLOAT_TWO);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->z, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->w, STATIC_FOUR_FLOAT_FOUR);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotate()->v, STATIC_FOUR_FLOAT_FIVE);
}

/**
 * @tc.name: SetRotateAngleVectorCombos001
 * @tc.desc: Test SetRotateAngle with wrong size, all empty and partially set vectors.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetRotateAngleVectorCombos001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. set rotate angle with a vector whose size is not four.
     * @tc.expected: early return keeps rotate angle unset.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    std::vector<std::optional<float>> wrongSize = {
        STATIC_FOUR_FLOAT_ONE, STATIC_FOUR_FLOAT_TWO, STATIC_FOUR_FLOAT_THREE,
        STATIC_FOUR_FLOAT_FOUR, STATIC_FOUR_FLOAT_FIVE
    };
    ViewAbstractModelStatic::SetRotateAngle(AceType::RawPtr(frameNode), wrongSize);
    EXPECT_FALSE(renderContext->GetTransformRotateAngle().has_value());

    /**
     * @tc.steps: step2. set rotate angle with all four entries empty.
     * @tc.expected: z axis falls back to one and angle keeps zero.
     */
    std::vector<std::optional<float>> allEmpty(4, std::nullopt);
    ViewAbstractModelStatic::SetRotateAngle(AceType::RawPtr(frameNode), allEmpty);
    ASSERT_TRUE(renderContext->GetTransformRotateAngle().has_value());
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->x, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->y, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->z, 1.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->w, 0.0f);

    /**
     * @tc.steps: step3. set rotate angle with only x axis set.
     * @tc.expected: x keeps value, y z fall back to zero and angle keeps zero.
     */
    std::vector<std::optional<float>> onlyX = { STATIC_FOUR_FLOAT_ONE, std::nullopt, std::nullopt, std::nullopt };
    ViewAbstractModelStatic::SetRotateAngle(AceType::RawPtr(frameNode), onlyX);
    ASSERT_TRUE(renderContext->GetTransformRotateAngle().has_value());
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->x, STATIC_FOUR_FLOAT_ONE);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->y, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->z, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->w, 0.0f);

    /**
     * @tc.steps: step4. set rotate angle with z axis and angle set.
     * @tc.expected: x y fall back to zero, z and angle keep values.
     */
    std::vector<std::optional<float>> zAndAngle = {
        std::nullopt, std::nullopt, STATIC_FOUR_FLOAT_THREE, STATIC_FOUR_FLOAT_FOUR
    };
    ViewAbstractModelStatic::SetRotateAngle(AceType::RawPtr(frameNode), zAndAngle);
    ASSERT_TRUE(renderContext->GetTransformRotateAngle().has_value());
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->x, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->y, 0.0f);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->z, STATIC_FOUR_FLOAT_THREE);
    EXPECT_FLOAT_EQ(renderContext->GetTransformRotateAngle()->w, STATIC_FOUR_FLOAT_FOUR);
}

/**
 * @tc.name: SetGrayScaleColorBlendBrightnessContrast001
 * @tc.desc: Test gray scale, color blend, brightness and contrast with value and empty optional.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetGrayScaleColorBlendBrightnessContrast001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set gray scale with value, then with empty optional.
     * @tc.expected: gray scale is stored then reset.
     */
    ViewAbstractModelStatic::SetGrayScale(
        AceType::RawPtr(frameNode), Dimension(STATIC_FOUR_GRAY_SCALE, DimensionUnit::PERCENT));
    ASSERT_TRUE(renderContext->GetFrontGrayScale().has_value());
    EXPECT_EQ(renderContext->GetFrontGrayScale().value(), Dimension(STATIC_FOUR_GRAY_SCALE, DimensionUnit::PERCENT));

    ViewAbstractModelStatic::SetGrayScale(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetFrontGrayScale().has_value());

    /**
     * @tc.steps: step3. set color blend with value, then with empty optional.
     * @tc.expected: color blend is stored then reset.
     */
    ViewAbstractModelStatic::SetColorBlend(AceType::RawPtr(frameNode), Color::BLUE);
    ASSERT_TRUE(renderContext->GetFrontColorBlend().has_value());
    EXPECT_EQ(renderContext->GetFrontColorBlend().value(), Color::BLUE);

    ViewAbstractModelStatic::SetColorBlend(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetFrontColorBlend().has_value());

    /**
     * @tc.steps: step4. set brightness with value, then with empty optional.
     * @tc.expected: brightness is stored then reset.
     */
    ViewAbstractModelStatic::SetBrightness(
        AceType::RawPtr(frameNode), Dimension(STATIC_FOUR_BRIGHTNESS, DimensionUnit::PERCENT));
    ASSERT_TRUE(renderContext->GetFrontBrightness().has_value());
    EXPECT_EQ(renderContext->GetFrontBrightness().value(), Dimension(STATIC_FOUR_BRIGHTNESS, DimensionUnit::PERCENT));

    ViewAbstractModelStatic::SetBrightness(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetFrontBrightness().has_value());

    /**
     * @tc.steps: step5. set contrast with value, then with empty optional.
     * @tc.expected: contrast is stored then reset.
     */
    ViewAbstractModelStatic::SetContrast(
        AceType::RawPtr(frameNode), Dimension(STATIC_FOUR_CONTRAST, DimensionUnit::PERCENT));
    ASSERT_TRUE(renderContext->GetFrontContrast().has_value());
    EXPECT_EQ(renderContext->GetFrontContrast().value(), Dimension(STATIC_FOUR_CONTRAST, DimensionUnit::PERCENT));

    ViewAbstractModelStatic::SetContrast(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetFrontContrast().has_value());
}

/**
 * @tc.name: SetInvertFloatAndOptionStates001
 * @tc.desc: Test SetInvert with float variant, option variant and empty optional.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetInvertFloatAndOptionStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set invert with float variant.
     * @tc.expected: float variant is stored on render context.
     */
    ViewAbstractModelStatic::SetInvert(AceType::RawPtr(frameNode), InvertVariant(STATIC_FOUR_INVERT));
    ASSERT_TRUE(renderContext->GetFrontInvert().has_value());
    EXPECT_TRUE(std::holds_alternative<float>(renderContext->GetFrontInvert().value()));
    EXPECT_FLOAT_EQ(std::get<float>(renderContext->GetFrontInvert().value()), STATIC_FOUR_INVERT);

    /**
     * @tc.steps: step3. set invert with invert option variant.
     * @tc.expected: option variant is stored on render context.
     */
    InvertOption invertOption;
    invertOption.low_ = 0.1f;
    invertOption.high_ = 0.9f;
    invertOption.threshold_ = 0.5f;
    invertOption.thresholdRange_ = 0.1f;
    ViewAbstractModelStatic::SetInvert(AceType::RawPtr(frameNode), InvertVariant(invertOption));
    ASSERT_TRUE(renderContext->GetFrontInvert().has_value());
    EXPECT_TRUE(std::holds_alternative<InvertOption>(renderContext->GetFrontInvert().value()));
    EXPECT_FLOAT_EQ(std::get<InvertOption>(renderContext->GetFrontInvert().value()).low_, invertOption.low_);

    /**
     * @tc.steps: step4. set invert with empty optional.
     * @tc.expected: invert falls back to zero float variant.
     */
    ViewAbstractModelStatic::SetInvert(AceType::RawPtr(frameNode), std::nullopt);
    ASSERT_TRUE(renderContext->GetFrontInvert().has_value());
    EXPECT_TRUE(std::holds_alternative<float>(renderContext->GetFrontInvert().value()));
    EXPECT_FLOAT_EQ(std::get<float>(renderContext->GetFrontInvert().value()), 0.0f);
}

/**
 * @tc.name: SetSphericalLightUpUseShadowBatching001
 * @tc.desc: Test spherical effect, light up effect and use shadow batching with value and empty optional.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetSphericalLightUpUseShadowBatching001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set spherical effect with value, then with empty optional.
     * @tc.expected: spherical effect is stored then reset.
     */
    ViewAbstractModelStatic::SetSphericalEffect(AceType::RawPtr(frameNode), STATIC_FOUR_SPHERICAL);
    ASSERT_TRUE(renderContext->GetSphericalEffect().has_value());
    EXPECT_DOUBLE_EQ(renderContext->GetSphericalEffect().value(), STATIC_FOUR_SPHERICAL);

    ViewAbstractModelStatic::SetSphericalEffect(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetSphericalEffect().has_value());

    /**
     * @tc.steps: step3. set light up effect with value, then with empty optional.
     * @tc.expected: light up effect is stored then reset.
     */
    ViewAbstractModelStatic::SetLightUpEffect(AceType::RawPtr(frameNode), STATIC_FOUR_LIGHT_UP);
    ASSERT_TRUE(renderContext->GetLightUpEffect().has_value());
    EXPECT_DOUBLE_EQ(renderContext->GetLightUpEffect().value(), STATIC_FOUR_LIGHT_UP);

    ViewAbstractModelStatic::SetLightUpEffect(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetLightUpEffect().has_value());

    /**
     * @tc.steps: step4. set use shadow batching with value, then with empty optional.
     * @tc.expected: flag is stored then reset.
     */
    ViewAbstractModelStatic::SetUseShadowBatching(AceType::RawPtr(frameNode), true);
    ASSERT_TRUE(renderContext->GetUseShadowBatching().has_value());
    EXPECT_TRUE(renderContext->GetUseShadowBatching().value());

    ViewAbstractModelStatic::SetUseShadowBatching(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetUseShadowBatching().has_value());
}

/**
 * @tc.name: SetLinearGradientBlurAndBackShadow001
 * @tc.desc: Test SetLinearGradientBlur with value and empty optional and SetBackShadow with vectors.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetLinearGradientBlurAndBackShadow001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set linear gradient blur with value, then with empty optional.
     * @tc.expected: blur parameter is stored then reset.
     */
    NG::LinearGradientBlurPara blurPara(Dimension(STATIC_FOUR_BLUR_RADIUS, DimensionUnit::VP),
        { { 0.0f, 0.1f }, { 1.0f, 0.3f } }, GradientDirection::LEFT);
    ViewAbstractModelStatic::SetLinearGradientBlur(AceType::RawPtr(frameNode), blurPara);
    ASSERT_TRUE(renderContext->GetLinearGradientBlur().has_value());
    EXPECT_TRUE(renderContext->GetLinearGradientBlur().value() == blurPara);

    ViewAbstractModelStatic::SetLinearGradientBlur(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_FALSE(renderContext->GetLinearGradientBlur().has_value());

    /**
     * @tc.steps: step3. set back shadow with an empty vector.
     * @tc.expected: back shadow keeps unset.
     */
    std::vector<Shadow> emptyShadows;
    ViewAbstractModelStatic::SetBackShadow(AceType::RawPtr(frameNode), emptyShadows);
    EXPECT_FALSE(renderContext->GetBackShadow().has_value());

    /**
     * @tc.steps: step4. set back shadow with two shadows.
     * @tc.expected: only the first shadow is stored.
     */
    Shadow firstShadow;
    firstShadow.SetColor(Color::RED);
    firstShadow.SetBlurRadius(STATIC_FOUR_BLUR_RADIUS);
    Shadow secondShadow;
    secondShadow.SetColor(Color::BLUE);
    secondShadow.SetBlurRadius(STATIC_FOUR_BLUR_RADIUS);
    std::vector<Shadow> shadows = { firstShadow, secondShadow };
    ViewAbstractModelStatic::SetBackShadow(AceType::RawPtr(frameNode), shadows);
    ASSERT_TRUE(renderContext->GetBackShadow().has_value());
    EXPECT_EQ(renderContext->GetBackShadow().value().GetColor(), Color::RED);
}

/**
 * @tc.name: SetDrawModifierAndResetOverlay001
 * @tc.desc: Test SetDrawModifier with modifier and null and ResetOverlayText with existing overlay text.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetDrawModifierAndResetOverlay001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set draw modifier with a valid modifier.
     * @tc.expected: extension handler is created and keeps the modifier.
     */
    auto drawModifier = AceType::MakeRefPtr<DrawModifier>();
    ASSERT_NE(drawModifier, nullptr);
    ViewAbstractModelStatic::SetDrawModifier(AceType::RawPtr(frameNode), drawModifier);
    ASSERT_NE(frameNode->GetExtensionHandler(), nullptr);
    EXPECT_TRUE(frameNode->GetExtensionHandler()->HasDrawModifier());

    /**
     * @tc.steps: step3. set draw modifier with null.
     * @tc.expected: extension handler keeps no modifier.
     */
    ViewAbstractModelStatic::SetDrawModifier(AceType::RawPtr(frameNode), nullptr);
    ASSERT_NE(frameNode->GetExtensionHandler(), nullptr);
    EXPECT_FALSE(frameNode->GetExtensionHandler()->HasDrawModifier());

    /**
     * @tc.steps: step4. prepare an overlay text then reset overlay text.
     * @tc.expected: overlay text is cleared by reset.
     */
    OverlayOptions overlayOptions;
    overlayOptions.content = STATIC_FOUR_OVERLAY_TEXT;
    renderContext->UpdateOverlayText(overlayOptions);
    ASSERT_TRUE(renderContext->GetOverlayText().has_value());

    renderContext->ResetOverlayText();
    EXPECT_FALSE(renderContext->GetOverlayText().has_value());
}

/**
 * @tc.name: SetTransform3DMatrixAndGeometryTransition001
 * @tc.desc: Test SetTransform3DMatrix with matrix and SetGeometryTransition with id.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetTransform3DMatrixAndGeometryTransition001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set transform 3d matrix with identity matrix.
     * @tc.expected: matrix is stored on render context.
     */
    Matrix4 matrix = Matrix4::CreateIdentity();
    ViewAbstractModelStatic::SetTransform3DMatrix(AceType::RawPtr(frameNode), matrix);
    ASSERT_TRUE(renderContext->GetTransform3DMatrix().has_value());
    EXPECT_TRUE(renderContext->GetTransform3DMatrix().value() == matrix);

    /**
     * @tc.steps: step3. set geometry transition with follow flag on first node.
     * @tc.expected: layout property keeps a geometry transition with given id.
     */
    ViewAbstractModelStatic::SetGeometryTransition(AceType::RawPtr(frameNode), STATIC_FOUR_GEOMETRY_ID, true, false);
    auto layoutProperty = frameNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    ASSERT_NE(layoutProperty->GetGeometryTransition(), nullptr);
    EXPECT_EQ(layoutProperty->GetGeometryTransition()->GetId(), STATIC_FOUR_GEOMETRY_ID);

    /**
     * @tc.steps: step4. set geometry transition with register flag on second node.
     * @tc.expected: second node keeps its own geometry transition id.
     */
    auto secondNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 1);
    ASSERT_NE(secondNode, nullptr);
    ViewAbstractModelStatic::SetGeometryTransition(
        AceType::RawPtr(secondNode), STATIC_FOUR_GEOMETRY_ID_TWO, false, true);
    auto secondLayoutProperty = secondNode->GetLayoutProperty();
    ASSERT_NE(secondLayoutProperty, nullptr);
    ASSERT_NE(secondLayoutProperty->GetGeometryTransition(), nullptr);
    EXPECT_EQ(secondLayoutProperty->GetGeometryTransition()->GetId(), STATIC_FOUR_GEOMETRY_ID_TWO);
}

/**
 * @tc.name: SetBackgroundEffectAndBlurStyleStates001
 * @tc.desc: Test SetBackgroundEffect and SetBackgroundBlurStyle with option states.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetBackgroundEffectAndBlurStyleStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node with pipeline attached.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto pipeline = AttachStaticFourPipeline(frameNode);
    ASSERT_NE(pipeline, nullptr);
    int32_t nodeId = frameNode->GetId();

    /**
     * @tc.steps: step2. set background effect with default policy.
     * @tc.expected: option is stored and window focus callback is not registered.
     */
    EffectOption effectOption;
    effectOption.radius = Dimension(STATIC_FOUR_EFFECT_RADIUS, DimensionUnit::VP);
    ViewAbstractModelStatic::SetBackgroundEffect(AceType::RawPtr(frameNode), effectOption, SysOptions());
    ASSERT_TRUE(renderContext->GetBackgroundEffect().has_value());
    EXPECT_EQ(renderContext->GetBackgroundEffect().value().radius,
        Dimension(STATIC_FOUR_EFFECT_RADIUS, DimensionUnit::VP));
    EXPECT_EQ(pipeline->onWindowFocusChangedCallbacks_.count(nodeId), 0);

    /**
     * @tc.steps: step3. set background effect with follows window active state policy.
     * @tc.expected: option is stored.
     */
    effectOption.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    ViewAbstractModelStatic::SetBackgroundEffect(AceType::RawPtr(frameNode), effectOption, std::nullopt);
    ASSERT_TRUE(renderContext->GetBackgroundEffect().has_value());
    EXPECT_EQ(renderContext->GetBackgroundEffect().value().radius,
        Dimension(STATIC_FOUR_EFFECT_RADIUS, DimensionUnit::VP));

    /**
     * @tc.steps: step4. set background effect with empty optional.
     * @tc.expected: default option is stored and window focus callback is removed.
     */
    ViewAbstractModelStatic::SetBackgroundEffect(AceType::RawPtr(frameNode), std::nullopt, SysOptions());
    ASSERT_TRUE(renderContext->GetBackgroundEffect().has_value());
    EXPECT_EQ(renderContext->GetBackgroundEffect().value().radius, Dimension(0.0, DimensionUnit::PX));
    EXPECT_EQ(pipeline->onWindowFocusChangedCallbacks_.count(nodeId), 0);

    /**
     * @tc.steps: step5. set background blur style with default policy.
     * @tc.expected: blur style is stored on render context.
     */
    BlurStyleOption bgBlurStyle;
    bgBlurStyle.blurStyle = BlurStyle::COMPONENT_THICK;
    ViewAbstractModelStatic::SetBackgroundBlurStyle(AceType::RawPtr(frameNode), bgBlurStyle, SysOptions());
    ASSERT_TRUE(renderContext->GetBackBlurStyle().has_value());
    EXPECT_EQ(renderContext->GetBackBlurStyle().value().blurStyle, BlurStyle::COMPONENT_THICK);

    /**
     * @tc.steps: step6. set background blur style with follows window active state policy.
     * @tc.expected: blur style is stored on render context.
     */
    bgBlurStyle.policy = BlurStyleActivePolicy::FOLLOWS_WINDOW_ACTIVE_STATE;
    ViewAbstractModelStatic::SetBackgroundBlurStyle(AceType::RawPtr(frameNode), bgBlurStyle, std::nullopt);
    ASSERT_TRUE(renderContext->GetBackBlurStyle().has_value());
    EXPECT_EQ(renderContext->GetBackBlurStyle().value().blurStyle, BlurStyle::COMPONENT_THICK);
}

/**
 * @tc.name: SetOnGestureRecognizerJudgeBeginAndTouchTest001
 * @tc.desc: Test SetOnGestureRecognizerJudgeBegin and SetOnTouchTestFunc with valid and null callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetOnGestureRecognizerJudgeBeginAndTouchTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and gesture hub.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    /**
     * @tc.steps: step2. set judge begin callback with inner gesture flag true.
     * @tc.expected: node records the inner flag and hub keeps the callback.
     */
    GestureRecognizerJudgeFunc judgeFunc = [](const std::shared_ptr<BaseGestureEvent>& info,
        const RefPtr<NGGestureRecognizer>& current, const std::list<WeakPtr<NGGestureRecognizer>>& others) {
        return GestureJudgeResult::REJECT;
    };
    ViewAbstractModelStatic::SetOnGestureRecognizerJudgeBegin(
        AceType::RawPtr(frameNode), std::move(judgeFunc), true);
    EXPECT_TRUE(frameNode->GetExposeInnerGestureFlag());
    EXPECT_TRUE(gestureHub->GetOnGestureRecognizerJudgeBegin());

    /**
     * @tc.steps: step3. set judge begin callback with null callback and flag false.
     * @tc.expected: node clears the inner flag and hub keeps no callback.
     */
    GestureRecognizerJudgeFunc nullJudgeFunc = nullptr;
    ViewAbstractModelStatic::SetOnGestureRecognizerJudgeBegin(
        AceType::RawPtr(frameNode), std::move(nullJudgeFunc), false);
    EXPECT_FALSE(frameNode->GetExposeInnerGestureFlag());
    EXPECT_FALSE(gestureHub->GetOnGestureRecognizerJudgeBegin());

    /**
     * @tc.steps: step4. set touch test callback with a valid callback.
     * @tc.expected: callback is stored and returns the configured touch result.
     */
    OnChildTouchTestFunc touchFunc = [](const std::vector<TouchTestInfo>& touchInfo) {
        TouchResult result;
        result.strategy = TouchTestStrategy::FORWARD;
        result.id = STATIC_FOUR_TOUCH_ID;
        return result;
    };
    ViewAbstractModelStatic::SetOnTouchTestFunc(AceType::RawPtr(frameNode), std::move(touchFunc));
    const auto& storedTouchFunc = gestureHub->GetOnTouchTestFunc();
    ASSERT_TRUE(storedTouchFunc);
    TouchResult touchResult = storedTouchFunc({});
    EXPECT_EQ(touchResult.strategy, TouchTestStrategy::FORWARD);
    EXPECT_EQ(touchResult.id, STATIC_FOUR_TOUCH_ID);

    /**
     * @tc.steps: step5. set touch test callback with null callback.
     * @tc.expected: hub keeps no touch test callback.
     */
    OnChildTouchTestFunc nullTouchFunc = nullptr;
    ViewAbstractModelStatic::SetOnTouchTestFunc(AceType::RawPtr(frameNode), std::move(nullTouchFunc));
    EXPECT_FALSE(gestureHub->GetOnTouchTestFunc());
}

/**
 * @tc.name: SetAgentControlModeAndInspectorLabel001
 * @tc.desc: Test SetAgentControlMode with value and empty optional and SetInspectorLabelSta with label.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetAgentControlModeAndInspectorLabel001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);

    /**
     * @tc.steps: step2. set agent control mode with deny value, then with empty optional.
     * @tc.expected: mode is deny then falls back to allow.
     */
    ViewAbstractModelStatic::SetAgentControlMode(AceType::RawPtr(frameNode), AgentControlMode::DENY);
    EXPECT_EQ(frameNode->GetAgentControlMode(), AgentControlMode::DENY);

    ViewAbstractModelStatic::SetAgentControlMode(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_EQ(frameNode->GetAgentControlMode(), AgentControlMode::ALLOW);

    /**
     * @tc.steps: step3. set inspector label on the node.
     * @tc.expected: label is stored on the ui node.
     */
    ViewAbstractModelStatic::SetInspectorLabelSta(AceType::RawPtr(frameNode), STATIC_FOUR_INSPECTOR_LABEL);
    EXPECT_EQ(frameNode->GetInspectorLabel(), STATIC_FOUR_INSPECTOR_LABEL);
}

/**
 * @tc.name: SetCenterGravitySyncModeBarEffect001
 * @tc.desc: Test SetCenterGravityOptions, SetBackgroundImageSyncMode and SetSystemBarEffect.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetCenterGravitySyncModeBarEffect001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set center gravity options.
     * @tc.expected: options are stored on render context.
     */
    CenterGravityOptions centerGravityOptions;
    centerGravityOptions.gravityCenter = true;
    centerGravityOptions.gravityIntensity = STATIC_FOUR_GRAVITY_INTENSITY;
    ViewAbstractModelStatic::SetCenterGravityOptions(AceType::RawPtr(frameNode), centerGravityOptions);
    ASSERT_TRUE(renderContext->GetCenterGravityOptions().has_value());
    EXPECT_TRUE(renderContext->GetCenterGravityOptions().value().gravityCenter);
    EXPECT_FLOAT_EQ(
        renderContext->GetCenterGravityOptions().value().gravityIntensity, STATIC_FOUR_GRAVITY_INTENSITY);

    /**
     * @tc.steps: step3. set background image sync mode with true.
     * @tc.expected: sync mode is stored as true.
     */
    ViewAbstractModelStatic::SetBackgroundImageSyncMode(AceType::RawPtr(frameNode), true);
    ASSERT_TRUE(renderContext->GetBackgroundImageSyncMode().has_value());
    EXPECT_TRUE(renderContext->GetBackgroundImageSyncMode().value());

    /**
     * @tc.steps: step4. set background image sync mode with false.
     * @tc.expected: sync mode is updated to false.
     */
    ViewAbstractModelStatic::SetBackgroundImageSyncMode(AceType::RawPtr(frameNode), false);
    ASSERT_TRUE(renderContext->GetBackgroundImageSyncMode().has_value());
    EXPECT_FALSE(renderContext->GetBackgroundImageSyncMode().value());

    /**
     * @tc.steps: step5. set system bar effect with true.
     * @tc.expected: system bar effect flag is stored as true.
     */
    ViewAbstractModelStatic::SetSystemBarEffect(AceType::RawPtr(frameNode), true);
    ASSERT_TRUE(renderContext->GetSystemBarEffect().has_value());
    EXPECT_TRUE(renderContext->GetSystemBarEffect().value());
}

/**
 * @tc.name: SetOpacityAndBlendApplyTypeStates001
 * @tc.desc: Test SetOpacity with value and empty optional and SetBlendApplyType with value and empty optional.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetOpacityAndBlendApplyTypeStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set opacity with value, then with empty optional.
     * @tc.expected: opacity is stored then falls back to one.
     */
    ViewAbstractModelStatic::SetOpacity(AceType::RawPtr(frameNode), STATIC_FOUR_OPACITY);
    EXPECT_DOUBLE_EQ(renderContext->GetOpacityValue(1.0), STATIC_FOUR_OPACITY);

    ViewAbstractModelStatic::SetOpacity(AceType::RawPtr(frameNode), std::nullopt);
    EXPECT_DOUBLE_EQ(renderContext->GetOpacityValue(1.0), 1.0);

    /**
     * @tc.steps: step3. set blend apply type with offscreen, then with empty optional.
     * @tc.expected: apply type is offscreen then falls back to fast.
     */
    ViewAbstractModelStatic::SetBlendApplyType(AceType::RawPtr(frameNode), BlendApplyType::OFFSCREEN);
    ASSERT_TRUE(renderContext->GetBackBlendApplyType().has_value());
    EXPECT_EQ(renderContext->GetBackBlendApplyType().value(), BlendApplyType::OFFSCREEN);

    ViewAbstractModelStatic::SetBlendApplyType(AceType::RawPtr(frameNode), std::nullopt);
    ASSERT_TRUE(renderContext->GetBackBlendApplyType().has_value());
    EXPECT_EQ(renderContext->GetBackBlendApplyType().value(), BlendApplyType::FAST);
}

/**
 * @tc.name: SetWidthHeightUnits001
 * @tc.desc: Test SetWidth and SetHeight with calc, none and vp units and SetMinWidth/SetMinHeight with calc and vp.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetWidthHeightUnits001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and layout property.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);

    /**
     * @tc.steps: step2. set width with calc unit.
     * @tc.expected: calc string is stored in ideal size width.
     */
    ViewAbstractModelStatic::SetWidth(
        AceType::RawPtr(frameNode), CalcDimension(STATIC_FOUR_CALC_WIDTH, DimensionUnit::CALC));
    auto&& layoutConstraint = layoutProperty->GetCalcLayoutConstraint();
    ASSERT_NE(layoutConstraint, nullptr);
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    EXPECT_EQ(layoutConstraint->selfIdealSize->Width(), CalcLength(STATIC_FOUR_CALC_WIDTH));

    /**
     * @tc.steps: step3. set width with vp unit.
     * @tc.expected: numeric value is stored in ideal size width.
     */
    ViewAbstractModelStatic::SetWidth(
        AceType::RawPtr(frameNode), CalcDimension(STATIC_FOUR_FLOAT_FIVE, DimensionUnit::VP));
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    EXPECT_EQ(layoutConstraint->selfIdealSize->Width(),
        CalcLength(Dimension(STATIC_FOUR_FLOAT_FIVE, DimensionUnit::VP)));

    /**
     * @tc.steps: step4. set height with calc unit and vp unit.
     * @tc.expected: height stores calc string then numeric value.
     */
    ViewAbstractModelStatic::SetHeight(
        AceType::RawPtr(frameNode), CalcDimension(STATIC_FOUR_CALC_HEIGHT, DimensionUnit::CALC));
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    EXPECT_EQ(layoutConstraint->selfIdealSize->Height(), CalcLength(STATIC_FOUR_CALC_HEIGHT));

    ViewAbstractModelStatic::SetHeight(
        AceType::RawPtr(frameNode), CalcDimension(STATIC_FOUR_FLOAT_FOUR, DimensionUnit::VP));
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    EXPECT_EQ(layoutConstraint->selfIdealSize->Height(),
        CalcLength(Dimension(STATIC_FOUR_FLOAT_FOUR, DimensionUnit::VP)));

    /**
     * @tc.steps: step5. set height with none unit.
     * @tc.expected: user defined height is cleared and width keeps value.
     */
    ViewAbstractModelStatic::SetHeight(AceType::RawPtr(frameNode), CalcDimension(0.0, DimensionUnit::NONE));
    ASSERT_TRUE(layoutConstraint->selfIdealSize.has_value());
    EXPECT_TRUE(layoutConstraint->selfIdealSize->Width().has_value());
    EXPECT_EQ(layoutConstraint->selfIdealSize->Width(),
        CalcLength(Dimension(STATIC_FOUR_FLOAT_FIVE, DimensionUnit::VP)));
    EXPECT_FALSE(layoutConstraint->selfIdealSize->Height().has_value());

    /**
     * @tc.steps: step6. set min width with calc unit and vp unit.
     * @tc.expected: min size stores calc string then numeric value.
     */
    ViewAbstractModelStatic::SetMinWidth(
        AceType::RawPtr(frameNode), CalcDimension(STATIC_FOUR_CALC_MIN_WIDTH, DimensionUnit::CALC));
    ASSERT_TRUE(layoutConstraint->minSize.has_value());
    EXPECT_EQ(layoutConstraint->minSize->Width(), CalcLength(STATIC_FOUR_CALC_MIN_WIDTH));

    ViewAbstractModelStatic::SetMinWidth(
        AceType::RawPtr(frameNode), CalcDimension(STATIC_FOUR_FLOAT_TWO, DimensionUnit::VP));
    ASSERT_TRUE(layoutConstraint->minSize.has_value());
    EXPECT_EQ(layoutConstraint->minSize->Width(), CalcLength(Dimension(STATIC_FOUR_FLOAT_TWO, DimensionUnit::VP)));

    /**
     * @tc.steps: step7. set min height with calc unit and vp unit.
     * @tc.expected: min size stores calc string then numeric value.
     */
    ViewAbstractModelStatic::SetMinHeight(
        AceType::RawPtr(frameNode), CalcDimension(STATIC_FOUR_CALC_MIN_HEIGHT, DimensionUnit::CALC));
    ASSERT_TRUE(layoutConstraint->minSize.has_value());
    EXPECT_EQ(layoutConstraint->minSize->Height(), CalcLength(STATIC_FOUR_CALC_MIN_HEIGHT));

    ViewAbstractModelStatic::SetMinHeight(
        AceType::RawPtr(frameNode), CalcDimension(STATIC_FOUR_FLOAT_THREE, DimensionUnit::VP));
    ASSERT_TRUE(layoutConstraint->minSize.has_value());
    EXPECT_EQ(layoutConstraint->minSize->Height(), CalcLength(Dimension(STATIC_FOUR_FLOAT_THREE, DimensionUnit::VP)));
}

/**
 * @tc.name: CreateAndCancelPropertyAnimation001
 * @tc.desc: Test CreatePropertyAnimation, CancelPropertyAnimations and GetRenderNodePropertyValue.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, CreateAndCancelPropertyAnimation001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. call create property animation with null node.
     * @tc.expected: returns false without crash.
     */
    AnimationOption option;
    EXPECT_FALSE(ViewAbstractModelStatic::CreatePropertyAnimation(
        nullptr, AnimationPropertyType::ROTATION, { 1.0f }, { 2.0f }, option));

    /**
     * @tc.steps: step2. call create property animation with values on a valid node.
     * @tc.expected: returns false because no animation is generated in test environment.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    EXPECT_FALSE(ViewAbstractModelStatic::CreatePropertyAnimation(
        AceType::RawPtr(frameNode), AnimationPropertyType::ROTATION, { 1.0f }, { 2.0f }, option));

    /**
     * @tc.steps: step3. call create property animation with empty start value and finish callback.
     * @tc.expected: returns false because no animation is generated in test environment.
     */
    bool finishCalled = false;
    AnimationOption finishOption;
    finishOption.SetOnFinishEvent([&finishCalled]() { finishCalled = true; });
    EXPECT_FALSE(ViewAbstractModelStatic::CreatePropertyAnimation(
        AceType::RawPtr(frameNode), AnimationPropertyType::OPACITY, {}, { 2.0f }, finishOption));

    /**
     * @tc.steps: step4. call cancel property animations with null node, empty properties and normal properties.
     * @tc.expected: null node returns false, empty and normal properties return true.
     */
    EXPECT_FALSE(ViewAbstractModelStatic::CancelPropertyAnimations(
        nullptr, { AnimationPropertyType::ROTATION }));
    EXPECT_TRUE(ViewAbstractModelStatic::CancelPropertyAnimations(AceType::RawPtr(frameNode), {}));
    EXPECT_TRUE(ViewAbstractModelStatic::CancelPropertyAnimations(
        AceType::RawPtr(frameNode), { AnimationPropertyType::ROTATION, AnimationPropertyType::SCALE }));

    /**
     * @tc.steps: step5. call get render node property value with null node and valid node.
     * @tc.expected: both return empty vector because base render context has no value.
     */
    EXPECT_TRUE(ViewAbstractModelStatic::GetRenderNodePropertyValue(nullptr, AnimationPropertyType::OPACITY).empty());
    EXPECT_TRUE(
        ViewAbstractModelStatic::GetRenderNodePropertyValue(AceType::RawPtr(frameNode), AnimationPropertyType::OPACITY)
            .empty());
}

/**
 * @tc.name: GetSheetContextAndDismissStates001
 * @tc.desc: Test GetSheetContext with instance id set and unset, dismiss paths and BindSheet early returns.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, GetSheetContextAndDismissStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get sheet context with instance id set.
     * @tc.expected: no container matches the instance id so context is null.
     */
    NG::SheetStyle sheetStyle;
    sheetStyle.instanceId = 30099;
    EXPECT_EQ(ViewAbstractModelStatic::GetSheetContext(sheetStyle), nullptr);

    /**
     * @tc.steps: step2. get sheet context without instance id.
     * @tc.expected: no current container is available so context is null.
     */
    NG::SheetStyle defaultStyle;
    EXPECT_EQ(ViewAbstractModelStatic::GetSheetContext(defaultStyle), nullptr);

    /**
     * @tc.steps: step3. call dismiss sheet static and sheet spring back static without any sheet.
     * @tc.expected: both return early through the null sheet guard without crash.
     */
    ViewAbstractModelStatic::DismissSheetStatic();
    ViewAbstractModelStatic::SheetSpringBackStatic();

    /**
     * @tc.steps: step4. call dismiss content cover without current context.
     * @tc.expected: early return without crash.
     */
    ViewAbstractModelStatic::DismissContentCoverStatic();

    /**
     * @tc.steps: step5. bind sheet with null target node.
     * @tc.expected: early return without crash.
     */
    std::function<void(const std::string&)> callback = nullptr;
    std::function<void()> buildFunc = nullptr;
    std::function<void()> titleBuildFunc = nullptr;
    std::function<void()> onAppear = nullptr;
    std::function<void()> onDisappear = nullptr;
    std::function<void()> shouldDismiss = nullptr;
    std::function<void(const int32_t info)> onWillDismiss = nullptr;
    std::function<void()> onWillAppear = nullptr;
    std::function<void()> onWillDisappear = nullptr;
    std::function<void(const float)> onHeightDidChange = nullptr;
    std::function<void(const float)> onDetentsDidChange = nullptr;
    std::function<void(const float)> onWidthDidChange = nullptr;
    std::function<void(const float)> onTypeDidChange = nullptr;
    std::function<void()> sheetSpringBack = nullptr;
    ViewAbstractModelStatic::BindSheet(nullptr, true, std::move(callback), std::move(buildFunc),
        std::move(titleBuildFunc), defaultStyle, std::move(onAppear), std::move(onDisappear),
        std::move(shouldDismiss), std::move(onWillDismiss), std::move(onWillAppear), std::move(onWillDisappear),
        std::move(onHeightDidChange), std::move(onDetentsDidChange), std::move(onWidthDidChange),
        std::move(onTypeDidChange), std::move(sheetSpringBack));
}

/**
 * @tc.name: BindSheetStyleStates002
 * @tc.desc: Test BindSheet with style variants on a valid node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, BindSheetStyleStates002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. bind sheet with a style without instance id and with instance id plus subwindow flag.
     * @tc.expected: sheet context is null so binding stops before overlay handling.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    NG::SheetStyle defaultStyle;
    std::function<void(const std::string&)> secondCallback = nullptr;
    std::function<void()> secondBuildFunc = []() {};
    std::function<void()> secondTitleFunc = nullptr;
    std::function<void()> secondOnAppear = nullptr;
    std::function<void()> secondOnDisappear = nullptr;
    std::function<void()> secondShouldDismiss = nullptr;
    std::function<void(const int32_t info)> secondOnWillDismiss = nullptr;
    std::function<void()> secondOnWillAppear = nullptr;
    std::function<void()> secondOnWillDisappear = nullptr;
    std::function<void(const float)> secondOnHeightDidChange = nullptr;
    std::function<void(const float)> secondOnDetentsDidChange = nullptr;
    std::function<void(const float)> secondOnWidthDidChange = nullptr;
    std::function<void(const float)> secondOnTypeDidChange = nullptr;
    std::function<void()> secondSpringBack = nullptr;
    ViewAbstractModelStatic::BindSheet(AceType::RawPtr(frameNode), true, std::move(secondCallback),
        std::move(secondBuildFunc), std::move(secondTitleFunc), defaultStyle, std::move(secondOnAppear),
        std::move(secondOnDisappear), std::move(secondShouldDismiss), std::move(secondOnWillDismiss),
        std::move(secondOnWillAppear), std::move(secondOnWillDisappear), std::move(secondOnHeightDidChange),
        std::move(secondOnDetentsDidChange), std::move(secondOnWidthDidChange), std::move(secondOnTypeDidChange),
        std::move(secondSpringBack));

    NG::SheetStyle subwindowStyle;
    subwindowStyle.instanceId = 30098;
    subwindowStyle.showInSubWindow = true;
    std::function<void(const std::string&)> thirdCallback = nullptr;
    std::function<void()> thirdBuildFunc = []() {};
    std::function<void()> thirdTitleFunc = nullptr;
    std::function<void()> thirdOnAppear = nullptr;
    std::function<void()> thirdOnDisappear = nullptr;
    std::function<void()> thirdShouldDismiss = nullptr;
    std::function<void(const int32_t info)> thirdOnWillDismiss = nullptr;
    std::function<void()> thirdOnWillAppear = nullptr;
    std::function<void()> thirdOnWillDisappear = nullptr;
    std::function<void(const float)> thirdOnHeightDidChange = nullptr;
    std::function<void(const float)> thirdOnDetentsDidChange = nullptr;
    std::function<void(const float)> thirdOnWidthDidChange = nullptr;
    std::function<void(const float)> thirdOnTypeDidChange = nullptr;
    std::function<void()> thirdSpringBack = nullptr;
    ViewAbstractModelStatic::BindSheet(AceType::RawPtr(frameNode), true, std::move(thirdCallback),
        std::move(thirdBuildFunc), std::move(thirdTitleFunc), subwindowStyle, std::move(thirdOnAppear),
        std::move(thirdOnDisappear), std::move(thirdShouldDismiss), std::move(thirdOnWillDismiss),
        std::move(thirdOnWillAppear), std::move(thirdOnWillDisappear), std::move(thirdOnHeightDidChange),
        std::move(thirdOnDetentsDidChange), std::move(thirdOnWidthDidChange), std::move(thirdOnTypeDidChange),
        std::move(thirdSpringBack));
}

/**
 * @tc.name: SetKeyboardShortcutMultiKeyStates001
 * @tc.desc: Test SetKeyboardShortcut with null pipeline, null event manager, repeated modifier and multi char value.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetKeyboardShortcutMultiKeyStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. register shortcut on a node without pipeline.
     * @tc.expected: early return keeps shortcut unset.
     */
    auto noPipelineNode = CreateStaticFourFrameNode();
    ASSERT_NE(noPipelineNode, nullptr);
    std::vector<ModifierKey> keys = { ModifierKey::CTRL };
    std::function<void()> action = []() {};
    ViewAbstractModelStatic::SetKeyboardShortcut(
        AceType::RawPtr(noPipelineNode), "C", keys, std::move(action));
    auto noPipelineHub = noPipelineNode->GetEventHub<EventHub>();
    ASSERT_NE(noPipelineHub, nullptr);
    EXPECT_FALSE(noPipelineHub->HasKeyboardShortcut());

    /**
     * @tc.steps: step2. register shortcut with a pipeline that has no event manager.
     * @tc.expected: early return keeps shortcut unset.
     */
    auto noEventManagerNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 1);
    ASSERT_NE(noEventManagerNode, nullptr);
    auto emptyPipeline = AceType::MakeRefPtr<NG::PipelineContext>();
    ASSERT_NE(emptyPipeline, nullptr);
    emptyPipeline->eventManager_ = nullptr;
    noEventManagerNode->context_ = AceType::RawPtr(emptyPipeline);
    std::function<void()> secondAction = []() {};
    ViewAbstractModelStatic::SetKeyboardShortcut(
        AceType::RawPtr(noEventManagerNode), "C", keys, std::move(secondAction));
    auto noEventManagerHub = noEventManagerNode->GetEventHub<EventHub>();
    ASSERT_NE(noEventManagerHub, nullptr);
    EXPECT_FALSE(noEventManagerHub->HasKeyboardShortcut());

    /**
     * @tc.steps: step3. register shortcut with repeated ctrl modifiers and multi char value.
     * @tc.expected: key value is zero so registration is skipped.
     */
    auto frameNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 2);
    ASSERT_NE(frameNode, nullptr);
    auto pipeline = AttachStaticFourPipeline(frameNode);
    ASSERT_NE(pipeline->GetEventManager(), nullptr);
    std::vector<ModifierKey> repeatedKeys = { ModifierKey::CTRL, ModifierKey::CTRL };
    std::function<void()> repeatedAction = []() {};
    ViewAbstractModelStatic::SetKeyboardShortcut(
        AceType::RawPtr(frameNode), "AB", repeatedKeys, std::move(repeatedAction));
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_FALSE(eventHub->HasKeyboardShortcut());

    /**
     * @tc.steps: step4. register multi char value without modifier keys.
     * @tc.expected: value is registered with zero key value and stored in upper case.
     */
    std::vector<ModifierKey> emptyKeys;
    std::function<void()> multiCharAction = []() {};
    ViewAbstractModelStatic::SetKeyboardShortcut(
        AceType::RawPtr(frameNode), "abc", emptyKeys, std::move(multiCharAction));
    EXPECT_TRUE(eventHub->HasKeyboardShortcut());
    const auto& shortcuts = eventHub->GetKeyboardShortcut();
    ASSERT_EQ(shortcuts.size(), 1);
    EXPECT_EQ(shortcuts[0].value, "ABC");
    EXPECT_EQ(shortcuts[0].keys, 0);
}

/**
 * @tc.name: SetClipShapeEdgeInteractions001
 * @tc.desc: Test SetClipShape with existing clip edge and valid shape, and ResetClipShape via render context.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetClipShapeEdgeInteractions001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node with clip edge set.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateClipEdge(true);
    ASSERT_TRUE(renderContext->GetClipEdge().has_value());

    /**
     * @tc.steps: step2. set clip shape with a valid circle shape.
     * @tc.expected: clip edge is turned off and shape is stored.
     */
    auto basicShape = AceType::MakeRefPtr<BasicShape>(BasicShapeType::CIRCLE);
    ASSERT_NE(basicShape, nullptr);
    ViewAbstract::SetClipShape(AceType::RawPtr(frameNode), basicShape);
    ASSERT_TRUE(renderContext->GetClipEdge().has_value());
    EXPECT_FALSE(renderContext->GetClipEdge().value());
    ASSERT_TRUE(renderContext->GetClipShape().has_value());
    EXPECT_EQ(renderContext->GetClipShape().value(), basicShape);

    /**
     * @tc.steps: step3. set clip shape on a fresh node then reset it via render context.
     * @tc.expected: clip shape is cleared by reset.
     */
    auto nullNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 1);
    ASSERT_NE(nullNode, nullptr);
    auto nullContext = nullNode->GetRenderContext();
    ASSERT_NE(nullContext, nullptr);
    ViewAbstract::SetClipShape(AceType::RawPtr(nullNode), basicShape);
    ASSERT_TRUE(nullContext->GetClipShape().has_value());
    nullContext->ResetClipShape();
    EXPECT_FALSE(nullContext->GetClipShape().has_value());
}

/**
 * @tc.name: SetMaskShapeStates001
 * @tc.desc: Test SetMask with valid shape and ResetClipMask via render context.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetMaskShapeStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set mask with a valid rect shape.
     * @tc.expected: clip mask is stored on render context.
     */
    auto basicShape = AceType::MakeRefPtr<BasicShape>(BasicShapeType::RECT);
    ASSERT_NE(basicShape, nullptr);
    ViewAbstract::SetMask(AceType::RawPtr(frameNode), basicShape);
    ASSERT_TRUE(renderContext->GetClipMask().has_value());
    EXPECT_EQ(renderContext->GetClipMask().value(), basicShape);

    /**
     * @tc.steps: step3. reset clip mask via render context.
     * @tc.expected: clip mask is reset.
     */
    renderContext->ResetClipMask();
    EXPECT_FALSE(renderContext->GetClipMask().has_value());
}

/**
 * @tc.name: SetTranslateAndOuterBorderStyles001
 * @tc.desc: Test SetTranslate with options and SetOuterBorderColor and SetOuterBorderStyle with values.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, SetTranslateAndOuterBorderStyles001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create frame node and render context.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. set translate options.
     * @tc.expected: transform translate stores the options.
     */
    TranslateOptions translateOptions(CalcDimension(STATIC_FOUR_FLOAT_ONE, DimensionUnit::VP),
        CalcDimension(STATIC_FOUR_FLOAT_TWO, DimensionUnit::VP),
        CalcDimension(STATIC_FOUR_FLOAT_THREE, DimensionUnit::VP));
    ViewAbstractModelStatic::SetTranslate(AceType::RawPtr(frameNode), translateOptions);
    ASSERT_TRUE(renderContext->GetTransformTranslate().has_value());
    EXPECT_EQ(renderContext->GetTransformTranslate().value().x, translateOptions.x);
    EXPECT_EQ(renderContext->GetTransformTranslate().value().y, translateOptions.y);

    /**
     * @tc.steps: step3. set outer border color property.
     * @tc.expected: outer border color is stored on render context.
     */
    BorderColorProperty borderColor;
    borderColor.leftColor = Color::BLUE;
    borderColor.topColor = Color::RED;
    borderColor.rightColor = Color::GREEN;
    borderColor.bottomColor = Color::BLACK;
    borderColor.multiValued = true;
    ViewAbstractModelStatic::SetOuterBorderColor(AceType::RawPtr(frameNode), borderColor);
    ASSERT_TRUE(renderContext->GetOuterBorderColor().has_value());
    EXPECT_EQ(renderContext->GetOuterBorderColor().value(), borderColor);

    /**
     * @tc.steps: step4. set outer border style property.
     * @tc.expected: outer border style is stored on render context.
     */
    BorderStyleProperty borderStyle;
    borderStyle.styleLeft = BorderStyle::SOLID;
    borderStyle.styleTop = BorderStyle::DASHED;
    borderStyle.styleRight = BorderStyle::DOTTED;
    borderStyle.styleBottom = BorderStyle::NONE;
    borderStyle.multiValued = true;
    ViewAbstractModelStatic::SetOuterBorderStyle(AceType::RawPtr(frameNode), borderStyle);
    ASSERT_TRUE(renderContext->GetOuterBorderStyle().has_value());
    EXPECT_EQ(renderContext->GetOuterBorderStyle().value(), borderStyle);
}

/**
 * @tc.name: GetMenuParamErrorPaths001
 * @tc.desc: Test GetMenuParam with null node, no context, no overlay manager and no menu node.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, GetMenuParamErrorPaths001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. get menu param with null node.
     * @tc.expected: content error code is returned.
     */
    NG::MenuParam menuParam;
    EXPECT_EQ(ViewAbstractModelStatic::GetMenuParam(menuParam, nullptr), ERROR_CODE_DIALOG_CONTENT_ERROR);

    /**
     * @tc.steps: step2. get menu param with a node that has no context.
     * @tc.expected: internal error code is returned.
     */
    auto noContextNode = CreateStaticFourFrameNode();
    ASSERT_NE(noContextNode, nullptr);
    RefPtr<NG::UINode> noContextContent = noContextNode;
    EXPECT_EQ(
        ViewAbstractModelStatic::GetMenuParam(menuParam, noContextContent), ERROR_CODE_INTERNAL_ERROR);

    /**
     * @tc.steps: step3. get menu param with a context that has no overlay manager.
     * @tc.expected: internal error code is returned.
     */
    auto noOverlayNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 1);
    ASSERT_NE(noOverlayNode, nullptr);
    auto noOverlayPipeline = AceType::MakeRefPtr<NG::PipelineContext>();
    ASSERT_NE(noOverlayPipeline, nullptr);
    noOverlayNode->context_ = AceType::RawPtr(noOverlayPipeline);
    RefPtr<NG::UINode> noOverlayContent = noOverlayNode;
    EXPECT_EQ(ViewAbstractModelStatic::GetMenuParam(menuParam, noOverlayContent), ERROR_CODE_INTERNAL_ERROR);

    /**
     * @tc.steps: step4. get menu param with an overlay manager that has no menu node.
     * @tc.expected: content not found error code is returned.
     */
    auto noMenuNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 2);
    ASSERT_NE(noMenuNode, nullptr);
    auto overlayPipeline = AttachStaticFourPipeline(noMenuNode);
    ASSERT_NE(overlayPipeline, nullptr);
    RefPtr<NG::UINode> noMenuContent = noMenuNode;
    EXPECT_EQ(
        ViewAbstractModelStatic::GetMenuParam(menuParam, noMenuContent), ERROR_CODE_DIALOG_CONTENT_NOT_FOUND);
}

/**
 * @tc.name: BindMenuTouchCallbackStates001
 * @tc.desc: Test BindMenuTouch with empty touches, no subwindow and subwindow without child container.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, BindMenuTouchCallbackStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. register menu touch callback on gesture hub.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    ViewAbstractModelStatic::BindMenuTouch(AceType::RawPtr(frameNode), gestureHub);
    ASSERT_NE(gestureHub->bindMenuTouch_, nullptr);
    auto touchCallback = gestureHub->bindMenuTouch_->GetTouchEventCallback();
    ASSERT_TRUE(touchCallback);

    /**
     * @tc.steps: step2. invoke callback with empty touches.
     * @tc.expected: callback returns early without crash.
     */
    TouchEventInfo emptyInfo("onTouch");
    touchCallback(emptyInfo);

    /**
     * @tc.steps: step3. invoke callback with a down touch when no subwindow exists.
     * @tc.expected: callback returns before overlay handling without crash.
     */
    SubwindowManager::GetInstance()->RemoveSubwindow(Container::CurrentId(), SubwindowType::TYPE_MENU);
    TouchEventInfo downInfo("onTouch");
    TouchLocationInfo downLocation(0);
    downLocation.SetTouchType(TouchType::DOWN);
    downInfo.AddTouchLocationInfo(std::move(downLocation));
    touchCallback(downInfo);

    /**
     * @tc.steps: step4. invoke callback with a down touch when subwindow has no child container.
     * @tc.expected: callback returns before overlay handling without crash.
     */
    auto subwindow = Subwindow::CreateSubwindow(Container::CurrentId());
    ASSERT_NE(subwindow, nullptr);
    SubwindowManager::GetInstance()->AddSubwindow(Container::CurrentId(), subwindow);
    TouchEventInfo secondDownInfo("onTouch");
    TouchLocationInfo secondDownLocation(0);
    secondDownLocation.SetTouchType(TouchType::DOWN);
    secondDownInfo.AddTouchLocationInfo(std::move(secondDownLocation));
    touchCallback(secondDownInfo);
    SubwindowManager::GetInstance()->RemoveSubwindow(Container::CurrentId(), SubwindowType::TYPE_DIALOG);
}

/**
 * @tc.name: BindContextMenuSingleAndPreviewStates001
 * @tc.desc: Test BindContextMenuSingle with null node, show states and preview modes.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, BindContextMenuSingleAndPreviewStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. bind context menu single with null target node.
     * @tc.expected: early return without crash.
     */
    NG::MenuParam showParam;
    showParam.isShow = true;
    showParam.previewMode = MenuPreviewMode::IMAGE;
    std::function<void()> previewBuildFunc = nullptr;
    std::function<void()> buildFunc = []() {};
    ViewAbstractModelStatic::BindContextMenuSingle(nullptr, std::move(buildFunc), showParam,
        std::move(previewBuildFunc));

    /**
     * @tc.steps: step2. bind with isShow true, valid builder and image preview mode on a detached node.
     * @tc.expected: overlay binding flag is set and no pixel map is stored because context has no thumbnail.
     */
    auto showNode = CreateStaticFourFrameNode();
    ASSERT_NE(showNode, nullptr);
    auto showGestureHub = showNode->GetOrCreateGestureEventHub();
    ASSERT_NE(showGestureHub, nullptr);
    std::function<void()> showBuildFunc = []() {};
    std::function<void()> showPreviewFunc = nullptr;
    NG::MenuParam imageParam = showParam;
    imageParam.previewMode = MenuPreviewMode::IMAGE;
    ViewAbstractModelStatic::BindContextMenuSingle(AceType::RawPtr(showNode), std::move(showBuildFunc), imageParam,
        std::move(showPreviewFunc));
    auto showLayoutProperty = showNode->GetLayoutProperty();
    ASSERT_NE(showLayoutProperty, nullptr);
    EXPECT_TRUE(showLayoutProperty->GetIsBindOverlay().value_or(false));
    EXPECT_EQ(showGestureHub->GetPixelMap(), nullptr);
}

/**
 * @tc.name: BindContextMenuSingleHideAndPreviewStates002
 * @tc.desc: Test BindContextMenuSingle hide state, null builder, none preview and direct preview creation.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, BindContextMenuSingleHideAndPreviewStates002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. bind with isShow false on a detached node.
     * @tc.expected: overlay binding flag is set and no menu is created.
     */
    auto hideNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 1);
    ASSERT_NE(hideNode, nullptr);
    std::function<void()> hideBuildFunc = []() {};
    std::function<void()> hidePreviewFunc = nullptr;
    NG::MenuParam hideParam;
    hideParam.isShow = false;
    ViewAbstractModelStatic::BindContextMenuSingle(AceType::RawPtr(hideNode), std::move(hideBuildFunc), hideParam,
        std::move(hidePreviewFunc));
    auto hideLayoutProperty = hideNode->GetLayoutProperty();
    ASSERT_NE(hideLayoutProperty, nullptr);
    EXPECT_TRUE(hideLayoutProperty->GetIsBindOverlay().value_or(false));

    /**
     * @tc.steps: step4. bind with isShow true and null builder.
     * @tc.expected: overlay binding flag is set and no menu is created.
     */
    auto nullBuilderNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 2);
    ASSERT_NE(nullBuilderNode, nullptr);
    std::function<void()> nullBuildFunc = nullptr;
    std::function<void()> nullPreviewFunc = nullptr;
    NG::MenuParam nullBuilderParam;
    nullBuilderParam.isShow = true;
    ViewAbstractModelStatic::BindContextMenuSingle(AceType::RawPtr(nullBuilderNode), std::move(nullBuildFunc),
        nullBuilderParam, std::move(nullPreviewFunc));
    auto nullBuilderLayoutProperty = nullBuilderNode->GetLayoutProperty();
    ASSERT_NE(nullBuilderLayoutProperty, nullptr);
    EXPECT_TRUE(nullBuilderLayoutProperty->GetIsBindOverlay().value_or(false));

    /**
     * @tc.steps: step5. bind with none preview mode on a node with pipeline but no menu theme.
     * @tc.expected: overlay binding flag is set and creation stops at missing menu theme.
     */
    auto themedNode = CreateStaticFourFrameNode(STATIC_FOUR_NODE_ID + 3);
    ASSERT_NE(themedNode, nullptr);
    auto themedPipeline = AttachStaticFourPipeline(themedNode);
    ASSERT_NE(themedPipeline, nullptr);
    std::function<void()> themedBuildFunc = []() {};
    std::function<void()> themedPreviewFunc = nullptr;
    NG::MenuParam nonePreviewParam;
    nonePreviewParam.isShow = true;
    nonePreviewParam.previewMode = MenuPreviewMode::NONE;
    ViewAbstractModelStatic::BindContextMenuSingle(AceType::RawPtr(themedNode), std::move(themedBuildFunc),
        nonePreviewParam, std::move(themedPreviewFunc));
    auto themedLayoutProperty = themedNode->GetLayoutProperty();
    ASSERT_NE(themedLayoutProperty, nullptr);
    EXPECT_TRUE(themedLayoutProperty->GetIsBindOverlay().value_or(false));

    /**
     * @tc.steps: step6. call create custom menu with preview directly with null target node.
     * @tc.expected: early return without crash.
     */
    std::function<void()> directBuildFunc = []() {};
    std::function<void()> directPreviewFunc = nullptr;
    ViewAbstractModelStatic::CreateCustomMenuWithPreview(nullptr, std::move(directBuildFunc), nonePreviewParam,
        std::move(directPreviewFunc));
}

/**
 * @tc.name: RegisterContextMenuKeyEventStates001
 * @tc.desc: Test RegisterContextMenuKeyEvent callback with up action, unknown key and menu key.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, RegisterContextMenuKeyEventStates001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. register context menu key event on target node.
     */
    auto frameNode = CreateStaticFourFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->onKeyEventsInternal_.clear();
    std::function<void()> buildFunc = []() {};
    NG::MenuParam menuParam;
    ViewAbstractModelStatic::RegisterContextMenuKeyEvent(frameNode, buildFunc, menuParam);
    ASSERT_FALSE(focusHub->onKeyEventsInternal_.empty());
    auto onKeyEvent = focusHub->onKeyEventsInternal_[OnKeyEventType::CONTEXT_MENU];
    ASSERT_TRUE(onKeyEvent);

    /**
     * @tc.steps: step2. invoke key event callback with up action.
     * @tc.expected: callback returns false because action is not down.
     */
    KeyEvent upEvent;
    upEvent.action = KeyAction::UP;
    upEvent.code = KeyCode::KEY_MENU;
    EXPECT_FALSE(onKeyEvent(upEvent));

    /**
     * @tc.steps: step3. invoke key event callback with down action and unknown key code.
     * @tc.expected: callback returns false because key code does not match.
     */
    KeyEvent unknownEvent;
    unknownEvent.action = KeyAction::DOWN;
    unknownEvent.code = KeyCode::KEY_UNKNOWN;
    EXPECT_FALSE(onKeyEvent(unknownEvent));

    /**
     * @tc.steps: step4. invoke key event callback with down action and menu key code.
     * @tc.expected: callback returns true after menu binding path is entered.
     */
    KeyEvent menuEvent;
    menuEvent.action = KeyAction::DOWN;
    menuEvent.code = KeyCode::KEY_MENU;
    EXPECT_TRUE(onKeyEvent(menuEvent));
}

/**
 * @tc.name: ApplySheetImmersiveStrategyDefaults001
 * @tc.desc: Test ApplySheetImmersiveStrategyDefaults with null context, unset strategy and preset hover mode.
 * @tc.type: FUNC
 */
HWTEST_F(ViewAbstractModelStaticTestFourNg, ApplySheetImmersiveStrategyDefaults001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. apply defaults with null context.
     * @tc.expected: early return without crash.
     */
    NG::SheetStyle sheetStyle;
    ViewAbstractModelStatic::ApplySheetImmersiveStrategyDefaults(nullptr, sheetStyle);

    /**
     * @tc.steps: step2. apply defaults with a context that has no bind sheet strategy.
     * @tc.expected: title bar hover mode stays unset.
     */
    auto plainPipeline = AceType::MakeRefPtr<NG::PipelineContext>();
    ASSERT_NE(plainPipeline, nullptr);
    plainPipeline->safeAreaManager_ = AceType::MakeRefPtr<SafeAreaManager>();
    ASSERT_NE(plainPipeline->safeAreaManager_, nullptr);
    ViewAbstractModelStatic::ApplySheetImmersiveStrategyDefaults(plainPipeline, sheetStyle);
    EXPECT_FALSE(sheetStyle.titleBarHoverMode.has_value());

    /**
     * @tc.steps: step3. apply defaults with strategy set and hover mode unset.
     * @tc.expected: title bar hover mode falls back to safe area padding.
     */
    auto strategyPipeline = AceType::MakeRefPtr<NG::PipelineContext>();
    ASSERT_NE(strategyPipeline, nullptr);
    strategyPipeline->safeAreaManager_ = AceType::MakeRefPtr<SafeAreaManager>();
    ASSERT_NE(strategyPipeline->safeAreaManager_, nullptr);
    strategyPipeline->safeAreaManager_->ApplyDefaultImmersiveStrategy(
        { ImmersiveStrategy::BIND_SHEET_EXPAND_SAFE_AREA });
    ViewAbstractModelStatic::ApplySheetImmersiveStrategyDefaults(strategyPipeline, sheetStyle);
    ASSERT_TRUE(sheetStyle.titleBarHoverMode.has_value());
    EXPECT_EQ(sheetStyle.titleBarHoverMode.value(), SheetTitleBarHoverMode::SAFE_AREA_PADDING);

    /**
     * @tc.steps: step4. apply defaults with strategy set and hover mode already set.
     * @tc.expected: existing title bar hover mode is kept.
     */
    NG::SheetStyle presetStyle;
    presetStyle.titleBarHoverMode = SheetTitleBarHoverMode::STACK;
    ViewAbstractModelStatic::ApplySheetImmersiveStrategyDefaults(strategyPipeline, presetStyle);
    ASSERT_TRUE(presetStyle.titleBarHoverMode.has_value());
    EXPECT_EQ(presetStyle.titleBarHoverMode.value(), SheetTitleBarHoverMode::STACK);
}
} // namespace OHOS::Ace::NG
