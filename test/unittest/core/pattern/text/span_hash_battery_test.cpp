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

#include "test/mock/frameworks/base/image/mock_pixel_map.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components_ng/pattern/text/span/span_group_hash_calculator.h"
#include "core/components_ng/pattern/text/span/image_span_view.h"
#include "core/components_ng/pattern/text/span/symbol_span_model_ng.h"
#include "core/components_ng/pattern/text/span_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Dimension TEST_DIMENSION(10.0, DimensionUnit::VP);
} // namespace

class SpanHashBatteryTest : public testing::Test {
public:
    void SetUp() override
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<TextTheme>()));
    }

    void TearDown() override
    {
        MockPipelineContext::TearDown();
    }

protected:
    RefPtr<SpanItem> MakeSpanItem(const std::u16string& content)
    {
        auto spanItem = AceType::MakeRefPtr<SpanItem>();
        spanItem->position = 0;
        spanItem->content = content;
        return spanItem;
    }
};

/**
 * @tc.name: HashFontStyleFullBattery001
 * @tc.desc: Test hash calculator with fully populated font and text line styles.
 * @tc.type: FUNC
 */
HWTEST_F(SpanHashBatteryTest, HashFontStyleFullBattery001, TestSize.Level1)
{
    auto spanItem = MakeSpanItem(u"styled");
    ASSERT_NE(spanItem->fontStyle, nullptr);
    spanItem->fontStyle->UpdateTextColor(Color::RED);
    spanItem->fontStyle->UpdateFontSize(TEST_DIMENSION);
    spanItem->fontStyle->UpdateItalicFontStyle(OHOS::Ace::FontStyle::ITALIC);
    spanItem->fontStyle->UpdateFontWeight(FontWeight::BOLD);
    spanItem->fontStyle->UpdateVariableFontWeight(400);
    spanItem->fontStyle->UpdateEnableVariableFontWeight(true);
    spanItem->fontStyle->UpdateEnableDeviceFontWeightCategory(true);
    spanItem->fontStyle->UpdateFontFamily(std::vector<std::string> { "TestSans" });
    spanItem->fontStyle->UpdateFontFeature(FONT_FEATURES_LIST { { "ss01", 1 } });
    spanItem->fontStyle->UpdateFontVariations(FONT_VARIATIONS_LIST { FontVariation { "wght", 400.0f, std::nullopt } });
    spanItem->fontStyle->UpdateTextDecoration(std::vector<TextDecoration> { TextDecoration::UNDERLINE });
    spanItem->fontStyle->UpdateTextDecorationColor(Color::BLACK);
    spanItem->fontStyle->UpdateStrokeWidth(TEST_DIMENSION);
    spanItem->fontStyle->UpdateStrokeColor(Color::BLUE);
    spanItem->fontStyle->UpdateTextDecorationStyle(TextDecorationStyle::WAVY);
    spanItem->fontStyle->UpdateTextDecorationOptions(TextDecorationOptions { true });
    spanItem->fontStyle->UpdateLetterSpacing(TEST_DIMENSION);
    Shadow textShadow;
    textShadow.SetBlurRadius(1.0);
    textShadow.SetOffsetX(2.0);
    textShadow.SetOffsetY(3.0);
    spanItem->fontStyle->UpdateTextShadow(std::vector<Shadow> { textShadow });
    spanItem->fontStyle->UpdateLineThicknessScale(1.5);
    spanItem->fontStyle->UpdateFontSizeScale(1.2);

    ASSERT_NE(spanItem->textLineStyle, nullptr);
    spanItem->textLineStyle->UpdateLineHeight(TEST_DIMENSION);
    spanItem->textLineStyle->UpdateLineHeightMultiply(1.5);
    spanItem->textLineStyle->UpdateBaselineOffset(TEST_DIMENSION);
    spanItem->textLineStyle->UpdateTextOverflow(TextOverflow::ELLIPSIS);
    spanItem->textLineStyle->UpdateTextAlign(TextAlign::CENTER);
    spanItem->textLineStyle->UpdateTextVerticalAlign(TextVerticalAlign::CENTER);
    spanItem->textLineStyle->UpdateMaxLines(3);
    spanItem->textLineStyle->UpdateTextIndent(TEST_DIMENSION);
    spanItem->textLineStyle->UpdateWordBreak(WordBreak::BREAK_ALL);
    spanItem->textLineStyle->UpdateLineSpacing(TEST_DIMENSION);
    spanItem->textLineStyle->UpdateIsOnlyBetweenLines(true);
    spanItem->textLineStyle->UpdateHalfLeading(true);
    spanItem->textLineStyle->UpdateParagraphSpacing(TEST_DIMENSION);
    spanItem->textLineStyle->UpdateTextDirection(TextDirection::LTR);
    std::list<RefPtr<SpanItem>> spans { spanItem };
    auto result = SpanGroupHashCalculator::Calculate(spans);
    EXPECT_EQ(result.contentHashes.size(), 1);
    EXPECT_EQ(result.styleHashes.size(), 1);
    auto styleHashes = SpanGroupHashCalculator::CalculateStyleHashes(spans);
    EXPECT_EQ(styleHashes.size(), 1);
}

/**
 * @tc.name: HashSplitBattery002
 * @tc.desc: Test hash calculator split and null guard branches.
 * @tc.type: FUNC
 */
HWTEST_F(SpanHashBatteryTest, HashSplitBattery002, TestSize.Level1)
{
    std::list<RefPtr<SpanItem>> spans;
    spans.push_back(MakeSpanItem(u"ab"));
    spans.push_back(MakeSpanItem(u"c\n"));
    spans.push_back(MakeSpanItem(u"de"));
    spans.push_back(nullptr);
    spans.push_back(MakeSpanItem(u"fg\n"));
    auto result = SpanGroupHashCalculator::Calculate(spans);
    EXPECT_EQ(result.contentHashes.size(), 2);
    EXPECT_EQ(result.styleHashes.size(), 2);
    auto styleHashes = SpanGroupHashCalculator::CalculateStyleHashes(spans);
    EXPECT_EQ(styleHashes.size(), 2);
    std::list<RefPtr<SpanItem>> emptySpans;
    auto emptyResult = SpanGroupHashCalculator::Calculate(emptySpans);
    EXPECT_TRUE(emptyResult.contentHashes.empty());
    EXPECT_TRUE(SpanGroupHashCalculator::CalculateStyleHashes(emptySpans).empty());
}

/**
 * @tc.name: ViewNullGuardBattery003
 * @tc.desc: Test image span view null guard branches for static setters.
 * @tc.type: FUNC
 */
HWTEST_F(SpanHashBatteryTest, ViewNullGuardBattery003, TestSize.Level1)
{
    ImageSpanView::SetVerticalAlign(nullptr, VerticalAlign::BOTTOM);
    ImageSpanView::SetBaselineOffset(nullptr, TEST_DIMENSION);
    RefPtr<PixelMap> pixMap = AceType::MakeRefPtr<MockPixelMap>();
    ImageSpanView::SetAlt(nullptr, pixMap);
    ImageResizableSlice slice;
    ImageSpanView::SetResizableSlice(nullptr, slice);
    ImageSpanView::GetResizableSlice(nullptr);
    ImageSpanView::ResetResizableSlice(nullptr);
    RefPtr<DrawingLattice> lattice;
    ImageSpanView::SetResizableLattice(nullptr, lattice);
    ImageSpanView::ResetResizableLattice(nullptr);
}
} // namespace OHOS::Ace::NG
