/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#define private public
#define protected public
#include "core/common/event_manager.h"
#include "base/memory/ace_type.h"
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/color.h"
#include "core/components/hyperlink/hyperlink_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/event/event_hub.h"
#include "core/components_ng/event/input_event.h"
#include "core/components_ng/pattern/hyperlink/hyperlink_model_ng.h"
#include "core/components_ng/pattern/hyperlink/hyperlink_pattern.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/event/key_event.h"
#include "core/event/touch_event.h"
#include "test/mock/frameworks/core/common/mock_font_manager.h"
#include "core/common/font_loader.h"
#include "core/common/resource/pattern_resource_manager.h"
#include "base/utils/system_properties.h"
#include "core/components_ng/event/gesture_event_hub.h"
#include "core/components_ng/pattern/hyperlink/hyperlink_model_static.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
constexpr double RADIUS_DEFAULT = 300.0;
const std::string HYPERLINK_ADDRESS = "https://www.baidu.com";
const std::string HYPERLINK_CONTENT = "baidu";
const std::string HYPERLINK_EXTRAINFO = "{\"url\":\"https://www.baidu.com\",\"title\":\"baidu\"}";
const std::string HYPERLINK_NULL = "";
} // namespace

class HyperlinkTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    static void SetThemeInCreate();
};

void HyperlinkTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    HyperlinkModelNG hyperlinkModelNG;
    SetThemeInCreate();
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, HYPERLINK_CONTENT);
}

void HyperlinkTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void HyperlinkTestNg::SetThemeInCreate()
{
    auto themeManager = AceType::DynamicCast<MockThemeManager>(MockPipelineContext::GetCurrent()->GetThemeManager());
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
        if (type == TextTheme::TypeId()) {
            return AceType::MakeRefPtr<TextTheme>();
        }
        return AceType::MakeRefPtr<HyperlinkTheme>();
    });
}

