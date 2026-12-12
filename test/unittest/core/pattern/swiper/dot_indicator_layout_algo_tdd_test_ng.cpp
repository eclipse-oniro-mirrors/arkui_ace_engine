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
#include "swiper_test_ng.h"

#include "core/components_ng/pattern/swiper_indicator/dot_indicator/dot_indicator_layout_algorithm.h"
#include "core/components_ng/pattern/swiper_indicator/dot_indicator/dot_indicator_modifier.h"
#include "core/components_ng/pattern/swiper_indicator/indicator_common/swiper_indicator_pattern.h"

namespace OHOS::Ace::NG {
namespace {
constexpr float ICON_WIDTH = 10.0f;
constexpr float ICON_HEIGHT = 10.0f;
// Custom icon point centers provided by the dot indicator modifier.
const LinearVector<float> POINT_CENTERS = { 10.0f, 30.0f, 50.0f, 70.0f, 90.0f };
} // namespace

class DotIndicatorLayoutAlgoTddTestNg : public SwiperTestNg {
public:
    RefPtr<DotIndicatorLayoutAlgorithm> CreateAlgorithm()
    {
        auto indicatorPattern = indicatorNode_->GetPattern<SwiperIndicatorPattern>();
        return AceType::DynamicCast<DotIndicatorLayoutAlgorithm>(indicatorPattern->CreateLayoutAlgorithm());
    }

    LayoutWrapperNode CreateLayoutWrapper()
    {
        auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
        return LayoutWrapperNode(indicatorNode_, geometryNode, indicatorNode_->GetLayoutProperty());
    }

    // Enables the custom icon layout on the indicator with the given active icon infos.
    void EnableCustomIconLayout(const std::vector<SwiperIndicatorPattern::ActiveCustomIconInfo>& infos)
    {
        auto indicatorPattern = indicatorNode_->GetPattern<SwiperIndicatorPattern>();
        ASSERT_NE(indicatorPattern, nullptr);
        indicatorPattern->hasCustomDotIndicatorLayout_ = true;
        indicatorPattern->activeCustomIconInfos_ = infos;
        auto modifier = AceType::MakeRefPtr<DotIndicatorModifier>();
        modifier->vectorBlackPointCenterX_->Set(POINT_CENTERS);
        indicatorPattern->dotIndicatorModifier_ = modifier;
    }

    // Appends an icon child wrapper with the given geometry size and returns its node/wrapper.
    std::pair<RefPtr<FrameNode>, RefPtr<LayoutWrapperNode>> AppendIconChild(
        LayoutWrapperNode& wrapper, float width, float height)
    {
        auto iconNode = FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<Pattern>(); });
        auto geo = AceType::MakeRefPtr<GeometryNode>();
        geo->SetFrameSize(SizeF(width, height));
        auto iconWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(iconNode, geo, iconNode->GetLayoutProperty());
        iconWrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(nullptr));
        wrapper.AppendChild(iconWrapper);
        return { iconNode, iconWrapper };
    }
};

/**
 * @tc.name: DotIndicatorCalcFrameSizeConstrain001
 * @tc.desc: CalcIndicatorFrameSize constrains a negative indicator size into the layout
 *           constraint range
 * @tc.type: FUNC
 */
HWTEST_F(DotIndicatorLayoutAlgoTddTestNg, DotIndicatorCalcFrameSizeConstrain001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    CreateSwiperItems(3);
    CreateSwiperDone();
    auto algorithm = CreateAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    algorithm->indicatorWidth_ = -5.0f;
    algorithm->indicatorHeight_ = -5.0f;
    auto wrapper = CreateLayoutWrapper();
    LayoutConstraintF constraint;
    constraint.minSize.SetWidth(50.0f);
    constraint.minSize.SetHeight(40.0f);
    constraint.maxSize.SetWidth(200.0f);
    constraint.maxSize.SetHeight(100.0f);
    wrapper.GetLayoutProperty()->UpdateLayoutConstraint(constraint);

    auto frameSize = algorithm->CalcIndicatorFrameSize(&wrapper, 100.0f, 50.0f);
    // Negative size is clamped to the constraint min size.
    EXPECT_FLOAT_EQ(frameSize.Width(), 50.0f);
    EXPECT_FLOAT_EQ(frameSize.Height(), 40.0f);
}

/**
 * @tc.name: DotIndicatorMeasureCustomIconChildren001
 * @tc.desc: Measure measures the icon children with the indicator frame size when the custom
 *           dot indicator layout is enabled
 * @tc.type: FUNC
 */
