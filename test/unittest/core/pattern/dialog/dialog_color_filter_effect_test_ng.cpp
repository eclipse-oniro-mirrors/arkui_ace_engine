/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "gtest/gtest.h"

#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_render_context.h"

#include "base/image/image_color_filter.h"
#include "core/components/button/button_theme.h"
#include "core/components/common/properties/ui_material.h"
#include "core/components/dialog/dialog_properties.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/dialog/dialog_layout_algorithm.h"
#include "core/components_ng/pattern/dialog/dialog_pattern.h"
#include "core/components_ng/pattern/dialog/dialog_view.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components/text/text_theme.h"
#include "core/components_v2/inspector/inspector_constants.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS::Ace::NG {
namespace {
const std::string SHEET_TITLE = "sheet item";
const std::string INTERNAL_SOURCE = "$r('app.media.icon')";
const std::vector<float> VALID_COLOR_FILTER_MATRIX = { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
const std::vector<float> INVALID_COLOR_FILTER_MATRIX = { 1.0f, 0.0f, 0.0f, 0.0f };
} // namespace

class DialogColorFilterEffectTestNg : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
};

void DialogColorFilterEffectTestNg::SetUpTestCase()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
    MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
        if (type == DialogTheme::TypeId()) {
            return AceType::MakeRefPtr<DialogTheme>();
        } else if (type == ButtonTheme::TypeId()) {
            return AceType::MakeRefPtr<ButtonTheme>();
        } else if (type == TextTheme::TypeId()) {
            return AceType::MakeRefPtr<TextTheme>();
        } else {
            return nullptr;
        }
    });
    EXPECT_CALL(*themeManager, GetTheme(_, _))
        .WillRepeatedly([](ThemeType type, int32_t themeScopeId) -> RefPtr<Theme> {
            if (type == DialogTheme::TypeId()) {
                return AceType::MakeRefPtr<DialogTheme>();
            } else if (type == ButtonTheme::TypeId()) {
                return AceType::MakeRefPtr<ButtonTheme>();
            } else if (type == TextTheme::TypeId()) {
                return AceType::MakeRefPtr<TextTheme>();
            } else {
                return nullptr;
            }
        });
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
}