/**
 * @tc.name: HyperlinkModelNGTextProperty001
 * @tc.desc: Verify hyperlink text layout default multi-language properties.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkModelNGTextProperty001, TestSize.Level1)
{
    auto backupApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    HyperlinkModelNG hyperlinkModelNG;
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, HYPERLINK_CONTENT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_TRUE(textLayoutProperty->GetEnableSmallLanguageTruncationValue(false));
    EXPECT_TRUE(textLayoutProperty->GetOrphanCharOptimizationValue(false));
    MockContainer::Current()->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: HyperlinkModelNGTextProperty002
 * @tc.desc: Verify hyperlink PunctuationOverflow is false by default.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkModelNGTextProperty002, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto fontManager = AceType::MakeRefPtr<MockFontManager>();
    pipeline->fontManager_ = fontManager;
    HyperlinkModelNG hyperlinkModelNG;
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, HYPERLINK_CONTENT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_FALSE(textLayoutProperty->GetPunctuationOverflowValue(false));
}

/**
 * @tc.name: HyperlinkModelNGTextProperty003
 * @tc.desc: Verify hyperlink PunctuationOverflow is true when flag is enabled.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkModelNGTextProperty003, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto fontManager = AceType::MakeRefPtr<MockFontManager>();
    fontManager->punctuationOverflowStyleOptimizeFlag_ = true;
    pipeline->fontManager_ = fontManager;
    HyperlinkModelNG hyperlinkModelNG;
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, HYPERLINK_CONTENT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    EXPECT_TRUE(textLayoutProperty->GetPunctuationOverflowValue(false));
}

/**
 * @tc.name: HyperlinkDrag001
 * @tc.desc: Test Hyperlink drag with src change.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkDrag001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::HYPERLINK_ETS_TAG);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateContent(HYPERLINK_CONTENT);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    frameNode->SetDraggable(true);
    frameNode->MarkModifyDone();
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    hyperlinkPattern->EnableDrag();
    // emulate drag event
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub->GetDefaultOnDragStart(), nullptr);
    auto extraParams =
        eventHub->GetDragExtraParams(std::string(), Point(RADIUS_DEFAULT, RADIUS_DEFAULT), DragEventType::START);
    RefPtr<OHOS::Ace::DragEvent> dragEvent = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    ASSERT_NE(dragEvent, nullptr);
    auto dragDropInfo = (eventHub->GetDefaultOnDragStart())(dragEvent, extraParams);

    // check dragInfo
    EXPECT_EQ(dragDropInfo.extraInfo, HYPERLINK_EXTRAINFO);
}

/**
 * @tc.name: HyperlinkPatternTest001
 * @tc.desc: Test HyperlinkPattern InitInputEvent.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkPatternTest001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    auto inputHub = AceType::MakeRefPtr<InputEventHub>(eventHub);

    hyperlinkPattern->InitInputEvent(inputHub);
    auto onHoverEvent = hyperlinkPattern->onHoverEvent_->onHoverCallback_;
    auto onMouseEvent = hyperlinkPattern->onMouseEvent_->onMouseCallback_;

    auto pipeline = PipelineContext::GetCurrentContext();
    auto mouseStyleManager = pipeline->eventManager_->GetMouseStyleManager();
    onHoverEvent(true);
    EXPECT_EQ(mouseStyleManager->mouseStyleNodeId_.value(), frameNode->GetId());

    onHoverEvent(false);
    EXPECT_FALSE(mouseStyleManager->mouseStyleNodeId_.has_value());

    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    RectF paintRect = { 0.0f, 0.0f, 1.0f, 1.0f };
    renderContext->UpdatePaintRect(paintRect);

    MouseInfo mouseInfo;
    onMouseEvent(mouseInfo);
    EXPECT_FALSE(mouseStyleManager->mouseStyleNodeId_.has_value());
}

/**
 * @tc.name: HyperlinkModelNGTest001
 * @tc.desc: Test HyperlinkModelNG SetDraggable.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkModelNGTest001, TestSize.Level1)
{
    auto themeManager = AceType::DynamicCast<MockThemeManager>(MockPipelineContext::GetCurrent()->GetThemeManager());
    ASSERT_NE(themeManager, nullptr);
    HyperlinkModelNG hyperlinkModelNG;
    SetThemeInCreate();
    auto gestureHub = ViewStackProcessor::GetInstance()->GetMainFrameNodeGestureEventHub();
    hyperlinkModelNG.SetDraggable(false);
    EXPECT_EQ(gestureHub->dragEventActuator_, nullptr);

    hyperlinkModelNG.SetDraggable(false);
    EXPECT_EQ(gestureHub->dragEventActuator_, nullptr);
}

/**
 * @tc.name: HyperlinkModelNGTest002
 * @tc.desc: Test HyperlinkModelNG SetDraggable.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkModelNGTest003, TestSize.Level1)
{
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    HyperlinkModelNG hyperlinkModelNG;
    auto gestureHub = ViewStackProcessor::GetInstance()->GetMainFrameNodeGestureEventHub();

    hyperlinkModelNG.SetDraggable(true);
    EXPECT_TRUE(frameNode->draggable_);

    hyperlinkModelNG.SetDraggable(false);
    EXPECT_FALSE(frameNode->draggable_);

    hyperlinkModelNG.SetDraggable(frameNode, false);
    EXPECT_FALSE(frameNode->draggable_);

    hyperlinkModelNG.SetDraggable(frameNode, true);
    EXPECT_TRUE(frameNode->draggable_);
}

/**
 * @tc.name: HyperlinkPatternTest003
 * @tc.desc: Test HyperlinkPattern InitTouchEvent.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkPatternTest003, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    auto inputHub = AceType::MakeRefPtr<GestureEventHub>(eventHub);
    EXPECT_FALSE(hyperlinkPattern->onTouchEvent_);
    hyperlinkPattern->InitTouchEvent(inputHub);
    EXPECT_TRUE(hyperlinkPattern->onTouchEvent_);
}

/**
 * @tc.name: HyperlinkPatternTest004
 * @tc.desc: Test HyperlinkPattern InitOnKeyEvent.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkPatternTest004, TestSize.Level1)
{
    auto* stack = ViewStackProcessor::GetInstance();
    auto hyperlinkNode = FrameNode::GetOrCreateFrameNode(
        V2::HYPERLINK_ETS_TAG, stack->ClaimNodeId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    stack->Push(hyperlinkNode);
    auto textLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    auto hyperlinkPattern = hyperlinkNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    KeyEvent event;
    event.action = KeyAction::DOWN;
    event.code = KeyCode::KEY_TAB;
    bool result = hyperlinkPattern->OnKeyEvent(event);
    EXPECT_FALSE(result);
    event.code = KeyCode::KEY_SPACE;
    result = hyperlinkPattern->OnKeyEvent(event);
    EXPECT_TRUE(result);
    event.code = KeyCode::KEY_ENTER;
    result = hyperlinkPattern->OnKeyEvent(event);
    EXPECT_TRUE(result);
    event.action = KeyAction::CLICK;
    result = hyperlinkPattern->OnKeyEvent(event);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: HyperlinkPatternTest005
 * @tc.desc: Test HyperlinkPattern OnModifyDone.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkPatternTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Hyperlink and get HyperlinkPattern.
     */
    auto hyperlinkNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(hyperlinkNode, nullptr);
    auto textLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    auto hyperlinkPattern = hyperlinkNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);

    /**
     * @tc.steps: step2. Call OnModifyDone while gestureHub is able or enable.
     * @tc.expected: TextColor of hyperlink is set different.
     */
    auto hub = hyperlinkNode->GetEventHub<EventHub>();
    ASSERT_NE(hub, nullptr);
    auto hyperlinkLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(hyperlinkLayoutProperty, nullptr);
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<HyperlinkTheme>();
    ASSERT_NE(theme, nullptr);
    hub->SetEnabled(true);
    hyperlinkNode->SetDraggable(false);
    hyperlinkLayoutProperty->UpdateTextColor(Color::BLUE);
    hyperlinkPattern->isLinked_ = true;
    hyperlinkPattern->OnModifyDone();
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextColor().value(), Color::BLACK);
    EXPECT_FALSE(hyperlinkPattern->isLinked_);
    hub->SetEnabled(false);
    hyperlinkNode->SetDraggable(true);
    theme->textDisabledColor_ = Color::RED;
    hyperlinkPattern->isLinked_ = true;
    hyperlinkPattern->OnModifyDone();
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextColor().value(), Color::TRANSPARENT);
    EXPECT_FALSE(hyperlinkPattern->isLinked_);
}

