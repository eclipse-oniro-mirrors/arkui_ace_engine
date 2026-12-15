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
#include "span_style_native_impl.h"

#include <climits>

using namespace testing;
using namespace testing::ext;
using OHOS::Ace::SpanStyleModel::ConvertToOriginParagraphStyle;
using OHOS::Ace::SpanStyleModel::ConvertToOriginGestureStyle;
using OHOS::Ace::SpanStyleModel::ConvertToOriginSpanStyle;
using OHOS::Ace::SpanStyleModel::ConvertToCParagraphStyle;
using OHOS::Ace::SpanStyleModel::ConvertToCSpanStyle;
using OHOS::Ace::SpanStyleModel::ConvertToCTextShadowStyle;
using OHOS::Ace::SpanStyleModel::ConvertToCLineHeightStyle;
using OHOS::Ace::SpanStyleModel::ConvertToCImageAttachment;
using OHOS::Ace::SpanStyleModel::ConvertToOriginTextStyle;
using OHOS::Ace::SpanStyleModel::ConvertToCTextStyle;
using OHOS::Ace::SpanStyleModel::ConvertToOriginTextShadowStyle;
using OHOS::Ace::SpanStyleModel::ConvertToOriginLineHeightStyle;
using OHOS::Ace::SpanStyleModel::ConvertToOriginImageAttachment;
using OHOS::Ace::SpanStyleModel::ConvertToOriginCustomSpan;
using OHOS::Ace::SpanStyleModel::ConvertToCCustomSpan;
using OHOS::Ace::SpanStyleModel::ConvertToOriginUserDataSpan;
using OHOS::Ace::SpanStyleModel::ConvertToCUserDataSpan;
using OHOS::Ace::SpanStyleModel::ConvertToCGestureStyle;
using OHOS::Ace::SpanStyleModel::ConvertToOriginLineSpacingStyle;
using OHOS::Ace::SpanStyleModel::ConvertToOriginDecorationStyle;
using OHOS::Ace::SpanStyleModel::ConvertToOriginBaselineOffset;
using OHOS::Ace::SpanStyleModel::ConvertToOriginLetterSpacing;

