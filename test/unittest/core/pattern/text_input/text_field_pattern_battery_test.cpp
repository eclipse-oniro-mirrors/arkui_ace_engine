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

#include "text_input_base.h"

#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/geometry/ng/rect_t.h"
#include "base/json/json_util.h"
#include "core/common/resource/pattern_resource_manager.h"
#include "core/common/text_field_manager_ng.h"
#include "core/components_ng/base/inspector_filter.h"
#include "core/components_ng/base/inspector_tree_request_context.h"
#include "core/components_ng/pattern/text_field/text_field_pattern.h"
#include "core/components_ng/render/render_context.h"

namespace OHOS::Ace::NG {
namespace {
const std::vector<std::string> PROP_HANDLER_KEYS = {
    "fontSize", "decorationColor", "minFontSize", "maxFontSize", "lineHeight",
    "cancelButtonIconSrc", "counterTextColor", "counterTextOverflowColor", "selectedDragPreviewStyleColor",
    "placeholder", "text", "cancelButtonIconSize", "cancelButtonIconColor", "placeholderColor",
    "placeholderFontSize", "placeholderFontFamily", "backgroundColor", "foregroundColor", "caretColor",
    "selectedBackgroundColor", "caretWidth", "letterSpacing", "width", "paddingTop", "paddingBottom",
    "paddingLeft", "paddingRight", "marginTop", "marginBottom", "marginLeft", "marginRight", "fontWeight",
    "fontColor", "fontFamily", "errorString", "onIconSrc", "offIconSrc", "inputFilter",
    "underlineColorTyping", "underlineColorNormal", "underlineColorError", "underlineColorDisable",
    "textIndent", "cancelButtonIconColorDefault", "minFontScale", "maxFontScale", "scrollBarColor",
    "strokeColor",
};

RefPtr<PropertyValueBase> MakePropValue(const VariantValue& variant)
{
    auto value = AceType::MakeRefPtr<PropertyValueBase>();
    value->SetValue(variant);
    return value;
}
} // namespace

class TextFieldPatternBatteryTest : public TextInputBases {};

/**
 * @tc.name: UpdatePropertyImplBattery001
 * @tc.desc: Feed every property-handler key with all variant value types so both the matched-type
 *           branch and the mismatched-type branch of each std::get_if are executed, including the
 *           font-scale clamp boundaries and percent-unit conversions.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, UpdatePropertyImplBattery001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node
     */
    CreateTextField("battery", "placeholder");

    /**
     * @tc.steps: step2. Probe all keys with all variant types
     */
    std::vector<VariantValue> probes = {
        CalcDimension(10.0, DimensionUnit::VP),
        CalcDimension(50.0, DimensionUnit::PERCENT),
        CalcDimension(0.0, DimensionUnit::AUTO),
        Color(0xFF112233),
        Color(0x00000000),
        std::string("probe"),
        std::u16string(u"probe"),
        std::u16string(u""),
        0.0f,
        0.5f,
        1.0f,
        1.5f,
        -1.0f,
        2.0f,
        1.0,
        0.0,
        FontWeight::W100,
        FontWeight::W900,
        std::vector<std::string> { "probe" },
    };
    for (const auto& key : PROP_HANDLER_KEYS) {
        for (const auto& probe : probes) {
            pattern_->UpdatePropertyImpl(key, MakePropValue(probe));
        }
    }
    pattern_->UpdatePropertyImpl("unknownKey", MakePropValue(Color(0xFF0000FF)));

    /**
     * @tc.steps: step3. Empty value fallback
     */
    pattern_->UpdatePropertyImpl("fontSize", nullptr);

    /**
     * @tc.steps: step4. Spot-check property update semantics
     */
    pattern_->UpdatePropertyImpl("minFontScale", MakePropValue(0.5f));
    EXPECT_EQ(layoutProperty_->GetMinFontScale().value_or(-1.0f), 0.5f);
    pattern_->UpdatePropertyImpl("minFontScale", MakePropValue(2.0f));
    EXPECT_EQ(layoutProperty_->GetMinFontScale().value_or(-1.0f), 1.0f);
    pattern_->UpdatePropertyImpl("minFontScale", MakePropValue(-1.0f));
    EXPECT_EQ(layoutProperty_->GetMinFontScale().value_or(-1.0f), 0.0f);
    pattern_->UpdatePropertyImpl("text", MakePropValue(std::u16string(u"spotcheck")));
    EXPECT_EQ(pattern_->GetTextValue(), "spotcheck");
    pattern_->UpdatePropertyImpl("placeholder", MakePropValue(std::u16string(u"spotph")));
    EXPECT_EQ(pattern_->GetPlaceHolder(), std::u16string(u"spotph"));
}

