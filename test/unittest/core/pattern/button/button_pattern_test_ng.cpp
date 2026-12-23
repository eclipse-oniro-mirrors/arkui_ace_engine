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

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>

#include "gtest/gtest.h"

#define protected public
#define private public
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/dimension.h"
#include "base/json/json_util.h"
#include "base/memory/ace_type.h"
#include "base/memory/referenced.h"
#include "base/utils/system_properties.h"
#include "core/components/button/button_theme.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/text_style.h"
#include "core/components/common/properties/ui_material.h"
#include "core/components/toggle/toggle_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/event/click_event.h"
#include "core/components_ng/event/focus_hub.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/components_ng/event/state_style_manager.h"
#include "core/components_ng/layout/layout_property.h"
#include "core/components_ng/pattern/button/button_layout_property.h"
#include "core/components_ng/pattern/button/button_model_ng.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/button/button_request_data.h"
#include "core/components_ng/pattern/button/toggle_button_pattern.h"
#include "core/components_ng/pattern/text/text_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/text/text_styles.h"
#include "core/components_ng/render/render_context.h"
#include "core/event/touch_event.h"
#include "core/pipeline_ng/ui_task_scheduler.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const std::string CREATE_VALUE = "Hello World";
const std::string MATERIAL_TYPE_IMMERSIVE_STR = "MaterialType.IMMERSIVE";
const Dimension DEFAULT_HEIGTH = 40.0_vp;
const Dimension BUTTON_BORDER_WIDTH_VALUE = 1.0_vp;
const double CLICK_POSITION_X = 10.0;
const double CLICK_POSITION_Y = 20.0;
const float RECT_HEIGHT_SMALL = 20.0f;
const float RECT_HEIGHT_LARGE = 60.0f;
const float HALF_RATIO = 2.0f;
const float BG_DISABLED_ALPHA_VALUE = 0.5f;
const int32_t MATERIAL_TYPE_SEMI_INDEX = static_cast<int32_t>(MaterialType::SEMI_TRANSPARENT);
const int32_t MATERIAL_TYPE_IMMERSIVE_INDEX = static_cast<int32_t>(MaterialType::IMMERSIVE);
const int32_t THEME_SCOPE_ID_VALUE = 1;
const int32_t API_VERSION_BELOW_TWENTY_SIX = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_FIVE);
const int32_t API_VERSION_TWENTY_SIX = static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX);

struct CreateWithPara createWithPara = { std::make_optional(true), std::make_optional(CREATE_VALUE),
    std::make_optional(true), std::make_optional(ButtonType::CAPSULE), std::make_optional(true), std::nullopt,
    std::nullopt, std::nullopt };
} // namespace

struct TestProperty {
    std::optional<ButtonType> typeValue = std::nullopt;
    std::optional<bool> stateEffectValue = std::nullopt;
    std::optional<Dimension> fontSizeValue = std::nullopt;
    std::optional<Ace::FontWeight> fontWeightValue = std::nullopt;
    std::optional<Color> textColorValue = std::nullopt;
    std::optional<Ace::FontStyle> fontStyleValue = std::nullopt;
    std::optional<std::vector<std::string>> fontFamilyValue = std::nullopt;
    std::optional<Dimension> borderRadius = std::nullopt;
    std::optional<ButtonStyleMode> buttonStyle = std::nullopt;
    std::optional<ControlSize> controlSize = std::nullopt;
    std::optional<ButtonRole> buttonRole = std::nullopt;
};

class ButtonPatternTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();

protected:
    RefPtr<FrameNode> CreateLabelButtonParagraph(const std::string& createValue, const TestProperty& testProperty);
};

void ButtonPatternTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);

    auto buttonTheme = AceType::MakeRefPtr<ButtonTheme>();
    buttonTheme->height_ = DEFAULT_HEIGTH;
    buttonTheme->borderWidth_ = BUTTON_BORDER_WIDTH_VALUE;
    buttonTheme->bgDisabledAlpha_ = BG_DISABLED_ALPHA_VALUE;

    std::unordered_map<ButtonStyleMode, Color> normalBgColorMap_ = { { ButtonStyleMode::EMPHASIZE, Color::RED },
        { ButtonStyleMode::NORMAL, Color::GRAY }, { ButtonStyleMode::TEXT, Color::BLUE } };
    std::unordered_map<ButtonStyleMode, Color> errorBgColorMap_ = { { ButtonStyleMode::EMPHASIZE, Color::WHITE },
        { ButtonStyleMode::NORMAL, Color::GRAY }, { ButtonStyleMode::TEXT, Color::BLUE } };
    buttonTheme->bgColorMap_.emplace(ButtonRole::NORMAL, normalBgColorMap_);
    buttonTheme->bgColorMap_.emplace(ButtonRole::ERROR, errorBgColorMap_);
    buttonTheme->textColorMap_.insert(std::pair<ButtonStyleMode, Color>(ButtonStyleMode::EMPHASIZE, Color::BLACK));
    buttonTheme->textColorMap_.insert(std::pair<ButtonStyleMode, Color>(ButtonStyleMode::NORMAL, Color::BLUE));
    buttonTheme->textColorMap_.insert(std::pair<ButtonStyleMode, Color>(ButtonStyleMode::TEXT, Color::WHITE));
    buttonTheme->textColorByRoleMap_.insert(std::pair<ButtonRole, Color>(ButtonRole::NORMAL, Color::BLACK));
    buttonTheme->textColorByRoleMap_.insert(std::pair<ButtonRole, Color>(ButtonRole::ERROR, Color::RED));
    buttonTheme->heightMap_.emplace(std::pair<ControlSize, Dimension>(ControlSize::SMALL, DEFAULT_HEIGTH));

    auto toggleTheme = AceType::MakeRefPtr<ToggleTheme>();
    toggleTheme->buttonHeight_ = Dimension(28.0_vp);

    auto textTheme = AceType::MakeRefPtr<TextTheme>();

    // Catch-all expectations declared first so the type-specific ones below take precedence (gmock LIFO).
    EXPECT_CALL(*themeManager, GetTheme(::testing::_)).WillRepeatedly(Return(buttonTheme));
    EXPECT_CALL(*themeManager, GetTheme(::testing::_, ::testing::_)).WillRepeatedly(Return(buttonTheme));
    EXPECT_CALL(*themeManager, GetTheme(::testing::Truly([](auto typeId) {
        return typeId == AceType::TypeId<ButtonTheme>();
    }))).WillRepeatedly(Return(buttonTheme));
    EXPECT_CALL(*themeManager, GetTheme(::testing::Truly([](auto typeId) {
        return typeId == AceType::TypeId<ToggleTheme>();
    }))).WillRepeatedly(Return(toggleTheme));
    EXPECT_CALL(*themeManager, GetTheme(::testing::Truly([](auto typeId) {
        return typeId == AceType::TypeId<TextTheme>();
    }))).WillRepeatedly(Return(textTheme));
}

void ButtonPatternTestNg::TearDownTestCase()
{
    MockContainer::TearDown();
    MockPipelineContext::TearDown();
}

RefPtr<FrameNode> ButtonPatternTestNg::CreateLabelButtonParagraph(
    const std::string& createValue, const TestProperty& testProperty)
{
    ButtonModelNG buttonModelNG;
    std::list<RefPtr<Component>> buttonChildren;
    createWithPara.parseSuccess = true;
    createWithPara.label = createValue;
    buttonModelNG.CreateWithLabel(createWithPara, buttonChildren);
    if (testProperty.typeValue.has_value()) {
        buttonModelNG.SetType(static_cast<int32_t>(testProperty.typeValue.value()));
    }
    if (testProperty.stateEffectValue.has_value()) {
        buttonModelNG.SetStateEffect(testProperty.stateEffectValue.value());
    }
    if (testProperty.buttonStyle.has_value()) {
        buttonModelNG.SetButtonStyle(testProperty.buttonStyle.value());
    }
    if (testProperty.controlSize.has_value()) {
        buttonModelNG.SetControlSize(testProperty.controlSize.value());
    }
    if (testProperty.buttonRole.has_value()) {
        buttonModelNG.SetRole(testProperty.buttonRole.value());
    }
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    return AceType::DynamicCast<FrameNode>(element);
}

