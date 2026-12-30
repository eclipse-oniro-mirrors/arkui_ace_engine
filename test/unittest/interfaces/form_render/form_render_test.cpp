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

#include <thread>
#include <chrono>
#include "gtest/gtest.h"
#include "form_mgr_errors.h"
#include "base/resource/shared_image_manager.h"
#include "test/mock/interfaces/mock_uicontent.h"
#include "test/unittest/interfaces/form_render/mock/mock_form_render_delegate_stub.h"
#include "ui_content.h"
#include "render_service_client/core/ui/rs_ui_director.h"

#define private public
#include "interfaces/inner_api/form_render/include/form_renderer.h"
#include "interfaces/inner_api/form_render/include/form_renderer_delegate_impl.h"
#include "interfaces/inner_api/form_render/include/form_renderer_group.h"
#include "interfaces/inner_api/ace/serialized_gesture.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#undef private
#include "./mock/mock_i_remote_object_form.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace {
namespace {
constexpr char FORM_RENDERER_ALLOW_UPDATE[] = "allowUpdate";
constexpr char FORM_RENDERER_COMP_ID[] = "ohos.extra.param.key.form_comp_id";
constexpr char FORM_WIDTH_KEY[] = "ohos.extra.param.key.form_width";
constexpr char FORM_HEIGHT_KEY[] = "ohos.extra.param.key.form_height";
constexpr char FORM_RENDERER_PROCESS_ON_ADD_SURFACE[] = "ohos.extra.param.key.process_on_add_surface";
constexpr char FORM_RENDER_STATE[] = "ohos.extra.param.key.form_render_state";
constexpr const char* FORM_STATUS_DATA = "form_status_data";
const std::string FORM_COMPONENT_ID_1 = "111111";
const std::string FORM_COMPONENT_ID_2 = "222222";
const std::string FORM_COMPONENT_ID_3 = "333333";
const std::string CHECK_KEY = "CHECK_KEY";
constexpr double FORM_WIDTH = 100.0f;
constexpr double FORM_HEIGHT = 100.0f;
constexpr double FORM_VIEW_SCALE = 1.0f;
constexpr double FORM_WIDTH_2 = 200.0f;
constexpr double FORM_HEIGHT_2 = 200.0f;
} // namespace
class FormRenderTest : public testing::Test {
public:
    static void SetUpTestCase()
    {
        NG::MockPipelineContext::SetUp();
    }

    static void TearDownTestCase()
    {
        NG::MockPipelineContext::TearDown();
    }

    std::shared_ptr<FormRenderer> CreateFormRenderer(const std::string &test);
};

std::shared_ptr<FormRenderer> GetInstance(std::string eventName)
{
    auto eventRunner = OHOS::AppExecFwk::EventRunner::Create(eventName);
    if (!eventRunner) {
        return nullptr;
    }
    auto eventHandler = std::make_shared<OHOS::AppExecFwk::EventHandler>(eventRunner);
    auto formRendererGroup = FormRendererGroup::Create(nullptr, nullptr, eventHandler);
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formRendererGroup->AddForm(want, formJsInfo);
    return formRendererGroup->formRenderer_;
}

/**
 * @tc.name: FormRenderTest001
 * @tc.desc: test AddForm -> UpdateForm -> ReloadForm -> DeleteForm(comp_id) -> DeleteForm
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest001, TestSize.Level0)
{
    /**
     * @tc.steps: step1. create formRenderGroup and prepare want
     * @tc.expected: step1. formRenderGroup is created successfully
     */
    std::weak_ptr<OHOS::AppExecFwk::EventHandler> emptyHandler;
    auto formRendererGroup = FormRendererGroup::Create(nullptr, nullptr, emptyHandler);
    EXPECT_TRUE(formRendererGroup);
    bool isEmpty = formRendererGroup->IsFormRequestsEmpty();
    EXPECT_TRUE(isEmpty);
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_WIDTH_KEY, FORM_WIDTH);
    want.SetParam(FORM_HEIGHT_KEY, FORM_HEIGHT);
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, true);
    want.SetParam(FORM_RENDER_STATE, true);
    OHOS::AppExecFwk::FormJsInfo formJsInfo;

    /**
     * @tc.steps: step2. call AddForm
     * @tc.expected: step2. formRenderer is created successfully and added to the formRendererGroup
     */
    // formRenderer->uiContent_ is null, so formRenderer->AddForm will not be called
    formRendererGroup->AddForm(want, formJsInfo);
    EXPECT_TRUE(formRendererGroup->formRenderer_ != nullptr);
    isEmpty = formRendererGroup->IsFormRequestsEmpty();
    formRendererGroup->UpdateConfiguration(nullptr);
    EXPECT_FALSE(isEmpty);


    /**
     * @tc.steps: step3. call formRenderer's AddForm
     * @tc.expected: step3. uiContent's relevant methods are called & formRenderer's property are set
     */
    auto formRenderer = formRendererGroup->formRenderer_;
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormWidth(FORM_WIDTH)).Times(Exactly(2));
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormHeight(FORM_HEIGHT)).Times(Exactly(2));
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormViewScale(FORM_WIDTH, FORM_HEIGHT,
        FORM_VIEW_SCALE)).Times(Exactly(2));
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormSharedImage(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormData(_)).WillOnce(Return());

    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())),
        PreInitializeForm(An<OHOS::Rosen::Window *>(), "", _, _)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), RunFormPage()).Times(Exactly(1));

    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetActionEventHandler(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetErrorEventHandler(_)).WillOnce(Return());
    std::string surfaceNodeName = "ArkTSCardNode";
    struct Rosen::RSSurfaceNodeConfig surfaceNodeConfig = { .SurfaceNodeName = surfaceNodeName };
    std::shared_ptr<Rosen::RSSurfaceNode> rsNode = OHOS::Rosen::RSSurfaceNode::Create(surfaceNodeConfig, true);
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), GetFormRootNode())
        .Times(Exactly(2))
        .WillOnce(Return(rsNode));
    // call AddForm manually
    formRenderer->AddForm(want, formJsInfo);
    EXPECT_EQ(formRenderer->allowUpdate_, true);
    EXPECT_EQ(formRenderer->width_, FORM_WIDTH);
    EXPECT_EQ(formRenderer->height_, FORM_HEIGHT);

    /**
     * @tc.steps: step4. add another formRenderer
     * @tc.expected: step4. the formRenderer is created successfully and added to the formRendererGroup
     */
    OHOS::AAFwk::Want want2;
    want2.SetParam(FORM_WIDTH_KEY, FORM_WIDTH);
    want2.SetParam(FORM_HEIGHT_KEY, FORM_HEIGHT);
    want2.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_2);
    want2.SetParam(FORM_RENDERER_ALLOW_UPDATE, true);
    want2.SetParam(FORM_RENDER_STATE, true);
    formRendererGroup->AddForm(want2, formJsInfo);
    auto formRenderer2 = formRendererGroup->formRenderer_;
    formRenderer2->OnActionEvent("");
    formRenderer2->OnError("", "");
    formRenderer2->OnSurfaceChange(0.0f, 0.0f);

    /**
     * @tc.steps: step5. call formRenderer's UpdateForm
     * @tc.expected: step5. uiContent's relevant methods are called
     */
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormSharedImage(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormData(_)).WillOnce(Return());
    formRendererGroup->UpdateForm(formJsInfo);

    /**
     * @tc.steps: step6. call formRenderer's ReloadForm
     * @tc.expected: step6. uiContent's relevant methods are called
     */
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), ReloadForm(_)).WillOnce(Return());
    formRendererGroup->ReloadForm(formJsInfo);

    /**
     * @tc.steps: step7. delete formRenderer whose compId not exists
     * @tc.expected: step7. delete fail
     */
    formRendererGroup->DeleteForm(FORM_COMPONENT_ID_3);

    /**
     * @tc.steps: step8. delete formRenderer whose compId exists
     * @tc.expected: step8. delete successfully
     */
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), Destroy()).WillOnce(Return());
    // delete formRenderer that compId exists
    formRendererGroup->DeleteForm(FORM_COMPONENT_ID_1);

    /**
     * @tc.steps: step9. delete all formRenderers
     * @tc.expected: step9. delete successfully
     */
    formRendererGroup->DeleteForm();
}

