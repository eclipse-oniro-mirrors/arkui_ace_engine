/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
#include "test/mock/frameworks/core/common/mock_udmf.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_theme.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_model_ng.h"
#include "core/components_ng/pattern/text_field/text_keyboard_common_type.h"
#include "core/common/text_field_manager_ng.h"
#include "core/common/ime/input_method_manager.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {
namespace {
int32_t testOnReadyEvent = 0;
int32_t testAboutToIMEInput = 0;
int32_t testOnIMEInputComplete = 0;
int32_t testAboutToDelete = 0;
int32_t testOnDeleteComplete = 0;
constexpr int32_t PERFORM_ACTION = 1;
} // namespace

class RichEditorKeyboardTestNg : public RichEditorCommonTestNg {
public:
    void SetUp() override;
    void TearDown() override;
    static void TearDownTestSuite();
};

void RichEditorKeyboardTestNg::SetUp()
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
    richEditorPattern->GetRichEditorController()->SetPattern(AceType::WeakClaim(AceType::RawPtr(richEditorPattern)));
    richEditorPattern->CreateNodePaintMethod();
    richEditorNode_->GetGeometryNode()->SetContentSize({});
}

void RichEditorKeyboardTestNg::TearDown()
{
    richEditorNode_ = nullptr;
    testOnReadyEvent = 0;
    testAboutToIMEInput = 0;
    testOnIMEInputComplete = 0;
    testAboutToDelete = 0;
    testOnDeleteComplete = 0;
    MockParagraph::TearDown();
}

void RichEditorKeyboardTestNg::TearDownTestSuite()
{
    TestNG::TearDownTestSuite();
}
 
/**
 * @tc.name: NeedSoftKeyboard001
 * @tc.desc: test NeedSoftKeyboard
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, NeedSoftKeyboard001, TestSize.Level0)
{
    /**
     * @tc.step: step1. Get frameNode and pattern.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    /**
     * @tc.steps: step2. Test whether rich editor need soft keyboard.
     */
    EXPECT_TRUE(richEditorPattern->NeedSoftKeyboard());
}

/**
 * @tc.name: RequestKeyboardCloseWhenNotNeeded001
 * @tc.desc: test RequestKeyboard returns false when NeedSoftKeyboard returns false
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RequestKeyboardCloseWhenNotNeeded001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Get frameNode and pattern.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    /**
     * @tc.steps: step2. Set onNeedSoftkeyboardCallback_ to return false so NeedSoftKeyboard() returns false.
     */
    richEditorPattern->onNeedSoftkeyboardCallback_ = []() { return false; };
    EXPECT_FALSE(richEditorPattern->NeedSoftKeyboard());

    /**
     * @tc.steps: step3. Call RequestKeyboard. Verify it returns false
     *               and CloseKeyboardInProcess is called.
     */
    InputMethodManager::GetInstance()->lastKeep_ = false;
    auto result = richEditorPattern->RequestKeyboard(true, true, true);
    EXPECT_FALSE(result);
    EXPECT_TRUE(InputMethodManager::GetInstance()->lastKeep_);

    /**
     * @tc.steps: step4. Restore callback. Verify NeedSoftKeyboard returns true
     *               and CloseKeyboardInProcess is not called.
     */
    richEditorPattern->onNeedSoftkeyboardCallback_ = nullptr;
    EXPECT_TRUE(richEditorPattern->NeedSoftKeyboard());
    InputMethodManager::GetInstance()->lastKeep_ = false;
    richEditorPattern->RequestKeyboard(true, true, true);
    EXPECT_FALSE(InputMethodManager::GetInstance()->lastKeep_);
}

/**
 * @tc.name: VirtualKeyboardAreaChanged001
 * @tc.desc: test OnVirtualKeyboardAreaChanged
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, VirtualKeyboardAreaChanged001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. init and call function.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->CreateNodePaintMethod();
    EXPECT_EQ(richEditorPattern->contentMod_, nullptr);
    EXPECT_NE(richEditorPattern->overlayMod_, nullptr);
    float height = 0.0f;
    auto x = richEditorPattern->CalcCursorOffsetByPosition(richEditorPattern->textSelector_.GetStart(), height).GetX();
    richEditorPattern->OnVirtualKeyboardAreaChanged();
    EXPECT_EQ(richEditorPattern->textSelector_.selectionBaseOffset.GetX(), x);
}

/**
 * @tc.name: VirtualKeyboardAreaChanged002
 * @tc.desc: test OnVirtualKeyboardAreaChanged
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, VirtualKeyboardAreaChanged002, TestSize.Level0)
{
    /**
     * @tc.steps: step1. init and call function.
    */
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->CreateNodePaintMethod();
    EXPECT_EQ(richEditorPattern->contentMod_, nullptr);
    EXPECT_NE(richEditorPattern->overlayMod_, nullptr);

    richEditorPattern->OnModifyDone();
    richEditorPattern->textSelector_.Update(0, 1);
    richEditorPattern->CalculateHandleOffsetAndShowOverlay();
    richEditorPattern->ShowSelectOverlay(
        richEditorPattern->textSelector_.firstHandle, richEditorPattern->textSelector_.secondHandle, false);
    richEditorPattern->OnVirtualKeyboardAreaChanged();
    EXPECT_TRUE(richEditorPattern->SelectOverlayIsOn());
}

