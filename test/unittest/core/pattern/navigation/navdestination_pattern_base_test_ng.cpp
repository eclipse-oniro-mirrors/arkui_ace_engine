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

#include "mock_navigation_route.h"

#define protected public
#define private public

#include "core/components/common/layout/constants.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/common/event_manager.h"
#include "core/components_ng/manager/force_split/force_split_manager.h"
#include "core/components_ng/pattern/navigation/nav_bar_node.h"
#include "core/components_ng/pattern/navigation/nav_bar_pattern.h"
#include "core/components_ng/pattern/navigation/nav_bar_layout_property.h"
#include "core/components_ng/pattern/navigation/navdestination_node_base.h"
#include "core/components_ng/pattern/navigation/navdestination_pattern_base.h"
#include "core/components_ng/pattern/navigation/navigation_group_node.h"
#include "core/components_ng/pattern/navigation/navigation_model_ng.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_stack.h"
#include "core/components_ng/pattern/navrouter/navdestination_group_node.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"
#include "core/components_ng/pattern/navigation/title_bar_node.h"
#include "core/components_ng/pattern/navigation/tool_bar_node.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/scrollable/scrollable_pattern.h"
#include "test/mock/frameworks/core/animation/mock_animation_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
// Test tag constants
const std::string NAVDESTINATION_TAG = "NavDestination";

// Size and dimension constants
constexpr float DEFAULT_TITLE_BAR_HEIGHT = 50.0f;
constexpr float TITLE_BAR_HEIGHT_LARGE = 56.0f;
constexpr float TITLE_BAR_HEIGHT_LARGER = 64.0f;
constexpr float DEFAULT_TOOL_BAR_HEIGHT = 48.0f;

// Opacity constants
constexpr float OPACITY_FULL = 1.0f;
constexpr float OPACITY_TRANSPARENT = 0.0f;

// Precision constants
constexpr float FLOAT_EPSILON = 0.01f;

// Animation ID constants
constexpr int32_t INVALID_ANIMATION_ID = 0;
constexpr int32_t TEST_ANIMATION_ID_1 = 1;
constexpr int32_t TEST_ANIMATION_ID_999 = 999;

// Animation count constants
constexpr int32_t ANIMATION_COUNT_TWO = 2;
constexpr int32_t ANIMATION_COUNT_ONE = 1;

// Offset constants
constexpr float TITLE_BAR_OFFSET_Y = 10.0f;

// TitleBarNode with a real TitleBarPattern, required by scroll-effect branches.
RefPtr<TitleBarNode> CreateTitleBarNodeWithTitleBarPattern()
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        nodeId, []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    node->InitializePatternAndContext();
    return node;
}

// Configure scrollEffectOptions on the titleBar pattern (same construction pattern
// as title_bar_pattern_two_test_ng.cpp).
void SetupScrollEffectOptionsOnTitleBar(const RefPtr<TitleBarPattern>& titleBarPattern,
    ScrollEffectType scrollEffectType, const std::optional<CalcDimension>& startOffset,
    const std::optional<CalcDimension>& endOffset)
{
    CHECK_NULL_VOID(titleBarPattern);
    ScrollEffectOptions scrollEffectOptions;
    scrollEffectOptions.scrollEffectType = scrollEffectType;
    scrollEffectOptions.blurEffectiveStartOffset = startOffset;
    scrollEffectOptions.blurEffectiveEndOffset = endOffset;
    titleBarPattern->options_.bgOptions.scrollEffectOptions = scrollEffectOptions;
}

// Node + pattern + titleBar(with TitleBarPattern) combination for scroll-effect branches.
struct ScrollEffectTitleBarContext {
    RefPtr<NavDestinationNodeBase> node;
    RefPtr<NavDestinationPatternBase> pattern;
    RefPtr<TitleBarNode> titleBarNode;
    RefPtr<TitleBarPattern> titleBarPattern;
};

// titleBarNode parented under a NavBarNode whose hideTitleBar property is controllable,
// used to drive TitleBarPattern::IsHidden() to the requested side.
struct HiddenTitleBarContext {
    RefPtr<NavBarNode> navBarNode;
    RefPtr<TitleBarNode> titleBarNode;
    RefPtr<TitleBarPattern> titleBarPattern;
};

HiddenTitleBarContext CreateTitleBarUnderNavBar(bool hideTitleBar)
{
    HiddenTitleBarContext context;
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    context.navBarNode = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG, nodeId,
        []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    context.titleBarNode = CreateTitleBarNodeWithTitleBarPattern();
    CHECK_NULL_RETURN(context.navBarNode && context.titleBarNode, context);
    context.titleBarPattern = context.titleBarNode->GetPattern<TitleBarPattern>();
    context.navBarNode->SetTitleBarNode(context.titleBarNode);
    context.navBarNode->AddChild(context.titleBarNode);
    auto navBarLayoutProperty = context.navBarNode->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    if (navBarLayoutProperty) {
        navBarLayoutProperty->UpdateHideTitleBar(hideTitleBar);
    }
    return context;
}

// Plain frame node used as titleBar main title / subtitle child.
RefPtr<FrameNode> CreatePlainTextNode(const std::string& tag)
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = FrameNode::CreateFrameNode(tag, nodeId, AceType::MakeRefPtr<TextPattern>());
    node->InitializePatternAndContext();
    return node;
}

// Set up original/scrollEffect/current bg styles with distinguishable opacity values.
void SetupDistinctTitleBarBgStyles(const RefPtr<TitleBarPattern>& titleBarPattern,
    double originalOpacity, double scrollEffectOpacity, double currentOpacity)
{
    CHECK_NULL_VOID(titleBarPattern);
    NavigationTitleBarStyle originalStyle;
    originalStyle.backgroundStyle.opacity = originalOpacity;
    NavigationTitleBarStyle scrollEffectStyle;
    scrollEffectStyle.backgroundStyle.opacity = scrollEffectOpacity;
    NavigationTitleBarStyle currentStyle;
    currentStyle.backgroundStyle.opacity = currentOpacity;
    titleBarPattern->SetOriginalTitleBarBgStyle(originalStyle);
    titleBarPattern->SetScrollEffectTitleBarBgStyle(scrollEffectStyle);
    titleBarPattern->SetCurrentTitleBarBgStyle(currentStyle);
}

// Set up parse offsets (PX units, density independent) on the titleBar pattern.
void SetupParseOffsets(const RefPtr<TitleBarPattern>& titleBarPattern, float startPx, float endPx)
{
    CHECK_NULL_VOID(titleBarPattern);
    titleBarPattern->SetParseStartOffset(Dimension(startPx, DimensionUnit::PX));
    titleBarPattern->SetParseEndOffset(Dimension(endPx, DimensionUnit::PX));
}
} // namespace

class MockNavDestinationPatternBase : public NavDestinationPatternBase {
public:
    MockNavDestinationPatternBase() = default;
    ~MockNavDestinationPatternBase() override = default;

    RefPtr<LayoutProperty> CreateLayoutProperty() override
    {
        return AceType::MakeRefPtr<NavDestinationLayoutPropertyBase>();
    }

    RefPtr<EventHub> CreateEventHub() override
    {
        return AceType::MakeRefPtr<EventHub>();
    }
};

class MockNavDestinationNodeBase : public NavDestinationNodeBase {
public:
    MockNavDestinationNodeBase(const std::string& tag, int32_t nodeId, const RefPtr<Pattern>& pattern)
        : NavDestinationNodeBase(tag, nodeId, pattern) {}
    ~MockNavDestinationNodeBase() override = default;
};

// Minimal scrollable stub used to drive NavDestinationPatternBase::OnScrollEffectOptionsToggled
// with a controllable GetTotalOffset() value.
class StubScrollablePatternForEffect : public ScrollablePattern {
    DECLARE_ACE_TYPE(StubScrollablePatternForEffect, ScrollablePattern);

public:
    StubScrollablePatternForEffect() = default;
    ~StubScrollablePatternForEffect() override = default;

    double GetTotalOffset() const override
    {
        return totalOffset_;
    }

    bool UpdateCurrentOffset(float delta, int32_t source) override
    {
        return false;
    }

    bool IsAtTop() const override
    {
        return true;
    }

    bool IsAtBottom(bool considerRepeat) const override
    {
        return true;
    }

    void UpdateScrollBarOffset() override {}

    double totalOffset_ = 0.0;
};

RefPtr<FrameNode> CreateScrollableNodeWithOffset(double totalOffset)
{
    auto pattern = AceType::MakeRefPtr<StubScrollablePatternForEffect>();
    pattern->totalOffset_ = totalOffset;
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = FrameNode::CreateFrameNode(V2::SCROLL_ETS_TAG, nodeId, pattern);
    node->InitializePatternAndContext();
    return node;
}

class NavDestinationPatternBaseTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    static RefPtr<NavDestinationNodeBase> CreateNavDestinationNode();
    static RefPtr<TitleBarNode> CreateTitleBarNode();
    static RefPtr<NavToolbarNode> CreateToolBarNode();
    static RefPtr<FrameNode> CreateToolBarDividerNode();
    static RefPtr<NavigationGroupNode> CreateNavigationGroupNode();
    static RefPtr<NavDestinationGroupNode> CreateNavDestinationGroupNode();
    static RefPtr<NavBarNode> CreateNavBarNode();
    static ScrollEffectTitleBarContext CreateScrollEffectTitleBarContext();
    static void SetupLayoutPropertyWithSafeArea(const RefPtr<NavDestinationNodeBase>& node);
};

void NavDestinationPatternBaseTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
}

void NavDestinationPatternBaseTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

RefPtr<NavDestinationNodeBase> NavDestinationPatternBaseTestNg::CreateNavDestinationNode()
{
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = AceType::MakeRefPtr<MockNavDestinationNodeBase>(
        NAVDESTINATION_TAG, nodeId, pattern);
    node->InitializePatternAndContext();
    return node;
}

RefPtr<TitleBarNode> NavDestinationPatternBaseTestNg::CreateTitleBarNode()
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    node->InitializePatternAndContext();
    return node;
}

RefPtr<NavToolbarNode> NavDestinationPatternBaseTestNg::CreateToolBarNode()
{
    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NavToolbarNode::GetOrCreateToolbarNode(V2::TOOL_BAR_ETS_TAG,
        nodeId, []() { return AceType::MakeRefPtr<Pattern>(); });
    node->InitializePatternAndContext();
    return node;
}

RefPtr<FrameNode> NavDestinationPatternBaseTestNg::CreateToolBarDividerNode()
{
    auto pattern = AceType::MakeRefPtr<Pattern>();
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = FrameNode::CreateFrameNode(V2::DIVIDER_ETS_TAG, nodeId, pattern);
    node->InitializePatternAndContext();
    return node;
}

RefPtr<NavigationGroupNode> NavDestinationPatternBaseTestNg::CreateNavigationGroupNode()
{
    auto navNode = NavigationGroupNode::GetOrCreateGroupNode(V2::NAVIGATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<NavigationPattern>(); });
    CHECK_NULL_RETURN(navNode, nullptr);
    auto navPattern = navNode->GetPattern<NavigationPattern>();
    CHECK_NULL_RETURN(navPattern, nullptr);
    navPattern->SetNavigationStack(AceType::MakeRefPtr<NavigationStack>());
    return navNode;
}

RefPtr<NavDestinationGroupNode> NavDestinationPatternBaseTestNg::CreateNavDestinationGroupNode()
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        nodeId, []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    return node;
}

RefPtr<NavBarNode> NavDestinationPatternBaseTestNg::CreateNavBarNode()
{
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    auto node = NavBarNode::GetOrCreateNavBarNode(V2::NAVBAR_ETS_TAG, nodeId,
        []() { return AceType::MakeRefPtr<NavBarPattern>(); });
    return node;
}

void NavDestinationPatternBaseTestNg::SetupLayoutPropertyWithSafeArea(
    const RefPtr<NavDestinationNodeBase>& node)
{
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    SafeAreaExpandOpts opts = {
        .type = SAFE_AREA_TYPE_SYSTEM | SAFE_AREA_TYPE_CUTOUT,
        .edges = SAFE_AREA_EDGE_ALL
    };
    layoutProperty->UpdateSafeAreaExpandOpts(opts);
}

ScrollEffectTitleBarContext NavDestinationPatternBaseTestNg::CreateScrollEffectTitleBarContext()
{
    ScrollEffectTitleBarContext context;
    context.node = CreateNavDestinationNode();
    context.titleBarNode = CreateTitleBarNodeWithTitleBarPattern();
    CHECK_NULL_RETURN(context.node && context.titleBarNode, context);
    context.node->SetTitleBarNode(context.titleBarNode);
    context.pattern = context.node->GetPattern<NavDestinationPatternBase>();
    context.titleBarPattern = context.titleBarNode->GetPattern<TitleBarPattern>();
    return context;
}

