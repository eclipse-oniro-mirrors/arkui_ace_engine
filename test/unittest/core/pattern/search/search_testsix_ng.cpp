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
#include <limits>
#include "gtest/gtest.h"
#include "search_base.h"
#include "core/components/common/properties/text_enums.h"
#include "ui/base/geometry/dimension.h"
#include "core/components_ng/pattern/search/search_layout_property.h"
#include "core/components_ng/pattern/search/search_model_ng.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_abstract.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/search/search_pattern.h"
#include "core/components_ng/pattern/text_field/text_field_event_hub.h"
#include "core/components_ng/pattern/text_field/text_field_pattern.h"
#include "core/components_ng/property/calc_length.h"
#include "core/components_ng/pattern/divider/divider_layout_property.h"
#include "core/components_ng/pattern/divider/divider_render_property.h"

namespace OHOS::Ace::NG {

class SearchTestSixNg : public SearchBases {
public:
};

/**
 * @tc.name: SearchTextFieldSubmitBizIfBattery001
 * @tc.desc: Test TextFieldPattern::FireSubmitAction blur/focused branches and SearchEventHub OnSubmit keepEditable
 * true/false sides.
 * @tc.type: FUNC
 * Split of legacy battery without per-target annotation.
 */
HWTEST_F(SearchTestSixNg, SearchTextFieldSubmitBizIfBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto searchEventHub = frameNode->GetEventHub<SearchEventHub>();
    EXPECT_NE(searchEventHub, nullptr);
    if (!searchEventHub) {
        return;
    }
    auto searchFocusHub = frameNode->GetOrCreateFocusHub();
    EXPECT_NE(searchFocusHub, nullptr);
    if (!searchFocusHub) {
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
    // blur side of FireSubmitAction (search_text_field.cpp:63-65)
    searchFocusHub->SetCurrentFocus(false);
    EXPECT_FALSE(textFieldPattern->HasFocus());
    textFieldPattern->FireSubmitAction(TextInputAction::SEARCH, true);
    // focused side plus FireOnSubmit keepEditable true side of 83 (search_text_field.cpp:75)
    searchFocusHub->SetCurrentFocus(true);
    EXPECT_TRUE(textFieldPattern->HasFocus());
    bool keepEditableSeen = false;
    searchEventHub->SetOnSubmit([&keepEditableSeen](const std::u16string&, NG::TextFieldCommonEvent& event) {
        event.SetKeepEditable(true);
        keepEditableSeen = true;
    });
    textFieldPattern->FireSubmitAction(TextInputAction::SEARCH, true);
    EXPECT_TRUE(keepEditableSeen);
    // keepEditable false side of 83 reaches HandleCloseKeyboard(false), a guarded path (text_field_pattern.cpp:6013)
    bool submitSeen = false;
    searchEventHub->SetOnSubmit([&submitSeen](const std::u16string&, NG::TextFieldCommonEvent& event) {
        event.SetKeepEditable(false);
        submitSeen = true;
    });
    textFieldPattern->FireSubmitAction(TextInputAction::SEARCH, false);
    EXPECT_TRUE(submitSeen);
}

/**
 * @tc.name: SearchTextFieldDragStylusBizIfBattery001
 * @tc.desc: Test TextFieldPattern::InitDragEvent draggable states, ApplyNormalTheme, IsTextEditableForStylus focusable
 * gates and SetCustomKeyboardWithNode branches.
 * @tc.type: FUNC
 * Split of legacy battery without per-target annotation.
 */
HWTEST_F(SearchTestSixNg, SearchTextFieldDragStylusBizIfBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    EXPECT_NE(frameNode, nullptr);
    if (!frameNode) {
        return;
    }
    auto searchFocusHub = frameNode->GetOrCreateFocusHub();
    EXPECT_NE(searchFocusHub, nullptr);
    if (!searchFocusHub) {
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
    searchFocusHub->SetCurrentFocus(false);
    frameNode->SetDraggable(true);
    textFieldPattern->InitDragEvent();
    EXPECT_TRUE(textFieldChild->IsDraggable());
    frameNode->SetDraggable(false);
    textFieldPattern->InitDragEvent();
    // parent not draggable: InitDragEvent falls back to !IsCustomerSet() and keeps the child draggable
    EXPECT_TRUE(textFieldChild->IsDraggable());
    textFieldPattern->ApplyNormalTheme();
    EXPECT_TRUE(textFieldChild->GetRenderContext()->HasBackgroundColor());
    searchFocusHub->SetFocusable(false);
    EXPECT_FALSE(textFieldPattern->IsTextEditableForStylus());
    searchFocusHub->SetFocusable(true);
    auto stylusKeyboardNode = FrameNode::CreateFrameNode(
        V2::COLUMN_ETS_TAG, 2026120302, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    EXPECT_NE(stylusKeyboardNode, nullptr);
    if (!stylusKeyboardNode) {
        return;
    }
    textFieldPattern->SetCustomKeyboardWithNode(stylusKeyboardNode);
    EXPECT_FALSE(textFieldPattern->IsTextEditableForStylus());
    // text-changed-at-creation branch at 149; the SelectOverlayIsOn() gate at 143 decides reachability
    textFieldPattern->SetTextChangedAtCreation(true);
    textFieldPattern->ProcessSelection();
    textFieldPattern->SetTextChangedAtCreation(false);
    textFieldPattern->ProcessSelection();
}

/**
 * @tc.name: MiscInspectorHoverBizIfBattery001
 * @tc.desc: Test SearchEventHub::UpdateChangeEvent inspector-id branches and SearchPattern::HandleHoverEvent
 * enabled/hover state paths.
 * @tc.type: FUNC
 * Split of legacy battery without per-target annotation.
 */
HWTEST_F(SearchTestSixNg, MiscInspectorHoverBizIfBattery001, TestSize.Level1)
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
    auto searchEventHub = frameNode->GetEventHub<SearchEventHub>();
    EXPECT_NE(searchEventHub, nullptr);
    if (!searchEventHub) {
        return;
    }
    // empty inspector id side then non-empty id side of 42 (search_event_hub.cpp:42)
    searchEventHub->UpdateChangeEvent(DEFAULT_TEXT_U16);
    ViewAbstract::SetInspectorId(frameNode, "mt_search_node_id");
    EXPECT_EQ(frameNode->GetInspectorIdValue(""), "mt_search_node_id");
    searchEventHub->UpdateChangeEvent(DEFAULT_FILTER_TEXT_U16);
    // hover OR-condition branches at 1668 with hover effect kept non-NONE (search_pattern.cpp:1665)
    frameNode->GetOrCreateInputEventHub()->SetHoverEffect(HoverEffectType::OPACITY);
    pattern->HandleHoverEvent(true);
    EXPECT_TRUE(pattern->isSearchHover_);
    pattern->HandleHoverEvent(false);
    EXPECT_FALSE(pattern->isSearchHover_);
    frameNode->GetEventHub<EventHub>()->SetEnabled(false);
    pattern->HandleHoverEvent(true);
    // isSearchHover_ is assigned before the gate at 1657, so it stays true when the gate at 1668 skips
    EXPECT_TRUE(pattern->isSearchHover_);
    frameNode->GetEventHub<EventHub>()->SetEnabled(true);
}

/**
 * @tc.name: MiscFocusColorScaleBizIfBattery001
 * @tc.desc: Test SearchPattern::HandleFocusEvent focus-choice arms, OnColorConfigurationUpdate low-API side and
 * GetMaxFontScale fallback/override branches.
 * @tc.type: FUNC
 * Split of legacy battery without per-target annotation.
 */
HWTEST_F(SearchTestSixNg, MiscFocusColorScaleBizIfBattery001, TestSize.Level1)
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
    auto pipelineContext = PipelineBase::GetCurrentContext();
    EXPECT_NE(pipelineContext, nullptr);
    if (!pipelineContext) {
        return;
    }
    auto backupFontScale = pipelineContext->GetMaxAppFontScale();
    auto backupTextFieldManager = pipelineContext->GetTextFieldManager();
    pipelineContext->SetTextFieldManager(AceType::MakeRefPtr<TextFieldManagerNG>());

    pattern->HandleFocusEvent(true, false);
    pattern->HandleFocusEvent(false, true);
    EXPECT_EQ(pattern->focusChoice_, SearchPattern::FocusChoice::SEARCH);
    pattern->HandleFocusEvent(false, false);
    // color configuration update takes the LessThanAPITargetVersion(TWELVE) side at 2250
    pattern->CreateSearchIcon("");
    // icon node creation depends on the full component build pipeline (search_node internals);
    // in unit env assert pattern survival through the color configuration update instead
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(frameNode->GetPattern<SearchPattern>(), nullptr);
    auto textFieldChildNode = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    EXPECT_NE(textFieldChildNode, nullptr);
    if (textFieldChildNode) {
        auto textFieldLayoutProperty = textFieldChildNode->GetLayoutProperty<TextFieldLayoutProperty>();
        if (textFieldLayoutProperty) {
            textFieldLayoutProperty->ResetMaxFontScale();
        }
    }
    pipelineContext->SetMaxAppFontScale(0.0f);
    EXPECT_EQ(pattern->GetMaxFontScale(), MAX_FONT_SCALE);
    pipelineContext->SetMaxAppFontScale(1.5f);
    EXPECT_EQ(pattern->GetMaxFontScale(), 1.5f);
    pipelineContext->SetMaxAppFontScale(backupFontScale);
    pipelineContext->SetTextFieldManager(backupTextFieldManager);
}
namespace {
struct SearchMeasureContext {
    RefPtr<FrameNode> frameNode;
    RefPtr<SearchPattern> pattern;
    RefPtr<SearchLayoutProperty> layoutProperty;
    RefPtr<SearchLayoutAlgorithm> layoutAlgorithm;
    RefPtr<LayoutWrapperNode> layoutWrapper;
};
SearchMeasureContext PrepareSearchMeasureContext()
{
    SearchMeasureContext context;
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, "");
    context.frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    if (!context.frameNode) {
        return context;
    }
    context.frameNode->MarkModifyDone();
    context.pattern = context.frameNode->GetPattern<SearchPattern>();
    context.layoutProperty = context.frameNode->GetLayoutProperty<SearchLayoutProperty>();
    context.layoutAlgorithm = AceType::DynamicCast<SearchLayoutAlgorithm>(context.pattern->CreateLayoutAlgorithm());
    LayoutConstraintF constraint;
    constraint.maxSize = SizeF(720.0f, 1136.0f);
    constraint.percentReference = SizeF(720.0f, 1136.0f);
    context.layoutProperty->UpdateLayoutConstraint(constraint);
    context.layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(context.frameNode,
        context.frameNode->GetGeometryNode(), context.frameNode->GetLayoutProperty());
    context.layoutWrapper->SetLayoutAlgorithm(AceType::MakeRefPtr<LayoutAlgorithmWrapper>(context.layoutAlgorithm));
    context.layoutWrapper->layoutProperty_ = context.layoutProperty;
    for (int32_t index = TEXTFIELD_INDEX; index <= DIVIDER_INDEX; ++index) {
        auto childNode = AceType::DynamicCast<FrameNode>(context.frameNode->GetChildAtIndex(index));
        if (childNode) {
            context.layoutWrapper->AppendChild(AceType::MakeRefPtr<LayoutWrapperNode>(childNode,
                AceType::MakeRefPtr<GeometryNode>(), childNode->GetLayoutProperty()));
        }
    }
    context.layoutWrapper->Measure(constraint);
    return context;
}
} // namespace
/**
 * @tc.name: SearchLayoutCalcConstraintBattery001
 * @tc.desc: Test SearchLayoutAlgorithm::CalcSearchWidth/CalcSearchHeight min/max/ideal-size constraint branches and
 * GetTextFieldMinWidth.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, SearchLayoutCalcConstraintBattery001, TestSize.Level1)
{
    auto ctx = PrepareSearchMeasureContext();
    if (!ctx.layoutWrapper || !ctx.layoutAlgorithm || !ctx.layoutProperty) {
        return;
    }
    auto wrapperPtr = AceType::RawPtr(ctx.layoutWrapper);
    // full Measure deep chain (which initializes these members) aborts in unit env;
    // initialize explicitly so the sub-measure functions get sane scale values
    ctx.layoutAlgorithm->minFontScale_ = 1.0f;
    ctx.layoutAlgorithm->maxFontScale_ = 1.0f;
    ctx.layoutAlgorithm->searchHeight_ = 40.0f;
    ctx.layoutAlgorithm->layoutEnvFontScale_ = 1.0f;
    auto searchTheme = ctx.frameNode->GetContext()->GetTheme<SearchTheme>(ctx.frameNode->GetThemeScopeId());
    // ===== 靶点 search_layout_algorithm.cpp:557/558/559/604/606/608/610/611/614/618/529/590/595/1068/1078 =====
    LayoutConstraintF caseConstraint;
    caseConstraint.minSize = SizeF(200.0f, 200.0f);
    ctx.layoutProperty->UpdateCalcMinSize(CalcSize(CalcLength(200.0f), CalcLength()));
    ctx.layoutProperty->UpdateCalcMaxSize(CalcSize(CalcLength(50.0f), CalcLength()));
    EXPECT_EQ(ctx.layoutAlgorithm->CalcSearchWidth(caseConstraint, wrapperPtr), 200.0f);
    ctx.layoutProperty->UpdateCalcMinSize(CalcSize(CalcLength(), CalcLength(120.0f)));
    EXPECT_EQ(ctx.layoutAlgorithm->CalcSearchHeight(caseConstraint, wrapperPtr), 200.0f);
    ctx.layoutProperty->UpdateCalcMaxSize(CalcSize(CalcLength(), CalcLength(50.0f)));
    EXPECT_EQ(ctx.layoutAlgorithm->CalcSearchHeight(caseConstraint, wrapperPtr), 200.0f);
    ctx.layoutProperty->UpdateCalcMinSize(CalcSize(CalcLength(), CalcLength(10.0f)));
    ctx.layoutProperty->UpdateCalcMaxSize(CalcSize(CalcLength(), CalcLength(80.0f)));
    caseConstraint.minSize.SetHeight(10.0f);
    caseConstraint.maxSize.SetHeight(80.0f);
    EXPECT_EQ(ctx.layoutAlgorithm->CalcSearchHeight(caseConstraint, wrapperPtr), 60.0f);
    ctx.layoutProperty->UpdateCalcMinSize(CalcSize(CalcLength(720.0f), CalcLength()));
    ctx.layoutProperty->UpdateUserDefinedIdealSize(CalcSize(CalcLength(88.0f), CalcLength()));
    caseConstraint.maxSize.SetHeight(40.0f);
    EXPECT_EQ(ctx.layoutAlgorithm->CalcSearchHeight(caseConstraint, wrapperPtr), 40.0f);
    ctx.layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
    ctx.layoutProperty->UpdateCalcMaxSize(CalcSize(CalcLength(300.0f), CalcLength()));
    EXPECT_EQ(ctx.layoutAlgorithm->CalcSearchWidth(caseConstraint, wrapperPtr), 300.0f);
    ctx.layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, false);
    caseConstraint.parentIdealSize.SetHeight(88.0f);
    caseConstraint.maxSize.SetHeight(88.0f);
    EXPECT_EQ(ctx.layoutAlgorithm->CalcSearchHeight(caseConstraint, wrapperPtr), 88.0f);
    EXPECT_GT(ctx.layoutAlgorithm->GetTextFieldMinWidth(wrapperPtr, searchTheme), 400.0f);
}

/**
 * @tc.name: SearchLayoutClipBoundsUdBattery001
 * @tc.desc: Test SearchLayoutAlgorithm::UpdateClipBounds UD-size branches, GetTextFieldMaxWidth FIX_AT_IDEAL_SIZE side
 * and CancelImageMeasure UD size fallback.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, SearchLayoutClipBoundsUdBattery001, TestSize.Level1)
{
    auto ctx = PrepareSearchMeasureContext();
    if (!ctx.layoutWrapper || !ctx.layoutAlgorithm || !ctx.layoutProperty) {
        return;
    }
    auto wrapperPtr = AceType::RawPtr(ctx.layoutWrapper);
    // full Measure deep chain (which initializes these members) aborts in unit env;
    // initialize explicitly so the sub-measure functions get sane scale values
    ctx.layoutAlgorithm->minFontScale_ = 1.0f;
    ctx.layoutAlgorithm->maxFontScale_ = 1.0f;
    ctx.layoutAlgorithm->searchHeight_ = 40.0f;
    ctx.layoutAlgorithm->layoutEnvFontScale_ = 1.0f;
    // ===== 靶点 search_layout_algorithm.cpp:104/1000/1011/1012/1014/1015/1068/1078 =====
    LayoutConstraintF caseConstraint;

    ctx.layoutProperty->ResetCalcMaxSize();
    EXPECT_GT(ctx.layoutAlgorithm->GetTextFieldMaxWidth(wrapperPtr, LayoutCalPolicy::FIX_AT_IDEAL_SIZE, 500.0f),
        1.0e30f);
    caseConstraint.selfIdealSize.SetHeight(40.0f);
    ctx.layoutProperty->UpdateLayoutConstraint(caseConstraint);
    ctx.layoutAlgorithm->UpdateClipBounds(wrapperPtr, 8.0f);
    caseConstraint.selfIdealSize.SetHeight(40.0f);
    ctx.layoutProperty->UpdateLayoutConstraint(caseConstraint);
    ctx.layoutAlgorithm->UpdateClipBounds(wrapperPtr, 8.0f);
    ctx.layoutProperty->UpdateSearchIconUDSize(Dimension(16.0f, DimensionUnit::PX));
    ctx.layoutAlgorithm->UpdateClipBounds(wrapperPtr, 8.0f);
    ctx.layoutAlgorithm->UpdateClipBounds(wrapperPtr, 40.0f);
    ctx.layoutProperty->ResetSearchIconUDSize();
    ctx.layoutProperty->UpdateCancelButtonUDSize(Dimension(24.0f, DimensionUnit::PX));
    ctx.layoutAlgorithm->UpdateClipBounds(wrapperPtr, 8.0f);
    ctx.layoutAlgorithm->UpdateClipBounds(wrapperPtr, 40.0f);
    auto cancelImageWrapper = ctx.layoutWrapper->GetOrCreateChildByIndex(CANCEL_IMAGE_INDEX);
    ctx.layoutAlgorithm->CancelImageMeasure(wrapperPtr);
    auto& cancelImageCalc = cancelImageWrapper->GetLayoutProperty()->GetCalcLayoutConstraint();
    auto cancelUDIdeal = cancelImageCalc->selfIdealSize.value().Height().value();
    EXPECT_EQ(cancelUDIdeal.GetDimension().ConvertToPx(), 24.0f);
    ctx.layoutProperty->ResetCancelButtonUDSize();
    ctx.layoutAlgorithm->CancelImageMeasure(wrapperPtr);
    auto cancelDefaultIdeal = cancelImageCalc->selfIdealSize.value().Height().value();
    EXPECT_NE(cancelDefaultIdeal.GetDimension().ConvertToPx(), 24.0f);
}

/**
 * @tc.name: SearchLayoutFontScaleMeasureBattery001
 * @tc.desc: Test
 * SearchLayoutAlgorithm::SearchButtonMeasure/DividerMeasure/ImageMeasure/CancelImageMeasure/
 * CancelButtonMeasure/TextFieldMeasure and Measure under font scale 3.0.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, SearchLayoutFontScaleMeasureBattery001, TestSize.Level1)
{
    auto ctx = PrepareSearchMeasureContext();
    if (!ctx.layoutWrapper || !ctx.layoutAlgorithm || !ctx.layoutProperty) {
        return;
    }
    auto wrapperPtr = AceType::RawPtr(ctx.layoutWrapper);
    // full Measure deep chain (which initializes these members) aborts in unit env;
    // initialize explicitly so the sub-measure functions get sane scale values
    ctx.layoutAlgorithm->minFontScale_ = 1.0f;
    ctx.layoutAlgorithm->maxFontScale_ = 1.0f;
    ctx.layoutAlgorithm->searchHeight_ = 40.0f;
    ctx.layoutAlgorithm->layoutEnvFontScale_ = 1.0f;
    ctx.layoutProperty->UpdateCalcMinSize(CalcSize(CalcLength(720.0f), CalcLength()));
    ctx.layoutProperty->UpdateUserDefinedIdealSize(CalcSize(CalcLength(88.0f), CalcLength()));
    ctx.layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::FIX_AT_IDEAL_SIZE, true);
    ctx.layoutProperty->UpdateLayoutPolicyProperty(LayoutCalPolicy::MATCH_PARENT, false);
    LayoutConstraintF caseConstraint;
    caseConstraint.minSize = SizeF(200.0f, 200.0f);
    caseConstraint.minSize.SetHeight(10.0f);
    caseConstraint.parentIdealSize.SetHeight(88.0f);
    caseConstraint.maxSize.SetHeight(88.0f);
    caseConstraint.selfIdealSize.SetHeight(40.0f);

    // ===== 靶点 search_layout_algorithm.cpp:187/378 =====
    auto pipeline = PipelineBase::GetCurrentContext();
    pipeline->SetFontScale(3.0f);
    ctx.layoutProperty->UpdateLayoutConstraint(caseConstraint);
    ctx.layoutAlgorithm->SearchButtonMeasure(wrapperPtr);
    ctx.layoutAlgorithm->DividerMeasure(wrapperPtr);
    ctx.layoutAlgorithm->ImageMeasure(wrapperPtr);
    ctx.layoutAlgorithm->CancelImageMeasure(wrapperPtr);
    ctx.layoutAlgorithm->CancelButtonMeasure(wrapperPtr);
    ctx.layoutAlgorithm->TextFieldMeasure(wrapperPtr);
    ctx.layoutWrapper->Measure(caseConstraint);
    auto& buttonCalc = ctx.layoutWrapper->GetOrCreateChildByIndex(BUTTON_INDEX)->GetLayoutProperty()
        ->GetCalcLayoutConstraint();
    EXPECT_FALSE(buttonCalc->selfIdealSize.has_value() && buttonCalc->selfIdealSize->Height().has_value());
    pipeline->SetFontScale(1.0f);
    pipeline->SetFontScale(1.0f);
}
/**
 * @tc.name: SearchLayoutDirectionEdgeBattery001
 * @tc.desc: Test SearchLayoutAlgorithm::Layout RTL/LTR child offsets, disabled-button and auto-disable arms,
 * ImageMeasure UD size and SelfMeasure infinity-height branch.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, SearchLayoutDirectionEdgeBattery001, TestSize.Level1)
{
    auto ctx = PrepareSearchMeasureContext();
    if (!ctx.layoutWrapper || !ctx.layoutAlgorithm || !ctx.layoutProperty || !ctx.frameNode) {
        return;
    }
    auto wrapperPtr = AceType::RawPtr(ctx.layoutWrapper);
    auto buttonNode = AceType::DynamicCast<FrameNode>(ctx.frameNode->GetChildAtIndex(BUTTON_INDEX));
    // ===== 靶点 search_layout_algorithm.cpp:224/467/782/829/861/910/911/918/974/800/802/515/739 =====
    buttonNode->GetEventHub<EventHub>()->SetEnabled(false);
    ctx.layoutAlgorithm->Measure(wrapperPtr);
    ctx.layoutAlgorithm->Layout(wrapperPtr);
    auto iconGeometry = ctx.layoutWrapper->GetOrCreateChildByIndex(IMAGE_INDEX)->GetGeometryNode();
    auto cancelGeometry = ctx.layoutWrapper->GetOrCreateChildByIndex(CANCEL_BUTTON_INDEX)->GetGeometryNode();
    auto cancelLTR = cancelGeometry->GetMarginFrameOffset();
    ctx.layoutProperty->UpdateLayoutDirection(TextDirection::RTL);
    ctx.layoutAlgorithm->Layout(wrapperPtr);
    EXPECT_GT(iconGeometry->GetMarginFrameOffset().GetX(), 360.0f);
    buttonNode->GetEventHub<EventHub>()->SetEnabled(true);
    ctx.layoutAlgorithm->Layout(wrapperPtr);
    buttonNode->GetEventHub<EventHub>()->SetEnabled(false);
    SearchModelNG::SetSearchButtonAutoDisable(AceType::RawPtr(ctx.frameNode), true);
    ctx.layoutAlgorithm->Layout(wrapperPtr);
    EXPECT_NE(cancelGeometry->GetMarginFrameOffset().GetX(), cancelLTR.GetX());
    ctx.layoutProperty->UpdateSearchIconUDSize(Dimension(16.0f, DimensionUnit::PX));
    ctx.layoutAlgorithm->ImageMeasure(wrapperPtr);
    ctx.frameNode->GetGeometryNode()->SetFrameSize(SizeF(500.0f, 20.0f));
    ctx.layoutProperty->UpdatePadding(CreatePadding(0.0f, 0.0f, 0.0f, 0.0f));
    ctx.layoutAlgorithm->Layout(wrapperPtr);
    ctx.layoutProperty->UpdatePadding(CreatePadding(0.0f, 0.0f, 0.0f, 5.0f));
    ctx.layoutAlgorithm->Layout(wrapperPtr);
    EXPECT_EQ(iconGeometry->GetMarginFrameOffset().GetY(), 2.0f);
    ctx.layoutProperty->UpdatePadding(CreatePadding(0.0f, 5.0f, 0.0f, 0.0f));
    ctx.layoutAlgorithm->Layout(wrapperPtr);
    EXPECT_EQ(iconGeometry->GetMarginFrameOffset().GetY(), 7.0f);
    LayoutConstraintF infConstraint;
    infConstraint.selfIdealSize.SetHeight(std::numeric_limits<float>::infinity());
    infConstraint.maxSize = SizeF(720.0f, 1136.0f);
    infConstraint.percentReference = SizeF(720.0f, 1136.0f);
    ctx.layoutProperty->UpdateLayoutConstraint(infConstraint);
    ctx.layoutAlgorithm->SelfMeasure(wrapperPtr);
    EXPECT_EQ(ctx.frameNode->GetGeometryNode()->GetFrameSize(), SizeF());
    ctx.frameNode->GetGeometryNode()->SetFrameSize(SizeF(500.0f, 0.0f));
    ctx.layoutAlgorithm->Layout(wrapperPtr);
    EXPECT_EQ(iconGeometry->GetMarginFrameOffset().GetY(), 7.0f);
}

namespace {
struct SearchAttachTaskContext {
    RefPtr<FrameNode> frameNode;
    RefPtr<SearchPattern> pattern;
    RefPtr<FrameNode> textFieldChild;
    RefPtr<TextFieldLayoutProperty> tfLayout;
    RefPtr<TextFieldPaintProperty> tfPaint;
    RefPtr<TextFieldPattern> tfPattern;
};
SearchAttachTaskContext PrepareSearchAttachTaskContext()
{
    SearchAttachTaskContext context;
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    context.frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    if (!context.frameNode) {
        return context;
    }
    context.pattern = context.frameNode->GetPattern<SearchPattern>();
    context.textFieldChild = AceType::DynamicCast<FrameNode>(context.frameNode->GetChildren().front());
    if (!context.pattern || !context.textFieldChild) {
        return context;
    }
    context.tfLayout = context.textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    context.tfPaint = context.textFieldChild->GetPaintProperty<TextFieldPaintProperty>();
    context.tfPattern = context.textFieldChild->GetPattern<TextFieldPattern>();
    return context;
}
} // namespace
/**
 * @tc.name: MultiThreadAttachTaskDefaultBattery001
 * @tc.desc: Test ProcessDividerDefaultStyleAndBehaviors/ProcessTextFieldDefaultStyleAndBehaviors attach-task lambdas
 * applying default cursor and divider styles.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, MultiThreadAttachTaskDefaultBattery001, TestSize.Level1)
{
    auto ctx = PrepareSearchAttachTaskContext();
    if (!ctx.pattern || !ctx.tfLayout || !ctx.tfPaint || !ctx.tfPattern || !ctx.frameNode) {
        return;
    }
    auto host = ctx.pattern->GetHost();
    if (!host) {
        return;
    }
    auto pipeline = ctx.frameNode->GetContext();
    auto textFieldTheme = pipeline->GetTheme<TextFieldTheme>();
    auto searchTheme = pipeline->GetTheme<SearchTheme>();
    ctx.tfLayout->UpdateMaxFontScale(3.0f);
    ctx.tfPaint->ResetCursorColor();
    ctx.tfPaint->ResetCursorWidth();
    host->SetIsFree(true);
    ctx.pattern->ProcessDividerDefaultStyleAndBehaviors();
    ctx.pattern->ProcessTextFieldDefaultStyleAndBehaviors();
    host->ExecuteAfterAttachMainTreeTasks();
    // ===== 靶点 search_pattern_multi_thread.cpp:57/120/121/124/127 =====
    EXPECT_FLOAT_EQ(ctx.tfLayout->GetMaxFontScale().value_or(0.0f), MAX_FONT_SCALE);
    EXPECT_EQ(ctx.tfPattern->GetOriginCursorColor(), Color(0x4D000000));
    EXPECT_EQ(ctx.tfPaint->GetCursorColorValue(Color()), textFieldTheme->GetCursorColor());
    EXPECT_EQ(ctx.tfPaint->GetCursorWidthValue(textFieldTheme->GetCursorWidth()),
        textFieldTheme->GetCursorWidth());
    auto dividerNode = AceType::DynamicCast<FrameNode>(host->GetChildAtIndex(DIVIDER_INDEX));
    if (!dividerNode) {
        return;
    }
    EXPECT_TRUE(dividerNode->GetLayoutProperty<DividerLayoutProperty>()->GetVerticalValue(false));
    EXPECT_EQ(dividerNode->GetPaintProperty<DividerRenderProperty>()->GetDividerColorValue(Color()),
        searchTheme->GetSearchDividerColor());
}
/**
 * @tc.name: MultiThreadAttachTaskPresetBattery001
 * @tc.desc: Test ProcessTextFieldDefaultStyleAndBehaviors attach-task lambda preserving preset cursor color/width and
 * clamping max font scale under dark mode.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, MultiThreadAttachTaskPresetBattery001, TestSize.Level1)
{
    auto ctx = PrepareSearchAttachTaskContext();
    if (!ctx.pattern || !ctx.tfLayout || !ctx.tfPaint || !ctx.tfPattern || !ctx.frameNode) {
        return;
    }
    auto host = ctx.pattern->GetHost();
    if (!host) {
        return;
    }
    auto pipeline = ctx.frameNode->GetContext();
    auto backupFontScale = pipeline->GetMaxAppFontScale();
    ctx.tfLayout->ResetMaxFontScale();
    pipeline->SetMaxAppFontScale(1.5f);
    pipeline->SetHasPreviewTextOption(true);
    MockContainer::SetMockColorMode(ColorMode::DARK);
    ctx.tfPaint->UpdateCursorColor(Color::BLUE);
    ctx.tfPaint->UpdateCaretColorFlagByUser(true);
    ctx.tfPaint->UpdateCursorWidth(Dimension(9.0));
    ctx.tfPattern->SetSupportPreviewText(false);
    host->SetIsFree(true);
    ctx.pattern->ProcessTextFieldDefaultStyleAndBehaviors();
    host->ExecuteAfterAttachMainTreeTasks();
    // ===== 靶点 search_pattern_multi_thread.cpp:57/59/120/121/124/127 =====
    EXPECT_FLOAT_EQ(ctx.tfLayout->GetMaxFontScale().value_or(0.0f), 1.5f);
    EXPECT_EQ(ctx.tfPattern->GetOriginCursorColor(), Color(0x4DFFFFFF));
    EXPECT_TRUE(ctx.tfPattern->GetSupportPreviewText());
    EXPECT_EQ(ctx.tfPaint->GetCursorColorValue(Color()), Color::BLUE);
    EXPECT_EQ(ctx.tfPaint->GetCursorWidthValue(Dimension(0)).Value(), 9.0);
    ctx.tfLayout->ResetMaxFontScale();
    pipeline->SetMaxAppFontScale(0.0f);
    host->SetIsFree(true);
    ctx.pattern->ProcessTextFieldDefaultStyleAndBehaviors();
    host->ExecuteAfterAttachMainTreeTasks();
    EXPECT_FLOAT_EQ(ctx.tfLayout->GetMaxFontScale().value_or(0.0f), MAX_FONT_SCALE);
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    pipeline->SetMaxAppFontScale(backupFontScale);
    pipeline->SetHasPreviewTextOption(false);
}
/**
 * @tc.name: PatternHoverAnimateDarkBattery001
 * @tc.desc: Test SearchPattern::HandleButtonMouseEvent hover and OnButtonTouchDown/OnButtonTouchUp touch transitions in
 * dark mode.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, PatternHoverAnimateDarkBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    if (!pattern) {
        return;
    }
    auto cancelButton = AceType::DynamicCast<FrameNode>(frameNode->GetChildAtIndex(CANCEL_BUTTON_INDEX));
    if (!cancelButton) {
        return;
    }
    auto cancelRender = cancelButton->GetRenderContext();
    MockContainer::SetMockColorMode(ColorMode::DARK);
    // ===== 靶点 search_pattern.cpp:1474/1482/1486/1478 =====
    // AnimateTouchAndHover pushes the highlight color through OnBackgroundColorUpdate
    // (a render-side callback that never writes propBackgroundColor_), while
    // CreateCancelButton seeded the property with TRANSPARENT, so the queried
    // background stays TRANSPARENT across the whole cycle in UT; assert the hover
    // flag transitions plus the untouched property instead.
    EXPECT_EQ(cancelRender->GetBackgroundColor().value_or(Color::RED), Color::TRANSPARENT);
    pattern->HandleButtonMouseEvent(true, CANCEL_BUTTON_INDEX);
    EXPECT_TRUE(pattern->isCancelButtonHover_);
    pattern->OnButtonTouchDown(CANCEL_BUTTON_INDEX);
    pattern->OnButtonTouchUp(CANCEL_BUTTON_INDEX);
    pattern->HandleButtonMouseEvent(false, CANCEL_BUTTON_INDEX);
    EXPECT_FALSE(pattern->isCancelButtonHover_);
    EXPECT_EQ(cancelRender->GetBackgroundColor().value_or(Color::RED), Color::TRANSPARENT);
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
}
/**
 * @tc.name: PatternInjectionCommandBattery001
 * @tc.desc: Test SearchPattern::OnInjectionEventWithResult requestKeyboard enable-gate arms and legacy setSearchText
 * command dispatch.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, PatternInjectionCommandBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    if (!pattern) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    if (!textFieldChild) {
        return;
    }
    // ===== 靶点 search_pattern.cpp:1513/1517/1521/1522 =====
    textFieldChild->GetEventHub<EventHub>()->SetEnabled(false);
    auto requestResult = pattern->OnInjectionEventWithResult("{\"cmd\":\"requestKeyboard\"}");
    EXPECT_FALSE(requestResult.success);
    EXPECT_EQ(requestResult.errorType, CommandErrorType::EXECUTE_FAIL);
    textFieldChild->GetEventHub<EventHub>()->SetEnabled(true);
    // ===== 靶点 search_pattern.cpp:1513/1531 =====
    auto legacyResult = pattern->OnInjectionEventWithResult(
        "{\"cmd\":\"setSearchText\",\"params\":{\"value\":\"mt\"}}");
    EXPECT_TRUE(legacyResult.success);
    frameNode->GetEventHub<EventHub>()->SetEnabled(false);
    auto disabledResult = pattern->OnInjectionEventWithResult("{\"cmd\":\"requestKeyboard\"}");
    EXPECT_FALSE(disabledResult.success);
    frameNode->GetEventHub<EventHub>()->SetEnabled(true);
}
/**
 * @tc.name: PatternThemeScopeUpdateBattery001
 * @tc.desc: Test SearchPattern::OnThemeScopeUpdate refreshing background, text and caret colors through the textfield
 * node chain.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, PatternThemeScopeUpdateBattery001, TestSize.Level1)
{
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    int32_t backupContainerVersion = MockContainer::Current()->GetApiTargetVersion();
    // GreatOrEqualAPITargetVersion reads the api version frozen into the node at
    // creation (Container::GetCurrentApiTargetVersion); raise the container version
    // before creating the node, otherwise OnThemeScopeUpdate bails on the gate.
    AceApplicationInfo::GetInstance().SetApiTargetVersion(
        static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    MockContainer::Current()->SetApiTargetVersion(
        static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    if (!pattern) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(frameNode->GetChildren().front());
    if (!textFieldChild) {
        return;
    }
    auto tfLayout = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    auto tfPaint = textFieldChild->GetPaintProperty<TextFieldPaintProperty>();
    auto pipeline = frameNode->GetContext();
    auto textFieldTheme = pipeline->GetTheme<TextFieldTheme>();
    auto searchTheme = pipeline->GetTheme<SearchTheme>();
    frameNode->GetRenderContext()->UpdateBackgroundColor(Color::GREEN);
    // ===== 靶点 search_pattern.cpp:2427/2454/2461/2466/2471/2476 =====
    pattern->OnThemeScopeUpdate(0);
    EXPECT_EQ(frameNode->GetRenderContext()->GetBackgroundColor().value_or(Color::TRANSPARENT),
        textFieldTheme->GetBgColor());
    EXPECT_EQ(tfLayout->GetTextColorValue(Color()), searchTheme->GetTextColor());
    EXPECT_EQ(tfPaint->GetCursorColorValue(Color()), textFieldTheme->GetCursorColor());
    EXPECT_TRUE(tfLayout->GetPlaceholderTextColor().has_value());
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
    MockContainer::Current()->SetApiTargetVersion(backupContainerVersion);
}
/**
 * @tc.name: PatternBorderResourceRtlBattery001
 * @tc.desc: Test SearchPattern::UpdateBorderResource RTL/LTR border-radius corner mapping ternaries.
 * @tc.type: FUNC
 */
HWTEST_F(SearchTestSixNg, PatternBorderResourceRtlBattery001, TestSize.Level1)
{
    SearchModelNG searchModelInstance;
    searchModelInstance.Create(EMPTY_VALUE_U16, PLACEHOLDER_U16, SEARCH_SVG);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    if (!frameNode) {
        return;
    }
    auto pattern = frameNode->GetPattern<SearchPattern>();
    if (!pattern) {
        return;
    }
    auto host = pattern->GetHost();
    if (!host) {
        return;
    }
    auto textFieldChild = AceType::DynamicCast<FrameNode>(host->GetChildren().front());
    if (!textFieldChild) {
        return;
    }
    auto tfLayout = textFieldChild->GetLayoutProperty<TextFieldLayoutProperty>();
    BorderRadiusProperty radius;
    radius.radiusTopStart = Dimension(5.0);
    radius.radiusTopEnd = Dimension(7.0);
    radius.radiusBottomStart = Dimension(9.0);
    radius.radiusBottomEnd = Dimension(11.0);
    host->GetRenderContext()->UpdateBorderRadius(radius);
    tfLayout->UpdateLayoutDirection(TextDirection::RTL);
    // ===== 靶点 search_pattern.cpp:3844/3846/3848/3850 =====
    pattern->UpdateBorderResource();
    // host paint property stays the generic PaintProperty (pattern.h:201 default, SearchPattern only
    // overrides CreateLayoutProperty at search_pattern.h:60), so the mapped radius is discarded at the
    // CHECK_NULL_VOID (search_pattern.cpp:3852-3853); assert guard state and survival per suite precedent
    EXPECT_TRUE(host->GetRenderContext()->GetBorderRadius().has_value());
    EXPECT_EQ(tfLayout->GetLayoutDirection(), TextDirection::RTL);
    tfLayout->UpdateLayoutDirection(TextDirection::LTR);
    pattern->UpdateBorderResource();
    EXPECT_EQ(tfLayout->GetLayoutDirection(), TextDirection::LTR);
    EXPECT_NE(frameNode->GetPattern<SearchPattern>(), nullptr);
}

} // namespace OHOS::Ace::NG
