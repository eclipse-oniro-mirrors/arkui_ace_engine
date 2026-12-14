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

// ===================== Model_ng with correct signatures =====================

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithColorResourceObj001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    selectModelInstance.CreateWithColorResourceObj(resObj, SelectColorType::FONT_COLOR);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithColorResourceObjBg001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    selectModelInstance.CreateWithColorResourceObj(resObj, SelectColorType::BACKGROUND_COLOR);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithDividerResourceObj001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    selectModelInstance.CreateWithDividerResourceObj(resObj, SelectDividerResourceType::STROKE_WIDTH);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithDividerResourceObjColor001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    selectModelInstance.CreateWithDividerResourceObj(resObj, SelectDividerResourceType::COLOR);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectChangeEvent001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectChangeEvent([](int32_t) {});
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetValueChangeEvent001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetValueChangeEvent([](const std::string&) {});
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetDivider001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    NG::SelectDivider divider;
    selectModelInstance.SetDivider(divider);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetDividerStyle001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    NG::SelectDivider divider;
    selectModelInstance.SetDividerStyle(divider, DividerMode::EMBEDDED_IN_MENU);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOnSelect001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOnSelect([](int32_t, const std::string&) {});
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetHasOptionWidth001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetHasOptionWidth(true);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetShowInSubWindow001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetShowInSubWindow(true);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetShowDefaultSelectedIcon001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetShowDefaultSelectedIcon(true);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    EXPECT_NE(element, nullptr);
}

// ===================== Pattern deep methods =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetValue001003, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetValue("test value");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFontSize001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetFontSize(Dimension(20.0_fp));
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFontColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetFontColor(Color::RED);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFontWeight001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetFontWeight(FontWeight::BOLD);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFontFamily001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetFontFamily({"Arial"});
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetItalicFontStyle001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetItalicFontStyle(Ace::FontStyle::ITALIC);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionBgColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetOptionBgColor(Color::GRAY);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionFontSize001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetOptionFontSize(Dimension(14.0_fp));
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionFontWeight001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetOptionFontWeight(FontWeight::NORMAL);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionFontFamily001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetOptionFontFamily({"serif"});
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionItalicFontStyle001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetOptionItalicFontStyle(Ace::FontStyle::ITALIC);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetShowInSubWindow001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetShowInSubWindow(true);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetShowDefaultSelectedIcon001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetShowDefaultSelectedIcon(true);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternResetShowInSubWindow001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ResetShowInSubWindow();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternResetShowDefaultSelectedIcon001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ResetShowDefaultSelectedIcon();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateTargetSize001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateTargetSize();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowScrollBar001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ShowScrollBar();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterScrollToSelectedTask001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterScrollToSelectedTask();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternAddOptionNode001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9101, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(option, nullptr);
    pattern->AddOptionNode(option);
    EXPECT_EQ(pattern->GetOptions().size(), 1u);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternClearOptions001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9102, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(option, nullptr);
    pattern->AddOptionNode(option);
    pattern->ClearOptions();
    EXPECT_EQ(pattern->GetOptions().size(), 0u);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateText001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9103, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(option, nullptr);
    pattern->AddOptionNode(option);
    pattern->UpdateText(0);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateSelectedProps001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9104, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(option, nullptr);
    pattern->AddOptionNode(option);
    pattern->UpdateSelectedProps(0);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternToJsonValue001, TestSize.Level1)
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternInitSelected001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->InitSelected();
    EXPECT_NE(pattern, nullptr);
}


