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

#ifndef FOUNDATION_ACE_FRAMEWORKS_BASE_I18N_LOCALIZATION_PICKER_H
#define FOUNDATION_ACE_FRAMEWORKS_BASE_I18N_LOCALIZATION_PICKER_H

#include <string>
#include <vector>

#include "base/i18n/localization.h"
#include "ui/base/macros.h"

namespace OHOS::Ace {

class ACE_FORCE_EXPORT DateTimeLocalization {
public:
    static bool GetDateColumnFormatOrder(std::vector<std::string>& outOrder);
    static bool GetDateOrder(std::vector<std::string>& outOrder);
    static bool IsAmPmHour();
    static bool HasZeroHour();
    static const std::string FormatDuration(uint32_t duration, bool needShowHour = false);
    static std::string FormatDuration(uint32_t duration, const std::string& format);
    static std::string FormatDurationLocalized(uint32_t duration, const std::string& format);
    static const std::string FormatDateTime(DateTime dateTime, const std::string& format);
    static const std::string FormatDateTimeMatchHourField(DateTime dateTime, const std::string& format);
    static const std::string FormatDateTime(DateTime dateTime, DateTimeStyle dateStyle, DateTimeStyle timeStyle);
    static std::vector<std::string> GetMonths(bool isShortType = false, const std::string& calendarType = "");
    static std::vector<std::string> GetWeekdays(bool isShortType = false);
    static std::vector<std::string> GetWeekdaysForPicker();
    static std::vector<std::string> GetAmPmStrings();
    static std::string GetRelativeDateTime(double offset);
    static LunarDate GetLunarDate(Date date);
    static std::string GetLunarMonth(uint32_t month, bool isLeapMonth);
    static std::string GetLunarDay(uint32_t dayOfMonth);
    static std::string TimeUnitFormat(double timeValue, TimeUnitStyle timeStyle, MeasureFormatStyle formatStyle);

private:
    DateTimeLocalization() = default;
    ~DateTimeLocalization() = default;
    static bool GetHourFormat(bool& isAmPm, bool& hasZero);
    static bool Contain(const std::string& str, const std::string& tag);
    static LunarDate GetIcuLunarDate(Date date);
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_BASE_I18N_LOCALIZATION_PICKER_H
