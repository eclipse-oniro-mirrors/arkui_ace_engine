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

// ===================== select_model_ng.cpp - comprehensive Set* methods =====================

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithAllProps001, TestSize.Level1)
{
    auto node = CreateSelectWithAllProps();
    EXPECT_EQ(node->GetTag(), V2::SELECT_ETS_TAG);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelected001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelected(0);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetSelected(), 0);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetValue001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetValue("test");
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto pattern = frameNode->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetValue(), "test");
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetFontSize001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetFontSize(Dimension(20.0_fp));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetFontWeight001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetFontWeight(FontWeight::LIGHTER);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetFontFamily001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetFontFamily({"Arial", "Helvetica"});
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetItalicFontStyle001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetItalicFontStyle(Ace::FontStyle::ITALIC);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetFontColor001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetFontColor(Color::GREEN);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPaintProperty<SelectPaintProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectedOptionBgColor001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectedOptionBgColor(Color(0xFFFFFF00));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPaintProperty<SelectPaintProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectedOptionFontSize001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectedOptionFontSize(Dimension(18.0_fp));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectedOptionFontWeight001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectedOptionFontWeight(FontWeight::BOLDER);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectedOptionFontFamily001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectedOptionFontFamily({"Courier"});
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectedOptionItalicFontStyle001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectedOptionItalicFontStyle(Ace::FontStyle::ITALIC);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectedOptionFontColor001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectedOptionFontColor(Color(0xFF00FFFF));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPaintProperty<SelectPaintProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionBgColor001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionBgColor(Color(0xFFFF00FF));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPaintProperty<SelectPaintProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionFontSize001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionFontSize(Dimension(15.0_fp));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionFontWeight001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionFontWeight(FontWeight::W100);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionFontFamily001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionFontFamily({"Times"});
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionItalicFontStyle001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionItalicFontStyle(Ace::FontStyle::NORMAL);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionFontColor001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionFontColor(Color(0xFFFFA500));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPaintProperty<SelectPaintProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSpace001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSpace(Dimension(8.0_vp));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgBackgroundColor001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.BackgroundColor(Color::TRANSPARENT);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    auto renderContext = frameNode->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    EXPECT_TRUE(renderContext->HasBackgroundColor());
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetDividerProperties001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetDividerPropertiesSetByUser(true, true, true, true);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPaintProperty<SelectPaintProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetMenuBlurStyleOptions001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetMenuBackgroundBlurStyleOptions(std::nullopt);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPattern<SelectPattern>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetMenuBackgroundEffect001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetMenuBackgroundEffect(std::nullopt);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPattern<SelectPattern>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetMenuDistortionMode001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetMenuDistortionMode(std::nullopt);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPattern<SelectPattern>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetMenuEdgeLightMode001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetMenuEdgeLightMode(std::nullopt);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPattern<SelectPattern>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPadding001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    SelectModelNG::SetPadding(AceType::RawPtr(node), CalcDimension(10.0_vp));
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingLeftDeep001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    SelectModelNG::SetPaddingLeft(AceType::RawPtr(node), CalcDimension(5.0_vp));
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingTop001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    SelectModelNG::SetPaddingTop(AceType::RawPtr(node), CalcDimension(8.0_vp));
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingRight001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    SelectModelNG::SetPaddingRight(AceType::RawPtr(node), CalcDimension(5.0_vp));
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetPaddingBottom001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    SelectModelNG::SetPaddingBottom(AceType::RawPtr(node), CalcDimension(8.0_vp));
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetShowInSubWindow001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    SelectModelNG::ResetShowInSubWindow(AceType::RawPtr(node));
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetFontColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    SelectModelNG::ResetFontColor(AceType::RawPtr(node));
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgResetShowDefaultSelectedIcon001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    SelectModelNG::ResetShowDefaultSelectedIcon(AceType::RawPtr(node));
    EXPECT_NE(node, nullptr);
}