/**
 * @tc.name: KeyboardAppearance001
 * @tc.desc: test KeyboardAppearance
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, KeyboardAppearance001, TestSize.Level0)
{
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();
    richEditorModel.SetKeyboardAppearance(KeyboardAppearance::IMMERSIVE);

    auto richEditorNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    ASSERT_EQ(richEditorPattern->GetKeyboardAppearance(), KeyboardAppearance::IMMERSIVE);
}

/**
 * @tc.name: RichEditorPatternTestRequestKeyboard001
 * @tc.desc: test RequestKeyboard
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RichEditorPatternTestRequestKeyboard001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto textFieldManager = AceType::MakeRefPtr<TextFieldManagerNG>();
    MockPipelineContext::GetCurrent()->SetTextFieldManager(textFieldManager);
    auto func = []() {
        RowModelNG rowModel;
        rowModel.Create(std::nullopt, nullptr, "");
    };

    auto customKeyboardBuilder = richEditorPattern->customKeyboardBuilder_;
    richEditorPattern->customKeyboardBuilder_ = func;
    ASSERT_EQ(richEditorPattern->RequestKeyboard(true, true, true), true);
    richEditorPattern->customKeyboardBuilder_ = customKeyboardBuilder;
}

/**
 * @tc.name: RichEditorPatternTestCloseCustomKeyboard001
 * @tc.desc: test CloseCustomKeyboard
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RichEditorPatternTestCloseCustomKeyboard001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->CloseCustomKeyboard();

    auto textFieldManager = AceType::MakeRefPtr<TextFieldManagerNG>();
    MockPipelineContext::GetCurrent()->SetTextFieldManager(textFieldManager);
    auto func = []() {
        RowModelNG rowModel;
        rowModel.Create(std::nullopt, nullptr, "");
    };
    auto oldFunc = richEditorPattern->customKeyboardBuilder_;

    richEditorPattern->customKeyboardBuilder_ = func;

    EXPECT_EQ(richEditorPattern->isCustomKeyboardAttached_, false);
    EXPECT_EQ(richEditorPattern->RequestCustomKeyboard(), true);
    EXPECT_EQ(richEditorPattern->RequestCustomKeyboard(), true);
    EXPECT_EQ(richEditorPattern->isCustomKeyboardAttached_, true);
    EXPECT_NE(richEditorPattern->keyboardOverlay_, nullptr);
    ASSERT_EQ(richEditorPattern->CloseCustomKeyboard(), true);

    richEditorPattern->customKeyboardBuilder_ = oldFunc;
}

/**
 * @tc.name: RequestCustomKeyboard
 * @tc.desc: test RequestCustomKeyboard
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RequestCustomKeyboard, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto textFieldManager = AceType::MakeRefPtr<TextFieldManagerNG>();
    MockPipelineContext::GetCurrent()->SetTextFieldManager(textFieldManager);
    int32_t apiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY));

    richEditorPattern->SetCustomKeyboardOption(true);
    auto func = []() {
        RowModelNG rowModel;
        rowModel.Create(std::nullopt, nullptr, "");
    };
    richEditorPattern->customKeyboardBuilder_ = func;

    EXPECT_EQ(richEditorPattern->isCustomKeyboardAttached_, false);
    EXPECT_EQ(richEditorPattern->RequestCustomKeyboard(), true);
    EXPECT_EQ(textFieldManager->UsingCustomKeyboardAvoid(), true);
    EXPECT_EQ(richEditorPattern->isCustomKeyboardAttached_, true);

    richEditorPattern->SetCustomKeyboardOption(false);
    EXPECT_EQ(richEditorPattern->CloseCustomKeyboard(), true);
    EXPECT_EQ(textFieldManager->UsingCustomKeyboardAvoid(), false);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(apiVersion);
}

/**
 * @tc.name: RequestCustomKeyboardBuilder
 * @tc.desc: test RequestCustomKeyboardBuilder
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RequestCustomKeyboardBuilder, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    auto oldFunc = richEditorPattern->customKeyboardBuilder_;
    auto func = []() {};

    /**
     * @tc.steps: step1. test empty func
     */
    richEditorPattern->customKeyboardBuilder_ = func;
    richEditorPattern->RequestCustomKeyboardBuilder();

    /**
     * @tc.steps: step2. test KeyboardBuilder
     */
    richEditorPattern->customKeyboardBuilder_ = oldFunc;
    richEditorPattern->RequestCustomKeyboardBuilder();
}

