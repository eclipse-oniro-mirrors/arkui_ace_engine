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

#include <cstdint>
#include <string>

#include "gtest/gtest.h"
#define private public
#define protected public

#include "base/memory/ace_type.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/base/inspector_filter.h"
#include "core/gestures/gesture_event.h"
#include "core/components_ng/pattern/rating/rating_model_ng.h"
#include "core/components_ng/pattern/rating/rating_pattern.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components/rating/rating_theme.h"
#include "core/components/theme/icon_theme.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/components_ng/manager/focus/focus_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr double COV_SCORE = 3.0;
constexpr int32_t COV_STARS = 5;
constexpr double COV_STEP = 0.5;
const std::string COV_FG = "fg.png";
const std::string COV_SEC = "sec.png";
const std::string COV_BG = "bg.png";
constexpr int32_t COV_API_TARGET_VERSION = 12;
} // namespace

class RatingPatternCovTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == RatingTheme::TypeId()) {
                return AceType::MakeRefPtr<RatingTheme>();
            } else if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            }
            return nullptr;
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == RatingTheme::TypeId()) {
                return AceType::MakeRefPtr<RatingTheme>();
            } else if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            }
            return nullptr;
        });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        MockContainer::SetUp();
        MockContainer::Current()->SetApiTargetVersion(COV_API_TARGET_VERSION);
    }
    static void TearDownTestCase()
    {
        MockContainer::Current()->SetApiTargetVersion(0);
        MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: RatingPatternDumpInfo001
 * @tc.desc: Cover DumpInfo Has* TRUE branches (L1169-1193) by setting all rating properties.
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternDumpInfo001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    rating.SetRatingScore(COV_SCORE);
    rating.SetStepSize(COV_STEP);
    rating.SetStars(COV_STARS);
    rating.SetIndicator(true);
    rating.SetForegroundSrc(COV_FG, false, nullptr);
    rating.SetSecondarySrc(COV_SEC, false, nullptr);
    rating.SetBackgroundSrc(COV_BG, false, nullptr);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);

    // DumpInfo walks all Has* checks; with every property set, all TRUE branches are taken.
    ratingPattern->DumpInfo();

    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    EXPECT_TRUE(layoutProp->HasIndicator());
    EXPECT_TRUE(layoutProp->HasStars());
    EXPECT_TRUE(layoutProp->HasForegroundImageSourceInfo());
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    EXPECT_TRUE(renderProp->HasRatingScore());
    EXPECT_TRUE(renderProp->HasStepSize());
}

