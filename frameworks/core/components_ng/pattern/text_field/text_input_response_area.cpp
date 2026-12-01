/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "core/components_ng/pattern/text_field/text_input_response_area.h"

#include "base/geometry/dimension.h"
#include "base/geometry/ng/offset_t.h"
#include "base/geometry/ng/size_t.h"
#include "base/memory/referenced.h"
#include "base/utils/utils.h"
#include "core/accessibility/accessibility_manager.h"
#include "core/common/container.h"
#include "core/common/ime/text_input_type.h"
#include "core/components_ng/pattern/text_field/password_icon_host.h"
#include "core/components/common/layout/constants.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/text/span/span_string.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/text_field/clean_node_host.h"
#include "core/components_ng/pattern/text_field/text_field_pattern.h"

namespace OHOS::Ace::NG {

namespace {
constexpr float MAX_FONT_SCALE = 2.0f;
constexpr int HALF_SPACE = 2;
} // namespace


// UnitResponseArea begin
void UnitResponseArea::InitResponseArea()
{
    auto pattern = hostPattern_.Upgrade();
    CHECK_NULL_VOID(pattern);
    auto host = pattern->GetHost();
    CHECK_NULL_VOID(host);
    ACE_UINODE_TRACE(host);
    if (!IsShowUnit()) {
        return;
    }
    CHECK_NULL_VOID(unitNode_);
    unitNode_->MountToParent(host);
}

const RefPtr<FrameNode> UnitResponseArea::GetFrameNode()
{
    auto frameNode = AceType::DynamicCast<FrameNode>(unitNode_);
    CHECK_NULL_RETURN(frameNode, nullptr);
    return frameNode;
}

void UnitResponseArea::ClearArea()
{
    auto hostPattern = hostPattern_.Upgrade();
    CHECK_NULL_VOID(hostPattern);
    auto host = hostPattern->GetHost();
    CHECK_NULL_VOID(host);
    CHECK_NULL_VOID(unitNode_);
    host->RemoveChildAndReturnIndex(unitNode_);
    areaRect_.Reset();
}

SizeF UnitResponseArea::Measure(LayoutWrapper* layoutWrapper, int32_t index)
{
    if (!IsShowUnit()) {
        return SizeF(0, 0);
    }
    return TextInputResponseArea::Measure(layoutWrapper, index);
}

void UnitResponseArea::Layout(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth)
{
    if (!IsShowUnit()) {
        return;
    }
    LayoutChild(layoutWrapper, index, nodeWidth);
}

bool UnitResponseArea::IsShowUnit()
{
    auto pattern = hostPattern_.Upgrade();
    CHECK_NULL_RETURN(pattern, false);
    auto textFieldPattern = AceType::DynamicCast<TextFieldPattern>(pattern);
    CHECK_NULL_RETURN(textFieldPattern, false);
    return textFieldPattern->IsUnderlineMode();
} // UnitResponseArea end

void PlaceholderResponseArea::InitResponseArea()
{
    auto textNode = FrameNode::GetOrCreateFrameNode(V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<TextPattern>(); });
    CHECK_NULL_VOID(textNode);
    ACE_UINODE_TRACE(textNode);
    auto gesture = textNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(gesture);
    // 屏蔽子节点所有事件
    gesture->SetHitTestMode(HitTestMode::HTMNONE);
    auto renderContext = textNode->GetRenderContext();
    CHECK_NULL_VOID(renderContext);
    renderContext->SetClipToFrame(true);
    placeholderNode_ = textNode;
}

void PlaceholderResponseArea::PlaceholderMountToParent()
{
    CHECK_NULL_VOID(placeholderNode_);
    auto pattern = hostPattern_.Upgrade();
    CHECK_NULL_VOID(pattern);
    auto host = pattern->GetHost();
    CHECK_NULL_VOID(host);
    CHECK_NULL_VOID(!placeholderNode_->GetParent());
    placeholderNode_->MountToParent(host);
    placeholderNode_->MarkModifyDone();
    placeholderNode_->MarkDirtyNode(PROPERTY_UPDATE_MEASURE);
}

