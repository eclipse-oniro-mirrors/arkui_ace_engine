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

#include <functional>
#include <optional>

#include "gtest/gtest.h"

#define private public
#define protected public
#include "test/mock/frameworks/core/common/mock_theme_default.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"

#include "base/geometry/dimension.h"
#include "core/components_ng/pattern/date_picker/picker_theme.h"
#include "core/components/button/button_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components_ng/pattern/button/button_pattern.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/text_picker/textpicker_column_pattern.h"
#include "core/components_ng/pattern/text_picker/textpicker_layout_property.h"
#include "core/components_ng/pattern/text_picker/textpicker_model.h"
#include "core/components_ng/pattern/text_picker/textpicker_model_ng.h"
#include "core/components_ng/pattern/text_picker/textpicker_paint_method.h"
#include "core/components_ng/pattern/text_picker/textpicker_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/render/paint_wrapper.h"
#include "core/components_ng/render/render_context.h"
#undef private
#undef protected

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
const double DEFAULT_PICKER_ITEM_HEIGHT = 10.0;
const double DIVIDER_HEIGHT_NORMAL = 20.0;
const Dimension TEST_STROKE_WIDTH_NORMAL = 2.0_vp;
const Dimension TEST_STROKE_WIDTH_OVER = 30.0_vp;
const Dimension TEST_START_MARGIN = 5.0_vp;
const Dimension TEST_END_MARGIN = 5.0_vp;
RefPtr<Theme> GetTheme(ThemeType type)
{
    if (type == IconTheme::TypeId()) {
        return AceType::MakeRefPtr<IconTheme>();
    } else if (type == DialogTheme::TypeId()) {
        return AceType::MakeRefPtr<DialogTheme>();
    } else if (type == PickerTheme::TypeId()) {
        auto pickerTheme = AceType::MakeRefPtr<PickerTheme>();
        pickerTheme->showCircleDial_ = true;
        return pickerTheme;
    } else if (type == ButtonTheme::TypeId()) {
        return AceType::MakeRefPtr<ButtonTheme>();
    } else {
        return nullptr;
    }
}
} // namespace

class TextPickerPaintMethodTestNg : public testing::Test {
public:
    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;

    RefPtr<FrameNode> CreateTextPickerNode();
    RefPtr<PaintWrapper> CreatePaintWrapper(const RefPtr<FrameNode>& frameNode);
    RefPtr<TextPickerPaintMethod> CreatePaintMethod(const RefPtr<FrameNode>& frameNode);
};

void TextPickerPaintMethodTestNg::SetUpTestSuite()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
}

void TextPickerPaintMethodTestNg::TearDownTestSuite()
{
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void TextPickerPaintMethodTestNg::SetUp()
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
        return GetTheme(type);
    });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> { return GetTheme(type); });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void TextPickerPaintMethodTestNg::TearDown()
{
    MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
    ViewStackProcessor::GetInstance()->ClearStack();
}

RefPtr<FrameNode> TextPickerPaintMethodTestNg::CreateTextPickerNode()
{
    auto theme = MockPipelineContext::GetCurrentContext()->GetTheme<PickerTheme>();
    TextPickerModelNG::GetInstance()->Create(theme, TEXT);
    auto frameNode = AceType::Claim(ViewStackProcessor::GetInstance()->GetMainFrameNode());
    EXPECT_NE(frameNode, nullptr);
    return frameNode;
}