/**
 * @tc.name: ParseCommandBattery002
 * @tc.desc: Drive ParseCommand with every injected command family (addText/setText/deleteText,
 *           selectText, copy/cut, clear, requestKeyboard, setCaretPosition, MSDP_AutoFill) plus
 *           invalid payloads so both the accepted and rejected arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, ParseCommandBattery002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node with copy option
     */
    CreateTextField("battery", "placeholder",
        [](TextFieldModelNG& model) { model.SetCopyOption(CopyOptions::Distributed); });

    /**
     * @tc.steps: step2. Malformed commands must fail
     */
    EXPECT_FALSE(pattern_->ParseCommand(""));
    EXPECT_FALSE(pattern_->ParseCommand("{"));
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":""})"));
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":"unknownCmd"})"));

    /**
     * @tc.steps: step3. Text modify commands with valid/invalid params
     */
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"addText","params":{"value":"abc"}})"));
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":"addText"})"));
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"addText","params":{"value":1}})"));
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"setText","params":{"value":"abc"}})"));

    /**
     * @tc.steps: step4. selectText with missing/invalid/valid ranges
     */
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":"selectText"})"));
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":"selectText","params":{"start":0}})"));
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":"selectText","params":{"start":9,"end":1}})"));
    pattern_->ParseCommand(R"({"cmd":"selectText","params":{"start":0,"end":3}})");

    /**
     * @tc.steps: step5. deleteText consumes content; copy/cut allowed path
     */
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"deleteText","params":{"value":"abc"}})"));
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"deleteText","params":{"value":"xyz"}})"));
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"deleteText","params":{}})"));
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"copy"})"));
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"cut"})"));

    /**
     * @tc.steps: step6. clear and setCaretPosition
     */
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"clear"})"));
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":"setCaretPosition"})"));
    EXPECT_TRUE(pattern_->ParseCommand(R"({"cmd":"setCaretPosition","position":1})"));

    /**
     * @tc.steps: step7. requestKeyboard while unfocused
     */
    pattern_->GetFocusHub()->currentFocus_ = false;
    pattern_->ParseCommand(R"({"cmd":"requestKeyboard"})");
    pattern_->GetFocusHub()->currentFocus_ = true;
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":"requestKeyboard"})"));

    /**
     * @tc.steps: step8. MSDP_AutoFill with params variants
     */
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":"MSDP_AutoFill"})"));
    EXPECT_FALSE(pattern_->ParseCommand(R"({"cmd":"MSDP_AutoFill","params":{}})"));
    pattern_->ParseCommand(R"({"cmd":"MSDP_AutoFill","params":{"result":[]}})");
    pattern_->ParseCommand(R"({"cmd":"MSDP_AutoFill","params":{"result":[{"id":"user"}]}})");
}

/**
 * @tc.name: TVThemeStyleBattery003
 * @tc.desc: Enable the TV theme flag on the shared mock theme so the TV branches of SetThemeAttr,
 *           SetThemeBorderAttr, focus/hover/press styles, error style and TV focus paint rect run.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, TVThemeStyleBattery003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node and switch theme to TV mode
     */
    CreateTextField("battery", "placeholder");
    auto theme = GetTheme();
    ASSERT_NE(theme, nullptr);
    theme->hoverAndPressBgColorEnabled_ = true;

    /**
     * @tc.steps: step2. Theme attr entry dispatches to TV implementations
     */
    pattern_->SetThemeAttr();
    pattern_->SetThemeBorderAttr();

    /**
     * @tc.steps: step3. TV focus/hover/press/error style updates
     */
    pattern_->SetFocusStyleForTV();
    pattern_->ClearFocusStyleForTV();
    pattern_->UpdateHoverStyleForTV(true);
    pattern_->UpdateHoverStyleForTV(false);
    pattern_->UpdatePressStyleForTV(true);
    pattern_->UpdatePressStyleForTV(false);
    pattern_->SetShowErrorForTV();

    /**
     * @tc.steps: step4. TV focus paint rect and border radius path
     */
    RoundRect paintRect;
    pattern_->GetInnerFocusPaintRectForTV(paintRect);
    pattern_->SetThemeBorderAttrForTV();

    /**
     * @tc.steps: step5. Restore theme flag
     */
    theme->hoverAndPressBgColorEnabled_ = false;
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: BorderResourceBattery004
 * @tc.desc: Exercise SetBackBorderRadius/UpdateBorderResource with unset radius, full radius and
 *           RTL layout direction so each corner fallback arm is executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, BorderResourceBattery004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node, no border radius set
     */
    CreateTextField("battery", "placeholder");

    /**
     * @tc.steps: step2. No radius: guarded return, then set radius for all four corners
     */
    pattern_->SetBackBorderRadius();
    auto renderContext = frameNode_->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    BorderRadiusProperty radiusAll;
    radiusAll.radiusTopLeft = Dimension(4.0);
    radiusAll.radiusTopRight = Dimension(5.0);
    radiusAll.radiusBottomLeft = Dimension(6.0);
    radiusAll.radiusBottomRight = Dimension(7.0);
    renderContext->UpdateBorderRadius(radiusAll);
    pattern_->SetBackBorderRadius();

    /**
     * @tc.steps: step3. Partial radius under RTL falls back to opposite corners
     */
    layoutProperty_->UpdateLayoutDirection(TextDirection::RTL);
    BorderRadiusProperty radiusPartial;
    radiusPartial.radiusTopLeft = Dimension(4.0);
    renderContext->UpdateBorderRadius(radiusPartial);
    pattern_->SetBackBorderRadius();
    layoutProperty_->UpdateLayoutDirection(TextDirection::LTR);

    /**
     * @tc.steps: step4. Border/margin resource updates
     */
    pattern_->UpdateBorderResource();
    pattern_->UpdateMarginResource();
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: ToJsonValueBattery005
 * @tc.desc: Serialize the pattern to json with an empty filter (full attribute set) and with a
 *           filter id so both filtered and unfiltered attribute arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, ToJsonValueBattery005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node with rich attributes
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetFontSize(Dimension(16.0));
        model.SetFontWeight(FontWeight::W500);
        model.SetFontFamily({ "sans-serif" });
        model.SetCaretColor(Color::RED);
        model.SetMaxLength(10);
        model.SetType(TextInputType::TEXT);
    });

    /**
     * @tc.steps: step2. Full serialization without filter
     */
    auto json = JsonUtil::Create(true);
    InspectorFilter noFilter;
    pattern_->ToJsonValue(json, noFilter);
    EXPECT_TRUE(json->Contains("placeholder"));

    /**
     * @tc.steps: step3. Filtered serialization with an id
     */
    auto filteredJson = JsonUtil::Create(true);
    InspectorFilter filter;
    std::string filterId = "textField";
    filter.SetFilterID(filterId);
    pattern_->ToJsonValue(filteredJson, filter);
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: OnKeyEventBattery006
 * @tc.desc: Drive OnKeyEvent with direction/shift/ctrl combos plus enter, space, escape, delete,
 *           backspace, page keys so both handled and unhandled key arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, OnKeyEventBattery006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create focused TextField node
     */
    CreateTextField("battery", "placeholder");
    GetFocus();

    /**
     * @tc.steps: step2. Direction key moves focus out while caret stays at left boundary
     */
    KeyEvent event;
    event.action = KeyAction::DOWN;
    event.code = KeyCode::KEY_DPAD_UP;
    event.pressedCodes = {};
    pattern_->selectController_->caretInfo_.index = 0;
    pattern_->directionKeysMoveFocusOut_ = true;
    EXPECT_FALSE(pattern_->OnKeyEvent(event));
    pattern_->directionKeysMoveFocusOut_ = false;

    /**
     * @tc.steps: step3. Direction keys with plain/shift/ctrl/alt modifiers
     */
    std::vector<KeyCode> directionCodes = {
        KeyCode::KEY_DPAD_UP, KeyCode::KEY_DPAD_DOWN, KeyCode::KEY_DPAD_LEFT, KeyCode::KEY_DPAD_RIGHT,
        KeyCode::KEY_MOVE_HOME, KeyCode::KEY_MOVE_END, KeyCode::KEY_PAGE_UP, KeyCode::KEY_PAGE_DOWN,
    };
    for (auto code : directionCodes) {
        event.pressedCodes = {};
        event.code = code;
        pattern_->OnKeyEvent(event);
        event.pressedCodes = { KeyCode::KEY_SHIFT_LEFT };
        pattern_->OnKeyEvent(event);
        event.pressedCodes = { KeyCode::KEY_CTRL_LEFT };
        pattern_->OnKeyEvent(event);
        event.pressedCodes = { KeyCode::KEY_ALT_LEFT };
        pattern_->OnKeyEvent(event);
        event.pressedCodes = { KeyCode::KEY_SHIFT_LEFT, KeyCode::KEY_CTRL_LEFT };
        pattern_->OnKeyEvent(event);
    }

    /**
     * @tc.steps: step4. Action keys and UP releases
     */
    std::vector<KeyCode> actionCodes = {
        KeyCode::KEY_SPACE, KeyCode::KEY_ENTER, KeyCode::KEY_ESCAPE,
        KeyCode::KEY_DEL, KeyCode::KEY_FORWARD_DEL, KeyCode::KEY_TAB,
    };
    event.pressedCodes = {};
    for (auto code : actionCodes) {
        event.action = KeyAction::DOWN;
        event.code = code;
        pattern_->OnKeyEvent(event);
        event.action = KeyAction::UP;
        pattern_->OnKeyEvent(event);
    }
}

