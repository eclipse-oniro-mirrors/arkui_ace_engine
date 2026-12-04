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

#include "rich_editor_drag_paint_method_test_ng.h"

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/components_ng/render/mock_canvas_image.h"
#include "core/components_ng/base/view_stack_processor.h"

// NOLINTBEGIN
#define private public
#define protected public
// NOLINTEND
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/rosen/mock_canvas.h"
#include "core/components/select/select_theme.h"
#include "core/components/theme/icon_theme.h"
#include "core/components/text_overlay/text_overlay_theme.h"
#include "core/components_ng/pattern/rich_editor_drag/preview_menu_controller.h"
#include "core/components_ng/pattern/rich_editor_drag/rich_editor_drag_overlay_modifier.h"
#include "core/components_ng/pattern/rich_editor_drag/rich_editor_drag_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"

namespace OHOS::Ace::NG {
namespace {
    constexpr float ROOT_WIDTH = 400.f;
    constexpr float ROOT_HEIGHT = 800.f;
}

void RichEditorDragPaintMethodTestNG::SetUpTestSuite()
{
    TestNG::SetUpTestSuite();
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
}

void RichEditorDragPaintMethodTestNG::TearDownTestSuite()
{
    TestNG::TearDownTestSuite();
    MockPipelineContext::TearDown();
    MockContainer::TearDown();
}

void RichEditorDragPaintMethodTestNG::SetUp() {}

void RichEditorDragPaintMethodTestNG::TearDown()
{
    frameNode_ = nullptr;
    pattern_ = nullptr;
    dragNode_ = nullptr;
}

void RichEditorDragPaintMethodTestNG::ClearSpan()
{
    ASSERT_NE(frameNode_, nullptr);
    ASSERT_NE(pattern_, nullptr);
    frameNode_->children_.clear();
    pattern_->spans_.clear();
    pattern_->caretPosition_ = 0;
}

void RichEditorDragPaintMethodTestNG::InitDate()
{
    ViewAbstract::SetWidth(CalcLength(ROOT_WIDTH));
    ViewAbstract::SetHeight(CalcLength(ROOT_HEIGHT));
    RichEditorModelNG model;
    model.Create();
    model.SetTextDetectEnable(true);
    frameNode_ = AceType::DynamicCast<FrameNode>(ViewStackProcessor::GetInstance()->Finish());
    pattern_ = frameNode_->GetPattern<RichEditorPattern>();
    RefPtr<TextDragOverlayModifier> textGragOverlayModifier =
        AceType::MakeRefPtr<TextDragOverlayModifier>(pattern_);
    RefPtr<RichEditorDragContentModifier> richContentModifier =
        AceType::MakeRefPtr<RichEditorDragContentModifier>();
    TextDragInfo info;
    richGragPaintMethod_ =
        AceType::MakeRefPtr<RichEditorDragPaintMethod>(pattern_, textGragOverlayModifier, richContentModifier, info);
}

/**
 * @tc.name: UpdateContentModifier001
 * @tc.desc: Test function UpdateContentModifier.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, UpdateContentModifier001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Init frameNode_ 、pattern_ and richGragPaintMethod_.
     */
    InitDate();

    /**
     * @tc.steps: step2. call function UpdateContentModifier.
     */
    RefPtr<GeometryNode> geometryNode = AceType::MakeRefPtr<GeometryNode>();
    ASSERT_NE(geometryNode, nullptr);
    RefPtr<RenderContext> renderContext = RenderContext::Create();
    auto paintProperty = pattern_->CreatePaintProperty();
    auto paintWrapper = AceType::MakeRefPtr<PaintWrapper>(renderContext, geometryNode, paintProperty);
    richGragPaintMethod_->UpdateContentModifier(AceType::RawPtr(paintWrapper));
    EXPECT_TRUE(richGragPaintMethod_->overlayModifier_ != nullptr);
}

/**
 * @tc.name: GetContentModifier001
 * @tc.desc: Test function GetContentModifier.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, GetContentModifier001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Init frameNode_ 、pattern_ and richGragPaintMethod_.
     */
    InitDate();

    /**
     * @tc.steps: step2. call function GetContentModifier.
     */
    auto testContentModifier = richGragPaintMethod_->GetContentModifier(nullptr);
    ASSERT_NE(testContentModifier, nullptr);
}

