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

#include "core/interfaces/arkoala/arkoala_api.h"
#include "interfaces/native/native_type.h"
#include "interfaces/native/node_attributes/picker.h"

using namespace testing;
using namespace testing::ext;

namespace {
constexpr uint32_t TEST_COLOR = 0xFF112233;
constexpr float TEST_RADIUS = 10.0f;
constexpr float TEST_STROKE_WIDTH = 2.0f;
constexpr float TEST_MARGIN = 5.0f;
constexpr float TEST_FONT_SIZE = 16.0f;
}

class CapiContainerPickerOptionTest : public testing::Test {
public:
    static void SetUpTestSuite() {}
    static void TearDownTestSuite() {}
};

/**
 * @tc.name: PickerIndicatorStyleCreateDisposeTest001
 * @tc.desc: Test Create and Dispose with valid/invalid types and null
 * @tc.type: FUNC
 */
HWTEST_F(CapiContainerPickerOptionTest, PickerIndicatorStyleCreateDisposeTest001, TestSize.Level1)
{
    auto* bgStyle = OH_ArkUI_PickerIndicatorStyle_Create(ARKUI_PICKER_INDICATOR_BACKGROUND);
    ASSERT_NE(bgStyle, nullptr);
    EXPECT_EQ(bgStyle->type, static_cast<ArkUI_Uint32>(ARKUI_PICKER_INDICATOR_BACKGROUND));

    auto* dividerStyle = OH_ArkUI_PickerIndicatorStyle_Create(ARKUI_PICKER_INDICATOR_DIVIDER);
    ASSERT_NE(dividerStyle, nullptr);
    EXPECT_EQ(dividerStyle->type, static_cast<ArkUI_Uint32>(ARKUI_PICKER_INDICATOR_DIVIDER));

    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_Create(static_cast<ArkUI_PickerIndicatorType>(999)), nullptr);

    OH_ArkUI_PickerIndicatorStyle_Dispose(bgStyle);
    OH_ArkUI_PickerIndicatorStyle_Dispose(dividerStyle);
    OH_ArkUI_PickerIndicatorStyle_Dispose(nullptr);
}

/**
 * @tc.name: ConfigureBackgroundTest001
 * @tc.desc: Test ConfigureBackground with all branches
 * @tc.type: FUNC
 */
HWTEST_F(CapiContainerPickerOptionTest, ConfigureBackgroundTest001, TestSize.Level1)
{
    ArkUI_PickerIndicatorBackground bg = {TEST_COLOR, TEST_RADIUS, TEST_RADIUS, TEST_RADIUS, TEST_RADIUS};

    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureBackground(nullptr, &bg), ARKUI_ERROR_CODE_PARAM_INVALID);

    auto* style = OH_ArkUI_PickerIndicatorStyle_Create(ARKUI_PICKER_INDICATOR_BACKGROUND);
    ASSERT_NE(style, nullptr);

    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureBackground(style, nullptr), ARKUI_ERROR_CODE_PARAM_INVALID);

    auto* dividerStyle = OH_ArkUI_PickerIndicatorStyle_Create(ARKUI_PICKER_INDICATOR_DIVIDER);
    ASSERT_NE(dividerStyle, nullptr);
    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureBackground(dividerStyle, &bg), ARKUI_ERROR_CODE_PARAM_INVALID);
    OH_ArkUI_PickerIndicatorStyle_Dispose(dividerStyle);

    ArkUI_PickerIndicatorBackground negBg;
    negBg.backgroundColor = TEST_COLOR;
    negBg.topLeftRadius = -1.0f;
    negBg.topRightRadius = TEST_RADIUS;
    negBg.bottomLeftRadius = TEST_RADIUS;
    negBg.bottomRightRadius = TEST_RADIUS;
    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureBackground(style, &negBg), ARKUI_ERROR_CODE_PARAM_INVALID);

    negBg.topLeftRadius = TEST_RADIUS;
    negBg.topRightRadius = -1.0f;
    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureBackground(style, &negBg), ARKUI_ERROR_CODE_PARAM_INVALID);

    negBg.topRightRadius = TEST_RADIUS;
    negBg.bottomLeftRadius = -1.0f;
    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureBackground(style, &negBg), ARKUI_ERROR_CODE_PARAM_INVALID);

    negBg.bottomLeftRadius = TEST_RADIUS;
    negBg.bottomRightRadius = -1.0f;
    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureBackground(style, &negBg), ARKUI_ERROR_CODE_PARAM_INVALID);

    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureBackground(style, &bg), ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(style->backgroundColor, TEST_COLOR);
    EXPECT_EQ(style->topLeftRadius, TEST_RADIUS);
    EXPECT_EQ(style->topRightRadius, TEST_RADIUS);
    EXPECT_EQ(style->bottomLeftRadius, TEST_RADIUS);
    EXPECT_EQ(style->bottomRightRadius, TEST_RADIUS);

    OH_ArkUI_PickerIndicatorStyle_Dispose(style);
}

/**
 * @tc.name: ConfigureDividerTest001
 * @tc.desc: Test ConfigureDivider with all branches
 * @tc.type: FUNC
 */