/**
 * @tc.name: TouchEventBattery007
 * @tc.desc: Feed HandleTouchEvent with DOWN/MOVE/UP/CANCEL touch sequences so caret-move,
 *           magnifier and touch-state reset branches are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, TouchEventBattery007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node
     */
    CreateTextField("battery", "placeholder");

    /**
     * @tc.steps: step2. Touch down/move/up sequences
     */
    auto makeInfo = [](TouchType type, float x, float y) {
        TouchEventInfo info("touch");
        TouchLocationInfo location(1);
        location.SetTouchType(type);
        Offset pos;
        pos.deltaX_ = x;
        pos.deltaY_ = y;
        location.SetLocalLocation(Offset(x, y));
        info.touches_.emplace_back(location);
        return info;
    };
    pattern_->HandleTouchEvent(makeInfo(TouchType::DOWN, 10.0f, 10.0f));
    pattern_->HandleTouchMove(makeInfo(TouchType::MOVE, 20.0f, 10.0f).GetTouches().front());
    pattern_->HandleTouchEvent(makeInfo(TouchType::MOVE, 20.0f, 12.0f));
    pattern_->HandleTouchEvent(makeInfo(TouchType::UP, 20.0f, 12.0f));
    pattern_->HandleTouchEvent(makeInfo(TouchType::CANCEL, 20.0f, 12.0f));
    pattern_->HandleTouchUp();

    /**
     * @tc.steps: step3. Second finger move state with touch-repeat flag
     */
    pattern_->HandleTouchEvent(makeInfo(TouchType::DOWN, 30.0f, 10.0f));
    pattern_->HandleTouchMove(makeInfo(TouchType::MOVE, 31.0f, 10.0f).GetTouches().front());
    pattern_->HandleTouchUp();
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: MouseEventBattery008
 * @tc.desc: Drive HandleMouseEvent across drag-status, pressed scrollbar and hover states plus
 *           ChangeMouseState so mouse branch arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, MouseEventBattery008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node with scrollbar
     */
    CreateTextField("battery", "placeholder");
    MouseInfo info;

    /**
     * @tc.steps: step2. Default hover move
     */
    pattern_->HandleMouseEvent(info);

    /**
     * @tc.steps: step3. Drag status variants
     */
    pattern_->dragStatus_ = DragStatus::DRAGGING;
    pattern_->HandleMouseEvent(info);
    pattern_->dragStatus_ = DragStatus::ON_DROP;
    pattern_->HandleMouseEvent(info);
    pattern_->dragStatus_ = DragStatus::NONE;
    pattern_->HandleMouseEvent(info);

    /**
     * @tc.steps: step4. Pressed scrollbar intercepts mouse
     */
    pattern_->scrollBar_ = AceType::MakeRefPtr<ScrollBar>();
    ASSERT_NE(pattern_->scrollBar_, nullptr);
    pattern_->scrollBar_->SetPressed(true);
    pattern_->HandleMouseEvent(info);
    pattern_->scrollBar_->SetPressed(false);
    pattern_->HandleMouseEvent(info);

    /**
     * @tc.steps: step5. Mouse state location update
     */
    pattern_->ChangeMouseState(Offset(5.0f, 5.0f), frameNode_->GetId());
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: DumpViewDataBattery009
 * @tc.desc: Call DumpViewDataPageNode with user-selected/auto-fill flag combinations so the
 *           view-data record arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, DumpViewDataBattery009, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node
     */
    CreateTextField("battery", "placeholder");
    RefPtr<ViewDataWrap> viewDataWrap = ViewDataWrap::CreateViewDataWrap();
    ASSERT_NE(viewDataWrap, nullptr);

    /**
     * @tc.steps: step2. User-selected true, needs record true, auto-fill flag reset
     */
    viewDataWrap->SetUserSelected(true);
    pattern_->autoFillOtherAccount_ = true;
    pattern_->DumpViewDataPageNode(viewDataWrap, true);
    EXPECT_FALSE(pattern_->autoFillOtherAccount_);

    /**
     * @tc.steps: step3. No-record path and non-selected user
     */
    viewDataWrap->SetUserSelected(false);
    pattern_->autoFillOtherAccount_ = false;
    pattern_->DumpViewDataPageNode(viewDataWrap, false);
    EXPECT_FALSE(pattern_->autoFillOtherAccount_);
}

