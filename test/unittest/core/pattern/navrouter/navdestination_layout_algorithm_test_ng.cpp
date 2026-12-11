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

#include "test/unittest/core/pattern/navrouter/navdestination_layout_test_common.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float NAVDEST_TEST_WIDTH = 400.0f;
constexpr float NAVDEST_TEST_HEIGHT = 1000.0f;
constexpr float NAVDEST_TEST_ROOT_HEIGHT = 900.0f;
constexpr float PADDING_TEST_LEFT = 10.0f;
constexpr float PADDING_TEST_TOP = 20.0f;

// Node graph used by the NavDestinationLayoutAlgorithm branch tests: destination node with a title bar
// and a content child, plus the layout wrapper carrying the ideal size constraint.
struct NavDestinationLayoutContext {
    RefPtr<NavDestinationGroupNode> destNode;
    RefPtr<NavDestinationPattern> destPattern;
    RefPtr<TitleBarNode> titleBarNode;
    RefPtr<FrameNode> contentNode;
    RefPtr<NavDestinationLayoutAlgorithm> algorithm;
    RefPtr<LayoutWrapperNode> layoutWrapper;
    RefPtr<NavDestinationLayoutProperty> layoutProperty;
};

// Creates the destination node graph; withTitle adds a main title child so the title bar measures a
// non zero height, otherwise the title bar stays empty without title, subtitle and back button.
NavDestinationLayoutContext CreateNavDestinationLayoutContext(bool withTitle)
{
    NavDestinationLayoutContext context;
    context.destNode = NavDestinationGroupNode::GetOrCreateGroupNode(V2::NAVDESTINATION_VIEW_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<NavDestinationPattern>(); });
    context.destPattern = context.destNode->GetPattern<NavDestinationPattern>();
    context.titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    context.destNode->AddChild(context.titleBarNode);
    context.destNode->SetTitleBarNode(context.titleBarNode);
    context.contentNode = FrameNode::GetOrCreateFrameNode(V2::NAVDESTINATION_CONTENT_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<LinearLayoutPattern>(true); });
    context.destNode->AddChild(context.contentNode);
    context.destNode->SetContentNode(context.contentNode);
    if (withTitle) {
        auto titleNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TextPattern>(); });
        context.titleBarNode->AddChild(titleNode);
        context.titleBarNode->SetTitle(titleNode);
    }
    context.algorithm = AceType::MakeRefPtr<NavDestinationLayoutAlgorithm>();
    context.layoutProperty = context.destNode->GetLayoutProperty<NavDestinationLayoutProperty>();
    LayoutConstraintF constraint;
    constraint.selfIdealSize = OptionalSizeF(NAVDEST_TEST_WIDTH, NAVDEST_TEST_HEIGHT);
    constraint.maxSize = SizeF(NAVDEST_TEST_WIDTH, NAVDEST_TEST_HEIGHT);
    context.layoutProperty->layoutConstraint_ = constraint;
    context.layoutProperty->contentConstraint_ = constraint;
    context.layoutWrapper = context.destNode->CreateLayoutWrapper();
    context.layoutWrapper->layoutProperty_ = context.layoutProperty;
    return context;
}

// Returns the child wrapper of the given node registered under the destination layout wrapper.
RefPtr<LayoutWrapper> GetChildWrapper(const NavDestinationLayoutContext& context,
    const RefPtr<FrameNode>& childNode)
{
    auto index = context.destNode->GetChildIndexById(childNode->GetId());
    return context.layoutWrapper->GetOrCreateChildByIndex(index);
}
} // namespace

class NavDestinationLayoutAlgorithmTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void NavDestinationLayoutAlgorithmTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
}

void NavDestinationLayoutAlgorithmTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void NavDestinationLayoutAlgorithmTestNg::SetUp()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(AceType::MakeRefPtr<NavigationBarTheme>()));
    MockPipelineContext::GetCurrent()->SetMinPlatformVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
}

void NavDestinationLayoutAlgorithmTestNg::TearDown()
{
    MockPipelineContext::GetCurrent()->SetThemeManager(nullptr);
    ViewStackProcessor::GetInstance()->ClearStack();
}

