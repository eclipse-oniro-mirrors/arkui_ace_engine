/*
 * Copyright (c) 2022-2025 Huawei Device Co., Ltd.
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
#include <string>

#include "gtest/gtest.h"
#define private public
#define protected public
#include "base/geometry/offset.h"
#include "base/memory/ace_type.h"
#include "core/components/rating/rating_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/rating/rating_layout_property.h"
#include "core/components_ng/pattern/rating/rating_model_ng.h"
#include "core/components_ng/pattern/rating/rating_paint_method.h"
#include "core/components_ng/pattern/rating/rating_pattern.h"
#include "core/components_ng/pattern/rating/rating_render_property.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/components_ng/render/mock_canvas_image.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "test/mock/frameworks/core/rosen/testing_canvas.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/image/image_source_info.h"
#include "core/pipeline/base/constants.h"
#include "core/pipeline_ng/pipeline_context.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "core/components_ng/pattern/root/root_pattern.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const InspectorFilter filter;
const bool RATING_INDICATOR = true;
const bool RATING_INDICATOR_FALSE = false;
const int32_t DEFAULT_STAR_NUM = 5;
const int32_t RATING_STAR_NUM = 10;
constexpr double RATING_SCORE = 3.0;
constexpr double RATING_LAST_SCORE = 5.0;
const std::string RATING_SCORE_STRING = "";
constexpr double RATING_SCORE_2 = -2;
constexpr double RATING_SCORE_3 = 3.5;
constexpr double RATING_SCORE_4 = 3.0;
constexpr double RATING_SCORE_5 = 1.0;
constexpr int32_t RATING_STAR_NUM_1 = -1;
const std::string RATING_BACKGROUND_URL = "common/img1.png";
const std::string RATING_FOREGROUND_URL = "common/img2.png";
const std::string RATING_SECONDARY_URL = "common/img3.png";
const std::string RATING_SVG_URL = "common/img4.svg";
constexpr double DEFAULT_RATING_SCORE = 0.0;
constexpr double DEFAULT_STEP_SIZE = 0.5;
constexpr double RATING_STEP_SIZE = 0.7;
constexpr double RATING_STEP_SIZE_2 = DEFAULT_STAR_NUM + DEFAULT_STAR_NUM;
constexpr int32_t RATING_TOUCH_STAR = 3;
constexpr int32_t RATING_SAVE_TIMES = 3;
constexpr int32_t RATING_CLIP_CLIP_RECT_TIMES = 2;
constexpr int32_t RATING_RESTORE_TIMES = 3;
constexpr int32_t RATING_INVALID_TOUCH_STAR = -1;
constexpr int32_t RATING_INVALID_TOUCH_STAR_2 = 11;
constexpr int32_t RATING_RESTORE_TIMES_1 = 1;
constexpr int32_t RATING_SAVE_TIMES_1 = 1;
constexpr int32_t RATING_CLIP_CLIP_RECT_TIMES_1 = 1;
const float FRAME_WIDTH = 400.0f;
const float FRAME_HEIGHT = 400.0f;
const float CONTAINER_WIDTH = 300.0f;
const float CONTAINER_HEIGHT = 300.0f;
const SizeF CONTAINER_SIZE(CONTAINER_WIDTH, CONTAINER_HEIGHT);
const float INVALID_CONTAINER_WIDTH = -300.0f;
const float INVALID_CONTAINER_HEIGHT = -300.0f;
const SizeF INVALID_CONTAINER_SIZE(INVALID_CONTAINER_WIDTH, INVALID_CONTAINER_HEIGHT);
const SizeF ZERO_CONTAINER_SIZE(DEFAULT_RATING_SCORE, DEFAULT_RATING_SCORE);
const std::string RESOURCE_URL = "resource:///ohos_test_image.svg";
const std::string IMAGE_SOURCE_INFO_STRING = "empty source";
const int32_t RATING_FOREGROUND_FLAG = 0b001;
const int32_t RATING_SECONDARY_FLAG = 0b010;
const int32_t RATING_BACKGROUND_FLAG = 0b100;
const int32_t RATING_BACKGROUNDFOCUS_FLAG = 0b1000;
const int32_t INVALID_IMAGE_FLAG = 0b111;
const std::string RATING_IMAGE_LOAD_FAILED = "ImageDataFailed";
const std::string RATING_IMAGE_LOAD_SUCCESS = "ImageDataSuccess";
constexpr int32_t RATING_IMAGE_SUCCESS_CODE = 0b111;
constexpr int32_t RATING_IMAGE_SUCCESS_FOCUS_CODE = 0b1111;
const std::string RATING_FOREGROUND_IMAGE_KEY = "foregroundImageSourceInfo";
const std::string RATING_SECONDARY_IMAGE_KEY = "secondaryImageSourceInfo";
const std::string RATING_BACKGROUND_IMAGE_KEY = "backgroundImageSourceInfo";
const std::string TEST_RESULT_FIRST = "test_ok_1";
const std::string TEST_RESULT_SECOND = "test_ok_2";
const std::string TEST_RESULT_THIRD = "test_ok_3";
const std::string TEST_RESULT_FORTH = "test_ok_4";
const SizeF TEST_SIZE_0 = SizeF(0.0f, 0.0f);
const SizeF TEST_SIZE_200 = SizeF(200.0f, 200.0f);
const SizeF TEST_SIZE_100 = SizeF(100.0f, 100.0f);
const SizeF TEST_SIZE_10 = SizeF(10.0f, 10.0f);
} // namespace

class RatingTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
};

void RatingTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
        if (type == RatingTheme::TypeId()) {
            return AceType::MakeRefPtr<RatingTheme>();
        } else if (type == IconTheme::TypeId()) {
            return AceType::MakeRefPtr<IconTheme>();
        } else {
            return nullptr;
        }
    });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
        if (type == RatingTheme::TypeId()) {
            return AceType::MakeRefPtr<RatingTheme>();
        } else if (type == IconTheme::TypeId()) {
            return AceType::MakeRefPtr<IconTheme>();
        } else {
            return nullptr;
        }
    });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void RatingTestNg::TearDownTestCase()
{
    MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
    MockPipelineContext::TearDown();
}

/**
 * @tc.name: RatingCreateTest001
 * @tc.desc: Create Rating.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingCreateTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Rating via RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    /**
     * @tc.steps: step2. Finish ViewStackProcessor and get FrameNode.
     * @tc.expected: FrameNode is not null and tag is RATING_ETS_TAG.
     */
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
}

/**
 * @tc.name: RatingLayoutPropertyTest003
 * @tc.desc: Test setting indicator, starStyle and starNum.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingLayoutPropertyTest003, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR);
    rating.SetStars(RATING_STAR_NUM);
    rating.SetBackgroundSrc(RATING_BACKGROUND_URL);
    rating.SetForegroundSrc(RATING_FOREGROUND_URL);
    rating.SetSecondarySrc(RATING_SECONDARY_URL);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);
    // Test indicator value.
    EXPECT_EQ(ratingLayoutProperty->GetIndicator().value_or(false), RATING_INDICATOR);
    // Test starNum value.
    EXPECT_EQ(ratingLayoutProperty->GetStars().value_or(5), RATING_STAR_NUM);
    // Test starStyle value.
    EXPECT_EQ(ratingLayoutProperty->GetForegroundImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(),
        RATING_FOREGROUND_URL);
    EXPECT_EQ(ratingLayoutProperty->GetSecondaryImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(),
        RATING_SECONDARY_URL);
    EXPECT_EQ(ratingLayoutProperty->GetBackgroundImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(),
        RATING_BACKGROUND_URL);
}

/**
 * @tc.name: RatingRenderPropertyTest004
 * @tc.desc: Test rating ratingScore and stepSize default value.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingRenderPropertyTest004, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingRenderProperty = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(ratingRenderProperty, nullptr);

    // Test ratingScore and stepSize default value.
    EXPECT_EQ(ratingRenderProperty->GetRatingScore().value_or(DEFAULT_RATING_SCORE), DEFAULT_RATING_SCORE);
    EXPECT_EQ(ratingRenderProperty->GetStepSize().value_or(DEFAULT_STEP_SIZE), DEFAULT_STEP_SIZE);
}

/**
 * @tc.name: RatingRenderPropertyTest005
 * @tc.desc: Test setting rating ratingScore(drawScore) and stepSize.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingRenderPropertyTest005, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create();
    rating.SetStepSize(RATING_STEP_SIZE);
    rating.SetRatingScore(RATING_SCORE);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingRenderProperty = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(ratingRenderProperty, nullptr);

    // Test ratingScore and stepSize value.
    EXPECT_EQ(ratingRenderProperty->GetStepSize().value_or(0.0), RATING_STEP_SIZE);
    EXPECT_EQ(ratingRenderProperty->GetRatingScore().value_or(DEFAULT_RATING_SCORE), RATING_SCORE);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: RatingConstrainsPropertyTest006
 * @tc.desc: Test setting out-of-bounds ratingScore and starNum values.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingConstrainsPropertyTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Rating with its the ratingScore and starNums are both negative.
     * @tc.expected: Constrain them with the values defined in theme.
     */
    auto ratingTheme = AceType::MakeRefPtr<RatingTheme>();
    ratingTheme->starNum_ = DEFAULT_STAR_NUM;
    ratingTheme->ratingScore_ = DEFAULT_RATING_SCORE;
    ratingTheme->stepSize_ = DEFAULT_STEP_SIZE;
    RatingModelNG rating;
    rating.Create();
    rating.SetRatingScore(RATING_SCORE_2);
    rating.SetStars(RATING_STAR_NUM_1);
    rating.SetStepSize(RATING_STEP_SIZE_2);

    /**
     * @tc.steps: step2. Set Rating OnChange Event.
     * @tc.expected: Fire onChange Event when ratingScore has been changed.
     */
    std::string unknownRatingScore;
    auto onChange = [&unknownRatingScore](const std::string& ratingScore) { unknownRatingScore = ratingScore; };
    rating.SetOnChange(onChange);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingRenderProperty = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(ratingRenderProperty, nullptr);
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. Update ratingScore and invoke ConstrainsRatingScore function.
     * @tc.expected: onChange Event will be fired, and unknownRatingScore will be assigned the correct value when it is
     * initialized for the first time.
     */
    EXPECT_EQ(ratingLayoutProperty->GetStars().value_or(DEFAULT_STAR_NUM), RATING_STAR_NUM_1);
    EXPECT_EQ(ratingRenderProperty->GetRatingScore().value_or(DEFAULT_RATING_SCORE), RATING_SCORE_2);
    EXPECT_EQ(ratingRenderProperty->GetStepSize().value_or(DEFAULT_STEP_SIZE), RATING_STEP_SIZE_2);
    ratingLayoutProperty->UpdateStars(DEFAULT_STAR_NUM);
    ratingRenderProperty->UpdateRatingScore(RATING_SCORE);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);

    /**
     * @tc.steps: step4. Invoke ConstrainsRatingScore when the score has not changed compared with the last time.
     * @tc.expected: onChange Event will not be fired.
     */
    ratingPattern->lastRatingScore_ = RATING_SCORE;
    ratingPattern->ConstrainsRatingScore(ratingLayoutProperty);
    EXPECT_TRUE(unknownRatingScore.empty());

    /**
     * @tc.steps: step5. Invoke ConstrainsRatingScore when the score has changed compared with the last time and it is
     * not the first time initialized.
     * @tc.expected: onChange Event will be fired.
     */
    ratingPattern->lastRatingScore_ = RATING_LAST_SCORE;
    ratingPattern->ConstrainsRatingScore(ratingLayoutProperty);
    EXPECT_EQ(unknownRatingScore, RATING_SCORE_STRING);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: RatingPatternGetImageSourceFromThemeTest007
 * @tc.desc: success and fail callback functions.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternGetImageSourceFromThemeTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetBackgroundSrc(RATING_BACKGROUND_URL);
    rating.SetForegroundSrc(RATING_FOREGROUND_URL);
    rating.SetSecondarySrc(RATING_SECONDARY_URL);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);

    /**
     * @tc.steps: step2. Invoke CheckImageInfoHasChangedOrNot.
     */
    std::string lifeCycleTags[] = { RATING_IMAGE_LOAD_FAILED, RATING_IMAGE_LOAD_SUCCESS };
    for (std::string tag : lifeCycleTags) {
        ratingPattern->CheckImageInfoHasChangedOrNot(
            RATING_FOREGROUND_FLAG, ImageSourceInfo(RATING_FOREGROUND_URL), tag);
        ratingPattern->CheckImageInfoHasChangedOrNot(RATING_SECONDARY_FLAG, ImageSourceInfo(RATING_SECONDARY_URL), tag);
        ratingPattern->CheckImageInfoHasChangedOrNot(
            RATING_BACKGROUND_FLAG, ImageSourceInfo(RATING_BACKGROUND_URL), tag);
        /**
         * @tc.cases: case. cover branch switch imageFlag default branch.
         */
        ratingPattern->CheckImageInfoHasChangedOrNot(INVALID_IMAGE_FLAG, ImageSourceInfo(RATING_BACKGROUND_URL), tag);
    }

    /**
     * @tc.steps: step3. Invoke OnImageLoadSuccess when the foreground, secondary and background image has been loaded
     * successfully.
     * @tc.expected: imageSuccessStateCode_ will be set as the success code only when 3 images have been loaded.
     */
    ratingPattern->OnImageDataReady(RATING_FOREGROUND_FLAG);
    ratingPattern->OnImageDataReady(RATING_SECONDARY_FLAG);
    ratingPattern->OnImageDataReady(RATING_BACKGROUND_FLAG);
    EXPECT_EQ(ratingPattern->imageReadyStateCode_, RATING_IMAGE_SUCCESS_CODE);

    /**
     * @tc.steps: step4. Invoke OnImageLoadSuccess when the foreground, secondary and background image has been loaded
     * successfully.
     * @tc.expected: imageSuccessStateCode_ will be set as the success code only when 3 images have been loaded.
     */
    ratingPattern->OnImageLoadSuccess(RATING_FOREGROUND_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_SECONDARY_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_BACKGROUND_FLAG);
    EXPECT_EQ(ratingPattern->imageSuccessStateCode_, RATING_IMAGE_SUCCESS_CODE);
}