HWTEST_F(CapiContainerPickerOptionTest, ConfigureDividerTest001, TestSize.Level1)
{
    ArkUI_PickerIndicatorDivider divider = {TEST_STROKE_WIDTH, TEST_COLOR, TEST_MARGIN, TEST_MARGIN};

    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureDivider(nullptr, &divider), ARKUI_ERROR_CODE_PARAM_INVALID);

    auto* style = OH_ArkUI_PickerIndicatorStyle_Create(ARKUI_PICKER_INDICATOR_DIVIDER);
    ASSERT_NE(style, nullptr);

    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureDivider(style, nullptr), ARKUI_ERROR_CODE_PARAM_INVALID);

    auto* bgStyle = OH_ArkUI_PickerIndicatorStyle_Create(ARKUI_PICKER_INDICATOR_BACKGROUND);
    ASSERT_NE(bgStyle, nullptr);
    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureDivider(bgStyle, &divider), ARKUI_ERROR_CODE_PARAM_INVALID);
    OH_ArkUI_PickerIndicatorStyle_Dispose(bgStyle);

    ArkUI_PickerIndicatorDivider negDivider;
    negDivider.dividerColor = TEST_COLOR;
    negDivider.strokeWidth = -1.0f;
    negDivider.startMargin = TEST_MARGIN;
    negDivider.endMargin = TEST_MARGIN;
    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureDivider(style, &negDivider), ARKUI_ERROR_CODE_PARAM_INVALID);

    negDivider.strokeWidth = TEST_STROKE_WIDTH;
    negDivider.startMargin = -1.0f;
    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureDivider(style, &negDivider), ARKUI_ERROR_CODE_PARAM_INVALID);

    negDivider.startMargin = TEST_MARGIN;
    negDivider.endMargin = -1.0f;
    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureDivider(style, &negDivider), ARKUI_ERROR_CODE_PARAM_INVALID);

    EXPECT_EQ(OH_ArkUI_PickerIndicatorStyle_ConfigureDivider(style, &divider), ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(style->strokeWidth, TEST_STROKE_WIDTH);
    EXPECT_EQ(style->dividerColor, TEST_COLOR);
    EXPECT_EQ(style->startMargin, TEST_MARGIN);
    EXPECT_EQ(style->endMargin, TEST_MARGIN);

    OH_ArkUI_PickerIndicatorStyle_Dispose(style);
}

/**
 * @tc.name: TextStyleCreateDisposeTest001
 * @tc.desc: Test Create and Dispose of PickerComponentTextStyle
 * @tc.type: FUNC
 */
HWTEST_F(CapiContainerPickerOptionTest, TextStyleCreateDisposeTest001, TestSize.Level1)
{
    auto* style = OH_ArkUI_PickerComponentTextStyle_Create();
    ASSERT_NE(style, nullptr);
    EXPECT_FALSE(style->hasColor);

    OH_ArkUI_PickerComponentTextStyle_Dispose(style);
    OH_ArkUI_PickerComponentTextStyle_Dispose(nullptr);
}

/**
 * @tc.name: TextStyleSettersTest001
 * @tc.desc: Test all Set methods with null and normal
 * @tc.type: FUNC
 */
HWTEST_F(CapiContainerPickerOptionTest, TextStyleSettersTest001, TestSize.Level1)
{
    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetColor(nullptr, TEST_COLOR), ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetFontSize(nullptr, TEST_FONT_SIZE), ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetFontWeight(nullptr, ARKUI_FONT_WEIGHT_NORMAL),
        ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetMinFontSize(nullptr, TEST_FONT_SIZE),
        ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetMaxFontSize(nullptr, TEST_FONT_SIZE),
        ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetOverflow(nullptr, ARKUI_TEXT_OVERFLOW_CLIP),
        ARKUI_ERROR_CODE_PARAM_INVALID);

    auto* style = OH_ArkUI_PickerComponentTextStyle_Create();
    ASSERT_NE(style, nullptr);

    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetColor(style, TEST_COLOR), ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_TRUE(style->hasColor);
    EXPECT_EQ(style->color, TEST_COLOR);

    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetFontSize(style, TEST_FONT_SIZE), ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_TRUE(style->hasFontSize);
    EXPECT_EQ(style->fontSize, TEST_FONT_SIZE);

    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetFontWeight(style, ARKUI_FONT_WEIGHT_BOLD),
        ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_TRUE(style->hasFontWeight);

    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetMinFontSize(style, 10.0f), ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_TRUE(style->hasMinFontSize);
    EXPECT_EQ(style->minFontSize, 10.0f);

    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetMaxFontSize(style, 30.0f), ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_TRUE(style->hasMaxFontSize);
    EXPECT_EQ(style->maxFontSize, 30.0f);

    EXPECT_EQ(OH_ArkUI_PickerComponentTextStyle_SetOverflow(style, ARKUI_TEXT_OVERFLOW_ELLIPSIS),
        ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_TRUE(style->hasOverflow);

    OH_ArkUI_PickerComponentTextStyle_Dispose(style);
}