void PlaceholderResponseArea::PlaceholderRemoveFromParent()
{
    CHECK_NULL_VOID(placeholderNode_);
    auto pattern = hostPattern_.Upgrade();
    CHECK_NULL_VOID(pattern);
    auto host = pattern->GetHost();
    CHECK_NULL_VOID(host);
    host->RemoveChild(placeholderNode_);
}

void PlaceholderResponseArea::SetStyleString(const RefPtr<SpanString>& value)
{
    CHECK_NULL_VOID(placeholderNode_);
    auto textPattern = placeholderNode_->GetPattern<TextPattern>();
    CHECK_NULL_VOID(textPattern);
    textPattern->SetStyledString(value);

    auto textFieldPattern = DynamicCast<TextFieldPattern>(hostPattern_.Upgrade());
    CHECK_NULL_VOID(textFieldPattern);
    if (!textFieldPattern->IsTextArea()) {
        auto textLayoutProperty = textPattern->GetLayoutProperty<TextLayoutProperty>();
        CHECK_NULL_VOID(textLayoutProperty);
        textLayoutProperty->UpdateIsTextMaxlinesFirst(true);
    }
}

const RefPtr<FrameNode> PlaceholderResponseArea::GetFrameNode()
{
    return placeholderNode_;
}

SizeF PlaceholderResponseArea::MeasurePlaceholder(
    LayoutWrapper* layoutWrapper, int32_t index, const LayoutConstraintF& contentConstraint)
{
    CHECK_NULL_RETURN(layoutWrapper, SizeF());
    auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
    CHECK_NULL_RETURN(childWrapper, SizeF());
    childWrapper->Measure(contentConstraint);
    auto geometryNode = childWrapper->GetGeometryNode();
    CHECK_NULL_RETURN(geometryNode, SizeF());
    return geometryNode->GetFrameSize();
}

void PlaceholderResponseArea::Layout(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth) {}

void PlaceholderResponseArea::Layout(LayoutWrapper* layoutWrapper, int32_t index, OffsetF textRectOffset)
{
    CHECK_NULL_VOID(layoutWrapper);
    auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
    CHECK_NULL_VOID(childWrapper);
    auto geometryNode = childWrapper->GetGeometryNode();
    geometryNode->SetFrameOffset(textRectOffset);
    childWrapper->Layout();
}

// VoiceNodeButton begin
void VoiceNodeResponseArea::InitResponseArea()
{
    CleanNodeResponseArea::InitResponseArea();
    UpdateCleanNode(true);
    SetAccessibilityAction();
    InitButtonMouseEvent();
}

void VoiceNodeResponseArea::Refresh()
{
    UpdateCleanNode(true);
}

void VoiceNodeResponseArea::OnCleanNodeClicked()
{
    auto textFieldPattern = DynamicCast<TextFieldPattern>(hostPattern_.Upgrade());
    CHECK_NULL_VOID(textFieldPattern);
    textFieldPattern->HandleOnVoiceInput();
}

void VoiceNodeResponseArea::ParseTheme(
    const RefPtr<TextLayoutProperty>& symbolProperty, const RefPtr<TextFieldTheme>& theme)
{
    micIconColor_ = theme->GetMicIconColor();
    micIconActiveBgColor_ = theme->GetMicIconActiveBgColor();
    auto envFontScale = std::optional<float>();
    auto pattern = hostPattern_.Upgrade();
    if (pattern) {
        auto layoutProperty = pattern->GetLayoutProperty<TextFieldLayoutProperty>();
        envFontScale = layoutProperty ? layoutProperty->GetEnvFontScale() : std::nullopt;
    }
    micIconSize_ = theme->GetMicIconSize().ConvertToPxDistributeWithEnv(
        symbolProperty->GetMinFontScale().value_or(0.0f), MAX_FONT_SCALE, true, envFontScale);
    micPadding_ = theme->GetMicPadding().ConvertToPx();
    micBgOffsetToIcon_ =
        Dimension((theme->GetMicSize().Value() - theme->GetMicIconSize().Value()) / HALF_SPACE, DimensionUnit::VP);
    auto verticalGap = theme->GetContentHeight() + CalcLength(theme->GetPadding().Top()).GetDimension() +
                       CalcLength(theme->GetPadding().Bottom()).GetDimension() - theme->GetMicSize();
    micBgDefaultVerticalGapToParent_ = verticalGap.ConvertToPx();
}