/**
 * @tc.name: HyperlinkPatternTest006
 * @tc.desc: Test HyperlinkPattern OnTouchEvent.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkPatternTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Hyperlink and get HyperlinkPattern.
     */
    auto hyperlinkNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(hyperlinkNode, nullptr);
    auto textLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    auto hyperlinkPattern = hyperlinkNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);

    /**
     * @tc.steps: step2. Call OnTouchEvent while isLinked_ is true or false.
     * @tc.expected: DecorationColor of hyperlink text is set.
     */
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<HyperlinkTheme>();
    ASSERT_NE(theme, nullptr);
    theme->textColor_ = Color::RED;
    theme->textLinkedColor_ = Color::GREEN;
    theme->textTouchedColor_ = Color::GRAY;
    theme->textUnSelectedDecoration_ = TextDecoration::UNDERLINE;
    auto hyperlinkLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(hyperlinkLayoutProperty, nullptr);
    hyperlinkLayoutProperty->UpdateTextColor(Color::BLACK);
    hyperlinkLayoutProperty->UpdateTextDecorationColor(Color::BLACK);
    hyperlinkPattern->isLinked_ = true;
    TouchEventInfo touchEventInfo("");
    TouchLocationInfo touchInfo(1);
    touchInfo.SetTouchType(TouchType::DOWN);
    touchEventInfo.changedTouches_.clear();
    touchEventInfo.changedTouches_.emplace_back(touchInfo);
    hyperlinkPattern->OnTouchEvent(touchEventInfo);
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextDecorationColor().value(), Color::RED.BlendColor(Color::BLACK));

    hyperlinkPattern->isLinked_ = false;
    hyperlinkPattern->OnTouchEvent(touchEventInfo);
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextColor().value(), Color::RED.BlendColor(Color::BLACK));
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextDecorationColor().value(), Color::RED.BlendColor(Color::BLACK));

    /**
     * @tc.steps: step3. Call OnTouchEvent while TouchType is UP or DOWN or else.
     * @tc.expected: DecorationColor of hyperlink text is set.
     */
    touchInfo.SetTouchType(TouchType::UP);
    touchEventInfo.changedTouches_.clear();
    touchEventInfo.changedTouches_.emplace_back(touchInfo);
    hyperlinkPattern->OnTouchEvent(touchEventInfo);
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextDecorationFirst(), TextDecoration::NONE);
    touchInfo.SetTouchType(TouchType::CANCEL);
    touchEventInfo.changedTouches_.clear();
    touchEventInfo.changedTouches_.emplace_back(touchInfo);
    hyperlinkPattern->OnTouchEvent(touchEventInfo);
}

/**
 * @tc.name: HyperlinkPatternTest007
 * @tc.desc: Test HyperlinkPattern OnTouchEvent Unnormal Scenario.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkPatternTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Hyperlink and get HyperlinkPattern.
     */
    auto hyperlinkNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(hyperlinkNode, nullptr);
    auto textLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    auto hyperlinkPattern = hyperlinkNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);

    /**
     * @tc.steps: step2. Call OnTouchEvent when the touchEventInfo is empty.
     * @tc.expected: DecorationColor and TextColor of the hyperlink will not change.
     */
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<HyperlinkTheme>();
    ASSERT_NE(theme, nullptr);
    theme->textColor_ = Color::RED;
    theme->textLinkedColor_ = Color::GREEN;
    theme->textTouchedColor_ = Color::GRAY;
    theme->textUnSelectedDecoration_ = TextDecoration::UNDERLINE;
    auto hyperlinkLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(hyperlinkLayoutProperty, nullptr);
    hyperlinkLayoutProperty->UpdateTextColor(Color::BLACK);
    hyperlinkLayoutProperty->UpdateTextDecorationColor(Color::BLACK);
    hyperlinkPattern->isLinked_ = true;
    TouchEventInfo touchEventInfo("");
    hyperlinkPattern->OnTouchEvent(touchEventInfo);
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextDecorationColor().value(), Color::BLACK);
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextColor().value(), Color::BLACK);
}

/**
 * @tc.name: HyperlinkPatternTest008
 * @tc.desc: Test HyperlinkPattern OnHoverEvent.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkPatternTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Hyperlink and get HyperlinkPattern.
     */
    auto hyperlinkNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(hyperlinkNode, nullptr);
    auto textLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    auto hyperlinkPattern = hyperlinkNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);

    /**
     * @tc.steps: step2. Call OnHoverEvent while isLinked_ is true or false.
     * @tc.expected: DecorationColor of hyperlink text is set.
     */
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<HyperlinkTheme>();
    ASSERT_NE(theme, nullptr);
    theme->textColor_ = Color::RED;
    theme->textLinkedColor_ = Color::GREEN;
    theme->textUnSelectedDecoration_ = TextDecoration::UNDERLINE;
    auto hyperlinkLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(hyperlinkLayoutProperty, nullptr);
    hyperlinkLayoutProperty->UpdateTextDecorationColor(Color::BLACK);
    hyperlinkPattern->isLinked_ = true;
    hyperlinkPattern->OnHoverEvent(true);
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextDecorationColor().value(), Color::RED.BlendColor(Color::BLACK));
    hyperlinkPattern->isLinked_ = false;
    hyperlinkPattern->OnHoverEvent(true);
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextDecorationColor().value(), Color::BLACK);
    hyperlinkPattern->OnHoverEvent(false);
    EXPECT_EQ(hyperlinkLayoutProperty->GetTextDecorationFirst(), TextDecoration::NONE);
}