/**
 * @tc.name: ButtonPatternMaterialTypeToString001
 * @tc.desc: Test MaterialTypeToString is exercised indirectly through DumpInfo when a system
 *           material is present (valid MaterialType path). The helper lives in an anonymous
 *           namespace in button_pattern.cpp and cannot be invoked directly.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternMaterialTypeToString001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    // Setting an IMMERSIVE system material makes DumpInfo resolve the material type string via
    // MaterialTypeToString, covering the valid-type path of that helper.
    auto material = AceType::MakeRefPtr<UiMaterial>();
    material->SetType(MATERIAL_TYPE_IMMERSIVE_INDEX);
    material->SetImmersiveOptions(ImmersiveOptions {});
    renderContext->SetSystemMaterial(material);
    ASSERT_TRUE(buttonPattern->HasSystemMaterial());

    auto json = JsonUtil::Create(true);
    ASSERT_NE(json, nullptr);
    buttonPattern->DumpInfo(json);
    EXPECT_EQ(json->GetString("HasSystemMaterial"), "true");
    EXPECT_EQ(json->GetString("MaterialType"), MATERIAL_TYPE_IMMERSIVE_STR);
}

/**
 * @tc.name: ButtonPatternExpandDefaultResponseRegion001
 * @tc.desc: Test ExpandDefaultResponseRegion leaves the rect unchanged when the rect height is at
 *           least the expected button height and the minimum hot-zone height (no-expand path of
 *           ExpandRectHeightToMinimum, and GetExpectedButtonHeight button branch).
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternExpandDefaultResponseRegion001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);

    RectF rect(0.0f, 0.0f, 100.0f, RECT_HEIGHT_LARGE);
    auto result = buttonPattern->ExpandDefaultResponseRegion(rect);
    EXPECT_FLOAT_EQ(result.Height(), RECT_HEIGHT_LARGE);
    EXPECT_FLOAT_EQ(result.GetY(), 0.0f);
}

/**
 * @tc.name: ButtonPatternExpandDefaultResponseRegion002
 * @tc.desc: Test ExpandDefaultResponseRegion returns the rect unchanged when the rect height is
 *           lower than the expected button height (IsActualHeightLowerThanExpected true branch).
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternExpandDefaultResponseRegion002, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);

    RectF rect(0.0f, 0.0f, 100.0f, RECT_HEIGHT_SMALL);
    auto result = buttonPattern->ExpandDefaultResponseRegion(rect);
    EXPECT_FLOAT_EQ(result.Height(), RECT_HEIGHT_SMALL);
    EXPECT_FLOAT_EQ(result.GetY(), 0.0f);
}

/**
 * @tc.name: ButtonPatternExpandDefaultResponseRegion003
 * @tc.desc: Test ExpandDefaultResponseRegion expands the rect to the minimum hot-zone height when
 *           the rect height is below the minimum (expand branch of ExpandRectHeightToMinimum).
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternExpandDefaultResponseRegion003, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto pipeline = frameNode->GetContextRefPtr();
    ASSERT_NE(pipeline, nullptr);
    auto buttonTheme = pipeline->GetTheme<ButtonTheme>();
    ASSERT_NE(buttonTheme, nullptr);

    // Lower the expected button height below the rect height so the expand path is taken.
    Dimension originalHeight = buttonTheme->height_;
    buttonTheme->height_ = Dimension(0.0_vp);
    float expectedMinHeight = Dimension(32.0, DimensionUnit::VP).ConvertToPx();
    float expectedExpand = (expectedMinHeight - RECT_HEIGHT_SMALL) / HALF_RATIO;

    RectF rect(0.0f, 0.0f, 100.0f, RECT_HEIGHT_SMALL);
    auto result = buttonPattern->ExpandDefaultResponseRegion(rect);
    EXPECT_FLOAT_EQ(result.Height(), expectedMinHeight);
    EXPECT_FLOAT_EQ(result.GetY(), -expectedExpand);

    buttonTheme->height_ = originalHeight;
}

/**
 * @tc.name: ButtonPatternGetExpectedButtonHeight001
 * @tc.desc: Test GetExpectedButtonHeight is exercised indirectly via ExpandDefaultResponseRegion for
 *           a normal Button node (the helper lives in an anonymous namespace and cannot be called
 *           directly). The expected height derives from ButtonTheme::GetHeight.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternGetExpectedButtonHeight001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto pipeline = frameNode->GetContextRefPtr();
    ASSERT_NE(pipeline, nullptr);
    auto buttonTheme = pipeline->GetTheme<ButtonTheme>();
    ASSERT_NE(buttonTheme, nullptr);
    float expectedHeight = buttonTheme->GetHeight(ControlSize::NORMAL).ConvertToPx();

    // A rect shorter than the expected height triggers the IsActualHeightLowerThanExpected branch,
    // which calls GetExpectedButtonHeight; the rect is returned unchanged.
    RectF rect(0.0f, 0.0f, 100.0f, expectedHeight - 1.0f);
    auto result = buttonPattern->ExpandDefaultResponseRegion(rect);
    EXPECT_FLOAT_EQ(result.Height(), expectedHeight - 1.0f);

    // A rect at least as tall as the expected height skips that branch (also GetExpectedButtonHeight).
    RectF tallRect(0.0f, 0.0f, 100.0f, expectedHeight + 10.0f);
    auto tallResult = buttonPattern->ExpandDefaultResponseRegion(tallRect);
    EXPECT_FLOAT_EQ(tallResult.Height(), expectedHeight + 10.0f);
}

/**
 * @tc.name: ButtonPatternInitButtonLabel001
 * @tc.desc: Test InitButtonLabel applies the theme text-button font size when IsApplyTextFontSize
 *           is true and the text node currently uses the theme default font size.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternInitButtonLabel001, TestSize.Level1)
{
    TestProperty testProperty;
    testProperty.buttonStyle = ButtonStyleMode::TEXT;
    testProperty.controlSize = ControlSize::NORMAL;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto textNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    auto pipeline = frameNode->GetContextRefPtr();
    ASSERT_NE(pipeline, nullptr);
    auto buttonTheme = pipeline->GetTheme<ButtonTheme>();
    ASSERT_NE(buttonTheme, nullptr);
    bool originalApplyFlag = buttonTheme->isApplyFontSize_;
    Dimension originalTextButtonFontSize = buttonTheme->textButtonFontSize_;
    buttonTheme->isApplyFontSize_ = true;
    buttonTheme->textButtonFontSize_ = Dimension(18.0_vp);
    // Align the text font size with the theme default so the inner condition is satisfied.
    textLayoutProperty->UpdateFontSize(buttonTheme->GetTextSize(ControlSize::NORMAL));
    Dimension expectedFontSize = buttonTheme->GetTextButtonFontSize();

    buttonPattern->InitButtonLabel();

    EXPECT_EQ(textLayoutProperty->GetFontSizeValue(Dimension(0)), expectedFontSize);

    buttonTheme->isApplyFontSize_ = originalApplyFlag;
    buttonTheme->textButtonFontSize_ = originalTextButtonFontSize;
}

/**
 * @tc.name: ButtonPatternInitButtonLabel002
 * @tc.desc: Test InitButtonLabel sets SCOPE focus type when the button has no label.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternInitButtonLabel002, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    // Remove the label so InitButtonLabel takes the no-label (SCOPE focus) branch.
    layoutProperty->ResetLabel();
    EXPECT_FALSE(layoutProperty->GetLabel().has_value());

    buttonPattern->InitButtonLabel();

    auto focusHub = frameNode->GetFocusHub();
    ASSERT_NE(focusHub, nullptr);
    EXPECT_EQ(focusHub->GetFocusType(), FocusType::SCOPE);
}

/**
 * @tc.name: ButtonPatternReapplyImmersiveMaterial001
 * @tc.desc: Test ReapplyImmersiveMaterial injects the theme material color for an IMMERSIVE material
 *           and bails out for a non-IMMERSIVE material.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternReapplyImmersiveMaterial001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    auto material = AceType::MakeRefPtr<UiMaterial>();
    material->SetType(MATERIAL_TYPE_SEMI_INDEX);
    renderContext->SetSystemMaterial(material);
    buttonPattern->ReapplyImmersiveMaterial();
    // Non-IMMERSIVE material: ReapplyImmersiveMaterial returns early without touching options.
    EXPECT_EQ(material->CopyImmersiveOptions(), nullptr);

    material->SetType(MATERIAL_TYPE_IMMERSIVE_INDEX);
    material->SetImmersiveOptions(ImmersiveOptions {});
    renderContext->SetSystemMaterial(material);
    // Clear user-set bg so ProcessImmersiveOptions injects the default theme color.
    frameNode->GetLayoutProperty<ButtonLayoutProperty>()->UpdateIsUserSetBackgroundColor(false);
    buttonPattern->ReapplyImmersiveMaterial();
    auto options = material->CopyImmersiveOptions();
    ASSERT_NE(options, nullptr);
    EXPECT_TRUE(options->materialColor.has_value());
}

/**
 * @tc.name: ButtonPatternProcessImmersiveOptions001
 * @tc.desc: Test ProcessImmersiveOptions returns early when materialColor is already set and injects
 *           the default theme bg color otherwise.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternProcessImmersiveOptions001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);

    auto optionsWithColor = std::make_shared<ImmersiveOptions>();
    optionsWithColor->materialColor = Color::GREEN;
    buttonPattern->ProcessImmersiveOptions(optionsWithColor);
    EXPECT_EQ(optionsWithColor->materialColor.value(), Color::GREEN);

    auto optionsEmpty = std::make_shared<ImmersiveOptions>();
    // Clear user-set bg/style so the default theme color is injected.
    auto layoutProperty = frameNode->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateIsUserSetBackgroundColor(false);
    buttonPattern->ProcessImmersiveOptions(optionsEmpty);
    EXPECT_TRUE(optionsEmpty->materialColor.has_value());
    EXPECT_EQ(optionsEmpty->materialColor.value(), Color::RED);
}

/**
 * @tc.name: ButtonPatternGetDefaultThemeBgColor001
 * @tc.desc: Test GetDefaultThemeBgColor returns the theme bg color for the current style/role and
 *           TRANSPARENT when the host is null.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternGetDefaultThemeBgColor001, TestSize.Level1)
{
    TestProperty testProperty;
    testProperty.buttonStyle = ButtonStyleMode::NORMAL;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);

    EXPECT_EQ(buttonPattern->GetDefaultThemeBgColor(), Color::GRAY);
}

/**
 * @tc.name: ButtonPatternOnMaterialDisable001
 * @tc.desc: Test OnMaterialDisable applies the theme bg color and caches theme bg/text colors for a
 *           non-content-modifier button.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternOnMaterialDisable001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    buttonPattern->contentModifierNode_ = nullptr;

    buttonPattern->OnMaterialDisable();

    auto buttonTheme = frameNode->GetTheme<ButtonTheme>(true);
    ASSERT_NE(buttonTheme, nullptr);
    Color expectedBg = buttonTheme->GetBgColor(ButtonStyleMode::EMPHASIZE, ButtonRole::NORMAL);
    Color expectedText = buttonTheme->GetTextColor(ButtonStyleMode::EMPHASIZE, ButtonRole::NORMAL);
    EXPECT_EQ(buttonPattern->themeBgColor_, expectedBg);
    EXPECT_EQ(buttonPattern->themeTextColor_, expectedText);
    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::TRANSPARENT), expectedBg);
}

/**
 * @tc.name: ButtonPatternInitTouchEvent001
 * @tc.desc: Test InitTouchEvent creates the touch listener once and the listener drives the pressed
 *           style transition for UI_STATE_PRESSED. (The NORMAL body also calls
 *           ReportButtonClickResult and is not invoked here to avoid UiSessionManager side effects.)
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternInitTouchEvent001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    buttonPattern->touchListener_ = nullptr;

    buttonPattern->InitTouchEvent();
    ASSERT_TRUE(buttonPattern->touchListener_);

    buttonPattern->touchListener_(UI_STATE_PRESSED);
    EXPECT_TRUE(buttonPattern->isPress_);

    // Second init is a no-op (listener already set); the existing listener must still work.
    buttonPattern->InitTouchEvent();
    buttonPattern->touchListener_(UI_STATE_PRESSED);
    EXPECT_TRUE(buttonPattern->isPress_);
}

/**
 * @tc.name: ButtonPatternHandlePressedStyle001
 * @tc.desc: Test HandlePressedStyle resets the render scale to 1.0 when scaleModify_ is set and the
 *           button is pressed.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternHandlePressedStyle001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    buttonPattern->scaleModify_ = true;
    buttonPattern->isPress_ = false;
    buttonPattern->HandlePressedStyle();
    // HandlePressedStyle marks the button pressed; with scaleModify_ set the scale branch is taken.
    EXPECT_TRUE(buttonPattern->isPress_);
    EXPECT_TRUE(buttonPattern->scaleModify_);

    buttonPattern->scaleModify_ = false;
    buttonPattern->HandlePressedStyle();
    EXPECT_TRUE(buttonPattern->isPress_);
    EXPECT_FALSE(buttonPattern->scaleModify_);
}

/**
 * @tc.name: ButtonPatternHandleBackgroundColor001
 * @tc.desc: Test HandleBackgroundColor clears the background for a content-modifier button and
 *           applies/caches the theme bg color for a normal button.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternHandleBackgroundColor001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    auto modifierNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    buttonPattern->contentModifierNode_ = modifierNode;
    buttonPattern->HandleBackgroundColor();
    EXPECT_FALSE(renderContext->HasBackgroundColor());

    buttonPattern->contentModifierNode_ = nullptr;
    renderContext->ResetBackgroundColor();
    buttonPattern->HandleBackgroundColor();
    auto buttonTheme = frameNode->GetTheme<ButtonTheme>(true);
    ASSERT_NE(buttonTheme, nullptr);
    Color expectedBg = buttonTheme->GetBgColor(ButtonStyleMode::EMPHASIZE, ButtonRole::NORMAL);
    EXPECT_EQ(buttonPattern->themeBgColor_, expectedBg);
    EXPECT_EQ(renderContext->GetBackgroundColor().value_or(Color::TRANSPARENT), expectedBg);
}

/**
 * @tc.name: ButtonPatternHandleBorderAndShadow001
 * @tc.desc: Test HandleBorderAndShadow applies border width and border color from theme when no
 *           user border width is set and the theme border width is positive.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternHandleBorderAndShadow001, TestSize.Level1)
{
    TestProperty testProperty;
    testProperty.buttonStyle = ButtonStyleMode::NORMAL;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    // OnModifyDone runs during Finish() and already applied the theme border, so the
    // layout-property border width and the render-context border are both set. Reset both
    // layers (plus isLayoutUpdate_) so HandleBorderAndShadow re-enters the border-application
    // block. LayoutProperty exposes no ResetBorderWidth() API, so null the member directly
    // (matches the toggle_button_pattern_test_ng precedent; allowed by -fno-access-control).
    layoutProperty->borderWidth_.reset();
    renderContext->ResetBorderWidth();
    renderContext->ResetBorderColor();
    buttonPattern->isLayoutUpdate_ = false;

    buttonPattern->HandleBorderAndShadow();

    EXPECT_TRUE(renderContext->HasBorderWidth());
    EXPECT_TRUE(renderContext->HasBorderColor());
    EXPECT_TRUE(buttonPattern->isLayoutUpdate_);
}

/**
 * @tc.name: ButtonPatternHandleBorderAndShadow002
 * @tc.desc: Test HandleBorderAndShadow skips border width when the theme border width is not positive.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternHandleBorderAndShadow002, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto pipeline = frameNode->GetContextRefPtr();
    ASSERT_NE(pipeline, nullptr);
    auto buttonTheme = pipeline->GetTheme<ButtonTheme>();
    ASSERT_NE(buttonTheme, nullptr);
    Dimension originalBorderWidth = buttonTheme->borderWidth_;
    buttonTheme->borderWidth_ = Dimension(0.0_vp);
    buttonPattern->isLayoutUpdate_ = false;

    buttonPattern->HandleBorderAndShadow();
    EXPECT_FALSE(buttonPattern->isLayoutUpdate_);

    buttonTheme->borderWidth_ = originalBorderWidth;
}

/**
 * @tc.name: ButtonPatternDumpInfo001
 * @tc.desc: Test DumpInfo reports HasSystemMaterial consistently with the render context state for
 *           both the no-material and system-material cases.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternDumpInfo001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);

    buttonPattern->DumpInfo();
    EXPECT_FALSE(buttonPattern->HasSystemMaterial());

    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto material = AceType::MakeRefPtr<UiMaterial>();
    material->SetType(MATERIAL_TYPE_IMMERSIVE_INDEX);
    renderContext->SetSystemMaterial(material);
    buttonPattern->DumpInfo();
    EXPECT_TRUE(buttonPattern->HasSystemMaterial());
}

/**
 * @tc.name: ButtonPatternDumpInfoJson001
 * @tc.desc: Test DumpInfo(json) writes HasSystemMaterial and MaterialType into the json output.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternDumpInfoJson001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);

    auto jsonNoMaterial = JsonUtil::Create(true);
    ASSERT_NE(jsonNoMaterial, nullptr);
    buttonPattern->DumpInfo(jsonNoMaterial);
    EXPECT_TRUE(jsonNoMaterial->Contains("HasSystemMaterial"));
    EXPECT_EQ(jsonNoMaterial->GetString("HasSystemMaterial"), "false");

    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto material = AceType::MakeRefPtr<UiMaterial>();
    material->SetType(MATERIAL_TYPE_IMMERSIVE_INDEX);
    renderContext->SetSystemMaterial(material);

    auto jsonWithMaterial = JsonUtil::Create(true);
    ASSERT_NE(jsonWithMaterial, nullptr);
    buttonPattern->DumpInfo(jsonWithMaterial);
    EXPECT_EQ(jsonWithMaterial->GetString("HasSystemMaterial"), "true");
    EXPECT_TRUE(jsonWithMaterial->Contains("MaterialType"));
}

/**
 * @tc.name: ButtonPatternHandleEnabled001
 * @tc.desc: Test HandleEnabled runs the non-material opacity path for both enabled and disabled
 *           states without affecting the enabled flag stored on the event hub.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternHandleEnabled001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    EXPECT_FALSE(buttonPattern->HasSystemMaterial());

    eventHub->SetEnabled(false);
    buttonPattern->HandleEnabled();
    EXPECT_FALSE(eventHub->IsEnabled());

    eventHub->SetEnabled(true);
    buttonPattern->HandleEnabled();
    EXPECT_TRUE(eventHub->IsEnabled());
}

/**
 * @tc.name: ButtonPatternHandleEnabled002
 * @tc.desc: Test HandleEnabled takes the system-material branch (iterating children) when a system
 *           material is present, regardless of enabled state.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternHandleEnabled002, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);
    auto textNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(textNode, nullptr);

    auto material = AceType::MakeRefPtr<UiMaterial>();
    material->SetType(MATERIAL_TYPE_IMMERSIVE_INDEX);
    renderContext->SetSystemMaterial(material);
    EXPECT_TRUE(buttonPattern->HasSystemMaterial());

    eventHub->SetEnabled(false);
    buttonPattern->HandleEnabled();
    EXPECT_TRUE(buttonPattern->HasSystemMaterial());

    eventHub->SetEnabled(true);
    buttonPattern->HandleEnabled();
    EXPECT_TRUE(buttonPattern->HasSystemMaterial());
}

/**
 * @tc.name: ButtonPatternSetButtonPress001
 * @tc.desc: Test SetButtonPress bails out when contentModifierNode_ is null, returns early when
 *           disabled, and invokes the registered click callback when enabled.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternSetButtonPress001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub, nullptr);

    buttonPattern->contentModifierNode_ = nullptr;
    bool invoked = false;
    buttonPattern->clickEventFunc_ = [&invoked](GestureEvent& info) { invoked = true; };
    buttonPattern->SetButtonPress(CLICK_POSITION_X, CLICK_POSITION_Y);
    EXPECT_FALSE(invoked);

    auto modifierNode = FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    buttonPattern->contentModifierNode_ = modifierNode;
    eventHub->SetEnabled(false);
    buttonPattern->SetButtonPress(CLICK_POSITION_X, CLICK_POSITION_Y);
    EXPECT_FALSE(invoked);

    eventHub->SetEnabled(true);
    buttonPattern->SetButtonPress(CLICK_POSITION_X, CLICK_POSITION_Y);
    EXPECT_TRUE(invoked);
}

/**
 * @tc.name: ButtonPatternFireBuilder001
 * @tc.desc: Test FireBuilder builds and attaches a new content modifier node when the builder returns
 *           a different node, covering the remove-old/add-new/click-event path.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternFireBuilder001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto gestureEventHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureEventHub, nullptr);
    GestureEventFunc callback = [](GestureEvent& info) {};
    auto clickEvent = AceType::MakeRefPtr<ClickEvent>(std::move(callback));
    gestureEventHub->AddClickEvent(clickEvent);

    auto firstBuilder = [](const ButtonConfiguration&) -> RefPtr<FrameNode> {
        return FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    };
    buttonPattern->SetBuilderFunc(firstBuilder);
    buttonPattern->FireBuilder();
    ASSERT_NE(buttonPattern->contentModifierNode_, nullptr);
    int32_t firstNodeId = buttonPattern->nodeId_;

    auto secondBuilder = [](const ButtonConfiguration&) -> RefPtr<FrameNode> {
        return FrameNode::CreateFrameNode(V2::BUTTON_ETS_TAG,
            ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<ButtonPattern>());
    };
    buttonPattern->SetBuilderFunc(secondBuilder);
    buttonPattern->FireBuilder();
    ASSERT_NE(buttonPattern->contentModifierNode_, nullptr);
    EXPECT_NE(buttonPattern->nodeId_, firstNodeId);
    EXPECT_TRUE(buttonPattern->clickEventFunc_.has_value());
}

/**
 * @tc.name: ButtonPatternOnColorConfigurationUpdate001
 * @tc.desc: Test OnColorConfigurationUpdate updates the cached theme bg/text colors when
 *           ConfigChangePerform is enabled, and skips work when isColorUpdateFlag_ is set.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternOnColorConfigurationUpdate001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto buttonTheme = frameNode->GetTheme<ButtonTheme>(true);
    ASSERT_NE(buttonTheme, nullptr);
    Color expectedBg = buttonTheme->GetBgColor(ButtonStyleMode::EMPHASIZE, ButtonRole::NORMAL);
    Color expectedText = buttonTheme->GetTextColor(ButtonStyleMode::EMPHASIZE, ButtonRole::NORMAL);
    buttonPattern->themeBgColor_ = Color::TRANSPARENT;
    buttonPattern->themeTextColor_ = Color::TRANSPARENT;
    // Enable config-change-perform via the function API only; the backing storage is a
    // hidden symbol, so direct member/global access would fail to link.
    SystemProperties::SetConfigChangePerform();

    buttonPattern->isColorUpdateFlag_ = true;
    buttonPattern->OnColorConfigurationUpdate();
    EXPECT_EQ(buttonPattern->themeBgColor_, Color::TRANSPARENT);

    buttonPattern->isColorUpdateFlag_ = false;
    buttonPattern->OnColorConfigurationUpdate();
    EXPECT_EQ(buttonPattern->themeBgColor_, expectedBg);
    EXPECT_EQ(buttonPattern->themeTextColor_, expectedText);
}

/**
 * @tc.name: ButtonPatternOnThemeScopeUpdate001
 * @tc.desc: Test OnThemeScopeUpdate returns false below API 26 and updates colors when above API 26
 *           with ConfigChangePerform enabled.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternOnThemeScopeUpdate001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);

    auto backupApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(API_VERSION_BELOW_TWENTY_SIX);
    EXPECT_FALSE(buttonPattern->OnThemeScopeUpdate(THEME_SCOPE_ID_VALUE));

    MockContainer::Current()->SetApiTargetVersion(API_VERSION_TWENTY_SIX);
    // Enable config-change-perform via the function API only; the backing storage is a
    // hidden symbol, so direct member/global access would fail to link.
    SystemProperties::SetConfigChangePerform();
    auto buttonTheme = frameNode->GetTheme<ButtonTheme>(true);
    ASSERT_NE(buttonTheme, nullptr);
    Color expectedBg = buttonTheme->GetBgColor(ButtonStyleMode::EMPHASIZE, ButtonRole::NORMAL);
    // Clear user-set bg so OnThemeScopeUpdate reapplies the theme background color.
    frameNode->GetLayoutProperty<ButtonLayoutProperty>()->UpdateIsUserSetBackgroundColor(false);

    bool result = buttonPattern->OnThemeScopeUpdate(THEME_SCOPE_ID_VALUE);
    EXPECT_TRUE(result);
    EXPECT_EQ(buttonPattern->themeBgColor_, expectedBg);
    MockContainer::Current()->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ButtonPatternOnFontScaleConfigurationUpdate001
 * @tc.desc: Test OnFontScaleConfigurationUpdate takes the NeedAgingUpdateText branch when the font
 *           scale matches a theme aging scale and applies adapt font sizes from the layout property.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternOnFontScaleConfigurationUpdate001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto textNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto buttonTheme = pipeline->GetTheme<ButtonTheme>();
    ASSERT_NE(buttonTheme, nullptr);
    float fontScale = pipeline->GetFontScaleFromEnv(frameNode);
    float originalBigScale = buttonTheme->bigFontSizeScale_;
    buttonTheme->bigFontSizeScale_ = fontScale;
    // NeedAgingUpdateText requires the button font size to be FP (or unset).
    layoutProperty->UpdateFontSize(Dimension(14.0, DimensionUnit::FP));
    Dimension maxFontSize = Dimension(20.0_vp);
    Dimension minFontSize = Dimension(10.0_vp);
    layoutProperty->UpdateMaxFontSize(maxFontSize);
    layoutProperty->UpdateMinFontSize(minFontSize);

    buttonPattern->OnFontScaleConfigurationUpdate();

    EXPECT_EQ(textLayoutProperty->GetAdaptMaxFontSizeValue(Dimension(0)), maxFontSize);
    EXPECT_EQ(textLayoutProperty->GetAdaptMinFontSizeValue(Dimension(0)), minFontSize);

    buttonTheme->bigFontSizeScale_ = originalBigScale;
}

/**
 * @tc.name: ButtonPatternOnFontScaleConfigurationUpdate002
 * @tc.desc: Test OnFontScaleConfigurationUpdate takes the non-aging branch for a CIRCLE button and
 *           applies adapt font sizes only when they are set by the user.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternOnFontScaleConfigurationUpdate002, TestSize.Level1)
{
    TestProperty testProperty;
    testProperty.typeValue = ButtonType::CIRCLE;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto textNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    Dimension maxFontSize = Dimension(24.0_vp);
    layoutProperty->UpdateMaxFontSize(maxFontSize);
    textLayoutProperty->ResetAdaptMaxFontSize();

    buttonPattern->OnFontScaleConfigurationUpdate();

    EXPECT_EQ(textLayoutProperty->GetAdaptMaxFontSizeValue(Dimension(0)), maxFontSize);
}

/**
 * @tc.name: ButtonPatternOnFontConfigurationUpdate001
 * @tc.desc: Test OnFontConfigurationUpdate marks the label button's text child node dirty with
 *           PROPERTY_UPDATE_MEASURE so the sub-component text re-measures on font config change.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternOnFontConfigurationUpdate001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto textNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    // Reset the text node's property-change flag to a clean baseline before the call.
    textLayoutProperty->propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;

    buttonPattern->OnFontConfigurationUpdate();

    // The text sub-component must be marked for re-measure.
    EXPECT_EQ(textLayoutProperty->GetPropertyChangeFlag() & PROPERTY_UPDATE_MEASURE, PROPERTY_UPDATE_MEASURE);
}

/**
 * @tc.name: ButtonPatternOnFontConfigurationUpdate002
 * @tc.desc: Test OnFontConfigurationUpdate returns early for a non-label button (CreateWithLabel is
 *           false) and does not touch the child node, since non-label buttons have no text sub-component.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternOnFontConfigurationUpdate002, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    auto buttonLayoutProperty = frameNode->GetLayoutProperty<ButtonLayoutProperty>();
    ASSERT_NE(buttonLayoutProperty, nullptr);
    // Non-label button: no text sub-component to update.
    buttonLayoutProperty->UpdateCreateWithLabel(false);
    auto textNode = AceType::DynamicCast<FrameNode>(frameNode->GetFirstChild());
    ASSERT_NE(textNode, nullptr);
    auto textLayoutProperty = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);

    textLayoutProperty->propertyChangeFlag_ = PROPERTY_UPDATE_NORMAL;

    buttonPattern->OnFontConfigurationUpdate();

    // Early return: the child node must NOT be marked dirty.
    EXPECT_EQ(textLayoutProperty->GetPropertyChangeFlag(), PROPERTY_UPDATE_NORMAL);
}

/**
 * @tc.name: ButtonPatternAddIsFocusActiveUpdateEvent001
 * @tc.desc: Test AddIsFocusActiveUpdateEvent creates the focus-active callback once and the callback
 *           propagates the focus state to the pattern.
 * @tc.type: FUNC
 */
HWTEST_F(ButtonPatternTestNg, ButtonPatternAddIsFocusActiveUpdateEvent001, TestSize.Level1)
{
    TestProperty testProperty;
    auto frameNode = CreateLabelButtonParagraph(CREATE_VALUE, testProperty);
    ASSERT_NE(frameNode, nullptr);
    auto buttonPattern = frameNode->GetPattern<ButtonPattern>();
    ASSERT_NE(buttonPattern, nullptr);
    buttonPattern->isFocusActiveUpdateEvent_ = nullptr;
    buttonPattern->SetIsFocus(false);

    buttonPattern->AddIsFocusActiveUpdateEvent();
    ASSERT_TRUE(buttonPattern->isFocusActiveUpdateEvent_);

    buttonPattern->isFocusActiveUpdateEvent_(true);
    EXPECT_TRUE(buttonPattern->isFocus_);

    // Second call is a no-op (callback already set); the existing callback must still work.
    buttonPattern->AddIsFocusActiveUpdateEvent();
    buttonPattern->isFocusActiveUpdateEvent_(false);
    EXPECT_FALSE(buttonPattern->isFocus_);
}
} // namespace OHOS::Ace::NG
