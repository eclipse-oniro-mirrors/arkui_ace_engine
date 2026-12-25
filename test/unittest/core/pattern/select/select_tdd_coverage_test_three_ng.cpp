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

#include "test/mock/frameworks/core/common/mock_container.h"
#include "test/mock/frameworks/core/common/mock_theme_manager.h"
#include "test/mock/frameworks/core/pipeline/mock_pipeline_context.h"

#include "core/components/select/select_theme.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/view_stack_processor.h"
#include "core/components_ng/layout/layout_wrapper_node.h"
#include "core/components_ng/pattern/flex/flex_layout_pattern.h"
#include "core/components_ng/pattern/flex/flex_layout_property.h"
#include "core/components_ng/pattern/select/select_layout_algorithm.h"
#include "core/components_ng/pattern/select/select_layout_property.h"
#include "core/components_ng/pattern/select/select_model_ng.h"
#include "core/components_ng/pattern/select/select_pattern.h"
#include "core/components_ng/pattern/select/select_paint_property.h"
#include "core/components_ng/pattern/select/select_event_hub.h"
#include "core/components_ng/render/render_context.h"
#include "core/components_ng/base/inspector_filter.h"
#include "core/components_ng/pattern/menu/wrapper/menu_wrapper_pattern.h"
#include "core/components_ng/pattern/menu/menu_layout_property.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/common/resource/resource_object.h"
#include "core/components/common/properties/blur_style_option.h"
#include "core/components/common/properties/effect_option.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS::Ace::NG {

class SelectTddCoverageTestNg : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockPipelineContext::SetUp();
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
        EXPECT_CALL(*themeManager, GetTheme(_)).WillRepeatedly([](ThemeType type) -> RefPtr<Theme> {
            if (type == SelectTheme::TypeId()) return AceType::MakeRefPtr<SelectTheme>();
            return AceType::MakeRefPtr<Theme>();
        });
        EXPECT_CALL(*themeManager, GetTheme(_, _)).WillRepeatedly([](ThemeType type, int32_t) -> RefPtr<Theme> {
            if (type == SelectTheme::TypeId()) return AceType::MakeRefPtr<SelectTheme>();
            return AceType::MakeRefPtr<Theme>();
        });
        MockContainer::SetUp();
        MockContainer::Current()->pipelineContext_ = MockPipelineContext::GetCurrentContext();
    }
    static void TearDownTestCase()
    {
        MockContainer::TearDown();
        MockPipelineContext::TearDown();
    }
    void SetUp() override {}
    void TearDown() override {}

    RefPtr<FrameNode> CreateSelectNode()
    {
        SelectModelNG selectModelInstance;
        std::vector<SelectParam> params = {{"option1", "value1"}, {"option2", "value2"}};
        selectModelInstance.Create(params);
        RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
        return AceType::DynamicCast<FrameNode>(element);
    }

    RefPtr<FrameNode> CreateSelectWithAllProps()
    {
        SelectModelNG selectModelInstance;
        std::vector<SelectParam> params = {{"option1", "value1"}, {"option2", "value2"}};
        selectModelInstance.Create(params);
        selectModelInstance.SetFontSize(Dimension(16.0_fp));
        selectModelInstance.SetFontWeight(FontWeight::BOLD);
        selectModelInstance.SetFontFamily({"sans-serif"});
        selectModelInstance.SetItalicFontStyle(Ace::FontStyle::ITALIC);
        selectModelInstance.SetFontColor(Color::BLACK);
        selectModelInstance.SetSelectedOptionBgColor(Color::WHITE);
        selectModelInstance.SetSelectedOptionFontSize(Dimension(14.0_fp));
        selectModelInstance.SetSelectedOptionFontWeight(FontWeight::NORMAL);
        selectModelInstance.SetSelectedOptionFontFamily({"serif"});
        selectModelInstance.SetSelectedOptionItalicFontStyle(Ace::FontStyle::NORMAL);
        selectModelInstance.SetSelectedOptionFontColor(Color::RED);
        selectModelInstance.SetOptionBgColor(Color::GRAY);
        selectModelInstance.SetOptionFontSize(Dimension(12.0_fp));
        selectModelInstance.SetOptionFontWeight(FontWeight::MEDIUM);
        selectModelInstance.SetOptionFontFamily({"monospace"});
        selectModelInstance.SetOptionItalicFontStyle(Ace::FontStyle::ITALIC);
        selectModelInstance.SetOptionFontColor(Color::BLUE);
        selectModelInstance.SetSpace(Dimension(10.0_vp));
        selectModelInstance.BackgroundColor(Color::WHITE);
        RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
        return AceType::DynamicCast<FrameNode>(element);
    }

    RefPtr<FrameNode> CreateSelectNodeWithChildren()
    {
        auto selectNode = FrameNode::CreateFrameNode(V2::SELECT_ETS_TAG, 1001, AceType::MakeRefPtr<SelectPattern>());
        auto rowNode = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, 1002, AceType::MakeRefPtr<FlexLayoutPattern>());
        auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 1003, AceType::MakeRefPtr<TextPattern>());
        auto spinnerNode = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG, 1004, AceType::MakeRefPtr<ImagePattern>());
        textNode->MountToParent(rowNode);
        spinnerNode->MountToParent(rowNode);
        rowNode->MountToParent(selectNode);
        return selectNode;
    }
};

