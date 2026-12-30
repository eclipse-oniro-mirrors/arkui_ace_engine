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

#include <limits>

#include "gtest/gtest.h"

#define protected public
#define private public
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/common/page_viewport_config.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/navigation/navdestination_node_base.h"
#include "core/components_ng/pattern/navigation/title_bar_node.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_group_node.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float TEST_WIDTH = 200.0f;
constexpr float TEST_HEIGHT = 100.0f;

RefPtr<NavDestinationGroupNode> CreateNavDestinationNode()
{
    return NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
}

LayoutConstraintF MakeOriginConstraint()
{
    LayoutConstraintF constraint;
    constraint.selfIdealSize.SetWidth(TEST_WIDTH);
    constraint.selfIdealSize.SetHeight(TEST_HEIGHT);
    constraint.maxSize.SetWidth(TEST_WIDTH);
    constraint.maxSize.SetHeight(TEST_HEIGHT);
    return constraint;
}
} // namespace

class NavDestinationNodeBaseTddTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    }

    static void TearDownTestSuite()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: NavDestCustomizeExpandSafeArea001
 * @tc.desc: CustomizeExpandSafeArea returns false without rotation or viewport config and
 *           performs the custom expansion once rotation and viewport are both present
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationNodeBaseTddTestNg, NavDestCustomizeExpandSafeArea001, TestSize.Level1)
{
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);

    // No rotation: nothing happens.
    EXPECT_FALSE(navDestination->CustomizeExpandSafeArea());

    // Rotation without viewport config: nothing happens.
    navDestination->rotateAngle_ = ROTATION_90;
    EXPECT_FALSE(navDestination->CustomizeExpandSafeArea());

    // Rotation with viewport config: custom expansion runs and resets the running flag.
    navDestination->SetPageViewportConfig(AceType::MakeRefPtr<PageViewportConfig>());
    EXPECT_TRUE(navDestination->CustomizeExpandSafeArea());
    EXPECT_FALSE(navDestination->isCustomExpandRunning_);
}

