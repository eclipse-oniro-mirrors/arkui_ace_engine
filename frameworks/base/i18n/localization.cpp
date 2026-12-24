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

#include <shared_mutex>
#include "base/i18n/localization.h"
#include "base/i18n/date_time_localization.h"

#include "base/log/log_wrapper.h"
#include "base/utils/linear_map.h"
#include "chnsecal.h"
#if !defined(IOS_PLATFORM) && !defined(ANDROID_PLATFORM)
#include "lunar_calendar.h"
#endif
#include "unicode/dtfmtsym.h"
#include "unicode/dtptngen.h"
#include "unicode/locid.h"
#include "unicode/measfmt.h"
#include "unicode/numberformatter.h"
#include "unicode/reldatefmt.h"
#include "unicode/smpdtfmt.h"
#include "date_time_sequence.h"
#include "base/json/json_util.h"
#include "base/resource/internal_resource.h"
#include "base/utils/string_utils.h"
#include "base/utils/utils.h"

namespace OHOS::Ace {

using namespace icu;

constexpr int32_t INVALID_PRECISION = -1;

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

#define CHECK_NO_RETURN(status)                                        \
    do {                                                               \
        if ((status) > U_ZERO_ERROR) {                                 \
            LOGW("status = %{public}d", static_cast<int32_t>(status)); \
        }                                                              \
    } while (0)

const char JSON_PATH_CARVE = '.';
const char DEFAULT_LANGUAGE[] = "en-US";

const std::unordered_map<std::string, std::string> LANGUAGE_CODE_MAP {
    { "he", "iw" },
    { "fil", "tl" },
    { "id", "in" },
};

inline void UnicodeString2String(const UnicodeString& source, std::string& result)
{
    source.toUTF8String(result);
}

void GetLocalJsonObject(InternalResource::ResourceId id, std::string language, std::unique_ptr<JsonValue>& indexJson,
    std::unique_ptr<JsonValue>& json)
{
    if (indexJson == nullptr) {
        size_t size = 0;
        const uint8_t* buf = InternalResource::GetInstance().GetResource(id, size);
        if (buf == nullptr) {
            return;
        }

        std::string jsonStr(reinterpret_cast<const char*>(buf), size);
        const char* endMsg = nullptr;
        indexJson = JsonUtil::ParseJsonString(jsonStr, &endMsg);
        if (indexJson == nullptr) {
            LOGE("read indexletter json failed. reason: %{private}s.", endMsg);
            return;
        }
    }

    if (indexJson->Contains(language) && indexJson->GetValue(language)->IsObject()) {
        json = indexJson->GetValue(language);
    } else if (indexJson->Contains(DEFAULT_LANGUAGE) && indexJson->GetValue(DEFAULT_LANGUAGE)->IsObject()) {
        json = indexJson->GetValue(DEFAULT_LANGUAGE);
    }
}

// for entry.json
static std::unique_ptr<JsonValue> g_indexJsonEntry = nullptr;
static std::unique_ptr<JsonValue> g_indexJsonError = nullptr;
static std::mutex g_indexJsonEntryMutex;
static std::mutex g_indexJsonErrorMutex;

} // namespace

Localization::~Localization() = default;

