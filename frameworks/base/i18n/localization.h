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

#ifndef FOUNDATION_ACE_FRAMEWORKS_BASE_I18N_LOCALIZATION_H
#define FOUNDATION_ACE_FRAMEWORKS_BASE_I18N_LOCALIZATION_H

#include <cstdint>
#include <functional>
#include <future>
#include <memory>
#include <mutex>
#include <new>
#include <string>
#include <vector>

#include "base/utils/date_util.h"
#include "base/utils/macros.h"
#include "base/utils/noncopyable.h"

namespace OHOS::Ace {

struct LocaleProxy;

class DateTimeLocalization;

struct LunarDate : Date {
    bool isLeapMonth = false;

    bool operator==(const LunarDate& lunarDate) const
    {
        if (lunarDate.isLeapMonth != isLeapMonth) {
            return false;
        }
        return (lunarDate.year == year && lunarDate.month == month && lunarDate.day == day);
    }

    bool operator!=(const LunarDate& lunarDate) const
    {
        return !operator==(lunarDate);
    }
};

struct DateTime final : Date {
    uint32_t hour = 0;
    uint32_t minute = 0;
    uint32_t second = 0;
};

enum DateTimeStyle { NONE, FULL, LONG, MEDIUM, SHORT };
enum MeasureFormatStyle { WIDTH_WIDE, WIDTH_SHORT, WIDTH_NARROW, WIDTH_NUMERIC, WIDTH_COUNT };
enum TimeUnitStyle { YEAR, MONTH, DAY, HOUR, MINUTE, SECOND, MILLISECOND };

class ACE_FORCE_EXPORT Localization : public NonCopyable {
public:
    virtual ~Localization();
    static const std::vector<std::string>& GetLanguageList(const std::string& language);

    static std::shared_ptr<Localization> GetInstance();

    static void SetLocale(const std::string& language, const std::string& countryOrRegion, const std::string& script,
        const std::string& selectLanguage, const std::string& keywordsAndValues);

    static std::string ComputeScript(const std::string& language, const std::string& region);

    static void ParseLocaleTag(const std::string& languageTag, std::string& language, std::string& script,
        std::string& region, bool needAddSubtags);

    void SetOnChange(const std::function<void()>& value)
    {
        onChange_ = value;
    }

    void HandleOnChange()
    {
        if (onChange_) {
            onChange_();
        }
    }

    void SetOnMymrChange(const std::function<void(bool)>& value)
    {
        onMymrChange_ = value;
    }

    const std::function<void(bool)>& GetOnMymrChange() const
    {
        return onMymrChange_;
    }

    void HandleOnMymrChange(bool isZawgyiMyanmar)
    {
        if (onMymrChange_) {
            onMymrChange_(isZawgyiMyanmar);
        }
    }

    bool IsInit() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return isInit_;
    }

    bool LocalizeNumber(const std::string &inputNum, std::string &outputNum, const int32_t precision = -1);
    std::string LocalizeDigits(const std::string& numStr);

    std::string GetLanguage();
    std::string GetLanguageTag();
    std::string GetFontLocale();

    std::vector<std::u16string> GetIndexLetter();

    std::string NumberFormat(double number);

    std::string NumberFormat(int32_t number);

    std::string FormatPercent(int32_t number);

    std::vector<std::u16string> GetIndexAlphabet();

    std::string GetEntryLetters(const std::string& lettersIndex);

    std::string GetErrorDescription(const std::string& errorIndex);

    bool GetDateColumnFormatOrder(std::vector<std::string>& outOrder);
    bool GetDateOrder(std::vector<std::string>& outOrder);
    bool IsAmPmHour();
    bool HasZeroHour();
    const std::string FormatDuration(uint32_t duration, bool needShowHour = false);
    std::string FormatDuration(uint32_t duration, const std::string& format);
    std::string FormatDurationLocalized(uint32_t duration, const std::string& format);
    const std::string FormatDateTime(DateTime dateTime, const std::string& format);
    const std::string FormatDateTimeMatchHourField(DateTime dateTime, const std::string& format);
    const std::string FormatDateTime(DateTime dateTime, DateTimeStyle dateStyle, DateTimeStyle timeStyle);
    std::vector<std::string> GetMonths(bool isShortType = false, const std::string& calendarType = "");
    std::vector<std::string> GetWeekdays(bool isShortType = false);
    std::vector<std::string> GetAmPmStrings();
    std::string GetRelativeDateTime(double offset);
    LunarDate GetLunarDate(Date date);
    std::string GetLunarMonth(uint32_t month, bool isLeapMonth);
    std::string GetLunarDay(uint32_t dayOfMonth);
    std::string TimeUnitFormat(double timeValue, TimeUnitStyle timeStyle, MeasureFormatStyle formatStyle);
    std::string PluralRulesFormat(double number, bool isCardinal = true);

    static bool ConvertToDouble(const std::string& str, double& outValue);
    static bool IsValidValue(const char* end, const std::string& str);

private:
    friend class DateTimeLocalization;

    void SetLocaleImpl(const std::string& language, const std::string& countryOrRegion, const std::string& script,
        const std::string& selectLanguage, const std::string& keywordsAndValues);
    std::vector<std::u16string> GetLetters(bool alphabet);

    std::unique_ptr<LocaleProxy> locale_;
    std::string languageTag_;
    std::string selectLanguage_;
    std::string fontLocale_;

    std::promise<bool> promise_;
    std::shared_future<bool> future_ = promise_.get_future();
    std::function<void()> onChange_;
    std::function<void(bool)> onMymrChange_;
    bool isPromiseUsed_ = false;
    bool isInit_ = false;

    void WaitingForInit()
    {
        if (!isInit_) {
            isInit_ = future_.get();
        }
    }

    static std::mutex mutex_;
    static std::shared_ptr<Localization> instance_;
    static bool firstInstance_;
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_BASE_I18N_LOCALIZATION_H
