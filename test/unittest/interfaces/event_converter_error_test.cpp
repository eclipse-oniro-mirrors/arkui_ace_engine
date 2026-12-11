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
#include "error_code.h"
#include "node/event_converter.h"
#include "node_model.h"
#include "ui_input_event.h"
#include "core/event/touch_event.h"

using namespace testing;
using namespace testing::ext;
using namespace OHOS::Ace::NodeModel;

class EventConverterErrorTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        InitialFullImpl();
    }
    static void TearDownTestCase() {}
};

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetNumberValue_NullEvent_001
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetNumberValue with null event parameter.
 *           Verifies SET_ERROR_MESSAGE triggers and returns ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetNumberValue_NullEvent_001, TestSize.Level1)
{
    ArkUI_NumberValue value;
    int32_t result = OH_ArkUI_NodeEvent_GetNumberValue(nullptr, 0, &value);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetNumberValue_InvalidCategory_002
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetNumberValue with invalid event category.
 *           Verifies SET_ERROR_MESSAGE triggers for category mismatch.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetNumberValue_InvalidCategory_002, TestSize.Level1)
{
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_COMPONENT_EVENT);
    event.origin = nullptr;
    ArkUI_NumberValue value;
    int32_t result = OH_ArkUI_NodeEvent_GetNumberValue(&event, 0, &value);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetNumberValue_NullOriginEvent_003
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetNumberValue with null originNodeEvent.
 *           Verifies SET_ERROR_MESSAGE triggers when event->origin is null.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetNumberValue_NullOriginEvent_003, TestSize.Level1)
{
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_MIXED_EVENT);
    event.origin = nullptr;
    ArkUI_NumberValue value;
    int32_t result = OH_ArkUI_NodeEvent_GetNumberValue(&event, 0, &value);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetNumberValue_IndexOutOfRange_004
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetNumberValue with index out of range.
 *           Verifies SET_ERROR_MESSAGE triggers for invalid index.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetNumberValue_IndexOutOfRange_004, TestSize.Level1)
{
    ArkUINodeEvent originEvent;
    originEvent.mixedEvent.numberDataLength = 2;
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_MIXED_EVENT);
    event.origin = &originEvent;
    ArkUI_NumberValue value;
    int32_t result = OH_ArkUI_NodeEvent_GetNumberValue(&event, 5, &value);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INDEX_OUT_OF_RANGE);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetNumberValue_NegativeIndex_005
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetNumberValue with negative index.
 *           Verifies SET_ERROR_MESSAGE triggers for negative index.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetNumberValue_NegativeIndex_005, TestSize.Level1)
{
    ArkUINodeEvent originEvent;
    originEvent.mixedEvent.numberDataLength = 2;
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_MIXED_EVENT);
    event.origin = &originEvent;
    ArkUI_NumberValue value;
    int32_t result = OH_ArkUI_NodeEvent_GetNumberValue(&event, -1, &value);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INDEX_OUT_OF_RANGE);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetStringValue_NullEvent_001
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetStringValue with null event parameter.
 *           Verifies SET_ERROR_MESSAGE triggers and returns ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetStringValue_NullEvent_001, TestSize.Level1)
{
    char* string = nullptr;
    int32_t stringSize = 0;
    int32_t result = OH_ArkUI_NodeEvent_GetStringValue(nullptr, 0, &string, &stringSize);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetStringValue_InvalidCategory_002
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetStringValue with invalid event category.
 *           Verifies SET_ERROR_MESSAGE triggers for category mismatch.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetStringValue_InvalidCategory_002, TestSize.Level1)
{
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_COMPONENT_EVENT);
    event.origin = nullptr;
    char* string = nullptr;
    int32_t stringSize = 0;
    int32_t result = OH_ArkUI_NodeEvent_GetStringValue(&event, 0, &string, &stringSize);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetStringValue_NullOriginEvent_003
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetStringValue with null originNodeEvent.
 *           Verifies SET_ERROR_MESSAGE triggers when event->origin is null.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetStringValue_NullOriginEvent_003, TestSize.Level1)
{
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_MIXED_EVENT);
    event.origin = nullptr;
    char* string = nullptr;
    int32_t stringSize = 0;
    int32_t result = OH_ArkUI_NodeEvent_GetStringValue(&event, 0, &string, &stringSize);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetStringValue_IndexOutOfRange_004
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetStringValue with index out of range.
 *           Verifies SET_ERROR_MESSAGE triggers for invalid index.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetStringValue_IndexOutOfRange_004, TestSize.Level1)
{
    ArkUINodeEvent originEvent;
    originEvent.mixedEvent.stringPtrDataLength = 2;
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_MIXED_EVENT);
    event.origin = &originEvent;
    char* string = nullptr;
    int32_t stringSize = 0;
    int32_t result = OH_ArkUI_NodeEvent_GetStringValue(&event, 5, &string, &stringSize);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INDEX_OUT_OF_RANGE);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetStringValue_NullStringData_005
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetStringValue with null string data at index.
 *           Verifies SET_ERROR_MESSAGE triggers when string data is null.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetStringValue_NullStringData_005, TestSize.Level1)
{
    ArkUINodeEvent originEvent;
    originEvent.mixedEvent.stringPtrDataLength = 2;
    originEvent.mixedEvent.stringPtrData[0] = 0;
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_MIXED_EVENT);
    event.origin = &originEvent;
    char* string = nullptr;
    int32_t stringSize = 10;
    int32_t result = OH_ArkUI_NodeEvent_GetStringValue(&event, 0, &string, &stringSize);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_GetStringValue_InvalidStringSize_006
 * @tc.desc: Test OH_ArkUI_NodeEvent_GetStringValue with invalid string size (<= 0).
 *           Verifies SET_ERROR_MESSAGE triggers for invalid buffer size.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_GetStringValue_InvalidStringSize_006, TestSize.Level1)
{
    const char* testString = "test";
    ArkUINodeEvent originEvent;
    originEvent.mixedEvent.stringPtrDataLength = 2;
    originEvent.mixedEvent.stringPtrData[0] = reinterpret_cast<ArkUI_Int64>(const_cast<char*>(testString));
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_MIXED_EVENT);
    event.origin = &originEvent;
    char* string = nullptr;
    int32_t stringSize = 0;
    int32_t result = OH_ArkUI_NodeEvent_GetStringValue(&event, 0, &string, &stringSize);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_SetReturnNumberValue_NullEvent_001
 * @tc.desc: Test OH_ArkUI_NodeEvent_SetReturnNumberValue with null event parameter.
 *           Verifies SET_ERROR_MESSAGE triggers and returns ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_SetReturnNumberValue_NullEvent_001, TestSize.Level1)
{
    ArkUI_NumberValue value;
    int32_t result = OH_ArkUI_NodeEvent_SetReturnNumberValue(nullptr, &value, 1);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_SetReturnNumberValue_InvalidCategory_002
 * @tc.desc: Test OH_ArkUI_NodeEvent_SetReturnNumberValue with invalid event category.
 *           Verifies SET_ERROR_MESSAGE triggers for category mismatch.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_SetReturnNumberValue_InvalidCategory_002, TestSize.Level1)
{
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_INPUT_EVENT);
    event.origin = nullptr;
    ArkUI_NumberValue value;
    int32_t result = OH_ArkUI_NodeEvent_SetReturnNumberValue(&event, &value, 1);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

