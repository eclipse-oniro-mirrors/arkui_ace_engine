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

#include "base/i18n/localization.h"
#include "core/components_ng/pattern/progress/progress_model_ng.h"

namespace OHOS::Ace::NG {

/**
 * @tc.name: ProgressModelNgStyleSetterBattery
 * @tc.desc: Test model ng style setters on capsule progress node
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelNgStyleSetterBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_NE(paintProperty_, nullptr);
    ProgressModelNG model;
    model.SetColor(FRONT_COLOR);
    EXPECT_TRUE(paintProperty_->HasColor());
    model.ResetColor();
    EXPECT_FALSE(paintProperty_->HasColor());

    model.SetBackgroundColor(BG_COLOR);
    EXPECT_TRUE(paintProperty_->HasBackgroundColor());
    model.ResetBackgroundColor();
    EXPECT_FALSE(paintProperty_->HasBackgroundColor());
    model.SetBackgroundColorByUser(true);

    model.SetGradientColor(Gradient());
    EXPECT_TRUE(paintProperty_->HasGradientColor());

    model.SetStrokeWidth(STROKE_WIDTH);
    EXPECT_TRUE(layoutProperty_->HasStrokeWidth());
    model.SetScaleCount(SCALE_COUNT);
    EXPECT_TRUE(paintProperty_->HasScaleCount());
    model.SetScaleWidth(SCALE_WIDTH);
    EXPECT_TRUE(paintProperty_->HasScaleWidth());
    model.SetBorderColor(BORDER_COLOR);
    EXPECT_TRUE(paintProperty_->HasBorderColor());
    model.SetBorderWidth(STROKE_WIDTH);
    EXPECT_TRUE(paintProperty_->HasBorderWidth());
    model.SetBorderRadius(STROKE_WIDTH);
    EXPECT_TRUE(paintProperty_->HasBorderRadius());
    model.ResetBorderRadius();
    EXPECT_FALSE(paintProperty_->HasBorderRadius());
    model.SetStrokeRadius(STROKE_WIDTH);
    EXPECT_TRUE(paintProperty_->HasStrokeRadius());
    model.ResetStrokeRadius();
    EXPECT_FALSE(paintProperty_->HasStrokeRadius());
}

/**
 * @tc.name: ProgressModelNgEffectSetterBattery
 * @tc.desc: Test model ng effect status and font setters on capsule progress node
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelNgEffectSetterBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_NE(paintProperty_, nullptr);
    ProgressModelNG model;
    model.SetSmoothEffect(true);
    EXPECT_TRUE(paintProperty_->GetEnableSmoothEffectValue(false));
    model.SetSweepingEffect(true);
    EXPECT_TRUE(paintProperty_->GetEnableScanEffectValue(false));
    model.SetLinearSweepingEffect(true);
    EXPECT_TRUE(paintProperty_->GetEnableLinearScanEffectValue(false));
    model.SetRingSweepingEffect(true);
    EXPECT_TRUE(paintProperty_->GetEnableRingScanEffectValue(false));
    model.SetPaintShadow(true);
    EXPECT_TRUE(paintProperty_->GetPaintShadowValue(false));
    model.SetProgressStatus(ProgressStatus::LOADING);
    EXPECT_TRUE(paintProperty_->HasProgressStatus());
    model.SetShowText(true);
    EXPECT_TRUE(paintProperty_->GetEnableShowTextValue(false));
    model.SetFontSize(STROKE_WIDTH);
    EXPECT_TRUE(paintProperty_->HasTextSize());
    model.SetFontColor(FRONT_COLOR);
    EXPECT_TRUE(paintProperty_->HasTextColor());
    model.SetFontWeight(FontWeight::BOLD);
    EXPECT_TRUE(paintProperty_->HasFontWeight());
    model.SetFontFamily(FONT_FAMILY);
    EXPECT_TRUE(paintProperty_->HasFontFamily());
    model.SetItalicFontStyle(Ace::FontStyle::ITALIC);
    EXPECT_TRUE(paintProperty_->HasItalicFontStyle());

    model.SetValue(PROGRESS_MODEL_NG_VALUE);
    EXPECT_EQ(paintProperty_->GetValueValue(0.0), PROGRESS_MODEL_NG_VALUE);
    model.SetValue(MAX_VALUE_OF_PROGRESS + VALUE_OF_PROGRESS);
    EXPECT_EQ(paintProperty_->GetValueValue(0.0), MAX_VALUE_OF_PROGRESS);

    model.SetText(std::string("60%"));
    EXPECT_TRUE(paintProperty_->HasText());
    model.SetText(std::nullopt);
    model.SetValue(PROGRESS_MODEL_NG_VALUE);
    EXPECT_TRUE(paintProperty_->HasValue());
}

/**
 * @tc.name: ProgressModelNgResetAndFrameNodeSetterBattery
 * @tc.desc: Test model ng ResetBorderColor and frame node SetValue clamp paths
 * @tc.type: FUNC
 */
HWTEST_F(ProgressTestNg, ProgressModelNgResetAndFrameNodeSetterBattery, TestSize.Level1)
{
    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_LINEAR);
    ProgressModelNG linearModel;
    linearModel.ResetBorderColor();

    CreateProgress(VALUE_OF_PROGRESS, MAX_VALUE_OF_PROGRESS, PROGRESS_TYPE_CAPSULE);
    ASSERT_NE(paintProperty_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    ProgressModelNG model;
    model.SetBorderColor(BORDER_COLOR);
    EXPECT_TRUE(paintProperty_->HasBorderColor());
    model.ResetBorderColor();
    EXPECT_FALSE(paintProperty_->HasBorderColor());

    pattern_->SetTextFromUser(true);
    model.SetValue(AceType::RawPtr(frameNode_), PROGRESS_MODEL_NG_VALUE);
    EXPECT_EQ(paintProperty_->GetValueValue(0.0), PROGRESS_MODEL_NG_VALUE);
    model.SetValue(AceType::RawPtr(frameNode_), MAX_VALUE_OF_PROGRESS + VALUE_OF_PROGRESS);
    EXPECT_EQ(paintProperty_->GetValueValue(0.0), MAX_VALUE_OF_PROGRESS);

    pattern_->SetTextFromUser(false);
    model.SetValue(AceType::RawPtr(frameNode_), PROGRESS_MODEL_NG_VALUE);
    EXPECT_EQ(paintProperty_->GetValueValue(0.0), PROGRESS_MODEL_NG_VALUE);
}

} // namespace OHOS::Ace::NG