void Localization::SetLocaleImpl(const std::string& language, const std::string& countryOrRegion,
    const std::string& script, const std::string& selectLanguage, const std::string& keywordsAndValues)
{
    locale_ = std::make_unique<LocaleProxy>(
        language.c_str(), countryOrRegion.c_str(), script.c_str(), keywordsAndValues.c_str());

    UErrorCode status = U_ZERO_ERROR;
    std::vector<std::string> keyValuePairs;
    StringUtils::StringSplitter(keywordsAndValues, ';', keyValuePairs);
    for (const auto& pair : keyValuePairs) {
        // [pair] is like "nu=arab" or "nu=" for most occasions, but may be "=" under extreme scenarios
        std::vector<std::string> res;
        StringUtils::StringSplitter(pair, '=', res);
        if (res.size() == 0) {
            continue;
        }
        auto value = (res.size() == 2) ? res[1] : "";
        locale_->instance.setUnicodeKeywordValue(res[0], value, status);
        CHECK_NO_RETURN(status);
    }

    languageTag_ = language;
    if (!script.empty()) {
        languageTag_.append("-").append(script);
    }
    fontLocale_ = languageTag_;
    if (!countryOrRegion.empty()) {
        languageTag_.append("-").append(countryOrRegion);
    }
    // Simple chinese
    if (languageTag_ == "zh-Hans-CN") {
        languageTag_ = "zh-CN";
        fontLocale_ = "";
    }

    selectLanguage_ = selectLanguage;
    // match json of latin
    if (selectLanguage_ == "jv-Latn") {
        selectLanguage_ = "b+jv+Latn";
    } else if (selectLanguage_ == "sr-Latn") {
        selectLanguage_ = "b+sr+Latn";
    }

    LOGI("SetLocale language tag: %{public}s, font locale: %{public}s, select language: %{public}s",
        languageTag_.c_str(), fontLocale_.c_str(), selectLanguage_.c_str());
    if (!isPromiseUsed_) {
        promise_.set_value(true);
        isPromiseUsed_ = true;
    }
}

std::string Localization::GetLanguage()
{
    WaitingForInit();
    if (locale_) {
        return locale_->instance.getLanguage();
    }
    return "";
}

std::string Localization::GetLanguageTag()
{
    WaitingForInit();
    return languageTag_;
}

std::string Localization::GetFontLocale()
{
    WaitingForInit();
    return fontLocale_;
}

std::string Localization::NumberFormat(double number)
{
    WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;

    icu::number::LocalizedNumberFormatter formatter = icu::number::NumberFormatter::withLocale(locale_->instance);
    icu::number::FormattedNumber formattedNumber = formatter.formatDouble(number, status);
    CHECK_RETURN(status, "");

    UnicodeString numberFormat = formattedNumber.toString(status);
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(numberFormat, ret);
    return ret;
}

std::string Localization::NumberFormat(int32_t number)
{
    WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;

    icu::number::LocalizedNumberFormatter formatter = icu::number::NumberFormatter::withLocale(locale_->instance);
    icu::number::FormattedNumber formattedNumber = formatter.formatInt(number, status);
    CHECK_RETURN(status, "");

    UnicodeString numberFormat = formattedNumber.toString(status);
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(numberFormat, ret);
    return ret;
}

std::string Localization::FormatPercent(int32_t number)
{
    WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;

    icu::number::LocalizedNumberFormatter formatter = icu::number::NumberFormatter::withLocale(locale_->instance);
    auto percentFormatter = formatter.unit(NoUnit::percent());
    auto formattedNumber = percentFormatter.formatInt(number, status);
    CHECK_RETURN(status, "");

    UnicodeString percentFormat = formattedNumber.toString(status);
    CHECK_RETURN(status, "");

    std::string ret;
    UnicodeString2String(percentFormat, ret);
    return ret;
}

std::vector<std::u16string> Localization::GetLetters(bool alphabet)
{
    WaitingForInit();
    std::vector<std::u16string> letters;
    size_t size = 0;
    const uint8_t* buf =
        InternalResource::GetInstance().GetResource(InternalResource::ResourceId::INDEXLETTER_BAR_JSON, size);
    if (buf == nullptr) {
        return letters;
    }

    std::string jsonStr(reinterpret_cast<const char*>(buf), size);
    const char* endMsg = nullptr;
    auto indexLetterJson = JsonUtil::ParseJsonString(jsonStr, &endMsg);
    if (indexLetterJson == nullptr) {
        return letters;
    }

    std::string language = locale_->instance.getLanguage();
    if (language == "zh") {
        language = language + "-" + std::string(locale_->instance.getCountry());
    }
    auto iter = LANGUAGE_CODE_MAP.find(language);
    if (iter != LANGUAGE_CODE_MAP.end()) {
        language = iter->second;
    }
    LOGI("[alphabet] Localization::GetLetters. language: %{private}s", language.c_str());
    std::unique_ptr<JsonValue> lettersSet;
    if (!indexLetterJson->Contains(language) || !indexLetterJson->GetValue(language)->IsObject()) {
        lettersSet = indexLetterJson->GetValue("default");
    } else {
        lettersSet = indexLetterJson->GetValue(language);
    }

    std::string letterType = alphabet ? "alphabet" : "index";
    std::unique_ptr<JsonValue> lettersArray;
    if (!lettersSet->Contains(letterType) || !lettersSet->GetValue(letterType)->IsArray()) {
        return letters;
    } else {
        lettersArray = lettersSet->GetValue(letterType)->GetChild();
    }

    while (lettersArray->IsValid()) {
        letters.push_back(StringUtils::Str8ToStr16(lettersArray->GetString()));
        lettersArray = lettersArray->GetNext();
    }
    return letters;
}

