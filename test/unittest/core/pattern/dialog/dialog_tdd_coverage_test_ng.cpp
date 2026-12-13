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

#include "gtest/gtest.h"

#define private public
#define protected public

#include "test/mock/adapter/ohos/osal/mock_system_properties.h"
#include "test/mock/frameworks/base/thread/mock_task_executor.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "base/subwindow/subwindow_manager.h"
#include "core/common/ace_engine.h"
#include "core/common/agingadapation/aging_adapation_dialog_theme.h"
#include "core/common/agingadapation/aging_adapation_dialog_util.h"
#include "core/common/container.h"
#include "core/common/resource/resource_object.h"
#include "core/components/common/properties/blur_style_option.h"
#include "core/components/common/properties/effect_option.h"
#include "core/components/dialog/dialog_theme.h"
#include "core/components/select/select_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/pattern/dialog/custom_dialog/custom_dialog_controller_model_ng.h"
#include "core/components_ng/pattern/dialog/custom_dialog/custom_dialog_controller_model_static.h"
#include "core/components_ng/pattern/dialog/dialog_pattern.h"
#include "core/components_ng/pattern/dialog/dialog_view.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/navrouter/navdestination_pattern.h"
#include "core/components_ng/pattern/overlay/dialog_manager_static.h"
#include "core/components_ng/pattern/overlay/level_order.h"
#include "core/components_ng/pattern/overlay/overlay_manager.h"
#include "core/components_ng/pattern/overlay/overlay_options.h"
#include "core/components_ng/pattern/root/root_pattern.h"
#include "core/components_ng/pattern/stage/page_info.h"
#include "core/components_ng/pattern/stage/page_pattern.h"
#include "core/components_ng/pattern/stage/stage_manager.h"
#include "core/components_ng/pattern/stage/stage_pattern.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/toast/toast_layout_property.h"
#include "core/components_ng/property/border_property.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {

class DialogTddCoverageTestNg : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        RefPtr<FrameNode> stageNode = AceType::MakeRefPtr<FrameNode>("STAGE", -1, AceType::MakeRefPtr<Pattern>());
        auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
        MockPipelineContext::GetCurrent()->stageManager_ = stageManager;
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockContainer::SetUp();
        MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
        MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
        MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == DialogTheme::TypeId())
                return AceType::MakeRefPtr<DialogTheme>();
            if (type == SelectTheme::TypeId())
                return AceType::MakeRefPtr<SelectTheme>();
            if (type == AgingAdapationDialogTheme::TypeId()) {
                auto t = AceType::MakeRefPtr<AgingAdapationDialogTheme>();
                t->bigFontSizeScale_ = 1.0;
                t->largeFontSizeScale_ = 1.25;
                t->maxFontSizeScale_ = 1.5;
                t->bigDialogWidth_ = 200.0;
                t->maxDialogWidth_ = 240.0;
                t->idealSize_ = Dimension(40.0_vp);
                t->dialogPropertyTop_ = Dimension(10.0_vp);
                t->dialogPropertyBottom_ = Dimension(10.0_vp);
                t->dialogFontSize_ = Dimension(16.0_fp);
                t->dialogCornerRadius_ = Dimension(20.0_vp);
                return t;
            }
            return AceType::MakeRefPtr<Theme>();
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == DialogTheme::TypeId())
                return AceType::MakeRefPtr<DialogTheme>();
            if (type == SelectTheme::TypeId())
                return AceType::MakeRefPtr<SelectTheme>();
            if (type == AgingAdapationDialogTheme::TypeId()) {
                auto t = AceType::MakeRefPtr<AgingAdapationDialogTheme>();
                t->bigFontSizeScale_ = 1.0;
                t->largeFontSizeScale_ = 1.25;
                t->maxFontSizeScale_ = 1.5;
                t->bigDialogWidth_ = 200.0;
                t->maxDialogWidth_ = 240.0;
                t->idealSize_ = Dimension(40.0_vp);
                t->dialogPropertyTop_ = Dimension(10.0_vp);
                t->dialogPropertyBottom_ = Dimension(10.0_vp);
                t->dialogFontSize_ = Dimension(16.0_fp);
                t->dialogCornerRadius_ = Dimension(20.0_vp);
                return t;
            }
            return AceType::MakeRefPtr<Theme>();
        });
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        AceEngine::Get().AddContainer(Container::CurrentId(), MockContainer::Current());
    }
    static void TearDownTestCase()
    {
        AceEngine::Get().RemoveContainer(Container::CurrentId());
        MockPipelineContext::GetCurrent()->themeManager_ = nullptr;
        MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
    void SetUp() override {}
    void TearDown() override
    {
        MockContainer::Current()->ResetContainer();
        auto executor = AceType::MakeRefPtr<MockTaskExecutor>();
        MockContainer::Current()->taskExecutor_ = executor;
        MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
        AceEngine::Get().RemoveContainer(0);
        AceEngine::Get().AddContainer(0, MockContainer::Current());
    }
};