/**
 * @tc.name: RatingPatternGetImageSourceFromThemeTest008
 * @tc.desc: success and fail callback functions.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternGetImageSourceFromThemeTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetBackgroundSrc(RATING_BACKGROUND_URL);
    rating.SetForegroundSrc(RATING_FOREGROUND_URL);
    rating.SetSecondarySrc(RATING_SECONDARY_URL);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ratingPattern->isNeedFocusStyle_ = true;
    ratingPattern->OnModifyDone();
    ratingPattern->InitEvent();
    ASSERT_NE(ratingPattern, nullptr);

    /**
     * @tc.steps: step2. Invoke CheckImageInfoHasChangedOrNot.
     */
    std::string lifeCycleTags[] = { RATING_IMAGE_LOAD_FAILED, RATING_IMAGE_LOAD_SUCCESS };
    for (std::string tag : lifeCycleTags) {
        ratingPattern->CheckImageInfoHasChangedOrNot(
            RATING_FOREGROUND_FLAG, ImageSourceInfo(RATING_FOREGROUND_URL), tag);
        ratingPattern->CheckImageInfoHasChangedOrNot(RATING_SECONDARY_FLAG, ImageSourceInfo(RATING_SECONDARY_URL), tag);
        ratingPattern->CheckImageInfoHasChangedOrNot(
            RATING_BACKGROUND_FLAG, ImageSourceInfo(RATING_BACKGROUND_URL), tag);
        /**
         * @tc.cases: case. cover branch switch imageFlag default branch.
         */
        ratingPattern->CheckImageInfoHasChangedOrNot(INVALID_IMAGE_FLAG, ImageSourceInfo(RATING_BACKGROUND_URL), tag);
    }

    /**
     * @tc.steps: step3. Invoke OnImageLoadSuccess when the foreground, secondary and background image has been loaded
     * successfully.
     * @tc.expected: imageSuccessStateCode_ will be set as the success code only when 3 images have been loaded.
     */
    ratingPattern->OnImageDataReady(RATING_FOREGROUND_FLAG);
    ratingPattern->OnImageDataReady(RATING_SECONDARY_FLAG);
    ratingPattern->OnImageDataReady(RATING_BACKGROUND_FLAG);
    EXPECT_EQ(ratingPattern->imageReadyStateCode_, RATING_IMAGE_SUCCESS_CODE);

    /**
     * @tc.steps: step4. Invoke OnImageLoadSuccess when the foreground, secondary background and focusbackground image
     * has been loaded successfully.
     * @tc.expected: imageSuccessStateCode_ will be set as the success code only when 4 images have been loaded.
     */
    ratingPattern->OnImageLoadSuccess(RATING_FOREGROUND_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_SECONDARY_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_BACKGROUND_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_BACKGROUNDFOCUS_FLAG);
    EXPECT_EQ(ratingPattern->imageSuccessStateCode_, RATING_IMAGE_SUCCESS_FOCUS_CODE);
}

/**
 * @tc.name: RatingPatternToJsonValueTest008
 * @tc.desc: Invoke ToJsonValue function.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternToJsonValueTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetBackgroundSrc(RATING_BACKGROUND_URL);
    rating.SetForegroundSrc(RATING_FOREGROUND_URL);
    rating.SetSecondarySrc(RATING_SECONDARY_URL);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);

    /**
     * @tc.steps: step3. Invoke ToJsonValue when the foreground, secondary and background image are not used in theme.
     * @tc.expected: ImageSourceInfo src is users defined when create component.
     */
    EXPECT_FALSE(ratingPattern->isForegroundImageInfoFromTheme_);
    EXPECT_FALSE(ratingPattern->isSecondaryImageInfoFromTheme_);
    EXPECT_FALSE(ratingPattern->isSecondaryImageInfoFromTheme_);
    auto json = JsonUtil::Create(true);
    ratingPattern->ToJsonValue(json, filter);

    EXPECT_EQ(json->GetValue(RATING_FOREGROUND_IMAGE_KEY)->GetString(), IMAGE_SOURCE_INFO_STRING);
    EXPECT_EQ(json->GetValue(RATING_SECONDARY_IMAGE_KEY)->GetString(), IMAGE_SOURCE_INFO_STRING);
    EXPECT_EQ(json->GetValue(RATING_BACKGROUND_IMAGE_KEY)->GetString(), IMAGE_SOURCE_INFO_STRING);

    /**
     * @tc.steps: step2. Invoke ToJsonValue when the foreground, secondary and background image are used in theme.
     * @tc.expected: ImageSourceInfo src is null.
     */
    ratingPattern->isForegroundImageInfoFromTheme_ = true;
    ratingPattern->isSecondaryImageInfoFromTheme_ = true;
    ratingPattern->isBackgroundImageInfoFromTheme_ = true;
    auto json2 = JsonUtil::Create(true);
    ratingPattern->ToJsonValue(json2, filter);

    EXPECT_EQ(json2->GetValue(RATING_FOREGROUND_IMAGE_KEY)->GetString(), IMAGE_SOURCE_INFO_STRING);
    EXPECT_EQ(json2->GetValue(RATING_SECONDARY_IMAGE_KEY)->GetString(), IMAGE_SOURCE_INFO_STRING);
    EXPECT_EQ(json2->GetValue(RATING_BACKGROUND_IMAGE_KEY)->GetString(), IMAGE_SOURCE_INFO_STRING);
}

/**
 * @tc.name: RatingMeasureTest009
 * @tc.desc: Test rating measure and layout function and invoke OnDirtyLayoutWrapperSwap function.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingMeasureTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetStepSize(RATING_STEP_SIZE);
    rating.SetRatingScore(RATING_SCORE);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);

    /**
     * @tc.steps: step2. Create LayoutWrapperNode and set ratingLayoutAlgorithm.
     */
    const RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    ASSERT_NE(geometryNode, nullptr);
    LayoutWrapperNode layoutWrapper = LayoutWrapperNode(frameNode, geometryNode, frameNode->GetLayoutProperty());
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    auto ratingLayoutAlgorithm = ratingPattern->CreateLayoutAlgorithm();
    ASSERT_NE(ratingLayoutAlgorithm, nullptr);
    layoutWrapper.SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(ratingLayoutAlgorithm));
    frameNode->SetGeometryNode(geometryNode);

    /**
     * @tc.steps: step3. Invoke MeasureContent when the size has not been defined.
     * @tc.expected: Use the size defined in ratingTheme.
     */
    const LayoutConstraintF layoutConstraint;
    layoutWrapper.GetLayoutProperty()->UpdateLayoutConstraint(layoutConstraint);
    layoutWrapper.GetLayoutProperty()->UpdateContentConstraint();
    auto ratingTheme = AceType::MakeRefPtr<RatingTheme>();
    ASSERT_NE(ratingTheme, nullptr);
    EXPECT_EQ(ratingLayoutAlgorithm->MeasureContent(layoutConstraint, &layoutWrapper), std::nullopt);

    /**
     * @tc.steps: step4. Invoke MeasureContent when the size has been defined.
     * @tc.expected: Use the size defined before.
     */
    LayoutConstraintF layoutConstraintSize;
    /**
    //     corresponding ets code:
    //         Rating().width(300).height(300)
    */
    layoutConstraintSize.selfIdealSize.SetSize(CONTAINER_SIZE);
    layoutWrapper.GetLayoutProperty()->UpdateLayoutConstraint(layoutConstraintSize);
    layoutWrapper.GetLayoutProperty()->UpdateContentConstraint();
    EXPECT_EQ(ratingLayoutAlgorithm->MeasureContent(layoutConstraintSize, &layoutWrapper), CONTAINER_SIZE);

    layoutConstraintSize.selfIdealSize.SetSize(SizeF(CONTAINER_WIDTH, -500));
    layoutWrapper.GetLayoutProperty()->UpdateLayoutConstraint(layoutConstraintSize);
    layoutWrapper.GetLayoutProperty()->UpdateContentConstraint();
    EXPECT_EQ(ratingLayoutAlgorithm->MeasureContent(layoutConstraintSize, &layoutWrapper), std::nullopt);
    /**
     * @tc.steps: step5. Invoke MeasureContent when the size is negative.
     * @tc.expected: Use the size defined in theme.
     */
    layoutConstraintSize.selfIdealSize.SetSize(INVALID_CONTAINER_SIZE);
    layoutWrapper.GetLayoutProperty()->UpdateLayoutConstraint(layoutConstraintSize);
    layoutWrapper.GetLayoutProperty()->UpdateContentConstraint();
    EXPECT_EQ(ratingLayoutAlgorithm->MeasureContent(layoutConstraint, &layoutWrapper), std::nullopt);

    /**
     * @tc.steps: step6. Invoke Layout when contentSize is valid.
     */
    geometryNode->SetContentSize(CONTAINER_SIZE);
    ratingLayoutAlgorithm->Layout(&layoutWrapper);
    EXPECT_EQ(layoutWrapper.GetGeometryNode()->GetFrameOffset(), OffsetF(0.0, 0.0));

    /**
     * @tc.steps: step7. Invoke OnDirtyLayoutWrapperSwap when the skipMeasure and skipMeasureContent values are
     * different.
     * @tc.expected: OnDirtyLayoutWrapperSwap return the false.
     */
    DirtySwapConfig config;
    auto layoutWrapper2 =
        AceType::MakeRefPtr<LayoutWrapperNode>(frameNode, geometryNode, frameNode->GetLayoutProperty());
    layoutWrapper2->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(ratingLayoutAlgorithm));
    bool skipMeasureChanges[2] = { true, false };
    bool skipMeasureContentChanges[2] = { true, false };
    for (bool skipMeasure : skipMeasureChanges) {
        for (bool skipMeasureContent : skipMeasureContentChanges) {
            config.skipMeasure = skipMeasure;
            layoutWrapper2->skipMeasureContent_ = skipMeasureContent;
            EXPECT_FALSE(ratingPattern->OnDirtyLayoutWrapperSwap(layoutWrapper2, config));
        }
    }

    /**
     * @tc.steps: step8. Invoke OnDirtyLayoutWrapperSwap when the canvas images are nullptr or not.
     * @tc.expected: OnDirtyLayoutWrapperSwap return the true only when the canvas images all have been initialized.
     */
    auto canvasImage = AceType::MakeRefPtr<MockCanvasImage>();
    const RefPtr<CanvasImage> canvasImages[2] = { nullptr, canvasImage };
    for (const auto& foregroundCanvasImage : canvasImages) {
        for (const auto& secondaryCanvasImage : canvasImages) {
            for (const auto& backgroundCanvasImage : canvasImages) {
                ratingPattern->foregroundImageCanvas_ = foregroundCanvasImage;
                ratingPattern->secondaryImageCanvas_ = secondaryCanvasImage;
                ratingPattern->backgroundImageCanvas_ = backgroundCanvasImage;
                if (ratingPattern->foregroundImageCanvas_ && ratingPattern->secondaryImageCanvas_ &&
                    ratingPattern->backgroundImageCanvas_) {
                    EXPECT_TRUE(ratingPattern->OnDirtyLayoutWrapperSwap(layoutWrapper2, config));
                } else {
                    EXPECT_FALSE(ratingPattern->OnDirtyLayoutWrapperSwap(layoutWrapper2, config));
                }
            }
        }
    }
    auto contentNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    ratingPattern->contentModifierNode_ = contentNode;
    ratingLayoutAlgorithm->Layout(&layoutWrapper);
    EXPECT_FALSE(ratingPattern->OnDirtyLayoutWrapperSwap(layoutWrapper2, config));
}