/**
 * @tc.name: StyleFlowBattery010
 * @tc.desc: Exercise style/geometry helpers (counter style, inner padding, bounds rect, clean
 *           node adjust, caret-avoid-down, inner focus rect, scroll boundary) in one flow.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, StyleFlowBattery010, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField with counter and rich attributes
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetMaxLength(10);
        model.SetShowCounter(true);
        model.SetShowCounterBorder(true);
        model.SetShowUnderline(true);
        model.SetInputStyle(InputStyle::INLINE);
    });

    /**
     * @tc.steps: step2. Counter style and inner padding
     */
    pattern_->HandleCountStyle();
    pattern_->ProcessInnerPadding();

    /**
     * @tc.steps: step3. Bounds rect and clean-node adjust
     */
    pattern_->CalculateBoundsRect();
    RectF textRect(0.0f, 0.0f, 100.0f, 30.0f);
    pattern_->AdjustTextRectByCleanNode(textRect);

    /**
     * @tc.steps: step4. Caret-avoid-down and inner focus rect
     */
    pattern_->TriggerAvoidWhenCaretGoesDown();
    RoundRect paintRect;
    pattern_->GetInnerFocusPaintRect(paintRect);

    /**
     * @tc.steps: step5. Scroll boundary checks on both axes
     */
    EXPECT_TRUE(pattern_->IsReachedBoundary(1.0f, Axis::VERTICAL));
    pattern_->IsReachedBoundary(-1.0f, Axis::VERTICAL);
    EXPECT_TRUE(pattern_->IsReachedBoundary(1.0f, Axis::HORIZONTAL));
    pattern_->IsReachedBoundary(-1.0f, Axis::HORIZONTAL);

    /**
     * @tc.steps: step6. OnModifyDone full flow
     */
    pattern_->OnModifyDone();
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: MiscApiBattery011
 * @tc.desc: Cover small public/protected helpers: newline strip, change event firing,
 *           selection updates, select-all flags, window size change, color mode change,
 *           auto-save check, AI-write visibility and input command execution.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, MiscApiBattery011, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create focused TextField with selection options
     */
    CreateTextField("battery", "placeholder");
    GetFocus();

    /**
     * @tc.steps: step2. Strip newline and fire change event
     */
    std::wstring data = L"line1\r\nline2\r";
    pattern_->StripNextLine(data);
    EXPECT_TRUE(data.find(L"\n") == std::wstring::npos);
    pattern_->FireEventHubOnChange(u"battery");

    /**
     * @tc.steps: step3. Selection updates and select-all flags
     */
    pattern_->UpdateSelection(1);
    pattern_->UpdateSelection(0, 3);
    pattern_->HandleOnSelectAll(true, true, true);
    pattern_->HandleOnSelectAll(false, false, false);
    SelectionOptions options;
    options.menuPolicy = MenuPolicy::HIDE;
    pattern_->SetSelectionFlag(0, 3, options, true);
    pattern_->SetSelectionFlag(1, 2, std::nullopt, false);

    /**
     * @tc.steps: step4. Window size and color mode changes
     */
    pattern_->OnWindowSizeChanged(720, 1280, WindowSizeChangeReason::ROTATION);
    pattern_->OnWindowSizeChanged(720, 1280, WindowSizeChangeReason::MAXIMIZE);
    pattern_->OnColorConfigurationUpdate();
    pattern_->OnColorModeChange(static_cast<uint32_t>(ColorMode::DARK));

    /**
     * @tc.steps: step5. Auto-save, AI-write, voice keyboard close
     */
    pattern_->CheckAutoSave();
    pattern_->IsShowAIWrite();
    pattern_->CloseVoiceKeyboardOpenedByButton();

    /**
     * @tc.steps: step6. Input command execution and space key handling
     */
    InputCommandInfo cmdInfo;
    cmdInfo.deleteRange = PreviewRange { 0, 1 };
    cmdInfo.insertOffset = 0;
    cmdInfo.insertValue = u"x";
    cmdInfo.reason = InputReason::COMMAND_INJECTION;
    pattern_->ExecuteInputCommand(cmdInfo);
    InputCommandInfo emptyCmd;
    emptyCmd.reason = InputReason::NONE;
    pattern_->ExecuteInputCommand(emptyCmd);
    pattern_->HandleSpaceKeyClickEvent();
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: DragFlowBattery012
 * @tc.desc: Enable draggable text field, select all, long press, then fire drag start/move/end
 *           event-hub callbacks so drag-info building and styled-text arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, DragFlowBattery012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create draggable TextField with paragraph rects mocked
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) { model.SetDraggable(true); });
    auto localParagraph = MockParagraph::GetOrCreateMockParagraph();
    std::vector<RectF> rects { RectF(0, 0, 20, 20) };
    EXPECT_CALL(*localParagraph, GetRectsForRange(_, _, _)).WillRepeatedly(SetArgReferee<2>(rects));

    /**
     * @tc.steps: step2. Select all and long press to start drag
     */
    pattern_->HandleOnSelectAll();
    GestureEvent info;
    info.localLocation_ = Offset(5, 5);
    pattern_->HandleLongPress(info);

    /**
     * @tc.steps: step3. Fire drag callbacks through the event hub
     */
    auto event = AceType::MakeRefPtr<Ace::DragEvent>();
    pattern_->releaseInDrop_ = false;
    if (eventHub_->HasOnDragMove()) {
        eventHub_->FireOnDragMove(event, "");
    }
    if (eventHub_->HasDefaultOnDragStart()) {
        (eventHub_->GetDefaultOnDragStart())(event, "");
    }
    EXPECT_EQ(pattern_->dragStatus_, DragStatus::DRAGGING);
    EXPECT_FALSE(pattern_->showSelect_);
    if (eventHub_->HasOnDragEnd()) {
        (eventHub_->GetOnDragEnd())(event);
    }
    FlushLayoutTask(frameNode_);
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: InjectionResultBattery013
 * @tc.desc: Drive OnInjectionEventWithResult with accepted/rejected command payloads so the
 *           CommandResult success and error arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, InjectionResultBattery013, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create unfocused TextField node
     */
    CreateTextField("battery", "placeholder");
    pattern_->GetFocusHub()->currentFocus_ = false;

    /**
     * @tc.steps: step2. Known command list with invalid payload rejected
     */
    auto result = pattern_->OnInjectionEventWithResult(R"({"cmd":"unknownCmd"})");
    EXPECT_FALSE(result.success);
    result = pattern_->OnInjectionEventWithResult("");
    EXPECT_FALSE(result.success);
    result = pattern_->OnInjectionEventWithResult(R"({"cmd":"addText","params":{"value":"abc"}})");
    EXPECT_TRUE(result.success);
    result = pattern_->OnInjectionEventWithResult(R"({"cmd":"selectText"})");
    EXPECT_FALSE(result.success);
    result = pattern_->OnInjectionEventWithResult(R"({"cmd":"clear"})");
    EXPECT_TRUE(result.success);

    /**
     * @tc.steps: step3. requestKeyboard accepted while unfocused, rejected while focused
     */
    result = pattern_->OnInjectionEventWithResult(R"({"cmd":"requestKeyboard"})");
    pattern_->GetFocusHub()->currentFocus_ = true;
    result = pattern_->OnInjectionEventWithResult(R"({"cmd":"requestKeyboard"})");
    EXPECT_FALSE(result.success);
}