/**
 * @tc.name: SetTitleBarStyle001
 * @tc.desc: Branch: if (titleBarStyle_ != barStyle) = true
 *           Branch: if (barStyle.value_or(...) == BarStyle::SAFE_AREA_PADDING ||
 *                     titleBarStyle_.value_or(...) == BarStyle::SAFE_AREA_PADDING) = true
 *           Condition: titleBarStyle_ changes from STANDARD to SAFE_AREA_PADDING
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitleBarStyle001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Initial style is std::nullopt (defaults to STANDARD)
    EXPECT_EQ(pattern->GetTitleBarStyle(), std::nullopt);

    // Set to SAFE_AREA_PADDING
    pattern->SetTitleBarStyle(BarStyle::SAFE_AREA_PADDING);

    EXPECT_EQ(pattern->GetTitleBarStyle(), BarStyle::SAFE_AREA_PADDING);
    EXPECT_TRUE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: SetTitleBarStyle002
 * @tc.desc: Branch: if (titleBarStyle_ != barStyle) = true
 *           Branch: if (barStyle.value_or(...) == BarStyle::SAFE_AREA_PADDING ||
 *                     titleBarStyle_.value_or(...) == BarStyle::SAFE_AREA_PADDING) = true
 *           Condition: titleBarStyle_ changes from SAFE_AREA_PADDING to STANDARD
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitleBarStyle002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set initial style to SAFE_AREA_PADDING
    pattern->SetTitleBarStyle(BarStyle::SAFE_AREA_PADDING);
    EXPECT_EQ(pattern->GetTitleBarStyle(), BarStyle::SAFE_AREA_PADDING);

    // Reset safeAreaPaddingChanged_
    pattern->UpdateSafeAreaPaddingChanged(false);

    // Change to STANDARD
    pattern->SetTitleBarStyle(BarStyle::STANDARD);

    EXPECT_EQ(pattern->GetTitleBarStyle(), BarStyle::STANDARD);
    EXPECT_TRUE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: SetTitleBarStyle003
 * @tc.desc: Branch: if (titleBarStyle_ != barStyle) = true
 *           Branch: if (barStyle.value_or(...) == BarStyle::SAFE_AREA_PADDING ||
 *                     titleBarStyle_.value_or(...) == BarStyle::SAFE_AREA_PADDING) = false
 *           Condition: titleBarStyle_ changes between STANDARD and other non-SAFE styles
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitleBarStyle003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set to STANDARD (default)
    pattern->SetTitleBarStyle(BarStyle::STANDARD);
    EXPECT_EQ(pattern->GetTitleBarStyle(), BarStyle::STANDARD);

    // Change to another style (if exists)
    pattern->SetTitleBarStyle(std::nullopt);

    EXPECT_EQ(pattern->GetTitleBarStyle(), std::nullopt);
    EXPECT_FALSE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: SetTitleBarStyle004
 * @tc.desc: Branch: if (titleBarStyle_ != barStyle) = false
 *           Condition: titleBarStyle_ remains the same
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitleBarStyle004, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set initial style
    pattern->SetTitleBarStyle(BarStyle::STANDARD);
    EXPECT_EQ(pattern->GetTitleBarStyle(), BarStyle::STANDARD);

    // Reset safeAreaPaddingChanged_
    pattern->UpdateSafeAreaPaddingChanged(false);

    // Set to same style again
    pattern->SetTitleBarStyle(BarStyle::STANDARD);

    EXPECT_EQ(pattern->GetTitleBarStyle(), BarStyle::STANDARD);
    EXPECT_FALSE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: SetToolBarStyle001
 * @tc.desc: Branch: if (toolBarStyle_ != barStyle) = true
 *           Branch: if (barStyle.value_or(...) == BarStyle::SAFE_AREA_PADDING ||
 *                     toolBarStyle_.value_or(...) == BarStyle::SAFE_AREA_PADDING) = true
 *           Condition: toolBarStyle_ changes from STANDARD to SAFE_AREA_PADDING
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetToolBarStyle001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Initial style is std::nullopt (defaults to STANDARD)
    EXPECT_EQ(pattern->GetToolBarStyle(), std::nullopt);

    // Set to SAFE_AREA_PADDING
    pattern->SetToolBarStyle(BarStyle::SAFE_AREA_PADDING);

    EXPECT_EQ(pattern->GetToolBarStyle(), BarStyle::SAFE_AREA_PADDING);
    EXPECT_TRUE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: SetToolBarStyle002
 * @tc.desc: Branch: if (toolBarStyle_ != barStyle) = true
 *           Branch: if (barStyle.value_or(...) == BarStyle::SAFE_AREA_PADDING ||
 *                     toolBarStyle_.value_or(...) == BarStyle::SAFE_AREA_PADDING) = true
 *           Condition: toolBarStyle_ changes from SAFE_AREA_PADDING to STANDARD
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetToolBarStyle002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set initial style to SAFE_AREA_PADDING
    pattern->SetToolBarStyle(BarStyle::SAFE_AREA_PADDING);
    EXPECT_EQ(pattern->GetToolBarStyle(), BarStyle::SAFE_AREA_PADDING);

    // Reset safeAreaPaddingChanged_
    pattern->UpdateSafeAreaPaddingChanged(false);

    // Change to STANDARD
    pattern->SetToolBarStyle(BarStyle::STANDARD);

    EXPECT_EQ(pattern->GetToolBarStyle(), BarStyle::STANDARD);
    EXPECT_TRUE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: SetToolBarStyle003
 * @tc.desc: Branch: if (toolBarStyle_ != barStyle) = true
 *           Branch: if (barStyle.value_or(...) == BarStyle::SAFE_AREA_PADDING ||
 *                     toolBarStyle_.value_or(...) == BarStyle::SAFE_AREA_PADDING) = false
 *           Condition: toolBarStyle_ changes between non-SAFE styles
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetToolBarStyle003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set to STANDARD (default)
    pattern->SetToolBarStyle(BarStyle::STANDARD);
    EXPECT_EQ(pattern->GetToolBarStyle(), BarStyle::STANDARD);

    // Change to std::nullopt
    pattern->SetToolBarStyle(std::nullopt);

    EXPECT_EQ(pattern->GetToolBarStyle(), std::nullopt);
    EXPECT_FALSE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: SetToolBarStyle004
 * @tc.desc: Branch: if (toolBarStyle_ != barStyle) = false
 *           Condition: toolBarStyle_ remains the same
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetToolBarStyle004, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set initial style
    pattern->SetToolBarStyle(BarStyle::STANDARD);
    EXPECT_EQ(pattern->GetToolBarStyle(), BarStyle::STANDARD);

    // Reset safeAreaPaddingChanged_
    pattern->UpdateSafeAreaPaddingChanged(false);

    // Set to same style again
    pattern->SetToolBarStyle(BarStyle::STANDARD);

    EXPECT_EQ(pattern->GetToolBarStyle(), BarStyle::STANDARD);
    EXPECT_FALSE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: UpdateLayoutPropertyBeforeAnimation001
 * @tc.desc: Branch: if (needRunTitleBarAnimation && titleBarAnimationCount_ == 0) = true
 *           Branch: if (!hideTitleBar) = true
 *           Condition: titleBar animation needed, count is 0, not hiding
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateLayoutPropertyBeforeAnimation001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Set animation count to 0
    ASSERT_EQ(pattern->GetTitleBarAnimationCount(), 0);

    // Call with needRunTitleBarAnimation=true, hideTitleBar=false
    pattern->UpdateLayoutPropertyBeforeAnimation(node, true, false, false, false);

    // Verify title bar translate state was updated to TRANSLATE_HEIGHT (hide=false)
    auto translateState = layoutProperty->GetTitleBarTranslateStateValue(
        BarTranslateState::TRANSLATE_ZERO);
    EXPECT_EQ(translateState, BarTranslateState::TRANSLATE_HEIGHT);
}

/**
 * @tc.name: UpdateLayoutPropertyBeforeAnimation002
 * @tc.desc: Branch: if (needRunTitleBarAnimation && titleBarAnimationCount_ == 0) = true
 *           Branch: if (!hideTitleBar) = false
 *           Condition: titleBar animation needed, count is 0, hiding
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateLayoutPropertyBeforeAnimation002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Set animation count to 0
    ASSERT_EQ(pattern->GetTitleBarAnimationCount(), 0);

    // Call with needRunTitleBarAnimation=true, hideTitleBar=true
    pattern->UpdateLayoutPropertyBeforeAnimation(node, true, false, true, false);

    // Verify title bar translate state was updated to TRANSLATE_ZERO (hide=true)
    auto translateState = layoutProperty->GetTitleBarTranslateStateValue(
        BarTranslateState::TRANSLATE_HEIGHT);
    EXPECT_EQ(translateState, BarTranslateState::TRANSLATE_ZERO);
}

/**
 * @tc.name: UpdateLayoutPropertyBeforeAnimation003
 * @tc.desc: Branch: if (needRunTitleBarAnimation && titleBarAnimationCount_ == 0) = false
 *           Condition: titleBarAnimationCount_ > 0
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateLayoutPropertyBeforeAnimation003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Increment animation count
    pattern->OnTitleBarAnimationStart();
    EXPECT_GT(pattern->GetTitleBarAnimationCount(), 0);

    // Call with needRunTitleBarAnimation=true
    pattern->UpdateLayoutPropertyBeforeAnimation(node, true, false, false, false);

    // Verify translate state was not updated (remains default)
    auto translateState = layoutProperty->GetTitleBarTranslateStateValue(
        BarTranslateState::TRANSLATE_ZERO);
    EXPECT_EQ(translateState, BarTranslateState::TRANSLATE_ZERO);
}

/**
 * @tc.name: UpdateLayoutPropertyBeforeAnimation004
 * @tc.desc: Branch: if (needRunTitleBarAnimation && titleBarAnimationCount_ == 0) = false
 *           Branch: if (needRunToolBarAnimation && toolBarAnimationCount_ == 0) = true
 *           Branch: if (!hideToolBar) = true
 *           Condition: no titleBar animation, toolBar animation needed, not hiding
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateLayoutPropertyBeforeAnimation004, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Set toolBar animation count to 0
    ASSERT_EQ(pattern->GetToolBarAnimationCount(), 0);

    // Call with needRunTitleBarAnimation=false, needRunToolBarAnimation=true, hideToolBar=false
    pattern->UpdateLayoutPropertyBeforeAnimation(node, false, true, false, false);

    // Verify tool bar translate state was updated to TRANSLATE_HEIGHT
    auto translateState = layoutProperty->GetToolBarTranslateStateValue(
        BarTranslateState::TRANSLATE_ZERO);
    EXPECT_EQ(translateState, BarTranslateState::TRANSLATE_HEIGHT);
}

/**
 * @tc.name: UpdateLayoutPropertyBeforeAnimation005
 * @tc.desc: Branch: if (needRunToolBarAnimation && toolBarAnimationCount_ == 0) = true
 *           Branch: if (!hideToolBar) = false
 *           Condition: toolBar animation needed, hiding
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateLayoutPropertyBeforeAnimation005, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Set toolBar animation count to 0
    ASSERT_EQ(pattern->GetToolBarAnimationCount(), 0);

    // Call with needRunToolBarAnimation=true, hideToolBar=true
    pattern->UpdateLayoutPropertyBeforeAnimation(node, false, true, false, true);

    // Verify tool bar translate state was updated to TRANSLATE_ZERO
    auto translateState = layoutProperty->GetToolBarTranslateStateValue(
        BarTranslateState::TRANSLATE_HEIGHT);
    EXPECT_EQ(translateState, BarTranslateState::TRANSLATE_ZERO);
}

/**
 * @tc.name: UpdateLayoutPropertyBeforeAnimation006
 * @tc.desc: Branch: if (needRunToolBarAnimation && toolBarAnimationCount_ == 0) = false
 *           Condition: toolBarAnimationCount_ > 0
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateLayoutPropertyBeforeAnimation006, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Increment toolBar animation count
    pattern->OnToolBarAnimationStart();
    EXPECT_GT(pattern->GetToolBarAnimationCount(), 0);

    // Call with needRunToolBarAnimation=true
    pattern->UpdateLayoutPropertyBeforeAnimation(node, false, true, false, false);

    // Verify translate state was not updated
    auto translateState = layoutProperty->GetToolBarTranslateStateValue(
        BarTranslateState::TRANSLATE_ZERO);
    EXPECT_EQ(translateState, BarTranslateState::TRANSLATE_ZERO);
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation001
 * @tc.desc: Branch: if (!(needRunToolBarAnimation || needRunTitleBarAnimation)) = true
 *           Condition: neither animation is needed
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HandleTitleBarAndToolBarAnimation001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Verify initial state
    ASSERT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    ASSERT_EQ(pattern->GetToolBarAnimationCount(), 0);

    // Call with both animations not needed - should return early
    pattern->HandleTitleBarAndToolBarAnimation(node, false, false);

    // Verify animation counts remain unchanged (early return, no side effects)
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0);
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation002
 * @tc.desc: Branch: if (pattern->IsNeedHideToolBarForNavWidth()) = true
 *           Branch: if (!(needRunToolBarAnimation || needRunTitleBarAnimation)) = true
 *           Condition: need to hide toolBar for nav width, resets needRunToolBarAnimation
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HandleTitleBarAndToolBarAnimation002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set need to hide toolBar for nav width
    pattern->SetIsNeedHideToolBarForNavWidth(true);
    EXPECT_TRUE(pattern->IsNeedHideToolBarForNavWidth());

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Set toolBar translate state to something non-default
    layoutProperty->UpdateToolBarTranslateState(BarTranslateState::TRANSLATE_HEIGHT);
    EXPECT_EQ(layoutProperty->GetToolBarTranslateStateValue(BarTranslateState::TRANSLATE_ZERO),
        BarTranslateState::TRANSLATE_HEIGHT);

    // Verify initial animation count
    ASSERT_EQ(pattern->GetToolBarAnimationCount(), 0);

    // Call with toolBar animation needed
    pattern->HandleTitleBarAndToolBarAnimation(node, false, true);

    // Verify needHideToolBarForNavWidth flag remains set
    EXPECT_TRUE(pattern->IsNeedHideToolBarForNavWidth());
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation003
 * @tc.desc: Branch: if (needRunTitleBarAnimation && !hideTitleBar && titleBarNode &&
 *                     pattern->GetTitleBarAnimationCount() == 0) = true
 *           Condition: all conditions met for titleBar animation
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HandleTitleBarAndToolBarAnimation003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up titleBar node
    auto titleBarNode = CreateTitleBarNode();
    node->SetTitleBarNode(titleBarNode);

    // Set titleBar height
    pattern->SetTitleBarHeight(DEFAULT_TITLE_BAR_HEIGHT);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateHideTitleBar(false);

    // Animation count should be 0
    ASSERT_EQ(pattern->GetTitleBarAnimationCount(), 0);

    // Call with titleBar animation needed, not hiding
    pattern->HandleTitleBarAndToolBarAnimation(node, true, false);

    // Verify function execution completed without crash
    // The animation is scheduled in a task, so we verify the task was scheduled
    // by checking the node is still valid
    EXPECT_NE(pattern->GetHost(), nullptr);
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0); // Still 0 until task runs
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation004
 * @tc.desc: Branch: if (needRunTitleBarAnimation && !hideTitleBar && titleBarNode &&
 *                     pattern->GetTitleBarAnimationCount() == 0) = false
 *           Condition: hideTitleBar is true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HandleTitleBarAndToolBarAnimation004, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up titleBar node
    auto titleBarNode = CreateTitleBarNode();
    node->SetTitleBarNode(titleBarNode);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateHideTitleBar(true); // hide = true

    // Animation count should be 0
    ASSERT_EQ(pattern->GetTitleBarAnimationCount(), 0);

    // Call with titleBar animation needed, but hiding
    pattern->HandleTitleBarAndToolBarAnimation(node, true, false);

    // Verify function execution completed without crash
    // Animation count remains 0 until task runs
    EXPECT_NE(pattern->GetHost(), nullptr);
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation005
 * @tc.desc: Branch: if (needRunToolBarAnimation && !hideToolBar && toolBarNode &&
 *                     pattern->GetToolBarAnimationCount() == 0) = true
 *           Condition: all conditions met for toolBar animation
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HandleTitleBarAndToolBarAnimation005, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up toolBar nodes
    auto toolBarNode = CreateToolBarNode();
    auto toolBarDividerNode = CreateToolBarDividerNode();
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);

    // Set heights
    pattern->SetToolBarHeight(DEFAULT_TITLE_BAR_HEIGHT);
    pattern->SetToolBarDividerHeight(OPACITY_FULL);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateHideToolBar(false);

    // Animation count should be 0
    ASSERT_EQ(pattern->GetToolBarAnimationCount(), 0);

    // Call with toolBar animation needed, not hiding
    pattern->HandleTitleBarAndToolBarAnimation(node, false, true);

    // Verify function execution completed without crash
    // The animation is scheduled in a task
    EXPECT_NE(pattern->GetHost(), nullptr);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0); // Still 0 until task runs
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation006
 * @tc.desc: Branch: if (needRunToolBarAnimation && !hideToolBar && toolBarNode &&
 *                     pattern->GetToolBarAnimationCount() == 0) = false
 *           Condition: toolBarAnimationCount_ > 0
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HandleTitleBarAndToolBarAnimation006, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up toolBar nodes
    auto toolBarNode = CreateToolBarNode();
    auto toolBarDividerNode = CreateToolBarDividerNode();
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateHideToolBar(false);

    // Increment animation count
    pattern->OnToolBarAnimationStart();
    int initialCount = pattern->GetToolBarAnimationCount();
    EXPECT_GT(initialCount, 0);

    // Call with toolBar animation needed
    pattern->HandleTitleBarAndToolBarAnimation(node, false, true);

    // Verify animation count is still > 0 (animation already running, new one won't start)
    EXPECT_GT(pattern->GetToolBarAnimationCount(), 0);
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation007
 * @tc.desc: Branch: if (needRunTitleBarAnimation && !hideTitleBar && titleBarNode &&
 *                     pattern->GetTitleBarAnimationCount() == 0) = false
 *           Branch: if (needRunToolBarAnimation && !hideToolBar && toolBarNode &&
 *                     pattern->GetToolBarAnimationCount() == 0) = false
 *           Condition: titleBarNode is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HandleTitleBarAndToolBarAnimation007, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Don't set up titleBar node - it will be nullptr
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateHideTitleBar(false);

    // Animation count should be 0
    ASSERT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    ASSERT_EQ(pattern->GetToolBarAnimationCount(), 0);

    // Call with titleBar animation needed
    pattern->HandleTitleBarAndToolBarAnimation(node, true, false);

    // Verify animation count - titleBar animation should not start due to null node
    // Animation is scheduled in a task, but the actual animation won't run
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
}

/**
 * @tc.name: UpdateTitleBarProperty001
 * @tc.desc: Branch: if (hide) = true
 *           Condition: hiding title bar
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarProperty001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up titleBar node
    auto titleBarNode = CreateTitleBarNode();
    node->SetTitleBarNode(titleBarNode);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Call with hide=true
    pattern->UpdateTitleBarProperty(layoutProperty, true, node);

    // Verify visibility is GONE
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    auto visibility = titleBarLayoutProperty->GetVisibilityValue(VisibleType::VISIBLE);
    EXPECT_EQ(visibility, VisibleType::GONE);
}

/**
 * @tc.name: UpdateTitleBarProperty002
 * @tc.desc: Branch: if (hide) = false
 *           Branch: if (opts) = true
 *           Condition: showing title bar with safe area opts
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarProperty002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up titleBar node
    auto titleBarNode = CreateTitleBarNode();
    node->SetTitleBarNode(titleBarNode);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Set up safe area opts
    SetupLayoutPropertyWithSafeArea(node);

    // Call with hide=false
    pattern->UpdateTitleBarProperty(layoutProperty, false, node);

    // Verify visibility is VISIBLE
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    auto visibility = titleBarLayoutProperty->GetVisibilityValue(VisibleType::GONE);
    EXPECT_EQ(visibility, VisibleType::VISIBLE);
}

/**
 * @tc.name: UpdateTitleBarProperty003
 * @tc.desc: Branch: if (hide) = false
 *           Branch: if (opts) = false
 *           Condition: showing title bar without safe area opts
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarProperty003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up titleBar node
    auto titleBarNode = CreateTitleBarNode();
    node->SetTitleBarNode(titleBarNode);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Don't set up safe area opts

    // Call with hide=false
    pattern->UpdateTitleBarProperty(layoutProperty, false, node);

    // Verify visibility is VISIBLE
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    auto visibility = titleBarLayoutProperty->GetVisibilityValue(VisibleType::GONE);
    EXPECT_EQ(visibility, VisibleType::VISIBLE);
}

/**
 * @tc.name: UpdateTitleBarTranslateAndOpacity001
 * @tc.desc: Branch: if (titleBarNode) = true
 *           Branch: if (renderContext) = true
 *           Condition: hide = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarTranslateAndOpacity001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up titleBar node
    auto titleBarNode = CreateTitleBarNode();
    node->SetTitleBarNode(titleBarNode);

    float titleBarHeight = DEFAULT_TITLE_BAR_HEIGHT;

    // Call with hide=true
    pattern->UpdateTitleBarTranslateAndOpacity(true, titleBarNode, titleBarHeight);

    // Verify render context was updated
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    auto offset = renderContext->GetTranslateXYProperty();
    // Y should be -titleBarHeight when hiding
    EXPECT_NEAR(offset.GetY(), -titleBarHeight, FLOAT_EPSILON);

    auto opacity = renderContext->GetOpacityValue(OPACITY_FULL);
    EXPECT_NEAR(opacity, OPACITY_TRANSPARENT, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarTranslateAndOpacity002
 * @tc.desc: Branch: if (titleBarNode) = true
 *           Branch: if (renderContext) = true
 *           Condition: hide = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarTranslateAndOpacity002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up titleBar node
    auto titleBarNode = CreateTitleBarNode();
    node->SetTitleBarNode(titleBarNode);

    float titleBarHeight = DEFAULT_TITLE_BAR_HEIGHT;

    // Call with hide=false
    pattern->UpdateTitleBarTranslateAndOpacity(false, titleBarNode, titleBarHeight);

    // Verify render context was updated
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    auto offset = renderContext->GetTranslateXYProperty();
    // Y should be 0 when not hiding
    EXPECT_NEAR(offset.GetY(), OPACITY_TRANSPARENT, FLOAT_EPSILON);

    auto opacity = renderContext->GetOpacityValue(OPACITY_TRANSPARENT);
    EXPECT_NEAR(opacity, OPACITY_FULL, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarTranslateAndOpacity003
 * @tc.desc: Branch: if (titleBarNode) = false
 *           Condition: titleBarNode is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarTranslateAndOpacity003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Don't set up titleBar node - pass nullptr

    float titleBarHeight = DEFAULT_TITLE_BAR_HEIGHT;

    // Call with nullptr titleBarNode - should not crash
    pattern->UpdateTitleBarTranslateAndOpacity(false, nullptr, titleBarHeight);
}

/**
 * @tc.name: UpdateToolBarAndDividerProperty001
 * @tc.desc: Branch: if (hide || !toolBarNode->HasValidContent()) = true
 *           Condition: hiding tool bar
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateToolBarAndDividerProperty001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up toolBar nodes
    auto toolBarNode = CreateToolBarNode();
    auto toolBarDividerNode = CreateToolBarDividerNode();
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Call with hide=true
    pattern->UpdateToolBarAndDividerProperty(layoutProperty, true, node);

    // Verify visibility is GONE
    auto toolBarLayoutProperty = toolBarNode->GetLayoutProperty();
    ASSERT_NE(toolBarLayoutProperty, nullptr);
    auto visibility = toolBarLayoutProperty->GetVisibilityValue(VisibleType::VISIBLE);
    EXPECT_EQ(visibility, VisibleType::GONE);
}

/**
 * @tc.name: UpdateToolBarAndDividerProperty002
 * @tc.desc: Branch: if (hide || !toolBarNode->HasValidContent()) = false
 *           Branch: if (toolBarDividerLayoutProperty) = true
 *           Branch: if (opts) = true
 *           Condition: showing tool bar with divider and safe area opts
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateToolBarAndDividerProperty002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up toolBar nodes
    auto toolBarNode = CreateToolBarNode();
    auto toolBarDividerNode = CreateToolBarDividerNode();
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);

    // Set hasValidContent to true (default is false)
    toolBarNode->SetHasValidContent(true);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Set up safe area opts
    SetupLayoutPropertyWithSafeArea(node);

    // Call with hide=false
    pattern->UpdateToolBarAndDividerProperty(layoutProperty, false, node);

    // Verify visibility is VISIBLE
    auto toolBarLayoutProperty = toolBarNode->GetLayoutProperty();
    ASSERT_NE(toolBarLayoutProperty, nullptr);
    auto visibility = toolBarLayoutProperty->GetVisibilityValue(VisibleType::GONE);
    EXPECT_EQ(visibility, VisibleType::VISIBLE);

    // Verify divider is also VISIBLE
    auto dividerLayoutProperty = toolBarDividerNode->GetLayoutProperty();
    ASSERT_NE(dividerLayoutProperty, nullptr);
    auto dividerVisibility = dividerLayoutProperty->GetVisibilityValue(VisibleType::GONE);
    EXPECT_EQ(dividerVisibility, VisibleType::VISIBLE);
}

/**
 * @tc.name: UpdateToolBarAndDividerProperty003
 * @tc.desc: Branch: if (hide || !toolBarNode->HasValidContent()) = false
 *           Branch: if (toolBarDividerLayoutProperty) = false
 *           Condition: showing tool bar without divider
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateToolBarAndDividerProperty003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up toolBar node without divider
    auto toolBarNode = CreateToolBarNode();
    node->SetToolBarNode(toolBarNode);
    // Don't set divider node

    // Set hasValidContent to true (default is false)
    toolBarNode->SetHasValidContent(true);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Call with hide=false
    pattern->UpdateToolBarAndDividerProperty(layoutProperty, false, node);

    // Verify visibility is VISIBLE
    auto toolBarLayoutProperty = toolBarNode->GetLayoutProperty();
    ASSERT_NE(toolBarLayoutProperty, nullptr);
    auto visibility = toolBarLayoutProperty->GetVisibilityValue(VisibleType::GONE);
    EXPECT_EQ(visibility, VisibleType::VISIBLE);
}

/**
 * @tc.name: UpdateToolBarAndDividerTranslateAndOpacity001
 * @tc.desc: Branch: if (toolBarNode) = true
 *           Branch: if (renderContext) = true
 *           Branch: if (toolbarDividerNode) = true
 *           Condition: hide = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateToolBarAndDividerTranslateAndOpacity001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up toolBar nodes
    auto toolBarNode = CreateToolBarNode();
    auto toolBarDividerNode = CreateToolBarDividerNode();
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);

    float toolBarHeight = DEFAULT_TITLE_BAR_HEIGHT;
    float toolBarDividerHeight = OPACITY_FULL;

    // Call with hide=true
    pattern->UpdateToolBarAndDividerTranslateAndOpacity(
        true, toolBarNode, toolBarHeight, toolBarDividerNode, toolBarDividerHeight);

    // Verify render context was updated for toolBar
    auto renderContext = toolBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    auto offset = renderContext->GetTranslateXYProperty();
    // Y should be (toolBarHeight + toolBarDividerHeight) when hiding
    EXPECT_NEAR(offset.GetY(), toolBarHeight + toolBarDividerHeight, FLOAT_EPSILON);

    auto opacity = renderContext->GetOpacityValue(OPACITY_FULL);
    EXPECT_NEAR(opacity, OPACITY_TRANSPARENT, FLOAT_EPSILON);

    // Verify divider was also updated
    auto dividerRenderContext = toolBarDividerNode->GetRenderContext();
    ASSERT_NE(dividerRenderContext, nullptr);

    auto dividerOffset = dividerRenderContext->GetTranslateXYProperty();
    EXPECT_NEAR(dividerOffset.GetY(), toolBarHeight + toolBarDividerHeight, FLOAT_EPSILON);

    auto dividerOpacity = dividerRenderContext->GetOpacityValue(OPACITY_FULL);
    EXPECT_NEAR(dividerOpacity, OPACITY_TRANSPARENT, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateToolBarAndDividerTranslateAndOpacity002
 * @tc.desc: Branch: if (toolBarNode) = true
 *           Branch: if (renderContext) = true
 *           Branch: if (toolbarDividerNode) = true
 *           Condition: hide = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateToolBarAndDividerTranslateAndOpacity002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up toolBar nodes
    auto toolBarNode = CreateToolBarNode();
    auto toolBarDividerNode = CreateToolBarDividerNode();
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);

    float toolBarHeight = DEFAULT_TITLE_BAR_HEIGHT;
    float toolBarDividerHeight = OPACITY_FULL;

    // Call with hide=false
    pattern->UpdateToolBarAndDividerTranslateAndOpacity(
        false, toolBarNode, toolBarHeight, toolBarDividerNode, toolBarDividerHeight);

    // Verify render context was updated for toolBar
    auto renderContext = toolBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    auto offset = renderContext->GetTranslateXYProperty();
    // Y should be 0 when not hiding
    EXPECT_NEAR(offset.GetY(), OPACITY_TRANSPARENT, FLOAT_EPSILON);

    auto opacity = renderContext->GetOpacityValue(OPACITY_TRANSPARENT);
    EXPECT_NEAR(opacity, OPACITY_FULL, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateToolBarAndDividerTranslateAndOpacity003
 * @tc.desc: Branch: if (toolBarNode) = false
 *           Condition: toolBarNode is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateToolBarAndDividerTranslateAndOpacity003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    float toolBarHeight = DEFAULT_TITLE_BAR_HEIGHT;
    float toolBarDividerHeight = OPACITY_FULL;

    // Call with nullptr toolBarNode - should not crash
    pattern->UpdateToolBarAndDividerTranslateAndOpacity(
        false, nullptr, toolBarHeight, nullptr, toolBarDividerHeight);
}

/**
 * @tc.name: OnToolBarAnimationFinish001
 * @tc.desc: Branch: if (toolBarAnimationCount_ > 0) = true
 *           Condition: multiple animations running
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnToolBarAnimationFinish001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Start multiple animations
    pattern->OnToolBarAnimationStart();
    pattern->OnToolBarAnimationStart();
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), ANIMATION_COUNT_TWO);

    // Finish one animation
    pattern->OnToolBarAnimationFinish();

    // Count should be 1, not reset yet
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), ANIMATION_COUNT_ONE);
}

/**
 * @tc.name: OnToolBarAnimationFinish002
 * @tc.desc: Branch: if (toolBarAnimationCount_ > 0) = false
 *           Condition: last animation finishes
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnToolBarAnimationFinish002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Start one animation
    pattern->OnToolBarAnimationStart();
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 1);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateHideToolBar(false);

    // Finish the animation
    pattern->OnToolBarAnimationFinish();

    // Count should be 0
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0);
}

/**
 * @tc.name: OnTitleBarAnimationFinish001
 * @tc.desc: Branch: if (titleBarAnimationCount_ > 0) = true
 *           Condition: multiple animations running
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnTitleBarAnimationFinish001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Start multiple animations
    pattern->OnTitleBarAnimationStart();
    pattern->OnTitleBarAnimationStart();
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), ANIMATION_COUNT_TWO);

    // Finish one animation
    pattern->OnTitleBarAnimationFinish();

    // Count should be 1, not reset yet
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), ANIMATION_COUNT_ONE);
}

/**
 * @tc.name: OnTitleBarAnimationFinish002
 * @tc.desc: Branch: if (titleBarAnimationCount_ > 0) = false
 *           Condition: last animation finishes
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnTitleBarAnimationFinish002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Start one animation
    pattern->OnTitleBarAnimationStart();
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 1);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateHideTitleBar(false);

    // Finish the animation
    pattern->OnTitleBarAnimationFinish();

    // Count should be 0
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
}

/**
 * @tc.name: SetIsNeedHideToolBarForNavWidth001
 * @tc.desc: Test SetIsNeedHideToolBarForNavWidth interface
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetIsNeedHideToolBarForNavWidth001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Default should be false
    EXPECT_FALSE(pattern->IsNeedHideToolBarForNavWidth());

    // Set to true
    pattern->SetIsNeedHideToolBarForNavWidth(true);
    EXPECT_TRUE(pattern->IsNeedHideToolBarForNavWidth());

    // Set to false
    pattern->SetIsNeedHideToolBarForNavWidth(false);
    EXPECT_FALSE(pattern->IsNeedHideToolBarForNavWidth());
}

/**
 * @tc.name: UpdateSafeAreaPaddingChanged001
 * @tc.desc: Test UpdateSafeAreaPaddingChanged interface
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateSafeAreaPaddingChanged001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Default should be false
    EXPECT_FALSE(pattern->IsSafeAreaPaddingChanged());

    // Set to true
    pattern->UpdateSafeAreaPaddingChanged(true);
    EXPECT_TRUE(pattern->IsSafeAreaPaddingChanged());

    // Set to false
    pattern->UpdateSafeAreaPaddingChanged(false);
    EXPECT_FALSE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: SetTitleBarHeight001
 * @tc.desc: Test SetTitleBarHeight and GetTitleBarHeight interface
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitleBarHeight001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Default should be 0
    EXPECT_EQ(pattern->GetTitleBarHeight(), OPACITY_TRANSPARENT);

    // Set height
    pattern->SetTitleBarHeight(TITLE_BAR_HEIGHT_LARGE);
    EXPECT_EQ(pattern->GetTitleBarHeight(), TITLE_BAR_HEIGHT_LARGE);

    // Set another height
    pattern->SetTitleBarHeight(TITLE_BAR_HEIGHT_LARGER);
    EXPECT_EQ(pattern->GetTitleBarHeight(), TITLE_BAR_HEIGHT_LARGER);
}

/**
 * @tc.name: SetToolBarHeight001
 * @tc.desc: Test SetToolBarHeight and GetToolBarHeight interface
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetToolBarHeight001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Default should be 0
    EXPECT_EQ(pattern->GetToolBarHeight(), OPACITY_TRANSPARENT);

    // Set height
    pattern->SetToolBarHeight(DEFAULT_TOOL_BAR_HEIGHT);
    EXPECT_EQ(pattern->GetToolBarHeight(), DEFAULT_TOOL_BAR_HEIGHT);
}

/**
 * @tc.name: SetToolBarDividerHeight001
 * @tc.desc: Test SetToolBarDividerHeight and GetToolBarDividerHeight interface
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetToolBarDividerHeight001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Default should be 0
    EXPECT_EQ(pattern->GetToolBarDividerHeight(), OPACITY_TRANSPARENT);

    // Set height
    pattern->SetToolBarDividerHeight(OPACITY_FULL);
    EXPECT_EQ(pattern->GetToolBarDividerHeight(), OPACITY_FULL);
}

/**
 * @tc.name: MarkSafeAreaPaddingChangedWithCheckTitleBar001
 * @tc.desc: Branch: if (titleBarStyle_.value_or(...) != BarStyle::SAFE_AREA_PADDING) = true
 *           Condition: titleBar style is not SAFE_AREA_PADDING
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, MarkSafeAreaPaddingChangedWithCheckTitleBar001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set style to STANDARD
    pattern->SetTitleBarStyle(BarStyle::STANDARD);
    pattern->UpdateSafeAreaPaddingChanged(false);

    // Call with different height
    pattern->MarkSafeAreaPaddingChangedWithCheckTitleBar(DEFAULT_TITLE_BAR_HEIGHT);

    // Should return early, safeAreaPaddingChanged_ should remain false
    EXPECT_FALSE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: MarkSafeAreaPaddingChangedWithCheckTitleBar002
 * @tc.desc: Branch: if (titleBarStyle_.value_or(...) != BarStyle::SAFE_AREA_PADDING) = false
 *           Branch: if (!NearEqual(titleBarHeight, titleBarHeight_)) = true
 *           Condition: titleBar style is SAFE_AREA_PADDING and height changed
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, MarkSafeAreaPaddingChangedWithCheckTitleBar002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set style to SAFE_AREA_PADDING
    pattern->SetTitleBarStyle(BarStyle::SAFE_AREA_PADDING);
    pattern->SetTitleBarHeight(TITLE_BAR_HEIGHT_LARGE);
    pattern->UpdateSafeAreaPaddingChanged(false);

    // Call with different height
    pattern->MarkSafeAreaPaddingChangedWithCheckTitleBar(TITLE_BAR_HEIGHT_LARGER);

    // safeAreaPaddingChanged_ should be true
    EXPECT_TRUE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: MarkSafeAreaPaddingChangedWithCheckTitleBar003
 * @tc.desc: Branch: if (!NearEqual(titleBarHeight, titleBarHeight_)) = false
 *           Branch: if (titleBarNode && NavigationTitleUtil::CalculateTitlebarOffset(titleBarNode)
 *                          != titleBarOffsetY_) = true
 *           Condition: height same but offset changed
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, MarkSafeAreaPaddingChangedWithCheckTitleBar003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set style to SAFE_AREA_PADDING
    pattern->SetTitleBarStyle(BarStyle::SAFE_AREA_PADDING);
    pattern->SetTitleBarHeight(TITLE_BAR_HEIGHT_LARGE);
    pattern->SetTitleBarOffsetY(TITLE_BAR_OFFSET_Y);
    pattern->UpdateSafeAreaPaddingChanged(false);

    // Call with same height
    pattern->MarkSafeAreaPaddingChangedWithCheckTitleBar(TITLE_BAR_HEIGHT_LARGE);

    // safeAreaPaddingChanged_ should be true if offset is different
    // (CalculateTitlebarOffset would return actual offset)
}

/**
 * @tc.name: HideOrShowTitleBarImmediately001
 * @tc.desc: Test HideOrShowTitleBarImmediately with hide=true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HideOrShowTitleBarImmediately001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up titleBar node
    auto titleBarNode = CreateTitleBarNode();
    node->SetTitleBarNode(titleBarNode);

    pattern->SetTitleBarHeight(DEFAULT_TITLE_BAR_HEIGHT);

    // Hide title bar
    pattern->HideOrShowTitleBarImmediately(node, true);

    // Verify visibility is GONE
    auto titleBarLayoutProperty = titleBarNode->GetLayoutProperty();
    ASSERT_NE(titleBarLayoutProperty, nullptr);
    auto visibility = titleBarLayoutProperty->GetVisibilityValue(VisibleType::VISIBLE);
    EXPECT_EQ(visibility, VisibleType::GONE);
}

/**
 * @tc.name: HideOrShowToolBarImmediately001
 * @tc.desc: Test HideOrShowToolBarImmediately with hide=true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HideOrShowToolBarImmediately001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up toolBar nodes
    auto toolBarNode = CreateToolBarNode();
    auto toolBarDividerNode = CreateToolBarDividerNode();
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);

    pattern->SetToolBarHeight(DEFAULT_TITLE_BAR_HEIGHT);
    pattern->SetToolBarDividerHeight(OPACITY_FULL);

    // Hide tool bar
    pattern->HideOrShowToolBarImmediately(node, true);

    // Verify visibility is GONE
    auto toolBarLayoutProperty = toolBarNode->GetLayoutProperty();
    ASSERT_NE(toolBarLayoutProperty, nullptr);
    auto visibility = toolBarLayoutProperty->GetVisibilityValue(VisibleType::VISIBLE);
    EXPECT_EQ(visibility, VisibleType::GONE);
}

/**
 * @tc.name: BarAnimationFinishCallback001
 * @tc.desc: Test BarAnimationFinishCallback with both animations
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, BarAnimationFinishCallback001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Start animations
    pattern->OnTitleBarAnimationStart();
    pattern->OnToolBarAnimationStart();
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 1);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 1);

    // Call finish callback
    pattern->BarAnimationFinishCallback(true, true, INVALID_ANIMATION_ID);

    // Both counts should be 0
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0);
}

/**
 * @tc.name: BarAnimationPropertyCallback001
 * @tc.desc: Test BarAnimationPropertyCallback with titleBar animation
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, BarAnimationPropertyCallback001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Set up titleBar node
    auto titleBarNode = CreateTitleBarNode();
    node->SetTitleBarNode(titleBarNode);

    pattern->SetTitleBarHeight(DEFAULT_TITLE_BAR_HEIGHT);
    EXPECT_EQ(pattern->GetTitleBarHeight(), DEFAULT_TITLE_BAR_HEIGHT);

    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // Call with titleBar animation, hideTitle=false
    // hideTitle=false means: translate state = TRANSLATE_ZERO, offset = 0
    pattern->BarAnimationPropertyCallback(true, false, false, false);

    // Verify titleBar translate state was updated
    // hideTitle=false => TRANSLATE_ZERO (showing)
    auto translateState = layoutProperty->GetTitleBarTranslateStateValue(
        BarTranslateState::TRANSLATE_HEIGHT);
    EXPECT_EQ(translateState, BarTranslateState::TRANSLATE_ZERO);

    // Verify titleBar render context was updated
    // hideTitle=false => offset.Y = 0, opacity = 1
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto offset = renderContext->GetTranslateXYProperty();
    EXPECT_NEAR(offset.GetY(), 0.0f, FLOAT_EPSILON);

    auto opacity = renderContext->GetOpacityValue(0.0f);
    EXPECT_NEAR(opacity, OPACITY_FULL, FLOAT_EPSILON);
}

/**
 * @tc.name: RemoveAnimation001
 * @tc.desc: Test RemoveAnimation interface
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, RemoveAnimation001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    // Verify that calling RemoveAnimation with non-existent IDs doesn't crash
    // and doesn't cause undefined behavior
    // Since we can't easily create real AnimationUtils::Animation objects,
    // we verify the method handles non-existent animation IDs gracefully

    // RemoveAnimation should handle non-existent animation IDs without crashing
    pattern->RemoveAnimation(INVALID_ANIMATION_ID);
    pattern->RemoveAnimation(TEST_ANIMATION_ID_1);
    pattern->RemoveAnimation(-1);
    pattern->RemoveAnimation(TEST_ANIMATION_ID_999);

    // Verify pattern is still valid after calls
    EXPECT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0);

    // Verify nextBarAnimationId_ hasn't been affected
    // The ID should still be 0 since no animations were added
    EXPECT_EQ(pattern->GetTitleBarHeight(), OPACITY_TRANSPARENT);
    EXPECT_EQ(pattern->GetToolBarHeight(), OPACITY_TRANSPARENT);
}

/**
 * @tc.name: InitOnTouchEvent001
 * @tc.desc: Branch: CHECK_NULL_VOID(host)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create NavDestinationPatternBase test node.
     */
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    /**
     * @tc.steps: step2. Call InitOnTouchEvent with nullptr host.
     */
    pattern->InitOnTouchEvent(nullptr);
    SUCCEED();
}