void DialogColorFilterEffectTestNg::TearDownTestCase()
{
    MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

namespace {
RefPtr<FrameNode> CreateContentNode(int32_t nodeId)
{
    return FrameNode::CreateFrameNode(V2::BLANK_ETS_TAG, nodeId, AceType::MakeRefPtr<Pattern>());
}
} // namespace

/**
 * @tc.name: UpdateContentRenderContextColorFilterEffect001
 * @tc.desc: Branch: if (props.colorFilterEffect.size() == COLOR_FILTER_MATRIX_SIZE) = true
 * @tc.type: FUNC
 */
HWTEST_F(DialogColorFilterEffectTestNg, UpdateContentRenderContextColorFilterEffect001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create dialog content node with DialogPattern.
     */
    auto dialogTheme = AceType::MakeRefPtr<DialogTheme>();
    ASSERT_NE(dialogTheme, nullptr);
    RefPtr<FrameNode> frameNode = FrameNode::CreateFrameNode(
        V2::ALERT_DIALOG_ETS_TAG, 1, AceType::MakeRefPtr<DialogPattern>(dialogTheme, nullptr));
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DialogPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. call UpdateContentRenderContext with a valid 4x5 color filter matrix.
     * @tc.expected: FrontColorFilterEffect property is applied to the content render context.
     */
    DialogProperties props;
    props.colorFilterEffect = VALID_COLOR_FILTER_MATRIX;
    pattern->UpdateContentRenderContext(frameNode, props);
    EXPECT_TRUE(renderContext->HasFrontColorFilterEffect());
    EXPECT_EQ(renderContext->GetFrontColorFilterEffect().value_or(std::vector<float> {}),
        VALID_COLOR_FILTER_MATRIX);
}

/**
 * @tc.name: UpdateContentRenderContextColorFilterEffect002
 * @tc.desc: Branch: else if (contentRenderContext->HasFrontColorFilterEffect()) = true
 * @tc.type: FUNC
 */
HWTEST_F(DialogColorFilterEffectTestNg, UpdateContentRenderContextColorFilterEffect002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create dialog content node and preset FrontColorFilterEffect.
     */
    auto dialogTheme = AceType::MakeRefPtr<DialogTheme>();
    ASSERT_NE(dialogTheme, nullptr);
    RefPtr<FrameNode> frameNode = FrameNode::CreateFrameNode(
        V2::ALERT_DIALOG_ETS_TAG, 2, AceType::MakeRefPtr<DialogPattern>(dialogTheme, nullptr));
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DialogPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateFrontColorFilterEffect(VALID_COLOR_FILTER_MATRIX);
    EXPECT_TRUE(renderContext->HasFrontColorFilterEffect());

    /**
     * @tc.steps: step2. call UpdateContentRenderContext with empty matrix.
     * @tc.expected: existing FrontColorFilterEffect is cleared and reset.
     */
    DialogProperties props;
    pattern->UpdateContentRenderContext(frameNode, props);
    EXPECT_FALSE(renderContext->HasFrontColorFilterEffect());
}

/**
 * @tc.name: UpdateContentRenderContextColorFilterEffect003
 * @tc.desc: Branch: if (props.colorFilterEffect.size() == COLOR_FILTER_MATRIX_SIZE) = false
 *           Branch: else if (contentRenderContext->HasFrontColorFilterEffect()) = false
 * @tc.type: FUNC
 */
HWTEST_F(DialogColorFilterEffectTestNg, UpdateContentRenderContextColorFilterEffect003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create dialog content node without FrontColorFilterEffect.
     */
    auto dialogTheme = AceType::MakeRefPtr<DialogTheme>();
    ASSERT_NE(dialogTheme, nullptr);
    RefPtr<FrameNode> frameNode = FrameNode::CreateFrameNode(
        V2::ALERT_DIALOG_ETS_TAG, 3, AceType::MakeRefPtr<DialogPattern>(dialogTheme, nullptr));
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DialogPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_FALSE(renderContext->HasFrontColorFilterEffect());

    /**
     * @tc.steps: step2. call UpdateContentRenderContext with empty matrix and no preset filter.
     * @tc.expected: no FrontColorFilterEffect is created.
     */
    DialogProperties props;
    pattern->UpdateContentRenderContext(frameNode, props);
    EXPECT_FALSE(renderContext->HasFrontColorFilterEffect());
}

/**
 * @tc.name: UpdateContentRenderContextColorFilterEffect004
 * @tc.desc: Branch: if (props.colorFilterEffect.size() == COLOR_FILTER_MATRIX_SIZE) = false
 *           Condition: matrix size (4) != COLOR_FILTER_MATRIX_SIZE (20)
 * @tc.type: FUNC
 */
HWTEST_F(DialogColorFilterEffectTestNg, UpdateContentRenderContextColorFilterEffect004, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create dialog content node with DialogPattern.
     */
    auto dialogTheme = AceType::MakeRefPtr<DialogTheme>();
    ASSERT_NE(dialogTheme, nullptr);
    RefPtr<FrameNode> frameNode = FrameNode::CreateFrameNode(
        V2::ALERT_DIALOG_ETS_TAG, 4, AceType::MakeRefPtr<DialogPattern>(dialogTheme, nullptr));
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DialogPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);

    /**
     * @tc.steps: step2. call UpdateContentRenderContext with an invalid-size matrix.
     * @tc.expected: FrontColorFilterEffect is not applied.
     */
    DialogProperties props;
    props.colorFilterEffect = INVALID_COLOR_FILTER_MATRIX;
    pattern->UpdateContentRenderContext(frameNode, props);
    EXPECT_FALSE(renderContext->HasFrontColorFilterEffect());
}

/**
 * @tc.name: UpdateContentRenderContextColorFilterEffect005
 * @tc.desc: Branch: if (SetDialogSystemMaterial(contentNode)) = true
 *           Branch: if (props.colorFilterEffect.size() == COLOR_FILTER_MATRIX_SIZE) = true
 * @tc.type: FUNC
 */