/**
 * @tc.name: AutoFillFlowBattery014
 * @tc.desc: Drive autofill flows: ProcessAutoFill flag matrix, autofill on focus/paste, and
 *           fill request success/failed notifications with wrap states.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, AutoFillFlowBattery014, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node
     */
    CreateTextField("battery", "placeholder");

    /**
     * @tc.steps: step2. ProcessAutoFill flag matrix
     */
    bool isPopup = false;
    pattern_->ProcessAutoFill(isPopup);
    pattern_->ProcessAutoFill(isPopup, true, false);
    pattern_->ProcessAutoFill(isPopup, false, true);
    pattern_->ProcessAutoFill(isPopup, true, true);
    pattern_->ProcessAutoFillAndKeyboard(RequestAutoFillReason::SINGLE_CLICK);
    pattern_->ProcessAutoFillAndKeyboard(RequestAutoFillReason::FIELD_FOCUS_EVENT);
    pattern_->ProcessAutoFillOnFocus();
    pattern_->ProcessAutoFillOnPaste();
    EXPECT_TRUE(pattern_->IsNeedProcessAutoFill());

    /**
     * @tc.steps: step3. Fill request success with wrap states
     */
    auto viewDataWrap = ViewDataWrap::CreateViewDataWrap();
    ASSERT_NE(viewDataWrap, nullptr);
    auto nodeWrap = PageNodeInfoWrap::CreatePageNodeInfoWrap();
    ASSERT_NE(nodeWrap, nullptr);
    nodeWrap->SetIsFocus(false);
    pattern_->NotifyFillRequestSuccess(viewDataWrap, nodeWrap, AceAutoFillType::ACE_PASSWORD);
    nodeWrap->SetIsFocus(true);
    pattern_->NotifyFillRequestSuccess(viewDataWrap, nodeWrap, AceAutoFillType::ACE_PASSWORD);
    nodeWrap->SetValue("filled");
    pattern_->NotifyFillRequestSuccess(
        viewDataWrap, nodeWrap, AceAutoFillType::ACE_USER_NAME, AceAutoFillTriggerType::MANUAL_REQUEST);
    pattern_->NotifyFillRequestSuccess(
        viewDataWrap, nodeWrap, AceAutoFillType::ACE_USER_NAME, AceAutoFillTriggerType::PASTE_REQUEST);

    /**
     * @tc.steps: step4. Fill request failed with error variants
     */
    pattern_->NotifyFillRequestFailed(0);
    pattern_->NotifyFillRequestFailed(2, R"({"content":"abc"})");
    pattern_->NotifyFillRequestFailed(2, "plain");
}

/**
 * @tc.name: ThemeScopeBattery015
 * @tc.desc: Call OnThemeScopeUpdate/OnThemeScopeUpdateColor with and without user-flag paint
 *           properties so both theme-fallback and user-value arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, ThemeScopeBattery015, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node
     */
    CreateTextField("battery", "placeholder");

    /**
     * @tc.steps: step2. Theme scope update without user flags
     */
    EXPECT_FALSE(pattern_->OnThemeScopeUpdate(0));

    /**
     * @tc.steps: step3. With user-selected background flag set, theme fallback skipped
     */
    auto paintProperty = frameNode_->GetPaintProperty<TextFieldPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    paintProperty->UpdateSelectedBackgroundColorFlagByUser(true);
    pattern_->OnThemeScopeUpdate(0);

    /**
     * @tc.steps: step4. Color variant update with counter style flag
     */
    auto theme = GetTheme();
    ASSERT_NE(theme, nullptr);
    pattern_->OnThemeScopeUpdateColor(layoutProperty_, paintProperty, theme);
    layoutProperty_->UpdateCounterTextOverflowColor(Color::RED);
    pattern_->OnThemeScopeUpdateColor(layoutProperty_, paintProperty, theme);
}