/**
 * @tc.name: InitOnTouchEvent002
 * @tc.desc: Branch: if (!forceSplitMgr->IsForceSplitSupported(false))
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create destination host and disable force split support.
     */
    auto destNode = CreateNavDestinationGroupNode();
    ASSERT_NE(destNode, nullptr);
    auto pattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(pattern, nullptr);
    auto context = destNode->GetContext();
    ASSERT_NE(context, nullptr);
    auto eventManager = context->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->hitTestFrameNodeListener_.clear();
    context->GetForceSplitManager()->SetForceSplitSupported(false);

    /**
     * @tc.steps: step2. Call InitOnTouchEvent and verify no listener is registered.
     */
    pattern->InitOnTouchEvent(destNode);
    EXPECT_EQ(eventManager->hitTestFrameNodeListener_.count(destNode->GetId()), 0u);
}

/**
 * @tc.name: InitOnTouchEvent003
 * @tc.desc: Branch: register callback when force split supported.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create destination host and enable force split support.
     */
    auto destNode = CreateNavDestinationGroupNode();
    ASSERT_NE(destNode, nullptr);
    auto pattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(pattern, nullptr);
    auto context = destNode->GetContext();
    ASSERT_NE(context, nullptr);
    auto eventManager = context->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->hitTestFrameNodeListener_.clear();
    context->GetForceSplitManager()->SetForceSplitSupported(true);

    /**
     * @tc.steps: step2. Call InitOnTouchEvent and verify listener registration by node id.
     */
    pattern->InitOnTouchEvent(destNode);
    EXPECT_EQ(eventManager->hitTestFrameNodeListener_.count(destNode->GetId()), 1u);
}