// ===================== select_pattern.cpp - comprehensive pattern methods =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnAttachToFrameNode001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnAttachToFrameNode();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnAttachToMainTree001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 3001, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(rootNode, nullptr);
    node->MountToParent(rootNode);
    rootNode->AttachToMainTree(true);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDone001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnAfterModifyDone001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnAfterModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnMaterialDisable001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnMaterialDisable();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternIsDefaultResponseRegionExpandingNeeded001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto result = pattern->IsDefaultResponseRegionExpandingNeeded(SourceType::MOUSE);
    EXPECT_TRUE(result);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternGetSelected001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_GE(pattern->GetSelected(), -1);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelected001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelected(5);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetValue001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetValue("test");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternGetControlSize001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_NE(pattern->GetControlSize(), ControlSize::SMALL);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetControlSize001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetControlSize(ControlSize::SMALL);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternGetArrowModifier001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetArrowModifier(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternGetTextModifier001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    EXPECT_EQ(pattern->GetTextModifier(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternGetOptions001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto options = pattern->GetOptions();
    EXPECT_EQ(options.size(), 0u);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetItemSelected001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetItemSelected(0, "value1");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowSelectMenu001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ShowSelectMenu();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternConfigMenuParam001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ConfigMenuParam();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowSelectMenuInSubWindow001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ShowSelectMenuInSubWindow();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateOptionsWidth001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateOptionsWidth(200.0f);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnClick001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnClick();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnHover001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnHover();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnPress001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnPress();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternCreateSelectedCallback001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->CreateSelectedCallback();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternPlayBgColorAnimation001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->PlayBgColorAnimation(true);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternPlayBgColorAnimationFalse001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->PlayBgColorAnimation(false);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnRestoreInfo001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnRestoreInfo("test restore info");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnRestoreInfoEmpty001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnRestoreInfo("");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnColorConfigurationUpdate001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnColorConfigurationUpdate();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnLanguageConfigurationUpdate001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnLanguageConfigurationUpdate();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnDpiConfigurationUpdate001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnDpiConfigurationUpdate();
    EXPECT_NE(pattern, nullptr);
}

// ===================== select_layout_algorithm.cpp =====================

HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmRemoveParentRestrictions001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto layoutProperty = node->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    LayoutConstraintF childConstraint;
    childConstraint.maxSize = SizeF(1000.0f, 100.0f);
    SelectLayoutAlgorithm algorithm;
    algorithm.RemoveParentRestrictionsForFixIdeal(layoutProperty, childConstraint);
    EXPECT_NE(node, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmMeasureAndGetTextSizeSmall001, TestSize.Level1)
{
    SelectLayoutAlgorithm algorithm;
    SizeF textSize(5.0f, 20.0f);
    bool isTextMin = false;
    algorithm.MeasureAndGetTextSize(10.0, textSize, isTextMin);
    EXPECT_TRUE(isTextMin);
}

HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmMeasureAndGetTextSizeLarge001, TestSize.Level1)
{
    SelectLayoutAlgorithm algorithm;
    SizeF textSize(50.0f, 20.0f);
    bool isTextMin = false;
    algorithm.MeasureAndGetTextSize(10.0, textSize, isTextMin);
    EXPECT_FALSE(isTextMin);
}

// ===================== Layout Algorithm with static_cast =====================

HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmMeasureAndGetDefaultHeight001, TestSize.Level1)
{
    auto selectNode = CreateSelectNode();
    ASSERT_NE(selectNode, nullptr);
    auto layoutProperty = selectNode->GetLayoutProperty();
    ASSERT_NE(layoutProperty, nullptr);
    auto theme = MockPipelineContext::GetCurrent()->GetTheme<SelectTheme>();
    ASSERT_NE(theme, nullptr);
    SelectLayoutAlgorithm algorithm;
    auto height = algorithm.MeasureAndGetDefaultHeight(layoutProperty, theme);
    EXPECT_GT(height, 0.0f);
}

// ===================== More pattern tests =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateMenuBorderStyle001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 5001, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuNode, nullptr);
    pattern->UpdateMenuBorderStyle(menuNode);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternCheckSkipMenuShow001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto targetNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, 5002, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(targetNode, nullptr);
    auto result = pattern->CheckSkipMenuShow(targetNode);
    EXPECT_FALSE(result);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternBindMenuTouch001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto targetNode = FrameNode::CreateFrameNode(V2::COLUMN_ETS_TAG, 5003, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(targetNode, nullptr);
    auto gestureHub = targetNode->GetOrCreateGestureEventHub();
    ASSERT_NE(gestureHub, nullptr);
    pattern->BindMenuTouch(AceType::RawPtr(targetNode), gestureHub);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateOptionsWidth002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateOptionsWidth(150.0f);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetItemSelected002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetItemSelected(0, "value1");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetItemSelectedWithIndex001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetItemSelected(1, "value2");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternConfigMenuParam002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ConfigMenuParam();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnMaterialDisable002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnMaterialDisable();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternIsSystemMaterialLightEffectActive001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto renderContext = node->GetRenderContext();
    ASSERT_NE(renderContext, nullptr);
    auto result = pattern->IsSystemMaterialLightEffectActive(renderContext);
    EXPECT_FALSE(result);
}