/**
 * @tc.name: FormRenderTest002
 * @tc.desc: delegate & dispatcher is not null
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest002, TestSize.Level0)
{
    /**
     * @tc.steps: step1. create formRenderGroup and add new formRenderer with delegate & dispatcher
     * @tc.expected: step1. formRenderGroup is created successfully and the formRenderer is added to the
     * formRendererGroup
     */
    auto eventRunner = OHOS::AppExecFwk::EventRunner::Create("formRenderTest002");
    ASSERT_TRUE(eventRunner);
    auto eventHandler = std::make_shared<OHOS::AppExecFwk::EventHandler>(eventRunner);
    auto formRendererGroup = FormRendererGroup::Create(nullptr, nullptr, eventHandler);
    EXPECT_TRUE(formRendererGroup);
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formRendererGroup->AddForm(want, formJsInfo);
    auto formRenderer = formRendererGroup->formRenderer_;;
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);

    /**
     * @tc.steps: step2. register callback for rendererDelegate
     */
    std::string onSurfaceCreateKey;
    auto onSurfaceCreate = [&onSurfaceCreateKey](const std::shared_ptr<Rosen::RSSurfaceNode> & /* surfaceNode */,
                               const OHOS::AppExecFwk::FormJsInfo & /* info */,
                               const AAFwk::Want & /* want */) -> int32_t {
        onSurfaceCreateKey = CHECK_KEY;
        return ERR_OK;
    };
    renderDelegate->SetSurfaceCreateEventHandler(std::move(onSurfaceCreate));

    std::string onActionEventKey;
    auto onAction = [&onActionEventKey](const std::string& /* action */) { onActionEventKey = CHECK_KEY; };
    renderDelegate->SetActionEventHandler(std::move(onAction));

    std::string onErrorEventKey;
    auto onError = [&onErrorEventKey](
                       const std::string& /* code */, const std::string& /* msg */) { onErrorEventKey = CHECK_KEY; };
    renderDelegate->SetErrorEventHandler(std::move(onError));

    std::string onSurfaceChangeEventKey;
    auto onSurfaceChange = [&onSurfaceChangeEventKey](float /* width */,
                        float /* height */, float /* borderWidth */) { onSurfaceChangeEventKey = CHECK_KEY; };
    renderDelegate->SetSurfaceChangeEventHandler(std::move(onSurfaceChange));

    /**
     * @tc.steps: step3. call formRenderer's AddForm
     * @tc.expected: step3. onSurfaceCreate has been called
     */
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormWidth(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormHeight(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormSharedImage(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormData(_)).WillOnce(Return());

    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())),
        PreInitializeForm(An<OHOS::Rosen::Window *>(), "", _, _)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), RunFormPage()).Times(Exactly(1));

    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetActionEventHandler(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetErrorEventHandler(_)).WillOnce(Return());
    sptr<IRemoteObject> connectToRender = new (std::nothrow) AppExecFwk::MockFormIRemoteObject();
    auto rsUIDirector = Rosen::RSUIDirector::Create(connectToRender);
    std::string surfaceNodeName = "ArkTSCardNode";
    struct Rosen::RSSurfaceNodeConfig surfaceNodeConfig = { .SurfaceNodeName = surfaceNodeName };
    std::shared_ptr<Rosen::RSSurfaceNode> rsNode =
        Rosen::RSSurfaceNode::Create(surfaceNodeConfig, true, rsUIDirector->GetRSUIContext());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), GetFormRootNode()).WillRepeatedly(Return(rsNode));
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), Foreground()).WillOnce(Return());
    formRenderer->AddForm(want, formJsInfo);
    EXPECT_EQ(onSurfaceCreateKey, CHECK_KEY);

    /**
     * @tc.steps: step4. call formRenderer's OnActionEvent & OnErrorEvent
     * @tc.expected: step4. onAction & onError have been called
     */
    formRenderer->OnActionEvent("");
    EXPECT_EQ(onActionEventKey, CHECK_KEY);
    formRenderer->OnError("", "");
    EXPECT_EQ(onErrorEventKey, CHECK_KEY);

    /**
     * @tc.steps: step5. Test surface change
     * @tc.expected: step5. onSurfaceChange & uiContent.OnFormSurfaceChange has been called
     */
    auto formRendererDispatcher = formRenderer->formRendererDispatcherImpl_;
    EXPECT_TRUE(formRendererDispatcher);
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormWidth(FORM_WIDTH_2)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormHeight(FORM_HEIGHT_2)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), OnFormSurfaceChange(FORM_WIDTH_2, FORM_HEIGHT_2,
        _, _)).WillOnce(Return());
    OHOS::AppExecFwk::FormSurfaceInfo formSurfaceInfo;
    formSurfaceInfo.width = FORM_WIDTH_2;
    formSurfaceInfo.height = FORM_HEIGHT_2;
    formRendererDispatcher->DispatchSurfaceChangeEvent(formSurfaceInfo);
    std::this_thread::sleep_for(std::chrono::seconds(1));
    EXPECT_EQ(onSurfaceChangeEventKey, CHECK_KEY);
    // formRenderer is null
    formRendererDispatcher->formRenderer_.reset();
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormWidth(FORM_WIDTH_2)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormHeight(FORM_HEIGHT_2)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), OnFormSurfaceChange(FORM_WIDTH_2, FORM_HEIGHT_2,
        _, _)).WillOnce(Return());
    onSurfaceChangeEventKey = "";
    formRendererDispatcher->DispatchSurfaceChangeEvent(formSurfaceInfo);
    std::this_thread::sleep_for(std::chrono::seconds(1));
    EXPECT_NE(onSurfaceChangeEventKey, CHECK_KEY);

    /**
     * @tc.steps: step6. Test pointer event
     * @tc.expected: step4. uiContent.ProcessPointerEvent has been called
     */
    std::shared_ptr<OHOS::MMI::PointerEvent> event;
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), ProcessPointerEvent(event))
        .WillOnce(Return(true));
    SerializedGesture serializedGesture;
    formRendererDispatcher->DispatchPointerEvent(event, serializedGesture);
    std::this_thread::sleep_for(std::chrono::seconds(1));
}