/**
 * @tc.name: InitOnTouchEvent004
 * @tc.desc: Branch in callback: if (!navPattern->IsForceSplitSuccess()) return.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build navigation + destination relation and set forceSplitSuccess to false.
     */
    auto navNode = CreateNavigationGroupNode();
    auto destNode = CreateNavDestinationGroupNode();
    ASSERT_NE(navNode, nullptr);
    ASSERT_NE(destNode, nullptr);
    auto destPattern = destNode->GetPattern<NavDestinationPattern>();
    auto navPattern = navNode->GetPattern<NavigationPattern>();
    ASSERT_NE(destPattern, nullptr);
    ASSERT_NE(navPattern, nullptr);
    destPattern->SetNavigationNode(navNode);
    navPattern->SetIsHomeNodeTouched(std::nullopt);
    navPattern->forceSplitSuccess_ = false;
    navPattern->SetForceSplitUseNavBar(false);

    auto context = destNode->GetContext();
    ASSERT_NE(context, nullptr);
    context->GetForceSplitManager()->SetForceSplitSupported(true);
    auto eventManager = context->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->hitTestFrameNodeListener_.clear();
    destPattern->InitOnTouchEvent(destNode);

    /**
     * @tc.steps: step2. Trigger registered hit-test callback.
     */
    auto it = eventManager->hitTestFrameNodeListener_.find(destNode->GetId());
    ASSERT_NE(it, eventManager->hitTestFrameNodeListener_.end());
    TouchEvent info;
    it->second(info);
    /**
     * @tc.steps: step3. Verify homeNodeTouched remains nullopt due to early return.
     */
    EXPECT_EQ(navPattern->IsHomeNodeTouched(), std::nullopt);
}

/**
 * @tc.name: InitOnTouchEvent005
 * @tc.desc: Branch in callback: IsForceSplitUseNavBar=true and host is NavBarNode.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build navigation + NavBar relation and enable forceSplitUseNavBar.
     */
    auto navNode = CreateNavigationGroupNode();
    auto navBar = CreateNavBarNode();
    ASSERT_NE(navNode, nullptr);
    ASSERT_NE(navBar, nullptr);
    auto navBarPattern = navBar->GetPattern<NavBarPattern>();
    auto navPattern = navNode->GetPattern<NavigationPattern>();
    ASSERT_NE(navBarPattern, nullptr);
    ASSERT_NE(navPattern, nullptr);
    navBarPattern->SetNavigationNode(navNode);
    navPattern->forceSplitSuccess_ = true;
    navPattern->SetForceSplitUseNavBar(true);
    navPattern->SetIsHomeNodeTouched(std::nullopt);

    auto context = navBar->GetContext();
    ASSERT_NE(context, nullptr);
    context->GetForceSplitManager()->SetForceSplitSupported(true);
    auto eventManager = context->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->hitTestFrameNodeListener_.clear();
    navBarPattern->InitOnTouchEvent(navBar);

    /**
     * @tc.steps: step2. Trigger registered hit-test callback.
     */
    auto it = eventManager->hitTestFrameNodeListener_.find(navBar->GetId());
    ASSERT_NE(it, eventManager->hitTestFrameNodeListener_.end());

    TouchEvent info;
    it->second(info);
    /**
     * @tc.steps: step3. Verify homeNodeTouched becomes true for NavBar host.
     */
    EXPECT_EQ(navPattern->IsHomeNodeTouched(), std::optional<bool>(true));
}

/**
 * @tc.name: InitOnTouchEvent006
 * @tc.desc: Branch in callback: IsForceSplitUseNavBar=false and host HOME destination.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build navigation + destination relation and set destination type to HOME.
     */
    auto navNode = CreateNavigationGroupNode();
    auto destNode = CreateNavDestinationGroupNode();
    ASSERT_NE(navNode, nullptr);
    ASSERT_NE(destNode, nullptr);
    auto destPattern = destNode->GetPattern<NavDestinationPattern>();
    auto navPattern = navNode->GetPattern<NavigationPattern>();
    ASSERT_NE(destPattern, nullptr);
    ASSERT_NE(navPattern, nullptr);
    destPattern->SetNavigationNode(navNode);
    navPattern->forceSplitSuccess_ = true;
    navPattern->SetForceSplitUseNavBar(false);
    navPattern->SetIsHomeNodeTouched(std::nullopt);
    destNode->SetNavDestinationType(NavDestinationType::HOME);

    auto context = destNode->GetContext();
    ASSERT_NE(context, nullptr);
    context->GetForceSplitManager()->SetForceSplitSupported(true);
    auto eventManager = context->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->hitTestFrameNodeListener_.clear();
    destPattern->InitOnTouchEvent(destNode);

    /**
     * @tc.steps: step2. Trigger registered hit-test callback on non-NavBar path.
     */
    auto it = eventManager->hitTestFrameNodeListener_.find(destNode->GetId());
    ASSERT_NE(it, eventManager->hitTestFrameNodeListener_.end());

    TouchEvent info;
    it->second(info);
    /**
     * @tc.steps: step3. Verify homeNodeTouched becomes true.
     */
    EXPECT_EQ(navPattern->IsHomeNodeTouched(), std::optional<bool>(true));
}

/**
 * @tc.name: InitOnTouchEvent007
 * @tc.desc: Branch in callback: IsForceSplitUseNavBar=false and host non-HOME destination.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build navigation + destination relation and set destination type to DETAIL.
     */
    auto navNode = CreateNavigationGroupNode();
    auto destNode = CreateNavDestinationGroupNode();
    ASSERT_NE(navNode, nullptr);
    ASSERT_NE(destNode, nullptr);
    auto destPattern = destNode->GetPattern<NavDestinationPattern>();
    auto navPattern = navNode->GetPattern<NavigationPattern>();
    ASSERT_NE(destPattern, nullptr);
    ASSERT_NE(navPattern, nullptr);
    destPattern->SetNavigationNode(navNode);
    navPattern->forceSplitSuccess_ = true;
    navPattern->SetForceSplitUseNavBar(false);
    navPattern->SetIsHomeNodeTouched(std::nullopt);
    destNode->SetNavDestinationType(NavDestinationType::DETAIL);

    auto context = destNode->GetContext();
    ASSERT_NE(context, nullptr);
    context->GetForceSplitManager()->SetForceSplitSupported(true);
    auto eventManager = context->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->hitTestFrameNodeListener_.clear();
    destPattern->InitOnTouchEvent(destNode);

    /**
     * @tc.steps: step2. Trigger registered hit-test callback on non-NavBar path.
     */
    auto it = eventManager->hitTestFrameNodeListener_.find(destNode->GetId());
    ASSERT_NE(it, eventManager->hitTestFrameNodeListener_.end());

    TouchEvent info;
    it->second(info);
    /**
     * @tc.steps: step3. Verify homeNodeTouched becomes false.
     */
    EXPECT_EQ(navPattern->IsHomeNodeTouched(), std::optional<bool>(false));
}

/**
 * @tc.name: InitOnTouchEvent008
 * @tc.desc: Branch in callback: navNode is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create destination host without binding navigation node.
     */
    auto destNode = CreateNavDestinationGroupNode();
    ASSERT_NE(destNode, nullptr);
    auto destPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(destPattern, nullptr);

    auto context = destNode->GetContext();
    ASSERT_NE(context, nullptr);
    context->GetForceSplitManager()->SetForceSplitSupported(true);
    auto eventManager = context->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->hitTestFrameNodeListener_.clear();
    destPattern->InitOnTouchEvent(destNode);

    /**
     * @tc.steps: step2. Trigger registered callback and verify safe return.
     */
    auto it = eventManager->hitTestFrameNodeListener_.find(destNode->GetId());
    ASSERT_NE(it, eventManager->hitTestFrameNodeListener_.end());

    TouchEvent info;
    it->second(info);
    SUCCEED();
}

/**
 * @tc.name: InitOnTouchEvent009
 * @tc.desc: Branch in callback: navPattern is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build navigation host and destination host, then bind them.
     */
    auto fakeNavNode = CreateNavigationGroupNode();
    auto destNode = CreateNavDestinationGroupNode();
    ASSERT_NE(fakeNavNode, nullptr);
    ASSERT_NE(destNode, nullptr);
    auto destPattern = destNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(destPattern, nullptr);
    destPattern->SetNavigationNode(fakeNavNode);

    auto context = destNode->GetContext();
    ASSERT_NE(context, nullptr);
    context->GetForceSplitManager()->SetForceSplitSupported(true);
    auto eventManager = context->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->hitTestFrameNodeListener_.clear();
    destPattern->InitOnTouchEvent(destNode);

    /**
     * @tc.steps: step2. Trigger callback after replacing host pattern with base Pattern.
     */
    auto it = eventManager->hitTestFrameNodeListener_.find(destNode->GetId());
    ASSERT_NE(it, eventManager->hitTestFrameNodeListener_.end());

    auto originPattern = fakeNavNode->pattern_;
    fakeNavNode->pattern_ = AceType::MakeRefPtr<Pattern>();
    TouchEvent info;
    it->second(info);
    /**
     * @tc.steps: step3. Restore original host pattern and verify no crash.
     */
    fakeNavNode->pattern_ = originPattern;
    SUCCEED();
}

/**
 * @tc.name: InitOnTouchEvent010
 * @tc.desc: Branch in callback: IsForceSplitUseNavBar=true and host is not NavBarNode.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitOnTouchEvent010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Build navigation + destination relation with forceSplitUseNavBar enabled.
     */
    auto navNode = CreateNavigationGroupNode();
    auto destNode = CreateNavDestinationGroupNode();
    ASSERT_NE(navNode, nullptr);
    ASSERT_NE(destNode, nullptr);
    auto destPattern = destNode->GetPattern<NavDestinationPattern>();
    auto navPattern = navNode->GetPattern<NavigationPattern>();
    ASSERT_NE(destPattern, nullptr);
    ASSERT_NE(navPattern, nullptr);
    destPattern->SetNavigationNode(navNode);
    navPattern->forceSplitSuccess_ = true;
    navPattern->SetForceSplitUseNavBar(true);
    navPattern->SetIsHomeNodeTouched(std::nullopt);

    auto context = destNode->GetContext();
    ASSERT_NE(context, nullptr);
    context->GetForceSplitManager()->SetForceSplitSupported(true);
    auto eventManager = context->GetEventManager();
    ASSERT_NE(eventManager, nullptr);
    eventManager->hitTestFrameNodeListener_.clear();
    destPattern->InitOnTouchEvent(destNode);

    /**
     * @tc.steps: step2. Trigger callback using non-NavBar host.
     */
    auto it = eventManager->hitTestFrameNodeListener_.find(destNode->GetId());
    ASSERT_NE(it, eventManager->hitTestFrameNodeListener_.end());

    TouchEvent info;
    it->second(info);
    /**
     * @tc.steps: step3. Verify homeNodeTouched is set to false.
     */
    EXPECT_EQ(navPattern->IsHomeNodeTouched(), std::optional<bool>(false));
}

// ===================== Scroll effect chain / bar animation branch tests =====================