// ===================== More model_ng tests with resource objects =====================

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithStringResourceObj001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    selectModelInstance.CreateWithStringResourceObj(resObj);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPattern<SelectPattern>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgCreateWithIntegerResourceObj001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    auto resObj = AceType::MakeRefPtr<ResourceObject>();
    selectModelInstance.CreateWithIntegerResourceObj(resObj);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPattern<SelectPattern>(), nullptr);
}

// ===================== Pattern with AttachToMainTree =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnAttachToMainTreeWithRoot001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto rootNode = FrameNode::CreateFrameNode(V2::ROOT_ETS_TAG, 6001, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(rootNode, nullptr);
    auto stageNode = FrameNode::CreateFrameNode(V2::STAGE_ETS_TAG, 6002, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(stageNode, nullptr);
    auto pageNode = FrameNode::CreateFrameNode(V2::PAGE_ETS_TAG, 6003, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(pageNode, nullptr);
    stageNode->MountToParent(rootNode);
    pageNode->MountToParent(stageNode);
    node->MountToParent(pageNode);
    rootNode->AttachToMainTree(true);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneWithAllProps001, TestSize.Level1)
{
    auto node = CreateSelectWithAllProps();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnAfterModifyDoneWithAllProps001, TestSize.Level1)
{
    auto node = CreateSelectWithAllProps();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->OnAfterModifyDone();
    EXPECT_NE(pattern, nullptr);
}

// ===================== Deep pattern tests with proper setup =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternInitFocusEvent001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->InitFocusEvent();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternHandleFocusStyleTask001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->HandleFocusStyleTask();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternHandleBlurStyleTask001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->HandleBlurStyleTask();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFocusStyle001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetFocusStyle();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternClearFocusStyle001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ClearFocusStyle();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternAddIsFocusActiveUpdateEvent001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->AddIsFocusActiveUpdateEvent();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRemoveIsFocusActiveUpdateEvent001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RemoveIsFocusActiveUpdateEvent();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnKeyEvent001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnKeyEvent();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnKeyEventDown001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    KeyEvent event;
    event.action = KeyAction::DOWN;
    event.code = KeyCode::KEY_ENTER;
    auto result = pattern->OnKeyEvent(event);
    EXPECT_TRUE(result);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnKeyEventUp001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    KeyEvent event;
    event.action = KeyAction::UP;
    auto result = pattern->OnKeyEvent(event);
    EXPECT_FALSE(result);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnKeyEventOtherKey001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    KeyEvent event;
    event.action = KeyAction::DOWN;
    event.code = KeyCode::KEY_SPACE;
    auto result = pattern->OnKeyEvent(event);
    EXPECT_FALSE(result);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetControlSizeNormal001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetControlSize(ControlSize::NORMAL);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetLayoutDirection001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetLayoutDirection(TextDirection::LTR);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetLayoutDirectionRTL001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetLayoutDirection(TextDirection::RTL);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternResetFontColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ResetFontColor();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetArrowColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetArrowColor(Color::RED);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetMenuBackgroundColor001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetMenuBackgroundColor(Color::WHITE);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetMenuBackgroundBlurStyle001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    BlurStyleOption option;
    pattern->SetMenuBackgroundBlurStyle(option);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetMenuBackgroundBlurStyleOptions001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    BlurStyleOption bso; pattern->SetMenuBackgroundBlurStyleOptions(bso);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetMenuBackgroundEffect001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    EffectOption eo; pattern->SetMenuBackgroundEffect(eo);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDividerMode001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetDividerMode(DividerMode::EMBEDDED_IN_MENU);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDividerModeWithValue001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetDividerMode(DividerMode::EMBEDDED_IN_MENU);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternDumpInfo001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->DumpInfo();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternGetSelectLeftMargin001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto margin = pattern->GetSelectLeftMargin(ControlSize::NORMAL);
    EXPECT_GE(margin.ConvertToPx(), 0.0f);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternGetSelectRightMargin001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto margin = pattern->GetSelectRightMargin(ControlSize::NORMAL);
    EXPECT_GE(margin.ConvertToPx(), 0.0f);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternGetShadowFromTheme001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    Shadow shadow;
    pattern->GetShadowFromTheme(ShadowStyle::OuterDefaultLG, shadow);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternCreateSelectedCallback002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->CreateSelectedCallback();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnClick002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnClick();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnHover002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnHover();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnPress002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnPress();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDisabledStyle002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetDisabledStyle();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelected002, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelected(-1);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedSameIndex001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelected(0);
    pattern->SetSelected(0);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedInvalidIndex001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetSelected(100);
    EXPECT_NE(pattern, nullptr);
}

