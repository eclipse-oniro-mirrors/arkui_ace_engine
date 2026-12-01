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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_TEXT_INPUT_TEXT_INPUT_RESPONSE_AREA_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_TEXT_INPUT_TEXT_INPUT_RESPONSE_AREA_H

#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/pattern/text_field/password_icon_host.h"
#include "core/components/text_field/textfield_theme.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/common_text/text_input_response_area.h"

namespace OHOS::Ace::NG {

class UnitResponseArea : public TextInputResponseArea {
    DECLARE_ACE_TYPE(UnitResponseArea, TextInputResponseArea);

public:
    UnitResponseArea(const WeakPtr<Pattern>& hostPattern, const RefPtr<NG::UINode>& unitNode)
        : TextInputResponseArea(hostPattern), unitNode_(std::move(unitNode)) {}
    ~UnitResponseArea() = default;

    void InitResponseArea() override;

    SizeF Measure(LayoutWrapper* layoutWrapper, int32_t index) override;

    void Layout(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth) override;

    const RefPtr<FrameNode> GetFrameNode() override;

    void ClearArea() override;

private:
    bool IsShowUnit();
    RefPtr<NG::UINode> unitNode_;
};

class PlaceholderResponseArea : public TextInputResponseArea {
    DECLARE_ACE_TYPE(PlaceholderResponseArea, TextInputResponseArea);

public:
    PlaceholderResponseArea(const WeakPtr<Pattern>& hostPattern) : TextInputResponseArea(hostPattern) {}
    ~PlaceholderResponseArea() = default;
    void InitResponseArea() override;
    void SetStyleString(const RefPtr<SpanString>& value);
    void PlaceholderMountToParent();
    void PlaceholderRemoveFromParent();
    SizeF MeasurePlaceholder(LayoutWrapper* layoutWrapper, int32_t index, const LayoutConstraintF& contentConstraint);
    SizeF Measure(LayoutWrapper* layoutWrapper, int32_t index) override {return SizeF();}
    void Layout(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth) override;
    void Layout(LayoutWrapper* layoutWrapper, int32_t index, OffsetF textRectOffset);
    const RefPtr<FrameNode> GetFrameNode() override;

private:
    RefPtr<FrameNode> placeholderNode_;
};

class VoiceNodeResponseArea : public CleanNodeResponseArea {
    DECLARE_ACE_TYPE(VoiceNodeResponseArea, CleanNodeResponseArea);

public:
    VoiceNodeResponseArea(const WeakPtr<Pattern>& hostPattern) : CleanNodeResponseArea(hostPattern) {}
    ~VoiceNodeResponseArea() = default;

    void InitResponseArea() override;
    void Refresh() override;
    void Layout(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth) override;
    void CreateIconRect(RoundRect& paintRect, bool isFocus) override;
    void SetAccessibilityAction();
    void InitButtonMouseEvent();
    void UpdateVoiceButton(bool activate);
    void UpdateVoiceButtonBackgroundStyle(bool activate);
    float GetVoiceVerticalPadding() const
    {
        return micPadding_ * 2.0f;
    }

    float GetVoiceBgHeight()
    {
        RoundRect rect;
        CreateIconRect(rect, true);
        return rect.GetRect().Height() + micBgDefaultVerticalGapToParent_;
    }

protected:
    void LoadingImageProperty() override {}
    bool IsShowSymbol() const override
    {
        return true;
    }
    bool IsEnableUserSymbol() override
    {
        return false;
    }
    void OnCleanNodeClicked() override;
    void UpdateNodeProperty(const RefPtr<LayoutProperty>& nodeProp, const RefPtr<TextLayoutProperty>& symbolProperty,
        const RefPtr<TextFieldTheme>& theme) override;
    void ParseTheme(const RefPtr<TextLayoutProperty>& symbolProperty, const RefPtr<TextFieldTheme>& theme);
    float micIconSize_ = 0.0f;
    float micPadding_ = 0.0f;
    Color micIconColor_;
    Color micIconActiveBgColor_;
    Dimension micBgOffsetToIcon_ = 0.0_vp;
    float micBgDefaultVerticalGapToParent_ = 0.0f;
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_TEXT_INPUT_TEXT_INPUT_RESPONSE_AREA_H
