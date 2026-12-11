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

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "core/components/font/constants_converter.h"
#include "core/components/font/rosen_font_collection.h"
#include "rosen_text/font_collection.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"

namespace OHOS::Rosen {
namespace {
constexpr double MOCK_TEXT_WIDTH = 100.0;
constexpr double MOCK_TEXT_HEIGHT = 50.0;

class MockFontCollection : public FontCollection {
public:
    ~MockFontCollection() override = default;
    void DisableFallback() override {}
    void DisableSystemFont() override {}
    std::shared_ptr<Drawing::Typeface> LoadFont(const std::string&, const uint8_t*, size_t, uint32_t) override
    {
        return nullptr;
    }
    std::shared_ptr<Drawing::Typeface> LoadThemeFont(const std::string&, const uint8_t*, size_t) override
    {
        return nullptr;
    }
    std::vector<std::shared_ptr<Drawing::Typeface>> LoadThemeFont(
        const std::string&, const std::vector<std::pair<const uint8_t*, size_t>>&) override
    {
        return {};
    }
    void ClearThemeFont() override {}
    std::shared_ptr<Drawing::FontMgr> GetFontMgr() override
    {
        return nullptr;
    }
    LoadSymbolErrorCode LoadSymbolFont(const std::string&, const uint8_t*, size_t) override
    {
        return LoadSymbolErrorCode::LOAD_FAILED;
    }
    LoadSymbolErrorCode LoadSymbolJson(const std::string&, const uint8_t*, size_t) override
    {
        return LoadSymbolErrorCode::LOAD_FAILED;
    }
    void ClearCaches() override {}
    void SetCachesEnabled(bool) override {}
    bool UnloadFont(const std::string&) override
    {
        return false;
    }
    void UpdateDefaultFamilies() override {}
};

class MockTypography : public Typography {
public:
    ~MockTypography() override = default;
    double GetMaxWidth() const override { return MOCK_TEXT_WIDTH; }
    double GetHeight() const override { return MOCK_TEXT_HEIGHT; }
    double GetActualWidth() const override { return MOCK_TEXT_WIDTH; }
    double GetMinIntrinsicWidth() override { return 0.0; }
    double GetMaxIntrinsicWidth() override { return 0.0; }
    double GetAlphabeticBaseline() override { return 0.0; }
    double GetIdeographicBaseline() override { return 0.0; }
    double GetGlyphsBoundsTop() override { return 0.0; }
    double GetGlyphsBoundsBottom() override { return 0.0; }
    double GetGlyphsBoundsLeft() override { return 0.0; }
    double GetGlyphsBoundsRight() override { return 0.0; }
    bool DidExceedMaxLines() const override { return false; }
    int GetLineCount() const override { return 1; }
    void MarkDirty() override {}
    int32_t GetUnresolvedGlyphsCount() override { return 0; }
    void UpdateFontSize(size_t, size_t, float) override {}
    void SetIndents(const std::vector<float>&) override {}
    float DetectIndents(size_t) override { return 0.0f; }
    void Layout(double) override {}
    bool IsLayoutDone() const override { return true; }
    void Paint(SkCanvas*, double, double) override {}
    void Paint(Drawing::Canvas*, double, double) override {}
    void Paint(Drawing::Canvas*, Drawing::Path*, double, double) override {}
    std::vector<TextRect> GetTextRectsByBoundary(size_t, size_t, TextRectHeightStyle, TextRectWidthStyle) override
    {
        return {};
    }
    std::vector<TextRect> GetTextRectsOfPlaceholders() override { return {}; }
    IndexAndAffinity GetGlyphIndexByCoordinate(double, double) override
    {
        return IndexAndAffinity(0, Affinity::PREV);
    }
    IndexAndAffinity GetCharacterIndexByCoordinate(double, double, TextEncoding) const override
    {
        return IndexAndAffinity(0, Affinity::PREV);
    }
    Boundary GetCharacterRangeForGlyphRange(size_t, size_t, Boundary*, TextEncoding) const override
    {
        return Boundary(0, 0);
    }
    Boundary GetGlyphRangeForCharacterRange(size_t, size_t, Boundary*, TextEncoding) const override
    {
        return Boundary(0, 0);
    }
    Boundary GetWordBoundaryByIndex(size_t) override { return Boundary(0, 0); }
    Boundary GetActualTextRange(int, bool) override { return Boundary(0, 0); }
    Boundary GetEllipsisTextRange() const override { return Boundary(0, 0); }
    double GetLineHeight(int) override { return 0.0; }
    double GetLineWidth(int) override { return 0.0; }
    void SetAnimation(
        std::function<bool(const std::shared_ptr<TextEngine::SymbolAnimationConfig>&)>&) override {}
    std::function<bool(const std::shared_ptr<TextEngine::SymbolAnimationConfig>&)> GetAnimation() override
    {
        return nullptr;
    }
    void SetParagraghId(uint32_t) override {}
    Drawing::FontMetrics MeasureText() override { return {}; }
    bool GetLineInfo(int, bool, bool, LineMetrics*) override { return false; }
    std::vector<LineMetrics> GetLineMetrics() override { return {}; }
    bool GetLineMetricsAt(int, LineMetrics*) override { return false; }
    Drawing::FontMetrics GetFontMetrics(const TextStyle&) override { return {}; }
    bool GetLineFontMetrics(const size_t, size_t&, std::vector<Drawing::FontMetrics>&) override
    {
        return false;
    }
    std::vector<std::shared_ptr<TextLineBase>> GetTextLines() const override { return {}; }
    std::unique_ptr<Typography> CloneSelf() override { return std::make_unique<MockTypography>(); }
    double GetLongestLineWithIndent() const override { return 0.0; }
    void UpdateColor(size_t, size_t, const Drawing::Color&) override {}
    void* GetParagraph() override { return nullptr; }
    Drawing::RectI GeneratePaintRegion(double, double) const override { return Drawing::RectI(); }
    void Relayout(double, const TypographyStyle&, const std::vector<TextStyle>&) override {}
    void UpdateAllTextStyles(const TextStyle&) override {}
    void SetSkipTextBlobDrawing(bool) override {}
    bool HasSkipTextBlobDrawing() const override { return false; }
    void SetTextEffectAssociation(bool) override {}
    bool GetTextEffectAssociation() const override { return false; }
    std::vector<TextBlobRecordInfo> GetTextBlobRecordInfo() const override { return {}; }
    bool CanPaintAllText() const override { return false; }
    std::string GetDumpInfo() const override { return ""; }
    TextProcessState GetProcessState() const override { return TextProcessState::INIT; }
    TextDisplayState GetTextDisplayState() const override { return TextDisplayState::UNKNOWN; }
    TypographyStyle GetParagraphStyle() const override { return {}; }
    TextLayoutResult LayoutWithConstraints(const TextRectSize&) override { return {}; }
    std::vector<TextRange> GetVisibleTextRanges() const override { return {}; }
    void SetForceReuseRasterResult(bool) override {}
    bool GetForceReuseRasterResult() const override { return false; }
};

class MockTypographyCreate : public TypographyCreate {
public:
    ~MockTypographyCreate() override = default;
    void PushStyle(const TextStyle&) override {}
    void PopStyle() override {}
    void AppendText(const std::u16string&) override {}
    void AppendPlaceholder(const PlaceholderSpan&) override {}
    std::unique_ptr<Typography> CreateTypography() override { return std::make_unique<MockTypography>(); }
    std::unique_ptr<LineTypography> CreateLineTypography() override { return nullptr; }
};
} // namespace

std::shared_ptr<FontCollection> FontCollection::Create()
{
    return std::make_shared<MockFontCollection>();
}

std::unique_ptr<TypographyCreate> TypographyCreate::Create(
    const TypographyStyle&, std::shared_ptr<FontCollection>)
{
    return std::make_unique<MockTypographyCreate>();
}

void FontVariations::SetAxisValue(const std::string&, float, bool) {}

IndexAndAffinity::IndexAndAffinity(size_t charIndex, Affinity charAffinity)
    : index(charIndex), affinity(charAffinity) {}
} // namespace OHOS::Rosen

