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

#include "base/i18n/date_time_localization.h"

#include <cstdint>
#include <cstring>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "base/i18n/localization.h"
#include "base/log/log_wrapper.h"
#include "base/utils/utils.h"
#include "chnsecal.h"
#if !defined(IOS_PLATFORM) && !defined(ANDROID_PLATFORM)
#include "lunar_calendar.h"
#endif
#include "date_time_sequence.h"
#include "unicode/dtfmtsym.h"
#include "unicode/dtptngen.h"
#include "unicode/locid.h"
#include "unicode/measfmt.h"
#include "unicode/numberformatter.h"
#include "unicode/plurrule.h"
#include "unicode/reldatefmt.h"
#include "unicode/smpdtfmt.h"
#include "unicode/uchar.h"
#include "unicode/utf16.h"

namespace OHOS::Ace {

using namespace icu;

struct LocaleProxy final {
    LocaleProxy(const char* language, const char* countryOrRegion, const char* script, const char* keywordsAndValues)
    {
        // An explicit script equal to the likely script is redundant for ICU resource fallback.
        // Keeping it would skip language_REGION data (for example fr_Latn_CA -> fr_Latn -> fr instead of fr_CA).
        if (script == nullptr || script[0] == '\0' ||
            script == Localization::ComputeScript(language, countryOrRegion)) {
            instance = Locale(language, countryOrRegion, "", keywordsAndValues);
            return;
        }
        std::string localeTag = language;
        localeTag.append("-").append(script);
        if (countryOrRegion != nullptr && countryOrRegion[0] != '\0') {
            localeTag.append("-").append(countryOrRegion);
        }
        UErrorCode status = U_ZERO_ERROR;
        instance = Locale::forLanguageTag(StringPiece(localeTag.c_str()), status);
        if (U_FAILURE(status)) {
            LOGE("invalid locale tag: %{public}s", localeTag.c_str());
            return;
        }
        if (keywordsAndValues != nullptr && keywordsAndValues[0] != '\0') {
            std::string localeName = instance.getName();
            localeName.append("@").append(keywordsAndValues);
            instance = Locale(localeName.c_str());
            if (instance.isBogus()) {
                LOGE("invalid locale keywords: %{public}s", keywordsAndValues);
            }
        }
    }
    ~LocaleProxy() = default;