/**
 * @tc.name: ResetCustomKeyboardAfterBuildFailure001
 * @tc.desc: Clearing a custom keyboard that failed to build requests the system keyboard.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, ResetCustomKeyboardAfterBuildFailure001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    MockPipelineContext::GetCurrent()->SetTextFieldManager(AceType::MakeRefPtr<TextFieldManagerNG>());

    bool builderCalled = false;
    richEditorPattern->SetCustomKeyboard([&builderCalled]() { builderCalled = true; });
    EXPECT_FALSE(richEditorPattern->RequestKeyboard(false, true, true));
    EXPECT_TRUE(builderCalled);
    EXPECT_FALSE(richEditorPattern->IsCustomKeyboardAttached());

    int32_t requestCount = 0;
    richEditorPattern->SetOnNeedSoftKeyboard([&]() {
        EXPECT_FALSE(richEditorPattern->customKeyboardBuilder_);
        ++requestCount;
        return false; // Stop before calling the system IME.
    });
    richEditorPattern->SetCustomKeyboard(nullptr);
    richEditorPattern->ResetOnNeedSoftKeyboard();
    EXPECT_EQ(requestCount, 1);
}

/**
 * @tc.name: ResetCustomKeyboardAfterBlur001
 * @tc.desc: Clearing a custom keyboard after blur does not request the system keyboard.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, ResetCustomKeyboardAfterBlur001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    MockPipelineContext::GetCurrent()->SetTextFieldManager(AceType::MakeRefPtr<TextFieldManagerNG>());

    richEditorPattern->SetCustomKeyboard([]() {});
    EXPECT_FALSE(richEditorPattern->RequestKeyboard(false, true, true));
    richEditorPattern->HandleBlurEvent();

    int32_t requestCount = 0;
    richEditorPattern->SetOnNeedSoftKeyboard([&]() {
        ++requestCount;
        return false;
    });
    richEditorPattern->SetCustomKeyboard(nullptr);
    richEditorPattern->ResetOnNeedSoftKeyboard();
    EXPECT_EQ(requestCount, 0);
}

/**
 * @tc.name: RequestKeyboard001
 * @tc.desc: test RequestKeyboard
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RequestKeyboard001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    bool res = richEditorPattern->RequestKeyboard(true, true, true);

    res = richEditorPattern->RequestKeyboard(true, true, false);

    richEditorPattern->customKeyboardBuilder_ = []() {};
    res = richEditorPattern->RequestKeyboard(true, true, true);

    richEditorPattern->customKeyboardBuilder_ = []() {};
    res = richEditorPattern->RequestKeyboard(true, true, false);
    ASSERT_NE(res, true);
}

/**
 * @tc.name: CloseKeyboard001
 * @tc.desc: test CloseKeyboard
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, CloseKeyboard001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    richEditorPattern->CloseKeyboard(false);
    EXPECT_EQ(richEditorPattern->HasConnection(), false);
}

/**
 * @tc.name: RequestKeyboardToEdit001
 * @tc.desc: test RequestKeyboardToEdit
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RequestKeyboardToEdit001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->previewLongPress_ = true;
    auto focusHub = richEditorNode_->GetOrCreateFocusHub();
    ASSERT_NE(focusHub, nullptr);
    focusHub->RequestFocusImmediately();
    richEditorPattern->isEditing_ = false;
    richEditorPattern->RequestKeyboardToEdit();
    EXPECT_FALSE(richEditorPattern->previewLongPress_);
}

/**
 * @tc.name: RequestKeyboardToEdit002
 * @tc.desc: test RequestKeyboardToEdit
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RequestKeyboardToEdit002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->RequestKeyboardToEdit();
}

/**
 * @tc.name: ResetKeyboardIfNeed001
 * @tc.desc: test ResetKeyboardIfNeed
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, ResetKeyboardIfNeed001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->CreateNodePaintMethod();
    EXPECT_EQ(richEditorPattern->contentMod_, nullptr);
    EXPECT_NE(richEditorPattern->overlayMod_, nullptr);
    auto focusHub = richEditorPattern->GetFocusHub();
    EXPECT_NE(focusHub, nullptr);

    focusHub->currentFocus_ = true;
    richEditorPattern->action_ = TextInputAction::UNSPECIFIED;
    richEditorPattern->CheckIfNeedToResetKeyboard();
    EXPECT_NE(richEditorPattern->action_, TextInputAction::UNSPECIFIED);
}

/**
 * @tc.name: ResetKeyboardIfNeed002
 * @tc.desc: test ResetKeyboardIfNeed
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, ResetKeyboardIfNeed002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->CreateNodePaintMethod();
    EXPECT_EQ(richEditorPattern->contentMod_, nullptr);
    EXPECT_NE(richEditorPattern->overlayMod_, nullptr);
    auto focusHub = richEditorPattern->GetFocusHub();
    EXPECT_NE(focusHub, nullptr);

    richEditorPattern->imeShown_ = false;
    richEditorPattern->isCustomKeyboardAttached_ = true;
    focusHub->currentFocus_ = false;
    richEditorPattern->action_ = TextInputAction::SEARCH;
    richEditorPattern->CheckIfNeedToResetKeyboard();
    EXPECT_NE(richEditorPattern->action_, TextInputAction::SEARCH);
}

/**
 * @tc.name: ResetKeyboardIfNeed003
 * @tc.desc: test ResetKeyboardIfNeed
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, ResetKeyboardIfNeed003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->CreateNodePaintMethod();
    EXPECT_EQ(richEditorPattern->contentMod_, nullptr);
    EXPECT_NE(richEditorPattern->overlayMod_, nullptr);
    auto focusHub = richEditorPattern->GetFocusHub();
    EXPECT_NE(focusHub, nullptr);

    richEditorPattern->imeShown_ = false;
    richEditorPattern->isCustomKeyboardAttached_ = false;
    focusHub->currentFocus_ = true;
    richEditorPattern->action_ = TextInputAction::SEARCH;
    richEditorPattern->CheckIfNeedToResetKeyboard();
    EXPECT_NE(richEditorPattern->action_, TextInputAction::SEARCH);
}

/**
 * @tc.name: ResetKeyboardIfNeed004
 * @tc.desc: test ResetKeyboardIfNeed
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, ResetKeyboardIfNeed004, TestSize.Level0)
{
    /**
     * @tc.steps: step1. init and call function.
    */
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->CreateNodePaintMethod();
    EXPECT_EQ(richEditorPattern->contentMod_, nullptr);
    EXPECT_NE(richEditorPattern->overlayMod_, nullptr);
    auto focusHub = richEditorPattern->GetFocusHub();
    EXPECT_NE(focusHub, nullptr);

    richEditorPattern->imeShown_ = true;
    richEditorPattern->isCustomKeyboardAttached_ = true;
    focusHub->currentFocus_ = true;
    richEditorPattern->action_ = TextInputAction::SEARCH;
    richEditorPattern->CheckIfNeedToResetKeyboard();
    EXPECT_NE(richEditorPattern->action_, TextInputAction::SEARCH);
}