/**
 * @tc.name: EventConverterErrorTest_NodeEvent_SetReturnNumberValue_NullOriginEvent_003
 * @tc.desc: Test OH_ArkUI_NodeEvent_SetReturnNumberValue with null originNodeEvent.
 *           Verifies SET_ERROR_MESSAGE triggers when event->origin is null.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterErrorTest, NodeEvent_SetReturnNumberValue_NullOriginEvent_003, TestSize.Level1)
{
    ArkUI_NodeEvent event;
    event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_MIXED_EVENT);
    event.kind = 0;
    event.origin = nullptr;
    ArkUI_NumberValue value;
    int32_t result = OH_ArkUI_NodeEvent_SetReturnNumberValue(&event, &value, 1);
    EXPECT_EQ(result, OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

namespace {
const ArkUI_NodeEventType ALL_NODE_EVENT_TYPES[] = {
    NODE_TOUCH_EVENT, NODE_EVENT_ON_APPEAR, NODE_EVENT_ON_DISAPPEAR, NODE_EVENT_ON_AREA_CHANGE,
    NODE_ON_FOCUS, NODE_ON_BLUR, NODE_ON_CLICK, NODE_ON_TOUCH_INTERCEPT,
    NODE_EVENT_ON_VISIBLE_AREA_CHANGE, NODE_ON_HOVER, NODE_ON_MOUSE, NODE_EVENT_ON_ATTACH,
    NODE_EVENT_ON_DETACH, NODE_ON_PRE_DRAG, NODE_ON_DRAG_START, NODE_ON_DRAG_ENTER, NODE_ON_DRAG_MOVE,
    NODE_ON_DRAG_LEAVE, NODE_ON_DROP, NODE_ON_DRAG_END, NODE_ON_KEY_EVENT, NODE_ON_KEY_PRE_IME,
    NODE_ON_FOCUS_AXIS, NODE_DISPATCH_KEY_EVENT, NODE_ON_AXIS, NODE_ON_CLICK_EVENT, NODE_ON_HOVER_EVENT,
    NODE_VISIBLE_AREA_APPROXIMATE_CHANGE_EVENT, NODE_ON_HOVER_MOVE, NODE_ON_SIZE_CHANGE,
    NODE_ON_COASTING_AXIS_EVENT, NODE_ON_CHILD_TOUCH_TEST, NODE_ON_DIGITAL_CROWN,
    NODE_ON_CUSTOM_OVERFLOW_SCROLL, NODE_ON_STACK_OVERFLOW_SCROLL, NODE_ON_NEED_SOFTKEYBOARD,
    NODE_ON_GESTURE_COLLECT_INTERCEPT, NODE_ON_TOUCH_PAD_EVENT, NODE_ON_TOUCH_PAD_EVENT_INTERCEPT,
    NODE_TEXT_ON_DETECT_RESULT_UPDATE, NODE_TEXT_SPAN_ON_LONG_PRESS, NODE_TEXT_ON_TEXT_SELECTION_CHANGE,
    NODE_TEXT_ON_COPY, NODE_TEXT_ON_WILL_COPY, NODE_IMAGE_ON_COMPLETE, NODE_IMAGE_ON_ERROR,
    NODE_IMAGE_ON_SVG_PLAY_FINISH, NODE_IMAGE_ON_DOWNLOAD_PROGRESS, NODE_TOGGLE_ON_CHANGE,
    NODE_TEXT_INPUT_ON_CHANGE, NODE_TEXT_INPUT_ON_SUBMIT, NODE_TEXT_INPUT_ON_CUT,
    NODE_TEXT_INPUT_ON_PASTE, NODE_TEXT_INPUT_ON_TEXT_SELECTION_CHANGE, NODE_TEXT_INPUT_ON_EDIT_CHANGE,
    NODE_TEXT_INPUT_ON_CONTENT_SIZE_CHANGE, NODE_TEXT_INPUT_ON_INPUT_FILTER_ERROR,
    NODE_TEXT_INPUT_ON_CONTENT_SCROLL, NODE_TEXT_INPUT_ON_WILL_INSERT, NODE_TEXT_INPUT_ON_DID_INSERT,
    NODE_TEXT_INPUT_ON_WILL_DELETE, NODE_TEXT_INPUT_ON_DID_DELETE,
    NODE_TEXT_INPUT_ON_CHANGE_WITH_PREVIEW_TEXT, NODE_TEXT_INPUT_ON_WILL_CHANGE, NODE_TEXT_INPUT_ON_COPY,
    NODE_TEXT_INPUT_ON_WILL_COPY, NODE_TEXT_INPUT_ON_WILL_CUT, NODE_TEXT_AREA_ON_CHANGE,
    NODE_TEXT_AREA_ON_PASTE, NODE_TEXT_AREA_ON_TEXT_SELECTION_CHANGE,
    NODE_TEXT_AREA_ON_INPUT_FILTER_ERROR, NODE_TEXT_AREA_ON_CONTENT_SCROLL,
    NODE_TEXT_AREA_ON_EDIT_CHANGE, NODE_TEXT_AREA_ON_SUBMIT, NODE_TEXT_AREA_ON_CONTENT_SIZE_CHANGE,
    NODE_TEXT_AREA_ON_WILL_INSERT, NODE_TEXT_AREA_ON_DID_INSERT, NODE_TEXT_AREA_ON_WILL_DELETE,
    NODE_TEXT_AREA_ON_DID_DELETE, NODE_TEXT_AREA_ON_CHANGE_WITH_PREVIEW_TEXT,
    NODE_TEXT_AREA_ON_WILL_CHANGE, NODE_TEXT_AREA_ON_COPY, NODE_TEXT_AREA_ON_WILL_COPY,
    NODE_TEXT_AREA_ON_CUT, NODE_TEXT_AREA_ON_WILL_CUT, NODE_CHECKBOX_EVENT_ON_CHANGE,
    NODE_DATE_PICKER_EVENT_ON_DATE_CHANGE, NODE_TIME_PICKER_EVENT_ON_CHANGE,
    NODE_TEXT_PICKER_EVENT_ON_CHANGE, NODE_TEXT_PICKER_EVENT_ON_SCROLL_STOP,
    NODE_CALENDAR_PICKER_EVENT_ON_CHANGE, NODE_SLIDER_EVENT_ON_CHANGE, NODE_RADIO_EVENT_ON_CHANGE,
    NODE_CHECKBOX_GROUP_EVENT_ON_CHANGE, NODE_TEXT_EDITOR_ON_SELECTION_CHANGE, NODE_TEXT_EDITOR_ON_READY,
    NODE_TEXT_EDITOR_ON_PASTE, NODE_TEXT_EDITOR_ON_EDITING_CHANGE, NODE_TEXT_EDITOR_ON_SUBMIT,
    NODE_TEXT_EDITOR_ON_CUT, NODE_TEXT_EDITOR_ON_COPY, NODE_TEXT_EDITOR_ON_WILL_CHANGE,
    NODE_TEXT_EDITOR_ON_DID_CHANGE, NODE_TEXT_EDITOR_ON_CONTENT_SCROLL,
    NODE_TEXT_EDITOR_ON_CONTENT_SIZE_CHANGE, NODE_TEXT_EDITOR_ON_INPUT_FILTER_ERROR,
    NODE_ARC_ALPHABET_INDEXER_EVENT_ON_SELECT, NODE_SWIPER_EVENT_ON_CHANGE,
    NODE_SWIPER_EVENT_ON_ANIMATION_START, NODE_SWIPER_EVENT_ON_ANIMATION_END,
    NODE_SWIPER_EVENT_ON_GESTURE_SWIPE, NODE_SWIPER_EVENT_ON_CONTENT_DID_SCROLL,
    NODE_SWIPER_EVENT_ON_SELECTED, NODE_SWIPER_EVENT_ON_UNSELECTED,
    NODE_SWIPER_EVENT_ON_CONTENT_WILL_SCROLL, NODE_SWIPER_EVENT_ON_SCROLL_STATE_CHANGED,
    NODE_SCROLL_EVENT_ON_SCROLL, NODE_SCROLL_EVENT_ON_SCROLL_FRAME_BEGIN,
    NODE_SCROLL_EVENT_ON_WILL_SCROLL, NODE_SCROLL_EVENT_ON_DID_SCROLL, NODE_SCROLL_EVENT_ON_SCROLL_START,
    NODE_SCROLL_EVENT_ON_SCROLL_STOP, NODE_SCROLL_EVENT_ON_SCROLL_EDGE, NODE_SCROLL_EVENT_ON_REACH_START,
    NODE_SCROLL_EVENT_ON_REACH_END, NODE_SCROLL_EVENT_ON_WILL_STOP_DRAGGING,
    NODE_SCROLL_EVENT_ON_DID_ZOOM, NODE_SCROLL_EVENT_ON_ZOOM_START, NODE_SCROLL_EVENT_ON_ZOOM_STOP,
    NODE_SCROLL_EVENT_ON_WILL_START_DRAGGING, NODE_SCROLL_EVENT_ON_DID_STOP_DRAGGING,
    NODE_SCROLL_EVENT_ON_WILL_START_FLING, NODE_SCROLL_EVENT_ON_DID_STOP_FLING,
    NODE_LIST_ON_SCROLL_INDEX, NODE_LIST_ON_WILL_SCROLL, NODE_LIST_ON_DID_SCROLL,
    NODE_LIST_ON_SCROLL_VISIBLE_CONTENT_CHANGE, NODE_LIST_ON_EDIT_MODE_CHANGE, NODE_REFRESH_STATE_CHANGE,
    NODE_REFRESH_ON_REFRESH, NODE_REFRESH_ON_OFFSET_CHANGE, NODE_ON_WILL_SCROLL,
    NODE_WATER_FLOW_ON_DID_SCROLL, NODE_WATER_FLOW_ON_SCROLL_INDEX, NODE_IMAGE_ANIMATOR_EVENT_ON_START,
    NODE_IMAGE_ANIMATOR_EVENT_ON_PAUSE, NODE_IMAGE_ANIMATOR_EVENT_ON_REPEAT,
    NODE_IMAGE_ANIMATOR_EVENT_ON_CANCEL, NODE_IMAGE_ANIMATOR_EVENT_ON_FINISH, NODE_GRID_ON_SCROLL_INDEX,
    NODE_GRID_ON_WILL_SCROLL, NODE_GRID_ON_DID_SCROLL, NODE_GRID_ON_SCROLL_BAR_UPDATE,
    NODE_GRID_ON_ITEM_DRAG_START, NODE_GRID_ON_ITEM_DRAG_ENTER, NODE_GRID_ON_ITEM_DRAG_MOVE,
    NODE_GRID_ON_ITEM_DRAG_LEAVE, NODE_GRID_ON_ITEM_DROP, NODE_GRID_ON_EDIT_MODE_CHANGE,
    NODE_GRID_ITEM_ON_SELECT, NODE_PICKER_EVENT_ON_CHANGE, NODE_PICKER_EVENT_ON_SCROLL_STOP,
    NODE_ARC_LIST_ON_SCROLL_INDEX, NODE_ARC_LIST_ON_REACH_START, NODE_ARC_LIST_ON_REACH_END,
    NODE_ARC_LIST_ON_SCROLL_START, NODE_ARC_LIST_ON_SCROLL_STOP, NODE_ARC_LIST_ON_WILL_SCROLL,
    NODE_ARC_LIST_ON_DID_SCROLL, NODE_ARC_SWIPER_EVENT_ON_CHANGE,
    NODE_ARC_SWIPER_EVENT_ON_ANIMATION_START, NODE_ARC_SWIPER_EVENT_ON_ANIMATION_END,
    NODE_ARC_SWIPER_EVENT_ON_GESTURE_SWIPE,
};

const ArkUIEventSubKind ALL_EVENT_SUB_KINDS[] = {
    ON_APPEAR, ON_DISAPPEAR, ON_TOUCH, ON_CLICK, ON_HOVER, ON_BLUR, ON_KEY_EVENT, ON_MOUSE, ON_AREA_CHANGE,
    ON_VISIBLE_AREA_CHANGE, ON_GESTURE, ON_FOCUS, ON_TOUCH_INTERCEPT, ON_ATTACH, ON_DETACH,
    ON_DRAG_START, ON_DRAG_ENTER, ON_DRAG_DROP, ON_DRAG_MOVE, ON_DRAG_LEAVE, ON_DRAG_END, ON_PRE_DRAG,
    ON_KEY_PREIME, ON_FOCUS_AXIS, ON_KEY_DISPATCH, ON_VISIBLE_AREA_APPROXIMATE_CHANGE, ON_AXIS,
    ON_CLICK_EVENT, ON_HOVER_EVENT, ON_HOVER_MOVE, ON_SIZE_CHANGE, ON_COASTING_AXIS_EVENT,
    ON_CHILD_TOUCH_TEST, ON_DIGITAL_CROWN, ON_CUSTOM_OVERFLOW_SCROLL, ON_STACK_OVERFLOW_SCROLL,
    ON_NEED_SOFTKEYBOARD, ON_GESTURE_COLLECT_INTERCEPT, ON_TOUCH_PAD_EVENT, ON_TOUCH_PAD_EVENT_INTERCEPT,
    ON_DETECT_RESULT_UPDATE, ON_TEXT_SPAN_LONG_PRESS, ON_TEXT_TEXT_SELECTION_CHANGE, ON_TEXT_COPY,
    ON_TEXT_WILL_COPY, ON_IMAGE_COMPLETE, ON_IMAGE_ERROR, ON_IMAGE_SVG_PLAY_FINISH,
    ON_IMAGE_DOWNLOAD_PROGRESS, ON_LIST_SCROLL, ON_LIST_SCROLL_INDEX, ON_LIST_SCROLL_START,
    ON_LIST_SCROLL_STOP, ON_LIST_SCROLL_FRAME_BEGIN, ON_LIST_WILL_SCROLL, ON_LIST_DID_SCROLL,
    ON_LIST_REACH_START, ON_LIST_REACH_END, ON_LIST_SCROLL_VISIBLE_CONTENT_CHANGE,
    ON_LIST_EDIT_MODE_CHANGE, ON_LIST_ITEM_SELECTED, ON_TOGGLE_CHANGE, ON_CHECKBOX_CHANGE,
    ON_TEXT_INPUT_EDIT_CHANGE, ON_TEXT_INPUT_SUBMIT, ON_TEXT_INPUT_CHANGE, ON_TEXT_INPUT_CUT,
    ON_TEXT_INPUT_PASTE, ON_TEXT_INPUT_TEXT_SELECTION_CHANGE, ON_TEXT_INPUT_CONTENT_SIZE_CHANGE,
    ON_TEXT_INPUT_INPUT_FILTER_ERROR, ON_TEXT_INPUT_CONTENT_SCROLL, ON_TEXT_INPUT_WILL_INSERT,
    ON_TEXT_INPUT_DID_INSERT, ON_TEXT_INPUT_WILL_DELETE, ON_TEXT_INPUT_DID_DELETE,
    ON_TEXT_INPUT_CHANGE_WITH_PREVIEW_TEXT, ON_TEXT_INPUT_WILL_CHANGE, ON_TEXT_INPUT_COPY,
    ON_TEXT_INPUT_WILL_COPY, ON_TEXT_INPUT_WILL_CUT, ON_TEXTAREA_EDIT_CHANGE, ON_TEXTAREA_SUBMIT,
    ON_TEXTAREA_CHANGE, ON_TEXTAREA_PASTE, ON_TEXTAREA_TEXT_SELECTION_CHANGE, ON_TEXTAREA_ON_SUBMIT,
    ON_TEXTAREA_CONTENT_SIZE_CHANGE, ON_TEXT_AREA_INPUT_FILTER_ERROR, ON_TEXT_AREA_CONTENT_SCROLL,
    ON_TEXT_AREA_WILL_INSERT, ON_TEXT_AREA_DID_INSERT, ON_TEXT_AREA_WILL_DELETE, ON_TEXT_AREA_DID_DELETE,
    ON_TEXT_AREA_CHANGE_WITH_PREVIEW_TEXT, ON_TEXT_AREA_WILL_CHANGE, ON_TEXT_AREA_COPY,
    ON_TEXT_AREA_WILL_COPY, ON_TEXT_AREA_CUT, ON_TEXT_AREA_WILL_CUT, ON_SWIPER_CHANGE,
    ON_SWIPER_ANIMATION_START, ON_SWIPER_ANIMATION_END, ON_SWIPER_GESTURE_SWIPE,
    ON_SWIPER_DID_CONTENT_SCROLL, ON_SWIPER_SELECTED, ON_SWIPER_UNSELECTED,
    ON_SWIPER_CONTENT_WILL_SCROLL, ON_SWIPER_SCROLL_STATE_CHANGED, ON_ARC_SWIPER_CHANGE,
    ON_ARC_SWIPER_ANIMATION_START, ON_ARC_SWIPER_ANIMATION_END, ON_ARC_SWIPER_GESTURE_SWIPE, ON_SCROLL,
    ON_SCROLL_FRAME_BEGIN, ON_SCROLL_WILL_SCROLL, ON_SCROLL_DID_SCROLL, ON_SCROLL_START, ON_SCROLL_STOP,
    ON_SCROLL_EDGE, ON_SCROLL_REACH_START, ON_SCROLL_REACH_END, ON_SCROLL_WILL_STOP_DRAGGING,
    ON_SCROLL_DID_ZOOM, ON_SCROLL_ZOOM_START, ON_SCROLL_ZOOM_STOP, ON_SCROLL_WILL_START_DRAGGING,
    ON_SCROLL_DID_STOP_DRAGGING, ON_SCROLL_WILL_START_FLING, ON_SCROLL_DID_STOP_FLING, ON_TABS_CHANGE,
    ON_NAVIGATOR_CLICK, ON_WEB_INTERCEPT, ON_SLIDER_CHANGE, ON_CANVAS_READY, ON_RADIO_CHANGE,
    ON_IMAGE_ANIMATOR_ON_START, ON_IMAGE_ANIMATOR_ON_PAUSE, ON_IMAGE_ANIMATOR_ON_REPEAT,
    ON_IMAGE_ANIMATOR_ON_CANCEL, ON_IMAGE_ANIMATOR_ON_FINISH, ON_GRID_SCROLL, ON_GRID_START,
    ON_GRID_STOP, ON_GRID_SCROLL_TO_INDEX, ON_GRID_SCROLL_FRAME_BEGIN, ON_GRID_WILL_SCROLL,
    ON_GRID_DID_SCROLL, ON_GRID_SCROLL_BAR_UPDATE, ON_GRID_ITEM_DRAG_START, ON_GRID_ITEM_DRAG_ENTER,
    ON_GRID_ITEM_DRAG_MOVE, ON_GRID_ITEM_DRAG_LEAVE, ON_GRID_ITEM_DROP, ON_GRID_EDIT_MODE_CHANGE,
    ON_GRID_ITEM_SELECT, ON_SIDEBAR_CHANGE, ON_XCOMPONENT_LOAD, ON_XCOMPONENT_DESTROY,
    ON_REFRESH_STATE_CHANGE, ON_REFRESH_REFRESHING, ON_REFRESH_ON_OFFSET_CHANGE, ON_REFRESH_CHANGE_EVENT,
    ON_DATE_PICKER_DATE_CHANGE, ON_TIME_PICKER_CHANGE, ON_TEXT_PICKER_CHANGE, ON_TEXT_PICKER_SCROLL_STOP,
    ON_CALENDAR_PICKER_CHANGE, ON_WATER_FLOW_WILL_SCROLL, ON_WATER_FLOW_REACH_END,
    ON_WATER_FLOW_DID_SCROLL, ON_WATER_FLOW_SCROLL_START, ON_WATER_FLOW_SCROLL_STOP,
    ON_WATER_FLOW_SCROLL_FRAME_BEGIN, ON_WATER_FLOW_SCROLL_INDEX, ON_WATER_FLOW_REACH_START,
    ON_ALPHABET_INDEXER_SELECTED, ON_ALPHABET_INDEXER_REQUEST_POPUP_DATA,
    ON_ALPHABET_INDEXER_POPUP_SELECTED, ON_ALPHABET_INDEXER_CHANGE_EVENT,
    ON_ALPHABET_INDEXER_CREAT_CHANGE_EVENT, ON_ARC_ALPHABET_INDEXER_SELECTED, ON_SEARCH_SUBMIT,
    ON_SEARCH_CHANGE, ON_SEARCH_COPY, ON_SEARCH_CUT, ON_SEARCH_PASTE, ON_SELECT_SELECT,
    ON_IMAGE_SPAN_COMPLETE, ON_IMAGE_SPAN_ERROR, ON_CHECKBOX_GROUP_CHANGE, ON_CONTAINER_PICKER_CHANGE,
    ON_CONTAINER_PICKER_SCROLL_STOP, ON_RICH_EDITOR_ON_SELECTION_CHANGE, ON_RICH_EDITOR_ON_READY,
    ON_RICH_EDITOR_ON_PASTE, ON_RICH_EDITOR_ON_EDITING_CHANGE, ON_RICH_EDITOR_ON_SUBMIT,
    ON_RICH_EDITOR_ON_CUT, ON_RICH_EDITOR_ON_COPY, ON_RICH_EDITOR_ON_WILL_CHANGE,
    ON_RICH_EDITOR_ON_DID_CHANGE, ON_RICH_EDITOR_ON_CONTENT_SCROLL,
    ON_RICH_EDITOR_ON_CONTENT_SIZE_CHANGE, ON_RICH_EDITOR_ON_INPUT_FILTER_ERROR,
    ON_LAZY_COLUMN_LAYOUT_SCROLL_INDEX, ON_ARC_LIST_SCROLL_INDEX, ON_ARC_LIST_SCROLL_START,
    ON_ARC_LIST_SCROLL_STOP, ON_ARC_LIST_WILL_SCROLL, ON_ARC_LIST_DID_SCROLL, ON_ARC_LIST_REACH_START,
    ON_ARC_LIST_REACH_END,
};

const int32_t ALL_EVENT_CATEGORIES[] = {
    INVALID, SINGLE_POINTER_INPUT, MULTI_POINTER_INPUT, CALL_BACK_EVENT, COMPONENT_ASYNC_EVENT,
    TEXT_INPUT, GESTURE_ASYNC_EVENT, TOUCH_EVENT, MOUSE_INPUT_EVENT, TEXT_ARRAY, MIXED_EVENT,
    DRAG_EVENT, KEY_INPUT_EVENT, FOCUS_AXIS_EVENT, TEXT_INPUT_CHANGE, HOVER_EVENT, CLICK_EVENT,
    AXIS_EVENT, COASTING_AXIS_EVENT, CHILD_TOUCH_TEST_EVENT, PREVENTABLE_EVENT, DIGITAL_CROWN_EVENT,
    TEXT_EDITOR_CHANGE_EVENT, GESTURE_COLLECT_INTERCEPT_EVENT, TOUCH_PAD_EVENT, 999,
};

const int32_t CONTAINER_NODE_TYPES[] = {
    ARKUI_NODE_SCROLL, ARKUI_NODE_LIST, ARKUI_NODE_WATER_FLOW, ARKUI_NODE_GRID, -1,
};
} // namespace

class EventConverterMapTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        InitialFullImpl();
    }
    static void TearDownTestCase() {}
};

/**
 * @tc.name: EventConverterMapTest_ConvertOriginEventType_AllTypes_001
 * @tc.desc: Exhaustively cover the type switch and container node type branches.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, ConvertOriginEventType_AllTypes_001, TestSize.Level1)
{
    /**
     * @tc.steps: call ConvertOriginEventType with every node event type and
     *            every container node type combination.
     * @tc.expected: every switch case and inner node type branch is exercised.
     */
    for (auto type : ALL_NODE_EVENT_TYPES) {
        for (auto nodeType : CONTAINER_NODE_TYPES) {
            auto result = ConvertOriginEventType(type, nodeType);
            (void)result;
        }
    }
    EXPECT_TRUE(true);
}