    Locale instance;
};

namespace {

#define CHECK_RETURN(status, ret)                                      \
    do {                                                               \
        if ((status) > U_ZERO_ERROR) {                                 \
            LOGW("status = %{public}d", static_cast<int32_t>(status)); \
            return (ret);                                              \
        }                                                              \
    } while (0)

constexpr uint32_t SEXAGENARY_CYCLE_SIZE = 60;
constexpr uint32_t GUIHAI_YEAR_RECENT = 3;
constexpr uint32_t SECONDS_IN_HOUR = 3600;

const char CHINESE_LEAP[] = u8"\u95f0";
const char CHINESE_FIRST[] = u8"\u521d";
const char CHINESE_TEN[] = u8"\u5341";
const char CHINESE_TWENTY[] = u8"\u5eff";
const char* g_chineseOneToNine[] = { u8"\u4e00", u8"\u4e8c", u8"\u4e09", u8"\u56db", u8"\u4e94", u8"\u516d", u8"\u4e03",
    u8"\u516b", u8"\u4e5d" };

inline void UnicodeString2String(const UnicodeString& source, std::string& result)
{
    source.toUTF8String(result);
}

inline void UpperFirstLetter(UnicodeString& source)
{
    if (source.isEmpty()) {
        return;
    }
    UChar32 first = source.char32At(0);
    UChar32 upper = u_toupper(first);
    if (upper != first) {
        source.replace(0, U16_LENGTH(first), upper);
    }
}

DateFormat::EStyle DateTimeStyle2EStyle(DateTimeStyle dateTimeStyle)
{
    switch (dateTimeStyle) {
        case DateTimeStyle::NONE:
            return DateFormat::EStyle::kNone;
        case DateTimeStyle::FULL:
            return DateFormat::EStyle::kFull;
        case DateTimeStyle::LONG:
            return DateFormat::EStyle::kLong;
        case DateTimeStyle::MEDIUM:
            return DateFormat::EStyle::kMedium;
        case DateTimeStyle::SHORT:
            return DateFormat::EStyle::kShort;
        default:
            return DateFormat::EStyle::kNone;
    }
}

UMeasureFormatWidth GetMeasureFormatWidth(MeasureFormatStyle formatStyle)
{
    switch (formatStyle) {
        case MeasureFormatStyle::WIDTH_WIDE:
            return UMeasureFormatWidth::UMEASFMT_WIDTH_WIDE;
        case MeasureFormatStyle::WIDTH_SHORT:
            return UMeasureFormatWidth::UMEASFMT_WIDTH_SHORT;
        case MeasureFormatStyle::WIDTH_NARROW:
            return UMeasureFormatWidth::UMEASFMT_WIDTH_NARROW;
        case MeasureFormatStyle::WIDTH_NUMERIC:
            return UMeasureFormatWidth::UMEASFMT_WIDTH_NUMERIC;
        case MeasureFormatStyle::WIDTH_COUNT:
            return UMeasureFormatWidth::UMEASFMT_WIDTH_COUNT;
        default:
            return UMeasureFormatWidth::UMEASFMT_WIDTH_WIDE;
    }
}

MeasureUnit* GetMeasureUnit(TimeUnitStyle timeUnitStyle, UErrorCode& status)
{
    switch (timeUnitStyle) {
        case TimeUnitStyle::YEAR:
            return MeasureUnit::createYear(status);
        case TimeUnitStyle::MONTH:
            return MeasureUnit::createMonth(status);
        case TimeUnitStyle::DAY:
            return MeasureUnit::createDay(status);
        case TimeUnitStyle::HOUR:
            return MeasureUnit::createHour(status);
        case TimeUnitStyle::MINUTE:
            return MeasureUnit::createMinute(status);
        case TimeUnitStyle::SECOND:
            return MeasureUnit::createSecond(status);
        case TimeUnitStyle::MILLISECOND:
            return MeasureUnit::createMillisecond(status);
        default:
            return MeasureUnit::createYear(status);
    }
}

} // namespace

const std::string DateTimeLocalization::FormatDuration(uint32_t duration, bool needShowHour)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;
    // duration greater than 1 hour, use HH:mm:ss;
    if (!needShowHour && duration > SECONDS_IN_HOUR) {
        needShowHour = true;
    }
    const char* engTimeFormat = needShowHour ? "HH:mm:ss" : "mm:ss";
    auto simpleDateFormat =
        std::make_unique<SimpleDateFormat>(UnicodeString(engTimeFormat), localization->locale_->instance, status);
    CHECK_RETURN(status, "");
    TimeZone* timeZone = TimeZone::createTimeZone("GMT+0:00");
    simpleDateFormat->setTimeZone(*timeZone);

    UnicodeString simpleStr;
    simpleDateFormat->format(1000.0 * duration, simpleStr, status);
    delete(timeZone);
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(simpleStr, ret);

    return ret;
}

std::string DateTimeLocalization::FormatDuration(uint32_t duration, const std::string& format)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;

    const char* engTimeFormat = format.c_str();
    auto simpleDateFormat =
        std::make_unique<SimpleDateFormat>(UnicodeString(engTimeFormat), localization->locale_->instance, status);
    CHECK_RETURN(status, "");
    TimeZone* timeZone = TimeZone::createTimeZone("GMT+0:00");
    simpleDateFormat->setTimeZone(*timeZone);

    UnicodeString simpleStr;
    simpleDateFormat->format(1.0 * duration, simpleStr, status);
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(simpleStr, ret);

    delete(timeZone);
    return ret;
}

std::string DateTimeLocalization::FormatDurationLocalized(uint32_t duration, const std::string& format)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;

    auto patternGenerator = DateTimePatternGenerator::createInstance(localization->locale_->instance, status);
    CHECK_RETURN(status, "");
    UnicodeString pattern = patternGenerator->getBestPattern(UnicodeString(format.c_str()), status);
    delete patternGenerator;
    CHECK_RETURN(status, "");

    auto simpleDateFormat = std::make_unique<SimpleDateFormat>(pattern, localization->locale_->instance, status);
    CHECK_RETURN(status, "");
    TimeZone* timeZone = TimeZone::createTimeZone("GMT+0:00");
    simpleDateFormat->setTimeZone(*timeZone);

    UnicodeString simpleStr;
    simpleDateFormat->format(1.0 * duration, simpleStr, status);
    delete timeZone;
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(simpleStr, ret);
    return ret;
}