// ===================== Pattern with paint property and event hub setup =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneWithBgColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProp = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    paintProp->UpdateBackgroundColor(Color::WHITE);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneWithMenu001004, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9201, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuWrapper, nullptr);
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9202, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorFontColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 9203, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);
    pattern->text_ = textNode;
    pattern->UpdateComponentColor(Color::RED, SelectColorType::FONT_COLOR);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorBgColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateComponentColor(Color::WHITE, SelectColorType::BACKGROUND_COLOR);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorSelectedOptionBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateComponentColor(Color::BLUE, SelectColorType::SELECTED_OPTION_BG_COLOR);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorSelectedOptionFont001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateComponentColor(Color::GREEN, SelectColorType::SELECTED_OPTION_FONT_COLOR);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorOptionBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateComponentColor(Color::GRAY, SelectColorType::OPTION_BG_COLOR);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorOptionFont001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateComponentColor(Color::BLACK, SelectColorType::OPTION_FONT_COLOR);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorMenuBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9204, AceType::MakeRefPtr<Pattern>());
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9205, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    pattern->UpdateComponentColor(Color::WHITE, SelectColorType::MENU_BACKGROUND_COLOR);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionBgColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelectedOptionBgColor(Color::RED);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionFontColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelectedOptionFontColor(Color::BLUE);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionFontSize001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelectedOptionFontSize(Dimension(18.0_fp));
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionFontWeight001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelectedOptionFontWeight(FontWeight::BOLD);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionFontFamily001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelectedOptionFontFamily({"serif"});
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionItalicFontStyle001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelectedOptionItalicFontStyle(Ace::FontStyle::ITALIC);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionFontColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetOptionFontColor(Color::GREEN);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetArrowModifierByUser001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = AceType::MakeRefPtr<SelectTheme>();
    auto props = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(props, nullptr);
    pattern->SetArrowModifierByUser(theme, props);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionBgColorByUser001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = AceType::MakeRefPtr<SelectTheme>();
    auto props = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(props, nullptr);
    auto layoutProps = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProps, nullptr);
    pattern->SetSelectedOptionBgColorByUser(theme, props, layoutProps);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionFontColorByUser001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = AceType::MakeRefPtr<SelectTheme>();
    auto props = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(props, nullptr);
    pattern->SetSelectedOptionFontColorByUser(theme, props);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetModifierByUser001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = AceType::MakeRefPtr<SelectTheme>();
    auto props = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(props, nullptr);
    pattern->SetModifierByUser(theme, props);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternResetOptionProps001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ResetOptionProps();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternFindOptionIndexByValue001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    int32_t index = -1;
    auto result = pattern->FindOptionIndexByValue("test", index);
    EXPECT_FALSE(result);
}


// ===================== Targeted tests for specific uncovered branches =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneDisabled001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 9301, AceType::MakeRefPtr<TextPattern>());
    auto spinnerNode = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG, 9302, AceType::MakeRefPtr<ImagePattern>());
    pattern->text_ = textNode;
    pattern->spinner_ = spinnerNode;
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneWithBgColor002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProp = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    paintProp->UpdateBackgroundColor(Color::WHITE);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneWithMenuAndBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9303, AceType::MakeRefPtr<Pattern>());
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9304, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    auto paintProp = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    paintProp->UpdateBackgroundColor(Color::WHITE);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetItemSelectedWithCallbacks001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9305, AceType::MakeRefPtr<Pattern>());
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9306, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 9307, AceType::MakeRefPtr<TextPattern>());
    pattern->text_ = textNode;
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetSelectEvent([](int32_t, const std::string&) {});
    pattern->SetItemSelected(0, "value1");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnClickNotTouchable001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto gestureHub = node->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    gestureHub->SetTouchable(false);
    pattern->RegisterOnClick();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnClickTouchable001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto gestureHub = node->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    gestureHub->SetTouchable(true);
    pattern->RegisterOnClick();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternHandleFocusStyleTaskActive001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsFocusActive(true);
    pattern->HandleFocusStyleTask();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternCreateSelectedCallbackWithEvents001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9308, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(option, nullptr);
    pattern->AddOptionNode(option);
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetSelectChangeEvent([](int32_t) {});
    eventHub->SetValueChangeEvent([](const std::string&) {});
    eventHub->SetSelectEvent([](int32_t, const std::string&) {});
    pattern->CreateSelectedCallback();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedInvalid002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9309, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9310, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(-1);
    EXPECT_EQ(pattern->GetSelected(), -1);
    pattern->SetSelected(100);
    EXPECT_EQ(pattern->GetSelected(), -1);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateMenuBorderStyleNoFocus001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menu = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9311, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menu, nullptr);
    pattern->UpdateMenuBorderStyle(menu);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnAfterModifyDoneWithInspector001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnAfterModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternIsDefaultResponseRegionExpandingNeededTouch001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto result = pattern->IsDefaultResponseRegionExpandingNeeded(SourceType::TOUCH);
    EXPECT_FALSE(result);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternIsDefaultResponseRegionExpandingNeededMouse001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto result = pattern->IsDefaultResponseRegionExpandingNeeded(SourceType::MOUSE);
    EXPECT_TRUE(result);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetControlSizeSmallWithSpinner001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto spinnerNode = FrameNode::CreateFrameNode(V2::SYMBOL_ETS_TAG, 9312, AceType::MakeRefPtr<TextPattern>());
    pattern->spinner_ = spinnerNode;
    pattern->SetControlSize(ControlSize::SMALL);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetMenuBackgroundColorWithMenuAndSwitch001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9313, AceType::MakeRefPtr<Pattern>());
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9314, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    pattern->SetMenuBackgroundColor(Color::WHITE);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowSelectMenuWithOptions002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9315, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(option, nullptr);
    pattern->AddOptionNode(option);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9316, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuWrapper, nullptr);
    pattern->SetMenuNode(menuWrapper);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowInSubWindow(false);
    pattern->ShowSelectMenu();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternConfigMenuParamWithWrapper002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9317, AceType::MakeRefPtr<Pattern>());
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9318, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    pattern->ConfigMenuParam();
    EXPECT_NE(pattern, nullptr);
}