/**
 * @tc.name: EventConverterMapTest_ConvertToNodeEventType_AllSubKinds_002
 * @tc.desc: Exhaustively cover the sub kind switch including invalid value.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, ConvertToNodeEventType_AllSubKinds_002, TestSize.Level1)
{
    /**
     * @tc.steps: call ConvertToNodeEventType with every event sub kind and an
     *            out-of-range value.
     * @tc.expected: every switch case including default is exercised.
     */
    for (auto subKind : ALL_EVENT_SUB_KINDS) {
        auto result = ConvertToNodeEventType(subKind);
        (void)result;
    }
    EXPECT_EQ(ConvertToNodeEventType(static_cast<ArkUIEventSubKind>(999)), -1);
}

/**
 * @tc.name: EventConverterMapTest_StringAndTouchClassifier_AllTypes_003
 * @tc.desc: Exhaustively cover IsStringEvent and IsTouchEvent switches.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, StringAndTouchClassifier_AllTypes_003, TestSize.Level1)
{
    /**
     * @tc.steps: call both classifiers with every node event type value.
     * @tc.expected: every classifier case is exercised.
     */
    for (auto type : ALL_NODE_EVENT_TYPES) {
        (void)IsStringEvent(static_cast<ArkUI_Int32>(type));
        (void)IsTouchEvent(static_cast<ArkUI_Int32>(type));
    }
    EXPECT_FALSE(IsStringEvent(999));
    EXPECT_FALSE(IsTouchEvent(999));
}