const std::string DateTimeLocalization::FormatDateTime(DateTime dateTime, const std::string& format)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;
    auto cal = Calendar::createInstance(localization->locale_->instance, status);
    CHECK_RETURN(status, "");
    cal->set(dateTime.year, dateTime.month, dateTime.day, dateTime.hour, dateTime.minute, dateTime.second);

    UDate date = cal->getTime(status);
    delete cal;
    CHECK_RETURN(status, "");

    auto patternGenerator = DateTimePatternGenerator::createInstance(localization->locale_->instance, status);
    CHECK_RETURN(status, "");
    UnicodeString pattern = patternGenerator->getBestPattern(UnicodeString(format.c_str()), status);
    delete patternGenerator;
    CHECK_RETURN(status, "");

    auto dateFormat = std::make_unique<SimpleDateFormat>(pattern, localization->locale_->instance, status);
    CHECK_RETURN(status, "");

    UnicodeString dateTimeStr;
    dateFormat->format(date, dateTimeStr, status);
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(dateTimeStr, ret);
    return ret;
}

const std::string DateTimeLocalization::FormatDateTimeMatchHourField(DateTime dateTime, const std::string& format)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;
    auto cal = Calendar::createInstance(localization->locale_->instance, status);
    CHECK_RETURN(status, "");
    cal->set(dateTime.year, dateTime.month, dateTime.day, dateTime.hour, dateTime.minute, dateTime.second);

    UDate date = cal->getTime(status);
    delete cal;
    CHECK_RETURN(status, "");

    auto patternGenerator = DateTimePatternGenerator::createInstance(localization->locale_->instance, status);
    CHECK_RETURN(status, "");
    UnicodeString pattern = patternGenerator->getBestPattern(UnicodeString(format.c_str()),
        UDATPG_MATCH_HOUR_FIELD_LENGTH, status);
    delete patternGenerator;
    CHECK_RETURN(status, "");

    auto dateFormat = std::make_unique<SimpleDateFormat>(pattern, localization->locale_->instance, status);
    CHECK_RETURN(status, "");

    UnicodeString dateTimeStr;
    dateFormat->format(date, dateTimeStr, status);
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(dateTimeStr, ret);
    return ret;
}

bool DateTimeLocalization::GetDateColumnFormatOrder(std::vector<std::string>& outOrder)
{
    outOrder.clear();
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;

    auto patternGenerator = DateTimePatternGenerator::createInstance(localization->locale_->instance, status);
    CHECK_RETURN(status, false);
    std::string format = "yyyyMMdd";
    UnicodeString pattern = patternGenerator->getBestPattern(UnicodeString(format.c_str()), status);
    delete patternGenerator;
    CHECK_RETURN(status, false);

    std::string result;
    UnicodeString2String(pattern, result);

    std::map<std::size_t, std::string> order;
    std::size_t position = result.find("yyyy");
    if (position == std::string::npos) {
        return false;
    }
    order[position] = "year";

    position = result.find("MM");
    if (position == std::string::npos) {
        return false;
    }
    order[position] = "month";

    position = result.find("dd");
    if (position == std::string::npos) {
        return false;
    }
    order[position] = "day";

    for (auto it = order.begin(); it != order.end(); ++it) {
        outOrder.emplace_back(it->second);
    }

    return true;
}

bool DateTimeLocalization::GetDateOrder(std::vector<std::string>& outOrder)
{
    auto localization = Localization::GetInstance();
    std::string dateOrder;
    DateTimeSequence sequence;
    std::string language = localization->locale_->instance.getLanguage();
    OrderResult orderResult = sequence.GetDateOrder(language);
    dateOrder = orderResult.dateOrder;

    std::map<std::size_t, std::string> order;
    std::size_t position = dateOrder.find("y");
    if (position == std::string::npos) {
        return false;
    }
    order[position] = "year";

    position = dateOrder.find("M");
    if (position == std::string::npos) {
        return false;
    }
    order[position] = "month";

    position = dateOrder.find("d");
    if (position == std::string::npos) {
        return false;
    }
    order[position] = "day";

    for (auto it = order.begin(); it != order.end(); ++it) {
        outOrder.emplace_back(it->second);
    }

    return true;
}

bool DateTimeLocalization::Contain(const std::string& str, const std::string& tag)
{
    auto pos = str.find(tag);
    return (pos != std::string::npos);
}