/**
 * @tc.name: PerformAction001
 * @tc.desc: test PerformAction
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, PerformAction001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto richEditorController = richEditorPattern->GetRichEditorController();
    ASSERT_NE(richEditorController, nullptr);
    auto eventHub = richEditorPattern->GetEventHub<RichEditorEventHub>();
    ASSERT_NE(eventHub, nullptr);
    TextSpanOptions options2;
    options2.value = INIT_VALUE_1;
    richEditorController->AddTextSpan(options2);
    int count = 0;
    TextFieldCommonEvent event2;
    auto callback = [&count, &event2](int32_t key, NG::TextFieldCommonEvent& event) {
        event2 = event;
        if (count > 0) {
            event.SetKeepEditable(true);
        }
        count = count + 1;
    };
    eventHub->SetOnSubmit(std::move(callback));
    TextInputAction action2 = TextInputAction::SEARCH;
    bool forceCloseKeyboard = false;
    richEditorPattern->PerformAction(action2, forceCloseKeyboard);
    EXPECT_EQ(count, PERFORM_ACTION);
}

/**
 * @tc.name: GetCrossOverHeight001
 * @tc.desc: test GetCrossOverHeight
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetCrossOverHeight001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->status_ = Status::DRAGGING;
    richEditorPattern->CreateHandles();
    richEditorPattern->contentChange_ = true;
    richEditorPattern->keyboardAvoidance_ = true;
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
}

/**
 * @tc.name: GetCrossOverHeight002
 * @tc.desc: test GetCrossOverHeight
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetCrossOverHeight002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->status_ = Status::DRAGGING;
    richEditorPattern->CreateHandles();
    richEditorPattern->contentChange_ = true;
    richEditorPattern->keyboardAvoidance_ = true;
    auto pipeline = PipelineContext::GetCurrentContext();
    pipeline->rootHeight_ = 80.0;
    SafeAreaInsets::Inset insetBottom;
    insetBottom.start = 70;
    insetBottom.end = 80;
    pipeline->GetSafeAreaManager()->keyboardInset_ = SafeAreaInsets::Inset(insetBottom);
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
}

/**
 * @tc.name: GetCrossOverHeight003
 * @tc.desc: test GetCrossOverHeight
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetCrossOverHeight003, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->status_ = Status::DRAGGING;
    richEditorPattern->CreateHandles();
    richEditorPattern->contentChange_ = true;
    richEditorPattern->keyboardAvoidance_ = true;
    auto pipeline = PipelineContext::GetCurrentContext();
    pipeline->rootHeight_ = 80.0;
    SafeAreaInsets::Inset insetBottom;
    insetBottom.start = 1;
    insetBottom.end = 86;
    pipeline->GetSafeAreaManager()->keyboardInset_ = SafeAreaInsets::Inset(insetBottom);
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 5.0f);
}

/**
 * @tc.name: GetCrossOverHeight004
 * @tc.desc: test GetCrossOverHeight
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetCrossOverHeight004, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->status_ = Status::DRAGGING;
    richEditorPattern->CreateHandles();
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    richEditorPattern->contentChange_ = true;
    richEditorPattern->keyboardAvoidance_ = true;
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
    richEditorPattern->contentChange_ = false;
    richEditorPattern->keyboardAvoidance_ = true;
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
    richEditorPattern->contentChange_ = false;
    richEditorPattern->keyboardAvoidance_ = false;
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
    richEditorPattern->contentChange_ = true;
    richEditorPattern->keyboardAvoidance_ = false;
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: GetCrossOverHeight005
 * @tc.desc: test GetCrossOverHeight
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetCrossOverHeight005, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->status_ = Status::DRAGGING;
    richEditorPattern->CreateHandles();
    int32_t backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_FOURTEEN));
    richEditorPattern->contentChange_ = true;
    richEditorPattern->keyboardAvoidance_ = true;
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
    richEditorPattern->contentChange_ = false;
    richEditorPattern->keyboardAvoidance_ = true;
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
    richEditorPattern->contentChange_ = false;
    richEditorPattern->keyboardAvoidance_ = false;
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
    richEditorPattern->contentChange_ = true;
    richEditorPattern->keyboardAvoidance_ = false;
    EXPECT_EQ(richEditorPattern->GetCrossOverHeight(), 0.0f);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

/**
 * @tc.name: HandlePointWithTransform001
 * @tc.desc: test HandlePointWithTransform
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, HandlePointWithTransform001, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorNode_->tag_ = V2::WINDOW_SCENE_ETS_TAG;
    OffsetF point(0, 0);
    richEditorPattern->HandlePointWithTransform(point);
    EXPECT_EQ(point.GetX(), 0);
    EXPECT_EQ(point.GetY(), 0);
}

/**
 * @tc.name: HandlePointWithTransform002
 * @tc.desc: test HandlePointWithTransform
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, HandlePointWithTransform002, TestSize.Level0)
{
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorNode_->tag_ = V2::SCREEN_ETS_TAG;
    OffsetF point(0, 0);
    richEditorPattern->HandlePointWithTransform(point);
    EXPECT_EQ(point.GetX(), 0);
    EXPECT_EQ(point.GetY(), 0);
}

/**
 * @tc.name: KeyboardAvoidance001
 * @tc.desc: test for keyboardAvoidance
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, KeyboardAvoidance001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. setCustomKeyboard
     */
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();
    auto host = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(host, nullptr);
    auto richEditorPattern = host->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->isEditing_ = true;

    auto func = []() {};
    richEditorModel.SetCustomKeyboard(func, true);
    EXPECT_TRUE(richEditorPattern->keyboardAvoidance_);

    /**
     * @tc.steps: step2. check keyboardAvoidance
     */
    auto pipeline = PipelineContext::GetCurrentContext();
    ASSERT_NE(pipeline, nullptr);
    auto overlayManager = pipeline->GetOverlayManager();
    ASSERT_NE(overlayManager, nullptr);
    EXPECT_TRUE(overlayManager->keyboardAvoidance_);
}