void VoiceNodeResponseArea::UpdateNodeProperty(const RefPtr<LayoutProperty>& nodeProp,
    const RefPtr<TextLayoutProperty>& symbolProperty, const RefPtr<TextFieldTheme>& theme)
{
    CHECK_NULL_VOID(symbolProperty);
    CHECK_NULL_VOID(theme);
    ParseTheme(symbolProperty, theme);
    symbolProperty->UpdateSymbolSourceInfo(SymbolSourceInfo(theme->GetMicSymbolId()));
    auto pattern = hostPattern_.Upgrade();
    CHECK_NULL_VOID(pattern);
    auto textFieldPattern = AceType::DynamicCast<TextFieldPattern>(pattern);
    CHECK_NULL_VOID(textFieldPattern);
    if (textFieldPattern->GetVoiceKBShown()) {
        symbolProperty->UpdateSymbolColorList({ micIconColor_ });
    } else {
        symbolProperty->UpdateSymbolColorList({ theme->GetSymbolColor() });
    }
    if (textFieldPattern->IsTextArea()) {
        nodeProp->ClearUserDefinedIdealSize(true, true);
        PaddingProperty nodePadding;
        nodePadding.SetEdges(CalcLength(micBgOffsetToIcon_));
        nodeProp->UpdatePadding(nodePadding);
        nodeProp->UpdateAlignment(Alignment::CENTER);
        symbolProperty->UpdateFontSize(theme->GetMicIconSize());
        symbolProperty->ClearUserDefinedIdealSize(true, true);
    } else {
        float rightPadding = (theme->GetMicSize().Value() - theme->GetMicIconSize().Value()) / HALF_SPACE +
                             theme->GetMicPadding().Value();
        auto rightOffset = Dimension(rightPadding, DimensionUnit::VP).ConvertToPx();
        auto host = pattern->GetHost();
        CHECK_NULL_VOID(host);
        auto geometryNode = host->GetGeometryNode();
        CHECK_NULL_VOID(geometryNode);
        auto frameSize = geometryNode->GetFrameSize();
        auto iconSize = micIconSize_;
        if (!NearZero(frameSize.Height())) {
            iconSize = std::min(iconSize, frameSize.Height());
        }
        auto hotZoneSize = NearZero(iconSize) ? 0.0f : iconSize + rightOffset;
        nodeProp->UpdateUserDefinedIdealSize(CalcSize(CalcLength(hotZoneSize), CalcLength(iconSize)));
        nodeProp->ClearUserDefinedIdealSize(false, true);
        symbolProperty->UpdateFontSize(theme->GetMicIconSize());
        symbolProperty->ClearUserDefinedIdealSize(true, true);
        symbolProperty->UpdateMaxFontScale(MAX_FONT_SCALE);
        auto layoutProperty = textFieldPattern->GetLayoutProperty<TextFieldLayoutProperty>();
        if (layoutProperty) {
            nodeProp->UpdateAlignment(GetStackAlignment(layoutProperty->GetLayoutDirection()));
        }
    }
}

void VoiceNodeResponseArea::UpdateVoiceButton(bool activate)
{
    auto cleanNode = GetFrameNode();
    CHECK_NULL_VOID(cleanNode);
    auto symbolNode = cleanNode->GetFirstChild();
    CHECK_NULL_VOID(symbolNode);
    auto symbolFrameNode = AceType::DynamicCast<FrameNode>(symbolNode);
    CHECK_NULL_VOID(symbolFrameNode);
    auto symbolProperty = symbolFrameNode->GetLayoutProperty<TextLayoutProperty>();
    CHECK_NULL_VOID(symbolProperty);
    auto textFieldPattern = DynamicCast<TextFieldPattern>(hostPattern_.Upgrade());
    CHECK_NULL_VOID(textFieldPattern);
    auto overlayModifier = textFieldPattern->GetTextFieldOverlayModifier();
    CHECK_NULL_VOID(overlayModifier);
    overlayModifier->ClearHoverColorAndRects();
    if (activate) {
        RoundRect mouseRect;
        CreateIconRect(mouseRect, false);
        float cornerRadius = mouseRect.GetRect().Width() / 2;
        mouseRect.SetCornerRadius(cornerRadius);
        std::vector<RoundRect> roundRectVector;
        roundRectVector.push_back(mouseRect);
        overlayModifier->SetHoverColorAndRects(roundRectVector, micIconActiveBgColor_.GetValue());
        symbolProperty->UpdateSymbolColorList({ micIconColor_ });
    } else {
        auto textFieldTheme = textFieldPattern->GetTheme();
        CHECK_NULL_VOID(textFieldTheme);
        symbolProperty->UpdateSymbolColorList({ textFieldTheme->GetSymbolColor() });
    }

    symbolFrameNode->MarkDirtyNode(PROPERTY_UPDATE_RENDER);
    auto host = textFieldPattern->GetHost();
    CHECK_NULL_VOID(host);
    host->MarkDirtyNode(PROPERTY_UPDATE_MEASURE_SELF);
}