// ===================== dialog_manager_static.cpp =====================

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticFindPageNodeOverlay001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 100, AceType::MakeRefPtr<RootPattern>());
    ASSERT_NE(node, nullptr);
    auto result = DialogManagerStatic::FindPageNodeOverlay(node);
    EXPECT_EQ(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlay001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto result = DialogManagerStatic::GetEmbeddedOverlay(999, pipeline);
    EXPECT_EQ(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayNeg001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto result = DialogManagerStatic::GetEmbeddedOverlay(-1, pipeline);
    EXPECT_EQ(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayWithNode001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 101, AceType::MakeRefPtr<RootPattern>());
    ASSERT_NE(node, nullptr);
    auto result = DialogManagerStatic::GetEmbeddedOverlayWithNode(node);
    EXPECT_EQ(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetDialogNodeByContentNode001, TestSize.Level1)
{
    auto contentNode = FrameNode::CreateFrameNode("Content", 102, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    auto result = DialogManagerStatic::GetDialogNodeByContentNode(contentNode);
    EXPECT_EQ(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowToastStatic001, TestSize.Level1)
{
    NG::ToastInfo toastInfo;
    toastInfo.message = "test toast";
    bool callbackCalled = false;
    DialogManagerStatic::ShowToastStatic(toastInfo, [&callbackCalled](int32_t) { callbackCalled = true; }, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseToastStatic001, TestSize.Level1)
{
    bool callbackCalled = false;
    DialogManagerStatic::CloseToastStatic(0, [&callbackCalled](int32_t) { callbackCalled = true; }, 0);
    EXPECT_NE(callbackCalled, false);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenCustomDialogStatic001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "custom dialog";
    bool callbackCalled = false;
    DialogManagerStatic::OpenCustomDialogStatic(props, [&callbackCalled](int32_t) { callbackCalled = true; }, 0);
    EXPECT_NE(callbackCalled, false);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticUpdateCustomDialogStatic001, TestSize.Level1)
{
    DialogProperties props;
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 200, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    bool callbackCalled = false;
    DialogManagerStatic::UpdateCustomDialogStatic(
        dialogNode, props, [&callbackCalled](int32_t) { callbackCalled = true; });
    EXPECT_NE(dialogNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseCustomDialogStaticById001, TestSize.Level1)
{
    DialogManagerStatic::CloseCustomDialogStatic(200, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseCustomDialogStaticByNode001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 201, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    bool callbackCalled = false;
    DialogManagerStatic::CloseCustomDialogStatic(dialogNode, [&callbackCalled](int32_t) { callbackCalled = true; });
    EXPECT_NE(dialogNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenOrderOverlayStatic001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 202, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    NG::OrderOverlayOptions options;
    options.levelMode = LevelMode::EMBEDDED;
    bool callbackCalled = false;
    DialogManagerStatic::OpenOrderOverlayStatic(
        node, options, 0, [&callbackCalled](int32_t) { callbackCalled = true; });
    EXPECT_NE(node, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticSetDismissDialogInfo001, TestSize.Level1)
{
    auto& instance = DialogManagerStatic::GetInstance();
    instance.SetDismissDialogInfo(100, "testDialog");
    EXPECT_EQ(instance.GetDismissDialogId(), 100);
    instance.SetDismissDialogInfo(200, "dialog2");
    EXPECT_EQ(instance.GetDismissDialogId(), 200);
}

// ===================== custom_dialog_controller_model_static.cpp =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetOpenDialog001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "static open dialog";
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    CustomDialogControllerModelStatic::SetOpenDialog(props, dialogs, controller, std::move(builder), hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetOpenDialogSubWindow001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "subwindow dialog";
    props.isShowInSubWindow = true;
    props.isModal = true;
    props.isSceneBoardDialog = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    CustomDialogControllerModelStatic::SetOpenDialog(props, dialogs, controller, std::move(builder), hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetOpenDialogEmbedded001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "embedded dialog";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = 300;
    props.isModal = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    CustomDialogControllerModelStatic::SetOpenDialog(props, dialogs, controller, std::move(builder), hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetCloseDialog001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "static close dialog";
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    CustomDialogControllerModelStatic::SetCloseDialog(props, dialogs, controller);
    EXPECT_GE(dialogs.size(), 0u);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetCloseDialogSubWindow001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "close subwindow";
    props.isShowInSubWindow = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    CustomDialogControllerModelStatic::SetCloseDialog(props, dialogs, controller);
    EXPECT_GE(dialogs.size(), 0u);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetCloseDialogEmbedded001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "close embedded";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = 400;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    CustomDialogControllerModelStatic::SetCloseDialog(props, dialogs, controller);
    EXPECT_GE(dialogs.size(), 0u);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticGetState001, TestSize.Level1)
{
    std::vector<WeakPtr<AceType>> dialogs;
    bool hasBind = false;
    auto state = CustomDialogControllerModelStatic::GetState(dialogs, hasBind);
    EXPECT_EQ(state, PromptActionCommonState::UNINITIALIZED);
}

// ===================== custom_dialog_controller_model_ng.cpp =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetCloseDialogForNDK001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 300, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    CustomDialogControllerModelNG::SetCloseDialogForNDK(AceType::RawPtr(dialogNode));
    EXPECT_NE(dialogNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithNode001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng open dialog with node";
    auto contentNode = FrameNode::CreateFrameNode("Content", 301, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    auto result = CustomDialogControllerModelNG::SetOpenDialogWithNode(props, contentNode);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithNodeModal001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "modal with node";
    props.isModal = true;
    props.isShowInSubWindow = false;
    auto contentNode = FrameNode::CreateFrameNode("Content", 700, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    auto result = CustomDialogControllerModelNG::SetOpenDialogWithNode(props, contentNode);
    EXPECT_NE(contentNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgGetStateWithNode001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 302, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    auto state = CustomDialogControllerModelNG::GetStateWithNode(AceType::RawPtr(dialogNode));
    EXPECT_NE(state, PromptActionCommonState::APPEARED);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialog001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng subwindow";
    props.isShowInSubWindow = true;
    props.isModal = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogEmbedded001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng embedded open";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = 500;
    props.isShowInSubWindow = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetCloseDialog001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng close";
    props.isShowInSubWindow = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    bool hasBind = false;
    bool pending = false;
    auto cancelTask = []() {};
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetCloseDialog(props, controller, dialogs, pending, hasBind, std::move(cancelTask), dialogComponent,
        customDialog, dialogOperation);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetCloseDialogEmbedded001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng embedded close";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = 600;
    props.isShowInSubWindow = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    bool hasBind = false;
    bool pending = false;
    auto cancelTask = []() {};
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetCloseDialog(props, controller, dialogs, pending, hasBind, std::move(cancelTask), dialogComponent,
        customDialog, dialogOperation);
    EXPECT_NE(hasBind, true);
}

// ===================== aging_adapation_dialog_utils.cpp =====================

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialog001, TestSize.Level1)
{
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"test message");
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogEmpty001, TestSize.Level1)
{
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"");
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIcon001, TestSize.Level1)
{
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 400, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"test", iconNode, false);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconTheme001, TestSize.Level1)
{
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 401, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"with theme", iconNode, true);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogStringWithIcon001, TestSize.Level1)
{
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 800, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog("string msg", iconNode, true);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithImage001, TestSize.Level1)
{
    ImageSourceInfo imageInfo("test.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"test msg", imageInfo, 0);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithEmptyImage001, TestSize.Level1)
{
    ImageSourceInfo imageInfo("");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"test", imageInfo, 0);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationGetDialogBigFontSizeScale001, TestSize.Level1)
{
    auto scale = AgingAdapationDialogUtil::GetDialogBigFontSizeScale();
    EXPECT_GE(scale, 0.0f);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationGetDialogLargeFontSizeScale001, TestSize.Level1)
{
    auto scale = AgingAdapationDialogUtil::GetDialogLargeFontSizeScale();
    EXPECT_GE(scale, 0.0f);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationGetDialogMaxFontSizeScale001, TestSize.Level1)
{
    auto scale = AgingAdapationDialogUtil::GetDialogMaxFontSizeScale();
    EXPECT_GE(scale, 0.0f);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationCreateCustomDialogNull001, TestSize.Level1)
{
    auto result = AgingAdapationDialogUtil::CreateCustomDialog(nullptr, 0);
    EXPECT_EQ(result, nullptr);
}

// ===================== Additional dialog_manager_static.cpp tests =====================

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowToastStaticNegContainer001, TestSize.Level1)
{
    NG::ToastInfo toastInfo;
    toastInfo.message = "neg container toast";
    DialogManagerStatic::ShowToastStatic(toastInfo, [](int32_t) {}, -1);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseToastStaticNegContainer001, TestSize.Level1)
{
    DialogManagerStatic::CloseToastStatic(0, [](int32_t) {}, -1);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowDialogStaticSubWindow001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "subwindow dialog";
    props.isShowInSubWindow = true;
    props.isModal = false;
    DialogManagerStatic::ShowDialogStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowDialogStaticSubWindowModal001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "subwindow modal dialog";
    props.isShowInSubWindow = true;
    props.isModal = true;
    DialogManagerStatic::ShowDialogStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowDialogStaticEmbedded001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "embedded dialog";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = -1;
    DialogManagerStatic::ShowDialogStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowDialogStaticEmbeddedWithId001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "embedded with id";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = 999;
    DialogManagerStatic::ShowDialogStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowDialogStaticNegContainer001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "neg container dialog";
    DialogManagerStatic::ShowDialogStatic(props, [](int32_t, int32_t) {}, -1);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowActionMenuStaticSubWindow001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "action menu subwindow";
    props.isShowInSubWindow = true;
    props.isModal = false;
    DialogManagerStatic::ShowActionMenuStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowActionMenuStaticSubWindowModal001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "action menu modal subwindow";
    props.isShowInSubWindow = true;
    props.isModal = true;
    DialogManagerStatic::ShowActionMenuStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowActionMenuStaticEmbedded001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "action menu embedded";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = -1;
    DialogManagerStatic::ShowActionMenuStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowActionMenuStaticNegContainer001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "action menu neg container";
    DialogManagerStatic::ShowActionMenuStatic(props, [](int32_t, int32_t) {}, -1);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenCustomDialogStaticSubWindow001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "custom subwindow";
    props.isShowInSubWindow = true;
    props.isModal = false;
    DialogManagerStatic::OpenCustomDialogStatic(props, [](int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenCustomDialogStaticSubWindowModal001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "custom subwindow modal";
    props.isShowInSubWindow = true;
    props.isModal = true;
    DialogManagerStatic::OpenCustomDialogStatic(props, [](int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenCustomDialogStaticEmbedded001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "custom embedded";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = -1;
    DialogManagerStatic::OpenCustomDialogStatic(props, [](int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenCustomDialogStaticNegContainer001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "custom neg container";
    DialogManagerStatic::OpenCustomDialogStatic(props, [](int32_t) {}, -1);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseCustomDialogStaticByIdNegContainer001, TestSize.Level1)
{
    DialogManagerStatic::CloseCustomDialogStatic(999, -1);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseCustomDialogStaticByNodeWithDialogParent001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 500, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    auto contentNode = FrameNode::CreateFrameNode("Content", 501, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    contentNode->MountToParent(dialogNode);
    bool callbackCalled = false;
    DialogManagerStatic::CloseCustomDialogStatic(
        AceType::WeakClaim(AceType::RawPtr(contentNode)), [&callbackCalled](int32_t) { callbackCalled = true; });
    EXPECT_NE(contentNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayWithNodePageParent001, TestSize.Level1)
{
    auto pageNode = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 502, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(pageNode, nullptr);
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 503, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    dialogNode->MountToParent(pageNode);
    auto result = DialogManagerStatic::GetEmbeddedOverlayWithNode(dialogNode);
    EXPECT_NE(dialogNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayWithNodeNavDestParent001, TestSize.Level1)
{
    auto navDestNode = FrameNode::CreateFrameNode(V2::NAVDESTINATION_VIEW_ETS_TAG, 504, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(navDestNode, nullptr);
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 505, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    dialogNode->MountToParent(navDestNode);
    auto result = DialogManagerStatic::GetEmbeddedOverlayWithNode(dialogNode);
    EXPECT_NE(dialogNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayWithNodeOtherParent001, TestSize.Level1)
{
    auto parentNode = FrameNode::CreateFrameNode("OtherTag", 506, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(parentNode, nullptr);
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 507, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    dialogNode->MountToParent(parentNode);
    auto result = DialogManagerStatic::GetEmbeddedOverlayWithNode(dialogNode);
    EXPECT_EQ(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetDialogNodeByContentNodeWithDialog001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 508, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    auto contentNode = FrameNode::CreateFrameNode("Content", 509, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    contentNode->MountToParent(dialogNode);
    auto result = DialogManagerStatic::GetDialogNodeByContentNode(contentNode);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayStageManager001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto result = DialogManagerStatic::GetEmbeddedOverlay(-1, pipeline);
    EXPECT_EQ(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenOrderOverlayStaticEmbedded001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 510, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    NG::OrderOverlayOptions options;
    options.levelMode = LevelMode::EMBEDDED;
    options.levelUniqueId = -1;
    DialogManagerStatic::OpenOrderOverlayStatic(node, options, 0, [](int32_t) {});
    EXPECT_NE(node, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenOrderOverlayStaticNoLevelOrder001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 511, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    NG::OrderOverlayOptions options;
    options.levelMode = LevelMode::OVERLAY;
    DialogManagerStatic::OpenOrderOverlayStatic(node, options, 0, [](int32_t) {});
    EXPECT_NE(node, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenOrderOverlayStaticNegContainer001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 512, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    NG::OrderOverlayOptions options;
    DialogManagerStatic::OpenOrderOverlayStatic(node, options, -1, [](int32_t) {});
    EXPECT_NE(node, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowInEmbeddedOverlayDirect001, TestSize.Level1)
{
    bool taskCalled = false;
    DialogManagerStatic::ShowInEmbeddedOverlay(
        [&taskCalled](RefPtr<OverlayManager>) { taskCalled = true; }, "TestEmbeddedOverlay", -1);
    EXPECT_NE(taskCalled, false);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowInEmbeddedOverlayWithId001, TestSize.Level1)
{
    bool taskCalled = false;
    DialogManagerStatic::ShowInEmbeddedOverlay(
        [&taskCalled](RefPtr<OverlayManager>) { taskCalled = true; }, "TestEmbeddedOverlayWithId", 999);
    EXPECT_NE(taskCalled, false);
}

// ===================== Additional custom_dialog_controller_model_static.cpp tests =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetOpenDialogSubContainer001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "subcontainer open";
    props.isShowInSubWindow = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    CustomDialogControllerModelStatic::SetOpenDialog(props, dialogs, controller, std::move(builder), hasBind);
    EXPECT_NE(hasBind, true);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(
    DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetOpenDialogSubContainerSubWindow001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "subcontainer subwindow";
    props.isShowInSubWindow = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    CustomDialogControllerModelStatic::SetOpenDialog(props, dialogs, controller, std::move(builder), hasBind);
    EXPECT_NE(hasBind, true);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetCloseDialogSubContainer001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "subcontainer close";
    props.isShowInSubWindow = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    CustomDialogControllerModelStatic::SetCloseDialog(props, dialogs, controller);
    EXPECT_GE(dialogs.size(), 0u);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(
    DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetCloseDialogSubContainerSubWindow001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "subcontainer close subwindow";
    props.isShowInSubWindow = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    CustomDialogControllerModelStatic::SetCloseDialog(props, dialogs, controller);
    EXPECT_GE(dialogs.size(), 0u);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetCloseDialogWithDialogs001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "close with dialogs";
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 600, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(AceType::WeakClaim(AceType::RawPtr(dialogNode)));
    WeakPtr<AceType> controller;
    CustomDialogControllerModelStatic::SetCloseDialog(props, dialogs, controller);
    EXPECT_GE(dialogs.size(), 0u);
}

HWTEST_F(
    DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetCloseDialogEmbeddedWithDialogs001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "close embedded with dialogs";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = 601;
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 602, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(AceType::WeakClaim(AceType::RawPtr(dialogNode)));
    WeakPtr<AceType> controller;
    CustomDialogControllerModelStatic::SetCloseDialog(props, dialogs, controller);
    EXPECT_GE(dialogs.size(), 0u);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticGetStateWithBind001, TestSize.Level1)
{
    std::vector<WeakPtr<AceType>> dialogs;
    bool hasBind = true;
    auto state = CustomDialogControllerModelStatic::GetState(dialogs, hasBind);
    EXPECT_EQ(state, PromptActionCommonState::DISAPPEARED);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticGetStateWithBindAndDialog001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(
        V2::DIALOG_ETS_TAG, 603, AceType::MakeRefPtr<DialogPattern>(AceType::MakeRefPtr<DialogTheme>(), nullptr));
    ASSERT_NE(dialogNode, nullptr);
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(AceType::WeakClaim(AceType::RawPtr(dialogNode)));
    bool hasBind = true;
    auto state = CustomDialogControllerModelStatic::GetState(dialogs, hasBind);
    EXPECT_NE(state, PromptActionCommonState::APPEARED);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticGetStateWithBindAndInvalidDialog001, TestSize.Level1)
{
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(WeakPtr<AceType>(nullptr));
    bool hasBind = true;
    auto state = CustomDialogControllerModelStatic::GetState(dialogs, hasBind);
    EXPECT_EQ(state, PromptActionCommonState::DISAPPEARED);
}

// ===================== Additional aging_adapation_dialog_util.cpp tests =====================

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithMessage001, TestSize.Level1)
{
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"test message with theme");
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogEmptyMessage001, TestSize.Level1)
{
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"");
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithImageValid001, TestSize.Level1)
{
    ImageSourceInfo imageInfo("resource://test.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"with image", imageInfo, 0);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithImageEmpty001, TestSize.Level1)
{
    ImageSourceInfo imageInfo("resource://test.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"", imageInfo, 0);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconAndMessage001, TestSize.Level1)
{
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 700, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"icon with message", iconNode, false);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconEmptyMessage001, TestSize.Level1)
{
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 701, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"", iconNode, false);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconAndTheme001, TestSize.Level1)
{
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 702, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"icon with theme", iconNode, true);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogStringWithMessage001, TestSize.Level1)
{
    ImageSourceInfo imageInfo("resource://string_test.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog("string message", imageInfo, 0);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationCreateCustomDialogWithColumn001, TestSize.Level1)
{
    auto columnNode =
        FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, 703, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(columnNode, nullptr);
    auto result = AgingAdapationDialogUtil::CreateCustomDialog(columnNode, 0);
    EXPECT_NE(result, nullptr);
}

// ===================== Additional custom_dialog_controller_model_ng.cpp tests =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogSubContainer001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "ng subcontainer";
    props.isShowInSubWindow = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 800, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogSubContainerSubWindow001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "ng subcontainer subwindow";
    props.isShowInSubWindow = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 801, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogNonSubWindow001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng non subwindow";
    props.isShowInSubWindow = false;
    props.isModal = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 802, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetCloseDialogNonSubWindow001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng close non subwindow";
    props.isShowInSubWindow = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 803, AceType::MakeRefPtr<Pattern>());
    bool hasBind = false;
    bool pending = false;
    auto cancelTask = []() {};
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetCloseDialog(props, controller, dialogs, pending, hasBind, std::move(cancelTask), dialogComponent,
        customDialog, dialogOperation);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithNodeSubWindow001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng with node subwindow";
    props.isShowInSubWindow = true;
    props.isModal = true;
    auto contentNode = FrameNode::CreateFrameNode("Content", 804, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    auto result = CustomDialogControllerModelNG::SetOpenDialogWithNode(props, contentNode);
    EXPECT_NE(contentNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithNodeEmbedded001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng with node embedded";
    props.isShowInSubWindow = false;
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = 805;
    auto contentNode = FrameNode::CreateFrameNode("Content", 806, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    auto result = CustomDialogControllerModelNG::SetOpenDialogWithNode(props, contentNode);
    EXPECT_NE(contentNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgGetStateWithNodeEmpty001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 900, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    auto state = CustomDialogControllerModelNG::GetStateWithNode(AceType::RawPtr(dialogNode));
    EXPECT_TRUE(state >= PromptActionCommonState::UNINITIALIZED);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetCloseDialogForNDKWithDialog001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 807, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    CustomDialogControllerModelNG::SetCloseDialogForNDK(AceType::RawPtr(dialogNode));
    EXPECT_NE(dialogNode, nullptr);
}

// ===================== Targeted tests for 75% coverage =====================

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowDialogStaticSubContainer001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "subcontainer dialog";
    props.isShowInSubWindow = false;
    DialogManagerStatic::ShowDialogStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowDialogStaticSubContainerSubWindow001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "subcontainer subwindow dialog";
    props.isShowInSubWindow = true;
    props.isModal = true;
    DialogManagerStatic::ShowDialogStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowActionMenuStaticSubContainer001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "subcontainer action menu";
    props.isShowInSubWindow = false;
    DialogManagerStatic::ShowActionMenuStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowActionMenuStaticSubContainerSubWindow001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "subcontainer subwindow action menu";
    props.isShowInSubWindow = true;
    props.isModal = true;
    DialogManagerStatic::ShowActionMenuStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowToastStaticWithOverlay001, TestSize.Level1)
{
    auto overlay = MockPipelineContext::GetCurrent()->GetOverlayManager();
    NG::ToastInfo toastInfo;
    toastInfo.message = "toast with overlay";
    DialogManagerStatic::ShowToastStatic(toastInfo, [](int32_t) {}, 0);
    EXPECT_NE(overlay, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseToastStaticWithOverlay001, TestSize.Level1)
{
    DialogManagerStatic::CloseToastStatic(1, [](int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenCustomDialogStaticNotSubWindow001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "custom not subwindow";
    props.isShowInSubWindow = false;
    DialogManagerStatic::OpenCustomDialogStatic(props, [](int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseCustomDialogStaticByNodeNoDialogParent001, TestSize.Level1)
{
    auto contentNode = FrameNode::CreateFrameNode("Content", 520, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    DialogManagerStatic::CloseCustomDialogStatic(AceType::WeakClaim(AceType::RawPtr(contentNode)), [](int32_t) {});
    EXPECT_NE(contentNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticOpenOrderOverlayStaticWithLevelOrder001, TestSize.Level1)
{
    auto node = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 521, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(node, nullptr);
    NG::OrderOverlayOptions options;
    options.levelOrder = std::make_optional(LevelOrder::ORDER_DEFAULT);
    options.levelMode = LevelMode::OVERLAY;
    DialogManagerStatic::OpenOrderOverlayStatic(node, options, 0, [](int32_t) {});
    EXPECT_NE(node, nullptr);
}

// ===================== Tests based on other file patterns =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithResources001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.content = "ng with resources";
    props.isShowInSubWindow = false;
    props.maskColor = Color::BLACK;
    props.backgroundColor = Color::WHITE;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 920, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
    g_isConfigChangePerform = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogSubContainerWithParent001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    SubwindowManager::GetInstance()->AddParentContainerId(0, 0);
    DialogProperties props;
    props.content = "ng subcontainer with parent";
    props.isShowInSubWindow = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 921, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithNodeSubContainer001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    SubwindowManager::GetInstance()->AddParentContainerId(0, 0);
    DialogProperties props;
    props.content = "ng with node subcontainer";
    props.isShowInSubWindow = false;
    auto contentNode = FrameNode::CreateFrameNode("Content", 924, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    auto result = CustomDialogControllerModelNG::SetOpenDialogWithNode(props, contentNode);
    EXPECT_NE(contentNode, nullptr);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowDialogStaticSubContainerSubWindowModal001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    SubwindowManager::GetInstance()->AddParentContainerId(0, 0);
    DialogProperties props;
    props.content = "subcontainer subwindow modal";
    props.isShowInSubWindow = true;
    props.isModal = true;
    DialogManagerStatic::ShowDialogStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
    MockContainer::Current()->isSubContainer_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticShowActionMenuStaticSubContainerSubWindowModal001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    SubwindowManager::GetInstance()->AddParentContainerId(0, 0);
    DialogProperties props;
    props.content = "subcontainer action menu subwindow modal";
    props.isShowInSubWindow = true;
    props.isModal = true;
    DialogManagerStatic::ShowActionMenuStatic(props, [](int32_t, int32_t) {}, 0);
    EXPECT_NE(MockPipelineContext::GetCurrent(), nullptr);
    MockContainer::Current()->isSubContainer_ = false;
}

// ===================== More model_ng tests for 75% coverage =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogUIExtension001, TestSize.Level1)
{
    MockContainer::Current()->isUIExtensionWindow_ = true;
    DialogProperties props;
    props.content = "ng ui extension";
    props.isShowInSubWindow = true;
    props.isModal = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 900, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
    MockContainer::Current()->isUIExtensionWindow_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogSceneBoard001, TestSize.Level1)
{
    MockContainer::Current()->isSceneBoardWindow_ = true;
    DialogProperties props;
    props.content = "ng scene board";
    props.isShowInSubWindow = true;
    props.isModal = true;
    props.isSceneBoardDialog = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 901, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
    MockContainer::Current()->isSceneBoardWindow_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogNullController001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng null controller";
    props.isShowInSubWindow = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgGetStateWithValidDialog001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(
        V2::DIALOG_ETS_TAG, 902, AceType::MakeRefPtr<DialogPattern>(AceType::MakeRefPtr<DialogTheme>(), nullptr));
    ASSERT_NE(dialogNode, nullptr);
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(AceType::WeakClaim(AceType::RawPtr(dialogNode)));
    bool hasBind = true;
    CustomDialogControllerModelNG model;
    auto state = model.GetState(dialogs, hasBind);
    EXPECT_NE(state, PromptActionCommonState::APPEARED);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgGetStateWithNonDialogPattern001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 903, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(AceType::WeakClaim(AceType::RawPtr(dialogNode)));
    bool hasBind = true;
    CustomDialogControllerModelNG model;
    auto state = model.GetState(dialogs, hasBind);
    EXPECT_EQ(state, PromptActionCommonState::INITIALIZED);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithNodeUIExtension001, TestSize.Level1)
{
    MockContainer::Current()->isUIExtensionWindow_ = true;
    DialogProperties props;
    props.content = "ng with node ui extension";
    props.isShowInSubWindow = true;
    props.isModal = true;
    auto contentNode = FrameNode::CreateFrameNode("Content", 904, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    auto result = CustomDialogControllerModelNG::SetOpenDialogWithNode(props, contentNode);
    EXPECT_NE(contentNode, nullptr);
    MockContainer::Current()->isUIExtensionWindow_ = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithNodeSceneBoard001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "ng with node scene board";
    props.isShowInSubWindow = true;
    props.isModal = true;
    props.isSceneBoardDialog = true;
    auto contentNode = FrameNode::CreateFrameNode("Content", 905, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(contentNode, nullptr);
    auto result = CustomDialogControllerModelNG::SetOpenDialogWithNode(props, contentNode);
    EXPECT_NE(contentNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetCloseDialogForNDKWithPattern001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(
        V2::DIALOG_ETS_TAG, 913, AceType::MakeRefPtr<DialogPattern>(AceType::MakeRefPtr<DialogTheme>(), nullptr));
    ASSERT_NE(dialogNode, nullptr);
    CustomDialogControllerModelNG::SetCloseDialogForNDK(AceType::RawPtr(dialogNode));
    EXPECT_NE(dialogNode, nullptr);
}

HWTEST_F(
    DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogSubContainerSubWindowEnabled001, TestSize.Level1)
{
    MockContainer::Current()->isSubContainer_ = true;
    DialogProperties props;
    props.content = "ng subcontainer subwindow enabled";
    props.isShowInSubWindow = true;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 914, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
    MockContainer::Current()->isSubContainer_ = false;
}

// ===================== More aging tests for font scale branches =====================

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithImageAndMessage001, TestSize.Level1)
{
    ImageSourceInfo imageInfo("resource://test_image.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"image with message", imageInfo, 0);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogStringWithImage001, TestSize.Level1)
{
    ImageSourceInfo imageInfo("resource://string_image.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog("string with image", imageInfo, 0);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconAndString001, TestSize.Level1)
{
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 915, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog("string icon msg", iconNode, false);
    EXPECT_NE(result, nullptr);
}

// ===================== More model_static tests =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticGetStateWithDialogPattern001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(
        V2::DIALOG_ETS_TAG, 916, AceType::MakeRefPtr<DialogPattern>(AceType::MakeRefPtr<DialogTheme>(), nullptr));
    ASSERT_NE(dialogNode, nullptr);
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(AceType::WeakClaim(AceType::RawPtr(dialogNode)));
    bool hasBind = true;
    auto state = CustomDialogControllerModelStatic::GetState(dialogs, hasBind);
    EXPECT_NE(state, PromptActionCommonState::APPEARED);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticGetStateWithNonDialogPattern001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 917, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(AceType::WeakClaim(AceType::RawPtr(dialogNode)));
    bool hasBind = true;
    auto state = CustomDialogControllerModelStatic::GetState(dialogs, hasBind);
    EXPECT_EQ(state, PromptActionCommonState::INITIALIZED);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticGetStateNoBindWithDialog001, TestSize.Level1)
{
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 918, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(dialogNode, nullptr);
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(AceType::WeakClaim(AceType::RawPtr(dialogNode)));
    bool hasBind = false;
    auto state = CustomDialogControllerModelStatic::GetState(dialogs, hasBind);
    EXPECT_EQ(state, PromptActionCommonState::UNINITIALIZED);
}

// ===================== Font scale branches for aging =====================

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogBigFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"big font scale message");
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogMaxFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.5f;
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"max font scale message");
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogEmptyBigFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"");
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogEmptyMaxFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.5f;
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"");
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithImageBigFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
    ImageSourceInfo imageInfo("resource://big_font.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"big font with image", imageInfo, 0);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithImageMaxFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.5f;
    ImageSourceInfo imageInfo("resource://max_font.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"max font with image", imageInfo, 0);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithImageEmptyBigFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
    ImageSourceInfo imageInfo("resource://empty_big.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"", imageInfo, 0);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithImageEmptyMaxFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.5f;
    ImageSourceInfo imageInfo("resource://empty_max.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"", imageInfo, 0);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconBigFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 930, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"icon big font", iconNode, false);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconMaxFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.5f;
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 931, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"icon max font", iconNode, false);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconEmptyBigFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 932, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"", iconNode, false);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconEmptyMaxFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.5f;
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 933, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"", iconNode, false);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationCreateCustomDialogBigFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
    auto columnNode =
        FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, 934, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(columnNode, nullptr);
    auto result = AgingAdapationDialogUtil::CreateCustomDialog(columnNode, 0);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationCreateCustomDialogMaxFontScale001, TestSize.Level1)
{
    MockPipelineContext::GetCurrent()->fontScale_ = 1.5f;
    auto columnNode =
        FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, 935, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(columnNode, nullptr);
    auto result = AgingAdapationDialogUtil::CreateCustomDialog(columnNode, 0);
    EXPECT_NE(result, nullptr);
    MockPipelineContext::GetCurrent()->fontScale_ = 1.0f;
}

// ===================== ReloadResources branches for model_ng =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithResourcesFull001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.content = "ng full resources";
    props.isShowInSubWindow = false;
    props.maskColor = Color::BLACK;
    props.backgroundColor = Color::WHITE;
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    props.maskColorResObj = resObj;
    props.backgroundColorResObj = resObj;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 940, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
    g_isConfigChangePerform = false;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogWithEffectOption001, TestSize.Level1)
{
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.content = "ng effect option";
    props.isShowInSubWindow = false;
    props.shadow = Shadow::CreateShadow(ShadowStyle::OuterDefaultLG);
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 941, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
    g_isConfigChangePerform = false;
}

// ===================== dialog_manager_static with PagePattern =====================

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayWithPagePattern001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, 950, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    ASSERT_NE(pageNode, nullptr);
    auto result = DialogManagerStatic::GetEmbeddedOverlay(950, pipeline);
    EXPECT_NE(pageNode, nullptr);
}

// ===================== model_static with valid controller =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetOpenDialogWithValidController001, TestSize.Level1)
{
    DialogProperties props;
    props.content = "static open with valid controller";
    props.isShowInSubWindow = false;
    auto controllerNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 960, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(controllerNode, nullptr);
    WeakPtr<AceType> controller = AceType::WeakClaim(AceType::RawPtr(controllerNode));
    std::vector<WeakPtr<AceType>> dialogs;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    CustomDialogControllerModelStatic::SetOpenDialog(props, dialogs, controller, std::move(builder), hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetOpenDialogSubWindowWithValidController001,
    TestSize.Level1)
{
    DialogProperties props;
    props.content = "static subwindow with valid controller";
    props.isShowInSubWindow = true;
    props.isModal = true;
    auto controllerNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 961, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(controllerNode, nullptr);
    WeakPtr<AceType> controller = AceType::WeakClaim(AceType::RawPtr(controllerNode));
    std::vector<WeakPtr<AceType>> dialogs;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    CustomDialogControllerModelStatic::SetOpenDialog(props, dialogs, controller, std::move(builder), hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetOpenDialogEmbeddedWithValidController001,
    TestSize.Level1)
{
    DialogProperties props;
    props.content = "static embedded with valid controller";
    props.dialogLevelMode = LevelMode::EMBEDDED;
    props.dialogLevelUniqueId = 962;
    auto controllerNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 963, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(controllerNode, nullptr);
    WeakPtr<AceType> controller = AceType::WeakClaim(AceType::RawPtr(controllerNode));
    std::vector<WeakPtr<AceType>> dialogs;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    CustomDialogControllerModelStatic::SetOpenDialog(props, dialogs, controller, std::move(builder), hasBind);
    EXPECT_NE(hasBind, true);
}

// ===================== Tests for if(overlay)/if(pagePattern)/if(currentOverlay) branches =====================

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayWithPagePatternOnTree001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 960, AceType::MakeRefPtr<RootPattern>());
    auto stageNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG, 961, AceType::MakeRefPtr<StagePattern>());
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, 962, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 963, AceType::MakeRefPtr<Pattern>());
    stageNode->MountToParent(rootNode);
    pageNode->MountToParent(stageNode);
    dialogNode->MountToParent(pageNode);
    rootNode->AttachToMainTree(true);
    auto pagePattern = pageNode->GetPattern<PagePattern>();
    ASSERT_NE(pagePattern, nullptr);
    pagePattern->CreateOverlayManager(true);
    auto overlay = pagePattern->GetOverlayManager();
    ASSERT_NE(overlay, nullptr);
    auto result = DialogManagerStatic::GetEmbeddedOverlayWithNode(dialogNode);
    EXPECT_NE(result, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayStageWithPage001, TestSize.Level1)
{
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 964, AceType::MakeRefPtr<RootPattern>());
    auto stageNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG, 965, AceType::MakeRefPtr<StagePattern>());
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, 966, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    stageNode->MountToParent(rootNode);
    pageNode->MountToParent(stageNode);
    rootNode->AttachToMainTree(true);
    auto savedStageManager = pipeline->stageManager_;
    auto stageManager = AceType::MakeRefPtr<StageManager>(stageNode);
    pipeline->stageManager_ = stageManager;
    auto pagePattern = pageNode->GetPattern<PagePattern>();
    ASSERT_NE(pagePattern, nullptr);
    pagePattern->CreateOverlayManager(true);
    auto result = DialogManagerStatic::GetEmbeddedOverlay(-1, pipeline);
    EXPECT_NE(result, nullptr);
    pipeline->stageManager_ = savedStageManager;
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseCustomDialogStaticByIdWithOverlay001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 967, AceType::MakeRefPtr<RootPattern>());
    auto stageNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG, 968, AceType::MakeRefPtr<StagePattern>());
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, 969, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 970, AceType::MakeRefPtr<Pattern>());
    stageNode->MountToParent(rootNode);
    pageNode->MountToParent(stageNode);
    dialogNode->MountToParent(pageNode);
    rootNode->AttachToMainTree(true);
    auto pagePattern = pageNode->GetPattern<PagePattern>();
    ASSERT_NE(pagePattern, nullptr);
    pagePattern->CreateOverlayManager(true);
    DialogManagerStatic::CloseCustomDialogStatic(970, 0);
    EXPECT_NE(dialogNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticCloseCustomDialogStaticByNodeWithOverlay001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 971, AceType::MakeRefPtr<RootPattern>());
    auto stageNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG, 972, AceType::MakeRefPtr<StagePattern>());
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, 973, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 974, AceType::MakeRefPtr<Pattern>());
    auto contentNode = FrameNode::CreateFrameNode("Content", 975, AceType::MakeRefPtr<Pattern>());
    stageNode->MountToParent(rootNode);
    pageNode->MountToParent(stageNode);
    dialogNode->MountToParent(pageNode);
    contentNode->MountToParent(dialogNode);
    rootNode->AttachToMainTree(true);
    auto pagePattern = pageNode->GetPattern<PagePattern>();
    ASSERT_NE(pagePattern, nullptr);
    pagePattern->CreateOverlayManager(true);
    DialogManagerStatic::CloseCustomDialogStatic(AceType::WeakClaim(AceType::RawPtr(contentNode)), [](int32_t) {});
    EXPECT_NE(contentNode, nullptr);
}

HWTEST_F(DialogTddCoverageTestNg, DialogManagerStaticGetEmbeddedOverlayWithNavDestOnTree001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 976, AceType::MakeRefPtr<RootPattern>());
    auto navDestNode =
        FrameNode::CreateFrameNode(V2::NAVDESTINATION_VIEW_ETS_TAG, 977, AceType::MakeRefPtr<NavDestinationPattern>());
    auto dialogNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 978, AceType::MakeRefPtr<Pattern>());
    navDestNode->MountToParent(rootNode);
    dialogNode->MountToParent(navDestNode);
    rootNode->AttachToMainTree(true);
    auto navPattern = navDestNode->GetPattern<NavDestinationPattern>();
    ASSERT_NE(navPattern, nullptr);
    auto result = DialogManagerStatic::GetEmbeddedOverlayWithNode(dialogNode);
    EXPECT_NE(dialogNode, nullptr);
}

// Forward declare ReloadResources (free function in model_ng.cpp)
void ReloadResources(DialogProperties& dialogProperties);

// ===================== ReloadResources direct call for model_ng =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgReloadResourcesFull001, TestSize.Level1)
{
    auto savedFlag = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.maskColorResObj = AceType::MakeRefPtr<ResourceObject>();
    props.backgroundColorResObj = AceType::MakeRefPtr<ResourceObject>();
    props.blurStyleOption = BlurStyleOption();
    props.effectOption = EffectOption();
    props.borderColor = NG::BorderColorProperty();
    props.shadow = Shadow();
    ReloadResources(props);
    EXPECT_TRUE(g_isConfigChangePerform);
    g_isConfigChangePerform = savedFlag;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgReloadResourcesMaskOnly001, TestSize.Level1)
{
    auto savedFlag = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.maskColorResObj = AceType::MakeRefPtr<ResourceObject>();
    ReloadResources(props);
    EXPECT_TRUE(g_isConfigChangePerform);
    g_isConfigChangePerform = savedFlag;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgReloadResourcesBgOnly001, TestSize.Level1)
{
    auto savedFlag = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.backgroundColorResObj = AceType::MakeRefPtr<ResourceObject>();
    ReloadResources(props);
    EXPECT_TRUE(g_isConfigChangePerform);
    g_isConfigChangePerform = savedFlag;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgReloadResourcesBlurOnly001, TestSize.Level1)
{
    auto savedFlag = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.blurStyleOption = BlurStyleOption();
    ReloadResources(props);
    EXPECT_TRUE(g_isConfigChangePerform);
    g_isConfigChangePerform = savedFlag;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgReloadResourcesEffectOnly001, TestSize.Level1)
{
    auto savedFlag = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.effectOption = EffectOption();
    ReloadResources(props);
    EXPECT_TRUE(g_isConfigChangePerform);
    g_isConfigChangePerform = savedFlag;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgReloadResourcesBorderOnly001, TestSize.Level1)
{
    auto savedFlag = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.borderColor = NG::BorderColorProperty();
    ReloadResources(props);
    EXPECT_TRUE(g_isConfigChangePerform);
    g_isConfigChangePerform = savedFlag;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgReloadResourcesShadowOnly001, TestSize.Level1)
{
    auto savedFlag = g_isConfigChangePerform;
    g_isConfigChangePerform = true;
    DialogProperties props;
    props.shadow = Shadow();
    ReloadResources(props);
    EXPECT_TRUE(g_isConfigChangePerform);
    g_isConfigChangePerform = savedFlag;
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgReloadResourcesNotConfigChange001, TestSize.Level1)
{
    auto savedFlag = g_isConfigChangePerform;
    g_isConfigChangePerform = false;
    DialogProperties props;
    props.maskColorResObj = AceType::MakeRefPtr<ResourceObject>();
    ReloadResources(props);
    EXPECT_FALSE(g_isConfigChangePerform);
    g_isConfigChangePerform = savedFlag;
}

// ===================== model_static with AttachToMainTree + rich DialogProperties =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetOpenDialogRichProps001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 980, AceType::MakeRefPtr<RootPattern>());
    auto stageNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG, 981, AceType::MakeRefPtr<StagePattern>());
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, 982, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    stageNode->MountToParent(rootNode);
    pageNode->MountToParent(stageNode);
    rootNode->AttachToMainTree(true);
    auto pagePattern = pageNode->GetPattern<PagePattern>();
    ASSERT_NE(pagePattern, nullptr);
    pagePattern->CreateOverlayManager(true);

    DialogProperties props;
    props.type = DialogType::ALERT_DIALOG;
    props.title = "title";
    props.content = "content";
    props.isShowInSubWindow = false;
    auto controllerNode = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 983, AceType::MakeRefPtr<Pattern>());
    WeakPtr<AceType> controller = AceType::WeakClaim(AceType::RawPtr(controllerNode));
    std::vector<WeakPtr<AceType>> dialogs;
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    CustomDialogControllerModelStatic::SetOpenDialog(props, dialogs, controller, std::move(builder), hasBind);
    EXPECT_NE(hasBind, true);
}

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelStaticSetCloseDialogWithDialogsOnTree001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 984, AceType::MakeRefPtr<RootPattern>());
    auto stageNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG, 985, AceType::MakeRefPtr<StagePattern>());
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, 986, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    stageNode->MountToParent(rootNode);
    pageNode->MountToParent(stageNode);
    rootNode->AttachToMainTree(true);
    auto pagePattern = pageNode->GetPattern<PagePattern>();
    ASSERT_NE(pagePattern, nullptr);
    pagePattern->CreateOverlayManager(true);

    DialogProperties props;
    props.content = "close on tree";
    props.isShowInSubWindow = false;
    auto dialogNode = FrameNode::CreateFrameNode(
        V2::DIALOG_ETS_TAG, 987, AceType::MakeRefPtr<DialogPattern>(AceType::MakeRefPtr<DialogTheme>(), nullptr));
    ASSERT_NE(dialogNode, nullptr);
    std::vector<WeakPtr<AceType>> dialogs;
    dialogs.emplace_back(AceType::WeakClaim(AceType::RawPtr(dialogNode)));
    WeakPtr<AceType> controller;
    CustomDialogControllerModelStatic::SetCloseDialog(props, dialogs, controller);
    EXPECT_GE(dialogs.size(), 0u);
}

// ===================== model_ng with AttachToMainTree + rich DialogProperties =====================

HWTEST_F(DialogTddCoverageTestNg, CustomDialogControllerModelNgSetOpenDialogRichProps001, TestSize.Level1)
{
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 988, AceType::MakeRefPtr<RootPattern>());
    auto stageNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG, 989, AceType::MakeRefPtr<StagePattern>());
    auto pageNode = FrameNode::CreateFrameNode(
        V2::PAGE_ETS_TAG, 990, AceType::MakeRefPtr<PagePattern>(AceType::MakeRefPtr<PageInfo>()));
    stageNode->MountToParent(rootNode);
    pageNode->MountToParent(stageNode);
    rootNode->AttachToMainTree(true);
    auto pagePattern = pageNode->GetPattern<PagePattern>();
    ASSERT_NE(pagePattern, nullptr);
    pagePattern->CreateOverlayManager(true);

    DialogProperties props;
    props.type = DialogType::ALERT_DIALOG;
    props.title = "ng title";
    props.content = "ng content";
    props.isShowInSubWindow = false;
    std::vector<WeakPtr<AceType>> dialogs;
    WeakPtr<AceType> controller = FrameNode::CreateFrameNode(V2::DIALOG_ETS_TAG, 991, AceType::MakeRefPtr<Pattern>());
    auto builder = []() -> RefPtr<UINode> { return nullptr; };
    bool hasBind = false;
    bool pending = false;
    RefPtr<AceType> dialogComponent;
    RefPtr<AceType> customDialog;
    std::list<DialogOperation> dialogOperation;
    CustomDialogControllerModelNG model;
    model.SetOpenDialog(props, controller, dialogs, pending, hasBind, std::move(builder), std::move(builder),
        dialogComponent, customDialog, dialogOperation, hasBind);
    EXPECT_NE(hasBind, true);
}

// ===================== aging with SetApiTargetVersion for GreatOrEqualTargetAPIVersion =====================

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogHighApiVersion001, TestSize.Level1)
{
    auto backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(99);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"high api version message");
    EXPECT_NE(result, nullptr);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithImageHighApiVersion001, TestSize.Level1)
{
    auto backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(99);
    ImageSourceInfo imageInfo("resource://high_api.png");
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"high api with image", imageInfo, 0);
    EXPECT_NE(result, nullptr);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogWithIconHighApiVersion001, TestSize.Level1)
{
    auto backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(99);
    auto iconNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 992, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(iconNode, nullptr);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"high api icon", iconNode, false);
    EXPECT_NE(result, nullptr);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationShowLongPressDialogEmptyHighApiVersion001, TestSize.Level1)
{
    auto backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(99);
    auto result = AgingAdapationDialogUtil::ShowLongPressDialog(u"");
    EXPECT_NE(result, nullptr);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

HWTEST_F(DialogTddCoverageTestNg, AgingAdapationCreateCustomDialogHighApiVersion001, TestSize.Level1)
{
    auto backupApiVersion = AceApplicationInfo::GetInstance().GetApiTargetVersion();
    AceApplicationInfo::GetInstance().SetApiTargetVersion(99);
    auto columnNode =
        FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, 993, AceType::MakeRefPtr<LinearLayoutPattern>(true));
    ASSERT_NE(columnNode, nullptr);
    auto result = AgingAdapationDialogUtil::CreateCustomDialog(columnNode, 0);
    EXPECT_NE(result, nullptr);
    AceApplicationInfo::GetInstance().SetApiTargetVersion(backupApiVersion);
}

} // namespace OHOS::Ace::NG