/**
 * @tc.name: SupportAvoidanceTest
 * @tc.desc: test whether the custom keyboard supports the collision avoidance function
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, SupportAvoidanceTest, TestSize.Level0)
{
    auto pipeline = PipelineContext::GetCurrentContext();
    auto overlayManager = pipeline->GetOverlayManager();
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    auto supportAvoidance = true;
    richEditorPattern->SetCustomKeyboardOption(supportAvoidance);
    auto support = richEditorPattern->keyboardAvoidance_;
    overlayManager->SetCustomKeyboardOption(support);
    EXPECT_TRUE(richEditorPattern->keyboardAvoidance_);
    supportAvoidance = false;
    richEditorPattern->SetCustomKeyboardOption(supportAvoidance);
    overlayManager->SetCustomKeyboardOption(support);
    EXPECT_FALSE(richEditorPattern->keyboardAvoidance_);
}

/**
 * @tc.name: RichEditorSetCustomKeyboardNode001
 * @tc.desc: test RichEditorSetCustomKeyboardNode
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RichEditorSetCustomKeyboardNode001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. init and call function.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    auto pipeline = richEditorPattern->GetContext();
    ASSERT_NE(pipeline, nullptr);
    auto textFieldManager = AceType::MakeRefPtr<TextFieldManagerNG>();
    pipeline->SetTextFieldManager(textFieldManager);

    /**
     * @tc.steps: step2. init UINode and SetCustomKeyboardNodeId.
     */
    RefPtr<UINode> customNode;
}

/**
 * @tc.name: RichEditorGetCrossOverHeight001
 * @tc.desc: test RichEditorGetCrossOverHeight
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, RichEditorGetCrossOverHeight001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. init and call function.
    */
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);
    richEditorPattern->CreateNodePaintMethod();
    EXPECT_EQ(richEditorPattern->contentMod_, nullptr);
    EXPECT_NE(richEditorPattern->overlayMod_, nullptr);

    richEditorPattern->keyboardAvoidance_ = true;
    richEditorPattern->contentChange_ = true;
    auto ret = richEditorPattern->GetCrossOverHeight();
    EXPECT_EQ(ret, 0);
}

/**
 * @tc.name: SetRequestKeyboardOnFocus001
 * @tc.desc: test RichEditorGetCrossOverHeight
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, SetRequestKeyboardOnFocus001, TestSize.Level0)
{
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();

    auto richEditorNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    richEditorModel.SetRequestKeyboardOnFocus(true);
    EXPECT_TRUE(richEditorPattern->needToRequestKeyboardOnFocus_);

    richEditorModel.SetRequestKeyboardOnFocus(false);
    EXPECT_FALSE(richEditorPattern->needToRequestKeyboardOnFocus_);
}

/**
 * @tc.name: SetRequestKeyboardOnFocus002
 * @tc.desc: test RichEditorGetCrossOverHeight
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, SetRequestKeyboardOnFocus002, TestSize.Level0)
{
    RichEditorModelNG richEditorModel;
    richEditorModel.Create();

    auto richEditorNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(richEditorNode, nullptr);
    auto richEditorPattern = richEditorNode->GetPattern<RichEditorPattern>();
    ASSERT_NE(richEditorPattern, nullptr);

    richEditorModel.SetRequestKeyboardOnFocus(richEditorNode, true);
    EXPECT_TRUE(richEditorPattern->needToRequestKeyboardOnFocus_);

    richEditorModel.SetRequestKeyboardOnFocus(richEditorNode, false);
    EXPECT_FALSE(richEditorPattern->needToRequestKeyboardOnFocus_);
}

/**
 * @tc.name: KeyboardAppearance002
 * @tc.desc: Test SetKeyboardAppearance / GetKeyboardAppearance.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, KeyboardAppearance002, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetKeyboardAppearance(KeyboardAppearance::LIGHT_IMMERSIVE);
    EXPECT_EQ(pattern->GetKeyboardAppearance(), KeyboardAppearance::LIGHT_IMMERSIVE);
    KeyboardAppearanceConfig config;
    config.gradientMode = KeyboardGradientMode::LINEAR_GRADIENT;
    config.fluidLightMode = KeyboardFluidLightMode::BACKGROUND_FLUID_LIGHT;
    pattern->SetKeyboardAppearanceConfig(config);
    EXPECT_EQ(pattern->imeGradientMode_, KeyboardGradientMode::LINEAR_GRADIENT);
}

/**
 * @tc.name: StopBackPress001
 * @tc.desc: Test SetStopBackPress / IsStopBackPress.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, StopBackPress001, TestSize.Level0)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetStopBackPress(true);
    EXPECT_TRUE(pattern->IsStopBackPress());
    pattern->SetStopBackPress(false);
    EXPECT_FALSE(pattern->IsStopBackPress());
}

/**
 * @tc.name: GetAutoFillKeyboardType001
 * @tc.desc: Test that an explicit keyboard_ (single-line mode) takes priority
 *           over the contentType/inputType-derived AutoFill keyboard mapping.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Get the rich editor pattern.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
 
    /**
     * @tc.steps: step2. Force single-line mode and set an explicit keyboard_.
     *            Also set a contentType that would otherwise resolve to
     *            VISIBLE_PASSWORD, to prove the explicit keyboard wins.
     */
    pattern->isSingleLineMode_ = true;
    pattern->keyboard_ = TextInputType::NUMBER;
    RichEditorModelNG::SetContentType(AceType::RawPtr(richEditorNode_), TextContentType::VISIBLE_PASSWORD);
 
    /**
     * @tc.expected: GetAutoFillKeyboardType returns NUMBER (the explicit type),
     *               not VISIBLE_PASSWORD (the contentType-derived type).
     */
    EXPECT_EQ(pattern->GetAutoFillKeyboardType(), TextInputType::NUMBER);
 
    /**
     * @tc.steps: step3. Cleanup: restore defaults so subsequent tests are isolated.
     */
    pattern->keyboard_ = TextInputType::UNSPECIFIED;
    pattern->isSingleLineMode_ = false;
    RichEditorModelNG::ResetContentType(AceType::RawPtr(richEditorNode_));
}
 
