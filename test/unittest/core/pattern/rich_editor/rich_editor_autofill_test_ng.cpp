/*
 * Copyright (c) 2023-2026 Huawei Device Co., Ltd.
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
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"
#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/components_ng/render/mock_paragraph.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_model_ng.h"
#include "core/components_ng/pattern/rich_editor/rich_editor_layout_property.h"
#include "core/components_ng/pattern/dialog/dialog_pattern.h"
#include "core/common/text_field_manager_ng.h"
#include "core/components_ng/pattern/text_field/auto_fill_controller.h"
#include "base/view_data/view_data_wrap.h"
#include "base/view_data/page_node_info_wrap.h"
#include "base/view_data/ace_auto_fill_error.h"
#include "base/view_data/ace_auto_fill_type.h"

namespace OHOS::Ace::NG {

class RichEditorAutofillTestNg : public RichEditorCommonTestNg {
public:
    RichEditorAutofillTestNg() = default;
    ~RichEditorAutofillTestNg() = default;

    static void SetUpTestSuite();
    static void TearDownTestSuite();
    void SetUp() override;
    void TearDown() override;
};

void RichEditorAutofillTestNg::SetUpTestSuite()
{
    TestNG::SetUpTestSuite();
}

void RichEditorAutofillTestNg::TearDownTestSuite()
{
    TestNG::TearDownTestSuite();
}

void RichEditorAutofillTestNg::SetUp()
{
    MockPipelineContext::SetUp();
    MockContainer::SetUp();
    // Use a real element id (ViewStackProcessor's ClaimNodeId default is -1) so
    // GenerateTextFieldInfo / AddTextFieldInfo report a valid nodeId.
    auto nodeId = ElementRegister::GetInstance()->MakeUniqueId();
    richEditorNode_ = FrameNode::GetOrCreateFrameNode(
        V2::RICH_EDITOR_ETS_TAG, nodeId, []() { return AceType::MakeRefPtr<RichEditorPattern>(); });
    ASSERT_NE(richEditorNode_, nullptr);
    auto richEditorPattern = richEditorNode_->GetPattern<RichEditorPattern>();
    richEditorPattern->InitScrollablePattern();
    richEditorPattern->SetRichEditorController(AceType::MakeRefPtr<RichEditorController>());
    richEditorPattern->GetRichEditorController()->SetPattern(AceType::WeakClaim(AceType::RawPtr(richEditorPattern)));
    richEditorPattern->CreateNodePaintMethod();
}

void RichEditorAutofillTestNg::TearDown()
{
    richEditorNode_.Reset();
}

namespace {
RefPtr<FrameNode> CreateAutoFillDialogNode()
{
    return FrameNode::GetOrCreateFrameNode(V2::DIALOG_ETS_TAG,
        ElementRegister::GetInstance()->MakeUniqueId(),
        []() { return AceType::MakeRefPtr<DialogPattern>(nullptr, nullptr); });
}

void EnableAutoFillProp(const RefPtr<FrameNode>& host, bool enable = true)
{
    ASSERT_NE(host, nullptr);
    host->GetLayoutProperty<RichEditorLayoutProperty>()->UpdateEnableAutoFill(enable);
}

void SetAutoFillInputType(const RefPtr<FrameNode>& host, TextInputType type)
{
    ASSERT_NE(host, nullptr);
    host->GetLayoutProperty<RichEditorLayoutProperty>()->UpdateTextInputType(type);
}

RefPtr<TextFieldManagerNG> SetUpTextFieldManager()
{
    auto manager = AceType::MakeRefPtr<TextFieldManagerNG>();
    MockPipelineContext::GetCurrent()->SetTextFieldManager(manager);
    return manager;
}

void MakePasswordSiblingInfo(const RefPtr<TextFieldManagerNG>& manager, int32_t containerId, int32_t siblingId)
{
    TextFieldInfo info;
    info.nodeId = siblingId;
    info.autoFillContainerNodeId = containerId;
    info.autoFillType = AceAutoFillType::ACE_PASSWORD;
    info.inputType = TextInputType::VISIBLE_PASSWORD;
    info.enableAutoFill = true;
    info.contentType = TextContentType::UNSPECIFIED;
    manager->AddTextFieldInfo(info);
}

// The default PageNodeInfoWrap/ViewDataWrap mocks are no-op stubs, so autofill
// writes cannot be observed. These recording subclasses store the values set
// by RichEditorPattern for precise assertions.
class RecordingPageNodeInfoWrap : public PageNodeInfoWrap {
public:
    void SetAutoFillType(AceAutoFillType autoFillType) override
    {
        autoFillType_ = autoFillType;
    }

    AceAutoFillType GetAutoFillType() const override
    {
        return autoFillType_;
    }

    void SetValue(const std::string& value) override
    {
        value_ = value;
    }

    const std::string& GetValue() const override
    {
        return value_;
    }

    void SetMetadata(const std::string& metadata) override
    {
        metadata_ = metadata;
    }

    const std::string& GetMetadata() const override
    {
        return metadata_;
    }

    void SetIsFocus(bool isFocus) override
    {
        isFocus_ = isFocus;
    }

    bool GetIsFocus() const override
    {
        return isFocus_;
    }

    const std::string& GetTag() const override
    {
        return str_;
    }

    const std::string& GetKeyAttribute() const override
    {
        return str_;
    }

    const std::string& GetPlaceholder() const override
    {
        return str_;
    }

    const std::string& GetPasswordRules() const override
    {
        return passwordRules_;
    }

    const NG::RectF& GetPageNodeRect() const override
    {
        return rect_;
    }

    void SetPasswordRules(const std::string& rules) override
    {
        passwordRules_ = rules;
    }

    std::string str_;
    std::string value_ = "unfilled";
    std::string metadata_ = "unfilled";
    std::string passwordRules_;
    NG::RectF rect_;
    AceAutoFillType autoFillType_ = AceAutoFillType::ACE_UNSPECIFIED;
    bool isFocus_ = false;
};

class RecordingViewDataWrap : public ViewDataWrap {
public:
    void AddPageNodeInfoWrap(RefPtr<PageNodeInfoWrap> pageNodeInfoWrap) override
    {
        pageNodeInfoWraps_.emplace_back(std::move(pageNodeInfoWrap));
    }

    const std::vector<RefPtr<PageNodeInfoWrap>>& GetPageNodeInfoWraps() override
    {
        return pageNodeInfoWraps_;
    }

    void SetOtherAccount(bool isOtherAccount) override
    {
        otherAccount_ = isOtherAccount;
    }

    bool GetOtherAccount() const override
    {
        return otherAccount_;
    }

    const std::string& GetBundleName() const override
    {
        return str_;
    }

    const std::string& GetModuleName() const override
    {
        return str_;
    }

    const std::string& GetAbilityName() const override
    {
        return str_;
    }

    const std::string& GetPageUrl() const override
    {
        return str_;
    }

    const NG::RectF& GetPageRect() const override
    {
        return rect_;
    }

    bool GetUserSelected() const override
    {
        return false;
    }

    std::string str_;
    std::vector<RefPtr<PageNodeInfoWrap>> pageNodeInfoWraps_;
    NG::RectF rect_;
    bool otherAccount_ = false;
};

RefPtr<RecordingPageNodeInfoWrap> CreateRecordingPageNodeInfoWrap()
{
    return AceType::MakeRefPtr<RecordingPageNodeInfoWrap>();
}

RefPtr<RecordingViewDataWrap> CreateRecordingViewDataWrap()
{
    return AceType::MakeRefPtr<RecordingViewDataWrap>();
}
} // namespace

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillParagraph001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_EQ(pattern->GetAutoFillParagraph(), nullptr);
}

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillParagraph002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->GetOrCreateAutoFillController()->SetAutoFillTextUtf16Value(u"abc");
    EXPECT_EQ(pattern->GetAutoFillParagraph(), nullptr);
}

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillParagraphDirection001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_EQ(pattern->GetAutoFillParagraphDirection(TextDirection::RTL), TextDirection::RTL);
}

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillParagraphDirection002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto p = AceType::MakeRefPtr<MockParagraph>();
    ParagraphManager::ParagraphInfo info;
    info.paragraph = p;
    info.start = 0;
    info.end = 10;
    pattern->paragraphs_.AddParagraph(std::move(info));
    // MockParagraph::GetParagraphStyle returns a default ParagraphStyle whose
    // direction is TextDirection::AUTO, so the first-paragraph branch reports it.
    auto direction = pattern->GetAutoFillParagraphDirection(TextDirection::RTL);
    EXPECT_EQ(direction, TextDirection::AUTO);
}

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillHostNode001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_NE(pattern->GetAutoFillHostNode(), nullptr);
}

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillTextContentRect001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto rect = pattern->GetAutoFillTextContentRect();
    EXPECT_GE(rect.Width(), 0.0f);
}

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillTextRect001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto rect = pattern->GetAutoFillTextRect();
    EXPECT_GE(rect.Width(), 0.0f);
}

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillContentModifier001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_EQ(pattern->GetAutoFillContentModifier(), nullptr);
}

HWTEST_F(RichEditorAutofillTestNg, ExecuteAutoFillInsert001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->focusIndex_ = FocuseIndex::CANCEL;
    pattern->ExecuteAutoFillInsert(u" ");
    EXPECT_EQ(pattern->GetTextValue(), " ");
}

HWTEST_F(RichEditorAutofillTestNg, NotifyFillRequestSuccess001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->isFillRequestFinish_ = false;
    pattern->NotifyFillRequestSuccess(nullptr, nullptr, AceAutoFillType::ACE_USER_NAME,
        AceAutoFillTriggerType::MANUAL_REQUEST);
    EXPECT_FALSE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, NotifyFillRequestSuccess002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->focusIndex_ = FocuseIndex::CANCEL;
    auto viewDataWrap = ViewDataWrap::CreateViewDataWrap();
    auto nodeWrap = PageNodeInfoWrap::CreatePageNodeInfoWrap();
    nodeWrap->SetValue(" ");
    pattern->isFillRequestFinish_ = false;
    pattern->NotifyFillRequestSuccess(viewDataWrap, nodeWrap, AceAutoFillType::ACE_PASSWORD,
        AceAutoFillTriggerType::PASTE_REQUEST);
    EXPECT_TRUE(pattern->isFillRequestFinish_);
    EXPECT_EQ(pattern->GetTextValue(), " ");
}

HWTEST_F(RichEditorAutofillTestNg, NotifyFillRequestSuccess003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->focusIndex_ = FocuseIndex::CANCEL;
    auto viewDataWrap = ViewDataWrap::CreateViewDataWrap();
    auto nodeWrap = PageNodeInfoWrap::CreatePageNodeInfoWrap();
    nodeWrap->SetValue(" ");
    pattern->NotifyFillRequestSuccess(viewDataWrap, nodeWrap, AceAutoFillType::ACE_PASSWORD,
        AceAutoFillTriggerType::MANUAL_REQUEST);
    EXPECT_TRUE(pattern->isFillRequestFinish_);
    EXPECT_EQ(pattern->GetTextValue(), " ");
}

HWTEST_F(RichEditorAutofillTestNg, NotifyFillRequestSuccess004, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    // Recording wraps keep SetValue/GetIsFocus/GetOtherAccount functional; the mock
    // PageNodeInfoWrapOhos drops SetValue and ViewDataWrapOhos::GetOtherAccount is true.
    auto viewDataWrap = CreateRecordingViewDataWrap();
    auto nodeWrap = CreateRecordingPageNodeInfoWrap();
    nodeWrap->SetValue(" ");
    pattern->NotifyFillRequestSuccess(viewDataWrap, nodeWrap, AceAutoFillType::ACE_USER_NAME,
        AceAutoFillTriggerType::AUTO_REQUEST);
    EXPECT_TRUE(pattern->isFillRequestFinish_);
    EXPECT_EQ(pattern->lastAutoFillTextValue_, " ");
    EXPECT_EQ(pattern->GetTextValue(), " ");
}

HWTEST_F(RichEditorAutofillTestNg, HandleOnAutoFillSecurePaste001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->focusIndex_ = FocuseIndex::CANCEL;
    pattern->HandleOnAutoFillSecurePaste(u" ");
    EXPECT_EQ(pattern->GetTextValue(), " ");
}

HWTEST_F(RichEditorAutofillTestNg, HandleAutoRequestFill001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto nodeWrap = CreateRecordingPageNodeInfoWrap();
    nodeWrap->SetValue(" ");
    pattern->HandleAutoRequestFill(u" ", nodeWrap, false);
    EXPECT_EQ(pattern->lastAutoFillTextValue_, " ");
    EXPECT_EQ(pattern->GetTextValue(), " ");
}

HWTEST_F(RichEditorAutofillTestNg, HandleAutoRequestFill002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    SetAutoFillInputType(richEditorNode_, TextInputType::NEW_PASSWORD);
    auto nodeWrap = CreateRecordingPageNodeInfoWrap();
    nodeWrap->SetValue(" ");
    pattern->HandleAutoRequestFill(u" ", nodeWrap, false);
    EXPECT_EQ(pattern->lastAutoFillTextValue_, "");
    EXPECT_EQ(pattern->GetTextValue(), " ");
}

HWTEST_F(RichEditorAutofillTestNg, HandleAutoRequestFill003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto nodeWrap = CreateRecordingPageNodeInfoWrap();
    nodeWrap->SetValue(" ");
    pattern->HandleAutoRequestFill(u" ", nodeWrap, true);
    EXPECT_EQ(pattern->lastAutoFillTextValue_, "");
    EXPECT_EQ(pattern->GetTextValue(), " ");
}

HWTEST_F(RichEditorAutofillTestNg, HandleAutoRequestFill004, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto nodeWrap = CreateRecordingPageNodeInfoWrap();
    nodeWrap->SetIsFocus(true);
    nodeWrap->SetValue(" ");
    // RequestFocusImmediately runs the focus chain synchronously and HandleFocusEvent
    // resets shouldSkipAutoFillOnFocus_ at its tail; isOnlyRequestFocus_ takes the
    // early-exit path so the flag stays true.
    pattern->isOnlyRequestFocus_ = true;
    pattern->HandleAutoRequestFill(u" ", nodeWrap, false);
    EXPECT_TRUE(pattern->shouldSkipAutoFillOnFocus_);
    EXPECT_EQ(pattern->lastAutoFillTextValue_, " ");
}

HWTEST_F(RichEditorAutofillTestNg, NotifyFillRequestFailed001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->isFillRequestFinish_ = false;
    pattern->NotifyFillRequestFailed(static_cast<int32_t>(AceAutoFillError::ACE_AUTO_FILL_DEFAULT));
    EXPECT_TRUE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, NotifyFillRequestFailed002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    pattern->NotifyFillRequestFailed(static_cast<int32_t>(AceAutoFillError::ACE_AUTO_FILL_DEFAULT), "", false);
    EXPECT_TRUE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, NotifyFillRequestFailed003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    SetUpTextFieldManager();
    pattern->NotifyFillRequestFailed(static_cast<int32_t>(AceAutoFillError::ACE_AUTO_FILL_CANCEL), "{}", true);
    EXPECT_TRUE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, NotifyFillRequestFailed004, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    pattern->NotifyFillRequestFailed(static_cast<int32_t>(AceAutoFillError::ACE_AUTO_FILL_DEFAULT), "", true);
    EXPECT_TRUE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, AutoFillValueChanged001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->isFillRequestFinish_ = true;
    pattern->AutoFillValueChanged();
    EXPECT_TRUE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, AutoFillValueChanged002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->isFillRequestFinish_ = false;
    pattern->AutoFillValueChanged();
    EXPECT_FALSE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoSave001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_FALSE(pattern->CheckAutoSave());
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoSave002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    EnableAutoFillProp(richEditorNode_);
    EXPECT_FALSE(pattern->CheckAutoSave());
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoSave003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    EXPECT_FALSE(pattern->CheckAutoSave());
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoSave004, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    EXPECT_TRUE(pattern->CheckAutoSave());
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoSave005, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    pattern->lastAutoFillTextValue_ = " ";
    EXPECT_FALSE(pattern->CheckAutoSave());
}

HWTEST_F(RichEditorAutofillTestNg, DumpViewDataPageNode001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->lastAutoFillTextValue_ = "";
    pattern->DumpViewDataPageNode(nullptr);
    EXPECT_EQ(pattern->lastAutoFillTextValue_, "");
}

HWTEST_F(RichEditorAutofillTestNg, DumpViewDataPageNode002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto viewDataWrap = CreateRecordingViewDataWrap();
    pattern->lastAutoFillTextValue_ = "keep";
    pattern->DumpViewDataPageNode(viewDataWrap);
    EXPECT_EQ(viewDataWrap->GetPageNodeInfoWraps().size(), 1);
    // needsRecordData defaults to false: node info added but text not recorded.
    EXPECT_EQ(pattern->lastAutoFillTextValue_, "keep");
}

HWTEST_F(RichEditorAutofillTestNg, DumpViewDataPageNode003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    auto viewDataWrap = CreateRecordingViewDataWrap();
    pattern->lastAutoFillTextValue_ = "keep";
    pattern->DumpViewDataPageNode(viewDataWrap, true);
    // The node info is created internally via the no-op PageNodeInfoWrap mock, whose
    // GetValue() always returns "", so lastAutoFillTextValue_ is overwritten with "".
    EXPECT_EQ(pattern->lastAutoFillTextValue_, "");
    EXPECT_EQ(viewDataWrap->GetPageNodeInfoWraps().size(), 1);
}

HWTEST_F(RichEditorAutofillTestNg, FillAutoFillPageNodeInfo001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->FillAutoFillPageNodeInfo(nullptr, nullptr);
}

HWTEST_F(RichEditorAutofillTestNg, FillAutoFillPageNodeInfo002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto viewDataWrap = CreateRecordingViewDataWrap();
    auto info = CreateRecordingPageNodeInfoWrap();
    pattern->FillAutoFillPageNodeInfo(viewDataWrap, info);
    // Disabled auto fill returns early: nothing is written.
    EXPECT_EQ(info->GetValue(), "unfilled");
    EXPECT_EQ(info->GetAutoFillType(), AceAutoFillType::ACE_UNSPECIFIED);
}

HWTEST_F(RichEditorAutofillTestNg, FillAutoFillPageNodeInfo003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    auto viewDataWrap = CreateRecordingViewDataWrap();
    auto info = CreateRecordingPageNodeInfoWrap();
    pattern->FillAutoFillPageNodeInfo(viewDataWrap, info);
    EXPECT_EQ(info->GetValue(), " ");
    EXPECT_EQ(info->GetAutoFillType(), AceAutoFillType::ACE_PASSWORD);
}

HWTEST_F(RichEditorAutofillTestNg, FillAutoFillPageNodeInfo004, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    pattern->autoFillOtherAccount_ = true;
    auto viewDataWrap = CreateRecordingViewDataWrap();
    auto info = CreateRecordingPageNodeInfoWrap();
    pattern->FillAutoFillPageNodeInfo(viewDataWrap, info);
    EXPECT_TRUE(viewDataWrap->GetOtherAccount());
    EXPECT_FALSE(pattern->autoFillOtherAccount_);
}

HWTEST_F(RichEditorAutofillTestNg, FillAutoFillPageNodeInfo005, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    richEditorNode_->GetLayoutProperty<RichEditorLayoutProperty>()->UpdateTextContentType(TextContentType::USER_NAME);
    auto viewDataWrap = CreateRecordingViewDataWrap();
    auto info = CreateRecordingPageNodeInfoWrap();
    pattern->FillAutoFillPageNodeInfo(viewDataWrap, info);
    EXPECT_EQ(info->GetValue(), " ");
    EXPECT_EQ(info->GetAutoFillType(), AceAutoFillType::ACE_USER_NAME);
}

HWTEST_F(RichEditorAutofillTestNg, FillAutoFillPageNodeInfo006, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    auto viewDataWrap = CreateRecordingViewDataWrap();
    auto info = CreateRecordingPageNodeInfoWrap();
    pattern->FillAutoFillPageNodeInfo(viewDataWrap, info);
    EXPECT_EQ(info->GetValue(), " ");
    EXPECT_EQ(info->GetAutoFillType(), AceAutoFillType::ACE_UNSPECIFIED);
    EXPECT_NE(info->GetMetadata(), "unfilled");
    EXPECT_TRUE(info->GetMetadata().find("type") != std::string::npos);
}

HWTEST_F(RichEditorAutofillTestNg, GenerateTextFieldInfo001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    // Prime reservedNodeId_ so the host element id is a real id. No container is
    // attached, so autoFillContainerNodeId keeps the TextFieldInfo default (-1).
    ViewStackProcessor::GetInstance()->reservedNodeId_ = ElementRegister::GetInstance()->MakeUniqueId();
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    auto info = pattern->GenerateTextFieldInfo();
    EXPECT_EQ(info.nodeId, richEditorNode_->GetId());
    EXPECT_NE(info.nodeId, -1);
    EXPECT_EQ(info.autoFillContainerNodeId, -1);
}

HWTEST_F(RichEditorAutofillTestNg, GenerateTextFieldInfo002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    auto info = pattern->GenerateTextFieldInfo();
    EXPECT_EQ(info.nodeId, richEditorNode_->GetId());
    EXPECT_EQ(info.autoFillContainerNodeId, dialogNode->GetId());
    EXPECT_TRUE(info.enableAutoFill);
    EXPECT_EQ(info.autoFillType, AceAutoFillType::ACE_PASSWORD);
}

HWTEST_F(RichEditorAutofillTestNg, AddAutoFillNodeInfo001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->AddAutoFillNodeInfo();
    EXPECT_EQ(pattern->firstAutoFillContainerNode_.Upgrade(), nullptr);
}

HWTEST_F(RichEditorAutofillTestNg, AddAutoFillNodeInfo002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetUpTextFieldManager();
    pattern->AddAutoFillNodeInfo();
    EXPECT_EQ(pattern->firstAutoFillContainerNode_.Upgrade(), nullptr);
}

HWTEST_F(RichEditorAutofillTestNg, AddAutoFillNodeInfo003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    SetUpTextFieldManager();
    auto dialogNode = CreateAutoFillDialogNode();
    dialogNode->AddChild(richEditorNode_);
    pattern->AddAutoFillNodeInfo();
    EXPECT_EQ(pattern->firstAutoFillContainerNode_.Upgrade(), dialogNode);
}

HWTEST_F(RichEditorAutofillTestNg, UpdateAutoFillNodeInfo001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    pattern->UpdateAutoFillNodeInfo();
}

HWTEST_F(RichEditorAutofillTestNg, UpdateAutoFillNodeInfo002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    auto manager = SetUpTextFieldManager();
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    pattern->UpdateAutoFillNodeInfo();
}

HWTEST_F(RichEditorAutofillTestNg, SyncAutoFillNodeInfo001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->SyncAutoFillNodeInfo();
    EXPECT_EQ(pattern->firstAutoFillContainerNode_.Upgrade(), nullptr);
}

HWTEST_F(RichEditorAutofillTestNg, SyncAutoFillNodeInfo002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetUpTextFieldManager();
    pattern->SyncAutoFillNodeInfo();
    EXPECT_EQ(pattern->firstAutoFillContainerNode_.Upgrade(), nullptr);
}

HWTEST_F(RichEditorAutofillTestNg, SyncAutoFillNodeInfo003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    auto manager = SetUpTextFieldManager();
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    pattern->SyncAutoFillNodeInfo();
    EXPECT_EQ(pattern->firstAutoFillContainerNode_.Upgrade(), dialogNode);
}

HWTEST_F(RichEditorAutofillTestNg, ProcessAutoFill001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto ret = pattern->ProcessAutoFill(false, false, AceAutoFillTriggerType::AUTO_REQUEST);
    EXPECT_FALSE(ret.first);
    EXPECT_FALSE(ret.second);
}

HWTEST_F(RichEditorAutofillTestNg, ProcessAutoFill002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    SetAutoFillInputType(richEditorNode_, TextInputType::USER_NAME);
    pattern->isFillRequestFinish_ = true;
    auto ret = pattern->ProcessAutoFill(false, false, AceAutoFillTriggerType::MANUAL_REQUEST);
    EXPECT_TRUE(ret.first);
    EXPECT_TRUE(ret.second);
    EXPECT_FALSE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, ProcessAutoFill003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    auto ret = pattern->ProcessAutoFill(false, false, AceAutoFillTriggerType::AUTO_REQUEST);
    EXPECT_FALSE(ret.first);
    EXPECT_FALSE(ret.second);
}

HWTEST_F(RichEditorAutofillTestNg, ProcessAutoFillTrigger001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    SetAutoFillInputType(richEditorNode_, TextInputType::USER_NAME);
    pattern->isFillRequestFinish_ = true;
    pattern->ProcessAutoFillTrigger(AceAutoFillTriggerType::MANUAL_REQUEST);
    EXPECT_FALSE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, ProcessAutoFillTrigger002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    pattern->isFillRequestFinish_ = true;
    pattern->ProcessAutoFillTrigger(AceAutoFillTriggerType::AUTO_REQUEST);
    EXPECT_FALSE(pattern->isFillRequestFinish_);
}

HWTEST_F(RichEditorAutofillTestNg, ProcessAutoFillAndKeyboard001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    SetAutoFillInputType(richEditorNode_, TextInputType::USER_NAME);
    auto ret = pattern->ProcessAutoFillAndKeyboard(RichEditorAutoFillReason::EDITOR_FOCUS);
    EXPECT_FALSE(ret);
    EXPECT_FALSE(pattern->autoFillRequestSuccessOnFocus_);
}

HWTEST_F(RichEditorAutofillTestNg, ProcessAutoFillAndKeyboard002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    // Block the focus-event reentry path (HandleFocusEvent -> ProcessAutoFillOnFocus
    // -> DoProcessAutoFill(EDITOR_FOCUS)) so the SINGLE_CLICK branch is tested in isolation.
    pattern->needToRequestKeyboardOnFocus_ = false;
    auto ret = pattern->ProcessAutoFillAndKeyboard(RichEditorAutoFillReason::SINGLE_CLICK);
    EXPECT_TRUE(ret);
    EXPECT_FALSE(pattern->autoFillRequestSuccessOnFocus_);
}

HWTEST_F(RichEditorAutofillTestNg, ProcessAutoFillAndKeyboard003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    auto ret = pattern->ProcessAutoFillAndKeyboard(RichEditorAutoFillReason::EDITOR_FOCUS);
    EXPECT_TRUE(ret);
    EXPECT_TRUE(pattern->autoFillRequestSuccessOnFocus_);
}

HWTEST_F(RichEditorAutofillTestNg, ProcessAutoFillAndKeyboard004, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    SetAutoFillInputType(richEditorNode_, TextInputType::NEW_PASSWORD);
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    pattern->autoFillRequestSuccessOnFocus_ = true;
    auto ret = pattern->ProcessAutoFillAndKeyboard(RichEditorAutoFillReason::SINGLE_CLICK);
    EXPECT_TRUE(ret);
    EXPECT_FALSE(pattern->autoFillRequestSuccessOnFocus_);
}

HWTEST_F(RichEditorAutofillTestNg, IsAutoFillPasswordType001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_TRUE(pattern->IsAutoFillPasswordType(AceAutoFillType::ACE_USER_NAME));
    EXPECT_TRUE(pattern->IsAutoFillPasswordType(AceAutoFillType::ACE_PASSWORD));
    EXPECT_TRUE(pattern->IsAutoFillPasswordType(AceAutoFillType::ACE_NEW_PASSWORD));
    EXPECT_FALSE(pattern->IsAutoFillPasswordType(AceAutoFillType::ACE_UNSPECIFIED));
}

HWTEST_F(RichEditorAutofillTestNg, HasAutoFillPasswordNode001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_FALSE(pattern->HasAutoFillPasswordNode());
}

HWTEST_F(RichEditorAutofillTestNg, HasAutoFillPasswordNode002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto manager = SetUpTextFieldManager();
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    EXPECT_FALSE(pattern->HasAutoFillPasswordNode());
}

HWTEST_F(RichEditorAutofillTestNg, HasAutoFillPasswordNode003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    // ViewStackProcessor hands out reservedNodeId_ (-1 by default) as the element id.
    // Prime it with a real id, otherwise TextFieldManagerNG drops the registration.
    ViewStackProcessor::GetInstance()->reservedNodeId_ = ElementRegister::GetInstance()->MakeUniqueId();
    AddImageSpan();
    auto manager = SetUpTextFieldManager();
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    // The node itself must be registered in the container map, plus a password sibling.
    auto selfInfo = pattern->GenerateTextFieldInfo();
    EXPECT_NE(selfInfo.nodeId, -1);
    EXPECT_EQ(selfInfo.nodeId, richEditorNode_->GetId());
    EXPECT_EQ(selfInfo.autoFillContainerNodeId, dialogNode->GetId());
    manager->AddTextFieldInfo(selfInfo);
    MakePasswordSiblingInfo(manager, dialogNode->GetId(), ElementRegister::GetInstance()->MakeUniqueId());
    EXPECT_TRUE(pattern->HasAutoFillPasswordNode());
}

HWTEST_F(RichEditorAutofillTestNg, IsAutoFillUserName001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_FALSE(pattern->IsAutoFillUserName(AceAutoFillType::ACE_USER_NAME));
    EXPECT_FALSE(pattern->IsAutoFillUserName(AceAutoFillType::ACE_UNSPECIFIED));
    EXPECT_FALSE(pattern->IsAutoFillUserName(AceAutoFillType::ACE_PASSWORD));
}

HWTEST_F(RichEditorAutofillTestNg, IsTriggerAutoFillPassword001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    SetAutoFillInputType(richEditorNode_, TextInputType::USER_NAME);
    EXPECT_FALSE(pattern->IsTriggerAutoFillPassword());
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    EXPECT_TRUE(pattern->IsTriggerAutoFillPassword());
}

HWTEST_F(RichEditorAutofillTestNg, IsTriggerAutoFillPassword002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_FALSE(pattern->IsTriggerAutoFillPassword());
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoFill001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_TRUE(pattern->CheckAutoFill(AceAutoFillTriggerType::MANUAL_REQUEST));
    EXPECT_TRUE(pattern->CheckAutoFill(AceAutoFillTriggerType::PASTE_REQUEST));
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoFill002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_FALSE(pattern->CheckAutoFill(AceAutoFillTriggerType::AUTO_REQUEST));
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoFill003, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    EXPECT_TRUE(pattern->CheckAutoFill(AceAutoFillTriggerType::AUTO_REQUEST, true));
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoFill004, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    EXPECT_FALSE(pattern->CheckAutoFill(AceAutoFillTriggerType::AUTO_REQUEST));
}

HWTEST_F(RichEditorAutofillTestNg, CheckAutoFill005, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EnableAutoFillProp(richEditorNode_);
    SetAutoFillInputType(richEditorNode_, TextInputType::VISIBLE_PASSWORD);
    EXPECT_FALSE(pattern->CheckAutoFill(AceAutoFillTriggerType::AUTO_REQUEST));
}

HWTEST_F(RichEditorAutofillTestNg, SetAutoFillTriggeredStateByType001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    pattern->SetAutoFillTriggeredStateByType(AceAutoFillType::ACE_PASSWORD);
}

HWTEST_F(RichEditorAutofillTestNg, SetAutoFillTriggeredStateByType002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    pattern->SetAutoFillTriggeredStateByType(AceAutoFillType::ACE_PASSWORD);
    auto dialogPattern = dialogNode->GetPattern<DialogPattern>();
    ASSERT_NE(dialogPattern, nullptr);
    EXPECT_TRUE(dialogPattern->IsAutoFillPasswordTriggered());
}

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillTriggeredStateByType001, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    EXPECT_FALSE(pattern->GetAutoFillTriggeredStateByType(AceAutoFillType::ACE_PASSWORD));
}

HWTEST_F(RichEditorAutofillTestNg, GetAutoFillTriggeredStateByType002, TestSize.Level1)
{
    auto pattern = richEditorNode_->GetPattern<RichEditorPattern>();
    ASSERT_NE(pattern, nullptr);
    AddImageSpan();
    auto dialogNode = CreateAutoFillDialogNode();
    pattern->firstAutoFillContainerNode_ = dialogNode;
    EXPECT_TRUE(pattern->GetAutoFillTriggeredStateByType(AceAutoFillType::ACE_PASSWORD));
    auto dialogPattern = dialogNode->GetPattern<DialogPattern>();
    ASSERT_NE(dialogPattern, nullptr);
    dialogPattern->SetAutoFillNewPasswordTriggered(true);
    EXPECT_FALSE(pattern->GetAutoFillTriggeredStateByType(AceAutoFillType::ACE_NEW_PASSWORD));
}
} // namespace OHOS::Ace::NG