void VoiceNodeResponseArea::UpdateVoiceButtonBackgroundStyle(bool activate)
{
    auto cleanNode = GetFrameNode();
    CHECK_NULL_VOID(cleanNode);
    auto textFieldPattern = DynamicCast<TextFieldPattern>(hostPattern_.Upgrade());
    CHECK_NULL_VOID(textFieldPattern);
    auto overlayModifier = textFieldPattern->GetTextFieldOverlayModifier();
    CHECK_NULL_VOID(overlayModifier);
    overlayModifier->ClearHoverColorAndRects();
    if (activate) {
        RoundRect mouseRect;
        CreateIconRect(mouseRect, false);
        float cornerRadius = mouseRect.GetRect().Width() / 2;
        mouseRect.SetCornerRadius(cornerRadius);
        std::vector<RoundRect> roundRectVector;
        roundRectVector.push_back(mouseRect);
        overlayModifier->SetHoverColorAndRects(roundRectVector, micIconActiveBgColor_.GetValue());
    }
}

void VoiceNodeResponseArea::Layout(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth)
{
    auto pattern = hostPattern_.Upgrade();
    CHECK_NULL_VOID(pattern);
    auto textFieldPattern = AceType::DynamicCast<TextFieldPattern>(pattern);
    CHECK_NULL_VOID(textFieldPattern);
    if (!textFieldPattern->IsShowVoiceButtonMode()) {
        return;
    }
    if (!textFieldPattern->IsTextArea()) {
        LayoutChild(layoutWrapper, index, nodeWidth);
    } else {
        auto textFieldGeoNode = layoutWrapper->GetGeometryNode();
        CHECK_NULL_VOID(textFieldGeoNode);
        auto childWrapper = layoutWrapper->GetOrCreateChildByIndex(index);
        CHECK_NULL_VOID(childWrapper);
        auto childGeoNode = childWrapper->GetGeometryNode();
        CHECK_NULL_VOID(childGeoNode);
        auto childSize = childGeoNode->GetFrameSize();
        auto textFieldSize = textFieldGeoNode->GetFrameSize();
        auto theme = textFieldPattern->GetTheme();
        Dimension defaultPadding = 4.0_vp;
        float padding = theme ? theme->GetMicPadding().ConvertToPx() : defaultPadding.ConvertToPx();
        auto layoutProperty = textFieldPattern->GetLayoutProperty<TextFieldLayoutProperty>();
        CHECK_NULL_VOID(layoutProperty);
        auto isRTL = layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL;
        float offsetX = isRTL ? padding : textFieldSize.Width() - childSize.Width() - padding;
        float offsetY = textFieldSize.Height() - childSize.Height() - padding;
        auto childOffset = OffsetF(offsetX, offsetY);
        childGeoNode->SetFrameOffset(childOffset);
        areaRect_.SetSize(childSize);
        areaRect_.SetOffset(childOffset);
        childWrapper->Layout();
        nodeWidth += childSize.Width();
    }
    UpdateVoiceButtonBackgroundStyle(textFieldPattern->GetVoiceKBShown());
}