HWTEST_F(DialogColorFilterEffectTestNg, UpdateContentRenderContextColorFilterEffect005, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create dialog content node and set valid systemMaterial on pattern.
     */
    auto dialogTheme = AceType::MakeRefPtr<DialogTheme>();
    ASSERT_NE(dialogTheme, nullptr);
    RefPtr<FrameNode> frameNode = FrameNode::CreateFrameNode(
        V2::ALERT_DIALOG_ETS_TAG, 5, AceType::MakeRefPtr<DialogPattern>(dialogTheme, nullptr));
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DialogPattern>();
    ASSERT_NE(pattern, nullptr);
    auto uiMaterial = AceType::MakeRefPtr<UiMaterial>();
    ASSERT_NE(uiMaterial, nullptr);
    uiMaterial->SetType(static_cast<int32_t>(MaterialType::SEMI_TRANSPARENT));
    DialogProperties patternProps;
    patternProps.systemMaterial = uiMaterial;
    pattern->SetDialogProperties(patternProps);
    auto mockRenderContext = AceType::DynamicCast<MockRenderContext>(frameNode->GetRenderContext());
    ASSERT_NE(mockRenderContext, nullptr);

    /**
     * @tc.steps: step2. call UpdateContentRenderContext with a valid color filter matrix.
     * @tc.expected: SetClipToFrame is called instead of SetClipToBounds, and the matrix is applied.
     */
    EXPECT_CALL(*mockRenderContext, SetClipToFrame(true)).Times(1);
    EXPECT_CALL(*mockRenderContext, SetClipToBounds(true)).Times(0);
    DialogProperties props;
    props.colorFilterEffect = VALID_COLOR_FILTER_MATRIX;
    pattern->UpdateContentRenderContext(frameNode, props);
    EXPECT_TRUE(frameNode->GetRenderContext()->HasFrontColorFilterEffect());
    EXPECT_EQ(frameNode->GetRenderContext()->GetFrontColorFilterEffect().value_or(std::vector<float> {}),
        VALID_COLOR_FILTER_MATRIX);
}

/**
 * @tc.name: UpdateContentRenderContextColorFilterEffect006
 * @tc.desc: Branch: if (SetDialogSystemMaterial(contentNode)) = true
 *           Branch: if (props.colorFilterEffect.size() == COLOR_FILTER_MATRIX_SIZE) = false
 * @tc.type: FUNC
 */
HWTEST_F(DialogColorFilterEffectTestNg, UpdateContentRenderContextColorFilterEffect006, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create dialog content node and set valid systemMaterial on pattern.
     */
    auto dialogTheme = AceType::MakeRefPtr<DialogTheme>();
    ASSERT_NE(dialogTheme, nullptr);
    RefPtr<FrameNode> frameNode = FrameNode::CreateFrameNode(
        V2::ALERT_DIALOG_ETS_TAG, 6, AceType::MakeRefPtr<DialogPattern>(dialogTheme, nullptr));
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<DialogPattern>();
    ASSERT_NE(pattern, nullptr);
    auto uiMaterial = AceType::MakeRefPtr<UiMaterial>();
    ASSERT_NE(uiMaterial, nullptr);
    uiMaterial->SetType(static_cast<int32_t>(MaterialType::SEMI_TRANSPARENT));
    DialogProperties patternProps;
    patternProps.systemMaterial = uiMaterial;
    pattern->SetDialogProperties(patternProps);
    auto mockRenderContext = AceType::DynamicCast<MockRenderContext>(frameNode->GetRenderContext());
    ASSERT_NE(mockRenderContext, nullptr);

    /**
     * @tc.steps: step2. call UpdateContentRenderContext without a color filter matrix.
     * @tc.expected: SetClipToBounds is called instead of SetClipToFrame.
     */
    EXPECT_CALL(*mockRenderContext, SetClipToBounds(true)).Times(1);
    EXPECT_CALL(*mockRenderContext, SetClipToFrame(true)).Times(0);
    DialogProperties props;
    pattern->UpdateContentRenderContext(frameNode, props);
}