/**
 * @tc.name: RatingLayoutPropertyTest010
 * @tc.desc: Test when starStyle is undefined, flag is set by true, and star sourceInfo is from Theme.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingLayoutPropertyTest010, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create();
    rating.SetBackgroundSrc("", true);
    rating.SetForegroundSrc("", true);
    rating.SetSecondarySrc("", true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);
    EXPECT_EQ(ratingLayoutProperty->propertyChangeFlag_ & PROPERTY_UPDATE_MEASURE, PROPERTY_UPDATE_MEASURE);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    EXPECT_TRUE(ratingPattern->foregroundConfig_.isSvg_);
    EXPECT_TRUE(ratingPattern->secondaryConfig_.isSvg_);
    EXPECT_TRUE(ratingPattern->backgroundConfig_.isSvg_);
    EXPECT_TRUE(ratingPattern->isBackgroundImageInfoFromTheme_);
    EXPECT_TRUE(ratingPattern->isSecondaryImageInfoFromTheme_);
    EXPECT_TRUE(ratingPattern->isForegroundImageInfoFromTheme_);
}

/**
 * @tc.name: RatingPatternTest011
 * @tc.desc: Test when starStyle is 3 different image formats, modifier will also update CanvasImage.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create rating FrameNode and pattern loads ImageLoadingContext.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetBackgroundSrc(RATING_BACKGROUND_URL, false);
    rating.SetForegroundSrc("", true);
    rating.SetSecondarySrc(RATING_SVG_URL, false);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);

    /**
     * @tc.steps: step2. create nodePaintMethod before carry out ImageLoadContexts, should return a default method
     * instead of nullptr.
     */
    auto paintMethod1 = ratingPattern->CreateNodePaintMethod();
    ASSERT_NE(paintMethod1, nullptr);
    auto pipeline = PipelineBase::GetCurrentContext();
    CHECK_NULL_VOID(pipeline);
    auto ratingTheme = pipeline->GetTheme<RatingTheme>();
    CHECK_NULL_VOID(ratingTheme);
    auto iconTheme = pipeline->GetTheme<IconTheme>();
    /**
     * @tc.steps: step3. 3 ImageLoadContexts carry out successfully.
     */
    ratingPattern->LoadForeground(ratingLayoutProperty, ratingTheme, iconTheme);
    ratingPattern->LoadSecondary(ratingLayoutProperty, ratingTheme, iconTheme);
    ratingPattern->LoadBackground(ratingLayoutProperty, ratingTheme, iconTheme);
    ASSERT_NE(ratingPattern->foregroundImageLoadingCtx_, nullptr);
    ASSERT_NE(ratingPattern->secondaryImageLoadingCtx_, nullptr);
    ASSERT_NE(ratingPattern->backgroundImageLoadingCtx_, nullptr);
    EXPECT_TRUE(ratingPattern->secondaryConfig_.isSvg_);
    EXPECT_FALSE(ratingPattern->backgroundConfig_.isSvg_);
    EXPECT_TRUE(ratingPattern->foregroundConfig_.isSvg_);
    ratingPattern->foregroundImageLoadingCtx_->SuccessCallback(nullptr);
    ratingPattern->secondaryImageLoadingCtx_->SuccessCallback(nullptr);
    ratingPattern->backgroundImageLoadingCtx_->SuccessCallback(nullptr);
    /**
     * @tc.steps: step4. 3 ImageLoadContexts callback successfuly, and imageSuccessStateCode_ ==
     * RATING_IMAGE_SUCCESS_CODE.
     * @tc.expected: ratingModifier will update CanvasImage the first time.
     */
    auto paintMethod2 = ratingPattern->CreateNodePaintMethod();
    ASSERT_NE(paintMethod2, nullptr);
    ASSERT_NE(ratingPattern->ratingModifier_, nullptr);
    ASSERT_NE(ratingPattern->ratingModifier_->foregroundImageCanvas_, nullptr);
    ASSERT_NE(ratingPattern->ratingModifier_->secondaryImageCanvas_, nullptr);
    ASSERT_NE(ratingPattern->ratingModifier_->backgroundImageCanvas_, nullptr);
    EXPECT_EQ(ratingPattern->ratingModifier_->foreground_.GetSrc(), RESOURCE_URL);
    EXPECT_EQ(ratingPattern->ratingModifier_->secondary_.GetSrc(), RATING_SVG_URL);
    EXPECT_EQ(ratingPattern->ratingModifier_->background_.GetSrc(), RATING_BACKGROUND_URL);
    /**
     * @tc.steps: case. when new 3 image load successfully and imageSuccessStateCode_ is 0b111 in the above situation
     * @tc.expected: ratingModifier will update new CanvasImage and Image Uri.
     */
    rating.SetBackgroundSrc("", true);
    rating.SetForegroundSrc(RATING_SVG_URL, false);
    rating.SetSecondarySrc(RATING_SECONDARY_URL, false);
    ratingPattern->LoadBackground(ratingLayoutProperty, ratingTheme, iconTheme);
    ratingPattern->LoadForeground(ratingLayoutProperty, ratingTheme, iconTheme);
    ratingPattern->LoadSecondary(ratingLayoutProperty, ratingTheme, iconTheme);
    EXPECT_FALSE(ratingPattern->secondaryConfig_.isSvg_);
    EXPECT_TRUE(ratingPattern->backgroundConfig_.isSvg_);
    EXPECT_TRUE(ratingPattern->foregroundConfig_.isSvg_);
    EXPECT_EQ(ratingPattern->imageSuccessStateCode_, 7);
    ratingPattern->foregroundImageLoadingCtx_->SuccessCallback(nullptr);
    ratingPattern->secondaryImageLoadingCtx_->SuccessCallback(nullptr);
    ratingPattern->backgroundImageLoadingCtx_->SuccessCallback(nullptr);
    EXPECT_EQ(ratingPattern->imageSuccessStateCode_, RATING_IMAGE_SUCCESS_CODE);
    auto paintMethod3 = ratingPattern->CreateNodePaintMethod();
    ASSERT_NE(paintMethod3, nullptr);
    EXPECT_EQ(ratingPattern->ratingModifier_->foreground_.GetSrc(), RATING_SVG_URL);
    EXPECT_EQ(ratingPattern->ratingModifier_->secondary_.GetSrc(), RATING_SECONDARY_URL);
    EXPECT_EQ(ratingPattern->ratingModifier_->background_.GetSrc(), RESOURCE_URL);
}

/**
 * @tc.name: RatingPatternTest012
 * @tc.desc: Test rating three images render scale.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create rating FrameNode and Pattern, and initialize rating modifier.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    ratingPattern->OnModifyDone();
    ratingPattern->InitEvent();
    ratingPattern->foregroundImageCanvas_ = AceType::MakeRefPtr<MockCanvasImage>();
    ratingPattern->secondaryImageCanvas_ = AceType::MakeRefPtr<MockCanvasImage>();
    ratingPattern->backgroundImageCanvas_ = AceType::MakeRefPtr<MockCanvasImage>();
    ratingPattern->backgroundImageFocusCanvas_ = AceType::MakeRefPtr<MockCanvasImage>();
    auto paintMethod1 = ratingPattern->CreateNodePaintMethod();
    ASSERT_NE(paintMethod1, nullptr);
    ASSERT_NE(ratingPattern->ratingModifier_, nullptr);
    /**
     * @tc.steps: step2. update PaintConfig.
     */
    frameNode->geometryNode_->SetFrameSize(SizeF(FRAME_WIDTH, FRAME_HEIGHT));
    frameNode->geometryNode_->SetContentSize(CONTAINER_SIZE);
    ratingPattern->imageSuccessStateCode_ = RATING_IMAGE_SUCCESS_CODE;
    auto paintMethod2 = ratingPattern->CreateNodePaintMethod();
    ASSERT_NE(paintMethod2, nullptr);
    ASSERT_NE(ratingPattern->ratingModifier_, nullptr);
    auto scaleX = CONTAINER_SIZE.Height() / FRAME_WIDTH / DEFAULT_STAR_NUM;
    auto scaleY = CONTAINER_SIZE.Height() / FRAME_HEIGHT;
    EXPECT_EQ(ratingPattern->foregroundConfig_.scaleX_, scaleX);
    EXPECT_EQ(ratingPattern->foregroundConfig_.scaleY_, scaleY);
    EXPECT_EQ(ratingPattern->secondaryConfig_.scaleX_, scaleX);
    EXPECT_EQ(ratingPattern->secondaryConfig_.scaleY_, scaleY);
    EXPECT_EQ(ratingPattern->backgroundConfig_.scaleX_, scaleX);
    EXPECT_EQ(ratingPattern->backgroundConfig_.scaleY_, scaleY);
    ASSERT_NE(ratingPattern->ratingModifier_->foregroundImageCanvas_->paintConfig_, nullptr);
    ASSERT_NE(ratingPattern->ratingModifier_->secondaryImageCanvas_->paintConfig_, nullptr);
    ASSERT_NE(ratingPattern->ratingModifier_->backgroundImageCanvas_->paintConfig_, nullptr);
    EXPECT_EQ(ratingPattern->foregroundConfig_.scaleX_,
        ratingPattern->ratingModifier_->foregroundImageCanvas_->GetPaintConfig().scaleX_);
    EXPECT_EQ(ratingPattern->foregroundConfig_.scaleY_,
        ratingPattern->ratingModifier_->foregroundImageCanvas_->GetPaintConfig().scaleY_);
    EXPECT_EQ(ratingPattern->secondaryConfig_.scaleX_,
        ratingPattern->ratingModifier_->secondaryImageCanvas_->GetPaintConfig().scaleX_);
    EXPECT_EQ(ratingPattern->secondaryConfig_.scaleY_,
        ratingPattern->ratingModifier_->secondaryImageCanvas_->GetPaintConfig().scaleY_);
    EXPECT_EQ(ratingPattern->backgroundConfig_.scaleX_,
        ratingPattern->ratingModifier_->backgroundImageCanvas_->GetPaintConfig().scaleX_);
    EXPECT_EQ(ratingPattern->backgroundConfig_.scaleY_,
        ratingPattern->ratingModifier_->backgroundImageCanvas_->GetPaintConfig().scaleY_);
}

/**
 * @tc.name: RatingMeasureTest013
 * @tc.desc: Test rating MeasureContent when rating component's width or height is not fully valid.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingMeasureTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create LayoutWrapperNode and RatingLayoutAlgorithm.
     * add contentModifierNode for fitting new builder
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(RATING_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    ratingPattern->SetRatingScore(RATING_SCORE);
    auto node = [](RatingConfiguration config) -> RefPtr<FrameNode> {
        EXPECT_EQ(config.starNum_, RATING_STAR_NUM);
        EXPECT_EQ(config.isIndicator_, RATING_INDICATOR);
        EXPECT_EQ(config.rating_, RATING_SCORE);
        EXPECT_EQ(config.stepSize_, DEFAULT_STEP_SIZE);
        return nullptr;
    };
    ratingPattern->SetBuilderFunc(node);
    ratingPattern->BuildContentModifierNode();
    auto ratingLayoutProperty = AceType::MakeRefPtr<RatingLayoutProperty>();
    ratingLayoutProperty->UpdateIndicator(true);
    ratingLayoutProperty->UpdateStars(DEFAULT_STAR_NUM);
    ASSERT_NE(ratingLayoutProperty, nullptr);
    LayoutWrapperNode layoutWrapper = LayoutWrapperNode(frameNode, nullptr, ratingLayoutProperty);
    auto ratingLayoutAlgorithm = AceType::MakeRefPtr<RatingLayoutAlgorithm>(nullptr, nullptr, nullptr, nullptr);
    ASSERT_NE(ratingLayoutAlgorithm, nullptr);
    LayoutConstraintF layoutConstraint;
    auto contentNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 1, AceType::MakeRefPtr<RootPattern>());
    ratingPattern->contentModifierNode_ = contentNode;
    EXPECT_EQ(ratingLayoutAlgorithm->MeasureContent(layoutConstraint, &layoutWrapper), std::nullopt);
    ratingPattern->contentModifierNode_ = nullptr;
    EXPECT_EQ(ratingLayoutAlgorithm->MeasureContent(layoutConstraint, &layoutWrapper), ZERO_CONTAINER_SIZE);
    /**
    //     corresponding ets code:
    //         Rating().width(300)
    */
    layoutConstraint.selfIdealSize.SetWidth(CONTAINER_WIDTH);
    EXPECT_EQ(ratingLayoutAlgorithm->MeasureContent(layoutConstraint, &layoutWrapper),
        SizeF(CONTAINER_WIDTH, CONTAINER_WIDTH / DEFAULT_STAR_NUM));
    /**
    //     corresponding ets code:
    //         Rating().height(300)
    */
    layoutConstraint.selfIdealSize.Reset();
    layoutConstraint.selfIdealSize.SetHeight(CONTAINER_HEIGHT);
    EXPECT_EQ(ratingLayoutAlgorithm->MeasureContent(layoutConstraint, &layoutWrapper),
        SizeF(CONTAINER_HEIGHT * DEFAULT_STAR_NUM, CONTAINER_HEIGHT));
}