void VoiceNodeResponseArea::CreateIconRect(RoundRect& paintRect, bool isFocus)
{
    auto hostPattern = hostPattern_.Upgrade();
    CHECK_NULL_VOID(hostPattern);
    auto pattern = AceType::DynamicCast<TextFieldPattern>(hostPattern);
    CHECK_NULL_VOID(pattern);
    auto node = GetFrameNode();
    CHECK_NULL_VOID(node);
    auto nodeGeoNode = node->GetGeometryNode();
    CHECK_NULL_VOID(nodeGeoNode);
    auto nodeRect = nodeGeoNode->GetFrameRect();
    if (pattern->IsTextArea()) {
        cancelHoverSize_ = nodeRect.Height();
        paintRect.SetRect(nodeRect);
    } else {
        auto layoutProperty = pattern->GetLayoutProperty<TextFieldLayoutProperty>();
        CHECK_NULL_VOID(layoutProperty);
        auto iconNode = symbolNode_.Upgrade();
        CHECK_NULL_VOID(iconNode);
        auto iconGeoNode = iconNode->GetGeometryNode();
        CHECK_NULL_VOID(iconGeoNode);
        auto iconFrameRect = iconGeoNode->GetFrameRect();
        auto paintSize = iconFrameRect.Height() + micBgOffsetToIcon_.ConvertToPx() * 2.0f;
        auto offset = micBgOffsetToIcon_.ConvertToPx();
        auto isRTL = layoutProperty->GetNonAutoLayoutDirection() == TextDirection::RTL;
        if (isRTL) {
            nodeRect.SetLeft((nodeRect.Left() + iconFrameRect.Left()) - offset);
        } else {
            nodeRect.SetLeft(nodeRect.Left() - offset);
        }
        nodeRect.SetTop(nodeRect.Top() - offset);
        nodeRect.SetWidth(paintSize);
        nodeRect.SetHeight(paintSize);
        paintRect.SetRect(nodeRect);
    }
}

void VoiceNodeResponseArea::SetAccessibilityAction()
{
    auto hostPattern = hostPattern_.Upgrade();
    CHECK_NULL_VOID(hostPattern);
    auto pattern = AceType::DynamicCast<TextFieldPattern>(hostPattern);
    CHECK_NULL_VOID(pattern);
    auto stackNode = GetFrameNode();
    CHECK_NULL_VOID(stackNode);
    auto textAccessibilityProperty = stackNode->GetAccessibilityProperty<AccessibilityProperty>();
    CHECK_NULL_VOID(textAccessibilityProperty);
    textAccessibilityProperty->SetAccessibilityLevel("yes");
    auto textFieldTheme = pattern->GetTheme();
    CHECK_NULL_VOID(textFieldTheme);
    textAccessibilityProperty->SetAccessibilityText(textFieldTheme->GetVoiceButton());
    textAccessibilityProperty->SetAccessibilityCustomRole("button");
}

void VoiceNodeResponseArea::InitButtonMouseEvent()
{
    auto stackNode = GetFrameNode();
    CHECK_NULL_VOID(stackNode);
    auto imageTouchHub = stackNode->GetOrCreateGestureEventHub();
    CHECK_NULL_VOID(imageTouchHub);
    auto imageInputHub = stackNode->GetOrCreateInputEventHub();
    CHECK_NULL_VOID(imageInputHub);

    auto weak = WeakClaim(this);
    auto imageHoverTask = [weak](bool isHover, const HoverInfo& info) {
        auto area = weak.Upgrade();
        CHECK_NULL_VOID(area);
        area->HandleCleanNodeHover(isHover, info);
    };
    imageInputHub->AddOnHoverEvent(MakeRefPtr<InputEvent>(std::move(imageHoverTask)));

    auto imageTouchTask = [weak](const TouchEventInfo& info) {
        auto area = weak.Upgrade();
        CHECK_NULL_VOID(area);
        auto touchType = info.GetTouches().front().GetTouchType();
        if (touchType == TouchType::DOWN) {
            area->HandleResponseButtonTouchDown();
        }
        if (touchType == TouchType::UP || touchType == TouchType::CANCEL) {
            area->HandleResponseButtonTouchUp();
        }
    };

    imageTouchHub->AddTouchEvent(MakeRefPtr<TouchEventImpl>(std::move(imageTouchTask)));
}
// VoiceNodeButton end
} // namespace OHOS::Ace::NG