/**
 * @tc.name: MeasureTitleBarHiddenToZero001
 * @tc.desc: Branch: translateState is NONE and GetHideTitleBar is true in MeasureTitleBar,
 *           the title bar height is measured to zero even with a main title child.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, MeasureTitleBarHiddenToZero001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(true);
    context.layoutProperty->UpdateHideTitleBar(true);

    context.algorithm->Measure(AceType::RawPtr(context.layoutWrapper));

    EXPECT_FLOAT_EQ(context.destPattern->GetTitleBarHeight(), 0.0f);
}

/**
 * @tc.name: MeasureTitleBarEmptyToZero001
 * @tc.desc: Branch: title bar has no main title, subtitle and back button in MeasureTitleBar,
 *           the title bar height is measured to zero without hiding the title bar.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, MeasureTitleBarEmptyToZero001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(false);

    context.algorithm->Measure(AceType::RawPtr(context.layoutWrapper));

    EXPECT_FLOAT_EQ(context.destPattern->GetTitleBarHeight(), 0.0f);
}

/**
 * @tc.name: MeasureTitleBarSingleLineHeight001
 * @tc.desc: Branch: normal branch of MeasureTitleBar with a main title child, the title bar height
 *           falls back to the single line title bar height and the content height excludes it.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, MeasureTitleBarSingleLineHeight001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(true);
    auto expectedTitleBarHeight = static_cast<float>(SINGLE_LINE_TITLEBAR_HEIGHT.ConvertToPx());

    context.algorithm->Measure(AceType::RawPtr(context.layoutWrapper));

    EXPECT_FLOAT_EQ(context.destPattern->GetTitleBarHeight(), expectedTitleBarHeight);
    auto contentWrapper = GetChildWrapper(context, context.contentNode);
    ASSERT_NE(contentWrapper, nullptr);
    EXPECT_FLOAT_EQ(
        contentWrapper->GetGeometryNode()->GetFrameSize().Height(), NAVDEST_TEST_HEIGHT - expectedTitleBarHeight);
}

/**
 * @tc.name: MeasureStackBarStyleTransfer001
 * @tc.desc: Branch: title bar style is STACK in TransferBarHeight, the transferred title bar height
 *           is zero so the content child keeps the full destination height.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, MeasureStackBarStyleTransfer001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(true);
    context.destPattern->SetTitleBarStyle(BarStyle::STACK);

    context.algorithm->Measure(AceType::RawPtr(context.layoutWrapper));

    auto contentWrapper = GetChildWrapper(context, context.contentNode);
    ASSERT_NE(contentWrapper, nullptr);
    EXPECT_FLOAT_EQ(contentWrapper->GetGeometryNode()->GetFrameSize().Height(), NAVDEST_TEST_HEIGHT);
}

/**
 * @tc.name: MeasureAdaptiveLayoutChildrenNoIgnoreOpts001
 * @tc.desc: Branch: content layout property has no ignore layout safe area opts, the adaptive layout
 *           returns before touching the content parent layout constraint.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, MeasureAdaptiveLayoutChildrenNoIgnoreOpts001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(false);
    SizeF realSize(NAVDEST_TEST_WIDTH, NAVDEST_TEST_HEIGHT);

    context.algorithm->MeasureAdaptiveLayoutChildren(
        AceType::RawPtr(context.layoutWrapper), realSize, 0.0f, 0.0f);

    EXPECT_FALSE(context.contentNode->GetGeometryNode()->GetParentLayoutConstraint().has_value());
}

/**
 * @tc.name: MeasureAdaptiveLayoutChildrenHorizontalExtend001
 * @tc.desc: Branch: content opts extend horizontal system safe area, the adaptive layout sets the
 *           content parent layout constraint to the real size and delays self layout.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, MeasureAdaptiveLayoutChildrenHorizontalExtend001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(false);
    context.contentNode->GetLayoutProperty()->UpdateIgnoreLayoutSafeAreaOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_SYSTEM, .edges = LAYOUT_SAFE_AREA_EDGE_HORIZONTAL });
    SizeF realSize(NAVDEST_TEST_WIDTH, NAVDEST_TEST_HEIGHT);

    context.algorithm->MeasureAdaptiveLayoutChildren(
        AceType::RawPtr(context.layoutWrapper), realSize, 0.0f, 0.0f);

    const auto& parentConstraint = context.contentNode->GetGeometryNode()->GetParentLayoutConstraint();
    ASSERT_TRUE(parentConstraint.has_value());
    EXPECT_FLOAT_EQ(parentConstraint->selfIdealSize.Width().value(), NAVDEST_TEST_WIDTH);
    EXPECT_FLOAT_EQ(parentConstraint->selfIdealSize.Height().value(), NAVDEST_TEST_HEIGHT);
}

/**
 * @tc.name: MeasureAdaptiveLayoutChildrenNoExtend001
 * @tc.desc: Branch: content opts neither extend vertical nor horizontal safe area, the adaptive
 *           layout returns before setting the content parent layout constraint.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, MeasureAdaptiveLayoutChildrenNoExtend001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(false);
    context.contentNode->GetLayoutProperty()->UpdateIgnoreLayoutSafeAreaOpts(
        { .type = LAYOUT_SAFE_AREA_TYPE_KEYBOARD, .edges = LAYOUT_SAFE_AREA_EDGE_TOP });
    SizeF realSize(NAVDEST_TEST_WIDTH, NAVDEST_TEST_HEIGHT);

    context.algorithm->MeasureAdaptiveLayoutChildren(
        AceType::RawPtr(context.layoutWrapper), realSize, 0.0f, 0.0f);

    EXPECT_FALSE(context.contentNode->GetGeometryNode()->GetParentLayoutConstraint().has_value());
}

/**
 * @tc.name: ReCalcNavDestinationSizeZeroHeight001
 * @tc.desc: Branch: size height is near zero in ReCalcNavDestinationSize, the height falls back to
 *           the pipeline root height.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, ReCalcNavDestinationSizeZeroHeight001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(false);
    MockPipelineContext::GetCurrent()->SetRootRect(NAVDEST_TEST_WIDTH, NAVDEST_TEST_ROOT_HEIGHT, 0.0);
    SizeF size(NAVDEST_TEST_WIDTH, 0.0f);

    context.algorithm->ReCalcNavDestinationSize(AceType::RawPtr(context.layoutWrapper), size);

    EXPECT_FLOAT_EQ(context.layoutWrapper->GetGeometryNode()->GetFrameSize().Height(), NAVDEST_TEST_ROOT_HEIGHT);
}

/**
 * @tc.name: ReCalcNavDestinationSizeWithPadding001
 * @tc.desc: Branch: size height is not near zero in ReCalcNavDestinationSize, the padding is added
 *           back to the destination frame size.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, ReCalcNavDestinationSizeWithPadding001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(false);
    PaddingProperty padding;
    padding.left = CalcLength(PADDING_TEST_LEFT);
    padding.top = CalcLength(PADDING_TEST_TOP);
    context.layoutProperty->UpdatePadding(padding);
    SizeF size(NAVDEST_TEST_WIDTH, NAVDEST_TEST_HEIGHT);

    context.algorithm->ReCalcNavDestinationSize(AceType::RawPtr(context.layoutWrapper), size);

    auto frameSize = context.layoutWrapper->GetGeometryNode()->GetFrameSize();
    EXPECT_FLOAT_EQ(frameSize.Width(), NAVDEST_TEST_WIDTH + PADDING_TEST_LEFT);
    EXPECT_FLOAT_EQ(frameSize.Height(), NAVDEST_TEST_HEIGHT + PADDING_TEST_TOP);
}

/**
 * @tc.name: LayoutContentOffsetAfterTitleBar001
 * @tc.desc: Branch: normal branch of LayoutTitleBar and LayoutContent, the title bar is placed at
 *           the origin and the content offset follows the measured title bar height.
 * @tc.type: FUNC
 */
HWTEST_F(NavDestinationLayoutAlgorithmTestNg, LayoutContentOffsetAfterTitleBar001, TestSize.Level1)
{
    auto context = CreateNavDestinationLayoutContext(true);
    auto expectedTitleBarHeight = static_cast<float>(SINGLE_LINE_TITLEBAR_HEIGHT.ConvertToPx());

    context.algorithm->Measure(AceType::RawPtr(context.layoutWrapper));
    context.algorithm->Layout(AceType::RawPtr(context.layoutWrapper));

    auto titleBarWrapper = GetChildWrapper(context, context.titleBarNode);
    ASSERT_NE(titleBarWrapper, nullptr);
    EXPECT_FLOAT_EQ(titleBarWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), 0.0f);
    auto contentWrapper = GetChildWrapper(context, context.contentNode);
    ASSERT_NE(contentWrapper, nullptr);
    EXPECT_FLOAT_EQ(
        contentWrapper->GetGeometryNode()->GetMarginFrameOffset().GetY(), expectedTitleBarHeight);
    EXPECT_FLOAT_EQ(context.destPattern->GetTitleBarOffsetY(), 0.0f);
}
} // namespace OHOS::Ace::NG
