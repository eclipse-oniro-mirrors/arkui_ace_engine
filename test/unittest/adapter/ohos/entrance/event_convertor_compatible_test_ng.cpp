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

#include <gtest/gtest.h>

#include <string>

#include "base/utils/feature_manager.h"
#include "core/common/ace_application_info.h"
#include "core/common/transform/input_compatible_manager.h"
#include "core/event/event_info_convertor.h"
#include "test/mock/adapter/ohos/entrance/event_compatible/mock_compatible_interface.h"
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {

namespace {
std::string MakeMouse2TouchConfig(const std::string& mode)
{
    return std::string("{\"") + MOUSE_2_TOUCH_EVENT_MODE + "\":\"" + mode + "\"}";
}
} // namespace

class EventConvertorCompatibleTestNg : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        FeatureManager::GetInstance().ClearFeatureParamForTest();
    }

    static void TearDownTestSuite()
    {
        FeatureManager::GetInstance().ClearFeatureParamForTest();
    }

    void SetUp() override
    {
        FeatureManager::GetInstance().ClearFeatureParamForTest();
        // The transformEnable/mouseTransEnabled static locals of
        // InputCompatibleManager::IsCompatibleConvertingEnabledFor freeze on the
        // first non-fast-path call, so keep both switches enabled here.
        MockSystemProperties::g_isTransformEnabled = true;
        MockSystemProperties::g_isCompatibleInputTransEnabled = true;
        MockCompatibleInterface::SetMatchCompatibleCondition(false);
        MockCompatibleInterface::SetMatchMouseTransform(false);
        MockCompatibleInterface::SetIsAppDevelopedForPC(false);
    }

    void TearDown() override
    {
        FeatureManager::GetInstance().ClearFeatureParamForTest();
        MockCompatibleInterface::SetMatchCompatibleCondition(false);
        MockCompatibleInterface::SetMatchMouseTransform(false);
        MockCompatibleInterface::SetIsAppDevelopedForPC(false);
        AceApplicationInfo::GetInstance().SetIsSystemApp(false);
    }
};