HWTEST_F(DotIndicatorLayoutAlgoTddTestNg, DotIndicatorMeasureCustomIconChildren001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    CreateSwiperItems(3);
    CreateSwiperDone();
    auto algorithm = CreateAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    EnableCustomIconLayout({ SwiperIndicatorPattern::ActiveCustomIconInfo { 0, 0, 100 } });
    auto wrapper = CreateLayoutWrapper();
    auto [iconNode, iconWrapper] = AppendIconChild(wrapper, ICON_WIDTH, ICON_HEIGHT);
    ASSERT_NE(iconNode, nullptr);

    algorithm->Measure(&wrapper);
    auto frameSize = wrapper.GetGeometryNode()->GetFrameSize();
    EXPECT_TRUE(frameSize.IsPositive());
    // The child was measured with maxSize equal to the indicator frame size.
    auto childConstraint = iconNode->GetLayoutProperty()->GetLayoutConstraint();
    ASSERT_TRUE(childConstraint.has_value());
    EXPECT_FLOAT_EQ(childConstraint->maxSize.Width(), frameSize.Width());
    EXPECT_FLOAT_EQ(childConstraint->maxSize.Height(), frameSize.Height());
}

/**
 * @tc.name: DotIndicatorLayoutCustomIconHorizontal001
 * @tc.desc: LayoutCustomIconChildren centers each valid icon on its point horizontally and
 *           skips invalid slot indexes and unknown wrapper ids
 * @tc.type: FUNC
 */
HWTEST_F(DotIndicatorLayoutAlgoTddTestNg, DotIndicatorLayoutCustomIconHorizontal001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    CreateSwiperItems(3);
    CreateSwiperDone();
    auto algorithm = CreateAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto wrapper = CreateLayoutWrapper();
    auto [iconNode, iconWrapper] = AppendIconChild(wrapper, ICON_WIDTH, ICON_HEIGHT);
    ASSERT_NE(iconNode, nullptr);
    // Valid slot 0, an invalid negative slot and an unknown wrapper id.
    EnableCustomIconLayout({
        SwiperIndicatorPattern::ActiveCustomIconInfo { 0, 0, iconNode->GetId() },
        SwiperIndicatorPattern::ActiveCustomIconInfo { 1, -1, iconNode->GetId() },
        SwiperIndicatorPattern::ActiveCustomIconInfo { 2, 1, 12345 },
    });
    auto geometryNode = wrapper.GetGeometryNode();
    geometryNode->SetFrameSize(SizeF(120.0f, 30.0f));

    algorithm->Layout(&wrapper);
    // Horizontal: x = centerX - iconWidth/2 = 10 - 5, y = (crossSize - iconHeight)/2 = (30-10)/2.
    EXPECT_EQ(iconWrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(5.0f, 10.0f));
}

/**
 * @tc.name: DotIndicatorLayoutCustomIconVertical001
 * @tc.desc: LayoutCustomIconChildren centers each valid icon on its point vertically
 * @tc.type: FUNC
 */
HWTEST_F(DotIndicatorLayoutAlgoTddTestNg, DotIndicatorLayoutCustomIconVertical001, TestSize.Level1)
{
    SwiperModelNG model = CreateSwiper();
    model.SetDirection(Axis::VERTICAL);
    CreateSwiperItems(3);
    CreateSwiperDone();
    auto algorithm = CreateAlgorithm();
    ASSERT_NE(algorithm, nullptr);
    auto wrapper = CreateLayoutWrapper();
    auto [iconNode, iconWrapper] = AppendIconChild(wrapper, ICON_WIDTH, ICON_HEIGHT);
    ASSERT_NE(iconNode, nullptr);
    EnableCustomIconLayout({ SwiperIndicatorPattern::ActiveCustomIconInfo { 0, 0, iconNode->GetId() } });
    auto geometryNode = wrapper.GetGeometryNode();
    geometryNode->SetFrameSize(SizeF(30.0f, 120.0f));

    algorithm->Layout(&wrapper);
    // Vertical: x = (frameWidth - iconWidth)/2 = (30-10)/2, y = centerY - iconHeight/2 = 10 - 5.
    EXPECT_EQ(iconWrapper->GetGeometryNode()->GetMarginFrameOffset(), OffsetF(10.0f, 5.0f));
}
} // namespace OHOS::Ace::NG