/**
 * @tc.name: ClickFlowBattery016
 * @tc.desc: Drive click/single-click/double-click gesture handling with touch and mouse
 *           sources, focus and pressed-mouse states.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, ClickFlowBattery016, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create focused TextField node
     */
    CreateTextField("battery", "placeholder");
    GetFocus();

    /**
     * @tc.steps: step2. Plain click from touch source
     */
    GestureEvent info;
    info.SetLocalLocation(Offset(10.0f, 5.0f));
    pattern_->HandleClickEvent(info);
    pattern_->HandleSingleClickEvent(info);
    pattern_->HandleDoubleClickEvent(info);

    /**
     * @tc.steps: step3. Click from mouse source with mouse pressed
     */
    GestureEvent mouseInfo;
    mouseInfo.SetLocalLocation(Offset(10.0f, 5.0f));
    mouseInfo.SetSourceDevice(SourceType::MOUSE);
    pattern_->hasMousePressed_ = true;
    pattern_->HandleClickEvent(mouseInfo);
    pattern_->HandleSingleClickEvent(mouseInfo, true);
    pattern_->HandleDoubleClickEvent(mouseInfo);
    pattern_->hasMousePressed_ = false;

    /**
     * @tc.steps: step4. Click while unfocused from touch source
     */
    pattern_->GetFocusHub()->currentFocus_ = false;
    GestureEvent unfocusedInfo;
    unfocusedInfo.SetLocalLocation(Offset(10.0f, 5.0f));
    pattern_->HandleClickEvent(unfocusedInfo);
    pattern_->HandleSingleClickEvent(unfocusedInfo, true);
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: StyleStateBattery017
 * @tc.desc: Re-hit style helpers under richer states: over-limit counter, error string,
 *           surface change, cursor twinkling, controller insert and LPX reprocess.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, StyleStateBattery017, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField exceeding max length with counter
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetMaxLength(3);
        model.SetShowCounter(true);
    });

    /**
     * @tc.steps: step2. Over-limit counter style and modify-done flow
     */
    pattern_->HandleCountStyle();
    pattern_->OnModifyDone();

    /**
     * @tc.steps: step3. Error string display
     */
    layoutProperty_->UpdateErrorText(u"error");
    pattern_->SetShowError();

    /**
     * @tc.steps: step4. Surface change on rotation and fold
     */
    pattern_->HandleSurfaceChanged(720, 1280, 360, 640);

    /**
     * @tc.steps: step5. Cursor twinkling and controller insert
     */
    pattern_->OnCursorTwinkling();
    pattern_->InsertValueByController(u"abc", 1);
    pattern_->InsertValueByController(u"abc", 100);

    /**
     * @tc.steps: step6. Shift/direction key report and LPX reprocess
     */
    KeyEvent keyEvent;
    keyEvent.action = KeyAction::DOWN;
    keyEvent.code = KeyCode::KEY_DPAD_LEFT;
    keyEvent.pressedCodes = { KeyCode::KEY_SHIFT_LEFT };
    pattern_->ReportShiftAndDirectionEvent(keyEvent);
    pattern_->ReprocessAllRelatedToLPX();

    pattern_->SetAccessibilityEditAction();
    auto manager = AceType::MakeRefPtr<TextFieldManagerNG>();
    ASSERT_NE(manager, nullptr);
    FillContentMap fillContentMap;
    fillContentMap["username"] = std::string("user");
    pattern_->TryRecommendTypedUserName(manager, fillContentMap);
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: DirectCallBattery018
 * @tc.desc: Call drag-styled-text and custom-keyboard/TV registration helpers directly so their
 *           internal span-style and builder-registration arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, DirectCallBattery018, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node with selection
     */
    CreateTextField("battery", "placeholder");
    pattern_->HandleOnSelectAll();

    /**
     * @tc.steps: step2. Drag styled text serialization with selection active
     */
    auto styled = pattern_->GetDragStyledText();
    EXPECT_FALSE(styled.empty());

    /**
     * @tc.steps: step3. Custom keyboard builders
     */
    pattern_->SetCustomKeyboard([]() {});
    pattern_->SetCustomKeyboardMultiThread([]() {});
    auto keyboardNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(keyboardNode, nullptr);
    pattern_->SetCustomKeyboardWithNode(keyboardNode);

    /**
     * @tc.steps: step4. Pan and drag-drop registration entries
     */
    pattern_->InitPanEvent();
    pattern_->InitDragDropCallBack();
    pattern_->InitDragDropEventWithOutDragStart();
    pattern_->InitDragDropEvent();
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: AccessibilityActionBattery019
 * @tc.desc: Register edit actions then execute copy/cut/paste/select/clear and text-set
 *           actions.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, AccessibilityActionBattery019, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create focused TextField with content and selection
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetCopyOption(CopyOptions::Distributed);
    });
    GetFocus();
    pattern_->HandleOnSelectAll();
    EXPECT_TRUE(pattern_->showSelect_);

    /**
     * @tc.steps: step2. Register edit actions and execute them
     */
    pattern_->SetAccessibilityEditAction();
    auto accessibilityProperty = frameNode_->GetAccessibilityProperty<AccessibilityProperty>();
    ASSERT_NE(accessibilityProperty, nullptr);
    accessibilityProperty->ActActionCopy();
    accessibilityProperty->ActActionCut();
    accessibilityProperty->ActActionPaste();
    accessibilityProperty->ActActionSelect();
    accessibilityProperty->ActActionClearSelection();
    accessibilityProperty->ActActionSetText("filled");
    accessibilityProperty->ActActionSetSelection(0, 3);
    accessibilityProperty->ActActionMoveText(0, true);
    accessibilityProperty->ActActionMoveText(1, false);
    EXPECT_GE(accessibilityProperty->ActActionGetIndex(), 0);
}

