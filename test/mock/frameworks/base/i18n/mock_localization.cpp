/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "base/i18n/localization.h"
#include "base/i18n/date_time_localization.h"

namespace OHOS::Ace {
namespace {
constexpr int32_t DAY_COUNTS_OF_WEEK = 7;
constexpr int32_t MONTH_COUNTS_OF_YEAR = 12;
} // namespace

struct LocaleProxy final {};
Localization::~Localization() = default;

void Localization::SetLocaleImpl(const std::string& language, const std::string& countryOrRegion,
    const std::string& script, const std::string& selectLanguage, const std::string& keywordsAndValues)
{
    languageTag_ = language;
}

std::string Localization::GetFontLocale()
{
    return fontLocale_;
}

std::shared_ptr<Localization> Localization::GetInstance()
{
    static auto instance = std::make_shared<Localization>();
    return instance;
}

bool DateTimeLocalization::GetDateOrder(std::vector<std::string>& outOrder)
{
    outOrder.clear();
    const auto& languageTag = Localization::GetInstance()->languageTag_;
    if (languageTag == "ug") {
        outOrder.emplace_back("month");
        outOrder.emplace_back("day");
        outOrder.emplace_back("year");
    } else if (languageTag == "zh") {
        outOrder.emplace_back("year");
        outOrder.emplace_back("month");
        outOrder.emplace_back("day");
    } else if (languageTag == "false") {
        return false;
    }
    return true;
}

std::string DateTimeLocalization::FormatDuration(uint32_t duration, const std::string& format)
{
    return "08:00:00";
}

std::string DateTimeLocalization::FormatDurationLocalized(uint32_t duration, const std::string& format)
{
    return "08:00:00";
}

const std::string DateTimeLocalization::FormatDateTime(DateTime dateTime, const std::string& format)
{
    return "08:00:00";
}

const std::string DateTimeLocalization::FormatDateTimeMatchHourField(DateTime dateTime, const std::string& format)
{
    return "08:00:00";
}

const std::string DateTimeLocalization::FormatDateTime(
    DateTime dateTime, DateTimeStyle dateStyle, DateTimeStyle timeStyle)
{
    return "08:00:00";
}

std::string Localization::GetEntryLetters(const std::string& lettersIndex)
{
    return "";
}

std::string Localization::GetErrorDescription(const std::string& errorIndex)
{
    return "";
}

const std::string DateTimeLocalization::FormatDuration(uint32_t duration, bool needShowHour)
{
    return "08:00:00";
}

std::vector<std::string> DateTimeLocalization::GetMonths(bool isShortType, const std::string& calendarType)
{
    std::vector<std::string> months;
    for (int32_t i = 0; i < MONTH_COUNTS_OF_YEAR; i++) {
        months.push_back(std::to_string(i));
    }
    return months;
}

std::string Localization::GetLanguage()
{
    if (languageTag_.empty())
        return "Chinese";
    return languageTag_;
}

std::string Localization::GetLanguageTag()
{
    return languageTag_;
}

std::string DateTimeLocalization::GetLunarMonth(uint32_t month, bool isLeapMonth)
{
    return "";
}

std::string DateTimeLocalization::GetLunarDay(uint32_t dayOfMonth)
{
    return "";
}

LunarDate DateTimeLocalization::GetLunarDate(Date date)
{
    LunarDate dateRet;
    dateRet.year = date.year;
    dateRet.month = date.month;
    dateRet.day = date.day;
    return dateRet;
}

std::vector<std::string> DateTimeLocalization::GetAmPmStrings()
{
    std::vector<std::string> amPms;
    return amPms;
}

bool DateTimeLocalization::GetHourFormat(bool& isAmPm, bool& hasZero)
{
    return false;
}

// Mock get weekdays, 7 days in a week.
std::vector<std::string> DateTimeLocalization::GetWeekdays(bool isShortType)
{
    std::vector<std::string> weekdays;
    for (int32_t i = 0; i < DAY_COUNTS_OF_WEEK; i++) {
        weekdays.push_back(std::to_string(i));
    }
    return weekdays;
}

std::vector<std::string> DateTimeLocalization::GetWeekdaysForPicker()
{
    std::vector<std::string> weekdays;
    for (int32_t i = 0; i < DAY_COUNTS_OF_WEEK; i++) {
        weekdays.push_back(std::to_string(i));
    }
    return weekdays;
}

std::string Localization::NumberFormat(double number)
{
    return std::to_string(number);
}

std::string Localization::NumberFormat(int32_t number)
{
    return std::to_string(number);
}

std::string Localization::FormatPercent(int32_t number)
{
    return std::to_string(number) + "%";
}

bool Localization::LocalizeNumber(const std::string& inputNum, std::string& outputNum, const int32_t precision)
{
    outputNum = inputNum;
    return true;
}

std::string Localization::LocalizeDigits(const std::string& numStr)
{
    return numStr;
}

bool DateTimeLocalization::GetDateColumnFormatOrder(std::vector<std::string>& outOrder)
{
    return true;
}

std::string DateTimeLocalization::TimeUnitFormat(
    double timeValue, TimeUnitStyle timeStyle, MeasureFormatStyle formatStyle)
{
    return "";
}

std::string DateTimeLocalization::GetRelativeDateTime(double offset)
{
    return "";
}

bool DateTimeLocalization::IsAmPmHour()
{
    return false;
}

bool DateTimeLocalization::HasZeroHour()
{
    return true;
}

bool DateTimeLocalization::Contain(const std::string& str, const std::string& tag)
{
    return false;
}

LunarDate DateTimeLocalization::GetIcuLunarDate(Date date)
{
    return LunarDate();
}

// ABI compatibility: delegate to mocked DateTimeLocalization
bool Localization::GetDateColumnFormatOrder(std::vector<std::string>& outOrder)
{
    return DateTimeLocalization::GetDateColumnFormatOrder(outOrder);
}

bool Localization::GetDateOrder(std::vector<std::string>& outOrder)
{
    return DateTimeLocalization::GetDateOrder(outOrder);
}

bool Localization::IsAmPmHour()
{
    return DateTimeLocalization::IsAmPmHour();
}

bool Localization::HasZeroHour()
{
    return DateTimeLocalization::HasZeroHour();
}

const std::string Localization::FormatDuration(uint32_t duration, bool needShowHour)
{
    return DateTimeLocalization::FormatDuration(duration, needShowHour);
}

std::string Localization::FormatDuration(uint32_t duration, const std::string& format)
{
    return DateTimeLocalization::FormatDuration(duration, format);
}

std::string Localization::FormatDurationLocalized(uint32_t duration, const std::string& format)
{
    return DateTimeLocalization::FormatDurationLocalized(duration, format);
}

const std::string Localization::FormatDateTime(DateTime dateTime, const std::string& format)
{
    return DateTimeLocalization::FormatDateTime(dateTime, format);
}

const std::string Localization::FormatDateTimeMatchHourField(
    DateTime dateTime, const std::string& format)
{
    return DateTimeLocalization::FormatDateTimeMatchHourField(dateTime, format);
}

const std::string Localization::FormatDateTime(
    DateTime dateTime, DateTimeStyle dateStyle, DateTimeStyle timeStyle)
{
    return DateTimeLocalization::FormatDateTime(dateTime, dateStyle, timeStyle);
}

std::vector<std::string> Localization::GetMonths(bool isShortType, const std::string& calendarType)
{
    return DateTimeLocalization::GetMonths(isShortType, calendarType);
}

std::vector<std::string> Localization::GetWeekdays(bool isShortType)
{
    return DateTimeLocalization::GetWeekdays(isShortType);
}

std::vector<std::string> Localization::GetAmPmStrings()
{
    return DateTimeLocalization::GetAmPmStrings();
}

std::string Localization::GetRelativeDateTime(double offset)
{
    return DateTimeLocalization::GetRelativeDateTime(offset);
}

LunarDate Localization::GetLunarDate(Date date)
{
    return DateTimeLocalization::GetLunarDate(date);
}

std::string Localization::GetLunarMonth(uint32_t month, bool isLeapMonth)
{
    return DateTimeLocalization::GetLunarMonth(month, isLeapMonth);
}

std::string Localization::GetLunarDay(uint32_t dayOfMonth)
{
    return DateTimeLocalization::GetLunarDay(dayOfMonth);
}

std::string Localization::TimeUnitFormat(
    double timeValue, TimeUnitStyle timeStyle, MeasureFormatStyle formatStyle)
{
    return DateTimeLocalization::TimeUnitFormat(timeValue, timeStyle, formatStyle);
}

std::string Localization::PluralRulesFormat(double number, bool isCardinal)
{
    return "";
}
} // namespace OHOS::Ace