namespace OHOS::Ace {
namespace {
std::shared_ptr<OHOS::Rosen::FontCollection>& SharedFontCollection()
{
    static std::shared_ptr<OHOS::Rosen::FontCollection> fontCollection = OHOS::Rosen::FontCollection::Create();
    return fontCollection;
}
} // namespace

RosenFontCollection& RosenFontCollection::GetInstance()
{
    static RosenFontCollection instance;
    return instance;
}

std::shared_ptr<Rosen::FontCollection> RosenFontCollection::GetFontCollection()
{
    return SharedFontCollection();
}

Rosen::FontWeight Constants::ConvertTxtFontWeight(FontWeight fontWeight)
{
    switch (fontWeight) {
        case FontWeight::W100:
        case FontWeight::LIGHTER:
            return Rosen::FontWeight::W100;
        case FontWeight::W200:
            return Rosen::FontWeight::W200;
        case FontWeight::W300:
            return Rosen::FontWeight::W300;
        case FontWeight::W500:
        case FontWeight::MEDIUM:
            return Rosen::FontWeight::W500;
        case FontWeight::W600:
            return Rosen::FontWeight::W600;
        case FontWeight::W700:
        case FontWeight::BOLD:
            return Rosen::FontWeight::W700;
        case FontWeight::W800:
            return Rosen::FontWeight::W800;
        case FontWeight::W900:
        case FontWeight::BOLDER:
            return Rosen::FontWeight::W900;
        default:
            return Rosen::FontWeight::W400;
    }
}

Rosen::FontStyle Constants::ConvertTxtFontStyle(FontStyle fontStyle)
{
    return fontStyle == FontStyle::ITALIC ? Rosen::FontStyle::ITALIC : Rosen::FontStyle::NORMAL;
}

Rosen::TextAlign Constants::ConvertTxtTextAlign(TextAlign textAlign)
{
    switch (textAlign) {
        case TextAlign::LEFT:
            return Rosen::TextAlign::LEFT;
        case TextAlign::RIGHT:
            return Rosen::TextAlign::RIGHT;
        case TextAlign::CENTER:
            return Rosen::TextAlign::CENTER;
        case TextAlign::END:
            return Rosen::TextAlign::END;
        case TextAlign::JUSTIFY:
            return Rosen::TextAlign::JUSTIFY;
        default:
            return Rosen::TextAlign::START;
    }
}
} // namespace OHOS::Ace