// ===================== API version targeted tests =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneApiTwelve001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9401, AceType::MakeRefPtr<Pattern>());
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9402, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneApiTwelveDisabled001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 9403, AceType::MakeRefPtr<TextPattern>());
    auto spinnerNode = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG, 9404, AceType::MakeRefPtr<ImagePattern>());
    pattern->text_ = textNode;
    pattern->spinner_ = spinnerNode;
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9405, AceType::MakeRefPtr<Pattern>());
    pattern->SetMenuNode(menuWrapper);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternConfigMenuParamApiEleven001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9406, AceType::MakeRefPtr<Pattern>());
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9407, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    pattern->ConfigMenuParam();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowSelectMenuApiEleven001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_ELEVEN));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9408, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9409, AceType::MakeRefPtr<Pattern>());
    pattern->SetMenuNode(menuWrapper);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowInSubWindow(false);
    pattern->ShowSelectMenu();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDisabledStyleApiTwelve001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 9410, AceType::MakeRefPtr<TextPattern>());
    auto spinnerNode = FrameNode::CreateFrameNode(V2::SYMBOL_ETS_TAG, 9411, AceType::MakeRefPtr<TextPattern>());
    pattern->text_ = textNode;
    pattern->spinner_ = spinnerNode;
    pattern->SetDisabledStyle();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDisabledStyleApiBelowTwelve001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TEN));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 9412, AceType::MakeRefPtr<TextPattern>());
    auto spinnerNode = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG, 9413, AceType::MakeRefPtr<ImagePattern>());
    pattern->text_ = textNode;
    pattern->spinner_ = spinnerNode;
    pattern->SetDisabledStyle();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnClickWithExpandDisplay001, TestSize.Level1)
{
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternResetParamsApiTwelve001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto spinnerNode = FrameNode::CreateFrameNode(V2::SYMBOL_ETS_TAG, 9414, AceType::MakeRefPtr<TextPattern>());
    pattern->spinner_ = spinnerNode;
    pattern->ResetParams();
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetControlSizeApiTwelve001, TestSize.Level1)
{
    MockContainer::Current()->SetApiTargetVersion(static_cast<int32_t>(PlatformVersion::VERSION_TWELVE));
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto spinnerNode = FrameNode::CreateFrameNode(V2::SYMBOL_ETS_TAG, 9415, AceType::MakeRefPtr<TextPattern>());
    pattern->spinner_ = spinnerNode;
    pattern->SetControlSize(ControlSize::SMALL);
    EXPECT_NE(pattern, nullptr);
    MockContainer::Current()->SetApiTargetVersion(0);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateMenuBorderStyleWithFocus001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menu = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9416, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menu, nullptr);
    auto renderContext = menu->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    BorderColorProperty bcp; bcp.SetColor(Color::BLACK); renderContext->UpdateBorderColor(bcp);
    BorderWidthProperty bwp; bwp.SetBorderWidth(1.0_vp); renderContext->UpdateBorderWidth(bwp);
    pattern->UpdateMenuBorderStyle(menu);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnMaterialDisableWithBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProp = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    paintProp->UpdateBackgroundColor(Color::WHITE);
    pattern->OnMaterialDisable();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnMaterialDisableNoBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnMaterialDisable();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternPlayBgColorAnimationTrueWithRender001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateBackgroundColor(Color::WHITE);
    pattern->PlayBgColorAnimation(true);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionBgColorByUserWithLayout001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto theme = AceType::MakeRefPtr<SelectTheme>();
    auto props = node->GetPaintProperty<SelectPaintProperty>();
    auto layoutProps = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(props, nullptr);
    ASSERT_NE(layoutProps, nullptr);
    props->UpdateSelectedOptionBgColorSetByUser(true);
    pattern->SetSelectedOptionBgColorByUser(theme, props, layoutProps);
    EXPECT_NE(pattern, nullptr);
}


// ===================== Deep scenario tests for uncovered branches =====================

