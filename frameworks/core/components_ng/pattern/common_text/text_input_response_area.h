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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_COMMON_TEXT_TEXT_INPUT_RESPONSE_AREA_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_COMMON_TEXT_TEXT_INPUT_RESPONSE_AREA_H

#include "base/geometry/ng/size_t.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "core/components_ng/pattern/text_field/password_icon_host.h"
#include "core/components/text_field/textfield_theme.h"
#include "core/components_ng/pattern/pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"

namespace OHOS::Ace::NG {
class TextInputResponseArea : public AceType {
    DECLARE_ACE_TYPE(TextInputResponseArea, AceType);

public:
    TextInputResponseArea(const WeakPtr<Pattern>& hostPattern) : hostPattern_(hostPattern) {}
    ~TextInputResponseArea() = default;

    virtual void InitResponseArea() = 0;

    virtual SizeF Measure(LayoutWrapper* layoutWrapper, int32_t index) = 0;

    virtual void Layout(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth) = 0;

    virtual void Refresh() {}

    virtual void ClearArea() {}

    virtual OffsetF GetChildOffset(SizeF parentSize, RectF contentRect, SizeF childSize, float nodeWidth);

    RectF GetAreaRect()
    {
        return areaRect_;
    }

    virtual const RefPtr<FrameNode> GetFrameNode() = 0;

    SizeF GetFrameSize(bool withSafeArea = false);

    virtual void CreateIconRect(RoundRect& paintRect, bool isFocus) {}

    void SetHoverRect(RefPtr<FrameNode>& stackNode, RectF& rect, float iconSize,
        float hoverRectHeight, bool isFocus);

    void SetHoverRectForTV(RefPtr<FrameNode>& stackNode, RectF& rect, float iconSize,
        float hoverRectHeight, bool isFocus);

    virtual void OnThemeScopeUpdate(const RefPtr<TextFieldTheme>& theme) {}

    virtual float GetHoverIconPadding() const
    {
        return 0.0f;
    }

    void SetHotZoneRect(DimensionRect& hotZoneRegion, float iconSize, float hotZoneHeight,
        float imageOffsetX = 0.0f);

protected:
    Alignment GetStackAlignment(const TextDirection& userDirection);
    void LayoutChild(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth);
    virtual RefPtr<FrameNode> CreateResponseAreaImageNode(const ImageSourceInfo& imageSourceInfo, ImageFit imageFit,
        const CalcSize& userDefinedIdealSize);
    WeakPtr<Pattern> hostPattern_;
    RectF areaRect_;
};

class ResponseAreaMeasureHelper {
public:
    static float MeasureAndDeductConstraint(
        const RefPtr<TextInputResponseArea>& area, LayoutWrapper* layoutWrapper, LayoutConstraintF& constraint);
    static void LayoutArea(const RefPtr<TextInputResponseArea>& area, LayoutWrapper* layoutWrapper, float& nodeWidth);
    static void LayoutArea(const RefPtr<TextInputResponseArea>& area, LayoutWrapper* layoutWrapper)
    {
        float nodeWidth = 0.0f;
        LayoutArea(area, layoutWrapper, nodeWidth);
    }

    static OffsetF AdjustContentOffsetForRTL(
        const OffsetF& contentOffset, float areaWidth, LayoutWrapper* layoutWrapper);
};

class ACE_FORCE_EXPORT PasswordResponseArea : public TextInputResponseArea {
    DECLARE_ACE_TYPE(PasswordResponseArea, TextInputResponseArea);

public:
    PasswordResponseArea(const WeakPtr<Pattern>& hostPattern, bool isObscured)
        : TextInputResponseArea(hostPattern), isObscured_(isObscured) {}
    ~PasswordResponseArea() = default;

    void InitResponseArea() override;

    SizeF Measure(LayoutWrapper* layoutWrapper, int32_t index) override;

    void Layout(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth) override;

    void AddEvent(const RefPtr<FrameNode>& node);

    void InitHoverEvent();
    void InitTouchEvent();

    void HandleIconHover(bool isHover, const HoverInfo& info);
    void HandleIconTouch(bool isTouched);

    void SetObscured(bool isObscured)
    {
        isObscured_ = isObscured;
        ChangeObscuredState();
    }

    bool IsObscured() const
    {
        return isObscured_;
    }

    void Refresh() override;

    void ClearArea() override;

    const RefPtr<FrameNode> GetFrameNode() override;

    void OnPasswordIconClicked();
    void UpdatePasswordIconColor(const Color& color);