/**
 * @tc.name: RatingOnChangeEventTest001
 * @tc.desc: Test setting out-of-bounds ratingScore and starNum values.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingOnChangeEventTest001, TestSize.Level1)
{
    auto ratingTheme = AceType::MakeRefPtr<RatingTheme>();
    ratingTheme->starNum_ = DEFAULT_STAR_NUM;
    ratingTheme->ratingScore_ = DEFAULT_RATING_SCORE;
    ratingTheme->stepSize_ = DEFAULT_STEP_SIZE;

    RatingModelNG rating;
    rating.Create();
    rating.SetBackgroundSrc(RATING_BACKGROUND_URL, false);
    rating.SetForegroundSrc("", true);
    rating.SetSecondarySrc(RATING_SVG_URL, false);
    auto onChange = [](const std::string& ratingScore) { EXPECT_EQ(ratingScore, "1"); };
    rating.SetOnChangeEvent(onChange);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingEventHub = frameNode->GetEventHub<NG::RatingEventHub>();
    ASSERT_NE(ratingEventHub, nullptr);
    ratingEventHub->SetOnChangeEvent(onChange);
    ratingEventHub->FireChangeEvent("1");
}

/**
 * @tc.name: RatingTestNg001
 * @tc.desc: Test the HasRange and RangeInfo properties of Rating.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingTestNg001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create();
    rating.SetRatingScore(RATING_SCORE);
    rating.SetStars(RATING_STAR_NUM);

    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    auto ratingAccessibilityProperty = frameNode->GetAccessibilityProperty<RatingAccessibilityProperty>();
    ASSERT_NE(ratingAccessibilityProperty, nullptr);
    EXPECT_TRUE(ratingAccessibilityProperty->HasRange());
    EXPECT_EQ(ratingAccessibilityProperty->GetAccessibilityValue().current, RATING_SCORE);
    EXPECT_EQ(ratingAccessibilityProperty->GetAccessibilityValue().max, RATING_STAR_NUM);
    EXPECT_EQ(ratingAccessibilityProperty->GetAccessibilityValue().min, 0);
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: RatingTestNg002
 * @tc.desc: Test the Text property of Rating.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingTestNg002, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create();
    rating.SetRatingScore(RATING_SCORE);
    rating.SetStars(RATING_STAR_NUM);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);

    auto ratingAccessibilityProperty = frameNode->GetAccessibilityProperty<RatingAccessibilityProperty>();
    ASSERT_NE(ratingAccessibilityProperty, nullptr);
    EXPECT_EQ(ratingAccessibilityProperty->GetText(), std::to_string(RATING_SCORE));
    ViewStackProcessor::GetInstance()->Finish();
}

/**
 * @tc.name: RatingPaintMethodTest001
 * @tc.desc: Test RatingModifier::onDraw
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPaintPropertyTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Rating without parameters.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetRatingScore(RATING_SCORE_3);
    rating.SetStars(RATING_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    EXPECT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. Invoke OnImageLoadSuccess to initialize image canvas.
     * @tc.expected: image canvas is not nullptr.
     */
    ratingPattern->OnImageLoadSuccess(RATING_FOREGROUND_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_SECONDARY_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_BACKGROUND_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_BACKGROUNDFOCUS_FLAG);
    EXPECT_NE(ratingPattern->foregroundImageCanvas_, nullptr);
    EXPECT_NE(ratingPattern->secondaryImageCanvas_, nullptr);
    EXPECT_NE(ratingPattern->backgroundImageCanvas_, nullptr);
    const RefPtr<RatingPaintMethod> ratingPaintMethod =
        AceType::DynamicCast<RatingPaintMethod>(ratingPattern->CreateNodePaintMethod());
    EXPECT_NE(ratingPaintMethod, nullptr);

    /**
     * @tc.steps: step3. Invoke GetContentDrawFunction to get draw function and execute it.
     * @tc.expected: The methods are expected call a preset number of times.
     */
    auto ratingPaintProperty = frameNode->GetPaintProperty<RatingRenderProperty>();
    ratingPaintProperty->UpdateTouchStar(RATING_TOUCH_STAR);
    const RefPtr<RenderContext> renderContext;
    const RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto* paintWrapper1 = new PaintWrapper(renderContext, geometryNode, ratingPaintProperty);
    EXPECT_NE(paintWrapper1, nullptr);

    ratingPaintMethod->UpdateContentModifier(paintWrapper1);
    EXPECT_EQ(ratingPaintMethod->ratingModifier_->touchStar_->Get(), RATING_TOUCH_STAR);
    auto mockCanvas = OHOS::Ace::Testing::MockCanvas();
    DrawingContext context = { mockCanvas, 10.0f, 10.0f };
    EXPECT_CALL(mockCanvas, Save()).Times(AtLeast(RATING_SAVE_TIMES));
    EXPECT_CALL(mockCanvas, Restore()).Times(AtLeast(RATING_RESTORE_TIMES));
    EXPECT_CALL(mockCanvas, ClipRect(_, _, _)).Times(RATING_CLIP_CLIP_RECT_TIMES);
    EXPECT_CALL(mockCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DrawRoundRect(_)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(ReturnRef(mockCanvas));
    ratingPaintMethod->ratingModifier_->onDraw(context);

    /**
     * @tc.steps: step4. Invoke GetContentDrawFunction to get draw function and execute it when touch star is invalid
     * and ratingScore is integer, which means the secondary image does not draw.
     * @tc.expected: The methods are expected call a preset number of times.
     */
    ratingPaintProperty->UpdateTouchStar(RATING_INVALID_TOUCH_STAR);
    ratingPaintProperty->UpdateRatingScore(RATING_SCORE_4);
    auto* paintWrapper2 = new PaintWrapper(renderContext, geometryNode, ratingPaintProperty);
    ratingPaintMethod->UpdateContentModifier(paintWrapper2);
    EXPECT_EQ(ratingPaintMethod->ratingModifier_->touchStar_->Get(), RATING_INVALID_TOUCH_STAR);
    EXPECT_EQ(ratingPaintMethod->ratingModifier_->drawScore_->Get(), RATING_SCORE_4);
    auto mockCanvas2 = OHOS::Ace::Testing::MockCanvas();
    DrawingContext context2 = { mockCanvas2, 10.0f, 10.0f };

    EXPECT_CALL(mockCanvas2, Save()).Times(AtLeast(RATING_SAVE_TIMES_1));
    EXPECT_CALL(mockCanvas2, Restore()).Times(AtLeast(RATING_RESTORE_TIMES_1));
    EXPECT_CALL(mockCanvas2, ClipRect(_, _, _)).Times(RATING_CLIP_CLIP_RECT_TIMES_1);
    EXPECT_CALL(mockCanvas2, AttachBrush(_)).WillRepeatedly(ReturnRef(mockCanvas2));
    EXPECT_CALL(mockCanvas2, DrawRoundRect(_)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas2, DetachBrush()).WillRepeatedly(ReturnRef(mockCanvas2));
    ratingPaintMethod->ratingModifier_->onDraw(context2);

    /**
     * @tc.steps: step5. Invoke GetContentDrawFunction to get draw function and execute it when touch star is invalid
     * and ratingScore is integer, which means the secondary image does not draw.
     * @tc.expected: The methods are expected call a preset number of times.
     */
    ratingPaintProperty->UpdateTouchStar(RATING_INVALID_TOUCH_STAR_2);
    auto* paintWrapper3 = new PaintWrapper(renderContext, geometryNode, ratingPaintProperty);
    ratingPaintMethod->UpdateContentModifier(paintWrapper3);
    EXPECT_EQ(ratingPaintMethod->ratingModifier_->touchStar_->Get(), RATING_INVALID_TOUCH_STAR_2);
    auto mockCanvas3 = OHOS::Ace::Testing::MockCanvas();
    DrawingContext context3 = { mockCanvas3, 10.0f, 10.0f };
    EXPECT_CALL(mockCanvas3, Save()).Times(AtLeast(RATING_SAVE_TIMES_1));
    EXPECT_CALL(mockCanvas3, Restore()).Times(AtLeast(RATING_RESTORE_TIMES_1));
    EXPECT_CALL(mockCanvas3, ClipRect(_, _, _)).Times(RATING_CLIP_CLIP_RECT_TIMES_1);
    EXPECT_CALL(mockCanvas3, AttachBrush(_)).WillRepeatedly(ReturnRef(mockCanvas3));
    EXPECT_CALL(mockCanvas3, DrawRoundRect(_)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas3, DetachBrush()).WillRepeatedly(ReturnRef(mockCanvas3));
    ratingPaintMethod->ratingModifier_->onDraw(context3);
}

/**
 * @tc.name: RatingPaintMethodTest002
 * @tc.desc: Test RatingModifier::onDraw
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPaintPropertyTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Rating without parameters.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetRatingScore(RATING_SCORE_3);
    rating.SetStars(RATING_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    EXPECT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. Invoke OnImageLoadSuccess to initialize image canvas.
     * @tc.expected: image canvas is not nullptr.
     */
    ratingPattern->OnImageLoadSuccess(RATING_FOREGROUND_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_SECONDARY_FLAG);
    ratingPattern->OnImageLoadSuccess(RATING_BACKGROUND_FLAG);
    EXPECT_NE(ratingPattern->foregroundImageCanvas_, nullptr);
    EXPECT_NE(ratingPattern->secondaryImageCanvas_, nullptr);
    EXPECT_NE(ratingPattern->backgroundImageCanvas_, nullptr);
    const RefPtr<RatingPaintMethod> ratingPaintMethod =
        AceType::DynamicCast<RatingPaintMethod>(ratingPattern->CreateNodePaintMethod());
    EXPECT_NE(ratingPaintMethod, nullptr);
    /**
     * @tc.steps: step3. Invoke GetContentDrawFunction to get draw function and execute it.
     * @tc.expected: The methods are expected call a preset number of times.
     */
    auto ratingPaintProperty = frameNode->GetPaintProperty<RatingRenderProperty>();
    ratingPaintProperty->UpdateTouchStar(RATING_TOUCH_STAR);
    const RefPtr<RenderContext> renderContext;
    const RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto* paintWrapper1 = new PaintWrapper(renderContext, geometryNode, ratingPaintProperty);
    EXPECT_NE(paintWrapper1, nullptr);
    ratingPaintMethod->UpdateContentModifier(paintWrapper1);
    EXPECT_EQ(ratingPaintMethod->ratingModifier_->touchStar_->Get(), RATING_TOUCH_STAR);
    auto mockCanvas = OHOS::Ace::Testing::MockCanvas();
    DrawingContext context = { mockCanvas, 10.0f, 10.0f };
    ratingPaintMethod->ratingModifier_->SetUseContentModifier(true);
    EXPECT_CALL(mockCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DrawRoundRect(_)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(ReturnRef(mockCanvas));
    ratingPaintMethod->ratingModifier_->onDraw(context);

    ratingPaintMethod->ratingModifier_->SetUseContentModifier(false);
    ratingPaintMethod->ratingModifier_->SetReverse(true);
    ratingPaintMethod->ratingModifier_->onDraw(context);
    ratingPaintProperty->UpdateRatingScore(RATING_SCORE_4);
    ratingPaintMethod->ratingModifier_->onDraw(context);
    auto testResult = ratingPaintMethod->ratingModifier_->drawScore_->Get();
    const int32_t testExpect = ceil(testResult);
    EXPECT_NE(testExpect, testResult);
    ratingPaintProperty->UpdateRatingScore(RATING_SCORE_3);
    ratingPaintMethod->ratingModifier_->onDraw(context);
    EXPECT_NE(testExpect, testResult);
}