/**
 * @tc.name: EnableDrag001
 * @tc.desc: Test EnableDrag().
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, EnableDrag001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::HYPERLINK_ETS_TAG);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateContent(HYPERLINK_NULL);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    frameNode->SetDraggable(true);
    frameNode->MarkModifyDone();
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    hyperlinkPattern->EnableDrag();
}

/**
 * @tc.name: PreventDefault001
 * @tc.desc: test InitTouchEvent and InitClickEvent
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, PreventDefault001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init Hyperlink node
     */
    HyperlinkModelNG hyperlinkModelNG;
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, HYPERLINK_CONTENT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(pattern, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    /**
     * @tc.steps: step2. Mock TouchEventInfo info and set preventDefault to true
     * @tc.expected: Check the param value
     */
    pattern->InitTouchEvent(gestureHub);
    TouchEventInfo touchInfo("onTouch");
    TouchLocationInfo touchDownInfo(1);
    touchDownInfo.SetTouchType(TouchType::DOWN);
    touchInfo.SetPreventDefault(true);
    touchInfo.SetSourceDevice(SourceType::TOUCH);
    touchInfo.AddTouchLocationInfo(std::move(touchDownInfo));
    pattern->onTouchEvent_->callback_(touchInfo);
    EXPECT_TRUE(pattern->isTouchPreventDefault_);
    /**
     * @tc.steps: step3.Mock GestureEvent info and set preventDefault to true
     * @tc.expected: Check the param value
     */
    pattern->InitClickEvent(gestureHub);
    GestureEvent clickInfo;
    clickInfo.SetPreventDefault(true);
    clickInfo.SetSourceDevice(SourceType::TOUCH);
    pattern->clickListener_->operator()(clickInfo);
    EXPECT_FALSE(pattern->isTouchPreventDefault_);
}

/**
 * @tc.name: PreventDefault002
 * @tc.desc: test InitTouchEvent and InitClickEvent
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, PreventDefault002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Init Hyperlink node
     */
    HyperlinkModelNG hyperlinkModelNG;
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, HYPERLINK_CONTENT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(pattern, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);

    /**
     * @tc.steps: step2. Mock TouchEvent info and set preventDefault to false
     * @tc.expected: Check the param value
     */
    pattern->InitTouchEvent(gestureHub);
    TouchEventInfo touchInfo("onTouch");
    TouchLocationInfo touchDownInfo(1);
    touchDownInfo.SetTouchType(TouchType::DOWN);
    touchInfo.SetPreventDefault(false);
    touchInfo.SetSourceDevice(SourceType::TOUCH);
    touchInfo.AddTouchLocationInfo(std::move(touchDownInfo));
    pattern->onTouchEvent_->callback_(touchInfo);
    EXPECT_FALSE(pattern->isTouchPreventDefault_);
    /**
     * @tc.steps: step3. Mock GestureEvent info and set preventDefault to false
     * @tc.expected: Check the param value
     */
    pattern->InitClickEvent(gestureHub);
    GestureEvent clickInfo;
    clickInfo.SetPreventDefault(false);
    clickInfo.SetSourceDevice(SourceType::TOUCH);
    pattern->clickListener_->operator()(clickInfo);
    EXPECT_FALSE(pattern->isTouchPreventDefault_);
}

/**
 * @tc.name: SetColor001
 * @tc.desc: Test SetColor.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, SetColor001, TestSize.Level1)
{
    HyperlinkModelNG hyperlinkModelNG;
    hyperlinkModelNG.SetResponseRegion(true);
    hyperlinkModelNG.SetColor(Color::BLACK);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto LayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(LayoutProperty, nullptr);
    EXPECT_EQ(LayoutProperty->GetTextColor().value(), Color::BLACK);
}

/**
 * @tc.name: SetColor002
 * @tc.desc: Test SetColor.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, SetColor002, TestSize.Level1)
{
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    HyperlinkModelNG hyperlinkModelNG;
    auto LayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(LayoutProperty, nullptr);
    auto gestureHub = ViewStackProcessor::GetInstance()->GetMainFrameNodeGestureEventHub();
    hyperlinkModelNG.SetColor(frameNode, Color::RED);
    EXPECT_EQ(LayoutProperty->GetTextColor().value(), Color::RED);
}

/**
 * @tc.name: OnAttachToFrameNode001
 * @tc.desc: Test OnAttachToFrameNode.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, OnAttachToFrameNode001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Hyperlink and get HyperlinkPattern.
     */
    auto hyperlinkNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(hyperlinkNode, nullptr);
    auto textLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    auto hyperlinkPattern = hyperlinkNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);

    /**
     * @tc.steps: step2. Call OnAttachToFrameNode.
     */
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<HyperlinkTheme>();
    ASSERT_NE(theme, nullptr);
    theme->textColor_ = Color::RED;
    theme->textLinkedColor_ = Color::GREEN;
    theme->textUnSelectedDecoration_ = TextDecoration::UNDERLINE;
    auto hyperlinkLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(hyperlinkLayoutProperty, nullptr);
    hyperlinkLayoutProperty->UpdateTextDecorationColor(Color::BLACK);
    hyperlinkPattern->isLinked_ = true;

    MockPipelineContext::GetCurrent()->fontManager_ = AceType::MakeRefPtr<MockFontManager>();
    hyperlinkPattern->OnAttachToFrameNode(); // Exam branch
    EXPECT_TRUE(MockPipelineContext::GetCurrent()->fontManager_);
}