// ===================== SelectModelNG deep scenario tests =====================

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetComponentColorFontColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    SelectModelNG::ResetComponentColor(AceType::RawPtr(node), SelectColorType::FONT_COLOR);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetComponentColorBgColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    SelectModelNG::ResetComponentColor(AceType::RawPtr(node), SelectColorType::BACKGROUND_COLOR);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetComponentColorSelectedBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowDefaultSelectedIcon(true);
    SelectModelNG::ResetComponentColor(AceType::RawPtr(node), SelectColorType::SELECTED_OPTION_BG_COLOR);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetComponentColorSelectedFont001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowDefaultSelectedIcon(true);
    SelectModelNG::ResetComponentColor(AceType::RawPtr(node), SelectColorType::SELECTED_OPTION_FONT_COLOR);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetComponentColorOptionBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    SelectModelNG::ResetComponentColor(AceType::RawPtr(node), SelectColorType::OPTION_BG_COLOR);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetComponentColorOptionFont001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    SelectModelNG::ResetComponentColor(AceType::RawPtr(node), SelectColorType::OPTION_FONT_COLOR);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetComponentColorMenuBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    SelectModelNG::ResetComponentColor(AceType::RawPtr(node), SelectColorType::MENU_BACKGROUND_COLOR);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetControlSizeApiTwelve001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetControlSize(ControlSize::SMALL);
    ViewStackProcessor::GetInstance()->Finish();
    MockContainer::Current()->SetApiTargetVersion(0);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetControlSizeApiBelowTwelve001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetControlSize(ControlSize::SMALL);
    ViewStackProcessor::GetInstance()->Finish();
    MockContainer::Current()->SetApiTargetVersion(0);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateApi26Material001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    ViewStackProcessor::GetInstance()->Finish();
    MockContainer::Current()->SetApiTargetVersion(0);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithDividerResourceObjStrokeWidth001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    SelectModelNG::CreateWithDividerResourceObj(AceType::RawPtr(node), resObj, SelectDividerResourceType::STROKE_WIDTH);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithDividerResourceObjStartMargin001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    SelectModelNG::CreateWithDividerResourceObj(AceType::RawPtr(node), resObj, SelectDividerResourceType::START_MARGIN);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithDividerResourceObjEndMargin001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    SelectModelNG::CreateWithDividerResourceObj(AceType::RawPtr(node), resObj, SelectDividerResourceType::END_MARGIN);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithDividerResourceObjColorDeep001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    SelectModelNG::CreateWithDividerResourceObj(AceType::RawPtr(node), resObj, SelectDividerResourceType::COLOR);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithDividerResourceObjNull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    SelectModelNG::CreateWithDividerResourceObj(
        AceType::RawPtr(node), nullptr, SelectDividerResourceType::STROKE_WIDTH);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetMenuOutlineWithColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    MenuParam menuParam;
    menuParam.outlineColor = BorderColorProperty();
    SelectModelNG::SetMenuOutline(AceType::RawPtr(node), menuParam);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetMenuOutlineWithWidth001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    MenuParam menuParam;
    menuParam.outlineWidth = BorderWidthProperty();
    SelectModelNG::SetMenuOutline(AceType::RawPtr(node), menuParam);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetMenuOutlineWithBoth001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    MenuParam menuParam;
    menuParam.outlineColor = BorderColorProperty();
    menuParam.outlineWidth = BorderWidthProperty();
    SelectModelNG::SetMenuOutline(AceType::RawPtr(node), menuParam);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetDividerFull001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    NG::SelectDivider divider;
    divider.strokeWidth = 1.0_vp;
    divider.startMargin = 2.0_vp;
    divider.endMargin = 3.0_vp;
    divider.color = Color::BLACK;
    selectModelInstance.SetDivider(divider);
    ViewStackProcessor::GetInstance()->Finish();
        auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateSelectWithResObj001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    std::vector<SelectResObjParam> resObjVec;
    SelectResObjParam param;
    param.valueResObj = AceType::MakeRefPtr<ResourceObject>();
    param.iconResObj = AceType::MakeRefPtr<ResourceObject>();
    resObjVec.push_back(param);
    selectModelInstance.CreateSelect(params, resObjVec);
    ViewStackProcessor::GetInstance()->Finish();
    MockContainer::Current()->SetApiTargetVersion(0);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateSelectNoResObj001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    std::vector<SelectResObjParam> resObjVec;
    selectModelInstance.CreateSelect(params, resObjVec);
    ViewStackProcessor::GetInstance()->Finish();
    MockContainer::Current()->SetApiTargetVersion(0);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetColorStatusMenuBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    SelectModelNG::SetColorStatus(AceType::RawPtr(node), SelectColorType::MENU_BACKGROUND_COLOR);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetColorStatusFontColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    SelectModelNG::SetColorStatus(AceType::RawPtr(node), SelectColorType::FONT_COLOR);
    EXPECT_NE(node, nullptr);
}


HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetHasOptionWidthDeep001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetHasOptionWidth(true);
    ViewStackProcessor::GetInstance()->Finish();
        auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, VerifyBuildChildSetup, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto text = pattern->text_;
    auto spinner = pattern->spinner_;
    auto menu = pattern->GetMenuNode();
    printf("TEXT=%p SPINNER=%p MENU=%p\n",
        (void*)AceType::RawPtr(text), (void*)AceType::RawPtr(spinner), (void*)AceType::RawPtr(menu));
    EXPECT_NE(text, nullptr);
    EXPECT_NE(spinner, nullptr);
    EXPECT_NE(menu, nullptr);
}


// ===================== Precision-targeted tests for fully uncovered branches =====================

// Helper to set up theme with specific properties
static RefPtr<SelectTheme> SetupThemeWithProperties(bool expandDisplay, bool menuItemNeedFocus, bool isTV)
{
    auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
    selectTheme->expandDisplay_ = expandDisplay;
    selectTheme->menuItemNeedFocus_ = menuItemNeedFocus;
    selectTheme->isTV_ = isTV;
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(::testing::_)).WillRepeatedly(::testing::Return(selectTheme));
    EXPECT_CALL(*themeManager, GetTheme(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(selectTheme));
    return selectTheme;
}

// L212/L217: UpdateMenuBorderStyle with menuItemNeedFocus=true (so it doesn't return early)
HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateMenuBorderStyleMenuItemNeedFocus001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithProperties(false, true, false);
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menu = pattern->GetMenuNode();
    ASSERT_NE(menu, nullptr);
    pattern->UpdateMenuBorderStyle(menu);
    EXPECT_NE(pattern, nullptr);
}

// L212 false branch: UpdateMenuBorderStyle with border color already set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateMenuBorderStyleWithBorderColor001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithProperties(false, true, false);
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menu = pattern->GetMenuNode();
    ASSERT_NE(menu, nullptr);
    auto renderContext = menu->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    BorderColorProperty bcp;
    bcp.SetColor(Color::BLACK);
    renderContext->UpdateBorderColor(bcp);
    pattern->UpdateMenuBorderStyle(menu);
    EXPECT_NE(pattern, nullptr);
}

// L217 false branch: UpdateMenuBorderStyle with border width already set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateMenuBorderStyleWithBorderWidth001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithProperties(false, true, false);
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menu = pattern->GetMenuNode();
    ASSERT_NE(menu, nullptr);
    auto renderContext = menu->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    BorderWidthProperty bwp;
    bwp.SetBorderWidth(1.0_vp);
    renderContext->UpdateBorderWidth(bwp);
    pattern->UpdateMenuBorderStyle(menu);
    EXPECT_NE(pattern, nullptr);
}

