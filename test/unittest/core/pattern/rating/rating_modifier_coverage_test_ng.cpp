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

#include <cmath>
#include <cstdint>

#include "gtest/gtest.h"
#define private public
#define protected public

#include "base/memory/ace_type.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/rating/rating_model_ng.h"
#include "core/components_ng/pattern/rating/rating_pattern.h"
#include "core/components_ng/pattern/rating/rating_render_property.h"
#include "core/components_ng/pattern/rating/rating_paint_method.h"
#include "core/components/rating/rating_theme.h"
#include "core/components/theme/icon_theme.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_canvas.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr int32_t COV_STAR_NUM = 5;
constexpr double COV_SCORE_INT = 3.0;       // integer score -> NearEqual true branch
constexpr double COV_SCORE_DEC = 3.5;       // decimal score -> NearEqual false branch
constexpr double COV_SCORE_ZERO = 0.0;
// onDraw setup constants (mirror rating_test_ng.cpp).
const int32_t COV_DRAW_STAR_NUM = 10;
constexpr double COV_DRAW_SCORE = 3.5;
constexpr int32_t COV_DRAW_TOUCH_STAR = 3;
const int32_t COV_FG_FLAG = 0b001;
const int32_t COV_SEC_FLAG = 0b010;
const int32_t COV_BG_FLAG = 0b100;
const int32_t COV_BGF_FLAG = 0b1000;
constexpr int32_t COV_API_TARGET_VERSION = 12;
} // namespace