/**
 * @tc.name: FormRenderTest003
 * @tc.type: FUNC
 * Function: OnActionEvent,SetActionEventHandler
 **@tc.desc: 1. system running normally
 *           2. test FormRendererDelegateImpl
 */
HWTEST_F(FormRenderTest, FormRenderTest003, TestSize.Level0)
{
    std::string action = "action";
    auto fun = [](const std::string&) {};
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    renderDelegate->SetActionEventHandler(nullptr);
    EXPECT_EQ(renderDelegate->OnActionEvent(action), ERR_INVALID_DATA);
    renderDelegate->SetActionEventHandler(fun);
    EXPECT_EQ(renderDelegate->OnActionEvent(action), ERR_OK);
}

/**
 * @tc.name: FormRenderTest004
 * @tc.type: FUNC
 * Function: OnError,SetErrorEventHandler
 **@tc.desc: 1. system running normally
 *           2. test FormRendererDelegateImpl
 */
HWTEST_F(FormRenderTest, FormRenderTest004, TestSize.Level0)
{
    std::string code = "code";
    std::string msg = "msg";
    auto fun = [](const std::string&, const std::string&) {};
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    renderDelegate->SetErrorEventHandler(nullptr);
    EXPECT_EQ(renderDelegate->OnError(code, msg), ERR_APPEXECFWK_FORM_COMMON_CODE);
    renderDelegate->SetErrorEventHandler(fun);
    EXPECT_EQ(renderDelegate->OnError(code, msg), ERR_OK);
}

/**
 * @tc.name: FormRenderTest005
 * @tc.type: FUNC
 * Function: OnSurfaceChange,SetSurfaceChangeEventHandler
 **@tc.desc: 1. system running normally
 *           2. test FormRendererDelegateImpl
 */
HWTEST_F(FormRenderTest, FormRenderTest005, TestSize.Level0)
{
    float width = 1.1;
    float height = 2.2;
    auto fun = [](float, float, float) {};
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    renderDelegate->SetSurfaceChangeEventHandler(nullptr);
    EXPECT_EQ(renderDelegate->OnSurfaceChange(width, height), ERR_INVALID_DATA);
    renderDelegate->SetSurfaceChangeEventHandler(fun);
    EXPECT_EQ(renderDelegate->OnSurfaceChange(width, height), ERR_OK);
}

/**
 * @tc.name: FormRenderTest006
 * @tc.type: FUNC
 * Function: OnSurfaceDetach,SetSurfaceDetachEventHandler
 **@tc.desc: 1. system running normally
 *           2. test FormRendererDelegateImpl
 */
HWTEST_F(FormRenderTest, FormRenderTest006, TestSize.Level0)
{
    uint64_t surfaceId = 1;
    auto fun = []() {};
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    renderDelegate->SetSurfaceDetachEventHandler(nullptr);
    EXPECT_EQ(renderDelegate->OnSurfaceDetach(surfaceId), ERR_APPEXECFWK_FORM_COMMON_CODE);
    renderDelegate->SetSurfaceDetachEventHandler(fun);
    EXPECT_EQ(renderDelegate->OnSurfaceDetach(surfaceId), ERR_OK);
}

/**
 * @tc.name: FormRenderTest007
 * @tc.type: FUNC
 * Function: OnFormLinkInfoUpdate,SetFormLinkInfoUpdateHandler
 **@tc.desc: 1. system running normally
 *           2. test FormRendererDelegateImpl
 */
HWTEST_F(FormRenderTest, FormRenderTest007, TestSize.Level0)
{
    std::vector<std::string> formLinkInfos;
    auto fun = [](const std::vector<std::string>&) {};
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    renderDelegate->SetFormLinkInfoUpdateHandler(nullptr);
    EXPECT_EQ(renderDelegate->OnFormLinkInfoUpdate(formLinkInfos), ERR_INVALID_DATA);
    renderDelegate->SetFormLinkInfoUpdateHandler(fun);
    EXPECT_EQ(renderDelegate->OnFormLinkInfoUpdate(formLinkInfos), ERR_OK);
}

/**
 * @tc.name: FormRenderTest008
 * @tc.type: FUNC
 * Function: OnGetRectRelativeToWindow,SetGetRectRelativeToWindowHandler
 **@tc.desc: 1. system running normally
 *           2. test FormRendererDelegateImpl
 */
HWTEST_F(FormRenderTest, FormRenderTest008, TestSize.Level0)
{
    AccessibilityParentRectInfo parentRectInfo;
    parentRectInfo.top = 50;
    parentRectInfo.left = 50;
    auto fun = [](AccessibilityParentRectInfo&) {};
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    renderDelegate->SetGetRectRelativeToWindowHandler(nullptr);
    EXPECT_EQ(renderDelegate->OnGetRectRelativeToWindow(parentRectInfo), ERR_INVALID_DATA);
    renderDelegate->SetGetRectRelativeToWindowHandler(fun);
    EXPECT_EQ(renderDelegate->OnGetRectRelativeToWindow(parentRectInfo), ERR_OK);
}