std::vector<std::u16string> Localization::GetIndexLetter()
{
    return GetLetters(false);
}

std::vector<std::u16string> Localization::GetIndexAlphabet()
{
    return GetLetters(true);
}

std::string Localization::GetEntryLetters(const std::string& lettersIndex)
{
    WaitingForInit();
    if (lettersIndex.empty()) {
        return "";
    }

    std::unique_ptr<JsonValue> localJsonEntry;
    auto language = selectLanguage_;
    auto iter = LANGUAGE_CODE_MAP.find(language);
    if (iter != LANGUAGE_CODE_MAP.end()) {
        language = iter->second;
    }
    {
        std::lock_guard<std::mutex> lock(g_indexJsonEntryMutex);
        GetLocalJsonObject(InternalResource::ResourceId::ENTRY_JSON, language, g_indexJsonEntry, localJsonEntry);
    }
    if (localJsonEntry == nullptr) {
        LOGW("read JsonObject fail. language: %{public}s.", selectLanguage_.c_str());
        return "";
    }

    std::vector<std::string> jsonLetterIndex;
    StringUtils::StringSplitter(lettersIndex, JSON_PATH_CARVE, jsonLetterIndex);

    for (const auto& letter : jsonLetterIndex) {
        if (localJsonEntry && localJsonEntry->Contains(letter)) {
            localJsonEntry = localJsonEntry->GetValue(letter);
        } else {
            return "";
        }
    }

    if (localJsonEntry->IsString()) {
        return localJsonEntry->GetString();
    }

    return "";
}

std::string Localization::GetErrorDescription(const std::string& errorIndex)
{
    WaitingForInit();
    if (errorIndex.empty()) {
        return "";
    }

    std::unique_ptr<JsonValue> localJsonError;
    auto language = selectLanguage_;
    auto iter = LANGUAGE_CODE_MAP.find(language);
    if (iter != LANGUAGE_CODE_MAP.end()) {
        language = iter->second;
    }
    {
        std::lock_guard<std::mutex> lock(g_indexJsonErrorMutex);
        GetLocalJsonObject(InternalResource::ResourceId::ERRORINFO_JSON, language, g_indexJsonError, localJsonError);
    }
    if (localJsonError == nullptr) {
        LOGW("read JsonObject fail. language: %{public}s.", selectLanguage_.c_str());
        return "";
    }

    if (localJsonError->Contains(errorIndex)) {
        localJsonError = localJsonError->GetValue(errorIndex);
    } else {
        LOGW("read error json failed. error path: %{private}s.", errorIndex.c_str());
        return "";
    }

    if (localJsonError->IsString()) {
        return localJsonError->GetString();
    }

    return "";
}