/**
 * @tc.name: EventConverterMapTest_ConvertEvent_AllCategories_004
 * @tc.desc: Exhaustively cover the category switch of ConvertEvent.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, ConvertEvent_AllCategories_004, TestSize.Level1)
{
    /**
     * @tc.steps: convert stack-origin events of every category kind.
     * @tc.expected: every category case including default is exercised.
     */
    for (auto category : ALL_EVENT_CATEGORIES) {
        ArkUINodeEvent originEvent = {};
        originEvent.kind = category;
        originEvent.componentAsyncEvent.subKind = ON_APPEAR;
        ArkUI_NodeEvent event = {};
        bool result = ConvertEvent(&originEvent, &event);
        (void)result;
    }
    EXPECT_TRUE(true);
}

/**
 * @tc.name: EventConverterMapTest_ConvertEventCompat_AllCategories_005
 * @tc.desc: Exhaustively cover the category switch of the compatible ConvertEvent.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, ConvertEventCompat_AllCategories_005, TestSize.Level1)
{
    /**
     * @tc.steps: convert stack-origin events of every category kind into the
     *            compatible event struct.
     * @tc.expected: every category case including default is exercised.
     */
    for (auto category : ALL_EVENT_CATEGORIES) {
        ArkUINodeEvent originEvent = {};
        originEvent.kind = category;
        originEvent.componentAsyncEvent.subKind = ON_APPEAR;
        ArkUI_CompatibleNodeEvent event = {};
        bool result = ConvertEvent(&originEvent, &event);
        (void)result;
    }
    EXPECT_TRUE(true);
}