/**
 * @tc.name: FormRenderTest010
 * @tc.desc: test RunFormPage
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest010, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest010");
    ASSERT_TRUE(formRenderer);
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    formRenderer->RunFormPage(want, formJsInfo);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->RunFormPage(want, formJsInfo);
    want.SetParam(FORM_STATUS_DATA, true);
    formRenderer->RunFormPage(want, formJsInfo);
}

/**
 * @tc.name: FormRenderTest011
 * @tc.desc: test OnFormLinkInfoUpdate
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest011, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest011");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    std::vector<std::string> cachedInfos = formRenderer->cachedInfos_;
    formRenderer->OnFormLinkInfoUpdate(cachedInfos);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    formRenderer->formRendererDelegate_ = renderDelegate;
    EXPECT_TRUE(formRenderer->formRendererDelegate_);
    formRenderer->OnFormLinkInfoUpdate(cachedInfos);
}

/**
 * @tc.name: FormRenderTest012
 * @tc.desc: test ResetRenderDelegate
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest012, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest012");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
}

/**
 * @tc.name: FormRenderTest013
 * @tc.desc: test UpdateConfiguration
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest013, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest013");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->UpdateConfiguration(nullptr);
}

/**
 * @tc.name: FormRenderTest014
 * @tc.desc: test OnRemoteDied
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest014, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest014");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    FormRenderDelegateRecipient::RemoteDiedHandler handler = [](){};
    auto formRenderDelegateRecipient = new FormRenderDelegateRecipient(handler);
    formRenderDelegateRecipient->OnRemoteDied(nullptr);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    formRenderDelegateRecipient->OnRemoteDied(renderDelegate->AsObject());
}

/**
 * @tc.name: FormRenderTest015
 * @tc.desc: test GetRectRelativeToWindow
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest015, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest015");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    AccessibilityParentRectInfo parentRectInfo;
    parentRectInfo.top = 0;
    parentRectInfo.left = 0;
    formRenderer->GetRectRelativeToWindow(parentRectInfo);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    formRenderer->formRendererDelegate_ = renderDelegate;
    EXPECT_TRUE(formRenderer->formRendererDelegate_);
    formRenderer->GetRectRelativeToWindow(parentRectInfo);
}

/**
 * @tc.name: FormRenderTest016
 * @tc.desc: test RecycleForm
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest016, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest016");
    ASSERT_TRUE(formRenderer);
    std::string statusData;
    formRenderer->RecycleForm(statusData);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->RecycleForm(statusData);
}

/**
 * @tc.name: FormRenderTest017
 * @tc.desc: test RecoverForm
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest017, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest017");
    ASSERT_TRUE(formRenderer);
    const std::string statusData = "";
    formRenderer->RecoverForm(statusData);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->RecoverForm(statusData);
}

/**
 * @tc.name: FormRenderTest018
 * @tc.desc: test PreInitAddForm
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest018, TestSize.Level1)
{
    auto formRenderer = GetInstance("formRenderTest018");
    ASSERT_TRUE(formRenderer);

    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    formRenderer->PreInitAddForm(want, formJsInfo);
    std::string url = "";
    formRenderer->ReloadForm(url);
    formRenderer->UpdateForm(formJsInfo);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->PreInitAddForm(want, formJsInfo);
}

/**
 * @tc.name: FormRenderTest019
 * @tc.desc: test AttachForm
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest019, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest019");
    ASSERT_TRUE(formRenderer);
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    formRenderer->AttachForm(want, formJsInfo);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->AttachForm(want, formJsInfo);
}

/**
 * @tc.name: FormRenderTest020
 * @tc.desc: test AttachUIContent
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest020, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest020");
    ASSERT_TRUE(formRenderer);
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    
    std::string transparentColor = "#00000000";
    std::string transparentColor1 = "#00FFFFFF";
    want.SetParam(OHOS::AppExecFwk::Constants::PARAM_FORM_TRANSPARENCY_KEY, transparentColor);
    formRenderer->backgroundColor_ = transparentColor1;
    formRenderer->renderingMode_ = OHOS::AppExecFwk::Constants::RenderingMode::SINGLE_COLOR;
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormBackgroundColor(transparentColor)).Times(1);
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormBackgroundColor(transparentColor1))
        .Times(1);
    formRenderer->AttachUIContent(want, formJsInfo);
}

/**
 * @tc.name: FormRenderTest021
 * @tc.desc: test OnSurfaceReuse
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest021, TestSize.Level0)
{
    auto eventRunner = OHOS::AppExecFwk::EventRunner::Create("formRenderTest021");
    ASSERT_TRUE(eventRunner);
    auto eventHandler = std::make_shared<OHOS::AppExecFwk::EventHandler>(eventRunner);
    auto formRendererGroup = FormRendererGroup::Create(nullptr, nullptr, eventHandler);
    EXPECT_TRUE(formRendererGroup);
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formRendererGroup->AddForm(want, formJsInfo);
    auto formRenderer = formRendererGroup->formRenderer_;
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->formRendererDispatcherImpl_ =
        new FormRendererDispatcherImpl(formRenderer->uiContent_, nullptr, eventHandler);
    formRenderer->formRendererDelegate_ = renderDelegate;
    formRenderer->OnSurfaceReuse(formJsInfo);
    std::string surfaceNodeName = "ArkTSCardNode";
    struct Rosen::RSSurfaceNodeConfig surfaceNodeConfig = { .SurfaceNodeName = surfaceNodeName };
    std::shared_ptr<Rosen::RSSurfaceNode> rsNode = OHOS::Rosen::RSSurfaceNode::Create(surfaceNodeConfig, true);
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), GetFormRootNode()).WillOnce(Return(rsNode));
    formRenderer->OnSurfaceReuse(formJsInfo);

    sptr<MockFormRenderDelegateStub> renderDelegateStub = new MockFormRenderDelegateStub();
    formRenderer->formRendererDelegate_ = renderDelegateStub;
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), GetFormRootNode()).WillRepeatedly(Return(rsNode));
    EXPECT_CALL(*renderDelegateStub, OnSurfaceReuse(_, _, _)).WillOnce(Return(ERR_OK));
    EXPECT_CALL(*renderDelegateStub, OnSurfaceCreate(_, _, _)).Times(0);
    formRenderer->OnSurfaceReuse(formJsInfo);

    EXPECT_CALL(*renderDelegateStub, OnSurfaceReuse(_, _, _))
        .WillOnce(Return(ERR_APPEXECFWK_FORM_SURFACE_NODE_NOT_FOUND));
    EXPECT_CALL(*renderDelegateStub, OnSurfaceCreate(_, _, _)).Times(1);
    formRenderer->OnSurfaceReuse(formJsInfo);
}

/**
 * @tc.name: FormRenderTest022
 * @tc.desc: test OnSurfaceDetach
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest022, TestSize.Level1)
{
    auto eventRunner = OHOS::AppExecFwk::EventRunner::Create("formRenderTest022");
    ASSERT_TRUE(eventRunner);
    auto eventHandler = std::make_shared<OHOS::AppExecFwk::EventHandler>(eventRunner);
    auto formRendererGroup = FormRendererGroup::Create(nullptr, nullptr, eventHandler);
    EXPECT_TRUE(formRendererGroup);
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formRendererGroup->AddForm(want, formJsInfo);
    auto formRenderer = formRendererGroup->formRenderer_;
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->formRendererDelegate_ = renderDelegate;
    formRenderer->OnSurfaceDetach();
    std::string surfaceNodeName = "ArkTSCardNode";
    struct Rosen::RSSurfaceNodeConfig surfaceNodeConfig = { .SurfaceNodeName = surfaceNodeName };
    std::shared_ptr<Rosen::RSSurfaceNode> rsNode = OHOS::Rosen::RSSurfaceNode::Create(surfaceNodeConfig, true);
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), GetFormRootNode()).Times(Exactly(2)).
        WillOnce(Return(rsNode));
    formRenderer->OnSurfaceDetach();
}

/**
* @tc.name: FormRenderTest023
* @tc.desc: test SetVisibleChange
* @tc.type: FUNC
*/
HWTEST_F(FormRenderTest, FormRenderTest023, TestSize.Level0)
{
    auto formRenderer = GetInstance("formRenderTest023");
    ASSERT_TRUE(formRenderer);
    formRenderer->SetVisibleChange(true);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->SetVisibleChange(true);
}


