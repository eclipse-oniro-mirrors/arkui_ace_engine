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

#include "progress_test_ng.h"

#include "core/components_ng/pattern/progress/progress_model_ng.h"
#include "core/components_ng/pattern/progress/progress_model_static.h"

namespace OHOS::Ace::NG {
namespace {
constexpr double INIT_MIN = 0.0;
constexpr double INIT_CACHED = 0.0;
} // namespace

/**
 * @tc.name: ProgressModelNgProgressInitializeBattery
 * @tc.desc: Test model ng ProgressInitialize with linear capsule types and children states
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelNgProgressInitializeBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    EXPECT_TRUE(frameNode_->GetChildren().empty());
    EXPECT_FALSE(frameNode_->GetFocusHub()->IsFocusable());

    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    EXPECT_EQ(frameNode_->GetChildren().size(), 1UL);
    EXPECT_TRUE(frameNode_->GetFocusHub()->IsFocusable());

    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    EXPECT_EQ(frameNode_->GetChildren().size(), 1UL);

    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    EXPECT_TRUE(frameNode_->GetChildren().empty());

    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), INIT_MIN, VALUE_OF_PROGRESS,
        INIT_CACHED, 0.0, PROGRESS_TYPE_CAPSULE);
    EXPECT_EQ(frameNode_->GetChildren().size(), 1UL);
}

/**
 * @tc.name: ProgressModelNgCreateProgressModelNGBattery
 * @tc.desc: Test model ng CreateProgressModelNG stack create with capsule and linear types
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelNgCreateProgressModelNGBattery, TestSize.Level1)
{
    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(ElementRegister::GetInstance()->MakeUniqueId());
    ProgressModelNG::CreateProgressModelNG(INIT_MIN, VALUE_OF_PROGRESS, INIT_CACHED,
        MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    auto capsuleNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(capsuleNode, nullptr);
    EXPECT_EQ(capsuleNode->GetChildren().size(), 1UL);
    EXPECT_EQ(capsuleNode->GetTag(), V2::PROGRESS_ETS_TAG);
    auto capsulePattern = capsuleNode->GetPattern<ProgressPattern>();
    ASSERT_NE(capsulePattern, nullptr);
    EXPECT_NE(capsuleNode->GetPaintProperty<ProgressPaintProperty>(), nullptr);
    ViewStackProcessor::GetInstance()->Pop();

    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(ElementRegister::GetInstance()->MakeUniqueId());
    ProgressModelNG::CreateProgressModelNG(INIT_MIN, VALUE_OF_PROGRESS, INIT_CACHED,
        MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    auto linearNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(linearNode, nullptr);
    EXPECT_TRUE(linearNode->GetChildren().empty());
    ViewStackProcessor::GetInstance()->Pop();
}

/**
 * @tc.name: ProgressModelNgThemeScopeInitializeBattery
 * @tc.desc: Test model ng ProgressInitialize with theme scope id and type variants
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelNgThemeScopeInitializeBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    frameNode_->SetThemeScopeId(TOKEN_THEME_ID);
    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    EXPECT_TRUE(paintProperty_->HasColor());

    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_MOON);
    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    EXPECT_EQ(frameNode_->GetChildren().size(), 1UL);

    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_RING);
    EXPECT_TRUE(paintProperty_->HasBackgroundColor());
}


/**
 * @tc.name: ProgressModelNgSetValuePercentBattery
 * @tc.desc: Test model ng SetValue text percent path with zero and missing max value
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelNgSetValuePercentBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ProgressModelStatic::Initialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_EQ(frameNode_->GetChildren().size(), 1UL);
    ProgressModelNG model;

    paintProperty_->UpdateEnableShowText(true);
    pattern_->SetTextFromUser(false);
    model.SetValue(AceType::RawPtr(frameNode_), PROGRESS_MODEL_NG_VALUE);
    EXPECT_EQ(paintProperty_->GetValueValue(0.0), PROGRESS_MODEL_NG_VALUE);

    paintProperty_->UpdateMaxValue(0.0);
    model.SetValue(AceType::RawPtr(frameNode_), PROGRESS_MODEL_NG_VALUE);
    EXPECT_EQ(paintProperty_->GetValueValue(0.0), 0.0);

    paintProperty_->ResetMaxValue();
    model.SetValue(AceType::RawPtr(frameNode_), PROGRESS_MODEL_NG_VALUE);
    EXPECT_TRUE(paintProperty_->HasValue());
}


/**
 * @tc.name: ProgressModelNgResourceDimensionBattery
 * @tc.desc: Test model ng resource object dimension parse with valid percent and zero values
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelNgResourceDimensionBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ASSERT_NE(frameNode_, nullptr);
    ProgressModelNG modelNg;
    std::vector<ResourceObjectParams> goodList = { { .value = "10", .type = ResourceObjectParamType::STRING } };
    std::vector<ResourceObjectParams> percentList = { { .value = "10%", .type = ResourceObjectParamType::STRING } };
    std::vector<ResourceObjectParams> zeroList = { { .value = "0", .type = ResourceObjectParamType::STRING } };
    RefPtr<ResourceObject> resGood =
        AceType::MakeRefPtr<ResourceObject>(100000, 10007, goodList, "com.example.test", "entry", 100000);
    RefPtr<ResourceObject> resPercent =
        AceType::MakeRefPtr<ResourceObject>(100000, 10007, percentList, "com.example.test", "entry", 100000);
    RefPtr<ResourceObject> resZero =
        AceType::MakeRefPtr<ResourceObject>(100000, 10007, zeroList, "com.example.test", "entry", 100000);

    for (int i = static_cast<int>(JsProgressResourceType::LSStrokeWidth);
         i <= static_cast<int>(JsProgressResourceType::Text); ++i) {
        auto jsResourceType = static_cast<JsProgressResourceType>(i);
        modelNg.CreateWithResourceObj(AceType::RawPtr(frameNode_), jsResourceType, resGood);
        modelNg.CreateWithResourceObj(AceType::RawPtr(frameNode_), jsResourceType, resPercent);
        modelNg.CreateWithResourceObj(AceType::RawPtr(frameNode_), jsResourceType, resZero);
    }
    EXPECT_NE(frameNode_->GetPaintProperty<ProgressPaintProperty>(), nullptr);
}


/**
 * @tc.name: ProgressModelNgApiNineBattery
 * @tc.desc: Test model ng ProgressInitialize and CreateProgressModelNG under api nine min version
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelNgApiNineBattery, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetMinPlatformVersion(9);

    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelNG::ProgressInitialize(AceType::RawPtr(frameNode_), 0.0, VALUE_OF_PROGRESS,
        0.0, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    EXPECT_TRUE(frameNode_->GetChildren().empty());

    ViewStackProcessor::GetInstance()->StartGetAccessRecordingFor(ElementRegister::GetInstance()->MakeUniqueId());
    ProgressModelNG::CreateProgressModelNG(0.0, VALUE_OF_PROGRESS, 0.0,
        MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    auto capsuleNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(capsuleNode, nullptr);
    ViewStackProcessor::GetInstance()->Pop();

    paintProperty_->ResetValue();
    ProgressModelNG model;
    model.SetValue(AceType::RawPtr(frameNode_), PROGRESS_MODEL_NG_VALUE);
    EXPECT_TRUE(paintProperty_->HasValue());

    pipeline->SetMinPlatformVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
}

} // namespace OHOS::Ace::NG