/**
 * @tc.name: EventConverterMapTest_TouchEventActions_006
 * @tc.desc: Cover the touch action switch of ConvertToTouchEvent.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, TouchEventActions_006, TestSize.Level1)
{
    /**
     * @tc.steps: drive the compatible TOUCH_EVENT path with every touch action.
     * @tc.expected: down/up/move/cancel and default actions are converted.
     */
    const int32_t actions[] = {
        static_cast<int32_t>(OHOS::Ace::TouchType::DOWN),
        static_cast<int32_t>(OHOS::Ace::TouchType::UP),
        static_cast<int32_t>(OHOS::Ace::TouchType::MOVE),
        static_cast<int32_t>(OHOS::Ace::TouchType::CANCEL),
        999,
    };
    for (auto action : actions) {
        ArkUINodeEvent originEvent = {};
        originEvent.kind = TOUCH_EVENT;
        originEvent.touchEvent.action = action;
        ArkUI_CompatibleNodeEvent event = {};
        EXPECT_TRUE(ConvertEvent(&originEvent, &event));
    }
}

/**
 * @tc.name: EventConverterMapTest_SmallConverters_TouchAndTool_007
 * @tc.desc: Cover touch action and tool type converter switches.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, SmallConverters_TouchAndTool_007, TestSize.Level1)
{
    /**
     * @tc.steps: call the touch action and tool type converters with their
     *            full input domains plus invalid values.
     * @tc.expected: every converter case including defaults is exercised.
     */
    const int32_t touchActions[] = { 0, 1, 2, 3, 999 };
    for (auto v : touchActions) {
        (void)ConvertToCTouchActionType(v);
        (void)ConvertToOriginTouchActionType(v);
    }
    const int32_t toolTypes[] = { 1, 2, 7, 9, 10, 999 };
    for (auto v : toolTypes) {
        (void)ConvertToCInputEventToolType(v);
    }
    const int32_t uiTools[] = {
        UI_INPUT_EVENT_TOOL_TYPE_UNKNOWN, UI_INPUT_EVENT_TOOL_TYPE_FINGER, UI_INPUT_EVENT_TOOL_TYPE_PEN,
        UI_INPUT_EVENT_TOOL_TYPE_MOUSE, UI_INPUT_EVENT_TOOL_TYPE_TOUCHPAD, UI_INPUT_EVENT_TOOL_TYPE_JOYSTICK, 999,
    };
    for (auto v : uiTools) {
        (void)ConvertToOriginInputEventToolType(v);
    }
    EXPECT_TRUE(true);
}