/**
* @tc.name: FormRenderTest024
* @tc.desc: test SetVisibleChange
* @tc.type: FUNC
*/
HWTEST_F(FormRenderTest, FormRenderTest024, TestSize.Level1)
{
    auto formRenderer = GetInstance("formRenderTest024");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->SetVisibleChange(true);
}

/**
* @tc.name: FormRenderTest025
* @tc.desc: test UpdateFormSize
* @tc.type: FUNC
*/
HWTEST_F(FormRenderTest, FormRenderTest025, TestSize.Level1)
{
    auto formRenderer = GetInstance("formRenderTest025");
    ASSERT_TRUE(formRenderer);
    float borderWidth = 1.0f;
    float width = 1.0f;
    float height = 1.0f;
    float formViewScale = 1.0f;
    formRenderer->UpdateFormSize(width, height, borderWidth, formViewScale);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->UpdateFormSize(width, height, borderWidth, formViewScale);
}

/**
* @tc.name: FormRenderTest026
* @tc.desc: test SetRenderGroupEnableFlag
* @tc.type: FUNC
*/
HWTEST_F(FormRenderTest, FormRenderTest026, TestSize.Level1)
{
    auto formRenderer = GetInstance("FormRenderTest026");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    formRenderer->SetRenderGroupEnableFlag(true);
}

/**
* @tc.name: FormRenderTest030
* @tc.desc: test IsManagerDelegateValid
* @tc.type: FUNC
*/
HWTEST_F(FormRenderTest, FormRenderTest030, TestSize.Level1)
{
    auto formRenderer = GetInstance("formRenderTest030");
    ASSERT_TRUE(formRenderer);
    OHOS::AAFwk::Want want;
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    bool res = formRenderer->IsManagerDelegateValid(want);
    EXPECT_EQ(res, true);
}

HWTEST_F(FormRenderTest, FormRenderTest033, TestSize.Level1)
{
    auto eventRunner = OHOS::AppExecFwk::EventRunner::Create("FormRenderTest033");
    ASSERT_TRUE(eventRunner);
    auto eventHandler = std::make_shared<OHOS::AppExecFwk::EventHandler>(eventRunner);
    auto formRendererGroup = FormRendererGroup::Create(nullptr, nullptr, eventHandler);
    EXPECT_TRUE(formRendererGroup);
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formRendererGroup->AddForm(want, formJsInfo);
    auto formRenderer = formRendererGroup->formRenderer_;;
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);

    OHOS::AppExecFwk::FormJsInfo newFormJsInfo;
    auto onSurfaceCreate = [&newFormJsInfo](const std::shared_ptr<Rosen::RSSurfaceNode> & /* surfaceNode */,
                               const OHOS::AppExecFwk::FormJsInfo &info,
                               const AAFwk::Want & /* want */) -> int32_t {
        newFormJsInfo = info;
        return ERR_OK;
    };
    renderDelegate->SetSurfaceCreateEventHandler(std::move(onSurfaceCreate));

    formJsInfo.uiSyntax = OHOS::AppExecFwk::FormType::ETS;
    formJsInfo.formData = "testData";
    formJsInfo.formId = 10;
    formRenderer->OnSurfaceCreate(formJsInfo, want);
    EXPECT_EQ(newFormJsInfo.formData, "");
}

std::shared_ptr<FormRenderer> FormRenderTest::CreateFormRenderer(const std::string &threadName)
{
    auto eventRunner = OHOS::AppExecFwk::EventRunner::Create(threadName);
    if (!eventRunner) {
        return nullptr;
    }
    auto eventHandler = std::make_shared<OHOS::AppExecFwk::EventHandler>(eventRunner);
    auto formRenderer = std::make_shared<FormRenderer>(nullptr, nullptr, eventHandler);
    return formRenderer;
}