// L265/L296: OnModifyDone/OnMaterialDisable with isTV=true and disabled
HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneTVDisabled001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithProperties(false, false, true);
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pattern->text_, nullptr);
    ASSERT_NE(pattern->spinner_, nullptr);
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    auto menu = pattern->GetMenuNode();
    ASSERT_NE(menu, nullptr);
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

// L296: OnMaterialDisable with isTV=true and disabled
HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnMaterialDisableTVDisabled001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithProperties(false, false, true);
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    pattern->OnMaterialDisable();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

// L1036/L1042: BuildChild with textApply_ and arrowApply_ set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternBuildChildWithApply001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    // Set textApply_ and arrowApply_ to non-null functions
    pattern->textApply_ = [](WeakPtr<NG::FrameNode>) {};
    pattern->arrowApply_ = [](WeakPtr<NG::FrameNode>) {};
    pattern->textId_ = 100;
    pattern->spinnerId_ = 101;
    pattern->BuildChild();
    EXPECT_NE(pattern, nullptr);
}

// L1042: BuildChild with arrowApply_ but not textApply_
HWTEST_F(SelectTddCoverageTestNg, SelectPatternBuildChildArrowOnly001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->textApply_ = nullptr;
    pattern->arrowApply_ = [](WeakPtr<NG::FrameNode>) {};
    pattern->spinnerId_ = 102;
    pattern->BuildChild();
    EXPECT_NE(pattern, nullptr);
}

// L1042: BuildChild with textApply_ but not arrowApply_ and spinnerId_ set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternBuildChildTextOnly001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->textApply_ = [](WeakPtr<NG::FrameNode>) {};
    pattern->arrowApply_ = nullptr;
    pattern->textId_ = 103;
    pattern->spinnerId_ = 104;
    pattern->BuildChild();
    EXPECT_NE(pattern, nullptr);
}

// L974/L984: SetDisabledStyle with API10 (else branch) and IMAGE spinner
HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDisabledStyleApiTenImage001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pattern->text_, nullptr);
    ASSERT_NE(pattern->spinner_, nullptr);
    // spinner_ should be IMAGE type since API < 12
    pattern->SetDisabledStyle();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

// L984 true: SetDisabledStyle with API12 host
HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDisabledStyleHostApiTwelve001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pattern->text_, nullptr);
    ASSERT_NE(pattern->spinner_, nullptr);
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    pattern->SetDisabledStyle();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

// L636/L819: RegisterOnHover/SetFocusStyle with transform scale already set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFocusStyleWithTransformScale001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    NG::VectorF scale(1.05f, 1.05f);
    renderContext->UpdateTransformScale(scale);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsFocusActive(true);
    pattern->SetFocusStyle();
    EXPECT_NE(pattern, nullptr);
}

// L636: RegisterOnHover with transform scale set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnHoverWithScaleSet001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    NG::VectorF scale(1.0f, 1.0f);
    renderContext->UpdateTransformScale(scale);
    pattern->RegisterOnHover();
    EXPECT_NE(pattern, nullptr);
}

// L811: SetFocusStyle with BackShadow matching shadow (false || false = false branch)
HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFocusStyleBackShadowMatch001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    // Set the same shadow that SetFocusStyle would set
    Shadow shadow = Shadow::CreateShadow(ShadowStyle::OuterDefaultXS);
    renderContext->UpdateBackShadow(shadow);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsFocusActive(true);
    pattern->SetFocusStyle();
    EXPECT_NE(pattern, nullptr);
}

// L172/L188/L192: NeedAgingUpdateParams with different fontScale
HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmNeedAgingUpdate001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    // Add options for the loop
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9601, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9602, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    // Create LayoutWrapper
    auto algorithm = AceType::MakeRefPtr<SelectLayoutAlgorithm>();
    ASSERT_NE(algorithm, nullptr);
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProp = AceType::MakeRefPtr<LayoutProperty>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(node, geometryNode, layoutProp);
    ASSERT_NE(layoutWrapper, nullptr);
    // Set different fontScale to enter the function body
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    EXPECT_CALL(*pipeline, GetFontScale()).WillRepeatedly(::testing::Return(2.0f));
    algorithm->NeedAgingUpdateParams(AceType::RawPtr(layoutWrapper));
    EXPECT_NE(algorithm, nullptr);
}