bool DateTimeLocalization::GetHourFormat(bool& isAmPm, bool& hasZero)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;

    auto patternGenerator = DateTimePatternGenerator::createInstance(localization->locale_->instance, status);
    CHECK_RETURN(status, false);
    std::string format = "J:mm";
    UnicodeString pattern = patternGenerator->getBestPattern(UnicodeString(format.c_str()), status);
    delete patternGenerator;
    CHECK_RETURN(status, false);

    std::string result;
    UnicodeString2String(pattern, result);

    if (Contain(result, "hh") || Contain(result, "KK")) {
        isAmPm = true;
        hasZero = true;
        return true;
    }

    if (Contain(result, "h") || Contain(result, "K")) {
        isAmPm = true;
        hasZero = false;
        return true;
    }

    if (Contain(result, "HH") || Contain(result, "kk")) {
        isAmPm = false;
        hasZero = true;
        return true;
    }

    if (Contain(result, "H") || Contain(result, "k")) {
        isAmPm = false;
        hasZero = false;
        return true;
    }

    return false;
}

bool DateTimeLocalization::IsAmPmHour()
{
    bool isAmPm = false;
    bool hasZero = true;
    DateTimeLocalization::GetHourFormat(isAmPm, hasZero);
    return isAmPm;
}

bool DateTimeLocalization::HasZeroHour()
{
    bool isAmPm = false;
    bool hasZero = true;
    DateTimeLocalization::GetHourFormat(isAmPm, hasZero);
    return hasZero;
}

const std::string DateTimeLocalization::FormatDateTime(
    DateTime dateTime, DateTimeStyle dateStyle, DateTimeStyle timeStyle)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;
    auto cal = Calendar::createInstance(localization->locale_->instance, status);
    CHECK_RETURN(status, "");
    cal->set(dateTime.year, dateTime.month, dateTime.day, dateTime.hour, dateTime.minute, dateTime.second);

    UDate date = cal->getTime(status);
    delete cal;
    CHECK_RETURN(status, "");

    auto dateFormat = DateFormat::createDateTimeInstance(
        DateTimeStyle2EStyle(dateStyle), DateTimeStyle2EStyle(timeStyle), localization->locale_->instance);
    if (dateFormat == nullptr) {
        return "";
    }

    UnicodeString dateTimeStr;
    dateFormat->format(date, dateTimeStr, status);
    delete dateFormat;
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(dateTimeStr, ret);
    return ret;
}

std::vector<std::string> DateTimeLocalization::GetMonths(bool isShortType, const std::string& calendarType)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    std::vector<std::string> months;
    UErrorCode status = U_ZERO_ERROR;
    DateFormatSymbols dateformat(localization->locale_->instance, calendarType.c_str(), status);
    CHECK_RETURN(status, months);

    int32_t count = 0;

    auto monthsUniStr = dateformat.getMonths(count, DateFormatSymbols::DtContextType::STANDALONE,
        isShortType ? DateFormatSymbols::DtWidthType::SHORT : DateFormatSymbols::DtWidthType::WIDE);
    if (count > 0) {
        std::string month;
        for (int32_t i = 0; i < count; i++) {
            month.clear();
            UnicodeString2String(monthsUniStr[i], month);
            months.push_back(month);
        }
    }
    return months;
}

std::vector<std::string> DateTimeLocalization::GetWeekdays(bool isShortType)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    std::vector<std::string> weekdays;
    UErrorCode status = U_ZERO_ERROR;
    DateFormatSymbols dateformat(localization->locale_->instance, status);
    CHECK_RETURN(status, weekdays);

    int32_t count = 0;

    auto language = localization->locale_->instance.getLanguage();
    auto widthType = isShortType ? (strcmp(language, "zh") == 0 || strcmp(language, "bo") == 0)
                                       ? DateFormatSymbols::DtWidthType::NARROW
                                       : DateFormatSymbols::DtWidthType::ABBREVIATED
                                 : DateFormatSymbols::DtWidthType::WIDE;
    auto weekdaysUniStr = dateformat.getWeekdays(count, DateFormatSymbols::DtContextType::STANDALONE, widthType);
    if (count > 0) {
        std::string weekday;
        for (int32_t i = 0; i < count; i++) {
            weekday.clear();
            UnicodeString2String(weekdaysUniStr[i], weekday);
            if (!weekday.empty()) {
                weekdays.push_back(weekday);
            }
        }
    }
    return weekdays;
}

