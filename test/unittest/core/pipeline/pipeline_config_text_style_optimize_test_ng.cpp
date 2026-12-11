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

#include "test/unittest/core/pipeline/pipeline_context_test_ng.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace NG {

/**
 * @tc.name: ConfigTextStyleOptimizeFlag001
 * @tc.desc: SetRawConfigTextStyleOptimizeFlag(false) keeps the effective flag false,
 *           even when the FontManager fallbackLineSpacing style optimize flag is true.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, ConfigTextStyleOptimizeFlag001, TestSize.Level1)
{
    ASSERT_NE(context_, nullptr);
    auto fontManager = context_->GetFontManager();
    ASSERT_NE(fontManager, nullptr);

    bool backupRaw = context_->rawConfigTextStyleOptimizeFlag_;
    bool backupEffective = context_->configTextStyleOptimizeFlag_;
    bool backupFontFlag = fontManager->fallbackLineSpacingStyleOptimizeFlag_;
    fontManager->fallbackLineSpacingStyleOptimizeFlag_ = true;

    context_->SetRawConfigTextStyleOptimizeFlag(false);
    EXPECT_FALSE(context_->GetConfigTextStyleOptimizeFlag());

    context_->rawConfigTextStyleOptimizeFlag_ = backupRaw;
    context_->configTextStyleOptimizeFlag_ = backupEffective;
    fontManager->fallbackLineSpacingStyleOptimizeFlag_ = backupFontFlag;
}

/**
 * @tc.name: ConfigTextStyleOptimizeFlag002
 * @tc.desc: SetRawConfigTextStyleOptimizeFlag(true) with the FontManager
 *           fallbackLineSpacing style optimize flag false results in false.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, ConfigTextStyleOptimizeFlag002, TestSize.Level1)
{
    ASSERT_NE(context_, nullptr);
    auto fontManager = context_->GetFontManager();
    ASSERT_NE(fontManager, nullptr);

    bool backupRaw = context_->rawConfigTextStyleOptimizeFlag_;
    bool backupEffective = context_->configTextStyleOptimizeFlag_;
    bool backupFontFlag = fontManager->fallbackLineSpacingStyleOptimizeFlag_;
    fontManager->fallbackLineSpacingStyleOptimizeFlag_ = false;

    context_->SetRawConfigTextStyleOptimizeFlag(true);
    EXPECT_FALSE(context_->GetConfigTextStyleOptimizeFlag());

    context_->rawConfigTextStyleOptimizeFlag_ = backupRaw;
    context_->configTextStyleOptimizeFlag_ = backupEffective;
    fontManager->fallbackLineSpacingStyleOptimizeFlag_ = backupFontFlag;
}

/**
 * @tc.name: ConfigTextStyleOptimizeFlag003
 * @tc.desc: SetRawConfigTextStyleOptimizeFlag(true) with the FontManager
 *           fallbackLineSpacing style optimize flag true results in true.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, ConfigTextStyleOptimizeFlag003, TestSize.Level1)
{
    ASSERT_NE(context_, nullptr);
    auto fontManager = context_->GetFontManager();
    ASSERT_NE(fontManager, nullptr);

    bool backupRaw = context_->rawConfigTextStyleOptimizeFlag_;
    bool backupEffective = context_->configTextStyleOptimizeFlag_;
    bool backupFontFlag = fontManager->fallbackLineSpacingStyleOptimizeFlag_;
    fontManager->fallbackLineSpacingStyleOptimizeFlag_ = true;

    context_->SetRawConfigTextStyleOptimizeFlag(true);
    EXPECT_TRUE(context_->GetConfigTextStyleOptimizeFlag());

    context_->rawConfigTextStyleOptimizeFlag_ = backupRaw;
    context_->configTextStyleOptimizeFlag_ = backupEffective;
    fontManager->fallbackLineSpacingStyleOptimizeFlag_ = backupFontFlag;
}

/**
 * @tc.name: ConfigTextStyleOptimizeFlag004
 * @tc.desc: SetRawConfigTextStyleOptimizeFlag(true) with no FontManager results in false.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, ConfigTextStyleOptimizeFlag004, TestSize.Level1)
{
    ASSERT_NE(context_, nullptr);

    bool backupRaw = context_->rawConfigTextStyleOptimizeFlag_;
    bool backupEffective = context_->configTextStyleOptimizeFlag_;
    auto backupFontManager = context_->fontManager_;

    context_->fontManager_ = nullptr;
    context_->SetRawConfigTextStyleOptimizeFlag(true);
    EXPECT_FALSE(context_->GetConfigTextStyleOptimizeFlag());

    context_->fontManager_ = backupFontManager;
    context_->rawConfigTextStyleOptimizeFlag_ = backupRaw;
    context_->configTextStyleOptimizeFlag_ = backupEffective;
}

/**
 * @tc.name: ConfigTextStyleOptimizeFlag005
 * @tc.desc: FontManager::UpdateStyleOptimizeFlagInCurrentLanguage refreshes the effective
 *           flag: after the fallbackLineSpacing style optimize flag flips to false, the
 *           effective flag becomes false without calling SetRawConfigTextStyleOptimizeFlag.
 * @tc.type: FUNC
 */
HWTEST_F(PipelineContextTestNg, ConfigTextStyleOptimizeFlag005, TestSize.Level1)
{
    ASSERT_NE(context_, nullptr);
    auto fontManager = context_->GetFontManager();
    ASSERT_NE(fontManager, nullptr);

    bool backupRaw = context_->rawConfigTextStyleOptimizeFlag_;
    bool backupEffective = context_->configTextStyleOptimizeFlag_;
    bool backupFontFlag = fontManager->fallbackLineSpacingStyleOptimizeFlag_;

    fontManager->fallbackLineSpacingStyleOptimizeFlag_ = true;
    context_->SetRawConfigTextStyleOptimizeFlag(true);
    EXPECT_TRUE(context_->GetConfigTextStyleOptimizeFlag());

    // Simulate a language/configuration change flipping the fallbackLineSpacing flag;
    // the FontManager update must recompute the effective flag.
    fontManager->fallbackLineSpacingStyleOptimizeFlag_ = false;
    fontManager->UpdateStyleOptimizeFlagInCurrentLanguage();
    EXPECT_FALSE(context_->GetConfigTextStyleOptimizeFlag());

    context_->rawConfigTextStyleOptimizeFlag_ = backupRaw;
    context_->configTextStyleOptimizeFlag_ = backupEffective;
    fontManager->fallbackLineSpacingStyleOptimizeFlag_ = backupFontFlag;
}

} // namespace NG
} // namespace OHOS::Ace