namespace {
const std::string APP_NAME_MAP = "app.name";
const std::string SPAN_PHONE = "13900000000";
const std::string SPAN_URL = "https://www.example.com";
const std::string SPAN_EMAIL = "test@example.com";
const std::string SPAN_ADDRESS = "No.1 Example Road";
} // namespace

/**
 * @tc.name: PreviewMenuControllerGetDisappearCallbackInvoke
 * @tc.desc: Test GetDisappearCallback returns callback that closes preview menu.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerGetDisappearCallbackInvoke, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    auto targetNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 1, AceType::MakeRefPtr<TextPattern>());
    pattern->dragNode_ = targetNode;
    PreviewMenuController controller(AceType::WeakClaim(AceType::RawPtr(pattern)));

    auto callback = controller.GetDisappearCallback();
    ASSERT_NE(callback, nullptr);
    callback();
    EXPECT_EQ(controller.menuParam_.isShow, false);
    EXPECT_EQ(controller.isShow_, false);
}

/**
 * @tc.name: PreviewMenuControllerGetLinkingCallbackApps
 * @tc.desc: Test GetLinkingCallback returns valid callbacks for known and unknown app names.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerGetLinkingCallbackApps, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    PreviewMenuController controller(AceType::WeakClaim(AceType::RawPtr(pattern)));

    auto callbackKnown = controller.GetLinkingCallback(APP_NAME_MAP);
    EXPECT_NE(callbackKnown, nullptr);
    auto callbackUnknown = controller.GetLinkingCallback("unknown.app");
    EXPECT_NE(callbackUnknown, nullptr);
}

/**
 * @tc.name: PreviewMenuControllerCreateAIEntityMenuFromController
 * @tc.desc: Test CreateAIEntityMenu builds flex menu node on the view stack.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCreateAIEntityMenuFromController, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    PreviewMenuController controller(AceType::WeakClaim(AceType::RawPtr(pattern)));
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<SelectTheme>()));

    controller.CreateAIEntityMenu();
    auto stack = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(stack, nullptr);
}

namespace {
constexpr int32_t AI_SPAN_START_INDEX = 0;
constexpr int32_t AI_SPAN_END_INDEX = 5;
void SetupAISpanForPattern(const RefPtr<TextPattern>& pattern, TextDataDetectType type, const std::string& content)
{
    pattern->textSelector_.aiStart = AI_SPAN_START_INDEX;
    pattern->textSelector_.aiEnd = AI_SPAN_END_INDEX;
    std::map<int32_t, AISpan> aiSpanMap;
    AISpan aiSpan;
    aiSpan.start = AI_SPAN_START_INDEX;
    aiSpan.end = AI_SPAN_END_INDEX;
    aiSpan.content = content;
    aiSpan.type = type;
    aiSpanMap[0] = aiSpan;
    pattern->GetDataDetectorAdapter();
    ASSERT_NE(pattern->dataDetectorAdapter_, nullptr);
    pattern->dataDetectorAdapter_->aiSpanMap_ = aiSpanMap;
    pattern->dataDetectorAdapter_->textForAI_ = u"Test1234";
    pattern->dataDetectorAdapter_->enablePreviewMenu_ = true;
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<SelectTheme>()));
}
} // namespace

/**
 * @tc.name: PreviewMenuControllerCreatePreviewMenuPhoneType
 * @tc.desc: Test CreatePreviewMenu with PHONE_NUMBER type creates preview nodes.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCreatePreviewMenuPhoneType, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    PreviewMenuController controller(AceType::WeakClaim(AceType::RawPtr(pattern)));
    auto* stack = ViewStackProcessor::GetInstance();
    auto beforeSize = stack->elementsStack_.size();
    SetupAISpanForPattern(pattern, TextDataDetectType::PHONE_NUMBER, SPAN_PHONE);
    auto func = controller.GetDisappearCallback();
    controller.CreatePreviewMenu(TextDataDetectType::PHONE_NUMBER, SPAN_PHONE, std::move(func));
    auto afterSize = stack->elementsStack_.size();
    EXPECT_GE(afterSize, beforeSize);
    auto node = stack->Finish();
    EXPECT_NE(node, nullptr);
}

/**
 * @tc.name: PreviewMenuControllerCreatePreviewMenuUrlType
 * @tc.desc: Test CreatePreviewMenu with URL type runs linking preview path.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCreatePreviewMenuUrlType, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    PreviewMenuController controller(AceType::WeakClaim(AceType::RawPtr(pattern)));
    SetupAISpanForPattern(pattern, TextDataDetectType::URL, SPAN_URL);
    auto func = controller.GetDisappearCallback();
    controller.CreatePreviewMenu(TextDataDetectType::URL, SPAN_URL, std::move(func));
    auto node = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(node, nullptr);
}

/**
 * @tc.name: PreviewMenuControllerCreatePreviewMenuEmailType
 * @tc.desc: Test CreatePreviewMenu with EMAIL type runs contact preview path.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCreatePreviewMenuEmailType, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    PreviewMenuController controller(AceType::WeakClaim(AceType::RawPtr(pattern)));
    SetupAISpanForPattern(pattern, TextDataDetectType::EMAIL, SPAN_EMAIL);
    auto func = controller.GetDisappearCallback();
    controller.CreatePreviewMenu(TextDataDetectType::EMAIL, SPAN_EMAIL, std::move(func));
    auto node = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(node, nullptr);
}

/**
 * @tc.name: PreviewMenuControllerCreatePreviewMenuAddressType
 * @tc.desc: Test CreatePreviewMenu with ADDRESS type runs address preview path.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCreatePreviewMenuAddressType, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    PreviewMenuController controller(AceType::WeakClaim(AceType::RawPtr(pattern)));
    SetupAISpanForPattern(pattern, TextDataDetectType::ADDRESS, SPAN_ADDRESS);
    auto func = controller.GetDisappearCallback();
    controller.CreatePreviewMenu(TextDataDetectType::ADDRESS, SPAN_ADDRESS, std::move(func));
    auto node = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(node, nullptr);
}

namespace {
class TestIconTheme : public IconTheme {};
} // namespace

/**
 * @tc.name: PreviewMenuUpdateImageAndTitleIconTheme
 * @tc.desc: Test UpdateImageAndTitleNodeProperty with icon theme covering type switch paths.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuUpdateImageAndTitleIconTheme, TestSize.Level1)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<TestIconTheme>()));

    auto imageLayoutProperty = AceType::MakeRefPtr<ImageLayoutProperty>();
    auto textLayoutProperty = AceType::MakeRefPtr<TextLayoutProperty>();
    PreviewMenuController::UpdateImageAndTitleNodeProperty(
        imageLayoutProperty, textLayoutProperty, TextDataDetectType::PHONE_NUMBER, SPAN_PHONE);
    PreviewMenuController::UpdateImageAndTitleNodeProperty(
        imageLayoutProperty, textLayoutProperty, TextDataDetectType::EMAIL, SPAN_PHONE);
    PreviewMenuController::UpdateImageAndTitleNodeProperty(
        imageLayoutProperty, textLayoutProperty, TextDataDetectType::ADDRESS, SPAN_ADDRESS);
    PreviewMenuController::UpdateImageAndTitleNodeProperty(
        imageLayoutProperty, textLayoutProperty, TextDataDetectType::URL, SPAN_URL);
    PreviewMenuController::UpdateImageAndTitleNodeProperty(
        imageLayoutProperty, textLayoutProperty, TextDataDetectType::ASK_CELIA, SPAN_PHONE);
}

/**
 * @tc.name: PreviewMenuUpdateImageAndTitleOverlayTheme
 * @tc.desc: Test UpdateImageAndTitleNodeProperty with overlay theme covering text property updates.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuUpdateImageAndTitleOverlayTheme, TestSize.Level1)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<TextOverlayTheme>()));

    auto imageLayoutProperty = AceType::MakeRefPtr<ImageLayoutProperty>();
    auto textLayoutProperty = AceType::MakeRefPtr<TextLayoutProperty>();
    PreviewMenuController::UpdateImageAndTitleNodeProperty(
        imageLayoutProperty, textLayoutProperty, TextDataDetectType::PHONE_NUMBER, SPAN_PHONE);
}

/**
 * @tc.name: PreviewMenuControllerCreateLinkingErrorNodeTypes
 * @tc.desc: Test CreateLinkingErrorNode with URL, DATE_TIME, ADDRESS and EMAIL types.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCreateLinkingErrorNodeTypes, TestSize.Level1)
{
    auto pattern = AceType::MakeRefPtr<TextPattern>();
    PreviewMenuController controller(AceType::WeakClaim(AceType::RawPtr(pattern)));
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<TextOverlayTheme>()));

    auto previewNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(previewNode, nullptr);
    PreviewMenuController::CreateLinkingErrorNode(
        previewNode, TextDataDetectType::URL, []() {});
    PreviewMenuController::CreateLinkingErrorNode(
        previewNode, TextDataDetectType::DATE_TIME, []() {});
    PreviewMenuController::CreateLinkingErrorNode(
        previewNode, TextDataDetectType::ADDRESS, []() {});
    PreviewMenuController::CreateLinkingErrorNode(
        previewNode, TextDataDetectType::EMAIL, []() {});
}

/**
 * @tc.name: PreviewMenuControllerGetPreviewMaxHeightVariants
 * @tc.desc: Test GetPreviewMaxHeight with null and non-null frame nodes.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerGetPreviewMaxHeightVariants, TestSize.Level1)
{
    auto nullResult = PreviewMenuController::GetPreviewMaxHeight(nullptr);
    EXPECT_GE(nullResult.Value(), 0.0f);
    auto frameNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(frameNode, nullptr);
    auto result = PreviewMenuController::GetPreviewMaxHeight(frameNode);
    EXPECT_GE(result.Value(), 0.0f);
}

/**
 * @tc.name: PreviewMenuControllerMountErrorNodeContactType
 * @tc.desc: Test MountErrorNode with PHONE_NUMBER creates contact error node.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerMountErrorNodeContactType, TestSize.Level1)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<SelectTheme>()));

    auto previewNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(previewNode, nullptr);
    PreviewMenuController::MountErrorNode(previewNode, TextDataDetectType::PHONE_NUMBER, SPAN_PHONE, []() {}, []() {});
    PreviewMenuController::MountErrorNode(previewNode, TextDataDetectType::EMAIL, SPAN_PHONE, []() {}, []() {});
    EXPECT_FALSE(previewNode->GetChildren().empty());
}

/**
 * @tc.name: PreviewMenuControllerMountErrorNodeUrlAndAddressType
 * @tc.desc: Test MountErrorNode with URL and ADDRESS creates url and address error nodes.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerMountErrorNodeUrlAndAddressType, TestSize.Level1)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<TextOverlayTheme>()));

    auto previewNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(previewNode, nullptr);
    PreviewMenuController::MountErrorNode(previewNode, TextDataDetectType::URL, SPAN_URL, []() {}, []() {});
    PreviewMenuController::MountErrorNode(previewNode, TextDataDetectType::ADDRESS, SPAN_ADDRESS, []() {}, []() {});
    PreviewMenuController::MountErrorNode(previewNode, TextDataDetectType::DATE_TIME, SPAN_URL, []() {}, []() {});
    EXPECT_FALSE(previewNode->GetChildren().empty());
}

/**
 * @tc.name: PreviewMenuControllerGetErrorCallbackTypes
 * @tc.desc: Test GetErrorCallback with URL and PHONE_NUMBER types returns callable callbacks.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerGetErrorCallbackTypes, TestSize.Level1)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<SelectTheme>()));

    auto previewNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(previewNode, nullptr);
    auto urlCallback = PreviewMenuController::GetErrorCallback(
        previewNode, TextDataDetectType::URL, SPAN_URL, []() {});
    EXPECT_NE(urlCallback, nullptr);
    auto phoneCallback = PreviewMenuController::GetErrorCallback(
        previewNode, TextDataDetectType::PHONE_NUMBER, SPAN_PHONE, []() {});
    EXPECT_NE(phoneCallback, nullptr);
}

/**
 * @tc.name: PreviewMenuControllerCreateWantParamsAllTypes
 * @tc.desc: Test CreateWantParams fills AI params for all detect types.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCreateWantParamsAllTypes, TestSize.Level1)
{
    std::map<std::string, std::string> AIparams = { { "key", "value" } };
    PreviewMenuController::CreateWantParams(TextDataDetectType::PHONE_NUMBER, SPAN_PHONE, AIparams);
    PreviewMenuController::CreateWantParams(TextDataDetectType::URL, SPAN_URL, AIparams);
    PreviewMenuController::CreateWantParams(TextDataDetectType::EMAIL, SPAN_PHONE, AIparams);
    PreviewMenuController::CreateWantParams(TextDataDetectType::ADDRESS, SPAN_ADDRESS, AIparams);
    PreviewMenuController::CreateWantParams(TextDataDetectType::DATE_TIME, SPAN_URL, AIparams);
    SUCCEED();
}

/**
 * @tc.name: PreviewMenuControllerCreateWantConfigAllTypes
 * @tc.desc: Test CreateWantConfig fills bundle and ability names for all detect types.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCreateWantConfigAllTypes, TestSize.Level1)
{
    std::string bundleName;
    std::string abilityName;
    std::map<std::string, std::string> params;
    const std::map<std::string, std::string> AIparams = { { "key", "value" } };
    PreviewMenuController::CreateWantConfig(
        TextDataDetectType::PHONE_NUMBER, bundleName, abilityName, params, AIparams);
    PreviewMenuController::CreateWantConfig(TextDataDetectType::URL, bundleName, abilityName, params, AIparams);
    PreviewMenuController::CreateWantConfig(TextDataDetectType::EMAIL, bundleName, abilityName, params, AIparams);
    PreviewMenuController::CreateWantConfig(TextDataDetectType::ADDRESS, bundleName, abilityName, params, AIparams);
    PreviewMenuController::CreateWantConfig(
        TextDataDetectType::DATE_TIME, bundleName, abilityName, params, AIparams);
    SUCCEED();
}

/**
 * @tc.name: PreviewMenuControllerPreviewNodeClickCallbackBuild
 * @tc.desc: Test PreviewNodeClickCallback builds click callbacks for detect types without invoking them.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerPreviewNodeClickCallbackBuild, TestSize.Level1)
{
    auto previewNode = FrameNode::CreateFrameNode(
        V2::TEXT_ETS_TAG, ElementRegister::GetInstance()->MakeUniqueId(), AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(previewNode, nullptr);
    const std::map<std::string, std::string> AIparams = { { "key", "value" } };
    PreviewMenuController::PreviewNodeClickCallback(
        TextDataDetectType::DATE_TIME, previewNode, AIparams, []() {});
    PreviewMenuController::PreviewNodeClickCallback(
        TextDataDetectType::PHONE_NUMBER, previewNode, AIparams, []() {});
    PreviewMenuController::PreviewNodeClickCallback(
        TextDataDetectType::EMAIL, previewNode, AIparams, []() {});
    PreviewMenuController::PreviewNodeClickCallback(
        TextDataDetectType::ADDRESS, previewNode, AIparams, []() {});
    PreviewMenuController::PreviewNodeClickCallback(
        TextDataDetectType::URL, previewNode, AIparams, []() {});
}

/**
 * @tc.name: RichEditorDragOverlayModifierPaintImageNodeEarlyExit
 * @tc.desc: Test PaintImageNode with empty image pattern hits null-canvasImage early exit.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, RichEditorDragOverlayModifierPaintImageNodeEarlyExit, TestSize.Level1)
{
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 1, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    TextDragInfo info;
    auto dragNode = RichEditorDragPattern::CreateDragNode(richEditorNode, info);
    ASSERT_NE(dragNode, nullptr);
    auto richEditorDragPattern = dragNode->GetPattern<RichEditorDragPattern>();
    ASSERT_NE(richEditorDragPattern, nullptr);
    richEditorDragPattern->CreateNodePaintMethod();
    ASSERT_NE(richEditorDragPattern->overlayModifier_, nullptr);
    auto dragOverlayModifier =
        AceType::DynamicCast<RichEditorDragOverlayModifier>(richEditorDragPattern->overlayModifier_);
    ASSERT_NE(dragOverlayModifier, nullptr);

    Testing::MockCanvas rsCanvas;
    EXPECT_CALL(rsCanvas, AttachBrush(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachBrush()).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, AttachPen(_)).WillRepeatedly(ReturnRef(rsCanvas));
    EXPECT_CALL(rsCanvas, DetachPen()).WillRepeatedly(ReturnRef(rsCanvas));

    DrawingContext context { rsCanvas, 50.0f, 50.0f };
    OffsetF offset = { 1.0f, 1.0f };
    auto imageNode =
        FrameNode::GetOrCreateFrameNode(V2::IMAGE_ETS_TAG, 2, []() { return AceType::MakeRefPtr<ImagePattern>(); });
    ASSERT_NE(imageNode, nullptr);
    auto imagePattern = imageNode->GetPattern<ImagePattern>();
    ASSERT_NE(imagePattern, nullptr);
    dragOverlayModifier->PaintImageNode(context, imageNode, imagePattern, offset);
}

/**
 * @tc.name: PreviewMenuControllerCreatePreviewMenuFamily
 * @tc.desc: CreatePreviewMenu for all detect types including unsupported type early exit.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCreatePreviewMenuFamily, TestSize.Level1)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<SelectTheme>()));

    bool disappeared = false;
    auto disappearCallback = [&disappeared]() { disappeared = true; };
    // ADDRESS/URL: CreateContactAndAddressPreviewNode + MountErrorNode path
    PreviewMenuController::CreatePreviewMenu(TextDataDetectType::ADDRESS, "test address", disappearCallback);
    PreviewMenuController::CreatePreviewMenu(TextDataDetectType::URL, "http://example.com", disappearCallback);
    // DATE_TIME: CreateLinkingPreviewNode + no-op MountUIExtensionNode in UT
    PreviewMenuController::CreatePreviewMenu(TextDataDetectType::DATE_TIME, "2026-01-01 10:00", disappearCallback);
    // PHONE/EMAIL: CreateWantParams arms + no-op mount
    std::map<std::string, std::string> params;
    PreviewMenuController::CreatePreviewMenu(TextDataDetectType::PHONE_NUMBER, "13800000000", nullptr, params);
    PreviewMenuController::CreatePreviewMenu(TextDataDetectType::EMAIL, "a@example.com", nullptr, params);
    // unsupported type: CreatePreview returns null -> early exit
    PreviewMenuController::CreatePreviewMenu(
        static_cast<TextDataDetectType>(99), "unknown", nullptr, params, nullptr);
    EXPECT_FALSE(disappeared);
}

/**
 * @tc.name: PreviewMenuControllerCtorAndCallbacksFamily
 * @tc.desc: Controller ctor paths, CreateAIEntityMenu, GetDisappearCallback and GetLinkingCallback.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorDragPaintMethodTestNG, PreviewMenuControllerCtorAndCallbacksFamily, TestSize.Level1)
{
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly(Return(AceType::MakeRefPtr<SelectTheme>()));

    // null weak pattern ctor: early exit arms
    PreviewMenuController nullController(nullptr);
    nullController.CreateAIEntityMenu();

    // rich editor host pattern: full ctor + AI entity menu fallback node + callbacks
    auto richEditorNode = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, 10, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    PreviewMenuController controller { WeakPtr<TextPattern>(richEditorPattern) };
    controller.CreateAIEntityMenu();
    controller.ClosePreviewMenu();
    EXPECT_FALSE(controller.IsPreviewMenuShow());

    auto disappear = controller.GetDisappearCallback();
    EXPECT_TRUE(disappear != nullptr);

    auto linking = PreviewMenuController::GetLinkingCallback("com.example.app");
    EXPECT_TRUE(linking != nullptr);
    linking();

    // UpdateLinkNodeProperty with DATE_TIME and other types
    auto textLayoutProperty = AceType::MakeRefPtr<TextLayoutProperty>();
    PreviewMenuController::UpdateLinkNodeProperty(textLayoutProperty, TextDataDetectType::DATE_TIME);
    PreviewMenuController::UpdateLinkNodeProperty(textLayoutProperty, TextDataDetectType::URL);
}
} // namespace OHOS::Ace::NG