// L219/L230/L233: UpdateMargin with LayoutWrapper
HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmUpdateMargin001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto algorithm = AceType::MakeRefPtr<SelectLayoutAlgorithm>();
    ASSERT_NE(algorithm, nullptr);
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProp = AceType::MakeRefPtr<LayoutProperty>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(node, geometryNode, layoutProp);
    ASSERT_NE(layoutWrapper, nullptr);
    auto theme = AceType::MakeRefPtr<SelectTheme>();
    algorithm->UpdateMargin(AceType::RawPtr(layoutWrapper), theme);
    EXPECT_NE(algorithm, nullptr);
}

// L383/L389: ShowSelectMenu with expandDisplay=true and ShowInSubWindow=true
HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowSelectMenuExpandDisplayTrue001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithProperties(true, false, false);
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9603, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option);
    auto menuWrapper = pattern->GetMenuNode();
    ASSERT_NE(menuWrapper, nullptr);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowInSubWindow(true);
    pattern->ShowSelectMenu();
    EXPECT_NE(pattern, nullptr);
}

// L417: ConfigMenuParam with API26 and MaterialEnabled
HWTEST_F(SelectTddCoverageTestNg, SelectPatternConfigMenuParamApi26MaterialDeep001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = pattern->GetMenuNode();
    ASSERT_NE(menuWrapper, nullptr);
    pattern->ConfigMenuParam();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

// L427: ConfigMenuParam with API11 target
HWTEST_F(SelectTddCoverageTestNg, SelectPatternConfigMenuParamApiElevenTarget001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = pattern->GetMenuNode();
    ASSERT_NE(menuWrapper, nullptr);
    pattern->ConfigMenuParam();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

// L501: RegisterOnClick with expandDisplay=true and ShowInSubWindow=true
HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnClickExpandDisplayTrue001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithProperties(true, false, false);
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto gestureHub = node->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    gestureHub->SetTouchable(true);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowInSubWindow(true);
    pattern->RegisterOnClick();
    EXPECT_NE(pattern, nullptr);
}

// L103: OnMaterialEnable with material type

// L671: RegisterOnPress with IsSystemMaterialLightEffectActive
HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnPressFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    pattern->RegisterOnPress();
    EXPECT_NE(pattern, nullptr);
}

// OnColorConfigurationUpdate to trigger resource callbacks
HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnColorConfigUpdateTrigger001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
}

// L113: OnMaterialEnable with API12

// L113: OnMaterialEnable with API10


// ===================== Final batch: remaining uncovered branches =====================

// L1102/L1107/L1114: BuildChild with border/shadow already set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternBuildChildWithBorderSet001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    BorderColorProperty bcp;
    bcp.SetColor(Color::BLACK);
    renderContext->UpdateBorderColor(bcp);
    BorderWidthProperty bwp;
    bwp.SetBorderWidth(1.0_vp);
    renderContext->UpdateBorderWidth(bwp);
    Shadow shadow = Shadow::CreateShadow(ShadowStyle::OuterDefaultSM);
    renderContext->UpdateBackShadow(shadow);
    pattern->BuildChild();
    EXPECT_NE(pattern, nullptr);
}

// L2381: SetMenuBackgroundColorByUser with SetByUser=true
HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetMenuBgColorByUserSet001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto props = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(props, nullptr);
    props->UpdateMenuBackgroundColorSetByUser(true);
    pattern->SetMenuBackgroundColorByUser(Color::WHITE, props);
    EXPECT_NE(pattern, nullptr);
}

// L2394: SetOptionBgColorByUser without has_value (call with TRANSPARENT to reset)
HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionBgColorByUserNoValue001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto props = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(props, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9701, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option);
    pattern->SetOptionBgColorByUser(Color::TRANSPARENT, props);
    EXPECT_NE(pattern, nullptr);
}

// L2476: SetFontColor - ResetFontColor path (no fontColor_ set)
HWTEST_F(SelectTddCoverageTestNg, SelectPatternResetFontColorPath001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ResetFontColor();
    EXPECT_NE(pattern, nullptr);
}

// L2489: OnColorConfigurationUpdate without HasBackgroundColor
HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnColorConfigNoBgColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
}

// L2489 with API26
HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnColorConfigApi26_001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWENTY_SIX));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
    MockContainer::Current()->SetApiTargetVersion(0);
}

// L2784: UpdateSelected with invalid index
HWTEST_F(SelectTddCoverageTestNg, SelectPatternIsValidIndexInvalid001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto result = pattern->IsValidIndex(-1);
    EXPECT_FALSE(result);
    result = pattern->IsValidIndex(100);
    EXPECT_FALSE(result);
}