namespace {
void ExpectApiOk(ArkUI_ErrorCode code)
{
    EXPECT_EQ(code, ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
}

void ExpectApiInvalid(ArkUI_ErrorCode code)
{
    EXPECT_EQ(code, ArkUI_ErrorCode::ARKUI_ERROR_CODE_PARAM_INVALID);
}

void ExpectApiBufferError(ArkUI_ErrorCode code)
{
    EXPECT_EQ(code, ArkUI_ErrorCode::ARKUI_ERROR_CODE_BUFFER_SIZE_ERROR);
}

constexpr uint32_t TEST_FONT_COLOR = 0xFF334455;
constexpr uint32_t TEST_STROKE_COLOR = 0xFF99AABB;

void DummyNodeEventCallback(ArkUI_NodeEvent* event) {}
void DummyGestureEventCallback(ArkUI_GestureEvent* event) {}
void DummyDrawLeadingMarginCallback(ArkUI_DrawContext* context, OH_ArkUI_LeadingMarginSpanDrawInfo* drawInfo) {}
float DummyGetLeadingMarginCallback()
{
    return 8.0f;
}
ArkUI_CustomSpanMetrics* DummyCustomSpanMeasureCallback(float width)
{
    return nullptr;
}
void DummyCustomSpanDrawCallback(ArkUI_DrawContext* context, ArkUI_CustomSpanDrawInfo* drawInfo) {}
} // namespace

class SpanStyleNativeImplTest : public testing::Test {
public:
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @tc.name: SpanStyleNativeImplTest_TextStyleFontApis_001
 * @tc.desc: Test OH_ArkUI_TextStyle_Create/Destroy defaults and
 * SetFontColor/SetFontSize/SetFontWeight/SetStrokeWidth/SetStrokeColor/SetSuperscript round trips.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, TextStyleFontApis_001, TestSize.Level1)
{
    OH_ArkUI_TextStyle* textStyle = OH_ArkUI_TextStyle_Create();
    ASSERT_NE(textStyle, nullptr);
    uint32_t fontColor = 0;
    float fontSize = 0.0f;
    uint32_t fontWeight = 0;
    ArkUI_FontStyle fontStyle = ArkUI_FontStyle::ARKUI_FONT_STYLE_NORMAL;
    float strokeWidth = 0.0f;
    uint32_t strokeColor = 0;
    OH_ArkUI_SuperscriptStyle superscript = OH_ArkUI_SuperscriptStyle::OH_ARKUI_SUPERSCRIPTSTYLE_NORMAL;
    ExpectApiOk(OH_ArkUI_TextStyle_GetFontColor(textStyle, &fontColor));
    EXPECT_EQ(fontColor, 0xFF000000);
    ExpectApiOk(OH_ArkUI_TextStyle_GetFontSize(textStyle, &fontSize));
    EXPECT_FLOAT_EQ(fontSize, 16.0f);
    ExpectApiOk(OH_ArkUI_TextStyle_GetFontWeight(textStyle, &fontWeight));
    EXPECT_EQ(fontWeight, 3);
    ExpectApiOk(OH_ArkUI_TextStyle_SetFontColor(textStyle, TEST_FONT_COLOR));
    ExpectApiOk(OH_ArkUI_TextStyle_SetFontSize(textStyle, 24.0f));
    ExpectApiOk(OH_ArkUI_TextStyle_SetFontWeight(textStyle, 7));
    ExpectApiOk(OH_ArkUI_TextStyle_SetFontStyle(textStyle, ArkUI_FontStyle::ARKUI_FONT_STYLE_ITALIC));
    ExpectApiOk(OH_ArkUI_TextStyle_SetStrokeWidth(textStyle, 1.5f));
    ExpectApiOk(OH_ArkUI_TextStyle_SetStrokeColor(textStyle, TEST_STROKE_COLOR));
    ExpectApiOk(OH_ArkUI_TextStyle_SetSuperscript(textStyle,
        OH_ArkUI_SuperscriptStyle::OH_ARKUI_SUPERSCRIPTSTYLE_SUPERSCRIPT));
    ExpectApiOk(OH_ArkUI_TextStyle_GetFontColor(textStyle, &fontColor));
    ExpectApiOk(OH_ArkUI_TextStyle_GetFontSize(textStyle, &fontSize));
    ExpectApiOk(OH_ArkUI_TextStyle_GetFontWeight(textStyle, &fontWeight));
    ExpectApiOk(OH_ArkUI_TextStyle_GetFontStyle(textStyle, &fontStyle));
    ExpectApiOk(OH_ArkUI_TextStyle_GetStrokeWidth(textStyle, &strokeWidth));
    ExpectApiOk(OH_ArkUI_TextStyle_GetStrokeColor(textStyle, &strokeColor));
    ExpectApiOk(OH_ArkUI_TextStyle_GetSuperscript(textStyle, &superscript));
    EXPECT_EQ(fontColor, TEST_FONT_COLOR);
    EXPECT_FLOAT_EQ(fontSize, 24.0f);
    EXPECT_EQ(fontWeight, 7);
    EXPECT_EQ(fontStyle, ArkUI_FontStyle::ARKUI_FONT_STYLE_ITALIC);
    EXPECT_FLOAT_EQ(strokeWidth, 1.5f);
    EXPECT_EQ(strokeColor, TEST_STROKE_COLOR);
    EXPECT_EQ(superscript, OH_ArkUI_SuperscriptStyle::OH_ARKUI_SUPERSCRIPTSTYLE_SUPERSCRIPT);
    OH_ArkUI_TextStyle_Destroy(textStyle);
    OH_ArkUI_TextStyle_Destroy(nullptr);
}

/**
 * @tc.name: SpanStyleNativeImplTest_TextStyleFontFamily_002
 * @tc.desc: Test OH_ArkUI_TextStyle_SetFontFamily/GetFontFamily round trip, buffer size error and null family branches.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, TextStyleFontFamily_002, TestSize.Level1)
{
    OH_ArkUI_TextStyle* textStyle = OH_ArkUI_TextStyle_Create();
    ASSERT_NE(textStyle, nullptr);
    ExpectApiOk(OH_ArkUI_TextStyle_SetFontFamily(textStyle, "TestFontFamily"));
    char smallBuffer[4] = { 0 };
    int32_t writeLength = 0;
    ExpectApiBufferError(
        OH_ArkUI_TextStyle_GetFontFamily(textStyle, smallBuffer, sizeof(smallBuffer), &writeLength));
    EXPECT_EQ(writeLength, 14);
    char buffer[32] = { 0 };
    ExpectApiOk(OH_ArkUI_TextStyle_GetFontFamily(textStyle, buffer, sizeof(buffer), &writeLength));
    EXPECT_STREQ(buffer, "TestFontFamily");
    EXPECT_EQ(writeLength, 14);
    ExpectApiInvalid(OH_ArkUI_TextStyle_SetFontFamily(textStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_TextStyle_SetFontFamily(nullptr, "TestFontFamily"));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontFamily(textStyle, nullptr, 32, &writeLength));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontFamily(textStyle, buffer, 32, nullptr));
    OH_ArkUI_TextStyle_Destroy(textStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_TextStyleNullParams_003
 * @tc.desc: Test OH_ArkUI_TextStyle set/get APIs return PARAM_INVALID for null style handle or null out pointer.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, TextStyleNullParams_003, TestSize.Level1)
{
    uint32_t fontColor = 0;
    float fontSize = 0.0f;
    uint32_t fontWeight = 0;
    ArkUI_FontStyle fontStyle = ArkUI_FontStyle::ARKUI_FONT_STYLE_NORMAL;
    float strokeWidth = 0.0f;
    uint32_t strokeColor = 0;
    OH_ArkUI_SuperscriptStyle superscript = OH_ArkUI_SuperscriptStyle::OH_ARKUI_SUPERSCRIPTSTYLE_NORMAL;
    ExpectApiInvalid(OH_ArkUI_TextStyle_SetFontColor(nullptr, TEST_FONT_COLOR));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontColor(nullptr, &fontColor));
    ExpectApiInvalid(OH_ArkUI_TextStyle_SetFontSize(nullptr, 24.0f));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontSize(nullptr, &fontSize));
    ExpectApiInvalid(OH_ArkUI_TextStyle_SetFontWeight(nullptr, 7));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontWeight(nullptr, &fontWeight));
    ExpectApiInvalid(OH_ArkUI_TextStyle_SetFontStyle(nullptr, fontStyle));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontStyle(nullptr, &fontStyle));
    ExpectApiInvalid(OH_ArkUI_TextStyle_SetStrokeWidth(nullptr, 1.5f));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetStrokeWidth(nullptr, &strokeWidth));
    ExpectApiInvalid(OH_ArkUI_TextStyle_SetStrokeColor(nullptr, TEST_STROKE_COLOR));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetStrokeColor(nullptr, &strokeColor));
    ExpectApiInvalid(OH_ArkUI_TextStyle_SetSuperscript(nullptr, superscript));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetSuperscript(nullptr, &superscript));
    OH_ArkUI_TextStyle* textStyle = OH_ArkUI_TextStyle_Create();
    ASSERT_NE(textStyle, nullptr);
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontColor(textStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontSize(textStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontWeight(textStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetFontStyle(textStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetStrokeWidth(textStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetStrokeColor(textStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_TextStyle_GetSuperscript(textStyle, nullptr));
    OH_ArkUI_TextStyle_Destroy(textStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_SpanStyleBasic_004
 * @tc.desc: Test OH_ArkUI_SpanStyle_Create/Destroy defaults, SetStart/SetLength round trip and styledKey null checks.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, SpanStyleBasic_004, TestSize.Level1)
{
    OH_ArkUI_SpanStyle* spanStyle = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(spanStyle, nullptr);
    int32_t start = -1;
    int32_t length = -1;
    OH_ArkUI_StyledStringKey styledKey = OH_ArkUI_StyledStringKey::OH_ARKUI_STYLEDSTRINGKEY_FONT;
    ExpectApiOk(OH_ArkUI_SpanStyle_GetStart(spanStyle, &start));
    ExpectApiOk(OH_ArkUI_SpanStyle_GetLength(spanStyle, &length));
    ExpectApiOk(OH_ArkUI_SpanStyle_GetStyledKey(spanStyle, &styledKey));
    EXPECT_EQ(start, 0);
    EXPECT_EQ(length, 0);
    EXPECT_EQ(styledKey, OH_ArkUI_StyledStringKey::OH_ARKUI_STYLEDSTRINGKEY_UNSPECIFIED);
    ExpectApiOk(OH_ArkUI_SpanStyle_SetStart(spanStyle, 3));
    ExpectApiOk(OH_ArkUI_SpanStyle_SetLength(spanStyle, 12));
    ExpectApiOk(OH_ArkUI_SpanStyle_GetStart(spanStyle, &start));
    ExpectApiOk(OH_ArkUI_SpanStyle_GetLength(spanStyle, &length));
    EXPECT_EQ(start, 3);
    EXPECT_EQ(length, 12);
    ExpectApiInvalid(OH_ArkUI_SpanStyle_SetStart(nullptr, 3));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_SetLength(nullptr, 12));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetStart(nullptr, &start));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetLength(spanStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetStyledKey(nullptr, &styledKey));
    OH_ArkUI_SpanStyle_Destroy(spanStyle);
    OH_ArkUI_SpanStyle_Destroy(nullptr);
}

/**
 * @tc.name: SpanStyleNativeImplTest_SpanStyleTextStyle_005
 * @tc.desc: Test OH_ArkUI_SpanStyle_SetTextStyle/GetTextStyle round trip and styledKey mismatch branch.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, SpanStyleTextStyle_005, TestSize.Level1)
{
    OH_ArkUI_SpanStyle* spanStyle = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(spanStyle, nullptr);
    OH_ArkUI_TextStyle outStyle = {};
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetTextStyle(spanStyle, &outStyle));
    OH_ArkUI_TextStyle* textStyle = OH_ArkUI_TextStyle_Create();
    ASSERT_NE(textStyle, nullptr);
    ExpectApiOk(OH_ArkUI_TextStyle_SetFontColor(textStyle, TEST_FONT_COLOR));
    ExpectApiOk(OH_ArkUI_TextStyle_SetFontSize(textStyle, 20.0f));
    OH_ArkUI_StyledStringKey styledKey = OH_ArkUI_StyledStringKey::OH_ARKUI_STYLEDSTRINGKEY_UNSPECIFIED;
    ExpectApiOk(OH_ArkUI_SpanStyle_SetTextStyle(spanStyle, textStyle));
    ExpectApiOk(OH_ArkUI_SpanStyle_GetStyledKey(spanStyle, &styledKey));
    EXPECT_EQ(styledKey, OH_ArkUI_StyledStringKey::OH_ARKUI_STYLEDSTRINGKEY_FONT);
    ExpectApiOk(OH_ArkUI_SpanStyle_GetTextStyle(spanStyle, &outStyle));
    EXPECT_EQ(outStyle.fontColor, TEST_FONT_COLOR);
    EXPECT_FLOAT_EQ(outStyle.fontSize, 20.0f);
    ExpectApiInvalid(OH_ArkUI_SpanStyle_SetTextStyle(spanStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_SetTextStyle(nullptr, textStyle));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetTextStyle(nullptr, &outStyle));
    OH_ArkUI_TextStyle_Destroy(textStyle);
    OH_ArkUI_SpanStyle_Destroy(spanStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_SpanStyleDecorationShadow_006
 * @tc.desc: Test OH_ArkUI_SpanStyle_SetDecorationStyle/GetDecorationStyle and SetTextShadowStyle/GetTextShadowStyle on
 * span style.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, SpanStyleDecorationShadow_006, TestSize.Level1)
{
    OH_ArkUI_SpanStyle* spanStyle = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(spanStyle, nullptr);
    OH_ArkUI_DecorationStyle decoration = {};
    decoration.type = ArkUI_TextDecorationType::ARKUI_TEXT_DECORATION_TYPE_UNDERLINE;
    decoration.color = 0xFF112233;
    decoration.style = ArkUI_TextDecorationStyle::ARKUI_TEXT_DECORATION_STYLE_WAVY;
    decoration.thicknessScale = 2.0f;
    decoration.enableMultiType = true;
    ExpectApiOk(OH_ArkUI_SpanStyle_SetDecorationStyle(spanStyle, &decoration));
    OH_ArkUI_DecorationStyle outDecoration = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetDecorationStyle(spanStyle, &outDecoration));
    EXPECT_EQ(outDecoration.type, ArkUI_TextDecorationType::ARKUI_TEXT_DECORATION_TYPE_UNDERLINE);
    EXPECT_EQ(outDecoration.color, 0xFF112233);
    EXPECT_EQ(outDecoration.style, ArkUI_TextDecorationStyle::ARKUI_TEXT_DECORATION_STYLE_WAVY);
    EXPECT_FLOAT_EQ(outDecoration.thicknessScale, 2.0f);
    EXPECT_TRUE(outDecoration.enableMultiType);
    OH_ArkUI_SpanStyle* shadowSpan = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(shadowSpan, nullptr);
    OH_ArkUI_TextShadowStyle shadowStyle = {};
    OH_ArkUI_ShadowOptions shadow = { 3.0f, ArkUI_ShadowType::ARKUI_SHADOW_TYPE_COLOR, 0xFF445566, 1.0f, -1.0f, true };
    shadowStyle.textShadow.push_back(shadow);
    ExpectApiOk(OH_ArkUI_SpanStyle_SetTextShadowStyle(shadowSpan, &shadowStyle));
    OH_ArkUI_TextShadowStyle outShadow = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetTextShadowStyle(shadowSpan, &outShadow));
    ASSERT_EQ(outShadow.textShadow.size(), 1);
    EXPECT_FLOAT_EQ(outShadow.textShadow[0].radius, 3.0f);
    EXPECT_EQ(outShadow.textShadow[0].color, 0xFF445566);
    ExpectApiInvalid(OH_ArkUI_SpanStyle_SetDecorationStyle(spanStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetDecorationStyle(shadowSpan, &outDecoration));
    OH_ArkUI_SpanStyle_Destroy(shadowSpan);
    OH_ArkUI_SpanStyle_Destroy(spanStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_SpanStyleSimpleStyles_007
 * @tc.desc: Test OH_ArkUI_SpanStyle_SetBaselineOffsetStyle/SetLetterSpacingStyle/SetLineHeightStyle/SetLineSpacingStyle
 * round trips on span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, SpanStyleSimpleStyles_007, TestSize.Level1)
{
    OH_ArkUI_SpanStyle* spanStyle = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(spanStyle, nullptr);
    OH_ArkUI_BaselineOffsetStyle baseline = { 4.0f };
    ExpectApiOk(OH_ArkUI_SpanStyle_SetBaselineOffsetStyle(spanStyle, &baseline));
    OH_ArkUI_BaselineOffsetStyle outBaseline = { 0.0f };
    ExpectApiOk(OH_ArkUI_SpanStyle_GetBaselineOffsetStyle(spanStyle, &outBaseline));
    EXPECT_FLOAT_EQ(outBaseline.baselineOffset, 4.0f);
    OH_ArkUI_LetterSpacingStyle letterSpacing = { 1.5f };
    ExpectApiOk(OH_ArkUI_SpanStyle_SetLetterSpacingStyle(spanStyle, &letterSpacing));
    OH_ArkUI_LetterSpacingStyle outLetterSpacing = { 0.0f };
    ExpectApiOk(OH_ArkUI_SpanStyle_GetLetterSpacingStyle(spanStyle, &outLetterSpacing));
    EXPECT_FLOAT_EQ(outLetterSpacing.letterSpacing, 1.5f);
    OH_ArkUI_LineHeightStyle lineHeight = { 30.0f, 1.2f };
    ExpectApiOk(OH_ArkUI_SpanStyle_SetLineHeightStyle(spanStyle, &lineHeight));
    OH_ArkUI_LineHeightStyle outLineHeight = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetLineHeightStyle(spanStyle, &outLineHeight));
    EXPECT_FLOAT_EQ(outLineHeight.lineHeight, 30.0f);
    ASSERT_TRUE(outLineHeight.lineHeightMultiple.has_value());
    EXPECT_FLOAT_EQ(outLineHeight.lineHeightMultiple.value(), 1.2f);
    OH_ArkUI_LineSpacingStyle lineSpacing = { 6.0f, true };
    ExpectApiOk(OH_ArkUI_SpanStyle_SetLineSpacingStyle(spanStyle, &lineSpacing));
    OH_ArkUI_LineSpacingStyle outLineSpacing = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetLineSpacingStyle(spanStyle, &outLineSpacing));
    EXPECT_FLOAT_EQ(outLineSpacing.lineSpacing, 6.0f);
    EXPECT_TRUE(outLineSpacing.onlyBetweenLines);
    ExpectApiInvalid(OH_ArkUI_SpanStyle_SetBaselineOffsetStyle(spanStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetLetterSpacingStyle(spanStyle, nullptr));
    OH_ArkUI_SpanStyle_Destroy(spanStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_SpanStyleBackgroundUserCustom_008
 * @tc.desc: Test OH_ArkUI_SpanStyle_SetBackgroundColorStyle, SetUserDataSpan and SetCustomSpan round trips on span.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, SpanStyleBackgroundUserCustom_008, TestSize.Level1)
{
    OH_ArkUI_SpanStyle* spanStyle = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(spanStyle, nullptr);
    OH_ArkUI_BackgroundColorStyle background = {};
    background.color = 0xFF667788;
    background.topLeftRadius = 1.0f;
    background.topRightRadius = 2.0f;
    background.bottomLeftRadius = 3.0f;
    background.bottomRightRadius = 4.0f;
    background.borderWidth = 0.5f;
    background.borderColor = 0xFFABCDEF;
    ExpectApiOk(OH_ArkUI_SpanStyle_SetBackgroundColorStyle(spanStyle, &background));
    OH_ArkUI_BackgroundColorStyle outBackground = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetBackgroundColorStyle(spanStyle, &outBackground));
    EXPECT_EQ(outBackground.color, 0xFF667788);
    EXPECT_FLOAT_EQ(outBackground.topLeftRadius, 1.0f);
    EXPECT_FLOAT_EQ(outBackground.bottomRightRadius, 4.0f);
    EXPECT_EQ(outBackground.borderColor, 0xFFABCDEF);
    static int userDataStorage = 42;
    OH_ArkUI_SpanStyle* userSpan = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(userSpan, nullptr);
    OH_ArkUI_UserDataSpan userData = { &userDataStorage };
    ExpectApiOk(OH_ArkUI_SpanStyle_SetUserDataSpan(userSpan, &userData));
    OH_ArkUI_UserDataSpan outUserData = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetUserDataSpan(userSpan, &outUserData));
    EXPECT_EQ(outUserData.userData, &userDataStorage);
    OH_ArkUI_SpanStyle* customSpanStyle = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(customSpanStyle, nullptr);
    OH_ArkUI_CustomSpan* customSpan = OH_ArkUI_CustomSpan_Create();
    ASSERT_NE(customSpan, nullptr);
    ExpectApiOk(OH_ArkUI_CustomSpan_RegisterOnMeasureCallback(customSpan, DummyCustomSpanMeasureCallback));
    ExpectApiOk(OH_ArkUI_CustomSpan_RegisterOnDrawCallback(customSpan, DummyCustomSpanDrawCallback));
    ExpectApiOk(OH_ArkUI_SpanStyle_SetCustomSpan(customSpanStyle, customSpan));
    OH_ArkUI_CustomSpan outCustomSpan = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetCustomSpan(customSpanStyle, &outCustomSpan));
    EXPECT_EQ(outCustomSpan.onMeasure, reinterpret_cast<void*>(DummyCustomSpanMeasureCallback));
    EXPECT_EQ(outCustomSpan.onDraw, reinterpret_cast<void*>(DummyCustomSpanDrawCallback));
    OH_ArkUI_CustomSpan_Destroy(customSpan);
    OH_ArkUI_SpanStyle_Destroy(customSpanStyle);
    OH_ArkUI_SpanStyle_Destroy(userSpan);
    OH_ArkUI_SpanStyle_Destroy(spanStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_SpanStyleGestureAndParagraph_009
 * @tc.desc: Test OH_ArkUI_SpanStyle_SetGestureStyle and SetParagraphStyle/GetParagraphStyle round trips with mismatch
 * branches.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, SpanStyleGestureAndParagraph_009, TestSize.Level1)
{
    OH_ArkUI_SpanStyle* spanStyle = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(spanStyle, nullptr);
    OH_ArkUI_GestureStyle* gestureStyle = OH_ArkUI_GestureStyle_Create();
    ASSERT_NE(gestureStyle, nullptr);
    ExpectApiOk(OH_ArkUI_GestureStyle_RegisterOnClickCallback(gestureStyle, DummyNodeEventCallback));
    ExpectApiOk(OH_ArkUI_GestureStyle_RegisterOnLongPressCallback(gestureStyle, DummyGestureEventCallback));
    ExpectApiOk(OH_ArkUI_SpanStyle_SetGestureStyle(spanStyle, gestureStyle));
    OH_ArkUI_GestureStyle outGesture = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetGestureStyle(spanStyle, &outGesture));
    EXPECT_EQ(outGesture.onClick, reinterpret_cast<void*>(DummyNodeEventCallback));
    EXPECT_EQ(outGesture.onLongPress, reinterpret_cast<void*>(DummyGestureEventCallback));
    OH_ArkUI_GestureStyle_Destroy(gestureStyle);
    OH_ArkUI_SpanStyle* paragraphSpan = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(paragraphSpan, nullptr);
    OH_ArkUI_ParagraphStyle* paragraphStyle = OH_ArkUI_ParagraphStyle_Create();
    ASSERT_NE(paragraphStyle, nullptr);
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTextAlign(paragraphStyle,
        ArkUI_TextAlignment::ARKUI_TEXT_ALIGNMENT_CENTER));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTextIndent(paragraphStyle, 8.0f));
    ExpectApiOk(OH_ArkUI_SpanStyle_SetParagraphStyle(paragraphSpan, paragraphStyle));
    OH_ArkUI_ParagraphStyle outParagraph = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetParagraphStyle(paragraphSpan, &outParagraph));
    EXPECT_EQ(outParagraph.textAlign, ArkUI_TextAlignment::ARKUI_TEXT_ALIGNMENT_CENTER);
    EXPECT_FLOAT_EQ(outParagraph.textIndent, 8.0f);
    ExpectApiInvalid(OH_ArkUI_SpanStyle_SetParagraphStyle(paragraphSpan, nullptr));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetParagraphStyle(spanStyle, &outParagraph));
    OH_ArkUI_ParagraphStyle_Destroy(paragraphStyle);
    OH_ArkUI_SpanStyle_Destroy(paragraphSpan);
    OH_ArkUI_SpanStyle_Destroy(spanStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ParagraphStyleBasic_010
 * @tc.desc: Test OH_ArkUI_ParagraphStyle_Create/Destroy defaults and SetTextAlign/SetMaxLines/SetTextIndent round
 * trips.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ParagraphStyleBasic_010, TestSize.Level1)
{
    OH_ArkUI_ParagraphStyle* paragraphStyle = OH_ArkUI_ParagraphStyle_Create();
    ASSERT_NE(paragraphStyle, nullptr);
    ArkUI_TextAlignment align = ArkUI_TextAlignment::ARKUI_TEXT_ALIGNMENT_START;
    ArkUI_TextOverflow overflow = ArkUI_TextOverflow::ARKUI_TEXT_OVERFLOW_ELLIPSIS;
    ArkUI_WordBreak wordBreak = ArkUI_WordBreak::ARKUI_WORD_BREAK_BREAK_ALL;
    ArkUI_TextDirection direction = ArkUI_TextDirection::ARKUI_TEXT_DIRECTION_RTL;
    ArkUI_TextVerticalAlignment verticalAlign = ArkUI_TextVerticalAlignment::ARKUI_TEXT_VERTICAL_ALIGNMENT_TOP;
    float textIndent = 0.0f;
    int32_t maxLines = 0;
    uint32_t width = 0;
    uint32_t spacing = 0;
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetTextAlign(paragraphStyle, &align));
    EXPECT_EQ(align, ArkUI_TextAlignment::ARKUI_TEXT_ALIGNMENT_START);
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetOverflow(paragraphStyle, &overflow));
    EXPECT_EQ(overflow, ArkUI_TextOverflow::ARKUI_TEXT_OVERFLOW_CLIP);
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetWordBreak(paragraphStyle, &wordBreak));
    EXPECT_EQ(wordBreak, ArkUI_WordBreak::ARKUI_WORD_BREAK_NORMAL);
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetMaxLines(paragraphStyle, &maxLines));
    EXPECT_EQ(maxLines, INT32_MAX);
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTextAlign(paragraphStyle, ArkUI_TextAlignment::ARKUI_TEXT_ALIGNMENT_END));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTextIndent(paragraphStyle, 16.0f));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetMaxLines(paragraphStyle, 5));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetOverflow(paragraphStyle, overflow));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetWordBreak(paragraphStyle, wordBreak));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetLeadingMarginWidth(paragraphStyle, 12));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetParagraphSpacing(paragraphStyle, 6));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTextDirection(paragraphStyle, direction));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTextVerticalAlign(paragraphStyle, verticalAlign));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetTextAlign(paragraphStyle, &align));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetTextIndent(paragraphStyle, &textIndent));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetMaxLines(paragraphStyle, &maxLines));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetLeadingMarginWidth(paragraphStyle, &width));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetParagraphSpacing(paragraphStyle, &spacing));
    EXPECT_EQ(align, ArkUI_TextAlignment::ARKUI_TEXT_ALIGNMENT_END);
    EXPECT_FLOAT_EQ(textIndent, 16.0f);
    EXPECT_EQ(maxLines, 5);
    EXPECT_EQ(width, 12);
    EXPECT_EQ(spacing, 6);
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_SetTextAlign(nullptr, align));
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_GetMaxLines(paragraphStyle, nullptr));
    OH_ArkUI_ParagraphStyle_Destroy(paragraphStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ParagraphStyleGradients_011
 * @tc.desc: Test OH_ArkUI_ParagraphStyle_SetLinearGradient/SetRadialGradient round trips and their mutual reset branch.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ParagraphStyleGradients_011, TestSize.Level1)
{
    OH_ArkUI_ParagraphStyle* paragraphStyle = OH_ArkUI_ParagraphStyle_Create();
    ASSERT_NE(paragraphStyle, nullptr);
    OH_ArkUI_LinearGradientOptions outLinear = {};
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_GetLinearGradient(paragraphStyle, &outLinear));
    OH_ArkUI_RadialGradientOptions outRadial = {};
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_GetRadialGradient(paragraphStyle, &outRadial));
    OH_ArkUI_LinearGradientOptions linear = {};
    linear.angle = ArkUI_OptionalFloat { 1, 90.0f };
    linear.direction = ArkUI_LinearGradientDirection::ARKUI_LINEAR_GRADIENT_DIRECTION_RIGHT;
    linear.repeating = false;
    linear.colorStop = { { 0xFF0000FF, 0.0f }, { 0xFFFFFFFF, 1.0f } };
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetLinearGradient(paragraphStyle, &linear));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetLinearGradient(paragraphStyle, &outLinear));
    EXPECT_EQ(outLinear.angle.isSet, 1);
    EXPECT_FLOAT_EQ(outLinear.angle.value, 90.0f);
    EXPECT_EQ(outLinear.direction, ArkUI_LinearGradientDirection::ARKUI_LINEAR_GRADIENT_DIRECTION_RIGHT);
    EXPECT_FALSE(outLinear.repeating);
    ASSERT_EQ(outLinear.colorStop.size(), 2);
    EXPECT_EQ(outLinear.colorStop[0].first, 0xFF0000FF);
    EXPECT_FLOAT_EQ(outLinear.colorStop[1].second, 1.0f);
    OH_ArkUI_RadialGradientOptions radial = {};
    radial.centerX = ArkUI_OptionalFloat { 1, 0.5f };
    radial.centerY = ArkUI_OptionalFloat { 1, 0.5f };
    radial.radius = ArkUI_OptionalFloat { 1, 10.0f };
    radial.repeating = true;
    radial.colorStop = { { 0xFF00FF00, 0.0f } };
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetRadialGradient(paragraphStyle, &radial));
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_GetLinearGradient(paragraphStyle, &outLinear));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetRadialGradient(paragraphStyle, &outRadial));
    EXPECT_EQ(outRadial.radius.isSet, 1);
    EXPECT_FLOAT_EQ(outRadial.radius.value, 10.0f);
    EXPECT_TRUE(outRadial.repeating);
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_SetLinearGradient(paragraphStyle, nullptr));
    OH_ArkUI_ParagraphStyle_Destroy(paragraphStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ParagraphStyleTailIndents_012
 * @tc.desc: Test OH_ArkUI_ParagraphStyle_SetTailIndents/GetTailIndent round trip, negative clamp, buffer error and
 * reset.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ParagraphStyleTailIndents_012, TestSize.Level1)
{
    OH_ArkUI_ParagraphStyle* paragraphStyle = OH_ArkUI_ParagraphStyle_Create();
    ASSERT_NE(paragraphStyle, nullptr);
    const float indents[3] = { 10.0f, -5.0f, 20.0f };
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTailIndents(paragraphStyle, indents, 3));
    float buffer[3] = { 0.0f, 0.0f, 0.0f };
    float* bufferPtr = buffer;
    uint32_t writeLength = 0;
    ExpectApiBufferError(OH_ArkUI_ParagraphStyle_GetTailIndents(paragraphStyle, &bufferPtr, 1, &writeLength));
    EXPECT_EQ(writeLength, 3);
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetTailIndents(paragraphStyle, &bufferPtr, 3, &writeLength));
    EXPECT_EQ(writeLength, 3);
    EXPECT_FLOAT_EQ(buffer[0], 10.0f);
    EXPECT_FLOAT_EQ(buffer[1], 0.0f);
    EXPECT_FLOAT_EQ(buffer[2], 20.0f);
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTailIndents(paragraphStyle, nullptr, 0));
    writeLength = 99;
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetTailIndents(paragraphStyle, &bufferPtr, 3, &writeLength));
    EXPECT_EQ(writeLength, 0);
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_SetTailIndents(nullptr, indents, 3));
    float* nullPtr = nullptr;
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_GetTailIndents(paragraphStyle, &nullPtr, 3, &writeLength));
    OH_ArkUI_ParagraphStyle_Destroy(paragraphStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_LeadingMarginDrawInfo_013
 * @tc.desc: Test OH_ArkUI_LeadingMarginSpanDrawInfo set/get fields and OH_ArkUI_ParagraphStyle leading margin callback
 * registration.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, LeadingMarginDrawInfo_013, TestSize.Level1)
{
    OH_ArkUI_LeadingMarginSpanDrawInfo* drawInfo = OH_ArkUI_LeadingMarginSpanDrawInfo_Create();
    ASSERT_NE(drawInfo, nullptr);
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_SetX(drawInfo, 1.0f));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_SetTop(drawInfo, 2.0f));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_SetBottom(drawInfo, 3.0f));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_SetBaseline(drawInfo, 4.0f));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_SetTextDirection(
        drawInfo, ArkUI_TextDirection::ARKUI_TEXT_DIRECTION_LTR));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_SetStart(drawInfo, 5));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_SetEnd(drawInfo, 6));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_SetFirst(drawInfo, true));
    float x = 0.0f;
    float top = 0.0f;
    float bottom = 0.0f;
    float baseline = 0.0f;
    ArkUI_TextDirection direction = ArkUI_TextDirection::ARKUI_TEXT_DIRECTION_AUTO;
    uint32_t start = 0;
    uint32_t end = 0;
    bool first = false;
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_GetX(drawInfo, &x));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_GetTop(drawInfo, &top));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_GetBottom(drawInfo, &bottom));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_GetBaseline(drawInfo, &baseline));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_GetTextDirection(drawInfo, &direction));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_GetStart(drawInfo, &start));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_GetEnd(drawInfo, &end));
    ExpectApiOk(OH_ArkUI_LeadingMarginSpanDrawInfo_GetFirst(drawInfo, &first));
    EXPECT_FLOAT_EQ(x, 1.0f);
    EXPECT_FLOAT_EQ(top, 2.0f);
    EXPECT_FLOAT_EQ(bottom, 3.0f);
    EXPECT_FLOAT_EQ(baseline, 4.0f);
    EXPECT_EQ(direction, ArkUI_TextDirection::ARKUI_TEXT_DIRECTION_LTR);
    EXPECT_EQ(start, 5);
    EXPECT_EQ(end, 6);
    EXPECT_TRUE(first);
    ExpectApiInvalid(OH_ArkUI_LeadingMarginSpanDrawInfo_SetX(nullptr, 1.0f));
    OH_ArkUI_LeadingMarginSpanDrawInfo_Destroy(drawInfo);
    OH_ArkUI_ParagraphStyle* paragraphStyle = OH_ArkUI_ParagraphStyle_Create();
    ASSERT_NE(paragraphStyle, nullptr);
    ExpectApiOk(OH_ArkUI_ParagraphStyle_RegisterOnDrawLeadingMarginCallback(
        paragraphStyle, DummyDrawLeadingMarginCallback));
    ExpectApiOk(OH_ArkUI_ParagraphStyle_RegisterOnGetLeadingMarginCallback(
        paragraphStyle, DummyGetLeadingMarginCallback));
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_RegisterOnDrawLeadingMarginCallback(paragraphStyle, nullptr));
    OH_ArkUI_ParagraphStyle_Destroy(paragraphStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_DecorationStyleApis_014
 * @tc.desc: Test OH_ArkUI_DecorationStyle_Create defaults and SetTextDecorationType/SetColor/SetThicknessScale round
 * trips.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, DecorationStyleApis_014, TestSize.Level1)
{
    OH_ArkUI_DecorationStyle* decorationStyle = OH_ArkUI_DecorationStyle_Create();
    ASSERT_NE(decorationStyle, nullptr);
    ArkUI_TextDecorationType type = ArkUI_TextDecorationType::ARKUI_TEXT_DECORATION_TYPE_UNDERLINE;
    ArkUI_TextDecorationStyle style = ArkUI_TextDecorationStyle::ARKUI_TEXT_DECORATION_STYLE_WAVY;
    uint32_t color = 0;
    float thicknessScale = 0.0f;
    bool enableMultiType = true;
    ExpectApiOk(OH_ArkUI_DecorationStyle_GetTextDecorationType(decorationStyle, &type));
    EXPECT_EQ(type, ArkUI_TextDecorationType::ARKUI_TEXT_DECORATION_TYPE_NONE);
    ExpectApiOk(OH_ArkUI_DecorationStyle_GetTextDecorationStyle(decorationStyle, &style));
    EXPECT_EQ(style, ArkUI_TextDecorationStyle::ARKUI_TEXT_DECORATION_STYLE_SOLID);
    ExpectApiOk(OH_ArkUI_DecorationStyle_GetThicknessScale(decorationStyle, &thicknessScale));
    EXPECT_FLOAT_EQ(thicknessScale, 1.0f);
    ExpectApiOk(OH_ArkUI_DecorationStyle_SetTextDecorationType(decorationStyle,
        ArkUI_TextDecorationType::ARKUI_TEXT_DECORATION_TYPE_UNDERLINE));
    ExpectApiOk(OH_ArkUI_DecorationStyle_SetColor(decorationStyle, 0xFF2468AC));
    ExpectApiOk(OH_ArkUI_DecorationStyle_SetTextDecorationStyle(decorationStyle,
        ArkUI_TextDecorationStyle::ARKUI_TEXT_DECORATION_STYLE_WAVY));
    ExpectApiOk(OH_ArkUI_DecorationStyle_SetThicknessScale(decorationStyle, 2.5f));
    ExpectApiOk(OH_ArkUI_DecorationStyle_SetEnableMultiType(decorationStyle, true));
    ExpectApiOk(OH_ArkUI_DecorationStyle_GetTextDecorationType(decorationStyle, &type));
    ExpectApiOk(OH_ArkUI_DecorationStyle_GetTextDecorationStyle(decorationStyle, &style));
    ExpectApiOk(OH_ArkUI_DecorationStyle_GetColor(decorationStyle, &color));
    ExpectApiOk(OH_ArkUI_DecorationStyle_GetThicknessScale(decorationStyle, &thicknessScale));
    ExpectApiOk(OH_ArkUI_DecorationStyle_GetEnableMultiType(decorationStyle, &enableMultiType));
    EXPECT_EQ(type, ArkUI_TextDecorationType::ARKUI_TEXT_DECORATION_TYPE_UNDERLINE);
    EXPECT_EQ(style, ArkUI_TextDecorationStyle::ARKUI_TEXT_DECORATION_STYLE_WAVY);
    EXPECT_EQ(color, 0xFF2468AC);
    EXPECT_FLOAT_EQ(thicknessScale, 2.5f);
    EXPECT_TRUE(enableMultiType);
    ExpectApiInvalid(OH_ArkUI_DecorationStyle_SetColor(nullptr, 0));
    ExpectApiInvalid(OH_ArkUI_DecorationStyle_GetEnableMultiType(decorationStyle, nullptr));
    OH_ArkUI_DecorationStyle_Destroy(decorationStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_BackgroundColorStyleApis_015
 * @tc.desc: Test OH_ArkUI_BackgroundColorStyle_SetColor/SetRadius/SetBorderWidth/SetBorderColor round trips with null
 * checks.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, BackgroundColorStyleApis_015, TestSize.Level1)
{
    OH_ArkUI_BackgroundColorStyle* style = OH_ArkUI_BackgroundColorStyle_Create();
    ASSERT_NE(style, nullptr);
    ExpectApiOk(OH_ArkUI_BackgroundColorStyle_SetColor(style, 0xFFCCDDEE));
    ExpectApiOk(OH_ArkUI_BackgroundColorStyle_SetRadius(style, 1.0f, 2.0f, 3.0f, 4.0f));
    ExpectApiOk(OH_ArkUI_BackgroundColorStyle_SetBorderWidth(style, 0.5f));
    ExpectApiOk(OH_ArkUI_BackgroundColorStyle_SetBorderColor(style, 0xFF123456));
    uint32_t color = 0;
    uint32_t borderColor = 0;
    float topLeft = 0.0f;
    float topRight = 0.0f;
    float bottomLeft = 0.0f;
    float bottomRight = 0.0f;
    float borderWidth = 0.0f;
    ExpectApiOk(OH_ArkUI_BackgroundColorStyle_GetColor(style, &color));
    ExpectApiOk(OH_ArkUI_BackgroundColorStyle_GetRadius(style, &topLeft, &topRight, &bottomLeft, &bottomRight));
    ExpectApiOk(OH_ArkUI_BackgroundColorStyle_GetBorderWidth(style, &borderWidth));
    ExpectApiOk(OH_ArkUI_BackgroundColorStyle_GetBorderColor(style, &borderColor));
    EXPECT_EQ(color, 0xFFCCDDEE);
    EXPECT_FLOAT_EQ(topLeft, 1.0f);
    EXPECT_FLOAT_EQ(topRight, 2.0f);
    EXPECT_FLOAT_EQ(bottomLeft, 3.0f);
    EXPECT_FLOAT_EQ(bottomRight, 4.0f);
    EXPECT_FLOAT_EQ(borderWidth, 0.5f);
    EXPECT_EQ(borderColor, 0xFF123456);
    ExpectApiInvalid(OH_ArkUI_BackgroundColorStyle_SetColor(nullptr, 0));
    ExpectApiInvalid(OH_ArkUI_BackgroundColorStyle_GetRadius(style, &topLeft, &topRight, &bottomLeft, nullptr));
    ExpectApiInvalid(OH_ArkUI_BackgroundColorStyle_GetBorderColor(style, nullptr));
    OH_ArkUI_BackgroundColorStyle_Destroy(style);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ImageAttachmentResource_016
 * @tc.desc: Test OH_ArkUI_ImageAttachment defaults and SetResource/GetResource/SetImageTag/GetImageTag with null
 * pixelmap branches.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ImageAttachmentResource_016, TestSize.Level1)
{
    OH_ArkUI_ImageAttachment* imageAttachment = OH_ArkUI_ImageAttachment_Create();
    ASSERT_NE(imageAttachment, nullptr);
    ArkUI_ObjectFit objectFit = ArkUI_ObjectFit::ARKUI_OBJECT_FIT_CONTAIN;
    ArkUI_ImageSpanAlignment verticalAlign = ArkUI_ImageSpanAlignment::ARKUI_IMAGE_SPAN_ALIGNMENT_TOP;
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetObjectFit(imageAttachment, &objectFit));
    EXPECT_EQ(objectFit, ArkUI_ObjectFit::ARKUI_OBJECT_FIT_COVER);
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetVerticalAlign(imageAttachment, &verticalAlign));
    EXPECT_EQ(verticalAlign, ArkUI_ImageSpanAlignment::ARKUI_IMAGE_SPAN_ALIGNMENT_BOTTOM);
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_SetPixelMap(imageAttachment, nullptr));
    OH_PixelmapNative* pixelMap = nullptr;
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetPixelMap(imageAttachment, &pixelMap));
    EXPECT_EQ(pixelMap, nullptr);
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetResource(imageAttachment, "app.media.icon"));
    char smallBuffer[4] = { 0 };
    int32_t writeLength = 0;
    ExpectApiBufferError(
        OH_ArkUI_ImageAttachment_GetResource(imageAttachment, smallBuffer, sizeof(smallBuffer), &writeLength));
    char buffer[32] = { 0 };
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetResource(imageAttachment, buffer, sizeof(buffer), &writeLength));
    EXPECT_STREQ(buffer, "app.media.icon");
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_SetResource(imageAttachment, nullptr));
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetImageTag(imageAttachment, "tag01"));
    char tagBuffer[16] = { 0 };
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetImageTag(imageAttachment, sizeof(tagBuffer), tagBuffer, &writeLength));
    EXPECT_STREQ(tagBuffer, "tag01");
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_SetImageTag(imageAttachment, nullptr));
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_GetResource(nullptr, buffer, sizeof(buffer), &writeLength));
    OH_ArkUI_ImageAttachment_Destroy(imageAttachment);
    OH_ArkUI_ImageAttachment_Destroy(nullptr);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ImageAttachmentLayout_017
 * @tc.desc: Test OH_ArkUI_ImageAttachment
 * SetSizeWidth/SetSizeHeight/SetVerticalAlign/SetMargin/SetPadding/SetBorderRadiuses/SetSyncLoad/SetSupportSvg round
 * trips.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ImageAttachmentLayout_017, TestSize.Level1)
{
    OH_ArkUI_ImageAttachment* imageAttachment = OH_ArkUI_ImageAttachment_Create();
    ASSERT_NE(imageAttachment, nullptr);
    float width = -1.0f;
    float height = -1.0f;
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetSizeWidth(imageAttachment, &width));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetSizeHeight(imageAttachment, &height));
    EXPECT_FLOAT_EQ(width, 0.0f);
    EXPECT_FLOAT_EQ(height, 0.0f);
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetSizeWidth(imageAttachment, 64.0f));
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetSizeHeight(imageAttachment, 32.0f));
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetVerticalAlign(imageAttachment,
        ArkUI_ImageSpanAlignment::ARKUI_IMAGE_SPAN_ALIGNMENT_TOP));
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetObjectFit(imageAttachment, ArkUI_ObjectFit::ARKUI_OBJECT_FIT_CONTAIN));
    ArkUI_Margin margin = { 1.0f, 2.0f, 3.0f, 4.0f };
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetMargin(imageAttachment, margin));
    ArkUI_Margin padding = { 5.0f, 6.0f, 7.0f, 8.0f };
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetPadding(imageAttachment, padding));
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetBorderRadiuses(imageAttachment, 9.0f, 10.0f, 11.0f, 12.0f));
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetSyncLoad(imageAttachment, true));
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetSupportSvg(imageAttachment, true));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetSizeWidth(imageAttachment, &width));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetSizeHeight(imageAttachment, &height));
    ArkUI_Margin outMargin = {};
    ArkUI_Margin outPadding = {};
    float topLeft = 0.0f;
    float bottomRight = 0.0f;
    bool syncLoad = false;
    bool supportSvg = false;
    ArkUI_ObjectFit objectFit = ArkUI_ObjectFit::ARKUI_OBJECT_FIT_COVER;
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetMargin(imageAttachment, &outMargin));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetPadding(imageAttachment, &outPadding));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetBorderRadiuses(imageAttachment, &topLeft, &topLeft,
        &topLeft, &bottomRight));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetSyncLoad(imageAttachment, &syncLoad));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetSupportSvg(imageAttachment, &supportSvg));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetObjectFit(imageAttachment, &objectFit));
    EXPECT_FLOAT_EQ(width, 64.0f);
    EXPECT_FLOAT_EQ(height, 32.0f);
    EXPECT_FLOAT_EQ(outMargin.top, 1.0f);
    EXPECT_FLOAT_EQ(outPadding.bottom, 7.0f);
    EXPECT_FLOAT_EQ(bottomRight, 12.0f);
    EXPECT_TRUE(syncLoad);
    EXPECT_TRUE(supportSvg);
    EXPECT_EQ(objectFit, ArkUI_ObjectFit::ARKUI_OBJECT_FIT_CONTAIN);
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_SetSizeWidth(nullptr, 1.0f));
    OH_ArkUI_ImageAttachment_Destroy(imageAttachment);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ImageAttachmentFilterAndResizable_018
 * @tc.desc: Test OH_ArkUI_ImageAttachment_SetColorFilter/GetColorFilter and Set/GetResizableSlice plus lattice null and
 * unset branches.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ImageAttachmentFilterAndResizable_018, TestSize.Level1)
{
    OH_ArkUI_ImageAttachment* imageAttachment = OH_ArkUI_ImageAttachment_Create();
    ASSERT_NE(imageAttachment, nullptr);
    const float matrix[4] = { 0.1f, 0.2f, 0.3f, 0.4f };
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetColorFilter(imageAttachment, matrix, 4));
    float outMatrix[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    float* outMatrixPtr = outMatrix;
    uint32_t writeLength = 0;
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetColorFilter(imageAttachment, &outMatrixPtr, 4, &writeLength));
    EXPECT_EQ(writeLength, 4);
    EXPECT_FLOAT_EQ(outMatrix[0], 0.1f);
    EXPECT_FLOAT_EQ(outMatrix[3], 0.4f);
    float left = 0.0f;
    float top = 0.0f;
    float right = 0.0f;
    float bottom = 0.0f;
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_GetResizableLattice(imageAttachment, nullptr));
    int dummyValue = 0;
    EXPECT_EQ(OH_ArkUI_ImageAttachment_GetResizableLattice(imageAttachment,
        reinterpret_cast<OH_Drawing_Lattice*>(&dummyValue)),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_GET_INFO_FAILED);
    EXPECT_EQ(OH_ArkUI_ImageAttachment_GetResizableSlice(imageAttachment, &left, &top, &right, &bottom),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_GET_INFO_FAILED);
    ExpectApiOk(OH_ArkUI_ImageAttachment_SetResizableSlice(imageAttachment, 1.0f, 2.0f, 3.0f, 4.0f));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetResizableSlice(imageAttachment, &left, &top, &right, &bottom));
    EXPECT_FLOAT_EQ(left, 1.0f);
    EXPECT_FLOAT_EQ(top, 2.0f);
    EXPECT_FLOAT_EQ(right, 3.0f);
    EXPECT_FLOAT_EQ(bottom, 4.0f);
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_SetColorFilter(nullptr, matrix, 4));
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_SetColorFilter(imageAttachment, nullptr, 4));
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_SetDrawingColorFilter(imageAttachment, nullptr));
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_SetResizableLattice(imageAttachment, nullptr));
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_GetColorFilter(imageAttachment, &outMatrixPtr, 1, &writeLength));
    OH_ArkUI_ImageAttachment_Destroy(imageAttachment);
}

/**
 * @tc.name: SpanStyleNativeImplTest_StyleObjectApis_019
 * @tc.desc: Test OH_ArkUI_BaselineOffsetStyle/LetterSpacingStyle/LineHeightStyle/LineSpacingStyle/UrlStyle object APIs
 * roundtrip.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, StyleObjectApis_019, TestSize.Level1)
{
    OH_ArkUI_BaselineOffsetStyle* baseline = OH_ArkUI_BaselineOffsetStyle_Create();
    ASSERT_NE(baseline, nullptr);
    ExpectApiOk(OH_ArkUI_BaselineOffsetStyle_SetBaselineOffset(baseline, 4.0f));
    float baselineOffset = 0.0f;
    ExpectApiOk(OH_ArkUI_BaselineOffsetStyle_GetBaselineOffset(baseline, &baselineOffset));
    EXPECT_FLOAT_EQ(baselineOffset, 4.0f);
    ExpectApiInvalid(OH_ArkUI_BaselineOffsetStyle_SetBaselineOffset(nullptr, 4.0f));
    OH_ArkUI_BaselineOffsetStyle_Destroy(baseline);
    OH_ArkUI_LetterSpacingStyle* letter = OH_ArkUI_LetterSpacingStyle_Create();
    ASSERT_NE(letter, nullptr);
    ExpectApiOk(OH_ArkUI_LetterSpacingStyle_SetLetterSpacing(letter, 1.5f));
    float letterSpacing = 0.0f;
    ExpectApiOk(OH_ArkUI_LetterSpacingStyle_GetLetterSpacing(letter, &letterSpacing));
    EXPECT_FLOAT_EQ(letterSpacing, 1.5f);
    OH_ArkUI_LetterSpacingStyle_Destroy(letter);
    OH_ArkUI_LineHeightStyle* lineHeight = OH_ArkUI_LineHeightStyle_Create();
    ASSERT_NE(lineHeight, nullptr);
    ExpectApiOk(OH_ArkUI_LineHeightStyle_SetLineHeight(lineHeight, 40.0f));
    ExpectApiOk(OH_ArkUI_LineHeightStyle_SetLineHeightMultiple(lineHeight, 1.5f));
    float outLineHeight = 0.0f;
    float outMultiple = 0.0f;
    ExpectApiOk(OH_ArkUI_LineHeightStyle_GetLineHeight(lineHeight, &outLineHeight));
    ExpectApiOk(OH_ArkUI_LineHeightStyle_GetLineHeightMultiple(lineHeight, &outMultiple));
    EXPECT_FLOAT_EQ(outLineHeight, 40.0f);
    EXPECT_FLOAT_EQ(outMultiple, 1.5f);
    OH_ArkUI_LineHeightStyle_Destroy(lineHeight);
    OH_ArkUI_LineSpacingStyle* spacing = OH_ArkUI_LineSpacingStyle_Create();
    ASSERT_NE(spacing, nullptr);
    ExpectApiOk(OH_ArkUI_LineSpacingStyle_SetLineSpacing(spacing, 6.0f));
    ExpectApiOk(OH_ArkUI_LineSpacingStyle_SetOnlyBetweenLines(spacing, true));
    float lineSpacing = 0.0f;
    bool onlyBetweenLines = false;
    ExpectApiOk(OH_ArkUI_LineSpacingStyle_GetLineSpacing(spacing, &lineSpacing));
    ExpectApiOk(OH_ArkUI_LineSpacingStyle_GetOnlyBetweenLines(spacing, &onlyBetweenLines));
    EXPECT_FLOAT_EQ(lineSpacing, 6.0f);
    EXPECT_TRUE(onlyBetweenLines);
    OH_ArkUI_LineSpacingStyle_Destroy(spacing);
    OH_ArkUI_UrlStyle* url = OH_ArkUI_UrlStyle_Create();
    ASSERT_NE(url, nullptr);
    ExpectApiOk(OH_ArkUI_UrlStyle_SetUrl(url, "https://example.com"));
    char urlBuffer[32] = { 0 };
    int32_t writeLength = 0;
    ExpectApiOk(OH_ArkUI_UrlStyle_GetUrl(url, urlBuffer, sizeof(urlBuffer), &writeLength));
    EXPECT_STREQ(urlBuffer, "https://example.com");
    ExpectApiBufferError(OH_ArkUI_UrlStyle_GetUrl(url, urlBuffer, 4, &writeLength));
    OH_ArkUI_UrlStyle_Destroy(url);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ConvertTextShadowLineHeight_020
 * @tc.desc: Test ConvertToOriginTextStyle/ConvertToCTextStyle and shadow/line height ConvertToOrigin/ConvertToC
 * conversions.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ConvertTextShadowLineHeight_020, TestSize.Level1)
{
    OH_ArkUI_TextStyle textStyle = {};
    textStyle.fontColor = TEST_FONT_COLOR;
    textStyle.fontFamily = "TestFontFamily";
    textStyle.fontSize = -1.0f;
    textStyle.fontWeight = 5;
    textStyle.strokeWidth = 2.0f;
    textStyle.strokeColor = TEST_STROKE_COLOR;
    auto originText = ConvertToOriginTextStyle(textStyle);
    EXPECT_EQ(originText.fontColor, TEST_FONT_COLOR);
    EXPECT_EQ(originText.fontFamily, "TestFontFamily");
    EXPECT_FLOAT_EQ(originText.fontSize, 16.0f);
    EXPECT_EQ(originText.fontWeight, 5);
    originText.fontSize = 24.0f;
    auto cText = ConvertToCTextStyle(originText);
    EXPECT_EQ(cText.fontColor, TEST_FONT_COLOR);
    EXPECT_FLOAT_EQ(cText.fontSize, 24.0f);
    EXPECT_EQ(cText.strokeColor, TEST_STROKE_COLOR);
    OH_ArkUI_TextShadowStyle shadowStyle = {};
    OH_ArkUI_ShadowOptions shadow = { -1.0f, ArkUI_ShadowType::ARKUI_SHADOW_TYPE_COLOR, 0xFF001122, 1.0f, 2.0f, true };
    shadowStyle.textShadow.push_back(shadow);
    auto originShadow = ConvertToOriginTextShadowStyle(shadowStyle);
    ASSERT_EQ(originShadow.textShadow.size(), 1);
    EXPECT_FLOAT_EQ(originShadow.textShadow[0].radius, 0.0f);
    EXPECT_EQ(originShadow.textShadow[0].color, 0xFF001122);
    auto cShadow = ConvertToCTextShadowStyle(originShadow);
    ASSERT_EQ(cShadow.textShadow.size(), 1);
    EXPECT_FLOAT_EQ(cShadow.textShadow[0].radius, 0.0f);
    EXPECT_TRUE(cShadow.textShadow[0].isFill);
    OH_ArkUI_LineHeightStyle lineHeight = { 30.0f, -1.0f };
    auto originLineHeight = ConvertToOriginLineHeightStyle(lineHeight);
    EXPECT_FLOAT_EQ(originLineHeight.lineHeight, 30.0f);
    EXPECT_FALSE(originLineHeight.lineHeightMultiple.has_value());
    originLineHeight.lineHeightMultiple = 1.2;
    auto cLineHeight = ConvertToCLineHeightStyle(originLineHeight);
    EXPECT_FLOAT_EQ(cLineHeight.lineHeight, 30.0f);
    ASSERT_TRUE(cLineHeight.lineHeightMultiple.has_value());
    EXPECT_FLOAT_EQ(cLineHeight.lineHeightMultiple.value(), 1.2f);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ConvertSpanStyleChain_021
 * @tc.desc: Test ConvertToOriginSpanStyle/ConvertToCSpanStyle and paragraph/image attachment C-origin conversions.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ConvertSpanStyleChain_021, TestSize.Level1)
{
    auto emptyStyle = ConvertToOriginSpanStyle(nullptr);
    EXPECT_TRUE(emptyStyle.urlStyle.url.empty());
    EXPECT_TRUE(emptyStyle.textShadowStyle.textShadow.empty());
    OH_ArkUI_SpanStyle* spanStyle = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(spanStyle, nullptr);
    OH_ArkUI_UrlStyle urlStyle = { "https://example.com" };
    ExpectApiOk(OH_ArkUI_SpanStyle_SetUrlStyle(spanStyle, &urlStyle));
    ExpectApiOk(OH_ArkUI_SpanStyle_SetStart(spanStyle, 2));
    ExpectApiOk(OH_ArkUI_SpanStyle_SetLength(spanStyle, 8));
    auto originSpan = ConvertToOriginSpanStyle(spanStyle);
    EXPECT_EQ(originSpan.styledKey, static_cast<int32_t>(OH_ArkUI_StyledStringKey::OH_ARKUI_STYLEDSTRINGKEY_URL));
    EXPECT_EQ(originSpan.start, 2);
    EXPECT_EQ(originSpan.length, 8);
    EXPECT_EQ(originSpan.urlStyle.url, "https://example.com");
    auto cSpan = ConvertToCSpanStyle(originSpan);
    EXPECT_EQ(cSpan.styledKey, OH_ArkUI_StyledStringKey::OH_ARKUI_STYLEDSTRINGKEY_URL);
    EXPECT_EQ(cSpan.start, 2);
    EXPECT_EQ(cSpan.urlStyle.url, "https://example.com");
    OH_ArkUI_SpanStyle_Destroy(spanStyle);
    OH_ArkUI_ParagraphStyle paragraphStyle = {};
    paragraphStyle.textAlign = ArkUI_TextAlignment::ARKUI_TEXT_ALIGNMENT_CENTER;
    paragraphStyle.textIndent = 4.0f;
    paragraphStyle.maxLines = 3;
    auto originParagraph = ConvertToOriginParagraphStyle(paragraphStyle);
    EXPECT_EQ(originParagraph.textAlign, static_cast<int32_t>(ArkUI_TextAlignment::ARKUI_TEXT_ALIGNMENT_CENTER));
    EXPECT_FLOAT_EQ(originParagraph.textIndent, 4.0f);
    EXPECT_EQ(originParagraph.maxLines.value_or(0), 3);
    auto cParagraph = ConvertToCParagraphStyle(originParagraph);
    EXPECT_EQ(cParagraph.textAlign, ArkUI_TextAlignment::ARKUI_TEXT_ALIGNMENT_CENTER);
    EXPECT_FLOAT_EQ(cParagraph.textIndent, 4.0f);
    EXPECT_EQ(cParagraph.maxLines.value_or(0), 3);
    OH_ArkUI_ImageAttachment attachment = {};
    attachment.resource = "app.media.icon";
    attachment.width = 64.0f;
    attachment.height = 32.0f;
    auto originAttachment = ConvertToOriginImageAttachment(attachment);
    EXPECT_EQ(originAttachment.resource, "app.media.icon");
    EXPECT_FLOAT_EQ(originAttachment.width.value_or(0.0f), 64.0f);
    auto cAttachment = ConvertToCImageAttachment(originAttachment);
    EXPECT_EQ(cAttachment.resource, "app.media.icon");
    EXPECT_FLOAT_EQ(cAttachment.width.value_or(0.0f), 64.0f);
    EXPECT_FLOAT_EQ(cAttachment.height.value_or(0.0f), 32.0f);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ConvertSpanCallbackStyles_022
 * @tc.desc: Test ConvertToOriginGestureStyle/ConvertToCGestureStyle and custom span/user data span
 * ConvertToOrigin/ConvertToC functions.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ConvertSpanCallbackStyles_022, TestSize.Level1)
{
    OH_ArkUI_GestureStyle gestureStyle = {};
    auto originGesture = ConvertToOriginGestureStyle(gestureStyle);
    EXPECT_EQ(originGesture.onNapiClick, nullptr);
    EXPECT_EQ(originGesture.onNapiLongPress, nullptr);
    EXPECT_EQ(originGesture.onNapiTouch, nullptr);
    auto cGesture = ConvertToCGestureStyle(originGesture);
    EXPECT_EQ(cGesture.onClick, nullptr);
    EXPECT_EQ(cGesture.onTouch, nullptr);
    OH_ArkUI_CustomSpan customSpan = {};
    customSpan.onMeasure = reinterpret_cast<void*>(DummyCustomSpanMeasureCallback);
    customSpan.onDraw = reinterpret_cast<void*>(DummyCustomSpanDrawCallback);
    auto originCustom = ConvertToOriginCustomSpan(customSpan);
    EXPECT_EQ(originCustom.onMeasure, reinterpret_cast<void*>(DummyCustomSpanMeasureCallback));
    EXPECT_EQ(originCustom.onDraw, reinterpret_cast<void*>(DummyCustomSpanDrawCallback));
    auto cCustom = ConvertToCCustomSpan(originCustom);
    EXPECT_EQ(cCustom.onMeasure, reinterpret_cast<void*>(DummyCustomSpanMeasureCallback));
    EXPECT_EQ(cCustom.onDraw, reinterpret_cast<void*>(DummyCustomSpanDrawCallback));
    static int userDataStorage = 42;
    OH_ArkUI_UserDataSpan userDataSpan = { &userDataStorage };
    auto originUserData = ConvertToOriginUserDataSpan(userDataSpan);
    EXPECT_EQ(originUserData.userData, &userDataStorage);
    auto cUserData = ConvertToCUserDataSpan(originUserData);
    EXPECT_EQ(cUserData.userData, &userDataStorage);
    OH_ArkUI_LineSpacingStyle lineSpacing = { 6.0f, true };
    auto originSpacing = ConvertToOriginLineSpacingStyle(lineSpacing);
    EXPECT_FLOAT_EQ(originSpacing.lineSpacing, 6.0f);
    EXPECT_TRUE(originSpacing.onlyBetweenLines);
    OH_ArkUI_DecorationStyle decoration = {};
    decoration.type = ArkUI_TextDecorationType::ARKUI_TEXT_DECORATION_TYPE_UNDERLINE;
    decoration.color = 0xFF001122;
    decoration.thicknessScale = 2.0f;
    decoration.enableMultiType = true;
    auto originDecoration = ConvertToOriginDecorationStyle(decoration);
    EXPECT_EQ(originDecoration.type, static_cast<int32_t>(
        ArkUI_TextDecorationType::ARKUI_TEXT_DECORATION_TYPE_UNDERLINE));
    EXPECT_EQ(originDecoration.color, 0xFF001122);
    EXPECT_FLOAT_EQ(originDecoration.thicknessScale, 2.0f);
    EXPECT_TRUE(originDecoration.enableMultiType);
    OH_ArkUI_BaselineOffsetStyle baseline = { 4.0f };
    EXPECT_FLOAT_EQ(ConvertToOriginBaselineOffset(baseline).baselineOffset, 4.0f);
    OH_ArkUI_LetterSpacingStyle letter = { 1.5f };
    EXPECT_FLOAT_EQ(ConvertToOriginLetterSpacing(letter).letterSpacing, 1.5f);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ParagraphGradientRoundtrip_023
 * @tc.desc: Test ConvertToOriginParagraphStyle/ConvertToCParagraphStyle gradient and tail indents round trip.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ParagraphGradientRoundtrip_023, TestSize.Level1)
{
    OH_ArkUI_ParagraphStyle paragraphStyle = {};
    OH_ArkUI_LinearGradientOptions linear = {};
    linear.angle = ArkUI_OptionalFloat { 1, 45.0f };
    linear.repeating = true;
    linear.colorStop = { { 0xFF112233, 0.0f }, { 0xFF445566, 1.0f } };
    paragraphStyle.linearGradient = linear;
    OH_ArkUI_RadialGradientOptions radial = {};
    radial.centerX = ArkUI_OptionalFloat { 1, 10.0f };
    radial.centerY = ArkUI_OptionalFloat { 1, 20.0f };
    radial.radius = ArkUI_OptionalFloat { 1, 30.0f };
    radial.colorStop = { { 0xFF334455, 0.5f } };
    paragraphStyle.radialGradient = radial;
    paragraphStyle.tailIndents = std::vector<float> { 4.0f, 8.0f };
    auto origin = ConvertToOriginParagraphStyle(paragraphStyle);
    EXPECT_TRUE(origin.linearGradient.has_value());
    EXPECT_TRUE(origin.radialGradient.has_value());
    ASSERT_TRUE(origin.tailIndents.has_value());
    ASSERT_EQ(origin.tailIndents.value().size(), 2u);
    auto converted = ConvertToCParagraphStyle(origin);
    ASSERT_TRUE(converted.linearGradient.has_value());
    EXPECT_EQ(converted.linearGradient.value().angle.isSet, 1);
    EXPECT_FLOAT_EQ(converted.linearGradient.value().angle.value, 45.0f);
    EXPECT_TRUE(converted.linearGradient.value().repeating);
    ASSERT_TRUE(converted.radialGradient.has_value());
    EXPECT_FLOAT_EQ(converted.radialGradient.value().centerX.value, 10.0f);
    EXPECT_FLOAT_EQ(converted.radialGradient.value().centerY.value, 20.0f);
    EXPECT_FLOAT_EQ(converted.radialGradient.value().radius.value, 30.0f);
    ASSERT_TRUE(converted.tailIndents.has_value());
    ASSERT_EQ(converted.tailIndents.value().size(), 2u);
    EXPECT_FLOAT_EQ(converted.tailIndents.value()[1], 8.0f);
}

/**
 * @tc.name: SpanStyleNativeImplTest_SpanStyleUrlAndImageAttachment_024
 * @tc.desc: Test OH_ArkUI_SpanStyle_SetUrlStyle/GetUrlStyle and SetImageAttachment/GetImageAttachment without pixelmap
 * plus GetDrawingColorFilter.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, SpanStyleUrlAndImageAttachment_024, TestSize.Level1)
{
    OH_ArkUI_SpanStyle* spanStyle = OH_ArkUI_SpanStyle_Create();
    ASSERT_NE(spanStyle, nullptr);
    OH_ArkUI_UrlStyle urlStyle = {};
    urlStyle.url = "https://example.com";
    ExpectApiOk(OH_ArkUI_SpanStyle_SetUrlStyle(spanStyle, &urlStyle));
    OH_ArkUI_UrlStyle outUrl = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetUrlStyle(spanStyle, &outUrl));
    EXPECT_EQ(outUrl.url, "https://example.com");
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetUrlStyle(nullptr, &outUrl));
    OH_ArkUI_ImageAttachment attachment = {};
    attachment.resource = "app.media.icon";
    ExpectApiOk(OH_ArkUI_SpanStyle_SetImageAttachment(spanStyle, &attachment));
    OH_ArkUI_ImageAttachment outAttachment = {};
    ExpectApiOk(OH_ArkUI_SpanStyle_GetImageAttachment(spanStyle, &outAttachment));
    EXPECT_EQ(outAttachment.resource, "app.media.icon");
    EXPECT_EQ(outAttachment.pixelMap, nullptr);
    ExpectApiInvalid(OH_ArkUI_SpanStyle_SetImageAttachment(spanStyle, nullptr));
    ExpectApiInvalid(OH_ArkUI_SpanStyle_GetImageAttachment(nullptr, nullptr));
    int filterStorage = 0;
    auto* colorFilter = reinterpret_cast<OH_Drawing_ColorFilter*>(&filterStorage);
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_GetDrawingColorFilter(nullptr, nullptr));
    ExpectApiInvalid(OH_ArkUI_ImageAttachment_GetDrawingColorFilter(&attachment, nullptr));
    ExpectApiOk(OH_ArkUI_ImageAttachment_GetDrawingColorFilter(&attachment, colorFilter));
    OH_ArkUI_SpanStyle_Destroy(spanStyle);
}

/**
 * @tc.name: SpanStyleNativeImplTest_ParagraphStyleGetters_025
 * @tc.desc: Test OH_ArkUI_ParagraphStyle leading margin/vertical align/direction set-get roundtrips and getter invalid
 * params.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, ParagraphStyleGetters_025, TestSize.Level1)
{
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_SetLeadingMarginPixelMap(nullptr, nullptr));
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_GetLeadingMarginPixelMap(nullptr, nullptr));
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_GetLeadingMarginHeight(nullptr, nullptr));
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_GetTextVerticalAlign(nullptr, nullptr));
    ExpectApiInvalid(OH_ArkUI_ParagraphStyle_GetTextDirection(nullptr, nullptr));
    OH_ArkUI_ParagraphStyle paragraphStyle = {};
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetLeadingMarginHeight(&paragraphStyle, 12));
    uint32_t height = 0;
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetLeadingMarginHeight(&paragraphStyle, &height));
    EXPECT_EQ(height, 12u);
    auto vertical = ArkUI_TextVerticalAlignment::ARKUI_TEXT_VERTICAL_ALIGNMENT_CENTER;
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTextVerticalAlign(&paragraphStyle, vertical));
    auto outVertical = ArkUI_TextVerticalAlignment::ARKUI_TEXT_VERTICAL_ALIGNMENT_TOP;
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetTextVerticalAlign(&paragraphStyle, &outVertical));
    EXPECT_EQ(outVertical, vertical);
    auto direction = ArkUI_TextDirection::ARKUI_TEXT_DIRECTION_RTL;
    ExpectApiOk(OH_ArkUI_ParagraphStyle_SetTextDirection(&paragraphStyle, direction));
    auto outDirection = ArkUI_TextDirection::ARKUI_TEXT_DIRECTION_LTR;
    ExpectApiOk(OH_ArkUI_ParagraphStyle_GetTextDirection(&paragraphStyle, &outDirection));
    EXPECT_EQ(outDirection, direction);
}

/**
 * @tc.name: SpanStyleNativeImplTest_GestureShadowUserData_026
 * @tc.desc: Test OH_ArkUI_GestureStyle_RegisterOnTouchCallback, OH_ArkUI_TextShadowStyle_SetTextShadow/GetTextShadow
 * and OH_ArkUI_UserDataSpan set/get.
 * @tc.type: FUNC
 */
HWTEST_F(SpanStyleNativeImplTest, GestureShadowUserData_026, TestSize.Level1)
{
    OH_ArkUI_GestureStyle gestureStyle = {};
    ExpectApiOk(OH_ArkUI_GestureStyle_RegisterOnTouchCallback(&gestureStyle, DummyNodeEventCallback));
    EXPECT_EQ(gestureStyle.onTouch, reinterpret_cast<void*>(DummyNodeEventCallback));
    ExpectApiInvalid(OH_ArkUI_GestureStyle_RegisterOnTouchCallback(nullptr, nullptr));
    OH_ArkUI_TextShadowStyle* shadowStyle = OH_ArkUI_TextShadowStyle_Create();
    ASSERT_NE(shadowStyle, nullptr);
    OH_ArkUI_ShadowOptions shadow = { 5.0f, ArkUI_ShadowType::ARKUI_SHADOW_TYPE_COLOR, 0xFF654321, 2.0f, 3.0f, true };
    const OH_ArkUI_ShadowOptions* shadowArray[1] = { &shadow };
    ExpectApiInvalid(OH_ArkUI_TextShadowStyle_SetTextShadow(shadowStyle, shadowArray, 0));
    ExpectApiOk(OH_ArkUI_TextShadowStyle_SetTextShadow(shadowStyle, shadowArray, 1));
    OH_ArkUI_ShadowOptions outShadow = {};
    OH_ArkUI_ShadowOptions* outArray[1] = { &outShadow };
    uint32_t writeLength = 0;
    ExpectApiInvalid(OH_ArkUI_TextShadowStyle_GetTextShadow(shadowStyle, outArray, 1, nullptr));
    ExpectApiOk(OH_ArkUI_TextShadowStyle_GetTextShadow(shadowStyle, outArray, 1, &writeLength));
    EXPECT_EQ(writeLength, 1u);
    EXPECT_FLOAT_EQ(outShadow.radius, 5.0f);
    EXPECT_EQ(outShadow.color, 0xFF654321u);
    OH_ArkUI_TextShadowStyle_Destroy(shadowStyle);
    static int userDataStorage = 7;
    OH_ArkUI_UserDataSpan* userDataSpan = OH_ArkUI_UserDataSpan_Create();
    ASSERT_NE(userDataSpan, nullptr);
    ExpectApiOk(OH_ArkUI_UserDataSpan_SetUserData(userDataSpan, &userDataStorage));
    void* outUserData = nullptr;
    ExpectApiOk(OH_ArkUI_UserDataSpan_GetUserData(userDataSpan, &outUserData));
    EXPECT_EQ(outUserData, &userDataStorage);
    ExpectApiInvalid(OH_ArkUI_UserDataSpan_SetUserData(nullptr, nullptr));
    ExpectApiInvalid(OH_ArkUI_UserDataSpan_GetUserData(nullptr, nullptr));
    OH_ArkUI_UserDataSpan_Destroy(userDataSpan);
}