/**
 * @tc.name: GetAutoFillKeyboardType002
 * @tc.desc: Test multi-line default mode with no contentType/inputType returns
 *           UNSPECIFIED (no AutoFill type resolves, map lookup misses).
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType002, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Get the rich editor pattern in default (multi-line) mode.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSingleLineMode_ = false;
    pattern->keyboard_ = TextInputType::UNSPECIFIED;
 
    /**
     * @tc.steps: step2. Ensure no contentType/inputType is set (defaults).
     */
    RichEditorModelNG::ResetContentType(AceType::RawPtr(richEditorNode_));
    RichEditorModelNG::ResetInputType(AceType::RawPtr(richEditorNode_));
 
    /**
     * @tc.expected: GetAutoFillKeyboardType returns UNSPECIFIED.
     */
    EXPECT_EQ(pattern->GetAutoFillKeyboardType(), TextInputType::UNSPECIFIED);
}
 
/**
 * @tc.name: GetAutoFillKeyboardType003
 * @tc.desc: Test multi-line mode with contentType=VISIBLE_PASSWORD resolves to
 *           ACE_PASSWORD -> VISIBLE_PASSWORD (secure keyboard for IME).
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType003, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Get the rich editor pattern in multi-line mode.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSingleLineMode_ = false;
    pattern->keyboard_ = TextInputType::UNSPECIFIED;
 
    /**
     * @tc.steps: step2. Set contentType to VISIBLE_PASSWORD (maps to ACE_PASSWORD).
     */
    RichEditorModelNG::SetContentType(AceType::RawPtr(richEditorNode_), TextContentType::VISIBLE_PASSWORD);
 
    /**
     * @tc.expected: GetAutoFillKeyboardType returns VISIBLE_PASSWORD.
     */
    EXPECT_EQ(pattern->GetAutoFillKeyboardType(), TextInputType::VISIBLE_PASSWORD);
 
    /**
     * @tc.steps: step3. Cleanup.
     */
    RichEditorModelNG::ResetContentType(AceType::RawPtr(richEditorNode_));
}
 
/**
 * @tc.name: GetAutoFillKeyboardType004
 * @tc.desc: Test multi-line mode with contentType=EMAIL_ADDRESS resolves to
 *           ACE_EMAIL_ADDRESS -> EMAIL_ADDRESS (email keyboard for IME).
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType004, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Get the rich editor pattern in multi-line mode.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSingleLineMode_ = false;
    pattern->keyboard_ = TextInputType::UNSPECIFIED;
 
    /**
     * @tc.steps: step2. Set contentType to EMAIL_ADDRESS (maps to ACE_EMAIL_ADDRESS).
     */
    RichEditorModelNG::SetContentType(AceType::RawPtr(richEditorNode_), TextContentType::EMAIL_ADDRESS);
 
    /**
     * @tc.expected: GetAutoFillKeyboardType returns EMAIL_ADDRESS.
     */
    EXPECT_EQ(pattern->GetAutoFillKeyboardType(), TextInputType::EMAIL_ADDRESS);
 
    /**
     * @tc.steps: step3. Cleanup.
     */
    RichEditorModelNG::ResetContentType(AceType::RawPtr(richEditorNode_));
}
 