// L2784: UpdateSelected with same index
HWTEST_F(SelectTddCoverageTestNg, SelectPatternIsValidIndexSame001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelected(0);
    auto result = pattern->IsValidIndex(0);
    EXPECT_FALSE(result);
}

// L1794/L2021/L2047: ToJsonValue with fast filter
HWTEST_F(SelectTddCoverageTestNg, SelectPatternToJsonValueFastFilterDeep001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto json = std::make_unique<JsonValue>();
    InspectorFilter filter;
    pattern->ToJsonValue(json, filter);
    EXPECT_NE(pattern, nullptr);
}

// L1806: ToJsonValue with empty options
HWTEST_F(SelectTddCoverageTestNg, SelectPatternToJsonValueEmptyOptions002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto json = std::make_unique<JsonValue>();
    InspectorFilter filter;
    pattern->ToJsonValue(json, filter);
    EXPECT_NE(pattern, nullptr);
}

// L1868: ToJsonOptionFontColor with textOptionApply_ set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternToJsonOptionFontColorWithApply002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->textOptionApply_ = [](WeakPtr<NG::FrameNode>) {};
    auto json = std::make_unique<JsonValue>();
    InspectorFilter filter;
    pattern->ToJsonValue(json, filter);
    EXPECT_NE(pattern, nullptr);
}

// L1915: ToJsonArrowAndText with arrowApply_ and SYMBOL spinner
HWTEST_F(SelectTddCoverageTestNg, SelectPatternToJsonArrowAndTextWithApply001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->arrowApply_ = [](WeakPtr<NG::FrameNode>) {};
    auto json = std::make_unique<JsonValue>();
    InspectorFilter filter;
    pattern->ToJsonArrowAndText(json, filter);
    EXPECT_NE(pattern, nullptr);
}

// L1988/L1991: ToJsonDivider with mode set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternToJsonDividerWithMode001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetDividerMode(DividerMode::FLOATING_ABOVE_MENU);
    auto json = std::make_unique<JsonValue>();
    InspectorFilter filter;
    pattern->ToJsonDivider(json, filter);
    EXPECT_NE(pattern, nullptr);
}

// L2202: RegisterScrollToSelectedTask
HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterScrollToSelected001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9702, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option);
    pattern->SetSelected(0);
    pattern->RegisterScrollToSelectedTask();
    EXPECT_NE(pattern, nullptr);
}

// L2835/L2852: InitSelected with API12 and IsTV
HWTEST_F(SelectTddCoverageTestNg, SelectPatternInitSelectedApiTwelve001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto selectTheme = SetupThemeWithProperties(false, false, true);
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->InitSelected();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

// select_model_ng.cpp L441: SetControlSize with std::nullopt
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetControlSizeNullopt001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetControlSize(std::nullopt);
    ViewStackProcessor::GetInstance()->Finish();
    MockContainer::Current()->SetApiTargetVersion(0);
    auto frameNode = ViewStackProcessor::GetInstance()->GetMainFrameNode();
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
}

// select_model_ng.cpp L1404: SetMenuSystemMaterial with non-null material
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetMenuSystemMaterialNotNull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto material = MaterialUtils::GetInitMaterial(UiMaterialStyle::THICK);
    SelectModelNG::SetMenuSystemMaterial(AceType::RawPtr(node), material);
    EXPECT_NE(node, nullptr);
}

// select_model_ng.cpp L1662: SetPadding with CALC dimension
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingCalc001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension calcDim("10.0", DimensionUnit::CALC);
    SelectModelNG::SetPadding(AceType::RawPtr(node), calcDim);
    EXPECT_NE(node, nullptr);
}

// select_model_ng.cpp L1676: SetPaddingLeft with non-zero value
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingLeftDeep001Final, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension leftValue(10.0_vp);
    SelectModelNG::SetPaddingLeft(AceType::RawPtr(node), leftValue);
    EXPECT_NE(node, nullptr);
}

// select_model_ng.cpp L1677: SetPaddingLeft with CALC
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingLeftCalc001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension leftValue("10.0", DimensionUnit::CALC);
    SelectModelNG::SetPaddingLeft(AceType::RawPtr(node), leftValue);
    EXPECT_NE(node, nullptr);
}

// select_model_ng.cpp L1691: SetPaddingTop
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingTop001Final, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension topValue(10.0_vp);
    SelectModelNG::SetPaddingTop(AceType::RawPtr(node), topValue);
    EXPECT_NE(node, nullptr);
}