std::vector<std::string> DateTimeLocalization::GetWeekdaysForPicker()
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    std::vector<std::string> weekdays;
    UErrorCode status = U_ZERO_ERROR;
    DateFormatSymbols dateformat(localization->locale_->instance, status);
    CHECK_RETURN(status, weekdays);

    int32_t count = 0;
    auto language = localization->locale_->instance.getLanguage();
    // ABBREVIATED weekday names of these languages overflow the picker's 7-column week header, so use NARROW.
    auto widthType = (strcmp(language, "zh") == 0 || strcmp(language, "bo") == 0 ||
                      strcmp(language, "ar") == 0 || strcmp(language, "pl") == 0 ||
                      strcmp(language, "my") == 0 || strcmp(language, "lo") == 0)
                         ? DateFormatSymbols::DtWidthType::NARROW
                         : DateFormatSymbols::DtWidthType::ABBREVIATED;
    auto weekdaysUniStr = dateformat.getWeekdays(count,
        DateFormatSymbols::DtContextType::STANDALONE, widthType);
    if (count > 0) {
        std::string weekday;
        for (int32_t i = 0; i < count; i++) {
            weekday.clear();
            UnicodeString localized = weekdaysUniStr[i];
            UpperFirstLetter(localized);
            UnicodeString2String(localized, weekday);
            if (!weekday.empty()) {
                weekdays.push_back(weekday);
            }
        }
    }
    return weekdays;
}

std::vector<std::string> DateTimeLocalization::GetAmPmStrings()
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    std::vector<std::string> amPms;
    UErrorCode status = U_ZERO_ERROR;
    DateFormatSymbols dateformat(localization->locale_->instance, status);
    CHECK_RETURN(status, amPms);

    int32_t count = 0;

    auto amPmUniStr = dateformat.getAmPmStrings(count);
    if (count > 0) {
        std::string amPm;
        for (int32_t i = 0; i < count; i++) {
            amPm.clear();
            UnicodeString2String(amPmUniStr[i], amPm);
            amPms.push_back(amPm);
        }
    }
    return amPms;
}

std::string DateTimeLocalization::GetRelativeDateTime(double offset)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;
    RelativeDateTimeFormatter relativeDateformat(localization->locale_->instance, status);
    CHECK_RETURN(status, "");

    UnicodeString relativeDate;
    relativeDateformat.format(offset, URelativeDateTimeUnit::UDAT_REL_UNIT_DAY, relativeDate, status);
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(relativeDate, ret);
    return ret;
}

LunarDate DateTimeLocalization::GetLunarDate(Date date)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
#if defined(IOS_PLATFORM) || defined(ANDROID_PLATFORM)
    return GetIcuLunarDate(date);
#else
    LunarDate dateRet;
    auto chineseCalendar = std::make_unique<Global::I18n::LunarCalendar>();
    CHECK_NULL_RETURN(chineseCalendar, dateRet);
    chineseCalendar->SetGregorianDate(date.year, date.month, date.day);
    int32_t lunarYear = chineseCalendar->GetLunarYear();
    CHECK_EQUAL_RETURN(lunarYear, -1, dateRet);
    int32_t lunarMonth = chineseCalendar->GetLunarMonth();
    CHECK_EQUAL_RETURN(lunarMonth, -1, dateRet);
    int32_t lunarDay = chineseCalendar->GetLunarDay();
    CHECK_EQUAL_RETURN(lunarDay, -1, dateRet);

    dateRet.year = static_cast<uint32_t>(lunarYear);
    dateRet.month = static_cast<uint32_t>(lunarMonth);
    dateRet.day = static_cast<uint32_t>(lunarDay);
    dateRet.isLeapMonth = chineseCalendar->IsLeapMonth();
    return dateRet;
#endif
}

