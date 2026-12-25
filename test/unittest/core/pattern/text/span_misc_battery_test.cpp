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

#include "core/components_ng/pattern/text/span/image_span_view.h"
#include "core/components_ng/pattern/text/span_model_ng.h"
#include "core/components_ng/pattern/text/span/span_object.h"
#include "core/components_ng/pattern/text/span/span_string.h"
#include "core/components_ng/pattern/text/span_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const Dimension TEST_DIMENSION(5.0);
} // namespace

class SpanMiscBatteryTest : public testing::Test {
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
};

/**
 * @tc.name: ImageSpanViewGuardBattery001
 * @tc.desc: Test image span view null-arm getters/setters and stack variants with pushed node.
 * @tc.type: FUNC
 */
HWTEST_F(SpanMiscBatteryTest, ImageSpanViewGuardBattery001, TestSize.Level1)
{
    EXPECT_EQ(ImageSpanView::GetImageSpanSrc(nullptr).GetSrc(), std::string());
    EXPECT_EQ(ImageSpanView::GetObjectFit(nullptr), ImageFit::COVER);
    EXPECT_EQ(ImageSpanView::GetVerticalAlign(nullptr), VerticalAlign::BOTTOM);
    EXPECT_FALSE(ImageSpanView::GetSpanTextBackgroundStyle(nullptr).backgroundColor.has_value());
    ImageSpanView::SetOnComplete(nullptr, [](const LoadImageSuccessEvent&) {});
    ImageSpanView::SetOnError(nullptr, [](const LoadImageFailEvent&) {});
    BorderRadiusProperty borderRadius;
    borderRadius.SetRadius(TEST_DIMENSION);
    ImageSpanView::SetBorderRadius(nullptr, borderRadius);
    ImageSpanView::ResetBorderRadius(nullptr);

    SpanModelNG spanModelNG;
    spanModelNG.Create(u"0123456789");
    auto spanNode = AceType::DynamicCast<SpanNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    ASSERT_NE(spanNode, nullptr);
    ImageSpanView::SetObjectFit(ImageFit::COVER);
    ImageSpanView::SetBaselineOffset(TEST_DIMENSION);
    TextBackgroundStyle style;
    style.backgroundColor = Color::RED;
    style.borderWidth = TEST_DIMENSION;
    style.borderColor = Color::BLACK;
    ImageSpanView::SetPlaceHolderStyle(style);
    auto* bridgeNode = reinterpret_cast<FrameNode*>(Referenced::RawPtr(spanNode));
    RefPtr<PixelMap> pixMap = AceType::MakeRefPtr<MockPixelMap>();
    ImageSpanView::SetPixelMap(bridgeNode, pixMap);
    ImageSpanView::SetSrc(bridgeNode, "picture.png", "bundleName", "moduleName", false);
    auto frameNode = ImageSpanView::CreateFrameNode(101);
    EXPECT_NE(frameNode, nullptr);
}

/**
 * @tc.name: TlvEmptyOptionalBattery002
 * @tc.desc: Test TLV encode/decode with all-optional-unset spans (empty write branches).
 * @tc.type: FUNC
 */
HWTEST_F(SpanMiscBatteryTest, TlvEmptyOptionalBattery002, TestSize.Level1)
{
    auto spanString = AceType::MakeRefPtr<SpanString>(u"0123456789");
    spanString->AddSpan(AceType::MakeRefPtr<FontSpan>(Font(), 0, 10));
    spanString->AddSpan(AceType::MakeRefPtr<DecorationSpan>(
        std::vector<TextDecoration> {}, std::nullopt, std::nullopt, std::nullopt, std::nullopt, 0, 10, nullptr));
    spanString->AddSpan(AceType::MakeRefPtr<LineHeightSpan>(TEST_DIMENSION, std::nullopt, 0, 10));
    spanString->AddSpan(AceType::MakeRefPtr<LineSpacingSpan>(TEST_DIMENSION, std::nullopt, 0, 10));
    spanString->AddSpan(AceType::MakeRefPtr<BackgroundColorSpan>(std::nullopt, 0, 10));
    spanString->AddSpan(AceType::MakeRefPtr<GestureSpan>(GestureStyle(), 0, 10));
    spanString->AddSpan(AceType::MakeRefPtr<ParagraphStyleSpan>(SpanParagraphStyle(), 0, 10));
    std::vector<uint8_t> buff;
    EXPECT_TRUE(spanString->EncodeTlv(buff));
    EXPECT_FALSE(buff.empty());
    auto decoded = SpanString::DecodeTlv(buff);
    EXPECT_NE(decoded, nullptr);
    EXPECT_EQ(decoded->GetU16string(), u"0123456789");

    auto emptyDecoString = AceType::MakeRefPtr<SpanString>(u"abcdefghij");
    emptyDecoString->AddSpan(AceType::MakeRefPtr<DecorationSpan>(
        std::vector<TextDecoration> { TextDecoration::NONE }, std::nullopt, std::nullopt, std::nullopt,
        std::nullopt, 0, 10, nullptr));
    std::vector<uint8_t> buff2;
    EXPECT_TRUE(emptyDecoString->EncodeTlv(buff2));
    auto decoded2 = SpanString::DecodeTlv(buff2);
    EXPECT_NE(decoded2, nullptr);
}
} // namespace OHOS::Ace::NG
