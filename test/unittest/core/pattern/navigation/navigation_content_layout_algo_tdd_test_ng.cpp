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

#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/geometry_node.h"
#include "core/components_ng/layout/layout_algorithm.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/navigation/navigation_content_layout_algorithm.h"
#include "core/components_ng/pattern/navigation/navigation_group_node.h"
#include "core/components_ng/pattern/navigation/navigation_pattern.h"
#include "core/components_ng/pattern/navigation/navigation_stack.h"
#include "core/components_ng/pattern/navigation/title_bar_node.h"
#include "core/components_ng/pattern/navigation/title_bar_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_group_node.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float CONTAINER_WIDTH = 720.0f;
constexpr float CONTAINER_HEIGHT = 400.0f;
constexpr float CHILD_WIDTH = 200.0f;
constexpr float CHILD_HEIGHT = 100.0f;
constexpr float PADDING_LEFT = 10.0f;
constexpr float PADDING_TOP = 20.0f;

// Layout algorithm probe recording Measure invocations.
class ProbeLayoutAlgorithm : public LayoutAlgorithm {
public:
    void Measure(LayoutWrapper* /*layoutWrapper*/) override
    {
        measureCount_++;
    }

    void Layout(LayoutWrapper* /*layoutWrapper*/) override {}

    int32_t measureCount_ = 0;
};

RefPtr<NavigationGroupNode> CreateNavigationHost()
{
    auto navigation = NavigationGroupNode::GetOrCreateGroupNode(
        "navigation", ElementRegister::GetInstance()->MakeUniqueId(), []() {
            return AceType::MakeRefPtr<NavigationPattern>();
        });
    auto stack = AceType::MakeRefPtr<NavigationStack>();
    navigation->GetPattern<NavigationPattern>()->SetNavigationStack(std::move(stack));
    return navigation;
}

// NavDestination child with a probe layout algorithm so we can tell whether
// NavigationContentLayoutAlgorithm::Measure actually measured it.
RefPtr<NavDestinationGroupNode> CreateNavDestination(bool visible)
{
    auto navDestination = NavDestinationGroupNode::GetOrCreateGroupNode(
        V2::NAVDESTINATION_VIEW_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), []() {
            return AceType::MakeRefPtr<NavDestinationPattern>();
        });
    if (!visible) {
        navDestination->GetLayoutProperty()->UpdateVisibility(VisibleType::GONE);
    }
    return navDestination;
}

void AppendNavDestination(
    const RefPtr<LayoutWrapperNode>& parentWrapper, const RefPtr<NavDestinationGroupNode>& navDest)
{
    auto wrapper = navDest->CreateLayoutWrapper();
    auto probe = AceType::MakeRefPtr<ProbeLayoutAlgorithm>();
    wrapper->layoutAlgorithm_->layoutAlgorithm_ = probe;
    parentWrapper->AppendChild(wrapper);
}

void UpdateHostLayoutConstraint(const RefPtr<FrameNode>& host, float width, float height)
{
    LayoutConstraintF constraint;
    constraint.selfIdealSize.SetWidth(width);
    constraint.selfIdealSize.SetHeight(height);
    constraint.parentIdealSize.SetWidth(width);
    constraint.parentIdealSize.SetHeight(height);
    constraint.maxSize.SetWidth(width);
    constraint.maxSize.SetHeight(height);
    constraint.percentReference.SetWidth(width);
    constraint.percentReference.SetHeight(height);
    host->GetLayoutProperty()->UpdateLayoutConstraint(constraint);
    host->GetLayoutProperty()->UpdateContentConstraint();
}
} // namespace

class NavigationContentLayoutAlgoTddTestNg : public testing::Test {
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
 * @tc.name: ContentMeasureForceMeasureProperty001
 * @tc.desc: Measure sets PROPERTY_UPDATE_MEASURE_SELF_AND_CHILD on the navdestination and
 *           PROPERTY_UPDATE_MEASURE_SELF on the title bar when NeedForceMeasure is true, and
 *           leaves both flags untouched when it is false
 * @tc.type: FUNC
 */
HWTEST_F(NavigationContentLayoutAlgoTddTestNg, ContentMeasureForceMeasureProperty001, TestSize.Level1)
{
    auto navigation = CreateNavigationHost();
    ASSERT_NE(navigation, nullptr);
    auto layoutWrapper = navigation->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    UpdateHostLayoutConstraint(navigation, CONTAINER_WIDTH, CONTAINER_HEIGHT);

    // Force-measure navdestination with a title bar: both property flags get updated.
    auto navDest = CreateNavDestination(true);
    ASSERT_NE(navDest, nullptr);
    auto titleBarNode = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNode, nullptr);
    navDest->titleBarNode_ = titleBarNode;
    navDest->SetNeedForceMeasure(true);
    auto titleProperty = titleBarNode->GetLayoutProperty();
    ASSERT_NE(titleProperty, nullptr);
    auto navDestProperty = navDest->GetLayoutProperty();
    ASSERT_NE(navDestProperty, nullptr);
    AppendNavDestination(layoutWrapper, navDest);