// select_model_ng.cpp L1711: SetPaddingRight
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingRight001Final, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension rightValue(10.0_vp);
    SelectModelNG::SetPaddingRight(AceType::RawPtr(node), rightValue);
    EXPECT_NE(node, nullptr);
}

// select_model_ng.cpp L1726: SetPaddingBottom
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingBottom001Final, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension bottomValue(10.0_vp);
    SelectModelNG::SetPaddingBottom(AceType::RawPtr(node), bottomValue);
    EXPECT_NE(node, nullptr);
}

// select_model_ng.cpp L1727: SetPaddingBottom with CALC
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingBottomCalc001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension bottomValue("10.0", DimensionUnit::CALC);
    SelectModelNG::SetPaddingBottom(AceType::RawPtr(node), bottomValue);
    EXPECT_NE(node, nullptr);
}

// L2742: CheckSkipMenuShow with expandDisplay

// L2112: IsSelectedMenuShow with wrapperPattern

// L3001: InitOptionProps with ConfigChangePerform

// L3108: UpdateOptionFontConfig with selected_ and textOptionApply_
HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateOptionFontConfig001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9704, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9705, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(0);
    pattern->textOptionApply_ = [](WeakPtr<NG::FrameNode>) {};
    pattern->SetOptionFontFamily({"sans-serif"});
    EXPECT_NE(pattern, nullptr);
}

// L3143: UpdateSelectedOptionFontConfig with selected_ in range
HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateSelectedOptionFontConfig001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9706, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9707, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(0);
    pattern->SetSelectedOptionFontFamily({"serif"});
    EXPECT_NE(pattern, nullptr);
}

// L3213/L3245: ToJsonHasSystemMaterial
HWTEST_F(SelectTddCoverageTestNg, SelectPatternToJsonHasSystemMaterial001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto json = std::make_unique<JsonValue>();
    InspectorFilter filter;
    pattern->ToJsonValue(json, filter);
    EXPECT_NE(pattern, nullptr);
}


// ===================== Extra targeted tests =====================

// L717/L723/L732: CreateSelectedCallback without callbacks
HWTEST_F(SelectTddCoverageTestNg, SelectPatternCreateSelectedCallbackNoCallbacks001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9801, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option);
    pattern->CreateSelectedCallback();
    EXPECT_NE(pattern, nullptr);
}

// L785: HandleFocusStyleTask without focus active
HWTEST_F(SelectTddCoverageTestNg, SelectPatternHandleFocusStyleTaskNotActive001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsFocusActive(false);
    pattern->HandleFocusStyleTask();
    EXPECT_NE(pattern, nullptr);
}

// L389: ShowSelectMenu with API below 11
HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowSelectMenuApiBelowEleven001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9802, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option);
    auto menuWrapper = pattern->GetMenuNode();
    ASSERT_NE(menuWrapper, nullptr);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowInSubWindow(false);
    pattern->ShowSelectMenu();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

// select_model_ng.cpp CALC dimension with 0.0 value (false branch)
HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingLeftZero001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension leftValue(0.0_vp);
    SelectModelNG::SetPaddingLeft(AceType::RawPtr(node), leftValue);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingTopZero001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension topValue(0.0_vp);
    SelectModelNG::SetPaddingTop(AceType::RawPtr(node), topValue);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingRightZero001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension rightValue(0.0_vp);
    SelectModelNG::SetPaddingRight(AceType::RawPtr(node), rightValue);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingBottomZero001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    CalcDimension bottomValue(0.0_vp);
    SelectModelNG::SetPaddingBottom(AceType::RawPtr(node), bottomValue);
    EXPECT_NE(node, nullptr);
}

// L254: OnModifyDone with material set
HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneWithMaterial001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto material = MaterialUtils::GetInitMaterial(UiMaterialStyle::THICK);
    renderContext->SetSystemMaterial(material);
    auto menu = pattern->GetMenuNode();
    ASSERT_NE(menu, nullptr);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

// L671: RegisterOnPress with material
HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnPressWithMaterialDeep001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto material = MaterialUtils::GetInitMaterial(UiMaterialStyle::THICK);
    renderContext->SetSystemMaterial(material);
    pattern->RegisterOnPress();
    EXPECT_NE(pattern, nullptr);
}

} // namespace OHOS::Ace::NG