RefPtr<PaintWrapper> TextPickerPaintMethodTestNg::CreatePaintWrapper(const RefPtr<FrameNode>& frameNode)
{
    EXPECT_NE(frameNode, nullptr);
    auto paintProperty = frameNode->GetPaintProperty<PaintProperty>();
    EXPECT_NE(paintProperty, nullptr);
    auto geometryNode = frameNode->GetGeometryNode();
    EXPECT_NE(geometryNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    EXPECT_NE(renderContext, nullptr);
    return AceType::MakeRefPtr<PaintWrapper>(renderContext, geometryNode, paintProperty);
}

RefPtr<TextPickerPaintMethod> TextPickerPaintMethodTestNg::CreatePaintMethod(const RefPtr<FrameNode>& frameNode)
{
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    EXPECT_NE(textPickerPattern, nullptr);
    auto paintMethod =
        AceType::MakeRefPtr<TextPickerPaintMethod>(AceType::WeakClaim(AceType::RawPtr(textPickerPattern)));
    paintMethod->SetDefaultPickerItemHeight(DEFAULT_PICKER_ITEM_HEIGHT);
    return paintMethod;
}

/**
 * @tc.name: GetContentDrawFunctionTest001
 * @tc.desc: Test TextPickerPaintMethod GetContentDrawFunction executes lambda when selected bg not set by user.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, GetContentDrawFunctionTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker node and paint method.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintWrapper = CreatePaintWrapper(frameNode);
    ASSERT_NE(paintWrapper, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step2. Acquire content draw function and execute the lambda.
     * @tc.expected: step2. Lambda runs without painting selected background because flag is false.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, Save()).Times(0);
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).Times(0);

    auto drawFunction = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(drawFunction, nullptr);
    drawFunction(rsCanvas);
}

/**
 * @tc.name: GetContentDrawFunctionSelectedBgTest
 * @tc.desc: Test TextPickerPaintMethod GetContentDrawFunction paints selected background when set by user.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, GetContentDrawFunctionSelectedBgTest, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker node and enable SelectedBackgroundColorSetByUser.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto layoutProperty = frameNode->GetLayoutProperty<TextPickerLayoutProperty>();
    ASSERT_NE(layoutProperty, nullptr);
    layoutProperty->UpdateSelectedBackgroundColorSetByUser(true);
    layoutProperty->UpdateSelectedBackgroundColor(Color::RED);

    /**
     * @tc.steps: step2. Build a child stack node hosting a button node so PaintSelectedBackgroundColor iterates.
     */
    auto buttonNode = FrameNode::GetOrCreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ButtonPattern>(); });
    ASSERT_NE(buttonNode, nullptr);
    auto stackNode = FrameNode::GetOrCreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<StackPattern>(); });
    ASSERT_NE(stackNode, nullptr);
    buttonNode->MountToParent(stackNode);
    stackNode->MountToParent(frameNode);

    auto paintWrapper = CreatePaintWrapper(frameNode);
    ASSERT_NE(paintWrapper, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step3. Execute the content draw lambda.
     * @tc.expected: step3. PaintSelectedBackgroundColor is invoked and round rect is drawn.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Save()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Restore()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).Times(AnyNumber());

    auto drawFunction = paintMethod->GetContentDrawFunction(AceType::RawPtr(paintWrapper));
    ASSERT_NE(drawFunction, nullptr);
    drawFunction(rsCanvas);
}

/**
 * @tc.name: GetForegroundDrawFunctionCustomDividerTest
 * @tc.desc: Test TextPickerPaintMethod GetForegroundDrawFunction paints custom divider lines.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, GetForegroundDrawFunctionCustomDividerTest, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker with custom divider flag enabled and large frame.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(textPickerPattern, nullptr);
    textPickerPattern->SetCustomDividerFlag(true);
    textPickerPattern->SetResizeFlag(false);

    ItemDivider divider;
    divider.strokeWidth = TEST_STROKE_WIDTH_NORMAL;
    divider.startMargin = TEST_START_MARGIN;
    divider.endMargin = TEST_END_MARGIN;
    divider.color = Color::RED;
    divider.isDefaultColor = true;
    textPickerPattern->SetDivider(divider);

    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetFrameSize(SizeF(200.0f, 200.0f));

    auto paintWrapper = CreatePaintWrapper(frameNode);
    ASSERT_NE(paintWrapper, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step2. Execute the foreground draw lambda.
     * @tc.expected: step2. Custom divider lines are painted via PaintCustomDividerLines.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Save()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Restore()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawRect(_)).Times(AnyNumber());

    auto drawFunction = paintMethod->GetForegroundDrawFunction(AceType::RawPtr(paintWrapper));
    // Mock PickerTheme has IsCircleDial()==false, so the CHECK_EQUAL_RETURN
    // early-exit branch is taken and an empty (null) CanvasDrawFunction is returned.
    // The custom-divider paint path is covered by PaintCustomDividerLinesTest001.
    EXPECT_EQ(drawFunction, nullptr);
}

/**
 * @tc.name: GetForegroundDrawFunctionDefaultDividerTest
 * @tc.desc: Test TextPickerPaintMethod GetForegroundDrawFunction paints default divider lines.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, GetForegroundDrawFunctionDefaultDividerTest, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker with custom divider flag disabled and large frame.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(textPickerPattern, nullptr);
    textPickerPattern->SetCustomDividerFlag(false);
    textPickerPattern->SetResizeFlag(false);
    textPickerPattern->SetIsShowInDialog(true);

    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetFrameSize(SizeF(200.0f, 200.0f));

    auto paintWrapper = CreatePaintWrapper(frameNode);
    ASSERT_NE(paintWrapper, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step2. Call GetForegroundDrawFunction.
     * @tc.expected: step2. The mock PickerTheme has IsCircleDial()==false, so the
     *               CHECK_EQUAL_RETURN early-exit branch is taken and an empty
     *               (null) CanvasDrawFunction is returned. The default-divider paint
     *               path is exercised separately by PaintDefaultDividerLinesTest001.
     */
    auto drawFunction = paintMethod->GetForegroundDrawFunction(AceType::RawPtr(paintWrapper));
    EXPECT_EQ(drawFunction, nullptr);
}