const std::vector<std::string>& Localization::GetLanguageList(const std::string& language)
{
    static const LinearMapNode<std::vector<std::string>> multiLanguageMap[] = {
        { "am", { "am" } },
        { "ar", { "ar" } },
        { "as", { "as" } },
        { "az", { "az-AZ" } },
        { "be", { "be" } },
        { "bg", { "bg" } },
        { "bn", { "bn" } },
        { "bo", { "bo-CN" } },
        { "bs", { "bs" } },
        { "ca", { "ca" } },
        { "cs", { "cs" } },
        { "da", { "da" } },
        { "de", { "de" } },
        { "el", { "el" } },
        { "en", { "en-US", "en-GB" } },
        { "es", { "es,es-US" } },
        { "et", { "et" } },
        { "fa", { "fa" } },
        { "fi", { "fi" } },
        { "fil", { "fil" } },
        { "fr", { "fr" } },
        { "gl", { "gl-ES" } },
        { "he", { "he" } },
        { "hi", { "hi" } },
        { "hr", { "hr" } },
        { "hu", { "hu" } },
        { "id", { "id" } },
        { "in", { "in" } },
        { "it", { "it" } },
        { "iw", { "iw" } },
        { "ja", { "ja" } },
        { "jv", { "jv-Latn" } },
        { "ka", { "ka-GE" } },
        { "kk", { "kk-KZ" } },
        { "km", { "km-KH" } },
        { "kn", { "kn" } },
        { "ko", { "ko" } },
        { "lo", { "lo-LA" } },
        { "lt", { "lt" } },
        { "lv", { "lv" } },
        { "mai", { "mai" } },
        { "mi", { "mi" } },
        { "mk", { "mk" } },
        { "ml", { "ml" } },
        { "mn", { "mn" } },
        { "mr", { "mr" } },
        { "ms", { "ms" } },
        { "my", { "my-ZG", "my-MM" } },
        { "nb", { "nb" } },
        { "ne", { "ne" } },
        { "nl", { "nl" } },
        { "or", { "or" } },
        { "pa", { "pa" } },
        { "pl", { "pl" } },
        { "pt", { "pt", "pt-PT" } },
        { "ro", { "ro" } },
        { "ru", { "ru" } },
        { "si", { "si-LK" } },
        { "sk", { "sk" } },
        { "sl", { "sl" } },
        { "sr", { "sr-Latn" } },
        { "sv", { "sv" } },
        { "sw", { "sw" } },
        { "ta", { "ta" } },
        { "te", { "te" } },
        { "th", { "th" } },
        { "tl", { "tl" } },
        { "tr", { "tr" } },
        { "ug", { "ug" } },
        { "uk", { "uk" } },
        { "ur", { "ur" } },
        { "uz", { "uz-UZ" } },
        { "vi", { "vi" } },
        { "zh", { "zh-CN", "zh-HK", "zh-TW" } },
        { "zz", { "zz-ZX" } },
    };
    int64_t list = BinarySearchFindIndex(multiLanguageMap, ArraySize(multiLanguageMap), language.c_str());
    if (list == -1) {
        static const std::vector<std::string> defaultLanguage = { "en-US" };
        return defaultLanguage;
    }
    return multiLanguageMap[list].value;
}

std::mutex Localization::mutex_;
std::shared_ptr<Localization> Localization::instance_;
bool Localization::firstInstance_ = true;

std::shared_ptr<Localization> Localization::GetInstance()
{
    std::lock_guard<std::mutex> lock(mutex_);
    if (!instance_) {
        instance_ = std::make_shared<Localization>();
    }
    return instance_;
}

void Localization::SetLocale(const std::string& language, const std::string& countryOrRegion, const std::string& script,
    const std::string& selectLanguage, const std::string& keywordsAndValues)
{
    std::lock_guard<std::mutex> lock(mutex_);

    if (instance_) {
        instance_->HandleOnChange();
        instance_->HandleOnMymrChange(script == "Qaag");
    }

    std::shared_ptr<Localization> instance;
    if (!firstInstance_ || !instance_) {
        if (instance_) {
            auto onMymrChange = instance_->GetOnMymrChange();
            instance_ = std::make_shared<Localization>();
            instance_->SetOnMymrChange(onMymrChange);
        } else {
            instance_ = std::make_shared<Localization>();
        }
    }

    firstInstance_ = false;
    instance = instance_;

    instance->SetLocaleImpl(language, countryOrRegion, script, selectLanguage, keywordsAndValues);
}

std::string Localization::ComputeScript(const std::string& language, const std::string& region)
{
    icu::Locale locale(language.c_str(), region.c_str());
    UErrorCode status = U_ZERO_ERROR;
    locale.addLikelySubtags(status);
    if (status != U_ZERO_ERROR) {
        return std::string();
    }
    return locale.getScript();
}