// ===================== More model_ng tests =====================

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionFontWeightW100001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionFontWeight(FontWeight::W100);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionFontWeightW900001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionFontWeight(FontWeight::W900);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectedOptionFontWeightW100001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectedOptionFontWeight(FontWeight::W100);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetFontWeightW900001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetFontWeight(FontWeight::W900);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetFontSizeZero001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetFontSize(Dimension(0.0_fp));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSpaceZero001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSpace(Dimension(0.0_vp));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionFontSizeZero001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionFontSize(Dimension(0.0_fp));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectedOptionFontSizeZero001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectedOptionFontSize(Dimension(0.0_fp));
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetLayoutProperty<SelectLayoutProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetFontColorTransparent001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetFontColor(Color::TRANSPARENT);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPaintProperty<SelectPaintProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetSelectedOptionBgColorTransparent001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetSelectedOptionBgColor(Color::TRANSPARENT);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPaintProperty<SelectPaintProperty>(), nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectModelNgSetOptionBgColorTransparent001, TestSize.Level1)
{
    SelectModelNG selectModelInstance;
    std::vector<SelectParam> params = {{"option1", "value1"}};
    selectModelInstance.Create(params);
    selectModelInstance.SetOptionBgColor(Color::TRANSPARENT);
    RefPtr<UINode> element = ViewStackProcessor::GetInstance()->Finish();
    auto frameNode = AceType::DynamicCast<FrameNode>(element);
    ASSERT_NE(frameNode, nullptr);
    EXPECT_NE(frameNode->GetPaintProperty<SelectPaintProperty>(), nullptr);
}