/**
 * @tc.name: IsCompatibleConvertingEnabledFor001
 * @tc.desc: mouse2TouchEventMode="all" (MATCHED) enables compatible converting.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsCompatibleConvertingEnabledFor001, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig(MOUSE_2_TOUCH_EVENT_MODE_ALL), FeatureManager::SUCCESS);
    EXPECT_TRUE(InputCompatibleManager::GetInstance().IsCompatibleConvertingEnabledFor(
        Kit::InputCompatibleSource::LEFT_PRESS));
}

/**
 * @tc.name: IsCompatibleConvertingEnabledFor002
 * @tc.desc: mouse2TouchEventMode configured with a non-"all" value (UNMATCHED)
 *           disables compatible converting.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsCompatibleConvertingEnabledFor002, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig("otherMode"), FeatureManager::SUCCESS);
    EXPECT_FALSE(InputCompatibleManager::GetInstance().IsCompatibleConvertingEnabledFor(
        Kit::InputCompatibleSource::LEFT_PRESS));
}

/**
 * @tc.name: IsCompatibleConvertingEnabledFor003
 * @tc.desc: System app is never converted (preserved IsSystemApp pre-check).
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsCompatibleConvertingEnabledFor003, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig(""), FeatureManager::KEY_NOT_FOUND);
    AceApplicationInfo::GetInstance().SetIsSystemApp(true);
    EXPECT_FALSE(InputCompatibleManager::GetInstance().IsCompatibleConvertingEnabledFor(
        Kit::InputCompatibleSource::LEFT_PRESS));
}

/**
 * @tc.name: IsCompatibleConvertingEnabledFor004
 * @tc.desc: FeatureManager INIT_FAILED must not fall back to the DataShare
 *           whitelist: with a programmable whitelist hit the result still
 *           stays false (no converting).
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsCompatibleConvertingEnabledFor004, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig(""), FeatureManager::INIT_FAILED);
    // Simulate a whitelist hit: before the fallback removal this makes
    // IfNeedMouseTransform() return true; the expectation below must fail then.
    MockCompatibleInterface::SetMatchMouseTransform(true);
    EXPECT_FALSE(InputCompatibleManager::GetInstance().IsCompatibleConvertingEnabledFor(
        Kit::InputCompatibleSource::SCROLL_AXIS_EVENT));
}

/**
 * @tc.name: IsCompatibleConvertingEnabledFor005
 * @tc.desc: mouse2TouchEventMode not configured (NOT_FOUND) plus a non-PC app
 *           keeps the device-type-check converting result (preserved path).
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsCompatibleConvertingEnabledFor005, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig(""), FeatureManager::KEY_NOT_FOUND);
    MockCompatibleInterface::SetIsAppDevelopedForPC(false);
    EXPECT_TRUE(InputCompatibleManager::GetInstance().IsCompatibleConvertingEnabledFor(
        Kit::InputCompatibleSource::LEFT_PRESS));
}

/**
 * @tc.name: IsAppDevelopedForPC001
 * @tc.desc: PC-developed app (bundle deviceTypes contain "2in1") is reported by
 *           the compatible interface, so the NOT_FOUND branch disables
 *           converting. Manager-level coverage of the PC direction is the
 *           combination of this case with IsCompatibleConvertingEnabledFor005
 *           (the NOT_FOUND branch stores !IsAppDevelopedForPC()): the static
 *           result cache of IsCompatibleConvertingEnabledFor only provides two
 *           distinct sources, which are consumed by 004/005.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsAppDevelopedForPC001, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig(""), FeatureManager::KEY_NOT_FOUND);
    MockCompatibleInterface::SetIsAppDevelopedForPC(true);
    EXPECT_TRUE(EventInfoConvertor::IsAppDevelopedForPC());
}

/**
 * @tc.name: ConvertMouseToTouchIfNeeded001
 * @tc.desc: mouse2TouchEventMode="xcomponentAndWebOnly" (MATCHED) converts a
 *           left-button mouse event into a touch event.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, ConvertMouseToTouchIfNeeded001, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(MULTI_MODAL_INPUT_OPTIONS,
        MakeMouse2TouchConfig(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY), FeatureManager::SUCCESS);
    MouseInfo mouseInfo;
    mouseInfo.SetButton(MouseButton::LEFT_BUTTON);
    mouseInfo.SetAction(MouseAction::PRESS);
    TouchEventInfo touchEventInfo("touchEvent");
    EXPECT_TRUE(EventInfoConvertor::ConvertMouseToTouchIfNeeded(mouseInfo, touchEventInfo));
    EXPECT_EQ(touchEventInfo.GetSourceDevice(), SourceType::TOUCH);
    ASSERT_FALSE(touchEventInfo.GetChangedTouches().empty());
    EXPECT_EQ(touchEventInfo.GetChangedTouches().front().GetTouchType(), TouchType::DOWN);

    mouseInfo.SetAction(MouseAction::RELEASE);
    TouchEventInfo releaseTouchEventInfo("touchEvent");
    EXPECT_TRUE(EventInfoConvertor::ConvertMouseToTouchIfNeeded(mouseInfo, releaseTouchEventInfo));
    ASSERT_FALSE(releaseTouchEventInfo.GetChangedTouches().empty());
    EXPECT_EQ(releaseTouchEventInfo.GetChangedTouches().front().GetTouchType(), TouchType::UP);
}

/**
 * @tc.name: ConvertMouseToTouchIfNeeded002
 * @tc.desc: FeatureManager INIT_FAILED must not fall back to the DataShare
 *           whitelist: with a programmable whitelist hit the conversion is
 *           still rejected.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, ConvertMouseToTouchIfNeeded002, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig(""), FeatureManager::INIT_FAILED);
    // Simulate a whitelist hit for the removed MatchCompatibleCondition fallback.
    MockCompatibleInterface::SetMatchCompatibleCondition(true);
    MouseInfo mouseInfo;
    mouseInfo.SetButton(MouseButton::LEFT_BUTTON);
    mouseInfo.SetAction(MouseAction::PRESS);
    TouchEventInfo touchEventInfo("touchEvent");
    EXPECT_FALSE(EventInfoConvertor::ConvertMouseToTouchIfNeeded(mouseInfo, touchEventInfo));
}

/**
 * @tc.name: ConvertMouseToTouchIfNeeded003
 * @tc.desc: mouse2TouchEventMode configured with another value (UNMATCHED)
 *           rejects the conversion.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, ConvertMouseToTouchIfNeeded003, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig("otherMode"), FeatureManager::SUCCESS);
    MouseInfo mouseInfo;
    mouseInfo.SetButton(MouseButton::LEFT_BUTTON);
    mouseInfo.SetAction(MouseAction::PRESS);
    TouchEventInfo touchEventInfo("touchEvent");
    EXPECT_FALSE(EventInfoConvertor::ConvertMouseToTouchIfNeeded(mouseInfo, touchEventInfo));
}

/**
 * @tc.name: ConvertMouseToTouchIfNeeded004
 * @tc.desc: Non-left-button mouse events are never converted.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, ConvertMouseToTouchIfNeeded004, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(MULTI_MODAL_INPUT_OPTIONS,
        MakeMouse2TouchConfig(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY), FeatureManager::SUCCESS);
    MouseInfo mouseInfo;
    mouseInfo.SetButton(MouseButton::RIGHT_BUTTON);
    mouseInfo.SetAction(MouseAction::PRESS);
    TouchEventInfo touchEventInfo("touchEvent");
    EXPECT_FALSE(EventInfoConvertor::ConvertMouseToTouchIfNeeded(mouseInfo, touchEventInfo));
}

/**
 * @tc.name: ConvertMouseToTouchIfNeeded005
 * @tc.desc: mouse2TouchEventMode="xcomponentAndWebOnly" (MATCHED) maps a MOVE
 *           mouse action to a MOVE touch type.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, ConvertMouseToTouchIfNeeded005, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(MULTI_MODAL_INPUT_OPTIONS,
        MakeMouse2TouchConfig(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY), FeatureManager::SUCCESS);
    MouseInfo mouseInfo;
    mouseInfo.SetButton(MouseButton::LEFT_BUTTON);
    mouseInfo.SetAction(MouseAction::MOVE);
    TouchEventInfo touchEventInfo("touchEvent");
    EXPECT_TRUE(EventInfoConvertor::ConvertMouseToTouchIfNeeded(mouseInfo, touchEventInfo));
    EXPECT_EQ(touchEventInfo.GetSourceDevice(), SourceType::TOUCH);
    ASSERT_FALSE(touchEventInfo.GetChangedTouches().empty());
    EXPECT_EQ(touchEventInfo.GetChangedTouches().front().GetTouchType(), TouchType::MOVE);
}

/**
 * @tc.name: ConvertMouseToTouchIfNeeded006
 * @tc.desc: mouse2TouchEventMode="xcomponentAndWebOnly" (MATCHED) maps a CANCEL
 *           mouse action to a CANCEL touch type.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, ConvertMouseToTouchIfNeeded006, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(MULTI_MODAL_INPUT_OPTIONS,
        MakeMouse2TouchConfig(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY), FeatureManager::SUCCESS);
    MouseInfo mouseInfo;
    mouseInfo.SetButton(MouseButton::LEFT_BUTTON);
    mouseInfo.SetAction(MouseAction::CANCEL);
    TouchEventInfo touchEventInfo("touchEvent");
    EXPECT_TRUE(EventInfoConvertor::ConvertMouseToTouchIfNeeded(mouseInfo, touchEventInfo));
    EXPECT_EQ(touchEventInfo.GetSourceDevice(), SourceType::TOUCH);
    ASSERT_FALSE(touchEventInfo.GetChangedTouches().empty());
    EXPECT_EQ(touchEventInfo.GetChangedTouches().front().GetTouchType(), TouchType::CANCEL);
}

/**
 * @tc.name: ConvertMouseToTouchIfNeeded007
 * @tc.desc: mouse2TouchEventMode="xcomponentAndWebOnly" (MATCHED) rejects mouse
 *           actions without a touch mapping (default switch branch).
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, ConvertMouseToTouchIfNeeded007, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(MULTI_MODAL_INPUT_OPTIONS,
        MakeMouse2TouchConfig(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY), FeatureManager::SUCCESS);
    MouseInfo mouseInfo;
    mouseInfo.SetButton(MouseButton::LEFT_BUTTON);
    mouseInfo.SetAction(MouseAction::NONE);
    TouchEventInfo touchEventInfo("touchEvent");
    EXPECT_FALSE(EventInfoConvertor::ConvertMouseToTouchIfNeeded(mouseInfo, touchEventInfo));
}

/**
 * @tc.name: IsTouchEventNeedAbandoned001
 * @tc.desc: mouse2TouchEventMode="xcomponentAndWebOnly" (MATCHED) abandons a
 *           mouse-sourced simulated touch event on XComponent.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsTouchEventNeedAbandoned001, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(MULTI_MODAL_INPUT_OPTIONS,
        MakeMouse2TouchConfig(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY), FeatureManager::SUCCESS);
    TouchEventInfo touchEventInfo("touchEvent");
    touchEventInfo.SetSourceDevice(SourceType::MOUSE);
    EXPECT_TRUE(EventInfoConvertor::IsTouchEventNeedAbandoned(touchEventInfo));
}

/**
 * @tc.name: IsTouchEventNeedAbandoned002
 * @tc.desc: Touch events not sourced from a mouse are never abandoned.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsTouchEventNeedAbandoned002, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(MULTI_MODAL_INPUT_OPTIONS,
        MakeMouse2TouchConfig(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY), FeatureManager::SUCCESS);
    TouchEventInfo touchEventInfo("touchEvent");
    touchEventInfo.SetSourceDevice(SourceType::TOUCH);
    EXPECT_FALSE(EventInfoConvertor::IsTouchEventNeedAbandoned(touchEventInfo));
}

/**
 * @tc.name: IsTouchEventNeedAbandoned003
 * @tc.desc: mouse2TouchEventMode configured with another value (UNMATCHED)
 *           does not abandon mouse-sourced simulated touch events.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsTouchEventNeedAbandoned003, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig("otherMode"), FeatureManager::SUCCESS);
    TouchEventInfo touchEventInfo("touchEvent");
    touchEventInfo.SetSourceDevice(SourceType::MOUSE);
    EXPECT_FALSE(EventInfoConvertor::IsTouchEventNeedAbandoned(touchEventInfo));
}

/**
 * @tc.name: IsMouse2TouchEventXcomponentAndWebOnly001
 * @tc.desc: mouse2TouchEventMode="xcomponentAndWebOnly" (MATCHED) reports the
 *           mode as active.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsMouse2TouchEventXcomponentAndWebOnly001, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(MULTI_MODAL_INPUT_OPTIONS,
        MakeMouse2TouchConfig(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY), FeatureManager::SUCCESS);
    EXPECT_TRUE(EventInfoConvertor::IsMouse2TouchEventXcomponentAndWebOnly());
}

/**
 * @tc.name: IsMouse2TouchEventXcomponentAndWebOnly002
 * @tc.desc: mouse2TouchEventMode configured with another value (UNMATCHED)
 *           reports the mode as inactive.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsMouse2TouchEventXcomponentAndWebOnly002, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, MakeMouse2TouchConfig("otherMode"), FeatureManager::SUCCESS);
    EXPECT_FALSE(EventInfoConvertor::IsMouse2TouchEventXcomponentAndWebOnly());
}

/**
 * @tc.name: IsCompatibleFromFeatureManager001
 * @tc.desc: A non-JSON multiModalInputOptions value is reported as NOT_FOUND,
 *           including on the cached second query.
 * @tc.type: FUNC
 */
HWTEST_F(EventConvertorCompatibleTestNg, IsCompatibleFromFeatureManager001, TestSize.Level1)
{
    FeatureManager::GetInstance().SetFeatureParamForTest(
        MULTI_MODAL_INPUT_OPTIONS, "not-a-json", FeatureManager::SUCCESS);
    EXPECT_EQ(EventInfoConvertor::IsCompatibleFromFeatureManager(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY),
        EventInfoConvertor::Mouse2TouchEventModeResult::NOT_FOUND);
    EXPECT_EQ(EventInfoConvertor::IsCompatibleFromFeatureManager(MOUSE_2_TOUCH_EVENT_MODE_XCOMPONENT_AND_WEB_ONLY),
        EventInfoConvertor::Mouse2TouchEventModeResult::NOT_FOUND);
}

} // namespace OHOS::Ace::NG