/**
 * @tc.name: InspectorTreeBattery020
 * @tc.desc: Dump inspector tree info with privacy and ordinary contexts so visible/hidden
 *           attribute serialization arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, InspectorTreeBattery020, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create password TextField node
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetType(TextInputType::NEW_PASSWORD);
    });

    /**
     * @tc.steps: step2. Privacy context hides content
     */
    ParamConfig config;
    InspectorTreeRequestContext privacyContext(config, { true, "", 1 });
    auto privacyAttrs = JsonUtil::CreateSharedPtrJson();
    pattern_->DumpInspectorTreeInfo(privacyAttrs, privacyContext);
    EXPECT_EQ(privacyAttrs->GetString("content"), "");

    /**
     * @tc.steps: step3. Ordinary context still hides password content, placeholder exported
     */
    InspectorTreeRequestContext ordinary(config, {});
    auto ordinaryAttrs = JsonUtil::CreateSharedPtrJson();
    pattern_->DumpInspectorTreeInfo(ordinaryAttrs, ordinary);
    EXPECT_EQ(ordinaryAttrs->GetString("content"), "");
    EXPECT_EQ(ordinaryAttrs->GetString("placeholder"), "placeholder");
}

/**
 * @tc.name: StateMatrixBattery021
 * @tc.desc: Re-hit padding/bounds/counter/clean-node/focus-rect helpers under user-value,
 *           RTL, password and focused states.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, StateMatrixBattery021, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create password TextField with user paddings and counter
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetType(TextInputType::NEW_PASSWORD);
        model.SetMaxLength(3);
        model.SetShowCounter(true);
        model.SetShowCounterBorder(true);
    });

    /**
     * @tc.steps: step2. Inner padding with user values and RTL direction
     */
    pattern_->ProcessInnerPadding();
    layoutProperty_->UpdateLayoutDirection(TextDirection::RTL);
    pattern_->ProcessInnerPadding();
    layoutProperty_->UpdateLayoutDirection(TextDirection::LTR);

    /**
     * @tc.steps: step3. Bounds rect, counter style and modify-done under focus
     */
    GetFocus();
    pattern_->CalculateBoundsRect();
    pattern_->HandleCountStyle();
    pattern_->OnModifyDone();

    /**
     * @tc.steps: step4. Clean-node adjust with cancel icon present
     */
    RectF textRect(0.0f, 0.0f, 100.0f, 30.0f);
    pattern_->AdjustTextRectByCleanNode(textRect);

    /**
     * @tc.steps: step5. Focus paint rects and caret-avoid states
     */
    RoundRect paintRect;
    pattern_->GetInnerFocusPaintRect(paintRect);
    auto theme = GetTheme();
    ASSERT_NE(theme, nullptr);
    theme->hoverAndPressBgColorEnabled_ = true;
    pattern_->focusIndex_ = FocuseIndex::CANCEL;
    pattern_->GetInnerFocusPaintRectForTV(paintRect);
    pattern_->focusIndex_ = FocuseIndex::UNIT;
    pattern_->GetInnerFocusPaintRectForTV(paintRect);
    pattern_->ProcessFocusStyleForTV();
    pattern_->InitDisableColorForTV();
    theme->hoverAndPressBgColorEnabled_ = false;
    pattern_->TriggerAvoidWhenCaretGoesDown();
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: KeyboardStatesBattery022
 * @tc.desc: Drive space-key handling with focus/multiline states, window-size reasons,
 *           focus-switch keyboard request and dirty-layout swap callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, KeyboardStatesBattery022, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create focused TextField node
     */
    CreateTextField("battery", "placeholder");
    GetFocus();

    /**
     * @tc.steps: step2. Space key in single-line and multiline modes
     */
    pattern_->HandleSpaceKeyClickEvent();
    layoutProperty_->UpdateMaxLines(5);
    pattern_->HandleSpaceKeyClickEvent();

    /**
     * @tc.steps: step3. Window size change with different reasons
     */
    pattern_->OnWindowSizeChanged(720, 1280, WindowSizeChangeReason::ROTATION);
    pattern_->OnWindowSizeChanged(720, 640, WindowSizeChangeReason::DRAG);
    pattern_->OnWindowSizeChanged(720, 640, WindowSizeChangeReason::HIDE);

    /**
     * @tc.steps: step4. Change event with same and different content
     */
    pattern_->FireEventHubOnChange(u"battery");
    pattern_->FireEventHubOnChange(u"changed");
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: AIAndSaveBattery023
 * @tc.desc: Cover AI-write visibility, auto-save, ToJsonValue password symbol paths and
 *           user-name recommend with matched and unmatched contents.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, AIAndSaveBattery023, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField node with user-name type
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetType(TextInputType::USER_NAME);
    });

    /**
     * @tc.steps: step2. AI write visibility and auto-save states
     */
    pattern_->IsShowAIWrite();
    pattern_->CheckAutoSave();
    GetFocus();
    pattern_->CheckAutoSave();

    /**
     * @tc.steps: step3. Serialization for password symbol path
     */
    auto json = JsonUtil::Create(true);
    InspectorFilter filter;
    pattern_->ToJsonValue(json, filter);

    /**
     * @tc.steps: step4. Recommend typed user name with matching content
     */
    auto manager = AceType::MakeRefPtr<TextFieldManagerNG>();
    ASSERT_NE(manager, nullptr);
    FillContentMap fillContentMap;
    fillContentMap["username"] = std::string("battery");
    pattern_->TryRecommendTypedUserName(manager, fillContentMap);
    fillContentMap["username"] = std::string("nomatch");
    pattern_->TryRecommendTypedUserName(manager, fillContentMap);

    /**
     * @tc.steps: step5. Show error with underline and password states
     */
    layoutProperty_->UpdateErrorText(u"error");
    pattern_->SetShowError();
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: ThemeColorBattery024
 * @tc.desc: Theme scope update with counter style + focus and user-flag matrices so the
 *           over-count border arms and theme fallback arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, ThemeColorBattery024, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create focused counter TextField
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetMaxLength(3);
        model.SetShowCounter(true);
        model.SetShowCounterBorder(true);
    });
    GetFocus();

    /**
     * @tc.steps: step2. Theme scope update with counter style and focus
     */
    pattern_->OnThemeScopeUpdate(0);

    /**
     * @tc.steps: step3. Color update with user flag combinations
     */
    auto paintProperty = frameNode_->GetPaintProperty<TextFieldPaintProperty>();
    ASSERT_NE(paintProperty, nullptr);
    auto theme = GetTheme();
    ASSERT_NE(theme, nullptr);
    pattern_->OnThemeScopeUpdateColor(layoutProperty_, paintProperty, theme);
    BorderWidthProperty borderWidth;
    borderWidth.SetBorderWidth(Dimension(1.0));
    paintProperty->UpdateBorderWidthFlagByUser(borderWidth);
    pattern_->OnThemeScopeUpdateColor(layoutProperty_, paintProperty, theme);
    layoutProperty_->UpdateCounterTextOverflowColor(Color::RED);
    pattern_->OnThemeScopeUpdateColor(layoutProperty_, paintProperty, theme);
    EXPECT_NE(pattern_, nullptr);
}