LunarDate DateTimeLocalization::GetIcuLunarDate(Date date)
{
    LunarDate dateRet;
    UErrorCode status = U_ZERO_ERROR;
    Locale locale("zh", "CN");
    auto cal = Calendar::createInstance(locale, status);
    CHECK_RETURN(status, dateRet);
    // 0 means January,  1 means February, so month - 1
    if (date.month == 0u) {
        date.month = 11u;
        cal->set(date.year, date.month, date.day);
    } else {
        cal->set(date.year, date.month - 1u, date.day);
    }
    UDate udate = cal->getTime(status);
    delete cal;
    CHECK_RETURN(status, dateRet);

    ChineseCalendar chineseCalendar(locale, status);
    CHECK_RETURN(status, dateRet);

    chineseCalendar.setTime(udate, status);
    CHECK_RETURN(status, dateRet);

    int32_t lunarYear = chineseCalendar.get(UCalendarDateFields::UCAL_YEAR, status);
    CHECK_RETURN(status, dateRet);
    int32_t lunarMonth = chineseCalendar.get(UCalendarDateFields::UCAL_MONTH, status);
    CHECK_RETURN(status, dateRet);
    int32_t lunarDate = chineseCalendar.get(UCalendarDateFields::UCAL_DATE, status);
    CHECK_RETURN(status, dateRet);
    int32_t isLeapMonth = chineseCalendar.get(UCalendarDateFields::UCAL_IS_LEAP_MONTH, status);
    CHECK_RETURN(status, dateRet);

    // Sexagenary cycle years convert to Western years
    bool repeatCalc = false;
    if ((static_cast<uint32_t>(date.year) - GUIHAI_YEAR_RECENT) % SEXAGENARY_CYCLE_SIZE == 0 ||
        static_cast<uint32_t>(lunarYear) == SEXAGENARY_CYCLE_SIZE) {
        repeatCalc = true;
    }
    dateRet.year = static_cast<uint32_t>(lunarYear) + GUIHAI_YEAR_RECENT;
    dateRet.year +=
        ((static_cast<uint32_t>(date.year) - GUIHAI_YEAR_RECENT) / SEXAGENARY_CYCLE_SIZE - (repeatCalc ? 1 : 0)) *
        SEXAGENARY_CYCLE_SIZE;
    // 0 means January,  1 means February, so month + 1
    dateRet.month = static_cast<uint32_t>(lunarMonth) + 1;
    dateRet.day = static_cast<uint32_t>(lunarDate);
    dateRet.isLeapMonth = !(isLeapMonth == 0);
    return dateRet;
}

std::string DateTimeLocalization::GetLunarMonth(uint32_t month, bool isLeapMonth)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    std::vector<std::string> months = DateTimeLocalization::GetMonths(false, "chinese");
    if (month <= months.size() && month > 0) {
        std::string leap;
        if (isLeapMonth) {
            leap += std::string(CHINESE_LEAP);
        }
        return leap + months[month - 1];
    } else {
        return "";
    }
}

std::string DateTimeLocalization::GetLunarDay(uint32_t dayOfMonth)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    if (dayOfMonth > 30 || dayOfMonth == 0) {
        return "";
    }

    std::string ret;
    if (dayOfMonth < 10) {
        ret = std::string(CHINESE_FIRST) + std::string(g_chineseOneToNine[dayOfMonth - 1]);
    } else if (dayOfMonth == 10) {
        ret = std::string(CHINESE_FIRST) + std::string(CHINESE_TEN);
    } else if (dayOfMonth < 20) {
        ret = std::string(CHINESE_TEN) + std::string(g_chineseOneToNine[dayOfMonth - 11]);
    } else if (dayOfMonth == 20) {
        ret = std::string(CHINESE_TWENTY) + std::string(CHINESE_TEN);
    } else if (dayOfMonth == 30) {
        ret = g_chineseOneToNine[2] + std::string(CHINESE_TEN);
    } else {
        ret = std::string(CHINESE_TWENTY) + std::string(g_chineseOneToNine[dayOfMonth - 21]);
    }

    return ret;
}

std::string DateTimeLocalization::TimeUnitFormat(
    double timeValue, TimeUnitStyle timeStyle, MeasureFormatStyle formatStyle)
{
    auto localization = Localization::GetInstance();
    localization->WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;
    MeasureFormat measureFormat(localization->locale_->instance, GetMeasureFormatWidth(formatStyle), status);
    CHECK_RETURN(status, "");

    MeasureUnit* minuteUnit = GetMeasureUnit(timeStyle, status);
    CHECK_RETURN(status, "");

    Formattable formattable(timeValue);
    Measure measure(formattable, minuteUnit, status);
    CHECK_RETURN(status, "");

    UnicodeString timeUnit;
    FieldPosition fieldPosition;
    measureFormat.formatMeasures(&measure, 1, timeUnit, fieldPosition, status);
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(timeUnit, ret);
    return ret;
}

} // namespace OHOS::Ace