/**
 * @tc.name: RatingPatternOnKeyEvent001
 * @tc.desc: Test Rating Pattern OnKeyEven()
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternOnKeyEvent001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Rating pattern.
     */
    RatingModelNG rating;
    rating.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);

    /**
     * @tc.steps: step2. Construct KeyEvent and call OnKeyEvent().
     * @tc.expected: result is expected.
     */
    KeyEvent event;

    /**
     * @tc.cases: case. cover KeyAction is not DOWN.
     */
    event.action = KeyAction::UP;
    event.code = KeyCode::KEY_TAB;
    bool result = ratingPattern->OnKeyEvent(event);
    EXPECT_FALSE(result);

    /**
     * @tc.cases: case. cover branch event action is DOWN and KeyCode is KEY_DPAD_LEFT.
     */
    event.action = KeyAction::DOWN;
    event.code = KeyCode::KEY_DPAD_LEFT;
    result = ratingPattern->OnKeyEvent(event);
    EXPECT_TRUE(result);

    /**
     * @tc.cases: case. cover branch event action is DOWN and KeyCode is KEY_DPAD_RIGHT.
     */
    event.code = KeyCode::KEY_DPAD_RIGHT;
    result = ratingPattern->OnKeyEvent(event);
    EXPECT_TRUE(result);

    /**
     * @tc.cases: case. cover branch event action is DOWN and KeyCode is KEY_MOVE_HOME.
     */
    event.code = KeyCode::KEY_MOVE_HOME;
    result = ratingPattern->OnKeyEvent(event);
    EXPECT_TRUE(result);

    /**
     * @tc.cases: case. cover branch event action is DOWN and KeyCode is KEY_MOVE_END.
     */
    event.code = KeyCode::KEY_MOVE_END;
    result = ratingPattern->OnKeyEvent(event);
    EXPECT_TRUE(result);

    /**
     * @tc.cases: case. cover branch event action is DOWN and KeyCode is KEY_ENTER.
     */
    event.code = KeyCode::KEY_ENTER;
    result = ratingPattern->OnKeyEvent(event);
    EXPECT_TRUE(result);

    /**
     * @tc.cases: case. cover branch event action is DOWN and KeyCode is KEY_SPACE.
     */
    event.code = KeyCode::KEY_SPACE;
    result = ratingPattern->OnKeyEvent(event);
    EXPECT_TRUE(result);

    /**
     * @tc.cases: case. cover branch invalid event code.
     */
    event.code = KeyCode::KEY_MENU;
    result = ratingPattern->OnKeyEvent(event);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: RatingTestBuilderFunc001
 * @tc.desc: SetBuilderFunc and get value, and test the result when the func changed, the func is not nullptr.
 * This test will change 3 times:
 * 1.Func set 1 star,expect the result is 1 star.
 * 2.Func change to set 2 stars, and expect 2 stars.
 * 3.Func change to set 3 stars, and expect 3 stars.
 * This test whether the function can be excuted successfully by changing the function callback.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingTestBuilderFunc001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     * @tc.expected: step1. node is not null.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(1); // Default step size as 1.
    rating.SetStars(5); // Default stars as 5.
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();

    std::string result;
    /**
     * @tc.steps: step2. Create RatingBuilderFunc and test a node with rating star 1.
     */
    auto firstNodeFunc = [&result](RatingConfiguration config) -> RefPtr<FrameNode> {
        result = TEST_RESULT_FIRST;
        RatingModelNG rating;
        rating.Create();
        rating.SetStars(1); // First time, set stars as 1.
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        return frameNode;
    };

    /**
     * @tc.steps: step3. Set paramaters to pattern Builderfunc.
     */
    ratingPattern->SetBuilderFunc(firstNodeFunc);
    auto firstNode = ratingPattern->BuildContentModifierNode();

    EXPECT_EQ(result, TEST_RESULT_FIRST);
    EXPECT_EQ("Rating", firstNode->GetTag());
    auto layoutProperty = firstNode->GetLayoutProperty<RatingLayoutProperty>();
    EXPECT_EQ(layoutProperty->GetStars().value(), 1); // First time， set 1 star, and expect the result is 1.

    /**
     * @tc.steps: step4. Create RatingBuilderFunc and test a node with rating star 2.
     */
    auto secondNodeFunc = [&result](RatingConfiguration config) -> RefPtr<FrameNode> {
        result = TEST_RESULT_SECOND;
        RatingModelNG rating;
        rating.Create();
        rating.SetStars(2); // Second time, set stars as 2.
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        return frameNode;
    };
    ratingPattern->SetBuilderFunc(secondNodeFunc);
    auto secondNode = ratingPattern->BuildContentModifierNode();
    EXPECT_EQ(result, TEST_RESULT_SECOND);
    auto secondLayoutProperty = secondNode->GetLayoutProperty<RatingLayoutProperty>();
    EXPECT_EQ(secondLayoutProperty->GetStars().value(), 2); // Second time， set 2 star, and expect the result is 2.

    /**
     * @tc.steps: step5. Create RatingBuilderFunc and test a node with rating star 3,expect star is 3.
     */
    auto thirdNodeFunc = [&result](RatingConfiguration config) -> RefPtr<FrameNode> {
        result = TEST_RESULT_THIRD;
        RatingModelNG rating;
        rating.Create();
        rating.SetStars(3); // Third time, set stars as 3.
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        return frameNode;
    };
    ratingPattern->SetBuilderFunc(thirdNodeFunc);
    auto thirdNode = ratingPattern->BuildContentModifierNode();
    EXPECT_EQ(result, TEST_RESULT_THIRD);
    auto thirdLayoutProperty = thirdNode->GetLayoutProperty<RatingLayoutProperty>();
    EXPECT_EQ(thirdLayoutProperty->GetStars().value(), 3); // Third time， set 3 star, and expect the result is 3.
}

/**
 * @tc.name: RatingTestBuilderFunc002
 * @tc.desc: SetBuilderFunc and get value, and test the result when the func is nullptr.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingTestBuilderFunc002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     * @tc.expected: step1. node is not null.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(1); // Default step size as 1.
    rating.SetStars(5); // Default stars as 5.
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);

    std::string result;
    /**
     * @tc.steps: step2. Create RatingBuilderFunc and test a nullptr node.
     * @tc.expected: step2. Func is excuted successfully.
     */
    auto forthNodeFunc = [&result](RatingConfiguration config) -> RefPtr<FrameNode> {
        result = TEST_RESULT_FORTH;
        return nullptr;
    };

    /**
     * @tc.steps: step3. Set paramaters to pattern Builderfunc.
     */
    ratingPattern->SetBuilderFunc(forthNodeFunc);
    auto forthNode = ratingPattern->BuildContentModifierNode();
    EXPECT_EQ(result, TEST_RESULT_FORTH);
    EXPECT_EQ(forthNode, nullptr);
}

/**
 * @tc.name: RatingPatternTest059
 * @tc.desc: SetBuilderFunc and get value
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternTest059, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. Set parameters to pattern ratingScore.
     */
    ratingPattern->SetRatingScore(RATING_SCORE_3);

    /**
     * @tc.steps: step3. Make builderFunc.
     */
    auto node = [](RatingConfiguration config) -> RefPtr<FrameNode> {
            EXPECT_EQ(config.starNum_, DEFAULT_STAR_NUM);
            EXPECT_EQ(config.isIndicator_, RATING_INDICATOR_FALSE);
            EXPECT_EQ(config.rating_, RATING_SCORE_3);
            EXPECT_EQ(config.stepSize_, DEFAULT_STEP_SIZE);
            return nullptr;
        };

    /**
     * @tc.steps: step4. Set paramaters to pattern Builderfunc.
     */
    ratingPattern->SetBuilderFunc(node);
    ratingPattern->BuildContentModifierNode();
}

/**
 * @tc.name: RatingPatternTest060
 * @tc.desc: SetBuilderFunc and get value
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternTest060, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. Set parameters to pattern ratingScore.
     */
    ratingPattern->SetRatingScore(RATING_SCORE_4);

    /**
     * @tc.steps: step3. Make builderFunc.
     */
    auto node = [](RatingConfiguration config) -> RefPtr<FrameNode> {
            EXPECT_EQ(config.starNum_, DEFAULT_STAR_NUM);
            EXPECT_EQ(config.isIndicator_, RATING_INDICATOR_FALSE);
            EXPECT_EQ(config.rating_, RATING_SCORE_4);
            EXPECT_EQ(config.stepSize_, DEFAULT_STEP_SIZE);
            return nullptr;
        };

    /**
     * @tc.steps: step4. Set paramaters to pattern Builderfunc.
     */
    ratingPattern->SetBuilderFunc(node);
    ratingPattern->BuildContentModifierNode();
}

/**
 * @tc.name: RatingPatternTest061
 * @tc.desc: SetBuilderFunc and get value
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternTest061, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. Set parameters to pattern ratingScore.
     */
    ratingPattern->SetRatingScore(RATING_SCORE_5);

    /**
     * @tc.steps: step3. Make builderFunc.
     */
    auto node = [](RatingConfiguration config) -> RefPtr<FrameNode> {
            EXPECT_EQ(config.starNum_, DEFAULT_STAR_NUM);
            EXPECT_EQ(config.isIndicator_, RATING_INDICATOR_FALSE);
            EXPECT_EQ(config.rating_, RATING_SCORE_5);
            EXPECT_EQ(config.stepSize_, DEFAULT_STEP_SIZE);
            return nullptr;
        };

    /**
     * @tc.steps: step4. Set paramaters to pattern Builderfunc.
     */
    ratingPattern->SetBuilderFunc(node);
    ratingPattern->BuildContentModifierNode();
}

/**
 * @tc.name: RatingPatternTest062
 * @tc.desc: SetBuilderFunc and get value
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingPatternTest062, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. Set parameters to pattern ratingScore.
     */
    ratingPattern->SetRatingScore(DEFAULT_RATING_SCORE);

    /**
     * @tc.steps: step3. Make builderFunc.
     */
    auto node = [](RatingConfiguration config) -> RefPtr<FrameNode> {
            EXPECT_EQ(config.starNum_, DEFAULT_STAR_NUM);
            EXPECT_EQ(config.isIndicator_, RATING_INDICATOR_FALSE);
            EXPECT_EQ(config.rating_, DEFAULT_RATING_SCORE);
            EXPECT_EQ(config.stepSize_, DEFAULT_STEP_SIZE);
            return nullptr;
        };

    /**
     * @tc.steps: step4. Set paramaters to pattern Builderfunc.
     */
    ratingPattern->SetBuilderFunc(node);
    ratingPattern->BuildContentModifierNode();
}