/**
 * @tc.name: AdjustHeightForKeyboardColorFilterEffect001
 * @tc.desc: Branch: if (!(dialogPattern && colorFilterEffect.size() == COLOR_FILTER_MATRIX_SIZE)) = false
 * @tc.type: FUNC
 */
HWTEST_F(DialogColorFilterEffectTestNg, AdjustHeightForKeyboardColorFilterEffect001, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a dialog node with a valid color filter matrix on DialogPattern.
     */
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_SIXTEEN));
    DialogLayoutAlgorithm dialogLayoutAlgorithm;
    dialogLayoutAlgorithm.dialogChildSize_.SetHeight(1.0f);
    dialogLayoutAlgorithm.dialogChildSize_.SetWidth(1.0f);
    DialogProperties param {
        .type = DialogType::ACTION_SHEET,
        .title = "dialog test",
        .content = "dialog content test",
        .sheetsInfo = { ActionSheetInfo { .title = SHEET_TITLE, .icon = INTERNAL_SOURCE } },
        .isShowInSubWindow = true,
        .offset = DimensionOffset(Dimension(10.0), Dimension(10.0)),
    };
    auto customNode = CreateContentNode(100);
    ASSERT_NE(customNode, nullptr);
    auto dialogNode = DialogView::CreateDialogNode(param, customNode);
    ASSERT_NE(dialogNode, nullptr);
    auto dialogPattern = dialogNode->GetPattern<DialogPattern>();
    ASSERT_NE(dialogPattern, nullptr);
    auto patternProps = dialogPattern->GetDialogProperties();
    patternProps.colorFilterEffect = VALID_COLOR_FILTER_MATRIX;
    dialogPattern->SetDialogProperties(patternProps);
    RefPtr<LayoutWrapper> child = customNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(child, nullptr);
    auto layoutWrapperNode = dialogNode->CreateLayoutWrapper(true, true);
    auto layoutWrapper = static_cast<LayoutWrapper*>(Referenced::RawPtr(layoutWrapperNode));
    ASSERT_NE(layoutWrapper, nullptr);
    auto childRenderContext = child->GetHostNode()->GetRenderContext();
    ASSERT_NE(childRenderContext, nullptr);
    EXPECT_FALSE(childRenderContext->HasClipEdge());

    /**
     * @tc.steps: step2. call AdjustHeightForKeyboard with resizeFlag enabled.
     * @tc.expected: UpdateClipEdge is skipped because a valid color filter matrix is set.
     */
    dialogLayoutAlgorithm.resizeFlag_ = true;
    dialogLayoutAlgorithm.AdjustHeightForKeyboard(layoutWrapper, child);
    EXPECT_FALSE(childRenderContext->HasClipEdge());
}

/**
 * @tc.name: AdjustHeightForKeyboardColorFilterEffect002
 * @tc.desc: Branch: if (!(dialogPattern && colorFilterEffect.size() == COLOR_FILTER_MATRIX_SIZE)) = true
 *           Condition: colorFilterEffect is empty
 * @tc.type: FUNC
 */