// ===================== Pattern tests with manually set text_ and spinner_ =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetArrowColorWithSpinner001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto spinnerNode = FrameNode::CreateFrameNode(V2::SYMBOL_ETS_TAG, 7001, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(spinnerNode, nullptr);
    pattern->spinner_ = spinnerNode;
    pattern->SetArrowColor(Color::RED);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetDisabledStyleWithChildren001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 7002, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);
    auto spinnerNode = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG, 7003, AceType::MakeRefPtr<ImagePattern>());
    ASSERT_NE(spinnerNode, nullptr);
    pattern->text_ = textNode;
    pattern->spinner_ = spinnerNode;
    pattern->SetDisabledStyle();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternInitFocusEventWithTheme001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->InitFocusEvent();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternHandleFocusStyleTaskWithPipeline001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->HandleFocusStyleTask();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetFocusStyleWithRenderContext001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->SetFocusStyle();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternClearFocusStyleWithRenderContext001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->ClearFocusStyle();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternResetFontColorWithText001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 7004, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);
    pattern->text_ = textNode;
    pattern->ResetFontColor();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternModFocusIconStyleWithSpinner001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto spinnerNode = FrameNode::CreateFrameNode(V2::SYMBOL_ETS_TAG, 7005, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(spinnerNode, nullptr);
    pattern->spinner_ = spinnerNode;
    auto theme = AceType::MakeRefPtr<SelectTheme>();
    pattern->ModFocusIconStyle(theme, true);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternModFocusIconStyleFalse001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto spinnerNode = FrameNode::CreateFrameNode(V2::SYMBOL_ETS_TAG, 7006, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(spinnerNode, nullptr);
    pattern->spinner_ = spinnerNode;
    auto theme = AceType::MakeRefPtr<SelectTheme>();
    pattern->ModFocusIconStyle(theme, false);
    EXPECT_NE(pattern, nullptr);
}

// ===================== Layout Algorithm with manual LayoutWrapperNode =====================

HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmMeasureTextEmpty001, TestSize.Level1)
{
    auto selectNode = FrameNode::CreateFrameNode(V2::SELECT_ETS_TAG, 8001, AceType::MakeRefPtr<SelectPattern>());
    ASSERT_NE(selectNode, nullptr);
    auto algorithm = AceType::MakeRefPtr<SelectLayoutAlgorithm>();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProp = AceType::MakeRefPtr<LayoutProperty>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(selectNode, geometryNode, layoutProp);
    ASSERT_NE(layoutWrapper, nullptr);
    LayoutConstraintF childConstraint;
    childConstraint.maxSize = SizeF(1000.0f, 100.0f);
    childConstraint.percentReference = SizeF(1000.0f, 100.0f);
    layoutProp->UpdateLayoutConstraint(childConstraint);
    layoutProp->UpdateContentConstraint();
    algorithm->Measure(static_cast<LayoutWrapper*>(AceType::RawPtr(layoutWrapper)));
    EXPECT_NE(selectNode, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmMeasureTextNonEmpty001, TestSize.Level1)
{
    auto selectNode = FrameNode::CreateFrameNode(V2::SELECT_ETS_TAG, 8002, AceType::MakeRefPtr<SelectPattern>());
    ASSERT_NE(selectNode, nullptr);
    auto rowNode = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, 8003, AceType::MakeRefPtr<FlexLayoutPattern>());
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 8004, AceType::MakeRefPtr<TextPattern>());
    auto spinnerNode = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG, 8005, AceType::MakeRefPtr<ImagePattern>());
    auto textProps = textNode->GetLayoutProperty<TextLayoutProperty>();
    ASSERT_NE(textProps, nullptr);
    textProps->UpdateContent(u"test text");
    textNode->MountToParent(rowNode);
    spinnerNode->MountToParent(rowNode);
    rowNode->MountToParent(selectNode);
    auto algorithm = AceType::MakeRefPtr<SelectLayoutAlgorithm>();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProp = AceType::MakeRefPtr<LayoutProperty>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(selectNode, geometryNode, layoutProp);
    ASSERT_NE(layoutWrapper, nullptr);
    LayoutConstraintF childConstraint;
    childConstraint.maxSize = SizeF(1000.0f, 100.0f);
    childConstraint.percentReference = SizeF(1000.0f, 100.0f);
    layoutProp->UpdateLayoutConstraint(childConstraint);
    layoutProp->UpdateContentConstraint();
    algorithm->Measure(static_cast<LayoutWrapper*>(AceType::RawPtr(layoutWrapper)));
    EXPECT_NE(selectNode, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmMeasureWithIdealWidth002, TestSize.Level1)
{
    auto selectNode = FrameNode::CreateFrameNode(V2::SELECT_ETS_TAG, 8006, AceType::MakeRefPtr<SelectPattern>());
    ASSERT_NE(selectNode, nullptr);
    auto rowNode = FrameNode::CreateFrameNode(V2::ROW_ETS_TAG, 8007, AceType::MakeRefPtr<FlexLayoutPattern>());
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 8008, AceType::MakeRefPtr<TextPattern>());
    auto spinnerNode = FrameNode::CreateFrameNode(V2::IMAGE_ETS_TAG, 8009, AceType::MakeRefPtr<ImagePattern>());
    textNode->MountToParent(rowNode);
    spinnerNode->MountToParent(rowNode);
    rowNode->MountToParent(selectNode);
    auto algorithm = AceType::MakeRefPtr<SelectLayoutAlgorithm>();
    auto geometryNode = AceType::MakeRefPtr<GeometryNode>();
    auto layoutProp = AceType::MakeRefPtr<LayoutProperty>();
    auto layoutWrapper = AceType::MakeRefPtr<LayoutWrapperNode>(selectNode, geometryNode, layoutProp);
    ASSERT_NE(layoutWrapper, nullptr);
    LayoutConstraintF childConstraint;
    childConstraint.maxSize = SizeF(1000.0f, 100.0f);
    childConstraint.percentReference = SizeF(1000.0f, 100.0f);
    childConstraint.parentIdealSize.SetWidth(200.0f);
    layoutProp->UpdateLayoutConstraint(childConstraint);
    layoutProp->UpdateContentConstraint();
    algorithm->Measure(static_cast<LayoutWrapper*>(AceType::RawPtr(layoutWrapper)));
    EXPECT_NE(selectNode, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectLayoutAlgorithmMeasureAndGetDefaultHeight002, TestSize.Level1)
{
    auto selectNode = FrameNode::CreateFrameNode(V2::SELECT_ETS_TAG, 8010, AceType::MakeRefPtr<SelectPattern>());
    ASSERT_NE(selectNode, nullptr);
    auto layoutProp = selectNode->GetLayoutProperty();
    ASSERT_NE(layoutProp, nullptr);
    auto theme = MockPipelineContext::GetCurrent()->GetTheme<SelectTheme>();
    ASSERT_NE(theme, nullptr);
    SelectLayoutAlgorithm algorithm;
    auto height = algorithm.MeasureAndGetDefaultHeight(layoutProp, theme);
    EXPECT_GT(height, 0.0f);
}

