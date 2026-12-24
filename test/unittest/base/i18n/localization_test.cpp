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

#include "base/i18n/date_time_localization.h"
#include "base/i18n/localization.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {

class LocalizationScriptTest : public testing::Test {
public:
    static void SetUpTestSuite() {}
    static void TearDownTestSuite() {}
};

/**
 * @tc.name: LocalizationScriptHantOverridesRegion001
 * @tc.desc: Test Hant script overrides the default script inferred from CN region.
 * @tc.type: FUNC
 */
HWTEST_F(LocalizationScriptTest, LocalizationScriptHantOverridesRegion001, TestSize.Level1)
{
    Localization::SetLocale("zh", "CN", "Hant", "zh-CN", "");
    EXPECT_EQ(DateTimeLocalization::GetLunarMonth(12, false), u8"臘月");
}

/**
 * @tc.name: LocalizationScriptHansKeepsHans001
 * @tc.desc: Test Hans script returns the simplified Chinese lunar month.
 * @tc.type: FUNC
 */
HWTEST_F(LocalizationScriptTest, LocalizationScriptHansKeepsHans001, TestSize.Level1)
{
    Localization::SetLocale("zh", "CN", "Hans", "zh-CN", "");
    EXPECT_EQ(DateTimeLocalization::GetLunarMonth(12, false), u8"腊月");
}

/**
 * @tc.name: LocalizationScriptEmptyKeepsLegacyBehavior001
 * @tc.desc: Test an empty script keeps the original language and region based behavior.
 * @tc.type: FUNC
 */
HWTEST_F(LocalizationScriptTest, LocalizationScriptEmptyKeepsLegacyBehavior001, TestSize.Level1)
{
    Localization::SetLocale("zh", "CN", "", "zh-CN", "");
    EXPECT_EQ(DateTimeLocalization::GetLunarMonth(12, false), u8"腊月");
}

HWTEST_F(LocalizationScriptTest, LocalizationScriptLatnCanadaKeepsRegion001, TestSize.Level1)
{
    DateTime date;
    date.year = 2024;
    date.month = 1;
    date.day = 15;

    Localization::SetLocale("fr", "CA", "", "fr-CA", "");
    std::string withoutScript =
        DateTimeLocalization::FormatDateTime(date, DateTimeStyle::SHORT, DateTimeStyle::NONE);

    Localization::SetLocale("fr", "CA", "Latn", "fr-CA", "");
    std::string withScript =
        DateTimeLocalization::FormatDateTime(date, DateTimeStyle::SHORT, DateTimeStyle::NONE);

    EXPECT_EQ(withoutScript, u8"2024-02-15");
    EXPECT_EQ(withScript, withoutScript);
}

} // namespace OHOS::Ace