/**
 * @tc.name: HyperlinkDrag002
 * @tc.desc: Test HyperlinkPattern::EnableDrag.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkDrag002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Hyperlink and get HyperlinkPattern.
     */
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::HYPERLINK_ETS_TAG);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateContent(HYPERLINK_CONTENT);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    frameNode->SetDraggable(true);
    frameNode->MarkModifyDone();
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    hyperlinkPattern->EnableDrag();
    // emulate drag event
    auto eventHub = frameNode->GetEventHub<EventHub>();
    ASSERT_NE(eventHub->GetDefaultOnDragStart(), nullptr);
    auto extraParams =
        eventHub->GetDragExtraParams(std::string(), Point(RADIUS_DEFAULT, RADIUS_DEFAULT), DragEventType::START);
    RefPtr<OHOS::Ace::DragEvent> dragEvent = AceType::MakeRefPtr<OHOS::Ace::DragEvent>();
    ASSERT_NE(dragEvent, nullptr);
    auto dragDropInfo = (eventHub->GetDefaultOnDragStart())(dragEvent, extraParams);

    /**
     * @tc.steps: step2. Call getDefaultOnDragStart.
     */
    hyperlinkPattern->textForDisplay_ = u"";
    auto getDefaultOnDragStart = eventHub->GetDefaultOnDragStart();
    EXPECT_TRUE(getDefaultOnDragStart);
    getDefaultOnDragStart(dragEvent, "123");
    EXPECT_TRUE(getDefaultOnDragStart);
}

/**
 * @tc.name: UpdatePropertyImpl001
 * @tc.desc: Test UpdatePropertyImpl.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, UpdatePropertyImpl001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Hyperlink and get HyperlinkPattern.
     */
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::HYPERLINK_ETS_TAG);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateContent(HYPERLINK_CONTENT);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    frameNode->SetDraggable(true);
    frameNode->MarkModifyDone();
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    /**
     * @tc.steps: step2. Call UpdatePropertyImpl with different key.
     */
    auto value = AceType::MakeRefPtr<PropertyValueBase>();
    hyperlinkPattern->UpdatePropertyImpl("key", value);
    hyperlinkPattern->UpdatePropertyImpl("Address", value);
    hyperlinkPattern->UpdatePropertyImpl("Content", value);
    frameNode->shouldRerender_ = true;
    hyperlinkPattern->UpdatePropertyImpl("Color", value);
    EXPECT_TRUE(MockPipelineContext::GetCurrent()->fontManager_);
}

/**
 * @tc.name: OnInjectionEvent001
 * @tc.desc: Test OnInjectionEvent.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, OnInjectionEvent001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create Hyperlink and get HyperlinkPattern.
     */
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::HYPERLINK_ETS_TAG);
    auto textLayoutProperty = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateContent(HYPERLINK_CONTENT);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    frameNode->SetDraggable(true);
    frameNode->MarkModifyDone();
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    /**
     * @tc.steps: step2. Call OnInjectionEvent with different key.
     */
    std::string jsonCommand = R"({"cmd":"click"})";
    int32_t result = hyperlinkPattern->OnInjectionEvent(jsonCommand);
    EXPECT_EQ(result, RET_SUCCESS);
    jsonCommand = R"({"cmd":"Hyperlink"})";
    result = hyperlinkPattern->OnInjectionEvent(jsonCommand);
    EXPECT_EQ(result, RET_FAILED);
    jsonCommand = R"({")";
    result = hyperlinkPattern->OnInjectionEvent(jsonCommand);
    EXPECT_EQ(result, RET_FAILED);
    jsonCommand = "";
    result = hyperlinkPattern->OnInjectionEvent(jsonCommand);
    EXPECT_EQ(result, RET_FAILED);
}