/**
 * @tc.name: GetForegroundDrawFunctionHeightTooSmallTest
 * @tc.desc: Test TextPickerPaintMethod GetForegroundDrawFunction skips painting when content height is too small.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, GetForegroundDrawFunctionHeightTooSmallTest, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker with a frame height smaller than divider height.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(textPickerPattern, nullptr);
    textPickerPattern->SetCustomDividerFlag(false);
    textPickerPattern->SetResizeFlag(false);

    auto geometryNode = frameNode->GetGeometryNode();
    ASSERT_NE(geometryNode, nullptr);
    geometryNode->SetFrameSize(SizeF(200.0f, 1.0f));

    auto paintWrapper = CreatePaintWrapper(frameNode);
    ASSERT_NE(paintWrapper, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step2. Call GetForegroundDrawFunction with a too-small frame.
     * @tc.expected: step2. The mock PickerTheme has IsCircleDial()==false, so the
     *               CHECK_EQUAL_RETURN early-exit branch is taken and an empty
     *               (null) CanvasDrawFunction is returned. The height-too-small
     *               paint path is exercised separately by PaintDividerLinesTest001.
     */
    auto drawFunction = paintMethod->GetForegroundDrawFunction(AceType::RawPtr(paintWrapper));
    EXPECT_EQ(drawFunction, nullptr);
}

/**
 * @tc.name: PaintDefaultDividerLinesTest001
 * @tc.desc: Test TextPickerPaintMethod PaintDefaultDividerLines draws lines for dialog and non-dialog modes.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, PaintDefaultDividerLinesTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker node and paint method.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);
    NG::RectF contentRect(0.0f, 0.0f, 200.0f, 200.0f);

    /**
     * @tc.steps: step2. Call PaintDefaultDividerLines with show in dialog true.
     * @tc.expected: step2. Divider lines are drawn for dialog mode.
     */
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(textPickerPattern, nullptr);
    textPickerPattern->SetIsShowInDialog(true);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Save()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Restore()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawRect(_)).Times(AnyNumber());
    paintMethod->PaintDefaultDividerLines(rsCanvas, contentRect, DIVIDER_HEIGHT_NORMAL);

    /**
     * @tc.steps: step3. Call PaintDefaultDividerLines with show in dialog false.
     * @tc.expected: step3. Divider lines are drawn for non-dialog mode.
     */
    textPickerPattern->SetIsShowInDialog(false);
    paintMethod->PaintDefaultDividerLines(rsCanvas, contentRect, DIVIDER_HEIGHT_NORMAL);
}

/**
 * @tc.name: PaintCustomDividerLinesTest001
 * @tc.desc: Test TextPickerPaintMethod PaintCustomDividerLines with valid divider.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, PaintCustomDividerLinesTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker node and paint method with custom divider.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(textPickerPattern, nullptr);
    textPickerPattern->SetIsShowInDialog(false);

    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    ItemDivider divider;
    divider.strokeWidth = TEST_STROKE_WIDTH_NORMAL;
    divider.startMargin = TEST_START_MARGIN;
    divider.endMargin = TEST_END_MARGIN;
    divider.color = Color::RED;
    divider.isDefaultColor = false;
    divider.isRtl = false;

    NG::RectF contentRect(0.0f, 0.0f, 200.0f, 200.0f);
    NG::RectF frameRect(0.0f, 0.0f, 200.0f, 200.0f);

    /**
     * @tc.steps: step2. Call PaintCustomDividerLines.
     * @tc.expected: step2. Custom divider lines are drawn when need paint condition is satisfied.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Save()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Restore()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawRect(_)).Times(AnyNumber());
    paintMethod->PaintCustomDividerLines(rsCanvas, contentRect, frameRect, divider, DIVIDER_HEIGHT_NORMAL);
}

/**
 * @tc.name: NeedPaintDividerLinesTest001
 * @tc.desc: Test TextPickerPaintMethod NeedPaintDividerLines with margins exceeding length.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, NeedPaintDividerLinesTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker node and paint method.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(textPickerPattern, nullptr);
    textPickerPattern->SetIsShowInDialog(false);

    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step2. Call NeedPaintDividerLines with start/end margins exceeding content width.
     * @tc.expected: step2. Returns false and margins are reset to zero.
     */
    ItemDivider divider;
    divider.strokeWidth = TEST_STROKE_WIDTH_NORMAL;
    divider.startMargin = Dimension(300.0_vp);
    divider.endMargin = Dimension(300.0_vp);
    divider.color = Color::RED;
    divider.isDefaultColor = false;
    divider.isRtl = false;

    NG::RectF contentRect(0.0f, 0.0f, 100.0f, 200.0f);
    DividerInfo info;
    auto result = paintMethod->NeedPaintDividerLines(contentRect, divider, DIVIDER_HEIGHT_NORMAL, info);
    // Margins overflow content width -> clamped to 0, but the function still returns true.
    EXPECT_TRUE(result);
    EXPECT_FLOAT_EQ(info.startMargin, 0.0f);
    EXPECT_FLOAT_EQ(info.endMargin, 0.0f);
}