void Localization::ParseLocaleTag(
    const std::string& localeTag, std::string& language, std::string& script, std::string& region, bool needAddSubtags)
{
    UErrorCode status = U_ZERO_ERROR;
    icu::Locale locale = icu::Locale::forLanguageTag(icu::StringPiece(localeTag.c_str()), status);
    if (needAddSubtags) {
        locale.addLikelySubtags(status);
    }
    if (status != U_ZERO_ERROR) {
        return;
    }
    language = locale.getLanguage();
    script = locale.getScript();
    region = locale.getCountry();
}

bool Localization::ConvertToDouble(const std::string& str, double& outValue)
{
    char* end = nullptr;
    errno = 0;
    double value = std::strtod(str.c_str(), &end);
    if (!IsValidValue(end, str)) {
        return false;
    }
    outValue = value;
    return true;
}

bool Localization::IsValidValue(const char* end, const std::string& str)
{
    if (!end) {
        return false;
    }
    if (end == str.c_str() || errno == ERANGE || *end != '\0') {
        return false;
    }
    return true;
}

bool Localization::LocalizeNumber(const std::string &inputNum, std::string &outputNum, const int32_t precision)
{
    WaitingForInit();
    outputNum = inputNum;
    if (!locale_) {
        return false;
    }

    icu::number::LocalizedNumberFormatter numberFormat = icu::number::NumberFormatter::withLocale(locale_->instance);
    numberFormat = numberFormat.grouping(UNumberGroupingStrategy::UNUM_GROUPING_OFF);
    numberFormat = numberFormat.roundingMode(UNUM_ROUND_HALFUP);

    if (precision != INVALID_PRECISION) {
        numberFormat = numberFormat.precision(icu::number::Precision::fixedFraction(precision));
    }

    double num = 0.0;
    if (!Localization::ConvertToDouble(inputNum, num)) {
        LOGW("Failed to convert string to double: %{private}s", inputNum.c_str());
        return false;
    }

    UErrorCode status = U_ZERO_ERROR;
    UnicodeString formattedNum = numberFormat.formatDouble(num, status).toString(status);
    if (U_FAILURE(status)) {
        LOGW("LocalizeNumber formatDouble failed, status = %{public}d", status);
        return false;
    }

    outputNum.clear();
    UnicodeString2String(formattedNum, outputNum);
    return true;
}

std::string Localization::LocalizeDigits(const std::string& numStr)
{
    if (numStr.empty()) {
        return numStr;
    }
    WaitingForInit();
    if (!locale_) {
        return numStr;
    }

    icu::number::LocalizedNumberFormatter numberFormat =
        icu::number::NumberFormatter::withLocale(locale_->instance);

    std::string result;
    result.reserve(numStr.size());
    for (char ch : numStr) {
        if (ch >= '0' && ch <= '9') {
            UErrorCode status = U_ZERO_ERROR;
            icu::number::FormattedNumber formatted = numberFormat.formatInt(ch - '0', status);
            if (U_FAILURE(status)) {
                result.push_back(ch);
                continue;
            }
            UnicodeString digitStr = formatted.toString(status);
            if (U_FAILURE(status)) {
                result.push_back(ch);
                continue;
            }
            UnicodeString2String(digitStr, result);
        } else {
            result.push_back(ch);
        }
    }
    return result;
}

// ABI compatibility: delegate to DateTimeLocalization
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

const std::string Localization::FormatDateTimeMatchHourField(DateTime dateTime, const std::string& format)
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
    WaitingForInit();
    UErrorCode status = U_ZERO_ERROR;
    UPluralType pluralType = isCardinal ? UPluralType::UPLURAL_TYPE_CARDINAL : UPluralType::UPLURAL_TYPE_ORDINAL;
    PluralRules* pluralRules = PluralRules::forLocale(locale_->instance, pluralType, status);
    CHECK_RETURN(status, "");

    UnicodeString numberFormat = pluralRules->select(number);
    delete pluralRules;

    std::string ret;
    UnicodeString2String(numberFormat, ret);
    return ret;
}

} // namespace OHOS::Ace