/**
 * @tc.name: HyperlinkCreateEmptyContent001
 * @tc.desc: Cover SetTextStyle ternary branch where content is empty (use address).
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkCreateEmptyContent001, TestSize.Level1)
{
    SetThemeInCreate();
    HyperlinkModelNG hyperlinkModelNG;
    // empty content -> content.empty() ? address : content takes the address path
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, std::string());
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto prop = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(prop, nullptr);
    EXPECT_TRUE(prop->HasContent());
}

/**
 * @tc.name: SetDraggableAlreadyDraggable001
 * @tc.desc: Cover SetDraggable when frameNode is already draggable (skip InitDragDropEvent).
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, SetDraggableAlreadyDraggable001, TestSize.Level1)
{
    SetThemeInCreate();
    HyperlinkModelNG hyperlinkModelNG;
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, HYPERLINK_CONTENT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    // SetDraggable(bool): first call enters InitDragDropEvent; second (already draggable) skips.
    hyperlinkModelNG.SetDraggable(true);
    hyperlinkModelNG.SetDraggable(true);
    // SetDraggable(FrameNode*, bool): same already-draggable branch.
    hyperlinkModelNG.SetDraggable(frameNode, true);
    hyperlinkModelNG.SetDraggable(frameNode, true);
    EXPECT_TRUE(frameNode->IsDraggable());
}

/**
 * @tc.name: InitInputEventPatternExpired001
 * @tc.desc: Cover onHover/onMouse lambda branch where the weak pattern has expired.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, InitInputEventPatternExpired001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    auto eventHub = frameNode->GetEventHub<EventHub>();
    auto inputHub = AceType::MakeRefPtr<InputEventHub>(eventHub);
    hyperlinkPattern->InitInputEvent(inputHub);
    auto hoverCb = hyperlinkPattern->onHoverEvent_->onHoverCallback_;
    auto mouseCb = hyperlinkPattern->onMouseEvent_->onMouseCallback_;
    ASSERT_TRUE(hoverCb);
    ASSERT_TRUE(mouseCb);
    // Release all strong refs so the captured WeakClaim(this) expires.
    inputHub.Reset();
    hyperlinkPattern.Reset();
    frameNode.Reset();
    // Now pattern == nullptr inside the lambda -> if(pattern) false branch, must not crash.
    hoverCb(false);
    MouseInfo mouseInfo;
    mouseCb(mouseInfo);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: TouchPreventDefaultAlreadyTrue001
 * @tc.desc: Cover touchAfterTask branch where IsPreventDefault true but isTouchPreventDefault_ already true.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, TouchPreventDefaultAlreadyTrue001, TestSize.Level1)
{
    HyperlinkModelNG hyperlinkModelNG;
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, HYPERLINK_CONTENT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(pattern, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    pattern->InitTouchEvent(gestureHub);
    pattern->isTouchPreventDefault_ = true;
    TouchEventInfo touchInfo("onTouch");
    TouchLocationInfo touchDownInfo(1);
    touchDownInfo.SetTouchType(TouchType::DOWN);
    touchInfo.SetPreventDefault(true);
    touchInfo.SetSourceDevice(SourceType::TOUCH);
    touchInfo.AddTouchLocationInfo(std::move(touchDownInfo));
    pattern->onTouchEvent_->callback_(touchInfo);
    EXPECT_TRUE(pattern->isTouchPreventDefault_);
}

/**
 * @tc.name: OnTouchUpWhileLinked001
 * @tc.desc: Cover OnTouchEvent UP branch where isLinked_ is true (skip color reset).
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, OnTouchUpWhileLinked001, TestSize.Level1)
{
    auto hyperlinkNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(hyperlinkNode, nullptr);
    auto textLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(textLayoutProperty, nullptr);
    textLayoutProperty->UpdateAddress(HYPERLINK_ADDRESS);
    auto hyperlinkPattern = hyperlinkNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    auto pipeline = PipelineBase::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto theme = pipeline->GetTheme<HyperlinkTheme>();
    ASSERT_NE(theme, nullptr);
    theme->textColor_ = Color::RED;
    theme->textUnSelectedDecoration_ = TextDecoration::UNDERLINE;
    auto hyperlinkLayoutProperty = hyperlinkNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(hyperlinkLayoutProperty, nullptr);
    hyperlinkLayoutProperty->UpdateTextColor(Color::BLACK);
    hyperlinkPattern->isLinked_ = true;
    TouchEventInfo touchEventInfo("");
    TouchLocationInfo touchInfo(1);
    touchInfo.SetTouchType(TouchType::UP);
    touchEventInfo.changedTouches_.clear();
    touchEventInfo.changedTouches_.emplace_back(touchInfo);
    hyperlinkPattern->OnTouchEvent(touchEventInfo);
    // isLinked_ stays true (UP branch with !isLinked_ == false skips the color reset).
    EXPECT_TRUE(hyperlinkPattern->isLinked_);
}

/**
 * @tc.name: ClickPreventDefaultTouchAlreadyTrue001
 * @tc.desc: Cover clickAfterCallback branch where !IsPreventDefault but isTouchPreventDefault_ already true.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, ClickPreventDefaultTouchAlreadyTrue001, TestSize.Level1)
{
    HyperlinkModelNG hyperlinkModelNG;
    hyperlinkModelNG.Create(HYPERLINK_ADDRESS, HYPERLINK_CONTENT);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(pattern, nullptr);
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    pattern->InitClickEvent(gestureHub);
    pattern->isTouchPreventDefault_ = true;
    GestureEvent clickInfo;
    clickInfo.SetPreventDefault(false);
    clickInfo.SetSourceDevice(SourceType::TOUCH);
    pattern->clickListener_->operator()(clickInfo);
    EXPECT_FALSE(pattern->isTouchPreventDefault_);
}

/**
 * @tc.name: OnMouseEventInRegion001
 * @tc.desc: Cover OnMouseEvent else branch (point inside region) and the || short-circuit at.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, OnMouseEventInRegion001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    // Large paint rect so the test point falls inside the default response region.
    RectF paintRect(0.0f, 0.0f, 1000.0f, 1000.0f);
    renderContext->UpdatePaintRect(paintRect);
    // In the host mock the Rosen RSNode is null, so GetPaintRectWithTransform() returns an empty
    // rect and IsPaintRectWithTransformValid() is always true (=> always out-of-region). Seed the
    // cached matrix info with a non-zero paintRectWithTransform and pin the cache so it is not
    // refreshed, which lets IsOutOfTouchTestRegion return false (point inside region).
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetVsyncTime(1000);
    frameNode->cacheMatrixInfo_.paintRectWithTransform = paintRect;
    frameNode->cacheMatrixInfo_.revertMatrix = Matrix4::CreateIdentity();
    frameNode->isTransformNotChanged_ = true;
    frameNode->prePaintRect_ = paintRect;
    frameNode->getCacheNanoTime_ = 1000;
    // Point inside region -> IsOutOfTouchTestRegion false -> else branch (HAND_POINTING),
    // which evaluates (action == WINDOW_LEAVE || action == CANCEL) for all three actions.
    MouseInfo mouseInfo;
    mouseInfo.SetLocalLocation(Offset(50.0, 50.0));
    mouseInfo.SetAction(MouseAction::WINDOW_LEAVE);
    hyperlinkPattern->OnMouseEvent(mouseInfo);
    mouseInfo.SetAction(MouseAction::CANCEL);
    hyperlinkPattern->OnMouseEvent(mouseInfo);
    mouseInfo.SetAction(MouseAction::MOVE);
    hyperlinkPattern->OnMouseEvent(mouseInfo);
    EXPECT_TRUE(true);
}

/**
 * @tc.name: UpdatePropertyImplTypeCoverage001
 * @tc.desc: Cover UpdatePropertyImpl type-mismatch branches (get_if<Color>/<string> null and non-null,
 *           and GetRerenderable false).
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, UpdatePropertyImplTypeCoverage001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    auto prop = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(prop, nullptr);

    // "Color" with a real Color value -> std::get_if<Color> non-null -> enter if body.
    auto colorValue = AceType::MakeRefPtr<PropertyValueBase>();
    colorValue->SetValue(Color::RED);
    frameNode->shouldRerender_ = true;
    hyperlinkPattern->UpdatePropertyImpl("Color", colorValue);
    EXPECT_EQ(prop->GetTextColor().value_or(Color::BLACK), Color::RED);

    // "Content"/"Address" with a non-string value (Color) -> std::get_if<std::string> null -> skip.
    auto nonStringValue = AceType::MakeRefPtr<PropertyValueBase>();
    nonStringValue->SetValue(Color::RED);
    prop->UpdateContent(u"keep");
    hyperlinkPattern->UpdatePropertyImpl("Content", nonStringValue);
    EXPECT_EQ(prop->GetContent().value_or(u""), u"keep");
    prop->UpdateAddress("keepaddr");
    hyperlinkPattern->UpdatePropertyImpl("Address", nonStringValue);
    EXPECT_EQ(prop->GetAddress().value_or(""), "keepaddr");

    // GetRerenderable() false -> skip MarkDirtyNode; also re-enter Content/Address with a string value.
    frameNode->shouldRerender_ = false;
    auto strValue = AceType::MakeRefPtr<PropertyValueBase>();
    strValue->SetValue(std::string("x"));
    hyperlinkPattern->UpdatePropertyImpl("Content", strValue);
    hyperlinkPattern->UpdatePropertyImpl("Address", strValue);
    EXPECT_FALSE(frameNode->shouldRerender_);
}

/**
 * @tc.name: OnInjectionEventJsonNull001
 * @tc.desc: Cover OnInjectionEvent branch where json is non-null but IsNull is true.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, OnInjectionEventJsonNull001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    // "null" parses to a non-null JsonObject whose IsNull() returns true.
    int32_t result = hyperlinkPattern->OnInjectionEvent("null");
    EXPECT_EQ(result, RET_FAILED);
}

/**
 * @tc.name: OnInjectionEventUnknownCmdDebugToggle001
 * @tc.desc: Cover TAG_LOGD internal JudgeLevel(DEBUG) branch by toggling debugEnabled_.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, OnInjectionEventUnknownCmdDebugToggle001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    auto saved = SystemProperties::GetDebugEnabled();
    // JudgeLevel(DEBUG) == true -> PRINT_LOG body executes.
    SystemProperties::debugEnabled_ = true;
    EXPECT_EQ(hyperlinkPattern->OnInjectionEvent(R"({"cmd":"unknown"})"), RET_FAILED);
    // JudgeLevel(DEBUG) == false -> PRINT_LOG body skipped.
    SystemProperties::debugEnabled_ = false;
    EXPECT_EQ(hyperlinkPattern->OnInjectionEvent(R"({"cmd":"unknown"})"), RET_FAILED);
    SystemProperties::debugEnabled_ = saved;
}

/**
 * @tc.name: OnAttachToMainTreeMultiThreadFontManager001
 * @tc.desc: Cover OnAttachToMainTreeMultiThread if(fontManager) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, OnAttachToMainTreeMultiThreadFontManager001, TestSize.Level1)
{
    auto frameNode = FrameNode::GetOrCreateFrameNode(V2::HYPERLINK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<HyperlinkPattern>(); });
    ASSERT_NE(frameNode, nullptr);
    auto hyperlinkPattern = frameNode->GetPattern<HyperlinkPattern>();
    ASSERT_NE(hyperlinkPattern, nullptr);
    // with fontManager -> enter if (AddFontNodeNG)
    MockPipelineContext::GetCurrent()->fontManager_ = AceType::MakeRefPtr<MockFontManager>();
    hyperlinkPattern->OnAttachToMainTreeMultiThread();
    EXPECT_TRUE(MockPipelineContext::GetCurrent()->fontManager_);
    // without fontManager -> skip if
    MockPipelineContext::GetCurrent()->fontManager_.Reset();
    hyperlinkPattern->OnAttachToMainTreeMultiThread();
    EXPECT_FALSE(MockPipelineContext::GetCurrent()->fontManager_);
}

/**
 * @tc.name: HyperlinkModelStaticCreateFrameNode001
 * @tc.desc: Exercise HyperlinkModelStatic::CreateFrameNode (static frontend model).
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkModelStaticCreateFrameNode001, TestSize.Level1)
{
    auto frameNode = HyperlinkModelStatic::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(frameNode, nullptr);
    EXPECT_EQ(frameNode->GetTag(), V2::HYPERLINK_ETS_TAG);
    EXPECT_NE(frameNode->GetPattern<HyperlinkPattern>(), nullptr);
}

/**
 * @tc.name: HyperlinkModelStaticSetColor001
 * @tc.desc: Cover SetColor if(value.has_value) both directions.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkModelStaticSetColor001, TestSize.Level1)
{
    SetThemeInCreate();
    auto frameNode = HyperlinkModelStatic::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(frameNode, nullptr);
    auto prop = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(prop, nullptr);
    // has_value == true -> HyperlinkModelNG::SetColor
    HyperlinkModelStatic::SetColor(frameNode.GetRawPtr(), Color::RED);
    EXPECT_EQ(prop->GetTextColor().value_or(Color::BLACK), Color::RED);
    // has_value == false -> ACE_RESET_NODE_LAYOUT_PROPERTY / RESET_RENDER_CONTEXT
    HyperlinkModelStatic::SetColor(frameNode.GetRawPtr(), std::nullopt);
    EXPECT_FALSE(prop->HasTextColor());
}

/**
 * @tc.name: HyperlinkModelStaticSetTextStyle001
 * @tc.desc: Cover SetTextStyle ternary (!content.has_value || content.value.empty) all paths.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkModelStaticSetTextStyle001, TestSize.Level1)
{
    SetThemeInCreate();
    auto frameNode = HyperlinkModelStatic::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(frameNode, nullptr);
    auto prop = frameNode->GetLayoutProperty<HyperlinkLayoutProperty>();
    ASSERT_NE(prop, nullptr);
    // content == nullopt -> !has_value true -> use address
    HyperlinkModelStatic::SetTextStyle(frameNode.GetRawPtr(), "addressA", std::nullopt);
    EXPECT_EQ(prop->GetContent().value_or(u""), u"addressA");
    EXPECT_EQ(prop->GetAddress().value_or(""), "addressA");
    // content == "" -> has_value true but empty -> use address
    HyperlinkModelStatic::SetTextStyle(frameNode.GetRawPtr(), "addressB", std::string(""));
    EXPECT_EQ(prop->GetContent().value_or(u""), u"addressB");
    // content non-empty -> use content
    HyperlinkModelStatic::SetTextStyle(frameNode.GetRawPtr(), "addressC", std::string("contentC"));
    EXPECT_EQ(prop->GetContent().value_or(u""), u"contentC");
    EXPECT_EQ(prop->GetAddress().value_or(""), "addressC");
}

/**
 * @tc.name: HyperlinkModelStaticSetDraggable001
 * @tc.desc: Cover SetDraggable if(draggable && !IsDraggable) all paths.
 * @tc.type: FUNC
 */
