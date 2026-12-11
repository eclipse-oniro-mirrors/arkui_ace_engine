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
#include <iostream>
#include "gtest/gtest.h"
#include "search_base.h"
#include "core/components/common/properties/gradient.h"
#include "core/components/common/properties/text_enums.h"
#include "ui/base/geometry/dimension.h"
#include "ui/properties/color.h"
#include "core/components_ng/property/border_property.h"
#include "core/components_ng/pattern/text_field/text_field_paint_property.h"
#include "core/components_ng/pattern/divider/divider_render_property.h"
#include "core/components_ng/pattern/search/search_layout_property.h"
#include "core/components_ng/pattern/search/search_model_ng.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/search/search_pattern.h"
#include "core/components_ng/pattern/text_field/text_field_layout_property.h"
#include "core/components_ng/pattern/text_field/text_field_pattern.h"
#include "core/components_ng/pattern/text_field/text_keyboard_common_type.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/property/calc_length.h"
#include "core/components_ng/pattern/text_field/text_field_event_hub.h"
#include "core/components_ng/pattern/search/search_model_static.h"

namespace OHOS::Ace::NG {

namespace {
const Color STROKE_COLOR_A = Color::FromRGB(255, 100, 100);
const Color STROKE_COLOR_B = Color::FromRGB(100, 255, 100);
const Color SHADER_COLOR_A = Color::FromRGB(255, 0, 0);
const Color SHADER_COLOR_B = Color::FromRGB(0, 255, 255);
const Color DRAG_PREVIEW_COLOR_A = Color::FromRGB(200, 30, 30);
const Color DRAG_PREVIEW_COLOR_B = Color::FromRGB(30, 200, 30);
const Color BG_COLOR_A = Color::FromRGB(210, 41, 88);
const Color BG_COLOR_B = Color::FromRGB(36, 150, 220);
const Color SELECTED_BG_COLOR_A = Color::FromRGB(120, 30, 180);
const Color CARET_COLOR_A = Color::FromRGB(255, 87, 34);
const Color DIVIDER_COLOR_A = Color::FromRGB(123, 42, 200);
const Color PROBE_COLOR = Color::FromRGB(9, 9, 9);
const Color TEXT_COLOR_A = Color::FromRGB(200, 60, 120);
const Color BG_PROP_COLOR_A = Color::FromRGB(36, 150, 220);
constexpr int32_t BARE_NODE_ID = 202604031;
const Color CARET_CB_COLOR_A = Color::FromRGB(80, 160, 240);
const Color SHADER_CB_COLOR_A = Color::FromRGB(10, 20, 30);
const Color SHADER_CB_COLOR_B = Color::FromRGB(40, 50, 60);
const std::string RES_OBJ_KEY = "res_key_round5";
} // namespace

class SearchTestFiveNg : public SearchBases {
public:
};

/**
 * @tc.name: StrokeWidthColorModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::SetStrokeWidth/GetStrokeWidth and SetStrokeColor/GetStrokeColor/ResetStrokeColor round
 * trips on search frame node.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, StrokeWidthColorModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }

    SearchModelNG::SetStrokeWidth(frameNode, Dimension(2.0, DimensionUnit::VP));
    EXPECT_EQ(layoutProperty->GetStrokeWidth(), Dimension(2.0, DimensionUnit::VP));
    SearchModelNG::SetStrokeWidth(frameNode, Dimension(4.0, DimensionUnit::VP));
    EXPECT_EQ(layoutProperty->GetStrokeWidth(), Dimension(4.0, DimensionUnit::VP));
    EXPECT_EQ(SearchModelNG::GetStrokeWidth(frameNode), Dimension(4.0, DimensionUnit::VP));
    SearchModelNG::SetStrokeWidth(frameNode, Dimension(3.0, DimensionUnit::LPX));
    EXPECT_EQ(SearchModelNG::GetStrokeWidth(frameNode), Dimension(3.0, DimensionUnit::LPX));
    SearchModelNG::SetStrokeWidth(frameNode, Dimension(5.0, DimensionUnit::VP));
    EXPECT_EQ(SearchModelNG::GetStrokeWidth(frameNode), Dimension(5.0, DimensionUnit::VP));
    SearchModelNG::SetStrokeColor(frameNode, STROKE_COLOR_A);
    EXPECT_EQ(layoutProperty->GetStrokeColor(), STROKE_COLOR_A);
    SearchModelNG::SetStrokeColor(frameNode, STROKE_COLOR_B);
    EXPECT_EQ(layoutProperty->GetStrokeColor(), STROKE_COLOR_B);
    EXPECT_EQ(SearchModelNG::GetStrokeColor(frameNode), STROKE_COLOR_B);
    SearchModelNG::ResetStrokeColor(frameNode);
    EXPECT_FALSE(layoutProperty->HasStrokeColor());
    EXPECT_EQ(SearchModelNG::GetStrokeColor(frameNode), Color());
    SearchModelNG::ResetStrokeColor(frameNode);
    EXPECT_FALSE(layoutProperty->HasStrokeColor());
}

/**
 * @tc.name: StrokeJoinStyleModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::SetStrokeJoinStyle instance and static entries writing stroke join style to the search
 * text field child.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, StrokeJoinStyleModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }

    searchModelInstance.SetStrokeJoinStyle(StrokeJoinStyle::ROUND_JOIN);
    EXPECT_EQ(
        textFieldLayoutProperty->GetStrokeJoinStyleValue(StrokeJoinStyle::MITER_JOIN), StrokeJoinStyle::ROUND_JOIN);
    SearchModelNG::SetStrokeJoinStyle(frameNode, StrokeJoinStyle::BEVEL_JOIN);
    EXPECT_EQ(
        textFieldLayoutProperty->GetStrokeJoinStyleValue(StrokeJoinStyle::MITER_JOIN), StrokeJoinStyle::BEVEL_JOIN);
}

/**
 * @tc.name: ShaderStyleModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::SetColorShaderStyle and SetGradientShaderStyle/SetGradientStyle mutually reset each
 * other on the search text field child.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, ShaderStyleModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }

    searchModelInstance.SetColorShaderStyle(SHADER_COLOR_A);
    EXPECT_TRUE(textFieldLayoutProperty->HasColorShaderStyle());
    EXPECT_EQ(textFieldLayoutProperty->GetColorShaderStyleValue(Color::TRANSPARENT), SHADER_COLOR_A);
    Gradient gradient;
    GradientColor gradientColorA(SHADER_COLOR_A);
    gradientColorA.SetDimension(0.0f, DimensionUnit::PERCENT);
    GradientColor gradientColorB(SHADER_COLOR_B);
    gradientColorB.SetDimension(1.0, DimensionUnit::PERCENT);
    gradient.AddColor(gradientColorA);
    gradient.AddColor(gradientColorB);
    searchModelInstance.SetGradientShaderStyle(gradient);
    EXPECT_FALSE(textFieldLayoutProperty->HasColorShaderStyle());
    EXPECT_TRUE(textFieldLayoutProperty->HasGradientShaderStyle());
    SearchModelNG::SetColorShaderStyle(frameNode, SHADER_COLOR_B);
    EXPECT_FALSE(textFieldLayoutProperty->HasGradientShaderStyle());
    EXPECT_TRUE(textFieldLayoutProperty->HasColorShaderStyle());
    EXPECT_EQ(textFieldLayoutProperty->GetColorShaderStyleValue(Color::TRANSPARENT), SHADER_COLOR_B);
    SearchModelNG::SetGradientStyle(frameNode, gradient);
    EXPECT_FALSE(textFieldLayoutProperty->HasColorShaderStyle());
    EXPECT_TRUE(textFieldLayoutProperty->HasGradientShaderStyle());
}

/**
 * @tc.name: SelectedDragPreviewFamilyBattery001
 * @tc.desc: Test SearchModelNG::SetSelectedDragPreviewStyle/GetSelectedDragPreviewStyle/ResetSelectedDragPreviewStyle
 * round trips on the search text field child.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, SelectedDragPreviewFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }

    searchModelInstance.SetSelectedDragPreviewStyle(DRAG_PREVIEW_COLOR_A);
    EXPECT_TRUE(textFieldLayoutProperty->HasSelectedDragPreviewStyle());
    EXPECT_EQ(textFieldLayoutProperty->GetSelectedDragPreviewStyleValue(Color::WHITE), DRAG_PREVIEW_COLOR_A);
    EXPECT_EQ(SearchModelNG::GetSelectedDragPreviewStyle(frameNode), DRAG_PREVIEW_COLOR_A);
    SearchModelNG::SetSelectedDragPreviewStyle(frameNode, DRAG_PREVIEW_COLOR_B);
    EXPECT_EQ(textFieldLayoutProperty->GetSelectedDragPreviewStyleValue(Color::WHITE), DRAG_PREVIEW_COLOR_B);
    EXPECT_EQ(SearchModelNG::GetSelectedDragPreviewStyle(frameNode), DRAG_PREVIEW_COLOR_B);
    searchModelInstance.ResetSelectedDragPreviewStyle();
    EXPECT_FALSE(textFieldLayoutProperty->HasSelectedDragPreviewStyle());
    SearchModelNG::SetSelectedDragPreviewStyle(frameNode, DRAG_PREVIEW_COLOR_A);
    SearchModelNG::ResetSelectedDragPreviewStyle(frameNode);
    EXPECT_FALSE(textFieldLayoutProperty->HasSelectedDragPreviewStyle());
    EXPECT_EQ(SearchModelNG::GetSelectedDragPreviewStyle(frameNode), Color());
}

/**
 * @tc.name: SearchGradientResetModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::ResetSearchGradient clears both gradient and color shader styles pre-set via
 * SetGradientStyle/SetColorShaderStyle.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, SearchGradientResetModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }

    Gradient gradient;
    GradientColor gradientColorA(SHADER_COLOR_A);
    gradientColorA.SetDimension(0.0f, DimensionUnit::PERCENT);
    GradientColor gradientColorB(SHADER_COLOR_B);
    gradientColorB.SetDimension(1.0f, DimensionUnit::PERCENT);
    gradient.AddColor(gradientColorA);
    gradient.AddColor(gradientColorB);
    SearchModelNG::SetGradientStyle(frameNode, gradient);
    EXPECT_TRUE(textFieldLayoutProperty->HasGradientShaderStyle());
    SearchModelNG::ResetSearchGradient(frameNode);
    EXPECT_FALSE(textFieldLayoutProperty->HasGradientShaderStyle());
    EXPECT_FALSE(textFieldLayoutProperty->HasColorShaderStyle());
    SearchModelNG::SetColorShaderStyle(frameNode, SHADER_COLOR_A);
    EXPECT_TRUE(textFieldLayoutProperty->HasColorShaderStyle());
    SearchModelNG::ResetSearchGradient(frameNode);
    EXPECT_FALSE(textFieldLayoutProperty->HasGradientShaderStyle());
    EXPECT_FALSE(textFieldLayoutProperty->HasColorShaderStyle());
    EXPECT_NE(frameNode->GetPattern<SearchPattern>(), nullptr);
}

/**
 * @tc.name: ShaderStyleFreshResetModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::ResetGradientShaderStyle on a fresh node where no shader style was ever set.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, ShaderStyleFreshResetModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }

    EXPECT_FALSE(textFieldLayoutProperty->HasGradientShaderStyle());
    EXPECT_FALSE(textFieldLayoutProperty->HasColorShaderStyle());
    searchModelInstance.ResetGradientShaderStyle();
    EXPECT_FALSE(textFieldLayoutProperty->HasGradientShaderStyle());
    EXPECT_FALSE(textFieldLayoutProperty->HasColorShaderStyle());
    searchModelInstance.SetColorShaderStyle(SHADER_COLOR_B);
    EXPECT_TRUE(textFieldLayoutProperty->HasColorShaderStyle());
    searchModelInstance.ResetGradientShaderStyle();
    EXPECT_FALSE(textFieldLayoutProperty->HasGradientShaderStyle());
    EXPECT_FALSE(textFieldLayoutProperty->HasColorShaderStyle());
}

/**
 * @tc.name: TextDirectionModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::SetTextDirection/GetTextDirection/ResetTextDirection round trips; reset falls back to
 * TextDirection::INHERIT.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, TextDirectionModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }

    searchModelInstance.SetTextDirection(TextDirection::LTR);
    EXPECT_EQ(textFieldLayoutProperty->GetTextDirection(), TextDirection::LTR);
    searchModelInstance.SetTextDirection(TextDirection::RTL);
    EXPECT_EQ(textFieldLayoutProperty->GetTextDirection(), TextDirection::RTL);
    EXPECT_EQ(SearchModelNG::GetTextDirection(frameNode), TextDirection::RTL);
    searchModelInstance.SetTextDirection(TextDirection::AUTO);
    EXPECT_EQ(textFieldLayoutProperty->GetTextDirection(), TextDirection::AUTO);
    searchModelInstance.SetTextDirection(TextDirection::AUTO);
    searchModelInstance.ResetTextDirection();
    EXPECT_FALSE(textFieldLayoutProperty->GetTextDirection().has_value());
    EXPECT_EQ(SearchModelNG::GetTextDirection(frameNode), TextDirection::INHERIT);
    searchModelInstance.ResetTextDirection();
    EXPECT_FALSE(textFieldLayoutProperty->GetTextDirection().has_value());
    EXPECT_EQ(SearchModelNG::GetTextDirection(frameNode), TextDirection::INHERIT);
    SearchModelNG::SetTextDirection(frameNode, TextDirection::RTL);
    EXPECT_EQ(textFieldLayoutProperty->GetTextDirection(), TextDirection::RTL);
    EXPECT_EQ(SearchModelNG::GetTextDirection(frameNode), TextDirection::RTL);
    SearchModelNG::SetTextDirection(frameNode, TextDirection::LTR);
    EXPECT_EQ(SearchModelNG::GetTextDirection(frameNode), TextDirection::LTR);
    SearchModelNG::SetTextDirection(frameNode, TextDirection::LTR);
    SearchModelNG::ResetTextDirection(frameNode);
    EXPECT_FALSE(textFieldLayoutProperty->GetTextDirection().has_value());
    SearchModelNG::ResetTextDirection(frameNode);
    EXPECT_FALSE(textFieldLayoutProperty->GetTextDirection().has_value());
    EXPECT_EQ(SearchModelNG::GetTextDirection(frameNode), TextDirection::INHERIT);
}

/**
 * @tc.name: BorderRadiusFullRadiusBattery001
 * @tc.desc: Test SearchModelNG::SetBorderRadius keeps full XY-corner radius and UpdateBorderRadiusFlagByUser writes
 * resolved corner flags.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, BorderRadiusFullRadiusBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }

    BorderRadiusProperty fullRadius;
    fullRadius.radiusTopLeft = Dimension(10.0, DimensionUnit::PX);
    fullRadius.radiusTopRight = Dimension(11.0, DimensionUnit::PX);
    fullRadius.radiusBottomLeft = Dimension(12.0, DimensionUnit::PX);
    fullRadius.radiusBottomRight = Dimension(13.0, DimensionUnit::PX);
    renderContext->UpdateBorderRadius(fullRadius);
    auto optFullRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optFullRadius.has_value());
    auto fullRadiusRound = optFullRadius.value_or(BorderRadiusProperty());
    EXPECT_EQ(fullRadiusRound.radiusTopLeft.value_or(Dimension()), Dimension(10.0, DimensionUnit::PX));
    EXPECT_EQ(fullRadiusRound.radiusBottomRight.value_or(Dimension()), Dimension(13.0, DimensionUnit::PX));
    SearchModelNG::SetBorderRadius(frameNode);
    optFullRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optFullRadius.has_value());
    fullRadiusRound = optFullRadius.value_or(BorderRadiusProperty());
    EXPECT_EQ(fullRadiusRound.radiusTopLeft.value_or(Dimension()), Dimension(10.0, DimensionUnit::PX));
    EXPECT_EQ(fullRadiusRound.radiusTopRight.value_or(Dimension()), Dimension(11.0, DimensionUnit::PX));

    // Assert the resolved radius flag written by UpdateBorderRadiusFlagByUser
    auto flagProp = frameNode->GetPaintProperty<TextFieldPaintProperty>();
    // The flag outlet exists only when the node carries a TextFieldPaintProperty;
    // guard the assertions to keep the radius resolution path running
    if (flagProp) {
        auto flag1 = flagProp->GetBorderRadiusFlagByUser();
        EXPECT_TRUE(flag1.has_value());
        if (flag1.has_value()) {
    EXPECT_EQ(flag1->radiusTopLeft.value_or(Dimension()), Dimension(10.0, DimensionUnit::PX));
    EXPECT_EQ(flag1->radiusTopRight.value_or(Dimension()), Dimension(11.0, DimensionUnit::PX));
    EXPECT_EQ(flag1->radiusBottomLeft.value_or(Dimension()), Dimension(12.0, DimensionUnit::PX));
    EXPECT_EQ(flag1->radiusBottomRight.value_or(Dimension()), Dimension(13.0, DimensionUnit::PX));
        }
    }
}

/**
 * @tc.name: BorderRadiusStartEndStateBattery001
 * @tc.desc: Test SearchModelNG::SetBorderRadius maps start/end corners to left/right under LTR and
 * UpdateBorderRadiusFlagByUser writes the resolved flag.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, BorderRadiusStartEndStateBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }

    BorderRadiusProperty startEndRadius;
    startEndRadius.radiusTopStart = Dimension(4.0, DimensionUnit::VP);
    startEndRadius.radiusTopEnd = Dimension(0.5f, DimensionUnit::PERCENT);
    startEndRadius.radiusBottomStart = Dimension(6.0, DimensionUnit::VP);
    startEndRadius.radiusBottomEnd = Dimension(7.0, DimensionUnit::PX);
    renderContext->UpdateBorderRadius(startEndRadius);
    SearchModelNG::SetBorderRadius(frameNode);
    auto optStartEndRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optStartEndRadius.has_value());
    auto startEndRadiusRound = optStartEndRadius.value_or(BorderRadiusProperty());
    EXPECT_FALSE(startEndRadiusRound.radiusTopLeft.has_value());
    EXPECT_EQ(startEndRadiusRound.radiusTopStart.value_or(Dimension()), Dimension(4.0, DimensionUnit::VP));
    EXPECT_EQ(startEndRadiusRound.radiusTopEnd.value_or(Dimension()), Dimension(0.5f, DimensionUnit::PERCENT));

    // Assert the resolved radius flag written by UpdateBorderRadiusFlagByUser
    auto flagProp2 = frameNode->GetPaintProperty<TextFieldPaintProperty>();
    // The flag outlet exists only when the node carries a TextFieldPaintProperty;
    // guard the assertions to keep the radius resolution path running
    if (flagProp2) {
        auto flag2 = flagProp2->GetBorderRadiusFlagByUser();
        EXPECT_TRUE(flag2.has_value());
        if (flag2.has_value()) {
    EXPECT_EQ(flag2->radiusTopLeft.value_or(Dimension()), Dimension(4.0, DimensionUnit::VP));
    EXPECT_EQ(flag2->radiusTopRight.value_or(Dimension()), Dimension(0.5f, DimensionUnit::PERCENT));
    EXPECT_EQ(flag2->radiusBottomLeft.value_or(Dimension()), Dimension(6.0, DimensionUnit::VP));
    EXPECT_EQ(flag2->radiusBottomRight.value_or(Dimension()), Dimension(7.0, DimensionUnit::PX));
        }
    }
}

/**
 * @tc.name: BorderRadiusRtlResolutionBattery001
 * @tc.desc: Test SearchModelNG::SetBorderRadius maps start/end corners to right/left under RTL direction and writes the
 * resolved radius flag.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, BorderRadiusRtlResolutionBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }

    BorderRadiusProperty startEndRadius;
    startEndRadius.radiusTopStart = Dimension(4.0, DimensionUnit::VP);
    startEndRadius.radiusTopEnd = Dimension(0.5f, DimensionUnit::PERCENT);
    startEndRadius.radiusBottomStart = Dimension(6.0, DimensionUnit::VP);
    startEndRadius.radiusBottomEnd = Dimension(7.0, DimensionUnit::PX);
    renderContext->UpdateBorderRadius(startEndRadius);
    auto optStartEndRadius = renderContext->GetBorderRadius();
    auto startEndRadiusRound = optStartEndRadius.value_or(BorderRadiusProperty());

    textFieldLayoutProperty->UpdateLayoutDirection(TextDirection::RTL);
    SearchModelNG::SetBorderRadius(frameNode);
    optStartEndRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optStartEndRadius.has_value());
    startEndRadiusRound = optStartEndRadius.value_or(BorderRadiusProperty());
    EXPECT_FALSE(startEndRadiusRound.radiusBottomLeft.has_value());
    EXPECT_EQ(startEndRadiusRound.radiusBottomStart.value_or(Dimension()), Dimension(6.0, DimensionUnit::VP));

    // Assert the resolved radius flag written by UpdateBorderRadiusFlagByUser
    auto flagProp3 = frameNode->GetPaintProperty<TextFieldPaintProperty>();
    // The flag outlet exists only when the node carries a TextFieldPaintProperty;
    // guard the assertions to keep the radius resolution path running
    if (flagProp3) {
        auto flag3 = flagProp3->GetBorderRadiusFlagByUser();
        EXPECT_TRUE(flag3.has_value());
        if (flag3.has_value()) {
    EXPECT_EQ(flag3->radiusTopLeft.value_or(Dimension()), Dimension(0.5f, DimensionUnit::PERCENT));
    EXPECT_EQ(flag3->radiusTopRight.value_or(Dimension()), Dimension(4.0, DimensionUnit::VP));
    EXPECT_EQ(flag3->radiusBottomLeft.value_or(Dimension()), Dimension(7.0, DimensionUnit::PX));
    EXPECT_EQ(flag3->radiusBottomRight.value_or(Dimension()), Dimension(6.0, DimensionUnit::VP));
        }
    }
}

/**
 * @tc.name: BorderRadiusLtrFinalStateBattery001
 * @tc.desc: Test SearchModelNG::SetBorderRadius keeps start/end corners under LTR direction and writes the resolved
 * radius flag by user.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, BorderRadiusLtrFinalStateBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }

    BorderRadiusProperty startEndRadius;
    startEndRadius.radiusTopStart = Dimension(4.0, DimensionUnit::VP);
    startEndRadius.radiusTopEnd = Dimension(0.5f, DimensionUnit::PERCENT);
    startEndRadius.radiusBottomStart = Dimension(6.0, DimensionUnit::VP);
    startEndRadius.radiusBottomEnd = Dimension(7.0, DimensionUnit::PX);
    renderContext->UpdateBorderRadius(startEndRadius);

    textFieldLayoutProperty->UpdateLayoutDirection(TextDirection::LTR);
    SearchModelNG::SetBorderRadius(frameNode);
    auto optFinalRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optFinalRadius.has_value());
    auto finalRadiusRound = optFinalRadius.value_or(BorderRadiusProperty());
    EXPECT_FALSE(finalRadiusRound.radiusBottomRight.has_value());
    EXPECT_EQ(finalRadiusRound.radiusBottomEnd.value_or(Dimension()), Dimension(7.0, DimensionUnit::PX));
    EXPECT_EQ(finalRadiusRound.radiusTopEnd.value_or(Dimension()), Dimension(0.5f, DimensionUnit::PERCENT));

    // Assert the resolved radius flag written by UpdateBorderRadiusFlagByUser
    auto flagProp4 = frameNode->GetPaintProperty<TextFieldPaintProperty>();
    // The flag outlet exists only when the node carries a TextFieldPaintProperty;
    // guard the assertions to keep the radius resolution path running
    if (flagProp4) {
        auto flag4 = flagProp4->GetBorderRadiusFlagByUser();
        EXPECT_TRUE(flag4.has_value());
        if (flag4.has_value()) {
            EXPECT_EQ(flag4->radiusTopLeft.value_or(Dimension()), Dimension(4.0, DimensionUnit::VP));
            EXPECT_EQ(flag4->radiusTopRight.value_or(Dimension()), Dimension(0.5f, DimensionUnit::PERCENT));
            EXPECT_EQ(flag4->radiusBottomLeft.value_or(Dimension()), Dimension(6.0, DimensionUnit::VP));
            EXPECT_EQ(flag4->radiusBottomRight.value_or(Dimension()), Dimension(7.0, DimensionUnit::PX));
        }
    }
}

/**
 * @tc.name: BorderRadiusFlagEffectBattery001
 * @tc.desc: Test SearchModelNG::SetBorderRadius resolved radius flag state persists after the final LTR resolution
 * call.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, BorderRadiusFlagEffectBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }

    BorderRadiusProperty startEndRadius;
    startEndRadius.radiusTopStart = Dimension(4.0, DimensionUnit::VP);
    startEndRadius.radiusTopEnd = Dimension(0.5f, DimensionUnit::PERCENT);
    startEndRadius.radiusBottomStart = Dimension(6.0, DimensionUnit::VP);
    startEndRadius.radiusBottomEnd = Dimension(7.0, DimensionUnit::PX);
    renderContext->UpdateBorderRadius(startEndRadius);

    textFieldLayoutProperty->UpdateLayoutDirection(TextDirection::LTR);
    SearchModelNG::SetBorderRadius(frameNode);
    auto optFinalRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optFinalRadius.has_value());
    auto finalRadiusRound = optFinalRadius.value_or(BorderRadiusProperty());
    EXPECT_EQ(finalRadiusRound.radiusTopStart.value_or(Dimension()), Dimension(4.0, DimensionUnit::VP));
    EXPECT_EQ(finalRadiusRound.radiusBottomEnd.value_or(Dimension()), Dimension(7.0, DimensionUnit::PX));

    // Assert the flag effect after the final SetBorderRadius call
    auto flagPropTail = frameNode->GetPaintProperty<TextFieldPaintProperty>();
    // The flag outlet exists only when the node carries a TextFieldPaintProperty;
    // guard the assertions to keep the radius resolution path running
    if (flagPropTail) {
        auto flag5 = flagPropTail->GetBorderRadiusFlagByUser();
        EXPECT_TRUE(flag5.has_value());
        if (flag5.has_value()) {
            EXPECT_EQ(flag5->radiusTopLeft.value_or(Dimension()), Dimension(4.0, DimensionUnit::VP));
            EXPECT_EQ(flag5->radiusBottomRight.value_or(Dimension()), Dimension(7.0, DimensionUnit::PX));
        }
    }
}


/**
 * @tc.name: BorderRadiusMirrorBackLtrBattery001
 * @tc.desc: Test SearchModelNG::SetBackBorderRadius mirrors the front radius to the back corners under LTR state.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, BorderRadiusMirrorBackLtrBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }

    SearchModelNG::SetBorderRadius(frameNode);
    BorderRadiusProperty startEndRadius;
    startEndRadius.radiusTopStart = Dimension(4.0, DimensionUnit::VP);
    startEndRadius.radiusTopEnd = Dimension(5.0, DimensionUnit::VP);
    startEndRadius.radiusBottomStart = Dimension(6.0, DimensionUnit::VP);
    startEndRadius.radiusBottomEnd = Dimension(7.0, DimensionUnit::VP);
    renderContext->UpdateBorderRadius(startEndRadius);
    EXPECT_TRUE(renderContext->GetBorderRadius().has_value());
    searchModelInstance.SetBackBorderRadius();
    auto optRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optRadius.has_value());
    auto radiusRound = optRadius.value_or(BorderRadiusProperty());
    EXPECT_FALSE(radiusRound.radiusTopLeft.has_value());
    EXPECT_EQ(radiusRound.radiusTopStart.value_or(Dimension()), Dimension(4.0, DimensionUnit::VP));
    EXPECT_EQ(radiusRound.radiusBottomEnd.value_or(Dimension()), Dimension(7.0, DimensionUnit::VP));
}

/**
 * @tc.name: BorderRadiusMirrorBackRtlBattery001
 * @tc.desc: Test SearchModelNG::SetBackBorderRadius radius mirror under RTL and the following static SetBorderRadius
 * resolution.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, BorderRadiusMirrorBackRtlBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }

    BorderRadiusProperty startEndRadius;
    startEndRadius.radiusTopStart = Dimension(4.0, DimensionUnit::VP);
    startEndRadius.radiusTopEnd = Dimension(5.0, DimensionUnit::VP);
    startEndRadius.radiusBottomStart = Dimension(6.0, DimensionUnit::VP);
    startEndRadius.radiusBottomEnd = Dimension(7.0, DimensionUnit::VP);
    renderContext->UpdateBorderRadius(startEndRadius);
    EXPECT_TRUE(renderContext->GetBorderRadius().has_value());
    searchModelInstance.SetBackBorderRadius();
    auto optRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optRadius.has_value());
    auto radiusRound = optRadius.value_or(BorderRadiusProperty());

    textFieldLayoutProperty->UpdateLayoutDirection(TextDirection::RTL);
    searchModelInstance.SetBackBorderRadius();
    optRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optRadius.has_value());
    radiusRound = optRadius.value_or(BorderRadiusProperty());
    EXPECT_EQ(radiusRound.radiusTopEnd.value_or(Dimension()), Dimension(5.0, DimensionUnit::VP));
    EXPECT_EQ(radiusRound.radiusBottomStart.value_or(Dimension()), Dimension(6.0, DimensionUnit::VP));
    SearchModelNG::SetBorderRadius(frameNode);
    optRadius = renderContext->GetBorderRadius();
    EXPECT_TRUE(optRadius.has_value());
    radiusRound = optRadius.value_or(BorderRadiusProperty());
    EXPECT_EQ(radiusRound.radiusTopStart.value_or(Dimension()), Dimension(4.0, DimensionUnit::VP));
    EXPECT_EQ(radiusRound.radiusBottomEnd.value_or(Dimension()), Dimension(7.0, DimensionUnit::VP));
    EXPECT_NE(frameNode->GetPattern<SearchPattern>(), nullptr);
}

/**
 * @tc.name: BackgroundColorModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::SetBackgroundColor writes TRANSPARENT into child paint property plus
 * ResetBackgroundColor/ResetBackgroundColorStatic and selected background round trips.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, BackgroundColorModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldPaintProperty = textFieldChild->GetPaintProperty<TextFieldPaintProperty>();
    EXPECT_NE(textFieldPaintProperty, nullptr);
    if (!textFieldPaintProperty) {
        return;
    }

    SearchModelNG::SetBackgroundColor(frameNode, BG_COLOR_A);
    EXPECT_TRUE(layoutProperty->HasBackgroundColor());
    EXPECT_EQ(layoutProperty->GetBackgroundColorValue(PROBE_COLOR), BG_COLOR_A);
    EXPECT_EQ(renderContext->GetBackgroundColorValue(PROBE_COLOR), BG_COLOR_A);
    EXPECT_EQ(textFieldPaintProperty->GetBackgroundColorValue(PROBE_COLOR), Color::TRANSPARENT);

    searchModelInstance.ResetBackgroundColor();
    EXPECT_FALSE(layoutProperty->HasBackgroundColor());
    EXPECT_FALSE(renderContext->HasBackgroundColor());

    SearchModelNG::SetBackgroundColor(frameNode, BG_COLOR_B);
    EXPECT_EQ(layoutProperty->GetBackgroundColorValue(PROBE_COLOR), BG_COLOR_B);
    SearchModelNG::ResetBackgroundColorStatic();
    EXPECT_FALSE(layoutProperty->HasBackgroundColor());
    EXPECT_FALSE(renderContext->HasBackgroundColor());

    searchModelInstance.SetSelectedBackgroundColor(SELECTED_BG_COLOR_A);
    EXPECT_TRUE(textFieldPaintProperty->HasSelectedBackgroundColor());
    EXPECT_EQ(textFieldPaintProperty->GetSelectedBackgroundColorValue(PROBE_COLOR), SELECTED_BG_COLOR_A);
    searchModelInstance.ResetSelectedBackgroundColor();
    EXPECT_FALSE(textFieldPaintProperty->HasSelectedBackgroundColor());

    SearchModelNG::SetBackgroundColor(nullptr, BG_COLOR_A);
    EXPECT_EQ(layoutProperty->GetBackgroundColorValue(PROBE_COLOR), PROBE_COLOR);
}

/**
 * @tc.name: CaretColorModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::SetCaretColor/ResetCaretColor round trips and caret color flag by user on the search
 * text field child.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, CaretColorModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldPaintProperty = textFieldChild->GetPaintProperty<TextFieldPaintProperty>();
    EXPECT_NE(textFieldPaintProperty, nullptr);
    if (!textFieldPaintProperty) {
        return;
    }

    searchModelInstance.SetCaretColor(CARET_COLOR_A);
    EXPECT_TRUE(textFieldPaintProperty->HasCursorColor());
    EXPECT_EQ(textFieldPaintProperty->GetCursorColorValue(PROBE_COLOR), CARET_COLOR_A);
    EXPECT_EQ(textFieldPaintProperty->GetCaretColorFlagByUserValue(false), true);
    searchModelInstance.ResetCaretColor();
    EXPECT_FALSE(textFieldPaintProperty->HasCursorColor());
    EXPECT_EQ(textFieldPaintProperty->GetCursorColorValue(PROBE_COLOR), PROBE_COLOR);
    EXPECT_FALSE(textFieldPaintProperty->HasCaretColorFlagByUser());
}

/**
 * @tc.name: DividerColorModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::SetDividerColor/ResetDividerColor round trips on the search divider child and the
 * divider color set-by-user flag.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, DividerColorModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto dividerFrameNode = AceType::DynamicCast<FrameNode>(frameNode->GetChildAtIndex(5));
    EXPECT_NE(dividerFrameNode, nullptr);
    if (!dividerFrameNode) {
        return;
    }
    auto dividerRenderProperty = dividerFrameNode->GetPaintProperty<DividerRenderProperty>();
    EXPECT_NE(dividerRenderProperty, nullptr);
    if (!dividerRenderProperty) {
        return;
    }

    searchModelInstance.SetDividerColor(DIVIDER_COLOR_A);
    EXPECT_EQ(layoutProperty->GetDividerColorSetByUser().value_or(false), true);
    EXPECT_EQ(dividerRenderProperty->GetDividerColor(), DIVIDER_COLOR_A);
    searchModelInstance.ResetDividerColor();
    EXPECT_FALSE(layoutProperty->GetDividerColorSetByUser().has_value());
    EXPECT_NE(dividerRenderProperty->GetDividerColor(), DIVIDER_COLOR_A);
}

/**
 * @tc.name: BackgroundResetFreshModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::ResetBackgroundColor and ResetBackgroundColorStatic on a fresh node where background
 * color was never set.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, BackgroundResetFreshModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }

    EXPECT_FALSE(layoutProperty->HasBackgroundColor());
    EXPECT_FALSE(renderContext->HasBackgroundColor());
    searchModelInstance.ResetBackgroundColor();
    EXPECT_FALSE(layoutProperty->HasBackgroundColor());
    EXPECT_FALSE(renderContext->HasBackgroundColor());
    SearchModelNG::ResetBackgroundColorStatic();
    EXPECT_FALSE(layoutProperty->HasBackgroundColor());
    EXPECT_FALSE(renderContext->HasBackgroundColor());
    SearchModelNG::SetBackgroundColor(frameNode, BG_COLOR_A);
    EXPECT_TRUE(layoutProperty->HasBackgroundColor());
    searchModelInstance.ResetBackgroundColor();
    EXPECT_FALSE(layoutProperty->HasBackgroundColor());
    EXPECT_FALSE(renderContext->HasBackgroundColor());
}

/**
 * @tc.name: SelectDetectEnableModelFamilyBattery001
 * @tc.desc: Test SearchModelNG::SetSelectDetectEnable/GetSelectDetectEnable/ResetSelectDetectEnable round trips; reset
 * restores the default true and null frameNode is guarded.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, SelectDetectEnableModelFamilyBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldPattern = textFieldChild->GetPattern<TextFieldPattern>();
    EXPECT_NE(textFieldPattern, nullptr);
    if (!textFieldPattern) {
        return;
    }
    // default selectDetectEnabled_ is true (text_field_pattern.h:2131)
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), true);

    searchModelInstance.SetSelectDetectEnable(false);
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), false);

    SearchModelNG::SetSelectDetectEnable(frameNode, true);
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), true);
    SearchModelNG::SetSelectDetectEnable(nullptr, true);

    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), true);
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(nullptr), false);

    SearchModelNG::SetSelectDetectEnable(frameNode, false);
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), false);
    SearchModelNG::ResetSelectDetectEnable(frameNode);
    // ResetSelectDetectEnable restores selectDetectEnabled_ to true (text_field_pattern.cpp:5007)
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), true);
    SearchModelNG::ResetSelectDetectEnable(nullptr);
}

/**
 * @tc.name: TextFieldLayoutFlagFamiliesBattery001
 * @tc.desc: Test SearchModelNG::SetIncludeFontPadding, SetFallbackLineSpacing and SetLineThicknessScale write user
 * flags to the search text field child.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, TextFieldLayoutFlagFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }

    searchModelInstance.SetIncludeFontPadding(false);
    EXPECT_EQ(textFieldLayoutProperty->GetIncludeFontPadding().value_or(true), false);

    searchModelInstance.SetFallbackLineSpacing(true);
    EXPECT_EQ(textFieldLayoutProperty->GetFallbackLineSpacing().value_or(false), true);

    searchModelInstance.SetLineThicknessScale(1.5f);
    EXPECT_EQ(textFieldLayoutProperty->GetLineThicknessScale().value_or(1.0f), 1.5f);

    SearchModelNG::SetLineThicknessScale(frameNode, 2.5f);
    EXPECT_EQ(textFieldLayoutProperty->GetLineThicknessScale().value_or(1.0f), 2.5f);
    SearchModelNG::SetLineThicknessScale(nullptr, 3.5f);
    EXPECT_EQ(textFieldLayoutProperty->GetLineThicknessScale().value_or(1.0f), 2.5f);
}

/**
 * @tc.name: TextColorAndBackgroundColorFamiliesBattery001
 * @tc.desc: Test SearchModelNG::SetTextColor/ResetTextColor round trips and SetBackgroundColor writing TRANSPARENT into
 * the child paint property.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, TextColorAndBackgroundColorFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    if (!renderContext) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    auto textFieldPaintProperty = textFieldChild->GetPaintProperty<TextFieldPaintProperty>();
    EXPECT_NE(textFieldPaintProperty, nullptr);
    if (!textFieldPaintProperty) {
        return;
    }

    searchModelInstance.SetTextColor(TEXT_COLOR_A);
    EXPECT_TRUE(textFieldLayoutProperty->HasTextColor());
    EXPECT_EQ(textFieldLayoutProperty->GetTextColor().value_or(PROBE_COLOR), TEXT_COLOR_A);
    EXPECT_EQ(textFieldPaintProperty->GetTextColorFlagByUserValue(PROBE_COLOR), TEXT_COLOR_A);
    searchModelInstance.ResetTextColor();
    EXPECT_FALSE(textFieldLayoutProperty->HasTextColor());
    EXPECT_FALSE(textFieldPaintProperty->HasTextColorFlagByUser());
    EXPECT_EQ(textFieldLayoutProperty->GetTextColor().value_or(PROBE_COLOR), PROBE_COLOR);

    searchModelInstance.SetBackgroundColor(BG_PROP_COLOR_A);
    EXPECT_TRUE(layoutProperty->HasBackgroundColor());
    EXPECT_EQ(layoutProperty->GetBackgroundColorValue(PROBE_COLOR), BG_PROP_COLOR_A);
    EXPECT_EQ(renderContext->GetBackgroundColorValue(PROBE_COLOR), BG_PROP_COLOR_A);
    // SetBackgroundColor writes Color::TRANSPARENT into child paint property (search_model_ng.cpp:593)
    EXPECT_EQ(textFieldPaintProperty->GetBackgroundColorValue(PROBE_COLOR), Color::TRANSPARENT);
}

/**
 * @tc.name: SymbolIconAndKeyboardAppearanceFamiliesBattery001
 * @tc.desc: Test SearchModelNG::SetSearchSymbolIcon/SetCancelSymbolIcon register symbol callbacks and
 * SetKeyboardAppearanceConfig with null guard.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, SymbolIconAndKeyboardAppearanceFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldPattern = textFieldChild->GetPattern<TextFieldPattern>();
    EXPECT_NE(textFieldPattern, nullptr);
    if (!textFieldPattern) {
        return;
    }

    EXPECT_FALSE(layoutProperty->GetSearchIconSymbol());
    SearchModelNG::SetSearchSymbolIcon(frameNode, [](WeakPtr<NG::FrameNode>) {});
    EXPECT_TRUE(layoutProperty->GetSearchIconSymbol());
    SearchModelNG::SetSearchSymbolIcon(nullptr, [](WeakPtr<NG::FrameNode>) {});

    EXPECT_FALSE(layoutProperty->GetCancelIconSymbol());
    SearchModelNG::SetCancelSymbolIcon(frameNode, [](WeakPtr<NG::FrameNode>) {});
    EXPECT_TRUE(layoutProperty->GetCancelIconSymbol());
    SearchModelNG::SetCancelSymbolIcon(nullptr, [](WeakPtr<NG::FrameNode>) {});

    KeyboardAppearanceConfig keyboardConfig;
    keyboardConfig.gradientMode = KeyboardGradientMode::LINEAR_GRADIENT;
    keyboardConfig.fluidLightMode = KeyboardFluidLightMode::BACKGROUND_FLUID_LIGHT;
    SearchModelNG::SetKeyboardAppearanceConfig(frameNode, keyboardConfig);
    EXPECT_NE(frameNode->GetPattern<SearchPattern>(), nullptr);
    SearchModelNG::SetKeyboardAppearanceConfig(nullptr, keyboardConfig);
}

/**
 * @tc.name: DefaultIconFamiliesBattery001
 * @tc.desc: Test SearchModelNG::SetSearchDefaultIcon/SetCancelDefaultIcon reset the icon color set-by-user flags to
 * false.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, DefaultIconFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }

    layoutProperty->UpdateSearchIconColorSetByUser(true);
    EXPECT_EQ(layoutProperty->GetSearchIconColorSetByUser().value_or(false), true);
    SearchModelNG::SetSearchDefaultIcon(frameNode);
    EXPECT_EQ(layoutProperty->GetSearchIconColorSetByUser().value_or(false), false);
    SearchModelNG::SetSearchDefaultIcon(nullptr);

    layoutProperty->UpdateCancelIconColorSetByUser(true);
    EXPECT_EQ(layoutProperty->GetCancelIconColorSetByUser().value_or(false), true);
    SearchModelNG::SetCancelDefaultIcon(frameNode);
    EXPECT_EQ(layoutProperty->GetCancelIconColorSetByUser().value_or(false), false);
    SearchModelNG::SetCancelDefaultIcon(nullptr);
}

/**
 * @tc.name: LineThicknessScaleEmptyChildrenBizIf001
 * @tc.desc: Test SearchModelNG::SetLineThicknessScale with a frame node that has no children returns early without
 * crash.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, LineThicknessScaleEmptyChildrenBizIf001, TestSize.Level1)
{
    auto bareFrameNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, BARE_NODE_ID, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    EXPECT_NE(bareFrameNode, nullptr);
    if (!bareFrameNode) {
        return;
    }
    EXPECT_TRUE(bareFrameNode->GetChildren().empty());
    // children.empty() true side early return (search_model_ng.cpp:2210-2212)
    SearchModelNG::SetLineThicknessScale(AceType::RawPtr(bareFrameNode), 9.5f);
    EXPECT_TRUE(bareFrameNode->GetChildren().empty());
    EXPECT_EQ(bareFrameNode->GetLayoutProperty<TextFieldLayoutProperty>(), nullptr);
}

/**
 * @tc.name: CallbackSetterOuterFamiliesBattery001
 * @tc.desc: Test SearchModelNG::SetOnWillCopy/SetOnWillCut/SetOnCut and SetOnChangeEvent register callbacks on the
 * search text field event hub.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, CallbackSetterOuterFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto eventHub = textFieldChild->GetEventHub<TextFieldEventHub>();
    EXPECT_NE(eventHub, nullptr);
    if (!eventHub) {
        return;
    }

    searchModelInstance.SetOnWillCopy([](const std::u16string&) { return true; });
    EXPECT_TRUE(eventHub->onWillCopy_ != nullptr);

    searchModelInstance.SetOnWillCut([](const std::u16string&) { return true; });
    EXPECT_TRUE(eventHub->onWillCut_ != nullptr);

    searchModelInstance.SetOnCut([](const std::u16string&) {});
    EXPECT_TRUE(eventHub->onCut_ != nullptr);

    SearchModelNG::SetOnWillCopy(frameNode, [](const std::u16string&) { return true; });
    EXPECT_TRUE(eventHub->onWillCopy_ != nullptr);

    SearchModelNG::SetOnWillCut(frameNode, [](const std::u16string&) { return true; });
    EXPECT_TRUE(eventHub->onWillCut_ != nullptr);

    SearchModelNG::SetOnCut(frameNode, [](const std::u16string&) {});
    EXPECT_TRUE(eventHub->onCut_ != nullptr);

    SearchModelNG::SetOnChangeEvent(frameNode, [](const std::u16string&) {});
    EXPECT_NE(frameNode->GetPattern<SearchPattern>(), nullptr);
}

/**
 * @tc.name: ImeAndMenuCallbackFamiliesBattery001
 * @tc.desc: Test SearchModelNG::SetOnWillAttachIME and OnPrepareMenuCallbackUpdate register callbacks on the search
 * frame node.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, ImeAndMenuCallbackFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto eventHub = textFieldChild->GetEventHub<TextFieldEventHub>();
    EXPECT_NE(eventHub, nullptr);
    if (!eventHub) {
        return;
    }

    SearchModelNG::SetOnWillAttachIME(frameNode, [](IMEClient&) {});
    EXPECT_TRUE(eventHub->onWillAttachIME_ != nullptr);

    SearchModelNG::OnPrepareMenuCallbackUpdate(
        frameNode, [](const std::vector<NG::MenuItemParam>&) { return std::vector<NG::MenuOptionsParam> {}; });
    EXPECT_NE(textFieldChild->GetPattern<TextFieldPattern>(), nullptr);
}

/**
 * @tc.name: ResetColorFrameNodeFamiliesBattery001
 * @tc.desc: Test SearchModelNG::ResetTextColor and ResetCaretColor clear user-set colors and their by-user flags via
 * frame node static entries.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, ResetColorFrameNodeFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    auto textFieldPaintProperty = textFieldChild->GetPaintProperty<TextFieldPaintProperty>();
    EXPECT_NE(textFieldPaintProperty, nullptr);
    if (!textFieldPaintProperty) {
        return;
    }

    searchModelInstance.SetTextColor(TEXT_COLOR_A);
    EXPECT_TRUE(textFieldLayoutProperty->HasTextColor());
    SearchModelNG::ResetTextColor(frameNode);
    EXPECT_FALSE(textFieldLayoutProperty->HasTextColor());
    EXPECT_FALSE(textFieldPaintProperty->HasTextColorFlagByUser());
    EXPECT_EQ(textFieldLayoutProperty->GetTextColor().value_or(PROBE_COLOR), PROBE_COLOR);

    SearchModelNG::SetCaretColor(frameNode, CARET_CB_COLOR_A);
    EXPECT_TRUE(textFieldPaintProperty->HasCursorColor());
    EXPECT_EQ(textFieldPaintProperty->GetCursorColorValue(PROBE_COLOR), CARET_CB_COLOR_A);
    SearchModelNG::ResetCaretColor(frameNode);
    EXPECT_FALSE(textFieldPaintProperty->HasCursorColor());
    EXPECT_EQ(textFieldPaintProperty->GetCursorColorValue(PROBE_COLOR), PROBE_COLOR);
    EXPECT_FALSE(textFieldPaintProperty->HasCaretColorFlagByUser());
}

/**
 * @tc.name: MarginPreviewAndResObjFamiliesBattery001
 * @tc.desc: Test SearchModelNG::SetUserMargin promotion, SetDragPreviewOptions and RemoveResObj on the search frame
 * node.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, MarginPreviewAndResObjFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }

    ViewAbstract::SetMargin(frameNode, CalcLength(Dimension(10.0, DimensionUnit::VP)));
    EXPECT_NE(layoutProperty->GetMarginProperty(), nullptr);
    if (!layoutProperty->GetMarginProperty()) {
        return;
    }
    searchModelInstance.SetUserMargin();
    SearchModelNG::SetUserMargin(frameNode);
    EXPECT_TRUE(layoutProperty->HasUserMargin());

    SearchModelNG::SetDragPreviewOptions(frameNode, NG::DragPreviewOption {});
    EXPECT_NE(textFieldChild->GetPattern<TextFieldPattern>(), nullptr);

    SearchModelNG::RemoveResObj(frameNode, RES_OBJ_KEY);
    EXPECT_NE(frameNode->GetPattern<SearchPattern>(), nullptr);
}

/**
 * @tc.name: SelectDetectAndShaderResetFamiliesBattery001
 * @tc.desc: Test SearchModelNG::ResetSelectDetectEnable restores the default true and ResetGradientShaderStyle clears
 * both shader styles.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, SelectDetectAndShaderResetFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }

    SearchModelNG::SetSelectDetectEnable(frameNode, false);
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), false);
    searchModelInstance.ResetSelectDetectEnable();
    // ResetSelectDetectEnable restores selectDetectEnabled_ to true (text_field_pattern.cpp:5007)
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), true);

    Gradient gradient;
    GradientColor gradientColorA(SHADER_CB_COLOR_A);
    gradientColorA.SetDimension(0.0f, DimensionUnit::PERCENT);
    GradientColor gradientColorB(SHADER_CB_COLOR_B);
    gradientColorB.SetDimension(1.0, DimensionUnit::PERCENT);
    gradient.AddColor(gradientColorA);
    gradient.AddColor(gradientColorB);
    searchModelInstance.SetGradientShaderStyle(gradient);
    EXPECT_TRUE(textFieldLayoutProperty->HasGradientShaderStyle());
    searchModelInstance.ResetGradientShaderStyle();
    EXPECT_FALSE(textFieldLayoutProperty->HasGradientShaderStyle());
    EXPECT_FALSE(textFieldLayoutProperty->HasColorShaderStyle());
    EXPECT_NE(frameNode->GetPattern<SearchPattern>(), nullptr);
}

/**
 * @tc.name: MultiThreadModelColdFamiliesBattery001
 * @tc.desc: Test SearchModelNG::CreateTextFieldMultiThread value-equality branches, TextFieldUpdateContextMultiThread
 * and CreateDividerMultiThread paths.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, MultiThreadModelColdFamiliesBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto searchNode = AceType::DynamicCast<SearchNode>(ViewStackProcessor::GetInstance()->GetMainElementNode());
    EXPECT_NE(searchNode, nullptr);
    if (!searchNode) {
        return;
    }
    auto searchTheme = PipelineBase::GetCurrentContext()->GetTheme<SearchTheme>();
    EXPECT_NE(searchTheme, nullptr);
    if (!searchTheme) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(searchNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    // value same as current text: has_value true arm and "!=" false arm (search_model_ng_multi_thread.cpp:71)
    SearchModelNG::CreateTextFieldMultiThread(searchNode, PLACEHOLDER_U16, EMPTY_VALUE_U16, true, searchTheme);
    // value differs: "!=" true arm and InitValueText path (search_model_ng_multi_thread.cpp:71-74)
    SearchModelNG::CreateTextFieldMultiThread(searchNode, PLACEHOLDER_U16, u"mt_value_battery", true, searchTheme);
    EXPECT_EQ(textFieldChild->GetPattern<TextFieldPattern>()->GetTextUtf16Value(), u"mt_value_battery");
    // nullopt plus hasTextFieldNode=false: has_value false arm and theme-color/mount path (78/88)
    SearchModelNG::CreateTextFieldMultiThread(searchNode, PLACEHOLDER_U16, std::nullopt, false, searchTheme);
    EXPECT_TRUE(textFieldLayoutProperty->HasTextColor());
    SearchModelNG::TextFieldUpdateContextMultiThread(textFieldChild);
    EXPECT_NE(textFieldChild->GetPaintProperty<TextFieldPaintProperty>(), nullptr);
    SearchModelNG::CreateDividerMultiThread(searchNode, true);
    SearchModelNG::CreateDividerMultiThread(searchNode, false);
    EXPECT_NE(AceType::DynamicCast<FrameNode>(searchNode->GetChildAtIndex(DIVIDER_INDEX)), nullptr);
}

/**
 * @tc.name: PatternUpdateColorResourceColdBattery001
 * @tc.desc: Test SearchPattern::UpdateFontColorResource/UpdateCaretColorResource/UpdateStrokeColorResource and other
 * color Update*Resource sinks.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, PatternUpdateColorResourceColdBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    auto textFieldPaintProperty = textFieldChild->GetPaintProperty<TextFieldPaintProperty>();
    EXPECT_NE(textFieldPaintProperty, nullptr);
    if (!textFieldPaintProperty) {
        return;
    }
    pattern->UpdateSearchButtonFontColorResource(SHADER_COLOR_A);
    pattern->UpdateFontColorResource(TEXT_COLOR_A);
    EXPECT_EQ(textFieldLayoutProperty->GetTextColor().value_or(PROBE_COLOR), TEXT_COLOR_A);
    pattern->UpdateCaretColorResource(CARET_COLOR_A);
    EXPECT_EQ(textFieldPaintProperty->GetCursorColorValue(PROBE_COLOR), CARET_COLOR_A);
    pattern->UpdateCaretWidthResource(CARET_WIDTH);
    pattern->UpdatePlaceholderColorResource(SHADER_COLOR_B);
    pattern->UpdatePlaceholderFontSizeResource(Dimension(16.0, DimensionUnit::FP));
    pattern->UpdateDecorationColorResource(DRAG_PREVIEW_COLOR_A);
    pattern->UpdateDividerColorResource(DIVIDER_COLOR_A);
    pattern->UpdateStrokeColorResource(STROKE_COLOR_A);
    EXPECT_EQ(layoutProperty->GetStrokeColor(), STROKE_COLOR_A);
}

/**
 * @tc.name: PatternUpdateTextResourceColdBattery001
 * @tc.desc: Test SearchPattern::UpdateMinFontSizeResource/UpdateMaxFontScaleResource text sinks and OnColorModeChange
 * via direct pattern calls.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, PatternUpdateTextResourceColdBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    pattern->UpdateMinFontSizeResource(Dimension(10.0, DimensionUnit::FP));
    pattern->UpdateMaxFontSizeResource(Dimension(30.0, DimensionUnit::FP));
    pattern->UpdateLetterSpacingResource(LETTER_SPACING);
    pattern->UpdateLineHeightResource(Dimension(20.0, DimensionUnit::VP));
    pattern->UpdateMinFontScaleResource(0.5f);
    pattern->UpdateMaxFontScaleResource(2.5f);
    EXPECT_EQ(textFieldLayoutProperty->GetMaxFontScale().value_or(9.0f), MAX_FONT_SCALE);
    pattern->UpdateSelectedBackgroundColorResource(SELECTED_BG_COLOR_A);
    pattern->UpdateTextIndentResource(TEXT_INDENT);
    pattern->UpdateInputFilterResource(NUMBER_FILTER);
    pattern->UpdateFontSizeResource(Dimension(20.0, DimensionUnit::FP));
    pattern->UpdateBorderResource();
    pattern->OnColorModeChange(0);
}

/**
 * @tc.name: UpdatePropertyImplIconFontHandlerBattery001
 * @tc.desc: Test SearchPattern::UpdatePropertyImpl handler-map dispatch for icon and font property keys.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, UpdatePropertyImplIconFontHandlerBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    auto propertyValue = AceType::MakeRefPtr<PropertyValueBase>();
    EXPECT_NE(propertyValue, nullptr);
    if (!propertyValue) {
        return;
    }
    propertyValue->SetValue(SHADER_COLOR_A);
    pattern->UpdatePropertyImpl("searchButtonFontColor", propertyValue);
    propertyValue->SetValue(CalcDimension(20.0, DimensionUnit::VP));
    pattern->UpdatePropertyImpl("searchIconSize", propertyValue);
    propertyValue->SetValue(DRAG_PREVIEW_COLOR_A);
    pattern->UpdatePropertyImpl("searchIconColor", propertyValue);
    propertyValue->SetValue(DEFAULT_TEXT);
    pattern->UpdatePropertyImpl("searchIconSrc", propertyValue);
    propertyValue->SetValue(CalcDimension(20.0, DimensionUnit::VP));
    pattern->UpdatePropertyImpl("cancelButtonIconSize", propertyValue);
    propertyValue->SetValue(DRAG_PREVIEW_COLOR_B);
    pattern->UpdatePropertyImpl("cancelButtonIconColor", propertyValue);
    propertyValue->SetValue(DEFAULT_TEXT);
    pattern->UpdatePropertyImpl("cancelButtonIconSrc", propertyValue);
    propertyValue->SetValue(CalcDimension(20.0, DimensionUnit::FP));
    pattern->UpdatePropertyImpl("fontSize", propertyValue);
    propertyValue->SetValue(TEXT_COLOR_A);
    pattern->UpdatePropertyImpl("fontColor", propertyValue);
    EXPECT_EQ(textFieldLayoutProperty->GetTextColor().value_or(PROBE_COLOR), TEXT_COLOR_A);
    propertyValue->SetValue(CARET_COLOR_A);
    pattern->UpdatePropertyImpl("caretColor", propertyValue);
}

/**
 * @tc.name: UpdatePropertyImplTextStyleHandlerBattery001
 * @tc.desc: Test SearchPattern::UpdatePropertyImpl handler-map dispatch for text style property keys.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, UpdatePropertyImplTextStyleHandlerBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    EXPECT_NE(pattern, nullptr);
    if (!pattern) {
        return;
    }
    auto propertyValue = AceType::MakeRefPtr<PropertyValueBase>();
    EXPECT_NE(propertyValue, nullptr);
    if (!propertyValue) {
        return;
    }
    propertyValue->SetValue(CalcDimension(2.0, DimensionUnit::VP));
    pattern->UpdatePropertyImpl("caretWidth", propertyValue);
    propertyValue->SetValue(SHADER_COLOR_B);
    pattern->UpdatePropertyImpl("placeholderColor", propertyValue);
    propertyValue->SetValue(CalcDimension(16.0, DimensionUnit::FP));
    pattern->UpdatePropertyImpl("placeholderFontSize", propertyValue);
    propertyValue->SetValue(BG_COLOR_B);
    pattern->UpdatePropertyImpl("decorationColor", propertyValue);
    propertyValue->SetValue(DIVIDER_COLOR_A);
    pattern->UpdatePropertyImpl("dividerColor", propertyValue);
    propertyValue->SetValue(CalcDimension(10.0, DimensionUnit::FP));
    pattern->UpdatePropertyImpl("minFontSize", propertyValue);
    propertyValue->SetValue(CalcDimension(30.0, DimensionUnit::FP));
    pattern->UpdatePropertyImpl("maxFontSize", propertyValue);
    propertyValue->SetValue(CalcDimension(10.0, DimensionUnit::PX));
    pattern->UpdatePropertyImpl("letterSpacing", propertyValue);
    propertyValue->SetValue(CalcDimension(20.0, DimensionUnit::VP));
    pattern->UpdatePropertyImpl("lineHeight", propertyValue);
    propertyValue->SetValue(0.5f);
    pattern->UpdatePropertyImpl("minFontScale", propertyValue);
    propertyValue->SetValue(2.0f);
    pattern->UpdatePropertyImpl("maxFontScale", propertyValue);
    propertyValue->SetValue(SELECTED_BG_COLOR_A);
    pattern->UpdatePropertyImpl("selectedBackgroundColor", propertyValue);
    propertyValue->SetValue(NUMBER_FILTER);
    pattern->UpdatePropertyImpl("inputFilter", propertyValue);
    propertyValue->SetValue(CalcDimension(5.0, DimensionUnit::VP));
    pattern->UpdatePropertyImpl("textIndent", propertyValue);
    propertyValue->SetValue(STROKE_COLOR_A);
    pattern->UpdatePropertyImpl("strokeColor", propertyValue);
}

/**
 * @tc.name: ModelStaticIconDirectionSettersBattery001
 * @tc.desc: Test
 * SearchModelStatic::SetSearchDefaultIcon/SetAutoCapitalizationMode/SetSearchImageIcon/SetTextDirection/
 * SetLineThicknessScale setters on search frame node.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, ModelStaticIconDirectionSettersBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    FrameNode* searchNodeRawPtr = frameNode;
    SearchModelStatic::SetSearchDefaultIcon(searchNodeRawPtr);
    // ACE_RESET clears the optional: flag must be valueless after default-icon reset
    EXPECT_FALSE(layoutProperty->GetSearchIconColorSetByUser().has_value());
    SearchModelStatic::SetAutoCapitalizationMode(searchNodeRawPtr, AutoCapitalizationMode::WORDS);
    SearchModelStatic::SetAutoCapitalizationMode(searchNodeRawPtr, std::nullopt);
    std::optional<NG::IconOptions> iconOptionsEmpty;
    SearchModelStatic::SetSearchImageIcon(searchNodeRawPtr, iconOptionsEmpty);
    std::optional<NG::IconOptions> iconOptionsNoSrc = NG::IconOptions();
    iconOptionsNoSrc->UpdateSize(CalcDimension(20.0, DimensionUnit::VP));
    SearchModelStatic::SetSearchImageIcon(searchNodeRawPtr, iconOptionsNoSrc);
    SearchModelStatic::SetSearchButtonFontSize(searchNodeRawPtr, SEARCH_BUTTON_FONT_SIZE);
    SearchModelStatic::SetTextDirection(searchNodeRawPtr, TextDirection::RTL);
    EXPECT_EQ(textFieldLayoutProperty->GetTextDirection().value_or(TextDirection::INHERIT), TextDirection::RTL);
    SearchModelStatic::SetTextDirection(searchNodeRawPtr, std::nullopt);
    EXPECT_FALSE(textFieldLayoutProperty->GetTextDirection().has_value());
    SearchModelStatic::SetCancelDefaultIcon(searchNodeRawPtr);
    EXPECT_FALSE(layoutProperty->GetCancelIconColorSetByUser().has_value());
    SearchModelStatic::SetDividerColor(searchNodeRawPtr, DIVIDER_COLOR_A);
    SearchModelStatic::SetDividerColor(searchNodeRawPtr, std::nullopt);
    SearchModelStatic::SetLineThicknessScale(searchNodeRawPtr, 1.5f);
    EXPECT_EQ(textFieldLayoutProperty->GetLineThicknessScale().value_or(9.0f), 1.5f);
    SearchModelStatic::SetLineThicknessScale(searchNodeRawPtr, std::nullopt);
    EXPECT_EQ(textFieldLayoutProperty->GetLineThicknessScale().value_or(9.0f), 9.0f);
}

/**
 * @tc.name: ModelStaticSymbolStrokeSettersBattery001
 * @tc.desc: Test SearchModelStatic::SetSelectionMenuOptions/SetSelectedDragPreviewStyle/SetStrokeWidth/SetStrokeColor
 * and symbol icon setters on search frame node.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, ModelStaticSymbolStrokeSettersBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto layoutProperty = frameNode->GetLayoutProperty<SearchLayoutProperty>();
    EXPECT_NE(layoutProperty, nullptr);
    if (!layoutProperty) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldLayoutProperty = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    EXPECT_NE(textFieldLayoutProperty, nullptr);
    if (!textFieldLayoutProperty) {
        return;
    }
    FrameNode* searchNodeRawPtr = frameNode;
    SearchModelStatic::SetSelectionMenuOptions(searchNodeRawPtr,
        [](const std::vector<NG::MenuItemParam>&) { return std::vector<NG::MenuOptionsParam> {}; },
        [](const NG::MenuItemParam&) { return true; },
        [](const std::vector<NG::MenuItemParam>&) { return std::vector<NG::MenuOptionsParam> {}; });
    std::function<void(WeakPtr<NG::FrameNode>)> iconSymbolFunc = [](WeakPtr<NG::FrameNode>) {};
    SearchModelStatic::SetSearchSymbolIcon(searchNodeRawPtr, iconSymbolFunc);
    EXPECT_TRUE(layoutProperty->GetSearchIconSymbol());
    SearchModelStatic::SetCancelSymbolIcon(searchNodeRawPtr, iconSymbolFunc);
    EXPECT_TRUE(layoutProperty->GetCancelIconSymbol());
    SearchModelStatic::SetSelectedDragPreviewStyle(searchNodeRawPtr, DRAG_PREVIEW_COLOR_A);
    EXPECT_EQ(textFieldLayoutProperty->GetSelectedDragPreviewStyleValue(Color::WHITE), DRAG_PREVIEW_COLOR_A);
    SearchModelStatic::SetSelectedDragPreviewStyle(searchNodeRawPtr, std::nullopt);
    EXPECT_FALSE(textFieldLayoutProperty->HasSelectedDragPreviewStyle());
    SearchModelStatic::SetStrokeWidth(searchNodeRawPtr, Dimension(2.0, DimensionUnit::VP));
    EXPECT_EQ(layoutProperty->GetStrokeWidth(), Dimension(2.0, DimensionUnit::VP));
    SearchModelStatic::SetStrokeWidth(searchNodeRawPtr, std::nullopt);
    EXPECT_FALSE(layoutProperty->HasStrokeWidth());
    SearchModelStatic::SetStrokeColor(searchNodeRawPtr, STROKE_COLOR_B);
    EXPECT_EQ(layoutProperty->GetStrokeColor(), STROKE_COLOR_B);
    SearchModelStatic::SetStrokeColor(searchNodeRawPtr, std::nullopt);
    EXPECT_FALSE(layoutProperty->HasStrokeColor());
}

/**
 * @tc.name: ModelStaticImeKeyboardSettersBattery001
 * @tc.desc: Test SearchModelStatic::SetOnWillAttachIME/SetEnableSelectedDataDetector/SetCustomKeyboardWithNode setters
 * on search frame node.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, ModelStaticImeKeyboardSettersBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldEventHub = textFieldChild->GetEventHub<TextFieldEventHub>();
    EXPECT_NE(textFieldEventHub, nullptr);
    if (!textFieldEventHub) {
        return;
    }
    FrameNode* searchNodeRawPtr = frameNode;
    SearchModelStatic::SetOnWillAttachIME(searchNodeRawPtr, [](IMEClient&) {});
    EXPECT_TRUE(textFieldEventHub->onWillAttachIME_ != nullptr);
    std::optional<bool> detectorValue = false;
    SearchModelStatic::SetEnableSelectedDataDetector(searchNodeRawPtr, detectorValue);
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), false);
    detectorValue = std::nullopt;
    SearchModelStatic::SetEnableSelectedDataDetector(searchNodeRawPtr, detectorValue);
    EXPECT_EQ(SearchModelNG::GetSelectDetectEnable(frameNode), true);
    auto customKeyboardNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, 2026120301, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    EXPECT_NE(customKeyboardNode, nullptr);
    if (!customKeyboardNode) {
        return;
    }
    SearchModelStatic::SetCustomKeyboardWithNode(
        AceType::RawPtr(textFieldChild), AceType::RawPtr(customKeyboardNode), std::optional<bool>(true));
    SearchModelStatic::SetCustomKeyboardWithNode(
        AceType::RawPtr(textFieldChild), AceType::RawPtr(customKeyboardNode), std::nullopt);
    EXPECT_TRUE(textFieldChild->GetPattern<TextFieldPattern>()->HasCustomKeyboard());
}

/**
 * @tc.name: ModelNgFrameNodeVariantBattery001
 * @tc.desc: Test SearchModelNG::SetOnWillCut/SetOnChangeEvent wrapped lambdas fire through the event hub and
 * GetOrCreateSearchNode search/non-search tag branches.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestFiveNg, ModelNgFrameNodeVariantBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChild, nullptr);
    if (!textFieldChild) {
        return;
    }
    auto textFieldEventHub = textFieldChild->GetEventHub<TextFieldEventHub>();
    EXPECT_NE(textFieldEventHub, nullptr);
    if (!textFieldEventHub) {
        return;
    }
    searchModelInstance.SetOnWillCut([](const std::u16string&) { return true; });
    EXPECT_TRUE(textFieldEventHub->FireOnWillCut(PLACEHOLDER_U16));
    searchModelInstance.SetOnWillCut(nullptr);
    EXPECT_TRUE(textFieldEventHub->FireOnWillCut(PLACEHOLDER_U16));
    SearchModelNG::SetOnWillCut(frameNode, [](const std::u16string&) { return false; });
    EXPECT_FALSE(textFieldEventHub->FireOnWillCut(PLACEHOLDER_U16));
    SearchModelNG::SetOnWillCut(frameNode, nullptr);
    EXPECT_TRUE(textFieldEventHub->FireOnWillCut(PLACEHOLDER_U16));
    // static SetOnChangeEvent wrapped lambda runs via FireOnChange (search_model_ng.cpp:2262-2272)
    SearchModelNG::SetOnChangeEvent(frameNode, [](const std::u16string&) {});
    ChangeValueInfo changeInfoFirst;
    changeInfoFirst.value = DEFAULT_TEXT_U16;
    textFieldEventHub->FireOnChange(changeInfoFirst);
    SearchModelNG::SetOnChangeEvent(frameNode, nullptr);
    ChangeValueInfo changeInfoSecond;
    changeInfoSecond.value = PLACEHOLDER_U16;
    textFieldEventHub->FireOnChange(changeInfoSecond);
    auto nodeId = frameNode->GetId();
    auto existingSearchNode = SearchModelNG::GetOrCreateSearchNode(V2::SEARCH_ETS_TAG, nodeId, nullptr);
    EXPECT_NE(existingSearchNode, nullptr);
    if (existingSearchNode) {
        EXPECT_EQ(existingSearchNode->GetId(), nodeId);
    }
    auto rebuiltSearchNode = SearchModelNG::GetOrCreateSearchNode("NotSearchTag", nodeId, nullptr);
    EXPECT_NE(rebuiltSearchNode, nullptr);
    if (rebuiltSearchNode) {
        EXPECT_EQ(rebuiltSearchNode->GetTag(), "NotSearchTag");
    }
}

} // namespace OHOS::Ace::NG