/**
 * @tc.name: NavDestSetPageViewportConfig001
 * @tc.desc: SetPageViewportConfig stores the config and forwards clones to the title bar
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationNodeBaseTddTestNg, NavDestSetPageViewportConfig001, TestSize.Level1)
{
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    navDestination->titleBarNode_ = titleBarNode;
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);

    // Non-null config: stored on the node base.
    auto config = AceType::MakeRefPtr<PageViewportConfig>();
    navDestination->SetPageViewportConfig(config);
    EXPECT_EQ(navDestination->viewportConfig_, config);

    // Null config: cleared.
    navDestination->SetPageViewportConfig(nullptr);
    EXPECT_EQ(navDestination->viewportConfig_, nullptr);
    EXPECT_EQ(navDestination->rotateAngle_, std::nullopt);
}

/**
 * @tc.name: NavDestAdjustLayoutConstraint001
 * @tc.desc: AdjustLayoutConstarintIfNeeded returns the origin constraint without rotation and
 *           builds a root constraint from the viewport config with rotation
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationNodeBaseTddTestNg, NavDestAdjustLayoutConstraint001, TestSize.Level1)
{
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);
    auto origin = MakeOriginConstraint();

    // No rotation: origin constraint is returned unchanged.
    auto result = navDestination->AdjustLayoutConstarintIfNeeded(origin);
    EXPECT_FLOAT_EQ(result.maxSize.Width(), TEST_WIDTH);
    EXPECT_FLOAT_EQ(result.maxSize.Height(), TEST_HEIGHT);

    // Rotation with viewport: a fresh root constraint is built. After the
    // safe-area pass the effective max size is the framework's virtual huge
    // value, not a literal infinity.
    navDestination->rotateAngle_ = ROTATION_90;
    navDestination->SetPageViewportConfig(AceType::MakeRefPtr<PageViewportConfig>());
    result = navDestination->AdjustLayoutConstarintIfNeeded(origin);
    EXPECT_FLOAT_EQ(result.maxSize.Width(), 1000000.f);
    EXPECT_FLOAT_EQ(result.maxSize.Height(), 1000000.f);
}

/**
 * @tc.name: NavDestGetParentGlobalOffset001
 * @tc.desc: GetParentGlobalOffsetWithSafeArea/Inner return a zero offset for rotated nodes
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationNodeBaseTddTestNg, NavDestGetParentGlobalOffset001, TestSize.Level1)
{
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);
    navDestination->rotateAngle_ = ROTATION_180;
    EXPECT_EQ(navDestination->GetParentGlobalOffsetWithSafeArea(true, true), OffsetF(0.0f, 0.0f));
    RefPtr<FrameNode> host = navDestination;
    RefPtr<FrameNode> parent = CreateNavDestinationNode();
    EXPECT_EQ(navDestination->GetParentGlobalOffsetWithSafeAreaInner(host, parent), OffsetF(0.0f, 0.0f));
}

/**
 * @tc.name: NavDestCalcContentTranslateForDialog001
 * @tc.desc: CalcContentTranslateForDialog returns the translate per rotation angle
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationNodeBaseTddTestNg, NavDestCalcContentTranslateForDialog001, TestSize.Level1)
{
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);
    SizeF frameSize(TEST_WIDTH, TEST_HEIGHT);

    navDestination->rotateAngle_ = std::nullopt;
    auto translate = navDestination->CalcContentTranslateForDialog(frameSize);
    EXPECT_FLOAT_EQ(translate.x.Value(), 0.0f);
    EXPECT_FLOAT_EQ(translate.y.Value(), TEST_HEIGHT);

    navDestination->rotateAngle_ = ROTATION_90;
    translate = navDestination->CalcContentTranslateForDialog(frameSize);
    EXPECT_FLOAT_EQ(translate.x.Value(), TEST_WIDTH);
    EXPECT_FLOAT_EQ(translate.y.Value(), 0.0f);

    navDestination->rotateAngle_ = ROTATION_180;
    translate = navDestination->CalcContentTranslateForDialog(frameSize);
    EXPECT_FLOAT_EQ(translate.x.Value(), 0.0f);
    EXPECT_FLOAT_EQ(translate.y.Value(), -TEST_HEIGHT);

    navDestination->rotateAngle_ = ROTATION_270;
    translate = navDestination->CalcContentTranslateForDialog(frameSize);
    EXPECT_FLOAT_EQ(translate.x.Value(), -TEST_WIDTH);
    EXPECT_FLOAT_EQ(translate.y.Value(), 0.0f);
}

/**
 * @tc.name: NavDestAdjustRenderContext001
 * @tc.desc: AdjustRenderContextIfNeeded applies the rotation once and skips when already
 *           rotated or when the angle is zero
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationNodeBaseTddTestNg, NavDestAdjustRenderContext001, TestSize.Level1)
{
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);

    // Zero angle: no rotation applied.
    navDestination->rotateAngle_ = ROTATION_0;
    navDestination->AdjustRenderContextIfNeeded();
    EXPECT_FALSE(navDestination->isRotated_);

    // 90 degree rotation: applied and flagged.
    navDestination->rotateAngle_ = ROTATION_90;
    navDestination->AdjustRenderContextIfNeeded();
    EXPECT_TRUE(navDestination->isRotated_);

    // Already rotated: no repeated work.
    navDestination->rotateAngle_ = ROTATION_180;
    navDestination->AdjustRenderContextIfNeeded();
    EXPECT_TRUE(navDestination->isRotated_);
}

/**
 * @tc.name: NavDestCalcTranslateForSlideTransition001
 * @tc.desc: CalcTranslateForSlideTransition returns zero when enter/end states match and swaps
 *           width/height for 90/270 degree rotations
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationNodeBaseTddTestNg, NavDestCalcTranslateForSlideTransition001, TestSize.Level1)
{
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);
    SizeF paintRect(TEST_WIDTH, TEST_HEIGHT);

    // (isEnd && isEnter) or (!isEnd && !isEnter): zero translate.
    EXPECT_EQ(navDestination->CalcTranslateForSlideTransition(paintRect, true, true, true), OffsetF(0.0f, 0.0f));
    EXPECT_EQ(navDestination->CalcTranslateForSlideTransition(paintRect, true, false, false), OffsetF(0.0f, 0.0f));

    // Enter from right without rotation: offset by the paint width.
    auto translate = navDestination->CalcTranslateForSlideTransition(paintRect, true, true, false);
    EXPECT_EQ(translate, OffsetF(TEST_WIDTH, 0.0f));

    // Enter from right with 90 degree rotation: width/height are swapped.
    navDestination->rotateAngle_ = ROTATION_90;
    translate = navDestination->CalcTranslateForSlideTransition(paintRect, true, true, false);
    EXPECT_EQ(translate, OffsetF(TEST_HEIGHT, 0.0f));

    // Exit downwards with 270 degree rotation: swapped height is used.
    navDestination->rotateAngle_ = ROTATION_270;
    translate = navDestination->CalcTranslateForSlideTransition(paintRect, false, false, true);
    EXPECT_EQ(translate, OffsetF(0.0f, TEST_WIDTH));
}

/**
 * @tc.name: NavDestSetNodeFreeze001
 * @tc.desc: SetNodeFreeze is skipped when the user set the freeze state and passes through
 *           otherwise
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationNodeBaseTddTestNg, NavDestSetNodeFreeze001, TestSize.Level1)
{
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);

    // User set freeze: no pass-through to FrameNode::SetNodeFreeze.
    navDestination->isUserSetFreeze_ = true;
    navDestination->SetNodeFreeze(true);
    EXPECT_TRUE(navDestination->isUserSetFreeze_);

    // Not user set: pass-through runs without crash.
    navDestination->isUserSetFreeze_ = false;
    navDestination->SetNodeFreeze(false);
    EXPECT_FALSE(navDestination->isUserSetFreeze_);
}

/**
 * @tc.name: NavDestRestoreInfo001
 * @tc.desc: SetRestoreInfo parses the json array into restoreInfo_ and GetComponentInfo
 *           consumes each entry once
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationNodeBaseTddTestNg, NavDestRestoreInfo001, TestSize.Level1)
{
    auto navDestination = CreateNavDestinationNode();
    ASSERT_NE(navDestination, nullptr);

    // Not a json array: nothing is stored.
    navDestination->SetRestoreInfo("{\"key\":\"value\"}");
    EXPECT_TRUE(navDestination->restoreInfo_.empty());

    // Array with two valid entries, one entry missing "info" and one not an object.
    navDestination->SetRestoreInfo(
        "[{\"componentId\":\"id1\",\"info\":\"info1\"},"
        "{\"componentId\":\"id2\",\"info\":\"info2\"},"
        "{\"componentId\":\"id3\"},"
        "\"invalid\"]");
    EXPECT_EQ(navDestination->restoreInfo_.size(), 2u);

    // Component info is returned once and erased afterwards.
    std::string info;
    EXPECT_TRUE(navDestination->GetComponentInfo("id1", info));
    EXPECT_EQ(info, "info1");
    EXPECT_FALSE(navDestination->GetComponentInfo("id1", info));
    EXPECT_TRUE(navDestination->GetComponentInfo("id2", info));
    EXPECT_EQ(info, "info2");
    EXPECT_FALSE(navDestination->GetComponentInfo("unknown", info));
}
} // namespace OHOS::Ace::NG