HWTEST_F(HyperlinkTestNg, HyperlinkModelStaticSetDraggable001, TestSize.Level1)
{
    SetThemeInCreate();
    auto frameNode = HyperlinkModelStatic::CreateFrameNode(ElementRegister::GetInstance()->MakeUniqueId());
    ASSERT_NE(frameNode, nullptr);
    // Pre-create the event/gesture hubs: SetDraggable() uses GetEventHub/GetGestureEventHub
    // (non-creating getters) and would otherwise early-return before SetDraggable(draggable).
    auto gestureHub = frameNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    // draggable=true, not yet draggable -> enter InitDragDropEvent
    HyperlinkModelStatic::SetDraggable(frameNode.GetRawPtr(), true);
    EXPECT_TRUE(frameNode->IsDraggable());
    // draggable=true, already draggable -> !IsDraggable() false -> skip InitDragDropEvent
    HyperlinkModelStatic::SetDraggable(frameNode.GetRawPtr(), true);
    EXPECT_TRUE(frameNode->IsDraggable());
    // draggable=false -> short-circuit -> skip
    HyperlinkModelStatic::SetDraggable(frameNode.GetRawPtr(), false);
    EXPECT_FALSE(frameNode->IsDraggable());
}
} // namespace OHOS::Ace::NG