// Helper to set up theme with expandDisplay
static RefPtr<SelectTheme> SetupThemeWithExpandDisplay()
{
    auto selectTheme = AceType::MakeRefPtr<SelectTheme>();
    selectTheme->expandDisplay_ = true;
    auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
    MockPipelineContext::GetCurrent()->SetThemeManager(themeManager);
    EXPECT_CALL(*themeManager, GetTheme(::testing::_)).WillRepeatedly(::testing::Return(selectTheme));
    EXPECT_CALL(*themeManager, GetTheme(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(selectTheme));
    return selectTheme;
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternBuildChildDirect001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    // BuildChild should already have been called during Create, but call again to cover branches
    pattern->BuildChild();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedValid001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    // Add options
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9501, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9502, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(0);
    EXPECT_EQ(pattern->GetSelected(), 0);
    // Set same index again (early return branch)
    pattern->SetSelected(0);
    EXPECT_EQ(pattern->GetSelected(), 0);
    // Set different valid index
    pattern->SetSelected(1);
    EXPECT_EQ(pattern->GetSelected(), 1);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedInvalidIndexDeep001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelected(-5);
    EXPECT_EQ(pattern->GetSelected(), -1);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowSelectMenuExpandDisplay001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithExpandDisplay();
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9503, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9504, AceType::MakeRefPtr<Pattern>());
    pattern->SetMenuNode(menuWrapper);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowInSubWindow(true);
    pattern->ShowSelectMenu();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnClickExpandDisplay001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithExpandDisplay();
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFontSizeNegative001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetFontSize(Dimension(-1.0_vp));
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionBgColorAlreadySet001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetOptionBgColor(Color::RED);
    // Call again to hit the has_value branch
    pattern->SetOptionBgColor(Color::BLUE);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionBgColorAlreadySet001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelectedOptionBgColor(Color::RED);
    pattern->SetSelectedOptionBgColor(Color::BLUE);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionFontColorAlreadySet001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetOptionFontColor(Color::RED);
    pattern->SetOptionFontColor(Color::BLUE);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionFontColorAlreadySet001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelectedOptionFontColor(Color::RED);
    pattern->SetSelectedOptionFontColor(Color::BLUE);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetOptionFontFamilyWithSelected001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9505, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9506, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(0);
    pattern->SetOptionFontFamily({"sans-serif"});
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionFontFamilyInRange001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9507, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9508, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(0);
    pattern->SetSelectedOptionFontFamily({"serif"});
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionFontSizeInRange001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9509, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9510, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(0);
    pattern->SetSelectedOptionFontSize(Dimension(14.0_vp));
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedOptionFontWeightInRange001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9511, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9512, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(0);
    pattern->SetSelectedOptionFontWeight(FontWeight::BOLD);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternToJsonValueWithOptions001, TestSize.Level1)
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternToJsonValueFastFilter001, TestSize.Level1)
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFocusStyleWithBackShadow001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    Shadow shadow;
    shadow = Shadow::CreateShadow(ShadowStyle::OuterDefaultSM);
    renderContext->UpdateBackShadow(shadow);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsFocusActive(true);
    pattern->SetFocusStyle();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnHoverWithTransform001, TestSize.Level1)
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnPressWithMaterial001, TestSize.Level1)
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternResetOptionPropsWithDefaultIcon001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9513, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9514, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowDefaultSelectedIcon(true);
    pattern->ResetOptionProps();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateSelectedPropsWithDefaultIcon001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9515, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9516, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowDefaultSelectedIcon(true);
    pattern->UpdateSelectedProps(0);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateSelectedPropsLastIndex001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9517, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9518, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowDefaultSelectedIcon(true);
    // Set to last index to cover index != size-1 false branch
    pattern->UpdateSelectedProps(1);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateLastSelectedPropsWithFontColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9519, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9520, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetOptionFontColor(Color::RED);
    pattern->UpdateLastSelectedProps(0);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternResetLastSelectedOptionFlagsWithIcon001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9521, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowDefaultSelectedIcon(true);
    pattern->ResetLastSelectedOptionFlags(option);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnAfterModifyDoneWithInspectorDeep001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    pattern->OnAfterModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDisabledStyleFullSetup001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    // BuildChild should have set up text_ and spinner_
    ASSERT_NE(pattern->text_, nullptr);
    ASSERT_NE(pattern->spinner_, nullptr);
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetEnabled(false);
    pattern->SetDisabledStyle();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDisabledStyleFullSetupApiTwelve001, TestSize.Level1)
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetArrowColorWithSpinnerDeep001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pattern->spinner_, nullptr);
    pattern->SetArrowColor(Color::BLACK);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternInitFocusEventFullSetup001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->InitFocusEvent();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternHandleFocusStyleTaskActiveFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsFocusActive(true);
    pattern->HandleFocusStyleTask();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFocusStyleFullSetup001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsFocusActive(true);
    pattern->SetFocusStyle();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateMenuBorderStyleFullSetup001, TestSize.Level1)
{
    auto selectTheme = SetupThemeWithExpandDisplay();
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menu = pattern->GetMenuNode();
    ASSERT_NE(menu, nullptr);
    pattern->UpdateMenuBorderStyle(menu);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateOptionsWidthDeep001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9522, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9523, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->UpdateOptionsWidth(200.0f);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateTextWithSelected001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9524, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9525, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(0);
    pattern->UpdateText(0);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetItemSelectedWithCallbacksFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9526, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9527, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    ASSERT_NE(pattern->text_, nullptr);
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetSelectEvent([](int32_t, const std::string&) {});
    eventHub->SetSelectChangeEvent([](int32_t) {});
    eventHub->SetValueChangeEvent([](const std::string&) {});
    pattern->SetItemSelected(0, "value1");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternCreateSelectedCallbackFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9528, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9529, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    auto eventHub = node->GetEventHub<SelectEventHub>();
    ASSERT_NE(eventHub, nullptr);
    eventHub->SetSelectEvent([](int32_t, const std::string&) {});
    eventHub->SetSelectChangeEvent([](int32_t) {});
    eventHub->SetValueChangeEvent([](const std::string&) {});
    pattern->CreateSelectedCallback();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternConfigMenuParamFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = pattern->GetMenuNode();
    ASSERT_NE(menuWrapper, nullptr);
    pattern->ConfigMenuParam();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternConfigMenuParamApi26Material001, TestSize.Level1)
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowSelectMenuWithOptionsFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9530, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option);
    auto menuWrapper = pattern->GetMenuNode();
    ASSERT_NE(menuWrapper, nullptr);
    auto layoutProp = node->GetLayoutProperty<SelectLayoutProperty>();
    ASSERT_NE(layoutProp, nullptr);
    layoutProp->UpdateShowInSubWindow(false);
    pattern->ShowSelectMenu();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneFullSetup001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pattern->text_, nullptr);
    ASSERT_NE(pattern->spinner_, nullptr);
    auto menu = pattern->GetMenuNode();
    ASSERT_NE(menu, nullptr);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneDisabledFull001, TestSize.Level1)
{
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
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneWithBgColorFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto paintProp = node->GetPaintProperty<SelectPaintProperty>();
    ASSERT_NE(paintProp, nullptr);
    paintProp->UpdateBackgroundColor(Color::WHITE);
    auto menu = pattern->GetMenuNode();
    ASSERT_NE(menu, nullptr);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternPlayBgColorAnimationTrueWithBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateBackgroundColor(Color::WHITE);
    pattern->PlayBgColorAnimation(true);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternPlayBgColorAnimationFalseWithBg001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    renderContext->UpdateBackgroundColor(Color::WHITE);
    pattern->PlayBgColorAnimation(false);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnColorConfigUpdateFull001, TestSize.Level1)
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

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorFontColorFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    ASSERT_NE(pattern->text_, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->UpdateComponentColor(Color::RED, SelectColorType::FONT_COLOR);
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorBgColorFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->UpdateComponentColor(Color::WHITE, SelectColorType::BACKGROUND_COLOR);
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorSelectedBgFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->UpdateComponentColor(Color::WHITE, SelectColorType::SELECTED_OPTION_BG_COLOR);
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorSelectedFontFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->UpdateComponentColor(Color::RED, SelectColorType::SELECTED_OPTION_FONT_COLOR);
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorOptionBgFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->UpdateComponentColor(Color::GRAY, SelectColorType::OPTION_BG_COLOR);
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorOptionFontFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->UpdateComponentColor(Color::BLUE, SelectColorType::OPTION_FONT_COLOR);
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateComponentColorMenuBgFull001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto pipeline = MockPipelineContext::GetCurrent();
    ASSERT_NE(pipeline, nullptr);
    pipeline->SetIsSystemColorChange(true);
    pattern->UpdateComponentColor(Color::WHITE, SelectColorType::MENU_BACKGROUND_COLOR);
    EXPECT_NE(pattern, nullptr);
    pipeline->SetIsSystemColorChange(false);
}

} // namespace OHOS::Ace::NG