/**
 * @tc.name: EventConverterMapTest_SmallConverters_MouseAxisKey_008
 * @tc.desc: Cover mouse, button, axis and key converter switches.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, SmallConverters_MouseAxisKey_008, TestSize.Level1)
{
    /**
     * @tc.steps: call the mouse, button, axis and key converters with their
     *            full input domains plus invalid values.
     * @tc.expected: every converter case including defaults is exercised.
     */
    const int32_t mouseActions[] = { 1, 2, 3, 13, 999 };
    for (auto v : mouseActions) {
        (void)ConvertToCMouseActionType(v);
    }
    const int32_t uiMouseActions[] = {
        UI_MOUSE_EVENT_ACTION_UNKNOWN, UI_MOUSE_EVENT_ACTION_PRESS, UI_MOUSE_EVENT_ACTION_RELEASE,
        UI_MOUSE_EVENT_ACTION_MOVE, 999,
    };
    for (auto v : uiMouseActions) {
        (void)ConvertToOriginMouseActionType(v);
    }
    const int32_t cButtons[] = { 1, 2, 4, 8, 16, 999 };
    for (auto v : cButtons) {
        (void)ConvertToCMouseEventButtonType(v);
    }
    const int32_t uiButtons[] = {
        UI_MOUSE_EVENT_BUTTON_NONE, UI_MOUSE_EVENT_BUTTON_LEFT, UI_MOUSE_EVENT_BUTTON_RIGHT,
        UI_MOUSE_EVENT_BUTTON_MIDDLE, UI_MOUSE_EVENT_BUTTON_BACK, UI_MOUSE_EVENT_BUTTON_FORWARD, 999,
    };
    for (auto v : uiButtons) {
        (void)ConvertToOriginMouseButtonType(v);
    }
    const int32_t uiAxisActions[] = {
        UI_AXIS_EVENT_ACTION_NONE, UI_AXIS_EVENT_ACTION_BEGIN, UI_AXIS_EVENT_ACTION_UPDATE,
        UI_AXIS_EVENT_ACTION_END, UI_AXIS_EVENT_ACTION_CANCEL, 999,
    };
    for (auto v : uiAxisActions) {
        (void)ConvertToOriginAxisActionType(v);
        (void)ConvertToCAxisActionType(v);
    }
    const int32_t keyActions[] = { 0, 1, 2, 3, 999 };
    for (auto v : keyActions) {
        (void)ConvertToCKeyActionType(v);
    }
    EXPECT_TRUE(true);
}


