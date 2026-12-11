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
#include "text_native_impl.h"

using namespace testing;
using namespace testing::ext;

namespace {
constexpr int32_t BUFFER_SIZE = 64;
}

class TextNativeImplTest : public testing::Test {
public:
    void SetUp() override {}
    void TearDown() override {}
};

/**
 * @tc.name: TextNativeImplTest_TextMenuItem_Lifecycle_001
 * @tc.desc: Test OH_ArkUI_TextMenuItem_SetContent/SetIcon/SetLabelInfo then Dispose releases owned buffers.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMenuItem_Lifecycle_001, TestSize.Level1)
{
    ArkUI_TextMenuItem* item = OH_ArkUI_TextMenuItem_Create();
    ASSERT_NE(item, nullptr);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetContent(item, "content"), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetIcon(item, "icon"), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetLabelInfo(item, "label"), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    OH_ArkUI_TextMenuItem_Dispose(item);
    OH_ArkUI_TextMenuItem_Dispose(nullptr);
}

/**
 * @tc.name: TextNativeImplTest_TextMenuItem_SetContent_Twice_001
 * @tc.desc: Test OH_ArkUI_TextMenuItem_SetContent called twice replaces the previous owned buffer.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMenuItem_SetContent_Twice_001, TestSize.Level1)
{
    ArkUI_TextMenuItem* item = OH_ArkUI_TextMenuItem_Create();
    ASSERT_NE(item, nullptr);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetContent(item, "first"), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetContent(item, "second"), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    char buffer[BUFFER_SIZE] = { 0 };
    int32_t writeLength = 0;
    EXPECT_EQ(OH_ArkUI_TextMenuItem_GetContent(item, buffer, BUFFER_SIZE, &writeLength),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_STREQ(buffer, "second");
    EXPECT_EQ(writeLength, 6);
    OH_ArkUI_TextMenuItem_Dispose(item);
}

/**
 * @tc.name: TextNativeImplTest_TextMenuItem_SetIcon_Twice_001
 * @tc.desc: Test OH_ArkUI_TextMenuItem_SetIcon called twice replaces the previous owned buffer.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMenuItem_SetIcon_Twice_001, TestSize.Level1)
{
    ArkUI_TextMenuItem* item = OH_ArkUI_TextMenuItem_Create();
    ASSERT_NE(item, nullptr);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetIcon(item, "a.png"), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetIcon(item, "b.png"), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    char buffer[BUFFER_SIZE] = { 0 };
    int32_t writeLength = 0;
    EXPECT_EQ(OH_ArkUI_TextMenuItem_GetIcon(item, buffer, BUFFER_SIZE, &writeLength),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_STREQ(buffer, "b.png");
    EXPECT_EQ(writeLength, 5);
    OH_ArkUI_TextMenuItem_Dispose(item);
}

/**
 * @tc.name: TextNativeImplTest_TextMenuItem_SetLabelInfo_Twice_001
 * @tc.desc: Test OH_ArkUI_TextMenuItem_SetLabelInfo called twice replaces the previous owned buffer.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMenuItem_SetLabelInfo_Twice_001, TestSize.Level1)
{
    ArkUI_TextMenuItem* item = OH_ArkUI_TextMenuItem_Create();
    ASSERT_NE(item, nullptr);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetLabelInfo(item, "la"), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetLabelInfo(item, "lb"), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    char buffer[BUFFER_SIZE] = { 0 };
    int32_t writeLength = 0;
    EXPECT_EQ(OH_ArkUI_TextMenuItem_GetLabelInfo(item, buffer, BUFFER_SIZE, &writeLength),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_STREQ(buffer, "lb");
    EXPECT_EQ(writeLength, 2);
    OH_ArkUI_TextMenuItem_Dispose(item);
}

/**
 * @tc.name: TextNativeImplTest_TextMenuItem_GetId_Success_001
 * @tc.desc: Test OH_ArkUI_TextMenuItem_SetId and OH_ArkUI_TextMenuItem_GetId round trip with a valid item.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMenuItem_GetId_Success_001, TestSize.Level1)
{
    ArkUI_TextMenuItem* item = OH_ArkUI_TextMenuItem_Create();
    ASSERT_NE(item, nullptr);
    EXPECT_EQ(OH_ArkUI_TextMenuItem_SetId(item, 42), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    int32_t id = 0;
    EXPECT_EQ(OH_ArkUI_TextMenuItem_GetId(item, &id), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(id, 42);
    OH_ArkUI_TextMenuItem_Dispose(item);
}

/**
 * @tc.name: TextNativeImplTest_TextEditMenuOptions_RegisterCallbacks_001
 * @tc.desc: Test OH_ArkUI_TextEditMenuOptions_RegisterOnCreateMenuCallback/OnPrepareMenu/OnMenuItemClick register
 * callbacks with user data.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextEditMenuOptions_RegisterCallbacks_001, TestSize.Level1)
{
    ArkUI_TextEditMenuOptions* options = OH_ArkUI_TextEditMenuOptions_Create();
    ASSERT_NE(options, nullptr);
    int userData = 0;
    EXPECT_EQ(OH_ArkUI_TextEditMenuOptions_RegisterOnCreateMenuCallback(
        options, &userData, [](ArkUI_TextMenuItemArray*, void*) {}), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_NE(options->onCreateMenu, nullptr);
    EXPECT_EQ(options->createUserData, &userData);
    EXPECT_EQ(OH_ArkUI_TextEditMenuOptions_RegisterOnPrepareMenuCallback(
        options, &userData, [](ArkUI_TextMenuItemArray*, void*) {}), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_NE(options->onPrepareMenu, nullptr);
    EXPECT_EQ(OH_ArkUI_TextEditMenuOptions_RegisterOnMenuItemClickCallback(options, &userData,
        [](const ArkUI_TextMenuItem*, int32_t, int32_t, void*) { return true; }),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_NE(options->onMenuItemClick, nullptr);
    OH_ArkUI_TextEditMenuOptions_Dispose(options);
    OH_ArkUI_TextEditMenuOptions_Dispose(nullptr);
}

/**
 * @tc.name: TextNativeImplTest_TextMenuItemArray_InsertGetErase_001
 * @tc.desc: Test OH_ArkUI_TextMenuItemArray_Insert/GetItem/GetSize/Erase manage items and owned buffers.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMenuItemArray_InsertGetErase_001, TestSize.Level1)
{
    auto* itemArray = new ArkUI_TextMenuItemArray();
    ASSERT_NE(itemArray, nullptr);
    ArkUI_TextMenuItem* item = OH_ArkUI_TextMenuItem_Create();
    ASSERT_NE(item, nullptr);
    OH_ArkUI_TextMenuItem_SetContent(item, "content");
    OH_ArkUI_TextMenuItem_SetIcon(item, "icon");
    OH_ArkUI_TextMenuItem_SetLabelInfo(item, "label");
    OH_ArkUI_TextMenuItem_SetId(item, 7);
    EXPECT_EQ(OH_ArkUI_TextMenuItemArray_Insert(itemArray, item, 0), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextMenuItemArray_Insert(itemArray, item, 1), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    int32_t size = 0;
    EXPECT_EQ(OH_ArkUI_TextMenuItemArray_GetSize(itemArray, &size), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(size, 2);
    ArkUI_TextMenuItem* got = nullptr;
    EXPECT_EQ(OH_ArkUI_TextMenuItemArray_GetItem(itemArray, 1, &got), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    ASSERT_NE(got, nullptr);
    char buffer[BUFFER_SIZE] = { 0 };
    int32_t writeLength = 0;
    EXPECT_EQ(OH_ArkUI_TextMenuItem_GetContent(got, buffer, BUFFER_SIZE, &writeLength),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_STREQ(buffer, "content");
    EXPECT_EQ(OH_ArkUI_TextMenuItemArray_Erase(itemArray, 1), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextMenuItemArray_GetSize(itemArray, &size), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(size, 1);
    OH_ArkUI_TextMenuItem_Dispose(item);
    OH_ArkUI_TextMenuItemArray_Clear(itemArray);
    delete itemArray;
}

/**
 * @tc.name: TextNativeImplTest_TextMenuItemArray_Clear_001
 * @tc.desc: Test OH_ArkUI_TextMenuItemArray_Clear releases all owned string buffers of every item.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMenuItemArray_Clear_001, TestSize.Level1)
{
    auto* itemArray = new ArkUI_TextMenuItemArray();
    ASSERT_NE(itemArray, nullptr);
    ArkUI_TextMenuItem* item = OH_ArkUI_TextMenuItem_Create();
    ASSERT_NE(item, nullptr);
    OH_ArkUI_TextMenuItem_SetContent(item, "content");
    OH_ArkUI_TextMenuItem_SetIcon(item, "icon");
    OH_ArkUI_TextMenuItem_SetLabelInfo(item, "label");
    EXPECT_EQ(OH_ArkUI_TextMenuItemArray_Insert(itemArray, item, 0), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextMenuItemArray_Clear(itemArray), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    int32_t size = -1;
    EXPECT_EQ(OH_ArkUI_TextMenuItemArray_GetSize(itemArray, &size), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(size, 0);
    OH_ArkUI_TextMenuItem_Dispose(item);
    delete itemArray;
}

/**
 * @tc.name: TextNativeImplTest_TextSelectionMenuOptions_Roundtrip_001
 * @tc.desc: Test OH_ArkUI_TextSelectionMenuOptions_SetSpanType/SetResponseType/SetHapticFeedbackMode round trips.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextSelectionMenuOptions_Roundtrip_001, TestSize.Level1)
{
    ArkUI_TextSelectionMenuOptions* options = OH_ArkUI_TextSelectionMenuOptions_Create();
    ASSERT_NE(options, nullptr);
    ArkUI_TextSpanType spanType = ARKUI_TEXT_SPAN_TYPE_TEXT;
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_GetSpanType(options, &spanType),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(spanType, ARKUI_TEXT_SPAN_TYPE_TEXT);
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_SetSpanType(options, ARKUI_TEXT_SPAN_TYPE_IMAGE),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_GetSpanType(options, &spanType),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(spanType, ARKUI_TEXT_SPAN_TYPE_IMAGE);
    ArkUI_TextResponseType responseType = ARKUI_TEXT_RESPONSE_TYPE_RIGHT_CLICK;
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_SetResponseType(options, ARKUI_TEXT_RESPONSE_TYPE_SELECT),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_GetResponseType(options, &responseType),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(responseType, ARKUI_TEXT_RESPONSE_TYPE_SELECT);
    OH_ArkUI_HapticFeedbackMode hapticMode = OH_ARKUI_HAPTIC_FEEDBACK_MODE_DISABLED;
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_SetHapticFeedbackMode(options,
        OH_ARKUI_HAPTIC_FEEDBACK_MODE_ENABLED), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_GetHapticFeedbackMode(options, &hapticMode),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(hapticMode, OH_ARKUI_HAPTIC_FEEDBACK_MODE_ENABLED);
    OH_ArkUI_TextSelectionMenuOptions_Dispose(options);
}

/**
 * @tc.name: TextNativeImplTest_TextSelectionMenuOptions_MenuCallbacks_001
 * @tc.desc: Test OH_ArkUI_TextSelectionMenuOptions_RegisterOnMenuShowCallback/OnMenuHideCallback register callbacks
 * with user data.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextSelectionMenuOptions_MenuCallbacks_001, TestSize.Level1)
{
    ArkUI_TextSelectionMenuOptions* options = OH_ArkUI_TextSelectionMenuOptions_Create();
    ASSERT_NE(options, nullptr);
    int userData = 0;
    auto showCallback = [](int32_t, int32_t, void*) {};
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_RegisterOnMenuShowCallback(
        options, &userData, showCallback), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_NE(options->onMenuShow, nullptr);
    EXPECT_EQ(options->onMenuShowUserData, &userData);
    auto hideCallback = [](int32_t, int32_t, void*) {};
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_RegisterOnMenuHideCallback(
        options, &userData, hideCallback), ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_NE(options->onMenuHide, nullptr);
    EXPECT_EQ(options->onMenuHideUserData, &userData);
    OH_ArkUI_TextSelectionMenuOptions_Dispose(options);
    OH_ArkUI_TextSelectionMenuOptions_Dispose(nullptr);
}

/**
 * @tc.name: TextNativeImplTest_TextSelectionMenuOptions_GetContentNode_001
 * @tc.desc: Test OH_ArkUI_TextSelectionMenuOptions_GetContentNode returns null node when content node is not set.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextSelectionMenuOptions_GetContentNode_001, TestSize.Level1)
{
    ArkUI_TextSelectionMenuOptions* options = OH_ArkUI_TextSelectionMenuOptions_Create();
    ASSERT_NE(options, nullptr);
    ArkUI_NodeHandle node = nullptr;
    EXPECT_EQ(OH_ArkUI_TextSelectionMenuOptions_GetContentNode(options, &node),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(node, nullptr);
    OH_ArkUI_TextSelectionMenuOptions_Dispose(options);
}

/**
 * @tc.name: TextNativeImplTest_TextMarqueeOptions_Defaults_001
 * @tc.desc: Test OH_ArkUI_TextMarqueeOptions_Create initializes all marquee option defaults.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMarqueeOptions_Defaults_001, TestSize.Level1)
{
    ArkUI_TextMarqueeOptions* option = OH_ArkUI_TextMarqueeOptions_Create();
    ASSERT_NE(option, nullptr);
    EXPECT_TRUE(OH_ArkUI_TextMarqueeOptions_GetStart(option));
    EXPECT_FLOAT_EQ(OH_ArkUI_TextMarqueeOptions_GetStep(option), -1.0f);
    EXPECT_FLOAT_EQ(OH_ArkUI_TextMarqueeOptions_GetSpacing(option), -1.0f);
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetLoop(option), -1);
    EXPECT_TRUE(OH_ArkUI_TextMarqueeOptions_GetFromStart(option));
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetDelay(option), 0);
    EXPECT_FALSE(OH_ArkUI_TextMarqueeOptions_GetFadeout(option));
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetStartPolicy(option), ARKUI_MARQUEESTARTPOLICY_DEFAULT);
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetUpdatePolicy(option), ARKUI_MARQUEEUPDATEPOLICY_DEFAULT);
    OH_ArkUI_TextMarqueeOptions_Dispose(option);
}

/**
 * @tc.name: TextNativeImplTest_TextMarqueeOptions_Roundtrip_001
 * @tc.desc: Test OH_ArkUI_TextMarqueeOptions_SetStart/SetStep/SetSpacing/SetLoop/SetFromStart/SetDelay/SetFadeout and
 * policy setters round trip all fields.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMarqueeOptions_Roundtrip_001, TestSize.Level1)
{
    ArkUI_TextMarqueeOptions* option = OH_ArkUI_TextMarqueeOptions_Create();
    ASSERT_NE(option, nullptr);
    OH_ArkUI_TextMarqueeOptions_SetStart(option, false);
    EXPECT_FALSE(OH_ArkUI_TextMarqueeOptions_GetStart(option));
    OH_ArkUI_TextMarqueeOptions_SetStep(option, 6.5f);
    EXPECT_FLOAT_EQ(OH_ArkUI_TextMarqueeOptions_GetStep(option), 6.5f);
    OH_ArkUI_TextMarqueeOptions_SetSpacing(option, 3.5f);
    EXPECT_FLOAT_EQ(OH_ArkUI_TextMarqueeOptions_GetSpacing(option), 3.5f);
    OH_ArkUI_TextMarqueeOptions_SetLoop(option, 5);
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetLoop(option), 5);
    OH_ArkUI_TextMarqueeOptions_SetFromStart(option, false);
    EXPECT_FALSE(OH_ArkUI_TextMarqueeOptions_GetFromStart(option));
    OH_ArkUI_TextMarqueeOptions_SetDelay(option, 200);
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetDelay(option), 200);
    OH_ArkUI_TextMarqueeOptions_SetFadeout(option, true);
    EXPECT_TRUE(OH_ArkUI_TextMarqueeOptions_GetFadeout(option));
    OH_ArkUI_TextMarqueeOptions_SetStartPolicy(option, ARKUI_MARQUEESTARTPOLICY_ONFOCUS);
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetStartPolicy(option), ARKUI_MARQUEESTARTPOLICY_ONFOCUS);
    OH_ArkUI_TextMarqueeOptions_SetUpdatePolicy(option, ARKUI_MARQUEEUPDATEPOLICY_PRESERVEPOSITION);
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetUpdatePolicy(option), ARKUI_MARQUEEUPDATEPOLICY_PRESERVEPOSITION);
    OH_ArkUI_TextMarqueeOptions_Dispose(option);
}

/**
 * @tc.name: TextNativeImplTest_TextMarqueeOptions_NullOption_001
 * @tc.desc: Test OH_ArkUI_TextMarqueeOptions getters return defaults and setters bail with null option.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextMarqueeOptions_NullOption_001, TestSize.Level1)
{
    OH_ArkUI_TextMarqueeOptions_SetStart(nullptr, true);
    EXPECT_FALSE(OH_ArkUI_TextMarqueeOptions_GetStart(nullptr));
    OH_ArkUI_TextMarqueeOptions_SetStep(nullptr, 1.0f);
    EXPECT_FLOAT_EQ(OH_ArkUI_TextMarqueeOptions_GetStep(nullptr), 0.0f);
    OH_ArkUI_TextMarqueeOptions_SetSpacing(nullptr, 1.0f);
    EXPECT_FLOAT_EQ(OH_ArkUI_TextMarqueeOptions_GetSpacing(nullptr), 0.0f);
    OH_ArkUI_TextMarqueeOptions_SetLoop(nullptr, 1);
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetLoop(nullptr), 0);
    OH_ArkUI_TextMarqueeOptions_SetFromStart(nullptr, true);
    EXPECT_FALSE(OH_ArkUI_TextMarqueeOptions_GetFromStart(nullptr));
    OH_ArkUI_TextMarqueeOptions_SetDelay(nullptr, 1);
    EXPECT_EQ(OH_ArkUI_TextMarqueeOptions_GetDelay(nullptr), 0);
    OH_ArkUI_TextMarqueeOptions_SetFadeout(nullptr, true);
    EXPECT_FALSE(OH_ArkUI_TextMarqueeOptions_GetFadeout(nullptr));
    OH_ArkUI_TextMarqueeOptions_Dispose(nullptr);
}

/**
 * @tc.name: TextNativeImplTest_SelectedDragPreviewStyle_Roundtrip_001
 * @tc.desc: Test OH_ArkUI_SelectedDragPreviewStyle_SetColor/GetColor round trip and null Dispose.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, SelectedDragPreviewStyle_Roundtrip_001, TestSize.Level1)
{
    ArkUI_SelectedDragPreviewStyle* style = OH_ArkUI_SelectedDragPreviewStyle_Create();
    ASSERT_NE(style, nullptr);
    OH_ArkUI_SelectedDragPreviewStyle_SetColor(style, 0xFF112233);
    EXPECT_EQ(OH_ArkUI_SelectedDragPreviewStyle_GetColor(style), 0xFF112233u);
    OH_ArkUI_SelectedDragPreviewStyle_Dispose(style);
    OH_ArkUI_SelectedDragPreviewStyle_Dispose(nullptr);
}

/**
 * @tc.name: TextNativeImplTest_FontWeightConfigs_Roundtrip_001
 * @tc.desc: Test OH_ArkUI_FontWeightConfigs_SetEnableVariableFontWeight/SetEnableDeviceFontWeightCategory round trips
 * with create defaults.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, FontWeightConfigs_Roundtrip_001, TestSize.Level1)
{
    OH_ArkUI_FontWeightConfigs* configs = OH_ArkUI_FontWeightConfigs_Create();
    ASSERT_NE(configs, nullptr);
    EXPECT_FALSE(OH_ArkUI_FontWeightConfigs_GetEnableVariableFontWeight(configs));
    EXPECT_TRUE(OH_ArkUI_FontWeightConfigs_GetEnableDeviceFontWeightCategory(configs));
    OH_ArkUI_FontWeightConfigs_SetEnableVariableFontWeight(configs, true);
    EXPECT_TRUE(OH_ArkUI_FontWeightConfigs_GetEnableVariableFontWeight(configs));
    OH_ArkUI_FontWeightConfigs_SetEnableDeviceFontWeightCategory(configs, false);
    EXPECT_FALSE(OH_ArkUI_FontWeightConfigs_GetEnableDeviceFontWeightCategory(configs));
    OH_ArkUI_FontWeightConfigs_Destroy(configs);
    OH_ArkUI_FontWeightConfigs_Destroy(nullptr);
}

/**
 * @tc.name: TextNativeImplTest_FontConfigs_FontWeightConfigs_001
 * @tc.desc: Test OH_ArkUI_FontConfigs_SetFontWeightConfigs/GetFontWeightConfigs own and expose nested font weight
 * configs.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, FontConfigs_FontWeightConfigs_001, TestSize.Level1)
{
    OH_ArkUI_FontConfigs* fontConfigs = OH_ArkUI_FontConfigs_Create();
    ASSERT_NE(fontConfigs, nullptr);
    EXPECT_EQ(OH_ArkUI_FontConfigs_GetFontWeightConfigs(fontConfigs), nullptr);
    OH_ArkUI_FontWeightConfigs* weightConfigs = OH_ArkUI_FontWeightConfigs_Create();
    ASSERT_NE(weightConfigs, nullptr);
    OH_ArkUI_FontConfigs_SetFontWeightConfigs(fontConfigs, weightConfigs);
    EXPECT_EQ(OH_ArkUI_FontConfigs_GetFontWeightConfigs(fontConfigs), weightConfigs);
    OH_ArkUI_FontConfigs_Destroy(fontConfigs);
    OH_ArkUI_FontConfigs_Destroy(nullptr);
}

/**
 * @tc.name: TextNativeImplTest_TextController_CreateDestroy_001
 * @tc.desc: Test OH_ArkUI_TextController_Create and OH_ArkUI_TextController_Destroy lifecycle with null guard.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, TextController_CreateDestroy_001, TestSize.Level1)
{
    OH_ArkUI_TextController* controller = OH_ArkUI_TextController_Create();
    ASSERT_NE(controller, nullptr);
    OH_ArkUI_TextController_Destroy(controller);
    OH_ArkUI_TextController_Destroy(nullptr);
}

/**
 * @tc.name: TextNativeImplTest_LineSpacingOptions_Roundtrip_001
 * @tc.desc: Test OH_ArkUI_NativeModule_LineSpacingOptions_SetOnlyBetweenLines/GetOnlyBetweenLines round trip.
 * @tc.type: FUNC
 */
HWTEST_F(TextNativeImplTest, LineSpacingOptions_Roundtrip_001, TestSize.Level1)
{
    OH_ArkUI_NativeModule_LineSpacingOptions* options = OH_ArkUI_NativeModule_LineSpacingOptions_Create();
    ASSERT_NE(options, nullptr);
    bool onlyBetweenLines = false;
    EXPECT_EQ(OH_ArkUI_NativeModule_LineSpacingOptions_GetOnlyBetweenLines(options, &onlyBetweenLines),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_FALSE(onlyBetweenLines);
    EXPECT_EQ(OH_ArkUI_NativeModule_LineSpacingOptions_SetOnlyBetweenLines(options, true),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(OH_ArkUI_NativeModule_LineSpacingOptions_GetOnlyBetweenLines(options, &onlyBetweenLines),
        ArkUI_ErrorCode::ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_TRUE(onlyBetweenLines);
    OH_ArkUI_NativeModule_LineSpacingOptions_Destroy(options);
    OH_ArkUI_NativeModule_LineSpacingOptions_Destroy(nullptr);
}