/**
 * @tc.name: RatingModelTest001
 * @tc.desc: Test SetStars.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test SetStars.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetStars(node, RATING_STAR_NUM_1);
    EXPECT_EQ(ratingLayoutProperty->GetStars().value_or(DEFAULT_STAR_NUM), RATING_STAR_NUM_1);
}

/**
 * @tc.name: RatingModelTest002
 * @tc.desc: Test SetStepSize.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating renderProperty.
     */
    auto ratingRenderProperty = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(ratingRenderProperty, nullptr);

    /**
     * @tc.steps: step3. test SetStepSize.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetStepSize(node, RATING_STEP_SIZE);
    EXPECT_EQ(ratingRenderProperty->GetStepSize().value_or(0.0), RATING_STEP_SIZE);
}

/**
 * @tc.name: RatingModelTest003
 * @tc.desc: Test SetForegroundSrc.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test SetForegroundSrc.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetForegroundSrc(node, RATING_FOREGROUND_URL, true);
    EXPECT_EQ(ratingLayoutProperty->GetForegroundImageSourceInfo(), std::nullopt);
}

/**
 * @tc.name: RatingModelTest004
 * @tc.desc: Test SetForegroundSrc without flag.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test SetForegroundSrc.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetForegroundSrc(node, RATING_FOREGROUND_URL, false);
    EXPECT_EQ(ratingLayoutProperty->GetForegroundImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(),
        RATING_FOREGROUND_URL);
}

/**
 * @tc.name: RatingModelTest005
 * @tc.desc: Test SetSecondarySrc.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test SetSecondarySrc.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetSecondarySrc(node, RATING_SECONDARY_URL, true);
    EXPECT_EQ(ratingLayoutProperty->GetSecondaryImageSourceInfo(), std::nullopt);
}

/**
 * @tc.name: RatingModelTest006
 * @tc.desc: Test SetSecondarySrc without flag.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test SetSecondarySrc.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetSecondarySrc(node, RATING_SECONDARY_URL, false);
    EXPECT_EQ(ratingLayoutProperty->GetSecondaryImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(),
        RATING_SECONDARY_URL);
}

/**
 * @tc.name: RatingModelTest007
 * @tc.desc: Test SetBackgroundSrc.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test SetBackgroundSrc.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetBackgroundSrc(node, RATING_BACKGROUND_URL, true);
    EXPECT_EQ(ratingLayoutProperty->GetBackgroundImageSourceInfo(), std::nullopt);
}

/**
 * @tc.name: RatingModelTest008
 * @tc.desc: Test SetBackgroundSrc without flag.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test SetBackgroundSrc.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetBackgroundSrc(node, RATING_BACKGROUND_URL, false);
    EXPECT_EQ(ratingLayoutProperty->GetBackgroundImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(),
        RATING_BACKGROUND_URL);
}

/**
 * @tc.name: RatingModelTest009
 * @tc.desc: Test SetBuilderFunc.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);

    std::string result;
    /**
     * @tc.steps: step2. Create RatingBuilderFunc and test a node with rating star 1.
     */
    auto func = [&result](RatingConfiguration config) -> RefPtr<FrameNode> {
        result = TEST_RESULT_FIRST;
        RatingModelNG rating;
        rating.Create();
        rating.SetStars(RATING_STAR_NUM);
        auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
        return frameNode;
    };

    /**
     * @tc.steps: step3. Set paramaters to pattern Builderfunc.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetBuilderFunc(node, func);
    auto firstNode = ratingPattern->BuildContentModifierNode();

    EXPECT_EQ(result, TEST_RESULT_FIRST);
    EXPECT_EQ("Rating", firstNode->GetTag());
    auto layoutProperty = firstNode->GetLayoutProperty<RatingLayoutProperty>();
    EXPECT_EQ(layoutProperty->GetStars().value(), RATING_STAR_NUM);
}

/**
 * @tc.name: RatingModelTest010
 * @tc.desc: Test SetChangeValue.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetRatingScore(RATING_SCORE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating renderProperty.
     */
    auto ratingRenderProperty = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(ratingRenderProperty, nullptr);

    /**
     * @tc.steps: step3. test SetChangeValue.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetChangeValue(node, RATING_SCORE_3);
    EXPECT_EQ(ratingRenderProperty->GetRatingScore().value_or(DEFAULT_RATING_SCORE), RATING_SCORE_3);
}

/**
 * @tc.name: RatingModelTest011
 * @tc.desc: Test SetRatingOptions.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating renderProperty.
     */
    auto ratingRenderProperty = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(ratingRenderProperty, nullptr);
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test SetRatingOptions.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetRatingOptions(node, RATING_SCORE, RATING_INDICATOR);
    EXPECT_EQ(ratingRenderProperty->GetRatingScore().value_or(DEFAULT_RATING_SCORE), RATING_SCORE);
    EXPECT_EQ(ratingLayoutProperty->GetIndicator().value_or(false), RATING_INDICATOR);
}

/**
 * @tc.name: RatingModelTest012
 * @tc.desc: Test SetOnChange.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test SetOnChange.
     * @tc.expected: step3. the property value meet expectations.
     */
    std::string unknownRatingScore;
    auto onChange = [&unknownRatingScore](const std::string& ratingScore) { unknownRatingScore = ratingScore; };
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::SetOnChange(node, onChange);
    auto eventHub = frameNode->GetEventHub<RatingEventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_NE(eventHub->changeEvent_, nullptr);
}

/**
 * @tc.name: RatingModelTest013
 * @tc.desc: Test UpdateStarStyleImage set background.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test UpdateStarStyleImage.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::UpdateStarStyleImage(node, RatingUriType::BACKGROUND_URI, RATING_BACKGROUND_URL);
    EXPECT_EQ(ratingLayoutProperty->GetBackgroundImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(),
        RATING_BACKGROUND_URL);
}

/**
 * @tc.name: RatingModelTest014
 * @tc.desc: Test UpdateStarStyleImage set foreground.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test UpdateStarStyleImage.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::UpdateStarStyleImage(node, RatingUriType::FOREGROUND_URI, RATING_FOREGROUND_URL);
    EXPECT_EQ(ratingLayoutProperty->GetForegroundImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(),
        RATING_FOREGROUND_URL);
}

/**
 * @tc.name: RatingModelTest015
 * @tc.desc: Test UpdateStarStyleImage set secondary.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test UpdateStarStyleImage.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::UpdateStarStyleImage(node, RatingUriType::SECONDARY_URI, RATING_SECONDARY_URL);
    EXPECT_EQ(ratingLayoutProperty->GetSecondaryImageSourceInfo().value_or(ImageSourceInfo("")).GetSrc(),
        RATING_SECONDARY_URL);
}

/**
 * @tc.name: RatingModelTest016
 * @tc.desc: Test UpdateStarStyleImage set invalid.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModelTest016, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create RatingModelNG.
     */
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetStars(DEFAULT_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    EXPECT_TRUE(frameNode != nullptr && frameNode->GetTag() == V2::RATING_ETS_TAG);
    auto ratingPattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(ratingPattern, nullptr);
    /**
     * @tc.steps: step2. create rating layoutProperty.
     */
    auto ratingLayoutProperty = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(ratingLayoutProperty, nullptr);

    /**
     * @tc.steps: step3. test UpdateStarStyleImage.
     * @tc.expected: step3. the property value meet expectations.
     */
    auto node = AceType::RawPtr(frameNode);
    ASSERT_NE(node, nullptr);
    RatingModelNG::UpdateStarStyleImage(node, static_cast<RatingUriType>(-1), RATING_SECONDARY_URL);
    EXPECT_EQ(ratingLayoutProperty->GetSecondaryImageSourceInfo(), std::nullopt);
}

// ===================== Branch coverage supplements (event / focus / paint / dump / builder) =====================
// These tests target specific branches in rating_pattern.cpp that were not previously covered.

namespace {
// Build a non-indicator Rating frame node with stars/stepSize set and return its host frame node.
RefPtr<FrameNode> CreateRatingNodeForBranch(int32_t stars = DEFAULT_STAR_NUM, double stepSize = DEFAULT_STEP_SIZE)
{
    RatingModelNG rating;
    rating.Create();
    rating.SetIndicator(RATING_INDICATOR_FALSE);
    rating.SetStepSize(stepSize);
    rating.SetStars(stars);
    return AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
}

// Give the host a non-empty content rect so content-dependent handlers do not early-return.
void SetupContentRect(const RefPtr<FrameNode>& frameNode, float width = 300.0f, float height = 60.0f)
{
    auto geoNode = frameNode->GetGeometryNode();
    ASSERT_NE(geoNode, nullptr);
    geoNode->content_ = std::make_unique<GeometryProperty>();
    geoNode->content_->SetSize(SizeF(width, height));
    geoNode->content_->SetOffset(OffsetF(0.0f, 0.0f));
    geoNode->SetContentSize(SizeF(width, height));
    geoNode->SetFrameSize(SizeF(width, height));
}
} // namespace

