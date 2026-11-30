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

#include "modifier_ng/rs_modifier_ng.h"
#include "render_service_client/core/ui_effect/effect/include/brightness_blender.h"
#include "test/unittest/core/rosen/rosen_render_context_test.h"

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
} // namespace OHOS::Ace::NG
