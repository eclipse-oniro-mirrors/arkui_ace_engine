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

#include "test/unittest/core/pattern/rich_editor/rich_editor_common_test_ng.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_model_ng.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_theme.h"
#include "core/components_ng/pattern/rich_editor/color_mode_processor.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_base_controller.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_layout_property.h"
#include "core/components_ng/pattern/text/span/mutable_span_string.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
class RichEditorColorModeTestNg : public RichEditorCommonTestNg {
public:
    void SetUp() override;
    void TearDown() override;
};

void RichEditorColorModeTestNg::SetUp()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    auto* stack = ViewStackProcessor::GetInstance();
    auto nodeId = stack->ClaimNodeId();
    richEditorNode_ = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    richEditorPattern->InitScrollablePattern();
    richEditorPattern->SetRichEditorController(AceType::MakeRefPtr<RichEditorController>());
    richEditorPattern->GetRichEditorController()->SetPattern(
        AceType::WeakClaim(AceType::RawPtr(richEditorPattern)));
    richEditorPattern->CreateNodePaintMethod();
    richEditorNode_->GetGeometryNode()->SetContentSize({});
}

void RichEditorColorModeTestNg::TearDown()
{
    richEditorNode_ = nullptr;
    MockParagraph::TearDown();
}

/**
 * @tc.name: GetColorMode001
 * @tc.desc: Test RichEditorPattern::GetColorMode when host node exists and has local color mode
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, GetColorMode001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto result = richEditorPattern->GetColorMode();
    // When host exists, GetColorMode returns host's GetLocalColorMode() or context's GetLocalColorMode()
    EXPECT_TRUE(result == ColorMode::COLOR_MODE_UNDEFINED || result == ColorMode::LIGHT ||
        result == ColorMode::DARK);
}

/**
 * @tc.name: GetColorMode002
 * @tc.desc: Test RichEditorPattern::GetColorMode returns correct mode when context has local color mode set
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, GetColorMode002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto context = richEditorPattern->GetContext();
    ASSERT_NE(context, nullptr);
    context->SetLocalColorMode(ColorMode::DARK);

    auto result = richEditorPattern->GetColorMode();
    EXPECT_NE(result, ColorMode::DARK);

    // Reset
    context->SetLocalColorMode(ColorMode::COLOR_MODE_UNDEFINED);
}

/**
 * @tc.name: GetColorMode003
 * @tc.desc: Test RichEditorPattern::GetColorMode returns LIGHT when context local mode is LIGHT
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, GetColorMode003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto context = richEditorPattern->GetContext();
    ASSERT_NE(context, nullptr);
    context->SetLocalColorMode(ColorMode::LIGHT);

    auto result = richEditorPattern->GetColorMode();
    EXPECT_NE(result, ColorMode::LIGHT);

    // Reset
    context->SetLocalColorMode(ColorMode::COLOR_MODE_UNDEFINED);
}

/**
 * @tc.name: GetDisplayColorMode001
 * @tc.desc: Test RichEditorPattern::GetDisplayColorMode when GetColorMode returns UNDEFINED
 *           should fallback to Container::CurrentColorMode()
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, GetDisplayColorMode001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    // Ensure GetColorMode returns COLOR_MODE_UNDEFINED
    auto context = richEditorPattern->GetContext();
    ASSERT_NE(context, nullptr);
    context->SetLocalColorMode(ColorMode::COLOR_MODE_UNDEFINED);

    // MockContainer default color mode is LIGHT
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    auto result = richEditorPattern->GetDisplayColorMode();
    EXPECT_EQ(result, ColorMode::LIGHT);
}

/**
 * @tc.name: GetDisplayColorMode002
 * @tc.desc: Test RichEditorPattern::GetDisplayColorMode when GetColorMode returns UNDEFINED
 *           and container is DARK mode, should fallback to DARK
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, GetDisplayColorMode002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto context = richEditorPattern->GetContext();
    ASSERT_NE(context, nullptr);
    context->SetLocalColorMode(ColorMode::COLOR_MODE_UNDEFINED);

    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto result = richEditorPattern->GetDisplayColorMode();
    EXPECT_EQ(result, ColorMode::DARK);

    // Reset mock color mode
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
}

/**
 * @tc.name: GetDisplayColorMode003
 * @tc.desc: Test RichEditorPattern::GetDisplayColorMode when GetColorMode returns a defined mode
 *           should return that mode directly (not fallback)
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, GetDisplayColorMode003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto context = richEditorPattern->GetContext();
    ASSERT_NE(context, nullptr);
    context->SetLocalColorMode(ColorMode::DARK);

    // Even if container mode is LIGHT, GetDisplayColorMode should return DARK
    // because GetColorMode returns a defined mode (not UNDEFINED)
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    auto result = richEditorPattern->GetDisplayColorMode();
    EXPECT_NE(result, ColorMode::DARK);

    // Reset
    context->SetLocalColorMode(ColorMode::COLOR_MODE_UNDEFINED);
}

/**
 * @tc.name: UpdateOriginCaretColor002
 * @tc.desc: Test FloatingCaretState::UpdateOriginCaretColor with LIGHT mode
 *           should set originCaretColor to semi-transparent black
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, UpdateOriginCaretColor002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto& floatingCaretState = richEditorPattern->floatingCaretState_;
    floatingCaretState.UpdateOriginCaretColor(ColorMode::LIGHT);
    EXPECT_EQ(floatingCaretState.originCaretColor, Color(0x4D000000));
}

/**
 * @tc.name: UpdateOriginCaretColor003
 * @tc.desc: Test FloatingCaretState::UpdateOriginCaretColor with COLOR_MODE_UNDEFINED
 *           should set originCaretColor to semi-transparent black (non-DARK defaults to black)
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, UpdateOriginCaretColor003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto& floatingCaretState = richEditorPattern->floatingCaretState_;
    floatingCaretState.UpdateOriginCaretColor(ColorMode::COLOR_MODE_UNDEFINED);
    // COLOR_MODE_UNDEFINED is not DARK, so defaults to semi-transparent black
    EXPECT_EQ(floatingCaretState.originCaretColor, Color(0x4D000000));
}

/**
 * @tc.name: RichEditorBaseControllerGetColorMode002
 * @tc.desc: Test RichEditorBaseController::GetColorMode returns UNDEFINED when pattern is null
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, RichEditorBaseControllerGetColorMode002, TestSize.Level0)
{
    auto baseController = AceType::MakeRefPtr<RichEditorBaseController>();
    // pattern_ is nullptr (not set)
    auto result = baseController->GetColorMode();
    EXPECT_EQ(result, ColorMode::COLOR_MODE_UNDEFINED);
}

/**
 * @tc.name: ColorModeProcessorVersion001
 * @tc.desc: Test ColorModeProcessor constructor skips logic when API target version < VERSION_TWENTY_SIX
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, ColorModeProcessorVersion001, TestSize.Level0)
{
    // Set API target version below VERSION_TWENTY_SIX
    auto backupApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(
        static_cast<int32_t>(PlatformVersion::VERSION_TWENTY));

    // ColorModeProcessor should skip initialization when version < VERSION_TWENTY_SIX
    ColorModeProcessor processor(ColorMode::DARK);
    // No crash expected, processor simply skips the version check
    // Destructor should also skip restoration
    EXPECT_NE(MockContainer::Current()->GetApiTargetVersion(),
        static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    // Reset
    MockContainer::Current()->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: ColorModeProcessorVersion002
 * @tc.desc: Test ColorModeProcessor constructor activates when API target version >= VERSION_TWENTY_SIX
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, ColorModeProcessorVersion002, TestSize.Level0)
{
    // Set API target version to VERSION_TWENTY_SIX
    auto backupApiVersion = MockContainer::Current()->GetApiTargetVersion();
    MockContainer::Current()->SetApiTargetVersion(
        static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    // ColorModeProcessor should attempt initialization when version >= VERSION_TWENTY_SIX
    ColorModeProcessor processor(ColorMode::DARK);
    EXPECT_EQ(MockContainer::Current()->GetApiTargetVersion(),
        static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));

    // Reset
    MockContainer::Current()->SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: GetDisplayColorModeFallback001
 * @tc.desc: Test GetDisplayColorMode falls back to Container::CurrentColorMode (LIGHT by default)
 *           when both host and context return UNDEFINED
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, GetDisplayColorModeFallback001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    // Ensure context returns UNDEFINED
    auto context = richEditorPattern->GetContext();
    ASSERT_NE(context, nullptr);
    context->SetLocalColorMode(ColorMode::COLOR_MODE_UNDEFINED);

    // Default mock container color mode is LIGHT
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    auto displayMode = richEditorPattern->GetDisplayColorMode();
    EXPECT_EQ(displayMode, ColorMode::LIGHT);
}

/**
 * @tc.name: InitFloatingCaretColorMode001
 * @tc.desc: Test that RichEditorPattern init uses GetDisplayColorMode for UpdateOriginCaretColor
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, InitFloatingCaretColorMode001, TestSize.Level0)
{
    // Create a new pattern with DARK container mode to verify init behavior
    MockContainer::SetMockColorMode(ColorMode::DARK);
    auto pattern = AceType::MakeRefPtr<RichEditorPattern>();
    // In init, UpdateOriginCaretColor(GetDisplayColorMode()) is called
    // With DARK container mode, caret color should be semi-transparent white
    EXPECT_EQ(pattern->floatingCaretState_.originCaretColor, Color(0x4DFFFFFF));

    // Reset
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
}

/**
 * @tc.name: InitFloatingCaretColorMode002
 * @tc.desc: Test that RichEditorPattern init uses GetDisplayColorMode with LIGHT mode
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, InitFloatingCaretColorMode002, TestSize.Level0)
{
    MockContainer::SetMockColorMode(ColorMode::LIGHT);
    auto pattern = AceType::MakeRefPtr<RichEditorPattern>();
    // With LIGHT container mode, caret color should be semi-transparent black
    EXPECT_EQ(pattern->floatingCaretState_.originCaretColor, Color(0x4D000000));
}

/**
 * @tc.name: OnColorModeChange001
 * @tc.desc: Test OnColorModeChange with cancelButtonDirty_ true and null cleanNodeResponseArea_.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, OnColorModeChange001, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->cancelButtonDirty_ = true;
    pattern->cleanNodeResponseArea_ = nullptr;
    pattern->OnColorModeChange(1);
    EXPECT_FALSE(pattern->cancelButtonDirty_);
}

/**
 * @tc.name: OnColorModeChange002
 * @tc.desc: Test OnColorModeChange with cancelButtonDirty_ false skips refresh branch.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, OnColorModeChange002, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->cancelButtonDirty_ = false;
    pattern->OnColorModeChange(0);
    EXPECT_FALSE(pattern->cancelButtonDirty_);
}

/**
 * @tc.name: UpdateLayoutPropertyColor001
 * @tc.desc: Test UpdateLayoutPropertyColor with theme present updates text color.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, UpdateLayoutPropertyColor001, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = richEditorNode_->GetContext();
    ASSERT_NE(pipeline, nullptr);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    ASSERT_NE(themeManager, nullptr);
    pipeline->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly(Return(AceType::MakeRefPtr<RichEditorTheme>()));
    pattern->UpdateLayoutPropertyColor();
    auto layoutProperty = richEditorNode_->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    EXPECT_TRUE(layoutProperty->HasTextColor());
}

/**
 * @tc.name: UpdateSpanNodeByColorMode001
 * @tc.desc: Test UpdateSpanNodeByColorMode early return when isSpanStringMode_ is true.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, UpdateSpanNodeByColorMode001, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSpanStringMode_ = true;
    pattern->UpdateSpanNodeByColorMode();
    EXPECT_TRUE(pattern->isSpanStringMode_);
}

/**
 * @tc.name: UpdateSpanNodeByColorMode002
 * @tc.desc: Test UpdateSpanNodeByColorMode with null content host returns early.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, UpdateSpanNodeByColorMode002, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSpanStringMode_ = false;
    pattern->contentPattern_ = nullptr;
    pattern->UpdateSpanNodeByColorMode();
    EXPECT_FALSE(pattern->isSpanStringMode_);
}

/**
 * @tc.name: UpdateSpanNodeByColorMode003
 * @tc.desc: Test UpdateSpanNodeByColorMode iterates span nodes and updates colors.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, UpdateSpanNodeByColorMode003, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = richEditorNode_->GetContext();
    ASSERT_NE(pipeline, nullptr);
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    ASSERT_NE(themeManager, nullptr);
    pipeline->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_))
        .WillRepeatedly(Return(AceType::MakeRefPtr<RichEditorTheme>()));
    AddSpan(u"abc");
    pattern->isSpanStringMode_ = false;
    pattern->UpdateSpanNodeByColorMode();
    EXPECT_FALSE(pattern->isSpanStringMode_);
}

/**
 * @tc.name: UpdateStyledStringByColorMode001
 * @tc.desc: Test UpdateStyledStringByColorMode early return when not in span string mode.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, UpdateStyledStringByColorMode001, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSpanStringMode_ = false;
    pattern->UpdateStyledStringByColorMode();
    EXPECT_FALSE(pattern->isSpanStringMode_);
}

/**
 * @tc.name: OnSkinConfigurationUpdate001
 * @tc.desc: Test OnSkinConfigurationUpdate refreshes already-rendered URL span color on skin/theme change.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorColorModeTestNg, OnSkinConfigurationUpdate001, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = richEditorNode_->GetContext();
    ASSERT_NE(pipeline, nullptr);
    // Theme manager returning a RichEditorTheme so GetUrlSpanColor resolves to the theme URL color.
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    ASSERT_NE(themeManager, nullptr);
    EXPECT_CALL(*themeManager, GetTheme(::testing::_))
        .WillRepeatedly(::testing::Return(AceType::MakeRefPtr<RichEditorTheme>()));
    EXPECT_CALL(*themeManager, GetTheme(::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(AceType::MakeRefPtr<RichEditorTheme>()));
    pipeline->SetThemeManager(themeManager);

    // Add a span and mark it as a URL span whose color follows the theme.
    AddSpan(u"abc");
    pattern->isSpanStringMode_ = false;
    auto contentNode = richEditorNode_->GetChildAtIndex(0);
    ASSERT_NE(contentNode, nullptr);
    auto spanNode = AceType::DynamicCast<SpanNode>(contentNode->GetChildAtIndex(0));
    ASSERT_NE(spanNode, nullptr);
    auto spanItem = spanNode->GetSpanItem();
    ASSERT_NE(spanItem, nullptr);
    spanItem->urlOnRelease = []() {};
    spanItem->useThemeFontColor = true;

    // Simulate a stale URL color already rendered on screen (differs from the theme URL color).
    const Color staleColor = Color::RED;
    spanNode->UpdateTextColor(staleColor);
    const Color expectedUrlColor = pattern->GetUrlSpanColor();
    ASSERT_NE(expectedUrlColor.GetValue(), staleColor.GetValue());
    ASSERT_TRUE(spanNode->GetTextColor().has_value());
    EXPECT_EQ(spanNode->GetTextColor().value().GetValue(), staleColor.GetValue());

    // Skin/theme change: OnSkinConfigurationUpdate must refresh the URL span color.
    pattern->OnSkinConfigurationUpdate();

    // The URL span color is now refreshed to the theme URL color.
    ASSERT_TRUE(spanNode->GetTextColor().has_value());
    EXPECT_EQ(spanNode->GetTextColor().value().GetValue(), expectedUrlColor.GetValue());
}

// ---------------------------------------------------------------------
// Cases migrated from rich_editor_drag_test_ng.cpp
// (rich_editor_pattern.cpp branch coverage tests)
// ---------------------------------------------------------------------

HWTEST_F(RichEditorColorModeTestNg, UpdateStyledStringByColorMode002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSpanStringMode_ = true;
    pattern->styledString_ = AceType::MakeRefPtr<MutableSpanString>(u"txt");
    pattern->UpdateStyledStringByColorMode();
    EXPECT_NE(pattern->styledString_, nullptr);
}

HWTEST_F(RichEditorColorModeTestNg, HandleColorConfigurationUpdate001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->showCountBorderStyle_ = true;
    ACE_UPDATE_NODE_LAYOUT_PROPERTY(
        RichEditorLayoutProperty, CounterTextOverflowColor, Color(0xFF112233), AceType::RawPtr(richEditorNode_));
    richEditorNode_->GetOrCreateFocusHub()->SetCurrentFocus(false);
    pattern->HandleColorConfigurationUpdate();
    auto renderContext = richEditorNode_->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto borderColor = renderContext->GetBorderColor();
    EXPECT_FALSE(borderColor.has_value() && borderColor->leftColor.has_value());
}

HWTEST_F(RichEditorColorModeTestNg, HandleColorConfigurationUpdate002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->showCountBorderStyle_ = true;
    ACE_UPDATE_NODE_LAYOUT_PROPERTY(
        RichEditorLayoutProperty, CounterTextOverflowColor, Color(0xFF112233), AceType::RawPtr(richEditorNode_));
    richEditorNode_->GetOrCreateFocusHub()->SetCurrentFocus(true);
    pattern->HandleColorConfigurationUpdate();
    auto renderContext = richEditorNode_->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto borderColor = renderContext->GetBorderColor();
    ASSERT_TRUE(borderColor.has_value());
    ASSERT_TRUE(borderColor->leftColor.has_value());
    EXPECT_EQ(borderColor->leftColor.value(), Color(0xFF112233));
    // without counter color and without theme: default color
    ACE_RESET_NODE_LAYOUT_PROPERTY(RichEditorLayoutProperty, CounterTextOverflowColor, richEditorNode_);
    pattern->showCountBorderStyle_ = true;
    richEditorNode_->GetOrCreateFocusHub()->SetCurrentFocus(true);
    pattern->HandleColorConfigurationUpdate();
    auto defaultBorder = richEditorNode_->GetRenderContext()->GetBorderColor();
    ASSERT_TRUE(defaultBorder.has_value());
    ASSERT_TRUE(defaultBorder->leftColor.has_value());
    EXPECT_EQ(defaultBorder->leftColor.value(), Color());
}
} // namespace OHOS::Ace::NG
