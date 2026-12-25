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

#include <cstdint>
#include <string>

#include "gtest/gtest.h"
#define private public
#define protected public

#include "base/memory/ace_type.h"
#include "base/json/json_util.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/slider/slider_model_ng.h"
#include "core/components_ng/pattern/slider/slider_pattern.h"
#include "core/components/slider/slider_theme.h"
#include "core/components/theme/app_theme.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr float COV_VALUE = 50.0f;
constexpr float COV_STEP = 1.0f;
constexpr float COV_MIN = 0.0f;
constexpr float COV_MAX = 100.0f;
constexpr int32_t COV_API_TARGET_VERSION = 12;
} // namespace

class SliderPatternCovTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == SliderTheme::TypeId()) {
                return AceType::MakeRefPtr<SliderTheme>();
            } else if (type == AppTheme::TypeId()) {
                return AceType::MakeRefPtr<AppTheme>();
            }
            return nullptr;
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _))
            .WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == SliderTheme::TypeId()) {
                return AceType::MakeRefPtr<SliderTheme>();
            } else if (type == AppTheme::TypeId()) {
                return AceType::MakeRefPtr<AppTheme>();
            }
            return nullptr;
        });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        MockContainer::SetUp();
        MockContainer::Current()->SetApiTargetVersion(COV_API_TARGET_VERSION);
    }
    static void TearDownTestCase()
    {
        MockContainer::Current()->SetApiTargetVersion(0);
        MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
};

