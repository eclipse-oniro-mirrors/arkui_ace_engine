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

#include <array>
#include <list>
#include <memory>
#include <utility>

#include "gtest/gtest.h"

#include "core/components_ng/gestures/base_gesture_event.h"
#include "core/interfaces/native/node/node_gesture_modifier.h"

using namespace testing::ext;

namespace OHOS::Ace::NG {
using GestureTouchPoints = std::array<ArkUITouchPoint, NodeModifier::MAX_POINTS>;

void ConvertIMMEventToTouchEvent(GestureEvent& info, ArkUITouchEvent& touchEvent, GestureTouchPoints& points);
void GetBaseGestureEvent(ArkUIAPIEventGestureAsyncEvent* ret, ArkUITouchEvent& rawInputEvent,
    const std::shared_ptr<BaseGestureEvent>& info, GestureTouchPoints& points);

namespace {
class GestureTouchPointsTest : public testing::TestWithParam<std::pair<int32_t, uint32_t>> {
protected:
    void SetUp() override
    {
        for (int32_t index = 0; index < GetParam().first; ++index) {
            auto& finger = fingers_.emplace_back();
            finger.fingerId_ = 100 - index;
            finger.localLocation_ = Offset(index + 1, index + 2);
            finger.globalLocation_ = Offset(index + 3, index + 4);
            finger.screenLocation_ = Offset(index + 5, index + 6);
            finger.globalDisplayLocation_ = Offset(index + 7, index + 8);
        }
        event_.touchPointSize = NodeModifier::MAX_POINTS + 1;
    }

    void CheckTouchPoints() const
    {
        ASSERT_EQ(event_.touchPointSize, GetParam().second);
        ASSERT_LE(event_.touchPointSize, points_.size());
        ASSERT_EQ(event_.touchPointes, points_.data());
        auto finger = fingers_.begin();
        for (size_t index = 0; index < event_.touchPointSize; ++index, ++finger) {
            const auto& point = points_[index];
            EXPECT_EQ(point.id, finger->fingerId_);
            EXPECT_FLOAT_EQ(point.nodeX, finger->localLocation_.GetX());
            EXPECT_FLOAT_EQ(point.nodeY, finger->localLocation_.GetY());
            EXPECT_FLOAT_EQ(point.windowX, finger->globalLocation_.GetX());
            EXPECT_FLOAT_EQ(point.windowY, finger->globalLocation_.GetY());
            EXPECT_FLOAT_EQ(point.screenX, finger->screenLocation_.GetX());
            EXPECT_FLOAT_EQ(point.screenY, finger->screenLocation_.GetY());
            EXPECT_DOUBLE_EQ(point.globalDisplayX, finger->globalDisplayLocation_.GetX());
            EXPECT_DOUBLE_EQ(point.globalDisplayY, finger->globalDisplayLocation_.GetY());
        }
        for (size_t index = event_.touchPointSize; index < points_.size(); ++index) {
            EXPECT_EQ(points_[index].id, 0);
        }
    }

    std::list<FingerInfo> fingers_;
    ArkUITouchEvent event_ {};
    GestureTouchPoints points_ {};
};

HWTEST_P(GestureTouchPointsTest, ConvertIMMEventToTouchEvent_001, TestSize.Level1)
{
    GestureEvent info;
    info.SetFingerList(fingers_);
    ASSERT_EQ(info.GetPointerEvent(), nullptr);
    ConvertIMMEventToTouchEvent(info, event_, points_);
    CheckTouchPoints();
}

HWTEST_P(GestureTouchPointsTest, GetBaseGestureEvent_001, TestSize.Level1)
{
    auto info = std::make_shared<BaseGestureEvent>();
    info->SetFingerList(fingers_);
    ArkUIAPIEventGestureAsyncEvent gestureEvent {};
    GetBaseGestureEvent(&gestureEvent, event_, info, points_);
    EXPECT_EQ(gestureEvent.rawPointerEvent, &event_);
    CheckTouchPoints();
}

HWTEST_P(GestureTouchPointsTest, GetTouchPoints_001, TestSize.Level1)
{
    auto info = std::make_shared<BaseGestureEvent>();
    info->SetFingerList(fingers_);
    ArkUIAPIEventGestureAsyncEvent gestureEvent {};
    ArkUI_UIInputEvent inputEvent {};
    NodeModifier::GetBaseGestureEvent(&gestureEvent, event_, inputEvent, info, points_);
    EXPECT_EQ(gestureEvent.rawPointerEvent, &inputEvent);
    EXPECT_EQ(inputEvent.inputEvent, &event_);
    CheckTouchPoints();
}

INSTANTIATE_TEST_SUITE_P(Boundaries, GestureTouchPointsTest,
    testing::Values(std::make_pair(0, 0U), std::make_pair(1, 1U), std::make_pair(9, 9U), std::make_pair(10, 10U),
        std::make_pair(11, 10U), std::make_pair(100, 10U)));
}
}