/**
 * @tc.name: FormRenderTestSetUIContentProperty001
 * @tc.desc: test SetUIContentProperty
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTestSetUIContentProperty001, TestSize.Level0)
{
    auto formRenderer = CreateFormRenderer("FormRenderTestSetUIContentProperty001");
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormRenderingMode(_)).Times(0);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormEnableBlurBackground(_)).Times(0);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormBackgroundColor(_)).Times(0);
    OHOS::AAFwk::Want want;
    formRenderer->SetUIContentProperty(want);
}

/**
 * @tc.name: FormRenderTestSetUIContentProperty002
 * @tc.desc: test SetUIContentProperty
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTestSetUIContentProperty002, TestSize.Level0)
{
    auto formRenderer = CreateFormRenderer("FormRenderTestSetUIContentProperty002");
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);

    formRenderer->renderingMode_ = AppExecFwk::Constants::RenderingMode::SINGLE_COLOR;
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormRenderingMode(_)).Times(Exactly(1));
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormEnableBlurBackground(_)).Times(0);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormBackgroundColor(_)).Times(Exactly(1));
    OHOS::AAFwk::Want want;
    formRenderer->SetUIContentProperty(want);
}

/**
 * @tc.name: FormRenderTestSetUIContentProperty003
 * @tc.desc: test SetUIContentProperty
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTestSetUIContentProperty003, TestSize.Level0)
{
    auto formRenderer = CreateFormRenderer("FormRenderTestSetUIContentProperty003");
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);

    formRenderer->enableBlurBackground_ = true;
    formRenderer->deleteBackgroundImage_ = true;
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormRenderingMode(_)).Times(0);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormEnableBlurBackground(_)).Times(Exactly(1));
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormBackgroundColor(_)).Times(Exactly(1));
    OHOS::AAFwk::Want want;
    formRenderer->SetUIContentProperty(want);
}

/**
 * @tc.name: FormRenderTestSetUIContentProperty004
 * @tc.desc: test SetUIContentProperty
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTestSetUIContentProperty004, TestSize.Level0)
{
    auto formRenderer = CreateFormRenderer("FormRenderTestSetUIContentProperty004");
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);

    formRenderer->enableBlurBackground_ = true;
    formRenderer->deleteBackgroundImage_ = false;
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormRenderingMode(_)).Times(0);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormEnableBlurBackground(_)).Times(Exactly(1));
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormBackgroundColor(_)).Times(Exactly(1));
    OHOS::AAFwk::Want want;
    formRenderer->SetUIContentProperty(want);
}

/**
 * @tc.name: FormRenderTestSetUIContentProperty005
 * @tc.desc: test SetUIContentProperty
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTestSetUIContentProperty005, TestSize.Level0)
{
    auto formRenderer = CreateFormRenderer("FormRenderTestSetUIContentProperty005");
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);

    formRenderer->enableBlurBackground_ = false;
    formRenderer->deleteBackgroundImage_ = true;
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormRenderingMode(_)).Times(0);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormEnableBlurBackground(_)).Times(Exactly(1));
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormBackgroundColor(_)).Times(Exactly(1));
    OHOS::AAFwk::Want want;
    formRenderer->SetUIContentProperty(want);
}

/**
 * @tc.name: FormRenderTestSetUIContentProperty006
 * @tc.desc: test SetUIContentProperty
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTestSetUIContentProperty006, TestSize.Level0)
{
    auto formRenderer = CreateFormRenderer("FormRenderTestSetUIContentProperty006");
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);

    OHOS::AAFwk::Want want;
    const std::string transparentColor = "#00000000";
    want.SetParam(OHOS::AppExecFwk::Constants::PARAM_FORM_TRANSPARENCY_KEY, transparentColor);
    formRenderer->renderingMode_ = AppExecFwk::Constants::RenderingMode::FULL_COLOR;
    formRenderer->enableBlurBackground_ = false;
    formRenderer->deleteBackgroundImage_ = true;
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormRenderingMode(_)).Times(0);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormEnableBlurBackground(_)).Times(Exactly(1));
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormBackgroundColor(_)).Times(Exactly(1));
    formRenderer->SetUIContentProperty(want);
}

/**
 * @tc.name: FormRenderTestSetUIContentProperty007
 * @tc.desc: test SetUIContentProperty
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTestSetUIContentProperty007, TestSize.Level0)
{
    auto formRenderer = CreateFormRenderer("FormRenderTestSetUIContentProperty007");
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);

    OHOS::AAFwk::Want want;
    const std::string transparentColor = "#00000000";
    want.SetParam(OHOS::AppExecFwk::Constants::PARAM_FORM_TRANSPARENCY_KEY, transparentColor);
    formRenderer->renderingMode_ = AppExecFwk::Constants::RenderingMode::FULL_COLOR;
    formRenderer->enableBlurBackground_ = false;
    formRenderer->deleteBackgroundImage_ = false;
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormRenderingMode(_)).Times(0);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormEnableBlurBackground(_)).Times(0);
    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), SetFormBackgroundColor(_)).Times(Exactly(1));
    formRenderer->SetUIContentProperty(want);
}

/**
 * @tc.name: FormRenderTest_SetUiContentParams_001
 * @tc.desc: test SetUiContentParams
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest_SetUiContentParams_001, TestSize.Level0)
{
    auto eventRunner = OHOS::AppExecFwk::EventRunner::Create("FormRenderTest_SetUiContentParams_001");
    ASSERT_TRUE(eventRunner);
    auto eventHandler = std::make_shared<OHOS::AppExecFwk::EventHandler>(eventRunner);
    auto formRendererGroup = FormRendererGroup::Create(nullptr, nullptr, eventHandler);
    EXPECT_TRUE(formRendererGroup);
    OHOS::AAFwk::Want want;
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, false);
    want.SetParam(FORM_RENDER_STATE, true);
    sptr<FormRendererDelegateImpl> renderDelegate = new FormRendererDelegateImpl();
    want.SetParam(FORM_RENDERER_PROCESS_ON_ADD_SURFACE, renderDelegate->AsObject());
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formRendererGroup->AddForm(want, formJsInfo);
    auto formRenderer = formRendererGroup->formRenderer_;
    EXPECT_TRUE(formRenderer);
    OHOS::AAFwk::Want renderWant;
    formRenderer->SetUiContentParams(renderWant);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);
    std::string transparentColor = "#FFFFFFFF";
    renderWant.SetParam(OHOS::AppExecFwk::Constants::PARAM_FORM_TRANSPARENCY_KEY, transparentColor);
    renderWant.SetParam(OHOS::AppExecFwk::Constants::PARAM_FORM_ENABLE_BLUR_BACKGROUND_KEY, true);
    formRenderer->SetUiContentParams(renderWant);
}

/**
 * @tc.name: FormRenderTest_UpdateConfiguration_001
 * @tc.desc: test SetUIContentProperty
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderTest_UpdateConfiguration_001, TestSize.Level0)
{
    auto formRenderer = CreateFormRenderer("FormRenderTest_UpdateConfiguration_001");
    EXPECT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    EXPECT_TRUE(formRenderer->uiContent_);

    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), UpdateConfiguration(_)).Times(0);
    formRenderer->UpdateConfiguration(nullptr);

    EXPECT_CALL(*((MockUIContent *)(formRenderer->uiContent_.get())), UpdateConfiguration(_)).Times(Exactly(1));
    std::shared_ptr<AppExecFwk::Configuration> config = std::make_shared<AppExecFwk::Configuration>();
    formRenderer->UpdateConfiguration(config);
}

/**
 * @tc.name: FormRenderPreInitUIContent_IsSupportMoreImages_001
 * @tc.desc: Verify PreInitUIContent sets FORM_MULTI_IMAGE_CACHE_THRESHOLD when isSupportMoreImages=true.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderPreInitUIContent_IsSupportMoreImages_001, TestSize.Level1)
{
    auto formRenderer = CreateFormRenderer("PreInitMoreImages001");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    ASSERT_TRUE(formRenderer->uiContent_);
    formRenderer->allowUpdate_ = true;
    formRenderer->width_ = FORM_WIDTH;
    formRenderer->height_ = FORM_HEIGHT;

    OHOS::AAFwk::Want want;
    want.SetParam(FORM_WIDTH_KEY, FORM_WIDTH);
    want.SetParam(FORM_HEIGHT_KEY, FORM_HEIGHT);
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, true);
    want.SetParam(FORM_RENDER_STATE, true);
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formJsInfo.isSupportMoreImages = true;

    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormWidth(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormHeight(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormImageCacheThreshold(
        FORM_MULTI_IMAGE_CACHE_THRESHOLD)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormSharedImage(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormData(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())),
        PreInitializeForm(An<OHOS::Rosen::Window*>(), _, _, _)).WillOnce(Return());
    std::string surfaceNodeName = "ArkTSCardNode";
    struct Rosen::RSSurfaceNodeConfig surfaceNodeConfig = { .SurfaceNodeName = surfaceNodeName };
    std::shared_ptr<Rosen::RSSurfaceNode> rsNode = OHOS::Rosen::RSSurfaceNode::Create(surfaceNodeConfig, true);
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), GetFormRootNode()).WillOnce(Return(rsNode));
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormViewScale(_, _, _)).WillOnce(Return());
    formRenderer->PreInitUIContent(want, formJsInfo);
}

/**
 * @tc.name: FormRenderPreInitUIContent_IsSupportMoreImages_002
 * @tc.desc: Verify PreInitUIContent sets DEFAULT_FORM_SHARED_IMAGE_CACHE_THRESHOLD when isSupportMoreImages=false.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderPreInitUIContent_IsSupportMoreImages_002, TestSize.Level1)
{
    auto formRenderer = CreateFormRenderer("PreInitMoreImages002");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    ASSERT_TRUE(formRenderer->uiContent_);
    formRenderer->allowUpdate_ = true;
    formRenderer->width_ = FORM_WIDTH;
    formRenderer->height_ = FORM_HEIGHT;

    OHOS::AAFwk::Want want;
    want.SetParam(FORM_WIDTH_KEY, FORM_WIDTH);
    want.SetParam(FORM_HEIGHT_KEY, FORM_HEIGHT);
    want.SetParam(FORM_RENDERER_COMP_ID, FORM_COMPONENT_ID_1);
    want.SetParam(FORM_RENDERER_ALLOW_UPDATE, true);
    want.SetParam(FORM_RENDER_STATE, true);
    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formJsInfo.isSupportMoreImages = false;

    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormWidth(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormHeight(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormImageCacheThreshold(
        DEFAULT_FORM_SHARED_IMAGE_CACHE_THRESHOLD)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormSharedImage(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormData(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())),
        PreInitializeForm(An<OHOS::Rosen::Window*>(), _, _, _)).WillOnce(Return());
    std::string surfaceNodeName = "ArkTSCardNode";
    struct Rosen::RSSurfaceNodeConfig surfaceNodeConfig = { .SurfaceNodeName = surfaceNodeName };
    std::shared_ptr<Rosen::RSSurfaceNode> rsNode = OHOS::Rosen::RSSurfaceNode::Create(surfaceNodeConfig, true);
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), GetFormRootNode()).WillOnce(Return(rsNode));
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormViewScale(_, _, _)).WillOnce(Return());
    formRenderer->PreInitUIContent(want, formJsInfo);
}

/**
 * @tc.name: FormRenderUpdateForm_IsSupportMoreImages_001
 * @tc.desc: Verify UpdateForm sets FORM_MULTI_IMAGE_CACHE_THRESHOLD when isSupportMoreImages=true.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderUpdateForm_IsSupportMoreImages_001, TestSize.Level1)
{
    auto formRenderer = CreateFormRenderer("UpdateFormMoreImages001");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    ASSERT_TRUE(formRenderer->uiContent_);
    formRenderer->allowUpdate_ = true;

    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formJsInfo.isSupportMoreImages = true;

    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormImageCacheThreshold(
        FORM_MULTI_IMAGE_CACHE_THRESHOLD)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormSharedImage(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormData(_)).WillOnce(Return());
    formRenderer->UpdateForm(formJsInfo);
}

/**
 * @tc.name: FormRenderUpdateForm_IsSupportMoreImages_002
 * @tc.desc: Verify UpdateForm sets DEFAULT_FORM_SHARED_IMAGE_CACHE_THRESHOLD when isSupportMoreImages=false.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderUpdateForm_IsSupportMoreImages_002, TestSize.Level1)
{
    auto formRenderer = CreateFormRenderer("UpdateFormMoreImages002");
    ASSERT_TRUE(formRenderer);
    formRenderer->uiContent_ = UIContent::Create(nullptr, nullptr);
    ASSERT_TRUE(formRenderer->uiContent_);
    formRenderer->allowUpdate_ = true;

    OHOS::AppExecFwk::FormJsInfo formJsInfo;
    formJsInfo.isSupportMoreImages = false;

    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), SetFormImageCacheThreshold(
        DEFAULT_FORM_SHARED_IMAGE_CACHE_THRESHOLD)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormSharedImage(_)).WillOnce(Return());
    EXPECT_CALL(*((MockUIContent*)(formRenderer->uiContent_.get())), UpdateFormData(_)).WillOnce(Return());
    formRenderer->UpdateForm(formJsInfo);
}

namespace {
// Local remote object stub that always reports itself dead, for SetRenderDelegate liveness guard test.
class DeadRemoteObject : public OHOS::AppExecFwk::MockFormIRemoteObject {
public:
    DeadRemoteObject() = default;
    ~DeadRemoteObject() override = default;
    bool IsObjectDead() const override
    {
        return true;
    }
};
} // namespace

/**
 * @tc.name: FormRenderSetRenderDelegate_001
 * @tc.desc: SetRenderDelegate refuses a null remote object and creates no delegate nor death recipient.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderSetRenderDelegate_001, TestSize.Level0)
{
    // Given: a form renderer without any delegate bound
    auto formRenderer = CreateFormRenderer("FormRenderSetRenderDelegate_001");
    ASSERT_TRUE(formRenderer);

    // When: bind with a null remote object
    formRenderer->SetRenderDelegate(nullptr);

    // Then: fail-closed, delegate and death recipient are both refused
    EXPECT_TRUE(formRenderer->formRendererDelegate_ == nullptr);
    EXPECT_TRUE(formRenderer->renderDelegateDeathRecipient_ == nullptr);
}

/**
 * @tc.name: FormRenderSetRenderDelegate_002
 * @tc.desc: SetRenderDelegate refuses a dead remote object (IsObjectDead is true).
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderSetRenderDelegate_002, TestSize.Level0)
{
    // Given: a form renderer and a remote object reporting itself dead
    auto formRenderer = CreateFormRenderer("FormRenderSetRenderDelegate_002");
    ASSERT_TRUE(formRenderer);
    sptr<DeadRemoteObject> deadObj = new DeadRemoteObject();

    // When: bind with the dead remote object
    formRenderer->SetRenderDelegate(deadObj);

    // Then: fail-closed, delegate and death recipient are both refused
    EXPECT_TRUE(formRenderer->formRendererDelegate_ == nullptr);
    EXPECT_TRUE(formRenderer->renderDelegateDeathRecipient_ == nullptr);
}

/**
 * @tc.name: FormRenderSetRenderDelegate_003
 * @tc.desc: SetRenderDelegate keeps the old delegate when iface_cast fails on a foreign-descriptor object.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderSetRenderDelegate_003, TestSize.Level0)
{
    // Given: a renderer whose delegate has already been bound
    auto formRenderer = CreateFormRenderer("FormRenderSetRenderDelegate_003");
    ASSERT_TRUE(formRenderer);
    sptr<MockFormRenderDelegateStub> firstDelegate = new MockFormRenderDelegateStub();
    formRenderer->SetRenderDelegate(firstDelegate->AsObject());
    ASSERT_TRUE(formRenderer->formRendererDelegate_ != nullptr);
    auto recipientBefore = formRenderer->renderDelegateDeathRecipient_;
    ASSERT_TRUE(recipientBefore != nullptr);

    // When: bind a remote object whose descriptor does not match IFormRendererDelegate
    sptr<OHOS::AppExecFwk::MockFormIRemoteObject> foreignObj = new OHOS::AppExecFwk::MockFormIRemoteObject();
    formRenderer->SetRenderDelegate(foreignObj);

    // Then: the old delegate and its death recipient are kept untouched
    EXPECT_EQ(formRenderer->formRendererDelegate_.GetRefPtr(), firstDelegate.GetRefPtr());
    EXPECT_EQ(formRenderer->renderDelegateDeathRecipient_.GetRefPtr(), recipientBefore.GetRefPtr());
}

/**
 * @tc.name: FormRenderSetRenderDelegate_004
 * @tc.desc: SetRenderDelegate binds the first valid delegate directly without the manager-delegate check.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderSetRenderDelegate_004, TestSize.Level0)
{
    // Given: a renderer with no delegate and a valid delegate stub
    auto formRenderer = CreateFormRenderer("FormRenderSetRenderDelegate_004");
    ASSERT_TRUE(formRenderer);
    sptr<MockFormRenderDelegateStub> delegate = new MockFormRenderDelegateStub();
    EXPECT_CALL(*delegate, OnCheckManagerDelegate(_)).Times(0);

    // When: bind the first delegate
    formRenderer->SetRenderDelegate(delegate->AsObject());

    // Then: the delegate is set and the death recipient is attached; no manager-delegate check is performed
    EXPECT_EQ(formRenderer->formRendererDelegate_.GetRefPtr(), delegate.GetRefPtr());
    EXPECT_TRUE(formRenderer->renderDelegateDeathRecipient_ != nullptr);
}

/**
 * @tc.name: FormRenderSetRenderDelegate_005
 * @tc.desc: SetRenderDelegate replaces the old delegate when OnCheckManagerDelegate reports true, reusing the
 *           same death recipient.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderSetRenderDelegate_005, TestSize.Level0)
{
    // Given: a renderer with an already-bound delegate
    auto formRenderer = CreateFormRenderer("FormRenderSetRenderDelegate_005");
    ASSERT_TRUE(formRenderer);
    sptr<MockFormRenderDelegateStub> firstDelegate = new MockFormRenderDelegateStub();
    EXPECT_CALL(*firstDelegate, OnCheckManagerDelegate(_)).Times(0);
    formRenderer->SetRenderDelegate(firstDelegate->AsObject());
    ASSERT_TRUE(formRenderer->formRendererDelegate_ != nullptr);
    auto recipientBefore = formRenderer->renderDelegateDeathRecipient_;
    ASSERT_TRUE(recipientBefore != nullptr);

    // When: a new delegate passes the manager-delegate check
    sptr<MockFormRenderDelegateStub> secondDelegate = new MockFormRenderDelegateStub();
    EXPECT_CALL(*secondDelegate, OnCheckManagerDelegate(_)).WillOnce(DoAll(SetArgReferee<0>(true), Return(ERR_OK)));
    formRenderer->SetRenderDelegate(secondDelegate->AsObject());

    // Then: the delegate is replaced and the same death recipient instance is reused
    EXPECT_EQ(formRenderer->formRendererDelegate_.GetRefPtr(), secondDelegate.GetRefPtr());
    EXPECT_EQ(formRenderer->renderDelegateDeathRecipient_.GetRefPtr(), recipientBefore.GetRefPtr());
}

/**
 * @tc.name: FormRenderSetRenderDelegate_006
 * @tc.desc: SetRenderDelegate keeps the old delegate (fail-closed) when OnCheckManagerDelegate succeeds without
 *           setting checkFlag, and re-attaches the death recipient to the old delegate.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderSetRenderDelegate_006, TestSize.Level0)
{
    // Given: a renderer with an already-bound delegate
    auto formRenderer = CreateFormRenderer("FormRenderSetRenderDelegate_006");
    ASSERT_TRUE(formRenderer);
    sptr<MockFormRenderDelegateStub> firstDelegate = new MockFormRenderDelegateStub();
    EXPECT_CALL(*firstDelegate, OnCheckManagerDelegate(_)).Times(0);
    formRenderer->SetRenderDelegate(firstDelegate->AsObject());
    ASSERT_TRUE(formRenderer->formRendererDelegate_ != nullptr);
    auto recipientBefore = formRenderer->renderDelegateDeathRecipient_;
    ASSERT_TRUE(recipientBefore != nullptr);

    // When: the new delegate answers OK but leaves checkFlag untouched (proxy early-return equivalence)
    sptr<MockFormRenderDelegateStub> secondDelegate = new MockFormRenderDelegateStub();
    EXPECT_CALL(*secondDelegate, OnCheckManagerDelegate(_)).WillOnce(Return(ERR_OK));
    formRenderer->SetRenderDelegate(secondDelegate->AsObject());

    // Then: fail-closed, the old delegate survives and the same death recipient is re-attached
    EXPECT_EQ(formRenderer->formRendererDelegate_.GetRefPtr(), firstDelegate.GetRefPtr());
    EXPECT_EQ(formRenderer->renderDelegateDeathRecipient_.GetRefPtr(), recipientBefore.GetRefPtr());
}

/**
 * @tc.name: FormRenderSetRenderDelegate_007
 * @tc.desc: SetRenderDelegate follows checkFlag as the authoritative switch even when the check call reports
 *           an error code, since a real proxy never sets the flag on error paths.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderSetRenderDelegate_007, TestSize.Level0)
{
    // Given: a renderer with an already-bound delegate
    auto formRenderer = CreateFormRenderer("FormRenderSetRenderDelegate_007");
    ASSERT_TRUE(formRenderer);
    sptr<MockFormRenderDelegateStub> firstDelegate = new MockFormRenderDelegateStub();
    EXPECT_CALL(*firstDelegate, OnCheckManagerDelegate(_)).Times(0);
    formRenderer->SetRenderDelegate(firstDelegate->AsObject());
    ASSERT_TRUE(formRenderer->formRendererDelegate_ != nullptr);

    // When: the check call returns an error code but the host-side stub has set checkFlag to true
    sptr<MockFormRenderDelegateStub> secondDelegate = new MockFormRenderDelegateStub();
    EXPECT_CALL(*secondDelegate, OnCheckManagerDelegate(_))
        .WillOnce(DoAll(SetArgReferee<0>(true), Return(ERR_APPEXECFWK_FORM_FORM_NODE_RELEASED)));
    formRenderer->SetRenderDelegate(secondDelegate->AsObject());

    // Then: the flag is authoritative, the delegate is replaced and the death recipient is re-attached
    EXPECT_EQ(formRenderer->formRendererDelegate_.GetRefPtr(), secondDelegate.GetRefPtr());
    EXPECT_TRUE(formRenderer->renderDelegateDeathRecipient_ != nullptr);
}

/**
 * @tc.name: FormRenderAddDeathRecipient_001
 * @tc.desc: AddDeathRecipientToRenderDelegate exits early when no delegate is bound and creates no recipient.
 * @tc.type: FUNC
 */
HWTEST_F(FormRenderTest, FormRenderAddDeathRecipient_001, TestSize.Level0)
{
    // Given: a form renderer whose delegate is null
    auto formRenderer = CreateFormRenderer("FormRenderAddDeathRecipient_001");
    ASSERT_TRUE(formRenderer);
    ASSERT_TRUE(formRenderer->formRendererDelegate_ == nullptr);

    // When: attach a death recipient with no delegate present
    formRenderer->AddDeathRecipientToRenderDelegate();

    // Then: guard exits early, no death recipient is created
    EXPECT_TRUE(formRenderer->renderDelegateDeathRecipient_ == nullptr);
}
} // namespace OHOS::Ace