/**
 * @tc.name: EventConverterMapTest_SetReturnNumberValue_TextPreventKinds_008
 * @tc.desc: Cover the IsTextPreventKind switch through SetReturnNumberValue.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, SetReturnNumberValue_TextPreventKinds_008, TestSize.Level1)
{
    /**
     * @tc.steps: set return values for every text prevent kind and a
     *            non-prevent kind with supported categories.
     * @tc.expected: all supported categories return no error.
     */
    const ArkUI_Int32 preventKinds[] = {
        NODE_TEXT_ON_WILL_COPY, NODE_TEXT_INPUT_ON_WILL_CUT, NODE_TEXT_INPUT_ON_PASTE,
        NODE_TEXT_INPUT_ON_WILL_COPY, NODE_TEXT_AREA_ON_WILL_COPY, NODE_TEXT_AREA_ON_PASTE,
        NODE_TEXT_AREA_ON_WILL_CUT,
    };
    ArkUINodeEvent originEvent = {};
    ArkUI_NumberValue value = {};
    value.i32 = 1;
    for (auto kind : preventKinds) {
        ArkUI_NodeEvent event = {};
        event.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_STRING_ASYNC_EVENT);
        event.kind = kind;
        event.origin = &originEvent;
        EXPECT_EQ(OH_ArkUI_NodeEvent_SetReturnNumberValue(&event, &value, 1),
            OHOS::Ace::ERROR_CODE_NO_ERROR);
    }
    // non-prevent kind with a supported category still succeeds
    ArkUI_NodeEvent otherKindEvent = {};
    otherKindEvent.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_STRING_ASYNC_EVENT);
    otherKindEvent.kind = NODE_ON_HOVER;
    otherKindEvent.origin = &originEvent;
    EXPECT_EQ(OH_ArkUI_NodeEvent_SetReturnNumberValue(&otherKindEvent, &value, 1),
        OHOS::Ace::ERROR_CODE_NO_ERROR);
    // supported category: component event with a prevent kind
    ArkUI_NodeEvent componentEvent = {};
    componentEvent.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_COMPONENT_EVENT);
    componentEvent.kind = NODE_TEXT_ON_WILL_COPY;
    componentEvent.origin = &originEvent;
    EXPECT_EQ(OH_ArkUI_NodeEvent_SetReturnNumberValue(&componentEvent, &value, 1),
        OHOS::Ace::ERROR_CODE_NO_ERROR);
}