/**
 * @tc.name: RatingPatternDumpInfo002
 * @tc.desc: Cover DumpInfo Has* FALSE branches (L1169-1193) via minimal Create (no Stars/StepSize/Src).
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternDumpInfo002, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);   // only sets RatingScore + Indicator; Stars/StepSize/Src NOT set
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    // DumpInfo walks Has* checks; unset properties take the FALSE branch.
    ratingPattern->DumpInfo();
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    EXPECT_FALSE(layoutProp->HasStars());
    EXPECT_FALSE(layoutProp->HasForegroundImageSourceInfo());
}

/**
 * @tc.name: RatingPatternInitEvent001
 * @tc.desc: Cover InitEvent L1063 (!isIndicator) both directions via indicator true/false.
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternInitEvent001, TestSize.Level1)
{
    // indicator=false -> IsIndicator()=false -> L1063 true (init touch/pan/click).
    RatingModelNG r1;
    r1.Create(COV_SCORE, false);
    auto fn1 = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(fn1, nullptr);
    fn1->GetPattern<RatingPattern>()->InitEvent();
    // indicator=true -> L1063 false (skip touch/pan/click init).
    RatingModelNG r2;
    r2.Create(COV_SCORE, true);
    auto fn2 = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(fn2, nullptr);
    fn2->GetPattern<RatingPattern>()->InitEvent();
}

/**
 * @tc.name: RatingPatternRecalcScore001
 * @tc.desc: Cover RecalculatedRatingScoreBasedOnEventPoint L388 (isDrag) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternRecalcScore001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    rating.SetStars(COV_STARS);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    // Set content so RecalculatedRatingScoreBasedOnEventPoint's laid-out guards pass.
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 20.0f));
    ratingPattern->RecalculatedRatingScoreBasedOnEventPoint(50.0, true);   // L388 true (isDrag)
    ratingPattern->RecalculatedRatingScoreBasedOnEventPoint(50.0, false);  // L388 false
}

/**
 * @tc.name: RatingPatternFireBuilder001
 * @tc.desc: Cover FireBuilder L1204 (!makeFunc_.has_value()) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternFireBuilder001, TestSize.Level1)
{
    // makeFunc_ not set (default) -> L1204 true (remove contentModifierNode_, return).
    RatingModelNG r1;
    r1.Create(COV_SCORE, false);
    auto fn1 = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(fn1, nullptr);
    auto p1 = fn1->GetPattern<RatingPattern>();
    ASSERT_NE(p1, nullptr);
    p1->makeFunc_.reset();   // ensure not set
    p1->FireBuilder();       // L1204 true

    // makeFunc_ set -> L1204 false -> BuildContentModifierNode.
    RatingModelNG r2;
    r2.Create(COV_SCORE, false);
    auto fn2 = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(fn2, nullptr);
    auto p2 = fn2->GetPattern<RatingPattern>();
    ASSERT_NE(p2, nullptr);
    p2->SetBuilderFunc([](const RatingConfiguration&) -> RefPtr<FrameNode> {
        return nullptr;
    });   // set a builder function
    p2->FireBuilder();         // L1204 false
}

/**
 * @tc.name: RatingPatternHandleEnabled001
 * @tc.desc: Cover HandleEnabled L1077 (UseContentModifier) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternHandleEnabled001, TestSize.Level1)
{
    // No makeFunc_ -> UseContentModifier() false -> L1077 false (proceed).
    RatingModelNG r1;
    r1.Create(COV_SCORE, false);
    auto fn1 = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(fn1, nullptr);
    fn1->GetPattern<RatingPattern>()->HandleEnabled();   // L1077 false
    // With makeFunc_ -> UseContentModifier() true -> L1077 true (return).
    RatingModelNG r2;
    r2.Create(COV_SCORE, false);
    auto fn2 = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(fn2, nullptr);
    auto p2 = fn2->GetPattern<RatingPattern>();
    p2->SetBuilderFunc([](const RatingConfiguration&) -> RefPtr<FrameNode> { return nullptr; });
    p2->HandleEnabled();   // L1077 true
}

/**
 * @tc.name: RatingPatternGetInnerFocusPaintRect001
 * @tc.desc: Cover GetInnerFocusPaintRect L561/566 (padding/border) via setting padding+border.
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternGetInnerFocusPaintRect001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    rating.SetStars(COV_STARS);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    // Set padding + border so L561 (padding) + L566 (border) TRUE branches are taken.
    PaddingProperty padding;
    padding.left = CalcLength(5.0_vp);
    padding.top = CalcLength(3.0_vp);
    layoutProp->UpdatePadding(padding);
    BorderWidthProperty border;
    border.leftDimen = Dimension(2.0);
    border.topDimen = Dimension(1.0);
    layoutProp->UpdateBorderWidth(border);
    // Set content on geometry node so GetInnerFocusPaintRect's CHECK_NULL_VOID(content) passes.
    frameNode->GetGeometryNode()->SetContentSize(SizeF(100.0f, 20.0f));
    RoundRect paintRect;
    ratingPattern->GetInnerFocusPaintRect(paintRect);
}

/**
 * @tc.name: RatingPatternHandleClick001
 * @tc.desc: Cover HandleClick L530 (Negative(eventPointX)) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternHandleClick001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    rating.SetStars(COV_STARS);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    // Negative x -> L530 true (return).
    GestureEvent negInfo;
    negInfo.SetLocalLocation(Offset(-10.0, 0.0));
    ratingPattern->HandleClick(negInfo);
    // Positive x -> L530 false (proceed).
    GestureEvent posInfo;
    posInfo.SetLocalLocation(Offset(50.0, 0.0));
    ratingPattern->HandleClick(posInfo);
}

/**
 * @tc.name: RatingPatternFireChangeEvent001
 * @tc.desc: Cover FireChangeEvent L437 (inspectorId.empty()).
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternFireChangeEvent001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<RatingPattern>()->FireChangeEvent();  // L437 (inspectorId empty by default)
}

/**
 * @tc.name: RatingPatternConstrainsScore001
 * @tc.desc: Cover ConstrainsRatingScore L310 (HasStars && GetStars()<=0) via SetStars(0).
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternConstrainsScore001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    rating.SetStars(0);   // Stars<=0 -> L310 true
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    ratingPattern->ConstrainsRatingScore(layoutProp);  // L310 true
}

/**
 * @tc.name: RatingModelNgSetSrcNullResObj002
 * @tc.desc: Cover SetSecondarySrc/SetBackgroundSrc null-resObj branches (L157/L175).
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingModelNgSetSrcNullResObj002, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    rating.SetSecondarySrc("sec.png", false, nullptr);
    rating.SetBackgroundSrc("bg.png", false, nullptr);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    EXPECT_TRUE(layoutProp->HasSecondaryImageSourceInfo());
    EXPECT_TRUE(layoutProp->HasBackgroundImageSourceInfo());
}

/**
 * @tc.name: RatingModelNgSetRatingScoreStatic002
 * @tc.desc: Cover SetRatingScoreStatic L94 (HasRatingScore && !NearEqual) via CreateRating.
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingModelNgSetRatingScoreStatic002, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    RatingModelNG::SetRatingScoreStatic(5.0);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(paintProp, nullptr);
    EXPECT_DOUBLE_EQ(paintProp->GetRatingScore().value_or(-1.0), 5.0);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: RatingPatternSetRatingScoreDisabled001
 * @tc.desc: Cover SetRatingScore L771 (!enabled) via eventHub SetEnabled(false).
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternSetRatingScoreDisabled001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    frameNode->GetPattern<RatingPattern>()->SetRatingScore(5.0);
}

/**
 * @tc.name: RatingPatternFireBuilder002
 * @tc.desc: Cover FireBuilder L1211/L1219 (contentModifierNode_==node / ratingModifier_).
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternFireBuilder002, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(p, nullptr);
    // Set makeFunc_ + contentModifierNode_==node -> L1211 true (return)
    p->contentModifierNode_ = frameNode;
    p->SetBuilderFunc([](const RatingConfiguration&) -> RefPtr<FrameNode> { return nullptr; });
    p->FireBuilder();
    // Clear contentModifierNode_ -> L1211 false, L1219 ratingModifier_ check
    p->contentModifierNode_ = nullptr;
    p->FireBuilder();
}

/**
 * @tc.name: RatingPatternConstrainsScore002
 * @tc.desc: Cover ConstrainsRatingScore L315 (HasRatingScore false) via no score set.
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternConstrainsScore002, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(0.0, false);  // score=0, may not set HasRatingScore
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto p = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(p, nullptr);
    auto lp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(lp, nullptr);
    p->ConstrainsRatingScore(lp);
}

/**
 * @tc.name: RatingPatternToJsonValue001
 * @tc.desc: Cover ToJsonValue L1101 (filter.IsFastFilter).
 * @tc.type: FUNC
 */
HWTEST_F(RatingPatternCovTest, RatingPatternToJsonValue001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create(COV_SCORE, false);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto json = std::make_unique<JsonValue>();
    InspectorFilter filter;
    frameNode->GetPattern<RatingPattern>()->ToJsonValue(json, filter);
}
} // namespace OHOS::Ace::NG