/**
 * @tc.name: GetAutoFillKeyboardType005
 * @tc.desc: Test multi-line mode with inputType=NUMBER_PASSWORD resolves via
 *           ConvertToAceAutoFillType to ACE_PASSWORD -> VISIBLE_PASSWORD.
 *           Note: PHONE inputType does NOT map to any AceAutoFillType
 *           (ConvertToAceAutoFillType only maps VISIBLE_PASSWORD/USER_NAME/
 *           NEW_PASSWORD/NUMBER_PASSWORD), so NUMBER_PASSWORD is used here to
 *           exercise the inputType-driven resolution path.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType005, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Get the rich editor pattern in multi-line mode.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSingleLineMode_ = false;
 
    /**
     * @tc.steps: step2. Set inputType to NUMBER_PASSWORD (maps to ACE_PASSWORD).
     *            SetInputType also updates keyboard_ via UpdateKeyboardType, so
     *            GetKeyboard() would return NUMBER in single-line mode; in
     *            multi-line mode GetKeyboard() returns UNSPECIFIED, leaving the
     *            AutoFill path active.
     */
    RichEditorModelNG::SetInputType(AceType::RawPtr(richEditorNode_), TextInputType::NUMBER_PASSWORD);
 
    /**
     * @tc.expected: GetAutoFillKeyboardType returns VISIBLE_PASSWORD
     *               (ACE_PASSWORD -> VISIBLE_PASSWORD via the shared map).
     */
    EXPECT_EQ(pattern->GetAutoFillKeyboardType(), TextInputType::VISIBLE_PASSWORD);
 
    /**
     * @tc.steps: step3. Cleanup.
     */
    RichEditorModelNG::ResetInputType(AceType::RawPtr(richEditorNode_));
}
 
/**
 * @tc.name: GetAutoFillKeyboardType006
 * @tc.desc: Test multi-line mode with contentType=UNSPECIFIED resolves to
 *           ACE_UNSPECIFIED, which is absent from the keyboard map, so
 *           GetAutoFillKeyboardType returns UNSPECIFIED.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType006, TestSize.Level0)
{
    /**
     * @tc.steps: step1. Get the rich editor pattern in multi-line mode.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSingleLineMode_ = false;
    pattern->keyboard_ = TextInputType::UNSPECIFIED;
 
    /**
     * @tc.steps: step2. Set contentType to UNSPECIFIED (maps to ACE_UNSPECIFIED,
     *            which is intentionally absent from the keyboard map).
     */
    RichEditorModelNG::SetContentType(AceType::RawPtr(richEditorNode_), TextContentType::UNSPECIFIED);
 
    /**
     * @tc.expected: GetAutoFillKeyboardType returns UNSPECIFIED.
     */
    EXPECT_EQ(pattern->GetAutoFillKeyboardType(), TextInputType::UNSPECIFIED);
 
    /**
     * @tc.steps: step3. Cleanup.
     */
    RichEditorModelNG::ResetContentType(AceType::RawPtr(richEditorNode_));
}
 
/**
 * @tc.name: GetAutoFillKeyboardType007
 * @tc.desc: Test that GetMiscTextConfig propagates the contentType-derived
 *           keyboard type into inputAttribute.inputPattern so the IME receives
 *           the secure keyboard for a password contentType.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType007, TestSize.Level0)
{
#if defined(ENABLE_STANDARD_INPUT)
    /**
     * @tc.steps: step1. Get the rich editor pattern in multi-line mode.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSingleLineMode_ = false;
    pattern->keyboard_ = TextInputType::UNSPECIFIED;
 
    /**
     * @tc.steps: step2. Set contentType to VISIBLE_PASSWORD (maps to ACE_PASSWORD
     *            -> VISIBLE_PASSWORD).
     */
    RichEditorModelNG::SetContentType(AceType::RawPtr(richEditorNode_), TextContentType::VISIBLE_PASSWORD);
 
    /**
     * @tc.steps: step3. Build the MiscServices::TextConfig and inspect the
     *            inputPattern field.
     */
    auto miscTextConfig = pattern->GetMiscTextConfig();
    ASSERT_TRUE(miscTextConfig.has_value());
    auto textConfig = miscTextConfig.value();
 
    /**
     * @tc.expected: inputPattern equals (int32_t)VISIBLE_PASSWORD, proving the
     *               contentType-driven keyboard type reaches the IME.
     */
    EXPECT_EQ(textConfig.inputAttribute.inputPattern, static_cast<int32_t>(TextInputType::VISIBLE_PASSWORD));
 
    /**
     * @tc.steps: step4. Cleanup.
     */
    RichEditorModelNG::ResetContentType(AceType::RawPtr(richEditorNode_));
#else
    GTEST_SKIP() << "ENABLE_STANDARD_INPUT not defined, GetMiscTextConfig e2e verification skipped";
#endif
}
 
/**
 * @tc.name: GetAutoFillKeyboardType008
 * @tc.desc: Test that GetMiscTextConfig propagates the explicit keyboard_
 *           (single-line mode, GetKeyboard() != UNSPECIFIED) into
 *           inputAttribute.inputPattern so the IME receives the explicit type.
 *           Covers GetAutoFillKeyboardType branch A (current != UNSPECIFIED)
 *           at the GetMiscTextConfig exit point.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType008, TestSize.Level0)
{
#if defined(ENABLE_STANDARD_INPUT)
    /**
     * @tc.steps: step1. Get the rich editor pattern and force single-line mode
     *            with an explicit keyboard_.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSingleLineMode_ = true;
    pattern->keyboard_ = TextInputType::NUMBER;
    RichEditorModelNG::ResetContentType(AceType::RawPtr(richEditorNode_));
 
    /**
     * @tc.steps: step2. Build the MiscServices::TextConfig and inspect the
     *            inputPattern field.
     */
    auto miscTextConfig = pattern->GetMiscTextConfig();
    ASSERT_TRUE(miscTextConfig.has_value());
    auto textConfig = miscTextConfig.value();
 
    /**
     * @tc.expected: inputPattern equals (int32_t)NUMBER, proving the explicit
     *               keyboard_ (branch A) reaches the IME via GetMiscTextConfig.
     */
    EXPECT_EQ(textConfig.inputAttribute.inputPattern, static_cast<int32_t>(TextInputType::NUMBER));
 
    /**
     * @tc.steps: step3. Cleanup.
     */
    pattern->keyboard_ = TextInputType::UNSPECIFIED;
    pattern->isSingleLineMode_ = false;