/**
 * @tc.name: RatingCheckImageInfoHasChangedOrNot001
 * @tc.desc: Cover CheckImageInfoHasChangedOrNot theme/non-theme branches for each imageFlag + default.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingCheckImageInfoHasChangedOrNot001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);

    // foreground (0b001): non-theme branch reads from layout property.
    pattern->isForegroundImageInfoFromTheme_ = false;
    pattern->CheckImageInfoHasChangedOrNot(RATING_FOREGROUND_FLAG, ImageSourceInfo(""), RATING_IMAGE_LOAD_SUCCESS);

    // secondary (0b010): theme branch (isSecondaryImageInfoFromTheme_ == true) + ImageDataFailed tag.
    pattern->isSecondaryImageInfoFromTheme_ = true;
    pattern->secondaryImageSourceInfo_ = ImageSourceInfo(RATING_SECONDARY_URL);
    pattern->CheckImageInfoHasChangedOrNot(
        RATING_SECONDARY_FLAG, ImageSourceInfo(RATING_SECONDARY_URL), RATING_IMAGE_LOAD_FAILED);

    // background (0b100): theme branch + ImageDataFailed tag.
    pattern->isBackgroundImageInfoFromTheme_ = true;
    pattern->backgroundImageSourceInfo_ = ImageSourceInfo(RATING_BACKGROUND_URL);
    pattern->CheckImageInfoHasChangedOrNot(
        RATING_BACKGROUND_FLAG, ImageSourceInfo(RATING_BACKGROUND_URL), RATING_IMAGE_LOAD_FAILED);

    // default branch: unknown flag is a no-op.
    pattern->CheckImageInfoHasChangedOrNot(INVALID_IMAGE_FLAG, ImageSourceInfo(""), RATING_IMAGE_LOAD_FAILED);
    EXPECT_TRUE(pattern->isSecondaryImageInfoFromTheme_);
}

/**
 * @tc.name: RatingCreateLoadFailCallback001
 * @tc.desc: Cover CreateLoadFailCallback: the returned task upgrades the pattern and runs the body.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingCreateLoadFailCallback001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);

    auto failForeground = pattern->CreateLoadFailCallback(RATING_FOREGROUND_FLAG);
    ASSERT_TRUE(failForeground);
    failForeground(ImageSourceInfo(RATING_FOREGROUND_URL), "msg", ImageErrorInfo());

    auto failSecondary = pattern->CreateLoadFailCallback(RATING_SECONDARY_FLAG);
    ASSERT_TRUE(failSecondary);
    failSecondary(ImageSourceInfo(RATING_SECONDARY_URL), "msg", ImageErrorInfo());

    auto failBackground = pattern->CreateLoadFailCallback(RATING_BACKGROUND_FLAG);
    ASSERT_TRUE(failBackground);
    failBackground(ImageSourceInfo(RATING_BACKGROUND_URL), "msg", ImageErrorInfo());
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: RatingCreateNodePaintMethodBranch001
 * @tc.desc: Cover CreateNodePaintMethod not-all-static / all-static branches and RTL reverse branch.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingCreateNodePaintMethodBranch001, TestSize.Level1)
{
    RatingModelNG rating;
    rating.Create();
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetRatingScore(RATING_SCORE);
    rating.SetStars(RATING_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);

    // Initialize image loading contexts + canvases (mirrors RatingPaintPropertyTest001).
    pattern->OnImageLoadSuccess(RATING_FOREGROUND_FLAG);
    pattern->OnImageLoadSuccess(RATING_SECONDARY_FLAG);
    pattern->OnImageLoadSuccess(RATING_BACKGROUND_FLAG);
    ASSERT_NE(pattern->foregroundImageLoadingCtx_, nullptr);

    // Branch: not all static -> SetNeedDraw(true).
    auto nonStatic = []() {
        auto img = AceType::MakeRefPtr<MockCanvasImage>();
        EXPECT_CALL(*img, IsStatic()).WillRepeatedly(Return(false));
        return img;
    };
    pattern->foregroundImageCanvas_ = nonStatic();
    pattern->secondaryImageCanvas_ = nonStatic();
    pattern->backgroundImageCanvas_ = nonStatic();
    EXPECT_NE(pattern->CreateNodePaintMethod(), nullptr);

    // Branch: all static -> SetNeedDraw skipped.
    auto staticImg = []() {
        auto img = AceType::MakeRefPtr<MockCanvasImage>();
        EXPECT_CALL(*img, IsStatic()).WillRepeatedly(Return(true));
        return img;
    };
    pattern->foregroundImageCanvas_ = staticImg();
    pattern->secondaryImageCanvas_ = staticImg();
    pattern->backgroundImageCanvas_ = staticImg();
    EXPECT_NE(pattern->CreateNodePaintMethod(), nullptr);

    // Branch: RTL direction -> paint method reverse_ is true.
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateLayoutDirection(TextDirection::RTL);
    auto pmRtl = AceType::DynamicCast<RatingPaintMethod>(pattern->CreateNodePaintMethod());
    ASSERT_NE(pmRtl, nullptr);
    EXPECT_TRUE(pmRtl->reverse_);
}

/**
 * @tc.name: RatingConstrainsRatingScoreBranch001
 * @tc.desc: Cover ConstrainsRatingScore: stars<=0, score<=0, stepSize>stars reset branches.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingConstrainsRatingScoreBranch001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    // Branch: HasStars && value <= 0 -> reset to theme star num.
    layoutProp->UpdateStars(0);
    pattern->ConstrainsRatingScore(layoutProp);
    EXPECT_EQ(layoutProp->GetStarsValue(pattern->themeStarNum_), pattern->themeStarNum_);

    // Branch: ratingScore <= 0 -> reset to theme score.
    renderProp->UpdateRatingScore(-1.0);
    pattern->ConstrainsRatingScore(layoutProp);

    // Branch: stepSize > stars -> reset to theme step.
    renderProp->UpdateStepSize(pattern->themeStarNum_ + 5);
    pattern->ConstrainsRatingScore(layoutProp);
    EXPECT_LE(renderProp->GetStepSizeValue(pattern->themeStepSize_), pattern->themeStarNum_);
}

/**
 * @tc.name: RatingRecalcScoreBranch001
 * @tc.desc: Cover RecalculatedRatingScoreBasedOnEventPoint LTR + RTL direction branches.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingRecalcScoreBranch001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch(DEFAULT_STAR_NUM, DEFAULT_STEP_SIZE);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupContentRect(frameNode);
    pattern->singleStarWidth_ = 60.0f;
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    // LTR: touchLocationX = 150 - Left() = 150 -> score 2.5.
    renderProp->UpdateRatingScore(0.0);
    pattern->RecalculatedRatingScoreBasedOnEventPoint(150.0, false);
    EXPECT_DOUBLE_EQ(renderProp->GetRatingScoreValue(0.0), 2.5);

    // RTL branch: touchLocationX = Right() - eventPointX = 300 - 150 = 150.
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateLayoutDirection(TextDirection::RTL);
    renderProp->UpdateRatingScore(0.0);
    pattern->RecalculatedRatingScoreBasedOnEventPoint(150.0, true);
    EXPECT_DOUBLE_EQ(renderProp->GetRatingScoreValue(0.0), 2.5);
}

/**
 * @tc.name: RatingHandleDragUpdate001
 * @tc.desc: Cover HandleDragUpdate non-indicator path and indicator early-return.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingHandleDragUpdate001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupContentRect(frameNode);
    pattern->singleStarWidth_ = 60.0f;
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    renderProp->UpdateRatingScore(0.0);

    GestureEvent info;
    info.SetLocalLocation(Offset(150.0, 0.0));
    pattern->HandleDragUpdate(info); // non-indicator -> RecalculatedRatingScoreBasedOnEventPoint(x, true)

    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateIndicator(true);
    pattern->HandleDragUpdate(info); // indicator -> early return
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: RatingFireChangeEvent001
 * @tc.desc: Cover FireChangeEvent body: fires onChange and updates lastRatingScore_.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingFireChangeEvent001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = frameNode->GetEventHub<RatingEventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    renderProp->UpdateRatingScore(2.5);

    bool fired = false;
    eventHub->SetOnChangeEvent([&fired](const std::string&) { fired = true; });
    pattern->FireChangeEvent();
    EXPECT_TRUE(fired);
    EXPECT_DOUBLE_EQ(pattern->lastRatingScore_, 2.5);
}

/**
 * @tc.name: RatingHandleDragEnd001
 * @tc.desc: Cover HandleDragEnd non-indicator (FireChangeEvent) and indicator early-return.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingHandleDragEnd001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = frameNode->GetEventHub<RatingEventHub>();
    ASSERT_NE(eventHub, nullptr);
    bool fired = false;
    eventHub->SetOnChangeEvent([&fired](const std::string&) { fired = true; });

    pattern->HandleDragEnd(); // non-indicator -> FireChangeEvent
    EXPECT_TRUE(fired);

    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateIndicator(true);
    fired = false;
    pattern->HandleDragEnd(); // indicator -> early return
    EXPECT_FALSE(fired);
}

/**
 * @tc.name: RatingInitPanAndTouchEvent001
 * @tc.desc: Cover InitPanEvent / InitTouchEvent lambda-creation branches and idempotent guards.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingInitPanAndTouchEvent001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    pattern->InitPanEvent(gestureHub);
    EXPECT_NE(pattern->panEvent_, nullptr);
    pattern->InitPanEvent(gestureHub); // already set -> CHECK guard returns
    EXPECT_NE(pattern->panEvent_, nullptr);

    pattern->InitTouchEvent(gestureHub);
    EXPECT_NE(pattern->touchEvent_, nullptr);
    pattern->InitTouchEvent(gestureHub); // already set -> CHECK guard returns
    EXPECT_NE(pattern->touchEvent_, nullptr);
}

/**
 * @tc.name: RatingHandleTouchUpDown001
 * @tc.desc: Cover HandleTouchDown (PRESS) and HandleTouchUp (NONE) plus indicator guard.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingHandleTouchUpDown001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupContentRect(frameNode);
    pattern->singleStarWidth_ = 60.0f;

    pattern->HandleTouchDown(Offset(150.0, 0.0));
    EXPECT_EQ(pattern->state_, RatingModifier::RatingAnimationType::PRESS);
    pattern->HandleTouchUp();
    EXPECT_EQ(pattern->state_, RatingModifier::RatingAnimationType::NONE);

    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateIndicator(true);
    pattern->HandleTouchDown(Offset(150.0, 0.0)); // indicator -> early return
    pattern->HandleTouchUp();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: RatingHandleClickNegative001
 * @tc.desc: Cover HandleClick negative-eventPointX early-return and indicator guard.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingHandleClickNegative001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    renderProp->UpdateRatingScore(0.0);

    GestureEvent info;
    info.SetLocalLocation(Offset(-10.0, 0.0));
    pattern->HandleClick(info); // Negative(eventPointX) -> early return
    EXPECT_DOUBLE_EQ(renderProp->GetRatingScoreValue(0.0), 0.0);

    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateIndicator(true);
    pattern->HandleClick(info); // indicator -> early return
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: RatingInitClickEvent001
 * @tc.desc: Cover InitClickEvent ClickEvent lambda-creation branch and idempotent guard.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingInitClickEvent001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    pattern->InitClickEvent(gestureHub);
    EXPECT_NE(pattern->clickEvent_, nullptr);
    pattern->InitClickEvent(gestureHub); // already set -> CHECK guard returns
    EXPECT_NE(pattern->clickEvent_, nullptr);
}

/**
 * @tc.name: RatingGetInnerFocusPaintRect001
 * @tc.desc: Cover GetInnerFocusPaintRect body (content rect + RTL) for both directions.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingGetInnerFocusPaintRect001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    SetupContentRect(frameNode);
    pattern->singleStarWidth_ = 60.0f;
    pattern->focusRatingScore_ = 2.0;
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    RoundRect paintRect;
    pattern->GetInnerFocusPaintRect(paintRect);

    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateLayoutDirection(TextDirection::RTL);
    pattern->GetInnerFocusPaintRect(paintRect); // reverse branch
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: RatingGetFocusRectRadius001
 * @tc.desc: Cover GetFocusRectRadius null-modifier guard and non-circle radius branch.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingGetFocusRectRadius001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);

    pattern->ratingModifier_ = nullptr;
    float focusSpace = 0.0f;
    EXPECT_FLOAT_EQ(pattern->GetFocusRectRadius(layoutProp, focusSpace), 0.0f);

    pattern->ratingModifier_ = AceType::MakeRefPtr<RatingModifier>();
    float space2 = 0.0f;
    float radius = pattern->GetFocusRectRadius(layoutProp, space2);
    EXPECT_GE(radius, 0.0f);
}

/**
 * @tc.name: RatingInitOnKeyEvent001
 * @tc.desc: Cover InitOnKeyEvent: registers the four focus-hub callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingInitOnKeyEvent001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto focusHub = frameNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);

    pattern->InitOnKeyEvent(focusHub);
    EXPECT_EQ(focusHub->GetFocusType(), FocusType::NODE);

    KeyEvent event;
    event.action = KeyAction::DOWN;
    event.code = KeyCode::KEY_DPAD_RIGHT;
    EXPECT_TRUE(pattern->OnKeyEvent(event));
}

/**
 * @tc.name: RatingOnFocusAndIsFocusActive001
 * @tc.desc: Cover OnFocusEvent (GetIsFocusActive branch) and AddIsFocusActiveUpdateEvent lambda.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingOnFocusAndIsFocusActive001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ratingModifier_ = AceType::MakeRefPtr<RatingModifier>();
    pattern->OnAttachToFrameNode(); // sets pipelineContext_
    ASSERT_NE(pattern->pipelineContext_, nullptr);

    pattern->AddIsFocusActiveUpdateEvent();
    EXPECT_TRUE(pattern->isFocusActiveUpdateEvent_);
    pattern->isFocusActiveUpdateEvent_(true); // invokes SetModifierFocus(true)
    EXPECT_TRUE(pattern->isfocus_);

    pattern->OnFocusEvent(); // GetIsFocusActive branch
    EXPECT_NE(pattern->pipelineContext_, nullptr);
}

/**
 * @tc.name: RatingSetRatingScoreDisabled001
 * @tc.desc: Cover SetRatingScore !enabled early-return and enabled update path.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingSetRatingScoreDisabled001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);

    // Establish a known baseline score (OnModifyDone may have already set one via ConstrainsRatingScore).
    renderProp->UpdateRatingScore(0.0);
    eventHub->SetEnabled(false);
    pattern->SetRatingScore(3.0); // !enabled -> early return, score unchanged
    EXPECT_DOUBLE_EQ(renderProp->GetRatingScoreValue(-1.0), 0.0);

    eventHub->SetEnabled(true);
    pattern->SetRatingScore(3.0); // enabled -> UpdateRatingScore(3.0) + ConstrainsRatingScore
    EXPECT_DOUBLE_EQ(renderProp->GetRatingScoreValue(-1.0), 3.0);
}

/**
 * @tc.name: RatingAccessibilityActionScroll001
 * @tc.desc: Cover SetAccessibilityAction lambda registration and HandleActionScroll forward/backward + guard.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingAccessibilityActionScroll001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto accessibilityProperty = frameNode->GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);
    pattern->SetAccessibilityAction();

    AccessibilityActionOptions opts;
    opts.scrollStep = 1;
    accessibilityProperty->SetAccessibilityActionOptions(opts);
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    renderProp->UpdateRatingScore(0.0);
    renderProp->UpdateStepSize(0.5);

    pattern->HandleActionScroll(1); // newScore = 0.5 != 0 -> substantive path
    EXPECT_DOUBLE_EQ(renderProp->GetRatingScoreValue(0.0), 0.5);
    pattern->HandleActionScroll(-1); // newScore = 0.0 != 0.5 -> substantive path
    EXPECT_DOUBLE_EQ(renderProp->GetRatingScoreValue(0.0), 0.0);

    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateIndicator(true);
    pattern->HandleActionScroll(1); // indicator -> early return
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: RatingInitMouseEventAndHandle001
 * @tc.desc: Cover InitMouseEvent lambda creation, HandleHoverEvent, HandleMouseEvent.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingInitMouseEventAndHandle001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->InitMouseEvent();
    EXPECT_NE(pattern->mouseEvent_, nullptr);
    EXPECT_NE(pattern->hoverEvent_, nullptr);
    pattern->InitMouseEvent(); // both set -> CHECK guard returns

    pattern->HandleHoverEvent(true);
    EXPECT_TRUE(pattern->isHover_);
    pattern->HandleHoverEvent(false);
    EXPECT_FALSE(pattern->isHover_);

    // HandleMouseEvent: requires isHover_ true + non-indicator + content.
    pattern->HandleHoverEvent(true);
    SetupContentRect(frameNode);
    pattern->singleStarWidth_ = 60.0f;
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    renderProp->UpdateRatingScore(0.0);
    MouseInfo info;
    pattern->HandleMouseEvent(info);
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: RatingOnModifyDoneCallback001
 * @tc.desc: Cover OnModifyDone build-finish callback registration branch.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingOnModifyDoneCallback001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnModifyDone(); // runs through AddBuildFinishCallBack(callback)
    EXPECT_EQ(pattern->imageReadyStateCode_, 0);
    EXPECT_EQ(pattern->imageSuccessStateCode_, 0);
}

/**
 * @tc.name: RatingHandleEnabled001
 * @tc.desc: Cover HandleEnabled content-modifier early-return and opacity-update path.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingHandleEnabled001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->contentModifierNode_ = frameNode; // UseContentModifier() == true -> early return
    pattern->HandleEnabled();
    EXPECT_TRUE(pattern->UseContentModifier());

    pattern->contentModifierNode_ = nullptr; // -> opacity update path
    pattern->HandleEnabled();
    EXPECT_FALSE(pattern->UseContentModifier());
}

/**
 * @tc.name: RatingSetRedrawCallback001
 * @tc.desc: Cover SetRedrawCallback lambda registration and invocation.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingSetRedrawCallback001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto image = AceType::MakeRefPtr<MockCanvasImage>();
    ASSERT_NE(image, nullptr);

    pattern->SetRedrawCallback(image);
    EXPECT_TRUE(image->redrawCallback_);
    image->redrawCallback_(); // upgrades host -> MarkNeedRenderOnly, must not crash
}

/**
 * @tc.name: RatingDumpInfo001
 * @tc.desc: Cover DumpInfo Has* description branches.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingDumpInfo001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderProp = frameNode->GetPaintProperty<RatingRenderProperty>();
    ASSERT_NE(renderProp, nullptr);
    renderProp->UpdateRatingScore(2.5);
    renderProp->UpdateStepSize(0.5);
    auto layoutProp = frameNode->GetLayoutProperty<RatingLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateIndicator(false);
    layoutProp->UpdateStars(DEFAULT_STAR_NUM);
    pattern->DumpInfo();
    EXPECT_NE(pattern, nullptr);
}

/**
 * @tc.name: RatingFireBuilderBranch001
 * @tc.desc: Cover FireBuilder: no makeFunc_ early-return and makeFunc_-set attach path.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingFireBuilderBranch001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<RatingPattern>();
    ASSERT_NE(pattern, nullptr);

    pattern->makeFunc_ = std::nullopt;
    pattern->FireBuilder(); // no makeFunc_ -> BuildContentModifierNode returns nullptr, early return
    EXPECT_FALSE(pattern->contentModifierNode_);

    auto builder = [](RatingConfiguration) -> RefPtr<FrameNode> {
        RatingModelNG rating;
        rating.Create();
        rating.SetStars(1);
        return AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    };
    pattern->SetBuilderFunc(builder);
    pattern->FireBuilder(); // makeFunc_ set -> BuildContentModifierNode builds + attaches node
    EXPECT_NE(pattern->contentModifierNode_, nullptr);

    pattern->SetBuilderFunc(nullptr); // reset makeFunc_ + OnModifyDone
    pattern->FireBuilder(); // removes content modifier
    EXPECT_FALSE(pattern->contentModifierNode_);
}

// ===================== RatingModifier branch coverage supplements =====================

namespace {
// Build a RatingModifier whose image canvases are populated (via OnImageLoadSuccess + CreateNodePaintMethod),
// mirroring RatingPaintPropertyTest001. Returns the host frame node + the modifier.
std::pair<RefPtr<FrameNode>, RefPtr<RatingModifier>> BuildModifierWithCanvases()
{
    RatingModelNG rating;
    rating.Create();
    rating.SetStepSize(DEFAULT_STEP_SIZE);
    rating.SetRatingScore(RATING_SCORE);
    rating.SetStars(RATING_STAR_NUM);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    auto pattern = frameNode->GetPattern<RatingPattern>();
    pattern->OnImageLoadSuccess(RATING_FOREGROUND_FLAG);
    pattern->OnImageLoadSuccess(RATING_SECONDARY_FLAG);
    pattern->OnImageLoadSuccess(RATING_BACKGROUND_FLAG);
    pattern->CreateNodePaintMethod(); // creates ratingModifier_ and updates its canvases
    return { frameNode, pattern->ratingModifier_ };
}

// Permissive canvas expectations so any draw path runs without strict-count failures.
void ExpectCanvasPermissive(OHOS::Ace::Testing::MockCanvas& mockCanvas)
{
    EXPECT_CALL(mockCanvas, Save()).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, Restore()).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, ClipRect(_, _, _)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, ClipRoundRectImpl(_, _, _)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DetachBrush()).WillRepeatedly(ReturnRef(mockCanvas));
    EXPECT_CALL(mockCanvas, DrawRoundRect(_)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, DrawBackground(_)).WillRepeatedly(Return());
    EXPECT_CALL(mockCanvas, DrawCircle(_, _)).WillRepeatedly(Return());
}

// Install a theme manager returning a RatingTheme with the given circle/cancel flags; return the prior manager.
RefPtr<MockThemeManager> InstallRatingTheme(bool isCircleRadius, double cancelAnimation)
{
    auto ratingTheme = AceType::MakeRefPtr<RatingTheme>();
    ratingTheme->isCircleRadius_ = isCircleRadius;
    ratingTheme->cancelAnimation_ = cancelAnimation;
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly([ratingTheme](ThemeType type) -> RefPtr<Theme> {
            if (type == RatingTheme::TypeId()) {
                return ratingTheme;
            }
            if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            }
            return nullptr;
        });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([ratingTheme](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == RatingTheme::TypeId()) {
                return ratingTheme;
            }
            if (type == IconTheme::TypeId()) {
                return AceType::MakeRefPtr<IconTheme>();
            }
            return nullptr;
        });
    auto pipeline = MockPipelineContext::GetCurrent();
    auto prior = AceType::DynamicCast<MockThemeManager>(pipeline->themeManager_);
    pipeline->SetThemeManager(themeManager);
    return prior;
}
} // namespace

/**
 * @tc.name: RatingModifierGetTouchStar001
 * @tc.desc: Cover GetTouchStar integer/decimal drawScore and reverse branches.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModifierGetTouchStar001, TestSize.Level1)
{
    auto modifier = AceType::MakeRefPtr<RatingModifier>();
    ASSERT_NE(modifier, nullptr);
    modifier->SetStartNum(5);

    // drawScore integer (3.0): drawNum = 3 - 1 = 2.
    modifier->SetDrawScore(3.0);
    EXPECT_EQ(modifier->GetTouchStar(), 2);

    // drawScore decimal (3.5): drawNum = ceil(3.5) - 1 = 3.
    modifier->SetDrawScore(3.5);
    EXPECT_EQ(modifier->GetTouchStar(), 3);

    // reverse branch: touchStar = starNum - drawNum - 1 = 5 - 3 - 1 = 1.
    modifier->SetReverse(true);
    EXPECT_EQ(modifier->GetTouchStar(), 1);
    modifier->SetReverse(false);

    // drawScore 0: drawNum = fmax(-1, 0) = 0.
    modifier->SetDrawScore(0.0);
    EXPECT_EQ(modifier->GetTouchStar(), 0);
}

/**
 * @tc.name: RatingModifierPaintBoardCircle001
 * @tc.desc: Cover PaintBoard isSquare + RSPoint centerPt (DrawCircle) branches via a circle-radius theme.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModifierPaintBoardCircle001, TestSize.Level1)
{
    // Custom theme: isCircleRadius_ true + cancelAnimation_ truthy -> circle board path.
    auto prior = InstallRatingTheme(true, 1.0);

    auto [frameNode, modifier] = BuildModifierWithCanvases();
    ASSERT_NE(modifier, nullptr);
    modifier->SetStartNum(5);
    modifier->SetContentSize(SizeF(100.0f, 20.0f)); // singleStarWidth=20 == singleStarHeight=20 -> isSquare
    modifier->SetContentOffset(OffsetF(0.0f, 0.0f));
    modifier->SetImageInfoFromTheme(true);
    modifier->SetDrawScore(3.0);
    modifier->touchStar_->Set(2); // touchStar in [0, 5)

    auto mockCanvas = OHOS::Ace::Testing::MockCanvas();
    ExpectCanvasPermissive(mockCanvas);
    EXPECT_CALL(mockCanvas, DrawCircle(_, _)).Times(AtLeast(1)); // circle branch
    DrawingContext context = { mockCanvas, 100.0f, 20.0f };
    modifier->PaintBoard(context);

    MockPipelineContext::GetCurrent()->SetThemeManager(prior); // restore
}

/**
 * @tc.name: RatingModifierPaintStarFocus001
 * @tc.desc: Cover PaintStar backgroundFocusPainter (focus) and secondaryImagePainter (else) branches.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModifierPaintStarFocus001, TestSize.Level1)
{
    auto [frameNode, modifier] = BuildModifierWithCanvases();
    ASSERT_NE(modifier, nullptr);
    modifier->SetStartNum(5);
    modifier->SetContentSize(SizeF(100.0f, 20.0f));
    modifier->SetContentOffset(OffsetF(0.0f, 0.0f));
    modifier->SetImageInfoFromTheme(true);
    modifier->backgroundImageFocusCanvas_ = modifier->backgroundImageCanvas_; // non-null focus canvas

    // drawScore decimal (3.5) -> secondaryImageRepeatNum != 0.
    modifier->SetDrawScore(3.5);

    // Focus branch: backgroundImageFocusCanvas_ != nullptr && isImageInfoFromTheme_ && isFocus_.
    modifier->isFocus_ = true;
    auto canvas1 = OHOS::Ace::Testing::MockCanvas();
    ExpectCanvasPermissive(canvas1);
    DrawingContext ctx1 = { canvas1, 100.0f, 20.0f };
    modifier->PaintStar(ctx1);

    // Else branch: isFocus_ false -> secondaryImagePainter.DrawImage.
    modifier->isFocus_ = false;
    auto canvas2 = OHOS::Ace::Testing::MockCanvas();
    ExpectCanvasPermissive(canvas2);
    DrawingContext ctx2 = { canvas2, 100.0f, 20.0f };
    modifier->PaintStar(ctx2);
    EXPECT_NE(modifier, nullptr);
}

/**
 * @tc.name: RatingModifierPaintReverseStarFocus001
 * @tc.desc: Cover PaintReverseStar backgroundFocusPainter branches (focus-style first star + isFocus ternary).
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModifierPaintReverseStarFocus001, TestSize.Level1)
{
    auto [frameNode, modifier] = BuildModifierWithCanvases();
    ASSERT_NE(modifier, nullptr);
    modifier->SetStartNum(5);
    modifier->SetContentSize(SizeF(100.0f, 20.0f));
    modifier->SetContentOffset(OffsetF(0.0f, 0.0f));
    modifier->SetImageInfoFromTheme(true);
    modifier->backgroundImageFocusCanvas_ = modifier->backgroundImageCanvas_;
    modifier->isNeedFocusStyle_ = true;

    // drawScore 0 -> foregroundImageRepeatNum 0; last background star focus branch.
    modifier->isFocus_ = true;
    modifier->SetDrawScore(0.0);
    auto canvas1 = OHOS::Ace::Testing::MockCanvas();
    ExpectCanvasPermissive(canvas1);
    DrawingContext ctx1 = { canvas1, 100.0f, 20.0f };
    modifier->PaintReverseStar(ctx1);

    // drawScore decimal -> secondaryImageRepeatNum != 0; isFocus_ ternary true -> backgroundFocusPainter.
    modifier->SetDrawScore(3.5);
    auto canvas2 = OHOS::Ace::Testing::MockCanvas();
    ExpectCanvasPermissive(canvas2);
    DrawingContext ctx2 = { canvas2, 100.0f, 20.0f };
    modifier->PaintReverseStar(ctx2);

    // isFocus_ false -> secondaryImagePainter branch of the ternary.
    modifier->isFocus_ = false;
    auto canvas3 = OHOS::Ace::Testing::MockCanvas();
    ExpectCanvasPermissive(canvas3);
    DrawingContext ctx3 = { canvas3, 100.0f, 20.0f };
    modifier->PaintReverseStar(ctx3);
    EXPECT_NE(modifier, nullptr);
}

/**
 * @tc.name: RatingModifierSetHoverState001
 * @tc.desc: Cover SetHoverState state_ assignment + all switch cases + same-state early return.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModifierSetHoverState001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto modifier = AceType::MakeRefPtr<RatingModifier>();
    ASSERT_NE(modifier, nullptr);

    modifier->SetHoverState(RatingModifier::RatingAnimationType::HOVER, frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::HOVER);
    modifier->SetHoverState(RatingModifier::RatingAnimationType::FOCUS, frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::FOCUS);
    modifier->SetHoverState(RatingModifier::RatingAnimationType::HOVERTOPRESS, frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::HOVERTOPRESS);
    modifier->SetHoverState(RatingModifier::RatingAnimationType::PRESSTOHOVER, frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::PRESSTOHOVER);
    modifier->SetHoverState(RatingModifier::RatingAnimationType::PRESS, frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::PRESS);
    modifier->SetHoverState(RatingModifier::RatingAnimationType::NONE, frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::NONE);

    // Same state -> early return (state_ unchanged).
    modifier->SetHoverState(RatingModifier::RatingAnimationType::NONE, frameNode);
    EXPECT_EQ(modifier->state_, RatingModifier::RatingAnimationType::NONE);
}

/**
 * @tc.name: RatingModifierSetBoardColor001
 * @tc.desc: Cover SetBoardColor null-host guard and valid-host animation path.
 * @tc.type: FUNC
 */
HWTEST_F(RatingTestNg, RatingModifierSetBoardColor001, TestSize.Level1)
{
    auto frameNode = CreateRatingNodeForBranch();
    ASSERT_NE(frameNode, nullptr);
    auto modifier = AceType::MakeRefPtr<RatingModifier>();
    ASSERT_NE(modifier, nullptr);

    // Null host -> CHECK_NULL_VOID early return.
    modifier->SetBoardColor(LinearColor(Color::WHITE), 100, Curves::FRICTION, nullptr);
    EXPECT_NE(modifier->boardColor_, nullptr);

    // Valid host -> AnimationUtils::Animate path sets boardColor_.
    modifier->SetBoardColor(LinearColor(Color::WHITE), 100, Curves::FRICTION, frameNode);
    EXPECT_NE(modifier->boardColor_, nullptr);
}
} // namespace OHOS::Ace::NG