HWTEST_F(DialogColorFilterEffectTestNg, AdjustHeightForKeyboardColorFilterEffect002, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a dialog node without a color filter matrix.
     */
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_SIXTEEN));
    DialogLayoutAlgorithm dialogLayoutAlgorithm;
    dialogLayoutAlgorithm.dialogChildSize_.SetHeight(1.0f);
    dialogLayoutAlgorithm.dialogChildSize_.SetWidth(1.0f);
    DialogProperties param {
        .type = DialogType::ACTION_SHEET,
        .title = "dialog test",
        .content = "dialog content test",
        .sheetsInfo = { ActionSheetInfo { .title = SHEET_TITLE, .icon = INTERNAL_SOURCE } },
        .isShowInSubWindow = true,
        .offset = DimensionOffset(Dimension(10.0), Dimension(10.0)),
    };
    auto customNode = CreateContentNode(101);
    ASSERT_NE(customNode, nullptr);
    auto dialogNode = DialogView::CreateDialogNode(param, customNode);
    ASSERT_NE(dialogNode, nullptr);
    auto dialogPattern = dialogNode->GetPattern<DialogPattern>();
    ASSERT_NE(dialogPattern, nullptr);
    RefPtr<LayoutWrapper> child = customNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(child, nullptr);
    auto layoutWrapperNode = dialogNode->CreateLayoutWrapper(true, true);
    auto layoutWrapper = static_cast<LayoutWrapper*>(Referenced::RawPtr(layoutWrapperNode));
    ASSERT_NE(layoutWrapper, nullptr);
    auto childRenderContext = child->GetHostNode()->GetRenderContext();
    ASSERT_NE(childRenderContext, nullptr);

    /**
     * @tc.steps: step2. call AdjustHeightForKeyboard with resizeFlag enabled.
     * @tc.expected: UpdateClipEdge(true) is applied on the child render context.
     */
    dialogLayoutAlgorithm.resizeFlag_ = true;
    dialogLayoutAlgorithm.AdjustHeightForKeyboard(layoutWrapper, child);
    EXPECT_EQ(childRenderContext->GetClipEdge(), true);
}

/**
 * @tc.name: AdjustHeightForKeyboardColorFilterEffect003
 * @tc.desc: Branch: if (!(dialogPattern && colorFilterEffect.size() == COLOR_FILTER_MATRIX_SIZE)) = true
 *           Condition: matrix size (4) != COLOR_FILTER_MATRIX_SIZE (20)
 * @tc.type: FUNC
 */
HWTEST_F(DialogColorFilterEffectTestNg, AdjustHeightForKeyboardColorFilterEffect003, TestSize.Level1)
{
    /**
     * @tc.steps: step1. create a dialog node with an invalid-size color filter matrix.
     */
    auto container = Container::Current();
    ASSERT_NE(container, nullptr);
    container->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_SIXTEEN));
    DialogLayoutAlgorithm dialogLayoutAlgorithm;
    dialogLayoutAlgorithm.dialogChildSize_.SetHeight(1.0f);
    dialogLayoutAlgorithm.dialogChildSize_.SetWidth(1.0f);
    DialogProperties param {
        .type = DialogType::ACTION_SHEET,
        .title = "dialog test",
        .content = "dialog content test",
        .sheetsInfo = { ActionSheetInfo { .title = SHEET_TITLE, .icon = INTERNAL_SOURCE } },
        .isShowInSubWindow = true,
        .offset = DimensionOffset(Dimension(10.0), Dimension(10.0)),
    };
    auto customNode = CreateContentNode(102);
    ASSERT_NE(customNode, nullptr);
    auto dialogNode = DialogView::CreateDialogNode(param, customNode);
    ASSERT_NE(dialogNode, nullptr);
    auto dialogPattern = dialogNode->GetPattern<DialogPattern>();
    ASSERT_NE(dialogPattern, nullptr);
    auto patternProps = dialogPattern->GetDialogProperties();
    patternProps.colorFilterEffect = INVALID_COLOR_FILTER_MATRIX;
    dialogPattern->SetDialogProperties(patternProps);
    RefPtr<LayoutWrapper> child = customNode->CreateLayoutWrapper(true, true);
    ASSERT_NE(child, nullptr);
    auto layoutWrapperNode = dialogNode->CreateLayoutWrapper(true, true);
    auto layoutWrapper = static_cast<LayoutWrapper*>(Referenced::RawPtr(layoutWrapperNode));
    ASSERT_NE(layoutWrapper, nullptr);
    auto childRenderContext = child->GetHostNode()->GetRenderContext();
    ASSERT_NE(childRenderContext, nullptr);

    /**
     * @tc.steps: step2. call AdjustHeightForKeyboard with resizeFlag enabled.
     * @tc.expected: UpdateClipEdge(true) is still applied because the matrix size is invalid.
     */
    dialogLayoutAlgorithm.resizeFlag_ = true;
    dialogLayoutAlgorithm.AdjustHeightForKeyboard(layoutWrapper, child);
    EXPECT_EQ(childRenderContext->GetClipEdge(), true);
}
} // namespace OHOS::Ace::NG