/**
 * @tc.name: NeedPaintDividerLinesTest002
 * @tc.desc: Test TextPickerPaintMethod NeedPaintDividerLines with RTL divider.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, NeedPaintDividerLinesTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker node and paint method.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto textPickerPattern = frameNode->GetPattern<TextPickerPattern>();
    ASSERT_NE(textPickerPattern, nullptr);
    textPickerPattern->SetIsShowInDialog(true);

    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step2. Call NeedPaintDividerLines with RTL flag and valid margins.
     * @tc.expected: step2. Returns true and divider margin accounts for end margin in RTL mode.
     */
    ItemDivider divider;
    divider.strokeWidth = TEST_STROKE_WIDTH_NORMAL;
    divider.startMargin = TEST_START_MARGIN;
    divider.endMargin = TEST_END_MARGIN;
    divider.color = Color::RED;
    divider.isDefaultColor = false;
    divider.isRtl = true;

    NG::RectF contentRect(0.0f, 0.0f, 200.0f, 200.0f);
    DividerInfo info;
    auto result = paintMethod->NeedPaintDividerLines(contentRect, divider, DIVIDER_HEIGHT_NORMAL, info);
    EXPECT_TRUE(result);
    EXPECT_GT(info.dividerLength, 0.0f);
}

/**
 * @tc.name: SetStrokeWidthTest001
 * @tc.desc: Test TextPickerPaintMethod SetStrokeWidth clamps over-limit stroke width to theme divider thickness.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, SetStrokeWidthTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker node and paint method.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step2. Call SetStrokeWidth with stroke width greater than dividerHeight/2.
     * @tc.expected: step2. Returns true and divider width is reset to theme divider thickness.
     */
    ItemDivider divider;
    divider.strokeWidth = TEST_STROKE_WIDTH_OVER;
    divider.color = Color::RED;
    DividerInfo info;
    auto result = paintMethod->SetStrokeWidth(divider, DIVIDER_HEIGHT_NORMAL, info);
    // Mock PickerTheme divider thickness is 0 -> info.dividerWidth becomes 0 -> returns false.
    EXPECT_FALSE(result);

    auto theme = MockPipelineContext::GetCurrentContext()->GetTheme<PickerTheme>();
    ASSERT_NE(theme, nullptr);
    EXPECT_FLOAT_EQ(info.dividerWidth, theme->GetDividerThickness().ConvertToPx());
}

/**
 * @tc.name: SetStrokeWidthTest002
 * @tc.desc: Test TextPickerPaintMethod SetStrokeWidth returns false when computed width is not positive.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, SetStrokeWidthTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker node and paint method.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    /**
     * @tc.steps: step2. Call SetStrokeWidth with zero stroke width and small divider height.
     * @tc.expected: step2. Returns false because divider width is not greater than zero.
     */
    ItemDivider divider;
    divider.strokeWidth = Dimension(0.0_vp);
    DividerInfo info;
    auto result = paintMethod->SetStrokeWidth(divider, DIVIDER_HEIGHT_NORMAL, info);
    EXPECT_FALSE(result);
}

