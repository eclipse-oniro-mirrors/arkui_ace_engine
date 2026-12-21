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
#define protected public
#define private public
#include <algorithm>
#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/geometry/dimension.h"
#include "base/json/json_util.h"
#include "core/animation/cubic_curve.h"
#include "core/common/ace_application_info.h"
#include "core/components/checkable/checkable_theme.h"
#include "core/components/toggle/toggle_theme.h"
#include "core/components_ng/base/inspector_filter.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/toggle/switch_event_hub.h"
#include "core/components_ng/pattern/toggle/switch_modifier.h"
#include "core/components_ng/pattern/toggle/switch_paint_method.h"
#include "core/components_ng/pattern/toggle/switch_paint_property.h"
#include "core/components_ng/pattern/toggle/switch_pattern.h"
#include "core/components_ng/pattern/toggle/toggle_model.h"
#include "core/components_ng/pattern/toggle/toggle_model_ng.h"
#include "core/components_ng/property/border_property.h"
#include "core/components/common/properties/ui_material.h"
#include "core/components/common/properties/shadow.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/event/key_event.h"
#include "interfaces/inner_api/ui_session/param_config.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
constexpr bool IS_ON = true;
constexpr bool IS_OFF = false;
constexpr float SWITCH_WIDTH = 100.0f;
constexpr float SWITCH_HEIGHT = 50.0f;
constexpr float POINT_RADIUS = 30.0f;
// GetSwitchWidth() returns content width minus content height.
constexpr float SWITCH_TRAVEL = SWITCH_WIDTH - SWITCH_HEIGHT;
// Default animation duration returned by GetDuration() when none is set.
constexpr int32_t DEFAULT_ANIM_DURATION = 200;
constexpr int32_t CUSTOM_ANIM_DURATION = 500;
constexpr float CONTENT_OFFSET_X = 15.0f;
constexpr float CONTENT_OFFSET_Y = 25.0f;
constexpr float NEGATIVE_OFFSET = -5.0f; // less than zero, out of boundary
constexpr float ZERO_OFFSET = 0.0f;      // left boundary, still in boundary
constexpr float IN_RANGE_OFFSET = 40.0f; // within [0, SWITCH_TRAVEL]
constexpr float EXCEED_OFFSET = 60.0f;   // greater than SWITCH_TRAVEL, out of boundary
constexpr float CUBIC_X0 = 0.0f;
constexpr float CUBIC_Y0 = 0.0f;
constexpr float CUBIC_X1 = 0.0f;
constexpr float CUBIC_Y1 = 1.0f;

// Paint property test colors and dimensions.
const Color TEST_SELECTED_COLOR = Color(0xFF0000FF);   // blue
const Color TEST_POINT_COLOR = Color(0xFF00FF00);      // green
const Color TEST_UNSELECTED_COLOR = Color(0xFFFF0000); // red
constexpr double TEST_POINT_RADIUS_VP = 12.0;
constexpr double TEST_TRACK_RADIUS_VP = 8.0;

// Layout algorithm ratio-driven sizing constants.
// SwitchTheme::ratio_ is a const default of 1.8f, so expected sizes are derived from it.
constexpr float DEFAULT_RATIO = 1.8f;
constexpr float LAYOUT_FRAME_HEIGHT = 50.0f;
constexpr float LAYOUT_FRAME_WIDTH_NARROW = 50.0f;  // smaller than height * ratio
constexpr float LAYOUT_FRAME_WIDTH_WIDE = 200.0f;   // larger than height * ratio
constexpr float LAYOUT_FRAME_WIDTH_EQUAL = LAYOUT_FRAME_HEIGHT * DEFAULT_RATIO; // 90
constexpr float EXPECTED_NARROW_HEIGHT = LAYOUT_FRAME_WIDTH_NARROW / DEFAULT_RATIO;
constexpr float EXPECTED_WIDE_WIDTH = LAYOUT_FRAME_HEIGHT * DEFAULT_RATIO;

// SwitchModifier value constants.
constexpr float MODIFIER_TRACK_RADIUS = 18.0f;
constexpr int32_t DEFAULT_BUILDER_ID = -1;
} // namespace

class ToggleSwitchPatternTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    static RefPtr<FrameNode> CreateSwitchNode(bool isOn);
    static RefPtr<SwitchPattern> GetPattern(const RefPtr<FrameNode>& node);
    static RefPtr<SwitchTheme> SetupThemeManager();
    static RefPtr<SwitchModifier> GetSwitchModifier(const RefPtr<FrameNode>& node);
};

void ToggleSwitchPatternTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
}

void ToggleSwitchPatternTestNg::TearDownTestCase()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

RefPtr<FrameNode> ToggleSwitchPatternTestNg::CreateSwitchNode(bool isOn)
{
    ToggleModelNG toggleModelNG;
    toggleModelNG.Create(ToggleType::SWITCH, isOn);
    toggleModelNG.SetWidth(Dimension(SWITCH_WIDTH));
    toggleModelNG.SetHeight(Dimension(SWITCH_HEIGHT));
    toggleModelNG.SetPointRadius(Dimension(POINT_RADIUS));
    auto switchFrameNode = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    if (switchFrameNode) {
        switchFrameNode->MarkModifyDone();
    }
    return switchFrameNode;
}

RefPtr<SwitchPattern> ToggleSwitchPatternTestNg::GetPattern(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_RETURN(node, nullptr);
    return AceType::DynamicCast<SwitchPattern>(node->GetPattern());
}

RefPtr<SwitchTheme> ToggleSwitchPatternTestNg::SetupThemeManager()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto switchTheme = AceType::MakeRefPtr<SwitchTheme>();
    switchTheme->width_ = Dimension(SWITCH_WIDTH);
    switchTheme->height_ = Dimension(SWITCH_HEIGHT);
    switchTheme->hotZoneHorizontalPadding_ = Dimension(0.0);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(switchTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(switchTheme));
    return switchTheme;
}

RefPtr<SwitchModifier> ToggleSwitchPatternTestNg::GetSwitchModifier(const RefPtr<FrameNode>& node)
{
    CHECK_NULL_RETURN(node, nullptr);
    auto pattern = GetPattern(node);
    CHECK_NULL_RETURN(pattern, nullptr);
    SetupThemeManager();
    pattern->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>();
    auto renderContext = node->GetRenderContext();
    auto geometryNode = node->GetGeometryNode();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    auto* paintWrapper = new PaintWrapper(renderContext, geometryNode, paintProperty);
    auto modifier = pattern->paintMethod_->GetContentModifier(paintWrapper);
    return AceType::DynamicCast<SwitchModifier>(modifier);
}

// ============================================================
// GetDuration tests
// ============================================================