    NavigationContentLayoutAlgorithm algorithm;
    algorithm.Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_TRUE(navDestProperty->GetPropertyChangeFlag() & PROPERTY_UPDATE_MEASURE_SELF_AND_CHILD);
    EXPECT_TRUE(titleProperty->GetPropertyChangeFlag() & PROPERTY_UPDATE_MEASURE_SELF);

    // Without force measure: neither flag is touched.
    auto navDestNormal = CreateNavDestination(true);
    ASSERT_NE(navDestNormal, nullptr);
    auto titleBarNormal = TitleBarNode::GetOrCreateTitleBarNode(V2::TITLE_BAR_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<TitleBarPattern>(); });
    ASSERT_NE(titleBarNormal, nullptr);
    navDestNormal->titleBarNode_ = titleBarNormal;
    auto normalTitleProperty = titleBarNormal->GetLayoutProperty();
    ASSERT_NE(normalTitleProperty, nullptr);
    auto normalProperty = navDestNormal->GetLayoutProperty();
    ASSERT_NE(normalProperty, nullptr);
    AppendNavDestination(layoutWrapper, navDestNormal);

    algorithm.Measure(AceType::RawPtr(layoutWrapper));
    EXPECT_FALSE(normalProperty->GetPropertyChangeFlag() & PROPERTY_UPDATE_MEASURE_SELF_AND_CHILD);
    EXPECT_FALSE(normalTitleProperty->GetPropertyChangeFlag() & PROPERTY_UPDATE_MEASURE_SELF);
}

/**
 * @tc.name: ContentMeasureSkipInvalidChildren001
 * @tc.desc: Measure skips non-NavDestination children and invisible NavDestinations, applying
 *           the layout constraint without measuring them
 * @tc.type: FUNC
 */