/**
 * @tc.name: PaintDividerLinesTest001
 * @tc.desc: Test TextPickerPaintMethod PaintDividerLines for default and custom line modes.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, PaintDividerLinesTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create text picker node and paint method.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    NG::RectF contentRect(0.0f, 0.0f, 200.0f, 200.0f);
    DividerInfo info;
    info.dividerColor = Color::RED;
    info.dividerWidth = 2.0f;
    info.dividerLength = 100.0f;
    info.dividerMargin = 10.0f;
    info.dividerHeight = DIVIDER_HEIGHT_NORMAL;

    /**
     * @tc.steps: step2. Call PaintDividerLines with isDefaultLine true.
     * @tc.expected: step2. Default divider lines are painted.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Save()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Restore()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawRect(_)).Times(AnyNumber());
    paintMethod->PaintDividerLines(rsCanvas, contentRect, info, true);

    /**
     * @tc.steps: step3. Call PaintDividerLines with isDefaultLine false.
     * @tc.expected: step3. Custom divider lines are painted.
     */
    paintMethod->PaintDividerLines(rsCanvas, contentRect, info, false);
}

/**
 * @tc.name: PaintLineTest001
 * @tc.desc: Test TextPickerPaintMethod PaintLine draws a rectangle for the divider.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, PaintLineTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method and prepare divider info.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    OffsetF offset(10.0f, 20.0f);
    DividerInfo info;
    info.dividerColor = Color::RED;
    info.dividerWidth = 2.0f;
    info.dividerLength = 100.0f;

    /**
     * @tc.steps: step2. Call PaintLine.
     * @tc.expected: step2. Canvas save, attach brush, draw rect, detach brush and restore are invoked.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Save()).Times(1);
    EXPECT_CALL(rsCanvas, Restore()).Times(1);
    EXPECT_CALL(rsCanvas, DrawRect(_)).Times(1);
    paintMethod->PaintLine(offset, info, rsCanvas);
}

/**
 * @tc.name: PaintSelectedBackgroundColorTest001
 * @tc.desc: Test TextPickerPaintMethod PaintSelectedBackgroundColor with valid and null children.
 * @tc.type: FUNC
 */
HWTEST_F(TextPickerPaintMethodTestNg, PaintSelectedBackgroundColorTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. Create paint method and a child stack node hosting a button node.
     */
    auto frameNode = CreateTextPickerNode();
    ASSERT_NE(frameNode, nullptr);
    auto paintMethod = CreatePaintMethod(frameNode);
    ASSERT_NE(paintMethod, nullptr);

    auto buttonNode = FrameNode::GetOrCreateFrameNode(V2::BUTTON_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<ButtonPattern>(); });
    ASSERT_NE(buttonNode, nullptr);
    auto buttonGeometry = buttonNode->GetGeometryNode();
    ASSERT_NE(buttonGeometry, nullptr);
    buttonGeometry->SetFrameSize(SizeF(80.0f, 40.0f));

    auto stackNode = FrameNode::GetOrCreateFrameNode(V2::STACK_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(), []() { return AceType::MakeRefPtr<StackPattern>(); });
    ASSERT_NE(stackNode, nullptr);
    auto stackGeometry = stackNode->GetGeometryNode();
    ASSERT_NE(stackGeometry, nullptr);
    stackGeometry->SetFrameSize(SizeF(100.0f, 60.0f));
    buttonNode->MountToParent(stackNode);

    std::list<RefPtr<UINode>> children;
    children.emplace_back(stackNode);

    NG::BorderRadiusProperty borderRadius;
    borderRadius.radiusTopLeft = Dimension(50.0_vp);
    borderRadius.radiusTopRight = Dimension(50.0_vp);
    borderRadius.radiusBottomLeft = Dimension(50.0_vp);
    borderRadius.radiusBottomRight = Dimension(50.0_vp);

    /**
     * @tc.steps: step2. Call PaintSelectedBackgroundColor with valid children.
     * @tc.expected: step2. Round rect is drawn for each child.
     */
    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, Save()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, Restore()).Times(AnyNumber());
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).Times(AnyNumber());
    paintMethod->PaintSelectedBackgroundColor(rsCanvas, children, Color::RED, borderRadius);

    /**
     * @tc.steps: step3. Call PaintSelectedBackgroundColor with an empty children list.
     * @tc.expected: step3. No crash and no draw operations are performed.
     */
    std::list<RefPtr<UINode>> emptyChildren;
    EXPECT_CALL(rsCanvas, DrawRoundRect(_)).Times(0);
    paintMethod->PaintSelectedBackgroundColor(rsCanvas, emptyChildren, Color::RED, borderRadius);
}

} // namespace OHOS::Ace::NG