#else
    GTEST_SKIP() << "ENABLE_STANDARD_INPUT not defined, GetMiscTextConfig e2e verification skipped";
#endif
}
 
/**
 * @tc.name: GetAutoFillKeyboardType009
 * @tc.desc: Test that GetMiscTextConfig propagates the inputType-derived
 *           keyboard type (NUMBER_PASSWORD -> ACE_PASSWORD -> VISIBLE_PASSWORD)
 *           into inputAttribute.inputPattern when no contentType and no explicit
 *           keyboard_ are set. Covers GetAutoFillKeyboardType branch B
 *           (map hit via inputType) at the GetMiscTextConfig exit point.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType009, TestSize.Level0)
{
#if defined(ENABLE_STANDARD_INPUT)
    /**
     * @tc.steps: step1. Get the rich editor pattern in multi-line mode.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSingleLineMode_ = false;
    pattern->keyboard_ = TextInputType::UNSPECIFIED;
    RichEditorModelNG::ResetContentType(AceType::RawPtr(richEditorNode_));
 
    /**
     * @tc.steps: step2. Set inputType to NUMBER_PASSWORD (maps to ACE_PASSWORD
     *            -> VISIBLE_PASSWORD via the shared keyboard map).
     */
    RichEditorModelNG::SetInputType(AceType::RawPtr(richEditorNode_), TextInputType::NUMBER_PASSWORD);
 
    /**
     * @tc.steps: step3. Build the MiscServices::TextConfig and inspect the
     *            inputPattern field.
     */
    auto miscTextConfig = pattern->GetMiscTextConfig();
    ASSERT_TRUE(miscTextConfig.has_value());
    auto textConfig = miscTextConfig.value();
 
    /**
     * @tc.expected: inputPattern equals (int32_t)VISIBLE_PASSWORD, proving the
     *               inputType-driven map hit (branch B) reaches the IME.
     */
    EXPECT_EQ(textConfig.inputAttribute.inputPattern, static_cast<int32_t>(TextInputType::VISIBLE_PASSWORD));
 
    /**
     * @tc.steps: step4. Cleanup.
     */
    RichEditorModelNG::ResetInputType(AceType::RawPtr(richEditorNode_));
#else
    GTEST_SKIP() << "ENABLE_STANDARD_INPUT not defined, GetMiscTextConfig e2e verification skipped";
#endif
}
 
/**
 * @tc.name: GetAutoFillKeyboardType010
 * @tc.desc: Test that GetMiscTextConfig falls back to inputPattern ==
 *           (int32_t)UNSPECIFIED when contentType and inputType both resolve to
 *           ACE_UNSPECIFIED (absent from the keyboard map). Covers
 *           GetAutoFillKeyboardType branch B-false (map miss) at the
 *           GetMiscTextConfig exit point.
 * @tc.type: FUNC
 */
HWTEST_F(RichEditorKeyboardTestNg, GetAutoFillKeyboardType010, TestSize.Level0)
{
#if defined(ENABLE_STANDARD_INPUT)
    /**
     * @tc.steps: step1. Get the rich editor pattern in multi-line mode with no
     *            explicit keyboard_, no contentType, no inputType.
     */
    ASSERT_NE(richEditorNode_, nullptr);
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->isSingleLineMode_ = false;
    pattern->keyboard_ = TextInputType::UNSPECIFIED;
    RichEditorModelNG::ResetContentType(AceType::RawPtr(richEditorNode_));
    RichEditorModelNG::ResetInputType(AceType::RawPtr(richEditorNode_));
 
    /**
     * @tc.steps: step2. Build the MiscServices::TextConfig and inspect the
     *            inputPattern field.
     */
    auto miscTextConfig = pattern->GetMiscTextConfig();
    ASSERT_TRUE(miscTextConfig.has_value());
    auto textConfig = miscTextConfig.value();
 
    /**
     * @tc.expected: inputPattern equals (int32_t)UNSPECIFIED, proving the
     *               map-miss fallback (branch B false) reaches the IME.
     */
    EXPECT_EQ(textConfig.inputAttribute.inputPattern, static_cast<int32_t>(TextInputType::UNSPECIFIED));
#else
    GTEST_SKIP() << "ENABLE_STANDARD_INPUT not defined, GetMiscTextConfig e2e verification skipped";
#endif
}

// ---------------------------------------------------------------------
// Cases migrated from rich_editor_drag_test_ng.cpp
// (rich_editor_pattern.cpp branch coverage tests)
// ---------------------------------------------------------------------

HWTEST_F(RichEditorKeyboardTestNg, RequestKeyboardForStylus001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RequestKeyboardForStylus();
    EXPECT_TRUE(true);
}
}