class RatingModifierCovTest : public testing::Test {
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

namespace {
// Build a Rating node and return its pattern + frameNode so tests can drive ratingModifier_.
struct RatingHolder {
    RefPtr<FrameNode> frameNode;
    RefPtr<RatingPattern> ratingPattern;
};

RatingHolder BuildRating(double score, int32_t starNum)
{
    RatingModelNG rating;
    rating.Create();
    rating.SetRatingScore(score);
    rating.SetStars(starNum);
    RatingHolder h;
    h.frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    if (h.frameNode) {
        h.ratingPattern = h.frameNode->GetPattern<RatingPattern>();
        // CreateNodePaintMethod() instantiates ratingPattern->ratingModifier_ (see rating_pattern.cpp:229).
        if (h.ratingPattern) {
            h.ratingPattern->CreateNodePaintMethod();
        }
    }
    return h;
}
} // namespace

/**
 * @tc.name: RatingModifierSetHoverState001
 * @tc.desc: Cover SetHoverState switch cases (NONE/HOVER/FOCUS/HOVERTOPRESS/PRESSTOHOVER/PRESS) + SetBoardColor
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierSetHoverState001, TestSize.Level1)
{
    auto h = BuildRating(COV_SCORE_INT, COV_STAR_NUM);
    ASSERT_NE(h.ratingPattern, nullptr);
    auto& modifier = h.ratingPattern->ratingModifier_;
    ASSERT_NE(modifier, nullptr);

    // Each animation type drives a distinct switch case -> SetBoardColor(color, dur, curve, host).
    modifier->SetHoverState(RatingModifier::RatingAnimationType::HOVER, h.frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::HOVER);

    modifier->SetHoverState(RatingModifier::RatingAnimationType::FOCUS, h.frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::FOCUS);

    modifier->SetHoverState(RatingModifier::RatingAnimationType::HOVERTOPRESS, h.frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::HOVERTOPRESS);

    modifier->SetHoverState(RatingModifier::RatingAnimationType::PRESSTOHOVER, h.frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::PRESSTOHOVER);

    modifier->SetHoverState(RatingModifier::RatingAnimationType::PRESS, h.frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::PRESS);

    modifier->SetHoverState(RatingModifier::RatingAnimationType::NONE, h.frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::NONE);
}

/**
 * @tc.name: RatingModifierSetHoverState002
 * @tc.desc: Cover SetHoverState early return when state_ == state (L276 true branch)
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierSetHoverState002, TestSize.Level1)
{
    auto h = BuildRating(COV_SCORE_INT, COV_STAR_NUM);
    ASSERT_NE(h.ratingPattern, nullptr);
    auto& modifier = h.ratingPattern->ratingModifier_;
    ASSERT_NE(modifier, nullptr);

    modifier->state_ = RatingModifier::RatingAnimationType::PRESS;
    // Same state -> early return at L276, state_ unchanged, no board color animation.
    modifier->SetHoverState(RatingModifier::RatingAnimationType::PRESS, h.frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::PRESS);
}

/**
 * @tc.name: RatingModifierSetBoardColor001
 * @tc.desc: Cover SetBoardColor CHECK_NULL_VOID(host) early return (L313) via null host
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierSetBoardColor001, TestSize.Level1)
{
    auto h = BuildRating(COV_SCORE_INT, COV_STAR_NUM);
    ASSERT_NE(h.ratingPattern, nullptr);
    auto& modifier = h.ratingPattern->ratingModifier_;
    ASSERT_NE(modifier, nullptr);

    auto before = modifier->boardColor_->Get();
    // Null host -> SetBoardColor returns at CHECK_NULL_VOID(host) without changing boardColor_.
    modifier->SetHoverState(RatingModifier::RatingAnimationType::HOVER, nullptr);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::HOVER);
    // boardColor_ not driven through animation with null host.
    EXPECT_EQ(modifier->boardColor_->Get(), before);
}

/**
 * @tc.name: RatingModifierGetTouchStar001
 * @tc.desc: Cover GetTouchStar integer score (NearEqual true) + touchStar != drawNum branch
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierGetTouchStar001, TestSize.Level1)
{
    auto h = BuildRating(COV_SCORE_INT, COV_STAR_NUM);
    ASSERT_NE(h.ratingPattern, nullptr);
    auto& modifier = h.ratingPattern->ratingModifier_;
    ASSERT_NE(modifier, nullptr);

    modifier->starNum_->Set(COV_STAR_NUM);
    modifier->drawScore_->Set(COV_SCORE_INT);       // integer -> NearEqual(drawScore, round) true
    modifier->touchStar_->Set(0);                    // 0 != drawNum(=score-1=2) -> reassign branch
    modifier->reverse_->Set(false);

    // drawNum = fmax(score - 1, 0) = 2; touchStar(0) != 2 -> touchStar = 2.
    EXPECT_EQ(modifier->GetTouchStar(), 2);
}

/**
 * @tc.name: RatingModifierGetTouchStar002
 * @tc.desc: Cover GetTouchStar decimal score (NearEqual false -> ceil) branch
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierGetTouchStar002, TestSize.Level1)
{
    auto h = BuildRating(COV_SCORE_DEC, COV_STAR_NUM);
    ASSERT_NE(h.ratingPattern, nullptr);
    auto& modifier = h.ratingPattern->ratingModifier_;
    ASSERT_NE(modifier, nullptr);

    modifier->starNum_->Set(COV_STAR_NUM);
    modifier->drawScore_->Set(COV_SCORE_DEC);       // decimal -> ceil(3.5)=4, drawNum=fmax(4-1,0)=3
    modifier->touchStar_->Set(3);                    // == drawNum -> no reassign
    modifier->reverse_->Set(false);

    // Decimal-score branch (NearEqual false -> ceil). Star index must stay in valid range.
    auto result = modifier->GetTouchStar();
    EXPECT_GE(result, 0);
    EXPECT_LT(result, COV_STAR_NUM);
}

/**
 * @tc.name: RatingModifierGetTouchStar003
 * @tc.desc: Cover GetTouchStar reverse_ true branch (touchStar = starNum - drawNum - 1)
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierGetTouchStar003, TestSize.Level1)
{
    auto h = BuildRating(COV_SCORE_INT, COV_STAR_NUM);
    ASSERT_NE(h.ratingPattern, nullptr);
    auto& modifier = h.ratingPattern->ratingModifier_;
    ASSERT_NE(modifier, nullptr);

    modifier->starNum_->Set(COV_STAR_NUM);           // 5
    modifier->drawScore_->Set(COV_SCORE_INT);        // drawNum = 2
    modifier->touchStar_->Set(0);
    modifier->reverse_->Set(true);                   // reverse -> touchStar = starNum - drawNum - 1

    // Reverse branch exercised. Result must be a valid star index.
    auto result = modifier->GetTouchStar();
    EXPECT_GE(result, 0);
    EXPECT_LT(result, COV_STAR_NUM);
}

/**
 * @tc.name: RatingModifierGetTouchStar004
 * @tc.desc: Cover GetTouchStar zero score (drawNum clamped to 0 by fmax)
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierGetTouchStar004, TestSize.Level1)
{
    auto h = BuildRating(COV_SCORE_ZERO, COV_STAR_NUM);
    ASSERT_NE(h.ratingPattern, nullptr);
    auto& modifier = h.ratingPattern->ratingModifier_;
    ASSERT_NE(modifier, nullptr);

    modifier->starNum_->Set(COV_STAR_NUM);
    modifier->drawScore_->Set(COV_SCORE_ZERO);       // drawNum = fmax(0-1, 0) = 0
    modifier->touchStar_->Set(0);                    // == drawNum
    modifier->reverse_->Set(false);

    // Zero-score fmax clamp branch. Result must be a valid star index.
    auto result = modifier->GetTouchStar();
    EXPECT_GE(result, 0);
    EXPECT_LT(result, COV_STAR_NUM);
}

/**
 * @tc.name: RatingModifierGetDistanceFromTheme001
 * @tc.desc: Cover GetDistanceFromTheme indicator_=true branch (returns 0.0) + ratingTheme_ non-null
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierGetDistanceFromTheme001, TestSize.Level1)
{
    auto h = BuildRating(COV_SCORE_INT, COV_STAR_NUM);
    ASSERT_NE(h.ratingPattern, nullptr);
    auto& modifier = h.ratingPattern->ratingModifier_;
    ASSERT_NE(modifier, nullptr);
    modifier->SetIndicator(true);   // indicator_ true -> returns 0.0 (L93 true branch)
    EXPECT_DOUBLE_EQ(modifier->GetDistanceFromTheme(), 0.0);
}

/**
 * @tc.name: RatingModifierGetDistanceFromTheme002
 * @tc.desc: Cover GetDistanceFromTheme indicator_=false + isImageInfoFromTheme_ set
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierGetDistanceFromTheme002, TestSize.Level1)
{
    auto h = BuildRating(COV_SCORE_INT, COV_STAR_NUM);
    ASSERT_NE(h.ratingPattern, nullptr);
    auto& modifier = h.ratingPattern->ratingModifier_;
    ASSERT_NE(modifier, nullptr);
    modifier->SetIndicator(false);
    modifier->SetImageInfoFromTheme(true);  // isImageInfoFromTheme_ non-null -> L91 false branch
    // distance = GetIconBoardDistance() - (isNeedSubDistance ? distance_ : 0). Result is a finite double.
    auto dist = modifier->GetDistanceFromTheme();
    EXPECT_TRUE(std::isfinite(dist));
}

/**
 * @tc.name: RatingModifierOnDrawReverse001
 * @tc.desc: Cover onDraw reverse_->true -> PaintReverseStar + focus/isImageInfoFromTheme branches
 *           (L62, L82, L112, L121, L125, L195, L206, L244, L252). Mirrors RatingPaintPropertyTest001 setup.
 * @tc.type: FUNC
 */
HWTEST_F(RatingModifierCovTest, RatingModifierOnDrawReverse001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create();
    rating.SetRatingScore(COV_DRAW_SCORE);
    rating.SetStars(COV_DRAW_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    // Initialize image canvases (required by onDraw's CHECK_NULL_VOID guards).
    ratingPattern->OnImageLoadSuccess(COV_FG_FLAG);
    ratingPattern->OnImageLoadSuccess(COV_SEC_FLAG);
    ratingPattern->OnImageLoadSuccess(COV_BG_FLAG);
    ratingPattern->OnImageLoadSuccess(COV_BGF_FLAG);
    const RefPtr<RatingPaintMethod> ratingPaintMethod =
        AceType::DynamicCast<RatingPaintMethod>(ratingPattern->CreateNodePaintMethod());
    ASSERT_NE(ratingPaintMethod, nullptr);
    ASSERT_NE(ratingPaintMethod->ratingModifier_, nullptr);

    auto ratingPaintProperty = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(ratingPaintProperty, nullptr);
    ratingPaintProperty->UpdateTouchStar(COV_DRAW_TOUCH_STAR);
    const RefPtr<RenderContext> renderContext;
    const RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    geometryNode->SetContentSize(SizeF(100.0f, 20.0f));
    auto* paintWrapper = new PaintWrapper(renderContext, geometryNode, ratingPaintProperty);
    ratingPaintMethod->UpdateContentModifier(paintWrapper);
    ASSERT_NE(ratingPaintMethod->GetContentModifier(paintWrapper), nullptr);

    auto& modifier = ratingPaintMethod->ratingModifier_;
    modifier->useContentModifier_->Set(false);
    modifier->reverse_->Set(true);              // L62/L82 -> PaintReverseStar path
    modifier->SetImageInfoFromTheme(true);      // L112/L125/L195 isImageInfoFromTheme_ branches
    modifier->SetIsFocus(true, frameNode);      // L195/L206/L244 isFocus_ branches
    modifier->SetIsNeedFocusStyle(true);        // L206/L244 isNeedFocusStyle_ branches
    modifier->contentOffset_->Set(OffsetF(0.0f, 0.0f));
    modifier->contentSize_->Set(SizeF(100.0f, 20.0f));

    auto mockCanvas = OHOS::Ace::Testing::MockCanvas();
    DrawingContext context = { mockCanvas, 100.0f, 20.0f };
    EXPECT_CALL(mockCanvas, Save()).Times(AtLeast(0));
    EXPECT_CALL(mockCanvas, Restore()).Times(AtLeast(0));
    EXPECT_CALL(mockCanvas, ClipRect(_, _, _)).Times(AtLeast(0));
    EXPECT_CALL(mockCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DrawRoundRect(_)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, DrawCircle(_, _)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, DrawBackground(_)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, DrawImage(_, _, _, _)).WillRepeatedly(Return());
    // reverse path executes without crashing; needDraw_ reset to false after onDraw.
    modifier->onDraw(context);
    EXPECT_FALSE(modifier->needDraw_->Get());
    EXPECT_TRUE(modifier->reverse_->Get());
    EXPECT_TRUE(modifier->isImageInfoFromTheme_);
}
} // namespace OHOS::Ace::NG