/**
 * @tc.name: ParseScrollOffsetValue001
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarNode) = true
 *           Condition: titleBarNode is nullptr
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ParseScrollOffsetValue001, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarNodeWithTitleBarPattern();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    pattern->ParseScrollOffsetValue(nullptr);

    EXPECT_FALSE(titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_FALSE(titleBarPattern->GetParseEndOffset().has_value());
}

/**
 * @tc.name: ParseScrollOffsetValue002
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarPattern) = true
 *           Condition: titleBarNode pattern is not TitleBarPattern
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ParseScrollOffsetValue002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    EXPECT_EQ(titleBarNode->GetPattern<TitleBarPattern>(), nullptr);

    pattern->ParseScrollOffsetValue(titleBarNode);

    SUCCEED();
}

/**
 * @tc.name: ParseScrollOffsetValue003
 * @tc.desc: Branch: if (!scrollEffectOptionsOpt.has_value()) = true
 *           Condition: scrollEffectOptions is nullopt
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ParseScrollOffsetValue003, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);

    context.pattern->ParseScrollOffsetValue(context.titleBarNode);

    EXPECT_FALSE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_FALSE(context.titleBarPattern->GetParseEndOffset().has_value());
}

/**
 * @tc.name: ParseScrollOffsetValue004
 * @tc.desc: Branch: if (blurEffectiveStartOffset.has_value()) = true
 *           Branch: if (GreatOrEqual(startOffsetValue, 0.0f)) = true
 *           Branch: if (blurEffectiveEndOffset.has_value()) = true
 *           Branch: if (GreatOrEqual(endOffsetValue, 0.0f)) = true
 *           Branch: if (!blurEffectiveEndOffset.has_value() || LessNotEqual(endOffset, startOffset)
 *                     || !endOffsetValid) = false
 *           Branch: if (scrollEffectType == ScrollEffectType::COMMON_BLUR) not reached (valid end)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ParseScrollOffsetValue004, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));

    context.pattern->ParseScrollOffsetValue(context.titleBarNode);

    ASSERT_TRUE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseStartOffset().value().ConvertToPx(), 10.0, FLOAT_EPSILON);
    ASSERT_TRUE(context.titleBarPattern->GetParseEndOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseEndOffset().value().ConvertToPx(), 100.0, FLOAT_EPSILON);
}

/**
 * @tc.name: ParseScrollOffsetValue005
 * @tc.desc: Branch: valid start/end offsets with GRADUAL_BLUR type
 *           Branch: if (!blurEffectiveEndOffset.has_value() || ...) = false
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ParseScrollOffsetValue005, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::GRADUAL_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));

    context.pattern->ParseScrollOffsetValue(context.titleBarNode);

    ASSERT_TRUE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseStartOffset().value().ConvertToPx(), 10.0, FLOAT_EPSILON);
    ASSERT_TRUE(context.titleBarPattern->GetParseEndOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseEndOffset().value().ConvertToPx(), 100.0, FLOAT_EPSILON);
}

/**
 * @tc.name: ParseScrollOffsetValue006
 * @tc.desc: Branch: if (GreatOrEqual(startOffsetValue, 0.0f)) = false (negative start)
 *           Branch: if (GreatOrEqual(endOffsetValue, 0.0f)) = false (negative end, endOffsetValid=false)
 *           Branch: if (!... || ... || !endOffsetValid) = true
 *           Branch: if (scrollEffectType == ScrollEffectType::COMMON_BLUR) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ParseScrollOffsetValue006, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(-5.0, DimensionUnit::PX), CalcDimension(-3.0, DimensionUnit::PX));

    context.pattern->ParseScrollOffsetValue(context.titleBarNode);

    float expectedEnd = static_cast<float>(Dimension(8.0, DimensionUnit::VP).ConvertToPx());
    ASSERT_TRUE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseStartOffset().value().ConvertToPx(), 0.0, FLOAT_EPSILON);
    ASSERT_TRUE(context.titleBarPattern->GetParseEndOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseEndOffset().value().ConvertToPx(), expectedEnd, FLOAT_EPSILON);
}

/**
 * @tc.name: ParseScrollOffsetValue007
 * @tc.desc: Branch: if (blurEffectiveEndOffset.has_value()) = false (nullopt end)
 *           Branch: if (!blurEffectiveEndOffset.has_value() || ...) = true (first condition true)
 *           Branch: if (scrollEffectType == ScrollEffectType::COMMON_BLUR) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ParseScrollOffsetValue007, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(50.0, DimensionUnit::PX), std::nullopt);

    context.pattern->ParseScrollOffsetValue(context.titleBarNode);

    float expectedEnd = 50.0 + static_cast<float>(Dimension(8.0, DimensionUnit::VP).ConvertToPx());
    ASSERT_TRUE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseStartOffset().value().ConvertToPx(), 50.0, FLOAT_EPSILON);
    ASSERT_TRUE(context.titleBarPattern->GetParseEndOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseEndOffset().value().ConvertToPx(), expectedEnd, FLOAT_EPSILON);
}

/**
 * @tc.name: ParseScrollOffsetValue008
 * @tc.desc: Branch: if (LessNotEqual(endOffset, startOffset)) = true (end < start, both valid)
 *           Branch: if (scrollEffectType == ScrollEffectType::COMMON_BLUR) = false (GRADUAL_BLUR)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ParseScrollOffsetValue008, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::GRADUAL_BLUR,
        CalcDimension(100.0, DimensionUnit::PX), CalcDimension(50.0, DimensionUnit::PX));

    context.pattern->ParseScrollOffsetValue(context.titleBarNode);

    float expectedEnd = 100.0 + static_cast<float>(Dimension(56.0, DimensionUnit::VP).ConvertToPx());
    ASSERT_TRUE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseStartOffset().value().ConvertToPx(), 100.0, FLOAT_EPSILON);
    ASSERT_TRUE(context.titleBarPattern->GetParseEndOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseEndOffset().value().ConvertToPx(), expectedEnd, FLOAT_EPSILON);
}

/**
 * @tc.name: ParseScrollOffsetValue009
 * @tc.desc: Branch: if (blurEffectiveStartOffset.has_value()) = false (nullopt start, offset 0)
 *           Branch: if (!blurEffectiveEndOffset.has_value() || ...) = false (valid end > start)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ParseScrollOffsetValue009, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        std::nullopt, CalcDimension(100.0, DimensionUnit::PX));

    context.pattern->ParseScrollOffsetValue(context.titleBarNode);

    ASSERT_TRUE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseStartOffset().value().ConvertToPx(), 0.0, FLOAT_EPSILON);
    ASSERT_TRUE(context.titleBarPattern->GetParseEndOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseEndOffset().value().ConvertToPx(), 100.0, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarOptions001
 * @tc.desc: Branch: CHECK_NULL_VOID(hostNode) = true
 *           Condition: pattern has no host node
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetHost(), nullptr);

    pattern->UpdateTitleBarOptions(10.0f);

    SUCCEED();
}

/**
 * @tc.name: UpdateTitleBarOptions002
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarNode) = true
 *           Condition: host node has no titleBar node
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(node->GetTitleBarNode(), nullptr);

    pattern->UpdateTitleBarOptions(10.0f);

    SUCCEED();
}

/**
 * @tc.name: UpdateTitleBarOptions003
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarPattern) = true
 *           Condition: titleBar node pattern is not TitleBarPattern
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    EXPECT_EQ(titleBarNode->GetPattern<TitleBarPattern>(), nullptr);

    pattern->UpdateTitleBarOptions(10.0f);

    SUCCEED();
}

/**
 * @tc.name: UpdateTitleBarOptions004
 * @tc.desc: Branch: if (!titlebarOptions.bgOptions.scrollEffectOptions.has_value()) = true
 *           Condition: scrollEffectOptions is nullopt
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions004, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.titleBarPattern->SetScrollScale(0.5);

    context.pattern->UpdateTitleBarOptions(50.0f);

    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 0.5, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarOptions005
 * @tc.desc: Branch: if (GreatNotEqual(currentOffset, startOffset) && LessNotEqual(currentOffset, endOffset))
 *                     = true
 *           Branch: NearZero(endOffset - startOffset) = false
 *           Condition: currentOffset inside (startOffset, endOffset)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions005, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));
    SetupParseOffsets(context.titleBarPattern, 10.0f, 100.0f);
    SetupDistinctTitleBarBgStyles(context.titleBarPattern, 0.3, 0.7, 0.9);

    context.pattern->UpdateTitleBarOptions(50.0f);

    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), (50.0 - 10.0) / (100.0 - 10.0), FLOAT_EPSILON);
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    // middle branch applies the current style, original/scrollEffect styles are not applied
    EXPECT_NEAR(context.titleBarPattern->GetCurrentTitleBarBgStyle().backgroundStyle.opacity, 0.9, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarOptions006
 * @tc.desc: Branch: if (LessOrEqual(currentOffset, startOffset) && !IsTitleBarStyleStartUpdate()) = true
 *           Condition: currentOffset below startOffset, start style not yet updated
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions006, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));
    SetupParseOffsets(context.titleBarPattern, 10.0f, 100.0f);
    SetupDistinctTitleBarBgStyles(context.titleBarPattern, 0.3, 0.7, 0.9);

    context.pattern->UpdateTitleBarOptions(5.0f);

    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 0.0, FLOAT_EPSILON);
    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    // start branch applies the original bg style
    EXPECT_NEAR(context.titleBarPattern->GetCurrentTitleBarBgStyle().backgroundStyle.opacity, 0.3, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarOptions007
 * @tc.desc: Branch: if (GreatOrEqual(currentOffset, endOffset) && !IsTitleBarStyleEndUpdate()) = true
 *           Condition: currentOffset above endOffset, end style not yet updated
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions007, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));
    SetupParseOffsets(context.titleBarPattern, 10.0f, 100.0f);
    SetupDistinctTitleBarBgStyles(context.titleBarPattern, 0.3, 0.7, 0.9);

    context.pattern->UpdateTitleBarOptions(150.0f);

    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 1.0, FLOAT_EPSILON);
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    // end branch applies the scrollEffect bg style
    EXPECT_NEAR(context.titleBarPattern->GetCurrentTitleBarBgStyle().backgroundStyle.opacity, 0.7, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarOptions008
 * @tc.desc: Branch: if (LessOrEqual(currentOffset, startOffset) && !IsTitleBarStyleStartUpdate()) = false
 *           Branch: if (GreatOrEqual(currentOffset, endOffset) && !IsTitleBarStyleEndUpdate()) = false
 *           Condition: start style already updated, current below start and below end
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions008, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));
    SetupParseOffsets(context.titleBarPattern, 10.0f, 100.0f);
    SetupDistinctTitleBarBgStyles(context.titleBarPattern, 0.3, 0.7, 0.9);
    context.titleBarPattern->SetIsTitleBarStyleStartUpdate(true);
    context.titleBarPattern->SetScrollScale(0.5);

    context.pattern->UpdateTitleBarOptions(5.0f);

    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 0.5, FLOAT_EPSILON);
    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    EXPECT_NEAR(context.titleBarPattern->GetCurrentTitleBarBgStyle().backgroundStyle.opacity, 0.9, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarOptions009
 * @tc.desc: Branch: if (GreatOrEqual(currentOffset, endOffset) && !IsTitleBarStyleEndUpdate()) = false
 *           Condition: end style already updated, current above end
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions009, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));
    SetupParseOffsets(context.titleBarPattern, 10.0f, 100.0f);
    SetupDistinctTitleBarBgStyles(context.titleBarPattern, 0.3, 0.7, 0.9);
    context.titleBarPattern->SetIsTitleBarStyleEndUpdate(true);
    context.titleBarPattern->SetScrollScale(0.5);

    context.pattern->UpdateTitleBarOptions(150.0f);

    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 0.5, FLOAT_EPSILON);
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    EXPECT_NEAR(context.titleBarPattern->GetCurrentTitleBarBgStyle().backgroundStyle.opacity, 0.9, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarOptions010
 * @tc.desc: Branch: GetParseStartOffset().has_value() = false / GetParseEndOffset().has_value() = false
 *           Branch: if (LessOrEqual(currentOffset, startOffset) && !IsTitleBarStyleStartUpdate()) = true
 *           Condition: parse offsets unset (both 0), currentOffset equals 0
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarOptions010, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        std::nullopt, std::nullopt);

    context.pattern->UpdateTitleBarOptions(0.0f);

    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 0.0, FLOAT_EPSILON);
    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarStartOptions001
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarPattern) = true
 *           Condition: titleBarPattern is nullptr, style update flags stay unchanged
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarStartOptions001, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarNodeWithTitleBarPattern();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);
    titleBarPattern->SetIsTitleBarStyleStartUpdate(true);
    titleBarPattern->SetIsTitleBarStyleEndUpdate(true);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateTitleBarStartOptions(nullptr);

    EXPECT_TRUE(titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_TRUE(titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarStartOptions002
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarNode) = true (titleBarPattern has no host)
 *           Condition: style update flags are set, then early return before style application
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarStartOptions002, TestSize.Level1)
{
    auto titleBarPattern = AceType::MakeRefPtr<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);
    titleBarPattern->SetIsTitleBarStyleStartUpdate(true);
    titleBarPattern->SetIsTitleBarStyleEndUpdate(true);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateTitleBarStartOptions(titleBarPattern);

    // flags are set before the host check, host missing returns before style application
    EXPECT_TRUE(titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarStartOptions003
 * @tc.desc: Branch: isCustomTitle = false (no NavBar parent)
 *           Branch: if (!isCustomTitle && bgStyle.titleShadow.has_value() && mainTitleNode) = true
 *           Branch: if (!isCustomTitle && bgStyle.subTitleShadow.has_value() && subtitleNode) = true
 *           Condition: non-custom title with shadows set and title/subtitle nodes present
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarStartOptions003, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    auto titleNode = CreatePlainTextNode("TestMainTitle");
    ASSERT_NE(titleNode, nullptr);
    auto subtitleNode = CreatePlainTextNode("TestSubTitle");
    ASSERT_NE(subtitleNode, nullptr);
    context.titleBarNode->SetTitle(titleNode);
    context.titleBarNode->SetSubtitle(subtitleNode);
    NavigationTitleBarStyle bgStyle;
    bgStyle.titleShadow = std::vector<Shadow> { Shadow() };
    bgStyle.subTitleShadow = std::vector<Shadow> { Shadow() };
    context.titleBarPattern->SetOriginalTitleBarBgStyle(bgStyle);

    context.pattern->UpdateTitleBarStartOptions(context.titleBarPattern);

    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarStartOptions004
 * @tc.desc: Branch: if (!isCustomTitle && bgStyle.titleShadow.has_value() && mainTitleNode) = false
 *           Branch: if (!isCustomTitle && bgStyle.subTitleShadow.has_value() && subtitleNode) = false
 *           Condition: shadows set but title/subtitle nodes are null
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarStartOptions004, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    NavigationTitleBarStyle bgStyle;
    bgStyle.titleShadow = std::vector<Shadow> { Shadow() };
    bgStyle.subTitleShadow = std::vector<Shadow> { Shadow() };
    context.titleBarPattern->SetOriginalTitleBarBgStyle(bgStyle);

    context.pattern->UpdateTitleBarStartOptions(context.titleBarPattern);

    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarStartOptions005
 * @tc.desc: Branch: isCustomTitle = true (parent NavDestinationNodeBase with PrevTitleIsCustom)
 *           Branch: if (!isCustomTitle && ...) = false on both shadow branches
 *           Condition: custom title skips text shadow update
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarStartOptions005, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    context.node->UpdatePrevTitleIsCustom(true);
    auto titleNode = CreatePlainTextNode("TestMainTitle");
    ASSERT_NE(titleNode, nullptr);
    context.titleBarNode->SetTitle(titleNode);
    NavigationTitleBarStyle bgStyle;
    bgStyle.titleShadow = std::vector<Shadow> { Shadow() };
    context.titleBarPattern->SetOriginalTitleBarBgStyle(bgStyle);

    context.pattern->UpdateTitleBarStartOptions(context.titleBarPattern);

    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarStartOptions006
 * @tc.desc: Branch: if (!isCustomTitle && bgStyle.titleShadow.has_value() && mainTitleNode) = false
 *           Condition: no shadows configured on original bg style
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarStartOptions006, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    auto titleNode = CreatePlainTextNode("TestMainTitle");
    ASSERT_NE(titleNode, nullptr);
    context.titleBarNode->SetTitle(titleNode);

    context.pattern->UpdateTitleBarStartOptions(context.titleBarPattern);

    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarEndOptions001
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarPattern) = true
 *           Condition: titleBarPattern is nullptr, style update flags stay unchanged
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarEndOptions001, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarNodeWithTitleBarPattern();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);
    titleBarPattern->SetIsTitleBarStyleStartUpdate(true);
    titleBarPattern->SetIsTitleBarStyleEndUpdate(true);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateTitleBarEndOptions(nullptr);

    EXPECT_TRUE(titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_TRUE(titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarEndOptions002
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarNode) = true (titleBarPattern has no host)
 *           Condition: style update flags are set, then early return before style application
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarEndOptions002, TestSize.Level1)
{
    auto titleBarPattern = AceType::MakeRefPtr<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);
    titleBarPattern->SetIsTitleBarStyleStartUpdate(true);
    titleBarPattern->SetIsTitleBarStyleEndUpdate(true);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateTitleBarEndOptions(titleBarPattern);

    // flags are set before the host check, host missing returns before style application
    EXPECT_TRUE(titleBarPattern->IsTitleBarStyleEndUpdate());
    EXPECT_FALSE(titleBarPattern->IsTitleBarStyleStartUpdate());
}

/**
 * @tc.name: UpdateTitleBarEndOptions003
 * @tc.desc: Branch: isCustomTitle = false (no NavBar parent)
 *           Branch: if (!isCustomTitle && bgStyle.titleShadow.has_value() && mainTitleNode) = true
 *           Branch: if (!isCustomTitle && bgStyle.subTitleShadow.has_value() && subtitleNode) = true
 *           Condition: non-custom title with scrollEffect style shadows and title/subtitle nodes
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarEndOptions003, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    auto titleNode = CreatePlainTextNode("TestMainTitle");
    ASSERT_NE(titleNode, nullptr);
    auto subtitleNode = CreatePlainTextNode("TestSubTitle");
    ASSERT_NE(subtitleNode, nullptr);
    context.titleBarNode->SetTitle(titleNode);
    context.titleBarNode->SetSubtitle(subtitleNode);
    NavigationTitleBarStyle bgStyle;
    bgStyle.titleShadow = std::vector<Shadow> { Shadow() };
    bgStyle.subTitleShadow = std::vector<Shadow> { Shadow() };
    context.titleBarPattern->SetScrollEffectTitleBarBgStyle(bgStyle);

    context.pattern->UpdateTitleBarEndOptions(context.titleBarPattern);

    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
}

/**
 * @tc.name: UpdateTitleBarEndOptions004
 * @tc.desc: Branch: if (!isCustomTitle && bgStyle.titleShadow.has_value() && mainTitleNode) = false
 *           Branch: if (!isCustomTitle && bgStyle.subTitleShadow.has_value() && subtitleNode) = false
 *           Condition: shadows set but title/subtitle nodes are null
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarEndOptions004, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    NavigationTitleBarStyle bgStyle;
    bgStyle.titleShadow = std::vector<Shadow> { Shadow() };
    bgStyle.subTitleShadow = std::vector<Shadow> { Shadow() };
    context.titleBarPattern->SetScrollEffectTitleBarBgStyle(bgStyle);

    context.pattern->UpdateTitleBarEndOptions(context.titleBarPattern);

    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
}

/**
 * @tc.name: UpdateTitleBarEndOptions005
 * @tc.desc: Branch: isCustomTitle = true (parent NavDestinationNodeBase with PrevTitleIsCustom)
 *           Branch: if (!isCustomTitle && ...) = false on both shadow branches
 *           Condition: custom title skips text shadow update
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarEndOptions005, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    context.node->UpdatePrevTitleIsCustom(true);
    auto titleNode = CreatePlainTextNode("TestMainTitle");
    ASSERT_NE(titleNode, nullptr);
    context.titleBarNode->SetTitle(titleNode);
    NavigationTitleBarStyle bgStyle;
    bgStyle.titleShadow = std::vector<Shadow> { Shadow() };
    context.titleBarPattern->SetScrollEffectTitleBarBgStyle(bgStyle);

    context.pattern->UpdateTitleBarEndOptions(context.titleBarPattern);

    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
}

/**
 * @tc.name: UpdateTitleBarEndOptions006
 * @tc.desc: Branch: if (!isCustomTitle && bgStyle.titleShadow.has_value() && mainTitleNode) = false
 *           Condition: no shadows configured on scrollEffect bg style
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarEndOptions006, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    auto titleNode = CreatePlainTextNode("TestMainTitle");
    ASSERT_NE(titleNode, nullptr);
    context.titleBarNode->SetTitle(titleNode);

    context.pattern->UpdateTitleBarEndOptions(context.titleBarPattern);

    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
}

/**
 * @tc.name: SetTitleBarOptions001
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarPattern) = true
 *           Condition: titleBarPattern is nullptr, current bg style stays unchanged
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitleBarOptions001, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarNodeWithTitleBarPattern();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);
    SetupDistinctTitleBarBgStyles(titleBarPattern, 0.3, 0.7, 0.9);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    NavigationTitleBarStyle newStyle;
    newStyle.backgroundStyle.opacity = 0.5;

    pattern->SetTitleBarOptions(nullptr, newStyle);

    EXPECT_NEAR(titleBarPattern->GetCurrentTitleBarBgStyle().backgroundStyle.opacity, 0.9, FLOAT_EPSILON);
}

/**
 * @tc.name: SetTitleBarOptions002
 * @tc.desc: Branch: if (titleBarPattern->IsHidden()) = true
 *           Condition: titleBar hidden under NavBar with hideTitleBar=true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitleBarOptions002, TestSize.Level1)
{
    auto context = CreateTitleBarUnderNavBar(true);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupDistinctTitleBarBgStyles(context.titleBarPattern, 0.3, 0.7, 0.9);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    NavigationTitleBarStyle newStyle;
    newStyle.backgroundStyle.opacity = 0.5;

    pattern->SetTitleBarOptions(context.titleBarPattern, newStyle);

    EXPECT_NEAR(context.titleBarPattern->GetCurrentTitleBarBgStyle().backgroundStyle.opacity, 0.9, FLOAT_EPSILON);
}

/**
 * @tc.name: SetTitleBarOptions003
 * @tc.desc: Branch: if (titleBarPattern->IsHidden()) = false
 *           Condition: titleBar not hidden, bg style is applied
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitleBarOptions003, TestSize.Level1)
{
    auto context = CreateTitleBarUnderNavBar(false);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupDistinctTitleBarBgStyles(context.titleBarPattern, 0.3, 0.7, 0.9);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    NavigationTitleBarStyle newStyle;
    newStyle.backgroundStyle.opacity = 0.5;

    pattern->SetTitleBarOptions(context.titleBarPattern, newStyle);

    EXPECT_NEAR(context.titleBarPattern->GetCurrentTitleBarBgStyle().backgroundStyle.opacity, 0.5, FLOAT_EPSILON);
}

/**
 * @tc.name: UpdateTitleBarGradientOptions001
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarPattern) = true
 *           Condition: titleBarPattern is nullptr, style update flags stay unchanged
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarGradientOptions001, TestSize.Level1)
{
    auto titleBarNode = CreateTitleBarNodeWithTitleBarPattern();
    ASSERT_NE(titleBarNode, nullptr);
    auto titleBarPattern = titleBarNode->GetPattern<TitleBarPattern>();
    ASSERT_NE(titleBarPattern, nullptr);
    titleBarPattern->SetIsTitleBarStyleStartUpdate(true);
    titleBarPattern->SetIsTitleBarStyleEndUpdate(true);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateTitleBarGradientOptions(nullptr, 50.0f, 10.0f, 100.0f);

    EXPECT_TRUE(titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_TRUE(titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarGradientOptions002
 * @tc.desc: Branch: if (titleBarPattern->IsHidden()) = false
 *           Condition: titleBar not hidden, style update flags reset
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarGradientOptions002, TestSize.Level1)
{
    auto context = CreateTitleBarUnderNavBar(false);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.titleBarPattern->SetIsTitleBarStyleStartUpdate(true);
    context.titleBarPattern->SetIsTitleBarStyleEndUpdate(true);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateTitleBarGradientOptions(context.titleBarPattern, 50.0f, 10.0f, 100.0f);

    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: UpdateTitleBarGradientOptions003
 * @tc.desc: Branch: if (titleBarPattern->IsHidden()) = true
 *           Condition: titleBar hidden under NavBar, early return after flags reset
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarGradientOptions003, TestSize.Level1)
{
    auto context = CreateTitleBarUnderNavBar(true);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.titleBarPattern->SetIsTitleBarStyleStartUpdate(true);
    context.titleBarPattern->SetIsTitleBarStyleEndUpdate(true);
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    pattern->UpdateTitleBarGradientOptions(context.titleBarPattern, 50.0f, 10.0f, 100.0f);

    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: OnContentScrollUpdate001
 * @tc.desc: Branch: CHECK_NULL_VOID(hostNode) = true
 *           Condition: pattern has no host, currentScrollOffset_ still recorded
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnContentScrollUpdate001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetHost(), nullptr);

    pattern->OnContentScrollUpdate(20.0, 50.0, true);

    EXPECT_NEAR(pattern->currentScrollOffset_, 50.0, FLOAT_EPSILON);
}

/**
 * @tc.name: OnContentScrollUpdate002
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarPattern) = true
 *           Condition: titleBar node pattern is not TitleBarPattern
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnContentScrollUpdate002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    EXPECT_EQ(titleBarNode->GetPattern<TitleBarPattern>(), nullptr);

    pattern->OnContentScrollUpdate(20.0, 50.0, true);

    EXPECT_NEAR(pattern->currentScrollOffset_, 50.0, FLOAT_EPSILON);
}

/**
 * @tc.name: OnContentScrollUpdate003
 * @tc.desc: Branch: if (isFling && GreatNotEqual(absOffset, 10.0)) = true
 *           Condition: fling with offset larger than disable threshold, then titleBar
 *           options updated with current scroll offset
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnContentScrollUpdate003, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));
    SetupParseOffsets(context.titleBarPattern, 10.0f, 100.0f);

    context.pattern->OnContentScrollUpdate(20.0, 50.0, true);

    EXPECT_TRUE(context.titleBarPattern->IsFlinging());
    EXPECT_NEAR(context.pattern->currentScrollOffset_, 50.0, FLOAT_EPSILON);
    // currentOffset 50 is inside (10, 100): middle branch applies scroll scale
    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), (50.0 - 10.0) / (100.0 - 10.0), FLOAT_EPSILON);
}

/**
 * @tc.name: OnContentScrollUpdate004
 * @tc.desc: Branch: if (isFling && GreatNotEqual(absOffset, 10.0)) = false
 *           Branch: if (!isFling || LessNotEqual(absOffset, 9.0)) = true / false
 *           Condition: non fling, small fling and in-between fling offsets
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnContentScrollUpdate004, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);

    // !isFling -> SetIsFlinging(false)
    context.pattern->OnContentScrollUpdate(20.0, 50.0, false);
    EXPECT_FALSE(context.titleBarPattern->IsFlinging());

    // isFling && absOffset > 10 -> SetIsFlinging(true)
    context.pattern->OnContentScrollUpdate(20.0, 50.0, true);
    EXPECT_TRUE(context.titleBarPattern->IsFlinging());

    // isFling && absOffset <= 9 -> SetIsFlinging(false)
    context.pattern->OnContentScrollUpdate(5.0, 50.0, true);
    EXPECT_FALSE(context.titleBarPattern->IsFlinging());

    // flinging restored, then offset between 9 and 10 keeps the state unchanged
    context.pattern->OnContentScrollUpdate(20.0, 50.0, true);
    EXPECT_TRUE(context.titleBarPattern->IsFlinging());
    context.pattern->OnContentScrollUpdate(9.5, 50.0, true);
    EXPECT_TRUE(context.titleBarPattern->IsFlinging());
}

/**
 * @tc.name: IsScrollEffectEnabled001
 * @tc.desc: Branch: CHECK_NULL_RETURN(hostNode, false) = true
 *           Condition: pattern has no host node
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, IsScrollEffectEnabled001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetHost(), nullptr);

    EXPECT_FALSE(pattern->IsScrollEffectEnabled());
}

/**
 * @tc.name: IsScrollEffectEnabled002
 * @tc.desc: Branch: CHECK_NULL_RETURN(titleBarNode, false) = true
 *           Branch: CHECK_NULL_RETURN(titleBarPattern, false) = true
 *           Condition: host without titleBar, then titleBar without TitleBarPattern
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, IsScrollEffectEnabled002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(node->GetTitleBarNode(), nullptr);
    EXPECT_FALSE(pattern->IsScrollEffectEnabled());

    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    EXPECT_EQ(titleBarNode->GetPattern<TitleBarPattern>(), nullptr);
    EXPECT_FALSE(pattern->IsScrollEffectEnabled());
}

/**
 * @tc.name: IsScrollEffectEnabled003
 * @tc.desc: Branch: return titleBarPattern->IsScrollEffectEnabled()
 *           Condition: delegates to the TitleBarPattern flag (false and true)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, IsScrollEffectEnabled003, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);

    context.titleBarPattern->isScrollEffectEnabled_ = false;
    EXPECT_FALSE(context.pattern->IsScrollEffectEnabled());

    context.titleBarPattern->isScrollEffectEnabled_ = true;
    EXPECT_TRUE(context.pattern->IsScrollEffectEnabled());
}

/**
 * @tc.name: InitScrollEffectOptions001
 * @tc.desc: Branch: CHECK_NULL_VOID(hostNode) = true
 *           Condition: pattern has no host node
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitScrollEffectOptions001, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetHost(), nullptr);

    pattern->InitScrollEffectOptions();

    SUCCEED();
}

/**
 * @tc.name: InitScrollEffectOptions002
 * @tc.desc: Branch: CHECK_NULL_VOID(titleBarPattern) = true
 *           Condition: titleBar node pattern is not TitleBarPattern
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitScrollEffectOptions002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    EXPECT_EQ(titleBarNode->GetPattern<TitleBarPattern>(), nullptr);

    pattern->InitScrollEffectOptions();

    SUCCEED();
}

/**
 * @tc.name: InitScrollEffectOptions003
 * @tc.desc: Branch: all null checks passed, scrollEffectOptions nullopt
 *           Condition: titleBar pattern flag is disabled by TitleBarPattern::InitScrollEffectOptions
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, InitScrollEffectOptions003, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    context.titleBarPattern->isScrollEffectEnabled_ = true;
    EXPECT_TRUE(context.titleBarPattern->IsScrollEffectEnabled());

    context.pattern->InitScrollEffectOptions();

    EXPECT_FALSE(context.titleBarPattern->IsScrollEffectEnabled());
}

/**
 * @tc.name: StartAnimation001
 * @tc.desc: Branch: if (needRunTitleBarAnimation) = true
 *           Branch: if (needRunToolBarAnimation) = false
 *           Condition: only titleBar animation started, entry added to barAnimations_
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, StartAnimation001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    ASSERT_EQ(pattern->GetToolBarAnimationCount(), 0);
    ASSERT_TRUE(pattern->barAnimations_.empty());

    MockAnimationManager::Enable(true);
    pattern->StartAnimation(true, false, false, false);
    MockAnimationManager::Enable(false);
    MockAnimationManager::GetInstance().Reset();

    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 1);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0);
    EXPECT_EQ(pattern->barAnimations_.size(), 1u);
}

/**
 * @tc.name: StartAnimation002
 * @tc.desc: Branch: if (needRunTitleBarAnimation) = false
 *           Branch: if (needRunToolBarAnimation) = true
 *           Condition: only toolBar animation started
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, StartAnimation002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    ASSERT_EQ(pattern->GetToolBarAnimationCount(), 0);
    ASSERT_TRUE(pattern->barAnimations_.empty());

    MockAnimationManager::Enable(true);
    pattern->StartAnimation(false, false, true, false);
    MockAnimationManager::Enable(false);
    MockAnimationManager::GetInstance().Reset();

    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 1);
    EXPECT_EQ(pattern->barAnimations_.size(), 1u);
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation008
 * @tc.desc: Branch: after layout task executed: if (pattern->IsNeedHideToolBarForNavWidth()) = false
 *           Branch: if (needRunTitleBarAnimation && !hideTitleBar && titleBarNode
 *                     && pattern->GetTitleBarAnimationCount() == 0) = true
 *           Branch: if (needRunToolBarAnimation && !hideToolBar && toolBarNode
 *                     && pattern->GetToolBarAnimationCount() == 0) = true
 *           Condition: flush after layout task, bars translated and StartAnimation executed
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HandleTitleBarAndToolBarAnimation008, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    auto toolBarNode = CreateToolBarNode();
    ASSERT_NE(toolBarNode, nullptr);
    auto toolBarDividerNode = CreateToolBarDividerNode();
    ASSERT_NE(toolBarDividerNode, nullptr);
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);
    pattern->SetTitleBarHeight(DEFAULT_TITLE_BAR_HEIGHT);
    pattern->SetToolBarHeight(DEFAULT_TOOL_BAR_HEIGHT);
    pattern->SetToolBarDividerHeight(OPACITY_FULL);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateHideTitleBar(false);
    layoutProperty->UpdateHideToolBar(false);

    pattern->HandleTitleBarAndToolBarAnimation(node, true, true);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->taskScheduler_->FlushAfterLayoutTask();

    // StartAnimation executed inside the after layout task; the mock animation runs and finishes
    // synchronously, so the counts return to zero and the bars settle in the shown state.
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0);
    EXPECT_EQ(pattern->barAnimations_.size(), 1u);

    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_NEAR(renderContext->GetTranslateXYProperty().GetY(), 0.0f, FLOAT_EPSILON);
    EXPECT_NEAR(renderContext->GetOpacityValue(OPACITY_FULL), OPACITY_FULL, FLOAT_EPSILON);

    auto toolBarRenderContext = toolBarNode->GetRenderContext();
    ASSERT_NE(toolBarRenderContext, nullptr);
    EXPECT_NEAR(toolBarRenderContext->GetTranslateXYProperty().GetY(), 0.0f, FLOAT_EPSILON);
    EXPECT_NEAR(toolBarRenderContext->GetOpacityValue(OPACITY_FULL), OPACITY_FULL, FLOAT_EPSILON);
}

/**
 * @tc.name: HandleTitleBarAndToolBarAnimation009
 * @tc.desc: Branch: after layout task: if (pattern->IsNeedHideToolBarForNavWidth()) = true
 *           Branch: if (!(needRunToolBarAnimation || needRunTitleBarAnimation)) = true
 *           Condition: hide toolBar for nav width resets toolBar animation in the task
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, HandleTitleBarAndToolBarAnimation009, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto toolBarNode = CreateToolBarNode();
    ASSERT_NE(toolBarNode, nullptr);
    node->SetToolBarNode(toolBarNode);
    pattern->SetIsNeedHideToolBarForNavWidth(true);
    EXPECT_TRUE(pattern->IsNeedHideToolBarForNavWidth());
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateHideToolBar(false);

    pattern->HandleTitleBarAndToolBarAnimation(node, false, true);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->taskScheduler_->FlushAfterLayoutTask();

    // task resets needRunToolBarAnimation and returns before StartAnimation
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0);
    EXPECT_TRUE(pattern->barAnimations_.empty());
    EXPECT_EQ(layoutProperty->GetToolBarTranslateStateValue(BarTranslateState::NONE), BarTranslateState::NONE);
}

/**
 * @tc.name: AbortBarAnimation001
 * @tc.desc: Branch: for loop over barAnimations_ with entry = true
 *           Branch: if (pair.second) = false (animation is null in host test env)
 *           Condition: abort clears recorded animations
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, AbortBarAnimation001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);

    pattern->StartAnimation(true, false, false, false);
    ASSERT_EQ(pattern->barAnimations_.size(), 1u);

    pattern->AbortBarAnimation();

    EXPECT_TRUE(pattern->barAnimations_.empty());
}

/**
 * @tc.name: AbortBarAnimation002
 * @tc.desc: Branch: for loop over barAnimations_ = false (empty map)
 *           Condition: abort with no recorded animations
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, AbortBarAnimation002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_TRUE(pattern->barAnimations_.empty());

    pattern->AbortBarAnimation();

    EXPECT_TRUE(pattern->barAnimations_.empty());
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0);
}

/**
 * @tc.name: NavBarPatternOnWindowSizeChanged001
 * @tc.desc: Branch: if (preWidth_.has_value() && preWidth_.value() != width) = false (no pre width)
 *           Branch: if (preWidth_.has_value() && preWidth_.value() != width) = true
 *           Branch: AbortBarAnimation loop with empty map and with null entry
 *           Branch: same width -> no abort
 *           Condition: width change triggers abort of recorded bar animations
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, NavBarPatternOnWindowSizeChanged001, TestSize.Level1)
{
    auto navBarNode = CreateNavBarNode();
    ASSERT_NE(navBarNode, nullptr);
    auto navBarPattern = navBarNode->GetPattern<NavBarPattern>();
    ASSERT_NE(navBarPattern, nullptr);

    // first change: no preWidth recorded, no abort
    navBarPattern->OnWindowSizeChanged(100, 100, WindowSizeChangeReason::RESIZE);
    EXPECT_EQ(navBarPattern->preWidth_.value_or(-1), 100);

    // width change with empty animation map: abort loop not taken
    navBarPattern->OnWindowSizeChanged(200, 200, WindowSizeChangeReason::RESIZE);
    EXPECT_EQ(navBarPattern->preWidth_.value_or(-1), 200);
    EXPECT_TRUE(navBarPattern->barAnimations_.empty());

    // record an animation, then change width: abort clears the map
    navBarPattern->StartAnimation(true, false, true, false);
    ASSERT_EQ(navBarPattern->barAnimations_.size(), 1u);
    navBarPattern->OnWindowSizeChanged(100, 100, WindowSizeChangeReason::RESIZE);
    EXPECT_TRUE(navBarPattern->barAnimations_.empty());

    // same width: no abort, recorded animation is kept
    navBarPattern->StartAnimation(true, false, false, false);
    ASSERT_EQ(navBarPattern->barAnimations_.size(), 1u);
    navBarPattern->OnWindowSizeChanged(100, 100, WindowSizeChangeReason::RESIZE);
    EXPECT_EQ(navBarPattern->barAnimations_.size(), 1u);
}

/**
 * @tc.name: BarAnimationPropertyCallback002
 * @tc.desc: Branch: if (needRunTitleBarAnimation && titleBarNode) = true with hideTitle = true
 *           Condition: titleBar hiding -> translate state TRANSLATE_HEIGHT, offset -height, opacity 0
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, BarAnimationPropertyCallback002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    pattern->SetTitleBarHeight(DEFAULT_TITLE_BAR_HEIGHT);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    pattern->BarAnimationPropertyCallback(true, true, false, false);

    EXPECT_EQ(layoutProperty->GetTitleBarTranslateStateValue(BarTranslateState::TRANSLATE_ZERO),
        BarTranslateState::TRANSLATE_HEIGHT);
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_NEAR(renderContext->GetTranslateXYProperty().GetY(), -DEFAULT_TITLE_BAR_HEIGHT, FLOAT_EPSILON);
    EXPECT_NEAR(renderContext->GetOpacityValue(OPACITY_FULL), OPACITY_TRANSPARENT, FLOAT_EPSILON);
}

/**
 * @tc.name: BarAnimationPropertyCallback003
 * @tc.desc: Branch: if (needRunTitleBarAnimation && titleBarNode) = true with hideTitle = false
 *           Branch: if (needRunToolBarAnimation && toolBarNode) = true with hideTool = false
 *           Branch: transition property callback truth change (hideTitle/hideTool false -> true)
 *           Condition: both bars showing, then both hiding
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, BarAnimationPropertyCallback003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    auto toolBarNode = CreateToolBarNode();
    ASSERT_NE(toolBarNode, nullptr);
    auto toolBarDividerNode = CreateToolBarDividerNode();
    ASSERT_NE(toolBarDividerNode, nullptr);
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);
    pattern->SetTitleBarHeight(DEFAULT_TITLE_BAR_HEIGHT);
    pattern->SetToolBarHeight(DEFAULT_TOOL_BAR_HEIGHT);
    pattern->SetToolBarDividerHeight(OPACITY_FULL);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    // both bars showing
    pattern->BarAnimationPropertyCallback(true, false, true, false);
    EXPECT_EQ(layoutProperty->GetTitleBarTranslateStateValue(BarTranslateState::TRANSLATE_HEIGHT),
        BarTranslateState::TRANSLATE_ZERO);
    EXPECT_EQ(layoutProperty->GetToolBarTranslateStateValue(BarTranslateState::TRANSLATE_HEIGHT),
        BarTranslateState::TRANSLATE_ZERO);
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_NEAR(renderContext->GetTranslateXYProperty().GetY(), 0.0f, FLOAT_EPSILON);
    EXPECT_NEAR(renderContext->GetOpacityValue(OPACITY_TRANSPARENT), OPACITY_FULL, FLOAT_EPSILON);
    auto toolBarRenderContext = toolBarNode->GetRenderContext();
    ASSERT_NE(toolBarRenderContext, nullptr);
    EXPECT_NEAR(toolBarRenderContext->GetTranslateXYProperty().GetY(), 0.0f, FLOAT_EPSILON);
    EXPECT_NEAR(toolBarRenderContext->GetOpacityValue(OPACITY_TRANSPARENT), OPACITY_FULL, FLOAT_EPSILON);

    // truth change: both bars hiding
    pattern->BarAnimationPropertyCallback(true, true, true, true);
    EXPECT_EQ(layoutProperty->GetTitleBarTranslateStateValue(BarTranslateState::TRANSLATE_ZERO),
        BarTranslateState::TRANSLATE_HEIGHT);
    EXPECT_EQ(layoutProperty->GetToolBarTranslateStateValue(BarTranslateState::TRANSLATE_ZERO),
        BarTranslateState::TRANSLATE_HEIGHT);
    EXPECT_NEAR(renderContext->GetTranslateXYProperty().GetY(), -DEFAULT_TITLE_BAR_HEIGHT, FLOAT_EPSILON);
    EXPECT_NEAR(renderContext->GetOpacityValue(OPACITY_FULL), OPACITY_TRANSPARENT, FLOAT_EPSILON);
    EXPECT_NEAR(toolBarRenderContext->GetTranslateXYProperty().GetY(),
        DEFAULT_TOOL_BAR_HEIGHT + OPACITY_FULL, FLOAT_EPSILON);
    EXPECT_NEAR(toolBarRenderContext->GetOpacityValue(OPACITY_FULL), OPACITY_TRANSPARENT, FLOAT_EPSILON);
}

/**
 * @tc.name: BarAnimationPropertyCallback004
 * @tc.desc: Branch: if (needRunTitleBarAnimation && titleBarNode) = false (not requested)
 *           Branch: if (needRunToolBarAnimation && toolBarNode) = true with hideTool = true
 *           Condition: only toolBar hiding, titleBar translate state untouched
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, BarAnimationPropertyCallback004, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto toolBarNode = CreateToolBarNode();
    ASSERT_NE(toolBarNode, nullptr);
    auto toolBarDividerNode = CreateToolBarDividerNode();
    ASSERT_NE(toolBarDividerNode, nullptr);
    node->SetToolBarNode(toolBarNode);
    node->SetToolBarDividerNode(toolBarDividerNode);
    pattern->SetToolBarHeight(DEFAULT_TOOL_BAR_HEIGHT);
    pattern->SetToolBarDividerHeight(OPACITY_FULL);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    pattern->BarAnimationPropertyCallback(false, false, true, true);

    EXPECT_EQ(layoutProperty->GetTitleBarTranslateStateValue(BarTranslateState::NONE), BarTranslateState::NONE);
    EXPECT_EQ(layoutProperty->GetToolBarTranslateStateValue(BarTranslateState::TRANSLATE_ZERO),
        BarTranslateState::TRANSLATE_HEIGHT);
    auto toolBarRenderContext = toolBarNode->GetRenderContext();
    ASSERT_NE(toolBarRenderContext, nullptr);
    EXPECT_NEAR(toolBarRenderContext->GetTranslateXYProperty().GetY(),
        DEFAULT_TOOL_BAR_HEIGHT + OPACITY_FULL, FLOAT_EPSILON);
    EXPECT_NEAR(toolBarRenderContext->GetOpacityValue(OPACITY_FULL), OPACITY_TRANSPARENT, FLOAT_EPSILON);
    auto dividerRenderContext = toolBarDividerNode->GetRenderContext();
    ASSERT_NE(dividerRenderContext, nullptr);
    EXPECT_NEAR(dividerRenderContext->GetTranslateXYProperty().GetY(),
        DEFAULT_TOOL_BAR_HEIGHT + OPACITY_FULL, FLOAT_EPSILON);
    EXPECT_NEAR(dividerRenderContext->GetOpacityValue(OPACITY_FULL), OPACITY_TRANSPARENT, FLOAT_EPSILON);
}

/**
 * @tc.name: BarAnimationPropertyCallback005
 * @tc.desc: Branch: if (needRunTitleBarAnimation && titleBarNode) = true with hideTitle = true
 *           Branch: if (needRunToolBarAnimation && toolBarNode) = true with hideTool = false
 *           Condition: mixed combination, titleBar hiding while toolBar showing
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, BarAnimationPropertyCallback005, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    auto toolBarNode = CreateToolBarNode();
    ASSERT_NE(toolBarNode, nullptr);
    node->SetToolBarNode(toolBarNode);
    pattern->SetTitleBarHeight(DEFAULT_TITLE_BAR_HEIGHT);
    pattern->SetToolBarHeight(DEFAULT_TOOL_BAR_HEIGHT);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    pattern->BarAnimationPropertyCallback(true, true, true, false);

    EXPECT_EQ(layoutProperty->GetTitleBarTranslateStateValue(BarTranslateState::TRANSLATE_ZERO),
        BarTranslateState::TRANSLATE_HEIGHT);
    EXPECT_EQ(layoutProperty->GetToolBarTranslateStateValue(BarTranslateState::TRANSLATE_HEIGHT),
        BarTranslateState::TRANSLATE_ZERO);
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_NEAR(renderContext->GetTranslateXYProperty().GetY(), -DEFAULT_TITLE_BAR_HEIGHT, FLOAT_EPSILON);
    EXPECT_NEAR(renderContext->GetOpacityValue(OPACITY_FULL), OPACITY_TRANSPARENT, FLOAT_EPSILON);
    auto toolBarRenderContext = toolBarNode->GetRenderContext();
    ASSERT_NE(toolBarRenderContext, nullptr);
    EXPECT_NEAR(toolBarRenderContext->GetTranslateXYProperty().GetY(), 0.0f, FLOAT_EPSILON);
    EXPECT_NEAR(toolBarRenderContext->GetOpacityValue(OPACITY_TRANSPARENT), OPACITY_FULL, FLOAT_EPSILON);
}

/**
 * @tc.name: BarAnimationPropertyCallback006
 * @tc.desc: Branch: hideTitle = false / hideTool = true combination
 *           Condition: titleBar showing while toolBar hiding
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, BarAnimationPropertyCallback006, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    auto toolBarNode = CreateToolBarNode();
    ASSERT_NE(toolBarNode, nullptr);
    node->SetToolBarNode(toolBarNode);
    pattern->SetTitleBarHeight(DEFAULT_TITLE_BAR_HEIGHT);
    pattern->SetToolBarHeight(DEFAULT_TOOL_BAR_HEIGHT);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    pattern->BarAnimationPropertyCallback(true, false, true, true);

    EXPECT_EQ(layoutProperty->GetTitleBarTranslateStateValue(BarTranslateState::TRANSLATE_HEIGHT),
        BarTranslateState::TRANSLATE_ZERO);
    EXPECT_EQ(layoutProperty->GetToolBarTranslateStateValue(BarTranslateState::TRANSLATE_ZERO),
        BarTranslateState::TRANSLATE_HEIGHT);
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_NEAR(renderContext->GetTranslateXYProperty().GetY(), 0.0f, FLOAT_EPSILON);
    EXPECT_NEAR(renderContext->GetOpacityValue(OPACITY_TRANSPARENT), OPACITY_FULL, FLOAT_EPSILON);
    auto toolBarRenderContext = toolBarNode->GetRenderContext();
    ASSERT_NE(toolBarRenderContext, nullptr);
    EXPECT_NEAR(toolBarRenderContext->GetTranslateXYProperty().GetY(), DEFAULT_TOOL_BAR_HEIGHT, FLOAT_EPSILON);
    EXPECT_NEAR(toolBarRenderContext->GetOpacityValue(OPACITY_FULL), OPACITY_TRANSPARENT, FLOAT_EPSILON);
}

/**
 * @tc.name: BarAnimationPropertyCallback007
 * @tc.desc: Branch: if (needRunTitleBarAnimation && titleBarNode) = false (titleBarNode null)
 *           Branch: if (needRunToolBarAnimation && toolBarNode) = false (toolBarNode null)
 *           Condition: both animations requested but bar nodes are missing
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, BarAnimationPropertyCallback007, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(node->GetTitleBarNode(), nullptr);
    EXPECT_EQ(node->GetToolBarNode(), nullptr);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);

    pattern->BarAnimationPropertyCallback(true, true, true, true);

    EXPECT_EQ(layoutProperty->GetTitleBarTranslateStateValue(BarTranslateState::NONE), BarTranslateState::NONE);
    EXPECT_EQ(layoutProperty->GetToolBarTranslateStateValue(BarTranslateState::NONE), BarTranslateState::NONE);
    EXPECT_EQ(pattern->GetTitleBarAnimationCount(), 0);
    EXPECT_EQ(pattern->GetToolBarAnimationCount(), 0);
}

/**
 * @tc.name: UpdateHideBarProperty001
 * @tc.desc: Branch: if ((titleBarStyle_.value_or(...) == BarStyle::SAFE_AREA_PADDING &&
 *                     isHideTitlebar_ != layoutProperty->GetHideTitleBarValue(false)) || ...) = true
 *           Condition: SAFE_AREA_PADDING titleBar with changed hide value
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateHideBarProperty001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    pattern->SetTitleBarStyle(BarStyle::SAFE_AREA_PADDING);
    layoutProperty->UpdateHideTitleBar(true);
    layoutProperty->UpdateHideToolBar(false);
    pattern->UpdateSafeAreaPaddingChanged(false);

    pattern->UpdateHideBarProperty();

    EXPECT_TRUE(pattern->IsSafeAreaPaddingChanged());
    EXPECT_TRUE(pattern->isHideTitlebar_);
    EXPECT_FALSE(pattern->GetToolbarHideStatus());
}

/**
 * @tc.name: UpdateHideBarProperty002
 * @tc.desc: Branch: SAFE_AREA_PADDING condition = false on second call
 *           Condition: hide value already synced, no safe area padding change
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateHideBarProperty002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    pattern->SetTitleBarStyle(BarStyle::SAFE_AREA_PADDING);
    layoutProperty->UpdateHideTitleBar(true);
    layoutProperty->UpdateHideToolBar(false);

    // first call syncs the hide value and marks the padding change
    pattern->UpdateHideBarProperty();
    EXPECT_TRUE(pattern->IsSafeAreaPaddingChanged());

    // second call: hide value unchanged -> no padding change
    pattern->UpdateSafeAreaPaddingChanged(false);
    pattern->UpdateHideBarProperty();
    EXPECT_FALSE(pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: UpdateHideBarProperty003
 * @tc.desc: Branch: (toolBarStyle_.value_or(...) == BarStyle::SAFE_AREA_PADDING &&
 *                     isHideToolbar_ != layoutProperty->GetHideToolBarValue(false)) = true
 *           Condition: SAFE_AREA_PADDING toolBar with changed hide value
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateHideBarProperty003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    pattern->SetToolBarStyle(BarStyle::SAFE_AREA_PADDING);
    layoutProperty->UpdateHideTitleBar(false);
    layoutProperty->UpdateHideToolBar(true);
    pattern->UpdateSafeAreaPaddingChanged(false);

    pattern->UpdateHideBarProperty();

    EXPECT_TRUE(pattern->IsSafeAreaPaddingChanged());
    EXPECT_FALSE(pattern->isHideTitlebar_);
    EXPECT_TRUE(pattern->GetToolbarHideStatus());
}

/**
 * @tc.name: UpdateHideBarProperty004
 * @tc.desc: Branch: whole SAFE_AREA_PADDING condition = false
 *           Condition: standard styles with changed hide values, no padding change
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateHideBarProperty004, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    pattern->SetTitleBarStyle(BarStyle::STANDARD);
    pattern->SetToolBarStyle(BarStyle::STANDARD);
    layoutProperty->UpdateHideTitleBar(true);
    layoutProperty->UpdateHideToolBar(true);
    pattern->UpdateSafeAreaPaddingChanged(false);

    pattern->UpdateHideBarProperty();

    EXPECT_FALSE(pattern->IsSafeAreaPaddingChanged());
    EXPECT_TRUE(pattern->isHideTitlebar_);
    EXPECT_TRUE(pattern->GetToolbarHideStatus());
}

/**
 * @tc.name: ExpandContentSafeAreaIfNeeded001
 * @tc.desc: Branch: if (opts && contentNode) = true
 *           Condition: safe area expand opts propagated to the content node
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ExpandContentSafeAreaIfNeeded001, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    SetupLayoutPropertyWithSafeArea(node);
    auto contentNode = CreatePlainTextNode("TestContent");
    ASSERT_NE(contentNode, nullptr);
    node->SetContentNode(contentNode);
    ASSERT_EQ(contentNode->GetLayoutProperty()->GetSafeAreaExpandOpts(), nullptr);

    pattern->ExpandContentSafeAreaIfNeeded();

    const auto& contentOpts = contentNode->GetLayoutProperty()->GetSafeAreaExpandOpts();
    ASSERT_NE(contentOpts, nullptr);
    EXPECT_EQ(contentOpts->type, SAFE_AREA_TYPE_SYSTEM | SAFE_AREA_TYPE_CUTOUT);
    EXPECT_EQ(contentOpts->edges, SAFE_AREA_EDGE_ALL);
}

/**
 * @tc.name: ExpandContentSafeAreaIfNeeded002
 * @tc.desc: Branch: if (opts && contentNode) = false (no opts)
 *           Condition: no safe area expand opts on the layout property
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ExpandContentSafeAreaIfNeeded002, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto contentNode = CreatePlainTextNode("TestContent");
    ASSERT_NE(contentNode, nullptr);
    node->SetContentNode(contentNode);
    auto layoutProperty = node->GetLayoutProperty<NavDestinationLayoutPropertyBase>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_EQ(layoutProperty->GetSafeAreaExpandOpts(), nullptr);

    pattern->ExpandContentSafeAreaIfNeeded();

    EXPECT_EQ(contentNode->GetLayoutProperty()->GetSafeAreaExpandOpts(), nullptr);
}

/**
 * @tc.name: ExpandContentSafeAreaIfNeeded003
 * @tc.desc: Branch: if (opts && contentNode) = false (no content node)
 *           Condition: opts present but content node missing
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ExpandContentSafeAreaIfNeeded003, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    SetupLayoutPropertyWithSafeArea(node);
    EXPECT_EQ(node->GetContentNode(), nullptr);

    pattern->ExpandContentSafeAreaIfNeeded();

    EXPECT_EQ(node->GetContentNode(), nullptr);
}

/**
 * @tc.name: ExpandContentSafeAreaIfNeeded004
 * @tc.desc: Branch: CHECK_NULL_VOID(hostNode) = true
 *           Condition: pattern has no host node
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, ExpandContentSafeAreaIfNeeded004, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<MockNavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetHost(), nullptr);

    pattern->ExpandContentSafeAreaIfNeeded();

    SUCCEED();
}

/**
 * @tc.name: UpdateTitleBarTranslateAndOpacity004
 * @tc.desc: Branch: if (renderContext) = false
 *           Condition: titleBar render context temporarily null, no crash, state restored
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, UpdateTitleBarTranslateAndOpacity004, TestSize.Level1)
{
    auto node = CreateNavDestinationNode();
    auto pattern = node->GetPattern<NavDestinationPatternBase>();
    ASSERT_NE(pattern, nullptr);
    auto titleBarNode = CreateTitleBarNode();
    ASSERT_NE(titleBarNode, nullptr);
    node->SetTitleBarNode(titleBarNode);
    auto renderContext = titleBarNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    // null out the render context to hit the false side, then restore it
    titleBarNode->renderContext_ = nullptr;
    pattern->UpdateTitleBarTranslateAndOpacity(true, titleBarNode, DEFAULT_TITLE_BAR_HEIGHT);
    titleBarNode->renderContext_ = renderContext;

    // restored context works and the update is applied
    pattern->UpdateTitleBarTranslateAndOpacity(true, titleBarNode, DEFAULT_TITLE_BAR_HEIGHT);
    auto offset = titleBarNode->GetRenderContext()->GetTranslateXYProperty();
    EXPECT_NEAR(offset.GetY(), -DEFAULT_TITLE_BAR_HEIGHT, FLOAT_EPSILON);
    EXPECT_NEAR(titleBarNode->GetRenderContext()->GetOpacityValue(OPACITY_FULL), OPACITY_TRANSPARENT, FLOAT_EPSILON);
}

/**
 * @tc.name: MarkSafeAreaPaddingChangedWithCheckTitleBar004
 * @tc.desc: Branch: if (titleBarNode && NavigationTitleUtil::CalculateTitlebarOffset(titleBarNode)
 *                     != titleBarOffsetY_) = true
 *           Condition: equal heights but titleBar offset differs from recorded value
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, MarkSafeAreaPaddingChangedWithCheckTitleBar004, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    context.pattern->SetTitleBarStyle(BarStyle::SAFE_AREA_PADDING);
    context.pattern->SetTitleBarHeight(TITLE_BAR_HEIGHT_LARGE);
    context.pattern->SetTitleBarOffsetY(TITLE_BAR_OFFSET_Y);
    context.pattern->UpdateSafeAreaPaddingChanged(false);

    // same height, calculated offset (0.0) differs from recorded titleBarOffsetY_ (10.0)
    context.pattern->MarkSafeAreaPaddingChangedWithCheckTitleBar(TITLE_BAR_HEIGHT_LARGE);

    EXPECT_TRUE(context.pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: MarkSafeAreaPaddingChangedWithCheckTitleBar005
 * @tc.desc: Branch: if (titleBarNode && CalculateTitlebarOffset(titleBarNode) != titleBarOffsetY_) = false
 *           Condition: equal heights and matching titleBar offset, no padding change
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, MarkSafeAreaPaddingChangedWithCheckTitleBar005, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    context.pattern->SetTitleBarStyle(BarStyle::SAFE_AREA_PADDING);
    context.pattern->SetTitleBarHeight(TITLE_BAR_HEIGHT_LARGE);
    context.pattern->SetTitleBarOffsetY(0.0f);
    context.pattern->UpdateSafeAreaPaddingChanged(false);

    // same height, calculated offset (0.0) equals recorded titleBarOffsetY_ (0.0)
    context.pattern->MarkSafeAreaPaddingChangedWithCheckTitleBar(TITLE_BAR_HEIGHT_LARGE);

    EXPECT_FALSE(context.pattern->IsSafeAreaPaddingChanged());
}

/**
 * @tc.name: OnScrollEffectOptionsToggled001
 * @tc.desc: Branch: CHECK_NULL_VOID(scrollableNode) = true
 *           Condition: scrollableNode_ was never set, toggle handling is a no-op
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnScrollEffectOptionsToggled001, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);

    context.pattern->OnScrollEffectOptionsToggled();

    EXPECT_DOUBLE_EQ(context.pattern->currentScrollOffset_, 0.0);
    EXPECT_FALSE(context.titleBarPattern->IsScrollEffectEnabled());
    EXPECT_FALSE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_FALSE(context.titleBarPattern->GetParseEndOffset().has_value());
}

/**
 * @tc.name: OnScrollEffectOptionsToggled002
 * @tc.desc: Branch: CHECK_NULL_VOID(scrollablePattern) = true
 *           Condition: scrollableNode_ points to a node whose pattern is not ScrollablePattern
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnScrollEffectOptionsToggled002, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    auto scrollNode = CreatePlainTextNode("NotScrollable");
    ASSERT_NE(scrollNode, nullptr);
    context.pattern->SetScrollableNode(WeakPtr<FrameNode>(scrollNode));

    context.pattern->OnScrollEffectOptionsToggled();

    EXPECT_DOUBLE_EQ(context.pattern->currentScrollOffset_, 0.0);
    EXPECT_FALSE(context.titleBarPattern->IsScrollEffectEnabled());
    EXPECT_FALSE(context.titleBarPattern->GetParseStartOffset().has_value());
}

/**
 * @tc.name: OnScrollEffectOptionsToggled003
 * @tc.desc: Branch: CHECK_NULL_VOID(scrollablePattern) = false, full re-init path
 *           Condition: total offset (55px) falls between start (10px) and end (100px)
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnScrollEffectOptionsToggled003, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    auto scrollNode = CreateScrollableNodeWithOffset(55.0);
    ASSERT_NE(scrollNode, nullptr);
    context.pattern->SetScrollableNode(WeakPtr<FrameNode>(scrollNode));
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));

    context.pattern->OnScrollEffectOptionsToggled();

    EXPECT_DOUBLE_EQ(context.pattern->currentScrollOffset_, 55.0);
    EXPECT_TRUE(context.titleBarPattern->IsScrollEffectEnabled());
    ASSERT_TRUE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseStartOffset().value().ConvertToPx(), 10.0, FLOAT_EPSILON);
    ASSERT_TRUE(context.titleBarPattern->GetParseEndOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseEndOffset().value().ConvertToPx(), 100.0, FLOAT_EPSILON);
    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 0.5, FLOAT_EPSILON);
}

/**
 * @tc.name: OnScrollEffectOptionsToggled004
 * @tc.desc: Branch: full re-init path with total offset below start offset
 *           Branch: if (LessOrEqual(currentOffset, startOffset) && !IsTitleBarStyleStartUpdate()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnScrollEffectOptionsToggled004, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    auto scrollNode = CreateScrollableNodeWithOffset(5.0);
    ASSERT_NE(scrollNode, nullptr);
    context.pattern->SetScrollableNode(WeakPtr<FrameNode>(scrollNode));
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));

    context.pattern->OnScrollEffectOptionsToggled();

    EXPECT_DOUBLE_EQ(context.pattern->currentScrollOffset_, 5.0);
    EXPECT_TRUE(context.titleBarPattern->IsScrollEffectEnabled());
    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 0.0, FLOAT_EPSILON);
    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
}

/**
 * @tc.name: OnScrollEffectOptionsToggled005
 * @tc.desc: Branch: full re-init path with total offset above end offset
 *           Branch: if (GreatOrEqual(currentOffset, endOffset) && !IsTitleBarStyleEndUpdate()) = true
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, OnScrollEffectOptionsToggled005, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    auto scrollNode = CreateScrollableNodeWithOffset(120.0);
    ASSERT_NE(scrollNode, nullptr);
    context.pattern->SetScrollableNode(WeakPtr<FrameNode>(scrollNode));
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));

    context.pattern->OnScrollEffectOptionsToggled();

    EXPECT_DOUBLE_EQ(context.pattern->currentScrollOffset_, 120.0);
    EXPECT_TRUE(context.titleBarPattern->IsScrollEffectEnabled());
    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 1.0, FLOAT_EPSILON);
    EXPECT_TRUE(context.titleBarPattern->IsTitleBarStyleEndUpdate());
    EXPECT_FALSE(context.titleBarPattern->IsTitleBarStyleStartUpdate());
}

/**
 * @tc.name: SetTitlebarOptionsScrollEffectToggleOn001
 * @tc.desc: Branch: scrollEffectOptionsToggled (nullopt -> has_value) via SetTitlebarOptions
 *           Condition: parent NavDestination base pattern is notified and re-initialized
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitlebarOptionsScrollEffectToggleOn001, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    auto scrollNode = CreateScrollableNodeWithOffset(55.0);
    ASSERT_NE(scrollNode, nullptr);
    context.pattern->SetScrollableNode(WeakPtr<FrameNode>(scrollNode));
    BlurStyleOption blurStyleOption;
    context.titleBarPattern->options_.bgOptions.blurStyleOption = blurStyleOption;

    NavigationTitlebarOptions opt;
    opt.bgOptions.blurStyleOption = blurStyleOption;
    ScrollEffectOptions scrollEffectOptions;
    scrollEffectOptions.scrollEffectType = ScrollEffectType::COMMON_BLUR;
    scrollEffectOptions.blurEffectiveStartOffset = CalcDimension(10.0, DimensionUnit::PX);
    scrollEffectOptions.blurEffectiveEndOffset = CalcDimension(100.0, DimensionUnit::PX);
    opt.bgOptions.scrollEffectOptions = scrollEffectOptions;

    context.titleBarPattern->SetTitlebarOptions(opt);

    EXPECT_TRUE(context.titleBarPattern->IsScrollEffectEnabled());
    EXPECT_DOUBLE_EQ(context.pattern->currentScrollOffset_, 55.0);
    ASSERT_TRUE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseStartOffset().value().ConvertToPx(), 10.0, FLOAT_EPSILON);
    EXPECT_NEAR(context.titleBarPattern->GetScrollScale(), 0.5, FLOAT_EPSILON);
}

/**
 * @tc.name: SetTitlebarOptionsScrollEffectToggleOff001
 * @tc.desc: Branch: scrollEffectOptionsToggled (has_value -> nullopt) via SetTitlebarOptions
 *           Condition: titlebar scroll effect state is reset
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitlebarOptionsScrollEffectToggleOff001, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    auto scrollNode = CreateScrollableNodeWithOffset(55.0);
    ASSERT_NE(scrollNode, nullptr);
    context.pattern->SetScrollableNode(WeakPtr<FrameNode>(scrollNode));
    SetupScrollEffectOptionsOnTitleBar(context.titleBarPattern, ScrollEffectType::COMMON_BLUR,
        CalcDimension(10.0, DimensionUnit::PX), CalcDimension(100.0, DimensionUnit::PX));
    BlurStyleOption blurStyleOption;
    context.titleBarPattern->options_.bgOptions.blurStyleOption = blurStyleOption;

    NavigationTitlebarOptions opt;
    opt.bgOptions.blurStyleOption = blurStyleOption;

    context.titleBarPattern->SetTitlebarOptions(opt);

    EXPECT_FALSE(context.titleBarPattern->IsScrollEffectEnabled());
    EXPECT_TRUE(context.titleBarPattern->needUpdateBackButtonEffect_);
    EXPECT_TRUE(context.titleBarPattern->needUpdateMenuBrightness_);
}

/**
 * @tc.name: SetTitlebarOptionsScrollEffectNoToggle001
 * @tc.desc: Branch: scrollEffectOptionsToggled = false (has_value -> has_value) via SetTitlebarOptions
 *           Condition: parent pattern is not re-notified, offset is not re-synced
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationPatternBaseTestNg, SetTitlebarOptionsScrollEffectNoToggle001, TestSize.Level1)
{
    auto context = CreateScrollEffectTitleBarContext();
    ASSERT_NE(context.pattern, nullptr);
    ASSERT_NE(context.titleBarPattern, nullptr);
    context.node->AddChild(context.titleBarNode);
    auto scrollNode = CreateScrollableNodeWithOffset(55.0);
    ASSERT_NE(scrollNode, nullptr);
    context.pattern->SetScrollableNode(WeakPtr<FrameNode>(scrollNode));
    BlurStyleOption blurStyleOption;
    context.titleBarPattern->options_.bgOptions.blurStyleOption = blurStyleOption;

    NavigationTitlebarOptions first;
    first.bgOptions.blurStyleOption = blurStyleOption;
    ScrollEffectOptions scrollEffectOptions;
    scrollEffectOptions.scrollEffectType = ScrollEffectType::COMMON_BLUR;
    scrollEffectOptions.blurEffectiveStartOffset = CalcDimension(10.0, DimensionUnit::PX);
    scrollEffectOptions.blurEffectiveEndOffset = CalcDimension(100.0, DimensionUnit::PX);
    first.bgOptions.scrollEffectOptions = scrollEffectOptions;
    context.titleBarPattern->SetTitlebarOptions(first);
    ASSERT_TRUE(context.titleBarPattern->IsScrollEffectEnabled());
    ASSERT_DOUBLE_EQ(context.pattern->currentScrollOffset_, 55.0);

    auto stubPattern = scrollNode->GetPattern<StubScrollablePatternForEffect>();
    ASSERT_NE(stubPattern, nullptr);
    stubPattern->totalOffset_ = 88.0;
    scrollEffectOptions.blurEffectiveStartOffset = CalcDimension(20.0, DimensionUnit::PX);
    first.bgOptions.scrollEffectOptions = scrollEffectOptions;
    context.titleBarPattern->SetTitlebarOptions(first);

    EXPECT_TRUE(context.titleBarPattern->IsScrollEffectEnabled());
    EXPECT_DOUBLE_EQ(context.pattern->currentScrollOffset_, 55.0);
    ASSERT_TRUE(context.titleBarPattern->GetParseStartOffset().has_value());
    EXPECT_NEAR(context.titleBarPattern->GetParseStartOffset().value().ConvertToPx(), 10.0, FLOAT_EPSILON);
}

} // namespace OHOS::Ace::NG