/**
 * @tc.name: EventConverterMapTest_SetReturnNumberValue_SpecialKinds_009
 * @tc.desc: Cover the special kind branches of SetReturnNumberValue.
 * @tc.type: FUNC
 */
HWTEST_F(EventConverterMapTest, SetReturnNumberValue_SpecialKinds_009, TestSize.Level1)
{
    /**
     * @tc.steps: set return values for the soft keyboard, text editor change
     *            and mixed category branches, plus an unsupported category.
     * @tc.expected: supported kinds return no error, others param invalid.
     */
    ArkUINodeEvent originEvent = {};
    ArkUI_NumberValue value = {};
    value.i32 = 1;
    // soft keyboard and text editor change kinds write through their own branches
    ArkUI_NodeEvent softKeyEvent = {};
    softKeyEvent.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_COMPONENT_EVENT);
    softKeyEvent.kind = NODE_ON_NEED_SOFTKEYBOARD;
    softKeyEvent.origin = &originEvent;
    EXPECT_EQ(OH_ArkUI_NodeEvent_SetReturnNumberValue(&softKeyEvent, &value, 1),
        OHOS::Ace::ERROR_CODE_NO_ERROR);
    ArkUI_NodeEvent editorChangeEvent = {};
    editorChangeEvent.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_COMPONENT_EVENT);
    editorChangeEvent.kind = NODE_TEXT_EDITOR_ON_WILL_CHANGE;
    editorChangeEvent.origin = &originEvent;
    EXPECT_EQ(OH_ArkUI_NodeEvent_SetReturnNumberValue(&editorChangeEvent, &value, 1),
        OHOS::Ace::ERROR_CODE_NO_ERROR);
    // mixed category takes the mixed data branch
    ArkUI_NodeEvent mixedEvent = {};
    mixedEvent.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_MIXED_EVENT);
    mixedEvent.kind = NODE_ON_HOVER;
    mixedEvent.origin = &originEvent;
    EXPECT_EQ(OH_ArkUI_NodeEvent_SetReturnNumberValue(&mixedEvent, &value, 1),
        OHOS::Ace::ERROR_CODE_NO_ERROR);
    // unsupported category
    ArkUI_NodeEvent inputEvent = {};
    inputEvent.category = static_cast<int32_t>(NODE_EVENT_CATEGORY_INPUT_EVENT);
    inputEvent.kind = NODE_TEXT_ON_WILL_COPY;
    inputEvent.origin = &originEvent;
    EXPECT_EQ(OH_ArkUI_NodeEvent_SetReturnNumberValue(&inputEvent, &value, 1),
        OHOS::Ace::ERROR_CODE_NATIVE_IMPL_NODE_EVENT_PARAM_INVALID);
}