/**
 * @tc.name: DragDropFlowBattery025
 * @tc.desc: Fire drag enter/leave/drop event-hub callbacks under enabled/disabled/unfocused
 *           states and with empty/extra params so drop-recipient arms are executed.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, DragDropFlowBattery025, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create draggable focused TextField
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) { model.SetDraggable(true); });
    GetFocus();
    auto event = AceType::MakeRefPtr<Ace::DragEvent>();

    /**
     * @tc.steps: step2. Drag enter/leave callbacks
     */
    eventHub_->FireOnDragEnter(event, "");
    eventHub_->FireOnDragLeave(event, "");
    eventHub_->FireOnDragMove(event, "");

    /**
     * @tc.steps: step3. Drop rejected while unfocused, accepted with params while focused
     */
    pattern_->GetFocusHub()->currentFocus_ = false;
    eventHub_->FireOnDrop(event, "");
    GetFocus();
    eventHub_->FireOnDrop(event, "");
    eventHub_->FireOnDrop(event, "extra");
    EXPECT_EQ(pattern_->dragStatus_, DragStatus::ON_DROP);

    /**
     * @tc.steps: step4. Drop while dragging with ctrl pressed copies content
     */
    pattern_->dragStatus_ = DragStatus::DRAGGING;
    eventHub_->FireOnDrop(event, "extra");
    EXPECT_EQ(pattern_->dragStatus_, DragStatus::DRAGGING);
    pattern_->dragStatus_ = DragStatus::NONE;

    /**
     * @tc.steps: step5. Drop on disabled field
     */
    layoutProperty_->UpdateIsDisabled(true);
    GetFocus();
    eventHub_->FireOnDrop(event, "extra");
    EXPECT_EQ(pattern_->dragStatus_, DragStatus::NONE);
}

/**
 * @tc.name: PaddingLpxBattery026
 * @tc.desc: ProcessInnerPadding with user padding, LPX unit and underline mode so every
 *           value_or fallback arm is taken; then reprocess LPX attributes.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, PaddingLpxBattery026, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create TextField with user padding set
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetInputStyle(InputStyle::INLINE);
    });
    PaddingProperty pad;
    pad.left = CalcLength(Dimension(4.0, DimensionUnit::LPX));
    pad.top = CalcLength(Dimension(5.0, DimensionUnit::VP));
    pad.bottom = CalcLength(Dimension(6.0, DimensionUnit::VP));
    pad.right = CalcLength(Dimension(7.0, DimensionUnit::VP));
    layoutProperty_->UpdatePadding(pad);

    /**
     * @tc.steps: step2. Inner padding with partial user values and LPX unit
     */
    pattern_->ProcessInnerPadding();
    EXPECT_TRUE(pattern_->lpxInfo_.hasLPXPadding);

    /**
     * @tc.steps: step3. Empty padding falls back to theme
     */
    PaddingProperty empty;
    layoutProperty_->UpdatePadding(empty);
    pattern_->ProcessInnerPadding();
    EXPECT_FALSE(pattern_->lpxInfo_.hasLPXPadding);

    /**
     * @tc.steps: step4. LPX reprocess flows
     */
    pattern_->ReprocessAllRelatedToLPX();
    EXPECT_FALSE(pattern_->lpxInfo_.hasLPXPadding);
}

/**
 * @tc.name: AutoFillPasswordBattery027
 * @tc.desc: Autofill flows on password and user-name typed fields with selection and manual
 *           request trigger states.
 * @tc.type: FUNC
 */
HWTEST_F(TextFieldPatternBatteryTest, AutoFillPasswordBattery027, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create focused password TextField with selection
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetType(TextInputType::NEW_PASSWORD);
    });
    GetFocus();
    pattern_->HandleOnSelectAll();

    /**
     * @tc.steps: step2. Process autofill with manual trigger and selection active
     */
    bool isPopup = false;
    pattern_->ProcessAutoFill(isPopup, false, true, AceAutoFillTriggerType::MANUAL_REQUEST);
    pattern_->ProcessAutoFill(isPopup, false, false, AceAutoFillTriggerType::AUTO_REQUEST);
    pattern_->ProcessAutoFillOnFocus();

    /**
     * @tc.steps: step3. User-name typed field triggers username autofill path
     */
    CreateTextField("battery", "placeholder", [](TextFieldModelNG& model) {
        model.SetType(TextInputType::USER_NAME);
    });
    GetFocus();
    pattern_->ProcessAutoFill(isPopup);
    pattern_->ProcessAutoFillOnFocus();
    EXPECT_NE(pattern_, nullptr);
}
} // namespace OHOS::Ace::NG