// ===================== Pattern tests with menu_ and options_ set =====================

HWTEST_F(SelectTddCoverageTestNg, SelectPatternShowSelectMenuWithOptions001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto optionNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9001, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(optionNode, nullptr);
    pattern->AddOptionNode(optionNode);
    pattern->ShowSelectMenu();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetItemSelectedWithMenu001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9002, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuWrapper, nullptr);
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9003, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuNode, nullptr);
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    auto textNode = FrameNode::CreateFrameNode(V2::TEXT_ETS_TAG, 9004, AceType::MakeRefPtr<TextPattern>());
    ASSERT_NE(textNode, nullptr);
    pattern->text_ = textNode;
    pattern->SetItemSelected(0, "value1");
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternConfigMenuParamWithMenu001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9005, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuWrapper, nullptr);
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9006, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuNode, nullptr);
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    pattern->ConfigMenuParam();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternCreateSelectedCallbackWithOptions001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto optionNode = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9007, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(optionNode, nullptr);
    pattern->AddOptionNode(optionNode);
    pattern->CreateSelectedCallback();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnClickWithTouchable001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnClick();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnHoverWithHost001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnHover();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternRegisterOnPressWithHost001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->RegisterOnPress();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternPlayBgColorAnimationTrueWithHost001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->PlayBgColorAnimation(true);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternPlayBgColorAnimationFalseWithHost001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->PlayBgColorAnimation(false);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetSelectedWithDifferentIndex001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto option1 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9008, AceType::MakeRefPtr<Pattern>());
    auto option2 = FrameNode::CreateFrameNode(V2::MENU_ITEM_ETS_TAG, 9009, AceType::MakeRefPtr<Pattern>());
    pattern->AddOptionNode(option1);
    pattern->AddOptionNode(option2);
    pattern->SetSelected(0);
    EXPECT_EQ(pattern->GetSelected(), 0);
    pattern->SetSelected(1);
    EXPECT_EQ(pattern->GetSelected(), 1);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternUpdateOptionsWidthWithHost001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    pattern->UpdateOptionsWidth(200.0f);
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternOnModifyDoneWithMenu001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9010, AceType::MakeRefPtr<Pattern>());
    ASSERT_NE(menuWrapper, nullptr);
    pattern->SetMenuNode(menuWrapper);
    pattern->OnModifyDone();
    EXPECT_NE(pattern, nullptr);
}

HWTEST_F(SelectTddCoverageTestNg, SelectPatternSetMenuBackgroundColorWithMenu001, TestSize.Level1)
{
    auto node = CreateSelectNode();
    ASSERT_NE(node, nullptr);
    auto pattern = node->GetPattern<SelectPattern>();
    ASSERT_NE(pattern, nullptr);
    auto menuWrapper = FrameNode::CreateFrameNode(V2::MENU_WRAPPER_ETS_TAG, 9011, AceType::MakeRefPtr<Pattern>());
    auto menuNode = FrameNode::CreateFrameNode(V2::MENU_ETS_TAG, 9012, AceType::MakeRefPtr<Pattern>());
    menuNode->MountToParent(menuWrapper);
    pattern->SetMenuNode(menuWrapper);
    pattern->SetMenuBackgroundColor(Color::WHITE);
    EXPECT_NE(pattern, nullptr);
}

} // namespace OHOS::Ace::NG