    void CreateIconRect(RoundRect& paintRect, bool isFocus) override;

    void OnThemeScopeUpdate(const RefPtr<TextFieldTheme>& theme) override;

    float GetHoverIconPadding() const override
    {
        return hoverIconPadding_;
    }

private:
    void LoadImageSourceInfo();
    void AddImageEventOnError();
    ACE_FORCE_EXPORT void ChangeObscuredState();
    ImageSourceInfo GetDefaultSourceInfo(bool isObscured);
    void UpdateImageSource();
    void UpdateSymbolSource();
    void UpdateSymbolColor();
    void InitSymbolEffectOptions();
    bool IsShowSymbol();
    bool IsSymbolIcon();
    void ReplaceNode();
    bool IsShowPasswordIcon();
    float GetIconRightOffset();
    float GetIconSize();
    void AddIconHotZoneRect();
    RefPtr<FrameNode> CreateNode();
    std::optional<ImageSourceInfo> GetCurrentSourceInfo()
    {
        return isObscured_ ? hideIcon_ : showIcon_;
    }
    bool isObscured_ = true;
    std::optional<ImageSourceInfo> showIcon_;
    std::optional<ImageSourceInfo> hideIcon_;
    RefPtr<FrameNode> stackNode_;
    WeakPtr<FrameNode> passwordNode_;
    Color symbolColor_ = Color();
    float passwordHoverSize_ = 0.0f;
    float hoverIconPadding_ = 0.0f;
};

class CleanNodeResponseArea : public TextInputResponseArea {
    DECLARE_ACE_TYPE(CleanNodeResponseArea, TextInputResponseArea);

public:
    CleanNodeResponseArea(const WeakPtr<Pattern>& hostPattern) : TextInputResponseArea(hostPattern) {}
    ~CleanNodeResponseArea() = default;

    void InitResponseArea() override;

    SizeF Measure(LayoutWrapper* layoutWrapper, int32_t index) override;

    void Layout(LayoutWrapper* layoutWrapper, int32_t index, float& nodeWidth) override;

    const RefPtr<FrameNode> GetFrameNode() override;

    void UpdateCleanNode(bool isShow);

    bool IsShow() const
    {
        return isShow_;
    }

    void ClearArea() override;

    void Refresh() override;
    void UpdateShowState();
    void SetAccessibilityClearAction();

    // Shared cancel button event handling (up-lifted from pattern classes).
    void HandleCleanNodeHover(bool isHover, const HoverInfo& info);
    void HandleButtonMouseEvent(bool isHover);
    void HandleResponseButtonTouchDown();
    void HandleResponseButtonTouchUp();
    void InitCancelButtonMouseEvent();
    void AfterLayoutProcessCleanResponse();

    float GetIconSize();

    bool CheckUpdateCleanNode();

    void CreateIconRect(RoundRect& paintRect, bool isFocus) override;

    void OnThemeScopeUpdate(const RefPtr<TextFieldTheme>& theme) override;

    float GetHoverIconPadding() const override
    {
        return hoverIconPadding_;
    }

protected:
    virtual void LoadingImageProperty();
    virtual bool IsShowSymbol() const;
    virtual void OnCleanNodeClicked();
    virtual void UpdateNodeProperty(const RefPtr<LayoutProperty>& nodeProp,
        const RefPtr<TextLayoutProperty>& symbolProperty, const RefPtr<TextFieldTheme>& theme)
    {}
    virtual bool IsEnableUserSymbol()
    {
        return true;
    }
    float cancelHoverSize_ = 0.0f;
    WeakPtr<FrameNode> symbolNode_;

private:
    bool IsShowClean() const;
    bool IsSymbolIcon() const;
    void ReplaceNode();
    void UpdateSymbolSource();
    void InitClickEvent(const RefPtr<FrameNode>& frameNode);
    void SetCancelSymbolIconSize();
    CalcDimension GetSymbolDefaultSize();
    RefPtr<FrameNode> CreateNode();
    void LoadingCancelButtonColor();
    void AddIconHotZoneRect();
    ImageSourceInfo CreateImageSourceInfo();
    RefPtr<FrameNode> cleanNode_;
    CalcDimension iconSize_ = 0.0_px;
    std::string iconSrc_;
    std::string bundleName_;
    std::string moduleName_;
    Color iconColor_;
    bool isShow_ = false;
    float hoverIconPadding_ = 0.0f;
};
} // namespace OHOS::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_PATTERN_COMMON_TEXT_TEXT_INPUT_RESPONSE_AREA_H