/**
 * @tc.name: SliderPatternDumpInfo001
 * @tc.desc: Cover DumpInfo Has* TRUE branches (L3106-3121) via Create with all params.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternDumpInfo001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto sliderPattern = frameNode->GetPattern<SliderPattern>();
    ASSERT_NE(sliderPattern, nullptr);
    sliderPattern->DumpInfo();  // HasValue/HasMin/HasMax/HasStep TRUE (set by Create)
}

/**
 * @tc.name: SliderPatternFireChangeEvent001
 * @tc.desc: Cover FireChangeEvent.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternFireChangeEvent001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SliderPattern>()->FireChangeEvent(0);
}

/**
 * @tc.name: SliderPatternHandleEnabled001
 * @tc.desc: Cover HandleEnabled.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternHandleEnabled001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SliderPattern>()->HandleEnabled();
}

/**
 * @tc.name: SliderPatternOnModifyDone001
 * @tc.desc: Cover OnModifyDone.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternOnModifyDone001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SliderPattern>()->OnModifyDone();
}

/**
 * @tc.name: SliderPatternInitEvent001
 * @tc.desc: Cover InitEvent.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternInitEvent001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SliderPattern>()->InitEvent();
}

/**
 * @tc.name: SliderPatternInitSliderEnds001
 * @tc.desc: Cover InitSliderEnds branches.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternInitSliderEnds001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SliderPattern>()->InitSliderEnds();
}

/**
 * @tc.name: SliderPatternHandleTouchUp001
 * @tc.desc: Cover HandleTouchUp branches.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternHandleTouchUp001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SliderPattern>()->HandleTouchUp(Offset(50.0, 50.0), SourceType::TOUCH);
}

/**
 * @tc.name: SliderPatternHandleMouseEvent001
 * @tc.desc: Cover HandleMouseEvent branches.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternHandleMouseEvent001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    MouseInfo info;
    frameNode->GetPattern<SliderPattern>()->HandleMouseEvent(info);
}

/**
 * @tc.name: SliderPatternHandleHighGradeLongPress001
 * @tc.desc: Cover HandleHighGradeLongPress branches.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternHandleHighGradeLongPress001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    frameNode->GetPattern<SliderPattern>()->HandleHighGradeLongPress();
}

/**
 * @tc.name: SliderModelNgSetShowTips001
 * @tc.desc: Cover SetShowTips L409 (content.has_value()) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderModelNgSetShowTips001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    slider.SetShowTips(true, "tip content");   // content has value -> L409 true
    slider.SetShowTips(true, std::nullopt);     // content nullopt -> L409 false
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
}

/**
 * @tc.name: SliderModelNgSetBlockSize001
 * @tc.desc: Cover SetBlockSize L466/472 (theme check + invalid width/height).
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderModelNgSetBlockSize001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    slider.SetBlockSize(Dimension(-1.0), Dimension(-1.0));   // invalid -> L472 true
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
}

/**
 * @tc.name: SliderModelNgSetValidSlideRange001
 * @tc.desc: Cover SetValidSlideRange L718 (GreatOrEqual/LessOrEqual range check).
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderModelNgSetValidSlideRange001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    slider.SetValidSlideRange(10.0f, 90.0f);   // valid range -> L718 true
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
}

/**
 * @tc.name: SliderModelNgSetMinResponsiveDistance001
 * @tc.desc: Cover SetMinResponsiveDistance L549 (LessOrEqual/GreatOrEqual check).
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderModelNgSetMinResponsiveDistance001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    slider.SetMinResponsiveDistance(50.0f);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
}

/**
 * @tc.name: SliderPatternGetInnerFocusPaintRect001
 * @tc.desc: Cover GetInsetAndNoneInnerFocusPaintRect L1947+ (direction/sliderMode) via SetContentSize.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternGetInnerFocusPaintRect001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto sliderPattern = frameNode->GetPattern<SliderPattern>();
    ASSERT_NE(sliderPattern, nullptr);
    // Set content so GetInsetAndNoneInnerFocusPaintRect's content->GetRect() passes.
    frameNode->GetGeometryNode()->SetContentSize(SizeF(200.0f, 40.0f));
    RoundRect paintRect;
    sliderPattern->GetInsetAndNoneInnerFocusPaintRect(paintRect);
}

/**
 * @tc.name: SliderPatternDumpInfoJson001
 * @tc.desc: Cover DumpInfo(json) L3177+ — the JsonValue overload (different from DumpInfo()).
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternDumpInfoJson001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    // Set more properties so DumpInfo(json)'s Has* branches take TRUE.
    slider.SetShowSteps(true);
    slider.SetShowTips(true, "tip");
    slider.SetThickness(Dimension(10.0_vp));
    slider.SetBlockSize(Dimension(20.0_vp), Dimension(30.0_vp));
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto json = std::make_unique<JsonValue>();
    frameNode->GetPattern<SliderPattern>()->DumpInfo(json);
}

/**
 * @tc.name: SliderPatternInitPanEvent001
 * @tc.desc: Cover InitPanEvent branches.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternInitPanEvent001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    frameNode->GetPattern<SliderPattern>()->InitPanEvent(gestureHub);
}

/**
 * @tc.name: SliderPatternUpdateStepAccessibility001
 * @tc.desc: Cover UpdateStepAccessibilityVirtualNode +
 *           UpdateStepPointsAccessibilityVirtualNodeSelected +
 *           SetStepPointsAccessibilityVirtualNodeEvent.
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternUpdateStepAccessibility001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    slider.SetShowSteps(true);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto sliderPattern = frameNode->GetPattern<SliderPattern>();
    ASSERT_NE(sliderPattern, nullptr);
    // These a11y methods may need ShowSteps=true + step points set up.
    sliderPattern->UpdateStepAccessibilityVirtualNode();
    sliderPattern->UpdateStepPointsAccessibilityVirtualNodeSelected();
}

/**
 * @tc.name: SliderPatternHandlingGestureEvent001
 * @tc.desc: Cover HandlingGestureEvent L1493+ (SourceTool::MOUSE / direction / offset branches).
 * @tc.type: FUNC
 */
HWTEST_F(SliderPatternCovTest, SliderPatternHandlingGestureEvent001, TestSize.Level1)
{
    SliderModelNG slider;
    slider.Create(COV_VALUE, COV_STEP, COV_MIN, COV_MAX);
    auto frameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    ASSERT_NE(frameNode, nullptr);
    auto sliderPattern = frameNode->GetPattern<SliderPattern>();
    ASSERT_NE(sliderPattern, nullptr);
    // Set content so geometry-based guards pass.
    frameNode->GetGeometryNode()->SetContentSize(SizeF(200.0f, 40.0f));
    // MOUSE source + positive offset -> MoveStep(1)
    GestureEvent info1;
    info1.SetInputEventType(InputEventType::AXIS);
    info1.SetSourceTool(SourceTool::MOUSE);
    info1.SetLocalLocation(Offset(50.0, 0.0));
    sliderPattern->HandlingGestureEvent(info1);
    // MOUSE source + negative offset -> MoveStep(-1)
    GestureEvent info2;
    info2.SetInputEventType(InputEventType::AXIS);
    info2.SetSourceTool(SourceTool::MOUSE);
    info2.SetLocalLocation(Offset(-50.0, 0.0));
    sliderPattern->HandlingGestureEvent(info2);
}
} // namespace OHOS::Ace::NG