HWTEST_F(NavigationContentLayoutAlgoTddTestNg, ContentMeasureSkipInvalidChildren001, TestSize.Level1)
{
    auto navigation = CreateNavigationHost();
    ASSERT_NE(navigation, nullptr);
    auto layoutWrapper = navigation->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    UpdateHostLayoutConstraint(navigation, CONTAINER_WIDTH, CONTAINER_HEIGHT);

    // Plain frame node child: skipped entirely, no layout constraint applied.
    auto plainChild = FrameNode::CreateFrameNode(
        "PlainChild", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(plainChild, nullptr);
    auto plainWrapper = plainChild->CreateLayoutWrapper();
    ASSERT_NE(plainWrapper, nullptr);
    layoutWrapper->AppendChild(plainWrapper);

    // Invisible navdestination: constraint applied without measure.
    auto invisibleDest = CreateNavDestination(false);
    ASSERT_NE(invisibleDest, nullptr);
    auto invisibleWrapper = invisibleDest->CreateLayoutWrapper();
    auto invisibleProbe = AceType::MakeRefPtr<ProbeLayoutAlgorithm>();
    invisibleWrapper->layoutAlgorithm_->layoutAlgorithm_ = invisibleProbe;
    layoutWrapper->AppendChild(invisibleWrapper);

    // Visible navdestination: actually measured.
    auto visibleDest = CreateNavDestination(true);
    ASSERT_NE(visibleDest, nullptr);
    auto visibleWrapper = visibleDest->CreateLayoutWrapper();
    auto visibleProbe = AceType::MakeRefPtr<ProbeLayoutAlgorithm>();
    visibleWrapper->layoutAlgorithm_->layoutAlgorithm_ = visibleProbe;
    layoutWrapper->AppendChild(visibleWrapper);

    NavigationContentLayoutAlgorithm algorithm;
    algorithm.Measure(AceType::RawPtr(layoutWrapper));

    EXPECT_EQ(visibleProbe->measureCount_, 1);
    EXPECT_EQ(invisibleProbe->measureCount_, 0);
    // The invisible child still receives the parent constraint.
    auto constraint = invisibleDest->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(constraint.has_value());
    EXPECT_FLOAT_EQ(constraint->maxSize.Width(), CONTAINER_WIDTH);
    // The plain child is not a NavDestination, so no constraint is written.
    EXPECT_FALSE(plainChild->GetLayoutProperty()->GetLayoutConstraint().has_value());
}

/**
 * @tc.name: ContentMeasureNoChild001
 * @tc.desc: Measure with no children keeps the host measured by its own ideal size
 * @tc.type: FUNC
 */
HWTEST_F(NavigationContentLayoutAlgoTddTestNg, ContentMeasureNoChild001, TestSize.Level1)
{
    auto navigation = CreateNavigationHost();
    ASSERT_NE(navigation, nullptr);
    auto layoutWrapper = navigation->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    ASSERT_EQ(layoutWrapper->GetTotalChildCount(), 0);
    UpdateHostLayoutConstraint(navigation, CONTAINER_WIDTH, CONTAINER_HEIGHT);

    NavigationContentLayoutAlgorithm algorithm;
    algorithm.Measure(AceType::RawPtr(layoutWrapper));
    auto frameSize = layoutWrapper->GetGeometryNode()->GetFrameSize();
    EXPECT_FLOAT_EQ(frameSize.Width(), CONTAINER_WIDTH);
    EXPECT_FLOAT_EQ(frameSize.Height(), CONTAINER_HEIGHT);
}

/**
 * @tc.name: ContentLayoutAlignment001
 * @tc.desc: Layout aligns visible NavDestinations by the position alignment, skips invisible
 *           ones and non-NavDestination children, and offsets the content geometry
 * @tc.type: FUNC
 */
HWTEST_F(NavigationContentLayoutAlgoTddTestNg, ContentLayoutAlignment001, TestSize.Level1)
{
    auto navigation = CreateNavigationHost();
    ASSERT_NE(navigation, nullptr);
    auto layoutWrapper = navigation->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto geometryNode = navigation->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetFrameSize(SizeF(CONTAINER_WIDTH, CONTAINER_HEIGHT));
    geometryNode->SetContentSize(SizeF(CHILD_WIDTH, CHILD_HEIGHT));

    // Visible navdestination sized 200x100 inside a 720x400 container, CENTER aligned.
    auto visibleDest = CreateNavDestination(true);
    ASSERT_NE(visibleDest, nullptr);
    visibleDest->GetGeometryNode()->SetFrameSize(SizeF(CHILD_WIDTH, CHILD_HEIGHT));
    auto visibleWrapper = visibleDest->CreateLayoutWrapper();
    visibleWrapper->layoutAlgorithm_->layoutAlgorithm_ = AceType::MakeRefPtr<ProbeLayoutAlgorithm>();
    layoutWrapper->AppendChild(visibleWrapper);
    // Invisible navdestination keeps its previous offset.
    auto invisibleDest = CreateNavDestination(false);
    ASSERT_NE(invisibleDest, nullptr);
    invisibleDest->GetGeometryNode()->SetFrameSize(SizeF(CHILD_WIDTH, CHILD_HEIGHT));
    invisibleDest->GetGeometryNode()->SetMarginFrameOffset(OffsetF(999.0f, 999.0f));
    auto invisibleWrapper = invisibleDest->CreateLayoutWrapper();
    layoutWrapper->AppendChild(invisibleWrapper);
    // Non-NavDestination child is skipped.
    auto plainChild = FrameNode::CreateFrameNode(
        "PlainChild", ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    plainChild->GetGeometryNode()->SetMarginFrameOffset(OffsetF(888.0f, 888.0f));
    auto plainWrapper = plainChild->CreateLayoutWrapper();
    layoutWrapper->AppendChild(plainWrapper);

    NavigationContentLayoutAlgorithm algorithm;
    algorithm.Layout(AceType::RawPtr(layoutWrapper));

    // CENTER: (720-200)/2 = 260, (400-100)/2 = 150.
    EXPECT_EQ(visibleDest->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(260.0f, 150.0f));
    EXPECT_EQ(invisibleDest->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(999.0f, 999.0f));
    EXPECT_EQ(plainChild->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(888.0f, 888.0f));
    auto content = geometryNode->GetContent();
    ASSERT_NE(content, nullptr);
    EXPECT_EQ(content->GetRect().GetOffset(), OffsetF(260.0f, 150.0f));
}

/**
 * @tc.name: ContentLayoutPositionAlignment001
 * @tc.desc: Layout uses the alignment from the position property and adds the padding offset
 * @tc.type: FUNC
 */
HWTEST_F(NavigationContentLayoutAlgoTddTestNg, ContentLayoutPositionAlignment001, TestSize.Level1)
{
    auto navigation = CreateNavigationHost();
    ASSERT_NE(navigation, nullptr);
    auto layoutWrapper = navigation->CreateLayoutWrapper();
    ASSERT_NE(layoutWrapper, nullptr);
    auto geometryNode = navigation->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetFrameSize(SizeF(CONTAINER_WIDTH, CONTAINER_HEIGHT));

    auto layoutProperty = navigation->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    auto positionProperty = layoutProperty->GetPositionProperty();
    ASSERT_NE(positionProperty, nullptr);
    positionProperty->UpdateAlignment(Alignment::TOP_START);
    PaddingProperty padding;
    padding.left = CalcLength(PADDING_LEFT);
    padding.top = CalcLength(PADDING_TOP);
    layoutProperty->UpdatePadding(padding);

    auto visibleDest = CreateNavDestination(true);
    ASSERT_NE(visibleDest, nullptr);
    visibleDest->GetGeometryNode()->SetFrameSize(SizeF(CHILD_WIDTH, CHILD_HEIGHT));
    auto visibleWrapper = visibleDest->CreateLayoutWrapper();
    visibleWrapper->layoutAlgorithm_->layoutAlgorithm_ = AceType::MakeRefPtr<ProbeLayoutAlgorithm>();
    layoutWrapper->AppendChild(visibleWrapper);

    NavigationContentLayoutAlgorithm algorithm;
    algorithm.Layout(AceType::RawPtr(layoutWrapper));
    // TOP_START + padding offset.
    EXPECT_EQ(visibleDest->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(PADDING_LEFT, PADDING_TOP));
}
} // namespace OHOS::Ace::NG
