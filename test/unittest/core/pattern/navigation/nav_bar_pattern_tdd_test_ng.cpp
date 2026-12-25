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

#define protected public
#define private public
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/utils/system_properties.h"

#include "core/components/navigation_bar/navigation_bar_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/navigation/nav_bar_node.h"
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_group_node.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_stack.h"
#include "core/components_ng/pattern/navigation/title_bar_node.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float TITLEBAR_SINGLE_LINE_HEIGHT = 56.0f; // SINGLE_LINE_TITLEBAR_HEIGHT (56.0_vp)
constexpr float TITLEBAR_DOUBLE_LINE_HEIGHT = 82.0f; // DOUBLE_LINE_TITLEBAR_HEIGHT (82.0_vp)

RefPtr<NavigationBarTheme> CreateNavBarTheme()
{
    return AceType::MakeRefPtr<NavigationBarTheme>();
}

// NavBar + TitleBar + parent Navigation, the minimum tree used by MountTitleBar / OnModifyDone.
struct NavBarTddEnv {
    RefPtr<NavigationGroupNode> navigation;
    RefPtr<NavBarNode> navBarNode;
    RefPtr<NavBarPattern> pattern;
    RefPtr<TitleBarNode> titleBarNode;
    RefPtr<NavBarLayoutProperty> navBarLayoutProperty;
    RefPtr<TitleBarLayoutProperty> titleBarLayoutProperty;

    void Build(bool withTitle)
    {
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        auto theme = CreateNavBarTheme();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(theme));
        EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(theme));
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);

        navigation = NavigationGroupNode::GetOrCreateGroupNode(
            "navigation", ElementRegister::GetInstance()->MakeUniqueId(), []() {
                return AceType::MakeRefPtr<NavigationPattern>();
            });
        ASSERT_NE(navigation, nullptr);
        navigation->GetPattern<NavigationPattern>()->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());

        navBarNode = NavBarNode::GetOrCreateNavBarNode("NavBar",
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
        ASSERT_NE(navBarNode, nullptr);
        pattern = navBarNode->GetPattern<NavBarPattern>();
        ASSERT_NE(pattern, nullptr);
        navBarLayoutProperty = navBarNode->GetLayoutProperty<NavBarLayoutProperty>();
        ASSERT_NE(navBarLayoutProperty, nullptr);
        navBarNode->MountToParent(navigation);

        titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
        ASSERT_NE(titleBarNode, nullptr);
        titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
        ASSERT_NE(titleBarLayoutProperty, nullptr);
        navBarNode->SetTitleBarNode(titleBarNode);
        if (withTitle) {
            auto title = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
                ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
            ASSERT_NE(title, nullptr);
            titleBarNode->SetTitle(title);
        }
    }
};
} // namespace

class NavBarPatternTddTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        MockPipelineContext::SetUp();
        MockContainer::SetUp();
    }

    static void TearDownTestSuite()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }

    void TearDown() override
    {
        MockPipelineContext::GetCurrent()->SetMinPlatformVersion(0);
    }
};

/**
 * @tc.name: NavBarSystemPropertiesDefault001
 * @tc.desc: Pin the default value of the switches used by navigation module.
 *           Usage: components_ng/manager/navigation/navigation_manager.cpp:43 GetCacheNavigationNodeEnable
 * @tc.type: FUNC
 */
HWTEST_F(NavBarPatternTddTestNg, NavBarSystemPropertiesDefault001, TestSize.Level1)
{
    EXPECT_TRUE(SystemProperties::GetCacheNavigationNodeEnable());
}

/**
 * @tc.name: NavBarMountTitleBar001
 * @tc.desc: MountTitleBar hides an empty title bar, applies the initial hide state immediately
 *           and only requests the animation when the animated state actually changes
 * @tc.type: FUNC
 */
HWTEST_F(NavBarPatternTddTestNg, NavBarMountTitleBar001, TestSize.Level1)
{
    // Empty title bar: no title/subtitle/back button/menu, visibility becomes GONE.
    NavBarTddEnv env;
    env.Build(false);
    bool needRunTitleBarAnimation = true;
    env.pattern->MountTitleBar(env.navBarNode, needRunTitleBarAnimation);
    EXPECT_EQ(env.titleBarLayoutProperty->GetVisibilityValue(VisibleType::VISIBLE), VisibleType::GONE);

    // First mount with a title: no animation, current hide state recorded as not hidden.
    NavBarTddEnv titleEnv;
    titleEnv.Build(true);
    needRunTitleBarAnimation = true;
    titleEnv.pattern->MountTitleBar(titleEnv.navBarNode, needRunTitleBarAnimation);
    EXPECT_FALSE(needRunTitleBarAnimation);
    ASSERT_TRUE(titleEnv.pattern->currHideTitleBar_.has_value());
    EXPECT_FALSE(titleEnv.pattern->currHideTitleBar_.value());

    // Animated hide request with a changed state: animation is required.
    titleEnv.navBarLayoutProperty->UpdateIsAnimatedTitleBar(true);
    titleEnv.navBarLayoutProperty->UpdateHideTitleBar(true);
    titleEnv.pattern->MountTitleBar(titleEnv.navBarNode, needRunTitleBarAnimation);
    EXPECT_TRUE(needRunTitleBarAnimation);
    ASSERT_TRUE(titleEnv.pattern->currHideTitleBar_.has_value());
    EXPECT_TRUE(titleEnv.pattern->currHideTitleBar_.value());

    // Animated request with an unchanged state: no animation.
    titleEnv.pattern->MountTitleBar(titleEnv.navBarNode, needRunTitleBarAnimation);
    EXPECT_FALSE(needRunTitleBarAnimation);
}