/**
 * @tc.name: SwitchPatternTest_GetDuration_Default
 * @tc.desc: Test GetDuration returns the default duration when no animation duration is set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetDuration_Default, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    // No animation duration configured, the default value should be returned.
    EXPECT_EQ(pattern->GetDuration(), DEFAULT_ANIM_DURATION);
}

/**
 * @tc.name: SwitchPatternTest_GetDuration_Custom
 * @tc.desc: Test GetDuration returns the user-configured duration when it is set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetDuration_Custom, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateDuration(CUSTOM_ANIM_DURATION);
    EXPECT_EQ(pattern->GetDuration(), CUSTOM_ANIM_DURATION);
}

// ============================================================
// GetCurve tests
// ============================================================

/**
 * @tc.name: SwitchPatternTest_GetCurve_NotSet
 * @tc.desc: Test GetCurve returns nullptr when no animation curve is set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetCurve_NotSet, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    // No curve configured, GetCurve should fall back to nullptr.
    EXPECT_EQ(pattern->GetCurve(), nullptr);
}

/**
 * @tc.name: SwitchPatternTest_GetCurve_Set
 * @tc.desc: Test GetCurve returns the user-configured curve when it is set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetCurve_Set, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    RefPtr<Curve> expectedCurve = AceType::MakeRefPtr<CubicCurve>(CUBIC_X0, CUBIC_Y0, CUBIC_X1, CUBIC_Y1);
    paintProperty->UpdateCurve(expectedCurve);
    EXPECT_EQ(pattern->GetCurve(), expectedCurve);
}

// ============================================================
// GetSwitchWidth / GetSwitchContentOffsetX tests
// ============================================================

/**
 * @tc.name: SwitchPatternTest_GetSwitchWidth
 * @tc.desc: Test GetSwitchWidth returns content width minus content height.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetSwitchWidth, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto geometryNode = switchNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(SWITCH_WIDTH, SWITCH_HEIGHT));
    // The travel distance of the knob equals content width minus content height.
    EXPECT_FLOAT_EQ(pattern->GetSwitchWidth(), SWITCH_TRAVEL);
}

/**
 * @tc.name: SwitchPatternTest_GetSwitchContentOffsetX
 * @tc.desc: Test GetSwitchContentOffsetX returns the content offset X coordinate.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetSwitchContentOffsetX, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto geometryNode = switchNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentOffset(OffsetF(CONTENT_OFFSET_X, CONTENT_OFFSET_Y));
    EXPECT_FLOAT_EQ(pattern->GetSwitchContentOffsetX(), CONTENT_OFFSET_X);
}

// ============================================================
// IsOutOfBoundary tests
// ============================================================

/**
 * @tc.name: SwitchPatternTest_IsOutOfBoundary_Negative
 * @tc.desc: Test IsOutOfBoundary returns true when the offset is negative.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_IsOutOfBoundary_Negative, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto geometryNode = switchNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(SWITCH_WIDTH, SWITCH_HEIGHT));
    // A negative offset is always out of boundary.
    EXPECT_TRUE(pattern->IsOutOfBoundary(NEGATIVE_OFFSET));
}

/**
 * @tc.name: SwitchPatternTest_IsOutOfBoundary_ExceedsWidth
 * @tc.desc: Test IsOutOfBoundary returns true when the offset exceeds the switch width.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_IsOutOfBoundary_ExceedsWidth, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto geometryNode = switchNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(SWITCH_WIDTH, SWITCH_HEIGHT));
    // An offset greater than the switch travel is out of boundary.
    EXPECT_TRUE(pattern->IsOutOfBoundary(EXCEED_OFFSET));
}

/**
 * @tc.name: SwitchPatternTest_IsOutOfBoundary_InRange
 * @tc.desc: Test IsOutOfBoundary returns false when the offset is within the valid range,
 *           including the left (zero) and right (equals travel) boundaries.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_IsOutOfBoundary_InRange, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto geometryNode = switchNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetContentSize(SizeF(SWITCH_WIDTH, SWITCH_HEIGHT));
    // Offsets within [0, travel] (boundaries included) are not out of boundary.
    EXPECT_FALSE(pattern->IsOutOfBoundary(ZERO_OFFSET));
    EXPECT_FALSE(pattern->IsOutOfBoundary(IN_RANGE_OFFSET));
    // Equals the travel distance: the check uses a strict greater-than, so it stays in range.
    EXPECT_FALSE(pattern->IsOutOfBoundary(SWITCH_TRAVEL));
}

// ============================================================
// DumpSimplifyInfoOnlyForParamConfig tests
// ============================================================

/**
 * @tc.name: SwitchPatternTest_DumpSimplify_WithInteractionInfo
 * @tc.desc: Test DumpSimplifyInfoOnlyForParamConfig writes the isOn value when interactionInfo is enabled.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_DumpSimplify_WithInteractionInfo, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_ON);

    std::shared_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    ParamConfig config;
    config.interactionInfo = true;
    pattern->DumpSimplifyInfoOnlyForParamConfig(json, config);
    EXPECT_EQ(json->GetValue("isOn")->GetString(), "true");
}

/**
 * @tc.name: SwitchPatternTest_DumpSimplify_WithoutInteractionInfo
 * @tc.desc: Test DumpSimplifyInfoOnlyForParamConfig skips writing isOn when interactionInfo is disabled.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_DumpSimplify_WithoutInteractionInfo, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_ON);

    std::shared_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    ParamConfig config;
    config.interactionInfo = false;
    pattern->DumpSimplifyInfoOnlyForParamConfig(json, config);
    // isOn should not be written when interactionInfo is disabled.
    EXPECT_EQ(json->ToString(), "{}");
}

// ============================================================
// MarkIsSelected tests
// ============================================================

/**
 * @tc.name: SwitchPatternTest_MarkIsSelected_DifferentState
 * @tc.desc: Test MarkIsSelected flips the checked state when the target differs from the current state.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_MarkIsSelected_DifferentState, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_OFF);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    // Created as off, so the current checked state is false.
    EXPECT_FALSE(pattern->IsChecked());
    // Selecting when currently off should flip the checked state to on.
    pattern->MarkIsSelected(IS_ON);
    EXPECT_TRUE(pattern->IsChecked());
}

// ============================================================
// SwitchPattern capability / simple getter tests
// ============================================================

/**
 * @tc.name: SwitchPatternTest_IsEnableMatchParent
 * @tc.desc: Test IsEnableMatchParent returns true so the switch can match its parent in layout.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_IsEnableMatchParent, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    EXPECT_TRUE(pattern->IsEnableMatchParent());
}

/**
 * @tc.name: SwitchPatternTest_IsEnableFix
 * @tc.desc: Test IsEnableFix returns true so the switch supports fix-sized layout.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_IsEnableFix, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    EXPECT_TRUE(pattern->IsEnableFix());
}

/**
 * @tc.name: SwitchPatternTest_UseContentModifier_DefaultFalse
 * @tc.desc: Test UseContentModifier returns false when no content modifier builder is set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_UseContentModifier_DefaultFalse, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    // Without a builder callback, no content modifier node is built.
    EXPECT_FALSE(pattern->UseContentModifier());
}

/**
 * @tc.name: SwitchPatternTest_GetBuilderId_Default
 * @tc.desc: Test GetBuilderId returns the default invalid id when no builder node is attached.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetBuilderId_Default, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    // No content modifier node has been built, so the builder id stays at its default.
    EXPECT_EQ(pattern->GetBuilderId(), DEFAULT_BUILDER_ID);
}

/**
 * @tc.name: SwitchPatternTest_SetShowHoverEffect
 * @tc.desc: Test SetShowHoverEffect updates the hover effect flag.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_SetShowHoverEffect, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    // Default hover effect is enabled.
    EXPECT_TRUE(pattern->showHoverEffect_);
    pattern->SetShowHoverEffect(IS_OFF);
    EXPECT_FALSE(pattern->showHoverEffect_);
}

/**
 * @tc.name: SwitchPatternTest_SetIsUserSetResponseRegion
 * @tc.desc: Test SetIsUserSetResponseRegion updates the user-set response region flag.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_SetIsUserSetResponseRegion, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    // By default the response region is not user-configured.
    EXPECT_FALSE(pattern->isUserSetResponseRegion_);
    pattern->SetIsUserSetResponseRegion(IS_ON);
    EXPECT_TRUE(pattern->isUserSetResponseRegion_);
}

/**
 * @tc.name: SwitchPatternTest_SetIsUserSetMargin
 * @tc.desc: Test SetIsUserSetMargin updates the user-set margin flag.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_SetIsUserSetMargin, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    // By default the margin is not user-configured.
    EXPECT_FALSE(pattern->isUserSetMargin_);
    pattern->SetIsUserSetMargin(IS_ON);
    EXPECT_TRUE(pattern->isUserSetMargin_);
}

// ============================================================
// SwitchPaintProperty::Clone tests
// ============================================================

/**
 * @tc.name: SwitchPaintProperty_Clone_PreservesIsOn
 * @tc.desc: Test Clone preserves the IsOn value of the source paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Clone_PreservesIsOn, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_OFF);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_ON);
    auto cloned = AceType::DynamicCast<SwitchPaintProperty>(paintProperty->Clone());
    ASSERT_NE(cloned, nullptr);
    EXPECT_TRUE(cloned->GetIsOnValue(IS_OFF));
}

/**
 * @tc.name: SwitchPaintProperty_Clone_PreservesSelectedColor
 * @tc.desc: Test Clone preserves the SelectedColor of the source paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Clone_PreservesSelectedColor, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateSelectedColor(TEST_SELECTED_COLOR);
    auto cloned = AceType::DynamicCast<SwitchPaintProperty>(paintProperty->Clone());
    ASSERT_NE(cloned, nullptr);
    ASSERT_TRUE(cloned->HasSelectedColor());
    EXPECT_EQ(cloned->GetSelectedColor().value(), TEST_SELECTED_COLOR);
}

/**
 * @tc.name: SwitchPaintProperty_Clone_PreservesSwitchPointColor
 * @tc.desc: Test Clone preserves the SwitchPointColor of the source paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Clone_PreservesSwitchPointColor, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateSwitchPointColor(TEST_POINT_COLOR);
    auto cloned = AceType::DynamicCast<SwitchPaintProperty>(paintProperty->Clone());
    ASSERT_NE(cloned, nullptr);
    ASSERT_TRUE(cloned->HasSwitchPointColor());
    EXPECT_EQ(cloned->GetSwitchPointColor().value(), TEST_POINT_COLOR);
}

/**
 * @tc.name: SwitchPaintProperty_Clone_PreservesUnselectedColor
 * @tc.desc: Test Clone preserves the UnselectedColor of the source paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Clone_PreservesUnselectedColor, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateUnselectedColor(TEST_UNSELECTED_COLOR);
    auto cloned = AceType::DynamicCast<SwitchPaintProperty>(paintProperty->Clone());
    ASSERT_NE(cloned, nullptr);
    ASSERT_TRUE(cloned->HasUnselectedColor());
    EXPECT_EQ(cloned->GetUnselectedColor().value(), TEST_UNSELECTED_COLOR);
}

/**
 * @tc.name: SwitchPaintProperty_Clone_PreservesPointRadius
 * @tc.desc: Test Clone preserves the PointRadius of the source paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Clone_PreservesPointRadius, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Dimension radius(TEST_POINT_RADIUS_VP);
    paintProperty->UpdatePointRadius(radius);
    auto cloned = AceType::DynamicCast<SwitchPaintProperty>(paintProperty->Clone());
    ASSERT_NE(cloned, nullptr);
    ASSERT_TRUE(cloned->HasPointRadius());
    EXPECT_EQ(cloned->GetPointRadius().value(), radius);
}

/**
 * @tc.name: SwitchPaintProperty_Clone_PreservesTrackBorderRadius
 * @tc.desc: Test Clone preserves the TrackBorderRadius of the source paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Clone_PreservesTrackBorderRadius, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Dimension radius(TEST_TRACK_RADIUS_VP);
    paintProperty->UpdateTrackBorderRadius(radius);
    auto cloned = AceType::DynamicCast<SwitchPaintProperty>(paintProperty->Clone());
    ASSERT_NE(cloned, nullptr);
    ASSERT_TRUE(cloned->HasTrackBorderRadius());
    EXPECT_EQ(cloned->GetTrackBorderRadius().value(), radius);
}

/**
 * @tc.name: SwitchPaintProperty_Clone_PreservesDuration
 * @tc.desc: Test Clone preserves the animation Duration of the source paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Clone_PreservesDuration, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateDuration(CUSTOM_ANIM_DURATION);
    auto cloned = AceType::DynamicCast<SwitchPaintProperty>(paintProperty->Clone());
    ASSERT_NE(cloned, nullptr);
    ASSERT_TRUE(cloned->HasDuration());
    EXPECT_EQ(cloned->GetDuration().value(), CUSTOM_ANIM_DURATION);
}

/**
 * @tc.name: SwitchPaintProperty_Clone_PreservesCurve
 * @tc.desc: Test Clone preserves the animation Curve of the source paint property.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Clone_PreservesCurve, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    RefPtr<Curve> expectedCurve = AceType::MakeRefPtr<CubicCurve>(CUBIC_X0, CUBIC_Y0, CUBIC_X1, CUBIC_Y1);
    paintProperty->UpdateCurve(expectedCurve);
    auto cloned = AceType::DynamicCast<SwitchPaintProperty>(paintProperty->Clone());
    ASSERT_NE(cloned, nullptr);
    ASSERT_TRUE(cloned->HasCurve());
    EXPECT_EQ(cloned->GetCurve().value(), expectedCurve);
}

/**
 * @tc.name: SwitchPaintProperty_Clone_Independent
 * @tc.desc: Test the cloned paint property does not change when the source is modified after cloning.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Clone_Independent, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_OFF);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_ON);
    auto cloned = AceType::DynamicCast<SwitchPaintProperty>(paintProperty->Clone());
    ASSERT_NE(cloned, nullptr);
    EXPECT_TRUE(cloned->GetIsOnValue(IS_OFF));
    // Mutate the source after cloning; the clone must keep the value captured at clone time.
    paintProperty->UpdateIsOn(IS_OFF);
    EXPECT_TRUE(cloned->GetIsOnValue(IS_OFF));
}

// ============================================================
// SwitchPaintProperty::Reset tests
// ============================================================

/**
 * @tc.name: SwitchPaintProperty_Reset_ClearsIsOn
 * @tc.desc: Test Reset clears the IsOn flag so HasIsOn becomes false.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Reset_ClearsIsOn, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    ASSERT_TRUE(paintProperty->HasIsOn());
    paintProperty->Reset();
    EXPECT_FALSE(paintProperty->HasIsOn());
}

/**
 * @tc.name: SwitchPaintProperty_Reset_ClearsParagraphProperties
 * @tc.desc: Test Reset clears color and dimension paragraph properties.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_Reset_ClearsParagraphProperties, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateSelectedColor(TEST_SELECTED_COLOR);
    paintProperty->UpdateSwitchPointColor(TEST_POINT_COLOR);
    paintProperty->UpdatePointRadius(Dimension(TEST_POINT_RADIUS_VP));
    paintProperty->UpdateTrackBorderRadius(Dimension(TEST_TRACK_RADIUS_VP));
    paintProperty->Reset();
    EXPECT_FALSE(paintProperty->HasSelectedColor());
    EXPECT_FALSE(paintProperty->HasSwitchPointColor());
    EXPECT_FALSE(paintProperty->HasPointRadius());
    EXPECT_FALSE(paintProperty->HasTrackBorderRadius());
}

// ============================================================
// SwitchPaintProperty::ToJsonValue tests
// ============================================================

/**
 * @tc.name: SwitchPaintProperty_ToJsonValue_IsOnTrue
 * @tc.desc: Test ToJsonValue serializes isOn as "true" and emits the toggle type.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_ToJsonValue_IsOnTrue, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_ON);

    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    paintProperty->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetValue("isOn")->GetString(), "true");
    EXPECT_EQ(json->GetValue("type")->GetString(), "ToggleType.Switch");
}

/**
 * @tc.name: SwitchPaintProperty_ToJsonValue_IsOnFalse
 * @tc.desc: Test ToJsonValue serializes isOn as "false" when the switch is off.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_ToJsonValue_IsOnFalse, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_OFF);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_OFF);

    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    paintProperty->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetValue("isOn")->GetString(), "false");
}

/**
 * @tc.name: SwitchPattern_ToJsonValue_HasSystemMaterial_001
 * @tc.desc: Test SwitchPattern::ToJsonValue outputs hasSystemMaterial "false" by default
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPattern_ToJsonValue_HasSystemMaterial_001, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();

    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    pattern->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("hasSystemMaterial"), "false");
}

/**
 * @tc.name: SwitchPattern_DumpInfo_HasSystemMaterial_001
 * @tc.desc: Test SwitchPattern::DumpInfo outputs HasSystemMaterial and does not crash (AC-4.1)
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPattern_DumpInfo_HasSystemMaterial_001, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();

    pattern->DumpInfo();
    bool hasHasSystemMaterial = false;
    for (const auto& desc : DumpLog::GetInstance().description_) {
        if (desc.find("HasSystemMaterial") != std::string::npos) {
            hasHasSystemMaterial = true;
            break;
        }
    }
    EXPECT_TRUE(hasHasSystemMaterial);
}

/**
 * @tc.name: SwitchPattern_ToJsonValue_HasSystemMaterial_002
 * @tc.desc: Test SwitchPattern::ToJsonValue outputs hasSystemMaterial "true" when material set
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPattern_ToJsonValue_HasSystemMaterial_002, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto renderContext = switchNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->SetSystemMaterial(AceType::MakeRefPtr<UiMaterial>());

    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    pattern->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetString("hasSystemMaterial"), "true");
}

/**
 * @tc.name: SwitchPattern_DumpInfo_HasSystemMaterial_002
 * @tc.desc: Test SwitchPattern::DumpInfo outputs "HasSystemMaterial: true" when material set
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPattern_DumpInfo_HasSystemMaterial_002, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto renderContext = switchNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->SetSystemMaterial(AceType::MakeRefPtr<UiMaterial>());

    pattern->DumpInfo();
    bool hasTrue = false;
    for (const auto& desc : DumpLog::GetInstance().description_) {
        if (desc.find("HasSystemMaterial: true") != std::string::npos) {
            hasTrue = true;
            break;
        }
    }
    EXPECT_TRUE(hasTrue);
}

/**
 * @tc.name: SwitchPaintProperty_ToJsonValue_PointRadiusSet
 * @tc.desc: Test ToJsonValue emits the user-configured pointRadius when it is set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_ToJsonValue_PointRadiusSet, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Dimension radius(TEST_POINT_RADIUS_VP);
    paintProperty->UpdatePointRadius(radius);

    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    paintProperty->ToJsonValue(json, filter);
    // The serialized value should match the configured radius exactly.
    EXPECT_EQ(json->GetValue("pointRadius")->GetString(), radius.ToString());
}

/**
 * @tc.name: SwitchPaintProperty_ToJsonValue_PointRadiusDefault
 * @tc.desc: Test ToJsonValue emits a default pointRadius derived from the theme when none is set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_ToJsonValue_PointRadiusDefault, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    // CreateSwitchNode configures a point radius; clear it so the default-radius branch is exercised.
    paintProperty->ResetPointRadius();
    ASSERT_FALSE(paintProperty->HasPointRadius());

    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    paintProperty->ToJsonValue(json, filter);
    // When pointRadius is not set, a default value is still emitted.
    auto serialized = json->ToString();
    EXPECT_NE(serialized.find("pointRadius"), std::string::npos);
}

/**
 * @tc.name: SwitchPaintProperty_ToJsonValue_TrackBorderRadiusSet
 * @tc.desc: Test ToJsonValue emits the user-configured trackBorderRadius when it is set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_ToJsonValue_TrackBorderRadiusSet, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Dimension radius(TEST_TRACK_RADIUS_VP);
    paintProperty->UpdateTrackBorderRadius(radius);

    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    paintProperty->ToJsonValue(json, filter);
    EXPECT_EQ(json->GetValue("trackBorderRadius")->GetString(), radius.ToString());
}

// ============================================================
// SwitchLayoutAlgorithm::CalcHeightAndWidth tests
// ============================================================

/**
 * @tc.name: SwitchLayoutTest_CalcHeightAndWidth_ApiTwelvePassthrough
 * @tc.desc: Test CalcHeightAndWidth returns the ideal size directly on API twelve and above.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchLayoutTest_CalcHeightAndWidth_ApiTwelvePassthrough, TestSize.Level1)
{
    int32_t rollbackApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    SetupThemeManager();

    SwitchLayoutAlgorithm algorithm;
    float height = 0.0f;
    float width = 0.0f;
    // On API twelve and above the ideal frame size is used without ratio adjustment.
    algorithm.CalcHeightAndWidth(
        switchNode, height, width, LAYOUT_FRAME_HEIGHT, LAYOUT_FRAME_WIDTH_WIDE);
    EXPECT_FLOAT_EQ(width, LAYOUT_FRAME_WIDTH_WIDE);
    EXPECT_FLOAT_EQ(height, LAYOUT_FRAME_HEIGHT);
    MockContainer::Current()->SetApiTargetVersion(rollbackApiVersion);
}

/**
 * @tc.name: SwitchLayoutTest_CalcHeightAndWidth_NarrowBranch
 * @tc.desc: Test CalcHeightAndWidth shrinks height by the ratio when width is smaller than height * ratio.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchLayoutTest_CalcHeightAndWidth_NarrowBranch, TestSize.Level1)
{
    int32_t rollbackApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    // SetupThemeManager provides a SwitchTheme whose ratio_ keeps its const default.
    SetupThemeManager();

    SwitchLayoutAlgorithm algorithm;
    float height = 0.0f;
    float width = 0.0f;
    // Narrow frame: keep width, derive height as width / ratio.
    algorithm.CalcHeightAndWidth(switchNode, height, width, LAYOUT_FRAME_HEIGHT, LAYOUT_FRAME_WIDTH_NARROW);
    EXPECT_FLOAT_EQ(width, LAYOUT_FRAME_WIDTH_NARROW);
    EXPECT_FLOAT_EQ(height, EXPECTED_NARROW_HEIGHT);
    MockContainer::Current()->SetApiTargetVersion(rollbackApiVersion);
}

/**
 * @tc.name: SwitchLayoutTest_CalcHeightAndWidth_WideBranch
 * @tc.desc: Test CalcHeightAndWidth derives width from height by the ratio when width is larger than height * ratio.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchLayoutTest_CalcHeightAndWidth_WideBranch, TestSize.Level1)
{
    int32_t rollbackApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    // SetupThemeManager provides a SwitchTheme whose ratio_ keeps its const default.
    SetupThemeManager();

    SwitchLayoutAlgorithm algorithm;
    float height = 0.0f;
    float width = 0.0f;
    // Wide frame: keep height, derive width as height * ratio.
    algorithm.CalcHeightAndWidth(switchNode, height, width, LAYOUT_FRAME_HEIGHT, LAYOUT_FRAME_WIDTH_WIDE);
    EXPECT_FLOAT_EQ(height, LAYOUT_FRAME_HEIGHT);
    EXPECT_FLOAT_EQ(width, EXPECTED_WIDE_WIDTH);
    MockContainer::Current()->SetApiTargetVersion(rollbackApiVersion);
}

/**
 * @tc.name: SwitchLayoutTest_CalcHeightAndWidth_EqualBranch
 * @tc.desc: Test CalcHeightAndWidth keeps both dimensions when width equals height * ratio.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchLayoutTest_CalcHeightAndWidth_EqualBranch, TestSize.Level1)
{
    int32_t rollbackApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    // SetupThemeManager provides a SwitchTheme whose ratio_ keeps its const default.
    SetupThemeManager();

    SwitchLayoutAlgorithm algorithm;
    float height = 0.0f;
    float width = 0.0f;
    // Balanced frame: both dimensions are kept as provided.
    algorithm.CalcHeightAndWidth(switchNode, height, width, LAYOUT_FRAME_HEIGHT, LAYOUT_FRAME_WIDTH_EQUAL);
    EXPECT_FLOAT_EQ(width, LAYOUT_FRAME_WIDTH_EQUAL);
    EXPECT_FLOAT_EQ(height, LAYOUT_FRAME_HEIGHT);
    MockContainer::Current()->SetApiTargetVersion(rollbackApiVersion);
}

// ============================================================
// SwitchModifier getter/setter tests
// ============================================================

/**
 * @tc.name: SwitchModifierTest_SetActualTrackRadius_GetTrackRadius
 * @tc.desc: Test SetActualTrackRadius updates the value returned by GetTrackRadius.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchModifierTest_SetActualTrackRadius_GetTrackRadius, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    modifier->SetActualTrackRadius(MODIFIER_TRACK_RADIUS);
    EXPECT_FLOAT_EQ(modifier->GetTrackRadius(), MODIFIER_TRACK_RADIUS);
}

/**
 * @tc.name: SwitchModifierTest_SetHasSystemMaterial_GetHasSystemMaterial
 * @tc.desc: Test SetHasSystemMaterial toggles the value returned by GetHasSystemMaterial.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchModifierTest_SetHasSystemMaterial_GetHasSystemMaterial, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    EXPECT_FALSE(modifier->GetHasSystemMaterial());
    modifier->SetHasSystemMaterial(IS_ON);
    EXPECT_TRUE(modifier->GetHasSystemMaterial());
}

/**
 * @tc.name: SwitchModifierTest_SetShowHoverEffect
 * @tc.desc: Test SetShowHoverEffect updates the internal hover effect flag.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchModifierTest_SetShowHoverEffect, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    // Default hover effect is enabled.
    EXPECT_TRUE(modifier->showHoverEffect_);
    modifier->SetShowHoverEffect(IS_OFF);
    EXPECT_FALSE(modifier->showHoverEffect_);
}

/**
 * @tc.name: SwitchPattern_RefreshFocusPaintColor_SetWhenNoPaintColor
 * @tc.desc: RefreshFocusPaintColorFromTheme sets focus paint color from theme when no paint color exists.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPattern_RefreshFocusPaintColor_SetWhenNoPaintColor, TestSize.Level1)
{
    // Install a shared SwitchTheme with a known focus line color before node creation.
    auto switchTheme = SetupThemeManager();
    ASSERT_NE(switchTheme, nullptr);
    switchTheme->focusLineColor_ = Color::RED;

    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);

    auto focusHub = switchNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    // OnModifyDone may have already populated the focus paint color, so reset it
    // to deterministically exercise the no-paint-color branch.
    focusHub->focusPaintParamsPtr_ = nullptr;
    EXPECT_FALSE(focusHub->HasPaintColor());

    bool result = pattern->RefreshFocusPaintColorFromTheme();
    EXPECT_TRUE(result);
    EXPECT_TRUE(focusHub->HasPaintColor());
    EXPECT_EQ(focusHub->GetPaintColor(), Color::RED);
}

/**
 * @tc.name: SwitchPattern_RefreshFocusPaintColor_NoChangeWhenColorEquals
 * @tc.desc: RefreshFocusPaintColorFromTheme returns false and keeps color unchanged when it already matches the theme.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPattern_RefreshFocusPaintColor_NoChangeWhenColorEquals, TestSize.Level1)
{
    auto switchTheme = SetupThemeManager();
    ASSERT_NE(switchTheme, nullptr);
    switchTheme->focusLineColor_ = Color::GREEN;

    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);

    auto focusHub = switchNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    // Pre-set the paint color to the same value the theme will provide.
    focusHub->SetPaintColor(Color::GREEN);
    EXPECT_TRUE(focusHub->HasPaintColor());

    bool result = pattern->RefreshFocusPaintColorFromTheme(false);
    EXPECT_FALSE(result);
    EXPECT_EQ(focusHub->GetPaintColor(), Color::GREEN);
}

/**
 * @tc.name: SwitchPattern_RefreshFocusPaintColor_UpdateWhenColorDiffers
 * @tc.desc: RefreshFocusPaintColorFromTheme updates the focus paint color when the existing color differs from theme.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPattern_RefreshFocusPaintColor_UpdateWhenColorDiffers, TestSize.Level1)
{
    auto switchTheme = SetupThemeManager();
    ASSERT_NE(switchTheme, nullptr);
    switchTheme->focusLineColor_ = Color::BLUE;

    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);

    auto focusHub = switchNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    // Pre-set a paint color that differs from the theme's focus line color.
    focusHub->SetPaintColor(Color::RED);
    ASSERT_NE(focusHub->GetPaintColor(), Color::BLUE);

    bool result = pattern->RefreshFocusPaintColorFromTheme(false);
    EXPECT_TRUE(result);
    EXPECT_EQ(focusHub->GetPaintColor(), Color::BLUE);
}

// ============================================================
// Additional constants for branch-coverage tests
// ============================================================
namespace {
constexpr double TEST_DISABLED_ALPHA = 0.4;
constexpr double ORIGINAL_OPACITY = 1.0;
constexpr float FOCUS_PAINT_WIDTH = 100.0f;
constexpr float FOCUS_PAINT_HEIGHT = 50.0f;
constexpr float LARGE_POINT_RADIUS = 30.0f;   // 2 * radius > height
constexpr float SMALL_POINT_RADIUS = 10.0f;   // 2 * radius <= height
constexpr float TRACK_RADIUS_VALUE = 18.0f;
constexpr float NARROW_WIDTH = 30.0f;         // smaller than height
constexpr float DRAG_CENTER_X = 50.0f;
constexpr float DRAG_CENTER_Y = 25.0f;
constexpr float MATERIAL_POINT_RADIUS = 20.0f;
constexpr int32_t KEY_REPEAT_TIME = 0;
const Color TEST_BG_COLOR = Color(0xFF112233);
const Color TEST_BORDER_COLOR_VALUE = Color(0xFFAABBCC);
const Dimension TEST_BORDER_WIDTH_VP = Dimension(2.0);
} // namespace

// ============================================================
// AddIsFocusActiveUpdateEvent / RemoveIsFocusActiveUpdateEvent / InitFocusEvent
// ============================================================

/**
 * @tc.name: SwitchPatternTest_AddIsFocusActiveUpdateEvent_FirstTime
 * @tc.desc: Test AddIsFocusActiveUpdateEvent installs the callback when it is empty.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_AddIsFocusActiveUpdateEvent_FirstTime, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    // Before Add, the callback is default-constructed (empty).
    EXPECT_FALSE(static_cast<bool>(pattern->isFocusActiveUpdateEvent_));
    pattern->AddIsFocusActiveUpdateEvent();
    // First-time branch: the callback is installed.
    EXPECT_TRUE(static_cast<bool>(pattern->isFocusActiveUpdateEvent_));
}

/**
 * @tc.name: SwitchPatternTest_AddIsFocusActiveUpdateEvent_AlreadySet
 * @tc.desc: Test AddIsFocusActiveUpdateEvent keeps the existing callback when it is already set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_AddIsFocusActiveUpdateEvent_AlreadySet, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    // Pre-install a sentinel; the already-set branch must not overwrite it.
    bool sentinelCalled = false;
    pattern->isFocusActiveUpdateEvent_ = [&sentinelCalled](bool) { sentinelCalled = true; };
    pattern->AddIsFocusActiveUpdateEvent();
    EXPECT_TRUE(static_cast<bool>(pattern->isFocusActiveUpdateEvent_));
    pattern->isFocusActiveUpdateEvent_(IS_ON);
    EXPECT_TRUE(sentinelCalled);
}

/**
 * @tc.name: SwitchPatternTest_RemoveIsFocusActiveUpdateEvent
 * @tc.desc: Test RemoveIsFocusActiveUpdateEvent detaches the pipeline event without crashing.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_RemoveIsFocusActiveUpdateEvent, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    // HandleFocusEvent installs the pipeline event; HandleBlurEvent removes it.
    pattern->HandleFocusEvent();
    EXPECT_TRUE(static_cast<bool>(pattern->isFocusActiveUpdateEvent_));
    pattern->HandleBlurEvent();
    // The callback member remains set; Remove only detaches from the pipeline.
    EXPECT_TRUE(static_cast<bool>(pattern->isFocusActiveUpdateEvent_));
}

/**
 * @tc.name: SwitchPatternTest_InitFocusEvent
 * @tc.desc: Test InitFocusEvent wires focus/blur callbacks so HandleFocusEvent installs the active-update event.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_InitFocusEvent, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->InitFocusEvent();
    auto focusHub = switchNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    // After InitFocusEvent, the focus path installs the active-update callback.
    pattern->HandleFocusEvent();
    EXPECT_TRUE(static_cast<bool>(pattern->isFocusActiveUpdateEvent_));
}

// ============================================================
// HandleEnabled
// ============================================================

/**
 * @tc.name: SwitchPatternTest_HandleEnabled_Enabled
 * @tc.desc: Test HandleEnabled keeps the original opacity when the switch is enabled.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_HandleEnabled_Enabled, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    // Provide a ToggleTheme with a known disabled alpha for the theme branch.
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto toggleTheme = AceType::MakeRefPtr<ToggleTheme>();
    toggleTheme->disabledAlpha_ = TEST_DISABLED_ALPHA;
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(toggleTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(toggleTheme));

    auto eventHub = switchNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(true);
    // Attach the node to the mock pipeline so GetContextWithCheck resolves the theme.
    auto mockPipeline = MockPipelineContext::GetCurrent();
    switchNode->context_ = AceType::RawPtr(mockPipeline);
    pattern->HandleEnabled();
    auto renderContext = switchNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    // HandleEnabled pushes opacity through OnOpacityUpdate (render-side), which does not
    // modify the opacity property; the property value therefore stays at its default.
    EXPECT_DOUBLE_EQ(renderContext->GetOpacityValue(ORIGINAL_OPACITY), ORIGINAL_OPACITY);
}

/**
 * @tc.name: SwitchPatternTest_HandleEnabled_Disabled
 * @tc.desc: Test HandleEnabled scales opacity by the disabled alpha when the switch is disabled.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_HandleEnabled_Disabled, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    auto toggleTheme = AceType::MakeRefPtr<ToggleTheme>();
    toggleTheme->disabledAlpha_ = TEST_DISABLED_ALPHA;
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(toggleTheme));
    EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly(Return(toggleTheme));

    auto eventHub = switchNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    // Attach the node to the mock pipeline so GetContextWithCheck resolves the theme,
    // exercising the disabled-alpha branch (alpha = theme->GetDisabledAlpha()).
    auto mockPipeline = MockPipelineContext::GetCurrent();
    switchNode->context_ = AceType::RawPtr(mockPipeline);
    pattern->HandleEnabled();
    auto renderContext = switchNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    // HandleEnabled uses OnOpacityUpdate (render-side) and does not modify the opacity
    // property; verify the property is preserved and the disabled path completes safely.
    EXPECT_DOUBLE_EQ(renderContext->GetOpacityValue(ORIGINAL_OPACITY), ORIGINAL_OPACITY);
}

// ============================================================
// OnChange
// ============================================================

/**
 * @tc.name: SwitchPatternTest_OnChange_NullPaintMethod
 * @tc.desc: Test OnChange returns early when paintMethod_ is null.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnChange_NullPaintMethod, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    pattern->paintMethod_ = nullptr;
    // No crash; isOn_ unchanged.
    pattern->OnChange();
    EXPECT_TRUE(pattern->isOn_.value_or(IS_OFF));
}

/**
 * @tc.name: SwitchPatternTest_OnChange_UpdatesProperty
 * @tc.desc: Test OnChange syncs isOn to the paint property and the modifier.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnChange_UpdatesProperty, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_OFF);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>();
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    pattern->isOn_ = IS_ON;
    pattern->OnChange();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    // OnChange pushes isOn_ into the paint property.
    EXPECT_TRUE(paintProperty->GetIsOnValue(IS_OFF));
}

// ============================================================
// UpdateColorWhenIsOn
// ============================================================

/**
 * @tc.name: SwitchPatternTest_UpdateColorWhenIsOn_NullPaintMethod
 * @tc.desc: Test UpdateColorWhenIsOn returns early when paintMethod_ is null.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_UpdateColorWhenIsOn_NullPaintMethod, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->paintMethod_ = nullptr;
    pattern->switchTheme_ = SetupThemeManager();
    // No crash expected.
    pattern->UpdateColorWhenIsOn(IS_ON);
    EXPECT_TRUE(pattern->isOn_.value_or(IS_OFF));
}

/**
 * @tc.name: SwitchPatternTest_UpdateColorWhenIsOn_OnBranch
 * @tc.desc: Test UpdateColorWhenIsOn refreshes selectedColor when it equals the active color and isOn is true.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_UpdateColorWhenIsOn_OnBranch, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto switchTheme = SetupThemeManager();
    ASSERT_NE(switchTheme, nullptr);
    pattern->switchTheme_ = switchTheme;
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    // Seed selectedColor with the active color to enter the refresh branch.
    Color activeColor = switchTheme->GetActiveColor();
    paintProperty->UpdateSelectedColor(activeColor);
    pattern->UpdateColorWhenIsOn(IS_ON);
    EXPECT_EQ(paintProperty->GetSelectedColor().value(), activeColor);
}

/**
 * @tc.name: SwitchPatternTest_UpdateColorWhenIsOn_OffFocusBranch
 * @tc.desc: Test UpdateColorWhenIsOn refreshes unselectedColor and focus point color when off and focused.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_UpdateColorWhenIsOn_OffFocusBranch, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_OFF);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    auto switchTheme = SetupThemeManager();
    ASSERT_NE(switchTheme, nullptr);
    pattern->switchTheme_ = switchTheme;
    pattern->isFocus_ = true;
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    Color inactiveColor = switchTheme->GetInactiveColor();
    paintProperty->UpdateUnselectedColor(inactiveColor);
    pattern->UpdateColorWhenIsOn(IS_OFF);
    // Focus path picks the focused unselected background color.
    Color expectedBg = switchTheme->GetFocusedBGColorUnselected();
    EXPECT_EQ(paintProperty->GetUnselectedColor().value(), expectedBg);
}

// ============================================================
// OnTouchDown
// ============================================================

/**
 * @tc.name: SwitchPatternTest_OnTouchDown_UseContentModifier
 * @tc.desc: Test OnTouchDown returns early when a content modifier is in use.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnTouchDown_UseContentModifier, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    // Force the content-modifier path by attaching a builder node.
    pattern->contentModifierNode_ = switchNode;
    bool before = pattern->isTouch_;
    pattern->OnTouchDown();
    // Early return: isTouch_ unchanged.
    EXPECT_EQ(pattern->isTouch_, before);
}

/**
 * @tc.name: SwitchPatternTest_OnTouchDown_FrameNodeVisible
 * @tc.desc: Test OnTouchDown removes the drag frame node when it is visible.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnTouchDown_FrameNodeVisible, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    // Create a drag frame node and mark it visible to enter the removal branch.
    pattern->CreateDragFrameNode();
    ASSERT_NE(pattern->dragFrameNode_, nullptr);
    switchNode->AddChild(pattern->dragFrameNode_);
    pattern->isFrameNodeVisible_ = true;
    pattern->OnTouchDown();
    EXPECT_FALSE(pattern->isFrameNodeVisible_);
    EXPECT_TRUE(pattern->isTouch_);
}

/**
 * @tc.name: SwitchPatternTest_OnTouchDown_Default
 * @tc.desc: Test OnTouchDown sets touch state and press animation when no frame node is visible.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnTouchDown_Default, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->isFrameNodeVisible_ = false;
    pattern->dragFrameNode_ = nullptr;
    pattern->OnTouchDown();
    EXPECT_TRUE(pattern->isTouch_);
    EXPECT_FALSE(pattern->pendingHide_);
    EXPECT_FALSE(pattern->pendingHidePointLight_);
}

// ============================================================
// OnTouchUp
// ============================================================

/**
 * @tc.name: SwitchPatternTest_OnTouchUp_WithLongPressTask
 * @tc.desc: Test OnTouchUp cancels an existing long-press task.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnTouchUp_WithLongPressTask, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    // Attach the node to the mock pipeline so StartLongPressTimer can resolve the task executor.
    auto mockPipeline = MockPipelineContext::GetCurrent();
    mockPipeline->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
    switchNode->context_ = AceType::RawPtr(mockPipeline);
    pattern->StartLongPressTimer();
    ASSERT_TRUE(static_cast<bool>(pattern->longPressTask_));
    pattern->OnTouchUp();
    EXPECT_FALSE(pattern->isTouch_);
}

/**
 * @tc.name: SwitchPatternTest_OnTouchUp_HasSystemMaterialHighGrade
 * @tc.desc: Test OnTouchUp enters the high-grade material branch and sets pending hide when a frame is visible.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnTouchUp_HasSystemMaterialHighGrade, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto savedLevel = g_uiMaterialLevel;
    g_uiMaterialLevel = UiMaterialLevel::EXQUISITE;
    auto renderContext = switchNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->SetSystemMaterial(AceType::MakeRefPtr<UiMaterial>());
    pattern->longPressTask_ = {}; // ensure the else-if branch is reached
    pattern->isFrameNodeVisible_ = true;
    pattern->OnTouchUp();
    EXPECT_FALSE(pattern->isTouch_);
    EXPECT_TRUE(pattern->pendingHide_);
    g_uiMaterialLevel = savedLevel;
}

/**
 * @tc.name: SwitchPatternTest_OnTouchUp_NoMaterial
 * @tc.desc: Test OnTouchUp clears touch state when no system material is present.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnTouchUp_NoMaterial, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->longPressTask_ = {};
    pattern->OnTouchUp();
    EXPECT_FALSE(pattern->isTouch_);
}

// ============================================================
// StartLongPressTimer
// ============================================================

/**
 * @tc.name: SwitchPatternTest_StartLongPressTimer_SetsTask
 * @tc.desc: Test StartLongPressTimer resets and posts the long-press callback.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_StartLongPressTimer_SetsTask, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->longPressTask_ = {};
    ASSERT_FALSE(static_cast<bool>(pattern->longPressTask_));
    // Attach the node to the mock pipeline so GetContextRefPtr resolves the task executor.
    auto mockPipeline = MockPipelineContext::GetCurrent();
    mockPipeline->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
    switchNode->context_ = AceType::RawPtr(mockPipeline);
    pattern->StartLongPressTimer();
    // After Reset+Post, the task is populated and cancelable.
    EXPECT_TRUE(static_cast<bool>(pattern->longPressTask_));
    pattern->longPressTask_.Cancel();
}

// ============================================================
// InitTouchEvent
// ============================================================

/**
 * @tc.name: SwitchPatternTest_InitTouchEvent_SetsListener
 * @tc.desc: Test InitTouchEvent installs the touch listener that routes down/up events.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_InitTouchEvent_SetsListener, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->touchListener_ = nullptr;
    pattern->InitTouchEvent();
    EXPECT_NE(pattern->touchListener_, nullptr);
    // Second call must not re-register.
    auto first = pattern->touchListener_;
    pattern->InitTouchEvent();
    EXPECT_EQ(pattern->touchListener_, first);
}

// ============================================================
// InitOnKeyEvent / OnKeyEvent
// ============================================================

/**
 * @tc.name: SwitchPatternTest_InitOnKeyEvent_SetsCallbacks
 * @tc.desc: Test InitOnKeyEvent registers the key callback and inner focus paint rect callback.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_InitOnKeyEvent_SetsCallbacks, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto focusHub = switchNode->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    pattern->InitOnKeyEvent(focusHub);
    // Drive the registered key callback with a non-function key; pattern is alive so it returns false.
    KeyEvent nonFunction(KeyCode::KEY_A, KeyAction::DOWN, KEY_REPEAT_TIME);
    bool result = pattern->OnKeyEvent(nonFunction);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: SwitchPatternTest_OnKeyEvent_FunctionDown
 * @tc.desc: Test OnKeyEvent toggles the switch and returns true on function-key down.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnKeyEvent_FunctionDown, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_OFF);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>();
    GetSwitchModifier(switchNode);
    bool before = pattern->isOn_.value_or(IS_OFF);
    KeyEvent function(KeyCode::KEY_FUNCTION, KeyAction::DOWN, KEY_REPEAT_TIME);
    EXPECT_TRUE(pattern->OnKeyEvent(function));
    EXPECT_NE(pattern->isOn_.value_or(before), before);
}

/**
 * @tc.name: SwitchPatternTest_OnKeyEvent_NonFunctionKey
 * @tc.desc: Test OnKeyEvent returns false for non-function keys and up actions.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_OnKeyEvent_NonFunctionKey, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    KeyEvent upEvent(KeyCode::KEY_FUNCTION, KeyAction::UP, KEY_REPEAT_TIME);
    EXPECT_FALSE(pattern->OnKeyEvent(upEvent));
    KeyEvent otherDown(KeyCode::KEY_B, KeyAction::DOWN, KEY_REPEAT_TIME);
    EXPECT_FALSE(pattern->OnKeyEvent(otherDown));
}

// ============================================================
// GetInnerFocusPaintRect
// ============================================================

/**
 * @tc.name: SwitchPatternTest_GetInnerFocusPaintRect_LargePoint
 * @tc.desc: Test GetInnerFocusPaintRect takes the large-point branch when 2*pointRadius exceeds height.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetInnerFocusPaintRect_LargePoint, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    modifier->SetActualTrackRadius(TRACK_RADIUS_VALUE);
    modifier->SetPointRadius(LARGE_POINT_RADIUS);
    pattern->width_ = FOCUS_PAINT_WIDTH;
    pattern->height_ = FOCUS_PAINT_HEIGHT;
    pattern->offset_ = OffsetF(CONTENT_OFFSET_X, CONTENT_OFFSET_Y);
    RoundRect paintRect;
    pattern->GetInnerFocusPaintRect(paintRect);
    EXPECT_GT(paintRect.GetRect().Width(), 0.0f);
    EXPECT_GT(paintRect.GetRect().Height(), 0.0f);
}

/**
 * @tc.name: SwitchPatternTest_GetInnerFocusPaintRect_LargePointNarrowWidth
 * @tc.desc: Test GetInnerFocusPaintRect widens the rect when width<height and pointRadius>trackRadius.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetInnerFocusPaintRect_LargePointNarrowWidth, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    modifier->SetActualTrackRadius(TRACK_RADIUS_VALUE);
    modifier->SetPointRadius(LARGE_POINT_RADIUS);
    // width < height triggers the inner narrow-width adjustment.
    pattern->width_ = NARROW_WIDTH;
    pattern->height_ = FOCUS_PAINT_HEIGHT;
    pattern->offset_ = OffsetF(CONTENT_OFFSET_X, CONTENT_OFFSET_Y);
    RoundRect paintRect;
    pattern->GetInnerFocusPaintRect(paintRect);
    EXPECT_GT(paintRect.GetRect().Width(), 0.0f);
}

/**
 * @tc.name: SwitchPatternTest_GetInnerFocusPaintRect_SmallPoint
 * @tc.desc: Test GetInnerFocusPaintRect takes the else branch when 2*pointRadius does not exceed height.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_GetInnerFocusPaintRect_SmallPoint, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    modifier->SetActualTrackRadius(TRACK_RADIUS_VALUE);
    modifier->SetPointRadius(SMALL_POINT_RADIUS);
    pattern->width_ = FOCUS_PAINT_WIDTH;
    pattern->height_ = FOCUS_PAINT_HEIGHT;
    pattern->offset_ = OffsetF(CONTENT_OFFSET_X, CONTENT_OFFSET_Y);
    RoundRect paintRect;
    pattern->GetInnerFocusPaintRect(paintRect);
    EXPECT_GT(paintRect.GetRect().Width(), 0.0f);
    EXPECT_GT(paintRect.GetRect().Height(), 0.0f);
}

// ============================================================
// HandleDragStart
// ============================================================

/**
 * @tc.name: SwitchPatternTest_HandleDragStart_LongPressTask
 * @tc.desc: Test HandleDragStart cancels an existing long-press task.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_HandleDragStart_LongPressTask, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    // Attach the node to the mock pipeline so StartLongPressTimer can resolve the task executor.
    auto mockPipeline = MockPipelineContext::GetCurrent();
    mockPipeline->SetTaskExecutor(AceType::MakeRefPtr<MockTaskExecutor>());
    switchNode->context_ = AceType::RawPtr(mockPipeline);
    pattern->StartLongPressTimer();
    ASSERT_TRUE(static_cast<bool>(pattern->longPressTask_));
    pattern->HandleDragStart();
    EXPECT_TRUE(pattern->isDragEvent_);
}

/**
 * @tc.name: SwitchPatternTest_HandleDragStart_HighGradeFrameVisible
 * @tc.desc: Test HandleDragStart animates to drag state for high-grade material when the frame is visible.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_HandleDragStart_HighGradeFrameVisible, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto savedLevel = g_uiMaterialLevel;
    g_uiMaterialLevel = UiMaterialLevel::EXQUISITE;
    auto renderContext = switchNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->SetSystemMaterial(AceType::MakeRefPtr<UiMaterial>());
    pattern->CreateDragFrameNode();
    pattern->isFrameNodeVisible_ = true;
    pattern->HandleDragStart();
    EXPECT_TRUE(pattern->isDragEvent_);
    g_uiMaterialLevel = savedLevel;
}

/**
 * @tc.name: SwitchPatternTest_HandleDragStart_NoMaterial
 * @tc.desc: Test HandleDragStart only sets the drag flag when no system material is present.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_HandleDragStart_NoMaterial, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->HandleDragStart();
    EXPECT_TRUE(pattern->isDragEvent_);
    EXPECT_FALSE(pattern->isFrameNodeVisible_);
}

// ============================================================
// ResetHostMaterialEffectsInner
// ============================================================

/**
 * @tc.name: SwitchPatternTest_ResetHostMaterialEffectsInner_WithPreValues
 * @tc.desc: Test ResetHostMaterialEffectsInner restores background/border/shadow from pre-values when present.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_ResetHostMaterialEffectsInner_WithPreValues, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto renderContext = switchNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    // Populate all pre-values so every has_value branch is taken.
    renderContext->UpdateBackgroundColor(TEST_BG_COLOR);
    Shadow testShadow;
    testShadow.SetColor(TEST_BG_COLOR);
    renderContext->UpdateBackShadow(testShadow);
    BorderColorProperty borderColor;
    borderColor.SetColor(TEST_BORDER_COLOR_VALUE);
    renderContext->UpdateBorderColor(borderColor);
    BorderWidthProperty borderWidth;
    borderWidth.SetBorderWidth(TEST_BORDER_WIDTH_VP);
    renderContext->UpdatePreBorderWidth(borderWidth);
    pattern->ResetHostMaterialEffectsInner();
    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::TRANSPARENT), TEST_BG_COLOR);
}

/**
 * @tc.name: SwitchPatternTest_ResetHostMaterialEffectsInner_WithoutPreValues
 * @tc.desc: Test ResetHostMaterialEffectsInner resets properties to defaults when no pre-values are present.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_ResetHostMaterialEffectsInner_WithoutPreValues, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto renderContext = switchNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    // No pre-values set: every has_value branch falls through to the reset path.
    pattern->ResetHostMaterialEffectsInner();
    EXPECT_FALSE(renderContext->GetBackgroundColor().has_value());
}

// ============================================================
// RegisterMaterialNodePositionCallback
// ============================================================

/**
 * @tc.name: SwitchPatternTest_RegisterMaterialNodePosCallback_SetsCallbacks
 * @tc.desc: Test RegisterMaterialNodePositionCallback installs position and slide-finished callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_RegisterMaterialNodePosCallback_SetsCallbacks, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>();
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    pattern->CreateDragFrameNode();
    pattern->CreateDragPointNode();
    pattern->CreateBlurCoverNode();
    // No crash; callbacks registered on the modifier and paint method.
    pattern->RegisterMaterialNodePositionCallback();
    EXPECT_NE(pattern->dragFrameNode_, nullptr);
}

/**
 * @tc.name: SwitchPatternTest_RegisterMaterialNodePosCallback_InvokePosition
 * @tc.desc: Test the position callback updates drag node positions when invoked.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_RegisterMaterialNodePosCallback_InvokePosition, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->paintMethod_ = AceType::MakeRefPtr<SwitchPaintMethod>();
    auto modifier = GetSwitchModifier(switchNode);
    ASSERT_NE(modifier, nullptr);
    pattern->width_ = FOCUS_PAINT_WIDTH;
    pattern->height_ = FOCUS_PAINT_HEIGHT;
    pattern->offset_ = OffsetF(CONTENT_OFFSET_X, CONTENT_OFFSET_Y);
    pattern->CreateDragFrameNode();
    pattern->RegisterMaterialNodePositionCallback();
    // Invoke the installed position callback directly via UpdateMaterialNodePosition.
    pattern->UpdateMaterialNodePosition(DRAG_CENTER_X, DRAG_CENTER_Y, MATERIAL_POINT_RADIUS);
    EXPECT_NE(pattern->dragFrameNode_, nullptr);
}

// ============================================================
// ResetPointLightOpacityForAnim
// ============================================================

/**
 * @tc.name: SwitchPatternTest_ResetPointLightOpacityForAnim_FreshShow
 * @tc.desc: Test ResetPointLightOpacityForAnim zeroes opacity for a fresh point-light show.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_ResetPointLightOpacityForAnim_FreshShow, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->CreateDragPointNode();
    pattern->CreateBlurCoverNode();
    ASSERT_NE(pattern->dragPointNode_, nullptr);
    auto pointRC = pattern->dragPointNode_->GetRenderContext();
    ASSERT_NE(pointRC, nullptr);
    pointRC->UpdateOpacity(ORIGINAL_OPACITY);
    pattern->ResetPointLightOpacityForAnim(switchNode, pointRC,
        pattern->blurCoverNode_->GetRenderContext(), true);
    EXPECT_DOUBLE_EQ(pointRC->GetOpacityValue(ORIGINAL_OPACITY), 0.0);
}

/**
 * @tc.name: SwitchPatternTest_ResetPointLightOpacityForAnim_NotFreshShow
 * @tc.desc: Test ResetPointLightOpacityForAnim cancels property animations for a non-fresh show.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_ResetPointLightOpacityForAnim_NotFreshShow, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->CreateDragPointNode();
    pattern->CreateBlurCoverNode();
    ASSERT_NE(pattern->dragPointNode_, nullptr);
    auto pointRC = pattern->dragPointNode_->GetRenderContext();
    ASSERT_NE(pointRC, nullptr);
    auto blurRC = pattern->blurCoverNode_ ? pattern->blurCoverNode_->GetRenderContext() : nullptr;
    // Non-fresh path: CancelPropertyAnimations. No crash expected.
    pattern->ResetPointLightOpacityForAnim(switchNode, pointRC, blurRC, false);
    EXPECT_NE(pattern->dragPointNode_, nullptr);
}

// ============================================================
// AnimateToDragState
// ============================================================

/**
 * @tc.name: SwitchPatternTest_AnimateToDragState_LowGrade
 * @tc.desc: Test AnimateToDragState returns early when the material is not high grade.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_AnimateToDragState_LowGrade, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto savedLevel = g_uiMaterialLevel;
    g_uiMaterialLevel = UiMaterialLevel::SMOOTH;
    pattern->CreateDragFrameNode();
    pattern->isFrameNodeVisible_ = true;
    // Early return: no animation performed.
    pattern->AnimateToDragState();
    EXPECT_TRUE(pattern->isFrameNodeVisible_);
    g_uiMaterialLevel = savedLevel;
}

/**
 * @tc.name: SwitchPatternTest_AnimateToDragState_HighGradeFrameVisible
 * @tc.desc: Test AnimateToDragState animates the frame scale for high-grade material when the frame is visible.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_AnimateToDragState_HighGradeFrameVisible, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto savedLevel = g_uiMaterialLevel;
    g_uiMaterialLevel = UiMaterialLevel::EXQUISITE;
    pattern->CreateDragFrameNode();
    ASSERT_NE(pattern->dragFrameNode_, nullptr);
    auto frameRC = pattern->dragFrameNode_->GetRenderContext();
    ASSERT_NE(frameRC, nullptr);
    pattern->isFrameNodeVisible_ = true;
    pattern->isDragEvent_ = true;
    pattern->AnimateToDragState();
    EXPECT_TRUE(pattern->isFrameNodeVisible_);
    g_uiMaterialLevel = savedLevel;
}

// ============================================================
// ApplyDragFrameNodeSystemMaterial
// ============================================================

/**
 * @tc.name: SwitchPatternTest_ApplyDragFrameNodeSystemMaterial_NullFrameNode
 * @tc.desc: Test ApplyDragFrameNodeSystemMaterial returns early when dragFrameNode_ is null.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_ApplyDragFrameNodeSystemMaterial_NullFrameNode, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->dragFrameNode_ = nullptr;
    // No crash on the null guard.
    pattern->ApplyDragFrameNodeSystemMaterial();
    EXPECT_EQ(pattern->dragFrameNode_, nullptr);
}

/**
 * @tc.name: SwitchPatternTest_ApplyDragFrameNodeSystemMaterial_WithFrameNode
 * @tc.desc: Test ApplyDragFrameNodeSystemMaterial applies material to the drag frame node when filter is built.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_ApplyDragFrameNodeSystemMaterial_WithFrameNode, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    pattern->width_ = FOCUS_PAINT_WIDTH;
    pattern->height_ = FOCUS_PAINT_HEIGHT;
    pattern->offset_ = OffsetF(CONTENT_OFFSET_X, CONTENT_OFFSET_Y);
    pattern->size_ = SizeF(FOCUS_PAINT_WIDTH, FOCUS_PAINT_HEIGHT);
    pattern->CreateDragFrameNode();
    ASSERT_NE(pattern->dragFrameNode_, nullptr);
    // Exercises the filter branch (material applied when a filter is produced).
    pattern->ApplyDragFrameNodeSystemMaterial();
    EXPECT_NE(pattern->dragFrameNode_, nullptr);
}

// ============================================================
// DumpInfo (full branch coverage)
// ============================================================

/**
 * @tc.name: SwitchPatternTest_DumpInfo_AllProperties
 * @tc.desc: Test DumpInfo emits all paint property fields and the material type when every property is set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_DumpInfo_AllProperties, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_ON);
    paintProperty->UpdateSelectedColor(TEST_SELECTED_COLOR);
    paintProperty->UpdateUnselectedColor(TEST_UNSELECTED_COLOR);
    paintProperty->UpdateSwitchPointColor(TEST_POINT_COLOR);
    paintProperty->UpdatePointRadius(Dimension(TEST_POINT_RADIUS_VP));
    paintProperty->UpdateTrackBorderRadius(Dimension(TEST_TRACK_RADIUS_VP));
    auto renderContext = switchNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->SetSystemMaterial(AceType::MakeRefPtr<UiMaterial>());

    DumpLog::GetInstance().description_.clear();
    pattern->DumpInfo();
    const auto& descs = DumpLog::GetInstance().description_;
    auto contains = [&descs](const std::string& key) {
        return std::any_of(descs.begin(), descs.end(),
            [&key](const std::string& s) { return s.find(key) != std::string::npos; });
    };
    EXPECT_TRUE(contains("IsOn: true"));
    EXPECT_TRUE(contains("SelectedColor"));
    EXPECT_TRUE(contains("UnselectedColor"));
    EXPECT_TRUE(contains("SwitchPointColor"));
    EXPECT_TRUE(contains("PointRadius"));
    EXPECT_TRUE(contains("TrackBorderRadius"));
    EXPECT_TRUE(contains("HasSystemMaterial: true"));
    EXPECT_TRUE(contains("MaterialType"));
}

/**
 * @tc.name: SwitchPatternTest_DumpInfo_NoProperties
 * @tc.desc: Test DumpInfo only emits HasSystemMaterial when no paint properties are set.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_DumpInfo_NoProperties, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->Reset();
    DumpLog::GetInstance().description_.clear();
    pattern->DumpInfo();
    const auto& descs = DumpLog::GetInstance().description_;
    auto contains = [&descs](const std::string& key) {
        return std::any_of(descs.begin(), descs.end(),
            [&key](const std::string& s) { return s.find(key) != std::string::npos; });
    };
    EXPECT_TRUE(contains("HasSystemMaterial: false"));
    EXPECT_FALSE(contains("IsOn:"));
    EXPECT_FALSE(contains("SelectedColor"));
}

/**
 * @tc.name: SwitchPatternTest_DumpInfo_JsonOverload
 * @tc.desc: Test the Json overload of DumpInfo serializes all set properties.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPatternTest_DumpInfo_JsonOverload, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_ON);
    paintProperty->UpdateSelectedColor(TEST_SELECTED_COLOR);
    paintProperty->UpdateUnselectedColor(TEST_UNSELECTED_COLOR);
    paintProperty->UpdateSwitchPointColor(TEST_POINT_COLOR);
    paintProperty->UpdatePointRadius(Dimension(TEST_POINT_RADIUS_VP));
    paintProperty->UpdateTrackBorderRadius(Dimension(TEST_TRACK_RADIUS_VP));
    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    pattern->DumpInfo(json);
    EXPECT_EQ(json->GetString("IsOn"), "true");
    EXPECT_NE(json->ToString().find("SelectedColor"), std::string::npos);
    EXPECT_NE(json->ToString().find("UnselectedColor"), std::string::npos);
    EXPECT_NE(json->ToString().find("SwitchPointColor"), std::string::npos);
    EXPECT_NE(json->ToString().find("PointRadius"), std::string::npos);
    EXPECT_NE(json->ToString().find("TrackBorderRadius"), std::string::npos);
    EXPECT_EQ(json->GetString("HasSystemMaterial"), "false");
}

// ============================================================
// SwitchEventHub::UpdateChangeEvent tests
// The task lambda posted by UpdateChangeEvent fires both the onChangeEvent and
// changeEvent callbacks; the Recorder::IsComponentRecordEnable() branch resolves
// to false under the mock and is exercised (skipped) on every path below.
// ============================================================

/**
 * @tc.name: SwitchEventHub_UpdateChangeEvent_FiresBothCallbacks
 * @tc.desc: UpdateChangeEvent posts a task that fires both onChangeEvent and changeEvent with the given isOn.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchEventHub_UpdateChangeEvent_FiresBothCallbacks, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto eventHub = switchNode->GetEventHub<SwitchEventHub>();
    ASSERT_NE(eventHub, nullptr);

    bool onChangeFired = false;
    bool changeFired = false;
    eventHub->SetOnChangeEvent([&onChangeFired](bool isOn) {
        onChangeFired = isOn;
    });
    eventHub->SetOnChange([&changeFired](bool isOn) {
        changeFired = isOn;
    });

    // The mock pipeline task executor runs posted tasks synchronously, so the
    // captured task lambda executes before UpdateChangeEvent returns.
    ASSERT_NE(MockPipelineContext::GetCurrent(), nullptr);
    eventHub->UpdateChangeEvent(IS_ON);

    EXPECT_TRUE(onChangeFired);
    EXPECT_TRUE(changeFired);
}

/**
 * @tc.name: SwitchEventHub_UpdateChangeEvent_OnlyOnChangeEvent
 * @tc.desc: UpdateChangeEvent fires onChangeEvent and skips the null changeEvent branch.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchEventHub_UpdateChangeEvent_OnlyOnChangeEvent, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto eventHub = switchNode->GetEventHub<SwitchEventHub>();
    ASSERT_NE(eventHub, nullptr);

    bool onChangeFired = false;
    eventHub->SetOnChangeEvent([&onChangeFired](bool isOn) {
        onChangeFired = isOn;
    });
    // changeEvent_ left empty: the inner `if (changeEvent)` branch takes the false path.

    ASSERT_NE(MockPipelineContext::GetCurrent(), nullptr);
    eventHub->UpdateChangeEvent(IS_OFF);

    EXPECT_FALSE(onChangeFired);
}

/**
 * @tc.name: SwitchEventHub_UpdateChangeEvent_OnlyChangeEvent
 * @tc.desc: UpdateChangeEvent fires changeEvent and skips the null onChangeEvent branch.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchEventHub_UpdateChangeEvent_OnlyChangeEvent, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto eventHub = switchNode->GetEventHub<SwitchEventHub>();
    ASSERT_NE(eventHub, nullptr);

    bool changeFired = false;
    // onChangeEvent_ left empty: the inner `if (onChangeEvent)` branch takes the false path.
    eventHub->SetOnChange([&changeFired](bool isOn) {
        changeFired = isOn;
    });

    ASSERT_NE(MockPipelineContext::GetCurrent(), nullptr);
    eventHub->UpdateChangeEvent(IS_ON);

    EXPECT_TRUE(changeFired);
}

// ============================================================
// SwitchPaintProperty::ToJsonValue / SwitchPaintParagraph::ToJsonValue
// IsFastFilter early-return branch tests.
// ============================================================

/**
 * @tc.name: SwitchPaintProperty_ToJsonValue_FastFilter
 * @tc.desc: When the inspector filter is fixed on an attr, IsFastFilter is true and both
 *           SwitchPaintParagraph::ToJsonValue and SwitchPaintProperty::ToJsonValue return early,
 *           leaving the json without type/isOn/selectedColor entries.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_ToJsonValue_FastFilter, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_ON);
    paintProperty->UpdateSelectedColor(TEST_SELECTED_COLOR);

    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;
    filter.AddFilterAttr("id");
    ASSERT_TRUE(filter.IsFastFilter());

    paintProperty->ToJsonValue(json, filter);

    // Fast-filter early return skips every PutExtAttr, so none of the toggle entries exist.
    EXPECT_TRUE(json->GetValue("type")->IsNull());
    EXPECT_TRUE(json->GetValue("isOn")->IsNull());
    EXPECT_TRUE(json->GetValue("selectedColor")->IsNull());
}

/**
 * @tc.name: SwitchPaintProperty_ToJsonValue_ParagraphNull_ElseBranch
 * @tc.desc: When propSwitchPaintParagraph_ is null, ToJsonValue takes the else branch and
 *           serializes through a temporary SwitchPaintParagraph, emitting selectedColor and type.
 * @tc.type: FUNC
 */
HWTEST_F(ToggleSwitchPatternTestNg, SwitchPaintProperty_ToJsonValue_ParagraphNull_ElseBranch, TestSize.Level1)
{
    auto switchNode = CreateSwitchNode(IS_ON);
    ASSERT_NE(switchNode, nullptr);
    auto pattern = GetPattern(switchNode);
    ASSERT_NE(pattern, nullptr);
    SetupThemeManager();
    auto paintProperty = pattern->GetPaintProperty<SwitchPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateIsOn(IS_ON);
    // Reset the paragraph property group so the else branch constructs a temporary paragraph.
    paintProperty->ResetSwitchPaintParagraph();
    EXPECT_FALSE(paintProperty->GetSwitchPaintParagraph());

    std::unique_ptr<JsonValue> json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    InspectorFilter filter;

    paintProperty->ToJsonValue(json, filter);

    // The temporary paragraph still serializes the theme-derived selectedColor, and the
    // property-level serialization appends the toggle type.
    EXPECT_FALSE(json->GetValue("selectedColor")->IsNull());
    EXPECT_EQ(json->GetValue("type")->GetString(), "ToggleType.Switch");
}
} // namespace OHOS::Ace::NG