/**
 * @tc.name: NavBarAdjustScrollOffsetForTitleMode001
 * @tc.desc: AdjustScrollOffsetForTitleMode adds the title bar height for FREE mode (single and
 *           double line) and does nothing for MINI mode
 * @tc.type: FUNC
 */
HWTEST_F(NavBarPatternTddTestNg, NavBarAdjustScrollOffsetForTitleMode001, TestSize.Level1)
{
    auto navBarNode = NavBarNode::GetOrCreateNavBarNode("NavBar",
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    auto pattern = navBarNode->GetPattern<NavBarPattern>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty<TitleBarLayoutProperty>();
    ASSERT_NE(titleBarLayoutProperty, nullptr);

    // FREE mode without subtitle: single line height added to both offsets.
    titleBarLayoutProperty->UpdateTitleMode(NavigationTitleMode::FREE);
    float startOffset = 10.0f;
    float endOffset = 20.0f;
    pattern->AdjustScrollOffsetForTitleMode(titleBarNode, startOffset, endOffset);
    EXPECT_FLOAT_EQ(startOffset, 10.0f + TITLEBAR_SINGLE_LINE_HEIGHT);
    EXPECT_FLOAT_EQ(endOffset, 20.0f + TITLEBAR_SINGLE_LINE_HEIGHT);

    // FREE mode with subtitle: double line height added.
    auto subtitle = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
    ASSERT_NE(subtitle, nullptr);
    titleBarNode->SetSubtitle(subtitle);
    startOffset = 10.0f;
    endOffset = 20.0f;
    pattern->AdjustScrollOffsetForTitleMode(titleBarNode, startOffset, endOffset);
    EXPECT_FLOAT_EQ(startOffset, 10.0f + TITLEBAR_DOUBLE_LINE_HEIGHT);
    EXPECT_FLOAT_EQ(endOffset, 20.0f + TITLEBAR_DOUBLE_LINE_HEIGHT);

    // MINI mode: offsets are not adjusted.
    titleBarLayoutProperty->UpdateTitleMode(NavigationTitleMode::MINI);
    startOffset = 10.0f;
    endOffset = 20.0f;
    pattern->AdjustScrollOffsetForTitleMode(titleBarNode, startOffset, endOffset);
    EXPECT_FLOAT_EQ(startOffset, 10.0f);
    EXPECT_FLOAT_EQ(endOffset, 20.0f);
}

/**
 * @tc.name: NavBarOnModifyDoneLayoutPolicy001
 * @tc.desc: OnModifyDone propagates the navigation layout policy to the content node
 * @tc.type: FUNC
 */
HWTEST_F(NavBarPatternTddTestNg, NavBarOnModifyDoneLayoutPolicy001, TestSize.Level1)
{
    NavBarTddEnv env;
    env.Build(false);
    auto contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVIGATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<Pattern>(); });
    ASSERT_NE(contentNode, nullptr);
    env.navBarNode->SetContentNode(contentNode);
    // No layout policy: content node policy stays unset.
    env.pattern->OnModifyDone();
    EXPECT_FALSE(contentNode->GetLayoutProperty()->GetLayoutPolicyProperty().has_value());

    // Layout policy set: both width and height policies are propagated.
    env.navBarLayoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, true);
    env.navBarLayoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::WRAP_CONTENT, false);
    env.pattern->OnModifyDone();
    auto contentPolicy = contentNode->GetLayoutProperty()->GetLayoutPolicyProperty();
    ASSERT_TRUE(contentPolicy.has_value());
    EXPECT_EQ(contentPolicy.value().widthLayoutPolicy_.value_or(LayoutCalPolicy::NO_MATCH),
        LayoutCalPolicy::MATCH_PARENT);
    EXPECT_EQ(contentPolicy.value().heightLayoutPolicy_.value_or(LayoutCalPolicy::NO_MATCH),
        LayoutCalPolicy::WRAP_CONTENT);
}

/**
 * @tc.name: NavBarOnAttachToFrameNode001
 * @tc.desc: OnAttachToFrameNode registers the window focus callback only when the theme enables
 *           the unfocus effect and applies the safe-area expand opts for API 11+
 * @tc.type: FUNC
 */
HWTEST_F(NavBarPatternTddTestNg, NavBarOnAttachToFrameNode001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    auto theme = CreateNavBarTheme();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(theme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(theme));
    pipeline->SetThemeManager(themeManager);

    auto navBarNode = NavBarNode::GetOrCreateNavBarNode("NavBar",
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    ASSERT_NE(navBarNode, nullptr);
    auto pattern = navBarNode->GetPattern<NavBarPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = navBarNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);

    // Unfocus effect disabled: no safe-area opts applied.
    pipeline->SetMinPlatformVersion(0);
    pattern->OnAttachToFrameNode();
    EXPECT_EQ(layoutProperty->GetSafeAreaExpandOpts(), nullptr);

    // Unfocus effect enabled and API >= 11: safe-area opts applied.
    theme->navBarUnfocusEffectEnable_ = 1;
    pipeline->SetMinPlatformVersion(12);
    pattern->OnAttachToFrameNode();
    const auto& expandOpts = layoutProperty->GetSafeAreaExpandOpts();
    ASSERT_NE(expandOpts, nullptr);
    EXPECT_EQ(expandOpts->edges, SAFE_AREA_EDGE_ALL);
    EXPECT_EQ(expandOpts->type, SAFE_AREA_TYPE_SYSTEM | SAFE_AREA_TYPE_CUTOUT);
}
} // namespace OHOS::Ace::NG
